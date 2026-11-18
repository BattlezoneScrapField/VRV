#pragma once
#include "EngineFrameCapture.h"
#include "VideoFrameExport.h"
namespace vrv { namespace video { namespace frames {
enum class SourceEvent { FrameBegin,Enter,Leave,SceneEnd,FrameReady };
struct SourceSite {DWORD rva;unsigned size;unsigned char bytes[9];DWORD absoluteRva=0;unsigned absoluteOffset=0;};
// Read_bytes/assembly against captured Public185; original calls are untouched.
inline constexpr std::array<SourceSite,13> SourceSites{{
    // BeginFrame first presents any pending previous image. Reset afterward.
    {0x2c4f7b,5,{0xa1,0,0,0,0},0x48350c,1},
    {0x2702d7,6,{0x55,0x8b,0xec,0x83,0xec,0x0c}},
    {0x270332,5,{0x83,0xc4,0x20,0x5f,0x5e}},
    {0x270339,6,{0x55,0x8b,0xec,0x83,0xec,0x30}},
    {0x270542,5,{0x5f,0x5e,0x5b,0xc9,0xc3}},
    {0x0fbaee,7,{0x0f,0xb6,0x90,0xb8,0x20,0,0}},
    {0x0fbafa,6,{0x8d,0x85,0x6c,0xff,0xff,0xff}},
    {0x219124,6,{0x55,0x8b,0xec,0x83,0xec,0x34}},
    {0x21923c,7,{0x83,0x25,0,0,0,0,0},0x477140,2},
    {0x22f24f,9,{0x55,0x8b,0xec,0x51,0xa1,0,0,0,0},0x48d88c,5},
    {0x22f2c9,5,{0x5f,0x5e,0x5b,0xc9,0xc3}},
    // Final main-target HUD/stats queue has drained. Resolve/blit follows.
    {0x2fca0d,6,{0x8b,0x15,0,0,0,0},0x5fc298,2},
    // Mission Draw3D and its final queue flush have returned; HUD follows.
    {0x0fbb7a,7,{0x83,0x25,0,0,0,0,0},0x5fc21c,2}
}};
class SourceHooks {
public:
    using Observer=void (*)(SourceEvent,Layer) noexcept;
private:
    std::array<Gate,SourceSites.size()> hooks_;
    Observer observer_=nullptr;
    bool enabled_=false;
    inline static SourceHooks* owner_=nullptr;
    template<SourceEvent Event,Layer Category> static bool __cdecl Observe(const engine185::Registers*){if(owner_)owner_->observer_(Event,Category);return false;}
public:
    SourceHooks()=default;
    SourceHooks(const SourceHooks&)=delete;
    SourceHooks& operator=(const SourceHooks&)=delete;
    bool Install(HMODULE module,Observer observer) {
        auto* image=messages::VerifiedImage(module);if(!image||!observer||(owner_&&owner_!=this))return false;
        const std::array<Gate::Predicate,SourceSites.size()> callbacks{{Observe<SourceEvent::FrameBegin,Other>,Observe<SourceEvent::Enter,World>,Observe<SourceEvent::Leave,World>,Observe<SourceEvent::Enter,World>,Observe<SourceEvent::Leave,World>,Observe<SourceEvent::Enter,World>,Observe<SourceEvent::Leave,World>,Observe<SourceEvent::Enter,Objects>,Observe<SourceEvent::Leave,Objects>,Observe<SourceEvent::Enter,Effects>,Observe<SourceEvent::Leave,Effects>,Observe<SourceEvent::FrameReady,Other>,Observe<SourceEvent::SceneEnd,Other>}};
        owner_=this;observer_=observer;
        for(size_t i=0;i<SourceSites.size();++i){const auto& site=SourceSites[i];unsigned char bytes[9];memcpy(bytes,site.bytes,sizeof(bytes));if(site.absoluteRva){const auto address=reinterpret_cast<std::uintptr_t>(image+site.absoluteRva);memcpy(bytes+site.absoluteOffset,&address,4);}
            if(!hooks_[i].Install(module,site.rva,bytes,site.size,callbacks[i],0,&enabled_)){Remove();return false;}}
        return true;
    }
    void Enable(bool enabled){enabled_=enabled;}
    bool Remove(){enabled_=false;bool removed=true;for(auto& hook:hooks_)if(!hook.Remove())removed=false;if(removed&&owner_==this)owner_=nullptr;return removed;}
};
} } }
