#include "FrameAttribution.h"
#include "PerformanceCapture.h"
#include <atomic>
#include <condition_variable>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <mutex>
#include <thread>

using namespace vrv::perf;

static int gChecks = 0;
static void Check(bool ok, const char *why) {
    ++gChecks;
    if (!ok) {
        std::fprintf(stderr, "FAIL FrameAttribution: %s\n", why);
        std::exit(1);
    }
}

static std::uint64_t gNowUs = 1000000ull;
static std::uint64_t MockNow() { return gNowUs; }

int main() {
    FrameAttribution attr;
    attr.SetClock(&MockNow);

    // 1. Deeply nested scopes must NEVER double-count exclusive time!
    {
        gNowUs = 1000000ull;
        {
            AttrScope sDll(AttrBucket::DllUpdate, attr);
            gNowUs += 1000;
            {
                AttrScope sMsn(AttrBucket::MissionExecute, attr);
                gNowUs += 2500;
                {
                    AttrScope sPrep(AttrBucket::RenderPrep, attr);
                    gNowUs += 500;
                    {
                        AttrScope sNav(AttrBucket::NativeNavigation, attr);
                        gNowUs += 4000;
                    }
                    gNowUs += 300;
                }
                {
                    AttrScope sRig(AttrBucket::NativeBuilderPlanPath, attr);
                    gNowUs += 1200;
                }
                gNowUs += 500;
            }
            gNowUs += 1000;
        }
        {
            AttrScope sHook(AttrBucket::HookOutsideUpdate, attr);
            gNowUs += 2000;
        }
        {
            AttrScope sVfs(AttrBucket::FilesystemVfs, attr);
            gNowUs += 3000;
        }
        attr.RecordDirect(AttrBucket::DxgiPresentWait, 5000);

        const auto snap = attr.TakeFrame(100000ull);
        Check(snap.buckets[static_cast<int>(AttrBucket::DllUpdate)].exclusiveUs == 2000ull,
              "DllUpdate exclusive excludes MissionExecute & children (1000 + 1000 = 2000 us)");
        Check(snap.buckets[static_cast<int>(AttrBucket::DllUpdate)].inclusiveUs == 11000ull,
              "DllUpdate inclusive spans full outer duration (11,000 us)");
        Check(snap.buckets[static_cast<int>(AttrBucket::MissionExecute)].exclusiveUs == 3000ull,
              "MissionExecute exclusive excludes RenderPrep, Nav, Rig (2500 + 500 = 3000 us)");
        Check(snap.buckets[static_cast<int>(AttrBucket::MissionExecute)].inclusiveUs == 9000ull,
              "MissionExecute inclusive spans its children (9000 us)");
        Check(snap.buckets[static_cast<int>(AttrBucket::RenderPrep)].exclusiveUs == 800ull,
              "RenderPrep exclusive excludes NativeNavigation (500 + 300 = 800 us)");
        Check(snap.buckets[static_cast<int>(AttrBucket::RenderPrep)].inclusiveUs == 4800ull,
              "RenderPrep inclusive includes NativeNavigation (4800 us)");
        Check(snap.buckets[static_cast<int>(AttrBucket::NativeNavigation)].exclusiveUs == 4000ull,
              "NativeNavigation exclusive == 4000 us");
        Check(snap.buckets[static_cast<int>(AttrBucket::NativeBuilderPlanPath)].exclusiveUs == 1200ull,
              "NativeBuilderPlanPath exclusive == 1200 us");
        Check(snap.buckets[static_cast<int>(AttrBucket::HookOutsideUpdate)].exclusiveUs == 2000ull,
              "HookOutsideUpdate exclusive == 2000 us");
        Check(snap.buckets[static_cast<int>(AttrBucket::FilesystemVfs)].exclusiveUs == 3000ull,
              "FilesystemVfs exclusive == 3000 us");
        Check(snap.buckets[static_cast<int>(AttrBucket::DxgiPresentWait)].exclusiveUs == 5000ull,
              "DxgiPresentWait recorded cleanly (5000 us)");
        Check(!snap.gpuMeasured && snap.buckets[static_cast<int>(AttrBucket::GpuExecution)].exclusiveUs == 0ull,
              "DXGI Present CPU wait never fabricates GPU execution time");
        Check(snap.buckets[static_cast<int>(AttrBucket::NativeAi)].exclusiveUs == 0ull &&
              snap.buckets[static_cast<int>(AttrBucket::NativeSimulation)].exclusiveUs == 0ull &&
              snap.buckets[static_cast<int>(AttrBucket::NativePhysics)].exclusiveUs == 0ull &&
              snap.buckets[static_cast<int>(AttrBucket::NativeRendering)].exclusiveUs == 0ull,
              "unhooked native engine buckets stay honestly 0 (ETW required)");
        Check(snap.measuredExclusiveUs == 21000ull,
              "measuredExclusiveUs equals exact non-double-counted sum (21,000 us)");
        Check(snap.buckets[static_cast<int>(AttrBucket::Unattributed)].exclusiveUs == 79000ull,
              "Unattributed remainder equals exact residual (100,000 - 21,000 = 79,000 us)");
        Check(snap.overlapExcessUs == 0ull, "no overlap excess within single thread");
    }

    // 2. Audit IV P0-03 exact adversarial reproducer: RecordDirect inside active parent scope!
    {
        gNowUs = 1000ull;
        {
            AttrScope parent(AttrBucket::DllUpdate, attr);
            gNowUs += 1000;
            attr.RecordDirect(AttrBucket::NativeBuilderPlanPath, 1000);
            gNowUs += 1000;
        }
        const auto s = attr.TakeFrame(2000ull);
        Check(s.frameWallUs == 2000ull, "Audit IV reproducer: wall == 2000");
        Check(s.measuredExclusiveUs == 2000ull, "Audit IV reproducer: measured == 2000 (no double counting!)");
        Check(s.overlapExcessUs == 0ull, "Audit IV reproducer: overlap == 0");
        Check(s.buckets[static_cast<int>(AttrBucket::DllUpdate)].exclusiveUs == 1000ull,
              "Audit IV reproducer: parent DllUpdate exclusive == 1000");
        Check(s.buckets[static_cast<int>(AttrBucket::DllUpdate)].inclusiveUs == 2000ull,
              "Audit IV reproducer: parent DllUpdate inclusive == 2000");
        Check(s.buckets[static_cast<int>(AttrBucket::NativeBuilderPlanPath)].exclusiveUs == 1000ull,
              "Audit IV reproducer: child RecordDirect exclusive == 1000");
    }

    // 3. Audit IV P0-03: RecordDirect followed by nested AttrScope inside same parent
    {
        gNowUs = 5000ull;
        {
            AttrScope parent(AttrBucket::DllUpdate, attr);
            gNowUs += 600;
            attr.RecordDirect(AttrBucket::NativeBuilderPlanPath, 400);
            {
                AttrScope child(AttrBucket::NativeNavigation, attr);
                gNowUs += 500;
            }
            gNowUs += 300;
        }
        const auto s = attr.TakeFrame(1400ull);
        Check(s.measuredExclusiveUs == 1400ull && s.overlapExcessUs == 0ull,
              "mixed RecordDirect + nested AttrScope conserves exact wall time (1400 us)");
        Check(s.buckets[static_cast<int>(AttrBucket::DllUpdate)].exclusiveUs == 500ull,
              "parent exclusive == (600-400) + 300 = 500 us");
        Check(s.buckets[static_cast<int>(AttrBucket::NativeBuilderPlanPath)].exclusiveUs == 400ull,
              "direct child exclusive == 400 us");
        Check(s.buckets[static_cast<int>(AttrBucket::NativeNavigation)].exclusiveUs == 500ull,
              "scoped child exclusive == 500 us");
    }

    // 4. Audit IV P0-03: TakeFrame while RenderPrep scope is still active (frame boundary split!)
    {
        gNowUs = 10000ull;
        AttrScope activePrep(AttrBucket::RenderPrep, attr);
        gNowUs += 700; // 700 us before TakeFrame
        const auto f1 = attr.TakeFrame(1000ull);
        Check(f1.buckets[static_cast<int>(AttrBucket::RenderPrep)].exclusiveUs == 700ull,
              "active scope elapsed time before TakeFrame attributed to finishing frame (700 us)");
        Check(f1.buckets[static_cast<int>(AttrBucket::Unattributed)].exclusiveUs == 300ull,
              "residual of finishing frame == 300 us");
        gNowUs += 400; // 400 us after TakeFrame before scope exits
        activePrep.End();
        const auto f2 = attr.TakeFrame(1000ull);
        Check(f2.buckets[static_cast<int>(AttrBucket::RenderPrep)].exclusiveUs == 400ull,
              "remaining active scope time after TakeFrame attributed to next frame (400 us)");
        Check(f2.buckets[static_cast<int>(AttrBucket::Unattributed)].exclusiveUs == 600ull,
              "residual of next frame == 600 us");
    }

    // 5. Audit IV P0-03: Separate cross-thread / async work (RecordAsync) never distorts wall residual
    {
        gNowUs = 20000ull;
        {
            AttrScope mainScope(AttrBucket::DllUpdate, attr);
            gNowUs += 5000;
            std::thread worker([&]() {
                attr.RecordAsync(AttrBucket::FilesystemVfs, 12000);
            });
            worker.join();
        }
        const auto s = attr.TakeFrame(16000ull);
        Check(s.measuredExclusiveUs == 5000ull, "sync wall exclusive == 5000 us");
        Check(s.asyncExclusiveUs == 12000ull, "async cross-thread exclusive tracked separately (12000 us)");
        Check(s.cpuThreadTotalUs == 17000ull, "cpuThreadTotalUs reports combined sync + async CPU work (17000 us)");
        Check(s.overlapExcessUs == 0ull, "async worker time never fabricates sync wall overlap");
        Check(s.buckets[static_cast<int>(AttrBucket::Unattributed)].exclusiveUs == 11000ull,
              "wall residual remains 16000 - 5000 = 11000 us");
    }

    // 6. Audit IV P0-03: Reset() during an active scope re-anchors safely
    {
        gNowUs = 30000ull;
        AttrScope longScope(AttrBucket::MissionExecute, attr);
        gNowUs += 5000;
        attr.Reset(); // wipes pre-reset 5000 us and re-anchors active scope at 35000
        gNowUs += 1200;
        longScope.End();
        const auto s = attr.TakeFrame(2000ull);
        Check(s.buckets[static_cast<int>(AttrBucket::MissionExecute)].exclusiveUs == 1200ull,
              "Reset during active scope keeps only post-Reset elapsed time (1200 us)");
        Check(s.buckets[static_cast<int>(AttrBucket::Unattributed)].exclusiveUs == 800ull,
              "post-Reset residual accurate (800 us)");
    }

    // 7. Audit IV P0-03: Clock discontinuity (backwards clock jump) never underflows
    {
        gNowUs = 50000ull;
        {
            AttrScope sJump(AttrBucket::DllUpdate, attr);
            gNowUs = 40000ull; // clock stepped backwards!
        }
        const auto s = attr.TakeFrame(1000ull);
        Check(s.buckets[static_cast<int>(AttrBucket::DllUpdate)].exclusiveUs == 0ull &&
              s.buckets[static_cast<int>(AttrBucket::DllUpdate)].inclusiveUs == 0ull,
              "backwards clock discontinuity clamps delta cleanly to 0");
        Check(s.overlapExcessUs == 0ull &&
              s.buckets[static_cast<int>(AttrBucket::Unattributed)].exclusiveUs == 1000ull,
              "backwards clock jump leaves wall residual intact");
    }

    // 8. Customer 849 ms slow-frame scenario: 10 turns inside one frame + small UI tick
    {
        gNowUs = 100000ull;
        for (int t = 0; t < 10; ++t) {
            AttrScope sDll(AttrBucket::DllUpdate, attr);
            gNowUs += 300;
            {
                AttrScope sMsn(AttrBucket::MissionExecute, attr);
                gNowUs += 1700;
            }
        }
        {
            AttrScope sUi(AttrBucket::RenderPrep, attr);
            gNowUs += 15000;
        }
        const auto snap = attr.TakeFrame(849000ull);
        Check(snap.buckets[static_cast<int>(AttrBucket::DllUpdate)].calls == 10 &&
              snap.buckets[static_cast<int>(AttrBucket::MissionExecute)].calls == 10,
              "ten catch-up turns counted accurately");
        Check(snap.measuredExclusiveUs == 35000ull,
              "10 turns (20 ms) + 15 ms UI = 35 ms measured exclusive");
        Check(snap.buckets[static_cast<int>(AttrBucket::Unattributed)].exclusiveUs == 814000ull,
              "remaining 814 ms honestly attributed as Unattributed (native engine / ETW target)");
    }

    // 9. Concurrent direct recordings exceeding wall frame report overlapExcessUs safely
    {
        attr.RecordDirect(AttrBucket::DllUpdate, 12000);
        attr.RecordDirect(AttrBucket::RenderPrep, 12000);
        const auto snap = attr.TakeFrame(16000ull);
        Check(snap.buckets[static_cast<int>(AttrBucket::Unattributed)].exclusiveUs == 0ull,
              "concurrent overlap clamps Unattributed to 0 without unsigned underflow");
        Check(snap.overlapExcessUs == 8000ull,
              "overlap excess reported honestly (24000 - 16000 = 8000 us)");
    }

    // 10. Separate GPU execution measurement does NOT distort CPU wall-time residual or parent CPU scope
    {
        gNowUs = 200000ull;
        {
            AttrScope parent(AttrBucket::RenderPrep, attr);
            gNowUs += 4000;
            attr.RecordDirect(AttrBucket::GpuExecution, 11000);
        }
        const auto snap = attr.TakeFrame(16000ull);
        Check(snap.gpuMeasured && snap.buckets[static_cast<int>(AttrBucket::GpuExecution)].exclusiveUs == 11000ull,
              "explicit GPU timing marks gpuMeasured true");
        Check(snap.buckets[static_cast<int>(AttrBucket::RenderPrep)].exclusiveUs == 4000ull,
              "GPU execution never subtracts from active CPU parent scope");
        Check(snap.measuredExclusiveUs == 4000ull &&
              snap.buckets[static_cast<int>(AttrBucket::Unattributed)].exclusiveUs == 12000ull,
              "async GPU time does not subtract from CPU frame residual");
    }

    // 11. All 14 bucket names and sources are well-defined
    Check(kAttrBucketCount == 14, "exact 14 attribution buckets defined");
    for (int i = 0; i < kAttrBucketCount; ++i) {
        const auto b = static_cast<AttrBucket>(i);
        Check(AttrBucketName(b) != nullptr && AttrBucketName(b)[0] != '\0', "bucket name non-empty");
    }
    Check(AttrBucketSource(AttrBucket::DllUpdate) == AttrSource::InProcessHook, "DllUpdate is InProcessHook");
    Check(AttrBucketSource(AttrBucket::NativeAi) == AttrSource::ExternalEtwOrGpuQuery, "NativeAi is ExternalEtwOrGpuQuery");
    Check(AttrBucketSource(AttrBucket::GpuExecution) == AttrSource::ExternalEtwOrGpuQuery, "GpuExecution is ExternalEtwOrGpuQuery");
    Check(AttrBucketSource(AttrBucket::Unattributed) == AttrSource::DerivedResidual, "Unattributed is DerivedResidual");

    // -------------------------------------------------------------------------
    // 12. P1-08: Owner-thread vs concurrent synchronous scopes on another thread
    // -------------------------------------------------------------------------
    {
        FrameAttribution mtAttr;
        mtAttr.BindOwnerThread();
        std::atomic<std::uint64_t> sharedClock{1000000ull};
        // Use per-thread deterministic clocks via fixed test clock helper
        gNowUs = 1000000ull;
        mtAttr.SetClock(&MockNow);

        // Main (owner) thread runs DllUpdate (4000 us) while a worker thread runs
        // a synchronous AttrScope(FilesystemVfs) concurrently (9000 us).
        std::mutex m;
        std::condition_variable cv;
        bool workerReady = false;
        bool workerAdvance = false;
        bool workerDone = false;

        std::thread worker([&]() {
            AttrScope ws(AttrBucket::FilesystemVfs, mtAttr);
            {
                std::lock_guard<std::mutex> lk(m);
                workerReady = true;
            }
            cv.notify_all();
            {
                std::unique_lock<std::mutex> lk(m);
                cv.wait(lk, [&]() { return workerAdvance; });
            }
            ws.End();
            {
                std::lock_guard<std::mutex> lk(m);
                workerDone = true;
            }
            cv.notify_all();
        });

        {
            std::unique_lock<std::mutex> lk(m);
            cv.wait(lk, [&]() { return workerReady; });
        }
        {
            AttrScope mainScope(AttrBucket::DllUpdate, mtAttr);
            gNowUs += 4000ull;
        }
        gNowUs += 5000ull; // worker has been active for 9000 us total
        {
            std::lock_guard<std::mutex> lk(m);
            workerAdvance = true;
        }
        cv.notify_all();
        worker.join();
        Check(workerDone, "P1-08: worker completed");

        const auto snap = mtAttr.TakeFrame(10000ull);
        Check(snap.measuredExclusiveUs == 4000ull,
              "P1-08: owner-thread wall exclusive excludes off-thread synchronous scopes (4000 us)");
        Check(snap.offThreadExclusiveUs == 9000ull,
              "P1-08: concurrent worker synchronous scope accounted in offThreadExclusiveUs (9000 us)");
        Check(snap.cpuThreadTotalUs == 13000ull,
              "P1-08: cpuThreadTotalUs combines owner (4000) + off-thread (9000) = 13000 us");
        Check(snap.overlapExcessUs == 0ull,
              "P1-08: concurrent worker scope never fabricates single-thread overlapExcessUs");
        Check(snap.buckets[static_cast<int>(AttrBucket::Unattributed)].exclusiveUs == 6000ull,
              "P1-08: frame wall residual stays accurate (10000 - 4000 = 6000 us)");
        Check(snap.buckets[static_cast<int>(AttrBucket::FilesystemVfs)].exclusiveUs == 0ull &&
              snap.buckets[static_cast<int>(AttrBucket::FilesystemVfs)].workerExclusiveUs == 9000ull,
              "P1-08: bucket separates owner exclusiveUs (0) from workerExclusiveUs (9000)");
    }

    // -------------------------------------------------------------------------
    // 13. P1-08: TakeFrame() while another thread still holds an ACTIVE scope
    // -------------------------------------------------------------------------
    {
        FrameAttribution raceAttr;
        raceAttr.BindOwnerThread();
        gNowUs = 2000000ull;
        raceAttr.SetClock(&MockNow);

        std::mutex m;
        std::condition_variable cv;
        bool workerInside = false;
        bool releaseWorker = false;

        std::thread worker([&]() {
            AttrScope activeWorker(AttrBucket::FilesystemVfs, raceAttr);
            {
                std::lock_guard<std::mutex> lk(m);
                workerInside = true;
            }
            cv.notify_all();
            {
                std::unique_lock<std::mutex> lk(m);
                cv.wait(lk, [&]() { return releaseWorker; });
            }
        });

        {
            std::unique_lock<std::mutex> lk(m);
            cv.wait(lk, [&]() { return workerInside; });
        }
        {
            AttrScope mainScope(AttrBucket::RenderPrep, raceAttr);
            gNowUs += 3000ull;
        }
        // TakeFrame while worker still has active scope on its thread-local stack!
        const auto f1 = raceAttr.TakeFrame(8000ull);
        Check(f1.measuredExclusiveUs == 3000ull &&
              f1.buckets[static_cast<int>(AttrBucket::Unattributed)].exclusiveUs == 5000ull &&
              f1.offThreadExclusiveUs == 0ull,
              "P1-08: TakeFrame while worker scope is still active stays race-free and preserves owner wall residual");

        gNowUs += 2000ull; // worker runs 5000 us total before popping
        {
            std::lock_guard<std::mutex> lk(m);
            releaseWorker = true;
        }
        cv.notify_all();
        worker.join();

        const auto f2 = raceAttr.TakeFrame(8000ull);
        Check(f2.measuredExclusiveUs == 0ull &&
              f2.offThreadExclusiveUs == 5000ull &&
              f2.buckets[static_cast<int>(AttrBucket::Unattributed)].exclusiveUs == 8000ull,
              "P1-08: worker scope popping after TakeFrame lands cleanly in next frame offThreadExclusiveUs");
    }

    // -------------------------------------------------------------------------
    // 14. P1-08: Nested / interleaved FrameAttribution instances on same thread
    // -------------------------------------------------------------------------
    {
        FrameAttribution outerAttr, innerAttr;
        outerAttr.SetClock(&MockNow);
        innerAttr.SetClock(&MockNow);
        gNowUs = 3000000ull;

        {
            AttrScope outerScope(AttrBucket::DllUpdate, outerAttr);
            gNowUs += 1000ull;
            {
                AttrScope innerScope(AttrBucket::RenderPrep, innerAttr);
                gNowUs += 2000ull;
                // RecordDirect on outerAttr while innerAttr is on top of TLS stack!
                outerAttr.RecordDirect(AttrBucket::NativeBuilderPlanPath, 500ull);
                // TakeFrame on outerAttr while innerAttr is on top of TLS stack!
                const auto midOuter = outerAttr.TakeFrame(3000ull);
                Check(midOuter.buckets[static_cast<int>(AttrBucket::DllUpdate)].exclusiveUs == 2500ull &&
                      midOuter.buckets[static_cast<int>(AttrBucket::NativeBuilderPlanPath)].exclusiveUs == 500ull &&
                      midOuter.overlapExcessUs == 0ull,
                      "P1-08: outerAttr RecordDirect & TakeFrame walk past innerAttr frame cleanly");
                gNowUs += 1500ull;
            }
            const auto innerSnap = innerAttr.TakeFrame(4000ull);
            Check(innerSnap.buckets[static_cast<int>(AttrBucket::RenderPrep)].exclusiveUs == 3500ull,
                  "P1-08: innerAttr remains completely unaffected by outerAttr RecordDirect/TakeFrame");
            gNowUs += 500ull;
        }
        const auto tailOuter = outerAttr.TakeFrame(2500ull);
        Check(tailOuter.buckets[static_cast<int>(AttrBucket::DllUpdate)].exclusiveUs == 2000ull,
              "P1-08: outerAttr post-TakeFrame remainder (1500 + 500 = 2000 us) exact");
    }

    // -------------------------------------------------------------------------
    // 15. P1-08: PresentTrace swap-chain identity, device recreation, occlusion,
    //     failed Present, CSV completion, and shutdown
    // -------------------------------------------------------------------------
    {
        using namespace vrv::performance;
        PresentTrace trace;
        trace.SetClock(&MockNow);
        const auto csvPath = std::filesystem::temp_directory_path() / L"vrv_p108_present_test.csv";
        std::error_code ec;
        std::filesystem::remove(csvPath, ec);

        // Configure 1-second CSV capture
        trace.Configure(csvPath, 1);
        Check(trace.Arm(), "P1-08: PresentTrace Arm succeeds");

        // Normal frames on SwapChain A (0x1000)
        PresentTelemetrySample tele{};
        gNowUs = 1000000ull; trace.Begin(false, 0x1000u);
        gNowUs = 1001000ull; Check(trace.End(true, nullptr, nullptr, &tele) && !tele.hasFrame, "first present anchors cadence");
        gNowUs = 1016000ull; trace.Begin(false, 0x1000u);
        gNowUs = 1017000ull; Check(trace.End(true, nullptr, nullptr, &tele) && tele.hasFrame && tele.frameUs == 16000ull && tele.presentUs == 1000ull,
                                   "second present produces exact 16 ms frameUs and 1 ms presentUs");

        // Focus loss / DXGI_STATUS_OCCLUDED for 5 seconds!
        gNowUs = 1033000ull; trace.Begin(false, 0x1000u);
        gNowUs = 1034000ull; Check(!trace.End(false, nullptr, nullptr, &tele, true), "occluded present returns false");
        Check(trace.OccludedPresentCount() == 1, "occlusion counter incremented");

        // Recovery 5 seconds later: first S_OK present MUST NOT fabricate a 5,000,000 us frame spike!
        gNowUs = 6034000ull; trace.Begin(false, 0x1000u);
        gNowUs = 6035000ull; Check(trace.End(true, nullptr, nullptr, &tele) && !tele.hasFrame,
                                   "P1-08: first present after occlusion recovery re-anchors without bogus 5s spike");
        gNowUs = 6050000ull; trace.Begin(false, 0x1000u);
        gNowUs = 6051000ull; Check(trace.End(true, nullptr, nullptr, &tele) && tele.hasFrame && tele.frameUs == 16000ull,
                                   "P1-08: second present after occlusion recovery resumes clean 16 ms delta");

        // Failed Present (e.g. DXGI_ERROR_DEVICE_RESET)
        gNowUs = 6067000ull; trace.Begin(false, 0x1000u);
        gNowUs = 6068000ull; Check(!trace.End(false, nullptr, nullptr, &tele, false), "failed present returns false");
        Check(trace.FailedPresentCount() == 1, "failed present counter incremented");

        // Device recreation: NEW swap-chain pointer 0x2000!
        gNowUs = 8068000ull; trace.Begin(false, 0x2000u);
        gNowUs = 8069000ull; Check(trace.End(true, nullptr, nullptr, &tele) && !tele.hasFrame && tele.swapChanged,
                                   "P1-08: swap-chain identity change resets cadence and flags swapChanged");
        Check(trace.SwapChainResetCount() == 1 && trace.CurrentSwapChainId() == 0x2000u,
              "P1-08: swap-chain reset counted and new identity tracked");
        gNowUs = 8084000ull; trace.Begin(false, 0x2000u);
        gNowUs = 8085000ull; Check(trace.End(true, nullptr, nullptr, &tele) && tele.hasFrame && tele.frameUs == 16000ull,
                                   "P1-08: second present on recreated swap-chain reports clean 16 ms delta");

        // Feed clean 16 ms frames until 1-second CSV completes (63 frames * 16 ms > 1 s)
        for (int i = 0; i < 65 && !trace.Complete(); ++i) {
            gNowUs += 15000ull; trace.Begin(false, 0x2000u);
            gNowUs += 1000ull;  trace.End(true, nullptr, nullptr, &tele);
        }

        // CSV should now be Complete (elapsed >= 1s) with ZERO multi-second bogus spikes!
        Check(trace.Complete(), "P1-08: CSV reaches Complete state");
        PresentTrace::Output out{};
        Check(trace.Take(out, false) && out.complete && !out.samples.empty(), "P1-08: Take extracts completed CSV");
        std::uint64_t expectedElapsed = 0;
        for (const auto &s : out.samples) {
            expectedElapsed += s.frame;
            Check(s.frame == 16000ull && s.elapsed == expectedElapsed,
                  "P1-08: CSV has contiguous elapsed_us and ZERO bogus occlusion/device-reset spikes");
        }
        Check(out.Save() && std::filesystem::is_regular_file(csvPath, ec), "P1-08: completed CSV writes to disk cleanly");
        std::filesystem::remove(csvPath, ec);

        // Continuous telemetry STILL runs after CSV completion!
        gNowUs += 15000ull; trace.Begin(false, 0x2000u);
        gNowUs += 1000ull;  Check(trace.End(true, nullptr, nullptr, &tele) && tele.hasFrame && tele.frameUs == 16000ull,
                                  "P1-08: continuous telemetry stays active after CSV completion");

        // Partial CSV shutdown flush + telemetry reset
        trace.Configure(csvPath, 60);
        Check(trace.Arm(), "re-arm for shutdown test");
        gNowUs += 15000ull; trace.Begin(false, 0x2000u);
        gNowUs += 1000ull;  trace.End(true);
        gNowUs += 15000ull; trace.Begin(false, 0x2000u);
        gNowUs += 1000ull;  trace.End(true);
        PresentTrace::Output partial{};
        Check(trace.Take(partial, true) && !partial.complete && partial.samples.size() == 1,
              "P1-08: shutdown Take flushes partial CSV cleanly");
        trace.ResetTelemetry();
        Check(trace.CurrentSwapChainId() == 0, "P1-08: ResetTelemetry clears swap-chain state cleanly");
    }

    std::printf("PASS: %d frame attribution checks\n", gChecks);
    return 0;
}
