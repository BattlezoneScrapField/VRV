#pragma once
#include "EngineMessages.h"

namespace vrv { namespace hud {
// Public185 bounds the requested launch.ini HUD scale to the current render
// resolution. Use the effective step consumed by its interface renderer;
// the requested value can remain 5.0 while native controls render at 2.0.
inline float EffectiveHudScale(HMODULE module)
{
    static HMODULE verifiedLive=nullptr;
    if(module && module==verifiedLive) {
        const auto* image=reinterpret_cast<const unsigned char*>(module);
        const int step=*reinterpret_cast<const int*>(image+0xa8fb288);
        return step>=0 && step<=8 ? 1.0f+0.5f*step : 0.0f;
    }
    auto* image=messages::VerifiedImage(module);
    if(!image || !messages::Readable(image+0x2b305f,0x17) || !messages::Readable(image+0xa8fb288,4)) return 0;
    const unsigned char convert[]={0x66,0x0f,0x6e,0xc1,0x0f,0x5b,0xc0};
    const auto* store=image+0x2b305f;
    if(store[0]!=0x89 || store[1]!=0x0d ||
        *reinterpret_cast<unsigned char* const*>(store+2)!=image+0xa8fb288 ||
        std::memcmp(image+0x2b306f,convert,sizeof(convert))) return 0;
    if(module==GetModuleHandleW(nullptr)) verifiedLive=module;
    const int step=*reinterpret_cast<const int*>(image+0xa8fb288);
    return step>=0 && step<=8 ? 1.0f+0.5f*step : 0.0f;
}
}}
