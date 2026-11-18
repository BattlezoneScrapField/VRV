#pragma once
#include "MeshLod.h"
#include <cmath>

namespace vrv { namespace wreckmodel {
// A dead hull needs no animation. When only an unscaled bake exists, keep
// every triangle/material and bake the requested size into a private mesh.
// The hp_ root gives the existing wreck-fire projection a real attachment.
inline std::string Bake(const std::string& bytes,float scale,std::string& why) {
    if(!std::isfinite(scale) || scale<=0 || scale>1000) {why="invalid scale";return {};}
    meshlod::Mesh mesh;
    if(!meshlod::Read(bytes,mesh,why)) return {};
    for(auto& part:mesh.parts) for(auto& vertex:part.vertices) for(float& coordinate:vertex.p) {
        coordinate*=scale;
        if(!std::isfinite(coordinate) || std::fabs(coordinate)>10000) {why="scaled mesh out of bounds";return {};}
    }
    auto made=meshlod::Write(mesh,"hp_dust_1");
    if(made.empty()) why="wreck mesh cannot be written";
    return made;
}
} }
