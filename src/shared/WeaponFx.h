#ifndef VRV_WEAPON_FX_H
#define VRV_WEAPON_FX_H
#include "RuntimeAi.h"
#include <algorithm>
#include <cctype>
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <functional>
#include <map>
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
// buildings again where it throws none, and brighter lights. Damage, kick,
// sound and how long a flash or spark lasts stay as they are; smoke and dust
// linger a little longer. Particles are seen only, never simulated, and the
// text is the same on every machine (a network game has every player's
// projection equal, as the death effects, RuntimeFx.h).
static const char *const kMARK = "// VRV weapon effects (T-661, WeaponFx.h)";
static const float kMUZZLE = 1.4f, kTRAIL = 1.3f, kTRACE = 1.4f;
static const float kLIGHT = 1.5f, kLIGHT_CAP = 60.0f, kSMOKE_TIME = 1.25f;
static const int kMAX_TYPES = 16; // [ExplosionClass] particleTypes, engine limit
static const int kEMBER_EXTRA = 4; // embers a hit throws: half again, at most this many more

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
    if(declared <= 0) return; // the list is inherited: left to the parent's projection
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
    if(role != kHIT_ROLE || embers || types > listed || listed + 2 > kMAX_TYPES) return;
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

// One file projected for its role; the same text when it draws nothing VRV
// changes or was projected already. Other tells the particle classes it
// borrows from other files.
inline std::string ProjectFile(const std::string &name, const std::string &original, Role role, const Simulation &other = Simulation()) {
    if(role == kNONE || original.find(kMARK) != std::string::npos) return original;
    Doc doc(Lines(original));
    const auto stem = Lower(name.size() > 4 ? name.substr(0, name.size() - 4) : name);
    const auto sections = doc.sections;
    for(const auto &section : sections) ScaleSection(doc, section, role);
    if(role == kIMPACT_ROLE || role == kHIT_ROLE) ProjectParticles(doc, stem, role, other);
    const auto text = Join(doc.lines);
    if(text == Join(Lines(original))) return original;
    return std::string(kMARK) + "\r\n" + text;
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
inline std::map<std::string, Role> Roles(const std::map<std::string, std::string> &originals,
    const std::function<std::string(const std::string &)> &read, std::map<std::string, std::string> &extra) {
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
        }
        if(doc.Has("ordnanceclass")) ordnance.push_back(file.first);
    }
    std::sort(ordnance.begin(), ordnance.end());
    ordnance.erase(std::unique(ordnance.begin(), ordnance.end()), ordnance.end());
    for(const auto &name : ordnance) {
        const Doc doc(Lines(text(name)));
        if(!doc.Has("ordnanceclass")) continue;
        mark(name, kTRAIL_ROLE);
        for(const char *key : { "xplground", "xplexpire" }) mark(OdfName(doc.Get("ordnanceclass", key)), kIMPACT_ROLE);
        for(const char *key : { "xplvehicle", "xplbuilding" }) mark(OdfName(doc.Get("ordnanceclass", key)), kHIT_ROLE);
    }
    return roles;
}

// Projects into Projected every weapon, ordnance and explosion of a shot;
// a name already there keeps its own projection (the death effects, the AI's
// craft). Returns the files projected. All or nothing: a file it cannot read
// throws before Projected changes, so the caller can go on without them.
inline int ProjectWeaponFx(const std::map<std::string, std::string> &originals, std::map<std::string, std::string> &projected,
    const std::function<std::string(const std::string &)> &read) {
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
    std::map<std::string, std::string> fx;
    for(const auto &entry : Roles(originals, read, extra)) {
        if(projected.count(entry.first)) continue;
        const std::string &source = text(entry.first);
        if(source.empty()) continue;
        auto out = ProjectFile(entry.first, source, entry.second, other);
        if(out != source) fx.emplace(entry.first, std::move(out));
    }
    const int count = static_cast<int>(fx.size());
    for(auto &file : fx) projected.emplace(file.first, std::move(file.second));
    return count;
}
}}} // namespace vrv::runtime::weaponfx
#endif
