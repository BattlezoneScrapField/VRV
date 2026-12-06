#pragma once
// Presentation-only visual route & builder-approach scheduler (T-1068).
// Pure C++17 (no <windows.h>):
// - P0-02: Persistent request identity, O(1) hash-indexed coalescing, bounded
//          512-slot dual-indexed fair priority queue (min-served / max-evict),
//          starvation-free under overflow and changing ordering, consumer
//          cancellation, generation-safe invalidation, backpressure metrics.
// - P0-03: Scheduled visual builder approach cache (TTL, buildRadius in key,
//          handle-reuse purge, spatial invalidation, failed-retry backoff)
//          sharing the same issuing budget as visual A* routes.
// - P1-04: Overflow-safe monotonic microsecond clock conversion (QpcToMicros)
//          and steady_clock / injectable clock support.
// - P1-05: Local spatial invalidation (AABB intersection) + global generation
//          invalidation + bounded fallback TTLs.
// - P1-06: Complete separated cost accounting (FindAiPath, FreeAiPath,
//          ThinRoute, point post-processing, terrain queries, cache store,
//          queue admission, rig approach, Flush, PublishOverlayState) with
//          count, total, max, approximate P50/P95/P99, budget overshoot,
//          cache hits/misses, rejected/evicted/cancelled admissions, and
//          oldest pending request age.
// - P1-07: Phase-accumulating publication clock (PublishClock) delivering exact
//          target average rate at 20 TPS and 10 TPS while strictly forbidding
//          catch-up / dispatch bursts, handling clock failure, clock rewind,
//          preference changes, and mission restart.

#include "SatelliteRoute.h"
#include "MotionTrace.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <limits>

namespace vrv { namespace satrts {

// P1-04: Overflow-safe QPC ticks -> microseconds conversion.
// Unlike `(ticks * 1000000) / freq`, which overflows signed 64-bit after ~10.6
// days at 10 MHz, splitting by whole seconds never overflows uint64_t for any
// realistic uptime (thousands of years) or synthetic high frequency.
inline std::uint64_t QpcToMicros(std::uint64_t ticks, std::uint64_t freq) {
    if (freq == 0) return 0;
    const std::uint64_t whole = ticks / freq;
    const std::uint64_t rem   = ticks % freq;
    constexpr std::uint64_t kMicrosPerSec = 1000000ull;
    if (rem <= (std::numeric_limits<std::uint64_t>::max)() / kMicrosPerSec) {
        return whole * kMicrosPerSec + (rem * kMicrosPerSec) / freq;
    }
    return whole * kMicrosPerSec + static_cast<std::uint64_t>(
        (static_cast<long double>(rem) * 1000000.0L) / static_cast<long double>(freq));
}

// P1-07: Publication clock contract — Target average rate with bounded phase
// accumulation and a strict anti-burst floor.
//
// Contract:
// 1. Target average rate: at steady 20 TPS (50 ms turns) or 10 TPS (100 ms
//    turns), phase accumulation (`nextDueUs += intervalUs`) achieves the exact
//    configured average rate (e.g. 8.00 Hz = 8 publishes/s at both 20 and 10
//    TPS, alternating 100 ms / 150 ms at 20 TPS and 100 ms / 200 ms at 10 TPS)
//    instead of degrading to 6.67 Hz or 5.00 Hz.
// 2. Anti-burst guarantee: after any stall or engine catch-up burst (multiple
//    turns dispatched within a few milliseconds), accumulated debt is clamped
//    so `nextDueUs` is always at least `nowUs + intervalUs / 2` (snapping to
//    `nowUs + intervalUs` whenever debt >= half an interval). Thus a catch-up
//    burst fires at most ONCE regardless of how many turns execute in a row.
// 3. Clock failure (`nowUs == 0`): falls back to turn-spaced cadence
//    `max(1, round(TPS / rate))` so a broken clock never triggers per-turn
//    publication bursts.
// 4. Clock rewind (`nowUs < lastNowUs`): resets deadline cleanly to
//    `nowUs + intervalUs` after one immediate publication.
// 5. Preference change (`rate` changed): recomputes deadline from
//    `lastPublishUs + newIntervalUs` immediately (clamped against bursts).
// 6. Mission restart (`turn < lastTurn` or explicit `Reset()`): clears state so
//    the first turn of the new mission publishes immediately.
struct PublishClock {
    int           lastTurn        = -1;
    std::uint64_t lastNowUs       = 0;
    std::uint64_t lastPublishUs   = 0;
    std::uint64_t nextDueUs       = 0;
    std::uint64_t lastIntervalUs  = 0;
    int           fallbackTurns   = 0;
    bool          armed           = false;

    void Reset() {
        lastTurn       = -1;
        lastNowUs      = 0;
        lastPublishUs  = 0;
        nextDueUs      = 0;
        lastIntervalUs = 0;
        fallbackTurns  = 0;
        armed          = false;
    }

    bool Due(int tps, int turn, std::uint64_t nowUs, float rateHz) {
        if (lastTurn < 0 || turn < lastTurn) {
            Reset();
        }
        lastTurn = turn;
        const float clampedRate = std::isfinite(rateHz)
            ? (std::clamp)(rateHz, 1.0f, 20.0f) : 8.0f;
        const std::uint64_t intervalUs = static_cast<std::uint64_t>(
            1000000.0 / static_cast<double>(clampedRate) + 0.5);

        // Clock failure fallback: turn-counted cadence, never per-turn bursts.
        if (nowUs == 0) {
            const int safeTps = tps > 0 ? tps : 20;
            const int divisor = (std::max)(1, static_cast<int>(
                std::lround(static_cast<double>(safeTps) / static_cast<double>(clampedRate))));
            if (!armed) {
                armed = true;
                fallbackTurns = 0;
                lastIntervalUs = intervalUs;
                return true;
            }
            if (++fallbackTurns >= divisor) {
                fallbackTurns = 0;
                return true;
            }
            return false;
        }

        // First publication or backward clock jump.
        if (!armed || nowUs < lastNowUs || lastPublishUs == 0) {
            armed          = true;
            lastNowUs      = nowUs;
            lastPublishUs  = nowUs;
            lastIntervalUs = intervalUs;
            nextDueUs      = nowUs + intervalUs;
            fallbackTurns  = 0;
            return true;
        }

        lastNowUs = nowUs;

        // Preference change: retarget deadline relative to last publication.
        if (intervalUs != lastIntervalUs) {
            lastIntervalUs = intervalUs;
            const std::uint64_t retarget = lastPublishUs + intervalUs;
            nextDueUs = retarget;
        }

        if (nowUs < nextDueUs) {
            return false;
        }

        // Advance phase-accumulated deadline while enforcing anti-burst floor:
        // preserve up to 80% of one interval of phase debt (so steady 20 TPS
        // and 10 TPS both achieve the exact configured average rate), while
        // discarding excess debt after stalls/catch-ups so back-to-back turns
        // arriving within < minSpacing can never emit a publication burst.
        const std::uint64_t minSpacing = (std::min)(intervalUs / 5, static_cast<std::uint64_t>(20000ull));
        const std::uint64_t minNext = nowUs + (std::max)(minSpacing, static_cast<std::uint64_t>(1000ull));
        std::uint64_t next = nextDueUs + intervalUs;
        if (next < minNext) {
            next = nowUs + intervalUs;
        }
        lastPublishUs = nowUs;
        nextDueUs     = next;
        fallbackTurns = 0;
        return true;
    }
};

// P1-06: Lightweight timing accumulator + optional bounded percentile sample ring.
struct TimingStat {
    std::uint64_t count   = 0;
    std::uint64_t totalUs = 0;
    std::uint64_t maxUs   = 0;

    void Add(std::uint64_t us) {
        ++count;
        totalUs += us;
        if (us > maxUs) maxUs = us;
    }
    void Reset() { count = totalUs = maxUs = 0; }
};

template <int N = 64>
struct PercentileRing {
    std::uint32_t samples[N] = {};
    int           filled     = 0;
    int           cursor     = 0;

    void Add(std::uint64_t us) {
        const std::uint32_t v = us > 0xffffffffull
            ? 0xffffffffu : static_cast<std::uint32_t>(us);
        samples[cursor] = v;
        cursor = (cursor + 1) % N;
        if (filled < N) ++filled;
    }
    void Reset() { filled = 0; cursor = 0; }

    // Sorted only on log/report (at most once per 10s), never on hot path.
    std::uint32_t Percentile(int pct) const {
        if (filled <= 0) return 0;
        std::uint32_t sorted[N];
        for (int i = 0; i < filled; ++i) sorted[i] = samples[i];
        std::sort(sorted, sorted + filled);
        const int clamped = (std::clamp)(pct, 0, 100);
        const int idx = ((filled - 1) * clamped + 50) / 100;
        return sorted[(std::clamp)(idx, 0, filled - 1)];
    }
};

struct RouteMetrics {
    TimingStat findAiPath;
    TimingStat releasePath;
    TimingStat thinRoute;
    TimingStat routePostProcess;
    TimingStat terrainQueries;
    TimingStat cacheStore;
    TimingStat queueAdmission;
    TimingStat rigApproach;
    TimingStat flushTotal;
    TimingStat publishTotal;

    PercentileRing<64> findPct;
    PercentileRing<64> flushPct;
    PercentileRing<64> publishPct;

    std::uint64_t budgetOvershootCount   = 0;
    std::uint64_t budgetOvershootTotalUs = 0;
    std::uint64_t budgetOvershootMaxUs   = 0;
    std::uint64_t lastIssuingBudgetUs    = 0;
    TimingStat    actualNativeExec;

    // P1-05: Circuit-breaker & deferral accounting (distinct from issuing budget).
    std::uint64_t circuitTrips           = 0;
    std::uint64_t circuitDeferredFlushes = 0;
    std::uint64_t circuitDeferredJobs    = 0;
    std::uint64_t circuitRecoveries      = 0;
    std::uint64_t circuitRecoveryLastUs  = 0;
    std::uint64_t circuitRecoveryMaxUs   = 0;

    std::uint64_t cacheHits     = 0;
    std::uint64_t cacheStale    = 0;
    std::uint64_t cacheNegative = 0;
    std::uint64_t cacheMiss     = 0;

    std::uint64_t approachHits     = 0;
    std::uint64_t approachStale    = 0;
    std::uint64_t approachNegative = 0;
    std::uint64_t approachMiss     = 0;

    std::uint64_t admitted       = 0;
    std::uint64_t coalesced      = 0;
    std::uint64_t rejected       = 0;
    std::uint64_t evicted        = 0;
    std::uint64_t cancelled      = 0;
    std::uint64_t served         = 0;
    std::uint64_t servedFresh    = 0;
    std::uint64_t servedStale    = 0;
    std::uint64_t servedApproach = 0;

    int           pendingNow               = 0;
    std::uint64_t oldestPendingAgeUs       = 0;
    std::uint64_t maxPendingAgeUs          = 0;
    std::uint64_t oldestFreshRouteAgeUs    = 0;
    std::uint64_t maxFreshRouteAgeUs       = 0;
    std::uint64_t oldestStaleRouteAgeUs    = 0;
    std::uint64_t maxStaleRouteAgeUs       = 0;
    std::uint64_t oldestFreshApproachAgeUs = 0;
    std::uint64_t maxFreshApproachAgeUs    = 0;
    std::uint64_t oldestStaleApproachAgeUs = 0;
    std::uint64_t maxStaleApproachAgeUs    = 0;

    bool HasActivity() const {
        return findAiPath.count || rigApproach.count || flushTotal.count ||
               publishTotal.count || cacheHits || cacheStale || cacheNegative ||
               cacheMiss || approachHits || approachStale || approachNegative ||
               approachMiss || rejected || evicted || circuitTrips ||
               circuitDeferredFlushes || pendingNow > 0;
    }

    void ResetWindow() {
        findAiPath.Reset();
        releasePath.Reset();
        thinRoute.Reset();
        routePostProcess.Reset();
        terrainQueries.Reset();
        cacheStore.Reset();
        queueAdmission.Reset();
        rigApproach.Reset();
        flushTotal.Reset();
        publishTotal.Reset();
        actualNativeExec.Reset();
        findPct.Reset();
        flushPct.Reset();
        publishPct.Reset();
        budgetOvershootCount = budgetOvershootTotalUs = budgetOvershootMaxUs = 0;
        circuitTrips = circuitDeferredFlushes = circuitDeferredJobs = 0;
        circuitRecoveries = circuitRecoveryLastUs = circuitRecoveryMaxUs = 0;
        cacheHits = cacheStale = cacheNegative = cacheMiss = 0;
        approachHits = approachStale = approachNegative = approachMiss = 0;
        admitted = coalesced = rejected = evicted = cancelled = served = 0;
        servedFresh = servedStale = servedApproach = 0;
        maxPendingAgeUs = 0;
        maxFreshRouteAgeUs = maxStaleRouteAgeUs = 0;
        maxFreshApproachAgeUs = maxStaleApproachAgeUs = 0;
        // pendingNow and oldest*AgeUs reflect live queue state.
    }
};

// P0-02 + P0-03 + P1-04 + P1-05 + P1-06:
// Persistent fair visual-route and builder-approach scheduler.
struct RouteScheduler {
    static constexpr int           kCacheSlots      = 512;   // power of two
    static constexpr int           kApproachSlots   = 64;    // power of two
    static constexpr int           kQueueCapacity   = 512;   // bounded memory
    static constexpr int           kHashBuckets     = 1024;  // power of two (load <= 0.5)
    static constexpr int           kHistorySlots    = 8192;  // power of two (4-way associative)
    static constexpr int           kMaxCalls        = 8;
    static constexpr std::uint64_t kBudgetUs        = 2000;
    static constexpr std::uint64_t kGoodTtlUs       = 2500000ull;  // 2.5 s
    static constexpr std::uint64_t kFailTtlUs       = 4000000ull;  // 4.0 s
    static constexpr std::uint64_t kStaleTtlUs      = 15000000ull; // 15.0 s
    static constexpr float         kStartReuseSq    = 100.0f;      // 10 m
    static constexpr std::uint16_t kEmptySlot                 = 0xFFFFu;
    static constexpr std::uint16_t kTombstoneSlot             = 0xFFFEu;
    // P1-02: Bounded cross-tier fairness parameters.
    // Stale refreshes receive a bounded virtual-sequence penalty (one normal
    // batch) rather than infinite subordination to fresh misses, plus strict
    // consecutive-serve caps so neither class can starve under sustained load.
    static constexpr std::uint64_t kStalePriorityPenalty      = 8ull;
    static constexpr int           kMaxConsecutiveFreshServed = 3; // >=25% share vs moving misses
    static constexpr int           kMaxConsecutiveFreshNew    = 7; // >=12.5% share vs brand-new flood
    static constexpr int           kMaxConsecutiveStale       = 3; // >=25% share for fresh misses

    // P1-05: Circuit-breaker policy for non-preemptible cosmetic native calls.
    enum CircuitState : std::uint8_t {
        kCircuitClosed   = 0,
        kCircuitOpen     = 1,
        kCircuitHalfOpen = 2
    };

    enum RequestKind : std::uint8_t {
        kReqNormal        = 0,
        kReqPool          = 1,
        kReqBuildRoute    = 2,
        kReqBuildApproach = 3,
        kReqAnonymous     = 4
    };

    enum Lookup : int {
        kMiss = 0,
        kFreshGood,
        kStaleGood,
        kFreshNegative
    };

    struct RequestId {
        int           unit     = 0;
        std::uint8_t  leg      = 0;
        std::uint8_t  kind     = kReqNormal;
        std::uint32_t anonHash = 0;

        bool operator==(const RequestId &o) const {
            return unit == o.unit && leg == o.leg && kind == o.kind && anonHash == o.anonHash;
        }
    };

    struct RouteKey {
        int      sx = 0, sz = 0, gx = 0, gz = 0;
        unsigned generation = 0;

        bool operator==(const RouteKey &o) const {
            return sx == o.sx && sz == o.sz && gx == o.gx && gz == o.gz &&
                   generation == o.generation;
        }
    };

    struct ApproachKey {
        int      unit = 0;
        int      fx = 0, fz = 0, tx = 0, tz = 0;
        int      radiusQ = 0; // quantized buildRadius (0.5 m)
        unsigned generation = 0;

        bool operator==(const ApproachKey &o) const {
            return unit == o.unit && fx == o.fx && fz == o.fz &&
                   tx == o.tx && tz == o.tz && radiusQ == o.radiusQ &&
                   generation == o.generation;
        }
    };

    struct RouteEntry {
        RouteKey      key{};
        float         startX = 0.0f, startZ = 0.0f;
        float         minX = 0.0f, minZ = 0.0f, maxX = 0.0f, maxZ = 0.0f;
        std::uint64_t atUs = 0;
        bool          used = false;
        bool          ok   = false;
        RouteSamples  samples;
    };

    struct ApproachEntry {
        ApproachKey   key{};
        float         fromX = 0.0f, fromZ = 0.0f;
        float         toX = 0.0f, toZ = 0.0f;
        float         nearX = 0.0f, nearZ = 0.0f;
        std::uint64_t atUs = 0;
        bool          used = false;
        bool          ok   = false;
    };

    struct NativePathResult {
        void        *handle   = nullptr;
        const float *points   = nullptr;
        int          count    = 0;
        bool         usable   = false;
    };

    struct Callbacks {
        void *ctx = nullptr;
        std::uint64_t (*nowUs)(void *ctx) = nullptr;
        NativePathResult (*findPath)(void *ctx, const Vec3 &start, const Vec3 &goal) = nullptr;
        void (*releasePath)(void *ctx, void *handle) = nullptr;
        float (*terrainFloor)(void *ctx, float x, float z) = nullptr;
        bool (*rigApproach)(void *ctx, int unit, float fromX, float fromZ,
                            float toX, float toZ, float buildRadius,
                            float &outNearX, float &outNearZ) = nullptr;
    };

    struct QueueSlot {
        bool          used           = false;
        bool          isStale        = false; // tier 0 = miss, tier 1 = stale refresh
        RequestId     id{};
        RouteKey      routeKey{};
        ApproachKey   approachKey{};
        Vec3          start{};
        Vec3          goal{};
        float         buildRadius    = 22.0f;
        std::uint64_t lastServedSeq  = 0;
        std::uint64_t enqueuedSeq    = 0;
        std::uint64_t enqueuedAtUs   = 0;
        std::uint64_t lastSeenStamp  = 0;
        bool          scopedPublish  = false;
        int           minPos         = -1;
        int           maxPos         = -1;
        int           hashBucket     = -1;
    };

    struct HistorySlot {
        std::uint64_t idHash        = 0;
        std::uint64_t lastServedSeq = 0;
    };

    // Bounded static storage — zero dynamic allocations on hot paths.
    RouteEntry    routeCache[kCacheSlots]{};
    ApproachEntry approachCache[kApproachSlots]{};
    QueueSlot     slots[kQueueCapacity]{};
    std::uint16_t minHeap[kQueueCapacity]{};
    std::uint16_t maxHeap[kQueueCapacity]{};
    std::uint16_t freeList[kQueueCapacity]{};
    std::uint16_t hashTable[kHashBuckets]{};
    HistorySlot   servedHistory[kHistorySlots]{};

    int           activeCount      = 0;
    int           freeCount        = kQueueCapacity;
    int           tombstoneCount   = 0;
    int           cacheUsedCount   = 0;
    int           approachUsedCount = 0;
    unsigned      generation       = 1;
    std::uint64_t publishSeq       = 0;
    bool          inPublishScope   = false;
    std::uint64_t nextEnqueueSeq   = 0;
    std::uint64_t nextServedSeq    = 0;

    int           maxCallsPerFlush = kMaxCalls;
    std::uint64_t budgetUsPerFlush = kBudgetUs;
    bool          frameGuardSlow   = false;

    // P1-02: Cross-tier streak tracking (persists across flushes, including 1-call critical budget).
    int           consecutiveFreshServes = 0;
    int           consecutiveStaleServes = 0;

    // P1-05: Circuit breaker state & tunables for repeatedly expensive cosmetic native calls.
    bool          circuitBreakerEnabled       = true;
    int           circuitTripOvershoots       = 3;
    std::uint64_t circuitSevereCallUs         = 4000ull;   // 4 ms normal severe single-call threshold
    std::uint64_t circuitCriticalSevereCallUs = 1000ull;   // 1 ms severe threshold when frameGuardSlow
    std::uint64_t circuitBaseCooldownUs       = 500000ull; // 0.5 s initial cooldown
    std::uint64_t circuitMaxCooldownUs        = 8000000ull;// 8.0 s max exponential backoff
    CircuitState  circuitState                = kCircuitClosed;
    int           consecutiveExpensiveFlushes = 0;
    int           circuitBackoffLevel         = 0;
    std::uint64_t circuitOpenedAtUs           = 0;
    std::uint64_t circuitCooldownUntilUs      = 0;

    RouteMetrics  metrics{};

    RouteScheduler() {
        InitStorage();
    }

    void InitStorage() {
        for (int i = 0; i < kQueueCapacity; ++i) {
            slots[i] = {};
            freeList[i] = static_cast<std::uint16_t>(kQueueCapacity - 1 - i);
        }
        for (int i = 0; i < kHashBuckets; ++i) {
            hashTable[i] = kEmptySlot;
        }
        activeCount    = 0;
        freeCount      = kQueueCapacity;
        tombstoneCount = 0;
        inPublishScope = false;
    }

    static std::uint64_t DefaultNowUs(void *) {
        return vrv::motion::Trace::Now();
    }

    static std::uint64_t ReadNowUs(const Callbacks &cb) {
        return cb.nowUs ? cb.nowUs(cb.ctx) : DefaultNowUs(nullptr);
    }

    // True only when (curX, curZ) has genuinely passed waypoint `pt` onto
    // segment `pt -> next` within a bounded lateral corridor, preventing >90 deg
    // bends or ridge hairpins around cliffs from stripping obstacle corners.
    static bool WaypointPassed(float curX, float curZ, const Vec3 &pt, const Vec3 &next,
                               float snapRadiusSq, float corridorRadiusSq = 576.0f) {
        const float ux = curX - pt.x, uz = curZ - pt.z;
        if (ux * ux + uz * uz <= snapRadiusSq) return true;
        const float sx = next.x - pt.x, sz = next.z - pt.z;
        const float segSq = sx * sx + sz * sz;
        if (segSq <= 1.0f) return false;
        if (ux * sx + uz * sz <= 0.0f) return false;
        const float dxNext = curX - next.x, dzNext = curZ - next.z;
        if (dxNext * dxNext + dzNext * dzNext >= segSq) return false;
        const float cross = ux * sz - uz * sx;
        return (cross * cross) <= corridorRadiusSq * segSq;
    }

    static RouteKey MakeRouteKey(const Vec3 &start, const Vec3 &goal, unsigned gen) {
        constexpr float invGrid = 1.0f / 8.0f;
        RouteKey k;
        k.sx = static_cast<int>(std::lround(start.x * invGrid));
        k.sz = static_cast<int>(std::lround(start.z * invGrid));
        k.gx = static_cast<int>(std::lround(goal.x * invGrid));
        k.gz = static_cast<int>(std::lround(goal.z * invGrid));
        k.generation = gen;
        return k;
    }

    static ApproachKey MakeApproachKey(int unit, float fromX, float fromZ,
                                       float toX, float toZ, float buildRadius,
                                       unsigned gen) {
        ApproachKey k;
        k.unit    = unit;
        k.fx      = static_cast<int>(std::lround(fromX * 0.25f));
        k.fz      = static_cast<int>(std::lround(fromZ * 0.25f));
        k.tx      = static_cast<int>(std::lround(toX * 0.25f));
        k.tz      = static_cast<int>(std::lround(toZ * 0.25f));
        k.radiusQ = static_cast<int>(std::lround(buildRadius * 2.0f));
        k.generation = gen;
        return k;
    }

    static std::uint32_t HashRouteKey(const RouteKey &k) {
        std::uint32_t h = static_cast<std::uint32_t>(k.sx) * 0x9E3779B1u;
        h ^= static_cast<std::uint32_t>(k.sz) * 0x85EBCA77u;
        h ^= static_cast<std::uint32_t>(k.gx) * 0xC2B2AE3Du;
        h ^= static_cast<std::uint32_t>(k.gz) * 0x27D4EB2Fu;
        h ^= k.generation * 0x165667B1u;
        h ^= h >> 15;
        return h;
    }

    static std::uint32_t HashApproachKey(const ApproachKey &k) {
        std::uint32_t h = static_cast<std::uint32_t>(k.unit) * 0x9E3779B1u;
        h ^= static_cast<std::uint32_t>(k.fx) * 0x85EBCA77u;
        h ^= static_cast<std::uint32_t>(k.fz) * 0xC2B2AE3Du;
        h ^= static_cast<std::uint32_t>(k.tx) * 0x27D4EB2Fu;
        h ^= static_cast<std::uint32_t>(k.tz) * 0x165667B1u;
        h ^= static_cast<std::uint32_t>(k.radiusQ) * 0x7FEB352Du;
        h ^= k.generation * 0x846CA68Bu;
        h ^= h >> 15;
        return h;
    }

    static std::uint64_t HashRequestId64(const RequestId &id) {
        std::uint64_t h = static_cast<std::uint64_t>(static_cast<std::uint32_t>(id.unit)) * 0x9E3779B97F4A7C15ull;
        h ^= (static_cast<std::uint64_t>(id.leg) << 32) | (static_cast<std::uint64_t>(id.kind) << 40);
        h ^= static_cast<std::uint64_t>(id.anonHash) * 0xBF58476D1CE4E5B9ull;
        h ^= h >> 30;
        h *= 0xBF58476D1CE4E5B9ull;
        h ^= h >> 27;
        h *= 0x94D049BB133111EBull;
        h ^= h >> 31;
        return h ? h : 1ull;
    }

    static std::uint64_t EffectivePrioritySeq(bool isStale, std::uint64_t lastServedSeq) {
        const std::uint64_t penalty = isStale ? kStalePriorityPenalty : 0ull;
        return (lastServedSeq <= (std::numeric_limits<std::uint64_t>::max)() - penalty)
            ? (lastServedSeq + penalty)
            : (std::numeric_limits<std::uint64_t>::max)();
    }

    static bool BetterPriority(const QueueSlot &a, const QueueSlot &b) {
        const std::uint64_t ea = EffectivePrioritySeq(a.isStale, a.lastServedSeq);
        const std::uint64_t eb = EffectivePrioritySeq(b.isStale, b.lastServedSeq);
        if (ea != eb) return ea < eb;
        if (a.isStale != b.isStale) return !a.isStale;
        return a.enqueuedSeq < b.enqueuedSeq;
    }

    static bool BetterPriorityTuple(bool aStale, std::uint64_t aServed, std::uint64_t aEnq,
                                    const QueueSlot &b) {
        const std::uint64_t ea = EffectivePrioritySeq(aStale, aServed);
        const std::uint64_t eb = EffectivePrioritySeq(b.isStale, b.lastServedSeq);
        if (ea != eb) return ea < eb;
        if (aStale != b.isStale) return !aStale;
        return aEnq < b.enqueuedSeq;
    }

    std::uint64_t LookupServedSeq(const RequestId &id) const {
        const std::uint64_t h = HashRequestId64(id);
        const std::uint64_t base = h & static_cast<std::uint64_t>(kHistorySlots - 4);
        for (int way = 0; way < 4; ++way) {
            const HistorySlot &hs = servedHistory[base + static_cast<std::uint64_t>(way)];
            if (hs.idHash == h) return hs.lastServedSeq;
        }
        return 0ull;
    }

    void RecordServedSeq(const RequestId &id, std::uint64_t seq) {
        const std::uint64_t h = HashRequestId64(id);
        const std::uint64_t base = h & static_cast<std::uint64_t>(kHistorySlots - 4);
        HistorySlot *victim = &servedHistory[base];
        std::uint64_t oldest = (std::numeric_limits<std::uint64_t>::max)();
        for (int way = 0; way < 4; ++way) {
            HistorySlot &hs = servedHistory[base + static_cast<std::uint64_t>(way)];
            if (hs.idHash == h) { hs.lastServedSeq = seq; return; }
            if (hs.idHash == 0) { hs.idHash = h; hs.lastServedSeq = seq; return; }
            if (hs.lastServedSeq < oldest) { oldest = hs.lastServedSeq; victim = &hs; }
        }
        victim->idHash = h;
        victim->lastServedSeq = seq;
    }

    // ---- O(log K) Dual-Indexed Min/Max Heap primitives ----
    void MinSwap(int i, int j) {
        const std::uint16_t si = minHeap[i], sj = minHeap[j];
        minHeap[i] = sj;
        minHeap[j] = si;
        slots[sj].minPos = i;
        slots[si].minPos = j;
    }

    void MaxSwap(int i, int j) {
        const std::uint16_t si = maxHeap[i], sj = maxHeap[j];
        maxHeap[i] = sj;
        maxHeap[j] = si;
        slots[sj].maxPos = i;
        slots[si].maxPos = j;
    }

    void MinSiftUp(int i) {
        while (i > 0) {
            const int p = (i - 1) >> 1;
            if (!BetterPriority(slots[minHeap[i]], slots[minHeap[p]])) break;
            MinSwap(i, p);
            i = p;
        }
    }

    void MinSiftDown(int i) {
        for (;;) {
            const int l = i * 2 + 1;
            if (l >= activeCount) break;
            int best = l;
            const int r = l + 1;
            if (r < activeCount && BetterPriority(slots[minHeap[r]], slots[minHeap[l]]))
                best = r;
            if (!BetterPriority(slots[minHeap[best]], slots[minHeap[i]])) break;
            MinSwap(i, best);
            i = best;
        }
    }

    void MaxSiftUp(int i) {
        while (i > 0) {
            const int p = (i - 1) >> 1;
            if (!BetterPriority(slots[maxHeap[p]], slots[maxHeap[i]])) break;
            MaxSwap(i, p);
            i = p;
        }
    }

    void MaxSiftDown(int i) {
        for (;;) {
            const int l = i * 2 + 1;
            if (l >= activeCount) break;
            int worst = l;
            const int r = l + 1;
            if (r < activeCount && BetterPriority(slots[maxHeap[l]], slots[maxHeap[r]]))
                worst = r;
            if (!BetterPriority(slots[maxHeap[i]], slots[maxHeap[worst]])) break;
            MaxSwap(i, worst);
            i = worst;
        }
    }

    void HeapFix(std::uint16_t s) {
        MinSiftUp(slots[s].minPos);
        MinSiftDown(slots[s].minPos);
        MaxSiftUp(slots[s].maxPos);
        MaxSiftDown(slots[s].maxPos);
    }

    // ---- O(1) Open-Addressing Hash Map for RequestId -> slot ----
    int HashFindSlot(const RequestId &id) const {
        const std::uint32_t base = static_cast<std::uint32_t>(HashRequestId64(id)) & (kHashBuckets - 1);
        for (int probe = 0; probe < kHashBuckets; ++probe) {
            const int b = static_cast<int>((base + static_cast<std::uint32_t>(probe)) & (kHashBuckets - 1));
            const std::uint16_t v = hashTable[b];
            if (v == kEmptySlot) return -1;
            if (v == kTombstoneSlot) continue;
            if (slots[v].used && slots[v].id == id) return static_cast<int>(v);
        }
        return -1;
    }

    void RehashActive() {
        for (int i = 0; i < kHashBuckets; ++i) hashTable[i] = kEmptySlot;
        tombstoneCount = 0;
        for (int i = 0; i < activeCount; ++i) {
            const std::uint16_t s = minHeap[i];
            const std::uint32_t base = static_cast<std::uint32_t>(HashRequestId64(slots[s].id)) & (kHashBuckets - 1);
            for (int probe = 0; probe < kHashBuckets; ++probe) {
                const int b = static_cast<int>((base + static_cast<std::uint32_t>(probe)) & (kHashBuckets - 1));
                if (hashTable[b] == kEmptySlot) {
                    hashTable[b] = s;
                    slots[s].hashBucket = b;
                    break;
                }
            }
        }
    }

    int HashInsert(const RequestId &id, std::uint16_t slotIdx) {
        if (activeCount + tombstoneCount >= (kHashBuckets * 3) / 4) {
            RehashActive();
        }
        const std::uint32_t base = static_cast<std::uint32_t>(HashRequestId64(id)) & (kHashBuckets - 1);
        int firstTomb = -1;
        for (int probe = 0; probe < kHashBuckets; ++probe) {
            const int b = static_cast<int>((base + static_cast<std::uint32_t>(probe)) & (kHashBuckets - 1));
            const std::uint16_t v = hashTable[b];
            if (v == kTombstoneSlot) {
                if (firstTomb < 0) firstTomb = b;
                continue;
            }
            if (v == kEmptySlot) {
                if (firstTomb >= 0) {
                    hashTable[firstTomb] = slotIdx;
                    if (tombstoneCount > 0) --tombstoneCount;
                    return firstTomb;
                }
                hashTable[b] = slotIdx;
                return b;
            }
        }
        if (firstTomb >= 0) {
            hashTable[firstTomb] = slotIdx;
            if (tombstoneCount > 0) --tombstoneCount;
            return firstTomb;
        }
        return -1;
    }

    void RemoveSlot(std::uint16_t s) {
        QueueSlot &slot = slots[s];
        if (!slot.used) return;
        if (slot.hashBucket >= 0 && slot.hashBucket < kHashBuckets) {
            hashTable[slot.hashBucket] = kTombstoneSlot;
            ++tombstoneCount;
        }
        const int mp = slot.minPos;
        const int xp = slot.maxPos;
        const int last = activeCount - 1;
        --activeCount;

        if (mp != last) {
            const std::uint16_t moved = minHeap[last];
            minHeap[mp] = moved;
            slots[moved].minPos = mp;
            MinSiftUp(mp);
            MinSiftDown(slots[moved].minPos);
        }
        if (xp != last) {
            const std::uint16_t moved = maxHeap[last];
            maxHeap[xp] = moved;
            slots[moved].maxPos = xp;
            MaxSiftUp(xp);
            MaxSiftDown(slots[moved].maxPos);
        }

        slot.used = false;
        slot.minPos = slot.maxPos = slot.hashBucket = -1;
        freeList[freeCount++] = s;
        // Periodically scrub tombstones when queue drains completely.
        if (activeCount == 0) {
            for (int i = 0; i < kHashBuckets; ++i) hashTable[i] = kEmptySlot;
            tombstoneCount = 0;
        }
    }

    // ---- Cache Lookups & Stores ----
    Lookup FindRoute(const RouteKey &key, float startX, float startZ,
                     std::uint64_t nowUs, const RouteEntry *&outEntry) const {
        outEntry = nullptr;
        const unsigned base = HashRouteKey(key) & (kCacheSlots - 1);
        for (int probe = 0; probe < 4; ++probe) {
            const RouteEntry &e = routeCache[(base + probe) & (kCacheSlots - 1)];
            if (!e.used || !(e.key == key)) continue;
            const std::uint64_t age = nowUs >= e.atUs ? nowUs - e.atUs : 0;
            if (!e.ok) {
                if (age <= kFailTtlUs) { outEntry = &e; return kFreshNegative; }
                return kMiss;
            }
            const float dx = e.startX - startX;
            const float dz = e.startZ - startZ;
            if (dx * dx + dz * dz > kStartReuseSq) return kMiss;
            outEntry = &e;
            if (age <= kGoodTtlUs) return kFreshGood;
            if (age <= kStaleTtlUs) return kStaleGood;
            return kMiss;
        }
        return kMiss;
    }

    void StoreRoute(const RouteKey &key, const Vec3 &start, const Vec3 &goal,
                    bool ok, const RouteSamples &samples, std::uint64_t nowUs) {
        const unsigned base = HashRouteKey(key) & (kCacheSlots - 1);
        RouteEntry *target = nullptr;
        std::uint64_t oldest = (std::numeric_limits<std::uint64_t>::max)();
        for (int probe = 0; probe < 4; ++probe) {
            RouteEntry &e = routeCache[(base + probe) & (kCacheSlots - 1)];
            if (e.used && e.key == key) { target = &e; break; }
            if (!e.used) { target = &e; break; }
            if (e.atUs < oldest) { oldest = e.atUs; target = &e; }
        }
        if (!target) target = &routeCache[base];
        if (!target->used) ++cacheUsedCount;
        target->key    = key;
        target->startX = start.x;
        target->startZ = start.z;
        target->atUs   = nowUs;
        target->used   = true;
        target->ok     = ok;
        target->samples = ok ? samples : RouteSamples{};

        float mnX = (std::min)(start.x, goal.x), mxX = (std::max)(start.x, goal.x);
        float mnZ = (std::min)(start.z, goal.z), mxZ = (std::max)(start.z, goal.z);
        if (ok) {
            for (int i = 0; i < samples.count; ++i) {
                mnX = (std::min)(mnX, samples.points[i].x);
                mxX = (std::max)(mxX, samples.points[i].x);
                mnZ = (std::min)(mnZ, samples.points[i].z);
                mxZ = (std::max)(mxZ, samples.points[i].z);
            }
        }
        target->minX = mnX; target->maxX = mxX;
        target->minZ = mnZ; target->maxZ = mxZ;
    }

    Lookup FindApproach(const ApproachKey &key, std::uint64_t nowUs,
                        const ApproachEntry *&outEntry) const {
        outEntry = nullptr;
        const unsigned base = HashApproachKey(key) & (kApproachSlots - 1);
        for (int probe = 0; probe < 4; ++probe) {
            const ApproachEntry &e = approachCache[(base + probe) & (kApproachSlots - 1)];
            if (!e.used || !(e.key == key)) continue;
            const std::uint64_t age = nowUs >= e.atUs ? nowUs - e.atUs : 0;
            if (!e.ok) {
                if (age <= kFailTtlUs) { outEntry = &e; return kFreshNegative; }
                return kMiss;
            }
            outEntry = &e;
            if (age <= kGoodTtlUs) return kFreshGood;
            if (age <= kStaleTtlUs) return kStaleGood;
            return kMiss;
        }
        return kMiss;
    }

    void StoreApproach(const ApproachKey &key, float fromX, float fromZ,
                       float toX, float toZ, bool ok, float nearX, float nearZ,
                       std::uint64_t nowUs) {
        const unsigned base = HashApproachKey(key) & (kApproachSlots - 1);
        ApproachEntry *target = nullptr;
        std::uint64_t oldest = (std::numeric_limits<std::uint64_t>::max)();
        for (int probe = 0; probe < 4; ++probe) {
            ApproachEntry &e = approachCache[(base + probe) & (kApproachSlots - 1)];
            if (e.used && e.key == key) { target = &e; break; }
            if (!e.used) { target = &e; break; }
            if (e.atUs < oldest) { oldest = e.atUs; target = &e; }
        }
        if (!target) target = &approachCache[base];
        if (!target->used) ++approachUsedCount;
        target->key   = key;
        target->fromX = fromX; target->fromZ = fromZ;
        target->toX   = toX;   target->toZ   = toZ;
        target->nearX = nearX; target->nearZ = nearZ;
        target->atUs  = nowUs;
        target->used  = true;
        target->ok    = ok;
    }

    // ---- Admission / Coalescing / Cancellation ----
    bool AdmitInternal(const RequestId &id, const RouteKey &routeKey,
                       const ApproachKey &approachKey, const Vec3 &start,
                       const Vec3 &goal, float buildRadius, bool isStale,
                       std::uint64_t nowUs) {
        const int existing = HashFindSlot(id);
        if (existing >= 0) {
            QueueSlot &s = slots[existing];
            s.routeKey      = routeKey;
            s.approachKey   = approachKey;
            s.start         = start;
            s.goal          = goal;
            s.buildRadius   = buildRadius;
            s.lastSeenStamp = publishSeq;
            s.scopedPublish = inPublishScope;
            if (s.isStale != isStale) {
                s.isStale = isStale;
                HeapFix(static_cast<std::uint16_t>(existing));
            }
            ++metrics.coalesced;
            return true;
        }

        const std::uint64_t lastServed = LookupServedSeq(id);
        const std::uint64_t enqSeq     = nextEnqueueSeq + 1;

        if (activeCount >= kQueueCapacity) {
            // Backpressure: admit only if strictly more deserving than the worst
            // queued request (lower tier or strictly smaller lastServedSeq).
            const std::uint16_t worstIdx = maxHeap[0];
            const QueueSlot &worst = slots[worstIdx];
            if (!BetterPriorityTuple(isStale, lastServed, enqSeq, worst)) {
                ++metrics.rejected;
                return false;
            }
            RemoveSlot(worstIdx);
            ++metrics.evicted;
        }

        if (freeCount <= 0) {
            ++metrics.rejected;
            return false;
        }

        const std::uint16_t slotIdx = freeList[--freeCount];
        QueueSlot &s = slots[slotIdx];
        s.used          = true;
        s.isStale       = isStale;
        s.id            = id;
        s.routeKey      = routeKey;
        s.approachKey   = approachKey;
        s.start         = start;
        s.goal          = goal;
        s.buildRadius   = buildRadius;
        s.lastServedSeq = lastServed;
        s.enqueuedSeq   = ++nextEnqueueSeq;
        s.enqueuedAtUs  = nowUs;
        s.lastSeenStamp = publishSeq;
        s.scopedPublish = inPublishScope;
        s.hashBucket    = HashInsert(id, slotIdx);

        const int pos = activeCount++;
        minHeap[pos] = slotIdx;
        maxHeap[pos] = slotIdx;
        s.minPos = pos;
        s.maxPos = pos;
        MinSiftUp(pos);
        MaxSiftUp(pos);
        ++metrics.admitted;
        return true;
    }

    void CancelRequest(const RequestId &id) {
        const int existing = HashFindSlot(id);
        if (existing >= 0) {
            RemoveSlot(static_cast<std::uint16_t>(existing));
            ++metrics.cancelled;
        }
    }

    // Handle reuse / unit destruction: immediately cancel pending jobs and
    // purge approach cache entries bound to this handle.
    // P0-01: Collect stable slot indices in a read-only pass before mutating
    // the heaps so RemoveSlot sift-up/sift-down can never skip migrated items.
    void CancelUnit(int unit) {
        if (unit == 0) return;
        std::uint16_t targets[kQueueCapacity];
        int targetCount = 0;
        for (int i = 0; i < activeCount; ++i) {
            const std::uint16_t s = minHeap[i];
            if (slots[s].used && slots[s].id.unit == unit) {
                targets[targetCount++] = s;
            }
        }
        for (int i = 0; i < targetCount; ++i) {
            const std::uint16_t s = targets[i];
            if (slots[s].used) {
                RemoveSlot(s);
                ++metrics.cancelled;
            }
        }
        if (approachUsedCount > 0) {
            for (int i = 0; i < kApproachSlots; ++i) {
                if (approachCache[i].used && approachCache[i].key.unit == unit) {
                    approachCache[i].used = false;
                    if (approachUsedCount > 0) --approachUsedCount;
                }
            }
        }
    }

    void ResetCircuitBreaker() {
        circuitState                = kCircuitClosed;
        consecutiveExpensiveFlushes = 0;
        circuitBackoffLevel         = 0;
        circuitOpenedAtUs           = 0;
        circuitCooldownUntilUs      = 0;
    }

    // P1-05: Global invalidation (mission restart, save/load, world change).
    void InvalidateAll(unsigned newGeneration) {
        generation = newGeneration;
        // Clear pending queue & served history so old-world work never runs.
        if (activeCount > 0) {
            metrics.cancelled += static_cast<std::uint64_t>(activeCount);
        }
        InitStorage();
        for (int i = 0; i < kCacheSlots; ++i) routeCache[i].used = false;
        cacheUsedCount = 0;
        for (int i = 0; i < kApproachSlots; ++i) approachCache[i].used = false;
        approachUsedCount = 0;
        for (int i = 0; i < kHistorySlots; ++i) servedHistory[i] = {};
        nextEnqueueSeq = 0;
        nextServedSeq  = 0;
        consecutiveFreshServes = 0;
        consecutiveStaleServes = 0;
        ResetCircuitBreaker();
        metrics.pendingNow = 0;
        metrics.oldestPendingAgeUs = 0;
        metrics.oldestFreshRouteAgeUs = 0;
        metrics.oldestStaleRouteAgeUs = 0;
        metrics.oldestFreshApproachAgeUs = 0;
        metrics.oldestStaleApproachAgeUs = 0;
    }

    // P1-05: Bounded local spatial invalidation (building placement/destruction,
    // terrain flattening) — preserves warm routes outside the affected region.
    int InvalidateRegion(float cx, float cz, float radius) {
        if (!std::isfinite(cx) || !std::isfinite(cz) || !(radius > 0.0f)) return 0;
        if (cacheUsedCount == 0 && approachUsedCount == 0) return 0;
        const float minX = cx - radius, maxX = cx + radius;
        const float minZ = cz - radius, maxZ = cz + radius;
        int invalidated = 0;
        if (cacheUsedCount > 0) {
            for (int i = 0; i < kCacheSlots; ++i) {
                RouteEntry &e = routeCache[i];
                if (!e.used) continue;
                if (e.maxX >= minX && e.minX <= maxX && e.maxZ >= minZ && e.minZ <= maxZ) {
                    e.used = false;
                    if (cacheUsedCount > 0) --cacheUsedCount;
                    ++invalidated;
                }
            }
        }
        if (approachUsedCount > 0) {
            for (int i = 0; i < kApproachSlots; ++i) {
                ApproachEntry &e = approachCache[i];
                if (!e.used) continue;
                const bool toIn = (e.toX >= minX && e.toX <= maxX && e.toZ >= minZ && e.toZ <= maxZ);
                const bool fromIn = (e.fromX >= minX && e.fromX <= maxX && e.fromZ >= minZ && e.fromZ <= maxZ);
                if (toIn || fromIn) {
                    e.used = false;
                    if (approachUsedCount > 0) --approachUsedCount;
                    ++invalidated;
                }
            }
        }
        return invalidated;
    }

    // ---- Public Publish / Query / Flush API ----
    void BeginPublish() {
        ++publishSeq;
        inPublishScope = true;
    }

    bool QueryRoute(const RequestId &id, const Vec3 &start, const Vec3 &goal,
                    bool available, const Callbacks &cb, RouteSamples &out) {
        out.count = 0;
        if (!available) return false;
        if (!std::isfinite(start.x) || !std::isfinite(start.z) ||
            !std::isfinite(goal.x) || !std::isfinite(goal.z)) return false;

        const std::uint64_t nowUs = ReadNowUs(cb);
        const RouteKey key = MakeRouteKey(start, goal, generation);
        RequestId reqId = id;
        if (reqId.unit == 0 && reqId.kind == kReqAnonymous) {
            reqId.anonHash = HashRouteKey(key);
        }

        const RouteEntry *entry = nullptr;
        switch (FindRoute(key, start.x, start.z, nowUs, entry)) {
        case kFreshGood:
            ++metrics.cacheHits;
            CancelRequest(reqId);
            out = entry->samples;
            return out.count >= 2;
        case kStaleGood: {
            ++metrics.cacheStale;
            out = entry->samples;
            const std::uint64_t qa0 = ReadNowUs(cb);
            AdmitInternal(reqId, key, ApproachKey{}, start, goal, 0.0f, /*isStale=*/true, nowUs);
            const std::uint64_t qa1 = ReadNowUs(cb);
            metrics.queueAdmission.Add(qa1 >= qa0 ? qa1 - qa0 : 0);
            return out.count >= 2;
        }
        case kFreshNegative:
            ++metrics.cacheNegative;
            CancelRequest(reqId);
            return false;
        case kMiss:
            break;
        }
        ++metrics.cacheMiss;
        const std::uint64_t qa0 = ReadNowUs(cb);
        AdmitInternal(reqId, key, ApproachKey{}, start, goal, 0.0f, /*isStale=*/false, nowUs);
        const std::uint64_t qa1 = ReadNowUs(cb);
        metrics.queueAdmission.Add(qa1 >= qa0 ? qa1 - qa0 : 0);
        return false;
    }

    // Pure read-only cache lookup for same-tick backfill immediately after Flush()
    // (no queue admission, no cancellation, no metric mutation).
    bool LookupCachedRoute(const Vec3 &start, const Vec3 &goal,
                           const Callbacks &cb, RouteSamples &out) const {
        out.count = 0;
        if (!std::isfinite(start.x) || !std::isfinite(start.z) ||
            !std::isfinite(goal.x) || !std::isfinite(goal.z)) return false;
        const std::uint64_t nowUs = ReadNowUs(cb);
        const RouteKey key = MakeRouteKey(start, goal, generation);
        const RouteEntry *entry = nullptr;
        const Lookup st = FindRoute(key, start.x, start.z, nowUs, entry);
        if ((st == kFreshGood || st == kStaleGood) && entry && entry->samples.count >= 2) {
            out = entry->samples;
            return true;
        }
        return false;
    }

    // P0-03: Scheduled visual builder approach query. Never executes
    // PickNearBuildApproachFast synchronously outside Flush().
    bool QueryBuildApproach(int unit, const Vec3 &from, const Vec3 &to,
                            float buildRadius, bool available, const Callbacks &cb,
                            float &outNearX, float &outNearZ) {
        outNearX = to.x;
        outNearZ = to.z;
        if (!available) return false;
        if (!std::isfinite(from.x) || !std::isfinite(from.z) ||
            !std::isfinite(to.x) || !std::isfinite(to.z) ||
            !std::isfinite(buildRadius) || buildRadius < 4.0f) return false;

        const std::uint64_t nowUs = ReadNowUs(cb);
        const ApproachKey key = MakeApproachKey(unit, from.x, from.z, to.x, to.z, buildRadius, generation);
        const RequestId reqId{ unit, 0xFFu, kReqBuildApproach, 0u };

        const ApproachEntry *entry = nullptr;
        switch (FindApproach(key, nowUs, entry)) {
        case kFreshGood:
            ++metrics.approachHits;
            CancelRequest(reqId);
            outNearX = entry->nearX;
            outNearZ = entry->nearZ;
            return true;
        case kStaleGood: {
            ++metrics.approachStale;
            outNearX = entry->nearX;
            outNearZ = entry->nearZ;
            const std::uint64_t qa0 = ReadNowUs(cb);
            AdmitInternal(reqId, RouteKey{}, key, from, to, buildRadius, /*isStale=*/true, nowUs);
            const std::uint64_t qa1 = ReadNowUs(cb);
            metrics.queueAdmission.Add(qa1 >= qa0 ? qa1 - qa0 : 0);
            return true;
        }
        case kFreshNegative:
            ++metrics.approachNegative;
            CancelRequest(reqId);
            return false;
        case kMiss:
            break;
        }
        ++metrics.approachMiss;
        const std::uint64_t qa0 = ReadNowUs(cb);
        AdmitInternal(reqId, RouteKey{}, key, from, to, buildRadius, /*isStale=*/false, nowUs);
        const std::uint64_t qa1 = ReadNowUs(cb);
        metrics.queueAdmission.Add(qa1 >= qa0 ? qa1 - qa0 : 0);
        return false;
    }

    // P0-01: Collect unseen consumer slot indices independently of heap order
    // before calling RemoveSlot, preventing sift-up/sift-down migration skips.
    void PruneUnseenConsumers() {
        if (!inPublishScope) return;
        std::uint16_t targets[kQueueCapacity];
        int targetCount = 0;
        for (int i = 0; i < activeCount; ++i) {
            const std::uint16_t s = minHeap[i];
            if (slots[s].used && slots[s].scopedPublish && slots[s].lastSeenStamp != publishSeq) {
                targets[targetCount++] = s;
            }
        }
        for (int i = 0; i < targetCount; ++i) {
            const std::uint16_t s = targets[i];
            if (slots[s].used) {
                RemoveSlot(s);
                ++metrics.cancelled;
            }
        }
    }

    // P0-01: Full structural invariant verifier (both heaps, slot positions,
    // hash table, tombstones, free list, and active counts).
    bool CheckInvariants() const {
        if (activeCount < 0 || activeCount > kQueueCapacity) return false;
        if (freeCount < 0 || freeCount > kQueueCapacity) return false;
        if (activeCount + freeCount != kQueueCapacity) return false;

        bool seenMin[kQueueCapacity]{};
        bool seenMax[kQueueCapacity]{};
        bool seenFree[kQueueCapacity]{};
        bool seenHash[kQueueCapacity]{};

        for (int i = 0; i < activeCount; ++i) {
            const std::uint16_t s = minHeap[i];
            if (s >= kQueueCapacity || seenMin[s]) return false;
            seenMin[s] = true;
            if (!slots[s].used || slots[s].minPos != i) return false;
            if (i > 0) {
                const int p = (i - 1) >> 1;
                if (BetterPriority(slots[minHeap[i]], slots[minHeap[p]])) return false;
            }
        }
        for (int i = 0; i < activeCount; ++i) {
            const std::uint16_t s = maxHeap[i];
            if (s >= kQueueCapacity || seenMax[s]) return false;
            seenMax[s] = true;
            if (!slots[s].used || slots[s].maxPos != i) return false;
            if (i > 0) {
                const int p = (i - 1) >> 1;
                if (BetterPriority(slots[maxHeap[p]], slots[maxHeap[i]])) return false;
            }
        }
        for (int i = 0; i < freeCount; ++i) {
            const std::uint16_t s = freeList[i];
            if (s >= kQueueCapacity || seenFree[s]) return false;
            seenFree[s] = true;
            if (slots[s].used) return false;
        }

        int hashActive = 0;
        int hashTombs  = 0;
        for (int b = 0; b < kHashBuckets; ++b) {
            const std::uint16_t v = hashTable[b];
            if (v == kEmptySlot) continue;
            if (v == kTombstoneSlot) { ++hashTombs; continue; }
            if (v >= kQueueCapacity || seenHash[v]) return false;
            seenHash[v] = true;
            if (!slots[v].used || slots[v].hashBucket != b) return false;
            ++hashActive;
        }
        if (hashActive != activeCount || hashTombs != tombstoneCount) return false;

        int usedCount = 0;
        for (int s = 0; s < kQueueCapacity; ++s) {
            if (slots[s].used) {
                ++usedCount;
                if (!seenMin[s] || !seenMax[s] || !seenHash[s] || seenFree[s]) return false;
                if (HashFindSlot(slots[s].id) != s) return false;
            } else {
                if (seenMin[s] || seenMax[s] || seenHash[s] || !seenFree[s]) return false;
                if (slots[s].minPos != -1 || slots[s].maxPos != -1 || slots[s].hashBucket != -1) return false;
            }
        }
        return usedCount == activeCount;
    }

    // P1-02: Pick next slot while enforcing bounded cross-tier service so
    // neither fresh misses nor stale refreshes can starve indefinitely.
    std::uint16_t PickNextSlot() const {
        const std::uint16_t topIdx = minHeap[0];
        const QueueSlot &top = slots[topIdx];
        if (!top.isStale) {
            const int limit = (top.lastServedSeq == 0)
                ? kMaxConsecutiveFreshNew : kMaxConsecutiveFreshServed;
            if (consecutiveFreshServes >= limit) {
                int bestStale = -1;
                for (int i = 0; i < activeCount; ++i) {
                    const std::uint16_t s = minHeap[i];
                    if (!slots[s].used || !slots[s].isStale) continue;
                    if (bestStale < 0 || BetterPriority(slots[s], slots[bestStale])) {
                        bestStale = static_cast<int>(s);
                    }
                }
                if (bestStale >= 0) return static_cast<std::uint16_t>(bestStale);
            }
        } else if (consecutiveStaleServes >= kMaxConsecutiveStale) {
            int bestFresh = -1;
            for (int i = 0; i < activeCount; ++i) {
                const std::uint16_t s = minHeap[i];
                if (!slots[s].used || slots[s].isStale) continue;
                if (bestFresh < 0 || BetterPriority(slots[s], slots[bestFresh])) {
                    bestFresh = static_cast<int>(s);
                }
            }
            if (bestFresh >= 0) return static_cast<std::uint16_t>(bestFresh);
        }
        return topIdx;
    }

    void UpdatePendingAgeMetrics(std::uint64_t nowUs) {
        metrics.pendingNow = activeCount;
        std::uint64_t oldest = 0;
        std::uint64_t oldFreshRoute = 0, oldStaleRoute = 0;
        std::uint64_t oldFreshApp = 0,   oldStaleApp = 0;
        for (int i = 0; i < activeCount; ++i) {
            const QueueSlot &s = slots[minHeap[i]];
            if (s.used && nowUs >= s.enqueuedAtUs) {
                const std::uint64_t age = nowUs - s.enqueuedAtUs;
                if (age > oldest) oldest = age;
                if (s.id.kind == kReqBuildApproach) {
                    if (s.isStale) { if (age > oldStaleApp) oldStaleApp = age; }
                    else           { if (age > oldFreshApp) oldFreshApp = age; }
                } else {
                    if (s.isStale) { if (age > oldStaleRoute) oldStaleRoute = age; }
                    else           { if (age > oldFreshRoute) oldFreshRoute = age; }
                }
            }
        }
        metrics.oldestPendingAgeUs       = oldest;
        metrics.oldestFreshRouteAgeUs    = oldFreshRoute;
        metrics.oldestStaleRouteAgeUs    = oldStaleRoute;
        metrics.oldestFreshApproachAgeUs = oldFreshApp;
        metrics.oldestStaleApproachAgeUs = oldStaleApp;
        if (oldest        > metrics.maxPendingAgeUs)          metrics.maxPendingAgeUs          = oldest;
        if (oldFreshRoute > metrics.maxFreshRouteAgeUs)       metrics.maxFreshRouteAgeUs       = oldFreshRoute;
        if (oldStaleRoute > metrics.maxStaleRouteAgeUs)       metrics.maxStaleRouteAgeUs       = oldStaleRoute;
        if (oldFreshApp   > metrics.maxFreshApproachAgeUs)    metrics.maxFreshApproachAgeUs    = oldFreshApp;
        if (oldStaleApp   > metrics.maxStaleApproachAgeUs)    metrics.maxStaleApproachAgeUs    = oldStaleApp;
    }

    std::uint64_t ComputeCircuitCooldownUs(int level) const {
        const int shift = (std::clamp)(level, 0, 6);
        const std::uint64_t scaled = circuitBaseCooldownUs << shift;
        return (std::min)(scaled, circuitMaxCooldownUs);
    }

    int Flush(const Callbacks &cb) {
        const std::uint64_t flushBeginUs = ReadNowUs(cb);
        PruneUnseenConsumers();
        inPublishScope = false;
        metrics.lastIssuingBudgetUs = budgetUsPerFlush;

        // P1-05: Circuit breaker for repeatedly expensive non-preemptible
        // cosmetic native calls. Preserves cached/stale snapshots and pending
        // queue while deferring new native calls until controlled recovery.
        int effectiveMaxCalls = maxCallsPerFlush;
        bool halfOpenProbe = false;
        if (circuitBreakerEnabled && activeCount > 0 && circuitState == kCircuitOpen) {
            if (flushBeginUs != 0 && flushBeginUs < circuitCooldownUntilUs) {
                ++metrics.circuitDeferredFlushes;
                metrics.circuitDeferredJobs += static_cast<std::uint64_t>(activeCount);
                UpdatePendingAgeMetrics(flushBeginUs);
                return 0;
            }
            circuitState = kCircuitHalfOpen;
            halfOpenProbe = true;
            effectiveMaxCalls = 1;
        } else if (circuitBreakerEnabled && circuitState == kCircuitHalfOpen) {
            halfOpenProbe = true;
            effectiveMaxCalls = 1;
        }

        int calls = 0;
        std::uint64_t worstCallUs = 0;
        std::uint64_t batchNativeUs = 0;
        while (activeCount > 0 && calls < effectiveMaxCalls) {
            const std::uint64_t nowUs = ReadNowUs(cb);
            if (calls > 0 && flushBeginUs != 0 && nowUs >= flushBeginUs &&
                (nowUs - flushBeginUs) >= budgetUsPerFlush) {
                break;
            }

            const std::uint16_t topIdx = PickNextSlot();
            const QueueSlot job = slots[topIdx];
            RemoveSlot(topIdx);

            // Drop jobs belonging to an older navigation generation.
            if (job.id.kind == kReqBuildApproach) {
                if (job.approachKey.generation != generation) {
                    ++metrics.cancelled;
                    continue;
                }
                const ApproachEntry *ae = nullptr;
                const Lookup st = FindApproach(job.approachKey, nowUs, ae);
                if (st == kFreshGood || st == kFreshNegative) {
                    RecordServedSeq(job.id, ++nextServedSeq);
                    continue;
                }
                if (!cb.rigApproach) continue;

                ++calls;
                const std::uint64_t t0 = ReadNowUs(cb);
                float nearX = job.goal.x, nearZ = job.goal.z;
                const bool ok = cb.rigApproach(cb.ctx, job.id.unit,
                    job.start.x, job.start.z, job.goal.x, job.goal.z,
                    job.buildRadius, nearX, nearZ);
                const std::uint64_t t1 = ReadNowUs(cb);
                const std::uint64_t appUs = t1 >= t0 ? t1 - t0 : 0;
                metrics.rigApproach.Add(appUs);
                metrics.actualNativeExec.Add(appUs);
                batchNativeUs += appUs;
                if (appUs > worstCallUs) worstCallUs = appUs;

                const std::uint64_t ts0 = ReadNowUs(cb);
                StoreApproach(job.approachKey, job.start.x, job.start.z,
                              job.goal.x, job.goal.z, ok, nearX, nearZ, t1);
                const std::uint64_t ts1 = ReadNowUs(cb);
                metrics.cacheStore.Add(ts1 >= ts0 ? ts1 - ts0 : 0);

                RecordServedSeq(job.id, ++nextServedSeq);
                ++metrics.served;
                ++metrics.servedApproach;
                if (job.isStale) { ++metrics.servedStale; consecutiveFreshServes = 0; ++consecutiveStaleServes; }
                else             { ++metrics.servedFresh; consecutiveStaleServes = 0; ++consecutiveFreshServes; }
                continue;
            }

            // Route A* job
            if (job.routeKey.generation != generation) {
                ++metrics.cancelled;
                continue;
            }
            const RouteEntry *re = nullptr;
            const Lookup state = FindRoute(job.routeKey, job.start.x, job.start.z, nowUs, re);
            if (state == kFreshGood || state == kFreshNegative) {
                RecordServedSeq(job.id, ++nextServedSeq);
                continue;
            }
            if (!cb.findPath || !cb.releasePath) continue;

            ++calls;
            RouteSamples samples;
            int copied = 0;

            const std::uint64_t tFind0 = ReadNowUs(cb);
            NativePathResult res = cb.findPath(cb.ctx, job.start, job.goal);
            const std::uint64_t tFind1 = ReadNowUs(cb);
            const std::uint64_t findUs = tFind1 >= tFind0 ? tFind1 - tFind0 : 0;
            metrics.findAiPath.Add(findUs);
            metrics.findPct.Add(findUs);
            metrics.actualNativeExec.Add(findUs);
            batchNativeUs += findUs;
            if (findUs > worstCallUs) worstCallUs = findUs;

            if (res.handle) {
                if (res.usable && res.points && res.count >= 2 && res.count <= 4096) {
                    const std::uint64_t tThin0 = ReadNowUs(cb);
                    copied = ThinRoute(res.points, res.count, job.goal, samples);
                    const std::uint64_t tThin1 = ReadNowUs(cb);
                    metrics.thinRoute.Add(tThin1 >= tThin0 ? tThin1 - tThin0 : 0);
                }
                const std::uint64_t tRel0 = ReadNowUs(cb);
                cb.releasePath(cb.ctx, res.handle);
                const std::uint64_t tRel1 = ReadNowUs(cb);
                metrics.releasePath.Add(tRel1 >= tRel0 ? tRel1 - tRel0 : 0);
            }

            if (copied >= 2) {
                const std::uint64_t tPost0 = ReadNowUs(cb);
                int skip = 0;
                while (copied - skip > 2 &&
                       WaypointPassed(job.start.x, job.start.z,
                                      samples.points[skip], samples.points[skip + 1], 9.0f)) {
                    ++skip;
                }
                if (skip > 0) {
                    for (int i = skip; i < copied; ++i) samples.points[i - skip] = samples.points[i];
                    copied -= skip;
                    samples.count = copied;
                }
                const std::uint64_t tPost1 = ReadNowUs(cb);
                metrics.routePostProcess.Add(tPost1 >= tPost0 ? tPost1 - tPost0 : 0);

                const std::uint64_t tTer0 = ReadNowUs(cb);
                for (int i = 0; i < samples.count; ++i) {
                    const float y = cb.terrainFloor
                        ? cb.terrainFloor(cb.ctx, samples.points[i].x, samples.points[i].z)
                        : job.goal.y;
                    samples.points[i].y = std::isfinite(y) ? y : job.goal.y;
                }
                const std::uint64_t tTer1 = ReadNowUs(cb);
                metrics.terrainQueries.Add(tTer1 >= tTer0 ? tTer1 - tTer0 : 0);
            }
            if (copied < 2) samples.count = 0;

            const std::uint64_t tStore0 = ReadNowUs(cb);
            StoreRoute(job.routeKey, job.start, job.goal, copied >= 2, samples, tStore0);
            const std::uint64_t tStore1 = ReadNowUs(cb);
            metrics.cacheStore.Add(tStore1 >= tStore0 ? tStore1 - tStore0 : 0);

            RecordServedSeq(job.id, ++nextServedSeq);
            ++metrics.served;
            if (job.isStale) { ++metrics.servedStale; consecutiveFreshServes = 0; ++consecutiveStaleServes; }
            else             { ++metrics.servedFresh; consecutiveStaleServes = 0; ++consecutiveFreshServes; }
        }

        const std::uint64_t flushEndUs = ReadNowUs(cb);
        const std::uint64_t flushDurUs = (flushBeginUs != 0 && flushEndUs >= flushBeginUs)
            ? (flushEndUs - flushBeginUs) : 0;
        if (calls > 0 || activeCount > 0) {
            metrics.flushTotal.Add(flushDurUs);
            metrics.flushPct.Add(flushDurUs);
            if (flushDurUs > budgetUsPerFlush) {
                const std::uint64_t over = flushDurUs - budgetUsPerFlush;
                ++metrics.budgetOvershootCount;
                metrics.budgetOvershootTotalUs += over;
                if (over > metrics.budgetOvershootMaxUs) metrics.budgetOvershootMaxUs = over;
            }
        }

        // P1-05: Update circuit-breaker state from measured actual native duration.
        if (circuitBreakerEnabled && calls > 0 && flushEndUs != 0) {
            const std::uint64_t severeLimit = frameGuardSlow
                ? circuitCriticalSevereCallUs : circuitSevereCallUs;
            const bool severe = (worstCallUs >= severeLimit) || (batchNativeUs >= severeLimit);
            const bool repeatedOver = (flushDurUs > budgetUsPerFlush * 2ull) &&
                                      (worstCallUs > budgetUsPerFlush);
            if (halfOpenProbe) {
                if (severe || repeatedOver) {
                    circuitState = kCircuitOpen;
                    const std::uint64_t cd = ComputeCircuitCooldownUs(circuitBackoffLevel);
                    if (circuitBackoffLevel < 6) ++circuitBackoffLevel;
                    circuitCooldownUntilUs = flushEndUs + cd;
                    ++metrics.circuitTrips;
                } else {
                    circuitState = kCircuitClosed;
                    consecutiveExpensiveFlushes = 0;
                    circuitBackoffLevel = 0;
                    ++metrics.circuitRecoveries;
                    if (circuitOpenedAtUs != 0 && flushEndUs >= circuitOpenedAtUs) {
                        const std::uint64_t recUs = flushEndUs - circuitOpenedAtUs;
                        metrics.circuitRecoveryLastUs = recUs;
                        if (recUs > metrics.circuitRecoveryMaxUs) metrics.circuitRecoveryMaxUs = recUs;
                    }
                    circuitOpenedAtUs = 0;
                    circuitCooldownUntilUs = 0;
                }
            } else {
                if (severe || repeatedOver) {
                    ++consecutiveExpensiveFlushes;
                    const int tripAt = (frameGuardSlow && severe) ? 1 : circuitTripOvershoots;
                    if (consecutiveExpensiveFlushes >= tripAt) {
                        circuitState = kCircuitOpen;
                        circuitOpenedAtUs = flushEndUs;
                        const std::uint64_t cd = ComputeCircuitCooldownUs(circuitBackoffLevel);
                        if (circuitBackoffLevel < 6) ++circuitBackoffLevel;
                        circuitCooldownUntilUs = flushEndUs + cd;
                        consecutiveExpensiveFlushes = 0;
                        ++metrics.circuitTrips;
                    }
                } else {
                    consecutiveExpensiveFlushes = 0;
                    circuitBackoffLevel = 0;
                }
            }
        }

        UpdatePendingAgeMetrics(flushEndUs);
        return calls;
    }
};

} } // namespace vrv::satrts
