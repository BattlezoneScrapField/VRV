#include "MeshLod.h"
#include "RuntimeAi.h"
#include "../../third_party/meshoptimizer/meshoptimizer.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <unordered_map>

namespace vrv { namespace meshlod {

namespace {

const uint32_t kMATERIAL = 0x9709513e, kMATERIAL_END = 0x9709513f, kTEXTURE = 0x7951fc0b;
const uint32_t kNODE_END = 0xa93eb864, kFILE_END = 0xe3bb47f1, kSTAMP = 0x7d7e92c7, kNODE_FLAGS = 0x00650000;
const uint32_t kMAX_COUNT = 1u << 20;

struct Cursor {
    const std::string &b;
    size_t at;
    bool ok = true;
    Cursor(const std::string &bytes, size_t from) : b(bytes), at(from) {}
    bool Has(size_t n) { if(ok && (at > b.size() || n > b.size() - at)) ok = false; return ok; }
    uint32_t U32() { uint32_t v = 0; if(Has(4)) { memcpy(&v, &b[at], 4); at += 4; } return v; }
    uint16_t U16() { uint16_t v = 0; if(Has(2)) { memcpy(&v, &b[at], 2); at += 2; } return v; }
    float F32() { float v = 0.0f; if(Has(4)) { memcpy(&v, &b[at], 4); at += 4; } return v; }
    uint32_t Peek() { uint32_t v = 0; if(ok && at <= b.size() && b.size() - at >= 4) memcpy(&v, &b[at], 4); return v; }
    void Skip(size_t n) { if(Has(n)) at += n; }
    std::string Text() {
        const uint16_t n = U16();
        std::string s;
        if(n && Has(n)) { s.assign(&b[at], n - 1); at += n; }
        return s;
    }
    // A count whose items (Size bytes each) must fit in what is left.
    uint32_t Count(size_t size) {
        const uint32_t n = U32();
        if(ok && ((n > kMAX_COUNT) || !Has((size_t)n * size))) ok = false;
        return ok ? n : 0;
    }
    // A material record: its name, the whole record in Record.
    std::string Material(std::string &record) {
        const size_t start = at;
        if(U32() != kMATERIAL) { ok = false; return std::string(); }
        const std::string name = Text();
        Skip(68);
        if(Peek() == kTEXTURE) { U32(); Text(); Skip(8); }
        if(Peek() == kMATERIAL_END) U32();
        if(ok) record = b.substr(start, at - start);
        return name;
    }
};

struct Out {
    std::string b;
    void U32(uint32_t v) { b.append((const char *)&v, 4); }
    void U16(uint16_t v) { b.append((const char *)&v, 2); }
    void F32(float v) { b.append((const char *)&v, 4); }
    void Text(const std::string &s) { U16((uint16_t)(s.size() + 1)); b += s; b += '\0'; }
};

// Row-vector transforms (point times matrix), as the engine stores them.
void Transform(const float *p, const float *m, float *out) {
    for(int k = 0; k < 3; ++k) out[k] = p[0] * m[k] + p[1] * m[4 + k] + p[2] * m[8 + k] + m[12 + k];
}
void Rotate(const float *p, const float *m, float *out) {
    for(int k = 0; k < 3; ++k) out[k] = p[0] * m[k] + p[1] * m[4 + k] + p[2] * m[8 + k];
}
bool Invert(const float *m, float *out) {
    const float a = m[0], b = m[1], c = m[2], d = m[4], e = m[5], f = m[6], g = m[8], h = m[9], i = m[10];
    const float A = e * i - f * h, B = -(d * i - f * g), C = d * h - e * g;
    const float det = a * A + b * B + c * C;
    if(!(fabsf(det) > 1e-12f)) return false;
    const float r = 1.0f / det;
    const float inv[9] = { A * r, -(b * i - c * h) * r, (b * f - c * e) * r,
                           B * r, (a * i - c * g) * r, -(a * f - c * d) * r,
                           C * r, -(a * h - b * g) * r, (a * e - b * d) * r };
    for(int row = 0; row < 3; ++row) { for(int k = 0; k < 3; ++k) out[row * 4 + k] = inv[row * 3 + k]; out[row * 4 + 3] = 0.0f; }
    for(int k = 0; k < 3; ++k) out[12 + k] = -(m[12] * inv[k] + m[13] * inv[3 + k] + m[14] * inv[6 + k]);
    out[15] = 1.0f;
    return true;
}
void Normalise(float *v) {
    const float l = sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
    if(l > 1e-20f) for(int k = 0; k < 3; ++k) v[k] /= l;
}

struct Bounds {
    float lo[3] = { 1e30f, 1e30f, 1e30f }, hi[3] = { -1e30f, -1e30f, -1e30f };
    void Add(const float *p) { for(int k = 0; k < 3; ++k) { lo[k] = std::min(lo[k], p[k]); hi[k] = std::max(hi[k], p[k]); } }
    bool Empty() const { return lo[0] > hi[0]; }
    // How far from the header's box (centre, half extents), as a share of its size.
    float Off(const float *centre, const float *half) const {
        float worst = 0.0f, size = 0.01f;
        for(int k = 0; k < 3; ++k) {
            worst = std::max(worst, fabsf((lo[k] + hi[k]) * 0.5f - centre[k]));
            worst = std::max(worst, fabsf((hi[k] - lo[k]) * 0.5f - half[k]));
            size = std::max(size, half[k]);
        }
        return worst / size;
    }
};

}

size_t Triangles(const Mesh &mesh) {
    size_t n = 0;
    for(const auto &part : mesh.parts) n += part.indices.size() / 3;
    return n;
}

bool Unfolds(const std::string &bytes) {
    // The name as an animation list has it: a 16-bit length, the letters, a zero.
    static const char kDEPLOY[] = "\x07\0deploy";
    return bytes.find(kDEPLOY, 0, sizeof(kDEPLOY)) != std::string::npos;
}

bool Turns(const std::string &bytes) {
    // A node name is framed like an animation's: a 16-bit length with the
    // terminator, the letters, a zero (the tree calls them turret_y, turret_x_1
    // and the like). A mesh of a craft that aims has one; a hull alone has not.
    for(size_t at = bytes.find("turret"); at != std::string::npos; at = bytes.find("turret", at + 6)) {
        if(at < 2) continue;
        const size_t length = static_cast<unsigned char>(bytes[at - 2]) | (static_cast<unsigned char>(bytes[at - 1]) << 8);
        if((length < 7) || (at + length - 1 >= bytes.size()) || bytes[at + length - 1]) continue;
        bool name = true;
        for(size_t i = at; (i + 1 < at + length) && name; ++i)
            name = (bytes[i] == '_') || (bytes[i] >= '0' && bytes[i] <= '9') ||
                (bytes[i] >= 'A' && bytes[i] <= 'Z') || (bytes[i] >= 'a' && bytes[i] <= 'z');
        if(name) return true;
    }
    static const char kBARREL[] = "\x07\0barrel";
    return bytes.find(kBARREL, 0, sizeof(kBARREL)) != std::string::npos;
}

bool Read(const std::string &bytes, Mesh &mesh, std::string &why) {
    mesh.parts.clear();
    uint32_t version = 0, layout = 0, length = 0;
    if((bytes.size() < 52) || bytes.compare(0, 4, "DOCB")) { why = "not a baked mesh"; return false; }
    memcpy(&version, &bytes[4], 4); memcpy(&layout, &bytes[8], 4); memcpy(&length, &bytes[48], 4);
    if((version != 1) || (layout != 1) || (length > bytes.size() - 52)) { why = "unknown baked mesh version"; return false; }
    Cursor c(bytes, 52);
    c.Text();
    c.F32();
    float matrix[16], half[3];
    for(float &v : matrix) v = c.F32();
    for(float &v : half) v = c.F32();
    c.Skip(28);
    const uint32_t nP = c.Count(12);
    std::vector<float> P(nP * 3);
    for(float &v : P) v = c.F32();
    const uint32_t nN = c.Count(12);
    std::vector<float> N(nN * 3);
    for(float &v : N) v = c.F32();
    const uint32_t nT = c.Count(8);
    std::vector<float> T(nT * 2);
    for(float &v : T) v = c.F32();
    const uint32_t nC = c.Count(4);
    c.Skip((size_t)nC * 4);
    const uint32_t nF = c.Count(20);
    std::vector<uint16_t> F(nF * 10);
    for(uint16_t &v : F) v = c.U16();
    const uint32_t nS = c.Count(16);
    std::vector<std::string> names(nS), records(nS);
    for(uint32_t s = 0; s < nS; ++s) { c.Skip(12); names[s] = c.Material(records[s]); }
    // Each position's bones: the first one and its weight, then the rest.
    const uint32_t nW = c.Count(4);
    std::vector<std::vector<std::pair<float, uint16_t>>> W(nW);
    for(auto &list : W) {
        const uint32_t k = c.Count(6);
        for(uint32_t j = 0; j < k; ++j) { const float w = c.F32(); list.emplace_back(w, c.U16()); }
    }
    const uint32_t nR = c.Count(20);
    for(uint32_t r = 0; r < nR; ++r) { c.Skip(16); std::string record; c.Material(record); }
    c.Skip((size_t)c.Count(2) * 2);
    c.Skip((size_t)c.Count(16) * 16);
    const uint32_t nB = c.Count(64);
    std::vector<float> B(nB * 16), inverse(nB * 16);
    for(float &v : B) v = c.F32();
    if(!c.ok) { why = "baked mesh shorter than its counts"; return false; }
    if(!nF || !nS) { why = "no faces"; return false; }
    if(nW != nP) { why = "weights do not match the positions"; return false; }
    for(uint32_t b = 0; b < nB; ++b) if(!Invert(&B[b * 16], &inverse[b * 16])) { why = "a bone cannot be inverted"; return false; }
    // Two layouts. With a colour per position the four lists are one vertex
    // list: a face's position indices pick the normal and texture coordinate
    // too, and its other six words mean something else (checked on every
    // installed mesh: the normals at the position indices agree with the
    // faces, those at words 4-6 do not). Without colours the lists differ in
    // length, and words 4-6 and 7-9 index the normals and coordinates.
    const bool oneList = (nC == nP) && (nN == nP) && (nT == nP);
    const int normalAt = oneList ? 1 : 4, coordAt = oneList ? 1 : 7;
    for(uint32_t f = 0; f < nF; ++f) {
        const uint16_t *face = &F[f * 10];
        if(face[0] >= nS) { why = "a face names a material it does not have"; return false; }
        for(int k = 0; k < 3; ++k)
            if((face[1 + k] >= nP) || (face[normalAt + k] >= nN) || (face[coordAt + k] >= nT)) { why = "a face points past its lists"; return false; }
    }
    for(const auto &list : W) {
        if(list.empty()) { why = "a position without a bone"; return false; }
        for(const auto &w : list) if(w.second >= nB) { why = "a weight names a bone it does not have"; return false; }
    }
    // Model space: through the bones, or as they are; the header's box decides.
    std::vector<float> boned(nP * 3, 0.0f);
    for(uint32_t p = 0; p < nP; ++p)
        for(const auto &w : W[p]) {
            float q[3];
            Transform(&P[p * 3], &inverse[w.second * 16], q);
            for(int k = 0; k < 3; ++k) boned[p * 3 + k] += w.first * q[k];
        }
    Bounds raw, through;
    for(uint32_t f = 0; f < nF; ++f)
        for(int k = 0; k < 3; ++k) { const uint16_t p = F[f * 10 + 1 + k]; raw.Add(&P[p * 3]); through.Add(&boned[p * 3]); }
    const float rawOff = raw.Off(matrix + 12, half), bonedOff = through.Off(matrix + 12, half);
    const bool useBones = bonedOff <= rawOff;
    if(std::min(rawOff, bonedOff) > 0.05f) { why = "its geometry does not fill its own bounding box"; return false; }
    // One vertex per distinct corner of each material, in the order the faces use them.
    std::vector<Part> parts(nS);
    std::vector<std::unordered_map<uint64_t, uint32_t>> seen(nS);
    for(uint32_t f = 0; f < nF; ++f) {
        const uint16_t *face = &F[f * 10];
        Part &part = parts[face[0]];
        for(int k = 0; k < 3; ++k) {
            const uint16_t p = face[1 + k], n = face[normalAt + k], t = face[coordAt + k];
            const uint64_t key = (uint64_t)p | ((uint64_t)n << 16) | ((uint64_t)t << 32);
            auto found = seen[face[0]].find(key);
            if(found == seen[face[0]].end()) {
                Vertex v;
                if(useBones) {
                    memcpy(v.p, &boned[p * 3], 12);
                    float sum[3] = { 0.0f, 0.0f, 0.0f };
                    for(const auto &w : W[p]) {
                        float q[3];
                        Rotate(&N[n * 3], &inverse[w.second * 16], q);
                        for(int j = 0; j < 3; ++j) sum[j] += w.first * q[j];
                    }
                    memcpy(v.n, sum, 12);
                } else {
                    memcpy(v.p, &P[p * 3], 12);
                    memcpy(v.n, &N[n * 3], 12);
                }
                Normalise(v.n);
                memcpy(v.uv, &T[t * 2], 8);
                found = seen[face[0]].emplace(key, (uint32_t)part.vertices.size()).first;
                part.vertices.push_back(v);
            }
            part.indices.push_back(found->second);
        }
    }
    for(uint32_t s = 0; s < nS; ++s) {
        if(parts[s].indices.empty()) continue;
        parts[s].material = names[s];
        parts[s].record = records[s];
        mesh.parts.push_back(std::move(parts[s]));
    }
    std::stable_sort(mesh.parts.begin(), mesh.parts.end(), [](const Part &a, const Part &b) { return a.material < b.material; });
    for(const auto &part : mesh.parts)
        if(part.vertices.size() > 0xffff) { why = "a material with more than 65535 vertices"; mesh.parts.clear(); return false; }
    return true;
}

Mesh Simplify(const Mesh &mesh, float keep, float error, bool prune) {
    // All materials at once, so the borders between them stay closed: a
    // border is a seam (vertices of two materials at one place), and the
    // simplifier moves no seam.
    std::vector<Vertex> vertices;
    std::vector<uint32_t> indices, partOf;
    for(size_t p = 0; p < mesh.parts.size(); ++p) {
        const uint32_t base = (uint32_t)vertices.size();
        vertices.insert(vertices.end(), mesh.parts[p].vertices.begin(), mesh.parts[p].vertices.end());
        partOf.resize(vertices.size(), (uint32_t)p);
        for(uint32_t i : mesh.parts[p].indices) indices.push_back(base + i);
    }
    Mesh out;
    if(indices.empty()) return out;
    // A hard-surface model is creased nearly everywhere: each crease is a
    // seam of normals, and a simplifier that keeps every seam keeps nearly
    // every triangle. Creases may go (far away a slightly softer edge does
    // not show); a texture seam or a material border may not, or the colours
    // smear: their vertices are protected.
    std::vector<unsigned char> lock(vertices.size(), 0);
    {
        struct Key { float p[3]; bool operator==(const Key &o) const { return !memcmp(p, o.p, sizeof(p)); } };
        struct Hash { size_t operator()(const Key &k) const { uint32_t h[3]; memcpy(h, k.p, sizeof(h)); return ((size_t)h[0] * 73856093u) ^ ((size_t)h[1] * 19349663u) ^ ((size_t)h[2] * 83492791u); } };
        std::unordered_map<Key, uint32_t, Hash> first;
        first.reserve(vertices.size());
        for(uint32_t v = 0; v < vertices.size(); ++v) {
            Key key;
            for(int k = 0; k < 3; ++k) key.p[k] = vertices[v].p[k] + 0.0f; // one zero
            const auto found = first.emplace(key, v);
            if(found.second) continue;
            const uint32_t o = found.first->second;
            if((partOf[o] != partOf[v]) || (vertices[o].uv[0] != vertices[v].uv[0]) || (vertices[o].uv[1] != vertices[v].uv[1]))
                lock[o] = lock[v] = meshopt_SimplifyVertex_Protect;
        }
        // A third vertex at the place may differ from the second only.
        std::unordered_map<Key, unsigned char, Hash> place;
        for(uint32_t v = 0; v < vertices.size(); ++v) { Key key; for(int k = 0; k < 3; ++k) key.p[k] = vertices[v].p[k] + 0.0f; place[key] |= lock[v]; }
        for(uint32_t v = 0; v < vertices.size(); ++v) { Key key; for(int k = 0; k < 3; ++k) key.p[k] = vertices[v].p[k] + 0.0f; lock[v] = place[key]; }
    }
    // Normals and texture coordinates count as well: a stretched texture is an error too.
    static const float kWEIGHTS[5] = { 0.25f, 0.25f, 0.25f, 0.5f, 0.5f };
    std::vector<uint32_t> kept(indices.size());
    const size_t target = (size_t)((float)indices.size() * keep) / 3 * 3;
    const unsigned options = meshopt_SimplifyPermissive | (prune ? meshopt_SimplifyPrune : 0u);
    const size_t count = meshopt_simplifyWithAttributes(kept.data(), indices.data(), indices.size(), vertices[0].p, vertices.size(),
        sizeof(Vertex), vertices[0].n, sizeof(Vertex), kWEIGHTS, 5, lock.data(), target, error, options, nullptr);
    kept.resize(count);
    out.parts.resize(mesh.parts.size());
    std::vector<uint32_t> remap(vertices.size(), UINT32_MAX);
    for(size_t i = 0; i + 2 < kept.size(); i += 3) {
        const uint32_t p = partOf[kept[i]];
        if((partOf[kept[i + 1]] != p) || (partOf[kept[i + 2]] != p)) continue; // never, as the borders stay
        Part &part = out.parts[p];
        for(int k = 0; k < 3; ++k) {
            uint32_t &to = remap[kept[i + k]];
            if(to == UINT32_MAX) { to = (uint32_t)part.vertices.size(); part.vertices.push_back(vertices[kept[i + k]]); }
            part.indices.push_back(to);
        }
    }
    for(size_t p = 0; p < out.parts.size(); ++p) { out.parts[p].material = mesh.parts[p].material; out.parts[p].record = mesh.parts[p].record; }
    out.parts.erase(std::remove_if(out.parts.begin(), out.parts.end(), [](const Part &part) { return part.indices.empty(); }), out.parts.end());
    return out;
}

Mesh Level(const Mesh &mesh, int level) {
    // A model 2r across at 12r (30r) fills 1/14 (1/35) of a 60-degree view:
    // 2 % (6 %) of its size is 3 (4) pixels of 1080.
    return level <= 1 ? Simplify(mesh, 0.5f, 0.02f, false) : Simplify(mesh, 0.2f, 0.06f, true);
}

std::string Write(const Mesh &mesh, const std::string &root) {
    Bounds box;
    size_t vertexCount = 0, indexCount = 0;
    for(const auto &part : mesh.parts) {
        for(const auto &v : part.vertices) box.Add(v.p);
        vertexCount += part.vertices.size();
        indexCount += part.indices.size();
    }
    if(box.Empty() || (vertexCount > 0xffff)) return std::string();
    float centre[3], half[3];
    for(int k = 0; k < 3; ++k) { centre[k] = (box.lo[k] + box.hi[k]) * 0.5f; half[k] = (box.hi[k] - box.lo[k]) * 0.5f; }
    // One plane per triangle, as the engine writes them: unit normal and -normal.point.
    std::vector<float> planes;
    planes.reserve(indexCount / 3 * 4);
    for(const auto &part : mesh.parts)
        for(size_t i = 0; i + 2 < part.indices.size(); i += 3) {
            const float *a = part.vertices[part.indices[i]].p, *b = part.vertices[part.indices[i + 1]].p, *c = part.vertices[part.indices[i + 2]].p;
            const float u[3] = { b[0] - a[0], b[1] - a[1], b[2] - a[2] }, v[3] = { c[0] - a[0], c[1] - a[1], c[2] - a[2] };
            float n[3] = { u[1] * v[2] - u[2] * v[1], u[2] * v[0] - u[0] * v[2], u[0] * v[1] - u[1] * v[0] };
            Normalise(n);
            planes.insert(planes.end(), { n[0], n[1], n[2], -(n[0] * a[0] + n[1] * a[1] + n[2] * a[2]) });
        }
    static const float kIDENTITY[16] = { 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1 };
    Out o;
    o.b.assign(52, '\0');
    o.Text(root);
    o.F32(sqrtf(half[0] * half[0] + half[1] * half[1] + half[2] * half[2]));
    for(int k = 0; k < 12; ++k) o.F32(kIDENTITY[k]);
    for(int k = 0; k < 3; ++k) o.F32(centre[k]);
    o.F32(1.0f);
    for(int k = 0; k < 3; ++k) o.F32(half[k]);
    for(uint32_t v : { 0u, 0x3f800000u, 1u, 0u, 1u, 1u, 0u }) o.U32(v);
    // Combined geometry: every corner its own position, normal and texture coordinate.
    o.U32((uint32_t)vertexCount);
    for(const auto &part : mesh.parts) for(const auto &v : part.vertices) for(float f : v.p) o.F32(f);
    o.U32((uint32_t)vertexCount);
    for(const auto &part : mesh.parts) for(const auto &v : part.vertices) for(float f : v.n) o.F32(f);
    o.U32((uint32_t)vertexCount);
    for(const auto &part : mesh.parts) for(const auto &v : part.vertices) for(float f : v.uv) o.F32(f);
    o.U32((uint32_t)vertexCount);
    for(size_t i = 0; i < vertexCount; ++i) o.U32(0xffffffffu);
    o.U32((uint32_t)(indexCount / 3));
    uint32_t base = 0;
    for(size_t p = 0; p < mesh.parts.size(); ++p) {
        const auto &part = mesh.parts[p];
        for(size_t i = 0; i + 2 < part.indices.size(); i += 3) {
            o.U16((uint16_t)p);
            for(int list = 0; list < 3; ++list) for(int k = 0; k < 3; ++k) o.U16((uint16_t)(base + part.indices[i + k]));
        }
        base += (uint32_t)part.vertices.size();
    }
    o.U32((uint32_t)mesh.parts.size());
    for(const auto &part : mesh.parts) { o.U32(kNODE_FLAGS); o.U32((uint32_t)part.vertices.size()); o.U32((uint32_t)part.indices.size()); o.b += part.record; }
    o.U32((uint32_t)vertexCount);
    for(size_t i = 0; i < vertexCount; ++i) { o.U32(1); o.F32(1.0f); o.U16(0); }
    const auto surfaces = [&]() {
        o.U32((uint32_t)mesh.parts.size());
        uint32_t first = 0;
        for(const auto &part : mesh.parts) {
            o.U32(0); o.U32((uint32_t)part.vertices.size()); o.U32((uint32_t)part.indices.size()); o.U32(first);
            o.b += part.record;
            first += (uint32_t)(part.indices.size() / 3);
        }
    };
    const auto surfaceIndices = [&]() {
        o.U32((uint32_t)indexCount);
        for(const auto &part : mesh.parts) for(uint32_t i : part.indices) o.U16((uint16_t)i);
    };
    const auto planeList = [&]() {
        o.U32((uint32_t)(planes.size() / 4));
        for(float f : planes) o.F32(f);
    };
    surfaces();
    surfaceIndices();
    planeList();
    // One bone at rest, its pose, no animation.
    o.U32(1);
    for(int k = 0; k < 12; ++k) o.F32(kIDENTITY[k]);
    for(int k = 0; k < 3; ++k) o.F32(-0.0f);
    o.F32(1.0f);
    o.U32(1); o.U32(0); o.U32(0);
    for(float f : { 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f }) o.F32(f);
    o.U32(0);
    // The node tree: the one node, the same geometry for drawing.
    o.Text(root);
    o.U32(0); o.U32(1); o.U32(kNODE_FLAGS);
    for(float f : kIDENTITY) o.F32(f);
    o.U32(0);
    planeList();
    o.U32((uint32_t)vertexCount);
    for(const auto &part : mesh.parts) for(const auto &v : part.vertices) { for(float f : v.p) o.F32(f); for(float f : v.n) o.F32(f); for(float f : v.uv) o.F32(f); }
    surfaces();
    surfaceIndices();
    o.U32(kNODE_END);
    o.U32(kFILE_END);
    memcpy(&o.b[0], "DOCB", 4);
    const uint32_t one = 1, stamp = kSTAMP, body = (uint32_t)(o.b.size() - 52);
    memcpy(&o.b[4], &one, 4); memcpy(&o.b[8], &one, 4); memcpy(&o.b[44], &stamp, 4); memcpy(&o.b[48], &body, 4);
    return o.b;
}

namespace {

// Smaller models gain nothing: a few hundred triangles are what a coarse LOD would have.
const size_t kMIN_TRIANGLES = 400;
// Each level must save at least this much to be worth a file.
const float kWORTH = 0.8f;
// Raised whenever the meshes come out different: the store is made again.
const char kSTORE_VERSION[] = "VRV LOD store 3"; // 2: a deploy animation gets none (T-690); 3: a turning turret too (T-706)

struct Levels { std::string lod1, lod2; float radius = 0.0f; };

std::string Stem(const std::string &file) {
    const auto dot = file.find_last_of('.');
    return dot == std::string::npos ? file : file.substr(0, dot);
}

// One word per field, the radius by its exact bits: a line read back gives
// the same distances to the last digit as the line just made.
std::string LevelsText(const Levels &levels) {
    if(levels.lod2.empty()) return "-";
    uint32_t bits = 0;
    memcpy(&bits, &levels.radius, 4);
    char radius[16];
    snprintf(radius, sizeof(radius), "%08x", bits);
    return levels.lod1 + " " + levels.lod2 + " " + radius;
}

Levels LevelsFrom(const std::string &text) {
    Levels levels;
    const auto first = text.find(' ');
    const auto second = first == std::string::npos ? first : text.find(' ', first + 1);
    if(second == std::string::npos) return levels;
    unsigned bits = 0;
    if(sscanf_s(text.c_str() + second + 1, "%8x", &bits) != 1) return levels;
    levels.lod1 = text.substr(0, first);
    levels.lod2 = text.substr(first + 1, second - first - 1);
    memcpy(&levels.radius, &bits, 4);
    return levels;
}

}

std::string StoreText(const Store &store) {
    std::string text = std::string(kSTORE_VERSION) + "\n";
    for(const auto &entry : store.known) text += entry.first + "=" + entry.second + "\n";
    return text;
}

void StoreLoad(const std::string &text, Store &store) {
    store.known.clear();
    size_t at = text.find('\n');
    if((at == std::string::npos) || text.compare(0, at, kSTORE_VERSION)) return;
    for(++at; at < text.size();) {
        auto end = text.find('\n', at);
        if(end == std::string::npos) end = text.size();
        const auto equals = text.find('=', at);
        if((equals != std::string::npos) && (equals < end)) store.known[text.substr(at, equals - at)] = text.substr(equals + 1, end - equals - 1);
        at = end + 1;
    }
}

Stats ProjectLods(const std::map<std::string, std::string> &odfs, std::map<std::string, std::string> &projected,
    const std::function<std::string(const std::string &)> &read, Store &store, const std::function<void(const std::string &)> &log) {
    using namespace vrv::runtime;
    Stats stats;
    // Every class as the game will see it: the projection's text over the game's.
    std::map<std::string, std::string> texts;
    for(const auto &file : odfs) texts[Lower(file.first)] = file.second;
    for(const auto &file : projected) {
        const auto name = Lower(file.first);
        if((name.size() > 4) && !name.compare(name.size() - 4, 4, ".odf")) texts[name] = file.second;
    }
    std::map<std::string, Ini> classes;
    for(const auto &file : texts) {
        try { classes.emplace(file.first.substr(0, file.first.size() - 4), ParseIni(file.second)); } catch(const std::exception &) {}
    }
    const auto inProjection = [&](const std::string &name) {
        for(const auto &key : { name, Lower(name) }) { const auto it = projected.find(key); if(it != projected.end()) return it; }
        return projected.end();
    };
    std::map<std::string, Levels> made; // lower-case mesh file -> its LOD files (none when it gets none)
    // The levels of one baked model; Base is the model's name without scale,
    // Suffix the scale the engine adds to every name it bakes ("_1.10").
    const auto makeLevels = [&](const std::string &base, const std::string &suffix) {
        const std::string meshFile = base + suffix + ".msh";
        const auto key = Lower(meshFile);
        auto found = made.find(key);
        if(found != made.end()) return found->second;
        const auto own = inProjection(meshFile);
        const size_t size = own != projected.end() ? own->second.size() : store.size(meshFile);
        // No such mesh: an ODF of a mod that is not there. Nothing to say or to keep.
        if(!size) return made.emplace(key, Levels()).first->second;
        const std::string storeKey = key + "|" + std::to_string(size);
        const auto kept = store.known.find(storeKey);
        if(kept != store.known.end()) {
            const Levels levels = LevelsFrom(kept->second);
            // A file gone from the folder: the ODF must not name it, so it is made again.
            if(levels.lod2.empty() || (store.has(levels.lod2 + suffix + ".msh") && store.has(levels.lod1 + suffix + ".msh"))) {
                if(!levels.lod2.empty()) ++stats.models;
                return made.emplace(key, levels).first->second;
            }
        }
        Levels levels;
        Mesh mesh;
        std::string why;
        const std::string bytes = own != projected.end() ? own->second : read(meshFile);
        if(bytes.empty()) why = "it could not be read";
        else if(Unfolds(bytes)) why = "it has a deploy animation, so a copy would stand folded";
        else if(Turns(bytes)) why = "its turret turns, so a still copy would aim where the hull points";
        else if(Read(bytes, mesh, why) && (Triangles(mesh) >= kMIN_TRIANGLES)) {
            const size_t full = Triangles(mesh);
            const Mesh first = Level(mesh, 1), second = Level(mesh, 2);
            const size_t one = Triangles(first), two = Triangles(second);
            if(two && (two <= full * kWORTH)) {
                const std::string name2 = base + "_vl2", name1 = base + "_vl1";
                const std::string bytes2 = Write(second, name2 + suffix);
                const std::string bytes1 = (one && (one <= full * kWORTH) && (one > two)) ? Write(first, name1 + suffix) : std::string();
                if(bytes2.empty()) why = "the coarse mesh could not be written";
                else if(!store.write(name2 + suffix + ".msh", bytes2) || (!bytes1.empty() && !store.write(name1 + suffix + ".msh", bytes1))) why = "the store refused it";
                else {
                    levels.lod2 = name2;
                    levels.lod1 = bytes1.empty() ? name2 : name1;
                    stats.lod2 += two;
                    stats.lod1 += bytes1.empty() ? two : one;
                    stats.bytes += bytes1.size() + bytes2.size();
                    stats.triangles += full;
                    ++stats.models;
                    ++stats.made;
                    float lo[3] = { 1e30f, 1e30f, 1e30f }, hi[3] = { -1e30f, -1e30f, -1e30f };
                    for(const auto &part : mesh.parts) for(const auto &v : part.vertices) for(int k = 0; k < 3; ++k) { lo[k] = std::min(lo[k], v.p[k]); hi[k] = std::max(hi[k], v.p[k]); }
                    for(int k = 0; k < 3; ++k) levels.radius = std::max(levels.radius, (hi[k] - lo[k]) * 0.5f);
                }
            } else why = "it does not get simpler";
        }
        if(levels.lod2.empty() && !why.empty()) { ++stats.refused; log(meshFile + ": " + why); }
        // A store that refused may take it next time; anything else is decided.
        if(why != "the store refused it") { store.known[storeKey] = LevelsText(levels); store.changed = true; }
        return made.emplace(key, levels).first->second;
    };
    for(const auto &file : texts) {
        const std::string name = file.first.substr(0, file.first.size() - 4);
        if(!classes.count(name)) continue;
        if(!Unquote(InheritedIniValue(classes, name, "lod1", "geometryname")).empty()) continue;
        if(!Unquote(InheritedIniValue(classes, name, "lod2", "geometryname")).empty()) continue;
        const auto geometry = Unquote(InheritedIniValue(classes, name, "gameobjectclass", "geometryname"));
        const auto dot = geometry.find_last_of('.');
        if(geometry.empty() || (dot == std::string::npos) || !SafeName(geometry, geometry.substr(dot))) continue;
        // A scaled model is baked under its scale ("ivtank00_1.10.msh"), and so are its LODs.
        const auto scaleText = Unquote(InheritedIniValue(classes, name, "gameobjectclass", "geometryscale"));
        const float scale = scaleText.empty() ? 1.0f : (float)atof(scaleText.c_str());
        if(!std::isfinite(scale) || (scale <= 0.0f) || (scale > 1000.0f)) continue;
        std::string suffix;
        if(fabsf(scale - 1.0f) > 0.000001f) { char value[32]; snprintf(value, sizeof(value), "_%.2f", scale); suffix = value; }
        const std::string base = Lower(Stem(geometry));
        const Levels levels = makeLevels(base, suffix);
        if(levels.lod2.empty()) continue;
        // The unscaled pair beside it, from the unscaled model, should the engine look for that one.
        if(!suffix.empty() && makeLevels(base, std::string()).lod2.empty()) continue;
        // Far enough that the change is not seen: by the model's size, at least 60 and 150 m.
        // A LOD does not animate: what walks keeps its legs much further out.
        // classLabel usually names a parent ODF (ivwalk -> iv_walker): the class is where the chain ends.
        const auto label = RootClass(classes, name);
        const bool walks = (label.find("walk") != std::string::npos) || (label == "person") || (label == "animal");
        const float reach = walks ? 3.0f : 1.0f;
        char distance1[32], distance2[32];
        snprintf(distance1, sizeof(distance1), "%.0f", reach * std::max(60.0f, 12.0f * levels.radius));
        snprintf(distance2, sizeof(distance2), "%.0f", reach * std::max(150.0f, 30.0f * levels.radius));
        try {
            auto lines = Lines(file.second);
            Set(lines, "lod1", "geometryname", "\"" + levels.lod1 + ".xsi\"");
            Set(lines, "lod1", "distance", distance1);
            Set(lines, "lod1", "radius", "2.0");
            Set(lines, "lod2", "geometryname", "\"" + levels.lod2 + ".xsi\"");
            Set(lines, "lod2", "distance", distance2);
            Set(lines, "lod2", "radius", "1.0");
            projected[file.first] = Join(lines);
            ++stats.odfs;
        } catch(const std::exception &) {}
    }
    return stats;
}

} }
