#pragma once
// Native frame recorder host. Owns the reviewed Public185 hook set
// (frame begin, semantic source scopes, render items, presentation) and drives
// exactly one RenderSession through real presented frames. Every GPU call stays
// on the thread that receives the native callbacks; the UI only posts requests.
#include "EngineFrameCamera.h"
#include "EngineFrameCapture.h"
#include "EngineFrameLayers.h"
#include "EngineFrameTargets.h"
#include "FrameGuard.h"
#include "FrameAttribution.h"
#include "MotionTrace.h"
#include "PerformanceCapture.h"
#include "VideoCaptureTake.h"
#include "VideoFrameSession.h"
#include <atomic>
#include <cstdio>
#include <mutex>
#include <string>
namespace vrv { namespace video { namespace frames {
class CaptureHost {
public:
    using Report=void (*)(const char*);
    // A take versions every mutable input of the main scene and keeps one
    // RGBA32F grid per semantic pass, so the working set scales with resolution
    // and MSAA. 512 MiB ran out on the first frame of a 1914x1055 camera-pod
    // take; the cap is a safety net against runaway allocation, not a target.
    static constexpr std::uint64_t kGpuBudget=2048ULL*1024*1024;
    static constexpr std::uint64_t kRetainedBudget=1024ULL*1024*1024;
private:
    HMODULE module_=nullptr;
    SourceHooks sources_;
    PresentationHooks presentation_;
    RenderItemHooks items_;
    vrv::performance::PresentTrace performance_;
    Report report_=nullptr;
    std::unique_ptr<RenderSession> session_;
    NativeFrameTargets targets_;
    Settings settings_{};
    Camera camera_{};
    mutable std::mutex mutex_;
    std::string detail_="Frames are not being recorded.",error_;
    std::atomic<int> state_{static_cast<int>(CaptureState::Idle)};
    std::atomic<bool> start_{false},stop_{false},installed_{false};
    std::uint64_t epoch_=0,dropped_=0,frames_=0;
    std::uint64_t began_=0;          // when the take began waiting for its first frame
    std::string folder_;             // the take's folder, for the panel's text
    bool begun_=false,snapshotted_=false,sealed_=false,stopping_=false;
    CaptureHost()=default;
    void Set(CaptureState state,std::string detail) {
        state_.store(static_cast<int>(state));
        std::lock_guard<std::mutex> guard(mutex_);detail_=std::move(detail);
    }
    std::string TakeText()const {
        std::lock_guard<std::mutex> guard(mutex_);return detail_;
    }
    static std::string MiB(std::uint64_t bytes) {return std::to_string(bytes/(1024ULL*1024ULL))+" MiB";}
    void Fail(const char* why) noexcept {
        // A take that wrote nothing usually dropped every presented frame: the
        // reported reason alone hides that, so the count travels with it.
        const std::string text=(why?why:"Recording failed.")+(dropped_?" ("+std::to_string(dropped_)+" presented frame(s) dropped)":"");
        std::string peak;
        if(session_) {peak=" (GPU peak "+MiB(session_->GpuPeak())+" of "+MiB(session_->GpuLimit())+")";try{session_->Abort(text);}catch(...){}session_.reset();}
        sources_.Enable(false);items_.Enable(false);presentation_.Enable(false);
        // P1-04: Keep presentation hook active for always-on lightweight Present telemetry.
        begun_=snapshotted_=sealed_=stopping_=false;start_.store(false);stop_.store(false);
        Set(CaptureState::Failed,text+peak);
        if(report_)report_(("Capture host: "+text+peak).c_str());
    }
    void BeginTake() {
        targets_=CaptureTargets(module_);
        auto settings=[&]{std::lock_guard<std::mutex> guard(mutex_);return settings_;}();
        auto folder=settings.folder.u8string();
        session_=std::make_unique<RenderSession>(targets_.context.Get(),std::move(settings),kGpuBudget,kRetainedBudget);
        epoch_=0;dropped_=frames_=0;begun_=snapshotted_=sealed_=false;
        folder_=folder;began_=CaptureTime100ns();
        Set(CaptureState::Starting,"Preparing the take in "+folder);
        if(report_)report_(("Capture host: take started in "+folder+", GPU budget "+MiB(kGpuBudget)+", retained budget "+MiB(kRetainedBudget)).c_str());
    }
    void Advance() {
        ++epoch_;
        if(!session_->Begin(epoch_,targets_.color.Get(),targets_.depth.Get())) {
            // Still preparing: the panel says how long, so a take that never
            // gets a frame is not mistaken for one that is quietly recording.
            begun_=false;
            const auto waited=CaptureTime100ns()>began_?(CaptureTime100ns()-began_)/10000000ULL:0;
            Set(CaptureState::Starting,"Preparing the take in "+folder_+", "+std::to_string(waited)+" s");
            return;
        }
        begun_=true;snapshotted_=sealed_=false;
        Set(CaptureState::Recording,"Recording the take in "+folder_+PlayerFrameText());
    }
    // ", 12 frame(s)": the count is the take's presented frames so far, so the
    // panel shows that the game is being recorded while it happens.
    std::string PlayerFrameText()const {
        return frames_?"). "+std::to_string(frames_)+" frame(s) recorded":"). Waiting for the first frame;";
    }
    void Finish() {
        std::string error;
        try{session_->Finish(CaptureTime100ns());}catch(const std::exception& failure){error=failure.what();}
        const auto status=session_->Status();frames_=status.frames;
        const auto peak=MiB(session_->GpuPeak());
        session_.reset();sources_.Enable(false);items_.Enable(false);stopping_=false;begun_=snapshotted_=sealed_=false;
        // P1-04: Keep presentation hook active for always-on lightweight Present telemetry.
        if(error.empty()&&status.stage==RecordingStage::Complete) {
            Set(CaptureState::Complete,std::to_string(frames_)+" frames written to "+status.folder.u8string()+", GPU peak "+peak);
            if(report_)report_(("Capture host: take complete, "+std::to_string(frames_)+" frames, GPU peak "+peak).c_str());
        }
        else Set(CaptureState::Failed,error.empty()?(status.error.empty()?"Recording output did not complete.":status.error):error);
    }
    void SourceCallback(SourceEvent event,Layer layer) noexcept {
        try {
            switch(event) {
            case SourceEvent::FrameBegin:
                if(stop_.exchange(false)&&!stopping_) {
                    stopping_=true;
                    if(session_)Set(CaptureState::Stopping,"Finishing the last captured frame."); else Set(CaptureState::Failed,"Recording stopped before the first native frame.");
                    if(session_)session_->Stop(CaptureTime100ns());
                }
                if(start_.exchange(false))BeginTake();
                if(!session_)return;
                // A take that never reaches its first frame would sit in
                // "Preparing" for ever: after ten seconds it says so and stops.
                if(!begun_&&!stopping_&&CaptureTime100ns()>began_&&CaptureTime100ns()-began_>10ULL*10000000ULL) {
                    Fail("The take got no frame in ten seconds; its first native frame never completed.");
                    return;
                }
                if(stopping_){session_->Pump();if(!session_->Status().busy)Finish();else Set(CaptureState::Finalizing,"Encoding captured frames.");return;}
                Advance();
                break;
            case SourceEvent::Enter:if(begun_&&session_)session_->Graphics().Enter(layer);break;
            case SourceEvent::Leave:if(begun_&&session_)session_->Graphics().Leave(layer);break;
            case SourceEvent::SceneEnd:
                if(begun_&&session_&&!snapshotted_){camera_=CaptureCamera(module_);snapshotted_=session_->SnapshotScene(camera_);}
                break;
            case SourceEvent::FrameReady:
                if(session_&&snapshotted_&&!sealed_){session_->SealScene();sealed_=true;}
                break;
            }
        }
        catch(const std::exception& failure){Fail(failure.what());}
        catch(...){Fail("Unexpected native capture failure.");}
    }
    void ItemCallback(ItemEvent event,std::uintptr_t item) noexcept {
        try {
            if(!session_||!begun_)return;
            if(event==ItemEvent::Enqueue)session_->Graphics().Enqueue(item);
            else if(event==ItemEvent::BeforeDraw)session_->Graphics().BeforeDraw(item);
            else session_->Graphics().AfterDraw(item);
        }
        catch(const std::exception& failure){Fail(failure.what());}
        catch(...){Fail("Unexpected native render-item failure.");}
    }
    void BeforePresent(IDXGISwapChain* chain) noexcept {
        try {
            if(!session_||!begun_)return;
            if(!sealed_&&snapshotted_){session_->SealScene();sealed_=true;}
            // A frame without its verified main scene is dropped visibly; the
            // tape is never carried into the next frame.
            if(!sealed_){session_->DropFrame();begun_=false;++dropped_;Set(CaptureState::Recording,TakeText());return;}
            ComPtr<ID3D11Texture2D> screen;
            if(!chain||FAILED(chain->GetBuffer(0,IID_PPV_ARGS(&screen)))){Fail("The presented swap-chain buffer is unavailable.");return;}
            if(session_->BeforePresent(screen.Get(),CaptureTime100ns()))begun_=false;
        }
        catch(const std::exception& failure){Fail(failure.what());}
        catch(...){Fail("Unexpected native presentation failure.");}
    }
    void AfterPresent(HRESULT result) noexcept {
        vrv::performance::PresentTelemetrySample tele{};
        const bool ok = (result == S_OK);
        const bool occluded = (result == DXGI_STATUS_OCCLUDED);
        if(performance_.End(ok, nullptr, nullptr, &tele, occluded)) {
            if(tele.swapChanged) {
                vrv::perf::InvalidatePresent();
                if(report_) report_("Capture host: DXGI swap-chain change detected; Present telemetry cadence reset");
            }
            if(tele.hasFrame) {
                const unsigned clampedFrame = tele.frameUs > 600000000ull ? 600000000u : static_cast<unsigned>(tele.frameUs);
                const unsigned clampedWait  = tele.presentUs > 600000000ull ? 600000000u : static_cast<unsigned>(tele.presentUs);
                vrv::perf::PresentSample(clampedFrame, clampedWait, vrv::motion::Trace::Now());
            }
            vrv::perf::attribution.RecordDirect(vrv::perf::AttrBucket::DxgiPresentWait, tele.presentUs);
        } else {
            if(!ok || occluded || tele.swapChanged) vrv::perf::InvalidatePresent();
            if(tele.swapChanged && report_) {
                report_("Capture host: DXGI swap-chain change detected; Present telemetry cadence reset");
            }
        }
        try{if(!session_)return;session_->AfterPresent(result);frames_=session_->Status().frames;
            if(begun_||snapshotted_)return;Set(CaptureState::Recording,"Recording the take in "+folder_+PlayerFrameText());}
        catch(const std::exception& failure){Fail(failure.what());}
        catch(...){Fail("Unexpected native presentation failure.");}
    }
    static void __cdecl Source_(SourceEvent event,Layer layer) noexcept{Host().SourceCallback(event,layer);}
    static void __cdecl Item_(ItemEvent event,std::uintptr_t item) noexcept{Host().ItemCallback(event,item);}
    static void __cdecl Present_(IDXGISwapChain* chain, UINT, UINT flags) noexcept {
        auto& host = Host();
        host.BeforePresent(chain);
        host.performance_.Begin((flags & DXGI_PRESENT_TEST) != 0, reinterpret_cast<std::uintptr_t>(chain));
    }
    static void __cdecl Presented_(HRESULT result) noexcept{Host().AfterPresent(result);}
public:
    static CaptureHost& Host(){static CaptureHost host;return host;}
    CaptureHost(const CaptureHost&)=delete;
    CaptureHost& operator=(const CaptureHost&)=delete;
    void ConfigurePerformance(const std::filesystem::path& path, unsigned seconds) {
        performance_.Configure(path, seconds);
    }
    void ArmPerformance() {
        // PresentTrace::Arm() resets telemetry only on its Configured ->
        // Recording transition; repeated calls from Update() must be no-ops.
        if(performance_.Arm()) presentation_.Enable(true);
    }
    void ResetTelemetry() noexcept {
        performance_.ResetTelemetry();
    }
    void FlushPerformance(bool shutdown = false) {
        vrv::performance::PresentTrace::Output output;
        if(!performance_.Take(output, shutdown)) return;
        // P1-04: Keep presentation hook enabled while installed so FrameGuard &
        // FrameAttribution continue receiving Present timing after CSV capture ends.
        if(shutdown) presentation_.Enable(false);
        if(!output.samples.empty() && report_) {
            if(!output.Save()) report_("Performance capture: CSV write failed");
            else if(output.capped) report_("Performance capture: CSV reached its sample limit");
            else if(!output.complete) report_("Performance capture: partial CSV saved at mission exit");
            else report_("Performance capture: CSV saved");
        }
    }
    bool Install(HMODULE module,Report report=nullptr) {
        if(installed_.load())return true;
        module_=module;report_=report;
        if(!sources_.Install(module,Source_)||!presentation_.Install(module,Present_,Presented_)||!items_.Install(module,Item_)) {
            sources_.Remove();presentation_.Remove();items_.Remove();
            Set(CaptureState::Failed,"The native capture instruction sites do not match this BZCC build; recording is unavailable.");
            if(report_)report_("Capture host: native instruction sites do not match; recording is unavailable");
            return false;
        }
        installed_.store(true);
        // P1-04: Enable lightweight Present timing continuously once installed
        // (sources_ and items_ remain disabled until a video take starts).
        performance_.ResetTelemetry();
        presentation_.Enable(true);
        Set(CaptureState::Idle,"Frames are not being recorded.");
        if(report_)report_("Capture host: native frame, source, item and presentation hooks installed");
        return true;
    }
    // Never runs GPU work off the render owner: an unfinished take is reported
    // and abandoned rather than finalized from an unrelated thread.
    void Shutdown() {
        FlushPerformance(true);
        performance_.ResetTelemetry();
        if(session_) {
            if(session_->OwnerThread()==GetCurrentThreadId()){try{session_->Abort("The video host shut down before the take finished.");}catch(...){}session_.reset();}
            else {if(report_)report_("Capture host: an unfinished take cannot be finalized off its render thread; it stays incomplete.");session_.release();}
        }
        sources_.Enable(false);items_.Enable(false);presentation_.Enable(false);
        sources_.Remove();presentation_.Remove();items_.Remove();
        installed_.store(false);begun_=snapshotted_=sealed_=stopping_=false;start_.store(false);stop_.store(false);
        Set(CaptureState::Idle,"Frames are not being recorded.");
    }
    bool Start(Settings settings,std::string& reason) {
        if(!installed_.load()){reason="The native recorder is unavailable in this build.";return false;}
        if(Active()){reason="A take is already running: "+Detail();return false;}
        if(settings.folder.empty()){reason="Set the output folder before recording.";return false;}
        if(!installed_.load()||settings.fps.numerator==0||settings.fps.denominator==0){reason="The take configuration is incomplete.";return false;}
        {std::lock_guard<std::mutex> guard(mutex_);settings_=std::move(settings);error_.clear();detail_="Waiting for the next presented frame.";}
        epoch_=dropped_=frames_=0;stopping_=false;
        // The frame and render-item gates keep their cheap bypass while idle;
        // a take needs their real callbacks, so they are switched on here.
        sources_.Enable(true);items_.Enable(true);presentation_.Enable(true);
        state_.store(static_cast<int>(CaptureState::Armed));
        start_.store(true);reason.clear();return true;
    }
    void Stop() {
        if(!Active())return;
        Set(CaptureState::Stopping,"Finishing the last captured frame.");
        stop_.store(true);
    }
    bool Active()const{return start_.load()||stop_.load()||CaptureStateActive(State());}
    CaptureState State()const{return static_cast<CaptureState>(state_.load());}
    std::string Detail()const{std::lock_guard<std::mutex> guard(mutex_);return detail_;}
    std::uint64_t Frames()const{return frames_;}
    std::uint64_t Dropped()const{return dropped_;}
};
} } }
