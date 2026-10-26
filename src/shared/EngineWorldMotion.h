#pragma once
#include "EngineMessages.h"

namespace vrv { namespace physics {
// Public BZCC 2.0.185 StepWorld: after mission Update (world zero only), before
// the native per-world physics step. Keep the original CALL and every piece
// of its return state; LTCG callers have contracts beyond ordinary cdecl.
class WorldMotionHook {
public:
    using Callback=void (*)();
private:
    inline static WorldMotionHook* instance_=nullptr;
    unsigned char* entry_=nullptr;
    unsigned char* code_=nullptr;
    unsigned char saved_[5]={},patch_[5]={};
    Callback callback_=nullptr;
    static void __cdecl Dispatch() {if(instance_ && instance_->callback_) instance_->callback_();}
public:
    bool Active() const {return entry_ && callback_;}
    bool Install(HMODULE module,Callback callback) {
        using vrv::messages::Readable;
        static_assert(sizeof(void*)==4,"World motion requires x86");
        if(entry_) return callback_==callback && Readable(entry_,5) && !std::memcmp(entry_,patch_,5);
        if(!callback || (instance_ && instance_!=this)) return false;
        auto* image=reinterpret_cast<unsigned char*>(module);
        if(!Readable(image,4096)) return false;
        const auto* dos=reinterpret_cast<const IMAGE_DOS_HEADER*>(image);
        if(dos->e_magic!=IMAGE_DOS_SIGNATURE || dos->e_lfanew<64 || dos->e_lfanew>0x1000) return false;
        const auto* nt=reinterpret_cast<const IMAGE_NT_HEADERS32*>(image+dos->e_lfanew);
        if(!Readable(nt,sizeof(*nt)) || nt->Signature!=IMAGE_NT_SIGNATURE ||
           nt->FileHeader.Machine!=IMAGE_FILE_MACHINE_I386 || nt->FileHeader.TimeDateStamp!=vrv::messages::EngineTimestamp ||
           nt->OptionalHeader.Magic!=IMAGE_NT_OPTIONAL_HDR32_MAGIC || nt->OptionalHeader.SizeOfImage!=vrv::messages::EngineImageSize) return false;
        const unsigned char site[]={0xe8,0xef,0xc4,0x05,0x00,0x8d,0x4d,0xd0};
        if(!Readable(image+0x11b528,sizeof(site)) || std::memcmp(image+0x11b528,site,sizeof(site))) return false;
        MEMORY_BASIC_INFORMATION region={};
        if(!VirtualQuery(image+0x11b528,&region,sizeof(region)) ||
           !(region.Protect&(PAGE_EXECUTE_READ|PAGE_EXECUTE_READWRITE|PAGE_EXECUTE_WRITECOPY))) return false;
        HMODULE owner=nullptr;
        if(!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS|GET_MODULE_HANDLE_EX_FLAG_PIN,
            reinterpret_cast<LPCWSTR>(&Dispatch),&owner)) return false;
        auto* code=static_cast<unsigned char*>(VirtualAlloc(nullptr,80,MEM_RESERVE|MEM_COMMIT,PAGE_READWRITE));
        if(!code) return false;
        code[0]=0xe8;
        const auto original=static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(image+0x177a1c)-reinterpret_cast<std::uintptr_t>(code+5));
        std::memcpy(code+1,&original,4);
        const unsigned char observe[]={0x9c,0x60,0x8b,0xec,0x81,0xec,0x10,2,0,0,0x83,0xe4,0xf0,
            0x0f,0xae,4,0x24,0xb8,0,0,0,0,0xff,0xd0,0x0f,0xae,0x0c,0x24,0x8b,0xe5,0x61,0x9d};
        std::memcpy(code+5,observe,sizeof(observe));
        const auto address=reinterpret_cast<std::uintptr_t>(&Dispatch);std::memcpy(code+5+18,&address,4);
        vrv::messages::Jump(code+5+sizeof(observe),image+0x11b52d);
        DWORD old=0;
        if(!VirtualProtect(code,80,PAGE_EXECUTE_READ,&old) || !FlushInstructionCache(GetCurrentProcess(),code,80)) {
            VirtualFree(code,0,MEM_RELEASE);return false;
        }
        unsigned char patch[5];vrv::messages::Jump(patch,code);
        const auto relative=static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(code)-reinterpret_cast<std::uintptr_t>(image+0x11b52d));
        std::memcpy(patch+1,&relative,4);
        if(!VirtualProtect(image+0x11b528,5,PAGE_EXECUTE_READWRITE,&old)) {VirtualFree(code,0,MEM_RELEASE);return false;}
        entry_=image+0x11b528;code_=code;callback_=callback;instance_=this;
        std::memcpy(saved_,site,5);std::memcpy(patch_,patch,5);std::memcpy(entry_,patch_,5);
        DWORD ignored=0;
        const bool flushed=FlushInstructionCache(GetCurrentProcess(),entry_,5)!=FALSE;
        const bool restored=VirtualProtect(entry_,5,old,&ignored)!=FALSE;
        if(!flushed || !restored) {Remove();return false;}
        return true;
    }
    bool Remove() {
        callback_=nullptr;
        if(!entry_) return true;
        if(!vrv::messages::Readable(entry_,5) || std::memcmp(entry_,patch_,5)) return false;
        DWORD old=0;
        if(!VirtualProtect(entry_,5,PAGE_EXECUTE_READWRITE,&old)) return false;
        std::memcpy(entry_,saved_,5);
        const bool flushed=FlushInstructionCache(GetCurrentProcess(),entry_,5)!=FALSE;DWORD ignored=0;
        const bool restored=VirtualProtect(entry_,5,old,&ignored)!=FALSE;
        VirtualFree(code_,0,MEM_RELEASE);entry_=code_=nullptr;instance_=nullptr;
        return flushed && restored;
    }
};
inline WorldMotionHook nativeWorldMotion;
} }
