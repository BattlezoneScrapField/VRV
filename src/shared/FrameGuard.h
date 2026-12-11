#pragma once
#include <atomic>

// T-1066: the customer's game fell to about 1.2 FPS with ten simulation turns
// in every frame while every VRV timer stayed silent, so no VRV subsystem could
// be named from the logs as its cause. Whatever that cause is, VRV must never
// add work to a frame that is already late: while the game's frames stay slow,
// every optional presentation rebuild (a rewritten Killfeed layout, a generated
// Killfeed icon, Damage Direction atlases, Hitmarker files, the Target HUD and
// the Avionics suite) waits for the frames to recover. Gameplay, orders, AI,
// simulation state and the resources already mounted are untouched: the guard
// changes when a cosmetic rebuild happens, never what that rebuild produces.
//
// The UI tick runs about once a frame and measures the frame it saw. A frame
// above 200 ms (below 5 FPS) arms the guard; a single hitch does not, because
// it releases only under 80 ms (above 12.5 FPS). Nothing here allocates,
// writes or reads a file, and the values are read from the simulation thread
// as well as the UI thread.
namespace vrv { namespace perf {
inline std::atomic<int> guardHeld{0};
inline std::atomic<unsigned> guardFrameMs{0};
inline std::atomic<unsigned> presentFrameUs{0};
inline std::atomic<unsigned> presentWaitUs{0};
inline std::atomic<unsigned long long> presentSampleAtUs{0};
inline std::atomic<int> presentActive{0};
inline std::atomic<unsigned> watchEpoch{0};
inline std::atomic<unsigned long long> renderLifecycleEpoch{1};
inline std::atomic<unsigned long long> renderFrameEpoch{1};
// Audit XI P1-04: explicit mission loading lifecycle evidence. Frames presented
// while a mission is being set up or loaded are classified Loading, never
// gameplay, even if the window is focused and Escape is closed.
inline std::atomic<int> loadingActive{0};

inline void SetLoading(bool on) noexcept {
    loadingActive.store(on ? 1 : 0, std::memory_order_relaxed);
}
inline bool LoadingActive() noexcept {
    return loadingActive.load(std::memory_order_relaxed) != 0;
}

inline void BumpRenderLifecycleEpoch() noexcept {
    renderLifecycleEpoch.fetch_add(1, std::memory_order_release);
    renderFrameEpoch.fetch_add(1, std::memory_order_release);
}
inline void BumpRenderFrameEpoch() noexcept {
    renderFrameEpoch.fetch_add(1, std::memory_order_release);
}
inline unsigned long long RenderLifecycleEpoch() noexcept {
    return renderLifecycleEpoch.load(std::memory_order_acquire);
}
inline unsigned long long RenderFrameEpoch() noexcept {
    return renderFrameEpoch.load(std::memory_order_acquire);
}

inline void UpdateGuardFromMs(unsigned FrameMs) {
    guardFrameMs.store(FrameMs, std::memory_order_relaxed);
    const bool held = guardHeld.load(std::memory_order_relaxed) != 0;
    if (FrameMs > 200 || (held && FrameMs >= 80))
        guardHeld.store(1, std::memory_order_relaxed);
    else
        guardHeld.store(0, std::memory_order_relaxed);
}

// P1-05: Prefer measured DXGI Present intervals when available.
inline void PresentSample(unsigned FrameUs, unsigned WaitUs, unsigned long long NowUs) {
    presentFrameUs.store(FrameUs, std::memory_order_relaxed);
    presentWaitUs.store(WaitUs, std::memory_order_relaxed);
    presentSampleAtUs.store(NowUs, std::memory_order_relaxed);
    presentActive.store(1, std::memory_order_relaxed);
    renderFrameEpoch.fetch_add(1, std::memory_order_release);
    UpdateGuardFromMs(FrameUs / 1000u);
}

inline bool HasFreshPresent(unsigned long long NowUs) {
    if (presentActive.load(std::memory_order_relaxed) == 0) return false;
    if (NowUs == 0) return true;
    const unsigned long long at = presentSampleAtUs.load(std::memory_order_relaxed);
    return (at > 0 && NowUs >= at && (NowUs - at) <= 1000000ull);
}

inline void Frame(unsigned FrameMs, unsigned long long NowUs = 0) {
    if (NowUs != 0 && HasFreshPresent(NowUs)) {
        // Measured DXGI Present interval is fresher and more accurate than UI tick delta.
        const unsigned pMs = presentFrameUs.load(std::memory_order_relaxed) / 1000u;
        UpdateGuardFromMs(pMs);
        return;
    }
    UpdateGuardFromMs(FrameMs);
}
// Drop stale Present cadence after occlusion, failed Present, or swap-chain reset
// without clearing the current slow-frame guard hysteresis state.
inline void InvalidatePresent() {
    presentActive.store(0, std::memory_order_relaxed);
    presentSampleAtUs.store(0, std::memory_order_relaxed);
    presentFrameUs.store(0, std::memory_order_relaxed);
    presentWaitUs.store(0, std::memory_order_relaxed);
    BumpRenderLifecycleEpoch();
}

// A new mission starts outside any previous frame's guard.
inline void Reset() {
    guardHeld.store(0, std::memory_order_relaxed);
    guardFrameMs.store(0, std::memory_order_relaxed);
    loadingActive.store(0, std::memory_order_relaxed);
    InvalidatePresent();
    watchEpoch.fetch_add(1, std::memory_order_relaxed);
}
inline unsigned WatchEpoch() { return watchEpoch.load(std::memory_order_relaxed); }
inline bool Slow() { return guardHeld.load(std::memory_order_relaxed) != 0; }
inline unsigned FrameMs() { return guardFrameMs.load(std::memory_order_relaxed); }
inline unsigned LastPresentFrameUs() { return presentFrameUs.load(std::memory_order_relaxed); }
inline unsigned LastPresentWaitUs() { return presentWaitUs.load(std::memory_order_relaxed); }

// Adaptive presentation scheduler issuing-budget tiers (T-1068 / Audit III P1-05).
// Note: These are issuing budgets only; non-preemptible native engine functions
// can exceed the issuing budget, and RouteScheduler's circuit breaker defers
// further cosmetic calls when actual native durations repeatedly overshoot.
inline int RouteMaxCalls() {
    if (Slow()) return 1;
    const unsigned ms = FrameMs();
    if (ms >= 100) return 2;
    if (ms >= 50) return 4;
    return 8;
}

inline unsigned long long RouteBudgetUs() {
    if (Slow()) return 250ull;
    const unsigned ms = FrameMs();
    if (ms >= 100) return 600ull;
    if (ms >= 50) return 1200ull;
    return 2000ull;
}
} }
