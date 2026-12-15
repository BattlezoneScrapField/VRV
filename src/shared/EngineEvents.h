#pragma once
#include "EngineMessages.h"
#include "NativePatch.h"

namespace vrv { namespace engine185 {
// A complete pushad/pushfd snapshot. Observers run at reviewed instruction
// boundaries and restore all integer, flags, x87, XMM and MXCSR state before
// replaying the original instructions. They do not consume an engine event.
struct Registers {
    std::uint32_t edi,esi,ebp,esp,ebx,edx,ecx,eax,flags;
};
using Observer=void (__cdecl*)(const Registers*);
// T-1109 (audit VII, wave II): the site is one nativepatch::PageTransaction.
// A refused flush or protection return stays owed and the next Remove or
// Install settles it with the protection the first unlock found (the old
// header took RWX for it after a refused restore, forgot the site after a
// failed removal and freed the trampoline). The trampoline is built once per
// object and never freed (D4). A site another writer changed is a Conflict and
// is never written again.
class EventHook {
    using Site=vrv::nativepatch::PageTransaction<1,16>;
    Site site_{};
    unsigned char* entry_=nullptr;
    unsigned char* code_=nullptr;
    size_t size_=0;
    unsigned char saved_[16]={};
    DWORD rva_=0;
    Observer observer_=nullptr;
    const unsigned char* fastGate_=nullptr;
    unsigned char* image_=nullptr;
    bool Same(unsigned char* image,DWORD rva,const unsigned char* original,size_t size,Observer observer,const unsigned char* fastGate) const {
        return image==image_ && rva==rva_ && size==size_ && observer==observer_ && fastGate==fastGate_ &&
            !std::memcmp(saved_,original,size);
    }
    bool Trampoline(unsigned char* image,DWORD rva,const unsigned char* original,size_t size,Observer observer,const unsigned char* fastGate) {
        if(code_&&Same(image,rva,original,size,observer,fastGate)) return true;
        using vrv::messages::Readable;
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
        vrv::messages::Jump(code+prefix+sizeof(observe)+size,image+rva+size);
        DWORD old=0;
        if(!VirtualProtect(code,128,PAGE_EXECUTE_READ,&old) || !FlushInstructionCache(GetCurrentProcess(),code,128)) {
            VirtualFree(code,0,MEM_RELEASE);return false;
        }
        code_=code;entry_=image+rva;size_=size;observer_=observer;fastGate_=fastGate;image_=image;rva_=rva;
        std::memcpy(saved_,original,size);
        return true;
    }
public:
    EventHook()=default;
    EventHook(const EventHook&)=delete;
    EventHook& operator=(const EventHook&)=delete;
    bool Active() const {return site_.Applied()&&site_.Matches(true);}
    vrv::nativepatch::State Current() const {return site_.Current();}
    const Site& Transaction() const {return site_;}
    bool Install(HMODULE module,DWORD rva,const unsigned char* original,size_t size,Observer observer,const unsigned char* fastGate=nullptr) {
        using vrv::messages::Readable;
        if(!module||size<5||size>sizeof(saved_)||!original||!observer||(rva&0xfff)+size>0x1000) return false;
        vrv::nativepatch::LivePage io;
        if(site_.Applied()) {
            site_.Recover(io);
            if(site_.Applied()&&!site_.Owes()) {
                return Same(messages::VerifiedImage(module),rva,original,size,observer,fastGate);
            }
        }
        // Settles what an earlier failure still owes; a Conflict stays.
        if(!Remove()) return false;
        auto* image=messages::VerifiedImage(module);
        if(!image) return false;
        auto* entry=image+rva;
        if(!Readable(entry,size)||std::memcmp(entry,original,size)) return false;
        MEMORY_BASIC_INFORMATION region={};
        if(!VirtualQuery(entry,&region,sizeof(region)) || !(region.Protect&
            (PAGE_EXECUTE_READ|PAGE_EXECUTE_READWRITE|PAGE_EXECUTE_WRITECOPY))) return false;
        if(!Trampoline(image,rva,original,size,observer,fastGate)) return false;
        unsigned char patch[16];std::memset(patch,0x90,sizeof(patch));patch[0]=0xe9;
        const auto delta=static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(code_)-
            reinterpret_cast<std::uintptr_t>(entry+5));
        std::memcpy(patch+1,&delta,4);
        const DWORD page=rva&~DWORD(0xfff);
        site_.Clear();
        if(!site_.AddKnown(image+page,rva-page,original,patch,size)) return false;
        return site_.Apply(io);
    }
    bool Remove() {
        if(site_.Idle()) return true;
        vrv::nativepatch::LivePage io;
        return site_.Revert(io)&&site_.Idle();
    }
};
} }
