#pragma once
// Wave 2 / Audit III P1-03: Deterministic per-world object handle & spatial
// candidate index (Phase II).
//
// Threading & Re-entrancy Contract:
// - All reads and lifecycle mutations synchronize through a per-index
//   std::recursive_mutex so simulation callbacks (Update/AddObject/DeleteObject)
//   and presentation readers (Avionics/CombatVisuals/SatelliteRts) never race
//   on shared mutable vectors, and nested queries on the same thread never
//   deadlock or corrupt outer snapshots.
// - CopyHandles() and QuerySpatialCandidates() always populate caller-owned
//   vectors — no unsafe shared mutable snapshot is ever exposed across queries.
//
// Lifecycle Consistency Contract:
// - BZCC invokes DeleteObject(h) BEFORE removing h from GetAllGameObjectHandles
//   (verified by IsAround(h) and GetPosition(h) succeeding inside DeleteObject).
// - BeginDeleteObject(world) increments deleteCallbackDepth and invalidates the
//   world; while deleteCallbackDepth > 0, queries pass directly through to the
//   live SDK without populating caches, and EndDeleteObject(world) invalidates
//   again on exit so a soon-to-be-removed handle can NEVER poison the cache.
// - Synchronously invalidated on BeginTurn, OnObjectAdded, OnObjectDeleted,
//   InvalidateSpatial (mid-turn SetPosition teleports), InitialSetup, Load,
//   PostLoad, and PostRun.
// - Per-world isolated across worlds 0..3 (authoritative world 0 vs prediction
//   worlds 1/2).
// - Zero reinterpret_cast between std::vector specializations: exact BZCC
//   32-bit `int` Handle type enforced via std::is_same static_assert.

#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <mutex>
#include <type_traits>
#include <vector>

namespace vrv { namespace worldindex {

inline constexpr int   kMaxWorlds          = 4;
inline constexpr float kSpatialCellSize    = 128.0f;
inline constexpr int   kSpatialGridBuckets = 1024; // power of two
inline constexpr int   kMaxCellSpanForGrid = 24;   // >24x24 cells -> flat craft scan

struct Stats {
    std::uint64_t hits                      = 0;
    std::uint64_t builds                    = 0;
    std::uint64_t passthroughs              = 0;
    std::uint64_t invalidations             = 0;
    std::uint64_t handlesReturned           = 0;
    // Phase II spatial candidate index metrics
    std::uint64_t spatialBuilds             = 0;
    std::uint64_t spatialHits               = 0;
    std::uint64_t spatialFallbacks          = 0;
    std::uint64_t spatialQueries            = 0;
    std::uint64_t spatialNodesIndexed       = 0;
    std::uint64_t spatialCandidatesReturned = 0;

    void Reset() { *this = {}; }
};

struct SpatialNode {
    int handle       = 0;
    int cellX        = 0;
    int cellZ        = 0;
    int orderIdx     = 0;
    int nextInBucket = -1;
};

struct WorldSlot {
    bool             valid        = false;
    bool             spatialValid = false;
    std::uint64_t    generation   = 0;
    std::vector<int> handles;

    // Phase II uniform spatial hash grid of eligible craft/person handles.
    // Contiguous node storage + fixed bucket heads => zero per-cell allocations.
    std::vector<SpatialNode> spatialNodes;
    std::vector<int>         nonFiniteHandles;
    int                      bucketHead[kSpatialGridBuckets]{};
    bool                     bucketsInitialized = false;

    void ClearSpatial() {
        spatialValid = false;
        spatialNodes.clear();
        nonFiniteHandles.clear();
        for (int i = 0; i < kSpatialGridBuckets; ++i) bucketHead[i] = -1;
        bucketsInitialized = true;
    }
};

struct Index {
    mutable std::recursive_mutex mutex;
    WorldSlot slots[kMaxWorlds]{};
    int       activeWorld         = 0;
    int       deleteCallbackDepth = 0;
    bool      armed               = false;
    Stats     stats{};

    static int CellCoord(float v) {
        return static_cast<int>(std::floor(v / kSpatialCellSize));
    }

    static unsigned CellBucket(int cx, int cz) {
        const std::uint32_t h =
            (static_cast<std::uint32_t>(cx) * 73856093u) ^
            (static_cast<std::uint32_t>(cz) * 19349663u);
        return h & static_cast<unsigned>(kSpatialGridBuckets - 1);
    }

    void Arm(bool enabled) {
        std::lock_guard<std::recursive_mutex> lock(mutex);
        armed = enabled;
        deleteCallbackDepth = 0;
        InvalidateAllLocked();
    }

    void SetActiveWorld(int world) {
        std::lock_guard<std::recursive_mutex> lock(mutex);
        activeWorld = (world >= 0 && world < kMaxWorlds) ? world : -1;
    }

    void InvalidateLocked(int world) {
        if (world >= 0 && world < kMaxWorlds) {
            if (slots[world].valid || slots[world].spatialValid) {
                slots[world].valid = false;
                slots[world].spatialValid = false;
                ++slots[world].generation;
                ++stats.invalidations;
            }
        }
    }

    void InvalidateAllLocked() {
        for (int w = 0; w < kMaxWorlds; ++w) {
            slots[w].valid = false;
            slots[w].spatialValid = false;
            ++slots[w].generation;
        }
        ++stats.invalidations;
    }

    void Invalidate(int world) {
        std::lock_guard<std::recursive_mutex> lock(mutex);
        InvalidateLocked(world);
    }

    void InvalidateSpatial(int world) {
        std::lock_guard<std::recursive_mutex> lock(mutex);
        if (world >= 0 && world < kMaxWorlds && slots[world].spatialValid) {
            slots[world].spatialValid = false;
            ++stats.invalidations;
        }
    }

    void InvalidateAll() {
        std::lock_guard<std::recursive_mutex> lock(mutex);
        InvalidateAllLocked();
    }

    void BeginTurn(int world) {
        std::lock_guard<std::recursive_mutex> lock(mutex);
        activeWorld = (world >= 0 && world < kMaxWorlds) ? world : -1;
        InvalidateLocked(world);
    }

    void OnObjectAdded(int world) {
        std::lock_guard<std::recursive_mutex> lock(mutex);
        InvalidateLocked(world);
    }

    void OnObjectDeleted(int world) {
        std::lock_guard<std::recursive_mutex> lock(mutex);
        InvalidateLocked(world);
    }

    // Pre-removal DeleteObject guard: prevents queries executed inside
    // Mission->DeleteObject from caching the soon-to-be-deleted handle.
    void BeginDeleteObject(int world) {
        std::lock_guard<std::recursive_mutex> lock(mutex);
        ++deleteCallbackDepth;
        InvalidateLocked(world);
    }

    void EndDeleteObject(int world) {
        std::lock_guard<std::recursive_mutex> lock(mutex);
        if (deleteCallbackDepth > 0) --deleteCallbackDepth;
        InvalidateLocked(world);
    }

    // Internal helper: ensure activeWorld handle list is populated under lock.
    template <typename FetchFn>
    bool EnsureHandlesLocked(int world, FetchFn &&fetch) {
        WorldSlot &slot = slots[world];
        if (slot.valid) {
            ++stats.hits;
            stats.handlesReturned += static_cast<std::uint64_t>(slot.handles.size());
            return true;
        }
        size_t count = 0;
        fetch(count, nullptr);
        slot.handles.resize(count);
        if (count > 0) {
            if (!fetch(count, slot.handles.data())) {
                slot.handles.clear();
                slot.valid = false;
                slot.spatialValid = false;
                return false;
            }
            slot.handles.resize(count);
        }
        slot.valid = true;
        slot.spatialValid = false;
        ++slot.generation;
        ++stats.builds;
        stats.handlesReturned += static_cast<std::uint64_t>(slot.handles.size());
        return true;
    }

    // Type-safe handle reader (zero reinterpret_cast).
    // Returns a thread_local snapshot copy when passthrough/deleting, or when
    // armed returns the locked-cached list (prefer CopyHandles for re-entrancy).
    template <typename HandleT, typename FetchFn>
    const std::vector<HandleT> &ReadHandles(FetchFn &&fetch) {
        static_assert(std::is_same<HandleT, int>::value,
                      "BZCC Handle must be exact 32-bit int (no reinterpret_cast)");
        static thread_local std::vector<int> scratch;
        std::lock_guard<std::recursive_mutex> lock(mutex);
        if (!armed || deleteCallbackDepth > 0 || activeWorld < 0 || activeWorld >= kMaxWorlds) {
            ++stats.passthroughs;
            size_t count = 0;
            fetch(count, nullptr);
            scratch.resize(count);
            if (count > 0 && !fetch(count, scratch.data())) {
                scratch.clear();
            } else {
                scratch.resize(count);
            }
            stats.handlesReturned += static_cast<std::uint64_t>(scratch.size());
            return scratch;
        }
        EnsureHandlesLocked(activeWorld, fetch);
        scratch = slots[activeWorld].handles;
        return scratch;
    }

    // Caller-owned re-entrancy-safe & thread-safe snapshot copy.
    template <typename HandleT, typename FetchFn>
    bool CopyHandles(std::vector<HandleT> &out, FetchFn &&fetch) {
        static_assert(std::is_same<HandleT, int>::value,
                      "BZCC Handle must be exact 32-bit int (no reinterpret_cast)");
        std::lock_guard<std::recursive_mutex> lock(mutex);
        if (!armed || deleteCallbackDepth > 0 || activeWorld < 0 || activeWorld >= kMaxWorlds) {
            ++stats.passthroughs;
            size_t count = 0;
            fetch(count, nullptr);
            out.resize(count);
            if (count > 0 && !fetch(count, out.data())) {
                out.clear();
            } else {
                out.resize(count);
            }
            stats.handlesReturned += static_cast<std::uint64_t>(out.size());
            return !out.empty();
        }
        EnsureHandlesLocked(activeWorld, fetch);
        out = slots[activeWorld].handles;
        return !out.empty();
    }

    // Phase II: Spatial candidate lookup for radius queries in 2D XZ.
    // - Builds a per-world uniform grid lazily on first query of a turn over
    //   eligible handles (`isEligible(h)` == true, e.g. IsCraftOrPerson(h)),
    //   storing ALL eligible handles regardless of mutable alive/team state so
    //   mid-turn deaths, snipes, boarding (team 0 -> N), and morphing remain
    //   100% visible when the caller re-checks live predicates on the small
    //   spatial candidate subset.
    // - Populates caller-owned `outCandidates` in exact deterministic ascending
    //   original enumeration order (safe for nested queries & multithreading).
    template <typename HandleT, typename FetchFn, typename EligibleFn, typename PosXZFn>
    bool QuerySpatialCandidates(float centerX, float centerZ, float radius,
                                std::vector<HandleT> &outCandidates,
                                FetchFn &&fetch,
                                EligibleFn &&isEligible,
                                PosXZFn &&getXZ,
                                bool preserveEnumOrder = false) {
        static_assert(std::is_same<HandleT, int>::value,
                      "BZCC Handle must be exact 32-bit int (no reinterpret_cast)");
        outCandidates.clear();
        std::lock_guard<std::recursive_mutex> lock(mutex);
        ++stats.spatialQueries;

        if (!armed || deleteCallbackDepth > 0 || activeWorld < 0 || activeWorld >= kMaxWorlds ||
            !std::isfinite(centerX) || !std::isfinite(centerZ) || !std::isfinite(radius) ||
            radius < 0.0f) {
            ++stats.spatialFallbacks;
            return CopyHandles(outCandidates, fetch);
        }

        WorldSlot &slot = slots[activeWorld];
        if (!EnsureHandlesLocked(activeWorld, fetch)) {
            return false;
        }
        if (slot.handles.empty()) {
            return false;
        }

        if (!slot.spatialValid) {
            slot.ClearSpatial();
            const size_t n = slot.handles.size();
            slot.spatialNodes.reserve(n / 4 + 16);
            // Collect eligible nodes in exact enumeration order first.
            for (size_t i = 0; i < n; ++i) {
                const int h = slot.handles[i];
                if (!isEligible(h)) continue;
                float x = 0.0f, z = 0.0f;
                if (!getXZ(h, x, z) || !std::isfinite(x) || !std::isfinite(z)) {
                    slot.nonFiniteHandles.push_back(h);
                    continue;
                }
                SpatialNode node{};
                node.handle   = h;
                node.cellX    = CellCoord(x);
                node.cellZ    = CellCoord(z);
                node.orderIdx = static_cast<int>(i);
                slot.spatialNodes.push_back(node);
            }
            // Insert in reverse order into bucket heads so traversing any bucket
            // visits handles in exact ascending original enumeration order!
            for (int idx = static_cast<int>(slot.spatialNodes.size()) - 1; idx >= 0; --idx) {
                SpatialNode &node = slot.spatialNodes[static_cast<size_t>(idx)];
                const unsigned b = CellBucket(node.cellX, node.cellZ);
                node.nextInBucket = slot.bucketHead[b];
                slot.bucketHead[b] = idx;
            }
            slot.spatialValid = true;
            ++stats.spatialBuilds;
            stats.spatialNodesIndexed += static_cast<std::uint64_t>(slot.spatialNodes.size());
        } else {
            ++stats.spatialHits;
        }

        // Exact conservative 2D cell box covering [center - radius, center + radius].
        const float pad = radius + 1e-3f;
        const int minCx = CellCoord(centerX - pad);
        const int maxCx = CellCoord(centerX + pad);
        const int minCz = CellCoord(centerZ - pad);
        const int maxCz = CellCoord(centerZ + pad);

        const int spanX = maxCx - minCx + 1;
        const int spanZ = maxCz - minCz + 1;

        if (spanX <= 0 || spanZ <= 0 || spanX > kMaxCellSpanForGrid || spanZ > kMaxCellSpanForGrid) {
            // Very large radius: flat iterate already-filtered eligible craft nodes
            // (already in exact ascending enumeration order!).
            outCandidates.reserve(slot.spatialNodes.size() + slot.nonFiniteHandles.size());
            for (const auto &node : slot.spatialNodes) {
                outCandidates.push_back(node.handle);
            }
            for (int h : slot.nonFiniteHandles) {
                outCandidates.push_back(h);
            }
            stats.spatialCandidatesReturned += static_cast<std::uint64_t>(outCandidates.size());
            return !outCandidates.empty();
        }

        if (!preserveEnumOrder) {
            for (int cz = minCz; cz <= maxCz; ++cz) {
                for (int cx = minCx; cx <= maxCx; ++cx) {
                    int idx = slot.bucketHead[CellBucket(cx, cz)];
                    while (idx >= 0) {
                        const SpatialNode &node = slot.spatialNodes[static_cast<size_t>(idx)];
                        if (node.cellX == cx && node.cellZ == cz) {
                            outCandidates.push_back(node.handle);
                        }
                        idx = node.nextInBucket;
                    }
                }
            }
            for (int h : slot.nonFiniteHandles) {
                outCandidates.push_back(h);
            }
        } else {
            std::vector<int> matchedIdx;
            for (int cz = minCz; cz <= maxCz; ++cz) {
                for (int cx = minCx; cx <= maxCx; ++cx) {
                    int idx = slot.bucketHead[CellBucket(cx, cz)];
                    while (idx >= 0) {
                        const SpatialNode &node = slot.spatialNodes[static_cast<size_t>(idx)];
                        if (node.cellX == cx && node.cellZ == cz) {
                            matchedIdx.push_back(idx);
                        }
                        idx = node.nextInBucket;
                    }
                }
            }
            std::sort(matchedIdx.begin(), matchedIdx.end());
            outCandidates.reserve(matchedIdx.size() + slot.nonFiniteHandles.size());
            for (int idx : matchedIdx) {
                outCandidates.push_back(slot.spatialNodes[static_cast<size_t>(idx)].handle);
            }
            for (int h : slot.nonFiniteHandles) {
                outCandidates.push_back(h);
            }
        }

        stats.spatialCandidatesReturned += static_cast<std::uint64_t>(outCandidates.size());
        return !outCandidates.empty();
    }

    Stats TakeStats() {
        std::lock_guard<std::recursive_mutex> lock(mutex);
        Stats out = stats;
        stats.Reset();
        return out;
    }
};

inline Index &Global() {
    static Index idx;
    return idx;
}

inline void Arm(bool enabled) { Global().Arm(enabled); }
inline void SetActiveWorld(int world) { Global().SetActiveWorld(world); }
inline void BeginTurn(int world) { Global().BeginTurn(world); }
inline void OnObjectAdded(int world) { Global().OnObjectAdded(world); }
inline void OnObjectDeleted(int world) { Global().OnObjectDeleted(world); }
inline void BeginDeleteObject(int world) { Global().BeginDeleteObject(world); }
inline void EndDeleteObject(int world) { Global().EndDeleteObject(world); }
inline void InvalidateSpatial(int world) { Global().InvalidateSpatial(world); }
inline void Invalidate(int world) { Global().Invalidate(world); }
inline void InvalidateAll() { Global().InvalidateAll(); }
inline Stats TakeStats() { return Global().TakeStats(); }

template <typename HandleT, typename FetchFn>
inline const std::vector<HandleT> &ReadHandles(FetchFn &&fetch) {
    return Global().ReadHandles<HandleT>(static_cast<FetchFn &&>(fetch));
}

template <typename HandleT, typename FetchFn>
inline bool CopyHandles(std::vector<HandleT> &out, FetchFn &&fetch) {
    return Global().CopyHandles<HandleT>(out, static_cast<FetchFn &&>(fetch));
}

template <typename HandleT, typename FetchFn, typename EligibleFn, typename PosXZFn>
inline bool QuerySpatialCandidates(float centerX, float centerZ, float radius,
                                   std::vector<HandleT> &outCandidates,
                                   FetchFn &&fetch,
                                   EligibleFn &&isEligible,
                                   PosXZFn &&getXZ,
                                   bool preserveEnumOrder = false) {
    return Global().QuerySpatialCandidates<HandleT>(
        centerX, centerZ, radius, outCandidates,
        static_cast<FetchFn &&>(fetch),
        static_cast<EligibleFn &&>(isEligible),
        static_cast<PosXZFn &&>(getXZ),
        preserveEnumOrder);
}

} } // namespace vrv::worldindex
