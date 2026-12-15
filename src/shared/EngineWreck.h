#pragma once
#include "EngineMessages.h"
#include "NativePatch.h"

namespace vrv { namespace physics {
// Public BZCC 2.0.185: native death visuals test GameObjectClass+1776 at
// RVA167db2. Its ODF parser reads UseVehicleCrashOnDeath (CRC2c24a7a5) into
// that byte at RVA170b1b. Override this one decision for an owned custom
// wreck, without changing a shared prototype or skipping other death effects.
//
// T-1107 (docs/NATIVE_PATCH_AUDIT.md): the 7 site bytes are one
// nativepatch::PageTransaction. A refused flush or protection call stays owed
// and the next Remove or Install settles it; the protection found by the
// first unlock is the one given back (the T-1106 header took RWX for it after
// a refused restore and forgot the site). A site another writer changed is a
// Conflict: it is never written again and its trampoline stays.
// D4: the trampoline is built once per process and never freed (the DLL is
// pinned), so no thread can be left inside freed code. Decisions taken off
// the installing thread are counted for evidence.
class WreckCrashHook {
public:
    using Decision=bool (*)(int);
    using Site=vrv::nativepatch::PageTransaction<1,8>;
private:
    static constexpr DWORD EntryRva=0x153046,ResumeRva=0x15304d,PageRva=EntryRva&~DWORD(0xfff);
    inline static WreckCrashHook* instance_=nullptr;
    inline static constexpr unsigned char original_[7]={0x80,0xba,0xf5,0x16,0,0,0};
    Site site_{};
    unsigned char* image_=nullptr;   // the engine image the trampoline returns to
    unsigned char* code_=nullptr;    // the trampoline: built once, never freed
    Decision decision_=nullptr;
    DWORD mainThread_=0;
    volatile LONG calls_=0,offThread_=0;
    static bool __cdecl Suppress(unsigned char* actor) {
        WreckCrashHook* self=instance_;
        if(!self) return false;
        InterlockedIncrement(&self->calls_);
        if(GetCurrentThreadId()!=self->mainThread_) InterlockedIncrement(&self->offThread_);
        const Decision decision=self->decision_;
        return decision && vrv::messages::Readable(actor,0x2e4) && decision(*reinterpret_cast<const int*>(actor+0x2e0));
    }
    // Builds the trampoline for this engine image once. Freeing it here is
    // safe only because no site jumps to it yet.
    bool Trampoline(unsigned char* image) {
        if(code_) return image_==image;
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
        std::memcpy(code+40,original_,7);vrv::messages::Jump(code+47,image+ResumeRva);
        // CMP ESP,ESP produces the same flags as comparing the native zero
        // byte with zero; continue through the original locals setup and JE.
        const unsigned char suppressed[]={0x61,0x9d,0x39,0xe4};
        std::memcpy(code+52,suppressed,sizeof(suppressed));vrv::messages::Jump(code+56,image+ResumeRva);
        DWORD old=0;
        if(!VirtualProtect(code,80,PAGE_EXECUTE_READ,&old) || !FlushInstructionCache(GetCurrentProcess(),code,80)) {
            VirtualFree(code,0,MEM_RELEASE);return false;
        }
        code_=code;image_=image;
        return true;
    }
public:
    WreckCrashHook()=default;
    WreckCrashHook(const WreckCrashHook&)=delete;
    WreckCrashHook& operator=(const WreckCrashHook&)=delete;
    bool Install(HMODULE module,Decision decision) {
        using vrv::messages::Readable;
        static_assert(sizeof(void*)==4,"Native wreck crash hook requires x86");
        auto* image=reinterpret_cast<unsigned char*>(module);
        if(!decision || (instance_ && instance_!=this)) return false;
        vrv::nativepatch::LivePage io;
        if(site_.Applied()) {
            // A verified hook left in place (a removal without write access)
            // is armed again without writing.
            site_.Recover(io);
            if(site_.Applied() && !site_.Owes()) {
                if(image!=image_ || (decision_ && decision_!=decision)) return false;
                mainThread_=GetCurrentThreadId();decision_=decision;
                return true;
            }
        }
        // Settles what an earlier failure still owes; a Conflict stays.
        if(!Remove()) return false;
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
           !Readable(image+EntryRva,7) || std::memcmp(image+EntryRva,original_,7)) return false;
        MEMORY_BASIC_INFORMATION region={};
        if(!VirtualQuery(image+EntryRva,&region,sizeof(region)) ||
           !(region.Protect&(PAGE_EXECUTE_READ|PAGE_EXECUTE_READWRITE|PAGE_EXECUTE_WRITECOPY))) return false;
        if(!Trampoline(image)) return false;
        unsigned char patch[7]={0xe9,0,0,0,0,0x90,0x90};
        // The jump displacement must be calculated at its engine address.
        const auto relative=static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(code_)-
            reinterpret_cast<std::uintptr_t>(image+EntryRva+5));std::memcpy(patch+1,&relative,4);
        site_.Clear();
        if(!site_.AddKnown(image+PageRva,EntryRva-PageRva,original_,patch,7)) return false;
        instance_=this;mainThread_=GetCurrentThreadId();decision_=decision;
        if(site_.Apply(io)) return true;
        decision_=nullptr;
        return false;
    }
    // True once the site holds its stock bytes and nothing is owed. A failure
    // keeps the site (and its debts) for the next Remove or Install; the
    // callback is off either way.
    bool Remove() {
        decision_=nullptr;
        if(site_.Idle()) return true;
        vrv::nativepatch::LivePage io;
        return site_.Revert(io) && site_.Idle();
    }
    // The site holds the hook, or something is still owed or in conflict.
    bool Active() const {return !site_.Idle();}
    vrv::nativepatch::State Current() const {return site_.Current();}
    const Site& Transaction() const {return site_;}
    long Calls() const {return calls_;}
    long OffThreadCalls() const {return offThread_;}
};
inline WreckCrashHook nativeWreckCrash;
} }
