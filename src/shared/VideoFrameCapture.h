#pragma once
#include "VideoFrameTape.h"
#include "VideoFrameCategories.h"
#include <mutex>
namespace vrv { namespace video { namespace frames {
// One render-owner adapter for the real context notifications, source/item
// tags and SceneEnd/Present pair. Native callbacks report failures here and
// keep forwarding; resources are released only outside a context callback.
class RenderCapture {
    const DWORD owner_=GetCurrentThreadId();
    ComPtr<ID3D11DeviceContext> context_;
    std::shared_ptr<ResourceBudget> budget_;
    ResourceVersions snapshots_;
    SceneCapture scene_;
    RenderCategories categories_;
    ContextHooks hooks_;
    ComPtr<ID3D11Texture2D> color_,depth_;
    std::unique_ptr<SemanticTape> tape_;
    std::shared_ptr<const SceneSnapshot> snapshot_;
    std::uint64_t epoch_=0;
    std::atomic<bool> recording_{false};
    bool sealed_=false,presented_=false;
    std::atomic<bool> failed_{false};
    mutable std::mutex failureMutex_;
    std::exception_ptr failure_;
    void Owner()const{if(GetCurrentThreadId()!=owner_)throw std::runtime_error("Frame acquisition requires its render owner.");}
    static void Before(void* user,ID3D11DeviceContext*,const GpuCommand& command)noexcept {
        auto& self=*static_cast<RenderCapture*>(user);
        if(!self.recording_||self.failed_.load())return;
        try{self.tape_->Before(command,self.categories_.Current());}catch(...){self.Fail(std::current_exception());}
    }
    static void After(void* user,ID3D11DeviceContext*,const GpuCommand& command,HRESULT result)noexcept {
        auto& self=*static_cast<RenderCapture*>(user);
        if(!self.recording_||self.failed_.load())return;
        try{self.tape_->After(command,result);}catch(...){self.Fail(std::current_exception());}
    }
public:
    RenderCapture(ID3D11DeviceContext* context,std::shared_ptr<ResourceBudget> budget):context_(context),budget_(std::move(budget)),snapshots_(context,budget_),scene_(context,snapshots_) {
        if(!budget_||!context||context->GetType()!=D3D11_DEVICE_CONTEXT_IMMEDIATE)throw std::runtime_error("Frame acquisition needs an immediate context and shared memory budget.");
        if(!hooks_.Install(context,{this,Before,After}))throw std::runtime_error("Frame acquisition could not own the native context observers.");
    }
    RenderCapture(const RenderCapture&)=delete;
    RenderCapture& operator=(const RenderCapture&)=delete;
    ~RenderCapture(){hooks_.Enable(false);hooks_.Remove();}
    void Fail(std::exception_ptr failure)noexcept {
        if(!failure)return;
        std::lock_guard<std::mutex> guard(failureMutex_);
        if(!failure_)failure_=std::move(failure);
        failed_.store(true);
    }
    bool Failed()const noexcept{return failed_.load();}
    void Suspend(){Owner();recording_=false;hooks_.Enable(false);}
    void Rethrow()const {
        if(!failed_.load())return;
        std::exception_ptr failure;{std::lock_guard<std::mutex> guard(failureMutex_);failure=failure_;}
        if(failure)std::rethrow_exception(failure);
        throw std::runtime_error("Native frame acquisition failed.");
    }
    void Begin(std::uint64_t epoch,ID3D11Texture2D* color,ID3D11Texture2D* depth) {
        Owner();Rethrow();
        if(!color||!depth||!epoch||epoch<=epoch_||(epoch_&&!presented_))throw std::runtime_error("A native capture frame needs fresh main targets after its previous presentation.");
        hooks_.Enable(false);recording_=false;ContextHooks::Bypass bypass;
        categories_.BeginFrame();scene_.Begin(epoch);
        auto tape=std::make_unique<SemanticTape>(context_.Get(),color,depth,epoch,budget_);
        color_=color;depth_=depth;tape_=std::move(tape);snapshot_.reset();epoch_=epoch;sealed_=presented_=false;
        recording_=true;hooks_.Enable(true);
    }
    // Source scopes may span worker enqueues; actual draw scopes are restored
    // later from the item's enqueue tag, even after its source has returned.
    void Enter(Layer layer){Owner();Rethrow();categories_.Enter(layer);}
    void Leave(Layer layer){Owner();Rethrow();categories_.Leave(layer);}
    void Enqueue(std::uintptr_t item){if(!failed_.load())categories_.Enqueue(item);}
    void BeforeDraw(std::uintptr_t item){Owner();Rethrow();categories_.BeforeDraw(item);}
    void AfterDraw(std::uintptr_t item){Owner();Rethrow();categories_.AfterDraw(item);}
    bool MainScene()const {
        Owner();if(!recording_||snapshot_||failed_.load())return false;
        ComPtr<ID3D11RenderTargetView> target;ComPtr<ID3D11DepthStencilView> depth;
        context_->OMGetRenderTargets(1,&target,&depth);if(!target||!depth)return false;
        ComPtr<ID3D11Resource> targetResource,depthResource;target->GetResource(&targetResource);depth->GetResource(&depthResource);
        return targetResource.Get()==color_.Get()&&depthResource.Get()==depth_.Get();
    }
    bool SnapshotScene(const Camera& camera) {
        Owner();Rethrow();if(!MainScene())return false;
        categories_.Boundary();
        snapshot_=scene_.Scene(camera);return true;
    }
    // Native HUD/overlays are still main-target Other commands. Seal after
    // their final queue flush, before the scene's presentation resolve/blit.
    void SealScene() {
        Owner();Rethrow();if(!snapshot_||sealed_)throw std::runtime_error("Semantic sealing requires its unconsumed main scene snapshot.");
        categories_.Boundary();tape_->Finish(snapshot_);recording_=false;sealed_=true;
    }
    bool SceneEnd(const Camera& camera) {
        if(!SnapshotScene(camera))return false;SealScene();return true;
    }
    // A frame that cannot be paired with its main scene is dropped explicitly:
    // the observers stop and the half-recorded tape never reaches the next frame.
    void Discard() {
        Owner();hooks_.Enable(false);recording_=false;tape_.reset();snapshot_.reset();
        sealed_=false;presented_=true;
    }
    std::unique_ptr<FrameSource> Present(std::uint64_t epoch,ID3D11Texture2D* screen,Settings settings) {
        Owner();Rethrow();
        if(!sealed_||presented_||epoch!=epoch_)throw std::runtime_error("Native presentation requires its matching completed main scene.");
        bool separated=false;for(int layer=World;layer<=Other;++layer)separated|=settings.Selected(static_cast<Layer>(layer));
        if(separated&&!settings.orderedLayers)throw std::runtime_error("Native separated frames require ordered semantic output.");
        hooks_.Enable(false);
        auto result=scene_.Present(epoch,screen,std::move(settings),std::move(tape_));presented_=true;return result;
    }
};
} } }
