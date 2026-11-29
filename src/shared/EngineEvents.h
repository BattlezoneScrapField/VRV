#pragma once
#include "EngineMessages.h"

namespace vrv { namespace engine185 {
// A complete pushad/pushfd snapshot. Observers run at reviewed instruction
// boundaries and restore all integer, flag, x87, XMM and MXCSR state before
// replaying the original instructions. They do not consume an engine event.
struct Registers {
    std::uint32_t edi,esi,ebp,esp,ebx,edx,ecx,eax,flags;
};
using Observer=void (__cdecl*)(const Registers*);
class EventHook {
    unsigned char *entry_=nullptr,*code_=nullptr;
    unsigned char saved_[16]={},patch_[16]={};
    size_t size_=0;
public:
    EventHook()=default;
    EventHook(const EventHook&)=delete;
    EventHook& operator=(const EventHook&)=delete;
    bool Install(HMODULE module,DWORD rva,const unsigned char* original,size_t size,Observer observer,const unsigned char* fastGate=nullptr) {
        using vrv::messages::Readable;
        if(size<5 || size>sizeof(saved_) || !original || !observer) return false;
        auto* image=vrv::messages::VerifiedImage(module);
        if(!image) return false;
        auto* entry=image+rva;
        if(entry_) return entry_==entry && size_==size && Readable(entry_,size_) && !std::memcmp(entry_,patch_,size_);
        if(!Readable(entry,size) || std::memcmp(entry,original,size)) return false;
        MEMORY_BASIC_INFORMATION region={};
        if(!VirtualQuery(entry,&region,sizeof(region)) || !(region.Protect&
            (PAGE_EXECUTE_READ|PAGE_EXECUTE_READWRITE|PAGE_EXECUTE_WRITECOPY))) return false;
        HMODULE owner=nullptr;
        if(!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS|GET_MODULE_HANDLE_EX_FLAG_PIN,
            reinterpret_cast<LPCWSTR>(observer),&owner)) return false;
        const unsigned char observe[]={0x9c,0x60,0x8b,0xec,0x81,0xec,0x10,2,0,0,0x83,0xe4,0xf0,
            0x0f,0xae,4,0x24,0x55,0xb8,0,0,0,0,0xff,0xd0,0x83,0xc4,4,
            0x0f,0xae,0x0c,0x24,0x8b,0xe5,0x61,0x9d};
        auto* code=static_cast<unsigned char*>(VirtualAlloc(nullptr,128,MEM_RESERVE|MEM_COMMIT,PAGE_READWRITE));
        if(!code) return false;
        size_t prefix=0;
        if(fastGate) {
            const unsigned char bypass[]={0x9c,0x80,0x3d,0,0,0,0,0,0x75,6,0x9d,0xe9,0,0,0,0,0x9d};
            std::memcpy(code,bypass,sizeof(bypass));
            const auto flag=reinterpret_cast<std::uintptr_t>(fastGate);
            std::memcpy(code+3,&flag,4);
            prefix=sizeof(bypass);
            vrv::messages::Jump(code+11,code+prefix+sizeof(observe));
        }
        std::memcpy(code+prefix,observe,sizeof(observe));
        const auto callback=reinterpret_cast<std::uintptr_t>(observer);std::memcpy(code+prefix+19,&callback,4);
        std::memcpy(code+prefix+sizeof(observe),original,size);
        vrv::messages::Jump(code+prefix+sizeof(observe)+size,entry+size);
        DWORD old=0;
        if(!VirtualProtect(code,128,PAGE_EXECUTE_READ,&old) || !FlushInstructionCache(GetCurrentProcess(),code,128)) {
            VirtualFree(code,0,MEM_RELEASE);return false;
        }
        unsigned char patch[16];std::memset(patch,0x90,sizeof(patch));
        patch[0]=0xe9;
        const auto delta=static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(code)-reinterpret_cast<std::uintptr_t>(entry+5));
        std::memcpy(patch+1,&delta,4);
        if(!VirtualProtect(entry,size,PAGE_EXECUTE_READWRITE,&old)) {VirtualFree(code,0,MEM_RELEASE);return false;}
        entry_=entry;code_=code;size_=size;std::memcpy(saved_,original,size);std::memcpy(patch_,patch,size);
        std::memcpy(entry_,patch_,size_);
        const bool flushed=FlushInstructionCache(GetCurrentProcess(),entry_,size_)!=FALSE;
        DWORD ignored=0;
        const bool protectedAgain=VirtualProtect(entry_,size_,old,&ignored)!=FALSE;
        if(!flushed || !protectedAgain) {Remove();return false;}
        return true;
    }
    bool Remove() {
        if(!entry_) return true;
        if(!vrv::messages::Readable(entry_,size_) || std::memcmp(entry_,patch_,size_)) return false;
        DWORD old=0;
        if(!VirtualProtect(entry_,size_,PAGE_EXECUTE_READWRITE,&old)) return false;
        std::memcpy(entry_,saved_,size_);
        const bool flushed=FlushInstructionCache(GetCurrentProcess(),entry_,size_)!=FALSE;
        DWORD ignored=0;
        const bool protectedAgain=VirtualProtect(entry_,size_,old,&ignored)!=FALSE;
        VirtualFree(code_,0,MEM_RELEASE);entry_=code_=nullptr;size_=0;
        return flushed && protectedAgain;
    }
};
} }
