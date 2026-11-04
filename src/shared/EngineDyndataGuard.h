#pragma once
#include "EngineMessages.h"
#include <cstdio>
#include <cwchar>
#include <new>

namespace vrv { namespace dyndata {
// Public185 ICControl::~ICControl (call at RVA 31dd75) deletes the variable
// "iface.dyndata.<this>" through VarSys::DeleteItem, which finds it by the
// 32-bit key alone (case-folded CRC-32, no name compare). When a control's
// heap address gives the key of another variable, that variable is deleted
// instead; a NODELETE one aborts the game with "trying to destroy a NODELETE
// variable" (T-528, T-640: network.session.ivar147/164, svar75/117/157).
// The guard deletes only the control's own item: same name (full or leaf) and
// not NODELETE. Anything else is left alone and noted in VRV.log.
constexpr DWORD CallSiteRva=0x31dd6c;   // push ebx; mov ecx,esi; call name; push eax; call DeleteItem; pop ecx
constexpr DWORD CallRva=0x31dd75;
constexpr DWORD DeleteRva=0x333574;     // bool __cdecl VarSys::DeleteItem(const char*)
constexpr DWORD FindRva=0x3335b6;       // VarItem* (ECX = name)
constexpr DWORD NoDeleteTestRva=0x333b17; // ~VarItem: test dword [esi+0x18],0x8000
constexpr DWORD NameReadRva=0x333b95;   // lea eax,[esi+0x20] (std::string name)
constexpr DWORD NameDataRva=0x333bc3;   // cmp [eax+0x14],0x10; jb; mov eax,[eax]
constexpr DWORD NoDeleteFlag=0x8000;
inline constexpr char Marker[8]={'V','R','V','D','Y','N','D','1'};

// Shared by every VRV module that finds the call already guarded: the first
// module's thunk page carries a pointer to these counters after its marker.
struct Stats {
    volatile LONG deleted=0,kept=0,keptNoDelete=0;
    DWORD lastKey=0;
    char lastItem[64]={},lastControl[32]={};
    wchar_t log[520]={};
};

enum class Verdict {None,Own,Foreign,NoDelete};

inline bool SameText(const char* a,size_t size,const char* b) {
    for(size_t i=0;i<size;++i) {
        char x=a[i],y=b[i];
        if(!y) return false;
        if(x>='A'&&x<='Z') x=static_cast<char>(x-'A'+'a');
        if(y>='A'&&y<='Z') y=static_cast<char>(y-'A'+'a');
        if(x!=y) return false;
    }
    return b[size]==0;
}
// The item the engine found for `name`: its own (full name or the leaf after
// the last '.'), another variable, or a NODELETE one. An unreadable name keeps
// the stock behaviour unless the item is NODELETE.
inline Verdict Judge(const unsigned char* item,const char* name) {
    if(!item) return Verdict::None;
    if(!messages::Readable(item,0x40)) return Verdict::Own;
    DWORD flags=0;std::memcpy(&flags,item+0x18,4);
    if(flags&NoDeleteFlag) return Verdict::NoDelete;
    std::uint32_t size=0,capacity=0;std::memcpy(&size,item+0x30,4);std::memcpy(&capacity,item+0x34,4);
    if(size>capacity || size>=256 || capacity<15) return Verdict::Own;
    const char* text=reinterpret_cast<const char*>(item+0x20);
    if(capacity>=16) std::memcpy(&text,item+0x20,sizeof(text));
    if(!messages::Readable(text,size)) return Verdict::Own;
    const char* leaf=std::strrchr(name,'.');
    if(SameText(text,size,name) || (leaf && SameText(text,size,leaf+1))) return Verdict::Own;
    return Verdict::Foreign;
}
inline void CopyText(char* out,size_t capacity,const char* text,size_t size) {
    if(size>=capacity) size=capacity-1;
    std::memcpy(out,text,size);out[size]=0;
}

class Guard {
    using Find=unsigned char* (__fastcall*)(const char*);
    using Delete=bool (__cdecl*)(const char*);
    inline static unsigned char* image_=nullptr;
    inline static Stats* stats_=nullptr;
    unsigned char* thunk_=nullptr;
    unsigned char* call_=nullptr;
    unsigned char original_[5]={},patch_[5]={};
    bool owner_=false;

    static void Note(const unsigned char* item,const char* name,bool noDelete) {
        Stats* s=stats_;if(!s) return;
        InterlockedIncrement(&s->kept);if(noDelete) InterlockedIncrement(&s->keptNoDelete);
        std::memcpy(&s->lastKey,item+0x3c,4);
        std::uint32_t size=0,capacity=0;std::memcpy(&size,item+0x30,4);std::memcpy(&capacity,item+0x34,4);
        const char* text=reinterpret_cast<const char*>(item+0x20);
        if(capacity>=16) std::memcpy(&text,item+0x20,sizeof(text));
        if(size<=capacity && size<256 && messages::Readable(text,size)) CopyText(s->lastItem,sizeof(s->lastItem),text,size);
        else CopyText(s->lastItem,sizeof(s->lastItem),"?",1);
        const char* leaf=std::strrchr(name,'.');
        CopyText(s->lastControl,sizeof(s->lastControl),leaf?leaf+1:name,std::strlen(leaf?leaf+1:name));
        if(!s->log[0]) return;
        // Plain Win32 append: this runs inside engine teardown, where the
        // mission API and the C runtime log may already be gone.
        char line[256];
        const int length=sprintf_s(line,"Dyndata guard: kept %s variable '%s' (key 0x%08lX); control %s would have deleted it\r\n",
            noDelete?"NODELETE":"unrelated",s->lastItem,static_cast<unsigned long>(s->lastKey),s->lastControl);
        if(length<=0) return;
        const HANDLE file=CreateFileW(s->log,FILE_APPEND_DATA,FILE_SHARE_READ|FILE_SHARE_WRITE|FILE_SHARE_DELETE,nullptr,OPEN_ALWAYS,FILE_ATTRIBUTE_NORMAL,nullptr);
        if(file==INVALID_HANDLE_VALUE) return;
        DWORD written=0;WriteFile(file,line,static_cast<DWORD>(length),&written,nullptr);CloseHandle(file);
    }
    static bool __cdecl Destroy(const char* name) {
        unsigned char* image=image_;
        if(!image || !name) return false;
        const unsigned char* item=reinterpret_cast<Find>(image+FindRva)(name);
        const Verdict verdict=Judge(item,name);
        if(verdict==Verdict::None) return false;
        if(verdict!=Verdict::Own) {Note(item,name,verdict==Verdict::NoDelete);return false;}
        if(stats_) InterlockedIncrement(&stats_->deleted);
        return reinterpret_cast<Delete>(image+DeleteRva)(name);
    }
    static unsigned char* Target(unsigned char* call) {
        std::int32_t relative=0;std::memcpy(&relative,call+1,4);
        return call+5+relative;
    }
    // A thunk page made by another VRV module (or by this one earlier).
    static Stats* SharedStats(unsigned char* target) {
        if(!messages::Readable(target-16,16) || std::memcmp(target-16,Marker,sizeof(Marker))) return nullptr;
        Stats* stats=nullptr;std::memcpy(&stats,target-8,sizeof(stats));
        return messages::Readable(stats,sizeof(Stats))?stats:nullptr;
    }
public:
    // False: other engine, changed bytes or a foreign patch. True: this module
    // patched the call, or another VRV module's guard already owns it.
    bool Install(HMODULE module,const wchar_t* logPath=nullptr) {
        using messages::Readable;
        static_assert(sizeof(void*)==4,"Dyndata guard requires public185 x86");
        auto* image=messages::VerifiedImage(module);if(!image) return false;
        struct Check {DWORD rva;int size;unsigned char bytes[28];};
        const Check checks[]={
            {CallSiteRva,9,{0x53,0x8b,0xce,0xe8,0x3c,0,0,0,0x50}},
            {CallRva+5,1,{0x59}},
            {DeleteRva,28,{0x55,0x8b,0xec,0x8b,0x4d,0x08,0xe8,0x37,0,0,0,0x85,0xc0,0x74,0x0d,0x8b,0x48,0x40,0x50,0xe8,0xbe,0x54,0,0,0xb0,0x01,0x5d,0xc3}},
            {FindRva,18,{0x6a,0,0x51,0xe8,0xc3,0xa7,0xff,0xff,0x50,0xe8,0x86,0xfe,0xff,0xff,0x83,0xc4,0x0c,0xc3}},
            {NoDeleteTestRva,7,{0xf7,0x46,0x18,0,0x80,0,0}},
            {NameReadRva,3,{0x8d,0x46,0x20}},
            {NameDataRva,8,{0x83,0x78,0x14,0x10,0x72,0x02,0x8b,0x00}}
        };
        for(const auto& check:checks) if(!Readable(image+check.rva,check.size) ||
            std::memcmp(image+check.rva,check.bytes,check.size)) return false;
        auto* call=image+CallRva;
        if(!Readable(call,5) || call[0]!=0xe8) return false;
        unsigned char* target=Target(call);
        if(target!=image+DeleteRva) {
            Stats* shared=SharedStats(target);if(!shared) return false;
            stats_=shared;image_=image;
            if(logPath && *logPath) wcsncpy_s(shared->log,logPath,_TRUNCATE);
            return true;
        }
        HMODULE pinned=nullptr;
        if(!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS|GET_MODULE_HANDLE_EX_FLAG_PIN,
            reinterpret_cast<LPCWSTR>(&Destroy),&pinned)) return false;
        auto* stats=static_cast<Stats*>(VirtualAlloc(nullptr,sizeof(Stats),MEM_COMMIT|MEM_RESERVE,PAGE_READWRITE));
        auto* thunk=static_cast<unsigned char*>(VirtualAlloc(nullptr,32,MEM_COMMIT|MEM_RESERVE,PAGE_READWRITE));
        if(!stats || !thunk) {if(stats) VirtualFree(stats,0,MEM_RELEASE);if(thunk) VirtualFree(thunk,0,MEM_RELEASE);return false;}
        new(stats) Stats();
        if(logPath && *logPath) wcsncpy_s(stats->log,logPath,_TRUNCATE);
        std::memset(thunk,0xcc,32);std::memcpy(thunk,Marker,sizeof(Marker));std::memcpy(thunk+8,&stats,sizeof(stats));
        messages::Jump(thunk+16,reinterpret_cast<const void*>(&Destroy));
        DWORD old=0;
        if(!VirtualProtect(thunk,32,PAGE_EXECUTE_READ,&old) || !FlushInstructionCache(GetCurrentProcess(),thunk,32)) {
            VirtualFree(stats,0,MEM_RELEASE);VirtualFree(thunk,0,MEM_RELEASE);return false;
        }
        image_=image;stats_=stats;thunk_=thunk;
        std::memcpy(original_,call,5);patch_[0]=0xe8;
        const auto relative=static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(thunk+16)-reinterpret_cast<std::uintptr_t>(call+5));
        std::memcpy(patch_+1,&relative,4);
        if(!VirtualProtect(call,5,PAGE_EXECUTE_READWRITE,&old)) {thunk_=nullptr;stats_=nullptr;image_=nullptr;return false;}
        std::memcpy(call,patch_,5);owner_=true;call_=call;
        const bool flushed=FlushInstructionCache(GetCurrentProcess(),call,5)!=FALSE;
        DWORD ignored=0;const bool restored=VirtualProtect(call,5,old,&ignored)!=FALSE;
        return flushed && restored;
    }
    // Only the module that patched restores, and only its own exact bytes.
    bool Remove() {
        if(!owner_) return true;
        auto* call=call_;
        if(!messages::Readable(call,5) || std::memcmp(call,patch_,5)) return false;
        DWORD old=0;if(!VirtualProtect(call,5,PAGE_EXECUTE_READWRITE,&old)) return false;
        std::memcpy(call,original_,5);
        const bool flushed=FlushInstructionCache(GetCurrentProcess(),call,5)!=FALSE;
        DWORD ignored=0;const bool restored=VirtualProtect(call,5,old,&ignored)!=FALSE;
        VirtualFree(thunk_,0,MEM_RELEASE);VirtualFree(stats_,0,MEM_RELEASE);
        thunk_=nullptr;call_=nullptr;stats_=nullptr;image_=nullptr;owner_=false;
        return flushed && restored;
    }
    bool Owner() const {return owner_;}
    static const Stats* Counters() {return stats_;}
};
inline Guard guard;
} }
