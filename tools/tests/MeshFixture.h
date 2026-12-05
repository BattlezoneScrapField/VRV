// T-647: a baked mesh written from nothing, in the layout src/shared/MeshIcon.h reads.
#pragma once
#include <cstdint>
#include <string>

#include "MeshIcon.h"

namespace meshfixture {

using namespace vrv::meshicon;

struct Writer {
    std::string b;
    void U32(uint32_t v) { b.append((const char *)&v, 4); }
    void U16(uint16_t v) { b.append((const char *)&v, 2); }
    void F(float v) { b.append((const char *)&v, 4); }
    void Name(const std::string &s) { U16((uint16_t)(s.size() + 1)); b += s; b.push_back('\0'); }
    void Matrix(float x, float y, float z) {
        const float m[16] = { 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, x, y, z, 1 };
        for (float v : m) F(v);
    }
    // A square in the node's XY plane (flat: its XZ plane) of two triangles, on one material.
    // flags: the node's render flags; 0x400 = not drawn (T-831).
    void Node(const std::string &name, float x, float y, float z, float side, bool mesh, const std::string &texture = "", bool flat = false,
              uint32_t flags = 0x650000, const std::string &material = "") {
        Name(name);
        U32(0); U32(1); U32(flags);
        Matrix(x, y, z);
        U32(0);
        U32(1);
        for (int i = 0; i < 4; ++i) F(0.f);
        if (!mesh) { U32(0); U32(0); U32(0); return; }
        U32(4);
        const float corners[4][2] = { { -1, -1 }, { 1, -1 }, { 1, 1 }, { -1, 1 } };
        for (const auto &c : corners) {
            F(c[0] * side);
            F(flat ? 0.f : c[1] * side);
            F(flat ? c[1] * side : 0.f);
            F(0); F(0); F(1);
            F((c[0] + 1) / 2);
            F((c[1] + 1) / 2);
        }
        U32(1);
        U32(0); U32(4); U32(6); U32(0);
        U32(kMATERIAL);
        Name(material.empty() ? name + ".material" : material);
        for (int i = 0; i < 17; ++i) F(0.5f);
        if (!texture.empty()) { U32(kTEXTURE); Name(texture); U32(2); U32(3); }
        else U32(kMATERIAL_END);
        U32(6);
        for (int i : { 0, 1, 2, 0, 2, 3 }) U16((uint16_t)i);
    }
};

inline std::string Sample(bool sharedMaterial = false) {
    Writer w;
    w.b = "DOCB";
    w.U32(1); w.U32(1);
    while (w.b.size() < 52) w.b.push_back('\0');
    w.Name("root");
    // Stands in for the combined mesh and animations.
    for (int i = 0; i < 64; ++i) w.U32(0x11111111u);
    w.Node("root", 0, 0, 0, 0, false);
    w.U32(kPUSH);
    w.Node("terrain", 0, 0, 0, 50, true, "", false, 0x650400); // the terrain stamp: not drawn
    w.U32(kEND);
    w.U32(kSIBLING);
    w.Node("body", 0, 2, 0, 1, true);
    w.U32(kPUSH);
    w.Node("top", 0, 3, 0, 0.5f, true, "", false, 0x650000, sharedMaterial ? "body.material" : "");
    w.U32(kEND);
    w.U32(kSIBLING);
    w.Node("collision", 0, 0, 0, 9, true);     // hidden, and all below it
    w.U32(kPUSH);
    w.Node("inner", 0, 0, 0, 9, true);
    w.U32(kEND);
    w.U32(kEND);
    w.U32(kEND);
    w.U32(kSIBLING);
    w.Node("flame_1", 0, 0, 0, 9, true);       // an effect
    w.U32(kEND);
    w.U32(kSIBLING);
    w.Node("xsi", 4, 0, 0, 1, true, "wall01.pic");
    w.U32(kEND);
    w.U32(kSIBLING);
    w.Node("plate", 0, -1, 0, 20, true, "", true); // a ground plate
    w.U32(kEND);
    w.U32(kEND);
    w.U32(kEND);
    w.U32(kEOF);
    return w.b;
}

}  // namespace meshfixture
