#pragma once
#include "EngineMessages.h"

namespace vrv { namespace physics {
// Public BZCC 2.0.185: native death visuals test GameObjectClass+1776 at
// RVA167db2. Its ODF parser reads UseVehicleCrashOnDeath (CRC2c24a7a5) into
// that byte at RVA170b1b. Override this one decision for an owned custom
// wreck, without changing a shared prototype or skipping other death effects.
class WreckCrashHook {
public:
    using Decision=bool (*)(int);
private:
    inline static WreckCrashHook* instance_=nullptr;
    inline static constexpr unsigned char original_[7]={0x80,0xba,0xf5,0x16,0,0,0};
    unsigned char* entry_=nullptr;
    unsigned char* code_=nullptr;
    unsigned char patch_[7]={};
    Decision decision_=nullptr;
    static bool __cdecl Suppress(unsigned char* actor) {
        return instance_ && instance_->decision_ && vrv::messages::Readable(actor,0x2e4) &&
            instance_->decision_(*reinterpret_cast<const int*>(actor+0x2e0));
    }
public:
    WreckCrashHook()=default;
    WreckCrashHook(const WreckCrashHook&)=delete;
    WreckCrashHook& operator=(const WreckCrashHook&)=delete;
    bool Install(HMODULE module,Decision decision) {
        using vrv::messages::Readable;
        static_assert(sizeof(void*)==4,"Native wreck crash hook requires x86");
        if(entry_) return decision_==decision && Readable(entry_,7) && !std::memcmp(entry_,patch_,7);
        if(!decision || (instance_ && instance_!=this)) return false;
        auto* image=reinterpret_cast<unsigned char*>(module);
        if(!Readable(image,sizeof(IMAGE_DOS_HEADER))) return false;
        const auto* dos=reinterpret_cast<const IMAGE_DOS_HEADER*>(image);
        if(dos->e_magic!=IMAGE_DOS_SIGNATURE || dos->e_lfanew<64 || dos->e_lfanew>0x1000) return false;
        const auto* nt=reinterpret_cast<const IMAGE_NT_HEADERS32*>(image+dos->e_lfanew);
        if(!Readable(nt,sizeof(*nt)) || nt->Signature!=IMAGE_NT_SIGNATURE ||
           nt->FileHeader.Machine!=IMAGE_FILE_MACHINE_I386 || nt->FileHeader.TimeDateStamp!=vrv::messages::EngineTimestamp ||
           nt->OptionalHeader.Magic!=IMAGE_NT_OPTIONAL_HDR32_MAGIC ||
           nt->OptionalHeader.SizeOfImage!=vrv::messages::EngineImageSize) return false;
        const unsigned char parser[]={0x8d,0x87,0xf5,0x16,0,0,0x50,0x68,0xa5,0xa7,0x24,0x2c};
        if(!Readable(image+0x15b801,sizeof(parser)) || std::memcmp(image+0x15b801,parser,sizeof(parser)) ||
           !Readable(image+0x153046,7) || std::memcmp(image+0x153046,original_,7)) return false;
        MEMORY_BASIC_INFORMATION region={};
        if(!VirtualQuery(image+0x153046,&region,sizeof(region)) ||
           !(region.Protect&(PAGE_EXECUTE_READ|PAGE_EXECUTE_READWRITE|PAGE_EXECUTE_WRITECOPY))) return false;
        HMODULE owner=nullptr;
        if(!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS|GET_MODULE_HANDLE_EX_FLAG_PIN,
            reinterpret_cast<LPCWSTR>(&Suppress),&owner)) return false;
        auto* code=static_cast<unsigned char*>(VirtualAlloc(nullptr,80,MEM_RESERVE|MEM_COMMIT,PAGE_READWRITE));
        if(!code) return false;
        // Save flags/all GPRs, then an aligned FXSAVE area: a callback inserted
        // inside a function must also preserve live x87, XMM and MXCSR state.
        const unsigned char prefix[]={0x9c,0x60,0x8b,0xec,0x81,0xec,0x10,2,0,0,0x83,0xe4,0xf0,
            0x0f,0xae,4,0x24,0x56,0xb8,0,0,0,0,0xff,0xd0,0x83,0xc4,4,
            0x0f,0xae,0x0c,0x24,0x8b,0xe5,0x84,0xc0,0x75,0x0e,0x61,0x9d};
        std::memcpy(code,prefix,sizeof(prefix));
        const auto callback=reinterpret_cast<std::uintptr_t>(&Suppress);std::memcpy(code+19,&callback,4);
        std::memcpy(code+40,original_,7);vrv::messages::Jump(code+47,image+0x15304d);
        // CMP ESP,ESP produces the same flags as comparing the native zero
        // byte with zero; continue through the original locals setup and JE.
        const unsigned char suppressed[]={0x61,0x9d,0x39,0xe4};
        std::memcpy(code+52,suppressed,sizeof(suppressed));vrv::messages::Jump(code+56,image+0x15304d);
        DWORD old=0;
        if(!VirtualProtect(code,80,PAGE_EXECUTE_READ,&old) || !FlushInstructionCache(GetCurrentProcess(),code,80)) {
            VirtualFree(code,0,MEM_RELEASE);return false;
        }
        unsigned char patch[7]={0xe9,0,0,0,0,0x90,0x90};
        // The jump displacement must be calculated at its engine address.
        const auto relative=static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(code)-
            reinterpret_cast<std::uintptr_t>(image+0x153046+5));std::memcpy(patch+1,&relative,4);
        if(!VirtualProtect(image+0x153046,7,PAGE_EXECUTE_READWRITE,&old)) {VirtualFree(code,0,MEM_RELEASE);return false;}
        instance_=this;decision_=decision;entry_=image+0x153046;code_=code;std::memcpy(patch_,patch,7);
        std::memcpy(entry_,patch_,7);DWORD ignored=0;
        const bool flushed=FlushInstructionCache(GetCurrentProcess(),entry_,7)!=FALSE;
        const bool restored=VirtualProtect(entry_,7,old,&ignored)!=FALSE;
        if(!flushed || !restored) {Remove();return false;}
        return true;
    }
    bool Remove() {
        decision_=nullptr;
        if(!entry_) return true;
        if(!vrv::messages::Readable(entry_,7) || std::memcmp(entry_,patch_,7)) return false;
        DWORD old=0;
        if(!VirtualProtect(entry_,7,PAGE_EXECUTE_READWRITE,&old)) return false;
        std::memcpy(entry_,original_,7);
        const bool flushed=FlushInstructionCache(GetCurrentProcess(),entry_,7)!=FALSE;DWORD ignored=0;
        const bool restored=VirtualProtect(entry_,7,old,&ignored)!=FALSE;
        VirtualFree(code_,0,MEM_RELEASE);entry_=code_=nullptr;instance_=nullptr;
        return flushed && restored;
    }
};
inline WreckCrashHook nativeWreckCrash;
} }
