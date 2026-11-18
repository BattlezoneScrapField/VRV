#pragma once
#include "VideoFrameReadback.h"
#include <atomic>
#include <cstdio>
#include <memory>
#include <string>
#include <unordered_map>
namespace vrv { namespace video { namespace frames {
inline constexpr UINT GeneratedBindFlags=D3D11_BIND_RENDER_TARGET|D3D11_BIND_DEPTH_STENCIL|D3D11_BIND_UNORDERED_ACCESS|D3D11_BIND_STREAM_OUTPUT;
struct SurfaceBlock {unsigned width=1,height=1,bytes=0;};
inline SurfaceBlock CaptureBlock(DXGI_FORMAT format) {
    switch(format){
    case DXGI_FORMAT_R32G32B32A32_TYPELESS:case DXGI_FORMAT_R32G32B32A32_FLOAT:case DXGI_FORMAT_R32G32B32A32_UINT:case DXGI_FORMAT_R32G32B32A32_SINT:return {1,1,16};
    case DXGI_FORMAT_R32G32B32_TYPELESS:case DXGI_FORMAT_R32G32B32_FLOAT:case DXGI_FORMAT_R32G32B32_UINT:case DXGI_FORMAT_R32G32B32_SINT:return {1,1,12};
    case DXGI_FORMAT_R16G16B16A16_TYPELESS:case DXGI_FORMAT_R16G16B16A16_FLOAT:case DXGI_FORMAT_R16G16B16A16_UNORM:case DXGI_FORMAT_R16G16B16A16_UINT:case DXGI_FORMAT_R16G16B16A16_SNORM:case DXGI_FORMAT_R16G16B16A16_SINT:
    case DXGI_FORMAT_R32G32_TYPELESS:case DXGI_FORMAT_R32G32_FLOAT:case DXGI_FORMAT_R32G32_UINT:case DXGI_FORMAT_R32G32_SINT:case DXGI_FORMAT_R32G8X24_TYPELESS:case DXGI_FORMAT_D32_FLOAT_S8X24_UINT:case DXGI_FORMAT_R32_FLOAT_X8X24_TYPELESS:case DXGI_FORMAT_X32_TYPELESS_G8X24_UINT:return {1,1,8};
    case DXGI_FORMAT_R8G8B8A8_TYPELESS:case DXGI_FORMAT_R8G8B8A8_UNORM:case DXGI_FORMAT_R8G8B8A8_UNORM_SRGB:case DXGI_FORMAT_R8G8B8A8_UINT:case DXGI_FORMAT_R8G8B8A8_SNORM:case DXGI_FORMAT_R8G8B8A8_SINT:
    case DXGI_FORMAT_B8G8R8A8_UNORM:case DXGI_FORMAT_B8G8R8A8_TYPELESS:case DXGI_FORMAT_B8G8R8A8_UNORM_SRGB:case DXGI_FORMAT_B8G8R8X8_UNORM:case DXGI_FORMAT_B8G8R8X8_TYPELESS:case DXGI_FORMAT_B8G8R8X8_UNORM_SRGB:
    case DXGI_FORMAT_R16G16_TYPELESS:case DXGI_FORMAT_R16G16_FLOAT:case DXGI_FORMAT_R16G16_UNORM:case DXGI_FORMAT_R16G16_UINT:case DXGI_FORMAT_R16G16_SNORM:case DXGI_FORMAT_R16G16_SINT:
    case DXGI_FORMAT_R32_TYPELESS:case DXGI_FORMAT_D32_FLOAT:case DXGI_FORMAT_R32_FLOAT:case DXGI_FORMAT_R32_UINT:case DXGI_FORMAT_R32_SINT:case DXGI_FORMAT_R24G8_TYPELESS:case DXGI_FORMAT_D24_UNORM_S8_UINT:case DXGI_FORMAT_R24_UNORM_X8_TYPELESS:case DXGI_FORMAT_X24_TYPELESS_G8_UINT:
    case DXGI_FORMAT_R10G10B10A2_TYPELESS:case DXGI_FORMAT_R10G10B10A2_UNORM:case DXGI_FORMAT_R10G10B10A2_UINT:case DXGI_FORMAT_R11G11B10_FLOAT:case DXGI_FORMAT_R9G9B9E5_SHAREDEXP:return {1,1,4};
    case DXGI_FORMAT_R8G8_TYPELESS:case DXGI_FORMAT_R8G8_UNORM:case DXGI_FORMAT_R8G8_UINT:case DXGI_FORMAT_R8G8_SNORM:case DXGI_FORMAT_R8G8_SINT:case DXGI_FORMAT_R16_TYPELESS:case DXGI_FORMAT_R16_FLOAT:case DXGI_FORMAT_D16_UNORM:case DXGI_FORMAT_R16_UNORM:case DXGI_FORMAT_R16_UINT:case DXGI_FORMAT_R16_SNORM:case DXGI_FORMAT_R16_SINT:case DXGI_FORMAT_B5G6R5_UNORM:case DXGI_FORMAT_B5G5R5A1_UNORM:case DXGI_FORMAT_B4G4R4A4_UNORM:return {1,1,2};
    case DXGI_FORMAT_R8_TYPELESS:case DXGI_FORMAT_R8_UNORM:case DXGI_FORMAT_R8_UINT:case DXGI_FORMAT_R8_SNORM:case DXGI_FORMAT_R8_SINT:case DXGI_FORMAT_A8_UNORM:return {1,1,1};
    case DXGI_FORMAT_BC1_TYPELESS:case DXGI_FORMAT_BC1_UNORM:case DXGI_FORMAT_BC1_UNORM_SRGB:case DXGI_FORMAT_BC4_TYPELESS:case DXGI_FORMAT_BC4_UNORM:case DXGI_FORMAT_BC4_SNORM:return {4,4,8};
    case DXGI_FORMAT_BC2_TYPELESS:case DXGI_FORMAT_BC2_UNORM:case DXGI_FORMAT_BC2_UNORM_SRGB:case DXGI_FORMAT_BC3_TYPELESS:case DXGI_FORMAT_BC3_UNORM:case DXGI_FORMAT_BC3_UNORM_SRGB:case DXGI_FORMAT_BC5_TYPELESS:case DXGI_FORMAT_BC5_UNORM:case DXGI_FORMAT_BC5_SNORM:case DXGI_FORMAT_BC6H_TYPELESS:case DXGI_FORMAT_BC6H_UF16:case DXGI_FORMAT_BC6H_SF16:case DXGI_FORMAT_BC7_TYPELESS:case DXGI_FORMAT_BC7_UNORM:case DXGI_FORMAT_BC7_UNORM_SRGB:return {4,4,16};
    default:throw std::runtime_error("GPU capture resource format has no supported lossless layout.");}
}
inline std::uint64_t TextureBytes(DXGI_FORMAT format,UINT width,UINT height,UINT depth,UINT mips,UINT arrays,UINT samples) {
    const auto block=CaptureBlock(format);if(!width||width>16384||!height||height>16384||!depth||depth>2048||!mips||mips>15||!arrays||arrays>2048||!samples||samples>32)throw std::runtime_error("GPU capture texture has invalid dimensions.");
    std::uint64_t bytes=0;for(UINT mip=0;mip<mips;++mip){bytes+=static_cast<std::uint64_t>((width+block.width-1)/block.width)*((height+block.height-1)/block.height)*depth*block.bytes;width=(std::max)(1U,width/2);height=(std::max)(1U,height/2);depth=(std::max)(1U,depth/2);}
    return bytes*arrays*samples;
}
struct ResourceBudget {
    const std::uint64_t limit;
    std::atomic<std::uint64_t> used{0},peak{0};
    explicit ResourceBudget(std::uint64_t bytes):limit(bytes){}
    // Peak reservation of the whole take, kept for the take summary and the
    // failure text so an exhausted budget names its real size.
    std::uint64_t Peak()const{return peak.load();}
};
struct ResourceVersion {
    ComPtr<ID3D11Resource> source,copy;
    std::uint64_t generation=0,bytes=0;
    bool generated=false;
    std::shared_ptr<ResourceBudget> budget;
    ~ResourceVersion(){if(budget)budget->used.fetch_sub(bytes);}
    ResourceVersion()=default;
    ResourceVersion(const ResourceVersion&)=delete;
    ResourceVersion& operator=(const ResourceVersion&)=delete;
};
// Call Modified after native writes/unmaps/copies. Each read version copies once;
// old draw commands retain their earlier GPU bytes until they release the version.
class ResourceVersions {
    struct Entry {ComPtr<ID3D11Resource> source;std::uint64_t generation=0;std::shared_ptr<ResourceVersion> version;};
    std::unordered_map<ID3D11Resource*,Entry> entries_;
    ComPtr<ID3D11DeviceContext> context_;
    ComPtr<ID3D11Device> device_;
    std::shared_ptr<ResourceBudget> budget_;
    const DWORD owner_=GetCurrentThreadId();
    void Owner()const{if(GetCurrentThreadId()!=owner_)throw std::runtime_error("GPU resource versions belong to the immediate-context owner thread.");}
    Entry& Find(ID3D11Resource* resource) {
        Owner();if(!resource)throw std::runtime_error("Cannot version a missing GPU resource.");ComPtr<ID3D11Device> device;resource->GetDevice(&device);if(device!=device_)throw std::runtime_error("GPU resource version cannot cross devices.");
        auto found=entries_.find(resource);if(found!=entries_.end())return found->second;
        if(entries_.size()>=65536)throw std::runtime_error("Capture frame exceeds the resource-count budget.");
        Entry entry;entry.source=resource;return entries_.emplace(resource,std::move(entry)).first->second;
    }
    void Reserve(ResourceVersion& version,std::uint64_t bytes,const char* what) {
        auto used=budget_->used.load();
        for(;;) {
            if(bytes>budget_->limit||used>budget_->limit-bytes) {
                char text[512];snprintf(text,sizeof(text),"Capture GPU resource versions exceed their memory budget: %s needs %.1f MiB, %.1f of %.1f MiB are in use.",what?what:"a copy",static_cast<double>(bytes)/(1024.0*1024.0),static_cast<double>(used)/(1024.0*1024.0),static_cast<double>(budget_->limit)/(1024.0*1024.0));
                throw std::runtime_error(text);
            }
            if(budget_->used.compare_exchange_weak(used,used+bytes))break;
        }
        auto peak=budget_->peak.load();const auto total=used+bytes;while(total>peak&&!budget_->peak.compare_exchange_weak(peak,total)){}
        version.budget=budget_;version.bytes=bytes;
    }
    static void CopyFlags(D3D11_USAGE& usage,UINT& cpu,UINT& misc) {
        usage=D3D11_USAGE_DEFAULT;cpu=0;misc&=D3D11_RESOURCE_MISC_GENERATE_MIPS|D3D11_RESOURCE_MISC_TEXTURECUBE|D3D11_RESOURCE_MISC_BUFFER_ALLOW_RAW_VIEWS|D3D11_RESOURCE_MISC_BUFFER_STRUCTURED|D3D11_RESOURCE_MISC_RESOURCE_CLAMP;
    }
public:
    explicit ResourceVersions(ID3D11DeviceContext* context,std::uint64_t limit=512ULL*1024*1024):ResourceVersions(context,std::make_shared<ResourceBudget>(limit)){}
    ResourceVersions(ID3D11DeviceContext* context,std::shared_ptr<ResourceBudget> budget):context_(context),budget_(std::move(budget)) {
        if(!context||context->GetType()!=D3D11_DEVICE_CONTEXT_IMMEDIATE||!budget_)throw std::runtime_error("GPU resource copies require the immediate context owner and a memory budget.");context->GetDevice(&device_);
    }
    std::shared_ptr<ResourceBudget> Budget()const{Owner();return budget_;}
    std::uint64_t Used()const{return budget_->used.load();}
    void Clear(){Owner();entries_.clear();}
    void Modified(ID3D11Resource* resource){auto& entry=Find(resource);if(entry.generation==(std::numeric_limits<std::uint64_t>::max)())throw std::runtime_error("GPU resource generation overflow.");++entry.generation;entry.version.reset();}
private:
    std::shared_ptr<const ResourceVersion> Snapshot(ID3D11Resource* resource,bool graphSeed,bool cache) {
        auto& entry=Find(resource);if(cache&&entry.version){if(entry.version->generated&&!graphSeed)throw std::runtime_error("Render-generated input must be remapped by the capture resource graph.");return entry.version;}
        auto version=std::make_shared<ResourceVersion>();version->source=resource;version->generation=entry.generation;D3D11_RESOURCE_DIMENSION kind{};resource->GetType(&kind);
        UINT bind=0;D3D11_USAGE usage=D3D11_USAGE_DEFAULT;bool clamped=false;
        switch(kind){
        case D3D11_RESOURCE_DIMENSION_BUFFER:{ComPtr<ID3D11Buffer> source;Require(resource->QueryInterface(IID_PPV_ARGS(&source)),"Read native buffer descriptor");D3D11_BUFFER_DESC desc{};source->GetDesc(&desc);bind=desc.BindFlags;usage=desc.Usage;
            if(!graphSeed&&(bind&GeneratedBindFlags))throw std::runtime_error("Render-generated input must be remapped by the capture resource graph.");
            if(usage==D3D11_USAGE_IMMUTABLE){version->copy=resource;break;}char what[96];snprintf(what,sizeof(what),"a buffer of %u bytes",desc.ByteWidth);Reserve(*version,desc.ByteWidth,what);CopyFlags(desc.Usage,desc.CPUAccessFlags,desc.MiscFlags);ComPtr<ID3D11Buffer> copy;Require(device_->CreateBuffer(&desc,nullptr,&copy),"Allocate versioned capture buffer");version->copy=copy;break;}
        case D3D11_RESOURCE_DIMENSION_TEXTURE1D:{ComPtr<ID3D11Texture1D> source;Require(resource->QueryInterface(IID_PPV_ARGS(&source)),"Read native 1D texture descriptor");D3D11_TEXTURE1D_DESC desc{};source->GetDesc(&desc);bind=desc.BindFlags;usage=desc.Usage;
            if(!graphSeed&&(bind&GeneratedBindFlags))throw std::runtime_error("Render-generated input must be remapped by the capture resource graph.");
            clamped=(desc.MiscFlags&D3D11_RESOURCE_MISC_RESOURCE_CLAMP)!=0;if(usage==D3D11_USAGE_IMMUTABLE&&!clamped){version->copy=resource;break;}char what[128];snprintf(what,sizeof(what),"a 1D texture %ux%u format %u",desc.Width,desc.MipLevels,static_cast<unsigned>(desc.Format));Reserve(*version,TextureBytes(desc.Format,desc.Width,1,1,desc.MipLevels,desc.ArraySize,1),what);CopyFlags(desc.Usage,desc.CPUAccessFlags,desc.MiscFlags);ComPtr<ID3D11Texture1D> copy;Require(device_->CreateTexture1D(&desc,nullptr,&copy),"Allocate versioned capture 1D texture");version->copy=copy;break;}
        case D3D11_RESOURCE_DIMENSION_TEXTURE2D:{ComPtr<ID3D11Texture2D> source;Require(resource->QueryInterface(IID_PPV_ARGS(&source)),"Read native 2D texture descriptor");D3D11_TEXTURE2D_DESC desc{};source->GetDesc(&desc);bind=desc.BindFlags;usage=desc.Usage;
            if(!graphSeed&&(bind&GeneratedBindFlags))throw std::runtime_error("Render-generated input must be remapped by the capture resource graph.");
            clamped=(desc.MiscFlags&D3D11_RESOURCE_MISC_RESOURCE_CLAMP)!=0;if(usage==D3D11_USAGE_IMMUTABLE&&!clamped){version->copy=resource;break;}char what[160];snprintf(what,sizeof(what),"a %ux%u texture, format %u, %u mips, %u array slices, %u samples",desc.Width,desc.Height,static_cast<unsigned>(desc.Format),desc.MipLevels,desc.ArraySize,desc.SampleDesc.Count);Reserve(*version,TextureBytes(desc.Format,desc.Width,desc.Height,1,desc.MipLevels,desc.ArraySize,desc.SampleDesc.Count),what);CopyFlags(desc.Usage,desc.CPUAccessFlags,desc.MiscFlags);ComPtr<ID3D11Texture2D> copy;Require(device_->CreateTexture2D(&desc,nullptr,&copy),"Allocate versioned capture 2D texture");version->copy=copy;break;}
        case D3D11_RESOURCE_DIMENSION_TEXTURE3D:{ComPtr<ID3D11Texture3D> source;Require(resource->QueryInterface(IID_PPV_ARGS(&source)),"Read native 3D texture descriptor");D3D11_TEXTURE3D_DESC desc{};source->GetDesc(&desc);bind=desc.BindFlags;usage=desc.Usage;
            if(!graphSeed&&(bind&GeneratedBindFlags))throw std::runtime_error("Render-generated input must be remapped by the capture resource graph.");
            clamped=(desc.MiscFlags&D3D11_RESOURCE_MISC_RESOURCE_CLAMP)!=0;if(usage==D3D11_USAGE_IMMUTABLE&&!clamped){version->copy=resource;break;}char what[160];snprintf(what,sizeof(what),"a %ux%ux%u volume texture, format %u",desc.Width,desc.Height,desc.Depth,static_cast<unsigned>(desc.Format));Reserve(*version,TextureBytes(desc.Format,desc.Width,desc.Height,desc.Depth,desc.MipLevels,1,1),what);CopyFlags(desc.Usage,desc.CPUAccessFlags,desc.MiscFlags);ComPtr<ID3D11Texture3D> copy;Require(device_->CreateTexture3D(&desc,nullptr,&copy),"Allocate versioned capture 3D texture");version->copy=copy;break;}
        default:throw std::runtime_error("Unknown native GPU resource dimension.");}
        version->generated=(bind&GeneratedBindFlags)!=0;
        if(version->copy.Get()!=resource){if(clamped)context_->SetResourceMinLOD(version->copy.Get(),context_->GetResourceMinLOD(resource));context_->CopyResource(version->copy.Get(),resource);}if(cache)entry.version=version;return version;
    }
public:
    std::shared_ptr<const ResourceVersion> Read(ID3D11Resource* resource,bool graphSeed=false){return Snapshot(resource,graphSeed,true);}
    // Every semantic pass needs independent writable generated storage. A fork
    // never replaces the native input cache or increments its write generation.
    std::shared_ptr<const ResourceVersion> Fork(ID3D11Resource* resource){return Snapshot(resource,true,false);}
    // Scratch storage has no native pixels to copy. Multiple frame recorders
    // share its lease and the same ResourceBudget instead of allocating one
    // full-size color target per semantic category/black-white pass.
    std::shared_ptr<const ResourceVersion> Staging2D(D3D11_TEXTURE2D_DESC desc) {
        Owner();if(desc.SampleDesc.Count!=1)throw std::runtime_error("Multisample staging requires an explicit depth sample selection.");
        auto version=std::make_shared<ResourceVersion>();desc.Usage=D3D11_USAGE_STAGING;desc.CPUAccessFlags=D3D11_CPU_ACCESS_READ;desc.BindFlags=desc.MiscFlags=0;
        char what[128];snprintf(what,sizeof(what),"a %ux%u staging texture, format %u",desc.Width,desc.Height,static_cast<unsigned>(desc.Format));
        Reserve(*version,TextureBytes(desc.Format,desc.Width,desc.Height,1,desc.MipLevels,desc.ArraySize,1),what);ComPtr<ID3D11Texture2D> texture;
        Require(device_->CreateTexture2D(&desc,nullptr,&texture),"Allocate budgeted capture staging texture");version->copy=texture;return version;
    }
    std::shared_ptr<const ResourceVersion> Blank2D(D3D11_TEXTURE2D_DESC desc) {
        Owner();auto version=std::make_shared<ResourceVersion>();CopyFlags(desc.Usage,desc.CPUAccessFlags,desc.MiscFlags);
        char what[160];snprintf(what,sizeof(what),"a %ux%u scratch texture, format %u, %u samples",desc.Width,desc.Height,static_cast<unsigned>(desc.Format),desc.SampleDesc.Count);
        Reserve(*version,TextureBytes(desc.Format,desc.Width,desc.Height,1,desc.MipLevels,desc.ArraySize,desc.SampleDesc.Count),what);
        ComPtr<ID3D11Texture2D> texture;Require(device_->CreateTexture2D(&desc,nullptr,&texture),"Allocate shared capture scratch texture");version->copy=texture;version->generated=(desc.BindFlags&GeneratedBindFlags)!=0;return version;
    }
};
} } }
