// T-852: holes on animated skins (ISDF Constructor, Scion *_skel). The skin
// weights of a baked mesh (src/shared/MeshSkin.h), their binding to the drawn
// surface and the pose from the engine's bone matrices (MeshSkinSurface.h),
// and the read-only bone snapshot of a 2.0.185 object (EngineMeshPose.h, on
// fake memory). argv[1], when given: the installed game and packs (folders
// split by ';'); every skinned mesh there must read or be refused, and the
// models named in argv[2] must bind and pose back onto their rest surface.
#define _CRT_SECURE_NO_WARNINGS
#include "MeshSkinSurface.h"
#include "CombatSurfaceCache.h"
#include "MeshSkinSurfaceLegacy.inc"
#include "EngineMeshPose.h"

#include <cstdio>
#include <chrono>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <map>
#include <sstream>

using namespace vrv;
using meshskin::Matrix;
using meshskin::Point;
namespace fs = std::filesystem;

static int g_failed = 0, g_passed = 0;
static void Check(bool ok, const char *what) {
    if(ok) ++g_passed;
    else { ++g_failed; printf("  FAIL: %s\n", what); }
}
static bool ExactPose(const meshsurface::Shape& source,const std::vector<Matrix>& bones) {
    meshsurface::Shape a,b;float wa=-1,wb=-1;
    const bool x=meshsurface::LegacyPoseSkin(source,bones,a,&wa),y=meshsurface::PoseSkin(source,bones,b,&wb);
    if(x!=y)return false;if(!x)return true;
    if(a.triangles.size()!=b.triangles.size() || memcmp(&wa,&wb,sizeof(float)) || memcmp(a.lo,b.lo,sizeof(a.lo)) ||
       memcmp(a.hi,b.hi,sizeof(a.hi)) || memcmp(&a.radius,&b.radius,sizeof(float)))return false;
    for(size_t i=0;i<a.triangles.size();++i) {
        const auto& p=a.triangles[i];const auto& q=b.triangles[i];
        if(memcmp(p.a,q.a,sizeof(p.a)) || memcmp(p.e1,q.e1,sizeof(p.e1)) || memcmp(p.e2,q.e2,sizeof(p.e2)) || p.moving!=q.moving || p.pad!=q.pad)return false;
    }
    return true;
}
static bool FiniteClassifiersAgree(){
    // Edge encodings plus a deterministic spread of all exponent/sign bits.
    for(uint32_t bits:{0u,0x80000000u,1u,0x007fffffu,0x00800000u,0x7f7fffffu,0x7f800000u,0xff800000u,0x7f800001u,0x7fc00000u,0xffffffffu}){
        float value;memcpy(&value,&bits,sizeof(value));if(meshskin::FiniteFloat(value)!=std::isfinite(value))return false;
    }
    uint32_t bits=1;
    for(int n=0;n<100000;++n){bits=bits*1664525u+1013904223u;float value;memcpy(&value,&bits,sizeof(value));if(meshskin::FiniteFloat(value)!=std::isfinite(value))return false;}
    return true;
}
static bool Near(float a, float b, float e = 1e-4f) { return std::fabs(a - b) <= e; }
static bool Same(const Point &a, const Point &b, float e = 1e-4f) { return Near(a[0], b[0], e) && Near(a[1], b[1], e) && Near(a[2], b[2], e); }
static bool SameMatrix(const Matrix &a, const Matrix &b, float e = 1e-4f) {
    for(int i = 0; i < 16; ++i) if(!Near(a[i], b[i], e)) return false;
    return true;
}
static std::string ReadAll(const fs::path &p) {
    std::ifstream in(p, std::ios::binary);
    return std::string(std::istreambuf_iterator<char>(in), {});
}
static const Matrix kIDENTITY{ 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1 };
// Rows: right, up, front, place. A turn about Y, a uniform scale, a move.
static Matrix Body(float yaw, float scale, float x, float y, float z) {
    const float c = std::cos(yaw) * scale, s = std::sin(yaw) * scale;
    return { c, 0, -s, 0, 0, scale, 0, 0, s, 0, c, 0, x, y, z, 1 };
}
static Matrix Move(float x, float y, float z) { return { 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, x, y, z, 1 }; }
static Matrix TurnX(float a) {
    const float c = std::cos(a), s = std::sin(a);
    return { 1, 0, 0, 0, 0, c, s, 0, 0, -s, c, 0, 0, 0, 0, 1 };
}
static meshsurface::Shape ShapeOf(const std::vector<std::array<Point, 3>> &corners, float scale) {
    meshsurface::Shape s;
    for(int j = 0; j < 3; ++j) { s.lo[j] = 1e30f; s.hi[j] = -1e30f; }
    for(const auto &c : corners) {
        meshsurface::Triangle t;
        for(int j = 0; j < 3; ++j) {
            t.a[j] = c[0][j] * scale; t.e1[j] = (c[1][j] - c[0][j]) * scale; t.e2[j] = (c[2][j] - c[0][j]) * scale;
            for(int k = 0; k < 3; ++k) { s.lo[j] = (std::min)(s.lo[j], c[k][j] * scale); s.hi[j] = (std::max)(s.hi[j], c[k][j] * scale); }
        }
        t.moving = true;
        s.triangles.push_back(t);
    }
    s.skinned = true;
    meshsurface::detail::Finish(s, 1);
    return s;
}
static Point Corner(const meshsurface::Triangle &t, int k) {
    return { t.a[0] + (k == 1 ? t.e1[0] : k == 2 ? t.e2[0] : 0), t.a[1] + (k == 1 ? t.e1[1] : k == 2 ? t.e2[1] : 0),
             t.a[2] + (k == 1 ? t.e1[2] : k == 2 ? t.e2[2] : 0) };
}
// The furthest corner of `a` from the same corner of `b`, over triangles both
// know (bound in the skin).
static float Apart(const meshsurface::Shape &a, const meshsurface::Shape &b, const meshskin::Model *skin) {
    float worst = 0;
    for(size_t i = 0; i < a.triangles.size() && i < b.triangles.size(); ++i) {
        if(skin && skin->triangles[i][0] == meshskin::kNONE) continue;
        for(int k = 0; k < 3; ++k) {
            const Point p = Corner(a.triangles[i], k), q = Corner(b.triangles[i], k);
            float d2 = 0;
            for(int j = 0; j < 3; ++j) d2 += (p[j] - q[j]) * (p[j] - q[j]);
            worst = (std::max)(worst, std::sqrt(d2));
        }
    }
    return worst;
}

// A 2.0.185 MeshEnt as EngineMeshPose reads it: count +0x260, records +0x268
// (48 bytes, instance at +0x24), root +0x150 with its count at +0x29c; an
// instance's world matrix at +0x90, its model node at +0x150, the node's
// index at +0x1cc.
struct FakeEnt {
    std::vector<unsigned char> object = std::vector<unsigned char>(0x300), root = std::vector<unsigned char>(0x2a0), records;
    std::vector<std::vector<unsigned char>> instances, models;
    explicit FakeEnt(const std::vector<Matrix> &world) {
        const unsigned n = (unsigned)world.size();
        records.assign(n * 48 + 4, 0);
        instances.assign(n, std::vector<unsigned char>(0x160));
        models.assign(n, std::vector<unsigned char>(0x1d0));
        Put(object, 0x260, n);
        PutPointer(object, 0x268, records.data());
        PutPointer(object, 0x150, root.data());
        Put(root, 0x29c, n);
        for(unsigned i = 0; i < n; ++i) {
            PutPointer(records, i * 48 + 0x24, instances[i].data());
            memcpy(instances[i].data() + 0x90, world[i].data(), 64);
            PutPointer(instances[i], 0x150, models[i].data());
            Put(models[i], 0x1cc, i);
        }
    }
    static void Put(std::vector<unsigned char> &b, size_t at, unsigned v) { memcpy(b.data() + at, &v, 4); }
    static void PutPointer(std::vector<unsigned char> &b, size_t at, const void *p) { memcpy(b.data() + at, &p, sizeof(p)); }
};

int main(int argc, char **argv) {
    Check(FiniteClassifiersAgree(),"fast IEEE classifier matches CRT on special values and100000 encodings");
    // Matrices.
    {
        const Matrix m = Body(.7f, 1.6f, 3, -2, 9);
        Matrix inverse{};
        Check(meshskin::Inverse(m, inverse) && SameMatrix(meshskin::Multiply(m, inverse), kIDENTITY) && SameMatrix(meshskin::Multiply(inverse, m), kIDENTITY),
              "an affine matrix and its inverse multiply to the identity");
        const Point p{ 1, 2, 3 };
        Check(Same(meshskin::Transform(p, meshskin::Multiply(m, Move(1, 1, 1))), meshskin::Transform(meshskin::Transform(p, m), Move(1, 1, 1))),
              "row vectors: p * (a * b) == (p * a) * b");
        Matrix flat = kIDENTITY;
        flat[5] = 0;
        Matrix bad = kIDENTITY;
        bad[0] = NAN;
        Check(!meshskin::Inverse(flat, inverse) && !meshskin::Inverse(bad, inverse), "a flat or broken matrix has no inverse");
    }
    // One vertex, two bones: the engine's linear blend of the bones' world matrices.
    meshskin::Model two;
    two.bones = 2;
    two.vertices.resize(1);
    two.vertices[0].weights = { { .25f, 0, { 1, 0, 0 } }, { .75f, 1, { 0, 1, 0 } } };
    {
        Point at{};
        const std::vector<Matrix> world{ Move(10, 0, 0), Move(0, 0, 20) };
        Check(meshskin::Position(two, 0, world, at) && Same(at, { .25f * 11 + .75f * 0, .25f * 0 + .75f * 1, .25f * 0 + .75f * 20 }),
              "a vertex is the weighted sum of its bone-space place through each bone");
        const std::vector<Matrix> scaled{ Body(0, 2, 0, 0, 0), Body(0, 2, 0, 0, 0) };
        Check(meshskin::Position(two, 0, scaled, at) && Same(at, { .5f, 1.5f, 0 }), "a scale in the bones' matrices is applied once, not again");
        Check(!meshskin::Position(two, 0, { Move(0, 0, 0) }, at) && !meshskin::Position(two, 1, world, at), "a pose of another bone count or no such vertex: refused");
        meshskin::Model broken = two;
        broken.vertices[0].weights[1].bone = 5;
        broken.bones = 2;
        Check(!meshskin::Position(broken, 0, world, at), "a weight on a bone past the pose: refused");
        const std::vector<Matrix> huge{ Move(2e6f, 0, 0), Move(0, 0, 0) };
        Check(!meshskin::Position(two, 0, huge, at), "a place a million metres out: refused");
    }
    // A mark's point and normal on a triangle.
    {
        const std::array<Point, 3> t{ Point{ 0, 0, 0 }, Point{ 1, 0, 0 }, Point{ 0, 1, 0 } };
        Point p{}, n{};
        Check(meshskin::Anchor(t, .25f, .5f, 1, p, n) && Same(n, { 0, 0, 1 }) && Same(p, { .25f, .5f, .025f }), "a point on the face, 2.5 cm out along its normal");
        Check(meshskin::Anchor(t, .25f, .5f, -1, p, n) && Same(n, { 0, 0, -1 }) && Same(p, { .25f, .5f, -.025f }), "hit from behind: the other side");
        Check(!meshskin::Anchor(t, -.2f, .5f, 1, p, n) && !meshskin::Anchor(t, .7f, .7f, 1, p, n) && !meshskin::Anchor(t, .2f, .2f, 0, p, n) &&
                  !meshskin::Anchor(t, NAN, .2f, 1, p, n),
              "off the triangle or no side: no point");
        const std::array<Point, 3> line{ Point{ 0, 0, 0 }, Point{ 1, 0, 0 }, Point{ 2, 0, 0 } };
        Check(!meshskin::Anchor(line, .2f, .2f, 1, p, n), "a triangle without area: no normal, no point");
    }
    // A strip of two quads: bone 0 holds the left one, bone 1 (its child,
    // pivoting at x = 1) the right; the middle column is shared half and half.
    meshskin::Model strip;
    std::vector<std::array<Point, 3>> corners;
    {
        strip.bones = 2;
        strip.rest = { kIDENTITY, Move(1, 0, 0) };
        const float xs[3] = { 0, 1, 2 };
        for(float x : xs)
            for(float y : { 0.f, 1.f }) {
                meshskin::Vertex v;
                v.rest = { x, y, 0 };
                if(x < 1) v.weights = { { 1, 0, { x, y, 0 } } };
                else if(x > 1) v.weights = { { 1, 1, { x - 1, y, 0 } } };
                else v.weights = { { .5f, 0, { x, y, 0 } }, { .5f, 1, { 0, y, 0 } } };
                strip.vertices.push_back(v);
            }
        // Vertices: 0 (0,0) 1 (0,1) 2 (1,0) 3 (1,1) 4 (2,0) 5 (2,1).
        const auto at = [&](int i) { return strip.vertices[i].rest; };
        corners = { { at(0), at(2), at(3) }, { at(0), at(3), at(1) }, { at(2), at(4), at(5) }, { at(2), at(5), at(3) }, { Point{ 9, 9, 9 }, at(4), at(5) } };
        Check(meshskin::Bind(strip, corners) == 4 && strip.triangles[0] == std::array<unsigned, 3>{ 0, 2, 3 } && strip.triangles[4][0] == meshskin::kNONE,
              "drawn triangles bind to the skin's vertices by place; a corner the skin lacks: unbound");
        meshskin::Model twin = strip;
        meshskin::Vertex other = twin.vertices[0];
        other.weights[0].bone = 1;
        twin.vertices.push_back(other);
        Check(meshskin::Bind(twin, corners) == 2 && twin.triangles[0][0] == meshskin::kNONE,
              "two skin vertices on one place with different weights: that corner is not bound");
        meshskin::Model copy = strip;
        copy.vertices.push_back(copy.vertices[0]);
        Check(meshskin::Bind(copy, corners) == 4, "the same vertex twice (a seam): bound");
        std::array<Point, 3> drawn;
        const std::vector<Matrix> pose{ kIDENTITY, Move(1, 0, 0) };
        Check(!meshskin::Triangle(strip, 4, pose, drawn) && meshskin::Triangle(strip, 2, pose, drawn) && Same(drawn[2], { 2, 1, 0 }),
              "an unbound triangle has no live corners; a bound one has");
        meshskin::TrianglePose frame;frame.Reset(strip,pose);
        std::array<Point,3> cached{},direct{};
        for(int repeat=0;repeat<1000;++repeat) {
            Check(frame.Get(2,cached) && frame.Direct(2,direct) && !memcmp(cached.data(),direct.data(),sizeof(cached)),
                "repeated holes on one skinned face retain bit-identical native corners");
        }
        auto nextPose=pose;nextPose[1]=Move(7,8,9);frame.Reset(strip,nextPose);
        Check(frame.Get(2,cached) && frame.Direct(2,direct) && !memcmp(cached.data(),direct.data(),sizeof(cached)) &&
            !Same(cached[2],drawn[2]),"a new animated bone snapshot invalidates cached corners");
        Check(!frame.Get(4,cached) && !frame.Get(4,cached) && !frame.Get(1000000,cached),"unbound and invalid faces remain safely unavailable");
    }
    // The pose: bones as the engine holds them (bind pose * body), back in
    // the model's space through bone 0, whatever body (drawn or simulated).
    {
        const float scale = 1.5f;
        meshsurface::Shape rest = ShapeOf(corners, scale);
        auto skin = std::make_shared<meshskin::Model>(strip);
        rest.skin = skin;
        rest.skinScale = scale;
        const Matrix body = Body(1.1f, scale, 40, 5, -12);
        std::vector<Matrix> bones{ meshskin::Multiply(strip.rest[0], body), meshskin::Multiply(strip.rest[1], body) };
        meshsurface::Shape posed;
        float worst = -1;
        Check(meshsurface::PoseSkin(rest, bones, posed, &worst) && Apart(posed, rest, skin.get()) < 1e-4f && worst < 1e-4f,
              "at the bind pose the posed skin is the rest surface (body turned, scaled, moved)");
        Check(!posed.triangles[0].moving && !posed.triangles[3].moving && posed.triangles[4].moving && Same(Corner(posed.triangles[4], 1), Corner(rest.triangles[4], 1)),
              "bound triangles are still, an unbound one keeps its rest place and stays moving");
        // A ray down -z meets the posed surface: the triangle and barycentre
        // the mark keeps give the same point in the world, on the face.
        const float from[3] = { .9f, .3f, 5 }, down[3] = { 0, 0, -1 };
        meshsurface::Hit hit;
        Check(meshsurface::Cast(posed, from, down, 20, hit) && !hit.moving && hit.triangle == 0 && hit.side > 0 && Near(hit.t, 5),
              "a ray meets a posed triangle: its index, still, from the front");
        std::array<Point, 3> live;
        Point p{}, n{};
        Check(meshskin::Triangle(*skin, (unsigned)hit.triangle, bones, live) && meshskin::Anchor(live, hit.u, hit.v, hit.side, p, n),
              "the hit's triangle and barycentre give a live world point");
        const Point face = meshskin::Transform({ .9f / scale, .3f / scale, 0 }, body), out{ std::sin(1.1f), 0, std::cos(1.1f) };
        Check(Same(n, out, 1e-3f) && Same(p, { face[0] + .025f * out[0], face[1], face[2] + .025f * out[2] }, 1e-3f),
              "that point is where the ray met the surface, in the world, 2.5 cm out");
        // Bone 1 lifts its quad 90 degrees about its pivot; the shared middle
        // column (half on each bone) goes half way.
        bones[1] = meshskin::Multiply(meshskin::Multiply(TurnX(1.5707964f), strip.rest[1]), body);
        Check(meshsurface::PoseSkin(rest, bones, posed, &worst) && Near(worst, 1.5f * std::sqrt(2.f), 1e-3f),
              "bending: worst is the farthest corner's move (its far top corner, scaled 1.5)");
        Check(Same(Corner(posed.triangles[2], 2), { 3, 0, 1.5f }, 1e-3f) && Same(Corner(posed.triangles[2], 1), { 3, 0, 0 }, 1e-3f) &&
                  Same(Corner(posed.triangles[3], 2), { 1.5f, .75f, .75f }, 1e-3f) && Same(Corner(posed.triangles[0], 0), { 0, 0, 0 }, 1e-3f),
              "the bent quad stands up, the shared column bends half, the other quad stays");
        Check(meshskin::Triangle(*skin, 2, bones, live) && Same(live[2], meshskin::Transform({ 2, 0, 1 }, body), 1e-3f),
              "a bent corner in the world: through the moved bone and the body");
        const std::vector<Matrix> one{ bones[0] };
        Check(!meshsurface::PoseSkin(rest, one, posed) && !meshsurface::PoseSkin(ShapeOf(corners, 1), bones, posed), "a pose of the wrong size or no skin: refused");
        std::vector<Matrix> flat = bones;
        flat[0][5] = 0;
        flat[0][4] = 0;
        flat[0][6] = 0;
        Check(!meshsurface::PoseSkin(rest, flat, posed), "a bone 0 without an inverse: refused");
        // A root node of its own: the engine's bone 0 world is root * body.
        meshsurface::Shape rooted = rest;
        auto rootedSkin = std::make_shared<meshskin::Model>(strip);
        rootedSkin->root = Move(0, 2, 0);
        rootedSkin->rest = { Move(0, 2, 0), meshskin::Multiply(Move(1, 0, 0), Move(0, 2, 0)) };
        for(auto &v : rootedSkin->vertices) v.rest[1] += 2;
        meshskin::Bind(*rootedSkin, [&] {
            auto lifted = corners;
            for(auto &t : lifted) for(auto &c : t) c[1] += 2;
            return lifted;
        }());
        rooted = ShapeOf([&] {
            auto lifted = corners;
            for(auto &t : lifted) for(auto &c : t) c[1] += 2;
            return lifted;
        }(), scale);
        rooted.skin = rootedSkin;
        rooted.skinScale = scale;
        const std::vector<Matrix> rootedBones{ meshskin::Multiply(rootedSkin->rest[0], body), meshskin::Multiply(rootedSkin->rest[1], body) };
        Check(meshsurface::PoseSkin(rooted, rootedBones, posed, &worst) && worst < 1e-4f, "a root node off the origin: still the rest surface");
    }
    // The surface cache retains exact native poses, not an age-based guess.
    {
        auto source=std::make_shared<meshsurface::Shape>(ShapeOf(corners,1));
        source->skin=std::make_shared<meshskin::Model>(strip);
        std::vector<Matrix> bones=strip.rest;
        combatvisuals::SkinSurfaceCache cache;
        auto first=cache.Get(11,source,bones);
        Check(first && ExactPose(*source,bones),"shared-vertex skin is byte-identical to the frozen full-face path");
        for(int hit=0;hit<100;++hit)Check(cache.Get(11,source,bones)==first,"repeated hits in an unchanged native pose reuse one surface");
        Check(cache.builds==1 && cache.hits==100,"a burst performs one complete skin build");
        bones[1][13]+=.75f;
        auto changed=cache.Get(11,source,bones);
        Check(changed && changed!=first && cache.builds==2 && ExactPose(*source,bones),"any changed bone invalidates the exact surface");
        auto replacement=std::make_shared<meshsurface::Shape>(*source);
        Check(cache.Get(11,replacement,bones)!=changed,"a different source model on a reused handle cannot reuse its old surface");
        Check(!cache.Get(11,replacement,{}),"an unavailable native pose does not return the cached surface");
        Check(cache.Get(11,replacement,bones)!=nullptr,"a later valid snapshot still recovers");
        for(int h=12;h<60;++h)cache.Get(h,source,bones);
        Check(cache.Size()<=cache.kEntries && cache.Bytes()<=cache.kBytes,"cached impact surfaces are bounded by count and geometry bytes");
        Check(first->triangles.size()==source->triangles.size(),"an evicted surface stays alive while a caller holds it");
        cache.Clear();Check(cache.Size()==0 && cache.Bytes()==0 && cache.builds==0 && cache.hits==0,"mission end releases impact surfaces and counters");
    }
    // The bone snapshot of a live object, on fake memory.
    {
        const std::vector<Matrix> world{ Body(.3f, 1, 1, 2, 3), Move(4, 5, 6), Body(-.2f, 1, 7, 8, 9) };
        std::vector<Matrix> read;
        FakeEnt ent(world);
        Check(meshpose::Read(ent.object.data(), 3, read) && read.size() == 3 && SameMatrix(read[0], world[0]) && SameMatrix(read[2], world[2]),
              "every bone's world matrix, by its model node's index");
        Check(!meshpose::Read(ent.object.data(), 4, read) && read.empty(), "another bone count than the model's: refused, nothing kept");
        Check(!meshpose::Read(nullptr, 3, read) && !meshpose::Read(ent.object.data(), 0, read), "no object or no bones: refused");
        FakeEnt swapped(world);
        FakeEnt::Put(swapped.models[1], 0x1cc, 2);
        Check(!meshpose::Read(swapped.object.data(), 3, read), "a record whose node has another index: refused");
        FakeEnt rootless(world);
        FakeEnt::Put(rootless.root, 0x29c, 2);
        Check(!meshpose::Read(rootless.object.data(), 3, read), "a root with another node count: refused");
        FakeEnt broken(world);
        float nan = NAN;
        memcpy(broken.instances[1].data() + 0x90 + 4 * 13, &nan, 4);
        Check(!meshpose::Read(broken.object.data(), 3, read), "a matrix with a NaN: refused");
        FakeEnt projective(world);
        float one = 1;
        memcpy(projective.instances[2].data() + 0x90 + 4 * 3, &one, 4);
        Check(!meshpose::Read(projective.object.data(), 3, read), "a matrix that is not affine: refused");
        FakeEnt unlinked(world);
        FakeEnt::PutPointer(unlinked.records, 1 * 48 + 0x24, nullptr);
        Check(!meshpose::Read(unlinked.object.data(), 3, read), "a record without an instance: refused");
    }

    // The installed game and packs.
    {
        // Real VirtualQuery boundaries, not a stub that declares every pointer
        // readable. Cached regions must never bridge a protected page.
        SYSTEM_INFO info{};GetSystemInfo(&info);const size_t page=info.dwPageSize;
        auto* memory=static_cast<unsigned char*>(VirtualAlloc(nullptr,page*3,MEM_RESERVE|MEM_COMMIT,PAGE_READWRITE));
        Check(memory!=nullptr,"allocate native protection-boundary fixture");
        if(memory) {
            DWORD old=0;
            Check(VirtualProtect(memory+page,page,PAGE_NOACCESS,&old)!=0,"protect middle page");
            {
                meshpose::ReadableRegions readable;
                Check(readable(memory,16) && readable(memory+page-16,16),"readable bytes at both ends of one native region");
                Check(readable.queries==1,"multiple checks in one committed region use one OS query");
                Check(!readable(memory+page-8,16) && !readable(memory+page,1) && readable(memory+2*page,16),
                      "no-access region and ranges crossing into it stay refused; next readable region survives");
                Check(!readable(nullptr,16) && !readable(memory,(std::numeric_limits<size_t>::max)()),"null and overflowing ranges stay refused");
            }
            Check(VirtualProtect(memory,page,PAGE_NOACCESS,&old)!=0,"change protection between snapshots");
            meshpose::ReadableRegions fresh;
            Check(!fresh(memory,16),"a new snapshot re-queries protections instead of keeping a stale readable region");
            VirtualFree(memory,0,MEM_RELEASE);
        }
        {
            // T-1100: a frame visits many objects, each in its own region, and
            // visits them again for the next mark. Twenty regions revisited in
            // the same order cost one OS query each, not one per visit.
            std::vector<unsigned char*> blocks;
            for(int i=0;i<20;++i)
                if(auto* block=static_cast<unsigned char*>(VirtualAlloc(nullptr,page,MEM_RESERVE|MEM_COMMIT,PAGE_READWRITE)))blocks.push_back(block);
            Check(blocks.size()==20,"allocate twenty separate native regions");
            meshpose::ReadableRegions readable;bool all=true;
            for(int pass=0;pass<3;++pass)for(auto* block:blocks)all=readable(block+64,16) && all;
            Check(all && readable.queries==blocks.size(),"twenty regions revisited in a cycle cost one OS query each");
            printf("  20 regions x 3 visits: %u VirtualQuery calls\n",readable.queries);
            for(auto* block:blocks)VirtualFree(block,0,MEM_RELEASE);
        }
        {
            // T-1100: corpses drawn in one render frame share one cache; a new
            // frame epoch or 1 ms later starts empty and sees changed protection.
            auto* block=static_cast<unsigned char*>(VirtualAlloc(nullptr,page,MEM_RESERVE|MEM_COMMIT,PAGE_READWRITE));
            Check(block!=nullptr,"allocate burst-cache region");
            if(block) {
                meshpose::BurstRegions burst;
                const auto t0=std::chrono::steady_clock::now();
                auto& first=burst.For(7,t0);
                Check(first(block,16) && first.queries==1,"the first draw of a frame asks the OS once");
                auto& second=burst.For(7,t0+std::chrono::microseconds(500));
                Check(&second==&first && second(block+32,16) && second.queries==1,"a second draw in the same frame reuses the region");
                DWORD old=0;Check(VirtualProtect(block,page,PAGE_NOACCESS,&old)!=0,"protect burst-cache region");
                Check(!burst.For(8,t0+std::chrono::microseconds(600))(block,16),"a new frame epoch asks again and sees the protection");
                Check(VirtualProtect(block,page,PAGE_READWRITE,&old)!=0,"unprotect burst-cache region");
                Check(burst.For(8,t0+std::chrono::microseconds(700))(block,16),"the same frame re-asks after a refused range");
                Check(VirtualProtect(block,page,PAGE_NOACCESS,&old)!=0,"protect burst-cache region again");
                Check(!burst.For(8,t0+std::chrono::milliseconds(3))(block,16),"a cache older than 1 ms asks again even in the same epoch");
                Check(VirtualProtect(block,page,PAGE_READWRITE,&old)!=0,"unprotect burst-cache region again");
                Check(burst.For(8,t0+std::chrono::microseconds(3200))(block,16),"the fresh cache holds the readable region");
                Check(VirtualProtect(block,page,PAGE_NOACCESS,&old)!=0,"protect burst-cache region a third time");
                Check(!burst.For(8,t0+std::chrono::milliseconds(1))(block,16),"a clock that went back starts a fresh cache");
                VirtualFree(block,0,MEM_RELEASE);
            }
        }
        const unsigned bones=50;
        std::vector<Matrix> world(bones,kIDENTITY);for(unsigned i=0;i<bones;++i)world[i]=Body(.01f*i,1,float(i),2,3);
        FakeEnt ent(world);
        std::vector<Matrix> legacy,fast;
        unsigned legacyQueries=0;
        auto readable=[&](const void* at,size_t bytes){++legacyQueries;return messages::Readable(at,bytes);};
        meshpose::ReadableRegions regions;
        Check(meshpose::ReadWith(ent.object.data(),bones,legacy,readable) && meshpose::ReadWith(ent.object.data(),bones,fast,regions) &&
              legacy.size()==fast.size() && !memcmp(legacy.data(),fast.data(),legacy.size()*sizeof(Matrix)),
              "cached native protection checks preserve every bone matrix byte");
        Check(legacyQueries==2*bones+3 && regions.queries<legacyQueries/2,"50-bone snapshot removes most per-bone OS queries");
        printf("  50-bone snapshot: %u -> %u VirtualQuery calls, identical matrices\n",legacyQueries,regions.queries);
#ifdef NDEBUG
        constexpr int repeats=10000;
        const auto begin=std::chrono::steady_clock::now();
        for(int i=0;i<repeats;++i)meshpose::ReadWith(ent.object.data(),bones,legacy,readable);
        const auto middle=std::chrono::steady_clock::now();
        for(int i=0;i<repeats;++i)meshpose::Read(ent.object.data(),bones,fast);
        const auto end=std::chrono::steady_clock::now();
        printf("  snapshot benchmark (not game FPS): legacy %.3f us, cached %.3f us\n",
               std::chrono::duration<double,std::micro>(middle-begin).count()/repeats,
               std::chrono::duration<double,std::micro>(end-middle).count()/repeats);
#endif
    }
    if(argc > 1) {
        std::map<std::string, fs::path> files;
        std::istringstream roots(argv[1]);
        std::string root;
        while(std::getline(roots, root, ';')) {
            std::error_code ec;
            for(fs::recursive_directory_iterator it(root, fs::directory_options::skip_permission_denied, ec), end; it != end; it.increment(ec)) {
                if(ec) break;
                if(!it->is_regular_file(ec)) continue;
                auto name = it->path().filename().string();
                for(auto &c : name) c = (char)tolower((unsigned char)c);
                if(name.size() > 4 && !name.compare(name.size() - 4, 4, ".msh")) files.emplace(name, it->path());
            }
        }
        // Every skinned mesh: read, bound, and at its bind pose the rest surface.
        int skinned = 0, prepared = 0, exact = 0;
        size_t triangles = 0, bound = 0;
        std::string unprepared;
        for(const auto &file : files) {
            const std::string bytes = ReadAll(file.second);
            meshsurface::Shape s;
            if(!meshsurface::Read(bytes, 1.0f, s) || !s.skinned) continue;
            ++skinned;
            triangles += s.triangles.size();
            if(!meshsurface::PrepareSkin(bytes, 1.0f, s)) {
                if(unprepared.size() < 400) unprepared += " " + file.first.substr(0, file.first.size() - 4);
                continue;
            }
            ++prepared;
            std::vector<Matrix> movingBones=s.skin->rest;
            for(int pose=0;pose<5;++pose) {
                for(size_t bone=1;bone<movingBones.size();++bone)movingBones[bone][12]+=.03125f*static_cast<float>((bone+pose)%3);
                Check(ExactPose(s,movingBones),"installed animated surface exactly matches its pre-optimization triangles and bounds");
            }
#ifndef _DEBUG
            if(file.first=="fvtank_skel.msh") {
                auto shared=std::make_shared<meshsurface::Shape>(s);combatvisuals::SkinSurfaceCache cache;
                cache.Get(1,shared,movingBones);double times[3]={};volatile float checksum=0;
                for(int mode=0;mode<3;++mode){const auto began=std::chrono::steady_clock::now();
                    for(int hit=0;hit<300;++hit){if(mode==2){auto v=cache.Get(1,shared,movingBones);checksum=checksum+v->radius;}
                        else {meshsurface::Shape v;if(mode==0)meshsurface::LegacyPoseSkin(s,movingBones,v);else meshsurface::PoseSkin(s,movingBones,v);checksum=checksum+v.radius;}}
                    times[mode]=std::chrono::duration<double,std::micro>(std::chrono::steady_clock::now()-began).count()/300;}
                printf("  impact surface CPU fixture (real fvtank_skel, identical pose, not FPS): legacy %.3f us, shared vertices %.3f us, cached %.3f us (%zu triangles, %llu builds/%llu hits, checksum %.1f)\n",
                    times[0],times[1],times[2],s.triangles.size(),cache.builds,cache.hits,checksum);
            }
#endif
            for(const auto &t : s.skin->triangles) bound += t[0] != meshskin::kNONE ? 1 : 0;
            std::vector<Matrix> bones;
            for(const auto &r : s.skin->rest) bones.push_back(meshskin::Multiply(r, Body(2.f, 1, -30, 4, 80)));
            meshsurface::Shape posed;
            float worst = 0;
            if(meshsurface::PoseSkin(s, bones, posed, &worst) && worst < 1e-3f * (std::max)(1.f, s.radius)) ++exact;
            else printf("  bind pose off: %s (%.4f m)\n", file.first.c_str(), worst);
        }
        printf("  %d skinned meshes, %d bound to their drawn surface (%zu of %zu triangles), %d back on their rest surface at the bind pose\n", skinned, prepared,
               bound, triangles, exact);
        if(!unprepared.empty()) printf("  not bound:%s\n", unprepared.c_str());
        Check(skinned > 0 && prepared * 10 >= skinned * 9 && exact == prepared, "nearly every installed skin binds, and each poses back at its bind pose");
        if(argc > 2) {
            std::istringstream list(argv[2]);
            std::string name;
            while(std::getline(list, name, ',')) {
                const auto found = files.find(name + ".msh");
                const std::string bytes = found != files.end() ? ReadAll(found->second) : std::string();
                const float scale = 1.25f;
                meshsurface::Shape s;
                const bool ok = !bytes.empty() && meshsurface::Read(bytes, scale, s) && s.skinned && meshsurface::PrepareSkin(bytes, scale, s);
                size_t still = 0;
                float worst = 1e9f;
                bool rootAtRest = false;
                if(ok) {
                    for(const auto &t : s.skin->triangles) still += t[0] != meshskin::kNONE ? 1 : 0;
                    Matrix rootLocal{};
                    memcpy(rootLocal.data(), s.root, 64);
                    rootAtRest = SameMatrix(rootLocal, s.skin->rest[0], 1e-3f);
                    // geometryScale in the engine's matrices (bind * scale * body).
                    std::vector<Matrix> bones;
                    for(const auto &r : s.skin->rest) bones.push_back(meshskin::Multiply(meshskin::Multiply(r, Body(0, scale, 0, 0, 0)), Body(-.8f, 1, 12, -3, 7)));
                    meshsurface::Shape posed;
                    if(meshsurface::PoseSkin(s, bones, posed, &worst)) worst = Apart(posed, s, s.skin.get());
                    printf("  %s: %zu of %zu triangles bound, %u bones, root %s bone 0's bind pose, bind pose %.5f m off\n", name.c_str(), still,
                           s.triangles.size(), s.skin->bones, rootAtRest ? "is" : "is not", worst);
                }
                Check(ok && still * 100 >= s.triangles.size() * 99 && rootAtRest && worst < 2e-3f,
                      ("installed skin " + name + " binds (99%), its root is bone 0, and it poses back scaled").c_str());
            }
        }
        // Each cut of a real skin is read or refused (checked iterators in debug).
        const auto sample = files.find("fvtank_skel.msh");
        if(sample != files.end()) {
            const std::string whole = ReadAll(sample->second);
            int refusedCuts = 0;
            for(size_t n = 0; n < whole.size(); n += (n + 400 < whole.size() ? 397 : 1)) {
                meshskin::Model m;
                refusedCuts += meshskin::Read(whole.substr(0, n), m) ? 0 : 1;
            }
            meshskin::Model m;
            Check(refusedCuts > 0 && meshskin::Read(whole, m), "every cut of fvtank_skel is read or refused without reading past its end");
        }
    } else printf("NOT RUN: installed skins (game absent)\n");
    printf("%s: %d mesh skin checks, %d failed\n", g_failed ? "FAIL" : "PASS", g_passed + g_failed, g_failed);
    return g_failed ? 1 : 0;
}
