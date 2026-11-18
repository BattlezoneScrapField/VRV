#pragma once
#include "EngineFrameCamera.h"
#include <d3d11.h>
namespace vrv { namespace video { namespace frames {
// Public185 factory 0x10917a0 creates ID3D11Texture2D at target+44/+50.
// Initialization 0x1092910 stores the scene target at image+5fc290;
// presentation 0x10dc9f0 uses context image+5fc040. No native calls guessed.
inline constexpr DWORD CaptureContextRva=0x5fc040,CaptureSceneTargetRva=0x5fc290;
struct NativeFrameTargets {
    ComPtr<ID3D11DeviceContext> context;
    ComPtr<ID3D11Texture2D> color,depth;
};
inline NativeFrameTargets CaptureTargets(HMODULE module) {
    auto* image=messages::VerifiedImage(module);
    if(!image||!messages::Readable(image+CaptureContextRva,sizeof(void*))||!messages::Readable(image+CaptureSceneTargetRva,sizeof(void*)))throw std::runtime_error("Native scene target globals are unavailable.");
    auto* context=*reinterpret_cast<ID3D11DeviceContext*const*>(image+CaptureContextRva);
    const auto* target=*reinterpret_cast<const unsigned char*const*>(image+CaptureSceneTargetRva);
    if(!context||!messages::Readable(context,sizeof(void*))||!messages::Readable(target,0x58))throw std::runtime_error("Native scene target or context is not ready.");
    auto* color=*reinterpret_cast<ID3D11Texture2D*const*>(target+0x44);
    auto* depth=*reinterpret_cast<ID3D11Texture2D*const*>(target+0x50);
    if(!color||!depth||!messages::Readable(color,sizeof(void*))||!messages::Readable(depth,sizeof(void*)))throw std::runtime_error("Native main color or final depth is unavailable.");
    NativeFrameTargets result;
    Require(context->QueryInterface(IID_PPV_ARGS(&result.context)),"Read native immediate context");
    Require(color->QueryInterface(IID_PPV_ARGS(&result.color)),"Read native scene color texture");
    Require(depth->QueryInterface(IID_PPV_ARGS(&result.depth)),"Read native main depth texture");
    if(result.context->GetType()!=D3D11_DEVICE_CONTEXT_IMMEDIATE)throw std::runtime_error("Native capture globals must identify the immediate context.");
    ComPtr<ID3D11Device> device,colorDevice,depthDevice;result.context->GetDevice(&device);result.color->GetDevice(&colorDevice);result.depth->GetDevice(&depthDevice);
    if(device!=colorDevice||device!=depthDevice)throw std::runtime_error("Native capture targets cannot cross devices.");
    D3D11_TEXTURE2D_DESC cd{},dd{};result.color->GetDesc(&cd);result.depth->GetDesc(&dd);ImageBytes(cd.Width,cd.Height);
    if(cd.Width!=dd.Width||cd.Height!=dd.Height||cd.SampleDesc.Count!=dd.SampleDesc.Count||cd.SampleDesc.Quality!=dd.SampleDesc.Quality||cd.ArraySize!=1||dd.ArraySize!=1||cd.MipLevels!=1||dd.MipLevels!=1||!(cd.BindFlags&D3D11_BIND_RENDER_TARGET)||!(dd.BindFlags&D3D11_BIND_DEPTH_STENCIL))throw std::runtime_error("Native main color/depth grid is incomplete or incompatible.");
    return result;
}
} } }
