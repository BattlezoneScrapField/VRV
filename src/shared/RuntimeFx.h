#ifndef VRV_RUNTIME_FX_H
#define VRV_RUNTIME_FX_H
#include "RuntimeAi.h"
#include <functional>

namespace vrv { namespace runtime {
// Craft deaths as in the first Battlezone II: ship bits fly far, then bounce
// and tumble across the ground like confetti, and the blast throws the wreck
// further. The engine's own chunks and crash explode where they touch the
// ground ([ExplosionClass] ChunkExplodeHeight, BZ2 1.3 change log), so the
// bits are particles: chunk meshes on sim_chunk (fall, bounce at half speed,
// spin), seen only, never simulated. Projected from the player's own
// explosion ODFs: the race explosion tables send every craft and vehicle
// death to these two.
static const char *const kDeathExplosions[] = { "xcarxpl.odf", "xvehxpl.odf" };
static const int kMAX_PARTICLE_TYPES = 16; // [ExplosionClass] particleTypes, engine limit
static const float kDEATH_KICK_SCALE = 2.0f; // kickVeloc and kickOmega

struct DeathBits { const char *section, *geom; int count; float scale, life; const char *veloc, *bias; float pitch, yaw, roll; };
static const DeathBits kDeathBits[] = {
    { "vrvbits1", "iochnk01.fbx", 4, 1.0f, 6.0f, "30.0 24.0 30.0", "0.0 18.0 0.0", 120.0f, 200.0f, 90.0f },
    { "vrvbits2", "iochnk03.fbx", 8, 0.6f, 5.0f, "45.0 32.0 45.0", "0.0 22.0 0.0", 260.0f, 180.0f, 220.0f },
};

inline std::string Number(float value) {
    char text[32];
    snprintf(text, sizeof(text), "%.1f", value);
    return text;
}

// One death explosion with the bits added (while particleTypes has room) and
// a harder kick. A file that already has them is left as it is.
inline std::string ProjectDeathExplosion(const std::string &name, const std::string &original) {
    auto lines = Lines(original);
    if(!Get(lines, "vrvbits1", "simulatebase").empty()) return original;
    for(const char *key : { "kickveloc", "kickomega" }) {
        const auto value = Get(lines, "explosionclass", key);
        if(!value.empty()) Set(lines, "explosionclass", key, Number((float)atof(value.c_str()) * kDEATH_KICK_SCALE));
    }
    int types = 0;
    for(int i = 1; i <= kMAX_PARTICLE_TYPES; ++i)
        if(!Get(lines, "explosionclass", "particleclass" + std::to_string(i)).empty()) types = i;
    const int declared = atoi(Get(lines, "explosionclass", "particletypes").c_str());
    if(declared > types) types = declared;
    const int room = kMAX_PARTICLE_TYPES - types;
    const std::string stem = Lower(name.substr(0, name.size() - 4));
    int added = 0;
    for(const DeathBits &bits : kDeathBits) {
        if(added >= room) break;
        const std::string n = std::to_string(types + ++added);
        Set(lines, "explosionclass", "particleclass" + n, "\"" + stem + "." + bits.section + "\"");
        Set(lines, "explosionclass", "particlecount" + n, std::to_string(bits.count));
        Set(lines, "explosionclass", "particleveloc" + n, std::string("\"") + bits.veloc + "\"");
        Set(lines, "explosionclass", "particlebias" + n, std::string("\"") + bits.bias + "\"");
        Set(lines, "explosionclass", "particleposvar" + n, "\"1.5 1.0 1.5\"");
        Set(lines, "explosionclass", "particleinherit" + n, "\"0.8 0.8 0.8\"");
        lines.push_back("[" + std::string(bits.section) + "]");
        lines.push_back("simulateBase = \"sim_chunk\"");
        lines.push_back("lifeTime = " + Number(bits.life));
        lines.push_back("renderBase = \"draw_geom\"");
        lines.push_back("geomName = \"" + std::string(bits.geom) + "\"");
        lines.push_back("textureName = \"iechunks.tga\"");
        lines.push_back("textureBlend = \"srcalpha invsrcalpha modulatealpha\"");
        lines.push_back("ForceDrawTransparent = false");
        lines.push_back("startColor = \"255 255 255 255\"");
        lines.push_back("finishColor = \"255 255 255 255\"");
        lines.push_back("startRadius = " + Number(bits.scale));
        lines.push_back("finishRadius = " + Number(bits.scale));
        lines.push_back("animateTime = " + Number(bits.life));
        lines.push_back("AddPitch = " + Number(bits.pitch));
        lines.push_back("AddYaw = " + Number(bits.yaw));
        lines.push_back("AddRoll = " + Number(bits.roll));
    }
    if(added) Set(lines, "explosionclass", "particletypes", std::to_string(types + added));
    return Join(lines);
}

// The death explosions the player has, projected; one that is missing (a
// game without it) is left out.
inline std::map<std::string, std::string> ProjectDeathFx(const std::function<std::string(const std::string&)> &read) {
    std::map<std::string, std::string> output;
    for(const char *name : kDeathExplosions) {
        const auto text = read(name);
        if(!text.empty()) output.emplace(name, ProjectDeathExplosion(name, text));
    }
    return output;
}
} }
#endif
