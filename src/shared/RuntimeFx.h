#ifndef VRV_RUNTIME_FX_H
#define VRV_RUNTIME_FX_H
#include "RuntimeAi.h"
#include <algorithm>
#include <functional>
#include <iterator>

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

// Classic wrecks (ClassicWrecks.h): for each hover craft whose death makes
// the engine's crash model, vrv_wreck_<odf>, a powerup with the craft's
// model that falls freely, tumbles and slides (no lift, no upright
// tracking, little damping), that nobody can pick up (HitMask 0) and that
// explodes as a crash does at the end of its lifespan; the craft itself
// makes no crash any more. Craft already projected keep their projection.
static const char *const kHoverRoots[] = { "apc", "artillery", "assaulthover", "commvehicleh", "constructionrig", "deployable",
    "deploybuildingh", "hover", "howitzer", "minelayer", "morphtank", "recyclervehicleh", "sav", "scavengerh", "serviceh",
    "tug", "turrettank", "wingman" };
static const char *const kWreckLife = "4.0"; // seconds from the death: the throw, then two or three on the ground
inline bool NoFlag(const std::string &value) {
    const auto v = Lower(Unquote(Trim(value)));
    return !v.empty() && ((v[0] == '0') || (v[0] == 'f') || (v[0] == 'n'));
}
inline int ProjectWrecks(const std::map<std::string, std::string> &originals, std::map<std::string, std::string> &projected) {
    // The installed ODFs, with what is already projected over them: the AI
    // projection's own craft (commanders) get their wrecks too.
    std::map<std::string, std::string> texts;
    for(const auto &file : originals)
        if(SafeOdfName(file.first)) texts.emplace(Lower(file.first), file.second);
    for(const auto &file : projected)
        if(SafeOdfName(file.first) && file.first.compare(0, 10, "vrv_wreck_")) texts[Lower(file.first)] = file.second;
    std::map<std::string, Ini> source;
    for(const auto &file : texts) source.emplace(file.first.substr(0, file.first.size() - 4), ParseIni(file.second));
    int wrecks = 0;
    for(const auto &file : texts) {
        const auto name = file.first.substr(0, file.first.size() - 4);
        const auto root = RootClass(source, name);
        if(std::find(std::begin(kHoverRoots), std::end(kHoverRoots), root) == std::end(kHoverRoots)) continue;
        if(NoFlag(InheritedIniValue(source, name, "gameobjectclass", "usevehiclecrashondeath"))) continue;
        const auto geometry = InheritedIniValue(source, name, "gameobjectclass", "geometryname");
        const std::string wreck = "vrv_wreck_" + name + ".odf";
        if(Unquote(geometry).empty() || (wreck.size() > 63) || !SafeOdfName(wreck) || projected.count(wreck)) continue;
        const auto scale = InheritedIniValue(source, name, "gameobjectclass", "geometryscale");
        std::vector<std::string> lines = { "// VRV: the classic wreck of " + name + " (RuntimeFx.h, ClassicWrecks.h).",
            "[GameObjectClass]", "classLabel = \"powerup\"", "geometryName = " + geometry };
        if(!scale.empty()) lines.push_back("geometryScale = " + scale);
        for(const char *line : { "explosionName = \"xvchxpl\"", "maxHealth = 400", "canDetect = false", "radarSignature = 0",
                "heatSignature = 0", "imageSignature = 0", "unitName = \"Wreck\"", "aiName = \"PowerUpProcess\"",
                "[PowerUpClass]", "HitMask = 0", "PowerupClassProvides = 0", "FLOAT_HEIGHT = 0.0", "LIFT_SPRING = 0.0",
                "LIFT_DAMP = 0.0", "SlowFall = false", "FallSpeed = 80.0", "alphaTrack = 0.0", "alphaDamp = 0.3",
                "StationaryAlphaTrackX = 0.0", "StationaryAlphaTrackY = 0.0", "StationaryAlphaTrackZ = 0.0",
                "StationaryAlphaDampX = 0.6", "StationaryAlphaDampY = 0.6", "StationaryAlphaDampZ = 0.6",
                "StationaryVelocDampX = 0.6", "StationaryVelocDampY = 0.6", "StationaryVelocDampZ = 0.6",
                "ExplodeEndOfLifespan = true" })
            lines.push_back(line);
        lines.insert(lines.begin() + 4, std::string("lifeSpan = ") + kWreckLife);
        projected.emplace(wreck, Join(lines));
        const auto &key = file.first;
        auto craft = Lines(file.second);
        Set(craft, "gameobjectclass", "usevehiclecrashondeath", "false");
        projected[key] = Join(craft);
        ++wrecks;
    }
    return wrecks;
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
