#pragma once
// The surface a model shows, for rays (T-829, T-830, T-831): where a bullet
// hole goes.
//
// The engine explodes a round where it meets the target's collision: a craft
// collides as a sphere (GBD ODF.md: boxCollide is false for craft, measured
// in T-830: blasts 5.2 m from an ivtank's centre, in the air before its
// nose), a building as its collision mesh, which stands off the drawn walls.
// A hole put at the blast hangs in the air. This reads the baked mesh's node
// tree into triangles in model space, the way the model is drawn at rest, and
// casts a ray through them: the hole goes where the round would have met the
// drawn surface, or nowhere.
//
// The node tree is the one MeshIcon.h reads (its Reader, names and words). A
// node also carries a count of vertex colours and that many 4-byte colours
// after it (T-690; MeshIcon does not read those files). Nodes the model does
// not show are left out: by name (effects, shadows, lower detail, the
// collision shape, all below them) and by the node's render flags (its third
// word; bit 0x400 is set on the hidden terrain stamp of every building,
// flames, dummies and the collision: 0x650400, 0x650500, measured on all 3001
// stock nodes, T-831). A building's drawn ground pad is a "terrain" node
// without that bit; it is kept and marked, since rounds land on it.
//
// What moves is kept but marked moving, as a hole there would float: a node
// the engine turns to aim (turret, barrel) and all below it, and every node
// one of the model's own animations moves (T-831: ivscout's struts, wings and
// nozzle swing 45-100 degrees in "neutral", ivtank's wings, tips and nozzles
// 20-28). The animations come before the node tree (layout measured on
// fvscout_skel.msh): a 16-bit length, the name, a zero, f32 0, f32 frames,
// f32 last frame, u32 poses (the tree's node count), poses x 36 bytes (f32
// time, u32 flags, quaternion w x y z, position x y z), u32 tracks, per track
// u32 node (tree order), f32 frames, u32 keys and keys x 36 bytes. A track
// moves its node when its keys differ or hold it off the tree's pose (the
// improved ISDF pack's ibrecy00 "loop" holds mainbody still at its tree pose
// in 120 keys). An animated
// node without geometry under it is a bone: the mesh is skinned (Scion's
// *_skel bodies follow jnt_* bones 10-24 degrees), its skin weights are not
// read here, so no part of it is known to stay put. "deploy" is the unfolding
// of a deployable: the rest pose is the folded one (T-690), the shape holds
// only while folded.
//
// T-843: the engine draws a built extractor (and every building whose model
// unfolds) and a deployed craft at the deploy animation's last frame: fbext00's
// body stands at z 0.5..8.3, folded at -15.5..-7.7; ibscav01's spin rod rises
// to y 11.5, folded it lies 15 m under the ground (its collision box is the
// deployed pose's). So a model that unfolds also gets a deployed shape: every
// node the deploy track moves takes the pose of its key on the last frame (a
// key after it wraps back to frame 0 and is ignored), the turn rows straight
// from the key's quaternion, missing parts from the animation's own rest pose.
// A node without a key on that frame is unknown there (moving); a bone deploy
// moves bends a skin, so such a model has no deployed shape.
#include "MeshIcon.h"
#include "MeshSkin.h"

#include <cmath>
#include <cstdint>
#include <cstring>
#include <memory>
#include <string>
#include <vector>

namespace vrv { namespace meshsurface {

struct Triangle {
    float a[3], e1[3], e2[3]; // a corner and the two edges from it
    bool moving = false;
    bool pad = false; // a building's drawn ground pad
};
struct BvhNode {
    float lo[3] = { 0, 0, 0 }, hi[3] = { 0, 0, 0 };
    int left = -1, right = -1;
    uint32_t first = 0, count = 0; // count > 0: leaf [first..first+count) in bvhOrder; count == 0: internal (left, right)
};
struct Shape {
    std::vector<Triangle> triangles;
    std::vector<BvhNode> bvh;
    std::vector<uint32_t> bvhOrder;
    std::vector<uint32_t> padIndices;
    float lo[3] = { 0, 0, 0 }, hi[3] = { 0, 0, 0 };
    float radius = 0; // of the box, from the model's origin
    // A deploy animation: the rest pose is the folded one (T-690), so the
    // shape is right only while the object is not deployed.
    bool unfolds = false;
    bool pads = false;    // some triangles are a drawn ground pad
    bool padMovedOnDeploy = false; // a pad node (or its ancestor) moves on deploy or animation
    bool skinned = false; // bones move: nothing is known to stay put
    int nodes = 0, animated = 0, animations = 0;
    // T-843: the model unfolded, at its deploy animation's last frame; null
    // when it does not unfold or that pose is not known. posed: the nodes
    // deploy puts somewhere else (in the deployed shape).
    std::shared_ptr<const Shape> deployed;
    int posed = 0;
    // T-852: optional live skin binding, prepared by the host from this same
    // file (MeshSkinSurface.h); the tree root's own matrix for it.
    std::shared_ptr<const meshskin::Model> skin;
    float skinScale = 1;
    float root[16] = { 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1 };
};
struct Hit {
    float t = 0;
    float normal[3] = { 0, 1, 0 }; // facing the ray's origin
    bool moving = false;
    bool pad = false;
    int triangle=-1;
    float u=0,v=0,side=1;
};

constexpr size_t kMAX_TRIANGLES = 200000;
constexpr uint32_t kNOT_DRAWN = 0x400;

inline bool Moves(const std::string &lowerName) {
    return lowerName.find("turret") != std::string::npos || lowerName.find("barrel") != std::string::npos;
}

namespace detail {
using meshicon::Reader;
struct Node {
    uint32_t first = 0, last = 0; // its own triangles
    int end = 0;                  // past its subtree, in tree order
    uint32_t vertices = 0;
    bool hardpoint = false;
    float local[16] = {}; // its pose in its parent, as the tree draws it at rest
};
// T-843: poses that replace the tree's own, by node (tree order); 16 floats each.
struct Override {
    std::vector<char> set;
    std::vector<float> local;
};
using RigidSamples = std::vector<meshskin::Vertex>;
inline bool ReadList(Reader &r, const float *parent, bool hidden, bool moving, int depth, Shape &out,
    std::vector<Node> &nodes, const Override *posed, RigidSamples *samples = nullptr);
inline bool ReadNode(Reader &r, const float *parent, bool hidden, bool moving, int depth, Shape &out,
    std::vector<Node> &nodes, const Override *posed, RigidSamples *samples) {
    if(depth > meshicon::kMAX_DEPTH || nodes.size() >= (size_t)meshicon::kMAX_NODES) return false;
    const size_t index = nodes.size();
    nodes.emplace_back();
    const std::string name = meshicon::Lower(r.Text());
    r.U32(); r.U32();
    const uint32_t flags = r.U32();
    const uint8_t *matrix = r.Take(64);
    if(!matrix) return false;
    float local[16], world[16];
    memcpy(local, matrix, 64);
    for(float v : local) if(!std::isfinite(v)) return false;
    memcpy(nodes[index].local, local, 64);
    if(posed && index < posed->set.size() && posed->set[index]) memcpy(local, &posed->local[index * 16], 64);
    meshicon::Multiply(local, parent, world);
    const uint32_t colours = r.U32();
    if(colours > (1u << 20) || (colours && !r.Take((size_t)colours * 4))) return false;
    const uint32_t planes = r.U32();
    if(planes > meshicon::kMAX_PLANES || !r.Take((size_t)planes * 16)) return false;
    const uint32_t vertices = r.U32();
    if(vertices > (1u << 20)) return false;
    const uint8_t *verts = vertices ? r.Take((size_t)vertices * 32) : nullptr;
    if(!r.ok) return false;
    const uint32_t surfaces = r.U32();
    if(surfaces > 4096) return false;
    struct Record { uint32_t count, first; bool shown; };
    std::vector<Record> records;
    for(uint32_t i = 0; i < surfaces; ++i) {
        Record record;
        r.U32();
        r.U32();
        record.count = r.U32();
        record.first = r.U32();
        if(r.U32() != meshicon::kMATERIAL) return false;
        const std::string material = meshicon::Lower(r.Text());
        if(!r.Take(17 * 4)) return false;
        if(r.Peek() == meshicon::kTEXTURE) { r.U32(); r.Text(); r.U32(); r.U32(); }
        if(r.Peek() == meshicon::kMATERIAL_END) r.U32();
        if(!r.ok) return false;
        // A hologram is light, nothing a round could leave a hole in.
        record.shown = material.find("holo") == std::string::npos;
        records.push_back(record);
    }
    const uint32_t total = r.U32();
    const uint8_t *indices = total ? r.Take((size_t)total * 2) : nullptr;
    if(!r.ok) return false;
    const bool gone = hidden || meshicon::Hidden(name);
    const bool turns = moving || Moves(name);
    const bool pad = name.find("terrain") != std::string::npos;
    nodes[index].vertices = vertices;
    nodes[index].hardpoint = name.compare(0, 3, "hp_") == 0;
    nodes[index].first = nodes[index].last = (uint32_t)out.triangles.size();
    if(!gone && !(flags & kNOT_DRAWN) && verts && indices) {
        std::vector<bool> sampled(samples ? vertices : 0);
        for(const Record &record : records) {
            if(record.count > total || record.first > total - record.count) return false;
            if(!record.shown) continue;
            for(uint32_t i = 0; i + 2 < record.count; i += 3) {
                float corner[3][3];
                for(int k = 0; k < 3; ++k) {
                    uint16_t vertex = 0;
                    memcpy(&vertex, indices + 2 * (size_t)(record.first + i + k), 2);
                    if(vertex >= vertices) return false;
                    float v[3];
                    memcpy(v, verts + 32 * (size_t)vertex, 12);
                    for(int j = 0; j < 3; ++j) corner[k][j] = v[0] * world[j] + v[1] * world[4 + j] + v[2] * world[8 + j] + world[12 + j];
                    for(float c : corner[k]) if(!std::isfinite(c)) return false;
                    if(samples && !sampled[vertex]) {
                        sampled[vertex] = true;
                        samples->push_back({{corner[k][0], corner[k][1], corner[k][2]},
                            {{1.0f, static_cast<unsigned>(index), {v[0], v[1], v[2]}}}});
                    }
                }
                if(out.triangles.size() >= kMAX_TRIANGLES) return false;
                Triangle t;
                for(int j = 0; j < 3; ++j) {
                    t.a[j] = corner[0][j]; t.e1[j] = corner[1][j] - corner[0][j]; t.e2[j] = corner[2][j] - corner[0][j];
                }
                t.moving = turns;
                t.pad = pad;
                out.triangles.push_back(t);
                out.pads = out.pads || pad;
                for(int k = 0; k < 3; ++k)
                    for(int j = 0; j < 3; ++j) {
                        out.lo[j] = (std::min)(out.lo[j], corner[k][j]);
                        out.hi[j] = (std::max)(out.hi[j], corner[k][j]);
                    }
            }
        }
        nodes[index].last = (uint32_t)out.triangles.size();
    }
    const uint32_t after = r.U32();
    if(!r.ok) return false;
    bool ok = true;
    if(after == meshicon::kPUSH) ok = ReadList(r, world, gone, turns, depth + 1, out, nodes, posed, samples);
    else if(after == meshicon::kEOF) r.Back4();
    else if(after != meshicon::kEND) return false;
    nodes[index].end = (int)nodes.size();
    return ok;
}
inline bool ReadList(Reader &r, const float *parent, bool hidden, bool moving, int depth, Shape &out,
    std::vector<Node> &nodes, const Override *posed, RigidSamples *samples) {
    for(;;) {
        if(!ReadNode(r, parent, hidden, moving, depth, out, nodes, posed, samples)) return false;
        const uint32_t next = r.U32();
        if(!r.ok) return false;
        if(next == meshicon::kSIBLING) continue;
        if(next == meshicon::kEND) return true;
        if(next == meshicon::kEOF) { r.Back4(); return true; }
        return false;
    }
}
inline uint32_t U32At(const std::string &b, size_t at) { uint32_t v; memcpy(&v, b.data() + at, 4); return v; }
inline float F32At(const std::string &b, size_t at) { float v; memcpy(&v, b.data() + at, 4); return v; }
// A pose record (f32 time, u32 flags, quaternion w x y z, position x y z):
// flag 2 carries the turn, flag 1 the place, the rest comes from the
// animation's rest pose (CLAUDE.md, .msh layout).
struct Pose { float turn[9]; float place[3]; };
inline Pose PoseAt(const std::string &b, size_t at, const Pose *rest) {
    Pose pose = rest ? *rest : Pose{ { 1, 0, 0, 0, 1, 0, 0, 0, 1 }, { 0, 0, 0 } };
    const uint32_t flags = U32At(b, at + 4);
    if(!rest || (flags & 2)) {
        float w = F32At(b, at + 8), x = F32At(b, at + 12), y = F32At(b, at + 16), z = F32At(b, at + 20);
        const float size = std::sqrt(w * w + x * x + y * y + z * z);
        if(size > 1e-6f && std::isfinite(size)) {
            w /= size; x /= size; y /= size; z /= size;
            const float m[9] = { 1 - 2 * (y * y + z * z), 2 * (x * y - w * z), 2 * (x * z + w * y),
                                 2 * (x * y + w * z), 1 - 2 * (x * x + z * z), 2 * (y * z - w * x),
                                 2 * (x * z - w * y), 2 * (y * z + w * x), 1 - 2 * (x * x + y * y) };
            memcpy(pose.turn, m, sizeof(m));
        }
    }
    if(!rest || (flags & 1))
        for(int j = 0; j < 3; ++j) pose.place[j] = F32At(b, at + 24 + 4 * (size_t)j);
    return pose;
}
// Apart by more than about half a degree or a centimetre. The turn is taken
// both ways round (the quaternion's matrix and its transpose), so a track
// that holds the tree's own pose in either convention stays still.
inline bool Apart(const float *a, const float *b, bool transposed) {
    for(int r = 0; r < 3; ++r)
        for(int c = 0; c < 3; ++c)
            if(std::fabs(a[r * 3 + c] - (transposed ? b[c * 3 + r] : b[r * 3 + c])) > .01f) return true;
    return false;
}
inline bool Moved(const Pose &a, const Pose &b) {
    if(Apart(a.turn, b.turn, false)) return true;
    for(int j = 0; j < 3; ++j) if(std::fabs(a.place[j] - b.place[j]) > .01f) return true;
    return false;
}
inline bool OffTree(const Pose &a, const float *local, float place = .01f) {
    const float tree[9] = { local[0], local[1], local[2], local[4], local[5], local[6], local[8], local[9], local[10] };
    if(Apart(a.turn, tree, false) && Apart(a.turn, tree, true)) return true;
    for(int j = 0; j < 3; ++j) if(std::fabs(a.place[j] - local[12 + j]) > place) return true;
    return false;
}
// T-843: how far another animation's held place may lie from where deploy
// leaves the node and still be that place: ibscav01's "loop" holds its body
// 3.2 cm above deploy's last key. A hole is wider than that by far.
constexpr float kHOLD_PLACE = .05f;
// T-843: what "deploy" does: the nodes it moves and, for each, the pose of its
// key on the animation's last frame (exact: it has one). And what the other
// animations do to each node: keys that differ (varies), or one pose they
// all hold (hold, holds 1). A "loop" holding a node where deploy left it
// (ibscav01) moves it off the tree, yet not off the deployed pose.
struct Deploy {
    bool found = false;
    std::vector<char> moved, exact;
    std::vector<Pose> last;
    std::vector<char> varies, holds;
    std::vector<Pose> hold;
};
// The animations between from and to (the bytes before the node tree) of a
// model with `count` nodes: the nodes a track moves (deploy aside), and
// whether it unfolds, with deploy's last-frame poses. Each record is checked
// whole; one that does not hold together is not an animation.
inline void Animations(const std::string &bytes, size_t from, size_t to, const std::vector<Node> &tree, std::vector<char> &moved, Shape &out, Deploy *deploy = nullptr) {
    const uint32_t count = (uint32_t)tree.size();
    if(to > bytes.size() || !count) return;
    if(deploy) { deploy->varies.assign(count, 0); deploy->holds.assign(count, 0); deploy->hold.assign(count, Pose{}); }
    for(size_t p = from; p + 2 <= to; ++p) {
        uint16_t length = 0;
        memcpy(&length, bytes.data() + p, 2);
        if(length < 2 || length > 64) continue;
        const size_t name = p + 2, after = name + length;
        if(after + 16 > to || bytes[after - 1] != '\0') continue;
        bool letters = true;
        for(size_t i = name; i + 1 < after && letters; ++i) letters = bytes[i] > ' ' && bytes[i] < 127;
        if(!letters) continue;
        const float zero = F32At(bytes, after), frames = F32At(bytes, after + 4), last = F32At(bytes, after + 8);
        if(zero != 0 || !std::isfinite(frames) || !(frames > 0) || !std::isfinite(last) || !(last >= 0)) continue;
        if(U32At(bytes, after + 12) != count) continue;
        size_t at = after + 16 + (size_t)count * 36;
        if(at + 4 > to) continue;
        const uint32_t tracks = U32At(bytes, at);
        at += 4;
        if(tracks > count * 8) continue;
        const size_t rest = after + 16;
        const bool unfolding = meshicon::Lower(bytes.substr(name, length - 1u)) == "deploy";
        Deploy staged;
        if(unfolding) { staged.moved.assign(count, 0); staged.exact.assign(count, 0); staged.last.assign(count, Pose{}); }
        // Applied to the deploy record only once the whole record holds together.
        struct Held { uint32_t node; bool varies; Pose pose; };
        std::vector<Held> held;
        std::vector<uint32_t> nodes;
        bool whole = true;
        for(uint32_t t = 0; t < tracks && whole; ++t) {
            if(at + 12 > to) { whole = false; break; }
            const uint32_t node = U32At(bytes, at), keys = U32At(bytes, at + 8);
            at += 12;
            whole = node < count && keys <= 100000 && at + (size_t)keys * 36 <= to;
            if(!whole) break;
            // It moves the node when its keys differ from each other or hold
            // it away from where the tree draws it.
            const Pose base = PoseAt(bytes, rest + (size_t)node * 36, nullptr);
            bool off = false, varies = false;
            Pose first{};
            for(uint32_t k = 0; k < keys && !varies; ++k) {
                const Pose key = PoseAt(bytes, at + (size_t)k * 36, &base);
                if(!k) { first = key; off = OffTree(key, tree[node].local); }
                else varies = Moved(key, first);
            }
            const bool moves = off || varies;
            if(moves) nodes.push_back(node);
            if(moves && !unfolding) held.push_back({ node, varies, first });
            if(moves && unfolding) {
                staged.moved[node] = 1;
                for(uint32_t k = 0; k < keys; ++k) {
                    const size_t key = at + (size_t)k * 36;
                    if(std::fabs(F32At(bytes, key) - last) > 1e-3f) continue;
                    const Pose pose = PoseAt(bytes, key, &base);
                    bool finite = true;
                    for(float v : pose.turn) finite = finite && std::isfinite(v);
                    for(float v : pose.place) finite = finite && std::isfinite(v);
                    staged.exact[node] = static_cast<char>(finite);
                    if(finite) staged.last[node] = pose;
                }
            }
            at += (size_t)keys * 36;
        }
        if(!whole) continue;
        ++out.animations;
        if(unfolding) {
            out.unfolds = true;
            if(deploy && !deploy->found) {
                deploy->moved = std::move(staged.moved);
                deploy->exact = std::move(staged.exact);
                deploy->last = std::move(staged.last);
                deploy->found = true;
            }
        }
        else {
            for(uint32_t node : nodes) moved[node] = 1;
            if(deploy)
                for(const Held &h : held) {
                    if(h.varies || (deploy->holds[h.node] && Moved(deploy->hold[h.node], h.pose))) deploy->varies[h.node] = 1;
                    else if(!deploy->holds[h.node]) { deploy->holds[h.node] = 1; deploy->hold[h.node] = h.pose; }
                }
        }
        p = at - 1;
    }
}
// Marks node i and all below it moving.
inline void MoveSubtree(Shape &shape, const std::vector<Node> &nodes, size_t i) {
    const uint32_t first = nodes[i].first, last = nodes[(size_t)nodes[i].end - 1].last;
    for(uint32_t t = first; t < last && t < shape.triangles.size(); ++t) shape.triangles[t].moving = true;
}
inline void TriBounds(const Triangle &t, float lo[3], float hi[3]) {
    for(int j = 0; j < 3; ++j) {
        const float p0 = t.a[j], p1 = t.a[j] + t.e1[j], p2 = t.a[j] + t.e2[j];
        lo[j] = (std::min)(p0, (std::min)(p1, p2));
        hi[j] = (std::max)(p0, (std::max)(p1, p2));
    }
}
inline int BuildBvhNode(Shape &shape, const std::vector<float> &triLo, const std::vector<float> &triHi,
                        uint32_t first, uint32_t count, int depth) {
    const int nodeIdx = static_cast<int>(shape.bvh.size());
    shape.bvh.emplace_back();
    float lo[3] = { 1e30f, 1e30f, 1e30f }, hi[3] = { -1e30f, -1e30f, -1e30f };
    float clo[3] = { 1e30f, 1e30f, 1e30f }, chi[3] = { -1e30f, -1e30f, -1e30f };
    for(uint32_t i = first; i < first + count; ++i) {
        const size_t base = static_cast<size_t>(shape.bvhOrder[i]) * 3;
        for(int j = 0; j < 3; ++j) {
            const float a = triLo[base + j], b = triHi[base + j], c = (a + b) * 0.5f;
            lo[j] = (std::min)(lo[j], a); hi[j] = (std::max)(hi[j], b);
            clo[j] = (std::min)(clo[j], c); chi[j] = (std::max)(chi[j], c);
        }
    }
    for(int j = 0; j < 3; ++j) { shape.bvh[nodeIdx].lo[j] = lo[j] - 1e-4f; shape.bvh[nodeIdx].hi[j] = hi[j] + 1e-4f; }
    if(count <= 8 || depth >= 22) {
        shape.bvh[nodeIdx].first = first;
        shape.bvh[nodeIdx].count = count;
        return nodeIdx;
    }
    int axis = 0;
    float span = chi[0] - clo[0];
    for(int j = 1; j < 3; ++j) {
        const float s = chi[j] - clo[j];
        if(s > span) { span = s; axis = j; }
    }
    if(!(span > 1e-6f)) {
        shape.bvh[nodeIdx].first = first;
        shape.bvh[nodeIdx].count = count;
        return nodeIdx;
    }
    const uint32_t mid = first + count / 2;
    std::nth_element(shape.bvhOrder.begin() + first, shape.bvhOrder.begin() + mid, shape.bvhOrder.begin() + first + count,
        [&](uint32_t a, uint32_t b) {
            const size_t ia = static_cast<size_t>(a) * 3 + axis, ib = static_cast<size_t>(b) * 3 + axis;
            return (triLo[ia] + triHi[ia]) < (triLo[ib] + triHi[ib]);
        });
    const int left = BuildBvhNode(shape, triLo, triHi, first, mid - first, depth + 1);
    const int right = BuildBvhNode(shape, triLo, triHi, mid, first + count - mid, depth + 1);
    shape.bvh[nodeIdx].left = left;
    shape.bvh[nodeIdx].right = right;
    shape.bvh[nodeIdx].count = 0;
    return nodeIdx;
}
inline void BuildAccel(Shape &shape) {
    shape.padIndices.clear();
    if(shape.pads) {
        for(size_t i = 0; i < shape.triangles.size(); ++i)
            if(shape.triangles[i].pad) shape.padIndices.push_back(static_cast<uint32_t>(i));
    }
    const size_t n = shape.triangles.size();
    if(n <= 16) {
        shape.bvh.clear();
        shape.bvhOrder.clear();
        return;
    }
    // Fast bottom-up refit when BVH topology already matches (e.g., PoseSkin copies rest Shape).
    if(!shape.bvh.empty() && shape.bvhOrder.size() == n) {
        for(int i = static_cast<int>(shape.bvh.size()) - 1; i >= 0; --i) {
            BvhNode &node = shape.bvh[i];
            if(node.count > 0) {
                float lo[3] = { 1e30f, 1e30f, 1e30f }, hi[3] = { -1e30f, -1e30f, -1e30f };
                for(uint32_t k = node.first; k < node.first + node.count; ++k) {
                    float tlo[3], thi[3];
                    TriBounds(shape.triangles[shape.bvhOrder[k]], tlo, thi);
                    for(int j = 0; j < 3; ++j) { lo[j] = (std::min)(lo[j], tlo[j]); hi[j] = (std::max)(hi[j], thi[j]); }
                }
                for(int j = 0; j < 3; ++j) { node.lo[j] = lo[j] - 1e-4f; node.hi[j] = hi[j] + 1e-4f; }
            } else if(node.left >= 0 && node.right >= 0) {
                const BvhNode &L = shape.bvh[node.left], &R = shape.bvh[node.right];
                for(int j = 0; j < 3; ++j) { node.lo[j] = (std::min)(L.lo[j], R.lo[j]); node.hi[j] = (std::max)(L.hi[j], R.hi[j]); }
            }
        }
        return;
    }
    shape.bvh.clear();
    shape.bvh.reserve(n / 2 + 16);
    shape.bvhOrder.resize(n);
    std::vector<float> triLo(n * 3), triHi(n * 3);
    for(size_t i = 0; i < n; ++i) {
        shape.bvhOrder[i] = static_cast<uint32_t>(i);
        TriBounds(shape.triangles[i], &triLo[i * 3], &triHi[i * 3]);
    }
    BuildBvhNode(shape, triLo, triHi, 0, static_cast<uint32_t>(n), 0);
}
// geometryScale, then the box's reach from the origin.
inline void Finish(Shape &shape, float scale) {
    if(scale != 1.0f) {
        for(Triangle &t : shape.triangles)
            for(int j = 0; j < 3; ++j) { t.a[j] *= scale; t.e1[j] *= scale; t.e2[j] *= scale; }
        for(int j = 0; j < 3; ++j) { shape.lo[j] *= scale; shape.hi[j] *= scale; }
    }
    float far2 = 0;
    for(int x = 0; x < 2; ++x)
        for(int y = 0; y < 2; ++y)
            for(int z = 0; z < 2; ++z) {
                const float c[3] = { x ? shape.hi[0] : shape.lo[0], y ? shape.hi[1] : shape.lo[1], z ? shape.hi[2] : shape.lo[2] };
                far2 = (std::max)(far2, c[0] * c[0] + c[1] * c[1] + c[2] * c[2]);
            }
    shape.radius = std::sqrt(far2);
    BuildAccel(shape);
}
// A node with nothing drawn of its own or below it, not a hardpoint: a bone.
inline bool Bone(const std::vector<Node> &nodes, size_t i) {
    const Node &node = nodes[i];
    return !node.vertices && !node.hardpoint && nodes[(size_t)node.end - 1].last <= node.first;
}
// T-843: the tree again, every node deploy moves at its last-frame pose. Null
// when deploy moves a bone (a skin bends) or the tree does not read again the
// same. Other animations still move their nodes; a deploy track without a key
// on the last frame leaves its node unknown there (moving).
inline std::shared_ptr<const Shape> Unfolded(const std::string &bytes, size_t at, const std::vector<Node> &tree, const Deploy &deploy, const Shape &rest,
                                             float scale) {
    const size_t count = tree.size();
    if(!deploy.found || deploy.moved.size() != count || deploy.varies.size() != count) return nullptr;
    Override posed;
    posed.set.assign(count, 0);
    posed.local.assign(count * 16, 0.f);
    int moved = 0;
    for(size_t i = 0; i < count; ++i) {
        if(!deploy.moved[i]) continue;
        if(Bone(tree, i)) return nullptr;
        ++moved;
        if(!deploy.exact[i]) continue;
        const Pose &p = deploy.last[i];
        const float local[16] = { p.turn[0], p.turn[1], p.turn[2], 0, p.turn[3], p.turn[4], p.turn[5], 0,
                                  p.turn[6], p.turn[7], p.turn[8], 0, p.place[0], p.place[1], p.place[2], 1 };
        memcpy(&posed.local[i * 16], local, 64);
        posed.set[i] = 1;
    }
    // What still moves once unfolded: a deploy node without its last pose, a
    // node other animations move, or hold away from where it now stands. A
    // bone among them bends a skin: no shape.
    std::vector<char> moving(count, 0);
    for(size_t i = 0; i < count; ++i) {
        const float *local = posed.set[i] ? &posed.local[i * 16] : tree[i].local;
        moving[i] = (deploy.moved[i] && !deploy.exact[i]) || deploy.varies[i] || (deploy.holds[i] && OffTree(deploy.hold[i], local, kHOLD_PLACE));
        if(moving[i] && Bone(tree, i)) return nullptr;
    }
    auto open = std::make_shared<Shape>();
    for(int j = 0; j < 3; ++j) { open->lo[j] = 1e30f; open->hi[j] = -1e30f; }
    meshicon::Reader r(bytes, at);
    std::vector<Node> nodes;
    const float identity[16] = { 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1 };
    if(!ReadList(r, identity, false, false, 0, *open, nodes, &posed) || open->triangles.empty() || nodes.size() != count) return nullptr;
    open->nodes = rest.nodes;
    open->animations = rest.animations;
    open->animated = rest.animated;
    open->posed = moved;
    for(size_t i = 0; i < count; ++i)
        if(moving[i]) MoveSubtree(*open, nodes, i);
    Finish(*open, scale);
    return open;
}
}

// False for anything not understood, or a model with nothing a round can
// hit; never reads out of bounds. Scale is the ODF's geometryScale.
inline bool Read(const std::string &bytes, float scale, Shape &out, std::vector<meshskin::Vertex> *rigidSamples = nullptr) {
    out = Shape();
    if(rigidSamples) rigidSamples->clear();
    if(bytes.size() < 54 || memcmp(bytes.data(), "DOCB", 4) || !(scale > 0) || !std::isfinite(scale)) return false;
    uint32_t version = 0, layout = 0;
    memcpy(&version, bytes.data() + 4, 4);
    memcpy(&layout, bytes.data() + 8, 4);
    if(version != 1 || layout != 1) return false;
    uint16_t length = 0;
    memcpy(&length, bytes.data() + 52, 2);
    if(!length || length > 256 || bytes.size() < 54u + length) return false;
    // The root's name starts the node tree again after the combined mesh.
    const std::string key = bytes.substr(52, 2u + length);
    size_t at = bytes.find(key, 54u + length);
    for(int tries = 0; tries < 32 && at != std::string::npos; ++tries, at = bytes.find(key, at + 1)) {
        Shape shape;
        for(int j = 0; j < 3; ++j) { shape.lo[j] = 1e30f; shape.hi[j] = -1e30f; }
        meshicon::Reader r(bytes, at);
        std::vector<detail::Node> nodes;
        detail::RigidSamples samples;
        const float identity[16] = { 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1 };
        if(!detail::ReadList(r, identity, false, false, 0, shape, nodes, nullptr, rigidSamples ? &samples : nullptr) ||
           shape.triangles.empty()) continue;
        shape.nodes = (int)nodes.size();
        memcpy(shape.root, nodes[0].local, 64);
        // The name as an animation list has it: a 16-bit length, the letters, a zero.
        static const char kDEPLOY[] = "\x07\0deploy";
        shape.unfolds = bytes.find(kDEPLOY, 0, sizeof(kDEPLOY)) != std::string::npos;
        std::vector<char> animated(nodes.size(), 0);
        detail::Deploy deploy;
        detail::Animations(bytes, 54u + length, at, nodes, animated, shape, &deploy);
        for(size_t i = 0; i < nodes.size(); ++i) {
            if(!animated[i]) continue;
            ++shape.animated;
            // A bone: nothing drawn of its own or below it; the skin follows it.
            if(detail::Bone(nodes, i)) shape.skinned = true;
            detail::MoveSubtree(shape, nodes, i);
        }
        if(shape.skinned) for(Triangle &t : shape.triangles) t.moving = true;
        if(shape.unfolds) shape.deployed = detail::Unfolded(bytes, at, nodes, deploy, shape, scale);
        if(shape.pads && shape.unfolds && !shape.deployed) {
            bool moved = !deploy.found || shape.skinned;
            for(size_t i = 0; i < nodes.size() && !moved; ++i) {
                if(!deploy.moved[i] && !animated[i]) continue;
                for(int d = static_cast<int>(i); d < nodes[i].end && !moved; ++d)
                    for(uint32_t t = nodes[d].first; t < nodes[d].last; ++t)
                        if(t < shape.triangles.size() && shape.triangles[t].pad) { moved = true; break; }
            }
            shape.padMovedOnDeploy = moved;
        }
        detail::Finish(shape, scale);
        if(rigidSamples && !shape.skinned) *rigidSamples = std::move(samples);
        out = std::move(shape);
        return true;
    }
    return false;
}

// The nearest triangle the ray origin + t * direction meets for 0 <= t <=
// limit, either side of it. Direction need not be a unit: t is in its units.
// padsOnly: a building's drawn ground pad, nothing else.
inline bool Cast(const Shape &shape, const float *origin, const float *direction, float limit, Hit &hit, bool padsOnly = false) {
    // The box first: most rays near a model miss most of it.
    float enter = 0, leave = limit;
    for(int j = 0; j < 3; ++j) {
        if(std::fabs(direction[j]) < 1e-12f) {
            if(origin[j] < shape.lo[j] || origin[j] > shape.hi[j]) return false;
            continue;
        }
        float t0 = (shape.lo[j] - origin[j]) / direction[j], t1 = (shape.hi[j] - origin[j]) / direction[j];
        if(t0 > t1) std::swap(t0, t1);
        enter = (std::max)(enter, t0);
        leave = (std::min)(leave, t1);
        if(enter > leave) return false;
    }
    bool found = false;
    float best = limit;
    const Triangle *nearest = nullptr;
    float bestU=0,bestV=0;
    const auto testTri = [&](const Triangle &t) {
        if(padsOnly && !t.pad) return;
        // Moller-Trumbore.
        const float p[3] = { direction[1] * t.e2[2] - direction[2] * t.e2[1], direction[2] * t.e2[0] - direction[0] * t.e2[2],
                             direction[0] * t.e2[1] - direction[1] * t.e2[0] };
        const float det = t.e1[0] * p[0] + t.e1[1] * p[1] + t.e1[2] * p[2];
        if(std::fabs(det) < 1e-12f) return;
        const float inverse = 1.0f / det;
        const float s[3] = { origin[0] - t.a[0], origin[1] - t.a[1], origin[2] - t.a[2] };
        const float u = (s[0] * p[0] + s[1] * p[1] + s[2] * p[2]) * inverse;
        if(u < 0 || u > 1) return;
        const float q[3] = { s[1] * t.e1[2] - s[2] * t.e1[1], s[2] * t.e1[0] - s[0] * t.e1[2], s[0] * t.e1[1] - s[1] * t.e1[0] };
        const float v = (direction[0] * q[0] + direction[1] * q[1] + direction[2] * q[2]) * inverse;
        if(v < 0 || u + v > 1) return;
        const float at = (t.e2[0] * q[0] + t.e2[1] * q[1] + t.e2[2] * q[2]) * inverse;
        if(at < 0 || at > best) return;
        best = at; nearest = &t; found = true; bestU = u; bestV = v;
    };
    if(padsOnly) {
        if(!shape.pads) return false;
        if(!shape.padIndices.empty()) {
            for(uint32_t idx : shape.padIndices) testTri(shape.triangles[idx]);
        } else {
            for(const Triangle &t : shape.triangles) testTri(t);
        }
    } else if(!shape.bvh.empty() && shape.bvhOrder.size() == shape.triangles.size()) {
        const bool isZero[3] = { std::fabs(direction[0]) < 1e-12f, std::fabs(direction[1]) < 1e-12f, std::fabs(direction[2]) < 1e-12f };
        const float invDir[3] = { isZero[0] ? 0.0f : 1.0f / direction[0], isZero[1] ? 0.0f : 1.0f / direction[1], isZero[2] ? 0.0f : 1.0f / direction[2] };
        const auto hitBox = [&](const BvhNode &n, float &tNear) -> bool {
            float en = 0.0f, lv = best;
            for(int j = 0; j < 3; ++j) {
                if(isZero[j]) {
                    if(origin[j] < n.lo[j] || origin[j] > n.hi[j]) return false;
                    continue;
                }
                float t0 = (n.lo[j] - origin[j]) * invDir[j], t1 = (n.hi[j] - origin[j]) * invDir[j];
                if(t0 > t1) std::swap(t0, t1);
                en = (std::max)(en, t0);
                lv = (std::min)(lv, t1);
                if(en > lv) return false;
            }
            tNear = en;
            return true;
        };
        int stack[64];
        int sp = 0;
        stack[sp++] = 0;
        while(sp > 0) {
            const BvhNode &node = shape.bvh[stack[--sp]];
            if(node.count > 0) {
                for(uint32_t k = node.first; k < node.first + node.count; ++k)
                    testTri(shape.triangles[shape.bvhOrder[k]]);
            } else {
                float tL = 0.0f, tR = 0.0f;
                const bool hitL = node.left >= 0 && hitBox(shape.bvh[node.left], tL);
                const bool hitR = node.right >= 0 && hitBox(shape.bvh[node.right], tR);
                if(hitL && hitR) {
                    if(tL < tR) {
                        if(sp < 64) stack[sp++] = node.right;
                        if(sp < 64) stack[sp++] = node.left;
                    } else {
                        if(sp < 64) stack[sp++] = node.left;
                        if(sp < 64) stack[sp++] = node.right;
                    }
                } else if(hitL && sp < 64) {
                    stack[sp++] = node.left;
                } else if(hitR && sp < 64) {
                    stack[sp++] = node.right;
                }
            }
        }
    } else {
        for(const Triangle &t : shape.triangles) testTri(t);
    }
    if(!found) return false;
    float n[3] = { nearest->e1[1] * nearest->e2[2] - nearest->e1[2] * nearest->e2[1], nearest->e1[2] * nearest->e2[0] - nearest->e1[0] * nearest->e2[2],
                   nearest->e1[0] * nearest->e2[1] - nearest->e1[1] * nearest->e2[0] };
    const float size = std::sqrt(n[0] * n[0] + n[1] * n[1] + n[2] * n[2]);
    if(!(size > 0)) return false;
    for(float &c : n) c /= size;
    hit.side=n[0] * direction[0] + n[1] * direction[1] + n[2] * direction[2] > 0?-1.0f:1.0f;
    if(hit.side<0) for(float &c : n) c = -c;
    hit.t = best;
    memcpy(hit.normal, n, 12);
    hit.moving = nearest->moving;
    hit.pad = nearest->pad;
    hit.triangle=static_cast<int>(nearest-shape.triangles.data());hit.u=bestU;hit.v=bestV;
    return true;
}

// Where a round that exploded at blast (model space) on its way along travel
// met the drawn surface: along its flight from `back` before the blast to
// `ahead` past it. A round that met a craft's collision sphere beside the
// drawn hull (aimed past its edge) is put where the line from the blast to the
// model's middle meets it, when toCentre. A moving part met first refuses:
// the hole would hang in the air once it moves. Point is in model space.
inline bool Meet(const Shape &shape, const float *blast, const float *travel, float back, float ahead, bool toCentre, Hit &hit, float *point) {
    float d[3] = { travel[0], travel[1], travel[2] };
    const float length = std::sqrt(d[0] * d[0] + d[1] * d[1] + d[2] * d[2]);
    if(!(length > 1e-6f) || !std::isfinite(length)) return false;
    for(float &c : d) c /= length;
    const float origin[3] = { blast[0] - d[0] * back, blast[1] - d[1] * back, blast[2] - d[2] * back };
    Hit found;
    if(Cast(shape, origin, d, back + ahead, found)) {
        if(found.moving) return false;
        for(int j = 0; j < 3; ++j) point[j] = origin[j] + d[j] * found.t;
        hit = found;
        return true;
    }
    if(!toCentre) return false;
    float to[3];
    for(int j = 0; j < 3; ++j) to[j] = (shape.lo[j] + shape.hi[j]) * .5f - blast[j];
    const float span = std::sqrt(to[0] * to[0] + to[1] * to[1] + to[2] * to[2]);
    if(!(span > 1e-3f)) return false;
    for(float &c : to) c /= span;
    if(!Cast(shape, blast, to, span, found) || found.moving) return false;
    for(int j = 0; j < 3; ++j) point[j] = blast[j] + to[j] * found.t;
    hit = found;
    return true;
}

// Whether a hole `reach` wide around point (on the surface, normal facing
// out) lies on drawn surface that stays put: from four points at reach along
// the surface, `depth` above it, a ray down the normal meets a still triangle
// within depth either side. A hole over an edge or a gap would hang its rim
// in the air (T-831).
inline bool Holds(const Shape &shape, const float *point, const float *normal, float reach, float depth, bool padsOnly = false) {
    const float across[3] = { std::fabs(normal[1]) < .9f ? 0.f : 1.f, std::fabs(normal[1]) < .9f ? 1.f : 0.f, 0.f };
    float side[3] = { normal[1] * across[2] - normal[2] * across[1], normal[2] * across[0] - normal[0] * across[2],
                      normal[0] * across[1] - normal[1] * across[0] };
    const float size = std::sqrt(side[0] * side[0] + side[1] * side[1] + side[2] * side[2]);
    if(!(size > 1e-6f) || !(reach > 0) || !(depth > 0)) return false;
    for(float &c : side) c /= size;
    const float other[3] = { normal[1] * side[2] - normal[2] * side[1], normal[2] * side[0] - normal[0] * side[2],
                             normal[0] * side[1] - normal[1] * side[0] };
    const float down[3] = { -normal[0], -normal[1], -normal[2] };
    for(int k = 0; k < 4; ++k) {
        const float *axis = k < 2 ? side : other;
        const float sign = (k & 1) ? -reach : reach;
        const float from[3] = { point[0] + axis[0] * sign + normal[0] * depth, point[1] + axis[1] * sign + normal[1] * depth,
                                point[2] + axis[2] * sign + normal[2] * depth };
        Hit hit;
        if(!Cast(shape, from, down, 2 * depth, hit, padsOnly) || hit.moving) return false;
    }
    return true;
}

// How large a hole the surface at point holds: 1 its full reach, else 0.7 or
// 0.5 of it (a curved small hull holds a smaller hole), 0 none.
inline float Fit(const Shape &shape, const float *point, const float *normal, float reach, float depth, bool padsOnly = false) {
    for(float k : { 1.f, .7f, .5f })
        if(Holds(shape, point, normal, reach * k, depth, padsOnly)) return k;
    return 0;
}

// A blast on the ground under a building's drawn pad: the pad stands over
// the ground the round met (rounds pass through it to the terrain the scene
// trace sees), so the hole goes on the pad straight above or below it, within
// `span`. Point and normal are in model space.
inline bool Pad(const Shape &shape, const float *ground, float span, Hit &hit, float *point) {
    if(!shape.pads) return false;
    const float from[3] = { ground[0], ground[1] + span, ground[2] }, down[3] = { 0, -1, 0 };
    Hit found;
    if(!Cast(shape, from, down, 2 * span, found, true) || found.moving) return false;
    for(int j = 0; j < 3; ++j) point[j] = from[j] + down[j] * found.t;
    hit = found;
    return true;
}

} }
