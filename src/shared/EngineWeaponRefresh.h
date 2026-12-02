#pragma once
// Refresh OrdnanceClass / ExplosionClass / WeaponClass visual references that the
// engine already cached during LoadObjects (from stock bz2r_res) before VRV
// mounts its vrv_runtime stream in InitialSetup. Without this refresh, any unit
// embedded in the .bzn (such as Player_1 = ivscout -> gminigun_c -> minigun_c ->
// xbulcar/xbulgnd/xbulbld) keeps stale stock particles and trails for the whole
// mission.
#include "WeaponFx.h"
#include <cstdint>
#include <cstring>
#include <functional>
#include <map>
#include <set>
#include <string>
#include <utility>
#include <vector>

#if defined(_WIN32)
#include <Windows.h>
#include "EngineApiProfile.h"
#endif

namespace vrv { namespace weaponrefresh {

struct OrdnanceEntry {
    std::string stem;
    std::string renderName;
    std::string renderCrcName;
    std::string xplGround;
    std::string xplVehicle;
    std::string xplPerson;
    std::string xplBuilding;
    std::string xplExpire;
    bool hasXplPerson = false;
};

struct ExplosionEntry {
    std::string stem;
    std::string shadowStem;
};

struct WeaponEntry {
    std::string stem;
    std::string flashName;
    std::string flashCrcName;
};

struct Plan {
    std::vector<OrdnanceEntry> ordnances;
    std::vector<ExplosionEntry> explosions;
    std::vector<WeaponEntry> weapons;
    std::vector<std::pair<std::string, std::string>> extraBlasts;
};

struct Stats {
    int ordnances = 0;
    int explosions = 0;
    int weapons = 0;
};

inline std::string ShadowName(const std::string &stem) {
    return "vrvrfx_" + stem;
}

inline bool SplitSectionRef(const std::string &raw, std::string &outStem, std::string &outSection) {
    const auto dot = raw.find('.');
    if(dot == std::string::npos || dot == 0 || dot + 1 >= raw.size() || raw.find('.', dot + 1) != std::string::npos)
        return false;
    outStem = vrv::runtime::Lower(raw.substr(0, dot));
    outSection = raw.substr(dot + 1);
    return !outStem.empty() && !outSection.empty();
}

// Inspects projected ODFs against the caller-provided predicate telling which
// EntityClass stems are already loaded in the engine. Stages fresh shadow ODFs
// ("vrvrfx_<stem>.odf") with retargeted section references so ParameterDB and
// ParticleClass/ParticleRender caches never return stale pre-mount definitions.
inline Plan Prepare(std::map<std::string, std::string> &projected,
    const std::function<bool(const std::string &)> &isPreloaded) {
    using namespace vrv::runtime;
    using namespace vrv::runtime::weaponfx;
    Plan plan;
    if(!isPreloaded) return plan;

    struct Candidate {
        std::string file;
        std::string stem;
        std::string shadow;
        Doc doc;
        bool isExplosion = false;
        bool isOrdnance = false;
        bool isWeapon = false;
    };
    std::map<std::string, Candidate> preloaded;
    std::map<std::string, std::string> shadowMap;

    for(const auto &item : projected) {
        const auto &file = item.first;
        if(file.size() <= 4 || Lower(file.substr(file.size() - 4)) != ".odf") continue;
        const auto stem = Lower(file.substr(0, file.size() - 4));
        if(stem.compare(0, 7, "vrvrfx_") == 0 || stem.compare(0, 5, "vrvd_") == 0) continue;
        if(!isPreloaded(stem)) continue;

        Doc doc(Lines(item.second));
        const bool isExp = doc.Has("explosionclass");
        const bool isOrd = doc.Has("ordnanceclass");
        const bool isWep = doc.Has("weaponclass");
        if(!isExp && !isOrd && !isWep) continue;

        const auto shadow = ShadowName(stem);
        const auto shadowFile = shadow + ".odf";
        if(shadowFile.size() > 63 || !SafeOdfName(shadowFile) || projected.count(shadowFile)) continue;

        Candidate c;
        c.file = file;
        c.stem = stem;
        c.shadow = shadow;
        c.doc = std::move(doc);
        c.isExplosion = isExp;
        c.isOrdnance = isOrd;
        c.isWeapon = isWep;
        shadowMap[stem] = shadow;
        preloaded.emplace(stem, std::move(c));
    }

    if(preloaded.empty()) return plan;

    std::map<std::string, std::string> staged;
    auto stageShadow = [&](const std::string &stem) {
        const auto at = preloaded.find(stem);
        if(at == preloaded.end()) return;
        const auto shadowFile = at->second.shadow + ".odf";
        if(staged.count(shadowFile)) return;
        staged[shadowFile] = RetargetSectionRefs(projected.at(at->second.file), stem, at->second.shadow, &shadowMap);
    };

    auto mapExplosion = [&](const std::string &raw) -> std::string {
        const auto clean = Plain(raw);
        if(clean.empty()) return {};
        const auto low = Lower(clean);
        const auto at = preloaded.find(low);
        if(at != preloaded.end() && at->second.isExplosion) {
            stageShadow(low);
            return at->second.shadow;
        }
        return clean;
    };

    auto mapSectionRef = [&](const std::string &raw, std::string &outOrig) -> std::string {
        const auto clean = Plain(raw);
        outOrig = clean;
        if(clean.empty()) return {};
        std::string rStem, rSec;
        if(!SplitSectionRef(clean, rStem, rSec)) return {};
        const auto at = shadowMap.find(rStem);
        if(at == shadowMap.end()) return {};
        stageShadow(rStem);
        return at->second + "." + rSec;
    };

    for(const auto &entry : preloaded) {
        const auto &c = entry.second;
        if(c.isExplosion) {
            stageShadow(c.stem);
            plan.explosions.push_back({ c.stem, c.shadow });
            plan.extraBlasts.push_back({ c.shadow, c.stem });
        }
        if(c.isOrdnance) {
            OrdnanceEntry oe;
            oe.stem = c.stem;
            oe.xplGround = mapExplosion(c.doc.Get("ordnanceclass", "xplground"));
            oe.xplVehicle = mapExplosion(c.doc.Get("ordnanceclass", "xplvehicle"));
            const auto rawPerson = Plain(c.doc.Get("ordnanceclass", "xplperson"));
            oe.hasXplPerson = !rawPerson.empty();
            oe.xplPerson = mapExplosion(rawPerson);
            oe.xplBuilding = mapExplosion(c.doc.Get("ordnanceclass", "xplbuilding"));
            oe.xplExpire = mapExplosion(c.doc.Get("ordnanceclass", "xplexpire"));
            oe.renderName = mapSectionRef(c.doc.Get("ordnanceclass", "rendername"), oe.renderCrcName);
            if(!oe.xplGround.empty() || !oe.xplVehicle.empty() || !oe.xplPerson.empty() ||
               !oe.xplBuilding.empty() || !oe.xplExpire.empty() || !oe.renderName.empty()) {
                plan.ordnances.push_back(std::move(oe));
            }
        }
        if(c.isWeapon) {
            WeaponEntry we;
            we.stem = c.stem;
            we.flashName = mapSectionRef(c.doc.Get("weaponclass", "flashname"), we.flashCrcName);
            if(!we.flashName.empty()) plan.weapons.push_back(std::move(we));
        }
    }

    for(auto &file : staged) projected[file.first] = std::move(file.second);
    return plan;
}

#if defined(_WIN32)
namespace detail {
inline constexpr DWORD kEntityMapGlobalRva = 0x4c23d0;
inline constexpr DWORD kEntityFindLoadRva = 0x1f28de;
inline constexpr DWORD kEntityFindCallRva = 0x1f28fb;
inline constexpr DWORD kCrc32Rva = 0x32dd81;
inline constexpr DWORD kExplosionFindRva = 0x238a36;
inline constexpr DWORD kParticleRenderFindRva = 0x22f3a2;

inline constexpr size_t kOrdRenderPtrOff = 0x6b8;
inline constexpr size_t kOrdRenderCrcOff = 0x698;
inline constexpr size_t kOrdXplGroundPtrOff = 0x6bc;
inline constexpr size_t kOrdXplVehiclePtrOff = 0x6c0;
inline constexpr size_t kOrdXplPersonPtrOff = 0x6c4;
inline constexpr size_t kOrdXplBuildingPtrOff = 0x6c8;
inline constexpr size_t kOrdXplExpirePtrOff = 0x6cc;
inline constexpr size_t kOrdXplGroundCrcOff = 0x69c;
inline constexpr size_t kOrdXplVehicleCrcOff = 0x6a0;
inline constexpr size_t kOrdXplPersonCrcOff = 0x6a4;
inline constexpr size_t kOrdXplBuildingCrcOff = 0x6a8;
inline constexpr size_t kOrdXplExpireCrcOff = 0x6ac;

inline constexpr size_t kExpParticlesOff = 0x610;
inline constexpr size_t kExpParticlesBytes = 0x344; // particleTypes..particleBias[16]
inline constexpr size_t kExpParticleClassOff = 0x9f4;
inline constexpr size_t kExpParticleClassBytes = 0x40; // ParticleClass* [16]

inline constexpr size_t kWepFlashPtrOff = 0x610;
inline constexpr size_t kWepFlashCrcOff = 0x6d4;

inline unsigned char *VerifiedImage() {
    auto *image = vrv::engine185::VerifiedApiImage(GetModuleHandleW(nullptr));
    if(!image) return nullptr;
    static const unsigned char kLoadSig[] = { 0x8b, 0x35 };
    static const unsigned char kCallSig[] = { 0xe8, 0x5b, 0xb2, 0xe1, 0xff };
    static const unsigned char kCrcSig[] = { 0x55, 0x8b, 0xec, 0x8b, 0x55, 0x0c, 0x56, 0x8b, 0x75, 0x08, 0xf7, 0xd2 };
    static const unsigned char kRenderSig[] = { 0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf8, 0x81, 0xec, 0x5c, 0x01, 0x00, 0x00 };
    if(!vrv::messages::Readable(image + kEntityFindLoadRva, sizeof(kLoadSig)) ||
       std::memcmp(image + kEntityFindLoadRva, kLoadSig, sizeof(kLoadSig)) != 0) return nullptr;
    if(!vrv::messages::Readable(image + kEntityFindCallRva, sizeof(kCallSig)) ||
       std::memcmp(image + kEntityFindCallRva, kCallSig, sizeof(kCallSig)) != 0) return nullptr;
    if(!vrv::messages::Readable(image + kCrc32Rva, sizeof(kCrcSig)) ||
       std::memcmp(image + kCrc32Rva, kCrcSig, sizeof(kCrcSig)) != 0) return nullptr;
    if(!vrv::messages::Readable(image + kParticleRenderFindRva, sizeof(kRenderSig)) ||
       std::memcmp(image + kParticleRenderFindRva, kRenderSig, sizeof(kRenderSig)) != 0) return nullptr;
    return image;
}

inline uint32_t EngineCrc32(const unsigned char *image, const char *text) {
    if(!image || !text || !text[0]) return 0;
    using CrcFn = uint32_t(__cdecl *)(const char *, uint32_t);
    return reinterpret_cast<CrcFn>(const_cast<unsigned char *>(image) + kCrc32Rva)(text, 0);
}

inline unsigned char *FindExistingEntityClass(const unsigned char *image, const char *stem) {
    if(!image || !stem || !stem[0]) return nullptr;
    if(!vrv::messages::Readable(image + kEntityMapGlobalRva, sizeof(void *))) return nullptr;
    const auto *map = *reinterpret_cast<const unsigned char *const *>(image + kEntityMapGlobalRva);
    if(!map || !vrv::messages::Readable(map, 0x20)) return nullptr;

    const uint32_t crc = EngineCrc32(image, stem);
    uint32_t hash = 0x811c9dc5u;
    const unsigned char *bytes = reinterpret_cast<const unsigned char *>(&crc);
    for(int i = 0; i < 4; ++i) {
        hash ^= static_cast<uint32_t>(bytes[i]);
        hash *= 0x01000193u;
    }

    const uint32_t mask = *reinterpret_cast<const uint32_t *>(map + 0x18);
    const auto *buckets = *reinterpret_cast<const unsigned char *const *>(map + 0x0c);
    const auto *sentinel = *reinterpret_cast<const unsigned char *const *>(map + 0x04);
    if(!buckets || !sentinel) return nullptr;

    const uint32_t bucket = hash & mask;
    const auto *pair = buckets + static_cast<size_t>(bucket) * 8;
    if(!vrv::messages::Readable(pair, 8)) return nullptr;
    const auto *first = *reinterpret_cast<const unsigned char *const *>(pair);
    const auto *last = *reinterpret_cast<const unsigned char *const *>(pair + 4);
    if(!first || first == sentinel) return nullptr;
    if(!last || !vrv::messages::Readable(last, 4)) return nullptr;
    const auto *end = *reinterpret_cast<const unsigned char *const *>(last);

    const auto *node = first;
    for(int guard = 0; guard < 1024 && node && node != end && node != sentinel; ++guard) {
        if(!vrv::messages::Readable(node, 0x10)) return nullptr;
        const uint32_t key = *reinterpret_cast<const uint32_t *>(node + 8);
        if(key == crc) return *reinterpret_cast<unsigned char *const *>(node + 0x0c);
        node = *reinterpret_cast<const unsigned char *const *>(node);
    }
    return nullptr;
}

inline bool CallIsClassVtbl(unsigned char *obj, size_t vtblOffset) {
    if(!obj || !vrv::messages::Readable(obj, sizeof(void *))) return false;
    const auto *vtbl = *reinterpret_cast<const unsigned char *const *>(obj);
    if(!vtbl || !vrv::messages::Readable(vtbl + vtblOffset, sizeof(void *))) return false;
    const auto fn = *reinterpret_cast<unsigned char (__thiscall *const *)(void *)>(vtbl + vtblOffset);
    if(!fn) return false;
    return (fn(obj) & 0xffu) != 0;
}
} // namespace detail

inline bool IsEntityClassPreloaded(const std::string &stem) {
    const auto *image = detail::VerifiedImage();
    if(!image || stem.empty()) return false;
    return detail::FindExistingEntityClass(image, stem.c_str()) != nullptr;
}

inline Plan PrepareLive(std::map<std::string, std::string> &projected) {
    const auto *image = detail::VerifiedImage();
    if(!image) return {};
    return Prepare(projected, [image](const std::string &stem) {
        return detail::FindExistingEntityClass(image, stem.c_str()) != nullptr;
    });
}

inline Stats ApplyLive(const Plan &plan) {
    Stats stats;
    auto *image = detail::VerifiedImage();
    if(!image) return stats;

    using FindExplosionFn = unsigned char *(__fastcall *)(const char *);
    using FindRenderFn = void *(__fastcall *)(const char *);
    const auto findExplosion = reinterpret_cast<FindExplosionFn>(image + detail::kExplosionFindRva);
    const auto findRender = reinterpret_cast<FindRenderFn>(image + detail::kParticleRenderFindRva);

    // 1. Refresh preloaded ExplosionClass particle tables in place from their
    //    freshly loaded vrvrfx_<stem> shadow copies.
    for(const auto &e : plan.explosions) {
        auto *oldExp = detail::FindExistingEntityClass(image, e.stem.c_str());
        if(!oldExp || !detail::CallIsClassVtbl(oldExp, 0x14)) continue;
        auto *freshExp = findExplosion(e.shadowStem.c_str());
        if(!freshExp || freshExp == oldExp || !detail::CallIsClassVtbl(freshExp, 0x14)) continue;
        std::memcpy(oldExp + detail::kExpParticlesOff, freshExp + detail::kExpParticlesOff, detail::kExpParticlesBytes);
        std::memcpy(oldExp + detail::kExpParticleClassOff, freshExp + detail::kExpParticleClassOff, detail::kExpParticleClassBytes);
        ++stats.explosions;
    }

    // 2. Refresh preloaded OrdnanceClass explosion pointers and ParticleRender.
    for(const auto &o : plan.ordnances) {
        auto *ord = detail::FindExistingEntityClass(image, o.stem.c_str());
        if(!ord || !detail::CallIsClassVtbl(ord, 0x08)) continue;
        bool touched = false;
        void *const prevVehicle = *reinterpret_cast<void **>(ord + detail::kOrdXplVehiclePtrOff);
        void *const prevPerson = *reinterpret_cast<void **>(ord + detail::kOrdXplPersonPtrOff);

        auto updateXpl = [&](const std::string &name, size_t ptrOff, size_t crcOff) -> unsigned char * {
            if(name.empty()) return nullptr;
            auto *exp = findExplosion(name.c_str());
            if(!exp) return nullptr;
            *reinterpret_cast<unsigned char **>(ord + ptrOff) = exp;
            *reinterpret_cast<uint32_t *>(ord + crcOff) = detail::EngineCrc32(image, name.c_str());
            touched = true;
            return exp;
        };

        updateXpl(o.xplGround, detail::kOrdXplGroundPtrOff, detail::kOrdXplGroundCrcOff);
        auto *newVeh = updateXpl(o.xplVehicle, detail::kOrdXplVehiclePtrOff, detail::kOrdXplVehicleCrcOff);
        if(o.hasXplPerson) {
            updateXpl(o.xplPerson, detail::kOrdXplPersonPtrOff, detail::kOrdXplPersonCrcOff);
        } else if(newVeh && prevPerson == prevVehicle) {
            *reinterpret_cast<unsigned char **>(ord + detail::kOrdXplPersonPtrOff) = newVeh;
        }
        updateXpl(o.xplBuilding, detail::kOrdXplBuildingPtrOff, detail::kOrdXplBuildingCrcOff);
        updateXpl(o.xplExpire, detail::kOrdXplExpirePtrOff, detail::kOrdXplExpireCrcOff);

        if(!o.renderName.empty()) {
            void *pr = findRender(o.renderName.c_str());
            if(pr) {
                *reinterpret_cast<void **>(ord + detail::kOrdRenderPtrOff) = pr;
                const auto &crcStr = o.renderCrcName.empty() ? o.renderName : o.renderCrcName;
                *reinterpret_cast<uint32_t *>(ord + detail::kOrdRenderCrcOff) = detail::EngineCrc32(image, crcStr.c_str());
                touched = true;
            }
        }
        if(touched) ++stats.ordnances;
    }

    // 3. Refresh preloaded WeaponClass muzzle flash renderers.
    for(const auto &w : plan.weapons) {
        auto *wep = detail::FindExistingEntityClass(image, w.stem.c_str());
        if(!wep || !detail::CallIsClassVtbl(wep, 0x0c)) continue;
        void *pr = findRender(w.flashName.c_str());
        if(!pr) continue;
        *reinterpret_cast<void **>(wep + detail::kWepFlashPtrOff) = pr;
        const auto &crcStr = w.flashCrcName.empty() ? w.flashName : w.flashCrcName;
        *reinterpret_cast<uint32_t *>(wep + detail::kWepFlashCrcOff) = detail::EngineCrc32(image, crcStr.c_str());
        ++stats.weapons;
    }

    return stats;
}
#endif

} } // namespace vrv::weaponrefresh
