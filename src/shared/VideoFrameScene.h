#pragma once
#include "VideoFrameSource.h"
#include "VideoFrameDepth.h"
#include "VideoFrameContext.h"
namespace vrv { namespace video { namespace frames {
// Immutable same-frame GPU inputs. Call Scene at the verified main SceneEnd,
// then Present before the corresponding native Present. This does not discover
// the main camera, install hooks, or certify an external semantic producer.
struct SceneSnapshot {
    std::uint64_t epoch=0;
    DWORD owner=GetCurrentThreadId();
    unsigned width=0,height=0;
    Camera camera;
    std::shared_ptr<const ResourceVersion> color,depth;
};
// GPU task only: keep in OwnerReadback's owner registry. Its writer-side proxy
// owns no immediate-context or GPU object. Do not submit this object directly.
class SceneGpuSource final:public FrameSource {
    ComPtr<ID3D11DeviceContext> context_;
    std::shared_ptr<const SceneSnapshot> scene_;
    std::shared_ptr<const ResourceVersion> screen_;
    std::shared_ptr<ResourceBudget> budget_;
    std::unique_ptr<FrameSource> separated_;
    Settings settings_;
    std::atomic<bool> cancelled_{false};
    void Owner()const{if(GetCurrentThreadId()!=scene_->owner)throw std::runtime_error("Scene GPU data requires its render owner and request bridge.");}
    void Key(Layer layer,ImagePart part)const {
        Owner();if(layer<Composite||layer>=LayerCount||!settings_.Selected(layer)||(settings_.orderedLayers&&layer>=World&&layer<=Other)||part<ImagePart::Color||part>ImagePart::Transmission||(part!=ImagePart::Color&&!settings_.cutouts[layer])||((layer==Composite||layer==Depth)&&part!=ImagePart::Color))throw std::runtime_error("Scene image was not selected for this take.");
    }
public:
    SceneGpuSource(ID3D11DeviceContext* context,std::shared_ptr<const SceneSnapshot> scene,std::shared_ptr<const ResourceVersion> screen,std::shared_ptr<ResourceBudget> budget,Settings settings,std::unique_ptr<FrameSource> separated):context_(context),scene_(std::move(scene)),screen_(std::move(screen)),budget_(std::move(budget)),separated_(std::move(separated)),settings_(std::move(settings)) {
        if(!scene_||!scene_->color||!scene_->depth||!screen_||!budget_||!context)throw std::runtime_error("Presented source requires complete owned scene/depth/screen inputs.");Owner();settings_.depth.Validate();
        for(int layer=World;layer<=Other;++layer)if(!settings_.orderedLayers&&settings_.Selected(static_cast<Layer>(layer))) {
            if(!separated_)throw std::runtime_error("Selected world/object/effect/other layers require a semantic frame producer.");
            for(unsigned part=0;part<3;++part)if(part==0||settings_.cutouts[layer]){const auto info=separated_->Describe(static_cast<Layer>(layer),static_cast<ImagePart>(part));if(info.width!=scene_->width||info.height!=scene_->height||info.format!=(settings_.Floating(static_cast<Layer>(layer))?ImageFormat::Rgba32Float:ImageFormat::Bgra8))throw std::runtime_error("Semantic frame metadata does not match the captured main scene.");}
        }
        if(settings_.orderedLayers){if(!separated_)throw std::runtime_error("Ordered capture requires its semantic run producer.");const auto ordered=separated_->OrderedImages();if(ordered.size()>256)throw std::runtime_error("Ordered scene exceeds its semantic slot budget.");for(unsigned slot=0;slot<ordered.size();++slot){const auto layer=ordered[slot].layer;if(layer<World||layer>Other)throw std::runtime_error("Ordered scene category is invalid.");if(!settings_.Selected(layer))continue;for(unsigned part=0;part<3;++part){const auto info=separated_->DescribeOrdered(slot,static_cast<ImagePart>(part));if(info.width!=scene_->width||info.height!=scene_->height||info.format!=ImageFormat::Rgba32Float)throw std::runtime_error("Ordered scene image does not match the main frame grid.");}}}
        if(separated_){const auto camera=separated_->CameraData();if(camera.transform!=scene_->camera.transform||camera.projection!=scene_->camera.projection||camera.simulationSeconds!=scene_->camera.simulationSeconds||camera.nativeFovRadians!=scene_->camera.nativeFovRadians)throw std::runtime_error("Semantic frame camera/time does not match the captured scene.");}
    }
    ImageInfo Describe(Layer layer,ImagePart part)const override{Key(layer,part);if(layer==Composite||layer==Depth)return {scene_->width,scene_->height,layer==Depth?ImageFormat::Rgba32Float:ImageFormat::Bgra8};return separated_->Describe(layer,part);}
    std::vector<OrderedImage> OrderedImages()const override{Owner();return settings_.orderedLayers?separated_->OrderedImages():std::vector<OrderedImage>();}
    ImageInfo DescribeOrdered(unsigned slot,ImagePart part)const override{Owner();const auto ordered=OrderedImages();if(slot>=ordered.size()||!settings_.Selected(ordered[slot].layer)||part<ImagePart::Color||part>ImagePart::Transmission)throw std::runtime_error("Ordered scene image was not selected.");return separated_->DescribeOrdered(slot,part);}
    ImagePayload ReadOrdered(unsigned slot,ImagePart part)override{DescribeOrdered(slot,part);if(cancelled_.load())throw std::runtime_error("Ordered scene readback was cancelled.");ContextHooks::Bypass bypass;return separated_->ReadOrdered(slot,part);}
    Camera CameraData()const override{Owner();return scene_->camera;}
    ImagePayload Read(Layer layer,ImagePart part)override {
        Key(layer,part);if(cancelled_.load())throw std::runtime_error("Presented frame acquisition was cancelled.");ContextHooks::Bypass bypass;
        if(layer==Composite){ComPtr<ID3D11Texture2D> texture;Require(screen_->copy.As(&texture),"Read frozen presented target");Readback reader;return reader.Copy(context_.Get(),texture.Get());}
        if(layer==Depth){ComPtr<ID3D11Texture2D> texture;Require(scene_->depth->copy.As(&texture),"Read frozen main depth");DepthReadback reader(budget_);return DepthImage(scene_->width,scene_->height,reader.Copy(context_.Get(),texture.Get(),settings_.depth.samples),scene_->camera,settings_.depth);}
        return separated_->Read(layer,part);
    }
    void Cancel()noexcept override{cancelled_.store(true);if(separated_)separated_->Cancel();}
    std::uint64_t RetainedBytes()const noexcept override {
        std::uint64_t bytes=sizeof(*this)+sizeof(SceneSnapshot)+scene_->color->bytes+scene_->depth->bytes+screen_->bytes;
        if(separated_){const auto more=separated_->RetainedBytes();if(more>(std::numeric_limits<std::uint64_t>::max)()-bytes)return (std::numeric_limits<std::uint64_t>::max)();bytes+=more;}return bytes;
    }
};
class SceneCapture {
    ComPtr<ID3D11DeviceContext> context_;
    ComPtr<ID3D11Device> device_;
    ResourceVersions& versions_;
    std::shared_ptr<ResourceBudget> budget_;
    std::shared_ptr<const SceneSnapshot> scene_;
    const DWORD owner_=GetCurrentThreadId();
    std::uint64_t epoch_=0;
    bool presented_=false;
    void Owner()const{if(GetCurrentThreadId()!=owner_)throw std::runtime_error("Main scene/presentation pairing belongs to its render owner.");}
    D3D11_TEXTURE2D_DESC Description(ID3D11Resource* resource)const {
        ComPtr<ID3D11Device> device;resource->GetDevice(&device);if(device!=device_)throw std::runtime_error("Main scene inputs cannot cross devices.");ComPtr<ID3D11Texture2D> texture;Require(resource->QueryInterface(IID_PPV_ARGS(&texture)),"Read main scene texture");D3D11_TEXTURE2D_DESC desc{};texture->GetDesc(&desc);ImageBytes(desc.Width,desc.Height);if(desc.ArraySize!=1||desc.MipLevels!=1)throw std::runtime_error("Main frame requires complete single-subresource textures.");return desc;
    }
public:
    SceneCapture(ID3D11DeviceContext* context,ResourceVersions& versions):context_(context),versions_(versions),budget_(versions.Budget()) {if(!context||context->GetType()!=D3D11_DEVICE_CONTEXT_IMMEDIATE)throw std::runtime_error("Main scene capture requires its immediate context.");context->GetDevice(&device_);}
    void Begin(std::uint64_t epoch){Owner();if(!epoch||epoch<=epoch_)throw std::runtime_error("Main scene frame epochs must increase.");epoch_=epoch;scene_.reset();presented_=false;}
    std::shared_ptr<const SceneSnapshot> Scene(const Camera& camera) {
        Owner();if(!epoch_||scene_||presented_)throw std::runtime_error("Main SceneEnd requires one fresh frame epoch.");
        for(float value:camera.transform)if(!std::isfinite(value))throw std::runtime_error("Main scene camera pose must be finite.");
        for(float value:camera.projection)if(!std::isfinite(value))throw std::runtime_error("Main scene projection must be finite.");
        if(!std::isfinite(camera.simulationSeconds)||!std::isfinite(camera.nativeFovRadians)||camera.nativeFovRadians<=0||camera.nativeFovRadians>=3.141592653589793)throw std::runtime_error("Main scene camera/clock is invalid.");
        if(camera.projection[0]<=0||camera.projection[5]<=0||std::abs(camera.projection[11]-1)>1e-5||std::abs(camera.projection[15])>1e-5)throw std::runtime_error("Main scene pairing requires the perspective camera, not an auxiliary orthographic view.");
        ComPtr<ID3D11RenderTargetView> color;ComPtr<ID3D11DepthStencilView> depth;context_->OMGetRenderTargets(1,&color,&depth);if(!color||!depth)throw std::runtime_error("Verified main SceneEnd requires color and final depth bindings.");
        ComPtr<ID3D11Resource> colorResource,depthResource;color->GetResource(&colorResource);depth->GetResource(&depthResource);const auto colorDesc=Description(colorResource.Get()),depthDesc=Description(depthResource.Get());
        if(colorDesc.Width!=depthDesc.Width||colorDesc.Height!=depthDesc.Height||colorDesc.SampleDesc.Count!=depthDesc.SampleDesc.Count||colorDesc.SampleDesc.Quality!=depthDesc.SampleDesc.Quality)throw std::runtime_error("Main scene color and final depth dimensions/samples differ.");
        ContextHooks::Bypass bypass;auto snapshot=std::make_shared<SceneSnapshot>();snapshot->epoch=epoch_;snapshot->width=colorDesc.Width;snapshot->height=colorDesc.Height;snapshot->camera=camera;snapshot->color=versions_.Fork(colorResource.Get());snapshot->depth=versions_.Fork(depthResource.Get());scene_=snapshot;return scene_;
    }
    std::unique_ptr<FrameSource> Present(std::uint64_t epoch,ID3D11Texture2D* backbuffer,Settings settings,std::unique_ptr<FrameSource> separated={}) {
        Owner();if(epoch!=epoch_||!scene_||presented_||!backbuffer)throw std::runtime_error("Presentation requires its matching unconsumed main scene.");const auto desc=Description(backbuffer);
        if(desc.Width!=scene_->width||desc.Height!=scene_->height)throw std::runtime_error("Presented target dimensions do not match the main camera grid.");
        switch(desc.Format){case DXGI_FORMAT_R8G8B8A8_UNORM:case DXGI_FORMAT_R8G8B8A8_UNORM_SRGB:case DXGI_FORMAT_B8G8R8A8_UNORM:case DXGI_FORMAT_B8G8R8A8_UNORM_SRGB:case DXGI_FORMAT_B8G8R8X8_UNORM:case DXGI_FORMAT_B8G8R8X8_UNORM_SRGB:break;default:throw std::runtime_error("Presented raw image requires a supported lossless byte target.");}
        ContextHooks::Bypass bypass;auto source=std::make_unique<SceneGpuSource>(context_.Get(),scene_,versions_.Fork(backbuffer),budget_,std::move(settings),std::move(separated));presented_=true;return source;
    }
};
} } }
