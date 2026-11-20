// T-679: the LOD maker (MeshLod.cpp). A baked mesh written back must be the
// engine's own layout (checked against a bake the engine made of a one-node
// .xsi), and with the game installed every mesh it has must read or be
// refused for a reason, and every model big enough must get two coarser
// meshes that read back and stay inside it.
// Args: [roots separated by ;]. VRV_LOD_OUT=<folder> VRV_LOD_MODELS=a,b writes those models' levels there.
#include "MeshLod.h"
#include "WreckModel.h"
#include "EngineLodGate.h"
#include "RuntimeAi.h"
#include <algorithm>
#include <cctype>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <map>
#include <limits>
#include <sstream>
#include <string>
#include <vector>

using namespace vrv::meshlod;
namespace fs = std::filesystem;

static int failures = 0;
#define CHECK(x) do { if(!(x)) { std::printf("FAIL %s:%d %s\n", __FILE__, __LINE__, #x); ++failures; } } while(0)

// The engine's bake of t676q1.xsi (T-676 probe): one triangle, one material, one node.
static const unsigned char kENGINE_BAKE[1046] = {
    0x44, 0x4f, 0x43, 0x42, 0x01, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xc7, 0x92, 0x7e, 0x7d,
    0xe2, 0x03, 0x00, 0x00, 0x07, 0x00, 0x74, 0x36, 0x37, 0x36, 0x71, 0x31, 0x00, 0x00, 0x00, 0xb0, 0x40, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0xc0, 0x00, 0x00, 0xa0,
    0x40, 0x00, 0x00, 0xd0, 0x40, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x40, 0x40, 0x00, 0x00, 0x40, 0x40, 0x00, 0x00, 0x60, 0x40, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x80, 0x3f, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0xe0, 0xc0, 0x00, 0x00, 0x00, 0x41, 0x00, 0x00, 0x20, 0x41, 0x00, 0x00, 0x80, 0xc0, 0x00, 0x00, 0xa0,
    0x40, 0x00, 0x00, 0xc0, 0x40, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00, 0x00, 0x40, 0x00, 0x00, 0x40, 0x40, 0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80,
    0xbf, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x9a, 0x99, 0x19, 0x3f, 0xcd, 0xcc, 0x4c, 0x3f, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x3f, 0xcc, 0xcc, 0xcc, 0x3e, 0x9a, 0x99, 0x99,
    0x3e, 0x9a, 0x99, 0x19, 0x3f, 0xcd, 0xcc, 0xcc, 0x3d, 0xcd, 0xcc, 0x4c, 0x3f, 0x03, 0x00, 0x00, 0x00, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
    0xff, 0xff, 0xff, 0xff, 0xff, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x02, 0x00, 0x00, 0x00, 0x01, 0x00, 0x02, 0x00, 0x00,
    0x00, 0x01, 0x00, 0x02, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x65, 0x00, 0x03, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x3e, 0x51, 0x09,
    0x97, 0x0c, 0x00, 0x6d, 0x61, 0x74, 0x32, 0x39, 0x35, 0x65, 0x31, 0x30, 0x39, 0x39, 0x00, 0x00, 0x00, 0x00, 0x3f, 0x00, 0x00, 0x80, 0x3e, 0x00,
    0x00, 0x00, 0x3e, 0x00, 0x00, 0x80, 0x3f, 0x66, 0x66, 0x66, 0x3f, 0xcd, 0xcc, 0x4c, 0x3f, 0x33, 0x33, 0x33, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00,
    0x00, 0x00, 0x42, 0xcd, 0xcc, 0xcc, 0x3d, 0xcd, 0xcc, 0x4c, 0x3e, 0x9a, 0x99, 0x99, 0x3e, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x3f, 0x3f, 0x51, 0x09, 0x97, 0x03, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x80, 0x3f, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x3f, 0x00,
    0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x3e, 0x51, 0x09,
    0x97, 0x0c, 0x00, 0x6d, 0x61, 0x74, 0x32, 0x39, 0x35, 0x65, 0x31, 0x30, 0x39, 0x39, 0x00, 0x00, 0x00, 0x00, 0x3f, 0x00, 0x00, 0x80, 0x3e, 0x00,
    0x00, 0x00, 0x3e, 0x00, 0x00, 0x80, 0x3f, 0x66, 0x66, 0x66, 0x3f, 0xcd, 0xcc, 0x4c, 0x3f, 0x33, 0x33, 0x33, 0x3f, 0x00, 0x00, 0x80, 0x3f, 0x00,
    0x00, 0x00, 0x42, 0xcd, 0xcc, 0xcc, 0x3d, 0xcd, 0xcc, 0x4c, 0x3e, 0x9a, 0x99, 0x99, 0x3e, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x3f, 0x3f, 0x51, 0x09, 0x97, 0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x02,
    0x00, 0x01, 0x00, 0x00, 0x00, 0xf2, 0x04, 0x35, 0xbf, 0xf2, 0x04, 0x35, 0xbf, 0x00, 0x00, 0x00, 0x00, 0xf2, 0x04, 0x35, 0x3f, 0x01, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80,
    0x3f, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x80, 0x00, 0x00, 0x00, 0x80, 0x00, 0x00, 0x00, 0x80, 0x00, 0x00, 0x80, 0x3f, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x07, 0x00, 0x74, 0x36, 0x37, 0x36, 0x71, 0x31, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x65, 0x00, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x80, 0x3f, 0x00, 0x00, 0x00, 0x00, 0x01, 0x00, 0x00, 0x00, 0xf4, 0x04, 0x35, 0xbf, 0xf4, 0x04, 0x35, 0xbf, 0x00, 0x00, 0x00, 0x00, 0xf4, 0x04,
    0x35, 0x3f, 0x03, 0x00, 0x00, 0x00, 0x00, 0x00, 0xe0, 0xc0, 0x00, 0x00, 0x00, 0x41, 0x00, 0x00, 0x20, 0x41, 0x00, 0x00, 0x80, 0xbf, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x3f, 0xcc, 0xcc, 0xcc, 0x3e, 0x00, 0x00, 0x80, 0xc0, 0x00, 0x00, 0xa0, 0x40, 0x00, 0x00,
    0xc0, 0x40, 0x00, 0x00, 0x00, 0x80, 0x9a, 0x99, 0x19, 0x3f, 0xcd, 0xcc, 0x4c, 0x3f, 0x9a, 0x99, 0x99, 0x3e, 0x9a, 0x99, 0x19, 0x3f, 0x00, 0x00,
    0x80, 0xbf, 0x00, 0x00, 0x00, 0x40, 0x00, 0x00, 0x40, 0x40, 0x00, 0x00, 0x00, 0x80, 0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x00, 0x00, 0xcd, 0xcc,
    0xcc, 0x3d, 0xcd, 0xcc, 0x4c, 0x3f, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x3e, 0x51, 0x09, 0x97, 0x0c, 0x00, 0x6d, 0x61, 0x74, 0x32, 0x39, 0x35, 0x65, 0x31, 0x30, 0x39, 0x39, 0x00, 0x00, 0x00, 0x00, 0x3f,
    0x00, 0x00, 0x80, 0x3e, 0x00, 0x00, 0x00, 0x3e, 0x00, 0x00, 0x80, 0x3f, 0x66, 0x66, 0x66, 0x3f, 0xcd, 0xcc, 0x4c, 0x3f, 0x33, 0x33, 0x33, 0x3f,
    0x00, 0x00, 0x80, 0x3f, 0x00, 0x00, 0x00, 0x42, 0xcd, 0xcc, 0xcc, 0x3d, 0xcd, 0xcc, 0x4c, 0x3e, 0x9a, 0x99, 0x99, 0x3e, 0x00, 0x00, 0x80, 0x3f,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80, 0x3f, 0x3f, 0x51, 0x09, 0x97, 0x03, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x01, 0x00, 0x02, 0x00, 0x64, 0xb8, 0x3e, 0xa9, 0xf1, 0x47, 0xbb, 0xe3
};

static void EngineLayout() {
    const std::string bake((const char *)kENGINE_BAKE, sizeof(kENGINE_BAKE));
    Mesh mesh; std::string why;
    CHECK(Read(bake, mesh, why));
    CHECK(mesh.parts.size() == 1);
    if(mesh.parts.size() != 1) return;
    CHECK(mesh.parts[0].vertices.size() == 3 && mesh.parts[0].indices.size() == 3);
    CHECK(mesh.parts[0].material == "mat295e1099");
    const std::string written = Write(mesh, "t676q1");
    CHECK(written.size() == bake.size());
    if(written.size() != bake.size()) return;
    // Word for word; floats may differ in the last bits (the engine's planes) and in the sign of a zero.
    size_t differ = 0;
    for(size_t i = 0; i < bake.size(); ++i) {
        if(bake[i] == written[i]) continue;
        bool close = false;
        for(size_t s = i >= 3 ? i - 3 : 0; !close && s <= i && s + 4 <= bake.size(); ++s) {
            float a = 0, b = 0; memcpy(&a, &bake[s], 4); memcpy(&b, &written[s], 4);
            if(std::isfinite(a) && std::isfinite(b) && std::fabs(a - b) <= 1e-6f) { close = true; i = s + 3; }
        }
        if(!close) { ++differ; std::printf("byte %zu: engine %02x, written %02x\n", i, (unsigned char)bake[i], (unsigned char)written[i]); }
    }
    CHECK(differ == 0);
}

// T-681 (the LOD's texture "broken", the owner): with a colour per position
// the lists are one vertex list and a face's words 4-9 do not index them;
// without colours they do.
static void Layouts() {
    const std::string bake((const char *)kENGINE_BAKE, sizeof(kENGINE_BAKE));
    static const unsigned char kFACE[] = { 1, 0, 0, 0, 0, 0, 0, 0, 1, 0, 2, 0, 0, 0, 1, 0, 2, 0, 0, 0, 1, 0, 2, 0 };
    static const unsigned char kCOLOURS[] = { 3, 0, 0, 0, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff };
    const size_t face = bake.find(std::string((const char *)kFACE, sizeof(kFACE))), colours = bake.find(std::string((const char *)kCOLOURS, sizeof(kCOLOURS)));
    CHECK(face != std::string::npos && colours != std::string::npos && colours < face);
    if(face == std::string::npos || colours == std::string::npos) return;
    // Words 4-9 of the face turned (2, 0, 1).
    const auto turned = [&](std::string bytes, size_t at) {
        static const unsigned char kTURNED[] = { 2, 0, 0, 0, 1, 0, 2, 0, 0, 0, 1, 0 };
        bytes.replace(at + 4 + 2 * 4, sizeof(kTURNED), (const char *)kTURNED, sizeof(kTURNED));
        return bytes;
    };
    Mesh plain, mesh; std::string why;
    CHECK(Read(bake, plain, why));
    CHECK(Read(turned(bake, face), mesh, why));
    CHECK(Write(mesh, "t676q1") == Write(plain, "t676q1"));
    // The same without its colours: now words 4-9 pick each corner's normal and coordinate.
    std::string bare = bake;
    bare.replace(colours, sizeof(kCOLOURS), std::string(4, '\0'));
    uint32_t length = 0; memcpy(&length, &bare[48], 4); length -= (uint32_t)(sizeof(kCOLOURS) - 4); memcpy(&bare[48], &length, 4);
    Mesh same, moved;
    CHECK(Read(bare, same, why));
    CHECK(Write(same, "t676q1") == Write(plain, "t676q1"));
    CHECK(Read(turned(bare, face - (sizeof(kCOLOURS) - 4)), moved, why));
    CHECK(moved.parts.size() == 1 && plain.parts.size() == 1);
    if(moved.parts.size() != 1 || plain.parts.size() != 1) return;
    const Part &a = plain.parts[0], &b = moved.parts[0];
    for(int k = 0; k < 3; ++k) {
        const Vertex &x = a.vertices[a.indices[k]], &y = b.vertices[b.indices[k]], &from = a.vertices[a.indices[(k + 2) % 3]];
        CHECK(!memcmp(x.p, y.p, 12) && !memcmp(from.n, y.n, 12) && !memcmp(from.uv, y.uv, 8));
    }
}

static std::string Record(const std::string &name) {
    // A material record as the engine writes one: tag, name, 17 floats, end tag.
    std::string record("\x3e\x51\x09\x97", 4);
    const uint16_t length = (uint16_t)(name.size() + 1);
    record.append((const char *)&length, 2);
    record += name;
    record += '\0';
    record.append(68, '\0');
    record.append("\x3f\x51\x09\x97", 4);
    return record;
}

// A wavy sheet, its left and right halves of two materials.
static Mesh Sheet(int n) {
    Mesh mesh;
    mesh.parts.resize(2);
    const int w = n / 2 + 1;
    for(int p = 0; p < 2; ++p) {
        Part &part = mesh.parts[p];
        part.material = p ? "sheet_b.material" : "sheet_a.material";
        part.record = Record(part.material);
        for(int z = 0; z <= n; ++z) for(int x = 0; x < w; ++x) {
            const float fx = (float)(x + p * (n / 2)), fz = (float)z;
            const Vertex v = { { fx, 0.3f * std::sin(fx * 0.4f) * std::cos(fz * 0.3f), fz }, { 0, 1, 0 }, { fx / n, fz / n } };
            part.vertices.push_back(v);
        }
        for(int z = 0; z < n; ++z) for(int x = 0; x + 1 < w; ++x) {
            const uint32_t a = z * w + x, b = a + 1, c = a + w, d = c + 1;
            for(uint32_t i : { a, c, b, b, c, d }) part.indices.push_back(i);
        }
    }
    return mesh;
}

static void WreckModel() {
    const Mesh source=Sheet(8);
    const auto bytes=Write(source,"source");
    for(float scale:{0.7f,1.1f,3.0f}) {
        std::string why;
        const auto baked=vrv::wreckmodel::Bake(bytes,scale,why);
        Mesh back;
        CHECK(!baked.empty() && Read(baked,back,why));
        CHECK(Triangles(back)==Triangles(source) && back.parts.size()==source.parts.size());
        CHECK(baked.find("hp_dust_1")!=std::string::npos);
        bool same=back.parts.size()==source.parts.size();
        for(size_t p=0;same && p<source.parts.size();++p) {
            const auto& a=source.parts[p];const auto& b=back.parts[p];
            same=a.material==b.material && a.record==b.record && a.indices.size()==b.indices.size();
            for(size_t i=0;same && i<a.indices.size();++i) {
                const auto& x=a.vertices[a.indices[i]];const auto& y=b.vertices[b.indices[i]];
                for(int k=0;k<3;++k) same=same && fabsf(y.p[k]-x.p[k]*scale)<0.00001f && y.n[k]==x.n[k];
                same=same && y.uv[0]==x.uv[0] && y.uv[1]==x.uv[1];
            }
        }
        CHECK(same);
    }
    std::string why;
    CHECK(vrv::wreckmodel::Bake("not a mesh",1.1f,why).empty());
    for(float scale:{0.0f,-1.0f,1001.0f,std::numeric_limits<float>::infinity(),std::numeric_limits<float>::quiet_NaN()})
        CHECK(vrv::wreckmodel::Bake(bytes,scale,why).empty());
    CHECK(vrv::wreckmodel::Bake(Write(Sheet(40),"large"),1000.0f,why).empty()); // coordinate cap
}

static void RoundTrip() {
    const Mesh mesh = Sheet(40);
    const std::string bytes = Write(mesh, "sheet");
    Mesh back; std::string why;
    CHECK(Read(bytes, back, why));
    CHECK(back.parts.size() == 2 && Triangles(back) == Triangles(mesh));
    for(size_t p = 0; p < back.parts.size() && p < mesh.parts.size(); ++p) {
        CHECK(back.parts[p].material == mesh.parts[p].material && back.parts[p].record == mesh.parts[p].record);
        // The reader numbers the vertices in face order: the same triangles, corner for corner.
        const Part &a = mesh.parts[p], &b = back.parts[p];
        CHECK(a.indices.size() == b.indices.size() && a.vertices.size() == b.vertices.size());
        bool same = a.indices.size() == b.indices.size();
        for(size_t i = 0; same && i < a.indices.size(); ++i) {
            const Vertex &x = a.vertices[a.indices[i]], &y = b.vertices[b.indices[i]];
            // As values: a zero may come back with the other sign.
            for(int k = 0; k < 3; ++k) same = same && x.p[k] == y.p[k] && x.n[k] == y.n[k];
            same = same && x.uv[0] == y.uv[0] && x.uv[1] == y.uv[1];
            if(!same) std::printf("part %zu corner %zu: (%g %g %g | %g %g %g | %g %g) read (%g %g %g | %g %g %g | %g %g)\n", p, i,
                x.p[0], x.p[1], x.p[2], x.n[0], x.n[1], x.n[2], x.uv[0], x.uv[1], y.p[0], y.p[1], y.p[2], y.n[0], y.n[1], y.n[2], y.uv[0], y.uv[1]);
        }
        CHECK(same);
    }
    const Mesh coarse = Simplify(mesh, 0.2f, 0.05f, false);
    CHECK(Triangles(coarse) > 0 && Triangles(coarse) <= Triangles(mesh) / 2);
    CHECK(coarse.parts.size() == 2);
    // The border between the materials stays where it was: both halves still reach x = 20, its whole length.
    for(const auto &part : coarse.parts) {
        float lo = 1e9f, hi = -1e9f;
        for(const auto &v : part.vertices) if(v.p[0] == 20.0f) { lo = std::min(lo, v.p[2]); hi = std::max(hi, v.p[2]); }
        CHECK(lo == 0.0f && hi == 40.0f);
    }
    Mesh broken;
    CHECK(!Read(bytes.substr(0, bytes.size() / 2), broken, why));
    std::string bad = bytes; bad[0] = 'X';
    CHECK(!Read(bad, broken, why));
}

// A model that unfolds gets no copies and says why once; the store remembers the answer (T-690).
static void Folding() {
    const std::string sheet = Write(Sheet(40), "sheet");
    const std::string folding = sheet + std::string("\x07\0deploy\0", 9);
    const std::string namesake = sheet + std::string("\x12\0DEPLOY_FLUID_SACK\0", 20) + std::string("\x09\0redeploy\0", 11);
    CHECK(Unfolds(folding) && !Unfolds(sheet) && !Unfolds(namesake));
    const std::map<std::string, std::string> odfs = {
        { "gun.odf", "[GameObjectClass]\r\nclassLabel = \"turrettank\"\r\ngeometryName = \"folding.xsi\"\r\n" },
        { "tank.odf", "[GameObjectClass]\r\nclassLabel = \"wingman\"\r\ngeometryName = \"sheet.xsi\"\r\n" },
        { "other.odf", "[GameObjectClass]\r\nclassLabel = \"wingman\"\r\ngeometryName = \"namesake.xsi\"\r\n" },
    };
    const auto read = [&](const std::string &name) -> std::string {
        return name == "folding.msh" ? folding : name == "sheet.msh" ? sheet : name == "namesake.msh" ? namesake : std::string();
    };
    std::map<std::string, std::string> kept, projected;
    std::vector<std::string> lines;
    Store store;
    store.size = [&](const std::string &name) { return read(name).size(); };
    store.write = [&](const std::string &name, const std::string &bytes) { kept[name] = bytes; return true; };
    store.has = [&](const std::string &name) { return kept.count(name) != 0; };
    const auto logged = [&](const std::string &line) { lines.push_back(line); };
    const Stats stats = ProjectLods(odfs, projected, read, store, logged);
    CHECK(stats.odfs == 2 && stats.refused == 1);
    CHECK(!projected.count("gun.odf") && projected.count("tank.odf") && projected.count("other.odf"));
    CHECK(!kept.count("folding_vl1.msh") && !kept.count("folding_vl2.msh"));
    CHECK(lines.size() == 1 && lines[0].find("folding.msh") == 0 && lines[0].find("deploy") != std::string::npos);
    Store again;
    again.size = store.size;
    again.write = store.write;
    again.has = store.has;
    StoreLoad(StoreText(store), again);
    int reads = 0;
    const auto counted = [&](const std::string &name) { ++reads; return read(name); };
    std::map<std::string, std::string> second;
    lines.clear();
    ProjectLods(odfs, second, counted, again, logged);
    CHECK(reads == 0 && lines.empty() && second == projected);
    // A store of the version that made folded copies is nothing: they are not named again.
    Store old;
    old.size = store.size;
    old.write = store.write;
    old.has = [](const std::string &) { return true; };
    StoreLoad("VRV LOD store 1\nfolding.msh|" + std::to_string(folding.size()) + "=folding_vl1 folding_vl2 4\n", old);
    std::map<std::string, std::string> third;
    ProjectLods(odfs, third, read, old, logged);
    CHECK(!third.count("gun.odf"));
}

// A craft whose turret turns gets no copies either: a still mesh would aim
// where the hull points while the real weapon shoots elsewhere (T-706).
static void Turning() {
    const std::string sheet = Write(Sheet(40), "sheet");
    const std::string turreted = sheet + std::string("\x09\0turret_y\0", 11);
    const std::string barrel = sheet + std::string("\x07\0barrel\0", 9);
    const std::string body = sheet + std::string("\x0a\0main_body\0", 12);
    CHECK(Turns(turreted) && Turns(barrel) && !Turns(body) && !Turns(sheet));
    const std::map<std::string, std::string> odfs = {
        { "aim.odf", "[GameObjectClass]\r\nclassLabel = \"wingman\"\r\ngeometryName = \"turreted.xsi\"\r\n" },
        { "hull.odf", "[GameObjectClass]\r\nclassLabel = \"wingman\"\r\ngeometryName = \"body.xsi\"\r\n" },
    };
    const auto read = [&](const std::string &name) -> std::string {
        return name == "turreted.msh" ? turreted : name == "body.msh" ? body : std::string();
    };
    std::map<std::string, std::string> kept, projected;
    std::vector<std::string> lines;
    Store store;
    store.size = [&](const std::string &name) { return read(name).size(); };
    store.write = [&](const std::string &name, const std::string &bytes) { kept[name] = bytes; return true; };
    store.has = [&](const std::string &name) { return kept.count(name) != 0; };
    const Stats stats = ProjectLods(odfs, projected, read, store, [&](const std::string &line) { lines.push_back(line); });
    CHECK(stats.refused == 1 && stats.made == 1);
    CHECK(projected.count("hull.odf") && !projected.count("aim.odf"));
    CHECK(!kept.count("turreted_vl1.msh") && !kept.count("turreted_vl2.msh"));
    CHECK(lines.size() == 1 && lines[0].find("turreted.msh") == 0 && lines[0].find("turret") != std::string::npos);
}

// The ODFs: a model of its own, one inherited and scaled, one that names its
// own LOD, one too small to need any.
static void Project() {
    const std::string sheet = Write(Sheet(40), "sheet"), tiny = Write(Sheet(4), "tiny");
    const std::map<std::string, std::string> odfs = {
        { "unit.odf", "[GameObjectClass]\r\nclassLabel = \"wingman\"\r\ngeometryName = \"sheet.xsi\"\r\n" },
        { "big.odf", "[GameObjectClass]\r\nclassLabel = \"unit\"\r\ngeometryScale = 1.5\r\n" },
        { "has.odf", "[GameObjectClass]\r\ngeometryName = \"sheet.xsi\"\r\n[Lod1]\r\ngeometryName = \"mine.xsi\"\r\n" },
        { "small.odf", "[GameObjectClass]\r\ngeometryName = \"tiny.xsi\"\r\n" },
    };
    const auto read = [&](const std::string &name) -> std::string {
        if(name == "sheet.msh" || name == "sheet_1.50.msh") return sheet;
        return name == "tiny.msh" ? tiny : std::string();
    };
    std::map<std::string, std::string> projected;
    std::vector<std::string> lines;
    std::map<std::string, std::string> kept;
    int reads = 0;
    Store store;
    store.size = [&](const std::string &name) { return read(name).size(); };
    store.write = [&](const std::string &name, const std::string &bytes) { kept[name] = bytes; return true; };
    store.has = [&](const std::string &name) { return kept.count(name) != 0; };
    const auto counted = [&](const std::string &name) { ++reads; return read(name); };
    const auto logged = [&](const std::string &line) { lines.push_back(line); };
    const Stats stats = ProjectLods(odfs, projected, counted, store, logged);
    CHECK(stats.odfs == 2 && stats.models == 2 && stats.made == 2 && stats.refused == 0 && lines.empty());
    CHECK(!projected.count("has.odf") && !projected.count("small.odf"));
    for(const char *odf : { "unit.odf", "big.odf" }) {
        const auto it = projected.find(odf);
        CHECK(it != projected.end());
        if(it == projected.end()) continue;
        const auto ini = vrv::runtime::ParseIni(it->second);
        CHECK(vrv::runtime::IniValue(ini, "lod1", "geometryname") == "\"sheet_vl1.xsi\"");
        CHECK(vrv::runtime::IniValue(ini, "lod2", "geometryname") == "\"sheet_vl2.xsi\"");
        CHECK(vrv::runtime::IniValue(ini, "lod1", "distance") == "240" && vrv::runtime::IniValue(ini, "lod2", "distance") == "600");
    }
    // Each mesh by the name the engine looks for, the scaled one under its scale, its root named so.
    for(const char *mesh : { "sheet_vl1.msh", "sheet_vl2.msh", "sheet_vl1_1.50.msh", "sheet_vl2_1.50.msh" }) {
        const auto it = kept.find(mesh);
        CHECK(it != kept.end());
        if(it == kept.end()) continue;
        Mesh back; std::string why;
        CHECK(Read(it->second, back, why) && Triangles(back) < Triangles(Sheet(40)));
        const std::string root(mesh, strlen(mesh) - 4);
        CHECK(it->second.find(root) == 54);
    }
    CHECK(kept.size() == 4);
    CHECK(projected.size() == 2);
    CHECK(store.changed);

    // The next mission reads the store's list back: no mesh read, no file
    // written, and the same ODF lines to the byte, on any machine.
    Store again;
    again.size = store.size;
    again.write = [&](const std::string &, const std::string &) { CHECK(false); return false; };
    again.has = store.has;
    StoreLoad(StoreText(store), again);
    CHECK(again.known == store.known);
    CHECK(!again.changed);
    std::map<std::string, std::string> second;
    const int readsBefore = reads;
    const Stats stats2 = ProjectLods(odfs, second, counted, again, logged);
    CHECK(reads == readsBefore && !again.changed);
    CHECK(stats2.odfs == 2 && stats2.models == 2 && stats2.made == 0);
    CHECK(second == projected);

    // A changed mesh (another size) is made again; a list of another version is nothing.
    Store changedMesh;
    changedMesh.size = [&](const std::string &name) { const auto size = read(name).size(); return size ? size + 1 : size; };
    changedMesh.write = store.write;
    changedMesh.has = store.has;
    StoreLoad(StoreText(store), changedMesh);
    std::map<std::string, std::string> third;
    CHECK(ProjectLods(odfs, third, counted, changedMesh, logged).made == 2);
    // A file gone from the folder is made again, not named.
    {
        const auto gone = kept.find("sheet_vl1.msh");
        CHECK(gone != kept.end());
        kept.erase(gone);
        Store missing;
        missing.size = store.size;
        missing.write = store.write;
        missing.has = store.has;
        StoreLoad(StoreText(store), missing);
        std::map<std::string, std::string> lost;
        CHECK(ProjectLods(odfs, lost, counted, missing, logged).made == 1 && kept.count("sheet_vl1.msh") == 1);
    }
    Store other;
    StoreLoad("VRV LOD store 0\nsheet.msh|1=- \n", other);
    CHECK(other.known.empty());

    // A store that cannot keep a file: no LOD lines, so the game never looks
    // for a mesh that is not there, and the model is tried again next time.
    Store refused;
    refused.size = store.size;
    refused.write = [&](const std::string &, const std::string &) { return false; };
    refused.has = store.has;
    std::map<std::string, std::string> fourth;
    lines.clear();
    const Stats stats4 = ProjectLods(odfs, fourth, counted, refused, logged);
    CHECK(fourth.empty() && stats4.odfs == 0 && stats4.refused > 0 && !lines.empty());
    CHECK(refused.known.find("sheet.msh|" + std::to_string(sheet.size())) == refused.known.end());

    // What walks keeps its moving model three times further out.
    const std::map<std::string, std::string> walkers = {
        { "walk.odf", "[GameObjectClass]\r\nclassLabel = \"walker\"\r\ngeometryName = \"sheet.xsi\"\r\n" },
    };
    std::map<std::string, std::string> fifth;
    Store walking;
    walking.size = store.size;
    walking.write = store.write;
    walking.has = store.has;
    ProjectLods(walkers, fifth, counted, walking, logged);
    const auto walkIni = vrv::runtime::ParseIni(fifth["walk.odf"]);
    CHECK(vrv::runtime::IniValue(walkIni, "lod1", "distance") == "720" && vrv::runtime::IniValue(walkIni, "lod2", "distance") == "1800");
    // classLabel usually names a parent: the class is where the chain ends, and a tank stays a tank.
    const std::map<std::string, std::string> chains = {
        { "fvwalk.odf", "[GameObjectClass]\r\nclassLabel = \"fv_walker\"\r\ngeometryName = \"sheet.xsi\"\r\n" },
        { "fvwalk_vsr.odf", "[GameObjectClass]\r\nclassLabel = \"fvwalk\"\r\ngeometryName = \"sheet.xsi\"\r\n" },
        { "ispilo.odf", "[GameObjectClass]\r\nclassLabel = \"person\"\r\ngeometryName = \"sheet.xsi\"\r\n" },
        { "isuser.odf", "[GameObjectClass]\r\nclassLabel = \"ispilo\"\r\ngeometryName = \"sheet.xsi\"\r\n" },
        { "ivtank.odf", "[GameObjectClass]\r\nclassLabel = \"wingman\"\r\ngeometryName = \"sheet.xsi\"\r\n" },
        { "ivtank_vsr.odf", "[GameObjectClass]\r\nclassLabel = \"ivtank\"\r\ngeometryName = \"sheet.xsi\"\r\n" },
    };
    std::map<std::string, std::string> chained;
    Store chaining;
    chaining.size = store.size;
    chaining.write = store.write;
    chaining.has = store.has;
    ProjectLods(chains, chained, counted, chaining, logged);
    for(const char *walker : { "fvwalk.odf", "fvwalk_vsr.odf", "ispilo.odf", "isuser.odf" }) {
        const auto ini = vrv::runtime::ParseIni(chained[walker]);
        CHECK(vrv::runtime::IniValue(ini, "lod1", "distance") == "720" && vrv::runtime::IniValue(ini, "lod2", "distance") == "1800");
    }
    for(const char *tank : { "ivtank.odf", "ivtank_vsr.odf" }) {
        const auto ini = vrv::runtime::ParseIni(chained[tank]);
        CHECK(vrv::runtime::IniValue(ini, "lod1", "distance") == "240" && vrv::runtime::IniValue(ini, "lod2", "distance") == "600");
    }
}

struct Box { float lo[3] = { 1e30f, 1e30f, 1e30f }, hi[3] = { -1e30f, -1e30f, -1e30f }; };
static Box Bounds(const Mesh &mesh) {
    Box b;
    for(const auto &part : mesh.parts) for(const auto &v : part.vertices) for(int k = 0; k < 3; ++k) { b.lo[k] = std::min(b.lo[k], v.p[k]); b.hi[k] = std::max(b.hi[k], v.p[k]); }
    return b;
}

// The share of triangles whose corners' normals lie along the triangle's own
// (either side: foliage is two-sided). Normals read from the wrong list agree
// by chance only, about half the time.
static double Agreement(const Mesh &mesh) {
    size_t agree = 0, count = 0;
    for(const auto &part : mesh.parts)
        for(size_t i = 0; i + 2 < part.indices.size(); i += 3) {
            const Vertex &a = part.vertices[part.indices[i]], &b = part.vertices[part.indices[i + 1]], &c = part.vertices[part.indices[i + 2]];
            const double u[3] = { b.p[0] - a.p[0], b.p[1] - a.p[1], b.p[2] - a.p[2] }, v[3] = { c.p[0] - a.p[0], c.p[1] - a.p[1], c.p[2] - a.p[2] };
            const double g[3] = { u[1] * v[2] - u[2] * v[1], u[2] * v[0] - u[0] * v[2], u[0] * v[1] - u[1] * v[0] };
            const double s[3] = { (double)a.n[0] + b.n[0] + c.n[0], (double)a.n[1] + b.n[1] + c.n[1], (double)a.n[2] + b.n[2] + c.n[2] };
            const double gl = std::sqrt(g[0] * g[0] + g[1] * g[1] + g[2] * g[2]), sl = std::sqrt(s[0] * s[0] + s[1] * s[1] + s[2] * s[2]);
            if(gl < 1e-9 || sl < 1e-9) continue;
            ++count;
            if(std::fabs(g[0] * s[0] + g[1] * s[1] + g[2] * s[2]) / gl / sl > 0.7) ++agree;
        }
    return count ? (double)agree / count : 1.0;
}

static std::string Load(const fs::path &path) {
    std::ifstream in(path, std::ios::binary);
    std::ostringstream s;
    s << in.rdbuf();
    return s.str();
}

static std::map<std::string, fs::path> Meshes(const std::string &roots) {
    std::map<std::string, fs::path> meshes; // first file of a name wins, as in the game
    std::stringstream list(roots);
    for(std::string root; std::getline(list, root, ';');) {
        std::error_code error;
        for(fs::recursive_directory_iterator it(root, error), end; !error && it != end; it.increment(error)) {
            if(!it->is_regular_file()) continue;
            auto name = it->path().filename().string();
            for(char &c : name) c = (char)std::tolower((unsigned char)c);
            if((name.size() > 4) && !name.compare(name.size() - 4, 4, ".msh")) meshes.emplace(name, it->path());
        }
    }
    return meshes;
}

// The engine's switch: both comparisons, or nothing at all.
static void Gate() {
    using namespace vrv::lodgate;
    std::vector<unsigned char> image(kRvaDraw + 64, 0);
    const auto put = [&](unsigned long rva) { memcpy(&image[rva], kStock, sizeof(kStock)); };
    const auto write = [](unsigned char *at, unsigned char value) { *at = value; return true; };
    put(kRvaDecide);
    CHECK(!Open(image.data(), write));                  // one place not the comparison
    CHECK(image[kRvaDecide + kLimitAt] == 2);
    put(kRvaDraw);
    image[kRvaDraw + 1] = 0xb9;                         // another register: another build
    CHECK(!Open(image.data(), write));
    CHECK(image[kRvaDecide + kLimitAt] == 2 && image[kRvaDraw + kLimitAt] == 2);
    put(kRvaDraw);
    CHECK(Open(image.data(), write));
    CHECK(image[kRvaDecide + kLimitAt] == kOpen && image[kRvaDraw + kLimitAt] == kOpen);
    CHECK(Open(image.data(), write));                   // the next mission finds it open
    const auto failedDraw = [&](unsigned char *at, unsigned char value) {
        if(at == image.data() + kRvaDraw + kLimitAt) return false;
        return write(at, value);
    };
    CHECK(!SetLimit(image.data(), kStock[kLimitAt], failedDraw));
    CHECK(image[kRvaDecide + kLimitAt] == kOpen && image[kRvaDraw + kLimitAt] == kOpen);
    CHECK(SetLimit(image.data(), kStock[kLimitAt], write));
    CHECK(image[kRvaDecide + kLimitAt] == 2 && image[kRvaDraw + kLimitAt] == 2);
    CHECK(Open(image.data(), write));
}

static void Sweep(const std::string &roots) {
    const auto meshes = Meshes(roots);
    std::map<std::string, int> refused;
    size_t read = 0, big = 0, full = 0, one = 0, two = 0, bytes = 0, stubborn = 0, disagree = 0, folding = 0, turning = 0;
    double worstGrowth = 0.0;
    std::string worstName;
    const auto start = std::chrono::steady_clock::now();
    // The real files (T-690): the stock turret and artillery unfold, the stock tank does not.
    for(const char *model : { "ivturr00.msh", "fvturr_skel.msh", "fvartl_skel.msh" }) { const auto it = meshes.find(model); if(it != meshes.end()) CHECK(Unfolds(Load(it->second))); }
    { const auto it = meshes.find("ivtank00.msh"); if(it != meshes.end()) CHECK(!Unfolds(Load(it->second))); }
    // T-706: a tank, a rocket tank and an APC turn their turrets; a scout has none.
    for(const char *model : { "ivatnk00.msh", "ivrckt00.msh", "ivapc00.msh" }) { const auto it = meshes.find(model); if(it != meshes.end()) CHECK(Turns(Load(it->second))); }
    { const auto it = meshes.find("ivscout00.msh"); if(it != meshes.end()) CHECK(!Turns(Load(it->second))); }
    for(const auto &file : meshes) {
        Mesh mesh; std::string why;
        const std::string baked = Load(file.second);
        if(Unfolds(baked)) ++folding;
        else if(Turns(baked)) ++turning;
        if(!Read(baked, mesh, why)) { ++refused[why]; continue; }
        ++read;
        if(file.first=="ivmbik00.msh" || file.first=="smileplt.msh") {
            const float scale=file.first=="ivmbik00.msh"?1.1f:3.0f;
            const auto wreck=vrv::wreckmodel::Bake(baked,scale,why);
            Mesh back;
            CHECK(!wreck.empty() && Read(wreck,back,why));
            CHECK(Triangles(back)==Triangles(mesh));
            const auto a=Bounds(mesh),b=Bounds(back);
            for(int k=0;k<3;++k) {
                CHECK(fabsf(b.lo[k]-a.lo[k]*scale)<0.001f);
                CHECK(fabsf(b.hi[k]-a.hi[k]*scale)<0.001f);
            }
            CHECK(back.parts.size()==mesh.parts.size());
            for(size_t p=0;p<std::min(back.parts.size(),mesh.parts.size());++p)
                CHECK(back.parts[p].record==mesh.parts[p].record);
            std::printf("wreck fallback %s: %zu triangles retained, scale %.2f, %zu bytes\n",file.first.c_str(),Triangles(back),scale,wreck.size());
        }
        const double agreement = Agreement(mesh);
        if(agreement < 0.8) { ++disagree; if(disagree <= 12) std::printf("  normals off the faces: %s %.2f\n", file.first.c_str(), agreement); }
        if(Triangles(mesh) < 400) continue;
        ++big;
        const Mesh first = Level(mesh, 1), second = Level(mesh, 2);
        full += Triangles(mesh); one += Triangles(first); two += Triangles(second);
        if(Triangles(second) > Triangles(mesh) * 8 / 10) ++stubborn;
        const Box a = Bounds(mesh);
        for(const Mesh *level : { &first, &second }) {
            if(!Triangles(*level)) continue;
            const std::string written = Write(*level, "lod");
            bytes += written.size();
            Mesh back; std::string again;
            CHECK(Read(written, back, again));
            CHECK(Triangles(back) == Triangles(*level));
            // Inside the model, give or take 1 % of its size.
            const Box b = Bounds(back);
            for(int k = 0; k < 3; ++k) {
                const double size = std::max(a.hi[k] - a.lo[k], 0.01f), growth = std::max(a.lo[k] - b.lo[k], b.hi[k] - a.hi[k]) / size;
                if(growth > worstGrowth) { worstGrowth = growth; worstName = file.first; }
            }
        }
    }
    const double seconds = std::chrono::duration<double>(std::chrono::steady_clock::now() - start).count();
    std::printf("meshes %zu, read %zu, with 400+ triangles %zu (%zu not 20%% simpler), %zu with a deploy animation, %zu with a turret\n", meshes.size(), read, big, stubborn, folding, turning);
    for(const auto &r : refused) std::printf("  refused %d: %s\n", r.second, r.first.c_str());
    if(full) std::printf("triangles %zu -> LOD1 %zu (%.0f%%), LOD2 %zu (%.0f%%); %.1f MB written; %.1f s\n",
        full, one, 100.0 * one / full, two, 100.0 * two / full, bytes / 1048576.0, seconds);
    std::printf("worst bounds growth %.4f (%s); %zu meshes with normals off their faces\n", worstGrowth, worstName.c_str(), disagree);
    CHECK(worstGrowth <= 0.01);
    CHECK(disagree * 50 <= read);
    // Nearly everything the game has reads; the rest is refused for a reason.
    CHECK(read * 10 >= meshes.size() * 9);
}

static void WriteModels(const std::string &out, const std::string &models, const std::string &roots) {
    const auto meshes = Meshes(roots);
    std::stringstream names(models);
    for(std::string model; std::getline(names, model, ',');) {
        const auto found = meshes.find(model + ".msh");
        if(found == meshes.end()) { std::printf("%s: not found\n", model.c_str()); ++failures; continue; }
        Mesh mesh; std::string why;
        if(!Read(Load(found->second), mesh, why)) { std::printf("%s: %s\n", model.c_str(), why.c_str()); ++failures; continue; }
        const Mesh first = Level(mesh, 1), second = Level(mesh, 2);
        const Mesh *levels[3] = { &mesh, &first, &second };
        for(int l = 0; l < 3; ++l) {
            const std::string name = model + "_vl" + std::to_string(l);
            std::ofstream(fs::path(out) / (name + ".msh"), std::ios::binary) << Write(*levels[l], name);
            std::printf("%s: %zu triangles\n", name.c_str(), Triangles(*levels[l]));
        }
    }
}

int main(int argc, char **argv) {
    EngineLayout();
    Layouts();
    RoundTrip();
    WreckModel();
    Project();
    Folding();
    Turning();
    Gate();
    const std::string roots = argc > 1 ? argv[1] : "";
    char *out = nullptr, *models = nullptr;
    size_t size = 0;
    _dupenv_s(&out, &size, "VRV_LOD_OUT");
    _dupenv_s(&models, &size, "VRV_LOD_MODELS");
    if(out && models && !roots.empty()) WriteModels(out, models, roots);
    else if(!roots.empty()) Sweep(roots);
    free(out);
    free(models);
    std::printf(failures ? "MeshLod: %d FAILED\n" : "MeshLod: all passed\n", failures);
    return failures ? 1 : 0;
}
