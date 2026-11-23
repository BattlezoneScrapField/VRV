// T-829/T-830: the drawn surface of a baked mesh and rays through it
// (src/shared/MeshSurface.h). argv[1], when given: the installed game and
// packs (folders split by ';'); every mesh must read or be refused without
// crashing, and the craft and buildings named in argv[2] must read.
#define _CRT_SECURE_NO_WARNINGS
#include "MeshSurface.h"
#include "MeshFixture.h"

#include <cstdio>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <map>
#include <sstream>

using namespace vrv::meshsurface;
namespace fs = std::filesystem;

static int g_failed = 0, g_passed = 0;
static void Check(bool ok, const char *what) {
    if (!ok) { printf("FAIL: %s\n", what); ++g_failed; } else ++g_passed;
}
static bool Near(float a, float b, float e = 1e-4f) { return std::fabs(a - b) <= e; }

static std::string ReadAll(const fs::path &p) {
    std::ifstream in(p, std::ios::binary);
    return in ? std::string(std::istreambuf_iterator<char>(in), {}) : std::string();
}

// A header and the stand-in for the combined mesh, as MeshFixture writes them.
// The header names the tree's first node: the tree is found by that name.
static meshfixture::Writer Start(const std::string &root = "root") {
    meshfixture::Writer w;
    w.b = "DOCB";
    w.U32(1); w.U32(1);
    while (w.b.size() < 52) w.b.push_back('\0');
    w.Name(root);
    for (int i = 0; i < 64; ++i) w.U32(0x11111111u);
    return w;
}
// MeshFixture's node with vertex colours: their count and 4 bytes each after
// the matrix (T-690).
static void ColouredNode(meshfixture::Writer &w, const std::string &name, float z, float side) {
    w.Name(name);
    w.U32(0); w.U32(1); w.U32(0x650000);
    w.Matrix(0, 0, z);
    w.U32(4);
    for (int i = 0; i < 4; ++i) w.U32(0xff808080u);
    w.U32(1);
    for (int i = 0; i < 4; ++i) w.F(0.f);
    w.U32(4);
    const float corners[4][2] = { { -1, -1 }, { 1, -1 }, { 1, 1 }, { -1, 1 } };
    for (const auto &c : corners) { w.F(c[0] * side); w.F(c[1] * side); w.F(0); w.F(0); w.F(0); w.F(1); w.F(0); w.F(0); }
    w.U32(1);
    w.U32(0); w.U32(4); w.U32(6); w.U32(0);
    w.U32(meshfixture::kMATERIAL);
    w.Name(name + ".material");
    for (int i = 0; i < 17; ++i) w.F(0.5f);
    w.U32(meshfixture::kMATERIAL_END);
    w.U32(6);
    for (int i : { 0, 1, 2, 0, 2, 3 }) w.U16((uint16_t)i);
}

int main(int argc, char **argv) {
    // MeshFixture's sample: a pad, a body, a part on it, a hidden collision
    // shape, an effect, an XSI node and a ground plate.
    Shape sample;
    Check(Read(meshfixture::Sample(), 1.0f, sample), "the sample mesh reads");
    {
        const float from[3] = { 0, 2, 10 }, back[3] = { 0, 0, -1 };
        Hit hit;
        Check(Cast(sample, from, back, 20, hit) && Near(hit.t, 10) && Near(hit.normal[2], 1) && !hit.moving,
            "a ray meets the body's face where it is drawn, its normal facing the ray");
        const float top[3] = { 0, 5, 10 };
        Check(Cast(sample, top, back, 20, hit) && Near(hit.t, 10), "a child node stands where its parent puts it");
        const float low[3] = { 0, 0, 10 };
        Check(!Cast(sample, low, back, 20, hit), "the collision shape, the pad and the effect are not drawn and stop nothing");
        Check(!Cast(sample, from, back, 9.5f, hit), "nothing past the ray's limit");
        const float behind[3] = { 0, 2, -10 }, forth[3] = { 0, 0, 1 };
        Check(Cast(sample, behind, forth, 20, hit) && Near(hit.normal[2], -1), "the back of a face stops a ray too, facing it");
        const float slow[3] = { 0, 0, -0.5f };
        Check(Cast(sample, from, slow, 40, hit) && Near(hit.t, 20), "t is in the direction's units");
        Shape big;
        const float middle[3] = { 0, 4, 10 }, scaled[3] = { 0, 10, 10 };
        Check(Read(meshfixture::Sample(), 2.0f, big) && Cast(big, middle, back, 20, hit) && Near(hit.t, 10), "geometryScale scales the model");
        Check(!Cast(sample, scaled, back, 20, hit) && Cast(big, scaled, back, 20, hit) && Near(hit.t, 10), "a scaled child moves with the scale");
        Check(sample.radius > 5 && std::isfinite(sample.radius), "the radius covers the model");
    }
    {
        auto w = Start();
        w.Node("root", 0, 0, 0, 0, false); w.U32(meshfixture::kPUSH);
        w.Node("foot", 0, 2, 0, 1, true); w.U32(meshfixture::kEND);
        w.U32(meshfixture::kSIBLING);
        w.Node("collision", 0, -12, 0, 1, true); w.U32(meshfixture::kEND);
        w.U32(meshfixture::kEND);
        w.U32(meshfixture::kEOF);
        Shape rigid;
        std::vector<vrv::meshskin::Vertex> samples;
        Check(Read(w.b, 1.0f, rigid, &samples) && samples.size() == 4,
            "rigid contact uses the drawn foot vertices once each and ignores the hidden hull");
        bool localSpace = !samples.empty();
        for(const auto& vertex : samples) {
            localSpace = localSpace && vertex.weights.size() == 1 && vertex.weights[0].bone == 1 &&
                vertex.weights[0].share == 1.0f && Near(vertex.rest[1], vertex.weights[0].local[1] + 2.0f);
        }
        Check(localSpace, "rigid contact samples stay in their moving node's local space");
    }
    // A turret and what it carries turn; the hull does not.
    {
        auto w = Start();
        w.Node("root", 0, 0, 0, 0, false); w.U32(meshfixture::kPUSH);
        w.Node("hull", 0, 0, 0, 1, true); w.U32(meshfixture::kEND);
        w.U32(meshfixture::kSIBLING);
        w.Node("turret_y", 0, 3, 0, 0.5f, true); w.U32(meshfixture::kPUSH);
        w.Node("gun", 0, 0, 2, 0.25f, true); w.U32(meshfixture::kEND);
        w.U32(meshfixture::kEND);
        w.U32(meshfixture::kEND);
        w.U32(meshfixture::kEOF);
        Shape tank;
        Check(Read(w.b, 1.0f, tank) && tank.triangles.size() == 6, "a turret mesh reads, every node");
        const float back[3] = { 0, 0, -1 };
        const float hullAt[3] = { 0, 0, 10 }, turretAt[3] = { 0, 3, 10 }, gunAt[3] = { 0, 3, 10 };
        Hit hit;
        Check(Cast(tank, hullAt, back, 20, hit) && !hit.moving, "the hull stays");
        Check(Cast(tank, turretAt, back, 20, hit) && hit.moving && Near(hit.t, 8), "the gun in front of the turret is met first and turns");
        (void)gunAt;
        const float side[3] = { 0.4f, 3.4f, 10 };
        Check(Cast(tank, side, back, 20, hit) && hit.moving && Near(hit.t, 10), "the turret turns");
    }
    // Meet: where a round met the drawn surface from its blast (T-830).
    {
        auto w = Start();
        w.Node("root", 0, 0, 0, 0, false); w.U32(meshfixture::kPUSH);
        w.Node("front", 0, 0, 1, 1, true); w.U32(meshfixture::kEND);
        w.U32(meshfixture::kSIBLING);
        w.Node("rear", 0, 0, -1, 1, true); w.U32(meshfixture::kEND);
        w.U32(meshfixture::kEND);
        w.U32(meshfixture::kEOF);
        Shape box;
        Check(Read(w.b, 1.0f, box) && !box.unfolds, "a two-faced box reads, nothing unfolds");
        const float down[3] = { 0, 0, -1 };
        float point[3] = { 9, 9, 9 };
        Hit hit;
        const float before[3] = { 0, 0, 3 };
        Check(Meet(box, before, down, 2, 6, false, hit, point) && Near(point[2], 1) && Near(hit.normal[2], 1),
            "a blast before the hull goes on along its flight to the near face");
        const float inside[3] = { 0, 0, .5f };
        Check(Meet(box, inside, down, 2, 6, false, hit, point) && Near(point[2], 1), "a blast inside the drawn hull finds the face it came through");
        const float far[3] = { 0, 0, 9 };
        Check(!Meet(box, far, down, 2, 6, false, hit, point), "nothing past `ahead`");
        const float beside[3] = { 1.5f, 0, 3 };
        Check(!Meet(box, beside, down, 2, 6, false, hit, point), "a round past the drawn edge leaves no hole on a building");
        Check(Meet(box, beside, down, 2, 6, true, hit, point) && Near(point[0], .5f) && Near(point[2], 1),
            "a round past a craft's drawn edge goes where the blast's line to the middle meets it");
        const float none[3] = { 0, 0, 0 };
        Check(!Meet(box, before, none, 2, 6, true, hit, point), "no flight, no hole");
        std::string folded = w.b;
        folded.append("\x07\0deploy", 9);
        Shape unfolding;
        Check(Read(folded, 1.0f, unfolding) && unfolding.unfolds, "a mesh with a deploy animation unfolds");
    }
    {
        auto w = Start();
        w.Node("root", 0, 0, 0, 0, false); w.U32(meshfixture::kPUSH);
        w.Node("hull", 0, 0, 0, 1, true); w.U32(meshfixture::kEND);
        w.U32(meshfixture::kSIBLING);
        w.Node("turret_y", 0, 3, 0, 0.5f, true); w.U32(meshfixture::kPUSH);
        w.Node("gun", 0, 0, 2, 0.25f, true); w.U32(meshfixture::kEND);
        w.U32(meshfixture::kEND);
        w.U32(meshfixture::kEND);
        w.U32(meshfixture::kEOF);
        Shape tank;
        const float down[3] = { 0, 0, -1 }, atGun[3] = { 0, 3, 6 };
        float point[3];
        Hit hit;
        Check(Read(w.b, 1.0f, tank) && !Meet(tank, atGun, down, 2, 10, true, hit, point), "a round met by a turning part first leaves no hole");
    }
    // Vertex colours: a count and 4 bytes each, then the planes (187 of 847
    // installed meshes have them).
    {
        auto w = Start();
        w.Node("root", 0, 0, 0, 0, false); w.U32(meshfixture::kPUSH);
        ColouredNode(w, "painted", 1, 2); w.U32(meshfixture::kEND);
        w.U32(meshfixture::kEND);
        w.U32(meshfixture::kEOF);
        Shape painted;
        const float from[3] = { 1, 1, 10 }, back[3] = { 0, 0, -1 };
        Hit hit;
        Check(Read(w.b, 1.0f, painted) && Cast(painted, from, back, 20, hit) && Near(hit.t, 9), "a node with vertex colours reads");
    }
    // T-831: render flags. Bit 0x400 hides the node itself (the terrain stamp
    // of every building), not what stands on it; a drawn "terrain" is the
    // building's ground pad, kept and marked.
    {
        auto w = Start("terrain");
        w.Node("terrain", 0, 0, 0, 30, true, "", true, 0x650400); w.U32(meshfixture::kPUSH);
        w.Node("terrain", 0, 0, 0, 10, true, "", true); w.U32(meshfixture::kPUSH);
        w.Node("body", 0, 2, 0, 1, true); w.U32(meshfixture::kEND);
        w.U32(meshfixture::kEND);
        w.U32(meshfixture::kEND);
        w.U32(meshfixture::kEOF);
        Shape building;
        Check(Read(w.b, 1.0f, building) && building.pads && building.triangles.size() == 4 && building.nodes == 3,
            "the stamp is left out, the drawn pad and the body on it are read");
        const float down[3] = { 0, -1, 0 }, above[3] = { 20, 5, 0 }, onPad[3] = { 5, 5, 3 };
        Hit hit;
        Check(!Cast(building, above, down, 20, hit), "nothing where only the hidden stamp lies");
        Check(Cast(building, onPad, down, 20, hit) && hit.pad && Near(hit.t, 5) && Near(hit.normal[1], 1), "a round from above meets the drawn pad");
        float point[3];
        const float ground[3] = { 5, -.3f, 3 };
        Check(Pad(building, ground, 1.5f, hit, point) && hit.pad && Near(point[1], 0) && Near(point[0], 5),
            "a hole on the ground under the pad goes up onto the pad");
        const float beyond[3] = { 12, 0, 3 }, low[3] = { 5, -2, 3 };
        Check(!Pad(building, beyond, 1.5f, hit, point), "no pad past its edge");
        Check(!Pad(building, low, 1.5f, hit, point), "no pad further than span from the ground");
        const float front[3] = { 0, 2, 5 }, back[3] = { 0, 0, -1 };
        Check(Cast(building, front, back, 10, hit) && !hit.pad && Cast(building, onPad, down, 20, hit, true) && hit.pad, "pads only meets the pad");
        Shape plate;
        auto p = Start("terrain");
        p.Node("terrain", 0, 0, 0, 10, true, "", true, 0x650400); p.U32(meshfixture::kPUSH);
        p.Node("terrain", 0, .1f, 0, 10, true, "", true); p.U32(meshfixture::kPUSH);
        p.Node("hp_com", 0, 0, 0, 0, false); p.U32(meshfixture::kEND);
        p.U32(meshfixture::kEND);
        p.U32(meshfixture::kEND);
        p.U32(meshfixture::kEOF);
        Check(Read(p.b, 1.0f, plate) && plate.pads && plate.triangles.size() == 2, "a base plate (a drawn pad and nothing else) reads");
    }
    // T-831: the model's own animations. Tracks in a non-deploy animation move
    // their node and all below it; deploy only unfolds; a moving bone means a
    // skin nothing here can place.
    {
        auto animation = [](meshfixture::Writer &w, const std::string &name, uint32_t nodes, std::initializer_list<uint32_t> tracks) {
            w.Name(name);
            w.F(0); w.F(3); w.F(3); w.U32(nodes);
            // A turn only (flag 2): none, or 30 degrees about y.
            auto pose = [&w](float time, bool turned) {
                w.F(time); w.U32(2); w.F(turned ? .966f : 1.f); w.F(0); w.F(turned ? .259f : 0.f); w.F(0); w.F(0); w.F(0); w.F(0);
            };
            for (uint32_t i = 0; i < nodes; ++i) pose(0, false);
            w.U32((uint32_t)tracks.size());
            // "loop" holds its nodes where the tree has them.
            for (uint32_t node : tracks) { w.U32(node); w.F(3); w.U32(2); pose(0, false); pose(1, name != "loop"); }
        };
        auto model = [&](std::initializer_list<std::pair<const char *, std::initializer_list<uint32_t>>> animations, bool bone) {
            meshfixture::Writer w;
            w.b = "DOCB";
            w.U32(1); w.U32(1);
            while (w.b.size() < 52) w.b.push_back('\0');
            w.Name("root");
            for (int i = 0; i < 8; ++i) w.U32(0x11111111u);
            const uint32_t nodes = bone ? 6 : 5;
            for (const auto &a : animations) animation(w, a.first, nodes, a.second);
            for (int i = 0; i < 8; ++i) w.U32(0x11111111u);
            w.Node("root", 0, 0, 0, 0, false); w.U32(meshfixture::kPUSH);
            w.Node("hull", 0, 0, 0, 1, true); w.U32(meshfixture::kEND);
            w.U32(meshfixture::kSIBLING);
            w.Node("wing", 3, 0, 0, .5f, true); w.U32(meshfixture::kPUSH);
            w.Node("tip", 1, 0, 0, .25f, true); w.U32(meshfixture::kEND);
            w.U32(meshfixture::kEND);
            w.U32(meshfixture::kSIBLING);
            w.Node("hp_gun_1", 0, 1, 0, 0, false); w.U32(meshfixture::kEND);
            if (bone) { w.U32(meshfixture::kSIBLING); w.Node("jnt_wing", 2, 0, 0, 0, false); w.U32(meshfixture::kEND); }
            w.U32(meshfixture::kEND);
            w.U32(meshfixture::kEOF);
            return w.b;
        };
        const float back[3] = { 0, 0, -1 }, atHull[3] = { 0, .5f, 10 }, atWing[3] = { 3, .25f, 10 }, atTip[3] = { 4, .1f, 10 };
        Hit hit;
        Shape still;
        Check(Read(model({}, false), 1.0f, still) && still.nodes == 5 && !still.animated && Cast(still, atWing, back, 20, hit) && !hit.moving,
            "without animations the wing stays");
        Shape flying;
        Check(Read(model({ { "neutral", { 2 } }, { "forward", { 2, 4 } } }, false), 1.0f, flying) && flying.animations == 2 && flying.animated == 2 &&
                  !flying.skinned && !flying.unfolds,
            "two animations read: the wing and a hardpoint move, no bone");
        Check(Cast(flying, atWing, back, 20, hit) && hit.moving, "an animated wing moves");
        Check(Cast(flying, atTip, back, 20, hit) && hit.moving, "what the wing carries moves with it");
        Check(Cast(flying, atHull, back, 20, hit) && !hit.moving, "the hull stays");
        float point[3];
        const float before[3] = { 3, .25f, 3 };
        Check(!Meet(flying, before, back, 2, 6, true, hit, point), "a round met by the animated wing leaves no hole");
        Shape unfolding;
        Check(Read(model({ { "deploy", { 1, 2 } } }, false), 1.0f, unfolding) && unfolding.unfolds && !unfolding.animated &&
                  Cast(unfolding, atHull, back, 20, hit) && !hit.moving,
            "deploy unfolds and moves nothing of the folded shape");
        Shape skinned;
        Check(Read(model({ { "neutral", { 5 } } }, true), 1.0f, skinned) && skinned.skinned && Cast(skinned, atHull, back, 20, hit) && hit.moving,
            "a moving bone: the whole skin is unplaced");
        Shape holding;
        Check(Read(model({ { "loop", { 1 } } }, false), 1.0f, holding) && holding.animations == 1 && !holding.animated &&
                  Cast(holding, atHull, back, 20, hit) && !hit.moving,
            "a track that holds the tree's own pose moves nothing");
        Shape restingBone;
        Check(Read(model({}, true), 1.0f, restingBone) && !restingBone.skinned && Cast(restingBone, atHull, back, 20, hit) && !hit.moving,
            "a bone no animation moves changes nothing");
        std::string cut = model({ { "neutral", { 2 } } }, false);
        const size_t tracks = cut.find(std::string("neutral\0", 8));
        Check(tracks != std::string::npos, "the fixture names its animation");
        if (tracks != std::string::npos) {
            // A track naming node 9 of 5: the record does not hold together.
            const size_t node = tracks + 8 + 16 + 5 * 36 + 4;
            const uint32_t nine = 9;
            memcpy(&cut[node], &nine, 4);
            Shape broken;
            Check(Read(cut, 1.0f, broken) && !broken.animations && Cast(broken, atWing, back, 20, hit) && !hit.moving,
                "an animation that does not hold together is not one");
        }
    }
    // T-843: a model that unfolds also has its deployed shape, deploy's last
    // frame: an arm folded at z -12 stands at z 4 (a place key), or turned a
    // quarter about y (a turn key); a key after the last frame wraps and is
    // ignored; a track without a key on the last frame leaves its node unknown
    // (moving); a bone deploy moves bends a skin (no deployed shape).
    {
        struct Key { float time; uint32_t flags; float q[4]; float p[3]; };
        struct Track { uint32_t node; std::vector<Key> keys; };
        auto key = [](meshfixture::Writer &w, const Key &k) {
            w.F(k.time); w.U32(k.flags);
            for (float v : k.q) w.F(v);
            for (float v : k.p) w.F(v);
        };
        // The tree: root, hull (z 0), arm (z -12) carrying tip (x 1), [bone].
        const float rests[5][3] = { { 0, 0, 0 }, { 0, 0, 0 }, { 0, 0, -12 }, { 1, 0, 0 }, { 2, 0, 0 } };
        auto model = [&](const std::vector<std::pair<std::string, std::vector<Track>>> &animations, bool bone, bool pad = false) {
            meshfixture::Writer w;
            w.b = "DOCB";
            w.U32(1); w.U32(1);
            while (w.b.size() < 52) w.b.push_back('\0');
            w.Name("root");
            for (int i = 0; i < 8; ++i) w.U32(0x11111111u);
            const uint32_t nodes = bone ? 5 : 4;
            for (const auto &a : animations) {
                w.Name(a.first);
                w.F(0); w.F(3); w.F(3); w.U32(nodes);
                for (uint32_t i = 0; i < nodes; ++i) key(w, { 0, 3, { 1, 0, 0, 0 }, { rests[i][0], rests[i][1], rests[i][2] } });
                w.U32((uint32_t)a.second.size());
                for (const Track &t : a.second) {
                    w.U32(t.node); w.F(3); w.U32((uint32_t)t.keys.size());
                    for (const Key &k : t.keys) key(w, k);
                }
            }
            for (int i = 0; i < 8; ++i) w.U32(0x11111111u);
            w.Node("root", 0, 0, 0, 0, false); w.U32(meshfixture::kPUSH);
            w.Node(pad ? "terrain" : "hull", 0, 0, 0, 1, true); w.U32(meshfixture::kEND);
            w.U32(meshfixture::kSIBLING);
            w.Node("arm", 0, 0, -12, 1, true); w.U32(meshfixture::kPUSH);
            w.Node("tip", 1, 0, 0, .25f, true); w.U32(meshfixture::kEND);
            w.U32(meshfixture::kEND);
            if (bone) { w.U32(meshfixture::kSIBLING); w.Node("jnt_arm", 2, 0, 0, 0, false); w.U32(meshfixture::kEND); }
            w.U32(meshfixture::kEND);
            w.U32(meshfixture::kEOF);
            return w.b;
        };
        const Key folded{ 0, 1, { 1, 0, 0, 0 }, { 0, 0, -12 } }, out{ 3, 1, { 1, 0, 0, 0 }, { 0, 0, 4 } }, wrap{ 4, 1, { 1, 0, 0, 0 }, { 0, 0, -12 } };
        const float back[3] = { 0, 0, -1 }, front[3] = { 0, .5f, 10 }, behindHull[3] = { 0, .5f, -5 }, atTip[3] = { 1.1f, .1f, 10 };
        Hit hit;
        Shape s;
        Check(Read(model({ { "deploy", { { 2, { folded, out, wrap } } } } }, false), 1.0f, s) && s.unfolds && s.deployed && s.deployed->posed == 1,
            "a model that unfolds has a deployed shape, one node posed");
        if (s.deployed) {
            const Shape &open = *s.deployed;
            Check(Cast(s, front, back, 20, hit) && Near(hit.t, 10) && !hit.moving, "folded: the arm lies behind the hull");
            Check(Cast(s, behindHull, back, 20, hit) && Near(hit.t, 7) && !hit.moving, "folded: the arm is at z -12 and still");
            Check(Cast(open, front, back, 20, hit) && Near(hit.t, 6) && !hit.moving, "deployed: the arm stands at z 4 (last frame, not the wrap key) and is still");
            Check(Cast(open, atTip, back, 20, hit) && Near(hit.t, 6) && !hit.moving, "deployed: what the arm carries comes with it");
            Check(!Cast(open, behindHull, back, 20, hit), "deployed: nothing left at z -12");
            Check(Near(open.hi[2], 4) && Near(open.lo[2], 0) && Near(s.hi[2], 0) && Near(s.lo[2], -12) && open.radius < s.radius,
                "the deployed box is the deployed pose's");
            Check(!open.deployed && !open.unfolds, "the deployed shape is not folded again");
        }
        Shape scaled;
        const float far[3] = { 0, 1, 20 };
        Check(Read(model({ { "deploy", { { 2, { folded, out } } } } }, false), 2.0f, scaled) && scaled.deployed && Cast(*scaled.deployed, far, back, 40, hit) &&
                  Near(hit.t, 12),
            "geometryScale scales the deployed shape too");
        const float h = .70710678f;
        const Key quarter{ 3, 2, { h, 0, h, 0 }, { 0, 0, 0 } };
        Shape turned;
        const float side[3] = { 5, .5f, -12 }, west[3] = { -1, 0, 0 };
        Check(Read(model({ { "deploy", { { 2, { folded, quarter } } } } }, false), 1.0f, turned) && turned.deployed &&
                  Cast(*turned.deployed, side, west, 20, hit) && Near(hit.t, 5) && Near(hit.normal[0], 1) && !hit.moving && !Cast(turned, side, west, 20, hit),
            "a turn key turns the node (rows from the quaternion), the place from the animation's rest pose");
        Shape unknown;
        const Key early{ 1, 1, { 1, 0, 0, 0 }, { 0, 0, 4 } };
        Check(Read(model({ { "deploy", { { 2, { folded, early } } } } }, false), 1.0f, unknown) && unknown.deployed &&
                  Cast(*unknown.deployed, behindHull, back, 20, hit) && hit.moving && Cast(*unknown.deployed, front, back, 20, hit) && !hit.moving,
            "a deploy track without a key on the last frame: that node is unknown (moving), the rest still");
        Shape flapping;
        const Key flap0{ 0, 2, { 1, 0, 0, 0 }, { 0, 0, 0 } }, flap1{ 1, 2, { .966f, 0, .259f, 0 }, { 0, 0, 0 } };
        Check(Read(model({ { "deploy", { { 2, { folded, out } } } }, { "neutral", { { 3, { flap0, flap1 } } } } }, false), 1.0f, flapping) &&
                  flapping.deployed && Cast(*flapping.deployed, atTip, back, 20, hit) && hit.moving && Cast(*flapping.deployed, front, back, 20, hit) && !hit.moving,
            "another animation still moves its node in the deployed shape");
        // ibscav01: "loop" holds its body where deploy leaves it.
        Shape looping;
        const Key hold0{ 0, 1, { 1, 0, 0, 0 }, { 0, 0, 4 } }, hold1{ 1, 1, { 1, 0, 0, 0 }, { 0, 0, 4 } }, away{ 0, 1, { 1, 0, 0, 0 }, { 0, 0, 2 } };
        Check(Read(model({ { "deploy", { { 2, { folded, out } } } }, { "loop", { { 2, { hold0, hold1 } } } } }, false), 1.0f, looping) &&
                  looping.deployed && Cast(looping, behindHull, back, 20, hit) && hit.moving && Cast(*looping.deployed, front, back, 20, hit) &&
                  Near(hit.t, 6) && !hit.moving,
            "an animation holding a node where deploy leaves it: off the tree (moving folded), still once deployed");
        Shape nearly;
        const Key close0{ 0, 1, { 1, 0, 0, 0 }, { 0, .032f, 4 } }, close1{ 1, 1, { 1, 0, 0, 0 }, { 0, .032f, 4 } };
        Check(Read(model({ { "deploy", { { 2, { folded, out } } } }, { "loop", { { 2, { close0, close1 } } } } }, false), 1.0f, nearly) &&
                  nearly.deployed && Cast(*nearly.deployed, front, back, 20, hit) && !hit.moving,
            "held 3.2 cm from deploy's last key (ibscav01): the same place");
        Shape restless;
        Check(Read(model({ { "loop", { { 2, { away } } } }, { "deploy", { { 2, { folded, out } } } } }, false), 1.0f, restless) && restless.deployed &&
                  Cast(*restless.deployed, front, back, 20, hit) && Near(hit.t, 6) && hit.moving,
            "an animation holding it elsewhere (before deploy in the file) moves it in the deployed shape");
        Shape bent;
        const Key boneOut{ 3, 1, { 1, 0, 0, 0 }, { 2, 3, 0 } };
        Check(Read(model({ { "deploy", { { 4, { { 0, 1, { 1, 0, 0, 0 }, { 2, 0, 0 } }, boneOut } } } } }, true), 1.0f, bent) && bent.unfolds && !bent.deployed,
            "deploy moving a bone: no deployed shape");
        Shape stillPad, movingPad;
        const Key padOut{ 3, 1, { 1, 0, 0, 0 }, { 0, 2, 0 } };
        Check(Read(model({ { "deploy", { { 4, { { 0, 1, { 1, 0, 0, 0 }, { 2, 0, 0 } }, boneOut } } } } }, true, true), 1.0f, stillPad) &&
            stillPad.unfolds && !stillPad.deployed && stillPad.pads && !stillPad.padMovedOnDeploy,
            "deploy moving only an upper bone leaves a drawn ground pad stationary");
        Check(Read(model({ { "deploy", { { 1, { { 0, 1, { 1, 0, 0, 0 }, { 0, 0, 0 } }, padOut } }, { 4, { { 0, 1, { 1, 0, 0, 0 }, { 2, 0, 0 } }, boneOut } } } } }, true, true), 1.0f, movingPad) &&
            movingPad.unfolds && !movingPad.deployed && movingPad.pads && movingPad.padMovedOnDeploy,
            "deploy moving the pad node marks its ground pad as moving");
        Shape still;
        Check(Read(model({}, false), 1.0f, still) && !still.unfolds && !still.deployed, "no deploy, no deployed shape");
    }
    // T-831: a hole holds where its whole width lies on still, drawn surface.
    {
        auto w = Start();
        w.Node("root", 0, 0, 0, 0, false); w.U32(meshfixture::kPUSH);
        w.Node("hull", 0, 0, 0, 1, true); w.U32(meshfixture::kEND);
        w.U32(meshfixture::kSIBLING);
        w.Node("turret", 3, 0, 0, 1, true); w.U32(meshfixture::kEND);
        w.U32(meshfixture::kEND);
        w.U32(meshfixture::kEOF);
        Shape s;
        Check(Read(w.b, 1.0f, s), "a hull and a turret read");
        const float out[3] = { 0, 0, 1 }, middle[3] = { 0, 0, 0 }, edge[3] = { .9f, 0, 0 }, turret[3] = { 3, 0, 0 };
        Check(Holds(s, middle, out, .3f, .12f), "a hole in the middle of a face holds");
        Check(!Holds(s, edge, out, .3f, .12f), "a hole over the edge does not");
        Check(Holds(s, edge, out, .05f, .12f), "a small one by the edge does");
        Check(!Holds(s, turret, out, .3f, .12f), "a hole on a turning part does not");
        const float none[3] = { 0, 0, 0 };
        Check(!Holds(s, middle, none, .3f, .12f) && !Holds(s, middle, out, 0, .12f), "no normal or no width: no hole");
        const float near75[3] = { .75f, 0, 0 }, near82[3] = { .82f, 0, 0 };
        Check(Fit(s, middle, out, .3f, .12f) == 1 && Fit(s, near75, out, .3f, .12f) == .7f && Fit(s, near82, out, .3f, .12f) == .5f &&
              Fit(s, edge, out, .3f, .12f) == 0 && Fit(s, turret, out, .3f, .12f) == 0, "nearer the edge a hole shrinks to fit, over it none");
    }
    Shape none;
    Check(!Read("nothing", 1.0f, none) && !Read(meshfixture::Sample(), 0.0f, none), "no mesh, no scale: refused");
    {
        // Each cut is read or refused; the debug build's checked iterators
        // catch a read past the end.
        const std::string whole = meshfixture::Sample();
        int refusedCuts = 0;
        for (size_t n = 0; n < whole.size(); ++n) { Shape s; refusedCuts += Read(whole.substr(0, n), 1.0f, s) ? 0 : 1; }
        Check(refusedCuts > 0, "every truncation is read or refused without reading past the end");
    }

    // The installed game and packs.
    if (argc > 1) {
        std::map<std::string, fs::path> files;
        std::istringstream roots(argv[1]);
        std::string root;
        while (std::getline(roots, root, ';')) {
            std::error_code ec;
            for (fs::recursive_directory_iterator it(root, fs::directory_options::skip_permission_denied, ec), end; it != end; it.increment(ec)) {
                if (ec) break;
                if (!it->is_regular_file(ec)) continue;
                auto name = it->path().filename().string();
                for (auto &c : name) c = (char)tolower((unsigned char)c);
                if (name.size() > 4 && !name.compare(name.size() - 4, 4, ".msh")) files.emplace(name, it->path());
            }
        }
        int read = 0, refused = 0, turning = 0, animated = 0, skinned = 0, padded = 0, unfolding = 0, deployed = 0;
        size_t triangles = 0;
        std::string skins;
        for (const auto &file : files) {
            Shape s;
            if (!Read(ReadAll(file.second), 1.0f, s)) { if (++refused <= 12) printf("  refused: %s\n", file.first.c_str()); continue; }
            ++read; triangles += s.triangles.size();
            bool moves = false;
            for (const auto &t : s.triangles) moves = moves || t.moving;
            turning += moves ? 1 : 0;
            animated += s.animated ? 1 : 0;
            padded += s.pads ? 1 : 0;
            unfolding += s.unfolds ? 1 : 0;
            deployed += s.deployed ? 1 : 0;
            if (s.skinned) { if (++skinned <= 40) skins += " " + file.first.substr(0, file.first.size() - 4); }
            if (!std::isfinite(s.radius) || !(s.radius > 0)) { printf("  no size: %s\n", file.first.c_str()); ++g_failed; }
        }
        printf("  %d meshes read (%zu triangles, %d with moving parts, %d animated, %d with drawn pads), %d refused\n", read, triangles, turning,
            animated, padded, refused);
        printf("  %d skinned (no still surface):%s%s\n", skinned, skins.c_str(), skinned > 40 ? " ..." : "");
        printf("  %d unfold, %d of them with a known deployed pose (T-843)\n", unfolding, deployed);
        Check(read > 0 && refused * 20 < read, "nearly every installed mesh reads");
        if (argc > 2) {
            std::istringstream list(argv[2]);
            std::string name;
            while (std::getline(list, name, ',')) {
                const auto found = files.find(name + ".msh");
                Shape s;
                const bool ok = found != files.end() && Read(ReadAll(found->second), 1.0f, s);
                int moving = 0, pads = 0;
                for (const auto &t : s.triangles) { moving += t.moving ? 1 : 0; pads += t.pad ? 1 : 0; }
                if (ok) printf("  %s: %zu triangles (%d moving, %d pad), %d nodes, %d animations moving %d%s%s, box %.2f %.2f %.2f .. %.2f %.2f %.2f, radius %.2f\n",
                    name.c_str(), s.triangles.size(), moving, pads, s.nodes, s.animations, s.animated, s.skinned ? ", skinned" : "", s.unfolds ? ", unfolds" : "",
                    s.lo[0], s.lo[1], s.lo[2], s.hi[0], s.hi[1], s.hi[2], s.radius);
                Check(ok, ("installed mesh " + name + " reads").c_str());
            }
        }
        // T-843: models the engine draws unfolded once built (extractors):
        // their deployed shape must read, with still surface to hold holes.
        if (argc > 3) {
            std::istringstream list(argv[3]);
            std::string name;
            while (std::getline(list, name, ',')) {
                const auto found = files.find(name + ".msh");
                Shape s;
                const bool ok = found != files.end() && Read(ReadAll(found->second), 1.0f, s) && s.unfolds && s.deployed;
                int still = 0;
                if (ok) {
                    const Shape &open = *s.deployed;
                    for (const auto &t : open.triangles) still += t.moving ? 0 : 1;
                    printf("  %s deployed: %zu triangles (%d still), %d nodes posed, box %.2f %.2f %.2f .. %.2f %.2f %.2f (folded %.2f %.2f %.2f .. %.2f %.2f %.2f)\n",
                        name.c_str(), open.triangles.size(), still, open.posed, open.lo[0], open.lo[1], open.lo[2], open.hi[0], open.hi[1], open.hi[2],
                        s.lo[0], s.lo[1], s.lo[2], s.hi[0], s.hi[1], s.hi[2]);
                }
                Check(ok && still > 0 && s.deployed->posed > 0, ("installed mesh " + name + " has a deployed shape with still surface").c_str());
            }
        }
    }
    printf("%s: %d mesh surface checks, %d failed\n", g_failed ? "FAIL" : "PASS", g_passed + g_failed, g_failed);
    return g_failed ? 1 : 0;
}
