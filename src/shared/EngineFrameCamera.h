#pragma once
#include "EngineMessages.h"
#include "VideoFrameExport.h"
#include <cstdio>
namespace vrv { namespace video { namespace frames {
inline constexpr DWORD CurrentCaptureCameraRva=0x5fc2a0,CaptureClockRva=0x4c8e18;
// The reviewed capture global (0x5fc2a0) and the render camera object the
// native pose callback already carries (0x5fc298) share the layout below; a
// take accepts the first one whose pose, projection and lens are consistent.
inline constexpr DWORD PoseCameraRva=0x5fc298;
namespace camera_detail {
inline std::string Number(float value) {
    char text[48]={};snprintf(text,sizeof(text),"%g",value);return text;
}
inline std::string Build(const unsigned char* camera,double seconds,double realTime,double offset) {
    std::string out;
    if(!camera){out="camera=null";}
    else if(!messages::Readable(camera,0x3cc)){out="camera=unreadable";}
    else {
        float fov=0;memcpy(&fov,camera+0x3c8,sizeof(fov));
        const auto* projection=reinterpret_cast<const float*>(camera+0x160);
        const auto* pose=reinterpret_cast<const float*>(camera+0x90);
        out="fov="+Number(fov)+" p0="+Number(projection[0])+" p5="+Number(projection[5])+
            " p11="+Number(projection[11])+" p15="+Number(projection[15])+
            " pos=("+Number(pose[12])+","+Number(pose[13])+","+Number(pose[14])+")";
    }
    out+=" time="+Number(static_cast<float>(seconds))+" raw=("+Number(static_cast<float>(realTime))+
        ","+Number(static_cast<float>(offset))+")";
    return out;
}
} // namespace camera_detail
// Snapshot only while the main scene target is current, at SceneEnd. The input
// pose at+0x50 is not the rendered pose; +0x1a0 is its inverse view transform.
inline Camera CaptureCamera(HMODULE module) {
    auto* image=messages::VerifiedImage(module);
    if(!image||!messages::Readable(image+CurrentCaptureCameraRva,sizeof(void*))||!messages::Readable(image+CaptureClockRva,sizeof(void*)))throw std::runtime_error("Main render camera globals are unavailable.");
    const auto* clock=*reinterpret_cast<const unsigned char*const*>(image+CaptureClockRva);
    double realTime=0,offset=0;
    if(!messages::Readable(clock,0xa0))throw std::runtime_error("Main render clock is unreadable.");
    memcpy(&realTime,clock+0x80,sizeof(realTime));memcpy(&offset,clock+0x98,sizeof(offset));
    const double seconds=realTime-offset;
    std::string report;
    for(const DWORD rva:{CurrentCaptureCameraRva,PoseCameraRva}) {
        const auto* camera=*reinterpret_cast<const unsigned char*const*>(image+rva);
        report+=report.empty()?"":" | ";
        report+=camera_detail::Build(camera,seconds,realTime,offset);
        if(!camera||!messages::Readable(camera,0x3cc))continue;
        Camera result;memcpy(result.transform.data(),camera+0x90,sizeof(result.transform));memcpy(result.projection.data(),camera+0x160,sizeof(result.projection));
        float nativeFov=0;memcpy(&nativeFov,camera+0x3c8,sizeof(nativeFov));result.nativeFovRadians=nativeFov;result.simulationSeconds=seconds;
        if(!std::isfinite(result.simulationSeconds))continue;
        if(!std::isfinite(result.nativeFovRadians)||result.nativeFovRadians<=0||result.nativeFovRadians>=3.141592653589793)continue;
        bool posed=true;for(float value:result.transform)if(!std::isfinite(value))posed=false;
        if(!posed)continue;
        if(result.projection[0]<=0||result.projection[5]<=0||std::fabs(result.projection[11]-1)>1e-5||std::fabs(result.projection[15])>1e-5)continue;
        return result;
    }
    // The exact measured values go into the failure text so a real session
    // reports which field was wrong instead of only "invalid".
    throw std::runtime_error("Main render camera is invalid: "+report+".");
}
} } }
