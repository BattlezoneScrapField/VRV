#pragma once
#include "VideoFramePass.h"
#include "VideoFrameChanges.h"
#include "VideoFrameScene.h"
namespace vrv { namespace video { namespace frames {
// Capture receives the known main color/depth identities before their first
// clear. The host verifies those same identities at SceneEnd. No hook install.
class SemanticTape final:public FrameSource {
public:
    struct Run {Layer layer=Other;size_t first=0,last=0;};
private:
    std::vector<Run> runs_;
    enum Kind {Always,Main,ColorClear,DepthClear};
    struct Segment {Kind kind=Always;Layer layer=Other;std::unique_ptr<GraphicsPass> pass,foreground;std::array<float,4> color{};UINT flags=0;UINT8 stencil=0;D3D11_DEPTH_STENCIL_VIEW_DESC depthView{};};
    ComPtr<ID3D11DeviceContext> context_;
    ComPtr<ID3D11Device> device_;
    ComPtr<ID3D11Texture2D> mainColor_,mainDepth_;
    ResourceVersions versions_;
    GraphicsInputs inputs_;
    ResourceChanges changes_;
    std::shared_ptr<RenderResources> graph_;
    std::shared_ptr<const ResourceVersion> color_,depth_,initialDepth_;
    ComPtr<ID3D11RenderTargetView> colorView_;
    std::vector<Segment> segments_;
    GraphicsPass* active_=nullptr,*alternate_=nullptr;
    std::shared_ptr<const SceneSnapshot> scene_;
    DWORD owner_=GetCurrentThreadId();
    std::uint64_t epoch_=0,commands_=0;
    bool colorCleared_=false,depthCleared_=false,drewMain_=false,pendingClear_=false,pending_=false;
    unsigned pendingSlot_=0;
    std::atomic<bool> cancelled_{false};
    FloatCutout cached_;
    size_t cachedSlot_=(std::numeric_limits<size_t>::max)();
    unsigned consumed_=0;
    std::uint64_t retainedBytes_=0;
    void Owner()const{if(GetCurrentThreadId()!=owner_)throw std::runtime_error("Semantic command tape belongs to its render owner.");}
    void Capturing(){Owner();if(scene_)throw std::runtime_error("Semantic tape is already sealed.");}
    void Ready()const{Owner();if(!scene_||cancelled_.load())throw std::runtime_error("Semantic source is unfinished or cancelled.");}
    void Close(){if(active_){active_->Finish();if(alternate_)alternate_->Finish();active_=alternate_=nullptr;}}
    void Space(){if(segments_.size()>=65536)throw std::runtime_error("Semantic tape exceeds its segment budget.");}
    void Stream(Kind kind,Layer layer) {
        if(active_&&segments_.back().kind==kind&&segments_.back().layer==layer)return;Close();Space();Segment segment;segment.kind=kind;segment.layer=layer;segment.pass=std::make_unique<GraphicsPass>(context_.Get(),versions_,inputs_,graph_);if(kind!=Main||layer!=World)segment.pass->ReadOnlyDepth(mainDepth_.Get());if(kind==Main&&layer==World){segment.foreground=std::make_unique<GraphicsPass>(context_.Get(),versions_,inputs_,graph_);segment.foreground->ReadOnlyDepth(mainDepth_.Get());}active_=segment.pass.get();alternate_=segment.foreground.get();segments_.push_back(std::move(segment));
    }
    bool MainDraw() {
        std::array<ID3D11RenderTargetView*,8> pointers{};std::array<ComPtr<ID3D11RenderTargetView>,8> targets;ComPtr<ID3D11DepthStencilView> depth;context_->OMGetRenderTargets(8,pointers.data(),&depth);bool any=false,main=false;
        for(size_t i=0;i<8;++i){targets[i].Attach(pointers[i]);if(targets[i]){any=true;ComPtr<ID3D11Resource> resource;targets[i]->GetResource(&resource);if(resource.Get()==mainColor_.Get())main=true;}}
        if(main)return true;if(depth){ComPtr<ID3D11Resource> resource;depth->GetResource(&resource);if(resource.Get()==mainDepth_.Get()){if(any)throw std::runtime_error("Auxiliary color rendering sharing main depth requires explicit semantic routing.");return true;}}return false;
    }
    static bool DrawSlot(unsigned slot){using namespace contextslots;return slot==Draw||slot==DrawIndexed||slot==DrawInstanced||slot==DrawIndexedInstanced||slot==DrawInstancedIndirect||slot==DrawIndexedInstancedIndirect;}
public:
    SemanticTape(ID3D11DeviceContext* context,ID3D11Texture2D* color,ID3D11Texture2D* depth,std::uint64_t epoch,std::shared_ptr<ResourceBudget> budget):context_(context),mainColor_(color),mainDepth_(depth),versions_(context,std::move(budget)),inputs_(context),changes_(versions_),epoch_(epoch) {
        if(!color||!depth||!epoch)throw std::runtime_error("Semantic tape needs known main targets and a frame epoch.");context->GetDevice(&device_);D3D11_TEXTURE2D_DESC cd{},dd{};color->GetDesc(&cd);depth->GetDesc(&dd);
        if(cd.Width!=dd.Width||cd.Height!=dd.Height||cd.SampleDesc.Count!=dd.SampleDesc.Count||cd.SampleDesc.Quality!=dd.SampleDesc.Quality||cd.ArraySize!=1||dd.ArraySize!=1||cd.MipLevels!=1||dd.MipLevels!=1)throw std::runtime_error("Semantic main color/depth grid is incompatible.");
        ContextHooks::Bypass bypass;graph_=std::make_shared<RenderResources>(versions_,device_.Get(),true);cd.Format=DXGI_FORMAT_R32G32B32A32_FLOAT;color_=versions_.Blank2D(cd);depth_=versions_.Blank2D(dd);initialDepth_=versions_.Fork(depth);graph_->Replace(color,color_);graph_->Replace(depth,depth_);Require(device_->CreateRenderTargetView(color_->copy.Get(),nullptr,&colorView_),"Create shared semantic float target");
    }
    void Before(const GpuCommand& command,Layer category) {
        Capturing();if(++commands_>2000000)throw std::runtime_error("Semantic tape exceeds its command budget.");if(category<World||category>Other)throw std::runtime_error("Semantic draw category is invalid.");if(pending_)throw std::runtime_error("Semantic command notifications are unbalanced.");pending_=true;pendingSlot_=command.slot;
        if(command.slot==contextslots::ClearRenderTargetView||command.slot==contextslots::ClearDepthStencilView){ComPtr<ID3D11Resource> resource;command.view->GetResource(&resource);if(resource.Get()==mainColor_.Get()||resource.Get()==mainDepth_.Get()){const bool color=resource.Get()==mainColor_.Get();if(drewMain_&&color){ComPtr<ID3D11Texture2D> texture;D3D11_TEXTURE2D_DESC desc{};if(SUCCEEDED(resource.As(&texture)))texture->GetDesc(&desc);throw std::runtime_error("Clearing main color after scene draws requires explicit ordered reset support: "+std::to_string(desc.Width)+"x"+std::to_string(desc.Height)+", "+std::to_string(desc.SampleDesc.Count)+" samples, "+std::to_string(segments_.size())+" segments, "+std::to_string(runs_.size())+" runs.");}Close();Space();Segment segment;segment.kind=color?ColorClear:DepthClear;segment.color=command.values;segment.flags=command.numbers[0];segment.stencil=static_cast<UINT8>(command.numbers[1]);if(!color){ComPtr<ID3D11DepthStencilView> view;Require(command.view->QueryInterface(IID_PPV_ARGS(&view)),"Read main clear depth view");view->GetDesc(&segment.depthView);}else{const auto index=segments_.size();runs_.clear();runs_.push_back({World,index,index});}segments_.push_back(std::move(segment));pendingClear_=true;return;}}
        if(!command.mirror){if(DrawSlot(command.slot)&&MainDraw()){if(!colorCleared_||!depthCleared_)throw std::runtime_error("Main semantic recording must observe initial color and depth clears.");drewMain_=true;Stream(Main,category);const auto index=segments_.size()-1;if(runs_.empty()||runs_.back().layer!=category)runs_.push_back({category,index,index});else runs_.back().last=index;}else Stream(Always,Other);}
        else if(!active_)Stream(Always,Other);
        active_->Before(command);if(alternate_)alternate_->Before(command);
    }
    void After(const GpuCommand& command,HRESULT result) {
        Capturing();if(!pending_||pendingSlot_!=command.slot)throw std::runtime_error("Semantic completion does not match its before notification.");pending_=false;const bool wrote=changes_.After(command,result);inputs_.Changed(command);
        if(pendingClear_){const auto& clear=segments_.back();if(clear.kind==ColorClear)colorCleared_=true;else if(clear.flags&D3D11_CLEAR_DEPTH)depthCleared_=true;pendingClear_=false;return;}
        if(!active_)throw std::runtime_error("Semantic command completed without its recorder.");active_->After(command,wrote);if(alternate_)alternate_->After(command,wrote);
    }
    void Finish(std::shared_ptr<const SceneSnapshot> scene) {
        Capturing();if(pending_||pendingClear_||!colorCleared_||!depthCleared_||!scene||!scene->color||!scene->depth||scene->owner!=owner_||scene->epoch!=epoch_||scene->color->source.Get()!=mainColor_.Get()||scene->depth->source.Get()!=mainDepth_.Get())throw std::runtime_error("Semantic tape does not match the completed main scene.");Close();scene_=std::move(scene);
        // Conservatively include the shared copy pool at sealing, command
        // metadata and peak single-run scratch: two matte inputs, three output
        // images, and GPU staging/optional MSAA resolve. Never cache every run.
        const auto scratch=static_cast<std::uint64_t>(FloatValues(scene_->width,scene_->height))*sizeof(float)*7;
        const auto metadata=sizeof(*this)+runs_.capacity()*sizeof(Run)+segments_.capacity()*sizeof(Segment)+commands_*sizeof(GpuCommand)*2;
        const auto copies=versions_.Used(),maximum=(std::numeric_limits<std::uint64_t>::max)();retainedBytes_=copies>maximum-scratch||copies+scratch>maximum-metadata?maximum:copies+scratch+metadata;
    }
    bool NeedsOrderedRuns()const{Owner();if(!scene_)throw std::runtime_error("Run-order inspection requires a sealed scene.");Layer previous=World;for(const auto& run:runs_){if(run.layer<previous)return true;previous=run.layer;}return false;}
    const std::vector<Run>& Runs()const{Owner();if(!scene_)throw std::runtime_error("Ordered runs require a sealed scene.");return runs_;}
private:
    FloatImage Pixels() {
        ComPtr<ID3D11Texture2D> texture;Require(color_->copy.As(&texture),"Read semantic float output");D3D11_TEXTURE2D_DESC desc{};texture->GetDesc(&desc);
        std::shared_ptr<const ResourceVersion> resolved;
        if(desc.SampleDesc.Count>1){desc.SampleDesc.Count=1;desc.SampleDesc.Quality=0;resolved=versions_.Blank2D(desc);ComPtr<ID3D11Texture2D> single;Require(resolved->copy.As(&single),"Read budgeted semantic resolve");context_->ResolveSubresource(single.Get(),0,texture.Get(),0,desc.Format);texture=single;}
        const auto stage=versions_.Staging2D(desc);ComPtr<ID3D11Texture2D> staging;Require(stage->copy.As(&staging),"Read budgeted semantic staging");context_->CopyResource(staging.Get(),texture.Get());
        FloatImage image{desc.Width,desc.Height,{}};image.rgba.resize(FloatValues(desc.Width,desc.Height));D3D11_MAPPED_SUBRESOURCE mapped{};Require(context_->Map(staging.Get(),0,D3D11_MAP_READ,0,&mapped),"Map semantic RGBA32F pixels");
        const auto row=static_cast<size_t>(desc.Width)*4*sizeof(float);if(!mapped.pData||mapped.RowPitch<row){context_->Unmap(staging.Get(),0);throw std::runtime_error("Semantic float row layout is invalid.");}
        for(unsigned y=0;y<desc.Height;++y)memcpy(image.rgba.data()+static_cast<size_t>(y)*desc.Width*4,static_cast<const unsigned char*>(mapped.pData)+static_cast<size_t>(y)*mapped.RowPitch,row);
        context_->Unmap(staging.Get(),0);return image;
    }
    FloatImage ReplayRange(Layer layer,size_t first,size_t last,bool foreground,const std::array<float,4>& background) {
        Ready();if(layer<World||layer>Other)throw std::runtime_error("Replay requires a semantic output category.");for(float value:background)if(!std::isfinite(value))throw std::runtime_error("Semantic background must be finite.");ContextHooks::Bypass bypass;graph_->Reset(context_.Get());context_->ClearRenderTargetView(colorView_.Get(),background.data());context_->CopyResource(depth_->copy.Get(),foreground?scene_->depth->copy.Get():initialDepth_->copy.Get());
        for(size_t index=0;index<segments_.size();++index){if(cancelled_.load())throw std::runtime_error("Semantic replay was cancelled.");auto& segment=segments_[index];if(segment.kind==ColorClear)context_->ClearRenderTargetView(colorView_.Get(),foreground?background.data():segment.color.data());else if(segment.kind==DepthClear){if(!foreground){ComPtr<ID3D11DepthStencilView> view;Require(device_->CreateDepthStencilView(depth_->copy.Get(),&segment.depthView,&view),"Create world replay depth view");context_->ClearDepthStencilView(view.Get(),segment.flags,segment.color[0],segment.stencil);}}else if(segment.kind==Always||(segment.layer==layer&&index>=first&&index<=last)){if(foreground&&segment.foreground)segment.foreground->Execute();else segment.pass->Execute();}}
        return Pixels();
    }
public:
    FloatImage Replay(Layer layer,const std::array<float,4>& background={{0,0,0,1}}){return ReplayRange(layer,0,(std::numeric_limits<size_t>::max)(),layer!=World,background);}
    FloatImage ReplayRun(size_t index,const std::array<float,4>& background={{0,0,0,1}}){Owner();if(index>=Runs().size())throw std::runtime_error("Ordered semantic run index is invalid.");const auto run=runs_[index];return ReplayRange(run.layer,run.first,run.last,index!=0||run.layer!=World,background);}
    ImageInfo Describe(Layer,ImagePart)const override{throw std::runtime_error("Semantic tape exports explicit ordered runs, not flattened categories.");}
    ImagePayload Read(Layer,ImagePart)override{throw std::runtime_error("Semantic tape exports explicit ordered runs, not flattened categories.");}
    Camera CameraData()const override{Ready();return scene_->camera;}
    std::vector<OrderedImage> OrderedImages()const override{Ready();if(runs_.size()>256)throw std::runtime_error("Semantic source exceeds its ordered slot budget.");std::vector<OrderedImage> images;images.reserve(runs_.size());for(const auto& run:runs_)images.push_back({run.layer});return images;}
    ImageInfo DescribeOrdered(unsigned slot,ImagePart part)const override{Ready();if(slot>=runs_.size()||part<ImagePart::Color||part>ImagePart::Transmission)throw std::runtime_error("Invalid ordered semantic source key.");return {scene_->width,scene_->height,ImageFormat::Rgba32Float};}
    ImagePayload ReadOrdered(unsigned slot,ImagePart part)override{
        DescribeOrdered(slot,part);const auto flag=1U<<static_cast<unsigned>(part);
        if(cachedSlot_!=slot||(consumed_&flag)){cached_={};cachedSlot_=(std::numeric_limits<size_t>::max)();consumed_=0;const auto black=ReplayRun(slot),white=ReplayRun(slot,{{1,1,1,1}});cached_=DecomposeFloat(black,white);cachedSlot_=slot;}
        auto image=std::move(part==ImagePart::Color?cached_.color:part==ImagePart::Emission?cached_.emission:cached_.transmission);consumed_|=flag;if(consumed_==7){cached_={};cachedSlot_=(std::numeric_limits<size_t>::max)();consumed_=0;}return image;
    }
    std::uint64_t RetainedBytes()const noexcept override{return scene_?retainedBytes_:(std::numeric_limits<std::uint64_t>::max)();}
    void Cancel()noexcept override{cancelled_.store(true);}
};
} } }
