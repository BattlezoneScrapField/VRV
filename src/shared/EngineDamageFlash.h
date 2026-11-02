#pragma once
#include "EngineMessages.h"
#include <array>

namespace vrv { namespace damagedirection {
// Public185's two local-player damage paths. Only their red-fade CALL is
// removed; the argument slot and caller cleanup, damage and all other fades
// retain their native instructions. RVAs/bytes are from the public185 capture.
struct FadeSite {DWORD rva;std::array<unsigned char,5> call;};
inline constexpr FadeSite FadeSites[]={
    {0x140c8e,{0xe8,0x42,0x4a,0x0e,0}},
    {0x16d395,{0xe8,0x3b,0x83,0x0b,0}}
};
class NativeDamageFlash {
    unsigned char* image_=nullptr;
    static bool Write(unsigned char* at,const unsigned char* bytes) {
        DWORD previous=0;
        if(!VirtualProtect(at,5,PAGE_EXECUTE_READWRITE,&previous)) return false;
        std::memcpy(at,bytes,5);
        const bool flushed=FlushInstructionCache(GetCurrentProcess(),at,5)!=FALSE;
        DWORD ignored=0;
        return VirtualProtect(at,5,previous,&ignored)!=FALSE && flushed;
    }
    inline static constexpr unsigned char off_[5]={0x90,0x90,0x90,0x90,0x90};
public:
    bool Active() const {
        if(!image_) return false;
        for(const auto& site:FadeSites)
            if(!messages::Readable(image_+site.rva,5)||std::memcmp(image_+site.rva,off_,5)) return false;
        return true;
    }
    bool Install(HMODULE module) {
        auto* image=messages::VerifiedImage(module);
        if(image_) return image==image_ && Active();
        if(!image) return false;
        const unsigned char red[]={0xc7,0,0,0,0xff,0xff};
        for(size_t i=0;i<std::size(FadeSites);++i) {
            const auto& site=FadeSites[i];
            const auto color=site.rva-(i==0?11:23);
            if(!messages::Readable(image+color,site.rva-color+5)||
               std::memcmp(image+color,red,sizeof(red))||std::memcmp(image+site.rva,site.call.data(),5)) return false;
            MEMORY_BASIC_INFORMATION region={};
            if(!VirtualQuery(image+site.rva,&region,sizeof(region))||!(region.Protect&
                (PAGE_EXECUTE_READ|PAGE_EXECUTE_READWRITE|PAGE_EXECUTE_WRITECOPY))) return false;
        }
        image_=image;
        for(const auto& site:FadeSites) if(!Write(image+site.rva,off_)) {Remove();return false;}
        return true;
    }
    bool Remove() {
        if(!image_) return true;
        bool restored=true;
        for(const auto& site:FadeSites) {
            auto* at=image_+site.rva;
            if(!messages::Readable(at,5)) {restored=false;continue;}
            if(!std::memcmp(at,site.call.data(),5)) continue;
            // A later patch owns its bytes. Never overwrite it on release.
            if(std::memcmp(at,off_,5)||!Write(at,site.call.data())) restored=false;
        }
        if(restored) image_=nullptr;
        return restored;
    }
};
} }
