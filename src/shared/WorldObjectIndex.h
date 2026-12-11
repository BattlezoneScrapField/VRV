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
// Lifecycle Consistency & Classification Guarantees (Audit IX P0-02):
// - BZCC invokes DeleteObject(h) BEFORE removing h from GetAllGameObjectHandles
//   (verified by IsAround(h) and GetPosition(h) succeeding inside DeleteObject).
// - BeginDeleteObject(world) increments deleteCallbackDepth and invalidates the
//   world; while deleteCallbackDepth > 0, queries pass directly through to the
//   live SDK without populating caches, and EndDeleteObject(world) invalidates
//   again on exit so a soon-to-be-removed handle can NEVER poison the cache.
// - Complete native AddObject/DeleteObject callback coverage for every entry in
//   GetAllGameObjectHandles is not proven in engine docs, GetAllGameObjectHandles
//   with a null buffer is documented as an allocation hint rather than an exact
//   equality proof, and class predicates (e.g. GetMaxHealth > 0) can change
//   without object count changing. Therefore EVERY authoritative turn boundary
//   (BeginTurn / BeginTurnStable) conservatively invalidates membership,
//   classification, and spatial grids for that world.
// - Within a single turn, membership and named-lane classification are built
//   once and reused across queries, synchronously invalidated on OnObjectAdded,
//   BeginDeleteObject/EndDeleteObject, InvalidateSpatial (positions only),
//   InvalidateClassification (classification + spatial), InitialSetup, Load,
//   PostLoad, and PostRun.
// - SpatialClass::CraftOrPerson and SpatialClass::MendableNonPerson maintain
//   isolated per-turn lanes. SpatialClass::Custom never shares cached
//   classification or spatial indices across calls within the same turn (it
//   reuses only the current turn's handle snapshot).
// - Per-world isolated across worlds 0..3 (authoritative world 0 vs prediction
//   worlds 1/2).
// - Zero reinterpret_cast between std::vector specializations: exact BZCC
//   32-bit `int` Handle type enforced via std::is_same static_assert.

#include <algorithm>
#include <atomic>
#include <chrono>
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
inline constexpr int   kMaxStableTurns     = 20;   // bounded full-membership verify cadence (1.0 s at 20 TPS)

// Phase III: explicit classification lanes so different callers' eligibility
// predicates (e.g. ObjectScan CraftOrPerson vs CombatVisuals MendableNonPerson)
// never poison each other's cached classification or spatial grid. The
// Building lane lets the AI target pickers rank structures without an O(N)
// rescan on every query.
enum class SpatialClass : std::uint8_t {
    CraftOrPerson     = 0,
    MendableNonPerson = 1,
    Building          = 2,
    Custom            = 3,
    Count             = 4
};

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
    // Phase III separated membership / classification / spatial timing metrics
    std::uint64_t membershipReuses          = 0;
    std::uint64_t membershipCountDrifts     = 0;
    std::uint64_t classificationHits        = 0;
    std::uint64_t classificationBuilds      = 0;
    std::uint64_t membershipBuildUs         = 0;
    std::uint64_t spatialBuildUs            = 0;
    std::uint64_t spatialQueryUs            = 0;

    void Reset() { *this = {}; }
};

struct SpatialNode {
    int handle       = 0;
    int cellX        = 0;
    int cellZ        = 0;
    int orderIdx     = 0;
    int nextInBucket = -1;
};

struct EligibleEntry {
    int handle   = 0;
    int orderIdx = 0;
};

struct SpatialLane {
    // Classification cache tied to (membershipRevision, classificationRevision)
    std::uint64_t              classifiedMembershipRev = 0;
    std::uint64_t              classifiedClassRev      = 0;
    std::vector<EligibleEntry> eligible;

    // Spatial position grid tied to per-turn positions
    bool                     spatialValid = false;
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

    void ClearClassification() {
        classifiedMembershipRev = 0;
        classifiedClassRev = 0;
        eligible.clear();
        spatialValid = false;
    }
};

struct WorldSlot {
    int              ownerWorld             = -1;
    bool             valid                  = false; // object membership valid
    std::uint64_t    generation             = 0;
    std::uint64_t    membershipRevision     = 1;
    std::uint64_t    classificationRevision = 1;
    int              turnsSinceFullVerify   = 0;
    std::vector<int> handles;
    std::vector<int> scratchIdx; // reusable sort buffer for preserveEnumOrder queries

    SpatialLane lanes[static_cast<size_t>(SpatialClass::Count)]{};

    bool AnySpatialValid() const {
        for (const auto &lane : lanes) if (lane.spatialValid) return true;
        return false;
    }

    void InvalidateSpatialOnly() {
        for (auto &lane : lanes) lane.spatialValid = false;
    }

    void InvalidateClassificationOnly() {
        ++classificationRevision;
        for (auto &lane : lanes) lane.ClearClassification();
    }

    void InvalidateAllLanes() {
        valid = false;
        turnsSinceFullVerify = 0;
        ++generation;
        ++membershipRevision;
        ++classificationRevision;
        for (auto &lane : lanes) lane.ClearClassification();
    }
};

struct Index {
    mutable std::recursive_mutex mutex;
    WorldSlot slots[kMaxWorlds]{};
    int       activeWorld         = 0;
    int       deleteCallbackDepth = 0;
    bool      armed               = false;
    Stats     stats{};

    Index() {
        for (int w = 0; w < kMaxWorlds; ++w) slots[w].ownerWorld = w;
    }

    static std::uint64_t NowUs() {
        return static_cast<std::uint64_t>(std::chrono::duration_cast<std::chrono::microseconds>(
            std::chrono::steady_clock::now().time_since_epoch()).count());
    }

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
            if (slots[world].valid || slots[world].AnySpatialValid()) {
                slots[world].InvalidateAllLanes();
                ++stats.invalidations;
            }
        }
    }

    void InvalidateAllLocked() {
        for (int w = 0; w < kMaxWorlds; ++w) {
            slots[w].InvalidateAllLanes();
        }
        ++stats.invalidations;
    }

    void Invalidate(int world) {
        std::lock_guard<std::recursive_mutex> lock(mutex);
        InvalidateLocked(world);
    }

    void InvalidateSpatial(int world) {
        std::lock_guard<std::recursive_mutex> lock(mutex);
        if (world >= 0 && world < kMaxWorlds && slots[world].AnySpatialValid()) {
            slots[world].InvalidateSpatialOnly();
            ++stats.invalidations;
        }
    }

    void InvalidateClassification(int world) {
        std::lock_guard<std::recursive_mutex> lock(mutex);
        if (world >= 0 && world < kMaxWorlds) {
            slots[world].InvalidateClassificationOnly();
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

    // Audit IX P0-02: Equal liveHandleCount does not prove equal handle
    // membership, identical enumeration order, or unchanged class eligibility
    // across turns. Retain conservative authoritative refresh on every turn
    // boundary rather than preserving unverified cross-turn state.
    void BeginTurnStable(int world, size_t /*liveHandleCount*/) {
        BeginTurn(world);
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
        const auto t0 = NowUs();
        size_t count = 0;
        fetch(count, nullptr);
        slot.handles.resize(count);
        if (count > 0) {
            if (!fetch(count, slot.handles.data())) {
                slot.handles.clear();
                slot.InvalidateAllLanes();
                return false;
            }
            slot.handles.resize(count);
        }
        slot.valid = true;
        slot.turnsSinceFullVerify = 0;
        slot.InvalidateSpatialOnly();
        ++slot.generation;
        ++slot.membershipRevision;
        ++stats.builds;
        stats.membershipBuildUs += NowUs() - t0;
        stats.handlesReturned += static_cast<std::uint64_t>(slot.handles.size());
        return true;
    }

    // Type-safe handle reader (zero reinterpret_cast).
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

    // Phase III: Separated Membership -> Per-Class Classification -> Spatial Grid lookup.
    template <typename HandleT, typename FetchFn, typename EligibleFn, typename PosXZFn>
    bool QuerySpatialCandidates(float centerX, float centerZ, float radius,
                                std::vector<HandleT> &outCandidates,
                                FetchFn &&fetch,
                                EligibleFn &&isEligible,
                                PosXZFn &&getXZ,
                                bool preserveEnumOrder = false,
                                SpatialClass spatialClass = SpatialClass::CraftOrPerson) {
        static_assert(std::is_same<HandleT, int>::value,
                      "BZCC Handle must be exact 32-bit int (no reinterpret_cast)");
        outCandidates.clear();
        std::lock_guard<std::recursive_mutex> lock(mutex);
        ++stats.spatialQueries;
        const auto qT0 = NowUs();

        const size_t laneIdx = static_cast<size_t>(spatialClass) < static_cast<size_t>(SpatialClass::Count)
            ? static_cast<size_t>(spatialClass) : 0u;

        if (!armed || deleteCallbackDepth > 0 || activeWorld < 0 || activeWorld >= kMaxWorlds ||
            !std::isfinite(centerX) || !std::isfinite(centerZ) || !std::isfinite(radius) ||
            radius < 0.0f) {
            ++stats.spatialFallbacks;
            const bool res = CopyHandles(outCandidates, fetch);
            stats.spatialQueryUs += NowUs() - qT0;
            return res;
        }

        WorldSlot &slot = slots[activeWorld];
        if (!EnsureHandlesLocked(activeWorld, fetch)) {
            stats.spatialQueryUs += NowUs() - qT0;
            return false;
        }
        if (slot.handles.empty()) {
            stats.spatialQueryUs += NowUs() - qT0;
            return false;
        }

        SpatialLane &lane = slot.lanes[laneIdx];
        // Audit IX P0-02: Custom lane must NEVER share a previously-built
        // classification or spatial index with another caller in the same turn,
        // because callers may supply arbitrary incompatible predicates.
        const bool isCustom = (spatialClass == SpatialClass::Custom);
        const bool classCached = !isCustom &&
            (lane.classifiedMembershipRev == slot.membershipRevision) &&
            (lane.classifiedClassRev == slot.classificationRevision);

        if (isCustom || !lane.spatialValid) {
            const auto sbT0 = NowUs();
            lane.ClearSpatial();
            if (!classCached) {
                lane.eligible.clear();
                const size_t n = slot.handles.size();
                lane.eligible.reserve(n / 4 + 16);
                for (size_t i = 0; i < n; ++i) {
                    const int h = slot.handles[i];
                    if (!isEligible(h)) continue;
                    lane.eligible.push_back(EligibleEntry{ h, static_cast<int>(i) });
                }
                lane.classifiedMembershipRev = isCustom ? 0 : slot.membershipRevision;
                lane.classifiedClassRev = isCustom ? 0 : slot.classificationRevision;
                ++stats.classificationBuilds;
            } else {
                ++stats.classificationHits;
            }
            lane.spatialNodes.reserve(lane.eligible.size());
            for (const auto &entry : lane.eligible) {
                float x = 0.0f, z = 0.0f;
                if (!getXZ(entry.handle, x, z) || !std::isfinite(x) || !std::isfinite(z)) {
                    lane.nonFiniteHandles.push_back(entry.handle);
                    continue;
                }
                SpatialNode node{};
                node.handle   = entry.handle;
                node.cellX    = CellCoord(x);
                node.cellZ    = CellCoord(z);
                node.orderIdx = entry.orderIdx;
                lane.spatialNodes.push_back(node);
            }
            // Insert in reverse order into bucket heads so traversing any bucket
            // visits handles in exact ascending original enumeration order!
            for (int idx = static_cast<int>(lane.spatialNodes.size()) - 1; idx >= 0; --idx) {
                SpatialNode &node = lane.spatialNodes[static_cast<size_t>(idx)];
                const unsigned b = CellBucket(node.cellX, node.cellZ);
                node.nextInBucket = lane.bucketHead[b];
                lane.bucketHead[b] = idx;
            }
            lane.spatialValid = !isCustom;
            ++stats.spatialBuilds;
            stats.spatialBuildUs += NowUs() - sbT0;
            stats.spatialNodesIndexed += static_cast<std::uint64_t>(lane.spatialNodes.size());
        } else {
            ++stats.spatialHits;
        }

        const float pad = radius + 1e-3f;
        const int minCx = CellCoord(centerX - pad);
        const int maxCx = CellCoord(centerX + pad);
        const int minCz = CellCoord(centerZ - pad);
        const int maxCz = CellCoord(centerZ + pad);

        const int spanX = maxCx - minCx + 1;
        const int spanZ = maxCz - minCz + 1;

        if (spanX <= 0 || spanZ <= 0 || spanX > kMaxCellSpanForGrid || spanZ > kMaxCellSpanForGrid) {
            outCandidates.reserve(lane.spatialNodes.size() + lane.nonFiniteHandles.size());
            for (const auto &node : lane.spatialNodes) {
                outCandidates.push_back(node.handle);
            }
            for (int h : lane.nonFiniteHandles) {
                outCandidates.push_back(h);
            }
            stats.spatialCandidatesReturned += static_cast<std::uint64_t>(outCandidates.size());
            stats.spatialQueryUs += NowUs() - qT0;
            return !outCandidates.empty();
        }

        if (!preserveEnumOrder) {
            for (int cz = minCz; cz <= maxCz; ++cz) {
                for (int cx = minCx; cx <= maxCx; ++cx) {
                    int idx = lane.bucketHead[CellBucket(cx, cz)];
                    while (idx >= 0) {
                        const SpatialNode &node = lane.spatialNodes[static_cast<size_t>(idx)];
                        if (node.cellX == cx && node.cellZ == cz) {
                            outCandidates.push_back(node.handle);
                        }
                        idx = node.nextInBucket;
                    }
                }
            }
            for (int h : lane.nonFiniteHandles) {
                outCandidates.push_back(h);
            }
        } else {
            slot.scratchIdx.clear();
            for (int cz = minCz; cz <= maxCz; ++cz) {
                for (int cx = minCx; cx <= maxCx; ++cx) {
                    int idx = lane.bucketHead[CellBucket(cx, cz)];
                    while (idx >= 0) {
                        const SpatialNode &node = lane.spatialNodes[static_cast<size_t>(idx)];
                        if (node.cellX == cx && node.cellZ == cz) {
                            slot.scratchIdx.push_back(idx);
                        }
                        idx = node.nextInBucket;
                    }
                }
            }
            std::sort(slot.scratchIdx.begin(), slot.scratchIdx.end());
            outCandidates.reserve(slot.scratchIdx.size() + lane.nonFiniteHandles.size());
            for (int idx : slot.scratchIdx) {
                outCandidates.push_back(lane.spatialNodes[static_cast<size_t>(idx)].handle);
            }
            for (int h : lane.nonFiniteHandles) {
                outCandidates.push_back(h);
            }
        }

        stats.spatialCandidatesReturned += static_cast<std::uint64_t>(outCandidates.size());
        stats.spatialQueryUs += NowUs() - qT0;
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
inline void BeginTurnStable(int world, size_t liveHandleCount) { Global().BeginTurnStable(world, liveHandleCount); }
inline void OnObjectAdded(int world) { Global().OnObjectAdded(world); }
inline void OnObjectDeleted(int world) { Global().OnObjectDeleted(world); }
inline void BeginDeleteObject(int world) { Global().BeginDeleteObject(world); }
inline void EndDeleteObject(int world) { Global().EndDeleteObject(world); }
inline void InvalidateSpatial(int world) { Global().InvalidateSpatial(world); }
inline void InvalidateClassification(int world) { Global().InvalidateClassification(world); }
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
                                   bool preserveEnumOrder = false,
                                   SpatialClass spatialClass = SpatialClass::CraftOrPerson) {
    return Global().QuerySpatialCandidates<HandleT>(
        centerX, centerZ, radius, outCandidates,
        static_cast<FetchFn &&>(fetch),
        static_cast<EligibleFn &&>(isEligible),
        static_cast<PosXZFn &&>(getXZ),
        preserveEnumOrder,
        spatialClass);
}

} } // namespace vrv::worldindex
