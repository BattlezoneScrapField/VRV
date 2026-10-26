#pragma once
#include "EngineMessages.h"
#include "NativeOrderStream.h"

namespace vrv { namespace orders {
// Public185's group-update packet handler indexes the local player table
// after disconnect has set the index to A5A5A5A5. Both owner dumps fault at
// RVA1c3916. Take the handler's existing no-match epilogue for stale indices;
// valid players execute the original relocated IMUL without a C++ callback.
class PlayerGroupGuard {
    unsigned char *entry=nullptr,*code=nullptr;
    unsigned char saved[10]{},patch[10]{};
public:
    bool Install(HMODULE module) {
        if(entry) return messages::Readable(entry,10) && !std::memcmp(entry,patch,10);
        auto* image=messages::VerifiedImage(module);if(!image) return false;
        auto* site=image+0x1c38fc;
        unsigned char expected[10]={0x69,0x05,0,0,0,0,0x70,0x0f,0,0};
        const auto index=static_cast<uint32_t>(reinterpret_cast<uintptr_t>(image+0x45da00));
        const auto count=static_cast<uint32_t>(reinterpret_cast<uintptr_t>(image+0x4baa58));
        std::memcpy(expected+2,&index,4);
        const unsigned char epilogue[]={0x5f,0x5e,0x5b,0xc9,0xc3};
        if(!messages::Readable(site,10) || std::memcmp(site,expected,10) ||
            !messages::Readable(image+0x1c3a36,5) || std::memcmp(image+0x1c3a36,epilogue,5) ||
            !messages::Readable(image+0x45da00,4) || !messages::Readable(image+0x4baa58,4)) return false;
        auto* memory=static_cast<unsigned char*>(VirtualAlloc(nullptr,96,MEM_COMMIT|MEM_RESERVE,PAGE_READWRITE));
        if(!memory) return false;
        // Save flags/EAX, load index, reject negative, >=16 or >=live count.
        const unsigned char guard[]={0x9c,0x50,0xa1,0,0,0,0,0x85,0xc0,0x78,0,
            0x83,0xf8,0x10,0x7d,0,0x3b,0x05,0,0,0,0,0x7d,0,
            0x58,0x9d};
        std::memcpy(memory,guard,sizeof(guard));std::memcpy(memory+3,&index,4);std::memcpy(memory+18,&count,4);
        const size_t invalid=sizeof(guard)+10+5;
        for(size_t branch:{size_t(10),size_t(15),size_t(23)}) memory[branch]=static_cast<unsigned char>(invalid-branch-1);
        std::memcpy(memory+sizeof(guard),expected,10);
        messages::Jump(memory+sizeof(guard)+10,site+10);
        memory[invalid]=0x58;memory[invalid+1]=0x9d;
        messages::Jump(memory+invalid+2,image+0x1c3a36);
        DWORD old=0;
        if(!VirtualProtect(memory,96,PAGE_EXECUTE_READ,&old) || !FlushInstructionCache(GetCurrentProcess(),memory,96))
        {VirtualFree(memory,0,MEM_RELEASE);return false;}
        if(!VirtualProtect(site,10,PAGE_EXECUTE_READWRITE,&old)) {VirtualFree(memory,0,MEM_RELEASE);return false;}
        entry=site;code=memory;std::memcpy(saved,expected,10);std::memset(patch,0x90,10);
        messages::Jump(entry,code);std::memcpy(patch,entry,5);std::memcpy(entry,patch,10);
        DWORD ignored=0;const bool flushed=FlushInstructionCache(GetCurrentProcess(),entry,10)!=FALSE;
        const bool restored=VirtualProtect(entry,10,old,&ignored)!=FALSE;
        if(!flushed || !restored) {Remove();return false;}return true;
    }
    bool Remove() {
        if(!entry) return true;
        if(!messages::Readable(entry,10) || std::memcmp(entry,patch,10)) return false;
        DWORD old=0;if(!VirtualProtect(entry,10,PAGE_EXECUTE_READWRITE,&old)) return false;
        std::memcpy(entry,saved,10);const bool flushed=FlushInstructionCache(GetCurrentProcess(),entry,10)!=FALSE;
        DWORD ignored=0;const bool restored=VirtualProtect(entry,10,old,&ignored)!=FALSE;
        VirtualFree(code,0,MEM_RELEASE);entry=code=nullptr;return flushed && restored;
    }
};
inline PlayerGroupGuard playerGroupGuard;
// Two non-relative instruction boundaries in public185. Both observers retain
// every register, flags and x87/SSE state, then execute the original bytes.
class Boundary {
    unsigned char *entry=nullptr,*code=nullptr;
    unsigned char saved[6]{},patch[6]{};
    size_t count=0;
public:
    bool Active() const {return entry && messages::Readable(entry,count) && !std::memcmp(entry,patch,count);}
    bool Install(unsigned char* image,DWORD rva,const unsigned char* signature,size_t n,void (*callback)(const uint32_t*)) {
        if(entry) return !std::memcmp(entry,patch,count);
        if(n<5 || n>6 || !messages::Readable(image+rva,n) || std::memcmp(image+rva,signature,n)) return false;
        HMODULE owner=nullptr;
        if(!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS|GET_MODULE_HANDLE_EX_FLAG_PIN,
            reinterpret_cast<LPCWSTR>(callback),&owner)) return false;
        auto* memory=static_cast<unsigned char*>(VirtualAlloc(nullptr,96,MEM_COMMIT|MEM_RESERVE,PAGE_READWRITE));
        if(!memory) return false;
        const unsigned char observe[]={0x9c,0x60,0x8b,0xec,0x81,0xec,0x10,2,0,0,0x83,0xe4,0xf0,
            0x0f,0xae,4,0x24,0x55,0xb8,0,0,0,0,0xff,0xd0,0x83,0xc4,4,
            0x0f,0xae,0x0c,0x24,0x8b,0xe5,0x61,0x9d};
        std::memcpy(memory,observe,sizeof(observe));
        const auto address=reinterpret_cast<uintptr_t>(callback);std::memcpy(memory+19,&address,4);
        std::memcpy(memory+sizeof(observe),signature,n);
        messages::Jump(memory+sizeof(observe)+n,image+rva+n);
        DWORD old=0;
        if(!VirtualProtect(memory,96,PAGE_EXECUTE_READ,&old) || !FlushInstructionCache(GetCurrentProcess(),memory,96)) {
            VirtualFree(memory,0,MEM_RELEASE);return false;
        }
        if(!VirtualProtect(image+rva,n,PAGE_EXECUTE_READWRITE,&old)) {VirtualFree(memory,0,MEM_RELEASE);return false;}
        entry=image+rva;code=memory;count=n;std::memcpy(saved,signature,n);
        std::memset(patch,0x90,n);messages::Jump(patch,code);
        // Jump's displacement must be relative to the patched engine address.
        const auto delta=static_cast<uint32_t>(reinterpret_cast<uintptr_t>(code)-reinterpret_cast<uintptr_t>(entry+5));
        std::memcpy(patch+1,&delta,4);std::memcpy(entry,patch,n);
        DWORD ignored=0;const bool flushed=FlushInstructionCache(GetCurrentProcess(),entry,n)!=FALSE;
        const bool protectedAgain=VirtualProtect(entry,n,old,&ignored)!=FALSE;
        if(!flushed || !protectedAgain) {Remove();return false;}return true;
    }
    bool Remove() {
        if(!entry) return true;
        if(!messages::Readable(entry,count) || std::memcmp(entry,patch,count)) return false;
        DWORD old=0;if(!VirtualProtect(entry,count,PAGE_EXECUTE_READWRITE,&old)) return false;
        std::memcpy(entry,saved,count);FlushInstructionCache(GetCurrentProcess(),entry,count);
        DWORD ignored=0;const bool ok=VirtualProtect(entry,count,old,&ignored)!=FALSE;
        VirtualFree(code,0,MEM_RELEASE);entry=code=nullptr;return ok;
    }
    ~Boundary() {Remove();}
};
class EngineStream {
    Boundary archive,replay;
    unsigned char* image=nullptr;
public:
    bool Active() const {return image && archive.Active() && replay.Active();}
    // A player index is supplied by the engine history loop, not by the wire
    // payload. Resolve its team from the native player table (SDK same path).
    int Team(int player) const {
        if(!image || player<0 || player>=16 || !messages::Readable(image+0x4baa54,8)) return 0;
        const int count=*reinterpret_cast<const int*>(image+0x4baa58);
        auto* players=*reinterpret_cast<unsigned char**>(image+0x4baa54);
        if(count<1 || count>16 || player>=count || !messages::Readable(players+player*0xf70,0x14)) return 0;
        const int team=players[player*0xf70+0x12];return team>0 && team<16?team:0;
    }
    void Archive(const uint32_t* registers) {
        auto* manager=reinterpret_cast<unsigned char*>(registers[4]); // native EBX
        if(!image || !messages::Readable(manager,0x18)) return;
        auto* bytes=*reinterpret_cast<unsigned char**>(manager+0x10);
        auto* size=reinterpret_cast<unsigned short*>(manager+0x14);
        const size_t capacity=*reinterpret_cast<unsigned short*>(manager+0x16);
        if(*size>1402 || capacity<=*size || !messages::Readable(bytes,capacity)) return;
        const size_t room=(std::min)(capacity-size_t(*size),size_t(1402-*size));
        *size+=static_cast<unsigned short>(stream.Append(bytes+*size,room));
        if(*size) *reinterpret_cast<int*>(manager+0xc)=0;
    }
    void Replay(const uint32_t* registers) {
        auto* manager=reinterpret_cast<unsigned char*>(registers[6]); // native ECX
        const int player=static_cast<int>(registers[10]),turn=static_cast<int>(registers[11]);
        const int team=Team(player);
        if(!team || !messages::Readable(manager,0x1f4)) return;
        auto* histories=*reinterpret_cast<unsigned char**>(manager+0x1f0);
        const auto location=reinterpret_cast<uintptr_t>(histories)+size_t(player)*0x3e010+size_t(turn&511)*0x1f0;
        auto* frame=reinterpret_cast<unsigned char*>(location);
        if(!messages::Readable(frame+0x20,6)) return;
        const size_t n=*reinterpret_cast<unsigned short*>(frame+0x24);
        auto* bytes=*reinterpret_cast<unsigned char**>(frame+0x20);
        const bool host=messages::Readable(image+0x45d9fc,4) && *reinterpret_cast<const int*>(image+0x45d9fc)==player;
        if(n && n<=1404 && messages::Readable(bytes,n)) stream.Receive(player,team,turn,bytes,n,host);
    }
    bool Install(HMODULE module,void (*atArchive)(const uint32_t*),void (*atReplay)(const uint32_t*)) {
        if(image) return Active();
        auto* base=messages::VerifiedImage(module);if(!base) return false;
        const unsigned char send[]={0x33,0xc0,0x66,0x39,0x43,0x14};
        const unsigned char receive[]={0x68,0x1c,0x06,0x00,0x00};
        if(!messages::Readable(base+0x1db934,sizeof(send)) || std::memcmp(base+0x1db934,send,sizeof(send)) ||
           !messages::Readable(base+0x1dc677,sizeof(receive)) || std::memcmp(base+0x1dc677,receive,sizeof(receive))) return false;
        if(!archive.Install(base,0x1db934,send,sizeof(send),atArchive)) return false;
        if(!replay.Install(base,0x1dc677,receive,sizeof(receive),atReplay)) {archive.Remove();return false;}
        image=base;return true;
    }
    bool Remove() {const bool a=archive.Remove(),b=replay.Remove();if(a&&b) image=nullptr;stream.Clear();rules={};teamRules={};mpiDifficulty=0;teamViews={};localInput={};return a&&b;}
};
inline EngineStream engineStream;
}}
