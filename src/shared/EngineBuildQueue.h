#pragma once
#include "EngineMessages.h"

namespace vrv { namespace production {
inline unsigned rejectedQueues=0;
// Public185 ArmoryProcess is also the native producer queue path. A saved
// unresolved class can leave a null front: both owner processes faulted at
// 12b9e3 reading its power cost. Use the engine's own no-refund cancellation
// continuation to clear that invalid queue, rather than guessing a recipe.
class BuildQueueGuard {
    unsigned char* image=nullptr;
    unsigned char* code=nullptr;
    unsigned char saved[2][8]{},patch[2][8]{};
    bool installed[2]{};
    static constexpr DWORD sites[2]={0x12b9db,0x12bb29};
    static constexpr int sizes[2]={6,8};
    static constexpr unsigned char original[2][8]={
        {0x8b,0x8e,0x9c,4,0,0},{0x8b,0,0x8b,0x90,0x64,6,0,0}};
public:
    bool Install(HMODULE module) {
        using messages::Readable;
        if(image) {
            for(int i=0;i<2;++i) if(!installed[i] || !Readable(image+sites[i],sizes[i]) ||
                std::memcmp(image+sites[i],patch[i],sizes[i])) return false;
            return true;
        }
        auto* base=messages::VerifiedImage(module);if(!base) return false;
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
        HMODULE owner=nullptr;
        if(!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS|GET_MODULE_HANDLE_EX_FLAG_PIN,
            reinterpret_cast<LPCWSTR>(&rejectedQueues),&owner)) return false;
        code=static_cast<unsigned char*>(VirtualAlloc(nullptr,128,MEM_COMMIT|MEM_RESERVE,PAGE_READWRITE));
        if(!code) return false;
        std::memset(code,0xcc,128);
        // Start: EDX already holds the front class, EBX the producer class.
        const unsigned char start[]={0x85,0xd2,0x74,11};
        std::memcpy(code,start,sizeof(start));std::memcpy(code+4,original[0],6);
        messages::Jump(code+10,base+sites[0]+6);
        code[15]=0xff;code[16]=0x05;const auto counter=reinterpret_cast<std::uintptr_t>(&rejectedQueues);
        std::memcpy(code+17,&counter,4);
        const unsigned char cancelFrame[]={0x8b,0xfb,0x33,0xdb}; // EDI=class, EBX=0 as in native cancel.
        std::memcpy(code+21,cancelFrame,sizeof(cancelFrame));messages::Jump(code+25,base+0x12bb65);
        // Refund/cancel: retain the exact valid class read and skip a refund
        // only when the queued class was lost; a null has no known cost.
        auto* refund=code+64;
        const unsigned char read[]={0x8b,0,0x85,0xc0,0x74,11};
        std::memcpy(refund,read,sizeof(read));std::memcpy(refund+6,original[1]+2,6);
        messages::Jump(refund+12,base+sites[1]+8);
        refund[17]=0xff;refund[18]=0x05;std::memcpy(refund+19,&counter,4);
        messages::Jump(refund+23,base+0x12bb65);
        DWORD old=0;
        if(!VirtualProtect(code,128,PAGE_EXECUTE_READ,&old) || !FlushInstructionCache(GetCurrentProcess(),code,128)) {
            VirtualFree(code,0,MEM_RELEASE);code=nullptr;return false;
        }
        image=base;
        for(int i=0;i<2;++i) {
            auto* entry=image+sites[i];
            if(!VirtualProtect(entry,sizes[i],PAGE_EXECUTE_READWRITE,&old)) {Remove();return false;}
            std::memcpy(saved[i],entry,sizes[i]);std::memset(patch[i],0x90,sizes[i]);
            patch[i][0]=0xe9;
            const auto delta=static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(code+i*64)-reinterpret_cast<std::uintptr_t>(entry+5));
            std::memcpy(patch[i]+1,&delta,4);std::memcpy(entry,patch[i],sizes[i]);installed[i]=true;
            const bool flushed=FlushInstructionCache(GetCurrentProcess(),entry,sizes[i])!=FALSE;
            DWORD ignored=0;const bool restored=VirtualProtect(entry,sizes[i],old,&ignored)!=FALSE;
            if(!flushed || !restored) {Remove();return false;}
        }
        return true;
    }
    bool Remove() {
        if(!image) return true;
        for(int i=0;i<2;++i) if(installed[i] && (!messages::Readable(image+sites[i],sizes[i]) ||
            std::memcmp(image+sites[i],patch[i],sizes[i]))) return false;
        for(int i=0;i<2;++i) if(installed[i]) {
            DWORD old=0;auto* entry=image+sites[i];
            if(!VirtualProtect(entry,sizes[i],PAGE_EXECUTE_READWRITE,&old)) return false;
            std::memcpy(entry,saved[i],sizes[i]);installed[i]=false;
            const bool flushed=FlushInstructionCache(GetCurrentProcess(),entry,sizes[i])!=FALSE;
            DWORD ignored=0;const bool restored=VirtualProtect(entry,sizes[i],old,&ignored)!=FALSE;
            if(!flushed || !restored) return false;
        }
        VirtualFree(code,0,MEM_RELEASE);image=code=nullptr;return true;
    }
};
inline BuildQueueGuard buildQueues;
}}
