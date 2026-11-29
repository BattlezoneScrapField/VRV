#pragma once
#pragma push_macro("RGB")
#undef RGB
#include <Windows.h>
#pragma pop_macro("RGB")

namespace vrv { namespace perf {

// Local OS scheduler, MMCSS Games profile, power-throttling and timer pacing
// boost while a mission is active (T-1028, SRC-901). Keeps the 32-bit BZCC
// engine and its render/audio threads at full P-core clock, 1 ms timer
// granularity and elevated scheduling priority under host load, with zero
// visual or simulation changes. All OS state is restored cleanly on Stop().
class RuntimeBoost {
    struct PowerThrottlingState {
        ULONG Version;
        ULONG ControlMask;
        ULONG StateMask;
    };
    static constexpr DWORD kProcessPowerThrottling = 4;
    static constexpr ULONG kVersion = 1;
    static constexpr ULONG kExecutionSpeed = 0x1;
    static constexpr ULONG kIgnoreTimerResolution = 0x4;

    using TimePeriodFn = UINT(WINAPI*)(UINT);
    using SetProcessInfoFn = BOOL(WINAPI*)(HANDLE, DWORD, LPVOID, DWORD);
    using AvSetMmTaskFn = HANDLE(WINAPI*)(LPCWSTR, LPDWORD);
    using AvRevertMmTaskFn = BOOL(WINAPI*)(HANDLE);

    bool active_ = false;
    bool timerRaised_ = false;
    bool throttlingCleared_ = false;
    ULONG throttlingMask_ = 0;
    bool priorityClassRaised_ = false;
    DWORD savedPriorityClass_ = NORMAL_PRIORITY_CLASS;
    bool executionStateRaised_ = false;
    bool mmcssActive_ = false;
    bool priorityRaised_ = false;
    int savedPriority_ = THREAD_PRIORITY_NORMAL;
    bool hasSavedPriority_ = false;
    DWORD ownerThreadId_ = 0;
    HMODULE winmm_ = nullptr;
    TimePeriodFn endPeriod_ = nullptr;
    HMODULE avrt_ = nullptr;
    HANDLE mmTask_ = nullptr;
    DWORD mmTaskIndex_ = 0;
    AvRevertMmTaskFn revertMmTask_ = nullptr;

    static bool ApplyPowerThrottling(ULONG controlMask, ULONG stateMask) {
        HMODULE kernel = GetModuleHandleW(L"kernel32.dll");
        if(!kernel) return false;
        auto fn = reinterpret_cast<SetProcessInfoFn>(GetProcAddress(kernel, "SetProcessInformation"));
        if(!fn) return false;
        PowerThrottlingState state{kVersion, controlMask, stateMask};
        return fn(GetCurrentProcess(), kProcessPowerThrottling, &state, sizeof(state)) != FALSE;
    }

public:
    RuntimeBoost() = default;
    RuntimeBoost(const RuntimeBoost&) = delete;
    RuntimeBoost& operator=(const RuntimeBoost&) = delete;
    ~RuntimeBoost() { Stop(); }

    struct Status {
        bool timer1ms = false;
        bool ecoQosDisabled = false;
        bool priorityClassBoosted = false;
        bool mmcssGames = false;
        bool threadBoosted = false;
        bool executionStateActive = false;
        ULONG throttlingMask = 0;
    };

    Status Start() {
        if(active_) return Current();
        active_ = true;
        ownerThreadId_ = GetCurrentThreadId();

        // 1. 1 ms system timer resolution (eliminates 15.6 ms sleep/frame jitter).
        winmm_ = LoadLibraryW(L"winmm.dll");
        if(winmm_) {
            auto begin = reinterpret_cast<TimePeriodFn>(GetProcAddress(winmm_, "timeBeginPeriod"));
            auto end = reinterpret_cast<TimePeriodFn>(GetProcAddress(winmm_, "timeEndPeriod"));
            if(begin && end && begin(1) == 0) {
                timerRaised_ = true;
                endPeriod_ = end;
            } else {
                FreeLibrary(winmm_);
                winmm_ = nullptr;
            }
        }

        // 2. Disable Windows 10/11 EcoQoS execution throttling and timer-resolution ignore.
        // Win11 supports both bits (0x5); fall back to EXECUTION_SPEED (0x1) on Win10.
        if(ApplyPowerThrottling(kExecutionSpeed | kIgnoreTimerResolution, 0)) {
            throttlingCleared_ = true;
            throttlingMask_ = kExecutionSpeed | kIgnoreTimerResolution;
        } else if(ApplyPowerThrottling(kExecutionSpeed, 0)) {
            throttlingCleared_ = true;
            throttlingMask_ = kExecutionSpeed;
        }

        // 3. Raise process priority class one step above background apps so the
        // main loop, D3D driver worker and audio threads avoid host contention,
        // without overriding a higher priority class chosen by the user.
        const DWORD procClass = GetPriorityClass(GetCurrentProcess());
        if(procClass == NORMAL_PRIORITY_CLASS || procClass == BELOW_NORMAL_PRIORITY_CLASS) {
            if(SetPriorityClass(GetCurrentProcess(), ABOVE_NORMAL_PRIORITY_CLASS) != FALSE) {
                savedPriorityClass_ = procClass;
                priorityClassRaised_ = true;
            }
        }

        // 4. Keep system/display power state active during mission play.
        if(SetThreadExecutionState(ES_CONTINUOUS | ES_SYSTEM_REQUIRED | ES_DISPLAY_REQUIRED) != 0) {
            executionStateRaised_ = true;
        }

        // 5. Register the game thread with Windows MMCSS "Games" profile for
        // low-latency multimedia scheduling, preserving any higher user priority.
        const int current = GetThreadPriority(GetCurrentThread());
        if(current != THREAD_PRIORITY_ERROR_RETURN) {
            savedPriority_ = current;
            hasSavedPriority_ = true;
        }
        avrt_ = LoadLibraryW(L"avrt.dll");
        if(avrt_) {
            auto setTask = reinterpret_cast<AvSetMmTaskFn>(GetProcAddress(avrt_, "AvSetMmThreadCharacteristicsW"));
            auto revertTask = reinterpret_cast<AvRevertMmTaskFn>(GetProcAddress(avrt_, "AvRevertMmThreadCharacteristics"));
            if(setTask && revertTask) {
                mmTaskIndex_ = 0;
                mmTask_ = setTask(L"Games", &mmTaskIndex_);
                if(mmTask_) {
                    mmcssActive_ = true;
                    revertMmTask_ = revertTask;
                    if(hasSavedPriority_ && savedPriority_ >= THREAD_PRIORITY_ABOVE_NORMAL) {
                        const int afterMmcss = GetThreadPriority(GetCurrentThread());
                        if(afterMmcss != THREAD_PRIORITY_ERROR_RETURN && afterMmcss != savedPriority_) {
                            SetThreadPriority(GetCurrentThread(), savedPriority_);
                        }
                    }
                }
            }
            if(!mmcssActive_) {
                FreeLibrary(avrt_);
                avrt_ = nullptr;
            }
        }

        // 6. Raise game main thread priority one step above background apps if
        // not already >= ABOVE_NORMAL (and never downgrade user-set priority).
        if(hasSavedPriority_ && savedPriority_ < THREAD_PRIORITY_ABOVE_NORMAL) {
            const int nowPrio = GetThreadPriority(GetCurrentThread());
            if(nowPrio != THREAD_PRIORITY_ERROR_RETURN && nowPrio >= THREAD_PRIORITY_ABOVE_NORMAL) {
                priorityRaised_ = true;
            } else if(SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_ABOVE_NORMAL) != FALSE) {
                priorityRaised_ = true;
            }
        }
        return Current();
    }

    void Stop() {
        if(!active_) return;
        const bool sameThread = GetCurrentThreadId() == ownerThreadId_;

        if(mmcssActive_ && mmTask_ && revertMmTask_ && sameThread) {
            revertMmTask_(mmTask_);
        }
        mmcssActive_ = false;
        mmTask_ = nullptr;
        mmTaskIndex_ = 0;
        revertMmTask_ = nullptr;
        if(avrt_) {
            FreeLibrary(avrt_);
            avrt_ = nullptr;
        }

        if(sameThread && hasSavedPriority_ && (priorityRaised_ || GetThreadPriority(GetCurrentThread()) != savedPriority_)) {
            SetThreadPriority(GetCurrentThread(), savedPriority_);
        }
        priorityRaised_ = false;
        hasSavedPriority_ = false;

        if(executionStateRaised_ && sameThread) {
            SetThreadExecutionState(ES_CONTINUOUS);
        }
        executionStateRaised_ = false;
        ownerThreadId_ = 0;

        if(priorityClassRaised_) {
            SetPriorityClass(GetCurrentProcess(), savedPriorityClass_);
            priorityClassRaised_ = false;
        }

        if(throttlingCleared_) {
            ApplyPowerThrottling(0, 0);
            throttlingCleared_ = false;
            throttlingMask_ = 0;
        }

        if(timerRaised_ && endPeriod_) {
            endPeriod_(1);
        }
        timerRaised_ = false;
        endPeriod_ = nullptr;
        if(winmm_) {
            FreeLibrary(winmm_);
            winmm_ = nullptr;
        }
        active_ = false;
    }

    bool Active() const { return active_; }
    Status Current() const {
        return {timerRaised_, throttlingCleared_, priorityClassRaised_, mmcssActive_,
                priorityRaised_, executionStateRaised_, throttlingMask_};
    }
};

inline RuntimeBoost runtimeBoost;

} }
