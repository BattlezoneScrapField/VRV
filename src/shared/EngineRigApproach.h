#pragma once
// Native BZCC 2.0.185 near-side approach targeting for Construction Rigs
// (RigBuild, RigTBuild, Upgrade, UpgradeT).
//
// Stock GotoTask::PlanPath (0x0e7a4c) calls PlanPath(from, &task->dest) at
// RVA 0x0e7b17 with task->dest set to the building center. Because an existing
// building (Upgrade/UpgradeT) or obstacle-adjacent site (RigBuild/RigTBuild)
// sits on impassable cells, AStarEntry (0x2562c8) falls back to 0x2568dd(&goal)
// without knowing `start`, frequently snapping the endpoint to the far/cliff
// side of the building. GotoTask::PlanPath then overwrites task->dest with that
// far-side endpoint, forcing the Builder to drive all the way around the
// building (often multiple loops against cliffs) before settling inside build
// range.
//
// This adapter intercepts the PlanPath call at RVA 0x0e7b17 for the four
// verified Builder task vtables and substitutes the nearest passable standoff
// point on the approaching face inside build range (and outside the footprint
// AABB for new builds). Deterministic across all worlds (SP + MPI lockstep).
#include "EngineApiProfile.h"
#include "EngineMessages.h"
#include "FrameAttribution.h"
#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <limits>

#if defined(_WIN32)
#include <Windows.h>

namespace vrv { namespace rigapproach {

struct Vec3 {
    float x;
    float y;
    float z;
};

// P0-03: Independent instrumentation for authoritative PlanRigPath and
// ResolveRigPlanDest. Zero behavioral change; non-builder GotoTask calls skip
// timing completely.
struct StatsSnapshot {
    std::uint64_t resolveCalls       = 0;
    std::uint64_t resolveSubstituted = 0;
    std::uint64_t resolveBackoffs    = 0;
    std::uint64_t resolveFails       = 0;
    std::uint64_t resolveTotalUs     = 0;
    std::uint64_t resolveMaxUs       = 0;
    std::uint64_t planCalls          = 0;
    std::uint64_t planTotalUs        = 0;
    std::uint64_t planMaxUs          = 0;
};

namespace detail {
struct AtomicStats {
    std::atomic<std::uint64_t> resolveCalls{0};
    std::atomic<std::uint64_t> resolveSubstituted{0};
    std::atomic<std::uint64_t> resolveBackoffs{0};
    std::atomic<std::uint64_t> resolveFails{0};
    std::atomic<std::uint64_t> resolveTotalUs{0};
    std::atomic<std::uint64_t> resolveMaxUs{0};
    std::atomic<std::uint64_t> planCalls{0};
    std::atomic<std::uint64_t> planTotalUs{0};
    std::atomic<std::uint64_t> planMaxUs{0};

    static void UpdateMax(std::atomic<std::uint64_t> &slot, std::uint64_t v) {
        auto cur = slot.load(std::memory_order_relaxed);
        while (v > cur && !slot.compare_exchange_weak(cur, v, std::memory_order_relaxed)) {}
    }
};

inline AtomicStats gStats;

inline std::uint64_t NowMicrosSafe() {
    static LARGE_INTEGER freq = {};
    if (freq.QuadPart <= 0) QueryPerformanceFrequency(&freq);
    LARGE_INTEGER counter = {};
    if (freq.QuadPart <= 0 || !QueryPerformanceCounter(&counter) || counter.QuadPart < 0) return 0;
    const std::uint64_t ticks = static_cast<std::uint64_t>(counter.QuadPart);
    const std::uint64_t f     = static_cast<std::uint64_t>(freq.QuadPart);
    const std::uint64_t whole = ticks / f;
    const std::uint64_t rem   = ticks % f;
    return whole * 1000000ull + (rem * 1000000ull) / f;
}
} // namespace detail

inline StatsSnapshot TakeStats() {
    StatsSnapshot s;
    s.resolveCalls       = detail::gStats.resolveCalls.exchange(0, std::memory_order_relaxed);
    s.resolveSubstituted = detail::gStats.resolveSubstituted.exchange(0, std::memory_order_relaxed);
    s.resolveBackoffs    = detail::gStats.resolveBackoffs.exchange(0, std::memory_order_relaxed);
    s.resolveFails       = detail::gStats.resolveFails.exchange(0, std::memory_order_relaxed);
    s.resolveTotalUs     = detail::gStats.resolveTotalUs.exchange(0, std::memory_order_relaxed);
    s.resolveMaxUs       = detail::gStats.resolveMaxUs.exchange(0, std::memory_order_relaxed);
    s.planCalls          = detail::gStats.planCalls.exchange(0, std::memory_order_relaxed);
    s.planTotalUs        = detail::gStats.planTotalUs.exchange(0, std::memory_order_relaxed);
    s.planMaxUs          = detail::gStats.planMaxUs.exchange(0, std::memory_order_relaxed);
    return s;
}

namespace detail {
inline constexpr DWORD kRvaGotoPlanPathEntry = 0x0e7a4c;
inline constexpr DWORD kRvaGotoPlanPathLoad  = 0x0e7b11;
inline constexpr DWORD kRvaGotoPlanPathCall  = 0x0e7b17;
inline constexpr DWORD kRvaPlanPath          = 0x25c5ff;
inline constexpr DWORD kRvaLookupNode        = 0x258245;

// Verified Public BZCC 2.0.185 Builder task vtables (ImageBase 0x00DE0000):
inline constexpr DWORD kRvaVtblRigBuild      = 0x3a7fbc; // 0x01187FBC (Hover build)
inline constexpr DWORD kRvaVtblRigTBuild     = 0x3a8b30; // 0x01188B30 (Tracked build)
inline constexpr DWORD kRvaVtblUpgrade       = 0x3a81d4; // 0x011881D4 (Hover upgrade)
inline constexpr DWORD kRvaVtblUpgradeT      = 0x3a8d48; // 0x01188D48 (Tracked upgrade)

// Verified Public BZCC 2.0.185 pathing grid / quadtree globals:
inline constexpr DWORD kRvaCostTable         = 0x00518d50; // float[16] populated by 0x25c529
inline constexpr DWORD kRvaCellSize          = 0x0051acd4; // float cell width (m)
inline constexpr DWORD kRvaInvCellSize       = 0x0051acd8; // float 1/cellSize
inline constexpr DWORD kRvaCellGridPtr       = 0x0a8b2628; // const uint8_t* cell grid
inline constexpr DWORD kRvaCellMinX          = 0x0a8b2638; // int32_t
inline constexpr DWORD kRvaCellWidth         = 0x0a8b2680; // int32_t
inline constexpr DWORD kRvaCellMinZ          = 0x0a8b2684; // int32_t
inline constexpr DWORD kRvaCellHeight        = 0x0a8b268c; // int32_t
inline constexpr DWORD kRvaSectorMaxX        = 0x0a8b269c; // int32_t
inline constexpr DWORD kRvaSectorMaxZ        = 0x0a8b26a0; // int32_t
inline constexpr DWORD kRvaSectorMinX        = 0x0a8b26b8; // int32_t
inline constexpr DWORD kRvaSectorMinZ        = 0x0a8b26c0; // int32_t
inline constexpr DWORD kRvaSectorStride      = 0x0a8b26c8; // int32_t
inline constexpr DWORD kRvaSectorGridPtr     = 0x0a8b26d0; // const unsigned char* (stride 0x124)

inline constexpr float kImpassableCost       = 99999.0f;
inline constexpr float kDegToRad             = 0.017453292519943295f;

inline unsigned char *liveImage = nullptr;
inline bool liveExe = false;

inline bool FastReadable(const unsigned char *image, const void *ptr, size_t bytes) {
    if(!ptr || reinterpret_cast<std::uintptr_t>(ptr) < 0x10000u) return false;
    if(liveExe && image == liveImage) return true;
    return vrv::messages::Readable(ptr, bytes);
}

struct GridSnapshot {
    const uint8_t *grid = nullptr;
    float invCell = 0.0f;
    int32_t minX = 0, width = 0, minZ = 0, height = 0;
    bool hasGrid = false;

    const unsigned char *sectors = nullptr;
    float sectorInvCell = 0.0f;
    int32_t sectorMinX = 0, sectorMinZ = 0, sectorMaxX = 0, sectorMaxZ = 0, sectorStride = 0;
    bool hasSectors = false;

    const float *costTable = nullptr;
    bool hasLookup = false;
};

inline GridSnapshot CaptureGrid(const unsigned char *image) {
    GridSnapshot g{};
    if(!image) return g;
    if(FastReadable(image, image + kRvaInvCellSize, sizeof(float)) &&
       FastReadable(image, image + kRvaCellGridPtr, sizeof(const uint8_t *)) &&
       FastReadable(image, image + kRvaCellMinX, sizeof(int32_t)) &&
       FastReadable(image, image + kRvaCellWidth, 16)) {
        const uint8_t *grid = *reinterpret_cast<const uint8_t *const *>(image + kRvaCellGridPtr);
        const float invCell = *reinterpret_cast<const float *>(image + kRvaInvCellSize);
        const int32_t width  = *reinterpret_cast<const int32_t *>(image + kRvaCellWidth);
        const int32_t height = *reinterpret_cast<const int32_t *>(image + kRvaCellHeight);
        if(grid && reinterpret_cast<std::uintptr_t>(grid) >= 0x10000u &&
           std::isfinite(invCell) && invCell > 0.0f &&
           width > 0 && height > 0 && width <= 16384 && height <= 16384 &&
           FastReadable(image, grid, static_cast<size_t>(width) * static_cast<size_t>(height))) {
            g.grid = grid;
            g.invCell = invCell;
            g.minX = *reinterpret_cast<const int32_t *>(image + kRvaCellMinX);
            g.width = width;
            g.minZ = *reinterpret_cast<const int32_t *>(image + kRvaCellMinZ);
            g.height = height;
            g.hasGrid = true;
        }
    }
    if(FastReadable(image, image + kRvaCellSize, sizeof(float)) &&
       FastReadable(image, image + kRvaSectorMaxX, 0x38)) {
        const unsigned char *sectors = *reinterpret_cast<const unsigned char *const *>(image + kRvaSectorGridPtr);
        const int cellSize = static_cast<int>(*reinterpret_cast<const float *>(image + kRvaCellSize));
        const int32_t maxSX  = *reinterpret_cast<const int32_t *>(image + kRvaSectorMaxX);
        const int32_t maxSZ  = *reinterpret_cast<const int32_t *>(image + kRvaSectorMaxZ);
        const int32_t stride = *reinterpret_cast<const int32_t *>(image + kRvaSectorStride);
        if(sectors && reinterpret_cast<std::uintptr_t>(sectors) >= 0x10000u &&
           cellSize > 0 && cellSize <= 1024 && stride > 0 && stride <= 4096 && maxSX >= 0 && maxSZ >= 0) {
            g.sectors = sectors;
            g.sectorInvCell = 1.0f / static_cast<float>(cellSize);
            g.sectorMinX = *reinterpret_cast<const int32_t *>(image + kRvaSectorMinX);
            g.sectorMinZ = *reinterpret_cast<const int32_t *>(image + kRvaSectorMinZ);
            g.sectorMaxX = maxSX;
            g.sectorMaxZ = maxSZ;
            g.sectorStride = stride;
            g.hasSectors = true;
        }
    }
    if(FastReadable(image, image + kRvaLookupNode, 16)) {
        g.hasLookup = true;
    }
    if(FastReadable(image, image + kRvaCostTable, 64)) {
        g.costTable = reinterpret_cast<const float *>(image + kRvaCostTable);
    }
    return g;
}

inline bool GridCellPassable(const GridSnapshot &g, float x, float z) {
    if(!std::isfinite(x) || !std::isfinite(z)) return true;
    if(!g.hasGrid) return true;
    const int gx = static_cast<int>(std::floor(x * g.invCell));
    const int gz = static_cast<int>(std::floor(z * g.invCell));
    const int ix = gx - g.minX;
    const int iz = gz - g.minZ;
    if(ix < 0 || ix >= g.width || iz < 0 || iz >= g.height) return false;
    return g.grid[static_cast<size_t>(iz) * static_cast<size_t>(g.width) + static_cast<size_t>(ix)] == 0u;
}

inline bool GridSectorInitialized(const unsigned char *image, const GridSnapshot &g, float x, float z) {
    if(!g.hasSectors || !std::isfinite(x) || !std::isfinite(z)) return false;
    const int gx = static_cast<int>(std::floor(x * g.sectorInvCell));
    const int gz = static_cast<int>(std::floor(z * g.sectorInvCell));
    int sx = (gx - g.sectorMinX) / 64;
    if(gx - g.sectorMinX < 0 && ((gx - g.sectorMinX) % 64) != 0) --sx;
    int sz = (gz - g.sectorMinZ) / 64;
    if(gz - g.sectorMinZ < 0 && ((gz - g.sectorMinZ) % 64) != 0) --sz;
    if(sx < 0) sx = 0; else if(sx > g.sectorMaxX) sx = g.sectorMaxX;
    if(sz < 0) sz = 0; else if(sz > g.sectorMaxZ) sz = g.sectorMaxZ;
    const size_t byteOff = static_cast<size_t>(sz * g.sectorStride + sx) * 0x124u;
    if(!FastReadable(image, g.sectors + byteOff, 1)) return false;
    return g.sectors[byteOff] != 0u;
}

inline bool GridPointPassable(unsigned char *image, const GridSnapshot &g, float x, float z,
    bool useCostTable, bool allowLazyBuild) {
    if(!image || !std::isfinite(x) || !std::isfinite(z)) return true;
    if(g.hasSectors && g.hasLookup && (allowLazyBuild || GridSectorInitialized(image, g, x, z))) {
        using LookupFn = const unsigned char *(__fastcall *)(const Vec3 *, uint8_t);
        const Vec3 probe{ x, 0.0f, z };
        const unsigned char *node = reinterpret_cast<LookupFn>(image + kRvaLookupNode)(&probe, 0u);
        if(!FastReadable(image, node, 0x1c)) return false;
        const uint16_t cellType = *reinterpret_cast<const uint16_t *>(node + 0x18);
        if(useCostTable && cellType < 16u && g.costTable) {
            const float cost = g.costTable[cellType];
            return std::isfinite(cost) && cost > 0.0f && cost < kImpassableCost;
        }
        return cellType <= 1u;
    }
    return GridCellPassable(g, x, z);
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

// Pure read-only lookup of BZCC's underlying cell grid (0x01033EA2 / 0x01033FF4).
// Returns true if the cell is open (0) or if no cell grid is loaded yet.
inline bool CellPassable(const unsigned char *image, float x, float z) {
    if(!image || !std::isfinite(x) || !std::isfinite(z)) return true;
    const detail::GridSnapshot g = detail::CaptureGrid(image);
    return detail::GridCellPassable(g, x, z);
}

// Checks whether the quadtree sector containing (x, z) is already initialized
// so read-only callers (UI path preview) never trigger lazy sector builds.
inline bool SectorInitialized(const unsigned char *image, float x, float z) {
    if(!image || !std::isfinite(x) || !std::isfinite(z)) return false;
    const detail::GridSnapshot g = detail::CaptureGrid(image);
    return detail::GridSectorInitialized(image, g, x, z);
}

// Queries the exact A* quadtree passability used by AStarEntry (0x010364EF)
// when available, falling back cleanly to CellPassable when no sector grid is
// present (or on UI preview before a sector is built).
inline bool PointPassable(unsigned char *image, float x, float z, bool useCostTable, bool allowLazyBuild) {
    if(!image || !std::isfinite(x) || !std::isfinite(z)) return true;
    const detail::GridSnapshot g = detail::CaptureGrid(image);
    return detail::GridPointPassable(image, g, x, z, useCostTable, allowLazyBuild);
}

// Fast batched point-passable helper: captures grid pointers once before a
// PickNearBuildApproach sweep so zero VirtualQuery syscalls run in the inner loop.
inline bool PickNearBuildApproachFast(
    unsigned char *image,
    float fromX, float fromZ,
    float centerX, float centerZ,
    float buildRadius,
    bool hasFootprint,
    float minX, float minZ, float maxX, float maxZ,
    bool useCostTable,
    bool allowLazyBuild,
    float &outX, float &outZ);

// Deterministic near-side build/upgrade standoff solver.
// Searches candidate points on the approaching side of (centerX, centerZ),
// preferring passable points strictly inside (buildRadius - 1.5m) and outside
// the build footprint AABB (when hasFootprint is true) with an open 4m approach
// lane outward so the Builder never loops around the building or wedges into a
// cliff pocket.
template <typename PassableFn>
inline bool PickNearBuildApproach(
    float fromX, float fromZ,
    float centerX, float centerZ,
    float buildRadius,
    bool hasFootprint,
    float minX, float minZ, float maxX, float maxZ,
    PassableFn &&passable,
    float &outX, float &outZ)
{
    if(!std::isfinite(fromX) || !std::isfinite(fromZ) ||
       !std::isfinite(centerX) || !std::isfinite(centerZ) ||
       !std::isfinite(buildRadius) || buildRadius < 4.0f)
        return false;

    const bool validFootprint = hasFootprint &&
        std::isfinite(minX) && std::isfinite(minZ) && std::isfinite(maxX) && std::isfinite(maxZ) &&
        (minX < maxX) && (minZ < maxZ);

    const float dx = fromX - centerX;
    const float dz = fromZ - centerZ;
    const float distFrom = std::hypot(dx, dz);
    const float baseAngle = (distFrom > 0.25f) ? std::atan2(dz, dx) : 0.0f;

    const float maxR = (std::max)(3.0f, buildRadius - 1.5f);
    float minR = 6.0f;
    if(validFootprint) {
        const float halfW = 0.5f * (maxX - minX);
        const float halfH = 0.5f * (maxZ - minZ);
        minR = (std::max)(4.0f, (std::min)(halfW, halfH) + 1.5f);
    } else {
        minR = (std::max)(6.0f, buildRadius * 0.45f);
    }
    if(minR > maxR) minR = maxR;

    const auto insideFootprint = [&](float px, float pz) -> bool {
        if(!validFootprint) return false;
        return (px >= minX - 1.5f) && (px <= maxX + 1.5f) &&
               (pz >= minZ - 1.5f) && (pz <= maxZ + 1.5f);
    };

    static constexpr float kAnglesDeg[] = {
          0.0f,  15.0f, -15.0f,  30.0f, -30.0f,  45.0f, -45.0f,
         60.0f, -60.0f,  75.0f, -75.0f,  90.0f, -90.0f, 110.0f,
       -110.0f, 135.0f,-135.0f, 160.0f,-160.0f, 180.0f
    };

    // Tier 1: strictly inside build range [minR, maxR].
    float radii1[8] = {};
    int rCount1 = 0;
    for(float r = maxR; r >= minR - 0.1f && rCount1 < 7; r -= 3.5f) {
        const float clamped = (r < minR) ? minR : r;
        if(rCount1 == 0 || std::fabs(radii1[rCount1 - 1] - clamped) > 0.5f)
            radii1[rCount1++] = clamped;
        if(clamped <= minR + 0.1f) break;
    }
    if(rCount1 == 0 || std::fabs(radii1[rCount1 - 1] - minR) > 0.5f)
        radii1[rCount1++] = minR;

    bool found = false;
    float bestScore = 0.0f;
    float bestX = centerX;
    float bestZ = centerZ;

    for(float angDeg : kAnglesDeg) {
        const float ang = baseAngle + angDeg * detail::kDegToRad;
        const float ca = std::cos(ang);
        const float sa = std::sin(ang);
        const float angPenalty = std::fabs(angDeg) * 0.25f;
        for(int ri = 0; ri < rCount1; ++ri) {
            const float r = radii1[ri];
            const float px = centerX + ca * r;
            const float pz = centerZ + sa * r;
            if(insideFootprint(px, pz)) continue;
            if(!passable(px, pz)) continue;
            const bool outerOpen = passable(px + ca * 4.0f, pz + sa * 4.0f);
            const float score = std::hypot(px - fromX, pz - fromZ) + angPenalty + (outerOpen ? 0.0f : 12.0f);
            if(!found || score < bestScore - 1e-4f) {
                found = true;
                bestScore = score;
                bestX = px;
                bestZ = pz;
            }
        }
    }
    if(found) {
        outX = bestX;
        outZ = bestZ;
        return true;
    }

    // Tier 2 fallback: only if every cell inside build range is impassable
    // (e.g. oversized custom structure), pick the closest open near-side edge.
    static constexpr float kOuterOffsets[] = { 2.0f, 6.0f, 10.0f, 16.0f, 24.0f };
    for(float angDeg : kAnglesDeg) {
        const float ang = baseAngle + angDeg * detail::kDegToRad;
        const float ca = std::cos(ang);
        const float sa = std::sin(ang);
        const float angPenalty = std::fabs(angDeg) * 0.30f;
        for(float extra : kOuterOffsets) {
            const float r = buildRadius + extra;
            const float px = centerX + ca * r;
            const float pz = centerZ + sa * r;
            if(insideFootprint(px, pz)) continue;
            if(!passable(px, pz)) continue;
            const bool outerOpen = passable(px + ca * 4.0f, pz + sa * 4.0f);
            const float score = std::hypot(px - fromX, pz - fromZ) + extra * 2.5f + angPenalty + (outerOpen ? 0.0f : 12.0f);
            if(!found || score < bestScore - 1e-4f) {
                found = true;
                bestScore = score;
                bestX = px;
                bestZ = pz;
            }
        }
    }
    if(!found) return false;
    outX = bestX;
    outZ = bestZ;
    return true;
}

inline bool PickNearBuildApproachFast(
    unsigned char *image,
    float fromX, float fromZ,
    float centerX, float centerZ,
    float buildRadius,
    bool hasFootprint,
    float minX, float minZ, float maxX, float maxZ,
    bool useCostTable,
    bool allowLazyBuild,
    float &outX, float &outZ)
{
    if(!image) return false;
    const detail::GridSnapshot g = detail::CaptureGrid(image);
    // Stage 1: zero-syscall, zero-lazy-build pass using direct cell grid (or already-built sectors).
    // Never trigger lazy quadtree sector builds during the 20-angle sweep!
    float candX = 0.0f, candZ = 0.0f;
    const bool gotCell = PickNearBuildApproach(
        fromX, fromZ, centerX, centerZ, buildRadius,
        hasFootprint, minX, minZ, maxX, maxZ,
        [&](float x, float z) {
            // Fast O(1) cell grid rejection first; only query initialized quadtree sectors.
            if(g.hasGrid && !detail::GridCellPassable(g, x, z)) return false;
            return detail::GridPointPassable(image, g, x, z, useCostTable, false);
        },
        candX, candZ);
    if(gotCell) {
        if(!allowLazyBuild || !g.hasSectors || !g.hasLookup ||
           detail::GridPointPassable(image, g, candX, candZ, useCostTable, true)) {
            outX = candX;
            outZ = candZ;
            return true;
        }
    }
    // Only if the cell-grid winner turned out impassable in the newly built quadtree sector,
    // re-run once over already-initialized sectors (still avoiding lazy-building distant sectors).
    if(allowLazyBuild) {
        return PickNearBuildApproach(
            fromX, fromZ, centerX, centerZ, buildRadius,
            hasFootprint, minX, minZ, maxX, maxZ,
            [&](float x, float z) { return detail::GridPointPassable(image, g, x, z, useCostTable, false); },
            outX, outZ);
    }
    return false;
}

namespace detail {

struct RecentRigPlan {
    const void *task = nullptr;
    std::uintptr_t vtbl = 0;
    int fromCellX = 0, fromCellZ = 0;
    int centerCellX = 0, centerCellZ = 0;
    int repeats = 0;
};

inline bool ShouldBackoffRigPlan(const void *task, std::uintptr_t vtbl,
    float fromX, float fromZ, float centerX, float centerZ) {
    static RecentRigPlan history[16]{};
    static int nextSlot = 0;
    const int fx = static_cast<int>(std::floor(fromX * 0.25f));
    const int fz = static_cast<int>(std::floor(fromZ * 0.25f));
    const int cx = static_cast<int>(std::floor(centerX * 0.25f));
    const int cz = static_cast<int>(std::floor(centerZ * 0.25f));
    for(RecentRigPlan &e : history) {
        if(e.task != task) continue;
        // A recycled task address with a different vtable is a different task
        // (the engine pools tasks); never let it inherit another task's repeats.
        if(e.vtbl != vtbl) break;
        if(e.centerCellX == cx && e.centerCellZ == cz &&
           std::abs(e.fromCellX - fx) <= 1 && std::abs(e.fromCellZ - fz) <= 1) {
            if(++e.repeats >= 2) return true;
            return false;
        }
        e.fromCellX = fx; e.fromCellZ = fz;
        e.centerCellX = cx; e.centerCellZ = cz;
        e.repeats = 0;
        return false;
    }
    RecentRigPlan &slot = history[nextSlot++ & 15];
    slot = { task, vtbl, fx, fz, cx, cz, 0 };
    return false;
}

inline const Vec3 *ResolveRigPlanDest(
    unsigned char *image, unsigned char *task, const Vec3 *from, const Vec3 *dest, Vec3 *outBuf)
{
    if(!image || !task || !from || !dest || !outBuf) return dest;
    if(!FastReadable(image, task, 0x188) ||
       !FastReadable(image, from, sizeof(Vec3)) ||
       !FastReadable(image, dest, sizeof(Vec3)))
        return dest;

    const auto vtbl = *reinterpret_cast<const std::uintptr_t *>(task);
    const auto vtblRigBuild  = reinterpret_cast<std::uintptr_t>(image + kRvaVtblRigBuild);
    const auto vtblRigTBuild = reinterpret_cast<std::uintptr_t>(image + kRvaVtblRigTBuild);
    const auto vtblUpgrade   = reinterpret_cast<std::uintptr_t>(image + kRvaVtblUpgrade);
    const auto vtblUpgradeT  = reinterpret_cast<std::uintptr_t>(image + kRvaVtblUpgradeT);

    float centerX = 0.0f, centerZ = 0.0f, buildDistSq = 0.0f;
    bool hasFootprint = false;
    float minX = 0.0f, minZ = 0.0f, maxX = 0.0f, maxZ = 0.0f;

    if(vtbl == vtblRigBuild || vtbl == vtblRigTBuild) {
        centerX     = *reinterpret_cast<const float *>(task + 0x158);
        centerZ     = *reinterpret_cast<const float *>(task + 0x160);
        minX        = *reinterpret_cast<const float *>(task + 0x164);
        minZ        = *reinterpret_cast<const float *>(task + 0x16c);
        maxX        = *reinterpret_cast<const float *>(task + 0x170);
        maxZ        = *reinterpret_cast<const float *>(task + 0x178);
        buildDistSq = *reinterpret_cast<const float *>(task + 0x184);
        hasFootprint = true;
    } else if(vtbl == vtblUpgrade || vtbl == vtblUpgradeT) {
        centerX     = *reinterpret_cast<const float *>(task + 0x164);
        centerZ     = *reinterpret_cast<const float *>(task + 0x16c);
        buildDistSq = *reinterpret_cast<const float *>(task + 0x170);
        hasFootprint = false;
    } else {
        return dest;
    }

    if(!std::isfinite(buildDistSq) || buildDistSq <= 16.0f || buildDistSq > 1.0e7f)
        return dest;
    vrv::perf::AttrScope resolveAttrScope(vrv::perf::AttrBucket::NativeBuilderPlanPath);
    const std::uint64_t t0 = NowMicrosSafe();
    gStats.resolveCalls.fetch_add(1, std::memory_order_relaxed);
    if(ShouldBackoffRigPlan(task, vtbl, from->x, from->z, centerX, centerZ)) {
        gStats.resolveBackoffs.fetch_add(1, std::memory_order_relaxed);
        const std::uint64_t t1 = NowMicrosSafe();
        const std::uint64_t us = t1 >= t0 ? t1 - t0 : 0;
        gStats.resolveTotalUs.fetch_add(us, std::memory_order_relaxed);
        AtomicStats::UpdateMax(gStats.resolveMaxUs, us);
        return dest;
    }
    const float buildRadius = std::sqrt(buildDistSq);

    float nearX = 0.0f, nearZ = 0.0f;
    if(!PickNearBuildApproachFast(image, from->x, from->z, centerX, centerZ, buildRadius,
        hasFootprint, minX, minZ, maxX, maxZ, true, true, nearX, nearZ)) {
        gStats.resolveFails.fetch_add(1, std::memory_order_relaxed);
        const std::uint64_t t1 = NowMicrosSafe();
        const std::uint64_t us = t1 >= t0 ? t1 - t0 : 0;
        gStats.resolveTotalUs.fetch_add(us, std::memory_order_relaxed);
        AtomicStats::UpdateMax(gStats.resolveMaxUs, us);
        return dest;
    }

    gStats.resolveSubstituted.fetch_add(1, std::memory_order_relaxed);
    const std::uint64_t t1 = NowMicrosSafe();
    const std::uint64_t us = t1 >= t0 ? t1 - t0 : 0;
    gStats.resolveTotalUs.fetch_add(us, std::memory_order_relaxed);
    AtomicStats::UpdateMax(gStats.resolveMaxUs, us);
    outBuf->x = nearX;
    outBuf->y = dest->y;
    outBuf->z = nearZ;
    return outBuf;
}

inline void *__cdecl PlanRigPath(unsigned char *task, const Vec3 *from, const Vec3 *dest) {
    unsigned char *image = liveImage;
    if(!image) return nullptr;
    Vec3 nearBuf = {};
    const std::uint64_t beforeResolve = gStats.resolveCalls.load(std::memory_order_relaxed);
    const Vec3 *chosen = ResolveRigPlanDest(image, task, from, dest, &nearBuf);
    const bool wasRigTask = (gStats.resolveCalls.load(std::memory_order_relaxed) != beforeResolve);
    const std::uint64_t t0 = wasRigTask ? NowMicrosSafe() : 0;
    const int attrSlot = wasRigTask
        ? vrv::perf::attribution.Push(vrv::perf::AttrBucket::NativeBuilderPlanPath)
        : -1;
    void *fn = image + kRvaPlanPath;
    void *result = nullptr;
    __asm {
        mov edx, chosen
        mov ecx, from
        call fn
        mov result, eax
    }
    if(wasRigTask) {
        vrv::perf::attribution.Pop(attrSlot);
        const std::uint64_t t1 = NowMicrosSafe();
        const std::uint64_t us = (t0 != 0 && t1 >= t0) ? (t1 - t0) : 0;
        gStats.planCalls.fetch_add(1, std::memory_order_relaxed);
        gStats.planTotalUs.fetch_add(us, std::memory_order_relaxed);
        AtomicStats::UpdateMax(gStats.planMaxUs, us);
    }
    return result;
}

__declspec(naked) inline void ThunkRigPlanPath() {
    __asm {
        push ebp
        mov ebp, esp
        push ebx
        push esi
        push edi
        sub esp, 0x210
        and esp, -16
        fxsave [esp]
        push edx
        push ecx
        push edi
        call PlanRigPath
        add esp, 12
        fxrstor [esp]
        lea esp, [ebp - 12]
        pop edi
        pop esi
        pop ebx
        pop ebp
        ret
    }
}
} // namespace detail

class Adapter {
    unsigned char *image_ = nullptr;
    unsigned char saved_[5] = {};
    bool patched_ = false;

    static bool SigMatches(const unsigned char *img, DWORD rva, const unsigned char *sig, size_t len) {
        return vrv::messages::Readable(img + rva, len) && std::memcmp(img + rva, sig, len) == 0;
    }

public:
    bool Install(HMODULE module) {
        if(image_) return true;
        auto *candidate = vrv::engine185::VerifiedApiImage(module);
        if(!candidate) return false;

        // Verified 2.0.185 instruction bytes (ASLR-relocatable immediates excluded):
        static const unsigned char kGotoPlanSig[]   = { 0x55, 0x8b, 0xec, 0x83, 0xec, 0x10, 0x56, 0x57, 0x8b, 0xf9, 0x8b, 0x4f, 0x14 };
        static const unsigned char kCallCtxSig[]    = { 0x8d, 0x57, 0x1c, 0x8d, 0x4d, 0xf4 };
        static const unsigned char kPlanPathHead[]  = { 0x6a, 0x54, 0xb8 };
        static const unsigned char kPlanPathTail[]  = { 0xe8, 0xea, 0x73, 0xe1, 0xff, 0x8b, 0xf2, 0x8b, 0xf9 };
        static const unsigned char kLookupHead[]    = { 0x55, 0x8b, 0xec, 0x83, 0xec, 0x1c, 0xf3, 0x0f, 0x2c, 0x05 };
        static const unsigned char kLookupTail[]    = { 0x53, 0x56 };

        if(!SigMatches(candidate, detail::kRvaGotoPlanPathEntry, kGotoPlanSig,  sizeof(kGotoPlanSig)) ||
           !SigMatches(candidate, detail::kRvaGotoPlanPathLoad,  kCallCtxSig,   sizeof(kCallCtxSig)) ||
           !SigMatches(candidate, detail::kRvaPlanPath,          kPlanPathHead, sizeof(kPlanPathHead)) ||
           !SigMatches(candidate, detail::kRvaPlanPath + 7,      kPlanPathTail, sizeof(kPlanPathTail)) ||
           !SigMatches(candidate, detail::kRvaLookupNode,        kLookupHead,   sizeof(kLookupHead)) ||
           !SigMatches(candidate, detail::kRvaLookupNode + 14,   kLookupTail,   sizeof(kLookupTail)) ||
           !detail::CallTargetMatches(candidate, detail::kRvaGotoPlanPathCall, detail::kRvaPlanPath))
            return false;

        HMODULE pinned = nullptr;
        if(!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_PIN,
            reinterpret_cast<LPCWSTR>(&detail::ThunkRigPlanPath), &pinned))
            return false;

        std::memcpy(saved_, candidate + detail::kRvaGotoPlanPathCall, 5);
        detail::liveImage = candidate;
        detail::liveExe = (module == GetModuleHandleW(nullptr));
        if(!detail::PatchCall(candidate + detail::kRvaGotoPlanPathCall, &detail::ThunkRigPlanPath)) {
            detail::liveImage = nullptr;
            detail::liveExe = false;
            return false;
        }
        patched_ = true;
        image_ = candidate;
        return true;
    }

    bool Remove() {
        if(!image_) return true;
        bool ok = true;
        if(patched_) {
            unsigned char *site = image_ + detail::kRvaGotoPlanPathCall;
            DWORD old = 0;
            if(!VirtualProtect(site, 5, PAGE_EXECUTE_READWRITE, &old)) {
                ok = false;
            } else {
                std::memcpy(site, saved_, 5);
                const bool flushed = FlushInstructionCache(GetCurrentProcess(), site, 5) != FALSE;
                DWORD ignored = 0;
                ok = (VirtualProtect(site, 5, old, &ignored) != FALSE) && flushed;
                patched_ = false;
            }
        }
        detail::liveImage = nullptr;
        detail::liveExe = false;
        image_ = nullptr;
        return ok;
    }

    ~Adapter() { Remove(); }
};

inline Adapter adapter;

} } // namespace vrv::rigapproach
#endif
