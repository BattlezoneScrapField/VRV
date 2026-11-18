#pragma once
#include "EngineEvents.h"
#include "EngineApiProfile.h"

namespace vrv { namespace video {
// Optional render gates preserve every register, flags and floating-point
// state on both paths. bool is tested in AL, including optimized callbacks.
class Gate {
    unsigned char* entry_=nullptr,*code_=nullptr;
    unsigned char saved_[16]={},patch_[16]={};size_t size_=0;
public:
    using Predicate=bool (__cdecl*)(const engine185::Registers*);
    bool Install(HMODULE module,DWORD rva,const unsigned char* bytes,size_t size,Predicate predicate,unsigned pop=0,const bool* enabled=nullptr) {
        auto* image=messages::VerifiedImage(module);
        if(entry_)return image&&entry_==image+rva&&size_==size&&messages::Readable(entry_,size_)&&!memcmp(entry_,patch_,size_);
        if(!image||!bytes||!predicate||size<5||size>16||pop>255||!messages::Readable(image+rva,size)||memcmp(image+rva,bytes,size))return false;
        MEMORY_BASIC_INFORMATION region={};if(!VirtualQuery(image+rva,&region,sizeof(region))||!(region.Protect&(PAGE_EXECUTE_READ|PAGE_EXECUTE_READWRITE|PAGE_EXECUTE_WRITECOPY)))return false;
        HMODULE owner=nullptr;if(!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS|GET_MODULE_HANDLE_EX_FLAG_PIN,reinterpret_cast<LPCWSTR>(predicate),&owner))return false;
        auto* code=static_cast<unsigned char*>(VirtualAlloc(nullptr,128,MEM_COMMIT|MEM_RESERVE,PAGE_READWRITE));if(!code)return false;
        const unsigned char dispatch[]={0x9c,0x60,0x8b,0xec,0x81,0xec,0x10,2,0,0,0x83,0xe4,0xf0,
            0x0f,0xae,4,0x24,0x55,0xb8,0,0,0,0,0xff,0xd0,0x83,0xc4,4,0x84,0xc0,0x75,13};
        // The normal HUD pays no observer/FXSAVE cost. Preserve flags even
        // in this fast bypass; the disabled path never calls a predicate.
        size_t prefix=0;
        if(enabled) {
            const unsigned char bypass[]={0x9c,0x80,0x3d,0,0,0,0,0,0x75,6,0x9d,0xe9,0,0,0,0,0x9d};
            memcpy(code,bypass,sizeof(bypass));const auto flag=reinterpret_cast<std::uintptr_t>(enabled);memcpy(code+3,&flag,4);
            messages::Jump(code+11,code+96);prefix=sizeof(bypass);
        }
        auto* body=code+prefix;
        memcpy(body,dispatch,sizeof(dispatch));const auto callback=reinterpret_cast<std::uintptr_t>(predicate);memcpy(body+19,&callback,4);
        const unsigned char restore[]={0x0f,0xae,0x0c,0x24,0x8b,0xe5,0x61,0x9d};
        memcpy(body+32,restore,sizeof(restore));messages::Jump(body+40,code+96);
        memcpy(body+45,restore,sizeof(restore));body[53]=pop?0xc2:0xc3;body[54]=static_cast<unsigned char>(pop);body[55]=0;
        memcpy(code+96,bytes,size);messages::Jump(code+96+size,image+rva+size);
        DWORD old=0;if(!VirtualProtect(code,128,PAGE_EXECUTE_READ,&old)||!FlushInstructionCache(GetCurrentProcess(),code,128)){VirtualFree(code,0,MEM_RELEASE);return false;}
        memset(patch_,0x90,size);patch_[0]=0xe9;
        const auto delta=static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(code)-reinterpret_cast<std::uintptr_t>(image+rva+5));memcpy(patch_+1,&delta,4);
        if(!VirtualProtect(image+rva,size,PAGE_EXECUTE_READWRITE,&old)){VirtualFree(code,0,MEM_RELEASE);return false;}
        entry_=image+rva;code_=code;size_=size;memcpy(saved_,bytes,size);memcpy(entry_,patch_,size);
        const bool flushed=FlushInstructionCache(GetCurrentProcess(),entry_,size)!=FALSE;DWORD ignored=0;
        if(!VirtualProtect(entry_,size,old,&ignored)||!flushed){Remove();return false;}return true;
    }
    bool Remove() {
        if(!entry_)return true;if(!messages::Readable(entry_,size_)||memcmp(entry_,patch_,size_))return false;
        DWORD old=0;if(!VirtualProtect(entry_,size_,PAGE_EXECUTE_READWRITE,&old))return false;memcpy(entry_,saved_,size_);
        const bool flushed=FlushInstructionCache(GetCurrentProcess(),entry_,size_)!=FALSE;DWORD ignored=0;
        const bool protectedAgain=VirtualProtect(entry_,size_,old,&ignored)!=FALSE;
        VirtualFree(code_,0,MEM_RELEASE);entry_=code_=nullptr;size_=0;return flushed&&protectedAgain;
    }
};
inline constexpr DWORD ClockRva=0x2227e3,PoseRva=0x2be5ee,PaintRva=0x31e604;
inline constexpr unsigned char ClockBytes[]={0x55,0x8b,0xec,0x83,0xe4,0xf8};
inline constexpr unsigned char PoseBytes[]={0xc6,0x87,0xbc,5,0,0,1};
inline constexpr unsigned char PaintBytes[]={0x55,0x8b,0xec,0x56,0x8b,0xf1};
inline constexpr unsigned char DrawBytes[]={0x55,0x8b,0xec,0x83,0xe4,0xf0};
inline constexpr unsigned char MapBytes[]={0x55,0x8b,0xec,0x83,0xe4,0xf8};
} }
