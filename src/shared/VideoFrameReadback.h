#pragma once
#include "VideoFrameExport.h"
#include "VideoFrameMatte.h"
#include <d3d11.h>
#pragma comment(lib,"d3d11.lib")
namespace vrv { namespace video { namespace frames {
inline float CaptureHalf(std::uint16_t value) {
    std::uint32_t bits=static_cast<std::uint32_t>(value&0x8000)<<16;
    const unsigned exponent=(value>>10)&31;unsigned fraction=value&1023;
    if(exponent==31)bits|=0x7f800000|(fraction<<13);
    else if(exponent)bits|=((exponent+112)<<23)|(fraction<<13);
    else if(fraction){unsigned normalized=113;while(!(fraction&1024)){fraction<<=1;--normalized;}bits|=(normalized<<23)|((fraction&1023)<<13);}
    float result=0;memcpy(&result,&bits,sizeof(result));return result;
}
// Call on the render thread with the engine's immediate context. No Present,
// UI input, desktop capture, pipeline-state edits or cross-device copies.
class Readback {
    ComPtr<ID3D11Device> device_;
    ComPtr<ID3D11Texture2D> staging_,resolved_;
    D3D11_TEXTURE2D_DESC description_{};
    void Prepare(ID3D11DeviceContext* context,ID3D11Texture2D* source,const D3D11_TEXTURE2D_DESC& desc) {
        if(!context||!source)throw std::runtime_error("Capture render target or context is unavailable.");
        if(context->GetType()!=D3D11_DEVICE_CONTEXT_IMMEDIATE)throw std::runtime_error("Capture requires the immediate render context.");
        ImageBytes(desc.Width,desc.Height);
        if(desc.ArraySize!=1||desc.MipLevels!=1)throw std::runtime_error("Capture requires one render-target subresource.");
        ComPtr<ID3D11Device> device,sourceDevice;context->GetDevice(&device);source->GetDevice(&sourceDevice);
        if(device.Get()!=sourceDevice.Get())throw std::runtime_error("Capture render target belongs to a different device.");
        if(device_.Get()!=device.Get()||desc.Width!=description_.Width||desc.Height!=description_.Height||
            desc.Format!=description_.Format||desc.SampleDesc.Count!=description_.SampleDesc.Count||desc.SampleDesc.Quality!=description_.SampleDesc.Quality) {
            Reset();device_=device;
            auto copy=desc;copy.SampleDesc.Count=1;copy.SampleDesc.Quality=0;copy.Usage=D3D11_USAGE_STAGING;
            copy.BindFlags=0;copy.CPUAccessFlags=D3D11_CPU_ACCESS_READ;copy.MiscFlags=0;
            Require(device_->CreateTexture2D(&copy,nullptr,&staging_),"Create capture staging texture");
            if(desc.SampleDesc.Count>1) {
                UINT support=0;Require(device_->CheckFormatSupport(desc.Format,&support),"Check capture resolve format");
                if(!(support&D3D11_FORMAT_SUPPORT_MULTISAMPLE_RESOLVE))throw std::runtime_error("Capture render format does not support multisample resolve.");
                copy.Usage=D3D11_USAGE_DEFAULT;copy.CPUAccessFlags=0;
                Require(device_->CreateTexture2D(&copy,nullptr,&resolved_),"Create capture multisample resolve texture");
            }
            description_=desc;
        }
        if(resolved_){context->ResolveSubresource(resolved_.Get(),0,source,0,desc.Format);context->CopyResource(staging_.Get(),resolved_.Get());}
        else context->CopyResource(staging_.Get(),source);
    }
public:
    void Reset(){resolved_.Reset();staging_.Reset();device_.Reset();description_={};}
    Image Copy(ID3D11DeviceContext* context,ID3D11Texture2D* source) {
        if(!context||!source)throw std::runtime_error("Capture render target or context is unavailable.");
        D3D11_TEXTURE2D_DESC desc{};source->GetDesc(&desc);
        const bool rgba=desc.Format==DXGI_FORMAT_R8G8B8A8_UNORM||desc.Format==DXGI_FORMAT_R8G8B8A8_UNORM_SRGB;
        const bool bgra=desc.Format==DXGI_FORMAT_B8G8R8A8_UNORM||desc.Format==DXGI_FORMAT_B8G8R8A8_UNORM_SRGB;
        const bool bgrx=desc.Format==DXGI_FORMAT_B8G8R8X8_UNORM||desc.Format==DXGI_FORMAT_B8G8R8X8_UNORM_SRGB;
        if(!rgba&&!bgra&&!bgrx)throw std::runtime_error("Capture requires a single RGBA8 or BGRA8 render target.");
        Prepare(context,source,desc);
        Image image;image.width=desc.Width;image.height=desc.Height;image.bgra.resize(ImageBytes(image.width,image.height));
        D3D11_MAPPED_SUBRESOURCE mapped{};
        Require(context->Map(staging_.Get(),0,D3D11_MAP_READ,0,&mapped),"Read capture GPU pixels");
        if(!mapped.pData||mapped.RowPitch<image.width*4){context->Unmap(staging_.Get(),0);throw std::runtime_error("Capture GPU row layout is invalid.");}
        for(unsigned y=0;y<image.height;++y) {
            const auto* from=static_cast<const unsigned char*>(mapped.pData)+static_cast<size_t>(y)*mapped.RowPitch;
            auto* to=image.bgra.data()+static_cast<size_t>(y)*image.width*4;
            if(!rgba)memcpy(to,from,static_cast<size_t>(image.width)*4);
            for(unsigned x=0;x<image.width;++x) {
                if(rgba){to[x*4]=from[x*4+2];to[x*4+1]=from[x*4+1];to[x*4+2]=from[x*4];to[x*4+3]=from[x*4+3];}
                else if(bgrx)to[x*4+3]=255;
            }
        }
        context->Unmap(staging_.Get(),0);return image;
    }
    FloatImage CopyFloat(ID3D11DeviceContext* context,ID3D11Texture2D* source) {
        if(!context||!source)throw std::runtime_error("Capture render target or context is unavailable.");
        D3D11_TEXTURE2D_DESC desc{};source->GetDesc(&desc);
        const bool half=desc.Format==DXGI_FORMAT_R16G16B16A16_FLOAT;
        if(!half&&desc.Format!=DXGI_FORMAT_R32G32B32A32_FLOAT)throw std::runtime_error("Floating readback requires an RGBA16 or RGBA32 float render target.");
        const auto values=FloatValues(desc.Width,desc.Height);Prepare(context,source,desc);
        FloatImage image;image.width=desc.Width;image.height=desc.Height;image.rgba.resize(values);
        D3D11_MAPPED_SUBRESOURCE mapped{};Require(context->Map(staging_.Get(),0,D3D11_MAP_READ,0,&mapped),"Read floating capture GPU pixels");
        const size_t row=static_cast<size_t>(image.width)*4*(half?sizeof(std::uint16_t):sizeof(float));
        if(!mapped.pData||mapped.RowPitch<row){context->Unmap(staging_.Get(),0);throw std::runtime_error("Floating capture GPU row layout is invalid.");}
        for(unsigned y=0;y<image.height;++y){const auto* from=static_cast<const unsigned char*>(mapped.pData)+static_cast<size_t>(y)*mapped.RowPitch;auto* to=image.rgba.data()+static_cast<size_t>(y)*image.width*4;
            if(!half)memcpy(to,from,row);else for(unsigned i=0;i<image.width*4;++i){std::uint16_t value=0;memcpy(&value,from+i*sizeof(value),sizeof(value));to[i]=CaptureHalf(value);}}
        context->Unmap(staging_.Get(),0);return image;
    }
};
} } }
