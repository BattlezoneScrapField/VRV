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
        return state_.compare_exchange_strong(expected, State::Recording);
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
