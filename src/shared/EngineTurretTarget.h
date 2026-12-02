#pragma once
// Native BZCC 2.0.185 combat-first turret & gun tower targeting hooks.
// Replaces the FindNearestEnemy calls inside TurretTankEnemy/Friend/Process
// (0xe031e) and GunTowerEnemy/Friend/Process (0xc4a39), and preempts locked
// non-combat targets (0xe01b4, 0xe0279, 0xc499a) whenever a higher-priority
// combat enemy enters weapon range. Deterministic across all worlds (SP + MPI).
#include "TurretPriority.h"
#include "EngineApiProfile.h"
#include "EngineMessages.h"
#include <cmath>
#include <cstdint>
#include <cstring>

#if defined(_WIN32)
#include <Windows.h>

namespace vrv { namespace turrettarget {

namespace detail {
inline constexpr DWORD kFindNearestEnemyRva = 0xa4a0e;
inline constexpr DWORD kFindHandleRva       = 0x0b37d;
inline constexpr DWORD kGetPosMatrixRva     = 0x0abb1;
inline constexpr DWORD kIsAllyRva           = 0x0ca1e;
inline constexpr DWORD kSpatialQueryRva     = 0xa62c0;
inline constexpr DWORD kIsCloakedRva        = 0xa4edf;
inline constexpr DWORD kHasPilotRva         = 0x1556d8;
inline constexpr DWORD kIsMineRva           = 0x156b1b;

inline constexpr DWORD kSiteTurretScanRva       = 0xe031e;
inline constexpr DWORD kSiteTurretLockedRva     = 0xe01b4;
inline constexpr DWORD kSiteTurretIdleLockedRva = 0xe0279;
inline constexpr DWORD kSiteTowerScanRva        = 0xc4a39;
inline constexpr DWORD kSiteTowerLockedRva      = 0xc499a;

inline unsigned char *liveImage = nullptr;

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

inline bool IsAlly(unsigned char *image, unsigned char *turret, int team) {
    using AllyFn = unsigned char (__thiscall *)(void *, int);
    return (reinterpret_cast<AllyFn>(image + kIsAllyRva)(turret, team) & 0xffu) != 0;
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

inline unsigned char *StockFindNearestEnemy(unsigned char *image, unsigned char *turret, float *rangeSq,
    uint32_t includeMines, uint32_t ignoreCloak) {
    unsigned char *result = nullptr;
    void *fn = image + kFindNearestEnemyRva;
    __asm {
        push ignoreCloak
        push includeMines
        mov edx, rangeSq
        mov ecx, turret
        call fn
        add esp, 8
        mov result, eax
    }
    return result;
}

inline turretprio::Tier ClassifyEntity(unsigned char *image, unsigned char *obj) {
    if(!obj) return turretprio::Tier::NonCombat;
    const auto *cls = *reinterpret_cast<const unsigned char *const *>(obj + 0x478);
    const uint32_t fourcc = cls ? *reinterpret_cast<const uint32_t *>(cls + 0x20) : 0u;
    const uint32_t classId = *reinterpret_cast<const uint32_t *>(obj + 0x2ec);
    const bool isCraft = CallVirtualBool0(obj, 0xcc);
    const bool isBuilding = !isCraft && CallVirtualBool0(obj, 0xd0);
    const bool hasPilot = isCraft && HasPilotNative(image, obj);
    return turretprio::ClassifyTarget(fourcc, classId, isCraft, isBuilding, hasPilot);
}

// Scans within *rangeSq for the closest Combat (Tier 0) or Pilot (Tier 1) enemy
// passing the engine's exact FindNearestEnemy (0xa4a0e) eligibility checks.
// Returns nullptr when neither a Combat unit nor a Pilot is in range.
inline unsigned char *FindPriorityEnemy(unsigned char *image, unsigned char *turret, float *rangeSq,
    uint32_t includeMines, uint32_t ignoreCloak, turretprio::Tier *outTier = nullptr) {
    if(!image || !turret || !rangeSq) return nullptr;
    const float maxRangeSq = *rangeSq;
    if(!(maxRangeSq > 0.0f) || !std::isfinite(maxRangeSq)) return nullptr;

    const auto *turretClass = *reinterpret_cast<const unsigned char *const *>(turret + 0x478);
    if(!turretClass || !vrv::messages::Readable(turretClass, 0x33c0)) return nullptr;
    const int turretTeam = static_cast<int>(*reinterpret_cast<const uint32_t *>(turret + 0x2e8) & 0xfu);
    const bool turretIsCraft = CallVirtualBool0(turret, 0xcc);
    const bool checkEmptyFlag = turretIsCraft ? (*reinterpret_cast<const uint8_t *>(turretClass + 0x33bb) != 0) : true;
    const bool checkPilotTeam = turretIsCraft ? (*reinterpret_cast<const uint8_t *>(turretClass + 0x33bc) == 0) : true;
    const uint8_t detectorFlag = *reinterpret_cast<const uint8_t *>(turretClass + 0x16f2);

    const float *origin = GetPosVec(image, turret);
    const float radius = std::sqrt(maxRangeSq);
    unsigned char *candidates[512];
    const int count = SpatialQueryNative(image, origin, radius, candidates, 512);

    unsigned char *bestObj = nullptr;
    turretprio::Tier bestTier = turretprio::Tier::NonCombat;
    float bestDistSq = maxRangeSq;

    for(int i = 0; i < count; ++i) {
        unsigned char *cand = candidates[i];
        if(!cand || cand == turret) continue;
        const uint32_t flags = *reinterpret_cast<const uint32_t *>(cand + 0x2e8);
        const int candTeam = static_cast<int>(flags & 0xfu);
        if(IsAlly(image, turret, candTeam)) continue;
        if(checkPilotTeam) {
            const int pilotTeam = static_cast<int>((*reinterpret_cast<const uint32_t *>(cand + 0x46c) >> 10) & 0xfu);
            if(IsAlly(image, turret, pilotTeam)) continue;
        }
        if(CallVirtualBool0(cand, 0xd8)) continue;
        const uint32_t classId = *reinterpret_cast<const uint32_t *>(cand + 0x2ec);
        if(classId == 0xcu) continue;
        const bool isBuilding = CallVirtualBool0(cand, 0xd0);
        if(!(flags & 0x4000u) && isBuilding) continue;
        if(!(ignoreCloak & 0xffu) && IsCloakedNative(image, detectorFlag, cand)) continue;
        if(checkEmptyFlag && (flags & 0xc00u)) continue;

        const bool isCraft = CallVirtualBool0(cand, 0xcc);
        if(isCraft) {
            const uint16_t visMask = *reinterpret_cast<const uint16_t *>(cand + 0x4a0);
            if(((visMask >> turretTeam) & 1u) == 0u) continue;
            if(!CallVirtualBool1(cand, 0x138, turretTeam)) continue;
        }

        const auto *candClass = *reinterpret_cast<const unsigned char *const *>(cand + 0x478);
        const uint32_t fourcc = candClass ? *reinterpret_cast<const uint32_t *>(candClass + 0x20) : 0u;
        const bool isWeaponMine = (fourcc == turretprio::kFourccWeaponMine);
        if(isWeaponMine && !(includeMines & 0xffu) && !IsMineNative(image, cand)) continue;
        if(!isCraft && !isBuilding && classId != turretprio::kClassIdPerson && !(includeMines && IsMineNative(image, cand)))
            continue;

        const bool hasPilot = isCraft && HasPilotNative(image, cand);
        const turretprio::Tier tier = turretprio::ClassifyTarget(fourcc, classId, isCraft, isBuilding, hasPilot);
        if(tier == turretprio::Tier::NonCombat) continue;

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
    }
    return bestObj;
}

inline unsigned char *__cdecl ScanTurretTarget(unsigned char *turret, float *rangeSq,
    uint32_t includeMines, uint32_t ignoreCloak) {
    unsigned char *image = liveImage;
    if(!image) return nullptr;
    if(unsigned char *prio = FindPriorityEnemy(image, turret, rangeSq, includeMines, ignoreCloak))
        return prio;
    return StockFindNearestEnemy(image, turret, rangeSq, includeMines, ignoreCloak);
}

inline unsigned char *__cdecl PreemptCheck(unsigned char *proc, uint32_t handle, uint32_t rangeOff) {
    unsigned char *image = liveImage;
    if(!image) return nullptr;
    unsigned char *cur = FindHandleNative(image, handle);
    if(!cur || !proc) return cur;
    const turretprio::Tier curTier = ClassifyEntity(image, cur);
    if(curTier == turretprio::Tier::Combat) return cur;

    unsigned char *turret = *reinterpret_cast<unsigned char **>(proc + 0x34);
    if(!turret) return cur;
    const auto *turretClass = *reinterpret_cast<const unsigned char *const *>(turret + 0x478);
    if(!turretClass || !vrv::messages::Readable(turretClass, 0x33c0)) return cur;
    float rangeSq = *reinterpret_cast<const float *>(proc + rangeOff);
    const uint32_t includeMines = *reinterpret_cast<const uint8_t *>(turretClass + 0x33b1);
    const uint32_t ignoreCloak = (*reinterpret_cast<const uint8_t *>(turretClass + 0x2fc0) == 0x41u) ? 1u : 0u;

    turretprio::Tier bestTier = turretprio::Tier::NonCombat;
    unsigned char *better = FindPriorityEnemy(image, turret, &rangeSq, includeMines, ignoreCloak, &bestTier);
    if(better && better != cur && turretprio::ShouldPreempt(curTier, bestTier)) {
        // Clear scan cooldown so the next tick immediately locks onto the combat threat.
        *reinterpret_cast<int *>(proc + 0x30) = 0;
        return nullptr;
    }
    return cur;
}

__declspec(naked) inline void ThunkTurretScan() {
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
        call ScanTurretTarget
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
        push 0x74
        push ecx
        push edi
        call PreemptCheck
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
        push 0x60
        push ecx
        push edi
        call PreemptCheck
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

class Adapter {
    struct Site {
        DWORD rva;
        DWORD originalTarget;
        const void *thunk;
        unsigned char saved[5];
        bool patched;
    };
    Site sites_[5] = {
        { detail::kSiteTurretScanRva,       detail::kFindNearestEnemyRva, &detail::ThunkTurretScan,    {}, false },
        { detail::kSiteTowerScanRva,        detail::kFindNearestEnemyRva, &detail::ThunkTurretScan,    {}, false },
        { detail::kSiteTurretLockedRva,     detail::kFindHandleRva,       &detail::ThunkTurretPreempt, {}, false },
        { detail::kSiteTurretIdleLockedRva, detail::kFindHandleRva,       &detail::ThunkTurretPreempt, {}, false },
        { detail::kSiteTowerLockedRva,      detail::kFindHandleRva,       &detail::ThunkTowerPreempt,  {}, false },
    };
    unsigned char *image_ = nullptr;

public:
    bool Install(HMODULE module) {
        if(image_) return true;
        auto *candidate = vrv::engine185::VerifiedApiImage(module);
        if(!candidate) return false;
        static const unsigned char kScanSig[] = { 0x55, 0x8b, 0xec, 0x81, 0xec, 0x5c, 0x08, 0x00, 0x00 };
        static const unsigned char kPilotSig[] = { 0xf6, 0x81, 0xe8, 0x02, 0x00, 0x00, 0xc0 };
        if(!vrv::messages::Readable(candidate + detail::kFindNearestEnemyRva, sizeof(kScanSig)) ||
           std::memcmp(candidate + detail::kFindNearestEnemyRva, kScanSig, sizeof(kScanSig)) != 0) return false;
        if(!vrv::messages::Readable(candidate + detail::kHasPilotRva, sizeof(kPilotSig)) ||
           std::memcmp(candidate + detail::kHasPilotRva, kPilotSig, sizeof(kPilotSig)) != 0) return false;
        for(const auto &s : sites_) {
            if(!detail::CallTargetMatches(candidate, s.rva, s.originalTarget)) return false;
        }
        HMODULE pinned = nullptr;
        if(!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_PIN,
            reinterpret_cast<LPCWSTR>(&detail::ThunkTurretScan), &pinned)) return false;

        detail::liveImage = candidate;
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
        image_ = nullptr;
        return ok;
    }

    ~Adapter() { Remove(); }
};

inline Adapter adapter;

} } // namespace vrv::turrettarget
#endif
