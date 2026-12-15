#pragma once
#include "EngineMessages.h"
#include "NativePatch.h"

namespace vrv { namespace production {
inline unsigned rejectedQueues=0;
// Public185 ArmoryProcess is also the native producer queue path. A saved
// unresolved class can leave a null front: both owner processes faulted at
// 12b9e3 reading its power cost. Use the engine's own no-refund cancellation
// continuation to clear that invalid queue, rather than guessing a recipe.
//
// T-1108 (docs/NATIVE_PATCH_AUDIT.md): both sites are the two spans of one
// nativepatch::PageTransaction on page 0x12b000. A refused flush or protection
// call stays owed and the next Remove or Install settles it with the
// protection the first unlock found (the T-1107 header took a site back with
// RWX after a refused restore and forgot it after a failed removal). A site
// another writer changed is a Conflict and is never written again.
// D4: both bridges are built once per object and never freed (the DLL is
// pinned through rejectedQueues), so no thread can be left inside freed code.
class BuildQueueGuard {
public:
    using Site=vrv::nativepatch::PageTransaction<2,8>;
private:
    static constexpr DWORD sites[2]={0x12b9db,0x12bb29};
    static constexpr int sizes[2]={6,8};
    static constexpr DWORD PageRva=0x12b000;
    static constexpr unsigned char original[2][8]={
        {0x8b,0x8e,0x9c,4,0,0},{0x8b,0,0x8b,0x90,0x64,6,0,0}};
    Site site_{};
    unsigned char* image_=nullptr;   // the engine image the bridges return to
    unsigned char* code_=nullptr;    // both bridges: built once, never freed
    // Builds both bridges for this engine image once. Freeing them here is
    // safe only because no site jumps to them yet.
    bool Trampoline(unsigned char* base) {
        if(code_) return image_==base;
        HMODULE owner=nullptr;
        if(!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS|GET_MODULE_HANDLE_EX_FLAG_PIN,
            reinterpret_cast<LPCWSTR>(&rejectedQueues),&owner)) return false;
        auto* memory=static_cast<unsigned char*>(VirtualAlloc(nullptr,128,MEM_COMMIT|MEM_RESERVE,PAGE_READWRITE));
        if(!memory) return false;
        std::memset(memory,0xcc,128);
        // Start: EDX already holds the front class, EBX the producer class.
        const unsigned char start[]={0x85,0xd2,0x74,11};
        std::memcpy(memory,start,sizeof(start));std::memcpy(memory+4,original[0],6);
        messages::Jump(memory+10,base+sites[0]+6);
        memory[15]=0xff;memory[16]=0x05;const auto counter=reinterpret_cast<std::uintptr_t>(&rejectedQueues);
        std::memcpy(memory+17,&counter,4);
        const unsigned char cancelFrame[]={0x8b,0xfb,0x33,0xdb}; // EDI=class, EBX=0 as in native cancel.
        std::memcpy(memory+21,cancelFrame,sizeof(cancelFrame));messages::Jump(memory+25,base+0x12bb65);
        // Refund/cancel: retain the exact valid class read and skip a refund
        // only when the queued class was lost; a null has no known cost.
        auto* refund=memory+64;
        const unsigned char read[]={0x8b,0,0x85,0xc0,0x74,11};
        std::memcpy(refund,read,sizeof(read));std::memcpy(refund+6,original[1]+2,6);
        messages::Jump(refund+12,base+sites[1]+8);
        refund[17]=0xff;refund[18]=0x05;std::memcpy(refund+19,&counter,4);
        messages::Jump(refund+23,base+0x12bb65);
        DWORD old=0;
        if(!VirtualProtect(memory,128,PAGE_EXECUTE_READ,&old) || !FlushInstructionCache(GetCurrentProcess(),memory,128)) {
            VirtualFree(memory,0,MEM_RELEASE);return false;
        }
        code_=memory;image_=base;
        return true;
    }
public:
    BuildQueueGuard()=default;
    BuildQueueGuard(const BuildQueueGuard&)=delete;
    BuildQueueGuard& operator=(const BuildQueueGuard&)=delete;
    bool Install(HMODULE module) {
        using messages::Readable;
        auto* base=messages::VerifiedImage(module);if(!base) return false;
        vrv::nativepatch::LivePage io;
        if(site_.Applied()) {
            // A guard left in place (a removal without write access) still
            // guards: nothing to write.
            site_.Recover(io);
            if(site_.Applied() && !site_.Owes()) return image_==base;
        }
        // Settles what an earlier failure still owes; a Conflict stays.
        if(!Remove()) return false;
        struct Check {DWORD rva;int size;unsigned char bytes[12];};
        const Check checks[]={
            {0x12b995,9,{0x55,0x8b,0xec,0x81,0xec,0x9c,0,0,0}},
            {0x12bae7,9,{0x55,0x8b,0xec,0x81,0xec,0x9c,0,0,0}},
            {0x12b9a8,5,{0x53,0x56,0x8b,0xf1,0x57}},
            {0x12bafa,7,{0x53,0x56,0x8b,0xf1,0x33,0xdb,0x57}},
            {0x12bb65,11,{0x8d,0x8e,0x60,8,0,0,0xe8,0x74,0xd5,0xee,0xff}},
            {0x12bb70,6,{0x21,0x9e,0x74,8,0,0}},
            {0x12bb80,7,{0x66,0x89,0x9e,0x78,8,0,0}}
        };
        for(const auto& check:checks) if(!Readable(base+check.rva,check.size) ||
            std::memcmp(base+check.rva,check.bytes,check.size)) return false;
        for(int i=0;i<2;++i) if(!Readable(base+sites[i],sizes[i]) ||
            std::memcmp(base+sites[i],original[i],sizes[i])) return false;
        if(!Trampoline(base)) return false;
        unsigned char patch[2][8]{};
        for(int i=0;i<2;++i) {
            std::memset(patch[i],0x90,sizes[i]);
            patch[i][0]=0xe9;
            // The displacement is relative to the patched engine address.
            const auto delta=static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(code_+i*64)-
                reinterpret_cast<std::uintptr_t>(base+sites[i]+5));
            std::memcpy(patch[i]+1,&delta,4);
        }
        site_.Clear();
        if(!site_.AddKnown(base+PageRva,sites[0]-PageRva,original[0],patch[0],sizes[0])) return false;
        if(!site_.AddKnown(base+PageRva,sites[1]-PageRva,original[1],patch[1],sizes[1])) return false;
        image_=base;
        return site_.Apply(io);
    }
    // True once both sites hold their stock bytes and nothing is owed. A
    // failure keeps the sites (and their debts) for the next Remove or Install.
    bool Remove() {
        if(site_.Idle()) return true;
        vrv::nativepatch::LivePage io;
        return site_.Revert(io) && site_.Idle();
    }
    // The sites hold the guard, or something is still owed or in conflict.
    bool Active() const {return !site_.Idle();}
    vrv::nativepatch::State Current() const {return site_.Current();}
    const Site& Transaction() const {return site_;}
};
inline BuildQueueGuard buildQueues;
}}
