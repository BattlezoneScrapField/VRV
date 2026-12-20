#pragma once
// P1-04 / P1-08 (Recursive Audit IV–V): Separates:
//   (A) Always-available lock-free Present timing telemetry (zero mutex, zero
//       allocation, zero filesystem I/O; feeds FrameGuard & FrameAttribution
//       even when VRV_PERF_CAPTURE CSV recording is disabled or finished).
//   (B) Optional bounded CSV recording (Configure / Arm / Take / Save).
//
// Audit V P1-08 hardening:
//   - Tracks DXGI IDXGISwapChain* identity (`swapChainId`) to automatically
//     reset cadence anchors on swap-chain / device recreation (never emitting
//     a bogus multi-second frame time across Alt+Enter or device reset).
//   - Resets BOTH telemetry AND CSV cadence anchors on failed Present or
//     DXGI_STATUS_OCCLUDED so focus/occlusion recovery produces clean deltas.
//   - Tracks swap-chain resets, failed Presents, and occlusions cleanly.

#include <atomic>
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <filesystem>
#include <mutex>
#include <thread>
#include <utility>
#include <vector>

namespace vrv { namespace performance {

struct PresentTelemetrySample {
    std::uint64_t timestampUs = 0;
    std::uint64_t frameUs     = 0;
    std::uint64_t presentUs   = 0;
    std::uintptr_t swapChain  = 0;
    bool          hasFrame    = false; // true once >= 2 consecutive valid presents seen on same swap chain
    bool          swapChanged = false; // true on first present of a new swap-chain identity
};

// Audit XI (P0-01/P0-02/P0-03): always-on, bounded, *coherent* continuous frame
// distribution. The render thread records every successful Present interval;
// the mission UI tick drains one wall-time window. Fixed bins keep it
// allocation- and I/O-free:
//   0 .. 32 ms    0.5 ms bins
//   32 .. 128 ms  2 ms bins
//   128 .. 384 ms 8 ms bins
//   384 .. 1408 ms 32 ms bins
//   1408 .. 3456 ms 128 ms bins
//   above 3456 ms a single counted overflow bucket (never silently dropped)
//
// Percentiles use the nearest-rank definition: p = the smallest observed
// interval whose rank reaches ceil(p/100 * N), at least 1. A histogram bin is
// reported by its upper edge, so a percentile is the conservative upper bound
// of the containing bin (never an empty lower bin, never false precision).
// `low1Fps` / `low01Fps` are the *percentile-equivalent* frame rates of p99 /
// p99.9; `slow1AvgUs` / `slow01AvgUs` are the separately labelled histogram
// estimate of the mean interval of the slowest 1% / 0.1% of frames.
//
// Every frame is recorded in exactly one lifecycle class. The primary release
// metric is the INCLUSIVE foreground gameplay distribution: multi-second
// gameplay stalls stay in count/sum/max/FPS and the histogram; they are not
// reclassified by duration. A separately labelled trimmed foreground set
// (< 500 ms) is kept for diagnostics only and is never the primary metric.
// Transitions are classified by explicit lifecycle evidence (the UI tick marks
// an observed Escape/focus/loading/world change), never by duration.
//
// Coherence: the producer writes one of two window buffers, the consumer
// drains the other. A producer that loses an ownership swap re-checks the
// active index before committing its frame and retries, so no frame is lost
// or double-counted across rollover and no producer ever writes into a buffer
// the consumer is draining. The consumer's brief ownership wait happens on the
// 10 s reporting cadence only; the render path never blocks.
class FrameWindow {
public:
    static constexpr int kBinCount = 192;
    static constexpr std::uint64_t kMinFrameUs = 500000;
    static constexpr int kClassCount = 6;

    enum class FrameClass : std::uint8_t {
        Foreground = 0, // focused, not Escape, active world
        Escape,         // foreground Escape menu
        Background,     // unfocused / occluded
        Loading,        // mission setup / load / transition to gameplay
        Transition,     // explicit lifecycle change frames
        Unknown,        // before the first UI classification
        Count
    };
    static const char *FrameClassName(FrameClass c) noexcept {
        switch(c) {
        case FrameClass::Foreground: return "fg";
        case FrameClass::Escape:     return "esc";
        case FrameClass::Background: return "bg";
        case FrameClass::Loading:    return "load";
        case FrameClass::Transition: return "trans";
        default:                     return "unknown";
        }
    }

    // UI-owned current classification; the render thread reads it at Record.
    void SetState(FrameClass c) noexcept { state_.store(c, std::memory_order_relaxed); }
    FrameClass State() const noexcept { return state_.load(std::memory_order_relaxed); }
    // Legacy helper: foreground gameplay vs background.
    void SetForeground(bool foreground) noexcept {
        SetState(foreground ? FrameClass::Foreground : FrameClass::Background);
    }
    // Explicit lifecycle evidence: the UI tick observed an Escape/focus/loading/
    // world change. Classify the next few frames (the ones straddling the
    // change) as Transition instead of guessing from duration.
    void MarkTransition(unsigned frames = 2) noexcept { transitionFrames_.store(frames, std::memory_order_relaxed); }
    std::uint64_t Epoch() const noexcept { return epoch_.load(std::memory_order_acquire); }

    static int BinOf(std::uint64_t frameUs) noexcept {
        if(frameUs < 32000ull) return static_cast<int>(frameUs / 500ull);
        if(frameUs < 128000ull) return 64 + static_cast<int>((frameUs - 32000ull) / 2000ull);
        if(frameUs < 384000ull) return 112 + static_cast<int>((frameUs - 128000ull) / 8000ull);
        if(frameUs < 1408000ull) return 144 + static_cast<int>((frameUs - 384000ull) / 32000ull);
        if(frameUs < 3456000ull) return 176 + static_cast<int>((frameUs - 1408000ull) / 128000ull);
        return kBinCount; // overflow
    }

    static std::uint64_t BinUpperUs(int bin) noexcept {
        if(bin < 64) return static_cast<std::uint64_t>(bin + 1) * 500ull;
        if(bin < 112) return 32000ull + static_cast<std::uint64_t>(bin - 64 + 1) * 2000ull;
        if(bin < 144) return 128000ull + static_cast<std::uint64_t>(bin - 112 + 1) * 8000ull;
        if(bin < 176) return 384000ull + static_cast<std::uint64_t>(bin - 144 + 1) * 32000ull;
        if(bin < kBinCount) return 1408000ull + static_cast<std::uint64_t>(bin - 176 + 1) * 128000ull;
        return 3456000ull;
    }

    struct ClassSummary {
        std::uint64_t presents = 0, sumUs = 0, minUs = 0, maxUs = 0;
        std::uint64_t longFrames = 0, longSumUs = 0, longMaxUs = 0;
        std::uint64_t overflowFrames = 0, overflowMaxUs = 0;
        double fps = 0.0;
        double p50Us = 0.0, p95Us = 0.0, p99Us = 0.0, p999Us = 0.0;
    };

    struct Summary {
        // Whole drained wall window (first..last recorded frame).
        std::uint64_t windowStartUs = 0, windowEndUs = 0, intervalUs = 0;
        std::uint64_t epoch = 0;
        // Per lifecycle class, inclusive distributions.
        ClassSummary classes[kClassCount]{};
        // Legacy foreground projection (inclusive).
        std::uint64_t presents = 0, sumUs = 0, minUs = 0, maxUs = 0;
        std::uint64_t skipped = 0, longFrames = 0;
        double fps = 0.0, p50Us = 0.0, p95Us = 0.0, p99Us = 0.0, p999Us = 0.0;
        double low1Fps = 0.0, low01Fps = 0.0;   // percentile-equivalent
        double slow1AvgUs = 0.0, slow1AvgFps = 0.0;   // histogram estimate
        double slow01AvgUs = 0.0, slow01AvgFps = 0.0; // histogram estimate
        // Separately labelled diagnostics: foreground frames < 500 ms only.
        std::uint64_t trimmedPresents = 0, trimmedSumUs = 0, trimmedMaxUs = 0;
    };

    // Explicit mission/lifecycle reset: drains both buffers coherently, bumps
    // the lifecycle epoch and re-anchors the window. Never called per frame.
    void Reset() noexcept {
        for(int pass = 0; pass < 2; ++pass) {
            const int old = active_.fetch_xor(1, std::memory_order_acq_rel);
            WaitIdle(old);
            buf_[old] = WindowState{};
        }
        epoch_.fetch_add(1, std::memory_order_acq_rel);
        transitionFrames_.store(0, std::memory_order_relaxed);
    }

    void Record(std::uint64_t frameUs) noexcept {
        if(frameUs == 0) return;
        FrameClass cls = state_.load(std::memory_order_relaxed);
        unsigned pending = transitionFrames_.load(std::memory_order_relaxed);
        while(pending > 0 && !transitionFrames_.compare_exchange_weak(pending, pending - 1, std::memory_order_relaxed)) {}
        if(pending > 0) cls = FrameClass::Transition;
        const std::uint64_t now = NowUs();
        for(;;) {
            const int idx = active_.load(std::memory_order_acquire);
            inflight_[idx].fetch_add(1, std::memory_order_acq_rel);
            if(active_.load(std::memory_order_acquire) != idx) {
                inflight_[idx].fetch_sub(1, std::memory_order_acq_rel);
                continue; // ownership swapped: retry on the new active buffer
            }
            AddFrame(buf_[idx], static_cast<int>(cls), frameUs, now);
            inflight_[idx].fetch_sub(1, std::memory_order_release);
            return;
        }
    }

    Summary Take() noexcept {
        // The exchange returns the buffer that was receiving frames; the other
        // buffer was drained and zeroed by the previous Take/Reset.
        const int old = active_.fetch_xor(1, std::memory_order_acq_rel);
        WaitIdle(old);
        Summary out = Summarize(buf_[old]);
        buf_[old] = WindowState{};
        out.epoch = epoch_.load(std::memory_order_acquire);
        return out;
    }

private:
    static std::uint64_t NowUs() noexcept {
        return static_cast<std::uint64_t>(std::chrono::duration_cast<std::chrono::microseconds>(
            std::chrono::steady_clock::now().time_since_epoch()).count());
    }

    struct ClassData {
        std::uint64_t bins[kBinCount]{};
        std::uint64_t count = 0, sumUs = 0, minUs = 0, maxUs = 0;
        std::uint64_t longCount = 0, longSumUs = 0, longMaxUs = 0;
        std::uint64_t overflowCount = 0, overflowMaxUs = 0;
        std::uint64_t trimmedCount = 0, trimmedSumUs = 0, trimmedMaxUs = 0;
    };
    struct WindowState {
        ClassData cls[kClassCount]{};
        std::uint64_t firstUs = 0, lastUs = 0;
    };

    static void AddFrame(WindowState &w, int cls, std::uint64_t frameUs, std::uint64_t nowUs) noexcept {
        if(cls < 0 || cls >= kClassCount) cls = static_cast<int>(FrameClass::Unknown);
        if(w.firstUs == 0) w.firstUs = nowUs;
        w.lastUs = nowUs;
        ClassData &d = w.cls[cls];
        const int bin = BinOf(frameUs);
        if(bin < kBinCount) ++d.bins[bin];
        else {
            ++d.overflowCount;
            if(frameUs > d.overflowMaxUs) d.overflowMaxUs = frameUs;
        }
        ++d.count;
        d.sumUs += frameUs;
        if(d.minUs == 0 || frameUs < d.minUs) d.minUs = frameUs;
        if(frameUs > d.maxUs) d.maxUs = frameUs;
        if(frameUs >= kMinFrameUs) {
            ++d.longCount;
            d.longSumUs += frameUs;
            if(frameUs > d.longMaxUs) d.longMaxUs = frameUs;
        } else {
            ++d.trimmedCount;
            d.trimmedSumUs += frameUs;
            if(frameUs > d.trimmedMaxUs) d.trimmedMaxUs = frameUs;
        }
    }

    static std::uint64_t NearestRank(const ClassData &d, double fraction) noexcept {
        if(d.count == 0) return 0;
        // ceil(fraction * N), at least 1: a percentile always names a real rank.
        const long double scaled = static_cast<long double>(fraction) * static_cast<long double>(d.count);
        std::uint64_t target = static_cast<std::uint64_t>(scaled);
        if(static_cast<long double>(target) < scaled) ++target;
        if(target < 1) target = 1;
        if(target > d.count) target = d.count;
        std::uint64_t seen = 0;
        for(int i = 0; i < kBinCount; ++i) {
            seen += d.bins[i];
            if(seen >= target) return BinUpperUs(i);
        }
        // The remaining ranks are the overflow bucket; report the exact maximum.
        return d.overflowMaxUs;
    }

    static ClassSummary SummarizeClass(const ClassData &d) noexcept {
        ClassSummary s;
        s.presents = d.count;
        s.sumUs = d.sumUs;
        s.minUs = d.minUs;
        s.maxUs = d.maxUs;
        s.longFrames = d.longCount;
        s.longSumUs = d.longSumUs;
        s.longMaxUs = d.longMaxUs;
        s.overflowFrames = d.overflowCount;
        s.overflowMaxUs = d.overflowMaxUs;
        if(d.count > 0 && d.sumUs > 0)
            s.fps = static_cast<double>(d.count) * 1000000.0 / static_cast<double>(d.sumUs);
        s.p50Us = static_cast<double>(NearestRank(d, 0.50));
        s.p95Us = static_cast<double>(NearestRank(d, 0.95));
        s.p99Us = static_cast<double>(NearestRank(d, 0.99));
        s.p999Us = static_cast<double>(NearestRank(d, 0.999));
        return s;
    }

    // Histogram estimate of the mean interval of the slowest `fraction` of the
    // inclusive samples. Computed from bin upper edges (conservative) and
    // explicitly labelled as an estimate; never reported as an exact mean.
    static double SlowestAverageUs(const ClassData &d, double fraction) noexcept {
        if(d.count == 0) return 0.0;
        const long double scaled = static_cast<long double>(fraction) * static_cast<long double>(d.count);
        std::uint64_t want = static_cast<std::uint64_t>(scaled);
        if(want < 1) want = 1;
        if(want > d.count) want = d.count;
        std::uint64_t remaining = want;
        long double sum = 0.0L;
        for(int i = kBinCount - 1; i >= 0 && remaining > 0; --i) {
            const std::uint64_t take = d.bins[i] < remaining ? d.bins[i] : remaining;
            sum += static_cast<long double>(take) * static_cast<long double>(BinUpperUs(i));
            remaining -= take;
        }
        if(remaining > 0) sum += static_cast<long double>(remaining) * static_cast<long double>(d.overflowMaxUs);
        return want ? static_cast<double>(sum / static_cast<long double>(want)) : 0.0;
    }

    static Summary Summarize(const WindowState &w) noexcept {
        Summary out;
        out.windowStartUs = w.firstUs;
        out.windowEndUs = w.lastUs;
        out.intervalUs = (w.firstUs != 0 && w.lastUs >= w.firstUs) ? (w.lastUs - w.firstUs) : 0;
        std::uint64_t skipped = 0;
        for(int c = 0; c < kClassCount; ++c) {
            out.classes[c] = SummarizeClass(w.cls[c]);
            if(c != static_cast<int>(FrameClass::Foreground)) skipped += w.cls[c].count;
        }
        const ClassData &fg = w.cls[static_cast<int>(FrameClass::Foreground)];
        out.presents = fg.count;
        out.sumUs = fg.sumUs;
        out.minUs = fg.minUs;
        out.maxUs = fg.maxUs;
        out.longFrames = fg.longCount;
        out.skipped = skipped;
        out.fps = out.classes[static_cast<int>(FrameClass::Foreground)].fps;
        out.p50Us = out.classes[static_cast<int>(FrameClass::Foreground)].p50Us;
        out.p95Us = out.classes[static_cast<int>(FrameClass::Foreground)].p95Us;
        out.p99Us = out.classes[static_cast<int>(FrameClass::Foreground)].p99Us;
        out.p999Us = out.classes[static_cast<int>(FrameClass::Foreground)].p999Us;
        // Percentile-equivalent FPS: the rate implied by the p99/p99.9 interval.
        out.low1Fps = out.p99Us > 0.0 ? 1000000.0 / out.p99Us : 0.0;
        out.low01Fps = out.p999Us > 0.0 ? 1000000.0 / out.p999Us : 0.0;
        // Separately labelled average of the slowest 1% / 0.1% of frames.
        out.slow1AvgUs = SlowestAverageUs(fg, 0.01);
        out.slow1AvgFps = out.slow1AvgUs > 0.0 ? 1000000.0 / out.slow1AvgUs : 0.0;
        out.slow01AvgUs = SlowestAverageUs(fg, 0.001);
        out.slow01AvgFps = out.slow01AvgUs > 0.0 ? 1000000.0 / out.slow01AvgUs : 0.0;
        out.trimmedPresents = fg.trimmedCount;
        out.trimmedSumUs = fg.trimmedSumUs;
        out.trimmedMaxUs = fg.trimmedMaxUs;
        return out;
    }

    void WaitIdle(int idx) noexcept {
        while(inflight_[idx].load(std::memory_order_acquire) != 0) {
            std::this_thread::yield();
        }
    }

    WindowState buf_[2]{};
    std::atomic<int> active_{0};
    std::atomic<unsigned> inflight_[2]{};
    std::atomic<std::uint64_t> epoch_{1};
    std::atomic<FrameClass> state_{FrameClass::Unknown};
    std::atomic<unsigned> transitionFrames_{0};
};

inline FrameWindow frameWindow;

class PresentTrace {
    using Clock = std::chrono::steady_clock;
    struct Sample { std::uint64_t elapsed, frame, present; };
    static constexpr std::size_t kMaxSamples = 262144;
    enum class State { Idle, Configured, Recording, Complete };

public:
    using ClockFn = std::uint64_t (*)();

private:
    static std::uint64_t DefaultNowUs() noexcept {
        return static_cast<std::uint64_t>(
            std::chrono::duration_cast<std::chrono::microseconds>(Clock::now().time_since_epoch()).count());
    }

    // (A) Always-on lightweight telemetry state (DXGI Present thread, lock-free).
    std::atomic<ClockFn> clock_{&DefaultNowUs};
    std::atomic<std::uint64_t> teleBeforeUs_{0};
    std::atomic<std::uint64_t> telePrevUs_{0};
    std::atomic<std::uint64_t> teleLastFrameUs_{0};
    std::atomic<std::uint64_t> teleLastPresentUs_{0};
    std::atomic<std::uint64_t> teleLastTimestampUs_{0};
    std::atomic<std::uint64_t> teleSampleCount_{0};
    std::atomic<std::uintptr_t> teleSwapChainId_{0};
    std::atomic<std::uint64_t> teleSwapChanges_{0};
    std::atomic<std::uint64_t> teleFailedPresents_{0};
    std::atomic<std::uint64_t> teleOccludedPresents_{0};
    std::atomic<bool> telePendingSwapChange_{false};

    // (B) Optional bounded CSV recording state (locked only while Recording/Configure/Take).
    std::mutex mutex_;
    std::atomic<State> state_{State::Idle};
    std::filesystem::path path_;
    std::vector<Sample> samples_;
    std::uint64_t csvElapsedUs_ = 0, csvPrevUs_ = 0, csvBeforeUs_ = 0;
    std::uint64_t csvDurationUs_ = 0;
    std::uintptr_t csvSwapChainId_ = 0;
    bool capped_ = false;

    std::uint64_t NowUs() const noexcept {
        const ClockFn fn = clock_.load(std::memory_order_relaxed);
        return fn ? fn() : DefaultNowUs();
    }

public:
    struct Output {
        std::filesystem::path path;
        std::vector<Sample> samples;
        bool complete = false, capped = false;

        bool Save() const {
            FILE* file = nullptr;
#if defined(_WIN32)
            if(_wfopen_s(&file, path.c_str(), L"wbx") || !file) return false;
#else
            file = std::fopen(path.c_str(), "wbx");
            if(!file) return false;
#endif
            bool ok = std::fputs("elapsed_us,frame_us,present_us\n", file) >= 0;
            for(const auto& sample : samples) {
                if(!ok) break;
                ok = std::fprintf(file, "%llu,%llu,%llu\n",
                    static_cast<unsigned long long>(sample.elapsed), static_cast<unsigned long long>(sample.frame),
                    static_cast<unsigned long long>(sample.present)) > 0;
            }
            if(std::fclose(file)) ok = false;
            return ok;
        }
    };

    void SetClock(ClockFn fn) noexcept {
        clock_.store(fn ? fn : &DefaultNowUs, std::memory_order_relaxed);
    }

    // Reset continuous cadence anchor (e.g. mission transitions, device reset,
    // or explicit focus/pause discontinuity) without touching CSV configuration.
    void ResetTelemetry() noexcept {
        teleBeforeUs_.store(0, std::memory_order_relaxed);
        telePrevUs_.store(0, std::memory_order_relaxed);
        teleSwapChainId_.store(0, std::memory_order_relaxed);
        telePendingSwapChange_.store(false, std::memory_order_relaxed);
        frameWindow.Reset();
    }

    PresentTelemetrySample LatestTelemetry() const noexcept {
        PresentTelemetrySample s{};
        s.timestampUs = teleLastTimestampUs_.load(std::memory_order_relaxed);
        s.frameUs     = teleLastFrameUs_.load(std::memory_order_relaxed);
        s.presentUs   = teleLastPresentUs_.load(std::memory_order_relaxed);
        s.swapChain   = teleSwapChainId_.load(std::memory_order_relaxed);
        s.hasFrame    = s.frameUs > 0 && s.timestampUs > 0;
        return s;
    }

    std::uint64_t TelemetryCount() const noexcept { return teleSampleCount_.load(std::memory_order_relaxed); }
    std::uint64_t SwapChainResetCount() const noexcept { return teleSwapChanges_.load(std::memory_order_relaxed); }
    std::uint64_t FailedPresentCount() const noexcept { return teleFailedPresents_.load(std::memory_order_relaxed); }
    std::uint64_t OccludedPresentCount() const noexcept { return teleOccludedPresents_.load(std::memory_order_relaxed); }
    std::uintptr_t CurrentSwapChainId() const noexcept { return teleSwapChainId_.load(std::memory_order_relaxed); }

    void Configure(const std::filesystem::path& path, unsigned seconds) {
        if(path.empty() || !seconds || seconds > 1800) return;
        const std::lock_guard<std::mutex> lock(mutex_);
        if(state_ != State::Idle) return;
        samples_.reserve(kMaxSamples);
        path_ = path;
        csvDurationUs_ = static_cast<std::uint64_t>(seconds) * 1000000ULL;
        csvSwapChainId_ = 0;
        state_ = State::Configured;
    }
    bool Arm() noexcept {
        State expected = State::Configured;
        // SAIHANDOFF XV P0-05: re-arming is called from every mission Update()
        // turn while world 0 is active. Only the Configured -> Recording
        // transition may reset telemetry; an unconditional ResetTelemetry()
        // here cleared the FrameWindow every turn (1-3 frames per 10 s window
        // and impossible 10,000+ TPS). Re-arming an active/complete trace must
        // leave the accumulated window untouched.
        if(!state_.compare_exchange_strong(expected, State::Recording)) return false;
        ResetTelemetry();
        return true;
    }
    bool Active() const noexcept { return state_.load(std::memory_order_relaxed) == State::Recording; }
    bool Complete() const noexcept { return state_.load(std::memory_order_relaxed) == State::Complete; }

    void Begin(bool testPresent, std::uintptr_t swapChainId = 0) noexcept {
        const std::uint64_t now = testPresent ? 0 : NowUs();
        // Always-on lightweight path (lock-free, excludes DXGI_PRESENT_TEST).
        bool swapChanged = false;
        if(!testPresent && swapChainId != 0) {
            const std::uintptr_t prevChain = teleSwapChainId_.exchange(swapChainId, std::memory_order_relaxed);
            if(prevChain != 0 && prevChain != swapChainId) {
                // Swap-chain / device recreation: drop cadence anchor so next frame
                // does not fabricate a multi-second spike across device reset.
                telePrevUs_.store(0, std::memory_order_relaxed);
                teleSwapChanges_.fetch_add(1, std::memory_order_relaxed);
                swapChanged = true;
            }
        }
        telePendingSwapChange_.store(swapChanged, std::memory_order_relaxed);
        teleBeforeUs_.store(now, std::memory_order_relaxed);

        // Optional CSV recording path.
        if(Active()) {
            const std::lock_guard<std::mutex> lock(mutex_);
            if(Active()) {
                if(!testPresent && swapChainId != 0) {
                    if(csvSwapChainId_ != 0 && csvSwapChainId_ != swapChainId) {
                        csvPrevUs_ = 0;
                    }
                    csvSwapChainId_ = swapChainId;
                }
                csvBeforeUs_ = now;
            }
        }
    }

    bool End(bool presented,
             std::uint64_t* outFrameUs = nullptr,
             std::uint64_t* outPresentUs = nullptr,
             PresentTelemetrySample* outTelemetry = nullptr,
             bool occluded = false) noexcept {
        const std::uint64_t after = NowUs();

        // (A) Always-on lightweight telemetry path (zero mutex, zero alloc).
        bool teleValid = false;
        PresentTelemetrySample sample{};
        sample.swapChain   = teleSwapChainId_.load(std::memory_order_relaxed);
        sample.swapChanged = telePendingSwapChange_.exchange(false, std::memory_order_relaxed);
        const std::uint64_t teleBefore = teleBeforeUs_.exchange(0, std::memory_order_relaxed);
        if(teleBefore != 0) {
            if(!presented) {
                // Failed present / DXGI_STATUS_OCCLUDED / device reset: drop cadence
                // anchor so the next present after recovery does not fabricate a huge gap.
                telePrevUs_.store(0, std::memory_order_relaxed);
                if(occluded) teleOccludedPresents_.fetch_add(1, std::memory_order_relaxed);
                else         teleFailedPresents_.fetch_add(1, std::memory_order_relaxed);
            } else {
                const std::uint64_t pUs = (after >= teleBefore) ? (after - teleBefore) : 0;
                const std::uint64_t prev = telePrevUs_.exchange(after, std::memory_order_relaxed);
                sample.timestampUs = after;
                sample.presentUs   = pUs;
                if(prev != 0 && after >= prev) {
                    sample.frameUs  = after - prev;
                    sample.hasFrame = true;
                }
                teleLastPresentUs_.store(sample.presentUs, std::memory_order_relaxed);
                teleLastTimestampUs_.store(sample.timestampUs, std::memory_order_relaxed);
                if(sample.hasFrame) {
                    teleLastFrameUs_.store(sample.frameUs, std::memory_order_relaxed);
                    // Audit X P0-E01: every foreground gameplay Present joins
                    // the bounded 10 s distribution without any allocation,
                    // mutex or I/O on the render thread.
                    frameWindow.Record(sample.frameUs);
                }
                teleSampleCount_.fetch_add(1, std::memory_order_relaxed);
                teleValid = true;
            }
        }
        if(outTelemetry) *outTelemetry = sample;
        if(teleValid) {
            if(outPresentUs) *outPresentUs = sample.presentUs;
            if(outFrameUs)   *outFrameUs   = sample.frameUs;
        }

        // (B) Optional CSV recording path (only when Recording).
        if(Active()) {
            const std::lock_guard<std::mutex> lock(mutex_);
            if(Active() && csvBeforeUs_ != 0) {
                const std::uint64_t before = csvBeforeUs_;
                csvBeforeUs_ = 0;
                if(!presented) {
                    // On explicit occlusion (Alt-Tab / minimized), drop CSV cadence
                    // anchor so focus recovery never injects a multi-second spike.
                    // Single transient failed presents are excluded from samples while
                    // preserving contiguous wall cadence to the next valid present.
                    if(occluded) csvPrevUs_ = 0;
                } else {
                    if(csvPrevUs_ != 0 && after >= csvPrevUs_) {
                        const std::uint64_t fUs = after - csvPrevUs_;
                        const std::uint64_t pUs = (after >= before) ? (after - before) : 0;
                        csvElapsedUs_ += fUs;
                        samples_.push_back({csvElapsedUs_, fUs, pUs});
                        capped_ = samples_.size() == kMaxSamples && csvElapsedUs_ < csvDurationUs_;
                        if(capped_ || csvElapsedUs_ >= csvDurationUs_) state_ = State::Complete;
                    }
                    csvPrevUs_ = after;
                }
            }
        }
        return teleValid;
    }

    bool Take(Output& output, bool shutdown) {
        if(state_ != State::Complete && !shutdown) return false;
        const std::lock_guard<std::mutex> lock(mutex_);
        const State state = state_.load();
        if(state == State::Idle || (state != State::Complete && !shutdown)) return false;
        output = {std::move(path_), std::move(samples_), state == State::Complete && !capped_, capped_};
        csvElapsedUs_ = csvPrevUs_ = csvBeforeUs_ = 0;
        csvSwapChainId_ = 0;
        capped_ = false;
        state_ = State::Idle;
        return true;
    }
};
} }
