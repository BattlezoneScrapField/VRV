#pragma once
#include <ScriptUtils.h>
#include "EngineEvents.h"
#include "VrvLog.h"
#include <array>
#include <cstdio>

// Opt-in, process-local evidence. Never changes a pointer, a world, a command
// or a save record. Native fixups still log and assign their original result.
namespace vrv { namespace objects {
struct Event {
    unsigned long long ms=0,id=0;
    int world=-1,handle=0;
    unsigned slot=0,saved=0,object=0,caller=0,mapCount=0;
    char action[32]{},kind[64]{},saveType[32]{},odf[64]{};
};
inline std::array<Event,256> pending{};
inline size_t count=0;
inline unsigned long long serial=0,dropped=0,lost=0,added=0,deleted=0,removed=0;
inline unsigned emitted=0;
inline bool enabled=false;
inline unsigned char* image=nullptr;
inline engine185::EventHook fixups;

inline void Copy(char* out,size_t size,const char* text) {
    if(!text || !messages::Readable(text,size)) return;
    size_t n=0;while(n+1<size && text[n]) {out[n]=text[n];++n;}out[n]=0;
}
inline Event* Begin(const char* action,int world) {
    ++serial;
    if(count==pending.size() || emitted>=2048) {++dropped;return nullptr;}
    auto& e=pending[count++];e=Event{};e.id=serial;e.ms=GetTickCount64();e.world=world;
    strcpy_s(e.action,action);return &e;
}
inline void __cdecl Reference(const engine185::Registers* r) {
    if(!enabled || !r) return;
    const auto* frame=reinterpret_cast<const unsigned*>(r->ebp);
    if(!messages::Readable(frame-2,5*sizeof(unsigned)) || frame[-2]) return;
    const auto* group=reinterpret_cast<const unsigned*>(r->edi);
    if(!messages::Readable(group,4*sizeof(unsigned)) || r->esi>=group[1] || r->esi>1000000) return;
    const auto* entry=reinterpret_cast<const unsigned*>(frame[-1]+r->esi*8);
    if(!messages::Readable(entry,2*sizeof(unsigned)) || !entry[1]) return;
    ++lost;
    const int world=*reinterpret_cast<const int*>(image+0x45d730);
    auto* e=Begin("fixup_missing",world);if(!e) return;
    e->slot=entry[0];e->saved=entry[1];e->caller=frame[1]-static_cast<unsigned>(reinterpret_cast<std::uintptr_t>(image));
    Copy(e->kind,sizeof(e->kind),reinterpret_cast<const char*>(group[0]));
    Copy(e->saveType,sizeof(e->saveType),*reinterpret_cast<const char* const*>(image+0x4c2e54));
    const auto* map=reinterpret_cast<const unsigned*>(frame[2]);
    if(messages::Readable(map,3*sizeof(unsigned))) e->mapCount=map[0];
}
inline bool Install(HMODULE module) {
    if(!enabled) return true;
    auto* base=messages::VerifiedImage(module);if(!base) return false;
    const unsigned char entry[]={0x55,0x8b,0xec,0x51,0x51,0x53,0x56,0x57};
    const unsigned char resolve[]={0x85,0xc9,0x74,0x22};
    const unsigned char site[]={0x8b,0x45,0xfc,0x8b,0x4d,0xf8};
    if(!messages::Readable(base+0x219987,sizeof(entry)) || std::memcmp(base+0x219987,entry,sizeof(entry)) ||
       !messages::Readable(base+0x1f0eb1,sizeof(resolve)) || std::memcmp(base+0x1f0eb1,resolve,sizeof(resolve)) ||
       !messages::Readable(base+0x45d730,4) || !messages::Readable(base+0x4c2e54,4)) return false;
    image=base;
    if(!fixups.Install(module,0x219a16,site,sizeof(site),Reference)) {image=nullptr;return false;}
    return true;
}
inline void Initialize() {
    // Repeated Load calls keep the same session counters and installed hook.
    if(enabled) return;
    enabled=DoesFileExist("vrv_object_trace.enable.txt");
    if(!enabled) return;
    count=emitted=0;serial=dropped=lost=added=deleted=removed=0;
    VrvLog("ObjectTrace: %s; source keys are historical; refKind names the reference domain, not its owner; detail budget=2048",
        Install(GetModuleHandleW(nullptr))?"active":"native observer unavailable");
}
inline void Lifecycle(const char* action,Handle h,const char* reason=nullptr) {
    if(!enabled) return;
    if(!strcmp(action,"add")) ++added;else if(!strcmp(action,"delete")) ++deleted;else ++removed;
    auto* e=Begin(action,GetCurWorld());if(!e) return;
    e->handle=h;
    if(image && h) {
        using Resolve=unsigned char* (__fastcall*)(int);
        e->object=static_cast<unsigned>(reinterpret_cast<std::uintptr_t>(reinterpret_cast<Resolve>(image+0x1f0eb1)(h)));
    }
    if(h && IsAround(h)) {GetObjInfo(h,Get_CFG,e->odf);GetObjInfo(h,Get_GOClass,e->kind);}
    if(reason) strcpy_s(e->action,reason);
}
inline void Flush(bool force=false) {
    if(!enabled) return;
    // One batched file open outside the native loader, at most once a second.
    static unsigned long long next=0;
    const auto now=GetTickCount64();if(!force && now<next) return;next=now+1000;
    char output[65536]{};size_t used=0;
    for(size_t i=0;i<count && emitted<2048;++i,++emitted) {
        const auto& e=pending[i];
        const int n=std::snprintf(output+used,sizeof(output)-used,
            "ObjectTrace id=%llu ms=%llu action=%s world=%d h=%08X object=%08X odf=%s refKind=%s slot=%08X savedKey=%08X saveType=%s callerRva=%08X mapCount=%u\n",
            e.id,e.ms,e.action,e.world,e.handle,e.object,e.odf,e.kind,e.slot,e.saved,e.saveType,e.caller,e.mapCount);
        if(n<0 || static_cast<size_t>(n)>=sizeof(output)-used) {dropped+=count-i;break;}
        used+=static_cast<size_t>(n);
    }
    count=0;
    if(used) VrvLog("%s",output);
    if(force) VrvLog("ObjectTrace summary: events=%llu add=%llu delete=%llu removeRequested=%llu missing=%llu dropped=%llu details=%u",
        serial,added,deleted,removed,lost,dropped,emitted);
}
inline void Shutdown() {
    Flush(true);
    if(!fixups.Remove()) {VrvLog("ObjectTrace: native observer restore unavailable");return;}
    enabled=false;image=nullptr;
}
} }
