#pragma once
// P0-09 / P0-03 / P1-08 (Recursive Audit III–V): Non-double-counting native
// engine & VRV frame performance attribution with strict owner-thread wall
// accounting separated from off-thread / async CPU totals.
//
// 14 attribution buckets:
//   1.  DllUpdate            - Authoritative DLL Update (exclusive of Mission->Execute & nested buckets)
//   2.  MissionExecute       - Mission->Execute (exclusive of nested VRV/nav/VFS scopes)
//   3.  NativeAi             - Native engine AI (ETW/WPR sampled; never fabricated in-process)
//   4.  NativeSimulation     - Native engine simulation (ETW/WPR sampled)
//   5.  NativePhysics        - Native physics & collisions (ETW/WPR sampled)
//   6.  NativeNavigation     - Native A* pathfinding (FindAiPath / FreeAiPath)
//   7.  NativeBuilderPlanPath- Native constructor PlanPath & approach resolution
//   8.  RenderPrep           - Render preparation (UI tick, overlay publish, HUD prep)
//   9.  HookOutsideUpdate    - Engine hooks outside DLL Update (Add/Delete/PreDamage/Render callbacks)
//   10. NativeRendering      - Native D3D11 CPU rendering (ETW/WPR sampled)
//   11. DxgiPresentWait      - DXGI Present CPU wall wait (NEVER inferred as GPU execution!)
//   12. GpuExecution         - True GPU execution time (GPU timestamps / ETW DxgKrnl only; 0/unmeasured otherwise)
//   13. FilesystemVfs        - Filesystem I/O, VFS re-indexing (ConfigureFileSystem), CFG execution
//   14. Unattributed         - Remaining frame wall time not covered by owner-thread exclusive buckets
//
// Audit V P1-08 guarantees:
//   - Owner/render thread identity (`ownerThreadId_`): scopes and RecordDirect()
//     on the owner thread contribute to frame-wall exclusive accounting
//     (`measuredExclusiveUs` and `Unattributed` residual). Synchronous scopes or
//     RecordDirect() calls on OTHER threads contribute to per-bucket
//     `workerExclusiveUs` and `offThreadExclusiveUs` / `cpuThreadTotalUs`,
//     NEVER distorting single-thread `frameWallUs` residual or fabricating
//     `overlapExcessUs`.
//   - Nested / interleaved `FrameAttribution` instances on the same thread walk
//     the thread-local stack to find the nearest enclosing frame belonging to
//     `this` instance (never clobbering or skipping across foreign instances).
//   - `TakeFrame()` while another thread has an active scope stays completely
//     data-race-free and flushes only the owner thread's active scope at `now`.
//   - `RecordDirect()` inside an active parent scope on the same thread deducts
//     `directChildUs` from that parent (zero double-counting).
//   - Clock discontinuities (backwards jumps) clamp segment delta to 0.

#include "MotionTrace.h"
#include <atomic>
#include <cstdint>
#include <thread>

#if defined(_WIN32)
#pragma push_macro("RGB")
#undef RGB
#include <Windows.h>
#pragma pop_macro("RGB")
#endif

namespace vrv { namespace perf {

enum class AttrBucket : std::uint8_t {
    DllUpdate = 0,
    MissionExecute,
    NativeAi,
    NativeSimulation,
    NativePhysics,
    NativeNavigation,
    NativeBuilderPlanPath,
    RenderPrep,
    HookOutsideUpdate,
    NativeRendering,
    DxgiPresentWait,
    GpuExecution,
    FilesystemVfs,
    Unattributed,
    Count
};

enum class AttrSource : std::uint8_t {
    InProcessHook = 0,
    ExternalEtwOrGpuQuery = 1,
    DerivedResidual = 2
};

inline constexpr int kAttrBucketCount = static_cast<int>(AttrBucket::Count);

inline const char *AttrBucketName(AttrBucket b) {
    switch (b) {
    case AttrBucket::DllUpdate:             return "dll_update";
    case AttrBucket::MissionExecute:        return "mission_execute";
    case AttrBucket::NativeAi:              return "native_ai";
    case AttrBucket::NativeSimulation:      return "native_simulation";
    case AttrBucket::NativePhysics:         return "native_physics";
    case AttrBucket::NativeNavigation:      return "native_navigation";
    case AttrBucket::NativeBuilderPlanPath: return "native_builder_planpath";
    case AttrBucket::RenderPrep:            return "render_prep";
    case AttrBucket::HookOutsideUpdate:     return "hook_outside_update";
    case AttrBucket::NativeRendering:       return "native_rendering";
    case AttrBucket::DxgiPresentWait:       return "dxgi_present_wait";
    case AttrBucket::GpuExecution:          return "gpu_execution";
    case AttrBucket::FilesystemVfs:         return "filesystem_vfs";
    case AttrBucket::Unattributed:          return "unattributed";
    default:                                return "unknown";
    }
}

inline AttrSource AttrBucketSource(AttrBucket b) {
    switch (b) {
    case AttrBucket::NativeAi:
    case AttrBucket::NativeSimulation:
    case AttrBucket::NativePhysics:
    case AttrBucket::NativeRendering:
    case AttrBucket::GpuExecution:
        return AttrSource::ExternalEtwOrGpuQuery;
    case AttrBucket::Unattributed:
        return AttrSource::DerivedResidual;
    default:
        return AttrSource::InProcessHook;
    }
}

inline std::uint64_t CurrentAttrThreadId() noexcept {
#if defined(_WIN32)
    return static_cast<std::uint64_t>(GetCurrentThreadId());
#else
    static std::atomic<std::uint64_t> nextId{1};
    static thread_local const std::uint64_t myId = nextId.fetch_add(1, std::memory_order_relaxed);
    return myId;
#endif
}

struct AttrBucketSnapshot {
    std::uint64_t exclusiveUs       = 0; // Owner/frame-thread wall exclusive
    std::uint64_t workerExclusiveUs = 0; // Off-thread concurrent synchronous exclusive
    std::uint64_t inclusiveUs       = 0;
    std::uint64_t maxCallUs         = 0;
    std::uint32_t calls             = 0;
};

struct FrameAttributionSnapshot {
    std::uint64_t frameWallUs          = 0;
    std::uint64_t measuredExclusiveUs  = 0; // Owner-thread CPU exclusive (subtracted from frameWallUs)
    std::uint64_t offThreadExclusiveUs = 0; // Concurrent non-owner thread synchronous exclusive
    std::uint64_t asyncExclusiveUs     = 0; // Explicit RecordAsync work kept out of wall residual
    std::uint64_t cpuThreadTotalUs     = 0; // Total CPU exclusive across owner + off-thread + async
    std::uint64_t overlapExcessUs      = 0; // Non-zero only if owner-thread exclusive sum > frameWallUs
    std::uint64_t ownerThreadId        = 0;
    bool          gpuMeasured          = false;
    AttrBucketSnapshot buckets[kAttrBucketCount]{};
};

class FrameAttribution {
public:
    using ClockFn = std::uint64_t (*)();

private:
    struct AtomicBucket {
        std::atomic<std::uint64_t> exclusiveUs{0};
        std::atomic<std::uint64_t> workerExclusiveUs{0};
        std::atomic<std::uint64_t> inclusiveUs{0};
        std::atomic<std::uint64_t> maxCallUs{0};
        std::atomic<std::uint32_t> calls{0};

        void AddExclusive(std::uint64_t us, bool isOwnerThread) {
            if (us == 0) return;
            if (isOwnerThread) exclusiveUs.fetch_add(us, std::memory_order_relaxed);
            else               workerExclusiveUs.fetch_add(us, std::memory_order_relaxed);
        }
        void AddCompletion(std::uint64_t inclusive) {
            inclusiveUs.fetch_add(inclusive, std::memory_order_relaxed);
            calls.fetch_add(1, std::memory_order_relaxed);
            auto peak = maxCallUs.load(std::memory_order_relaxed);
            while (inclusive > peak &&
                   !maxCallUs.compare_exchange_weak(peak, inclusive, std::memory_order_relaxed)) {}
        }
        AttrBucketSnapshot Take() {
            AttrBucketSnapshot s{};
            s.exclusiveUs       = exclusiveUs.exchange(0, std::memory_order_relaxed);
            s.workerExclusiveUs = workerExclusiveUs.exchange(0, std::memory_order_relaxed);
            s.inclusiveUs       = inclusiveUs.exchange(0, std::memory_order_relaxed);
            s.maxCallUs         = maxCallUs.exchange(0, std::memory_order_relaxed);
            s.calls             = calls.exchange(0, std::memory_order_relaxed);
            return s;
        }
    };

    AtomicBucket buckets_[kAttrBucketCount]{};
    std::atomic<std::uint64_t> asyncExclusiveUs_{0};
    std::atomic<std::uint64_t> ownerThreadId_{0};
    std::atomic<bool> gpuMeasured_{false};
    std::atomic<ClockFn> clock_{&vrv::motion::Trace::Now};

    struct StackFrame {
        FrameAttribution *owner          = nullptr;
        AttrBucket        bucket         = AttrBucket::Unattributed;
        std::uint64_t     entryUs        = 0;
        std::uint64_t     segmentStartUs = 0;
        std::uint64_t     directChildUs  = 0; // same-thread RecordDirect deductions
    };

    static constexpr int kMaxDepth = 16;
    struct ThreadStack {
        StackFrame frames[kMaxDepth]{};
        int        depth = 0;
    };

    static ThreadStack &Stack() {
        static thread_local ThreadStack s;
        return s;
    }

    int FindTopOwnedIndex(const ThreadStack &st) const noexcept {
        for (int i = st.depth - 1; i >= 0; --i) {
            if (st.frames[i].owner == this) return i;
        }
        return -1;
    }

    bool IsOwnerOrBind() noexcept {
        const std::uint64_t tid = CurrentAttrThreadId();
        std::uint64_t owner = ownerThreadId_.load(std::memory_order_relaxed);
        if (owner == 0) {
            if (ownerThreadId_.compare_exchange_strong(owner, tid, std::memory_order_relaxed)) {
                return true;
            }
        }
        return owner == tid;
    }

    void FlushFrameSegment(StackFrame &f, std::uint64_t now, bool isOwnerThread) {
        if (f.owner != this) return;
        const std::uint64_t rawDelta = (now >= f.segmentStartUs) ? (now - f.segmentStartUs) : 0;
        std::uint64_t netExcl = 0;
        if (rawDelta >= f.directChildUs) {
            netExcl = rawDelta - f.directChildUs;
            f.directChildUs = 0;
        } else {
            f.directChildUs -= rawDelta;
            netExcl = 0;
        }
        buckets_[static_cast<int>(f.bucket)].AddExclusive(netExcl, isOwnerThread);
        f.segmentStartUs = now;
    }

public:
    std::uint64_t NowUs() const {
        const ClockFn fn = clock_.load(std::memory_order_relaxed);
        return fn ? fn() : vrv::motion::Trace::Now();
    }

    void SetClock(ClockFn fn) {
        clock_.store(fn ? fn : &vrv::motion::Trace::Now, std::memory_order_relaxed);
    }

    // Explicitly designate the calling thread as the frame/render owner thread.
    void BindOwnerThread() noexcept {
        ownerThreadId_.store(CurrentAttrThreadId(), std::memory_order_relaxed);
    }

    void ClearOwnerThread() noexcept {
        ownerThreadId_.store(0, std::memory_order_relaxed);
    }

    std::uint64_t OwnerThreadId() const noexcept {
        return ownerThreadId_.load(std::memory_order_relaxed);
    }

    // Record a synchronous duration on the current thread (e.g. DXGI Present wait).
    // On the owner thread, contributes to frame-wall exclusive accounting; on any
    // other thread, contributes to workerExclusiveUs (keeping single-thread frame
    // wall residual uncorrupted). Deducts `durationUs` from the nearest enclosing
    // active AttrScope belonging to `this` on the same thread.
    // Note: DxgiPresentWait NEVER populates GpuExecution.
    void RecordDirect(AttrBucket bucket, std::uint64_t durationUs) {
        const int idx = static_cast<int>(bucket);
        if (idx < 0 || idx >= kAttrBucketCount || bucket == AttrBucket::Unattributed) return;
        if (bucket == AttrBucket::GpuExecution) {
            buckets_[idx].AddExclusive(durationUs, true);
            buckets_[idx].AddCompletion(durationUs);
            gpuMeasured_.store(true, std::memory_order_relaxed);
            return;
        }
        const bool isOwner = IsOwnerOrBind();
        buckets_[idx].AddExclusive(durationUs, isOwner);
        buckets_[idx].AddCompletion(durationUs);

        ThreadStack &st = Stack();
        const int parentIdx = FindTopOwnedIndex(st);
        if (parentIdx >= 0) {
            st.frames[parentIdx].directChildUs += durationUs;
        }
    }

    // Record standalone cross-thread / async work separately from same-thread
    // wall residual so overlapping worker CPU time never inflates overlapExcessUs
    // or subtracts from an unrelated thread's active scope.
    void RecordAsync(AttrBucket bucket, std::uint64_t durationUs) {
        const int idx = static_cast<int>(bucket);
        if (idx < 0 || idx >= kAttrBucketCount || bucket == AttrBucket::Unattributed) return;
        if (bucket == AttrBucket::GpuExecution) {
            buckets_[idx].AddExclusive(durationUs, true);
            buckets_[idx].AddCompletion(durationUs);
            gpuMeasured_.store(true, std::memory_order_relaxed);
            return;
        }
        asyncExclusiveUs_.fetch_add(durationUs, std::memory_order_relaxed);
        buckets_[idx].AddCompletion(durationUs);
    }

    // Push a nesting-aware exclusive/inclusive timing scope on the current thread.
    int Push(AttrBucket bucket) {
        const int idx = static_cast<int>(bucket);
        if (idx < 0 || idx >= kAttrBucketCount || bucket == AttrBucket::Unattributed) return -1;
        const bool isOwner = IsOwnerOrBind();
        ThreadStack &st = Stack();
        const std::uint64_t now = NowUs();
        const int parentIdx = FindTopOwnedIndex(st);
        if (parentIdx >= 0) {
            FlushFrameSegment(st.frames[parentIdx], now, isOwner);
        }
        if (st.depth >= kMaxDepth) return -1;
        const int slot = st.depth++;
        st.frames[slot] = { this, bucket, now, now, 0 };
        return slot;
    }

    void Pop(int expectedSlot) {
        if (expectedSlot < 0) return;
        ThreadStack &st = Stack();
        if (st.depth <= expectedSlot) return;
        const bool isOwner = IsOwnerOrBind();
        const std::uint64_t now = NowUs();
        StackFrame f = st.frames[st.depth - 1];
        --st.depth;
        if (f.owner == this) {
            FlushFrameSegment(f, now, isOwner);
            const int idx = static_cast<int>(f.bucket);
            buckets_[idx].AddCompletion(now >= f.entryUs ? now - f.entryUs : 0);
        }
        const int parentIdx = FindTopOwnedIndex(st);
        if (parentIdx >= 0) {
            st.frames[parentIdx].segmentStartUs = now;
        }
    }

    // Snapshot & reset all buckets for one completed frame of wall time `frameWallUs`.
    // Flushes the calling (owner) thread's nearest active scope owned by `this` at
    // `now` without racing on other threads' thread-local stacks.
    // Computes `Unattributed` strictly as the owner-thread residual not covered by
    // owner-thread exclusive CPU buckets, while reporting off-thread synchronous
    // and async work separately in `offThreadExclusiveUs`, `asyncExclusiveUs`, and
    // `cpuThreadTotalUs`.
    FrameAttributionSnapshot TakeFrame(std::uint64_t frameWallUs) {
        const bool isOwner = IsOwnerOrBind();
        ThreadStack &st = Stack();
        const int topIdx = FindTopOwnedIndex(st);
        if (topIdx >= 0) {
            const std::uint64_t now = NowUs();
            FlushFrameSegment(st.frames[topIdx], now, isOwner);
        }

        FrameAttributionSnapshot out{};
        out.frameWallUs      = frameWallUs;
        out.ownerThreadId    = ownerThreadId_.load(std::memory_order_relaxed);
        out.gpuMeasured      = gpuMeasured_.exchange(false, std::memory_order_relaxed);
        out.asyncExclusiveUs = asyncExclusiveUs_.exchange(0, std::memory_order_relaxed);

        std::uint64_t sumOwnerExcl  = 0;
        std::uint64_t sumWorkerExcl = 0;
        for (int i = 0; i < kAttrBucketCount; ++i) {
            if (i == static_cast<int>(AttrBucket::Unattributed)) continue;
            out.buckets[i] = buckets_[i].Take();
            // Do not include external async GPU execution in CPU wall-time sum
            // because GPU work overlaps CPU frame execution.
            if (i != static_cast<int>(AttrBucket::GpuExecution)) {
                sumOwnerExcl  += out.buckets[i].exclusiveUs;
                sumWorkerExcl += out.buckets[i].workerExclusiveUs;
            }
        }
        out.measuredExclusiveUs  = sumOwnerExcl;
        out.offThreadExclusiveUs = sumWorkerExcl;
        out.cpuThreadTotalUs     = sumOwnerExcl + sumWorkerExcl + out.asyncExclusiveUs;
        if (frameWallUs >= sumOwnerExcl) {
            out.buckets[static_cast<int>(AttrBucket::Unattributed)].exclusiveUs = frameWallUs - sumOwnerExcl;
            out.buckets[static_cast<int>(AttrBucket::Unattributed)].inclusiveUs = frameWallUs - sumOwnerExcl;
            out.overlapExcessUs = 0;
        } else {
            out.buckets[static_cast<int>(AttrBucket::Unattributed)].exclusiveUs = 0;
            out.buckets[static_cast<int>(AttrBucket::Unattributed)].inclusiveUs = 0;
            out.overlapExcessUs = sumOwnerExcl - frameWallUs;
        }
        return out;
    }

    // Safely resets all counters and re-anchors any active scopes belonging to
    // `this` on the calling thread to `now` without corrupting foreign scopes.
    void Reset() {
        ThreadStack &st = Stack();
        const std::uint64_t now = NowUs();
        for (int i = 0; i < st.depth && i < kMaxDepth; ++i) {
            if (st.frames[i].owner == this) {
                st.frames[i].entryUs        = now;
                st.frames[i].segmentStartUs = now;
                st.frames[i].directChildUs  = 0;
            }
        }
        (void)TakeFrame(0);
    }
};

inline FrameAttribution attribution;

class AttrScope {
    FrameAttribution *attr_;
    int slot_;
public:
    explicit AttrScope(AttrBucket bucket, FrameAttribution &attr = attribution)
        : attr_(&attr), slot_(attr.Push(bucket)) {}
    void End() {
        if (slot_ >= 0) {
            attr_->Pop(slot_);
            slot_ = -1;
        }
    }
    ~AttrScope() { End(); }
    AttrScope(const AttrScope &) = delete;
    AttrScope &operator=(const AttrScope &) = delete;
};

} } // namespace vrv::perf
