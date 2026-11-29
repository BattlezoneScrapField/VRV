#ifndef VRV_ENGINE_MESSAGES_H
#define VRV_ENGINE_MESSAGES_H

#pragma push_macro("RGB")
#undef RGB
#include <Windows.h>
#pragma pop_macro("RGB")
#include <cstdint>
#include <cstring>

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

inline unsigned char* TextAddress(HMODULE module)
{
    auto* image=VerifiedImage(module);
    if(!image) return nullptr;
    auto* entry=image+TextRva;
    if(!Readable(entry,TextExitOffset+sizeof(TextExit)) || std::memcmp(entry,TextEntry,sizeof(TextEntry)) ||
       std::memcmp(entry+TextExitOffset,TextExit,sizeof(TextExit))) return nullptr;
    MEMORY_BASIC_INFORMATION region={};
    VirtualQuery(entry,&region,sizeof(region));
    if(!(region.Protect&(PAGE_EXECUTE_READ|PAGE_EXECUTE_READWRITE|PAGE_EXECUTE_WRITECOPY))) return nullptr;
    return entry;
}

inline unsigned char* TriggerAddress(HMODULE module)
{
    auto* image=VerifiedImage(module);
    if(!image) return nullptr;
    auto* entry=image+TriggerRva;
    if(!Readable(entry,0x4c) || std::memcmp(entry,TriggerEntry,sizeof(TriggerEntry)) ||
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
template<bool Trigger> class PresentationFilter {
    static constexpr size_t EntrySize=Trigger?sizeof(TriggerEntry):sizeof(TextEntry);
    static const unsigned char* Original() {return Trigger?TriggerEntry:TextEntry;}
    unsigned char* entry_=nullptr;
    unsigned char* code_=nullptr;
    volatile LONG* enabled_=nullptr;
    unsigned char patch_[EntrySize]={};
public:
    void SetEnabled(bool enabled) {
        if(enabled_) InterlockedExchange(enabled_,enabled?1:0);
        if constexpr(Trigger) if(!enabled) ClearPending();
    }
    // Discard only unplayed Betty ring entries. Leave the current sound and
    // its completion callback alone, so ordinary radio/audio cannot be cut.
    bool ClearPending() {
        if constexpr(!Trigger) return false;
        if(!entry_ || !Readable(entry_,EntrySize) || std::memcmp(entry_,patch_,EntrySize)) return false;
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
        if(entry_) return std::memcmp(entry_,patch_,sizeof(patch_))==0;
        auto* entry=Trigger?TriggerAddress(module):TextAddress(module);
        if(!entry) return false;
        auto* code=static_cast<unsigned char*>(VirtualAlloc(nullptr,8192,MEM_RESERVE|MEM_COMMIT,PAGE_READWRITE));
        if(!code) return false;
        // A separate writable page owns the local presentation switch. Turning
        // text on/off never rewrites executable instructions during gameplay.
        auto* enabled=reinterpret_cast<volatile LONG*>(code+4096);
        *enabled=Trigger?1:0;
        const unsigned char select[]={0x83,0x3d,0,0,0,0,0,0x75,1,0xc3};
        std::memcpy(code,select,sizeof(select));
        const auto enabledAddress=reinterpret_cast<std::uintptr_t>(enabled);std::memcpy(code+2,&enabledAddress,4);
        std::memcpy(code+10,Original(),EntrySize);
        if constexpr(Trigger) {
            // The queue prologue is one relative CALL. Relocate its target;
            // copying the displacement would jump into unrelated memory.
            std::int32_t relative=0;std::memcpy(&relative,TriggerEntry+1,4);
            Jump(code+10,entry+5+relative);code[10]=0xe8;
        }
        Jump(code+10+EntrySize,entry+EntrySize);
        DWORD previous=0;
        if(!VirtualProtect(code,4096,PAGE_EXECUTE_READ,&previous) || !FlushInstructionCache(GetCurrentProcess(),code,64)) {
            VirtualFree(code,0,MEM_RELEASE); return false;
        }
        // Construct the relative jump at its actual execution address.
        unsigned char patch[EntrySize];
        std::memset(patch,0x90,sizeof(patch));
        const auto relative=static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(code)-
            reinterpret_cast<std::uintptr_t>(entry+5));
        patch[0]=0xe9; std::memcpy(patch+1,&relative,sizeof(relative));
        DWORD protection=0;
        if(!VirtualProtect(entry,sizeof(patch),PAGE_EXECUTE_READWRITE,&protection)) {
            VirtualFree(code,0,MEM_RELEASE); return false;
        }
        std::memcpy(entry,patch,sizeof(patch));
        const bool flushed=FlushInstructionCache(GetCurrentProcess(),entry,sizeof(patch))!=FALSE;
        DWORD ignored=0;
        const bool protectedAgain=VirtualProtect(entry,sizeof(patch),protection,&ignored)!=FALSE;
        entry_=entry; code_=code; enabled_=enabled;std::memcpy(patch_,patch,sizeof(patch));
        if(!flushed || !protectedAgain) { Remove(); return false; }
        return true;
    }
    bool Remove()
    {
        if(!entry_) return true;
        // Another mod may have chained this entry. Do not overwrite it or
        // free the DLL-independent code while that chain may still use it.
        if(!Readable(entry_,sizeof(patch_)) || std::memcmp(entry_,patch_,sizeof(patch_))) return false;
        DWORD protection=0;
        if(!VirtualProtect(entry_,EntrySize,PAGE_EXECUTE_READWRITE,&protection)) return false;
        std::memcpy(entry_,Original(),EntrySize);
        const bool flushed=FlushInstructionCache(GetCurrentProcess(),entry_,EntrySize)!=FALSE;
        DWORD ignored=0;
        const bool restored=VirtualProtect(entry_,EntrySize,protection,&ignored)!=FALSE;
        VirtualFree(code_,0,MEM_RELEASE);
        entry_=nullptr; code_=nullptr;enabled_=nullptr;
        return flushed && restored;
    }
};
using TextFilter=PresentationFilter<false>;
using TriggerFilter=PresentationFilter<true>;
} }
#endif
