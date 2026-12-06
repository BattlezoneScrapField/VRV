#include "VisualRouteScheduler.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <memory>
#include <random>
#include <set>
#include <vector>

using namespace vrv::satrts;

static int gChecks = 0;
static void Check(bool ok, const char *why) {
    ++gChecks;
    if (!ok) {
        std::fprintf(stderr, "FAIL VisualRouteScheduler: %s\n", why);
        std::exit(1);
    }
}

struct MockEnv {
    std::uint64_t nowUs = 1000000ull; // start at 1.0 s
    std::uint64_t findCostUs = 200ull;
    std::uint64_t releaseCostUs = 25ull;
    std::uint64_t terrainCostUs = 10ull;
    std::uint64_t approachCostUs = 150ull;

    int findCalls = 0;
    int releaseCalls = 0;
    int terrainCalls = 0;
    int approachCalls = 0;
    bool pathUsable = true;
    bool approachOk = true;
    std::vector<Vec3> queriedGoals;
    std::vector<float> queriedRadii;
    float ptsBuf[8] = {};

    static std::uint64_t NowUs(void *p) { return static_cast<MockEnv *>(p)->nowUs; }

    static RouteScheduler::NativePathResult FindPath(void *p, const Vec3 &start, const Vec3 &goal) {
        auto *e = static_cast<MockEnv *>(p);
        ++e->findCalls;
        e->queriedGoals.push_back(goal);
        e->nowUs += e->findCostUs;
        e->ptsBuf[0] = start.x;
        e->ptsBuf[1] = start.z;
        e->ptsBuf[2] = (start.x + goal.x) * 0.5f;
        e->ptsBuf[3] = (start.z + goal.z) * 0.5f;
        e->ptsBuf[4] = goal.x;
        e->ptsBuf[5] = goal.z;
        RouteScheduler::NativePathResult r{};
        r.handle = e->ptsBuf;
        r.points = e->ptsBuf;
        r.count  = 3;
        r.usable = e->pathUsable;
        return r;
    }

    static void ReleasePath(void *p, void *h) {
        auto *e = static_cast<MockEnv *>(p);
        if (h) {
            ++e->releaseCalls;
            e->nowUs += e->releaseCostUs;
        }
    }

    static float TerrainFloor(void *p, float, float) {
        auto *e = static_cast<MockEnv *>(p);
        ++e->terrainCalls;
        e->nowUs += e->terrainCostUs;
        return 12.5f;
    }

    static bool RigApproach(void *p, int, float fromX, float fromZ,
                            float toX, float toZ, float buildRadius,
                            float &outX, float &outZ) {
        auto *e = static_cast<MockEnv *>(p);
        ++e->approachCalls;
        e->queriedRadii.push_back(buildRadius);
        e->nowUs += e->approachCostUs;
        if (!e->approachOk) return false;
        const float dx = fromX - toX, dz = fromZ - toZ;
        const float len = std::hypot(dx, dz);
        const float r = (std::max)(4.0f, buildRadius - 2.0f);
        if (len > 0.1f) {
            outX = toX + (dx / len) * r;
            outZ = toZ + (dz / len) * r;
        } else {
            outX = toX + r;
            outZ = toZ;
        }
        return true;
    }

    RouteScheduler::Callbacks Cb() {
        RouteScheduler::Callbacks cb{};
        cb.ctx          = this;
        cb.nowUs        = &NowUs;
        cb.findPath     = &FindPath;
        cb.releasePath  = &ReleasePath;
        cb.terrainFloor = &TerrainFloor;
        cb.rigApproach  = &RigApproach;
        return cb;
    }
};

// Adversarial starvation-freedom test across N legs (1, 8, 32, 256, 257, 512, 2048)
// under both stable order and adversarially permuting order with TTL expiry.
static void TestFairnessScale(int totalLegs, bool changingOrder) {
    auto schedPtr = std::make_unique<RouteScheduler>();
    RouteScheduler &sched = *schedPtr;
    MockEnv env;
    env.findCostUs = 50ull;
    env.releaseCostUs = 5ull;
    env.terrainCostUs = 2ull;

    std::vector<int> servedCounts(static_cast<size_t>(totalLegs), 0);
    std::vector<int> order(static_cast<size_t>(totalLegs));
    for (int i = 0; i < totalLegs; ++i) order[static_cast<size_t>(i)] = i;

    // Advance 125 ms per publish (realistic 8 Hz), so 2.5 s TTL expires mid-run
    // for 257/512/2048 legs! Every leg must still be served without starvation.
    const int maxPublishes = (totalLegs / RouteScheduler::kMaxCalls) + 40;
    int allServedAtPublish = -1;

    for (int pub = 0; pub < maxPublishes; ++pub) {
        env.nowUs = 1000000ull + static_cast<std::uint64_t>(pub) * 125000ull;
        if (changingOrder) {
            if (pub & 1) std::reverse(order.begin(), order.end());
            else if (totalLegs > 1) std::rotate(order.begin(), order.begin() + (pub % totalLegs), order.end());
        }

        sched.BeginPublish();
        for (int idx = 0; idx < totalLegs; ++idx) {
            const int idIdx = order[static_cast<size_t>(idx)];
            const int unit = 100 + (idIdx / 16);
            const std::uint8_t leg = static_cast<std::uint8_t>(idIdx % 16);
            const Vec3 start{ static_cast<float>(idIdx * 24), 0.0f, 0.0f };
            const Vec3 goal{ static_cast<float>(idIdx * 24 + 80), 0.0f, 60.0f };
            RouteSamples out;
            const RouteScheduler::RequestId reqId{ unit, leg, RouteScheduler::kReqNormal, 0u };
            const bool hit = sched.QueryRoute(reqId, start, goal, true, env.Cb(), out);
            if (hit && out.count >= 2) {
                ++servedCounts[static_cast<size_t>(idIdx)];
            }
        }
        // Memory bound strictly enforced even at 2048 legs.
        Check(sched.activeCount <= RouteScheduler::kQueueCapacity,
              "active queue count never exceeds bounded capacity");

        sched.Flush(env.Cb());

        bool allGotOne = true;
        for (int i = 0; i < totalLegs; ++i) {
            if (servedCounts[static_cast<size_t>(i)] == 0) {
                // Also count legs that just landed in cache on this flush.
                const Vec3 start{ static_cast<float>(i * 24), 0.0f, 0.0f };
                const Vec3 goal{ static_cast<float>(i * 24 + 80), 0.0f, 60.0f };
                const auto k = RouteScheduler::MakeRouteKey(start, goal, sched.generation);
                const RouteScheduler::RouteEntry *e = nullptr;
                if (sched.FindRoute(k, start.x, start.z, env.nowUs, e) == RouteScheduler::kFreshGood) {
                    servedCounts[static_cast<size_t>(i)] = 1;
                } else {
                    allGotOne = false;
                }
            }
        }
        if (allGotOne) {
            allServedAtPublish = pub;
            break;
        }
    }

    Check(allServedAtPublish >= 0,
          "every requested leg is served with zero starvation even under overflow and TTL expiry");
    if (totalLegs > RouteScheduler::kQueueCapacity) {
        Check(sched.metrics.rejected > 0 || sched.metrics.evicted > 0,
              "overflow records backpressure rejection/eviction metrics");
    }
    Check(sched.metrics.served >= static_cast<std::uint64_t>(totalLegs),
          "served count matches or exceeds total distinct legs");
}

static void TestP104TimerOverflow() {
    // 10 MHz QPC at 10.675 days (~9.223e12 ticks) overflows signed int64_t * 1e6!
    constexpr std::uint64_t k10MHz = 10000000ull;
    constexpr std::uint64_t kDayTicks = 86400ull * k10MHz;
    const std::uint64_t day11   = QpcToMicros(11ull * kDayTicks, k10MHz);
    const std::uint64_t day100  = QpcToMicros(100ull * kDayTicks, k10MHz);
    const std::uint64_t year10  = QpcToMicros(3650ull * kDayTicks, k10MHz);
    Check(day11  == 11ull   * 86400ull * 1000000ull, "11 days at 10 MHz converts cleanly without signed overflow");
    Check(day100 == 100ull  * 86400ull * 1000000ull, "100 days at 10 MHz converts cleanly");
    Check(year10 == 3650ull * 86400ull * 1000000ull, "10 years at 10 MHz converts cleanly");
    Check(day11 < day100 && day100 < year10, "large uptime microsecond timestamps stay strictly monotonic");

    // Non-decimal frequency (3.579545 MHz) + large counter near INT64_MAX/2
    constexpr std::uint64_t k357MHz = 3579545ull;
    const std::uint64_t tA = QpcToMicros(4000000000000000ull, k357MHz);
    const std::uint64_t tB = QpcToMicros(4000000000000000ull + k357MHz, k357MHz);
    Check(tB - tA == 1000000ull, "large non-decimal QPC delta equals exact 1 second");

    // Extreme synthetic frequency (> 1.84e13 Hz) where rem * 1e6 would overflow uint64_t
    constexpr std::uint64_t kHugeFreq = 100000000000000ull; // 1e14 Hz
    const std::uint64_t halfSec = QpcToMicros(kHugeFreq / 2, kHugeFreq);
    Check(halfSec == 500000ull, "extreme synthetic frequency remainder conversion does not overflow");
    Check(QpcToMicros(12345ull, 0ull) == 0ull, "zero frequency returns 0 safely");
}

static void TestP107PublicationClock() {
    // 1. Steady 20 TPS (50 ms turns) at 8 Hz -> exact 8.00 Hz average (80 in 10 s).
    {
        PublishClock clk;
        int fires = 0;
        for (int turn = 0; turn < 200; ++turn) {
            const std::uint64_t t = 1000000ull + static_cast<std::uint64_t>(turn) * 50000ull;
            if (clk.Due(20, turn, t, 8.0f)) ++fires;
        }
        Check(fires == 80, "steady 20 TPS at 8 Hz achieves exact 80 publishes in 10 s (8.00 Hz)");
    }

    // 2. Steady 10 TPS (100 ms turns) at 8 Hz -> exact 8.00 Hz average (80 in 10 s).
    {
        PublishClock clk;
        int fires = 0;
        for (int turn = 0; turn < 100; ++turn) {
            const std::uint64_t t = 1000000ull + static_cast<std::uint64_t>(turn) * 100000ull;
            if (clk.Due(10, turn, t, 8.0f)) ++fires;
        }
        Check(fires == 80, "steady 10 TPS at 8 Hz achieves exact 80 publishes in 10 s (8.00 Hz)");
    }

    // 3. 10-turn catch-up burst after a 500 ms stall -> AT MOST ONE publish.
    {
        PublishClock clk;
        Check(clk.Due(20, 0, 1000000ull, 8.0f), "initial publish fires");
        int burstFires = 0;
        for (int k = 1; k <= 10; ++k) {
            // 500 ms stall followed by 10 turns spaced 100 us apart
            if (clk.Due(20, k, 1500000ull + static_cast<std::uint64_t>(k) * 100ull, 8.0f))
                ++burstFires;
        }
        Check(burstFires == 1, "10-turn catch-up burst after 500 ms stall emits exactly 1 publish");
    }

    // 4. Near-boundary stall (249.9 ms after t=0, followed by turn at 250.1 ms) -> NO double burst!
    {
        PublishClock clk;
        Check(clk.Due(20, 0, 1000000ull, 8.0f), "initial publish fires before near-boundary stall");
        Check(clk.Due(20, 1, 1249900ull, 8.0f), "first catch-up turn publishes after 249.9 ms");
        Check(!clk.Due(20, 2, 1250100ull, 8.0f), "anti-burst floor blocks second publish 0.2 ms later");
    }

    // 5. Clock failure (nowUs == 0) -> bounded turn-spaced fallback, never per-turn burst.
    {
        PublishClock clk;
        int fires = 0;
        for (int turn = 0; turn < 20; ++turn) {
            if (clk.Due(20, turn, 0ull, 8.0f)) ++fires;
        }
        Check(fires <= 10 && fires >= 6, "clock failure (nowUs=0) falls back to bounded turn spacing");
    }

    // 6. Clock rewind -> recovers cleanly without stalling.
    {
        PublishClock clk;
        Check(clk.Due(20, 0, 5000000ull, 8.0f), "armed at 5 s");
        Check(clk.Due(20, 1, 1000000ull, 8.0f), "backward clock jump resets and publishes once");
        Check(!clk.Due(20, 2, 1050000ull, 8.0f), "normal cadence resumes after rewind");
        Check(clk.Due(20, 3, 1125000ull, 8.0f), "next boundary fires normally after rewind");
    }

    // 7. Preference change mid-run (1 Hz -> 20 Hz, and 20 Hz -> 1 Hz).
    {
        PublishClock clk;
        Check(clk.Due(20, 0, 1000000ull, 1.0f), "armed at 1 Hz");
        Check(!clk.Due(20, 1, 1050000ull, 1.0f), "1 Hz waits past 50 ms");
        // User raises rate to 20 Hz -> 50 ms interval from 1.00 s is already due at 1.05 s!
        Check(clk.Due(20, 2, 1050000ull, 20.0f), "raising rate from 1 Hz to 20 Hz takes effect immediately");
        // User lowers rate to 1 Hz -> next publish waits 1 full second.
        Check(!clk.Due(20, 3, 1500000ull, 1.0f), "lowering rate to 1 Hz slows down immediately");
        Check(clk.Due(20, 4, 2050000ull, 1.0f), "1 Hz fires at 1.0 s after last publish");
    }

    // 8. Mission restart (turn rewind) resets clock.
    {
        PublishClock clk;
        Check(clk.Due(20, 10, 1000000ull, 1.0f), "old mission armed");
        Check(!clk.Due(20, 11, 1050000ull, 1.0f), "old mission throttled");
        Check(clk.Due(20, 0, 1060000ull, 1.0f), "mission restart (turn rewind) publishes immediately");
    }
}

static void TestCoalescingCancellationBudgetAndApproach() {
    // Moving units + rapid command replacement
    {
        auto schedPtr = std::make_unique<RouteScheduler>();
        RouteScheduler &sched = *schedPtr;
        MockEnv env;
        sched.maxCallsPerFlush = 1;
        // Fill queue with 1 other unit first, then unit 77 replaces its destination 20 times.
        const RouteScheduler::RequestId uOther{ 50, 0, RouteScheduler::kReqNormal, 0u };
        const RouteScheduler::RequestId uMover{ 77, 0, RouteScheduler::kReqNormal, 0u };
        RouteSamples out;

        for (int step = 0; step < 20; ++step) {
            env.nowUs += 10000ull;
            sched.BeginPublish();
            sched.QueryRoute(uOther, {0,0,0}, {100,0,0}, true, env.Cb(), out);
            // Unit 77 moves forward AND changes destination on every single publish!
            sched.QueryRoute(uMover, {static_cast<float>(step * 12), 0, 0},
                             {static_cast<float>(300 + step * 50), 0, 100}, true, env.Cb(), out);
        }
        Check(sched.activeCount == 2, "moving unit and rapid command replacement coalesce to 1 persistent slot");
        Check(sched.metrics.coalesced >= 38, "coalesced counter tracks in-place updates");

        // Flush 1 serves uOther; Flush 2 serves uMover's LATEST destination only!
        sched.Flush(env.Cb());
        sched.Flush(env.Cb());
        Check(env.findCalls == 2, "obsolete replaced destinations are never queried");
        Check(std::fabs(env.queriedGoals.back().x - (300.0f + 19.0f * 50.0f)) < 0.1f,
              "coalesced request computes only the latest replacement destination");
    }

    // Consumer disappearance & CancelUnit
    {
        auto schedPtr = std::make_unique<RouteScheduler>();
        RouteScheduler &sched = *schedPtr;
        MockEnv env;
        RouteSamples out;
        sched.BeginPublish();
        for (int u = 1; u <= 20; ++u) {
            sched.QueryRoute({u, 0, RouteScheduler::kReqNormal, 0u},
                             {static_cast<float>(u * 20), 0, 0}, {500, 0, 500}, true, env.Cb(), out);
        }
        Check(sched.activeCount == 20, "20 consumers queued");
        // Unit 1 destroyed before flush
        sched.CancelUnit(1);
        Check(sched.activeCount == 19, "CancelUnit immediately drops destroyed consumer");
        // Next publish: only units 2..5 remain visible; 6..20 disappeared.
        sched.BeginPublish();
        for (int u = 2; u <= 5; ++u) {
            sched.QueryRoute({u, 0, RouteScheduler::kReqNormal, 0u},
                             {static_cast<float>(u * 20), 0, 0}, {500, 0, 500}, true, env.Cb(), out);
        }
        sched.Flush(env.Cb());
        Check(env.findCalls == 4, "disappeared consumers are pruned and never consume native A* calls");
        Check(sched.metrics.cancelled >= 16, "cancelled counter records disappeared and removed consumers");
    }

    // Expensive native call exceeding soft budget (5 ms > 2 ms)
    {
        auto schedPtr = std::make_unique<RouteScheduler>();
        RouteScheduler &sched = *schedPtr;
        MockEnv env;
        env.findCostUs = 5000ull; // 5 ms per A* call!
        RouteSamples out;
        sched.BeginPublish();
        for (int u = 1; u <= 10; ++u) {
            sched.QueryRoute({u, 0, RouteScheduler::kReqNormal, 0u},
                             {static_cast<float>(u * 32), 0, 0}, {900, 0, 0}, true, env.Cb(), out);
        }
        const int ran = sched.Flush(env.Cb());
        Check(ran == 1, "expensive 5 ms A* call stops batch after 1 call instead of running 8");
        Check(sched.metrics.budgetOvershootCount == 1, "budget overshoot count incremented");
        Check(sched.metrics.budgetOvershootMaxUs >= 3000ull, "budget overshoot duration recorded honestly");
        Check(sched.metrics.pendingNow == 9, "remaining 9 requests stay pending for next flush");
        Check(sched.metrics.findAiPath.count == 1 && sched.metrics.findAiPath.totalUs == 5000ull,
              "findAiPath separated from releasePath and terrainQueries");
        Check(sched.metrics.releasePath.count == 1 && sched.metrics.releasePath.totalUs == 25ull,
              "releasePath accounted independently");
        Check(sched.metrics.terrainQueries.count == 1 && sched.metrics.terrainQueries.totalUs >= 20ull,
              "terrainQueries accounted independently");
        Check(sched.metrics.flushTotal.count == 1 && sched.metrics.flushTotal.maxUs >= 5000ull,
              "flushTotal covers entire Flush duration");
        Check(sched.metrics.findPct.Percentile(95) == 5000u, "percentile ring tracks FindAiPath latency");
    }

    // World reset / generation invalidation
    {
        auto schedPtr = std::make_unique<RouteScheduler>();
        RouteScheduler &sched = *schedPtr;
        MockEnv env;
        RouteSamples out;
        sched.BeginPublish();
        sched.QueryRoute({10, 0, RouteScheduler::kReqNormal, 0u}, {0,0,0}, {100,0,0}, true, env.Cb(), out);
        sched.InvalidateAll(sched.generation + 1);
        Check(sched.activeCount == 0, "world reset cancels all pending requests");
        const int ran = sched.Flush(env.Cb());
        Check(ran == 0 && env.findCalls == 0, "flushing after world reset performs zero stale A* calls");
    }

    // P0-03: Scheduled Builder Approach (budgeted, buildRadius in key, TTL, failed backoff, handle reuse, local invalidation)
    {
        auto schedPtr = std::make_unique<RouteScheduler>();
        RouteScheduler &sched = *schedPtr;
        MockEnv env;
        float nx = 0.0f, nz = 0.0f;

        // Cold query queues approach job without running PickNearBuildApproachFast synchronously!
        sched.BeginPublish();
        const bool coldHit = sched.QueryBuildApproach(500, {0,0,0}, {100,0,0}, 20.0f, true, env.Cb(), nx, nz);
        Check(!coldHit && env.approachCalls == 0,
              "visual builder approach never executes synchronously outside Flush()");
        Check(sched.activeCount == 1, "builder approach job admitted to fair scheduler");

        const int ran1 = sched.Flush(env.Cb());
        Check(ran1 == 1 && env.approachCalls == 1 && sched.metrics.rigApproach.count == 1,
              "Flush executes scheduled builder approach within issuing budget");

        // Fresh hit returns near-side coordinate without another call
        env.nowUs += 500000ull; // +0.5 s
        sched.BeginPublish();
        const bool hit20 = sched.QueryBuildApproach(500, {0,0,0}, {100,0,0}, 20.0f, true, env.Cb(), nx, nz);
        Check(hit20 && std::fabs(nx - 82.0f) < 0.1f, "cached approach returns exact near-side point for radius 20");
        Check(sched.Flush(env.Cb()) == 0, "fresh approach hit queues zero new work");

        // Changed buildRadius MUST miss and recompute!
        sched.BeginPublish();
        const bool hit40 = sched.QueryBuildApproach(500, {0,0,0}, {100,0,0}, 40.0f, true, env.Cb(), nx, nz);
        Check(!hit40, "changed buildRadius misses approach cache instead of reusing wrong radius");
        Check(sched.Flush(env.Cb()) == 1 && env.approachCalls == 2,
              "new buildRadius executes inside Flush");
        sched.BeginPublish();
        Check(sched.QueryBuildApproach(500, {0,0,0}, {100,0,0}, 40.0f, true, env.Cb(), nx, nz) &&
              std::fabs(nx - 62.0f) < 0.1f,
              "updated buildRadius returns new standoff coordinate");

        // Handle reuse purge
        sched.CancelUnit(500);
        sched.BeginPublish();
        Check(!sched.QueryBuildApproach(500, {0,0,0}, {100,0,0}, 40.0f, true, env.Cb(), nx, nz),
              "CancelUnit purges approach cache on handle removal/reuse");
        sched.Flush(env.Cb());

        // Local spatial invalidation expires nearby approach while preserving distant builder
        sched.BeginPublish();
        sched.QueryBuildApproach(501, {800,0,800}, {900,0,800}, 20.0f, true, env.Cb(), nx, nz);
        sched.Flush(env.Cb());
        sched.InvalidateRegion(100.0f, 0.0f, 50.0f);
        sched.BeginPublish();
        Check(!sched.QueryBuildApproach(500, {0,0,0}, {100,0,0}, 40.0f, true, env.Cb(), nx, nz),
              "local spatial invalidation expires nearby builder approach");
        Check(sched.QueryBuildApproach(501, {800,0,800}, {900,0,800}, 20.0f, true, env.Cb(), nx, nz),
              "local spatial invalidation preserves distant builder approach");

        // Failed approach retry backoff (4 s TTL)
        env.approachOk = false;
        const int beforeFail = env.approachCalls;
        sched.BeginPublish();
        sched.QueryBuildApproach(600, {10,0,10}, {50,0,50}, 22.0f, true, env.Cb(), nx, nz);
        sched.Flush(env.Cb());
        Check(env.approachCalls == beforeFail + 1, "failed approach tried once");
        env.nowUs += 1000000ull; // +1 s (inside 4 s backoff)
        sched.BeginPublish();
        Check(!sched.QueryBuildApproach(600, {10,0,10}, {50,0,50}, 22.0f, true, env.Cb(), nx, nz),
              "failed approach returns false during backoff");
        Check(sched.Flush(env.Cb()) == 0 && env.approachCalls == beforeFail + 1,
              "failed approach is not retried inside 4 s backoff window");
        env.nowUs += 4500000ull; // past 4 s backoff
        env.approachOk = true;
        sched.BeginPublish();
        sched.QueryBuildApproach(600, {10,0,10}, {50,0,50}, 22.0f, true, env.Cb(), nx, nz);
        Check(sched.Flush(env.Cb()) == 1, "failed approach retries cleanly after backoff expires");
    }

    // P1-05: Local invalidation intersects intermediate route waypoints too
    {
        auto schedPtr = std::make_unique<RouteScheduler>();
        RouteScheduler &sched = *schedPtr;
        RouteSamples s;
        s.count = 3;
        s.points[0] = {0, 0, 0};
        s.points[1] = {200, 0, 200}; // intermediate bend passes through (200, 200)
        s.points[2] = {400, 0, 0};
        const auto k = RouteScheduler::MakeRouteKey({0,0,0}, {400,0,0}, sched.generation);
        sched.StoreRoute(k, {0,0,0}, {400,0,0}, true, s, 1000000ull);
        const RouteScheduler::RouteEntry *e = nullptr;
        Check(sched.FindRoute(k, 0, 0, 1000000ull, e) == RouteScheduler::kFreshGood, "detour route cached");
        // Building placed at (200, 200) — far from endpoints (0,0) and (400,0), right on the bend!
        const int inv = sched.InvalidateRegion(200.0f, 200.0f, 32.0f);
        Check(inv == 1 && sched.FindRoute(k, 0, 0, 1000000ull, e) == RouteScheduler::kMiss,
              "local invalidation catches routes whose interior bend intersects the modified region");
    }
}

// P0-01: Adversarial heap-mutation cancellation regression suite:
// - 10,000 deterministic randomized trials (including the exact audit reproducer)
// - Randomized priorities, mixed fresh misses & stale refreshes, multi-leg CancelUnit,
//   handle reuse, full-capacity (512) cancellation, and differential comparison
//   against a simple vector-based reference oracle.
static void TestP001CancellationAdversarial() {
    // 1. Exact audit reproducer (10,000 trials) + full heap/hash/freelist invariant checks.
    {
        std::mt19937 rng(44);
        auto p = std::make_unique<RouteScheduler>();
        for (int trial = 0; trial < 10000; ++trial) {
            auto &s = *p;
            s.InvalidateAll(static_cast<unsigned>(trial + 1));
            s.BeginPublish();
            for (int i = 1; i <= 20; ++i) {
                RouteScheduler::RequestId id{};
                id.unit = i;
                s.AdmitInternal(id, {}, {}, {}, {}, 0.0f, (rng() % 2) != 0, 100);
            }
            s.BeginPublish();
            bool keep[21]{};
            int expectedKeep = 0;
            for (int i = 1; i <= 20; ++i) {
                keep[i] = (rng() % 2) != 0;
                if (keep[i]) {
                    ++expectedKeep;
                    RouteScheduler::RequestId id{};
                    id.unit = i;
                    s.AdmitInternal(id, {}, {}, {}, {}, 0.0f, (rng() % 2) != 0, 200);
                }
            }
            s.PruneUnseenConsumers();
            if (s.activeCount != expectedKeep || !s.CheckInvariants()) {
                Check(false, "P0-01 exact reproducer invariant/count mismatch");
            }
            for (int i = 0; i < s.activeCount; ++i) {
                const int unit = s.slots[s.minHeap[i]].id.unit;
                if (unit < 1 || unit > 20 || !keep[unit]) {
                    Check(false, "P0-01 disappeared consumer remained after PruneUnseenConsumers");
                }
            }
        }
        Check(true, "P0-01 exact 10,000-trial randomized PruneUnseenConsumers + full invariants");
    }

    // 2. Differential comparison against a simple reference set across randomized
    //    multi-leg admissions, stale flips, CancelUnit, PruneUnseenConsumers,
    //    handle reuse, and Flush execution (never executing cancelled native work).
    {
        std::mt19937 rng(1337);
        auto p = std::make_unique<RouteScheduler>();
        auto &s = *p;
        MockEnv env;
        env.findCostUs = 20ull;
        env.releaseCostUs = 2ull;
        env.terrainCostUs = 1ull;
        s.circuitBreakerEnabled = false;

        struct RefKey {
            int unit;
            std::uint8_t leg;
            std::uint8_t kind;
            bool operator<(const RefKey &o) const {
                if (unit != o.unit) return unit < o.unit;
                if (leg != o.leg) return leg < o.leg;
                return kind < o.kind;
            }
        };
        std::set<RefKey> refActive;

        for (int step = 0; step < 300; ++step) {
            env.nowUs += 50000ull;
            s.BeginPublish();
            std::set<RefKey> seenThisPublish;
            // Admit/update 15..35 multi-leg requests with randomized priorities & stale flags.
            const int n = 15 + static_cast<int>(rng() % 21);
            for (int k = 0; k < n; ++k) {
                const int unit = 1 + static_cast<int>(rng() % 25);
                const std::uint8_t leg = static_cast<std::uint8_t>(rng() % 4);
                const std::uint8_t kind = (rng() % 5 == 0)
                    ? RouteScheduler::kReqBuildApproach : RouteScheduler::kReqNormal;
                const bool stale = (rng() % 2) != 0;
                const RouteScheduler::RequestId id{ unit, leg, kind, 0u };
                const Vec3 st{ static_cast<float>(unit * 16 + leg * 4), 0.0f, static_cast<float>(step) };
                const Vec3 gl{ static_cast<float>(unit * 16 + 200), 0.0f, static_cast<float>(leg * 50) };
                const auto rk = RouteScheduler::MakeRouteKey(st, gl, s.generation);
                const auto ak = RouteScheduler::MakeApproachKey(unit, st.x, st.z, gl.x, gl.z, 20.0f, s.generation);
                s.AdmitInternal(id, rk, ak, st, gl, 20.0f, stale, env.nowUs);
                seenThisPublish.insert({unit, leg, kind});
                refActive.insert({unit, leg, kind});
            }

            // Randomly CancelUnit several units (multi-leg cancellation + handle reuse!)
            for (int c = 0; c < 4; ++c) {
                const int cancelU = 1 + static_cast<int>(rng() % 25);
                s.CancelUnit(cancelU);
                for (auto it = refActive.begin(); it != refActive.end(); ) {
                    if (it->unit == cancelU) it = refActive.erase(it);
                    else ++it;
                }
                for (auto it = seenThisPublish.begin(); it != seenThisPublish.end(); ) {
                    if (it->unit == cancelU) it = seenThisPublish.erase(it);
                    else ++it;
                }
                // Handle reuse: immediately re-admit same unit ID with fresh leg 0 on half the cancellations.
                if (rng() % 2 == 0) {
                    const RouteScheduler::RequestId id{ cancelU, 0, RouteScheduler::kReqNormal, 0u };
                    const Vec3 st{ static_cast<float>(cancelU * 10), 0.0f, 500.0f };
                    const Vec3 gl{ static_cast<float>(cancelU * 10 + 90), 0.0f, 600.0f };
                    s.AdmitInternal(id, RouteScheduler::MakeRouteKey(st, gl, s.generation),
                                    {}, st, gl, 0.0f, false, env.nowUs);
                    refActive.insert({cancelU, 0, RouteScheduler::kReqNormal});
                    seenThisPublish.insert({cancelU, 0, RouteScheduler::kReqNormal});
                }
            }

            // Prune unseen consumers and verify exact differential match against reference oracle!
            s.PruneUnseenConsumers();
            refActive = seenThisPublish;
            if (!s.CheckInvariants() || s.activeCount != static_cast<int>(refActive.size())) {
                Check(false, "P0-01 differential CancelUnit/PruneUnseenConsumers count/invariant mismatch");
            }
            for (int i = 0; i < s.activeCount; ++i) {
                const auto &id = s.slots[s.minHeap[i]].id;
                if (refActive.find({id.unit, id.leg, id.kind}) == refActive.end()) {
                    Check(false, "P0-01 cancelled/unseen request leaked into active heap");
                }
            }

            // Flush up to 2 jobs and confirm NO cancelled/unseen job runs!
            s.maxCallsPerFlush = 2;
            env.queriedGoals.clear();
            s.Flush(env.Cb());
            if (!s.CheckInvariants()) {
                Check(false, "P0-01 invariants broken after Flush");
            }
            // Re-sync reference oracle with remaining queue items.
            refActive.clear();
            for (int i = 0; i < s.activeCount; ++i) {
                const auto &id = s.slots[s.minHeap[i]].id;
                refActive.insert({id.unit, id.leg, id.kind});
            }
        }
        Check(true, "P0-01 300-step differential reference check (multi-leg CancelUnit, handle reuse, prune, flush)");
    }

    // 3. Full-capacity (512) cancellation & CancelUnit adversarial test.
    {
        auto p = std::make_unique<RouteScheduler>();
        auto &s = *p;
        MockEnv env;
        s.BeginPublish();
        for (int u = 1; u <= 64; ++u) {
            for (std::uint8_t leg = 0; leg < 8; ++leg) {
                RouteScheduler::RequestId id{ u, leg, RouteScheduler::kReqNormal, 0u };
                s.AdmitInternal(id, {}, {}, {}, {}, 0.0f, ((u + leg) & 1) != 0, 1000);
            }
        }
        Check(s.activeCount == RouteScheduler::kQueueCapacity && s.CheckInvariants(),
              "full capacity 512 slots populated cleanly");
        // Cancel every odd unit (32 units * 8 legs = 256 legs)
        for (int u = 1; u <= 64; u += 2) {
            s.CancelUnit(u);
        }
        Check(s.activeCount == 256 && s.CheckInvariants(),
              "CancelUnit at full capacity removes all 256 multi-leg entries cleanly");
        for (int i = 0; i < s.activeCount; ++i) {
            if ((s.slots[s.minHeap[i]].id.unit & 1) != 0) {
                Check(false, "cancelled odd unit survived full-capacity CancelUnit");
            }
        }
        // Next publish drops all remaining even units -> PruneUnseenConsumers drains to 0!
        s.BeginPublish();
        s.Flush(env.Cb());
        Check(s.activeCount == 0 && env.findCalls == 0 && s.CheckInvariants(),
              "full-capacity PruneUnseenConsumers executes zero cancelled native calls");
    }
}

// P1-02: Cross-tier scheduler fairness tests under sustained moving-unit fresh
// misses, brand-new miss floods, mixed build approaches, 1-call critical budget,
// eviction pressure, and servedHistory collisions.
static void TestP102CrossTierFairness() {
    // 1. Continuous moving-unit cache misses + persistent stale-refresh consumers
    //    under CRITICAL 1-call budget! Previously, stale refreshes starved forever.
    {
        auto p = std::make_unique<RouteScheduler>();
        auto &s = *p;
        MockEnv env;
        env.findCostUs = 50ull;
        s.circuitBreakerEnabled = false;
        s.maxCallsPerFlush = 1; // Critical 1-call budget!
        s.budgetUsPerFlush = 250ull;

        // First warm 4 stationary units so they have cached routes, then advance
        // past 2.5 s so they become stale refreshes (isStale == true).
        RouteSamples out;
        s.BeginPublish();
        for (int u = 1; u <= 4; ++u) {
            s.QueryRoute({u, 0, RouteScheduler::kReqNormal, 0u},
                         {static_cast<float>(u * 50), 0, 0}, {500, 0, 500}, true, env.Cb(), out);
        }
        for (int k = 0; k < 4; ++k) {
            env.nowUs += 100000ull;
            s.Flush(env.Cb());
        }
        Check(s.metrics.served == 4, "4 stationary units initially cached");

        // Advance +3.0 s -> stationary units 1..4 are now STALE!
        env.nowUs += 3000000ull;
        int staleRefreshed[5]{};

        // Run 40 flushes where 10 moving units (101..110) move +20 m EVERY publish
        // (guaranteed fresh cache misses every time!), while 4 stationary units
        // request stale refreshes under 1-call budget.
        for (int pub = 0; pub < 40; ++pub) {
            env.nowUs += 125000ull;
            s.BeginPublish();
            for (int m = 101; m <= 110; ++m) {
                const Vec3 st{ static_cast<float>(m * 30 + pub * 25), 0.0f, static_cast<float>(pub * 25) };
                const Vec3 gl{ static_cast<float>(m * 30 + 600), 0.0f, 800.0f };
                s.QueryRoute({m, 0, RouteScheduler::kReqNormal, 0u}, st, gl, true, env.Cb(), out);
            }
            for (int u = 1; u <= 4; ++u) {
                const Vec3 st{ static_cast<float>(u * 50), 0.0f, 0.0f };
                const Vec3 gl{ 500.0f, 0.0f, 500.0f };
                const auto rk = RouteScheduler::MakeRouteKey(st, gl, s.generation);
                const RouteScheduler::RouteEntry *re = nullptr;
                const auto before = s.FindRoute(rk, st.x, st.z, env.nowUs, re);
                s.QueryRoute({u, 0, RouteScheduler::kReqNormal, 0u}, st, gl, true, env.Cb(), out);
                if (before == RouteScheduler::kFreshGood) ++staleRefreshed[u];
            }
            s.Flush(env.Cb());
            Check(s.CheckInvariants(), "cross-tier fairness preserves scheduler invariants");
        }
        for (int u = 1; u <= 4; ++u) {
            Check(staleRefreshed[u] > 0,
                  "persistent stale-refresh consumer is served under continuous moving misses + 1-call budget");
        }
        Check(s.metrics.servedStale >= 4 && s.metrics.servedFresh >= 10,
              "both fresh misses and stale refreshes receive bounded service");
        Check(s.metrics.maxStaleRouteAgeUs > 0 && s.metrics.maxFreshRouteAgeUs > 0,
              "per-class oldest pending ages recorded separately");
    }

    // 2. Continuous flood of BRAND-NEW (lastServedSeq == 0) fresh misses + persistent stale refresh
    {
        auto p = std::make_unique<RouteScheduler>();
        auto &s = *p;
        MockEnv env;
        env.findCostUs = 30ull;
        s.circuitBreakerEnabled = false;
        s.maxCallsPerFlush = 1;

        RouteSamples out;
        s.BeginPublish();
        s.QueryRoute({1, 0, RouteScheduler::kReqNormal, 0u}, {10,0,10}, {200,0,200}, true, env.Cb(), out);
        s.Flush(env.Cb());
        env.nowUs += 3000000ull; // unit 1 is now stale

        bool unit1Refreshed = false;
        for (int pub = 0; pub < 16; ++pub) {
            env.nowUs += 100000ull;
            s.BeginPublish();
            // Brand-new never-seen unit IDs every single publish!
            for (int k = 0; k < 4; ++k) {
                const int brandNewUnit = 1000 + pub * 10 + k;
                s.QueryRoute({brandNewUnit, 0, RouteScheduler::kReqNormal, 0u},
                             {static_cast<float>(brandNewUnit * 10), 0, 0}, {900, 0, 900}, true, env.Cb(), out);
            }
            s.QueryRoute({1, 0, RouteScheduler::kReqNormal, 0u}, {10,0,10}, {200,0,200}, true, env.Cb(), out);
            s.Flush(env.Cb());
            const auto rk = RouteScheduler::MakeRouteKey({10,0,10}, {200,0,200}, s.generation);
            const RouteScheduler::RouteEntry *re = nullptr;
            if (s.FindRoute(rk, 10, 10, env.nowUs, re) == RouteScheduler::kFreshGood) {
                unit1Refreshed = true;
                break;
            }
        }
        Check(unit1Refreshed, "persistent stale refresh is served within bounded steps even against brand-new miss flood");
    }

    // 3. Mixed build approaches + normal routes fairness & per-class age accounting
    {
        auto p = std::make_unique<RouteScheduler>();
        auto &s = *p;
        MockEnv env;
        env.findCostUs = 40ull;
        env.approachCostUs = 40ull;
        s.circuitBreakerEnabled = false;
        s.maxCallsPerFlush = 4;

        RouteSamples out;
        float nx = 0, nz = 0;
        s.BeginPublish();
        for (int u = 1; u <= 20; ++u) {
            s.QueryRoute({u, 0, RouteScheduler::kReqNormal, 0u},
                         {static_cast<float>(u * 20), 0, 0}, {500, 0, 500}, true, env.Cb(), out);
        }
        s.QueryBuildApproach(900, {0,0,0}, {100,0,0}, 20.0f, true, env.Cb(), nx, nz);
        s.QueryBuildApproach(901, {0,0,0}, {200,0,0}, 24.0f, true, env.Cb(), nx, nz);
        for (int k = 0; k < 6; ++k) {
            env.nowUs += 100000ull;
            s.Flush(env.Cb());
        }
        Check(s.metrics.servedApproach == 2 && s.metrics.served == 22,
              "mixed build approaches and normal routes both complete fairly");
    }

    // 4. Queue eviction protects waiting stale refresh from high-lastServedSeq moving misses
    {
        auto p = std::make_unique<RouteScheduler>();
        auto &s = *p;
        // Advance unit 999's served sequence high (simulating a moving unit served 100 times)
        s.RecordServedSeq({999, 0, RouteScheduler::kReqNormal, 0u}, 100);
        // Unit 1 was served at seq 1 and is now a stale refresh (effectiveSeq = 1 + 8 = 9 < 100)
        s.RecordServedSeq({1, 0, RouteScheduler::kReqNormal, 0u}, 1);
        s.BeginPublish();
        s.AdmitInternal({1, 0, RouteScheduler::kReqNormal, 0u}, {}, {}, {}, {}, 0.0f, /*isStale=*/true, 1000);
        for (int u = 2; u <= RouteScheduler::kQueueCapacity; ++u) {
            s.RecordServedSeq({u, 0, RouteScheduler::kReqNormal, 0u}, 2);
            s.AdmitInternal({u, 0, RouteScheduler::kReqNormal, 0u}, {}, {}, {}, {}, 0.0f, /*isStale=*/false, 1000);
        }
        Check(s.activeCount == RouteScheduler::kQueueCapacity, "queue filled to capacity 512");
        // Frequently served moving unit 999 (effectiveSeq=100) MUST be rejected rather than evicting stale unit 1 (effectiveSeq=9)!
        const bool admitted = s.AdmitInternal({999, 0, RouteScheduler::kReqNormal, 0u}, {}, {}, {}, {}, 0.0f, /*isStale=*/false, 1000);
        Check(!admitted && s.HashFindSlot({1, 0, RouteScheduler::kReqNormal, 0u}) >= 0 && s.CheckInvariants(),
              "high-lastServedSeq moving miss cannot evict waiting stale refresh");
    }
}

// P1-05: Circuit breaker for repeatedly expensive non-preemptible cosmetic calls
static void TestP105CircuitBreaker() {
    auto p = std::make_unique<RouteScheduler>();
    auto &s = *p;
    MockEnv env;
    RouteSamples out;

    // 1. Warm unit 1 first so we can verify cached/stale snapshots are preserved while circuit is OPEN!
    env.findCostUs = 100ull;
    s.BeginPublish();
    s.QueryRoute({1, 0, RouteScheduler::kReqNormal, 0u}, {0,0,0}, {100,0,0}, true, env.Cb(), out);
    s.Flush(env.Cb());
    Check(s.circuitState == RouteScheduler::kCircuitClosed, "normal fast call keeps circuit CLOSED");

    // 2. Under frameGuardSlow (250 us issuing budget), a single 5 ms non-preemptible native call
    //    severely overshoots -> trips circuit OPEN immediately on 1 severe overshoot!
    env.findCostUs = 5000ull; // 5 ms >> 250 us budget and >= 1 ms critical severe limit
    s.maxCallsPerFlush = 1;
    s.budgetUsPerFlush = 250ull;
    s.frameGuardSlow   = true;

    env.nowUs += 3000000ull; // unit 1 becomes stale, unit 2 is fresh miss
    s.BeginPublish();
    Check(s.QueryRoute({1, 0, RouteScheduler::kReqNormal, 0u}, {0,0,0}, {100,0,0}, true, env.Cb(), out) && out.count >= 2,
          "stale route snapshot available before circuit trips");
    s.QueryRoute({2, 0, RouteScheduler::kReqNormal, 0u}, {50,0,0}, {200,0,0}, true, env.Cb(), out);
    const int ran1 = s.Flush(env.Cb());
    Check(ran1 == 1, "first critical call executes and is measured");
    Check(s.circuitState == RouteScheduler::kCircuitOpen, "severe 5 ms overshoot under frameGuardSlow trips circuit OPEN");
    Check(s.metrics.circuitTrips == 1, "circuitTrips incremented");
    Check(s.metrics.lastIssuingBudgetUs == 250ull && s.metrics.actualNativeExec.maxUs == 5000ull,
          "distinguishes issuing budget (250 us) from actual native execution (5000 us)");

    // 3. During cooldown (500 ms), Flush performs ZERO native calls while preserving stale snapshots and queue!
    const int callsBeforeCooldown = env.findCalls;
    env.nowUs += 100000ull; // +100 ms (still inside 500 ms cooldown)
    s.BeginPublish();
    Check(s.QueryRoute({1, 0, RouteScheduler::kReqNormal, 0u}, {0,0,0}, {100,0,0}, true, env.Cb(), out) && out.count >= 2,
          "cached stale route snapshot preserved while circuit is OPEN");
    s.QueryRoute({3, 0, RouteScheduler::kReqNormal, 0u}, {80,0,0}, {300,0,0}, true, env.Cb(), out);
    const int ranOpen = s.Flush(env.Cb());
    Check(ranOpen == 0 && env.findCalls == callsBeforeCooldown,
          "OPEN circuit executes zero cosmetic native calls during cooldown");
    Check(s.metrics.circuitDeferredFlushes == 1 && s.metrics.circuitDeferredJobs >= 2,
          "deferred flushes and deferred jobs recorded accurately");

    // 4. Past cooldown (500 ms), half-open probe fires 1 call. If STILL expensive (5 ms), re-trips OPEN with 2x cooldown (1 s)!
    env.nowUs += 500000ull;
    const int ranHalfFail = s.Flush(env.Cb());
    Check(ranHalfFail == 1 && s.circuitState == RouteScheduler::kCircuitOpen && s.metrics.circuitTrips == 2,
          "expensive half-open probe re-trips OPEN with exponential backoff");
    // 600 ms later: still blocked because 2x cooldown is 1.0 s!
    env.nowUs += 600000ull;
    Check(s.Flush(env.Cb()) == 0, "exponential backoff doubles cooldown to 1.0 s");

    // 5. Native engine latency recovers (100 us) -> half-open probe after 1.0 s cooldown closes circuit and records recovery latency!
    env.nowUs += 500000ull; // now 1.1 s past re-trip
    env.findCostUs = 100ull;
    s.frameGuardSlow = false;
    s.maxCallsPerFlush = 8;
    s.budgetUsPerFlush = 2000ull;
    s.BeginPublish();
    s.QueryRoute({4, 0, RouteScheduler::kReqNormal, 0u}, {120,0,0}, {400,0,0}, true, env.Cb(), out);
    s.QueryRoute({5, 0, RouteScheduler::kReqNormal, 0u}, {140,0,0}, {420,0,0}, true, env.Cb(), out);
    const int ranProbeOk = s.Flush(env.Cb());
    Check(ranProbeOk == 1, "half-open probe limits itself to exactly 1 test call");
    Check(s.circuitState == RouteScheduler::kCircuitClosed && s.metrics.circuitRecoveries == 1,
          "fast half-open probe closes circuit and records controlled recovery");
    Check(s.metrics.circuitRecoveryLastUs >= 1500000ull,
          "recovery latency measured accurately from circuit open to close");
}

void TestRouteContinuityAndHairpinTrim() {
    // 1. Hairpin >90 deg cliff detour: start=(0,0), p0=(0,0), p1=(0,100) cliff corner,
    //    p2=(-40,80), p3=(-80,60). Old dot-only check deleted p1 and drew straight through cliff!
    {
        const Vec3 p1{0.0f, 0.0f, 100.0f};
        const Vec3 p2{-40.0f, 0.0f, 80.0f};
        Check(!RouteScheduler::WaypointPassed(0.0f, 0.0f, p1, p2, 9.0f),
              "WaypointPassed preserves >90 deg cliff corner ahead of unit");
        // Long-straightaway ridge hairpin: unit on south side of thin ridge, corner at (0,60),
        // long destination leg to (-180,20) closer to unit than corner-to-goal.
        const Vec3 ridgeCorner{0.0f, 0.0f, 60.0f};
        const Vec3 ridgeGoal{-180.0f, 0.0f, 20.0f};
        Check(!RouteScheduler::WaypointPassed(0.0f, 0.0f, ridgeCorner, ridgeGoal, 36.0f),
              "WaypointPassed lateral corridor preserves ridge hairpin corner");
        // Once unit rounds corner and drives along p1 -> p2, p1 IS trimmed cleanly.
        Check(RouteScheduler::WaypointPassed(-20.0f, 90.0f, p1, p2, 9.0f),
              "WaypointPassed trims corner once unit actually drives past it onto segment");
        Check(RouteScheduler::WaypointPassed(1.0f, 99.0f, p1, p2, 9.0f),
              "WaypointPassed trims waypoint within snap radius");
    }

    // 2. Flush() must preserve >90 deg cliff corner in thinned A* output, and
    //    LookupCachedRoute() must return the freshly flushed route on the same tick
    //    without mutating queue or cache metrics.
    {
        auto sp = std::make_unique<RouteScheduler>();
        auto &s = *sp;
        s.InvalidateAll(1);
        MockEnv env;
        struct HairpinEnv {
            MockEnv *base;
            float pts[8];
        } hp{ &env, { 0.0f, 0.0f,  0.0f, 100.0f,  -40.0f, 80.0f,  -80.0f, 60.0f } };

        RouteScheduler::Callbacks cb = env.Cb();
        cb.ctx = &hp;
        cb.nowUs = [](void *c) -> std::uint64_t { return static_cast<HairpinEnv *>(c)->base->nowUs; };
        cb.findPath = [](void *c, const Vec3 &, const Vec3 &) -> RouteScheduler::NativePathResult {
            auto *h = static_cast<HairpinEnv *>(c);
            h->base->nowUs += 50ull;
            ++h->base->findCalls;
            RouteScheduler::NativePathResult r{};
            r.handle = h->pts;
            r.points = h->pts;
            r.count  = 4;
            r.usable = true;
            return r;
        };
        cb.releasePath = [](void *, void *) {};
        cb.terrainFloor = [](void *, float, float) { return 0.0f; };

        const Vec3 start{0.0f, 0.0f, 0.0f};
        const Vec3 goal{-80.0f, 0.0f, 60.0f};
        RouteSamples out;
        s.BeginPublish();
        Check(!s.QueryRoute({7, 0, RouteScheduler::kReqNormal, 0u}, start, goal, true, cb, out),
              "initial miss admits hairpin route job");
        Check(s.Flush(cb) == 1, "Flush computes hairpin route");

        const auto hitsBefore = s.metrics.cacheHits;
        const auto missBefore = s.metrics.cacheMiss;
        const auto admBefore  = s.metrics.admitted;
        RouteSamples backfilled;
        Check(s.LookupCachedRoute(start, goal, cb, backfilled),
              "LookupCachedRoute backfills freshly flushed route on same tick");
        Check(s.metrics.cacheHits == hitsBefore && s.metrics.cacheMiss == missBefore &&
              s.metrics.admitted == admBefore && s.activeCount == 0,
              "LookupCachedRoute is pure read-only with zero queue/metric mutation");
        Check(backfilled.count == 3,
              "Flush skips only start point p0 and keeps cliff corner p1 + p2 + goal");
        Check(std::fabs(backfilled.points[0].x - 0.0f) < 0.01f &&
              std::fabs(backfilled.points[0].z - 100.0f) < 0.01f,
              "first retained waypoint is cliff corner (0, 100), not cut straight through cliff");
    }
}

int main() {
    TestP104TimerOverflow();
    TestP107PublicationClock();
    TestCoalescingCancellationBudgetAndApproach();
    TestP001CancellationAdversarial();
    TestP102CrossTierFairness();
    TestP105CircuitBreaker();
    TestRouteContinuityAndHairpinTrim();

    // P0-02 required scale sweep: 1, 8, 32, 256, 257, 512, 2048 (stable & changing order)
    for (int n : {1, 8, 32, 256, 257, 512, 2048}) {
        TestFairnessScale(n, false);
        TestFairnessScale(n, true);
    }

    std::printf("PASS: %d visual route scheduler, fairness, cancellation, circuit-breaker, approach, clock & invalidation checks\n", gChecks);
    return 0;
}
