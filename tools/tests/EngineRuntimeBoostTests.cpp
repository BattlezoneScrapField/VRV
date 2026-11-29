// Verify EngineRuntimeBoost Start/Stop idempotency, process/thread priority
// restoration, MMCSS Games registration, power-throttling and clean teardown
// with zero lingering boost state (T-1028).
#include "EngineRuntimeBoost.h"
#include <cstdio>
#include <cstdlib>

static int checks = 0;
static void Check(bool ok, const char* why) {
    ++checks;
    if(!ok) {
        std::fprintf(stderr, "FAIL: %s\n", why);
        std::exit(1);
    }
}

int main() {
    using namespace vrv::perf;
    const int initialPriority = GetThreadPriority(GetCurrentThread());
    const DWORD initialClass = GetPriorityClass(GetCurrentProcess());
    Check(initialPriority != THREAD_PRIORITY_ERROR_RETURN, "initial thread priority readable");
    Check(initialClass != 0, "initial process priority class readable");

    {
        RuntimeBoost boost;
        Check(!boost.Active(), "starts inactive");
        const auto s1 = boost.Start();
        Check(boost.Active(), "active after Start");
        Check(s1.timer1ms, "1 ms timer resolution acquired");
        Check(s1.ecoQosDisabled && (s1.throttlingMask == 0x5 || s1.throttlingMask == 0x1),
              "Windows EcoQoS power throttling disabled");
        Check(s1.executionStateActive, "system/display execution state active");
        if(initialClass == NORMAL_PRIORITY_CLASS || initialClass == BELOW_NORMAL_PRIORITY_CLASS) {
            Check(s1.priorityClassBoosted, "normal process priority class boosted");
            Check(GetPriorityClass(GetCurrentProcess()) == ABOVE_NORMAL_PRIORITY_CLASS,
                  "process raised to ABOVE_NORMAL_PRIORITY_CLASS");
        }
        if(initialPriority < THREAD_PRIORITY_ABOVE_NORMAL) {
            Check(s1.threadBoosted, "normal priority thread boosted");
            Check(GetThreadPriority(GetCurrentThread()) >= THREAD_PRIORITY_ABOVE_NORMAL,
                  "main thread raised to at least ABOVE_NORMAL");
        }
        // Idempotent second Start() keeps exact state without double-acquiring.
        const auto s2 = boost.Start();
        Check(s2.timer1ms == s1.timer1ms && s2.ecoQosDisabled == s1.ecoQosDisabled &&
              s2.priorityClassBoosted == s1.priorityClassBoosted && s2.mmcssGames == s1.mmcssGames &&
              s2.threadBoosted == s1.threadBoosted && s2.executionStateActive == s1.executionStateActive &&
              s2.throttlingMask == s1.throttlingMask,
              "repeated Start is idempotent");
        boost.Stop();
        Check(!boost.Active(), "inactive after Stop");
        Check(GetPriorityClass(GetCurrentProcess()) == initialClass,
              "Stop restores exact prior process priority class");
        Check(GetThreadPriority(GetCurrentThread()) == initialPriority,
              "Stop restores exact prior thread priority");
        // Repeated Stop() is a safe no-op.
        boost.Stop();
        Check(!boost.Active(), "repeated Stop is safe");
    }

    // Respect higher user-configured thread priority (never downgrade HIGHEST).
    if(SetThreadPriority(GetCurrentThread(), THREAD_PRIORITY_HIGHEST)) {
        RuntimeBoost boost;
        const auto s = boost.Start();
        Check(!s.threadBoosted, "does not alter thread priority already >= ABOVE_NORMAL");
        Check(GetThreadPriority(GetCurrentThread()) == THREAD_PRIORITY_HIGHEST,
              "higher thread priority preserved");
        boost.Stop();
        Check(GetThreadPriority(GetCurrentThread()) == THREAD_PRIORITY_HIGHEST,
              "Stop preserves higher thread priority");
        SetThreadPriority(GetCurrentThread(), initialPriority);
    }

    // Respect higher user-configured process priority class (never downgrade HIGH).
    if(SetPriorityClass(GetCurrentProcess(), HIGH_PRIORITY_CLASS)) {
        RuntimeBoost boost;
        const auto s = boost.Start();
        Check(!s.priorityClassBoosted, "does not alter process class already >= ABOVE_NORMAL");
        Check(GetPriorityClass(GetCurrentProcess()) == HIGH_PRIORITY_CLASS,
              "higher process priority class preserved");
        boost.Stop();
        Check(GetPriorityClass(GetCurrentProcess()) == HIGH_PRIORITY_CLASS,
              "Stop preserves higher process priority class");
        SetPriorityClass(GetCurrentProcess(), initialClass);
    }

    // Destructor automatically restores process/thread priority and releases resources.
    {
        RuntimeBoost scoped;
        scoped.Start();
        Check(scoped.Active(), "scoped boost active");
    }
    Check(GetPriorityClass(GetCurrentProcess()) == initialClass,
          "destructor restores process priority class");
    Check(GetThreadPriority(GetCurrentThread()) == initialPriority,
          "destructor restores thread priority");

    std::printf("PASS: %d runtime boost lifecycle checks\n", checks);
    return 0;
}
