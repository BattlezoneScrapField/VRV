// Audit XI P0-01/P0-02/P0-03: FrameWindow percentile correctness, inclusive
// foreground workload with lifecycle classification, and coherent concurrent
// snapshots. Pure C++17, no Windows headers.
#include "PerformanceCapture.h"
#include <cstdio>
#include <cstdlib>
#include <thread>
#include <atomic>
#include <vector>

using namespace vrv::performance;

static int gChecks = 0;
static void Check(bool ok, const char *why) {
    ++gChecks;
    if (!ok) {
        std::fprintf(stderr, "FAIL FrameWindowTests: %s\n", why);
        std::exit(1);
    }
}

static FrameWindow::Summary Drain(const std::vector<std::uint64_t> &frames) {
    FrameWindow w;
    w.SetForeground(true);
    for (auto f : frames) w.Record(f);
    return w.Take();
}

static void CheckPercentileMonotonic(const FrameWindow::Summary &s, const char *why) {
    Check(s.p50Us <= s.p95Us, why);
    Check(s.p95Us <= s.p99Us, why);
    Check(s.p99Us <= s.p999Us, why);
}

int main() {
    // -----------------------------------------------------------------------
    // 1. P0-01: empty and single-sample percentiles (the exact audit repro)
    // -----------------------------------------------------------------------
    {
        FrameWindow w;
        w.SetForeground(true);
        w.Reset();
        auto empty = w.Take();
        Check(empty.presents == 0, "empty window has no presents");
        Check(empty.p50Us == 0.0 && empty.p99Us == 0.0 && empty.p999Us == 0.0,
              "empty window reports zero percentiles");
    }
    {
        FrameWindow w;
        w.SetForeground(true);
        w.Reset();
        w.Record(10000);
        auto s = w.Take();
        Check(s.presents == 1, "single sample counted once");
        Check(s.p50Us == 10500.0 && s.p99Us == 10500.0 && s.p999Us == 10500.0,
              "single 10 ms sample: nearest-rank picks its containing bin, not empty bin 500");
        Check(s.sumUs == 10000 && s.minUs == 10000 && s.maxUs == 10000,
              "single sample sum/min/max exact");
        Check(s.fps > 99.0 && s.fps < 101.0, "single sample fps uses the inclusive sum");
    }

    // -----------------------------------------------------------------------
    // 2. P0-01: sample sizes 0, 1, 2, 10, 99, 100, 101, 1000 and larger
    // -----------------------------------------------------------------------
    {
        const std::size_t sizes[] = {0, 1, 2, 10, 99, 100, 101, 1000, 5000};
        for (std::size_t n : sizes) {
            std::vector<std::uint64_t> frames(n, 10000);
            auto s = Drain(frames);
            Check(s.presents == n, "sample-size count matches recorded frames");
            if (n == 0) {
                Check(s.p50Us == 0.0 && s.p99Us == 0.0, "empty sample size reports zero");
            } else {
                Check(s.p50Us > 0.0 && s.p99Us > 0.0 && s.p999Us > 0.0,
                      "non-empty sample never selects an empty bin");
                Check(s.p50Us == 10500.0, "all-10 ms samples report the 10 ms bin upper edge");
                CheckPercentileMonotonic(s, "percentiles are monotonic");
                Check(s.fps > 99.0 && s.fps < 101.0, "all-10 ms samples sustain ~100 fps");
            }
        }
    }
    {
        // Mixed sizes: nearest rank never below the true order statistic.
        std::vector<std::uint64_t> frames;
        for (std::uint64_t i = 1; i <= 100; ++i) frames.push_back(i * 1000ull);
        auto s = Drain(frames);
        Check(s.presents == 100, "mixed sample count");
        Check(s.p50Us >= 50000.0 && s.p50Us <= 52000.0, "p50 conservative upper edge around the 50th sample");
        Check(s.p99Us >= 99000.0 && s.p99Us <= 100000.0, "p99 conservative upper edge around the 99th sample");
        CheckPercentileMonotonic(s, "mixed percentiles monotonic");
        Check(s.slow1AvgUs > s.p95Us, "slowest 1% mean is above p95");
        Check(s.slow1AvgFps > 0.0 && s.slow1AvgFps < s.fps, "slowest 1% mean FPS is below overall FPS");
    }

    // -----------------------------------------------------------------------
    // 3. P0-02: a genuine 1 s stall stays in the inclusive foreground metric
    // -----------------------------------------------------------------------
    {
        FrameWindow w;
        w.SetForeground(true);
        w.Reset();
        for (int i = 0; i < 100; ++i) w.Record(5000);
        w.Record(1000000);
        auto s = w.Take();
        Check(s.presents == 101, "inclusive foreground count is 101");
        Check(s.sumUs == 1500000ull, "inclusive foreground sum is 1.5 s");
        Check(s.maxUs == 1000000ull, "inclusive foreground max is the 1 s stall");
        Check(s.fps > 67.3 && s.fps < 67.4, "inclusive foreground FPS is ~67.33");
        Check(s.longFrames == 1, "the long frame is still counted");
        Check(s.trimmedPresents == 100, "trimmed diagnostic set excludes only the stall");
        Check(s.trimmedSumUs == 500000ull, "trimmed diagnostic sum is 0.5 s");
        Check(s.p99Us == 5500.0, "nearest-rank p99 over 101 samples lands on the 100th frame");
        Check(s.p999Us >= 1000000.0, "nearest-rank p99.9 lands on the 1 s stall");
    }
    {
        // Overflow bucket: a > 3456 ms frame is counted, not dropped.
        FrameWindow w;
        w.SetForeground(true);
        w.Reset();
        w.Record(4000000);
        w.Record(5000);
        auto s = w.Take();
        Check(s.presents == 2, "overflow frame counted");
        Check(s.sumUs == 4005000ull, "overflow frame contributes its exact duration");
        Check(s.maxUs == 4000000ull, "overflow frame max exact");
        Check(s.p999Us == 4000000.0, "overflow percentile reports the exact observed max");
    }

    // -----------------------------------------------------------------------
    // 4. P0-02: lifecycle classes are separate and transitions use evidence
    // -----------------------------------------------------------------------
    {
        FrameWindow w;
        w.Reset();
        w.SetState(FrameWindow::FrameClass::Foreground);
        for (int i = 0; i < 3; ++i) w.Record(5000);
        w.SetState(FrameWindow::FrameClass::Escape);
        for (int i = 0; i < 2; ++i) w.Record(350000);
        w.SetState(FrameWindow::FrameClass::Background);
        w.Record(200000);
        w.SetState(FrameWindow::FrameClass::Loading);
        w.Record(900000);
        w.SetState(FrameWindow::FrameClass::Unknown);
        w.Record(100000);
        auto s = w.Take();
        using FC = FrameWindow::FrameClass;
        auto count = [&](FC c) { return s.classes[static_cast<int>(c)].presents; };
        Check(count(FC::Foreground) == 3, "foreground class count");
        Check(count(FC::Escape) == 2, "escape class count");
        Check(count(FC::Background) == 1, "background class count");
        Check(count(FC::Loading) == 1, "loading class count");
        Check(count(FC::Unknown) == 1, "unknown class count");
        Check(s.presents == 3, "legacy foreground projection uses only gameplay frames");
        Check(s.skipped == 5, "non-foreground total is reported separately");
        Check(s.maxUs == 5000, "foreground max excludes menu/background frames");
        Check(s.longFrames == 0, "foreground long-frame count excludes menu frames");
    }
    {
        // Explicit lifecycle marking classifies transition frames, not duration.
        FrameWindow w;
        w.Reset();
        w.SetState(FrameWindow::FrameClass::Foreground);
        w.MarkTransition(2);
        w.Record(1000000);
        w.Record(1000000);
        w.Record(1000000);
        auto s = w.Take();
        using FC = FrameWindow::FrameClass;
        Check(s.classes[static_cast<int>(FC::Transition)].presents == 2,
              "two marked frames are transition class");
        Check(s.classes[static_cast<int>(FC::Foreground)].presents == 1,
              "the third frame is foreground");
        Check(s.presents == 1 && s.maxUs == 1000000ull,
              "the marked transition stall never enters the primary foreground metric");
    }

    // -----------------------------------------------------------------------
    // 5. P0-03: coherent concurrent snapshots and rollover accounting
    // -----------------------------------------------------------------------
    {
        FrameWindow w;
        w.SetForeground(true);
        w.Reset();
        std::atomic<bool> stop{false};
        std::atomic<std::uint64_t> produced{0};
        std::thread producer([&] {
            while (!stop.load(std::memory_order_relaxed)) {
                w.Record(10000);
                produced.fetch_add(1, std::memory_order_relaxed);
            }
        });
        int nonEmpty = 0, inconsistent = 0;
        for (int i = 0; i < 100000; ++i) {
            auto s = w.Take();
            if (s.presents == 0) continue;
            ++nonEmpty;
            if (s.sumUs != s.presents * 10000ull) ++inconsistent;
            if (s.minUs != 10000ull || s.maxUs != 10000ull) ++inconsistent;
            if (s.fps < 99.0 || s.fps > 101.0) ++inconsistent;
        }
        stop.store(true, std::memory_order_relaxed);
        producer.join();
        auto rest = w.Take();
        // Every produced frame was either drained by a Take or is in `rest`;
        // no frame may be lost or double counted.
        Check(nonEmpty > 0, "concurrent stress produced non-empty snapshots");
        Check(inconsistent == 0, "every taken snapshot is internally coherent (count/sum/min/max/fps)");
        Check(rest.presents <= produced.load(std::memory_order_relaxed),
              "final drain does not invent frames");
    }
    {
        // Exact rollover accounting without Take racing a live producer.
        FrameWindow w;
        w.SetForeground(true);
        w.Reset();
        std::uint64_t recorded = 0;
        std::uint64_t drained = 0;
        for (int round = 0; round < 100; ++round) {
            for (int i = 0; i < 37; ++i) { w.Record(7000); ++recorded; }
            auto s = w.Take();
            drained += s.presents;
            Check(s.presents == 37, "each rollover window drains exactly its own frames");
            Check(s.sumUs == 37ull * 7000ull, "rollover window sum consistent");
        }
        auto tail = w.Take();
        drained += tail.presents;
        Check(tail.presents == 0, "drained window is empty after Take");
        Check(drained == recorded, "no frame lost or double counted across rollover");
    }
    {
        // Concurrent reset: epoch advances, no crash, quiescent window empties.
        FrameWindow w;
        w.SetForeground(true);
        w.Reset();
        const std::uint64_t epoch0 = w.Epoch();
        std::thread producer([&] {
            for (int i = 0; i < 20000; ++i) w.Record(5000);
        });
        for (int i = 0; i < 200; ++i) w.Reset();
        producer.join();
        Check(w.Epoch() > epoch0, "Reset advances the lifecycle epoch");
        (void)w.Take();
        w.Reset();
        auto s = w.Take();
        Check(s.presents == 0 && s.sumUs == 0, "quiescent window is empty after Reset");
    }

    // -----------------------------------------------------------------------
    // 6. SAIHANDOFF XV P0-05: re-arming a recording trace must not clear
    //    FrameWindow. Update() calls ArmPerformance() every mission turn; the
    //    old ResetTelemetry() path left 1-3 frames per 10 s window and
    //    10,000+ TPS. Only Configured -> Recording may reset telemetry.
    // -----------------------------------------------------------------------
    {
        PresentTrace trace;
        trace.Configure(std::filesystem::path("unused-frame-window-test.csv"), 10);
        Check(trace.Arm(), "first Arm transitions Configured -> Recording");
        frameWindow.SetForeground(true);
        for (int i = 0; i < 37; ++i) frameWindow.Record(10000);
        Check(!trace.Arm(), "second Arm is a no-op while Recording");
        Check(!trace.Arm(), "repeated Arm is a no-op while Recording");
        Check(trace.Active(), "trace stays active after repeated Arm");
        auto s = frameWindow.Take();
        Check(s.presents == 37, "repeated Arm does not clear the accumulated FrameWindow");
        Check(s.sumUs == 37ull * 10000ull, "repeated Arm preserves the frame sum");
        Check(s.fps > 99.0 && s.fps < 101.0, "repeated Arm preserves a ~100 fps window");
    }

    std::printf("PASS FrameWindowTests (%d checks)\n", gChecks);
    return 0;
}
