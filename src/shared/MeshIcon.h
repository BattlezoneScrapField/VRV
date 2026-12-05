#pragma once
// A picture of a craft or building drawn from its baked mesh, for what has no
// icon of its own (T-647): the Killfeed shows every building of every race and
// nothing is shipped, since the mesh and textures are read from the player's own
// game and packs. Pure: file bytes in, DDS bytes out, every read checked.
//
// A baked mesh (DOCB version 1), as read from the installed files: the header
// and root name, then the combined mesh and animations, none of it needed here,
// then the root name again and the node tree. A node:
//   name (u16 length with its terminator), index, a word, flags (u32 each)
//   matrix (16 floats, row vectors, its posit in the last row, to its parent)
//   u32 0, u32 planes, planes x 4 floats (the collision hull)
//   u32 vertices, vertices x 8 floats (position, normal, u v)
//   u32 surfaces, each: index, vertices, indices, first index (u32 each),
//     kMATERIAL, name, 17 floats (diffuse rgba first); meshes baked from XSI then
//     have kTEXTURE, a texture's name and two ints; kMATERIAL_END closes it,
//     where it is there at all
//   u32 indices, indices x u16
// and after it kPUSH and its children, or kEND. A list of children is nodes with
// kSIBLING between them and kEND after the last; some files stop at kEOF instead.

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <functional>
#include <map>
#include <string>
#include <vector>

#include "CrosshairSize.h"

namespace vrv { namespace meshicon {

constexpr uint32_t kPUSH = 0xf74c51eeu, kEND = 0xa93eb864u, kSIBLING = 0xb8990880u, kEOF = 0xe3bb47f1u;
constexpr uint32_t kMATERIAL = 0x9709513eu, kMATERIAL_END = 0x9709513fu, kTEXTURE = 0x7951fc0bu;
// As big as the game's own icons, drawn at twice that and shrunk.
constexpr int kSIDE = 64, kSUPER = 2;
// A texture's mip this big is plenty for a picture of 64 pixels.
constexpr int kTEXTURE_SIDE = 128;
constexpr size_t kMAX_CORNERS = 3 * 100000;
constexpr int kMAX_NODES = 4096, kMAX_DEPTH = 64;
constexpr uint32_t kMAX_PLANES = 1u << 20;
// From the front, a little to the side and above.
constexpr float kYAW = 25.f, kPITCH = 18.f;
// Lit only by this, Scion and Cerberi hulls are near black on a dark row: what is
// darker on average than kBRIGHT is lifted towards it, by kMAX_LIFT at most.
constexpr float kBRIGHT = 105.f, kMAX_LIFT = 3.5f;

struct Corner { float x, y, z, nx, ny, nz, u, v; };
struct Surface {
    size_t first = 0, count = 0;  // corners
    std::string material, texture;
    float diffuse[3] = { 0.6f, 0.6f, 0.6f };
};
struct Mesh {
    std::vector<Corner> corners;
    std::vector<Surface> surfaces;
};

class Reader {
public:
    Reader(const std::string &bytes, size_t start) : data_((const uint8_t *)bytes.data()), size_(bytes.size()), at_(start) {}
    bool ok = true;
    size_t At() const { return at_; }
    bool Has(size_t n) const { return ok && at_ <= size_ && n <= size_ - at_; }
    const uint8_t *Take(size_t n) {
        if (!Has(n)) { ok = false; return nullptr; }
        const uint8_t *p = data_ + at_;
        at_ += n;
        return p;
    }
    uint32_t U32() {
        const uint8_t *p = Take(4);
        uint32_t v = 0;
        if (p) memcpy(&v, p, 4);
        return v;
    }
    uint32_t Peek() {
        uint32_t v = 0;
        if (Has(4)) memcpy(&v, data_ + at_, 4);
        return v;
    }
    void Back4() { at_ -= 4; }
    std::string Text() {
        const uint8_t *p = Take(2);
        if (!p) return std::string();
        uint16_t n = 0;
        memcpy(&n, p, 2);
        if (n == 0) return std::string();
        const uint8_t *s = Take(n);
        return s ? std::string((const char *)s, n - 1u) : std::string();
    }
private:
    const uint8_t *data_;
    size_t size_, at_;
};

inline std::string Lower(std::string text) {
    for (char &c : text) if (c >= 'A' && c <= 'Z') c = (char)(c - 'A' + 'a');
    return text;
}

// Not part of what the craft looks like: effects, shadows, lower detail, the
// collision shape (some files spell it "collsion"), and on Scion buildings a floating sign.
inline bool Hidden(const std::string &lowerName) {
    for (const char *word : { "flame", "glow", "muzzle", "shadow", "lod", "colli", "collsion", "activationtext" })
        if (lowerName.find(word) != std::string::npos) return true;
    return false;
}

struct Parsed {
    Mesh mesh;
    int nodes = 0;
    bool pad = false;
    // One node's surfaces, with its box, to find the ground plates.
    struct Piece { size_t firstSurface, surfaces; float lo[3], hi[3]; };
    std::vector<Piece> pieces;
};

inline void Multiply(const float *a, const float *b, float *out) {
    for (int i = 0; i < 4; ++i)
        for (int j = 0; j < 4; ++j)
            out[i * 4 + j] = a[i * 4] * b[j] + a[i * 4 + 1] * b[4 + j] + a[i * 4 + 2] * b[8 + j] + a[i * 4 + 3] * b[12 + j];
}

inline bool ReadList(Reader &r, const float *parent, bool hidden, int depth, Parsed &out);

inline bool ReadNode(Reader &r, const float *parent, bool hidden, int depth, Parsed &out) {
    if (depth > kMAX_DEPTH || ++out.nodes > kMAX_NODES) return false;
    const std::string name = Lower(r.Text());
    r.U32(); r.U32(); r.U32();
    const uint8_t *matrix = r.Take(64);
    if (!matrix) return false;
    float local[16], world[16];
    memcpy(local, matrix, 64);
    for (float v : local) if (!std::isfinite(v)) return false;
    Multiply(local, parent, world);
    r.U32();
    const uint32_t planes = r.U32();
    if (planes > kMAX_PLANES || !r.Take((size_t)planes * 16)) return false;
    const uint32_t vertices = r.U32();
    const uint8_t *verts = vertices ? r.Take((size_t)vertices * 32) : nullptr;
    if (!r.ok) return false;
    const uint32_t surfaces = r.U32();
    if (surfaces > 4096) return false;
    struct Record { uint32_t count, first; Surface surface; };
    std::vector<Record> records;
    for (uint32_t i = 0; i < surfaces; ++i) {
        Record record;
        r.U32();
        r.U32();
        record.count = r.U32();
        record.first = r.U32();
        if (r.U32() != kMATERIAL) return false;
        record.surface.material = Lower(r.Text());
        const uint8_t *floats = r.Take(17 * 4);
        if (!floats) return false;
        memcpy(record.surface.diffuse, floats, 12);
        const uint32_t next = r.Peek();
        if (next == kTEXTURE) {
            r.U32();
            record.surface.texture = Lower(r.Text());
            r.U32();
            r.U32();
        }
        if (r.Peek() == kMATERIAL_END) r.U32();
        if (!r.ok) return false;
        records.push_back(record);
    }
    const uint32_t total = r.U32();
    const uint8_t *indices = total ? r.Take((size_t)total * 2) : nullptr;
    if (!r.ok) return false;
    const bool gone = hidden || Hidden(name);
    // "terrain" is the ground pad under a building and the root of what stands on it.
    const bool pad = name.find("terrain") != std::string::npos;
    out.pad = out.pad || pad;
    if (!gone && !pad && verts && indices) {
        Parsed::Piece piece{ out.mesh.surfaces.size(), 0, { 1e30f, 1e30f, 1e30f }, { -1e30f, -1e30f, -1e30f } };
        for (Record &record : records) {
            if (record.count > total || record.first > total - record.count) return false;
            record.surface.first = out.mesh.corners.size();
            const uint32_t usable = record.count - record.count % 3;
            if (out.mesh.corners.size() + usable > kMAX_CORNERS) return false;
            for (uint32_t i = 0; i < usable; ++i) {
                uint16_t index = 0;
                memcpy(&index, indices + 2 * (size_t)(record.first + i), 2);
                if (index >= vertices) return false;
                float v[8];
                memcpy(v, verts + 32 * (size_t)index, 32);
                Corner c;
                c.x = v[0] * world[0] + v[1] * world[4] + v[2] * world[8] + world[12];
                c.y = v[0] * world[1] + v[1] * world[5] + v[2] * world[9] + world[13];
                c.z = v[0] * world[2] + v[1] * world[6] + v[2] * world[10] + world[14];
                c.nx = v[3] * world[0] + v[4] * world[4] + v[5] * world[8];
                c.ny = v[3] * world[1] + v[4] * world[5] + v[5] * world[9];
                c.nz = v[3] * world[2] + v[4] * world[6] + v[5] * world[10];
                c.u = v[6];
                c.v = v[7];
                if (!std::isfinite(c.x) || !std::isfinite(c.y) || !std::isfinite(c.z)) return false;
                const float p[3] = { c.x, c.y, c.z };
                for (int k = 0; k < 3; ++k) { piece.lo[k] = (std::min)(piece.lo[k], p[k]); piece.hi[k] = (std::max)(piece.hi[k], p[k]); }
                out.mesh.corners.push_back(c);
            }
            record.surface.count = usable;
            // A hologram glows through itself in the game; solid, it is a block.
            if (usable && record.surface.material.find("holo") == std::string::npos) { out.mesh.surfaces.push_back(record.surface); ++piece.surfaces; }
        }
        if (piece.surfaces) out.pieces.push_back(piece);
    }
    const uint32_t after = r.U32();
    if (!r.ok) return false;
    if (after == kPUSH) return ReadList(r, world, gone, depth + 1, out);
    if (after == kEND) return true;
    if (after == kEOF) { r.Back4(); return true; }
    return false;
}

inline bool ReadList(Reader &r, const float *parent, bool hidden, int depth, Parsed &out) {
    for (;;) {
        if (!ReadNode(r, parent, hidden, depth, out)) return false;
        const uint32_t next = r.U32();
        if (!r.ok) return false;
        if (next == kSIBLING) continue;
        if (next == kEND) return true;
        if (next == kEOF) { r.Back4(); return true; }
        return false;
    }
}

// Flat plates that reach most of the way across the model are ground, not the
// building, and so is a floor under the ground of what stands on a pad: without
// them it fills the picture. Unless that is all there is.
inline void DropGroundPlates(Parsed &parsed) {
    float lo[3] = { 1e30f, 1e30f, 1e30f }, hi[3] = { -1e30f, -1e30f, -1e30f };
    for (const auto &piece : parsed.pieces)
        for (int k = 0; k < 3; ++k) { lo[k] = (std::min)(lo[k], piece.lo[k]); hi[k] = (std::max)(hi[k], piece.hi[k]); }
    const float wide = (std::max)(hi[0] - lo[0], hi[2] - lo[2]);
    std::vector<char> plate(parsed.mesh.surfaces.size(), 0);
    bool anyLeft = false, anyPlate = false;
    for (const auto &piece : parsed.pieces) {
        const float across = (std::max)(piece.hi[0] - piece.lo[0], piece.hi[2] - piece.lo[2]);
        const bool flat = (piece.hi[1] - piece.lo[1] < 0.03f * across && across > 0.6f * wide) || (parsed.pad && piece.hi[1] <= 0.f);
        if (flat) anyPlate = true; else anyLeft = true;
        if (flat) for (size_t i = 0; i < piece.surfaces; ++i) plate[piece.firstSurface + i] = 1;
    }
    if (!anyPlate || !anyLeft) return;
    std::vector<Surface> kept;
    for (size_t i = 0; i < parsed.mesh.surfaces.size(); ++i) if (!plate[i]) kept.push_back(parsed.mesh.surfaces[i]);
    parsed.mesh.surfaces.swap(kept);
}

// False for anything this reader does not understand; never reads out of bounds.
inline bool Read(const std::string &bytes, Mesh &out) {
    out = Mesh();
    if (bytes.size() < 54 || memcmp(bytes.data(), "DOCB", 4)) return false;
    uint32_t version = 0, layout = 0;
    memcpy(&version, bytes.data() + 4, 4);
    memcpy(&layout, bytes.data() + 8, 4);
    if (version != 1 || layout != 1) return false;
    uint16_t length = 0;
    memcpy(&length, bytes.data() + 52, 2);
    if (!length || length > 256 || bytes.size() < 54u + length) return false;
    const std::string key = bytes.substr(52, 2u + length);
    size_t at = bytes.find(key, 54u + length);
    for (int tries = 0; tries < 32 && at != std::string::npos; ++tries, at = bytes.find(key, at + 1)) {
        Parsed parsed;
        Reader r(bytes, at);
        const float identity[16] = { 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1 };
        if (!ReadList(r, identity, false, 0, parsed) || parsed.mesh.surfaces.empty()) continue;
        DropGroundPlates(parsed);
        out = std::move(parsed.mesh);
        return true;
    }
    return false;
}

// The picture. `textures`: one picture per surface, empty for its diffuse colour.
inline crosshair::Picture DrawReferenced(const Mesh &mesh, const std::vector<const crosshair::Picture *> &textures) {
    constexpr float kDEG = 3.14159265f / 180.f;
    const float cy = cosf(kYAW * kDEG), sy = sinf(kYAW * kDEG), cp = cosf(kPITCH * kDEG), sp = sinf(kPITCH * kDEG);
    const auto view = [&](float x, float y, float z, float *o) {
        const float rx = cy * x + sy * z, rz = -sy * x + cy * z;
        o[0] = rx;
        o[1] = cp * y + sp * rz;
        o[2] = -sp * y + cp * rz;
    };
    float lo[2] = { 1e30f, 1e30f }, hi[2] = { -1e30f, -1e30f };
    for (const Surface &s : mesh.surfaces)
        for (size_t i = s.first; i < s.first + s.count; ++i) {
            float o[3];
            view(mesh.corners[i].x, mesh.corners[i].y, mesh.corners[i].z, o);
            for (int k = 0; k < 2; ++k) { lo[k] = (std::min)(lo[k], o[k]); hi[k] = (std::max)(hi[k], o[k]); }
        }
    crosshair::Picture out;
    out.w = out.h = kSIDE;
    out.srgb = true;
    out.rgba.assign((size_t)kSIDE * kSIDE * 4, 0);
    const float span = (std::max)(hi[0] - lo[0], hi[1] - lo[1]);
    if (!(span > 1e-4f)) return out;
    const int side = kSIDE * kSUPER;
    const float scale = ((float)side - 2.f * kSUPER) / span, midX = (hi[0] + lo[0]) / 2, midY = (hi[1] + lo[1]) / 2;
    std::vector<float> depth((size_t)side * side, -1e30f);
    std::vector<uint8_t> colour((size_t)side * side * 4, 0);
    const float length = sqrtf(0.35f * 0.35f + 0.65f * 0.65f + 0.67f * 0.67f);
    const float lx = -0.35f / length, ly = 0.65f / length, lz = 0.67f / length;
    for (size_t sn = 0; sn < mesh.surfaces.size(); ++sn) {
        const Surface &s = mesh.surfaces[sn];
        const crosshair::Picture *texture = sn < textures.size() ? textures[sn] : nullptr;
        for (size_t t = 0; t + 2 < s.count; t += 3) {
            const Corner *c = &mesh.corners[s.first + t];
            float p[3][3], n[3][3];
            for (int k = 0; k < 3; ++k) {
                view(c[k].x, c[k].y, c[k].z, p[k]);
                view(c[k].nx, c[k].ny, c[k].nz, n[k]);
                p[k][0] = (p[k][0] - midX) * scale + side / 2.f;
                p[k][1] = side / 2.f - (p[k][1] - midY) * scale;
            }
            const float d = (p[1][0] - p[0][0]) * (p[2][1] - p[0][1]) - (p[2][0] - p[0][0]) * (p[1][1] - p[0][1]);
            if (fabsf(d) < 1e-6f) continue;
            const int minX = (std::max)((int)floorf((std::min)({ p[0][0], p[1][0], p[2][0] })), 0);
            const int maxX = (std::min)((int)ceilf((std::max)({ p[0][0], p[1][0], p[2][0] })), side - 1);
            const int minY = (std::max)((int)floorf((std::min)({ p[0][1], p[1][1], p[2][1] })), 0);
            const int maxY = (std::min)((int)ceilf((std::max)({ p[0][1], p[1][1], p[2][1] })), side - 1);
            for (int y = minY; y <= maxY; ++y)
                for (int x = minX; x <= maxX; ++x) {
                    const float px = x + 0.5f, py = y + 0.5f;
                    const float a = ((p[1][0] - px) * (p[2][1] - py) - (p[2][0] - px) * (p[1][1] - py)) / d;
                    const float b = ((p[2][0] - px) * (p[0][1] - py) - (p[0][0] - px) * (p[2][1] - py)) / d;
                    const float e = 1.f - a - b;
                    if (a < 0.f || b < 0.f || e < 0.f) continue;
                    const float z = a * p[0][2] + b * p[1][2] + e * p[2][2];
                    float &deep = depth[(size_t)y * side + x];
                    if (z <= deep) continue;
                    deep = z;
                    const float nx = a * n[0][0] + b * n[1][0] + e * n[2][0], ny = a * n[0][1] + b * n[1][1] + e * n[2][1], nz = a * n[0][2] + b * n[1][2] + e * n[2][2];
                    const float nl = sqrtf(nx * nx + ny * ny + nz * nz);
                    const float lit = nl > 1e-6f ? 0.42f + 0.58f * fabsf(nx * lx + ny * ly + nz * lz) / nl : 0.7f;
                    float rgb[3];
                    if (texture) {
                        const float u = a * c[0].u + b * c[1].u + e * c[2].u, v = a * c[0].v + b * c[1].v + e * c[2].v;
                        const float fu = u - floorf(u), fv = v - floorf(v);
                        const int tx = (std::min)((int)(fu * texture->w), texture->w - 1), ty = (std::min)((int)(fv * texture->h), texture->h - 1);
                        const uint8_t *q = &texture->rgba[((size_t)ty * texture->w + tx) * 4];
                        for (int k = 0; k < 3; ++k) rgb[k] = q[k] / 255.f;
                    } else {
                        for (int k = 0; k < 3; ++k) rgb[k] = s.diffuse[k];
                    }
                    uint8_t *o = &colour[((size_t)y * side + x) * 4];
                    for (int k = 0; k < 3; ++k) o[k] = (uint8_t)((std::min)(rgb[k] * lit, 1.f) * 255.f + 0.5f);
                    o[3] = 255;
                }
        }
    }
    double total = 0;
    size_t lit = 0;
    for (size_t i = 0; i < colour.size(); i += 4)
        if (colour[i + 3]) { total += 0.3 * colour[i] + 0.59 * colour[i + 1] + 0.11 * colour[i + 2]; ++lit; }
    if (lit && total > 0) {
        const float lift = (float)(std::min)((std::max)(kBRIGHT * lit / total, 1.0), (double)kMAX_LIFT);
        for (size_t i = 0; i < colour.size(); i += 4)
            for (int k = 0; k < 3; ++k) colour[i + k] = (uint8_t)(std::min)(colour[i + k] * lift + 0.5f, 255.f);
    }
    // Shrink: what covers a pixel, its coverage the alpha.
    for (int y = 0; y < kSIDE; ++y)
        for (int x = 0; x < kSIDE; ++x) {
            int sum[3] = {}, covered = 0;
            for (int j = 0; j < kSUPER; ++j)
                for (int i = 0; i < kSUPER; ++i) {
                    const uint8_t *q = &colour[(((size_t)y * kSUPER + j) * side + x * kSUPER + i) * 4];
                    if (!q[3]) continue;
                    ++covered;
                    for (int k = 0; k < 3; ++k) sum[k] += q[k];
                }
            if (!covered) continue;
            uint8_t *o = &out.rgba[((size_t)y * kSIDE + x) * 4];
            for (int k = 0; k < 3; ++k) o[k] = (uint8_t)(sum[k] / covered);
            o[3] = (uint8_t)(255 * covered / (kSUPER * kSUPER));
        }
    return out;
}

inline crosshair::Picture Draw(const Mesh &mesh, const std::vector<crosshair::Picture> &textures) {
    std::vector<const crosshair::Picture *> references;
    references.reserve(textures.size());
    for (const auto &texture : textures) references.push_back(texture.rgba.empty() ? nullptr : &texture);
    return DrawReferenced(mesh, references);
}

// DX10 R8G8B8A8_UNORM_SRGB with a full mip chain, as the game's own icons have.
inline std::string Dds(const crosshair::Picture &p) {
    int levels = 1;
    for (int side = (std::max)(p.w, p.h); side > 1; side /= 2) ++levels;
    std::string bytes(148, '\0');
    const auto put = [&](size_t at, uint32_t value) { memcpy(&bytes[at], &value, 4); };
    memcpy(&bytes[0], "DDS ", 4);
    put(4, 124);
    put(8, 0x0002100F); // caps, height, width, pitch, pixel format, mip count
    put(12, (uint32_t)p.h);
    put(16, (uint32_t)p.w);
    put(20, (uint32_t)p.w * 4);
    put(28, (uint32_t)levels);
    put(76, 32);
    put(80, 4); // FourCC
    memcpy(&bytes[84], "DX10", 4);
    put(108, 0x401008); // texture, complex, mipmap
    put(128, 29); // DXGI_FORMAT_R8G8B8A8_UNORM_SRGB
    put(132, 3); // 2D
    put(140, 1); // one image
    std::vector<uint8_t> level = p.rgba;
    int w = p.w, h = p.h;
    for (int n = 0; n < levels; ++n) {
        bytes.append((const char *)level.data(), level.size());
        if (n + 1 == levels) break;
        const int nw = (std::max)(w / 2, 1), nh = (std::max)(h / 2, 1);
        std::vector<uint8_t> next((size_t)nw * nh * 4, 0);
        for (int y = 0; y < nh; ++y)
            for (int x = 0; x < nw; ++x) {
                int sum[3] = {}, alpha = 0, parts = 0;
                for (int j = 0; j < (h > 1 ? 2 : 1); ++j)
                    for (int i = 0; i < (w > 1 ? 2 : 1); ++i) {
                        const uint8_t *q = &level[(((size_t)y * 2 + j) * w + (size_t)x * 2 + i) * 4];
                        ++parts;
                        alpha += q[3];
                        for (int k = 0; k < 3; ++k) sum[k] += q[k] * q[3];
                    }
                uint8_t *o = &next[((size_t)y * nw + x) * 4];
                if (alpha) for (int k = 0; k < 3; ++k) o[k] = (uint8_t)(sum[k] / alpha);
                o[3] = (uint8_t)(alpha / parts);
            }
        level.swap(next);
        w = nw;
        h = nh;
    }
    return bytes;
}

// [texture] diffuse = name, of a .material file.
inline std::string MaterialTexture(const std::string &text) {
    bool inside = false;
    size_t at = 0;
    while (at < text.size()) {
        size_t end = text.find('\n', at);
        if (end == std::string::npos) end = text.size();
        std::string line = Lower(text.substr(at, end - at));
        at = end + 1;
        while (!line.empty() && (line.back() == '\r' || line.back() == ' ' || line.back() == '\t')) line.pop_back();
        const size_t first = line.find_first_not_of(" \t");
        if (first == std::string::npos) continue;
        line = line.substr(first);
        if (line[0] == '[') { inside = line == "[texture]"; continue; }
        if (!inside || line.compare(0, 7, "diffuse")) continue;
        const size_t equals = line.find('=');
        if (equals == std::string::npos) continue;
        const size_t value = line.find_first_not_of(" \t\"", equals + 1);
        if (value == std::string::npos) continue;
        const size_t stop = line.find_first_of(" \t\"", value);
        return line.substr(value, stop == std::string::npos ? std::string::npos : stop - value);
    }
    return std::string();
}

inline std::string Stem(std::string name) {
    const size_t dot = name.find_last_of('.');
    if (dot != std::string::npos) name.resize(dot);
    return name;
}

// A .dds of the mesh's picture; `read` gives a file's bytes, empty when there is none.
inline bool Make(const std::string &meshBytes, const std::function<std::string(const std::string &)> &read, std::string &dds) {
    Mesh mesh;
    if (!Read(meshBytes, mesh)) return false;
    std::map<std::string, std::string> materials;
    std::map<std::string, crosshair::Picture> loaded;
    std::vector<const crosshair::Picture *> textures(mesh.surfaces.size(), nullptr);
    for (size_t i = 0; i < mesh.surfaces.size(); ++i) {
        const Surface &s = mesh.surfaces[i];
        std::string name;
        if (!s.material.empty()) {
            auto material = materials.try_emplace(s.material);
            if (material.second) material.first->second = MaterialTexture(read(s.material));
            name = material.first->second;
        }
        if (name.empty()) name = s.texture;
        if (name.empty()) continue;
        const std::string stem = Stem(Lower(name));
        auto found = loaded.find(stem);
        if (found == loaded.end()) {
            crosshair::Picture picture;
            if (!crosshair::DecodeDds(read(stem + ".dds"), picture, kTEXTURE_SIDE)) picture = crosshair::Picture();
            found = loaded.emplace(stem, std::move(picture)).first;
        }
        if (!found->second.rgba.empty()) textures[i] = &found->second;
    }
    dds = Dds(DrawReferenced(mesh, textures));
    return true;
}

} } // namespace vrv::meshicon
