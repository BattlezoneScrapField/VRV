#pragma once
#include <ScriptUtils.h>
#include "EngineEvents.h"
#include "VrvLog.h"
#include <intrin.h>
#include <new>

// Opt-in forensic input capture. The native checksum and its inputs are never
// changed. No SDK calls, allocation or logging run in either native observer.
namespace vrv { namespace checksum {
constexpr unsigned HeaderWords=73,ObjectWords=60,MaxObjects=256,History=128;
struct Object {unsigned sequence=0,crc=0;unsigned words[ObjectWords]{};};
struct Frame {
    unsigned begin=0;int turn=-1;unsigned crc=0,count=0,truncated=0;
    unsigned header[HeaderWords]{};Object objects[MaxObjects]{};unsigned end=0;
};
struct Buffer {
    unsigned magic=0x31524343,schema=1,frameBytes=sizeof(Frame),history=History,serial=0,frozen=0;
    Frame frames[History]{};
    void Reset() {std::memset(frames,0,sizeof(frames));serial=frozen=0;}
    void Finish() {
        if(!serial) return;
        auto& f=frames[(serial-1)%History];_ReadWriteBarrier();f.end=f.begin;
    }
    void Begin(int turn,unsigned crc,const unsigned* header) {
        if(frozen || !header || turn<0) return;
        Finish();const unsigned next=serial+1;auto& f=frames[(next-1)%History];
        f.begin=0;f.end=0;_ReadWriteBarrier();f.turn=turn;f.crc=crc;f.count=f.truncated=0;
        std::memcpy(f.header,header,sizeof(f.header));_ReadWriteBarrier();f.begin=next;serial=next;
    }
    void Add(unsigned sequence,unsigned crc,const unsigned* words) {
        if(frozen || !serial || !words) return;
        auto& f=frames[(serial-1)%History];
        if(f.count>=MaxObjects) {++f.truncated;return;}
        auto& o=f.objects[f.count++];o.sequence=sequence;o.crc=crc;std::memcpy(o.words,words,sizeof(o.words));
    }
    void Freeze() {Finish();frozen=1;}
};
static_assert(sizeof(Object)==248 && sizeof(Frame)==63804,"external checksum reader layout");
// This process-local pointer is discoverable through the matching PDB. Keeping
// the final bounded buffer after PostRun permits read-only forensic retrieval.
inline Buffer* buffer=nullptr;
inline unsigned char* image=nullptr;
inline engine185::EventHook headerHook,objectHook;
inline constexpr unsigned char HeaderSite[]={0x83,0x64,0x24,0x38,0};
inline constexpr unsigned char ObjectSite[]={0x8b,0xd0,0x83,0xc4,0x0c};
inline int NativeTurn() {
    if(!image || *reinterpret_cast<const int*>(image+0x45d730)!=0) return -1;
    const auto* clock=*reinterpret_cast<const unsigned char* const*>(image+0x4c8e18);
    return messages::Readable(clock,0x68)?*reinterpret_cast<const int*>(clock+0x64):-1;
}
inline void __cdecl Header(const engine185::Registers* r) {
    if(!buffer || buffer->frozen || !r) return;
    const int turn=NativeTurn();if(turn<0) return;
    // pushfd precedes pushad: its saved ESP is four bytes below the native
    // site. Three CRC arguments remain on the native stack at both sites.
    const auto* data=reinterpret_cast<const unsigned*>(r->esp+4+0x11c);
    if(messages::Readable(data,HeaderWords*4)) buffer->Begin(turn,r->eax,data);
}
inline void __cdecl Item(const engine185::Registers* r) {
    if(!buffer || buffer->frozen || !r || !image || *reinterpret_cast<const int*>(image+0x45d730)!=0) return;
    const auto* sequence=reinterpret_cast<const unsigned*>(r->edi+0x2e0);
    const auto* data=reinterpret_cast<const unsigned*>(r->esp+4+0x2c);
    if(messages::Readable(sequence,4) && messages::Readable(data,ObjectWords*4)) buffer->Add(*sequence&0xfffff,r->eax,data);
}
inline bool Install(HMODULE module) {
    if(!buffer) return true;
    auto* base=messages::VerifiedImage(module);if(!base) return false;
    const unsigned char prolog[]={0x55,0x8b,0xec,0x83,0xe4,0xf0,0x81,0xec,0x38,2,0,0};
    if(!messages::Readable(base+0x1d17ad,sizeof(prolog)) || std::memcmp(base+0x1d17ad,prolog,sizeof(prolog)) ||
       !messages::Readable(base+0x45d730,4) || !messages::Readable(base+0x4c8e18,4)) return false;
    image=base;
    if(!headerHook.Install(module,0x1d18c5,HeaderSite,sizeof(HeaderSite),Header)) {image=nullptr;return false;}
    if(!objectHook.Install(module,0x1d1aac,ObjectSite,sizeof(ObjectSite),Item)) {headerHook.Remove();image=nullptr;return false;}
    return true;
}
inline void Initialize(bool loading=false) {
    if(buffer && image) {
        if(loading && buffer->serial && buffer->frames[(buffer->serial-1)%History].turn>1000) buffer->Freeze();
        return;
    }
    if(!DoesFileExist("vrv_checksum_trace.enable.txt")) return;
    if(buffer) buffer->Reset();else buffer=new(std::nothrow) Buffer;
    if(!buffer) {VrvLog("ChecksumTrace: allocation unavailable");return;}
    if(!Install(GetModuleHandleW(nullptr))) {delete buffer;buffer=nullptr;VrvLog("ChecksumTrace: native signatures unavailable");return;}
    VrvLog("ChecksumTrace: active schema=1 history=%u objects=%u bytes=%zu; unchanged native CRC, rolling input bytes, freeze on later load",History,MaxObjects,sizeof(Buffer));
}
inline void Shutdown() {
    if(!buffer) return;
    buffer->Freeze();
    const bool a=headerHook.Remove(),b=objectHook.Remove();
    VrvLog("ChecksumTrace: stopped serial=%u restored=%d",buffer->serial,a&&b?1:0);if(a&&b) image=nullptr;
}
} }
