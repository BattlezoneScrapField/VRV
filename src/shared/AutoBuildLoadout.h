#pragma once
// Preserves Factory and Recycler weapon modifications when VRV AutoBuild
// queues a unit.
//
// In BZCC 2.0.185, Factory::Init (RVA 0x14cfc7) clones every Recycler/Factory
// build item <odf> into a per-team GameObjectClass named "<odf>:%X" (uppercase
// hex team 1..15, format string at RVA 0x3be834 = "%s:%X"), registers it in
// the global EntityClass map (image + 0x4c23d0), and stores it in the
// producer's build table. FactoryPanel edits that team clone's weapon slots,
// live scrapCost (+0x660 -> customCost) and buildTime (+0x670 -> customTime).
//
// ScriptUtils::Build(producer, odf, priority) (RVA 0xd6cf2) resolves `odf`
// via GameObjectClass::Find (EntityClass map lookup first) and forwards its
// class CRC to Factory::QueueBuild (RVA 0x14d683), which accepts "<odf>:%X"
// as a prefix match on the producer's build item. Passing "<odf>:%X" whenever
// that team clone exists lets AutoBuild spawn units with the player's
// configured weapon loadout and check the true live customCost — lockstep-safe
// across SP and MPI with zero engine patches.
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <functional>
#include <string>

#if defined(_WIN32)
#include <Windows.h>
#include "EngineApiProfile.h"
#endif

namespace vrv { namespace autobuild {

struct ResolvedBuild {
    std::string odf;
    int scrapCost = 0;
    bool usesTeamClone = false;
};

// Formats "<baseOdf>:%X" (stripping any existing ":..." suffix) for teams 1..15.
inline bool FormatTeamOdf(const char *baseOdf, int team, char *out, size_t outSize) {
    if(!baseOdf || !baseOdf[0] || !out || outSize < 4 || team <= 0 || team > 15) return false;
    size_t len = 0;
    while(baseOdf[len] && baseOdf[len] != ':' && len + 4 < outSize) ++len;
    if(len == 0) return false;
    const int n = std::snprintf(out, outSize, "%.*s:%X", static_cast<int>(len), baseOdf, team);
    return n > 0 && static_cast<size_t>(n) < outSize;
}

using TeamClassResolver = std::function<bool(const char *teamOdf, int &outLiveScrapCost)>;

// Pure resolution helper: if the team's cloned GameObjectClass "<baseOdf>:%X"
// exists, returns it and its live scrapCost (+0x660); otherwise returns baseOdf
// and defaultCost unchanged.
inline ResolvedBuild ResolveBuild(const char *baseOdf, int team, int defaultCost,
    const TeamClassResolver &findTeamClass) {
    ResolvedBuild res;
    res.odf = baseOdf ? baseOdf : "";
    res.scrapCost = defaultCost;
    if(!baseOdf || !baseOdf[0] || !findTeamClass) return res;
    char teamBuf[80] = "";
    if(!FormatTeamOdf(baseOdf, team, teamBuf, sizeof(teamBuf))) return res;
    int liveCost = 0;
    if(findTeamClass(teamBuf, liveCost)) {
        res.odf = teamBuf;
        if(liveCost > 0 && liveCost < 10000) res.scrapCost = liveCost;
        res.usesTeamClone = true;
    }
    return res;
}

// Optional test-only resolver override (always nullptr in production builds).
inline TeamClassResolver &TestResolver() {
    static TeamClassResolver resolver;
    return resolver;
}

#if defined(_WIN32)
namespace detail {
inline constexpr DWORD kEntityMapGlobalRva = 0x4c23d0;
inline constexpr DWORD kEntityFindLoadRva  = 0x1f28de;
inline constexpr DWORD kEntityFindCallRva  = 0x1f28fb;
inline constexpr DWORD kCrc32Rva           = 0x32dd81;
inline constexpr size_t kIsGameObjectClassVtblOff = 0x10;
inline constexpr size_t kGameObjectClassScrapCostOff = 0x660;

inline unsigned char *VerifiedImage() {
    auto *image = vrv::engine185::VerifiedApiImage(GetModuleHandleW(nullptr));
    if(!image) return nullptr;
    static const unsigned char kLoadSig[] = { 0x8b, 0x35 };
    static const unsigned char kCallSig[] = { 0xe8, 0x5b, 0xb2, 0xe1, 0xff };
    static const unsigned char kCrcSig[]  = { 0x55, 0x8b, 0xec, 0x8b, 0x55, 0x0c, 0x56, 0x8b, 0x75, 0x08, 0xf7, 0xd2 };
    if(!vrv::messages::Readable(image + kEntityFindLoadRva, sizeof(kLoadSig)) ||
       std::memcmp(image + kEntityFindLoadRva, kLoadSig, sizeof(kLoadSig)) != 0) return nullptr;
    if(!vrv::messages::Readable(image + kEntityFindCallRva, sizeof(kCallSig)) ||
       std::memcmp(image + kEntityFindCallRva, kCallSig, sizeof(kCallSig)) != 0) return nullptr;
    if(!vrv::messages::Readable(image + kCrc32Rva, sizeof(kCrcSig)) ||
       std::memcmp(image + kCrc32Rva, kCrcSig, sizeof(kCrcSig)) != 0) return nullptr;
    return image;
}

inline uint32_t EngineCrc32(const unsigned char *image, const char *text) {
    if(!image || !text || !text[0]) return 0;
    using CrcFn = uint32_t(__cdecl *)(const char *, uint32_t);
    return reinterpret_cast<CrcFn>(const_cast<unsigned char *>(image) + kCrc32Rva)(text, 0);
}

inline unsigned char *FindExistingGameObjectClass(const unsigned char *image, const char *name) {
    if(!image || !name || !name[0]) return nullptr;
    if(!vrv::messages::Readable(image + kEntityMapGlobalRva, sizeof(void *))) return nullptr;
    const auto *map = *reinterpret_cast<const unsigned char *const *>(image + kEntityMapGlobalRva);
    if(!map || !vrv::messages::Readable(map, 0x20)) return nullptr;

    const uint32_t crc = EngineCrc32(image, name);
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
        if(key == crc) {
            auto *cls = *reinterpret_cast<unsigned char *const *>(node + 0x0c);
            if(!cls || !vrv::messages::Readable(cls, sizeof(void *))) return nullptr;
            const auto *vtbl = *reinterpret_cast<const unsigned char *const *>(cls);
            if(!vtbl || !vrv::messages::Readable(vtbl + kIsGameObjectClassVtblOff, sizeof(void *))) return nullptr;
            const auto isGameObjectClass = *reinterpret_cast<unsigned char (__thiscall *const *)(void *)>(vtbl + kIsGameObjectClassVtblOff);
            if(!isGameObjectClass || (isGameObjectClass(cls) & 0xffu) == 0) return nullptr;
            return cls;
        }
        node = *reinterpret_cast<const unsigned char *const *>(node);
    }
    return nullptr;
}
} // namespace detail
#endif

// Live entry point for UnitOrders::AutoBuildStep / AutoPods.
inline ResolvedBuild ResolveLiveBuild(const char *baseOdf, int team, int defaultCost) {
    if(const auto &overrideFn = TestResolver()) {
        return ResolveBuild(baseOdf, team, defaultCost, overrideFn);
    }
#if defined(_WIN32)
    const auto *image = detail::VerifiedImage();
    if(!image) {
        return { baseOdf ? baseOdf : "", defaultCost, false };
    }
    return ResolveBuild(baseOdf, team, defaultCost, [image](const char *teamOdf, int &outCost) -> bool {
        auto *cls = detail::FindExistingGameObjectClass(image, teamOdf);
        if(!cls) return false;
        if(vrv::messages::Readable(cls + detail::kGameObjectClassScrapCostOff, sizeof(int32_t))) {
            outCost = static_cast<int>(*reinterpret_cast<const int32_t *>(cls + detail::kGameObjectClassScrapCostOff));
        }
        return true;
    });
#else
    return { baseOdf ? baseOdf : "", defaultCost, false };
#endif
}

} } // namespace vrv::autobuild
