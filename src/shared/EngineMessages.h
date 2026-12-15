#ifndef VRV_ENGINE_MESSAGES_H
#define VRV_ENGINE_MESSAGES_H

#pragma push_macro("RGB")
#undef RGB
#include <Windows.h>
#pragma pop_macro("RGB")
#include <cstdint>
#include <cstring>
#include "NativePatch.h"

namespace vrv { namespace messages {
// Public BZCC 2.0.185, x86. Addresses are RVAs: Steam/ASLR changes the base.
// The live image, rather than Steam's encrypted on-disk .text, owns these
// signatures. This function formats Betty HUD/chat text; the sound queue is
// a separate function. No simulation state or ammunition is touched here.
constexpr DWORD EngineTimestamp=0x5cd3ca32;
constexpr DWORD EngineImageSize=0x0a997000;
constexpr DWORD TextRva=0x00197183;
constexpr unsigned char TextEntry[]={0x55,0x8b,0xec,0x81,0xec,0x9c,0,0,0};
constexpr DWORD TextExitOffset=0xf4;
constexpr unsigned char TextExit[]={0x8b,0x4d,0xfc,0x5f,0x5e,0x33,0xcd,0x5b,0xe8,0xc8,0xbb,0xed,0xff,0xc9,0xc3};
// Dedicated Betty WAV event queue, traced independently of the text formatter.
// Its slots point only to abetty*.wav templates; unit acknowledgements and
// mission AudioMessage calls do not pass through this boundary.
constexpr DWORD TriggerRva=0x00197286;
constexpr unsigned char TriggerEntry[]={0xe8,0xa2,0x3c,0x08,0x00};
constexpr unsigned char TriggerCheck[]={0x83,0xf8,0x05,0x75,0x41};
constexpr DWORD QueueHeadRva=0x0048e3d8,QueueTailRva=0x0048e3ac;
constexpr DWORD QueueBeginRva=0x0048ec40,QueueEndRva=0x0048ed40;

inline bool Readable(const void* address,size_t bytes)
{
    MEMORY_BASIC_INFORMATION region={};
    if(!VirtualQuery(address,&region,sizeof(region)) || region.State!=MEM_COMMIT ||
       (region.Protect&(PAGE_GUARD|PAGE_NOACCESS)) || !(region.Protect&
       (PAGE_READONLY|PAGE_READWRITE|PAGE_WRITECOPY|PAGE_EXECUTE_READ|PAGE_EXECUTE_READWRITE|PAGE_EXECUTE_WRITECOPY))) return false;
    const auto offset=reinterpret_cast<std::uintptr_t>(address)-reinterpret_cast<std::uintptr_t>(region.BaseAddress);
    return offset<=region.RegionSize && bytes<=region.RegionSize-offset;
}

inline unsigned char* VerifiedImage(HMODULE module)
{
    auto* image=reinterpret_cast<unsigned char*>(module);
    if(!image) return nullptr;
    static HMODULE cachedLive=nullptr;
    if(module==cachedLive) return image;
    if(!Readable(image,sizeof(IMAGE_DOS_HEADER))) return nullptr;
    const auto* dos=reinterpret_cast<const IMAGE_DOS_HEADER*>(image);
    if(dos->e_magic!=IMAGE_DOS_SIGNATURE || dos->e_lfanew<static_cast<LONG>(sizeof(IMAGE_DOS_HEADER)) || dos->e_lfanew>0x1000) return nullptr;
    const auto* nt=reinterpret_cast<const IMAGE_NT_HEADERS32*>(image+dos->e_lfanew);
    if(!Readable(nt,sizeof(*nt)) || nt->Signature!=IMAGE_NT_SIGNATURE ||
       nt->FileHeader.Machine!=IMAGE_FILE_MACHINE_I386 || nt->FileHeader.TimeDateStamp!=EngineTimestamp ||
       nt->OptionalHeader.Magic!=IMAGE_NT_OPTIONAL_HDR32_MAGIC || nt->OptionalHeader.SizeOfImage!=EngineImageSize) return nullptr;
    if(module==GetModuleHandleW(nullptr)) cachedLive=module;
    return image;
}

inline unsigned char* TextAddress(HMODULE module,bool allowPatched=false)
{
    auto* image=VerifiedImage(module);
    if(!image) return nullptr;
    auto* entry=image+TextRva;
    if(!Readable(entry,TextExitOffset+sizeof(TextExit)) ||
       (!allowPatched && std::memcmp(entry,TextEntry,sizeof(TextEntry))) ||
       std::memcmp(entry+TextExitOffset,TextExit,sizeof(TextExit))) return nullptr;
    MEMORY_BASIC_INFORMATION region={};
    VirtualQuery(entry,&region,sizeof(region));
    if(!(region.Protect&(PAGE_EXECUTE_READ|PAGE_EXECUTE_READWRITE|PAGE_EXECUTE_WRITECOPY))) return nullptr;
    return entry;
}

inline unsigned char* TriggerAddress(HMODULE module,bool allowPatched=false)
{
    auto* image=VerifiedImage(module);
    if(!image) return nullptr;
    auto* entry=image+TriggerRva;
    if(!Readable(entry,0x4c) ||
       (!allowPatched && std::memcmp(entry,TriggerEntry,sizeof(TriggerEntry))) ||
       std::memcmp(entry+5,TriggerCheck,sizeof(TriggerCheck)) || entry[0x4b]!=0xc3) return nullptr;
    MEMORY_BASIC_INFORMATION region={};
    VirtualQuery(entry,&region,sizeof(region));
    if(!(region.Protect&(PAGE_EXECUTE_READ|PAGE_EXECUTE_READWRITE|PAGE_EXECUTE_WRITECOPY))) return nullptr;
    return entry;
}

inline void Jump(unsigned char* instruction,const void* destination)
{
    instruction[0]=0xe9;
    const auto relative=static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(destination)-
        reinterpret_cast<std::uintptr_t>(instruction+5));
    std::memcpy(instruction+1,&relative,sizeof(relative));
}

// Called only at the engine's serialized mission boundaries, before gameplay
// and after PostRun. Text has a complete non-relative prologue; the Betty
// trigger's relative CALL is rebuilt at its trampoline address. Neither
// trampoline contains pointers into the DLL.
// T-1108 (docs/NATIVE_PATCH_AUDIT.md): each filter entry is owned by one
// nativepatch::PageTransaction, with one permanent trampoline + state page
// pinned to the DLL so off-thread or post-removal calls remain safe.
template<bool Trigger> class PresentationFilter {
    static constexpr DWORD EntryRva=Trigger?TriggerRva:TextRva;
    static constexpr size_t EntrySize=Trigger?sizeof(TriggerEntry):sizeof(TextEntry);
    static const unsigned char* Original() {return Trigger?TriggerEntry:TextEntry;}
    struct SharedState {
        volatile LONG enabled;
        volatile LONG active;
        volatile LONG calls;
        volatile LONG offThread;
        DWORD mainThread;
    };
    static void __stdcall ObserveCall(SharedState* state) {
        if(!state || !state->active) return;
        InterlockedIncrement(&state->calls);
        if(GetCurrentThreadId()!=state->mainThread) InterlockedIncrement(&state->offThread);
    }
public:
    using Site=vrv::nativepatch::PageTransaction<1,EntrySize>;
private:
    Site site_{};
    unsigned char* entry_=nullptr;
    unsigned char* code_=nullptr;
    SharedState* state_=nullptr;
    bool installed_=false;

    bool BuildTrampoline(unsigned char* entry) {
        if(code_) return entry==entry_;
        HMODULE owner=nullptr;
        if(!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS|GET_MODULE_HANDLE_EX_FLAG_PIN,
            reinterpret_cast<LPCWSTR>(&ObserveCall),&owner)) return false;
        auto* code=static_cast<unsigned char*>(VirtualAlloc(nullptr,8192,MEM_RESERVE|MEM_COMMIT,PAGE_READWRITE));
        if(!code) return false;
        // A separate writable page owns the local presentation switch and D4
        // counters. Turning text/triggers on/off never rewrites executable code.
        auto* state=reinterpret_cast<SharedState*>(code+4096);
        state->enabled=Trigger?1:0;
        state->active=0;
        state->calls=0;
        state->offThread=0;
        state->mainThread=GetCurrentThreadId();
        // Preserve flags + all GPRs across the counter helper before select/prologue.
        const unsigned char observe[]={
            0x9c,0x60,0x68,0,0,0,0,0xb8,0,0,0,0,0xff,0xd0,0x61,0x9d
        };
        std::memcpy(code,observe,sizeof(observe));
        const auto stateAddress=reinterpret_cast<std::uintptr_t>(state);
        const auto observeAddress=reinterpret_cast<std::uintptr_t>(&ObserveCall);
        std::memcpy(code+3,&stateAddress,4);
        std::memcpy(code+8,&observeAddress,4);
        const unsigned char select[]={0x83,0x3d,0,0,0,0,0,0x75,1,0xc3};
        std::memcpy(code+sizeof(observe),select,sizeof(select));
        const auto enabledAddress=reinterpret_cast<std::uintptr_t>(&state->enabled);
        std::memcpy(code+sizeof(observe)+2,&enabledAddress,4);
        constexpr size_t prologue=sizeof(observe)+sizeof(select);
        std::memcpy(code+prologue,Original(),EntrySize);
        if constexpr(Trigger) {
            // The queue prologue is one relative CALL. Relocate its target;
            // copying the displacement would jump into unrelated memory.
            std::int32_t relative=0;std::memcpy(&relative,TriggerEntry+1,4);
            Jump(code+prologue,entry+5+relative);code[prologue]=0xe8;
        }
        Jump(code+prologue+EntrySize,entry+EntrySize);
        DWORD previous=0;
        if(!VirtualProtect(code,4096,PAGE_EXECUTE_READ,&previous) ||
           !FlushInstructionCache(GetCurrentProcess(),code,128)) {
            VirtualFree(code,0,MEM_RELEASE);
            return false;
        }
        entry_=entry;
        code_=code;
        state_=state;
        return true;
    }
public:
    bool Active() const {return installed_ && site_.Applied() && site_.Matches(true);}
    vrv::nativepatch::State Current() const {return site_.Current();}
    const Site& Transaction() const {return site_;}
    long Calls() const {return state_?state_->calls:0;}
    long OffThreadCalls() const {return state_?state_->offThread:0;}
    void SetEnabled(bool enabled) {
        if(!Active() || !state_) return;
        InterlockedExchange(&state_->enabled,enabled?1:0);
        if constexpr(Trigger) if(!enabled) ClearPending();
    }
    // Discard only unplayed Betty ring entries. Leave the current sound and
    // its completion callback alone, so ordinary radio/audio cannot be cut.
    bool ClearPending() {
        if constexpr(!Trigger) return false;
        if(!Active() || !entry_ || !Readable(entry_,EntrySize)) return false;
        auto* image=entry_-TriggerRva;
        auto* head=reinterpret_cast<volatile LONG*>(image+QueueHeadRva);
        auto* tail=reinterpret_cast<volatile LONG*>(image+QueueTailRva);
        if(!Readable(const_cast<const LONG*>(head),sizeof(LONG)) ||
           !Readable(const_cast<const LONG*>(tail),sizeof(LONG))) return false;
        MEMORY_BASIC_INFORMATION region={};
        VirtualQuery(const_cast<const LONG*>(head),&region,sizeof(region));
        if(!(region.Protect&(PAGE_READWRITE|PAGE_WRITECOPY|PAGE_EXECUTE_READWRITE|PAGE_EXECUTE_WRITECOPY))) return false;
        const auto first=reinterpret_cast<std::uintptr_t>(image+QueueBeginRva),last=reinterpret_cast<std::uintptr_t>(image+QueueEndRva);
        const auto h=static_cast<std::uint32_t>(*head),t=static_cast<std::uint32_t>(*tail);
        if(h<first || h>=last || t<first || t>=last || (h-first)%4 || (t-first)%4) return false;
        InterlockedExchange(head,static_cast<LONG>(t));
        return true;
    }
    PresentationFilter()=default;
    PresentationFilter(const PresentationFilter&)=delete;
    PresentationFilter& operator=(const PresentationFilter&)=delete;
    ~PresentationFilter() { Remove(); }
    bool Install(HMODULE module)
    {
        static_assert(sizeof(void*)==4,"Betty text filter requires x86");
        static_assert((EntryRva&0xfffU)+EntrySize<=0x1000U,"Betty filter crosses page boundary");
        vrv::nativepatch::LivePage io;
        if(site_.Applied()) {
            // Reclaim a filter whose jump stayed in place after a removal without write access.
            auto* candidate=Trigger?TriggerAddress(module,true):TextAddress(module,true);
            site_.Recover(io);
            if(site_.Applied() && !site_.Owes() && candidate && candidate==entry_) {
                if(!installed_) {
                    InterlockedExchange(&state_->enabled,Trigger?1:0);
                    state_->mainThread=GetCurrentThreadId();
                    InterlockedExchange(&state_->active,1);
                    installed_=true;
                }
                return true;
            }
            if(!candidate || candidate!=entry_) return false;
        }
        if(!Remove()) return false;
        auto* entry=Trigger?TriggerAddress(module):TextAddress(module);
        if(!entry) return false;
        if(!BuildTrampoline(entry)) return false;
        unsigned char patch[EntrySize];
        std::memset(patch,0x90,sizeof(patch));
        const auto relative=static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(code_)-
            reinterpret_cast<std::uintptr_t>(entry+5));
        patch[0]=0xe9;std::memcpy(patch+1,&relative,sizeof(relative));
        const DWORD pageRva=EntryRva&~DWORD(0xfff);
        unsigned char* page=(entry-EntryRva)+pageRva;
        const size_t offset=EntryRva-pageRva;
        site_.Clear();
        if(!site_.AddKnown(page,offset,Original(),patch,EntrySize)) return false;
        InterlockedExchange(&state_->enabled,Trigger?1:0);
        state_->mainThread=GetCurrentThreadId();
        InterlockedExchange(&state_->active,1);
        if(!site_.Apply(io)) {
            InterlockedExchange(&state_->active,0);
            InterlockedExchange(&state_->enabled,1);
            return false;
        }
        installed_=true;
        return true;
    }
    bool Remove()
    {
        // Mark pass-through and inert before reverting so even a failed unlock
        // leaves the engine running the original prologue unmodified.
        installed_=false;
        if(state_) {
            InterlockedExchange(&state_->active,0);
            InterlockedExchange(&state_->enabled,1);
        }
        if(site_.Idle()) return true;
        vrv::nativepatch::LivePage io;
        return site_.Revert(io) && site_.Idle();
    }
};
using TextFilter=PresentationFilter<false>;
using TriggerFilter=PresentationFilter<true>;
} }
#endif
