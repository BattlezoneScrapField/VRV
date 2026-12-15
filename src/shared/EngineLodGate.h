#pragma once
// The engine's own LOD switch (T-676, T-683). Public 2.0.185 draws an object's
// [Lod1]/[Lod2] only while the Objects detail option is below High: two places,
// the same comparison, `cmp byte ptr [eax+0x20c2], 2`. VRV's LOD models are made
// to be drawn at every detail setting, High most of all, where a crowd costs the
// most. Raising the limit to 3 opens both places. Drawing only: the level a far
// object draws at takes no part in the simulation, and nothing is restored at
// the end because no pointer into the DLL stays behind.
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>
#include <cstddef>
#include <cstring>

namespace vrv { namespace lodgate {

constexpr unsigned long kRvaDecide = 0x2191f1;
constexpr unsigned long kRvaDraw   = 0x2b9198;
constexpr int           kLimitAt   = 6; // the comparison's immediate byte
constexpr unsigned char kStock[7]  = {0x80, 0xb8, 0xc2, 0x20, 0x00, 0x00, 0x02};
constexpr unsigned char kOpen      = 0x03;

inline bool IsSite(const unsigned char *at) {
    return !std::memcmp(at, kStock, kLimitAt) && (at[kLimitAt] == kStock[kLimitAt] || at[kLimitAt] == kOpen);
}

// T-1109: a small persistent owner for a one-byte/one-word engine write. It
// keeps the protection found by the first unlock (never the RWX a failed
// restore left behind) and, when a restore is refused, holds the debt for the
// next Write to retry. Up to four sites; the callers are mission-boundary or
// main-thread writers.
class Protector {
    struct Site {unsigned char* at=nullptr;DWORD protect=0;bool owed=false,flushOwed=false;std::size_t count=0;};
    Site sites_[4];
    static bool Settle(Site& site) {
        bool ok=true;
        if(site.flushOwed) {
            if(FlushInstructionCache(GetCurrentProcess(),site.at,site.count)) site.flushOwed=false;
            else ok=false;
        }
        if(site.owed) {
            DWORD ignored=0;
            if(VirtualProtect(site.at,site.count,site.protect,&ignored)) site.owed=false;
            else ok=false;
        }
        return ok;
    }
    Site* Find(unsigned char* at) {
        for(auto& site:sites_) if(site.at==at) return &site;
        for(auto& site:sites_) if(!site.at) {site.at=at;return &site;}
        return nullptr;
    }
public:
    bool Write(unsigned char* at,const void* bytes,std::size_t count,DWORD writable=PAGE_EXECUTE_READWRITE,bool flushCode=true) {
        if(!at||!bytes||!count) return false;
        Site* site=Find(at);
        if(!site) return false;
        site->count=count;
        if(!Settle(*site)) return false;
        DWORD found=0;
        if(!VirtualProtect(at,count,writable,&found)) return false;
        if(!site->protect) site->protect=found;
        std::memcpy(at,bytes,count);
        if(flushCode) site->flushOwed=FlushInstructionCache(GetCurrentProcess(),at,count)==FALSE;
        DWORD ignored=0;
        if(!VirtualProtect(at,count,site->protect,&ignored)) {
            site->owed=true;
            return false;
        }
        return !site->flushOwed;
    }
    // Retries every owed protection/flush without writing; the next mission or
    // frame calls it even when no new value needs a write.
    bool SettleAll() {
        bool ok=true;
        for(auto& site:sites_) if(site.at) ok=Settle(site)&&ok;
        return ok;
    }
    bool Owed(const void* at) const {
        for(const auto& site:sites_) if(site.at==at) return site.owed||site.flushOwed;
        return false;
    }
};
// Protect makes the byte writable and puts the protection back.
template <typename Protect>
bool SetLimit(unsigned char *image, unsigned char limit, const Protect &write) {
    unsigned char *const decide = image + kRvaDecide, *const draw = image + kRvaDraw;
    if (!IsSite(decide) || !IsSite(draw)) return false;
    const auto previousDecide = decide[kLimitAt], previousDraw = draw[kLimitAt];
    if(write(decide + kLimitAt, limit) && write(draw + kLimitAt, limit)) return true;
    if(decide[kLimitAt] != previousDecide) write(decide + kLimitAt, previousDecide);
    if(draw[kLimitAt] != previousDraw) write(draw + kLimitAt, previousDraw);
    return false;
}
template <typename Protect>
bool Open(unsigned char *image, const Protect &write) {
    return SetLimit(image, kOpen, write);
}

} } // namespace vrv::lodgate
