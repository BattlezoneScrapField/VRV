#include "FrameGuard.h"
#include "PerformanceCapture.h"
#include <cstdio>
#include <cstdlib>
using namespace vrv::perf;
static int checks=0;
static void Check(bool ok,const char* what) {++checks;if(!ok){std::fprintf(stderr,"FAIL: %s\n",what);std::exit(1);}}
static std::uint64_t gTeleNowUs = 1000000ull;
static std::uint64_t MockTeleClock() { return gTeleNowUs; }
int main() {
    Reset();
    Check(!Slow() && FrameMs()==0,"a new mission starts outside any guard");
    // Ordinary play never holds a rebuild: 60, 30 and 10 FPS are all released.
    Frame(17); Check(!Slow(),"a 17 ms frame does not hold the rebuilds");
    Frame(33); Check(!Slow(),"a 33 ms frame does not hold the rebuilds");
    Frame(100); Check(!Slow(),"a 100 ms frame does not hold the rebuilds");
    Frame(200); Check(!Slow(),"200 ms alone does not arm the guard");
    Frame(201); Check(Slow() && FrameMs()==201,"201 ms arms the guard and reports the frame");
    // A single late frame is armed at once, and one good frame is not recovery.
    Reset(); Frame(500); Check(Slow(),"a 500 ms frame arms the guard from rest");
    Frame(90); Check(Slow(),"90 ms still holds after arming: one good frame is not recovery");
    Frame(79); Check(!Slow(),"79 ms releases the guard");
    Frame(300); Check(Slow(),"a 300 ms frame arms it again");
    Frame(0); Check(!Slow(),"a zero interval (the first tick) releases the guard");
    // The customer's frame: ten turns inside one 800-850 ms frame.
    Reset(); Frame(800); Check(Slow() && FrameMs()==800,"the customer's 800 ms frame holds the rebuilds");
    Frame(850); Check(Slow(),"a sustained 850 ms keeps holding");
    Frame(40); Check(!Slow(),"40 ms (25 FPS) releases the guard");
    Frame(16); Check(!Slow(),"16 ms keeps it released");
    Reset(); Check(!Slow() && FrameMs()==0,"the next mission starts released again");
    // Adaptive presentation scheduler tiers (T-1068)
    Check(RouteMaxCalls()==8 && RouteBudgetUs()==2000ull,"idle/fast frame uses full 8-call 2.0 ms route budget");
    Frame(60); Check(!Slow() && RouteMaxCalls()==4 && RouteBudgetUs()==1200ull,"moderate 60 ms frame scales route budget to 4 calls / 1.2 ms");
    Frame(120); Check(!Slow() && RouteMaxCalls()==2 && RouteBudgetUs()==600ull,"heavy 120 ms frame scales route budget to 2 calls / 0.6 ms");
    Frame(250); Check(Slow() && RouteMaxCalls()==1 && RouteBudgetUs()==250ull,"slow-guarded frame drops to minimum 1 call / 0.25 ms progress tier");
    Frame(90); Check(Slow() && RouteMaxCalls()==1 && RouteBudgetUs()==250ull,"hysteresis keeps minimum tier until frame recovers below 80 ms");
    Frame(20); Check(!Slow() && RouteMaxCalls()==8 && RouteBudgetUs()==2000ull,"recovery restores full route budget");
    // P1-05: Measured DXGI Present interval preferred over coarse UI tick when fresh
    Reset();
    PresentSample(240000u, 15000u, 5000000ull);
    Check(Slow() && FrameMs()==240 && LastPresentFrameUs()==240000u && LastPresentWaitUs()==15000u,
          "measured DXGI Present sample arms guard and records wait separately");
    Frame(16, 5100000ull);
    Check(Slow() && FrameMs()==240,"fresh Present sample overrides coarse UI tick estimate");
    Frame(16, 7000000ull);
    Check(!Slow() && FrameMs()==16,"stale Present sample (>1 s) falls back to UI tick measurement");

    // P1-04 (Audit IV): Always-on Present telemetry works with CSV capture DISABLED!
    {
        vrv::performance::PresentTrace trace;
        trace.SetClock(&MockTeleClock);
        vrv::performance::PresentTelemetrySample s{};

        // First valid present: records present wait, no frame interval yet
        gTeleNowUs = 1000000ull;
        trace.Begin(false);
        gTeleNowUs += 1500ull;
        Check(trace.End(true, nullptr, nullptr, &s) && !s.hasFrame && s.presentUs == 1500ull,
              "always-on telemetry captures present wait on first present without CSV armed");

        // DXGI_PRESENT_TEST excluded
        gTeleNowUs += 5000ull;
        trace.Begin(true);
        gTeleNowUs += 500ull;
        Check(!trace.End(true, nullptr, nullptr, &s),
              "DXGI_PRESENT_TEST excluded from continuous telemetry");

        // Second valid present: produces accurate frame interval + present wait
        gTeleNowUs = 1018000ull; // 16.5 ms after previous end (1001500)
        trace.Begin(false);
        gTeleNowUs += 2000ull; // end at 1020000 -> frameUs = 18500
        Check(trace.End(true, nullptr, nullptr, &s) && s.hasFrame && s.frameUs == 18500ull && s.presentUs == 2000ull,
              "always-on telemetry produces exact frame & present intervals with CSV disabled");

        // Failed / occluded present resets cadence anchor so recovery never fabricates huge gap
        gTeleNowUs += 5000000ull; // 5 s occluded / alt-tab
        trace.Begin(false);
        gTeleNowUs += 200ull;
        Check(!trace.End(false, nullptr, nullptr, &s),
              "failed/occluded present ignored and resets cadence anchor");

        gTeleNowUs += 1000000ull;
        trace.Begin(false);
        gTeleNowUs += 1200ull;
        Check(trace.End(true, nullptr, nullptr, &s) && !s.hasFrame && s.presentUs == 1200ull,
              "first present after occluded/reset does not fabricate multi-second frame interval");

        gTeleNowUs += 15000ull;
        trace.Begin(false);
        gTeleNowUs += 1000ull;
        Check(trace.End(true, nullptr, nullptr, &s) && s.hasFrame && s.frameUs == 16000ull && s.presentUs == 1000ull,
              "subsequent present resumes accurate cadence immediately");

        // Mission transition ResetTelemetry clears anchor cleanly
        trace.ResetTelemetry();
        gTeleNowUs += 9000000ull;
        trace.Begin(false);
        gTeleNowUs += 800ull;
        Check(trace.End(true, nullptr, nullptr, &s) && !s.hasFrame && s.presentUs == 800ull,
              "ResetTelemetry prevents mission-transition gap from leaking into FrameGuard");
    }

    // P1-04 (Audit IV): InvalidatePresent drops stale pre-occlusion/pre-reset sample immediately
    // and WatchEpoch advances on Reset() so per-mission slow-frame watchdogs re-arm cleanly.
    {
        Reset();
        const unsigned epoch1 = WatchEpoch();
        PresentSample(350000u, 20000u, 8000000ull);
        Check(Slow() && HasFreshPresent(8100000ull), "pre-occlusion PresentSample active");
        InvalidatePresent();
        Check(!HasFreshPresent(8100000ull) && LastPresentFrameUs() == 0 && LastPresentWaitUs() == 0,
              "InvalidatePresent clears stale Present sample immediately without waiting 1 s");
        Frame(16, 8100000ull);
        Check(!Slow() && FrameMs() == 16,
              "after InvalidatePresent, Frame() immediately uses fresh UI tick instead of stale Present");
        Reset();
        Check(WatchEpoch() != epoch1, "Reset() advances WatchEpoch for next mission");
    }

    // P1-03 / P1-04 (Audit IX): RenderLifecycleEpoch and RenderFrameEpoch advance on
    // PresentSample, InvalidatePresent (swap-chain/occlusion/device reset), and Reset().
    {
        const auto life0 = RenderLifecycleEpoch();
        const auto frame0 = RenderFrameEpoch();
        PresentSample(16000u, 1000u, 9000000ull);
        Check(RenderFrameEpoch() > frame0 && RenderLifecycleEpoch() == life0,
              "PresentSample advances RenderFrameEpoch without bumping RenderLifecycleEpoch");
        const auto frame1 = RenderFrameEpoch();
        InvalidatePresent();
        Check(RenderLifecycleEpoch() > life0 && RenderFrameEpoch() > frame1,
              "InvalidatePresent advances both RenderLifecycleEpoch and RenderFrameEpoch");
        const auto life2 = RenderLifecycleEpoch();
        const auto frame2 = RenderFrameEpoch();
        Reset();
        Check(RenderLifecycleEpoch() > life2 && RenderFrameEpoch() > frame2,
              "Reset advances both RenderLifecycleEpoch and RenderFrameEpoch");
    }

    Reset();
    std::printf("PASS frame guard: %d checks\n",checks);
    return 0;
}
