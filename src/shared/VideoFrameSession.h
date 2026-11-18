#pragma once
#include "VideoFrameCapture.h"
#include "VideoFrameOwner.h"
#include "VideoFrameRecorder.h"
namespace vrv { namespace video { namespace frames {
// One take, constructed/driven/destroyed by the render owner. A native host
// posts UI requests to that owner; neither the encoder nor a control thread
// acquires/releases immediate-context resources. Recreate for a new take.
class RenderSession {
    const DWORD owner_=GetCurrentThreadId();
    Settings settings_;
    std::shared_ptr<ResourceBudget> budget_;
    RenderCapture capture_;
    OwnerReadback readback_;
    Recorder recorder_;
    std::unique_ptr<FrameSource> pending_;
    std::uint64_t epoch_=0,pendingTime_=0;
    bool started_=false,frame_=false,stopping_=false,closed_=false;
    void Owner()const{if(GetCurrentThreadId()!=owner_)throw std::runtime_error("Native recording lifecycle requires its render owner.");}
public:
    RenderSession(ID3D11DeviceContext* context,Settings settings,std::uint64_t gpuLimit=512ULL*1024*1024,std::uint64_t retainedLimit=512ULL*1024*1024):settings_(std::move(settings)),budget_(std::make_shared<ResourceBudget>(gpuLimit)),capture_(context,budget_),readback_(retainedLimit),recorder_(retainedLimit) {}
    RenderSession(const RenderSession&)=delete;
    RenderSession& operator=(const RenderSession&)=delete;
    ~RenderSession(){if(recorder_.Status().busy)recorder_.Abort("Recording host closed before output completed.");readback_.Close();recorder_.Wait();}
    RecordingStatus Status()const{return recorder_.Status();}
    // Peak GPU reservation and its cap, reported with the take summary so an
    // exhausted budget is visible without reproducing the take.
    std::uint64_t GpuPeak()const{return budget_->Peak();}
    std::uint64_t GpuLimit()const{return budget_->limit;}
    RenderCapture& Graphics(){Owner();return capture_;}
    bool CapturingFrame()const{Owner();return frame_;}
    void Abort(const std::string& error) {
        Owner();stopping_=true;frame_=false;capture_.Suspend();pending_.reset();recorder_.Abort(error);
        if(!closed_){readback_.Close();closed_=true;}
    }
    void Pump(unsigned maximum=32) {
        Owner();
        if(capture_.Failed()){try{capture_.Rethrow();}catch(const std::exception& error){Abort(error.what());}catch(...){Abort("Unexpected native acquisition failure.");}}
        for(unsigned count=0;count<maximum&&!closed_;++count)if(!readback_.PumpOne())break;
        if(recorder_.Status().stage==RecordingStage::Failed&&!closed_)Abort(recorder_.Status().error);
    }
    bool Begin(std::uint64_t epoch,ID3D11Texture2D* color,ID3D11Texture2D* depth) {
        Owner();Pump();if(stopping_)return false;
        // A native frame that never reached Present (a skipped or minimised
        // presentation) leaves its tape live; drop it and keep the take alive
        // instead of failing. Output backpressure only skips this frame, and the
        // recorder repeats the last written one.
        if(pending_)return false;
        if(frame_)DropFrame();
        if(!started_){if(!color)throw std::runtime_error("Recording needs the native main color target.");D3D11_TEXTURE2D_DESC desc{};color->GetDesc(&desc);if(!recorder_.Start(settings_,desc.Width,desc.Height))throw std::runtime_error("Frame output worker could not start.");started_=true;}
        const auto stage=recorder_.Status().stage;if(stage!=RecordingStage::Starting&&stage!=RecordingStage::Recording)return false;
        capture_.Begin(epoch,color,depth);epoch_=epoch;frame_=true;return true;
    }
    bool SceneEnd(const Camera& camera){Owner();return frame_&&capture_.SceneEnd(camera);}
    bool SnapshotScene(const Camera& camera){Owner();return frame_&&capture_.SnapshotScene(camera);}
    void SealScene(){Owner();if(frame_)capture_.SealScene();}
    // The host's visible drop path for a frame whose main scene never matched.
    void DropFrame(){Owner();if(!frame_)return;capture_.Discard();frame_=false;}
    DWORD OwnerThread()const{return owner_;}
    bool BeforePresent(ID3D11Texture2D* screen,std::uint64_t time) {
        Owner();Pump();if(!frame_||stopping_)return false;
        pending_=capture_.Present(epoch_,screen,settings_);pendingTime_=time;frame_=false;return true;
    }
    void AfterPresent(HRESULT result) {
        Owner();
        if(pending_){
            if(result!=S_OK){Abort("Native presentation did not display the captured frame.");return;}
            if(recorder_.Status().stage==RecordingStage::Recording){auto proxy=readback_.Wrap(std::move(pending_),settings_);recorder_.SubmitSource(pendingTime_,std::move(proxy));}
            else pending_.reset();
        }
        Pump();
    }
    void Stop(std::uint64_t time) {
        Owner();if(stopping_)return;stopping_=true;frame_=false;capture_.Suspend();pending_.reset();
        if(started_)recorder_.Stop(time);
    }
    void Finish(std::uint64_t time,DWORD timeoutMs=10000) {
        Owner();Stop(time);const auto deadline=GetTickCount64()+timeoutMs;
        while(recorder_.Status().busy&&GetTickCount64()<deadline){Pump();if(recorder_.Status().busy)Sleep(1);}
        if(recorder_.Status().busy)Abort("Recording output did not finish within the host shutdown deadline.");
        if(!closed_){readback_.Close();closed_=true;}recorder_.Wait();
    }
};
} } }
