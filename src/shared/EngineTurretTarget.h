#pragma once
// Native BZCC 2.0.185 combat-first, pilot-last targeting hooks for turrets,
// gun towers/spires, and all combat unit AI processes & tasks.
// Enforces Combat (0) > Service (1) > Building (2) > Pilot (3) across:
//   - All 8 FindNearestEnemy (0xa4a0e) scan call sites
//   - GechProcess cone scan (0xc1993), AssaultTankProcess candidate list (0xaa2c5),
//     and SAVProcess pilot hunter (0xd00e5)
//   - All 11 GetWhoShotMe / 'SNIP' retaliation fast-path call sites (0x156ad3)
//   - All 10 locked-target preemption call sites (0x0b37d / 0x156c88)
// Honors explicit player CMD_ATTACK orders on craft units (curCmd == 7 && savedCmd == 0).
// Deterministic across all worlds (SP + MPI lockstep safe).
#include "TurretPriority.h"
#include "EngineApiProfile.h"
#include "EngineMessages.h"
#include <cmath>
#include <cstdint>
#include <cstring>

#if defined(_WIN32)
#include <Windows.h>

namespace vrv { namespace turrettarget {

struct HookSiteSpec {
    DWORD rva;
    DWORD originalTarget;
};

namespace detail {
inline constexpr DWORD kFindNearestEnemyRva  = 0xa4a0e;
inline constexpr DWORD kFindNearestPersonRva = 0xa490d;
inline constexpr DWORD kFindAllEnemiesRva    = 0xa45c5;
inline constexpr DWORD kGechConeScanRva      = 0xc1a7f;
inline constexpr DWORD kFindHandleRva        = 0x0b37d;
inline constexpr DWORD kFindHandleRawRva     = 0x156c88;
inline constexpr DWORD kGetWhoShotMeRva      = 0x156ad3;
inline constexpr DWORD kGetWeaponInfoRva     = 0x11749;
inline constexpr DWORD kGetPosMatrixRva      = 0x0abb1;
inline constexpr DWORD kIsAllyRva            = 0x0ca1e;
inline constexpr DWORD kSpatialQueryRva      = 0xa62c0;
inline constexpr DWORD kIsCloakedRva         = 0xa4edf;
inline constexpr DWORD kHasPilotRva          = 0x1556d8;
inline constexpr DWORD kIsMineRva            = 0x156b1b;

// Group A: All 8 FindNearestEnemy (0xa4a0e) call sites.
inline constexpr DWORD kSiteTurretScanRva       = 0xe031e;
inline constexpr DWORD kSiteTowerScanRva        = 0xc4a39;
inline constexpr DWORD kSiteOffensiveScanRva    = 0xca58f;
inline constexpr DWORD kSiteScoutScanRva        = 0xecdb3;
inline constexpr DWORD kSiteGechScanRva         = 0xc1a1f;
inline constexpr DWORD kSiteSitAcquireScanRva   = 0xe3639;
inline constexpr DWORD kSiteAttackTaskScanRva   = 0xab1ba;
inline constexpr DWORD kSiteSavScanRva          = 0xd014d;

// Group B: Non-FindNearestEnemy scanners.
inline constexpr DWORD kSiteGechConeScanRva     = 0xc1993;
inline constexpr DWORD kSiteAssaultEnemiesRva   = 0xaa2c5;
inline constexpr DWORD kSiteSavPersonScanRva    = 0xd00e5;

// Group C: All 11 GetWhoShotMe / 'SNIP' (0x156ad3) call sites.
inline constexpr DWORD kSiteTurretWhoShotRva    = 0xe011c;
inline constexpr DWORD kSiteTurretSnipRva       = 0xe0186;
inline constexpr DWORD kSiteOffensiveSnipRva    = 0xcabd7;
inline constexpr DWORD kSiteOffensiveWhoShotRva = 0xca539;
inline constexpr DWORD kSiteScoutWhoShotRva     = 0xecd63;
inline constexpr DWORD kSiteGechWhoShotRva      = 0xc19ca;
inline constexpr DWORD kSiteAssaultWhoShotRva   = 0xaa21f;
inline constexpr DWORD kSiteAttackWhoShotRva    = 0xab148;
inline constexpr DWORD kSiteSitAcqWhoShotRva    = 0xe35c6;
inline constexpr DWORD kSiteSitTaskWhoShotRva   = 0xe3417;
inline constexpr DWORD kSiteSitAttackWhoShotRva = 0xe290a;

// Group D: All 10 locked-target preemption call sites.
inline constexpr DWORD kSiteTurretLockedRva       = 0xe01b4;
inline constexpr DWORD kSiteTurretIdleLockedRva   = 0xe0279;
inline constexpr DWORD kSiteTowerLockedRva        = 0xc499a;
inline constexpr DWORD kSiteOffensiveLockedRva    = 0xcac1b;
inline constexpr DWORD kSiteOffensiveStickyRva    = 0xcace6;
inline constexpr DWORD kSiteOffensiveGuardRva     = 0xcad96;
inline constexpr DWORD kSiteOffensiveSelGuardRva  = 0xca494;
inline constexpr DWORD kSiteSavLockedRva          = 0xd00bd;
inline constexpr DWORD kSiteSitTaskLockedRva      = 0xe34ef;
inline constexpr DWORD kSiteSitAttackLockedRva    = 0xe2a0c;

inline constexpr float kSavEngageRangeSq = 40000.0f; // 200m^2 (0x471c4000 in SAVProcess)
inline constexpr DWORD kClockPtrRva = 0x4c8e18;

inline unsigned char *liveImage = nullptr;
inline bool liveExe = false;
inline const unsigned char *verifiedClock = nullptr;

inline bool FastReadable(const unsigned char *image, const void *ptr, size_t bytes) {
    if(!ptr || reinterpret_cast<std::uintptr_t>(ptr) < 0x10000u) return false;
    if(liveExe && image == liveImage) return true;
    return vrv::messages::Readable(ptr, bytes);
}

inline int DeterministicSimTurn(const unsigned char *image) {
    if(!image || !FastReadable(image, image + kClockPtrRva, sizeof(void *))) return -1;
    const auto *clock = *reinterpret_cast<const unsigned char *const *>(image + kClockPtrRva);
    if(!clock || reinterpret_cast<std::uintptr_t>(clock) < 0x10000u) return -1;
    if(liveExe && image == liveImage) {
        if(clock != verifiedClock) {
            if(!vrv::messages::Readable(clock, 0x64)) return -1;
            verifiedClock = clock;
        }
        return *reinterpret_cast<const int *>(clock + 0x60);
    }
    return vrv::messages::Readable(clock, 0x64) ? *reinterpret_cast<const int *>(clock + 0x60) : -1;
}

inline bool ShouldRunPreemptTick(const unsigned char *image, uint32_t handle) {
    const int turn = DeterministicSimTurn(image);
    if(turn < 0) return true;
    // Check preemption once every 8 sim ticks (~0.4s at 20 TPS), staggered by
    // deterministic handle sequence so MPI lockstep peers match identically.
    return ((static_cast<uint32_t>(turn) + (handle & 0xfffffu)) & 7u) == 0u;
}

inline bool CallVirtualBool0(unsigned char *obj, size_t vtblOff) {
    const auto *vtbl = *reinterpret_cast<const unsigned char *const *>(obj);
    const auto fn = *reinterpret_cast<unsigned char (__thiscall *const *)(void *)>(vtbl + vtblOff);
    return (fn(obj) & 0xffu) != 0;
}

inline bool CallVirtualBool1(unsigned char *obj, size_t vtblOff, int arg) {
    const auto *vtbl = *reinterpret_cast<const unsigned char *const *>(obj);
    const auto fn = *reinterpret_cast<unsigned char (__thiscall *const *)(void *, int)>(vtbl + vtblOff);
    return (fn(obj, arg) & 0xffu) != 0;
}

inline const float *GetPosVec(unsigned char *image, unsigned char *obj) {
    using PosFn = const unsigned char *(__thiscall *)(void *);
    const auto *mat = reinterpret_cast<PosFn>(image + kGetPosMatrixRva)(obj);
    return reinterpret_cast<const float *>(mat + 0x30);
}

inline bool IsAlly(unsigned char *image, unsigned char *unit, int team) {
    using AllyFn = unsigned char (__thiscall *)(void *, int);
    return (reinterpret_cast<AllyFn>(image + kIsAllyRva)(unit, team) & 0xffu) != 0;
}

inline bool HasPilotNative(unsigned char *image, unsigned char *obj) {
    using PilotFn = unsigned char (__thiscall *)(void *);
    return (reinterpret_cast<PilotFn>(image + kHasPilotRva)(obj) & 0xffu) != 0;
}

inline bool IsMineNative(unsigned char *image, unsigned char *obj) {
    using MineFn = unsigned char (__thiscall *)(void *);
    return (reinterpret_cast<MineFn>(image + kIsMineRva)(obj) & 0xffu) != 0;
}

inline bool IsCloakedNative(unsigned char *image, unsigned char detectorFlag, unsigned char *obj) {
    using CloakFn = unsigned char (__fastcall *)(unsigned char, void *);
    return (reinterpret_cast<CloakFn>(image + kIsCloakedRva)(detectorFlag, obj) & 0xffu) != 0;
}

inline unsigned char *FindHandleNative(unsigned char *image, uint32_t handle) {
    using FindFn = unsigned char *(__fastcall *)(uint32_t);
    return reinterpret_cast<FindFn>(image + kFindHandleRva)(handle);
}

inline unsigned char *FindHandleRawNative(unsigned char *image, uint32_t handle) {
    using FindFn = unsigned char *(__fastcall *)(uint32_t);
    return reinterpret_cast<FindFn>(image + kFindHandleRawRva)(handle);
}

inline uint32_t GetWhoShotMeNative(unsigned char *image, unsigned char *unit) {
    using WhoShotFn = uint32_t (__thiscall *)(void *);
    return reinterpret_cast<WhoShotFn>(image + kGetWhoShotMeRva)(unit);
}

inline unsigned char *FindNearestPersonNative(unsigned char *image, unsigned char *unit, float *rangeSq) {
    using FindPersonFn = unsigned char *(__fastcall *)(void *, float *);
    return reinterpret_cast<FindPersonFn>(image + kFindNearestPersonRva)(unit, rangeSq);
}

inline int SpatialQueryNative(unsigned char *image, const float *pos, float radius, unsigned char **outObjs, int maxObjs) {
    int count = maxObjs;
    void *fn = image + kSpatialQueryRva;
    __asm {
        movss xmm1, radius
        lea eax, count
        push eax
        mov edx, outObjs
        mov ecx, pos
        call fn
        add esp, 4
    }
    return count;
}

inline unsigned char *StockFindNearestEnemy(unsigned char *image, unsigned char *unit, float *rangeSq,
    uint32_t includeMines, uint32_t ignoreCloak) {
    unsigned char *result = nullptr;
    void *fn = image + kFindNearestEnemyRva;
    __asm {
        push ignoreCloak
        push includeMines
        mov edx, rangeSq
        mov ecx, unit
        call fn
        add esp, 8
        mov result, eax
    }
    return result;
}

inline unsigned char *StockGechConeScan(unsigned char *image, unsigned char *unit, float radius) {
    unsigned char *result = nullptr;
    void *fn = image + kGechConeScanRva;
    __asm {
        movss xmm1, radius
        mov ecx, unit
        call fn
        mov result, eax
    }
    return result;
}

inline uint32_t StockFindAllEnemies(unsigned char *image, unsigned char *unit, unsigned char **outArray,
    float radius, int *inOutCount) {
    uint32_t result = 0;
    void *fn = image + kFindAllEnemiesRva;
    __asm {
        movss xmm1, radius
        push inOutCount
        mov edx, outArray
        mov ecx, unit
        call fn
        add esp, 4
        mov result, eax
    }
    return result;
}

inline void ReadScanFlags(unsigned char *image, unsigned char *unit, uint32_t &includeMines, uint32_t &ignoreCloak) {
    includeMines = 0u;
    ignoreCloak = 0u;
    if(!unit) return;
    const auto *cls = *reinterpret_cast<const unsigned char *const *>(unit + 0x478);
    if(!FastReadable(image, cls, 0x33c0)) return;
    includeMines = *reinterpret_cast<const uint8_t *>(cls + 0x33b1);
    ignoreCloak = (*reinterpret_cast<const uint8_t *>(cls + 0x2fc0) == 0x41u) ? 1u : 0u;
}

inline float ComputeSitRangeSq(unsigned char *image, unsigned char *unit, bool useClassRange) {
    float wpnRange = 200.0f;
    using WeaponInfoFn = const unsigned char *(__thiscall *)(void *);
    const unsigned char *wpnInfo = reinterpret_cast<WeaponInfoFn>(image + kGetWeaponInfoRva)(unit);
    if(FastReadable(image, wpnInfo, 0x14)) {
        const float r = *reinterpret_cast<const float *>(wpnInfo + 0x10);
        if(r > 0.0f && std::isfinite(r)) wpnRange = r;
    }
    float maxRange = 1000.0f;
    if(useClassRange) {
        const auto *cls = *reinterpret_cast<const unsigned char *const *>(unit + 0x478);
        if(FastReadable(image, cls, 0x32b0)) {
            const float cr = *reinterpret_cast<const float *>(cls + 0x32ac);
            if(cr > 0.0f && std::isfinite(cr)) maxRange = cr;
        }
    }
    const float range = (maxRange < wpnRange) ? maxRange : wpnRange;
    return range * range;
}

inline turretprio::Tier ClassifyEntity(unsigned char *image, unsigned char *obj) {
    if(!obj) return turretprio::Tier::Service;
    const bool isPerson = CallVirtualBool0(obj, 0xd4);
    const uint32_t classId = *reinterpret_cast<const uint32_t *>(obj + 0x2ec);
    if(isPerson || classId == turretprio::kClassIdPerson)
        return turretprio::Tier::Pilot;
    const auto *cls = *reinterpret_cast<const unsigned char *const *>(obj + 0x478);
    const uint32_t fourcc = cls ? *reinterpret_cast<const uint32_t *>(cls + 0x20) : 0u;
    const bool isCraft = CallVirtualBool0(obj, 0xcc);
    const bool isBuilding = !isCraft && CallVirtualBool0(obj, 0xd0);
    const bool hasPilot = isCraft && HasPilotNative(image, obj);
    return turretprio::ClassifyTarget(fourcc, classId, isCraft, isBuilding, hasPilot, isPerson);
}

// Scans within *rangeSq for the highest-priority non-pilot enemy (Combat = 0,
// then Service = 1, then Building = 2) passing the engine's exact
// FindNearestEnemy (0xa4a0e) eligibility checks. Always skips Pilots (Tier 3)
// so StockFindNearestEnemy only engages pilots when zero Combat, Service and
// Building enemies are in range.
inline unsigned char *FindPriorityEnemy(unsigned char *image, unsigned char *unit, float *rangeSq,
    uint32_t includeMines, uint32_t ignoreCloak, turretprio::Tier *outTier = nullptr,
    bool *outNeedsStockFallback = nullptr) {
    if(outNeedsStockFallback) *outNeedsStockFallback = true;
    if(!image || !unit || !rangeSq) return nullptr;
    const float maxRangeSq = *rangeSq;
    if(!(maxRangeSq > 0.0f) || !std::isfinite(maxRangeSq)) return nullptr;

    const bool unitIsCraft = CallVirtualBool0(unit, 0xcc);
    const auto *unitClass = *reinterpret_cast<const unsigned char *const *>(unit + 0x478);
    const size_t minClassSize = unitIsCraft ? 0x33c0u : 0x1700u;
    if(!FastReadable(image, unitClass, minClassSize)) return nullptr;
    const int unitTeam = static_cast<int>(*reinterpret_cast<const uint32_t *>(unit + 0x2e8) & 0xfu);
    const bool checkEmptyFlag = unitIsCraft ? (*reinterpret_cast<const uint8_t *>(unitClass + 0x33bb) != 0) : true;
    const bool checkPilotTeam = unitIsCraft ? (*reinterpret_cast<const uint8_t *>(unitClass + 0x33bc) == 0) : true;
    const uint8_t detectorFlag = *reinterpret_cast<const uint8_t *>(unitClass + 0x16f2);

    const float *origin = GetPosVec(image, unit);
    const float radius = std::sqrt(maxRangeSq);
    unsigned char *candidates[512];
    int count = SpatialQueryNative(image, origin, radius, candidates, 512);
    if(count < 0) count = 0;
    const bool overflow = (count >= 512);
    if(count > 512) count = 512;

    unsigned char *bestObj = nullptr;
    turretprio::Tier bestTier = turretprio::Tier::Pilot;
    float bestDistSq = maxRangeSq;
    bool sawPilotCandidate = false;

    for(int i = 0; i < count; ++i) {
        unsigned char *cand = candidates[i];
        if(!cand || cand == unit) continue;
        const uint32_t flags = *reinterpret_cast<const uint32_t *>(cand + 0x2e8);
        const int candTeam = static_cast<int>(flags & 0xfu);
        if(IsAlly(image, unit, candTeam)) continue;
        if(checkPilotTeam) {
            const int pilotTeam = static_cast<int>((*reinterpret_cast<const uint32_t *>(cand + 0x46c) >> 10) & 0xfu);
            if(IsAlly(image, unit, pilotTeam)) continue;
        }
        if(CallVirtualBool0(cand, 0xd8)) continue;
        const uint32_t classId = *reinterpret_cast<const uint32_t *>(cand + 0x2ec);
        if(classId == 0xcu) continue;
        if(CallVirtualBool0(cand, 0xd4) || classId == turretprio::kClassIdPerson) {
            sawPilotCandidate = true;
            continue;
        }

        const bool isBuilding = CallVirtualBool0(cand, 0xd0);
        if(!(flags & 0x4000u) && isBuilding) continue;
        if(!(ignoreCloak & 0xffu) && IsCloakedNative(image, detectorFlag, cand)) continue;
        if(checkEmptyFlag && (flags & 0xc00u)) continue;

        const bool isCraft = CallVirtualBool0(cand, 0xcc);
        if(isCraft) {
            const uint16_t visMask = *reinterpret_cast<const uint16_t *>(cand + 0x4a0);
            if(((visMask >> unitTeam) & 1u) == 0u) continue;
            if(!CallVirtualBool1(cand, 0x138, unitTeam)) continue;
        }

        const bool isMine = ((includeMines & 0xffu) != 0u) && IsMineNative(image, cand);
        const bool isTorpedo = (classId == turretprio::kClassIdTorpedo);
        if(!isCraft && !isBuilding && !isMine && !isTorpedo) continue;

        const auto *candClass = *reinterpret_cast<const unsigned char *const *>(cand + 0x478);
        const uint32_t fourcc = candClass ? *reinterpret_cast<const uint32_t *>(candClass + 0x20) : 0u;
        const bool hasPilot = isCraft && HasPilotNative(image, cand);
        const turretprio::Tier tier = turretprio::ClassifyTarget(fourcc, classId, isCraft, isBuilding, hasPilot, false);
        if(tier == turretprio::Tier::Pilot) {
            sawPilotCandidate = true;
            continue;
        }

        const float *cpos = GetPosVec(image, cand);
        const float dx = cpos[0] - origin[0];
        const float dz = cpos[2] - origin[2];
        const float distSq = dx * dx + dz * dz;
        if(!(distSq < maxRangeSq)) continue;

        if(turretprio::IsBetterCandidate(tier, distSq, bestTier, bestDistSq, bestObj != nullptr)) {
            bestObj = cand;
            bestTier = tier;
            bestDistSq = distSq;
        }
    }

    if(bestObj) {
        *rangeSq = bestDistSq;
        if(outTier) *outTier = bestTier;
        if(outNeedsStockFallback) *outNeedsStockFallback = false;
    } else if(outNeedsStockFallback) {
        // Avoid repeating an identical spatial query in StockFindNearestEnemy when
        // every object in range was already inspected and zero pilots were present.
        *outNeedsStockFallback = overflow || sawPilotCandidate;
    }
    return bestObj;
}

inline unsigned char *__cdecl ScanPriorityTarget(unsigned char *unit, float *rangeSq,
    uint32_t includeMines, uint32_t ignoreCloak) {
    unsigned char *image = liveImage;
    if(!image) return nullptr;
    bool needsFallback = true;
    if(unsigned char *prio = FindPriorityEnemy(image, unit, rangeSq, includeMines, ignoreCloak, nullptr, &needsFallback))
        return prio;
    if(!needsFallback) return nullptr;
    return StockFindNearestEnemy(image, unit, rangeSq, includeMines, ignoreCloak);
}

inline unsigned char *__cdecl ScanGechCone(unsigned char *unit, float radius) {
    unsigned char *image = liveImage;
    if(!image) return nullptr;
    unsigned char *coneTarget = StockGechConeScan(image, unit, radius);
    if(!coneTarget) return nullptr;
    const turretprio::Tier coneTier = ClassifyEntity(image, coneTarget);
    if(coneTier == turretprio::Tier::Combat) return coneTarget;

    float rangeSq = radius * radius;
    uint32_t includeMines = 0u, ignoreCloak = 0u;
    ReadScanFlags(image, unit, includeMines, ignoreCloak);
    turretprio::Tier bestTier = turretprio::Tier::Pilot;
    unsigned char *better = FindPriorityEnemy(image, unit, &rangeSq, includeMines, ignoreCloak, &bestTier);
    if(better && turretprio::ShouldPreempt(coneTier, bestTier))
        return better;
    return coneTarget;
}

inline uint32_t __cdecl FilterAssaultEnemies(unsigned char *unit, unsigned char **outArray,
    float radius, int *inOutCount) {
    unsigned char *image = liveImage;
    if(!image) return 0u;
    const uint32_t retVal = StockFindAllEnemies(image, unit, outArray, radius, inOutCount);
    if(!outArray || !inOutCount) return retVal;
    const int n = *inOutCount;
    if(n <= 1) return retVal;

    turretprio::Tier bestTier = turretprio::Tier::Pilot;
    for(int i = 0; i < n; ++i) {
        if(!outArray[i]) continue;
        const turretprio::Tier t = ClassifyEntity(image, outArray[i]);
        if(static_cast<int>(t) < static_cast<int>(bestTier)) {
            bestTier = t;
            if(bestTier == turretprio::Tier::Combat) break;
        }
    }
    if(bestTier == turretprio::Tier::Pilot) return retVal;

    int out = 0;
    for(int i = 0; i < n; ++i) {
        if(!outArray[i]) continue;
        if(ClassifyEntity(image, outArray[i]) == bestTier)
            outArray[out++] = outArray[i];
    }
    if(out > 0) *inOutCount = out;
    return retVal;
}

inline unsigned char *__cdecl ScanSavPerson(unsigned char *proc, unsigned char *unit, float *rangeSq) {
    unsigned char *image = liveImage;
    if(!image) return nullptr;
    float engageRangeSq = kSavEngageRangeSq;
    uint32_t includeMines = 0u, ignoreCloak = 0u;
    ReadScanFlags(image, unit, includeMines, ignoreCloak);
    unsigned char *better = FindPriorityEnemy(image, unit, &engageRangeSq, includeMines, ignoreCloak);
    if(better) {
        // If SAV is currently auto-attacking a pilot (state 7, savedCmd != 0),
        // return non-null so SAVProcess restores savedCmd and drops the pilot lock;
        // on the next tick 0xd014d locks onto the higher-priority target.
        if(proc && *reinterpret_cast<const uint32_t *>(proc + 0x20) == 7u &&
           *reinterpret_cast<const uint32_t *>(proc + 0x28) != 0u) {
            const uint32_t curHandle = *reinterpret_cast<const uint32_t *>(proc + 0x3c);
            unsigned char *cur = curHandle ? FindHandleNative(image, curHandle) : nullptr;
            if(cur && ClassifyEntity(image, cur) == turretprio::Tier::Pilot)
                return better;
        }
        return nullptr;
    }
    return FindNearestPersonNative(image, unit, rangeSq);
}

inline uint32_t __cdecl FilterWhoShotMeNoPilot(unsigned char *unit) {
    unsigned char *image = liveImage;
    if(!image || !unit) return 0u;
    const uint32_t handle = GetWhoShotMeNative(image, unit);
    if(handle == 0u) return 0u;
    unsigned char *shooter = FindHandleNative(image, handle);
    if(shooter && ClassifyEntity(image, shooter) == turretprio::Tier::Pilot)
        return 0u;
    return handle;
}

inline uint32_t __cdecl FilterSitWhoShotMe(unsigned char *unit, uint32_t useClassRange) {
    unsigned char *image = liveImage;
    if(!image || !unit) return 0u;
    const uint32_t handle = GetWhoShotMeNative(image, unit);
    if(handle == 0u) return 0u;
    unsigned char *shooter = FindHandleNative(image, handle);
    if(!shooter || ClassifyEntity(image, shooter) != turretprio::Tier::Pilot)
        return handle;

    float rangeSq = ComputeSitRangeSq(image, unit, useClassRange != 0u);
    uint32_t includeMines = 0u, ignoreCloak = 0u;
    ReadScanFlags(image, unit, includeMines, ignoreCloak);
    if(unsigned char *better = FindPriorityEnemy(image, unit, &rangeSq, includeMines, ignoreCloak))
        return *reinterpret_cast<const uint32_t *>(better + 0x2e0);
    return handle;
}

inline unsigned char *__cdecl PreemptCheck(unsigned char *proc, uint32_t handle,
    uint32_t rangeOff, uint32_t respectExplicitAttack) {
    unsigned char *image = liveImage;
    if(!image) return nullptr;
    unsigned char *cur = FindHandleNative(image, handle);
    if(!cur || !proc) return cur;
    if(!ShouldRunPreemptTick(image, handle)) return cur;
    if(respectExplicitAttack) {
        const uint32_t curCmd = *reinterpret_cast<const uint32_t *>(proc + 0x20);
        const uint32_t savedCmd = *reinterpret_cast<const uint32_t *>(proc + 0x28);
        if(savedCmd == 0u && curCmd == 7u) return cur;
    }
    const turretprio::Tier curTier = ClassifyEntity(image, cur);
    if(curTier == turretprio::Tier::Combat) return cur;

    unsigned char *unit = *reinterpret_cast<unsigned char **>(proc + 0x34);
    if(!unit) return cur;
    float rangeSq = *reinterpret_cast<const float *>(proc + rangeOff);
    uint32_t includeMines = 0u, ignoreCloak = 0u;
    ReadScanFlags(image, unit, includeMines, ignoreCloak);

    turretprio::Tier bestTier = turretprio::Tier::Pilot;
    unsigned char *better = FindPriorityEnemy(image, unit, &rangeSq, includeMines, ignoreCloak, &bestTier);
    if(better && better != cur && turretprio::ShouldPreempt(curTier, bestTier)) {
        // Clear scan cooldown so the next tick immediately locks onto the higher-priority threat.
        *reinterpret_cast<int *>(proc + 0x30) = 0;
        return nullptr;
    }
    return cur;
}

inline unsigned char *__cdecl PreemptCheckSav(unsigned char *proc, uint32_t handle) {
    unsigned char *image = liveImage;
    if(!image) return nullptr;
    unsigned char *cur = FindHandleNative(image, handle);
    if(!cur || !proc) return cur;
    if(!ShouldRunPreemptTick(image, handle)) return cur;
    if(*reinterpret_cast<const uint32_t *>(proc + 0x28) == 0u) return cur;
    if(ClassifyEntity(image, cur) != turretprio::Tier::Pilot) return cur;

    unsigned char *unit = *reinterpret_cast<unsigned char **>(proc + 0x34);
    if(!unit) return cur;
    float rangeSq = kSavEngageRangeSq;
    uint32_t includeMines = 0u, ignoreCloak = 0u;
    ReadScanFlags(image, unit, includeMines, ignoreCloak);
    if(FindPriorityEnemy(image, unit, &rangeSq, includeMines, ignoreCloak))
        return nullptr;
    return cur;
}

inline unsigned char *__cdecl PreemptCheckSitTask(unsigned char *task, uint32_t handle, uint32_t useClassRange) {
    unsigned char *image = liveImage;
    if(!image) return nullptr;
    unsigned char *cur = FindHandleRawNative(image, handle);
    if(!cur || !task) return cur;
    if(!ShouldRunPreemptTick(image, handle)) return cur;
    const turretprio::Tier curTier = ClassifyEntity(image, cur);
    if(curTier == turretprio::Tier::Combat) return cur;

    unsigned char *unit = *reinterpret_cast<unsigned char **>(task + 0x14);
    if(!unit) return cur;
    // Honor explicit manual CMD_ATTACK on craft units (do not override player click-attack).
    if(CallVirtualBool0(unit, 0xcc)) {
        auto *proc = *reinterpret_cast<unsigned char *const *>(unit + 0x47c);
        if(FastReadable(image, proc, 0x40)) {
            const uint32_t curCmd = *reinterpret_cast<const uint32_t *>(proc + 0x20);
            const uint32_t savedCmd = *reinterpret_cast<const uint32_t *>(proc + 0x28);
            if(savedCmd == 0u && curCmd == 7u) return cur;
        }
    }

    float rangeSq = ComputeSitRangeSq(image, unit, useClassRange != 0u);
    uint32_t includeMines = 0u, ignoreCloak = 0u;
    ReadScanFlags(image, unit, includeMines, ignoreCloak);
    turretprio::Tier bestTier = turretprio::Tier::Pilot;
    unsigned char *better = FindPriorityEnemy(image, unit, &rangeSq, includeMines, ignoreCloak, &bestTier);
    if(better && better != cur && turretprio::ShouldPreempt(curTier, bestTier)) {
        *reinterpret_cast<int *>(task + 0xd4) = 0;
        return nullptr;
    }
    return cur;
}

__declspec(naked) inline void ThunkScanPriority() {
    __asm {
        push ebp
        mov ebp, esp
        push ebx
        push esi
        push edi
        sub esp, 0x210
        and esp, -16
        fxsave [esp]
        push dword ptr [ebp + 12]
        push dword ptr [ebp + 8]
        push edx
        push ecx
        call ScanPriorityTarget
        add esp, 16
        fxrstor [esp]
        lea esp, [ebp - 12]
        pop edi
        pop esi
        pop ebx
        pop ebp
        ret
    }
}

__declspec(naked) inline void ThunkGechCone() {
    __asm {
        push ebp
        mov ebp, esp
        push ebx
        push esi
        push edi
        sub esp, 4
        movss dword ptr [ebp - 16], xmm1
        sub esp, 0x210
        and esp, -16
        fxsave [esp]
        push dword ptr [ebp - 16]
        push ecx
        call ScanGechCone
        add esp, 8
        fxrstor [esp]
        lea esp, [ebp - 12]
        pop edi
        pop esi
        pop ebx
        pop ebp
        ret
    }
}

__declspec(naked) inline void ThunkAssaultEnemies() {
    __asm {
        push ebp
        mov ebp, esp
        push ebx
        push esi
        push edi
        sub esp, 4
        movss dword ptr [ebp - 16], xmm1
        sub esp, 0x210
        and esp, -16
        fxsave [esp]
        push dword ptr [ebp + 8]
        push dword ptr [ebp - 16]
        push edx
        push ecx
        call FilterAssaultEnemies
        add esp, 16
        fxrstor [esp]
        lea esp, [ebp - 12]
        pop edi
        pop esi
        pop ebx
        pop ebp
        ret
    }
}

__declspec(naked) inline void ThunkSavPersonScan() {
    __asm {
        push ebp
        mov ebp, esp
        push ebx
        push esi
        push edi
        push edx
        sub esp, 0x210
        and esp, -16
        fxsave [esp]
        push edx
        push ecx
        push esi
        call ScanSavPerson
        add esp, 12
        fxrstor [esp]
        lea esp, [ebp - 16]
        pop edx
        pop edi
        pop esi
        pop ebx
        pop ebp
        ret
    }
}

__declspec(naked) inline void ThunkWhoShotMeNoPilot() {
    __asm {
        push ebp
        mov ebp, esp
        push ebx
        push esi
        push edi
        push edx
        sub esp, 0x210
        and esp, -16
        fxsave [esp]
        push ecx
        call FilterWhoShotMeNoPilot
        add esp, 4
        fxrstor [esp]
        lea esp, [ebp - 16]
        pop edx
        pop edi
        pop esi
        pop ebx
        pop ebp
        ret
    }
}

__declspec(naked) inline void ThunkSitTaskWhoShotMe() {
    __asm {
        push ebp
        mov ebp, esp
        push ebx
        push esi
        push edi
        push edx
        sub esp, 0x210
        and esp, -16
        fxsave [esp]
        push 1
        push ecx
        call FilterSitWhoShotMe
        add esp, 8
        fxrstor [esp]
        lea esp, [ebp - 16]
        pop edx
        pop edi
        pop esi
        pop ebx
        pop ebp
        ret
    }
}

__declspec(naked) inline void ThunkSitAttackWhoShotMe() {
    __asm {
        push ebp
        mov ebp, esp
        push ebx
        push esi
        push edi
        push edx
        sub esp, 0x210
        and esp, -16
        fxsave [esp]
        push 0
        push ecx
        call FilterSitWhoShotMe
        add esp, 8
        fxrstor [esp]
        lea esp, [ebp - 16]
        pop edx
        pop edi
        pop esi
        pop ebx
        pop ebp
        ret
    }
}

__declspec(naked) inline void ThunkTurretPreempt() {
    __asm {
        push ebp
        mov ebp, esp
        push ebx
        push esi
        push edi
        push edx
        sub esp, 0x210
        and esp, -16
        fxsave [esp]
        push 1
        push 0x74
        push ecx
        push edi
        call PreemptCheck
        add esp, 16
        fxrstor [esp]
        lea esp, [ebp - 16]
        pop edx
        pop edi
        pop esi
        pop ebx
        pop ebp
        ret
    }
}

__declspec(naked) inline void ThunkTowerPreempt() {
    __asm {
        push ebp
        mov ebp, esp
        push ebx
        push esi
        push edi
        push edx
        sub esp, 0x210
        and esp, -16
        fxsave [esp]
        push 0
        push 0x60
        push ecx
        push edi
        call PreemptCheck
        add esp, 16
        fxrstor [esp]
        lea esp, [ebp - 16]
        pop edx
        pop edi
        pop esi
        pop ebx
        pop ebp
        ret
    }
}

__declspec(naked) inline void ThunkOffensivePreempt() {
    __asm {
        push ebp
        mov ebp, esp
        push ebx
        push esi
        push edi
        push edx
        sub esp, 0x210
        and esp, -16
        fxsave [esp]
        push 1
        push 0x60
        push ecx
        push edi
        call PreemptCheck
        add esp, 16
        fxrstor [esp]
        lea esp, [ebp - 16]
        pop edx
        pop edi
        pop esi
        pop ebx
        pop ebp
        ret
    }
}

__declspec(naked) inline void ThunkSavPreempt() {
    __asm {
        push ebp
        mov ebp, esp
        push ebx
        push esi
        push edi
        push edx
        sub esp, 0x210
        and esp, -16
        fxsave [esp]
        push ecx
        push esi
        call PreemptCheckSav
        add esp, 8
        fxrstor [esp]
        lea esp, [ebp - 16]
        pop edx
        pop edi
        pop esi
        pop ebx
        pop ebp
        ret
    }
}

__declspec(naked) inline void ThunkSitTaskPreempt() {
    __asm {
        push ebp
        mov ebp, esp
        push ebx
        push esi
        push edi
        push edx
        sub esp, 0x210
        and esp, -16
        fxsave [esp]
        push 1
        push ecx
        push ebx
        call PreemptCheckSitTask
        add esp, 12
        fxrstor [esp]
        lea esp, [ebp - 16]
        pop edx
        pop edi
        pop esi
        pop ebx
        pop ebp
        ret
    }
}

__declspec(naked) inline void ThunkSitAttackPreempt() {
    __asm {
        push ebp
        mov ebp, esp
        push ebx
        push esi
        push edi
        push edx
        sub esp, 0x210
        and esp, -16
        fxsave [esp]
        push 0
        push ecx
        push ebx
        call PreemptCheckSitTask
        add esp, 12
        fxrstor [esp]
        lea esp, [ebp - 16]
        pop edx
        pop edi
        pop esi
        pop ebx
        pop ebp
        ret
    }
}

inline bool CallTargetMatches(const unsigned char *image, DWORD siteRva, DWORD expectedTargetRva) {
    if(!vrv::messages::Readable(image + siteRva, 5) || image[siteRva] != 0xe8) return false;
    int32_t rel = 0;
    std::memcpy(&rel, image + siteRva + 1, 4);
    return static_cast<DWORD>(siteRva + 5 + rel) == expectedTargetRva;
}

inline bool PatchCall(unsigned char *site, const void *target) {
    DWORD old = 0;
    if(!VirtualProtect(site, 5, PAGE_EXECUTE_READWRITE, &old)) return false;
    const auto delta = static_cast<uint32_t>(
        reinterpret_cast<std::uintptr_t>(target) - reinterpret_cast<std::uintptr_t>(site + 5));
    site[0] = 0xe8;
    std::memcpy(site + 1, &delta, 4);
    const bool flushed = FlushInstructionCache(GetCurrentProcess(), site, 5) != FALSE;
    DWORD ignored = 0;
    return VirtualProtect(site, 5, old, &ignored) != FALSE && flushed;
}
} // namespace detail

inline constexpr HookSiteSpec kHookSiteSpecs[] = {
    // Group A: All 8 FindNearestEnemy (0xa4a0e) scan sites
    { detail::kSiteTurretScanRva,        detail::kFindNearestEnemyRva  },
    { detail::kSiteTowerScanRva,         detail::kFindNearestEnemyRva  },
    { detail::kSiteOffensiveScanRva,     detail::kFindNearestEnemyRva  },
    { detail::kSiteScoutScanRva,         detail::kFindNearestEnemyRva  },
    { detail::kSiteGechScanRva,          detail::kFindNearestEnemyRva  },
    { detail::kSiteSitAcquireScanRva,    detail::kFindNearestEnemyRva  },
    { detail::kSiteAttackTaskScanRva,    detail::kFindNearestEnemyRva  },
    { detail::kSiteSavScanRva,           detail::kFindNearestEnemyRva  },
    // Group B: Non-FindNearestEnemy scanners
    { detail::kSiteGechConeScanRva,      detail::kGechConeScanRva      },
    { detail::kSiteAssaultEnemiesRva,    detail::kFindAllEnemiesRva    },
    { detail::kSiteSavPersonScanRva,     detail::kFindNearestPersonRva },
    // Group C: All 11 GetWhoShotMe / 'SNIP' retaliation sites
    { detail::kSiteTurretWhoShotRva,     detail::kGetWhoShotMeRva      },
    { detail::kSiteTurretSnipRva,        detail::kGetWhoShotMeRva      },
    { detail::kSiteOffensiveSnipRva,     detail::kGetWhoShotMeRva      },
    { detail::kSiteOffensiveWhoShotRva,  detail::kGetWhoShotMeRva      },
    { detail::kSiteScoutWhoShotRva,      detail::kGetWhoShotMeRva      },
    { detail::kSiteGechWhoShotRva,       detail::kGetWhoShotMeRva      },
    { detail::kSiteAssaultWhoShotRva,    detail::kGetWhoShotMeRva      },
    { detail::kSiteAttackWhoShotRva,     detail::kGetWhoShotMeRva      },
    { detail::kSiteSitAcqWhoShotRva,     detail::kGetWhoShotMeRva      },
    { detail::kSiteSitTaskWhoShotRva,    detail::kGetWhoShotMeRva      },
    { detail::kSiteSitAttackWhoShotRva,  detail::kGetWhoShotMeRva      },
    // Group D: All 10 locked-target preemption sites
    { detail::kSiteTurretLockedRva,      detail::kFindHandleRva        },
    { detail::kSiteTurretIdleLockedRva,  detail::kFindHandleRva        },
    { detail::kSiteTowerLockedRva,       detail::kFindHandleRva        },
    { detail::kSiteOffensiveLockedRva,   detail::kFindHandleRva        },
    { detail::kSiteOffensiveStickyRva,   detail::kFindHandleRva        },
    { detail::kSiteOffensiveGuardRva,    detail::kFindHandleRva        },
    { detail::kSiteOffensiveSelGuardRva, detail::kFindHandleRva        },
    { detail::kSiteSavLockedRva,         detail::kFindHandleRva        },
    { detail::kSiteSitTaskLockedRva,     detail::kFindHandleRawRva     },
    { detail::kSiteSitAttackLockedRva,   detail::kFindHandleRawRva     },
};

class Adapter {
    struct Site {
        DWORD rva;
        DWORD originalTarget;
        const void *thunk;
        unsigned char saved[5];
        bool patched;
    };
    Site sites_[32] = {
        // Group A: FindNearestEnemy
        { detail::kSiteTurretScanRva,        detail::kFindNearestEnemyRva,  &detail::ThunkScanPriority,       {}, false },
        { detail::kSiteTowerScanRva,         detail::kFindNearestEnemyRva,  &detail::ThunkScanPriority,       {}, false },
        { detail::kSiteOffensiveScanRva,     detail::kFindNearestEnemyRva,  &detail::ThunkScanPriority,       {}, false },
        { detail::kSiteScoutScanRva,         detail::kFindNearestEnemyRva,  &detail::ThunkScanPriority,       {}, false },
        { detail::kSiteGechScanRva,          detail::kFindNearestEnemyRva,  &detail::ThunkScanPriority,       {}, false },
        { detail::kSiteSitAcquireScanRva,    detail::kFindNearestEnemyRva,  &detail::ThunkScanPriority,       {}, false },
        { detail::kSiteAttackTaskScanRva,    detail::kFindNearestEnemyRva,  &detail::ThunkScanPriority,       {}, false },
        { detail::kSiteSavScanRva,           detail::kFindNearestEnemyRva,  &detail::ThunkScanPriority,       {}, false },
        // Group B: Specialized scanners
        { detail::kSiteGechConeScanRva,      detail::kGechConeScanRva,      &detail::ThunkGechCone,           {}, false },
        { detail::kSiteAssaultEnemiesRva,    detail::kFindAllEnemiesRva,    &detail::ThunkAssaultEnemies,     {}, false },
        { detail::kSiteSavPersonScanRva,     detail::kFindNearestPersonRva, &detail::ThunkSavPersonScan,      {}, false },
        // Group C: GetWhoShotMe / 'SNIP'
        { detail::kSiteTurretWhoShotRva,     detail::kGetWhoShotMeRva,      &detail::ThunkWhoShotMeNoPilot,   {}, false },
        { detail::kSiteTurretSnipRva,        detail::kGetWhoShotMeRva,      &detail::ThunkWhoShotMeNoPilot,   {}, false },
        { detail::kSiteOffensiveSnipRva,     detail::kGetWhoShotMeRva,      &detail::ThunkWhoShotMeNoPilot,   {}, false },
        { detail::kSiteOffensiveWhoShotRva,  detail::kGetWhoShotMeRva,      &detail::ThunkWhoShotMeNoPilot,   {}, false },
        { detail::kSiteScoutWhoShotRva,      detail::kGetWhoShotMeRva,      &detail::ThunkWhoShotMeNoPilot,   {}, false },
        { detail::kSiteGechWhoShotRva,       detail::kGetWhoShotMeRva,      &detail::ThunkWhoShotMeNoPilot,   {}, false },
        { detail::kSiteAssaultWhoShotRva,    detail::kGetWhoShotMeRva,      &detail::ThunkWhoShotMeNoPilot,   {}, false },
        { detail::kSiteAttackWhoShotRva,     detail::kGetWhoShotMeRva,      &detail::ThunkWhoShotMeNoPilot,   {}, false },
        { detail::kSiteSitAcqWhoShotRva,     detail::kGetWhoShotMeRva,      &detail::ThunkWhoShotMeNoPilot,   {}, false },
        { detail::kSiteSitTaskWhoShotRva,    detail::kGetWhoShotMeRva,      &detail::ThunkSitTaskWhoShotMe,   {}, false },
        { detail::kSiteSitAttackWhoShotRva,  detail::kGetWhoShotMeRva,      &detail::ThunkSitAttackWhoShotMe, {}, false },
        // Group D: Locked-target preemption
        { detail::kSiteTurretLockedRva,      detail::kFindHandleRva,        &detail::ThunkTurretPreempt,      {}, false },
        { detail::kSiteTurretIdleLockedRva,  detail::kFindHandleRva,        &detail::ThunkTurretPreempt,      {}, false },
        { detail::kSiteTowerLockedRva,       detail::kFindHandleRva,        &detail::ThunkTowerPreempt,       {}, false },
        { detail::kSiteOffensiveLockedRva,   detail::kFindHandleRva,        &detail::ThunkOffensivePreempt,   {}, false },
        { detail::kSiteOffensiveStickyRva,   detail::kFindHandleRva,        &detail::ThunkOffensivePreempt,   {}, false },
        { detail::kSiteOffensiveGuardRva,    detail::kFindHandleRva,        &detail::ThunkOffensivePreempt,   {}, false },
        { detail::kSiteOffensiveSelGuardRva, detail::kFindHandleRva,        &detail::ThunkOffensivePreempt,   {}, false },
        { detail::kSiteSavLockedRva,         detail::kFindHandleRva,        &detail::ThunkSavPreempt,         {}, false },
        { detail::kSiteSitTaskLockedRva,     detail::kFindHandleRawRva,     &detail::ThunkSitTaskPreempt,     {}, false },
        { detail::kSiteSitAttackLockedRva,   detail::kFindHandleRawRva,     &detail::ThunkSitAttackPreempt,   {}, false },
    };
    static_assert(sizeof(sites_) / sizeof(sites_[0]) == sizeof(kHookSiteSpecs) / sizeof(kHookSiteSpecs[0]),
        "kHookSiteSpecs and Adapter::sites_ must stay in sync");
    unsigned char *image_ = nullptr;

    static bool SigMatches(const unsigned char *img, DWORD rva, const unsigned char *sig, size_t len) {
        return vrv::messages::Readable(img + rva, len) && std::memcmp(img + rva, sig, len) == 0;
    }

public:
    bool Install(HMODULE module) {
        if(image_) return true;
        auto *candidate = vrv::engine185::VerifiedApiImage(module);
        if(!candidate) return false;
        static const unsigned char kScanSig[]    = { 0x55, 0x8b, 0xec, 0x81, 0xec, 0x5c, 0x08, 0x00, 0x00 };
        static const unsigned char kPilotSig[]   = { 0xf6, 0x81, 0xe8, 0x02, 0x00, 0x00, 0xc0 };
        static const unsigned char kWeaponSig[]  = { 0x56, 0x8b, 0xf1, 0xe8, 0x87, 0x3f, 0x14, 0x00, 0x84 };
        static const unsigned char kPersonSig[]  = { 0x55, 0x8b, 0xec, 0x83, 0xec, 0x14, 0x53, 0x56, 0x8b };
        static const unsigned char kAllEnSig[]   = { 0x55, 0x8b, 0xec, 0x81, 0xec, 0x44, 0x08, 0x00, 0x00 };
        static const unsigned char kGechSig[]    = { 0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf8, 0x81, 0xec, 0x44 };
        if(!SigMatches(candidate, detail::kFindNearestEnemyRva,  kScanSig,   sizeof(kScanSig)) ||
           !SigMatches(candidate, detail::kHasPilotRva,          kPilotSig,  sizeof(kPilotSig)) ||
           !SigMatches(candidate, detail::kGetWeaponInfoRva,     kWeaponSig, sizeof(kWeaponSig)) ||
           !SigMatches(candidate, detail::kFindNearestPersonRva, kPersonSig, sizeof(kPersonSig)) ||
           !SigMatches(candidate, detail::kFindAllEnemiesRva,    kAllEnSig,  sizeof(kAllEnSig)) ||
           !SigMatches(candidate, detail::kGechConeScanRva,      kGechSig,   sizeof(kGechSig)))
            return false;
        for(const auto &s : sites_) {
            if(!detail::CallTargetMatches(candidate, s.rva, s.originalTarget)) return false;
        }
        HMODULE pinned = nullptr;
        if(!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_PIN,
            reinterpret_cast<LPCWSTR>(&detail::ThunkScanPriority), &pinned)) return false;

        detail::liveImage = candidate;
        detail::liveExe = (module == GetModuleHandleW(nullptr));
        detail::verifiedClock = nullptr;
        for(auto &s : sites_) {
            std::memcpy(s.saved, candidate + s.rva, 5);
            if(!detail::PatchCall(candidate + s.rva, s.thunk)) {
                image_ = candidate;
                Remove();
                return false;
            }
            s.patched = true;
        }
        image_ = candidate;
        return true;
    }

    bool Remove() {
        if(!image_) return true;
        bool ok = true;
        for(auto &s : sites_) {
            if(!s.patched) continue;
            unsigned char *site = image_ + s.rva;
            DWORD old = 0;
            if(!VirtualProtect(site, 5, PAGE_EXECUTE_READWRITE, &old)) { ok = false; continue; }
            std::memcpy(site, s.saved, 5);
            const bool flushed = FlushInstructionCache(GetCurrentProcess(), site, 5) != FALSE;
            DWORD ignored = 0;
            ok = ok && (VirtualProtect(site, 5, old, &ignored) != FALSE) && flushed;
            s.patched = false;
        }
        detail::liveImage = nullptr;
        detail::liveExe = false;
        detail::verifiedClock = nullptr;
        image_ = nullptr;
        return ok;
    }

    ~Adapter() { Remove(); }
};

inline Adapter adapter;

} } // namespace vrv::turrettarget
#endif
