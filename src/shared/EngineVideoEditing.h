#pragma once
#include "EngineEvents.h"
#include "EngineApiProfile.h"

namespace vrv { namespace video {
// Optional render gates preserve every register, flags and floating-point
// state on both paths. bool is tested in AL, including optimized callbacks.
// T-1109 (audit VII, wave II): one nativepatch::PageTransaction per gate;
// debts settle at the next Remove or Install, the dispatch code is built once
// and never freed (D4), and a site another writer changed is a Conflict.
class Gate {
public:
    using Predicate=bool (__cdecl*)(const engine185::Registers*);
private:
    using Site=vrv::nativepatch::PageTransaction<1,16>;
    Site site_{};
    unsigned char* entry_=nullptr;
    unsigned char* code_=nullptr;
    size_t size_=0;
    unsigned char saved_[16]={};
    DWORD rva_=0;
    Predicate predicate_=nullptr;
    unsigned pop_=0;
    const bool* enabled_=nullptr;
    unsigned char* image_=nullptr;
    bool Same(unsigned char* image,DWORD rva,const unsigned char* bytes,size_t size,Predicate predicate,unsigned pop,const bool* enabled) const {
        return image==image_ && rva==rva_ && size==size_ && predicate==predicate_ && pop==pop_ &&
            enabled==enabled_ && !std::memcmp(saved_,bytes,size);
    }
public:
    Gate()=default;
    Gate(const Gate&)=delete;
    Gate& operator=(const Gate&)=delete;
    bool Active() const {return site_.Applied()&&site_.Matches(true);}
    vrv::nativepatch::State Current() const {return site_.Current();}
    const Site& Transaction() const {return site_;}
    bool Install(HMODULE module,DWORD rva,const unsigned char* bytes,size_t size,Predicate predicate,unsigned pop=0,const bool* enabled=nullptr) {
        using vrv::messages::Readable;
        if(!module||size<5||size>sizeof(saved_)||!bytes||!predicate||pop>255||(rva&0xfff)+size>0x1000) return false;
        vrv::nativepatch::LivePage io;
        if(site_.Applied()) {
            site_.Recover(io);
            if(site_.Applied()&&!site_.Owes()) {
                return Same(messages::VerifiedImage(module),rva,bytes,size,predicate,pop,enabled);
            }
        }
        // Settles what an earlier failure still owes; a Conflict stays.
        if(!Remove()) return false;
        auto* image=messages::VerifiedImage(module);
        if(!image) return false;
        auto* entry=image+rva;
        if(!Readable(entry,size)||std::memcmp(entry,bytes,size)) return false;
        MEMORY_BASIC_INFORMATION region={};
        if(!VirtualQuery(entry,&region,sizeof(region))||!(region.Protect&
            (PAGE_EXECUTE_READ|PAGE_EXECUTE_READWRITE|PAGE_EXECUTE_WRITECOPY))) return false;
        if(!Trampoline(image,rva,bytes,size,predicate,pop,enabled)) return false;
        unsigned char patch[16];std::memset(patch,0x90,sizeof(patch));patch[0]=0xe9;
        const auto delta=static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(code_)-
            reinterpret_cast<std::uintptr_t>(entry+5));
        std::memcpy(patch+1,&delta,4);
        const DWORD page=rva&~DWORD(0xfff);
        site_.Clear();
        if(!site_.AddKnown(image+page,rva-page,bytes,patch,size)) return false;
        return site_.Apply(io);
    }
    bool Remove() {
        if(site_.Idle()) return true;
        vrv::nativepatch::LivePage io;
        return site_.Revert(io)&&site_.Idle();
    }
private:
    bool Trampoline(unsigned char* image,DWORD rva,const unsigned char* bytes,size_t size,Predicate predicate,unsigned pop,const bool* enabled) {
        if(code_&&Same(image,rva,bytes,size,predicate,pop,enabled)) return true;
        using vrv::messages::Readable;
        HMODULE owner=nullptr;
        if(!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS|GET_MODULE_HANDLE_EX_FLAG_PIN,
            reinterpret_cast<LPCWSTR>(predicate),&owner)) return false;
        auto* code=static_cast<unsigned char*>(VirtualAlloc(nullptr,128,MEM_COMMIT|MEM_RESERVE,PAGE_READWRITE));
        if(!code) return false;
        const unsigned char dispatch[]={0x9c,0x60,0x8b,0xec,0x81,0xec,0x10,2,0,0,0x83,0xe4,0xf0,
            0x0f,0xae,4,0x24,0x55,0xb8,0,0,0,0,0xff,0xd0,0x83,0xc4,4,0x84,0xc0,0x75,13};
        size_t prefix=0;
        if(enabled) {
            const unsigned char bypass[]={0x9c,0x80,0x3d,0,0,0,0,0,0x75,6,0x9d,0xe9,0,0,0,0,0x9d};
            std::memcpy(code,bypass,sizeof(bypass));
            const auto flag=reinterpret_cast<std::uintptr_t>(enabled);std::memcpy(code+3,&flag,4);
            vrv::messages::Jump(code+11,code+96);prefix=sizeof(bypass);
        }
        auto* body=code+prefix;
        std::memcpy(body,dispatch,sizeof(dispatch));
        const auto callback=reinterpret_cast<std::uintptr_t>(predicate);std::memcpy(body+19,&callback,4);
        const unsigned char restore[]={0x0f,0xae,0x0c,0x24,0x8b,0xe5,0x61,0x9d};
        std::memcpy(body+32,restore,sizeof(restore));vrv::messages::Jump(body+40,code+96);
        std::memcpy(body+45,restore,sizeof(restore));body[53]=pop?0xc2:0xc3;body[54]=static_cast<unsigned char>(pop);body[55]=0;
        std::memcpy(code+96,bytes,size);vrv::messages::Jump(code+96+size,image+rva+size);
        DWORD old=0;
        if(!VirtualProtect(code,128,PAGE_EXECUTE_READ,&old)||!FlushInstructionCache(GetCurrentProcess(),code,128)) {
            VirtualFree(code,0,MEM_RELEASE);return false;
        }
        code_=code;entry_=image+rva;size_=size;predicate_=predicate;pop_=pop;enabled_=enabled;image_=image;rva_=rva;
        std::memcpy(saved_,bytes,size);
        return true;
    }
};
inline constexpr DWORD ClockRva=0x2227e3,PoseRva=0x2be5ee,PaintRva=0x31e604;
inline constexpr unsigned char ClockBytes[]={0x55,0x8b,0xec,0x83,0xe4,0xf8};
inline constexpr unsigned char PoseBytes[]={0xc6,0x87,0xbc,5,0,0,1};
inline constexpr unsigned char PaintBytes[]={0x55,0x8b,0xec,0x56,0x8b,0xf1};
inline constexpr unsigned char DrawBytes[]={0x55,0x8b,0xec,0x83,0xe4,0xf0};
inline constexpr unsigned char MapBytes[]={0x55,0x8b,0xec,0x83,0xe4,0xf8};
} }
