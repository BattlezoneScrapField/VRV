#pragma once
// T-1108 (docs/NATIVE_PATCH_AUDIT.md): the two 6-byte engine hooks the
// Satellite RTS host installs for one mission each. Both used hand-written
// VirtualProtect code with the audit's D1/D2/D4 defects and freed their
// trampolines in Remove(). Each site is now one nativepatch::PageTransaction
// on its executable page; the trampolines are built once per process and never
// freed, so a thread can never be left inside freed code. A site another
// writer changed is a Conflict: it is never written again.
#include "EngineMessages.h"
#include "NativePatch.h"

namespace vrv { namespace enginehook {

struct HookState {
    volatile LONG calls;
    volatile LONG offThread;
    DWORD mainThread;
};
// Counts every entered hook and the entries off the installing thread (D4
// evidence). Preserves nothing itself: the stubs save flags and every register
// around the call, then run the original instructions.
inline void __stdcall ObserveHookCall(HookState* state) {
    if(!state) return;
    InterlockedIncrement(&state->calls);
    if(GetCurrentThreadId()!=state->mainThread) InterlockedIncrement(&state->offThread);
}

// Replaces the first six bytes of an ordinary function with a jump to a
// detour. bridge keeps the relocated original instructions for the detour's
// own call, and is never freed.
class InlineDetour6 {
public:
    using Site=vrv::nativepatch::PageTransaction<1,8>;
private:
    Site site_{};
    unsigned char* entry_=nullptr;
    unsigned char* memory_=nullptr; // bridge at +0, entry stub at +32, state at +4096
    const void* detour_=nullptr;
    unsigned char saved_[6]{};
    bool Same(unsigned char* target,const unsigned char* expected,const void* detour) const {
        return target==entry_ && detour==detour_ && !std::memcmp(saved_,expected,6);
    }
    // Builds the bridge and the counting stub once. Freeing them here is safe
    // only because no site jumps to them yet.
    bool Build(unsigned char* target,const unsigned char* expected,const void* detour) {
        if(memory_) return Same(target,expected,detour);
        HMODULE owner=nullptr;
        if(!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS|GET_MODULE_HANDLE_EX_FLAG_PIN,
            reinterpret_cast<LPCWSTR>(&ObserveHookCall),&owner)) return false;
        if(!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS|GET_MODULE_HANDLE_EX_FLAG_PIN,
            reinterpret_cast<LPCWSTR>(detour),&owner)) return false;
        auto* memory=static_cast<unsigned char*>(VirtualAlloc(nullptr,8192,MEM_COMMIT|MEM_RESERVE,PAGE_READWRITE));
        if(!memory) return false;
        auto* state=reinterpret_cast<HookState*>(memory+4096);
        state->calls=0;
        state->offThread=0;
        state->mainThread=GetCurrentThreadId();
        // Bridge: the original six bytes and a jump back into the function.
        std::memcpy(memory,expected,6);
        messages::Jump(memory+6,target+6);
        // Stub: preserve flags and every GPR, count the entry, then enter the
        // detour. A refused callback count never changes what the game runs.
        unsigned char* stub=memory+32;
        const unsigned char observe[]={
            0x9c,0x60,0x68,0,0,0,0,0xb8,0,0,0,0,0xff,0xd0,0x61,0x9d
        };
        std::memcpy(stub,observe,sizeof(observe));
        const auto stateAddress=reinterpret_cast<std::uintptr_t>(state);
        const auto observeAddress=reinterpret_cast<std::uintptr_t>(&ObserveHookCall);
        std::memcpy(stub+3,&stateAddress,4);
        std::memcpy(stub+8,&observeAddress,4);
        messages::Jump(stub+sizeof(observe),detour);
        DWORD previous=0;
        if(!VirtualProtect(memory,4096,PAGE_EXECUTE_READ,&previous) ||
           !FlushInstructionCache(GetCurrentProcess(),memory,4096)) {
            VirtualFree(memory,0,MEM_RELEASE);
            return false;
        }
        memory_=memory;
        entry_=target;
        detour_=detour;
        std::memcpy(saved_,expected,6);
        return true;
    }
public:
    InlineDetour6()=default;
    InlineDetour6(const InlineDetour6&)=delete;
    InlineDetour6& operator=(const InlineDetour6&)=delete;
    // The original-instructions trampoline the detour calls. Permanent.
    unsigned char* bridge=nullptr;
    bool Active() const {return site_.Applied() && site_.Matches(true);}
    vrv::nativepatch::State Current() const {return site_.Current();}
    const Site& Transaction() const {return site_;}
    long Calls() const {return memory_?reinterpret_cast<const HookState*>(memory_+4096)->calls:0;}
    long OffThreadCalls() const {return memory_?reinterpret_cast<const HookState*>(memory_+4096)->offThread:0;}
    bool Install(unsigned char* target,const unsigned char* expected,const void* detourFn) {
        using vrv::messages::Readable;
        if(!target || !expected || !detourFn) return false;
        vrv::nativepatch::LivePage io;
        if(site_.Applied()) {
            // A jump left in place (a removal without write access) is taken
            // back without writing when it is this detour's.
            site_.Recover(io);
            if(site_.Applied() && !site_.Owes()) return Same(target,expected,detourFn);
        }
        // Settles what an earlier failure still owes; a Conflict stays.
        if(!Remove()) return false;
        if(!Readable(target,6) || std::memcmp(target,expected,6)) return false;
        MEMORY_BASIC_INFORMATION region={};
        if(!VirtualQuery(target,&region,sizeof(region)) ||
           !(region.Protect&(PAGE_EXECUTE_READ|PAGE_EXECUTE_READWRITE|PAGE_EXECUTE_WRITECOPY))) return false;
        if(!Build(target,expected,detourFn)) return false;
        bridge=memory_;
        unsigned char patch[6]={0xe9,0,0,0,0,0x90};
        // The displacement is relative to the patched engine address.
        const auto delta=static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(memory_+32)-
            reinterpret_cast<std::uintptr_t>(target+5));
        std::memcpy(patch+1,&delta,4);
        const auto page=reinterpret_cast<std::uintptr_t>(target)&~std::uintptr_t(0xfff);
        const auto offset=reinterpret_cast<std::uintptr_t>(target)-page;
        site_.Clear();
        if(!site_.AddKnown(reinterpret_cast<unsigned char*>(page),offset,expected,patch,6)) return false;
        if(!site_.Apply(io)) return false;
        reinterpret_cast<HookState*>(memory_+4096)->mainThread=GetCurrentThreadId();
        return true;
    }
    // True once the site holds its stock bytes and nothing is owed. A failure
    // keeps the site (and its debts) for the next Remove or Install.
    bool Remove() {
        if(!memory_) return site_.Idle();
        if(site_.Idle()) return true;
        vrv::nativepatch::LivePage io;
        return site_.Revert(io) && site_.Idle();
    }
    ~InlineDetour6() {Remove();}
};

// Replaces the first six bytes of a mid-function instruction sequence with a
// stub: preserve all state, count and call the observer, replay the original
// six bytes, then return into the function. The stub is never freed.
class MidFunctionObserver6 {
public:
    using Site=vrv::nativepatch::PageTransaction<1,8>;
private:
    Site site_{};
    unsigned char* entry_=nullptr;
    unsigned char* memory_=nullptr; // stub at +0, state at +4096
    void (__cdecl *observer_)()=nullptr;
    unsigned char saved_[6]{};
    bool Same(unsigned char* target,const unsigned char* expected,void (__cdecl *observerFn)()) const {
        return target==entry_ && observerFn==observer_ && !std::memcmp(saved_,expected,6);
    }
    bool Build(unsigned char* target,const unsigned char* expected,void (__cdecl *observerFn)()) {
        if(memory_) return Same(target,expected,observerFn);
        using vrv::messages::Readable;
        HMODULE owner=nullptr;
        if(!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS|GET_MODULE_HANDLE_EX_FLAG_PIN,
            reinterpret_cast<LPCWSTR>(&ObserveHookCall),&owner)) return false;
        if(!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS|GET_MODULE_HANDLE_EX_FLAG_PIN,
            reinterpret_cast<LPCWSTR>(observerFn),&owner)) return false;
        auto* memory=static_cast<unsigned char*>(VirtualAlloc(nullptr,8192,MEM_COMMIT|MEM_RESERVE,PAGE_READWRITE));
        if(!memory) return false;
        auto* state=reinterpret_cast<HookState*>(memory+4096);
        state->calls=0;
        state->offThread=0;
        state->mainThread=GetCurrentThreadId();
        const unsigned char observe[]={
            0x9c,0x60,0x68,0,0,0,0,0xb8,0,0,0,0,0xff,0xd0,0x61,0x9d
        };
        std::memcpy(memory,observe,sizeof(observe));
        const auto stateAddress=reinterpret_cast<std::uintptr_t>(state);
        const auto observeAddress=reinterpret_cast<std::uintptr_t>(&ObserveHookCall);
        std::memcpy(memory+3,&stateAddress,4);
        std::memcpy(memory+8,&observeAddress,4);
        // pushfd; pushad; mov ebp, esp; sub esp, 0x210; and esp, 0xfffffff0;
        // fxsave [esp]; mov eax, imm32; call eax; fxrstor [esp]; mov esp, ebp;
        // popad; popfd; <saved6>; jmp target+6
        unsigned char* stub=memory+sizeof(observe);
        const unsigned char body[]={
            0x9c,0x60,0x8b,0xec,0x81,0xec,0x10,0x02,0x00,0x00,
            0x83,0xe4,0xf0,0x0f,0xae,0x04,0x24,
            0xb8,0,0,0,0,0xff,0xd0,
            0x0f,0xae,0x0c,0x24,0x8b,0xe5,0x61,0x9d
        };
        std::memcpy(stub,body,sizeof(body));
        const auto fnAddress=reinterpret_cast<std::uintptr_t>(observerFn);
        std::memcpy(stub+18,&fnAddress,4);
        std::memcpy(stub+sizeof(body),expected,6);
        messages::Jump(stub+sizeof(body)+6,target+6);
        DWORD previous=0;
        if(!VirtualProtect(memory,4096,PAGE_EXECUTE_READ,&previous) ||
           !FlushInstructionCache(GetCurrentProcess(),memory,4096)) {
            VirtualFree(memory,0,MEM_RELEASE);
            return false;
        }
        memory_=memory;
        entry_=target;
        observer_=observerFn;
        std::memcpy(saved_,expected,6);
        return true;
    }
public:
    MidFunctionObserver6()=default;
    MidFunctionObserver6(const MidFunctionObserver6&)=delete;
    MidFunctionObserver6& operator=(const MidFunctionObserver6&)=delete;
    bool Active() const {return site_.Applied() && site_.Matches(true);}
    vrv::nativepatch::State Current() const {return site_.Current();}
    const Site& Transaction() const {return site_;}
    long Calls() const {return memory_?reinterpret_cast<const HookState*>(memory_+4096)->calls:0;}
    long OffThreadCalls() const {return memory_?reinterpret_cast<const HookState*>(memory_+4096)->offThread:0;}
    bool Install(unsigned char* target,const unsigned char* expected,void (__cdecl *observerFn)()) {
        using vrv::messages::Readable;
        if(!target || !expected || !observerFn) return false;
        vrv::nativepatch::LivePage io;
        if(site_.Applied()) {
            // A stub left in place (a removal without write access) is taken
            // back without writing when it is this observer's.
            site_.Recover(io);
            if(site_.Applied() && !site_.Owes()) return Same(target,expected,observerFn);
        }
        // Settles what an earlier failure still owes; a Conflict stays.
        if(!Remove()) return false;
        if(!Readable(target,6) || std::memcmp(target,expected,6)) return false;
        if(!Build(target,expected,observerFn)) return false;
        unsigned char patch[6]={0xe9,0,0,0,0,0x90};
        const auto delta=static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(memory_)-
            reinterpret_cast<std::uintptr_t>(target+5));
        std::memcpy(patch+1,&delta,4);
        const auto page=reinterpret_cast<std::uintptr_t>(target)&~std::uintptr_t(0xfff);
        const auto offset=reinterpret_cast<std::uintptr_t>(target)-page;
        site_.Clear();
        if(!site_.AddKnown(reinterpret_cast<unsigned char*>(page),offset,expected,patch,6)) return false;
        if(!site_.Apply(io)) return false;
        reinterpret_cast<HookState*>(memory_+4096)->mainThread=GetCurrentThreadId();
        return true;
    }
    bool Remove() {
        if(!memory_) return site_.Idle();
        if(site_.Idle()) return true;
        vrv::nativepatch::LivePage io;
        return site_.Revert(io) && site_.Idle();
    }
    ~MidFunctionObserver6() {Remove();}
};

}}
