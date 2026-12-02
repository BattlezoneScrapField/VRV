#ifndef VRV_WEAPON_FX_H
#define VRV_WEAPON_FX_H
#include "RuntimeAi.h"
#include "DecalProfiles.h"
#include <algorithm>
#include <cctype>
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <functional>
#include <map>
#include <set>
#include <string>
#include <vector>

namespace vrv { namespace runtime { namespace weaponfx {
// Weapon effects nearer the first Battlezone II (T-661, docs/WEAPON_FX.md).
// BZCC kept BZ2's weapon ODFs and mostly added particles, but drew the hits
// small and dim: a bullet's spark on a craft is 1.3 m and BZ2's hot embers
// flying off it are gone, rocket and stabber hits light 25 m where BZ2 lit
// 60 m. VRV projects the player's own weapon, ordnance and explosion ODFs:
// bigger muzzle flashes, wider trails, bigger hits (small ones most), more
// embers where a hit already throws them, embers flying off craft and
// buildings again where it throws none, brighter lights, and (T-673) tiny
// weld sparks off every hit and saturated, never thin, shots. Damage, kick,
// sound and how long a flash or spark lasts stay as they are; smoke and dust
// linger a little longer. Particles are presentation only. Network sessions
// use the same chip definitions on every peer for the engine's ODF check.
static const char *const kMARK = "// VRV weapon effects (T-661, WeaponFx.h)";
static const float kMUZZLE = 1.4f, kTRAIL = 1.3f, kTRACE = 1.4f;
static const float kLIGHT = 1.5f, kLIGHT_CAP = 60.0f, kSMOKE_TIME = 1.25f;
static const int kMAX_TYPES = 16; // [ExplosionClass] particleTypes, engine limit
static const int kEMBER_EXTRA = 4; // embers a hit throws: half again, at most this many more
// BZ2 Effects (Bz2Classic.h) drew the file: only what VRV adds over any drawing goes on it.
static const char *const kBZ2_MARK = "// VRV BZ2 effects";

// What an ODF is to a shot: the weapon (its muzzle flash), the ordnance (its
// trail), an explosion where it lands (ground, expiry) or where it hits
// something (craft, building: there the embers fly).
enum Role { kNONE = 0, kMUZZLE_ROLE, kTRAIL_ROLE, kIMPACT_ROLE, kHIT_ROLE };

inline std::string Num(float value) {
    char text[32];
    snprintf(text, sizeof(text), "%.3f", value);
    std::string s(text);
    while(s.size() > 1 && s.back() == '0' && s[s.size() - 2] != '.') s.pop_back();
    return s;
}
// A hit's sprite grows by its size: small ones most (a bullet's spark),
// big ones (a missile's fireball) hardly, so a big blast is not overdone.
inline float ImpactFactor(float radius) { return radius < 4.0f ? 1.4f : radius < 15.0f ? 1.25f : 1.1f; }

// One ODF read once: its lines and, for each section and key, the lines that
// hold it (each Get of the plain line list reads every line again, which at
// hundreds of files cost more than half a second at each mission start).
// Get and Set behave as RuntimeData.h's: the last value read, every one set.
struct Doc {
    std::vector<std::string> lines;
    std::vector<std::string> sections;
    std::map<std::string, std::map<std::string, std::vector<size_t>>> keys;
    Doc() = default;
    explicit Doc(std::vector<std::string> text) : lines(std::move(text)) { Index(); }
    void Index() {
        keys.clear(); sections.clear();
        std::string current;
        for(size_t i = 0; i < lines.size(); ++i) {
            const auto s = Section(lines[i]);
            if(!s.empty()) {
                current = s;
                if(!keys.count(s)) { sections.push_back(s); keys[s]; }
                continue;
            }
            if(current.empty()) continue;
            const auto k = Key(lines[i]);
            if(!k.empty()) keys[current][k].push_back(i);
        }
    }
    bool Has(const std::string &section) const { return keys.count(section) != 0; }
    std::string Get(const std::string &section, const std::string &key) const {
        const auto s = keys.find(section);
        if(s == keys.end()) return std::string();
        const auto k = s->second.find(key);
        return k == s->second.end() || k->second.empty() ? std::string() : Value(lines[k->second.back()]);
    }
    void Set(const std::string &section, const std::string &key, const std::string &value) {
        const auto s = keys.find(section);
        if(s != keys.end()) {
            const auto k = s->second.find(key);
            if(k != s->second.end() && !k->second.empty()) { for(size_t i : k->second) lines[i] = key + " = " + value + " // VRV"; return; }
        }
        vrv::runtime::Set(lines, section, key, value);
        Index();
    }
};
// Whether Text may hold the section "[Name]" (Name in lower case), whatever
// its case: a quick look before reading it line by line.
inline bool MayName(const std::string &text, const char *name) {
    const size_t length = strlen(name);
    for(size_t at = text.find('['); at != std::string::npos; at = text.find('[', at + 1)) {
        size_t i = 0;
        while(i < length && at + 1 + i < text.size() && std::tolower(static_cast<unsigned char>(text[at + 1 + i])) == name[i]) ++i;
        if(i == length) return true;
    }
    return false;
}
inline std::string Plain(const std::string &value) { return Lower(Unquote(Trim(value))); }
// A number key of a section scaled; a light's radius up to the cap (one
// already above it stays). Missing keys stay missing.
inline void ScaleKey(Doc &doc, const std::string &section, const std::string &key, float factor, float cap = 0.0f) {
    const auto value = Plain(doc.Get(section, key));
    if(value.empty() || value.find(' ') != value.npos) return;
    char *end = nullptr;
    const float v = strtof(value.c_str(), &end);
    if(end == value.c_str() || v <= 0.0f) return;
    float scaled = v * factor;
    if(cap > 0.0f) scaled = v >= cap ? v : (std::min)(scaled, cap);
    doc.Set(section, key, Num(scaled));
}
inline float KeyValue(const Doc &doc, const std::string &section, const std::string &key) {
    return static_cast<float>(atof(Plain(doc.Get(section, key)).c_str()));
}

// One section that draws something, by what the file is to the shot.
inline void ScaleSection(Doc &doc, const std::string &section, Role role) {
    const auto base = Plain(doc.Get(section, "renderbase"));
    if(base.empty() || base == "draw_multi" || base == "draw_emit" || base == "draw_null") return;
    if(base == "draw_light") {
        for(const char *key : { "startradius", "finishradius" }) ScaleKey(doc, section, key, kLIGHT, kLIGHT_CAP);
        return;
    }
    const bool trail = base == "draw_trail" || base == "draw_tracer";
    float factor = role == kMUZZLE_ROLE ? kMUZZLE : role == kTRAIL_ROLE ? kTRAIL : 1.0f;
    if(role == kIMPACT_ROLE || role == kHIT_ROLE) {
        const float radius = (std::max)(KeyValue(doc, section, "startradius"), KeyValue(doc, section, "finishradius"));
        factor = trail ? kTRACE : ImpactFactor(radius);
        // Smoke, dust and scorch (alpha blended): a little bigger, a little longer.
        if(!trail && Plain(doc.Get(section, "textureblend")).find("invsrcalpha") != std::string::npos) {
            factor = 1.0f + (factor - 1.0f) * 0.5f;
            if(Plain(doc.Get(section, "simulatebase")) != "sim_chunk")
                for(const char *key : { "lifetime", "animatetime" }) ScaleKey(doc, section, key, kSMOKE_TIME);
        }
    }
    for(const char *key : { "startradius", "finishradius" }) ScaleKey(doc, section, key, factor);
}

// Embers that fly off a craft or a building, as BZ2's bullet hits threw
// them (spark.tga twirling on sim_ember, with a trail).
static const char *const kSpark[] = { "simulateBase = \"sim_ember\"", "lifeTime = 0.8", "renderBase = \"draw_twirl\"",
    "textureName = \"spark.tga\"", "textureBlend = \"one one modulate\"", "startColor = \"255 230 140 255\"",
    "finishColor = \"255 70 0 0\"", "startRadius = 0.25", "finishRadius = 0.08", "animateTime = 0.8", "rotationRate = 20.0", nullptr };
static const char *const kSparkTrail[] = { "simulateBase = \"sim_ember\"", "lifeTime = 0.8", "renderBase = \"draw_trail\"",
    "textureName = \"trail.tga\"", "textureBlend = \"one one modulate\"", "startColor = \"255 160 40 255\"",
    "finishColor = \"255 30 0 0\"", "startRadius = 0.04", "finishRadius = 0.0", "trailTime = 0.6", "segmentTime = 0.1", nullptr };
struct Ember { const char *section; int count; const char *const *body; };
static const Ember kEmbers[] = { { "vrvspark", 3, kSpark }, { "vrvsparktrail", 2, kSparkTrail } };

// Tiny sparks off every hit and every landing, as off a weld (T-673): a hot
// point and a thin streak, falling and bouncing on the ground (sim_ember).
// Everything a shot hits throws them, in any weapon, over BZ2's drawing too.
static const char *const kWeld[] = { "simulateBase = \"sim_ember\"", "lifeTime = 1.2", "maxCount = 400", "renderBase = \"draw_twirl\"",
    "textureName = \"spark.tga\"", "textureBlend = \"one one modulate\"", "startColor = \"255 150 50 255\"",
    "finishColor = \"255 50 0 0\"", "startRadius = 0.06", "finishRadius = 0.02", "animateTime = 1.2", "rotationRate = 20.0",
    "BottomInteractsWithTerrain = false", nullptr };
static const char *const kWeldStreak[] = { "simulateBase = \"sim_ember\"", "lifeTime = 0.5", "maxCount = 400", "renderBase = \"draw_trail\"",
    "textureName = \"trail.tga\"", "textureBlend = \"one one modulate\"", "startColor = \"255 140 40 255\"",
    "finishColor = \"255 40 0 0\"", "startRadius = 0.03", "finishRadius = 0.0", "trailTime = 0.1", "segmentTime = 0.03", nullptr };
// How many and how fast by the hit's biggest sprite: a bullet's spark, a
// cannon's flash, a missile's fireball.
struct WeldSize { float below; int points, streaks; const char *veloc, *bias; };
static const WeldSize kWeldSizes[] = { { 5.0f, 5, 3, "6.0 5.0 6.0", "0.0 2.5 0.0" }, { 20.0f, 8, 5, "9.0 7.0 9.0", "0.0 3.0 0.0" },
    { 1e30f, 14, 9, "14.0 11.0 14.0", "0.0 4.0 0.0" } };

// A minigun's hit as the chain gun's and the ion gun's (T-819, owner: the same
// particles on a hit as Chaingun and Iongun, the minigun's thicker and easier to
// see). Stock xbulcar, xbulbld and xbulgnd throw none: hot sparks flung fast and
// high (25 m/s, 10 up, as xchaincar_c and xioncar) with trails, thicker than
// theirs (18 cm against 8), and dirt chunks where it lands on the ground (as
// xchaingnd_c). The same definitions on every peer.
static const char *const kMiniSpark[] = { "simulateBase = \"sim_ember\"", "lifeTime = 0.9", "renderBase = \"draw_twirl\"",
    "textureName = \"spark.tga\"", "textureBlend = \"one one modulate\"", "startColor = \"255 225 120 255\"",
    "finishColor = \"255 110 20 0\"", "startRadius = 0.18", "finishRadius = 0.07", "animateTime = 0.9", "rotationRate = 20.0",
    "BottomInteractsWithTerrain = false", nullptr };
static const char *const kMiniTrail[] = { "simulateBase = \"sim_ember\"", "lifeTime = 0.8", "renderBase = \"draw_trail\"",
    "textureName = \"trail2.tga\"", "textureBlend = \"one one modulate\"", "textureRate = 2.5", "startColor = \"255 170 60 255\"",
    "finishColor = \"230 120 30 0\"", "startRadius = 0.06", "finishRadius = 0.0", "trailTime = 0.8", "segmentTime = 0.1", nullptr };
static const char *const kMiniChunk[] = { "simulateBase = \"sim_chunk\"", "lifeTime = 3.0", "renderBase = \"draw_twirl\"",
    "textureName = \"dirt.tga\"", "textureBlend = \"srcalpha invsrcalpha modulatealpha\"", "startColor = \"20 20 20 255\"",
    "finishColor = \"20 20 20 0\"", "startRadius = 0.1", "finishRadius = 0.1", "animateTime = 3.0", "BottomInteractsWithTerrain = false", nullptr };
struct Burst { const char *section; int count; const char *veloc, *bias; const char *const *body; bool ground; };
static const Burst kMiniBurst[] = { { "vrvminispark", 3, "25.0 25.0 25.0", "0.0 10.0 0.0", kMiniSpark, false },
    { "vrvminitrail", 2, "24.0 28.0 24.0", "0.0 9.0 0.0", kMiniTrail, false },
    { "vrvminichunk", 2, "12.5 16.0 12.5", "0.0 8.0 0.0", kMiniChunk, true } };
// The burst as the explosion's next classes, room permitting (the engine reads
// 16; the weld sparks come after it). Chunks only where the shot lands
// (xplGround, xplExpire). An inherited list is the parent's. False: none added.
inline bool MinigunBurst(Doc &doc, const std::string &stem, Role role) {
    if(!doc.Has("explosionclass") || doc.Has("vrvminispark")) return false;
    const auto text = doc.Get("explosionclass", "particletypes");
    const int declared = atoi(Plain(text).c_str());
    if(text.empty() || declared < 0 || declared >= kMAX_TYPES) return false;
    int types = declared;
    for(const Burst &b : kMiniBurst) {
        if(b.ground && role != kIMPACT_ROLE) continue;
        if(types >= kMAX_TYPES) break;
        const std::string n = std::to_string(++types);
        doc.Set("explosionclass", "particleclass" + n, "\"" + stem + "." + b.section + "\"");
        doc.Set("explosionclass", "particlecount" + n, std::to_string(b.count));
        doc.Set("explosionclass", "particleveloc" + n, std::string("\"") + b.veloc + "\"");
        doc.Set("explosionclass", "particlebias" + n, std::string("\"") + b.bias + "\"");
        doc.Set("explosionclass", "particleinherit" + n, "\"0.8 0.8 0.8\"");
        doc.lines.push_back("[" + std::string(b.section) + "]");
        for(const char *const *line = b.body; *line; ++line) doc.lines.push_back(*line);
        doc.Index();
    }
    if(types == declared) return false;
    doc.Set("explosionclass", "particletypes", std::to_string(types));
    return true;
}
// Ordnance the Minigun emphasis covers: stock minigun_a/c and variant mini_*.
inline bool MinigunStem(const std::string &stem) { return stem.compare(0, 4, "mini") == 0; }

// The sparks as the explosion's next particle classes: both while the list has
// room (the engine reads 16), the point alone at 15, none at 16. A class written
// past the declared count (xgaussbld) is overwritten, so it stays unseen. An
// inherited list is the parent's. False: nothing added.
struct Chips {bool on=true;float life=4,size=1.5f,density=1;int limit=8192;};
inline Chips MissionChips(bool network,const Chips& saved){return network?Chips{}:saved;}
inline bool AddWeld(Doc &doc, const std::string &stem,const Chips& chips=Chips()) {
    if(!chips.on || chips.density<=0 || !doc.Has("explosionclass") || doc.Has("vrvweld")) return false;
    const int declared = atoi(Plain(doc.Get("explosionclass", "particletypes")).c_str());
    if(declared < 0 || declared >= kMAX_TYPES || doc.Get("explosionclass","particletypes").empty()) return false;
    float biggest = 0.0f;
    for(const auto &section : doc.sections) {
        const auto base = Plain(doc.Get(section, "renderbase"));
        if(base.empty() || base == "draw_light" || base == "draw_multi" || base == "draw_emit") continue;
        biggest = (std::max)({ biggest, KeyValue(doc, section, "startradius"), KeyValue(doc, section, "finishradius") });
    }
    const WeldSize *size = kWeldSizes;
    while(biggest >= size->below) ++size;
    const struct { const char *section; int count; const char *const *body; } parts[] = {
        { "vrvweld", size->points, kWeld }, { "vrvweldstreak", size->streaks, kWeldStreak } };
    int types = declared;
    for(const auto &part : parts) {
        if(types >= kMAX_TYPES) break;
        const std::string n = std::to_string(++types);
        doc.Set("explosionclass", "particleclass" + n, "\"" + stem + "." + part.section + "\"");
        doc.Set("explosionclass", "particlecount" + n, std::to_string((std::max)(1,static_cast<int>(part.count*chips.density+.5f))));
        doc.Set("explosionclass", "particleveloc" + n, std::string("\"") + size->veloc + "\"");
        doc.Set("explosionclass", "particlebias" + n, std::string("\"") + size->bias + "\"");
        doc.lines.push_back("[" + std::string(part.section) + "]");
        for(const char *const *line = part.body; *line; ++line) doc.lines.push_back(*line);
        doc.Index();
        doc.Set(part.section,"lifetime",Num(chips.life));
        doc.Set(part.section,"maxcount",std::to_string(chips.limit));
        doc.Set(part.section,"startradius",Num((!strcmp(part.section,"vrvweld")?.06f:.03f)*chips.size));
        if(!strcmp(part.section,"vrvweld")) {
            doc.Set(part.section,"finishradius",Num(.02f*chips.size));
            doc.Set(part.section,"animatetime",Num(chips.life));
        }
    }
    doc.Set("explosionclass", "particletypes", std::to_string(types));
    return true;
}

// What a particle class of another file ("stem.section") simulates, in lower
// case; empty when the file or the section is unknown.
using Simulation = std::function<std::string(const std::string &stem, const std::string &section)>;

// The explosion's own particle classes: more embers where it throws them
// (its own or another file's, as xleadcar throws xbulcar.spark), and embers
// where it hits something and throws none (room permitting).
inline void ProjectParticles(Doc &doc, const std::string &stem, Role role, const Simulation &other) {
    if(!doc.Has("explosionclass")) return;
    int types = 0;
    for(int i = 1; i <= kMAX_TYPES; ++i)
        if(!doc.Get("explosionclass", "particleclass" + std::to_string(i)).empty()) types = i;
    const int declared = atoi(Plain(doc.Get("explosionclass", "particletypes")).c_str());
    if(declared < 0 || doc.Get("explosionclass","particletypes").empty()) return; // an inherited list is projected on its parent
    const int listed = (std::min)(declared, kMAX_TYPES);
    bool embers = false;
    for(int i = 1; i <= listed; ++i) {
        const auto ref = Plain(doc.Get("explosionclass", "particleclass" + std::to_string(i)));
        const auto dot = ref.find('.');
        std::string simulation;
        if(dot == ref.npos) simulation = ref.empty() ? std::string() : Plain(doc.Get(ref, "simulatebase"));
        else if(ref.substr(0, dot) == stem) simulation = Plain(doc.Get(ref.substr(dot + 1), "simulatebase"));
        else if(other) simulation = other(ref.substr(0, dot), ref.substr(dot + 1));
        if(simulation != "sim_ember") continue;
        embers = true;
        const auto key = "particlecount" + std::to_string(i);
        const int count = atoi(Plain(doc.Get("explosionclass", key)).c_str());
        if(count > 0) doc.Set("explosionclass", key, std::to_string((std::min)(count + (count + 1) / 2, count + kEMBER_EXTRA)));
    }
    // A class written past the declared count (xgaussbld: 3 declared, a 4th
    // written) would come alive with the count raised: no embers there.
    if(role != kHIT_ROLE || embers || types > listed || listed + 4 > kMAX_TYPES) return;
    types = listed;
    for(const Ember &ember : kEmbers) {
        const std::string n = std::to_string(++types);
        doc.Set("explosionclass", "particleclass" + n, "\"" + stem + "." + ember.section + "\"");
        doc.Set("explosionclass", "particlecount" + n, std::to_string(ember.count));
        doc.Set("explosionclass", "particleveloc" + n, "\"6.0 6.0 6.0\"");
        doc.Set("explosionclass", "particlebias" + n, "\"0.0 1.5 0.0\"");
        doc.lines.push_back("[" + std::string(ember.section) + "]");
        for(const char *const *line = ember.body; *line; ++line) doc.lines.push_back(*line);
        doc.Index();
    }
    doc.Set("explosionclass", "particletypes", std::to_string(types));
}

// Saturated, meaty shots in every weapon (T-673). A colour "r g b a" with its
// weakest channels pulled down and the strongest at full, as BZ2's are ("120
// 127 230" comes to "70 82 255"): grey, white and dark ones stay, so a smoke
// stays smoke and a white core white.
inline std::string Saturated(const std::string &color) {
    int c[3] = { 0, 0, 0 }, alpha = 255;
    const int read = sscanf_s(color.c_str(), "%d %d %d %d", &c[0], &c[1], &c[2], &alpha);
    if(read < 3) return color;
    const int top = (std::max)({ c[0], c[1], c[2] }), low = (std::min)({ c[0], c[1], c[2] });
    if(top < 150 || (top - low) * 10 < top) return color;
    const float floor = low * 0.65f, scale = 255.0f / (top - floor);
    char text[48];
    if(read == 3) snprintf(text, sizeof(text), "%d %d %d", static_cast<int>((c[0] - floor) * scale + 0.5f), static_cast<int>((c[1] - floor) * scale + 0.5f), static_cast<int>((c[2] - floor) * scale + 0.5f));
    else snprintf(text, sizeof(text), "%d %d %d %d", static_cast<int>((c[0] - floor) * scale + 0.5f), static_cast<int>((c[1] - floor) * scale + 0.5f), static_cast<int>((c[2] - floor) * scale + 0.5f), alpha);
    return text;
}
static const float kTHIN = 0.45f, kMEATY = 0.55f, kMEATY_CORE = 0.1f; // metres; keep already-wide shells unchanged
// What of the shot can be seen: drawn, not smoke, not almost clear.
inline std::vector<std::string> SeenSections(const Doc &doc) {
    std::vector<std::string> seen;
    for(const auto &section : doc.sections) {
        const auto base = Plain(doc.Get(section, "renderbase"));
        if(base != "draw_tracer" && base != "draw_trail" && base != "draw_bolt" && base != "draw_twirl" && base != "draw_twirl_trail" && base != "draw_sprite") continue;
        if(Plain(doc.Get(section, "textureblend")).find("invsrcalpha") != std::string::npos) continue;
        int r = 0, g = 0, b = 0, alpha = 255;
        if(sscanf_s(Plain(doc.Get(section, "startcolor")).c_str(), "%d %d %d %d", &r, &g, &b, &alpha) == 4 && alpha < 64) continue;
        seen.push_back(section);
    }
    return seen;
}
// A shot drawn thinner than kTHIN at its widest grows to kMEATY, no part of it
// under kMEATY_CORE. A shot that is fat somewhere keeps its shape.
inline void Meaty(Doc &doc) {
    const auto seen = SeenSections(doc);
    float widest = 0.0f;
    for(const auto &section : seen) widest = (std::max)({ widest, KeyValue(doc, section, "startradius"), KeyValue(doc, section, "finishradius") });
    if(widest <= 0.0f || widest >= kTHIN) return;
    const float factor = kMEATY / widest;
    for(const auto &section : seen)
        for(const char *key : { "startradius", "finishradius" }) {
            const float value = KeyValue(doc, section, key);
            if(value > 0.0f) doc.Set(section, key, Num((std::max)(value * factor, kMEATY_CORE)));
        }
}
inline void SaturateShot(Doc &doc) {
    for(const auto &section : SeenSections(doc))
        for(const char *key : { "startcolor", "finishcolor" }) {
            const auto color = Plain(doc.Get(section, key));
            if(color.empty()) continue;
            const auto saturated = Saturated(color);
            if(saturated != color) doc.Set(section, key, "\"" + saturated + "\"");
        }
}
// The requested Minigun emphasis is independent of the generic thin-shot pass.
// Match ordnance basenames, including stock minigun_a/c and variant mini_*.
inline void BoldMinigun(Doc& doc,const std::string& stem) {
    if(!MinigunStem(stem))return;
    const auto sections=SeenSections(doc);float widest=0;
    for(const auto& section:sections)widest=(std::max)({widest,KeyValue(doc,section,"startradius"),KeyValue(doc,section,"finishradius")});
    if(widest<=0 || widest>=.85f)return;
    for(const auto& section:sections)for(const char* key:{"startradius","finishradius"}) {
        const float radius=KeyValue(doc,section,key);if(radius>0)doc.Set(section,key,Num(radius*.85f/widest));
    }
}

// Plasma keeps its original animated flame, with a bright compact head and
// a wider coloured body over it. This changes render sections alone.
inline void Plasma(Doc& doc,const std::string& stem) {
    if(stem.find("plasma")==std::string::npos || !doc.Has("ordnanceclass") || doc.Has("vrvplasma"))return;
    const auto original=doc.Get("ordnanceclass","rendername");if(original.empty())return;
    doc.Set("ordnanceclass","rendername","\""+stem+".vrvplasma\"");
    doc.Set("vrvplasma","renderbase","\"draw_multi\"");
    doc.Set("vrvplasma","rendercount","3");
    doc.Set("vrvplasma","rendername1",original);
    doc.Set("vrvplasma","rendername2","\""+stem+".vrvplasmaglow\"");
    doc.Set("vrvplasma","rendername3","\""+stem+".vrvplasmacore\"");
    for(const char* section:{"vrvplasmaglow","vrvplasmacore"}) {
        const bool core=!strcmp(section,"vrvplasmacore");
        doc.Set(section,"renderbase","\"draw_tracer\"");
        doc.Set(section,"texturename","\"spark2.tga\"");
        doc.Set(section,"textureblend","\"one one modulate\"");
        doc.Set(section,"startcolor",core?"\"255 255 240 255\"":"\"170 255 70 220\"");
        doc.Set(section,"finishcolor",core?"\"255 255 240 180\"":"\"30 255 0 0\"");
        doc.Set(section,"startradius",core?"0.2":"0.75");
        doc.Set(section,"finishradius",core?"0.2":"0.75");
        doc.Set(section,"tracerlength",core?"0.9":"3.0");
    }
}

// One file projected for its role; the same text when it draws nothing VRV
// changes or was projected already. Other tells the particle classes it
// borrows from other files.
inline std::string ProjectFile(const std::string &name, const std::string &original, Role role, const Simulation &other = Simulation(),const Chips& chips=Chips(),bool minigun=false) {
    if(role == kNONE || original.find(kMARK) != std::string::npos) return original;
    Doc doc(Lines(original));
    const auto stem = Lower(name.size() > 4 ? name.substr(0, name.size() - 4) : name);
    const auto sections = doc.sections;
    for(const auto &section : sections) ScaleSection(doc, section, role);
    if(role == kTRAIL_ROLE) { SaturateShot(doc); Meaty(doc); BoldMinigun(doc,stem); Plasma(doc,stem); }
    if(role == kIMPACT_ROLE || role == kHIT_ROLE) {
        ProjectParticles(doc, stem, role, other);
        if(minigun) MinigunBurst(doc, stem, role);
        AddWeld(doc, stem,chips);
    }
    const auto text = Join(doc.lines);
    if(text == Join(Lines(original))) return original;
    return std::string(kMARK) + "\r\n" + text;
}

// A file BZ2 Effects drew: BZ2's colours and sizes stay, the sparks go on its
// hits and a thin shot of BZ2's grows. The same text when nothing changes.
inline std::string OverBz2(const std::string &name, const std::string &projected, Role role,const Chips& chips=Chips(),bool minigun=false) {
    if(role != kTRAIL_ROLE && role != kIMPACT_ROLE && role != kHIT_ROLE) return projected;
    Doc doc(Lines(projected));
    const auto stem = Lower(name.size() > 4 ? name.substr(0, name.size() - 4) : name);
    if(role == kTRAIL_ROLE) {Meaty(doc);BoldMinigun(doc,stem);Plasma(doc,stem);}
    else {if(minigun)MinigunBurst(doc,stem,role);AddWeld(doc, stem,chips);}
    const auto text = Join(doc.lines);
    return text == Join(Lines(projected)) ? projected : text;
}

inline std::string OdfName(const std::string &value) {
    auto name = Plain(value);
    if(name.empty() || name == "null") return std::string();
    if(name.size() < 4 || name.compare(name.size() - 4, 4, ".odf") != 0) name += ".odf";
    return SafeOdfName(name) ? name : std::string();
}

// Every weapon, ordnance and explosion of a shot among Originals (and the
// ordnance and explosions they name that Read finds elsewhere), each with
// its role; a hit on something wins over a landing.
// Minigun, when given, gets the explosions a minigun's ordnance names (and the
// parents their particle lists come from) for the T-819 burst.
// T-832: what a blast is (CombatVisuals.h Blast): the most damage of the
// rounds that make it and of itself, its damage radius, whether a mortar
// (grenade, bouncebomb) lands with it. Keyed by the blast's name.
struct BlastInfo { float damage = 0, radius = 0; bool mortar = false; int source = vrv::hitmarker::UnknownWeapon; };
inline std::map<std::string, Role> Roles(const std::map<std::string, std::string> &originals,
    const std::function<std::string(const std::string &)> &read, std::map<std::string, std::string> &extra,
    std::set<std::string> *minigun = nullptr, std::map<std::string, BlastInfo> *blasts = nullptr) {
    std::map<std::string, Role> roles;
    const auto text = [&](const std::string &name) -> const std::string & {
        const auto found = originals.find(name);
        if(found != originals.end()) return found->second;
        auto added = extra.find(name);
        if(added == extra.end()) added = extra.emplace(name, read ? read(name) : std::string()).first;
        return added->second;
    };
    const auto mark = [&](const std::string &name, Role role) {
        if(name.empty()) return;
        auto &current = roles[name];
        if(role > current) current = role;
    };
    std::vector<std::string> ordnance;
    for(const auto &file : originals) {
        // Most ODFs are craft and buildings: only a file naming either class is read
        // line by line (thousands of files at each mission start).
        if(!MayName(file.second, "weaponclass") && !MayName(file.second, "ordnanceclass")) continue;
        const Doc doc(Lines(file.second));
        if(doc.Has("weaponclass")) {
            mark(file.first, kMUZZLE_ROLE);
            const auto ord = OdfName(doc.Get("weaponclass", "ordname"));
            if(!ord.empty()) ordnance.push_back(ord);
            if(doc.Has("chargegunclass")) {
                for(int stage = 1; stage <= 10; ++stage) {
                    const auto chargeOrd = OdfName(doc.Get("chargegunclass", "ordname" + std::to_string(stage)));
                    if(!chargeOrd.empty()) ordnance.push_back(chargeOrd);
                }
            }
        }
        if(doc.Has("ordnanceclass")) ordnance.push_back(file.first);
    }
    std::sort(ordnance.begin(), ordnance.end());
    ordnance.erase(std::unique(ordnance.begin(), ordnance.end()), ordnance.end());
    // T-832: values through the classLabel chain (a child's own first), each file read once.
    std::map<std::string, Doc> docs;
    const auto docOf = [&](const std::string &name) -> const Doc & {
        auto at = docs.find(name);
        if(at == docs.end()) at = docs.emplace(name, Doc(Lines(text(name)))).first;
        return at->second;
    };
    const auto parentOf = [](const Doc &doc) {
        for(const char *section : { "ordnanceclass", "explosionclass", "gameobjectclass" }) {
            const auto base = Plain(doc.Get(section, "classlabel"));
            if(!base.empty()) return base;
        }
        return std::string();
    };
    // Doc indexes plain keys only: damageValue(N) has parentheses, so the
    // section's lines are read as they are (the last one wins, as in Get).
    const auto raw = [](const Doc &doc, const std::string &section, const std::string &key) {
        std::string current, found;
        for(const auto &line : doc.lines) {
            const auto s = Section(line);
            if(!s.empty()) { current = s; continue; }
            if(current != section) continue;
            const auto at = line.find('=');
            if(at != line.npos && Lower(Trim(line.substr(0, at))) == key) found = Value(line);
        }
        return Plain(found);
    };
    const auto inherited = [&](std::string name, const char *section, const char *key) {
        for(int depth = 0; depth < 8 && !name.empty(); ++depth) {
            const Doc &doc = docOf(name);
            const auto value = raw(doc, section, key);
            if(!value.empty()) return value;
            const auto next = OdfName(parentOf(doc));
            if(next.empty() || next == name || text(next).empty()) break;
            name = next;
        }
        return std::string();
    };
    // The engine's class at the end of the chain (grenade, bullet, ...).
    const auto engineClass = [&](std::string name) {
        for(int depth = 0; depth < 8; ++depth) {
            const auto base = parentOf(docOf(name));
            const auto next = OdfName(base);
            if(next.empty() || next == name || text(next).empty()) return base;
            name = next;
        }
        return std::string();
    };
    const auto damage = [&](const std::string &name, const char *section) {
        float most = 0;
        for(const char *key : { "damagevalue(n)", "damagevalue(l)", "damagevalue(h)", "damagevalue(s)", "damagevalue(d)", "damagevalue(a)" }) {
            const float value = static_cast<float>(std::atof(inherited(name, section, key).c_str()));
            if(value == value && value > most && value < 1e9f) most = value;
        }
        return most;
    };
    for(const auto &name : ordnance) {
        const Doc &doc = docOf(name);
        if(!doc.Has("ordnanceclass")) continue;
        mark(name, kTRAIL_ROLE);
        for(const char *key : { "xplground", "xplexpire" }) mark(OdfName(inherited(name, "ordnanceclass", key)), kIMPACT_ROLE);
        for(const char *key : { "xplvehicle", "xplperson", "xplbuilding" }) mark(OdfName(inherited(name, "ordnanceclass", key)), kHIT_ROLE);
        if(blasts) {
            const auto kind = engineClass(name);
            const bool mortar = kind == "grenade" || kind == "bouncebomb";
            const float hit = damage(name, "ordnanceclass");
            for(const char *key : { "xplground", "xplexpire", "xplvehicle", "xplperson", "xplbuilding" }) {
                const auto blast = OdfName(inherited(name, "ordnanceclass", key));
                if(blast.empty()) continue;
                auto &info = (*blasts)[blast.substr(0, blast.size() - 4)];
                info.damage = (std::max)({ info.damage, hit, damage(blast, "explosionclass") });
                const float reach = static_cast<float>(std::atof(inherited(blast, "explosionclass", "damageradius").c_str()));
                if(reach == reach && reach > info.radius && reach < 1e6f) info.radius = reach;
                // Only where a mortar lands: a hit on a craft is not its crater.
                if(mortar && (!std::strcmp(key, "xplground") || !std::strcmp(key, "xplexpire"))) info.mortar = true;
            }
        }
        if(minigun && MinigunStem(Lower(name)))
            for(const char *key : { "xplground", "xplexpire", "xplvehicle", "xplperson", "xplbuilding" }) {
                const auto blast = OdfName(inherited(name, "ordnanceclass", key));
                if(!blast.empty()) minigun->insert(blast);
            }
    }
    // Inherited impact lists were previously skipped here and in the child,
    // leaving some weapons without sparks. Project their parents too, without
    // replacing a child's native damage/sound or duplicating inherited lists.
    std::vector<std::pair<std::string,Role>> pending;
    for(const auto& role:roles)if(role.second==kIMPACT_ROLE || role.second==kHIT_ROLE)pending.push_back(role);
    std::map<std::string,Role> visited;
    for(size_t i=0;i<pending.size();++i) {
        const auto item=pending[i];if(visited[item.first]>=item.second)continue;
        visited[item.first]=item.second;
        const Doc doc(Lines(text(item.first)));
        const auto base=Plain(doc.Get("explosionclass","classlabel"));
        if(base.empty() || base=="explosion")continue;
        const auto parent=OdfName(base);if(parent.empty())continue;
        if(minigun && minigun->count(item.first))minigun->insert(parent);
        mark(parent,item.second);pending.push_back({parent,roles[parent]});
    }
    return roles;
}

// Projects into Projected every weapon, ordnance and explosion of a shot;
// a name already there keeps its own projection (the death effects, the AI's
// craft). Returns the files projected. All or nothing: a file it cannot read
// throws before Projected changes, so the caller can go on without them.
inline int ProjectWeaponFx(const std::map<std::string, std::string> &originals, std::map<std::string, std::string> &projected,
    const std::function<std::string(const std::string &)> &read,std::vector<std::string>* impactNames=nullptr,const Chips& chips=Chips(),
    std::map<std::string, BlastInfo>* blasts=nullptr) {
    std::map<std::string, std::string> extra;
    const auto text = [&](const std::string &name) -> const std::string & {
        const auto found = originals.find(name);
        if(found != originals.end()) return found->second;
        auto added = extra.find(name);
        if(added == extra.end()) added = extra.emplace(name, read ? read(name) : std::string()).first;
        return added->second;
    };
    // The original particle classes other files borrow, each file read once.
    std::map<std::string, Doc> borrowed;
    const Simulation other = [&](const std::string &stem, const std::string &section) {
        const auto name = OdfName(stem);
        if(name.empty()) return std::string();
        auto found = borrowed.find(name);
        if(found == borrowed.end()) found = borrowed.emplace(name, Doc(Lines(text(name)))).first;
        return Plain(found->second.Get(section, "simulatebase"));
    };
    std::map<std::string, std::string> fx, over;
    std::vector<std::string> impacts;
    std::set<std::string> minigun;
    if(blasts) blasts->clear();
    for(const auto &entry : Roles(originals, read, extra, &minigun, blasts)) {
        if(entry.second==kIMPACT_ROLE || entry.second==kHIT_ROLE)impacts.push_back(entry.first.substr(0,entry.first.size()-4));
        const bool mini = minigun.count(entry.first) != 0;
        const auto made = projected.find(entry.first);
        if(made != projected.end()) {
            if(made->second.compare(0, strlen(kBZ2_MARK), kBZ2_MARK) == 0) {
                auto out = OverBz2(entry.first, made->second, entry.second,chips,mini);
                if(out != made->second) over.emplace(entry.first, std::move(out));
            }
            continue;
        }
        const std::string &source = text(entry.first);
        if(source.empty()) continue;
        auto out = ProjectFile(entry.first, source, entry.second, other,chips,mini);
        if(out != source) fx.emplace(entry.first, std::move(out));
    }
    const int count = static_cast<int>(fx.size() + over.size());
    for(auto &file : fx) projected.emplace(file.first, std::move(file.second));
    for(auto &file : over) projected[file.first] = std::move(file.second);
    if(impactNames)*impactNames=std::move(impacts);
    return count;
}

// T-842: the weapon category (WeaponClass wpnCategory) each blast's decals
// follow. The engine only says which explosion class went off, and weapons of
// different categories share some (installed ODFs: 23 of 174, xbulgnd by guns,
// hand guns and rockets). Such an explosion keeps its name for the category
// most of its ordnance belong to; every other category gets a copy of its own,
// "vrvd_<category>_<name>", and that category's ordnance names the copy. An
// ordnance two categories fire (fafmsl_c) goes with a real category before
// Other, then with the first; ordnance no weapon fires is Other. Only installed
// ODFs decide, never a player's settings, so every peer of a network game
// projects the same files. A copy whose name is taken stays with the owner.
// Returns the files written (copies and the ordnance that names them).
inline std::string AliasName(int category, const std::string &explosion) {
    return std::string("vrvd_") + vrv::decals::SourceKeys[(std::clamp)(category, 0, vrv::decals::Sources - 1)] + "_" + explosion;
}
// Rewrites "<oldStem>.<section>" values inside a copied ODF to "<newStem>.<section>"
// when <section> is defined in that ODF (and optionally rewrites any stem listed in
// extraRemap). Keeps aliased/shadow ODFs independent of pre-mount ParameterDB and
// ParticleClass caches that still hold the stock unprojected ODF.
inline std::string RetargetSectionRefs(const std::string &source, const std::string &oldStem, const std::string &newStem,
    const std::map<std::string, std::string> *extraRemap = nullptr) {
    auto lines = Lines(source);
    std::set<std::string> defined;
    for(const auto &line : lines) {
        const auto s = Section(line);
        if(!s.empty()) defined.insert(s);
    }
    const auto oldLow = Lower(oldStem);
    bool changed = false;
    for(auto &line : lines) {
        if(!Section(line).empty()) continue;
        const auto eq = line.find('=');
        if(eq == line.npos) continue;
        // Stop before any // comment so comments stay untouched.
        const auto slash = line.find("//", eq + 1);
        const auto bodyEnd = (slash == line.npos) ? line.size() : slash;
        size_t a = eq + 1;
        while(a < bodyEnd && (line[a] == ' ' || line[a] == '\t')) ++a;
        size_t b = bodyEnd;
        while(b > a && (line[b - 1] == ' ' || line[b - 1] == '\t' || line[b - 1] == '\r')) --b;
        if(a >= b) continue;
        std::string token = line.substr(a, b - a);
        if(token.size() >= 2 && token.front() == '"' && token.back() == '"')
            token = token.substr(1, token.size() - 2);
        const auto dot = token.find('.');
        if(dot == token.npos || dot == 0 || dot + 1 >= token.size() || token.find('.', dot + 1) != token.npos) continue;
        const auto refStem = Lower(token.substr(0, dot));
        const auto refSec = token.substr(dot + 1);
        const auto refSecLow = Lower(refSec);
        std::string replacementStem;
        if(!oldLow.empty() && refStem == oldLow && defined.count(refSecLow)) replacementStem = newStem;
        else if(extraRemap) {
            const auto found = extraRemap->find(refStem);
            if(found != extraRemap->end()) replacementStem = found->second;
        }
        if(replacementStem.empty()) continue;
        line = line.substr(0, a) + "\"" + replacementStem + "." + refSec + "\"" + line.substr(b);
        changed = true;
    }
    return changed ? Join(lines) : source;
}
inline int ProjectDecalSources(const std::map<std::string, std::string> &originals, std::map<std::string, std::string> &projected,
    const std::function<std::string(const std::string &)> &read, std::vector<std::string> &impacts, std::map<std::string, BlastInfo> &blasts) {
    std::map<std::string, std::string> cache;
    const auto text = [&](const std::string &name) -> const std::string & {
        const auto made = projected.find(name);
        if(made != projected.end()) return made->second;
        const auto own = originals.find(name);
        if(own != originals.end()) return own->second;
        auto at = cache.find(name);
        if(at == cache.end()) at = cache.emplace(name, read ? read(name) : std::string()).first;
        return at->second;
    };
    std::map<std::string, Doc> docs;
    const auto docOf = [&](const std::string &name) -> const Doc & {
        auto at = docs.find(name);
        if(at == docs.end()) at = docs.emplace(name, Doc(Lines(text(name)))).first;
        return at->second;
    };
    // A key through the section's classLabel chain, a child's own first.
    const auto inherited = [&](std::string name, const char *section, const char *key) {
        for(int depth = 0; depth < 8 && !name.empty(); ++depth) {
            const Doc &doc = docOf(name);
            const auto value = Plain(doc.Get(section, key));
            if(!value.empty()) return value;
            const auto next = OdfName(doc.Get(section, "classlabel"));
            if(next.empty() || next == name || text(next).empty()) break;
            name = next;
        }
        return std::string();
    };
    const int other = vrv::hitmarker::UnknownWeapon;
    std::map<std::string, std::set<int>> fired;
    std::set<std::string> ordnance;
    for(const auto &file : originals) {
        const bool weapon = MayName(file.second, "weaponclass"), round = MayName(file.second, "ordnanceclass");
        if(!weapon && !round) continue;
        const Doc &doc = docOf(file.first);
        if(doc.Has("ordnanceclass")) ordnance.insert(file.first);
        if(!doc.Has("weaponclass")) continue;
        const int category = vrv::decals::Category(inherited(file.first, "weaponclass", "wpncategory"));
        const auto addOrd = [&](const std::string &name) {
            if(name.empty() || text(name).empty() || !docOf(name).Has("ordnanceclass")) return;
            fired[name].insert(category);
            ordnance.insert(name);
        };
        addOrd(OdfName(inherited(file.first, "weaponclass", "ordname")));
        if(doc.Has("chargegunclass")) {
            for(int stage = 1; stage <= 10; ++stage)
                addOrd(OdfName(doc.Get("chargegunclass", "ordname" + std::to_string(stage))));
        }
    }
    // xplPerson defaults to xplVehicle when absent; when set it is a blast of
    // its own. A person hit must not give its hole a different weapon category.
    static const char *const kKeys[] = { "xplground", "xplexpire", "xplvehicle", "xplperson", "xplbuilding" };
    // Each explosion: its ordnance by category, and where each names it.
    std::map<std::string, std::map<int, std::vector<std::pair<std::string, const char *>>>> users;
    for(const auto &name : ordnance) {
        int category = other;
        const auto at = fired.find(name);
        if(at != fired.end())
            for(int c : at->second) if(c != other) { category = c; break; }
        for(const char *key : kKeys) {
            const auto blast = OdfName(inherited(name, "ordnanceclass", key));
            if(blast.empty() || text(blast).empty()) continue;
            users[blast][category].emplace_back(name, key);
        }
    }
    std::map<std::string, std::string> files;
    std::map<std::string, std::map<std::string, std::string>> rename;
    std::vector<std::string> added;
    std::map<std::string, BlastInfo> copies;
    for(const auto &blast : users) {
        const auto stem = blast.first.substr(0, blast.first.size() - 4);
        int owner = other;
        size_t most = 0;
        for(const auto &by : blast.second) {
            std::set<std::string> rounds;
            for(const auto &use : by.second) rounds.insert(use.first);
            if(rounds.size() > most) { most = rounds.size(); owner = by.first; }
        }
        BlastInfo &info = blasts[stem];
        info.source = owner;
        for(const auto &by : blast.second) {
            if(by.first == owner) continue;
            const auto alias = AliasName(by.first, stem);
            const auto file = alias + ".odf";
            if(file.size() > 63 || !SafeOdfName(file) || originals.count(file) || projected.count(file)) continue;
            files[file] = RetargetSectionRefs(text(blast.first), stem, alias);
            BlastInfo copy = info;
            copy.source = by.first;
            copies[alias] = copy;
            added.push_back(alias);
            for(const auto &use : by.second) rename[use.first][use.second] = alias;
        }
    }
    for(const auto &round : rename) {
        Doc doc(Lines(text(round.first)));
        for(const auto &key : round.second) doc.Set("ordnanceclass", key.first, "\"" + key.second + "\"");
        files[round.first] = Join(doc.lines);
    }
    for(auto &copy : copies) blasts[copy.first] = copy.second;
    impacts.insert(impacts.end(), added.begin(), added.end());
    std::sort(impacts.begin(), impacts.end());
    impacts.erase(std::unique(impacts.begin(), impacts.end()), impacts.end());
    for(auto &file : files) projected[file.first] = std::move(file.second);
    return static_cast<int>(files.size());
}
}}} // namespace vrv::runtime::weaponfx
#endif
