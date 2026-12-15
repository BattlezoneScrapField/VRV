#pragma once
#include "EngineMessages.h"
#include "NativeOrderStream.h"
#include "NativePatch.h"

namespace vrv { namespace orders {
// T-1108 (docs/NATIVE_PATCH_AUDIT.md): each site below is one
// nativepatch::PageTransaction. A refused flush or protection call stays owed
// and the next Remove or Install settles it with the protection the first
// unlock found (the T-1107 header took RWX for it after a refused restore,
// forgot the site after a failed removal and ignored one flush result). A
// site another writer changed is a Conflict: it is never written again.
// D4: each trampoline is built once per object and never freed (the DLL is
// pinned), so no thread can be left inside freed code.

// Public185's group-update packet handler indexes the local player table
// after disconnect has set the index to A5A5A5A5. Both owner dumps fault at
// RVA1c3916. Take the handler's existing no-match epilogue for stale indices;
// valid players execute the original relocated IMUL without a C++ callback.
class PlayerGroupGuard {
public:
    using Site=vrv::nativepatch::PageTransaction<1,16>;
private:
    static constexpr DWORD Rva=0x1c38fc,PageRva=Rva&~DWORD(0xfff);
    Site site_{};
    unsigned char* image_=nullptr;   // the engine image the guard reads and returns to
    unsigned char* code_=nullptr;    // the guard: built once, never freed
    static void Expected(unsigned char* image,unsigned char (&expected)[10]) {
        const unsigned char imul[10]={0x69,0x05,0,0,0,0,0x70,0x0f,0,0};
        std::memcpy(expected,imul,10);
        const auto index=static_cast<uint32_t>(reinterpret_cast<uintptr_t>(image+0x45da00));
        std::memcpy(expected+2,&index,4);
    }
    // Builds the guard for this engine image once. Freeing it here is safe
    // only because no site jumps to it yet.
    bool Guard(unsigned char* image,const unsigned char (&expected)[10]) {
        if(code_) return image_==image;
        auto* memory=static_cast<unsigned char*>(VirtualAlloc(nullptr,96,MEM_COMMIT|MEM_RESERVE,PAGE_READWRITE));
        if(!memory) return false;
        const auto index=static_cast<uint32_t>(reinterpret_cast<uintptr_t>(image+0x45da00));
        const auto count=static_cast<uint32_t>(reinterpret_cast<uintptr_t>(image+0x4baa58));
        // Save flags/EAX, load index, reject negative, >=16 or >=live count.
        const unsigned char guard[]={0x9c,0x50,0xa1,0,0,0,0,0x85,0xc0,0x78,0,
            0x83,0xf8,0x10,0x7d,0,0x3b,0x05,0,0,0,0,0x7d,0,
            0x58,0x9d};
        std::memcpy(memory,guard,sizeof(guard));std::memcpy(memory+3,&index,4);std::memcpy(memory+18,&count,4);
        const size_t invalid=sizeof(guard)+10+5;
        for(size_t branch:{size_t(10),size_t(15),size_t(23)}) memory[branch]=static_cast<unsigned char>(invalid-branch-1);
        std::memcpy(memory+sizeof(guard),expected,10);
        messages::Jump(memory+sizeof(guard)+10,image+Rva+10);
        memory[invalid]=0x58;memory[invalid+1]=0x9d;
        messages::Jump(memory+invalid+2,image+0x1c3a36);
        DWORD old=0;
        if(!VirtualProtect(memory,96,PAGE_EXECUTE_READ,&old) || !FlushInstructionCache(GetCurrentProcess(),memory,96))
        {VirtualFree(memory,0,MEM_RELEASE);return false;}
        code_=memory;image_=image;
        return true;
    }
public:
    PlayerGroupGuard()=default;
    PlayerGroupGuard(const PlayerGroupGuard&)=delete;
    PlayerGroupGuard& operator=(const PlayerGroupGuard&)=delete;
    bool Install(HMODULE module) {
        auto* image=messages::VerifiedImage(module);if(!image) return false;
        vrv::nativepatch::LivePage io;
        if(site_.Applied()) {
            // A guard left in place (a removal without write access) still
            // guards: nothing to write.
            site_.Recover(io);
            if(site_.Applied() && !site_.Owes()) return image==image_;
        }
        // Settles what an earlier failure still owes; a Conflict stays.
        if(!Remove()) return false;
        unsigned char expected[10];Expected(image,expected);
        const unsigned char epilogue[]={0x5f,0x5e,0x5b,0xc9,0xc3};
        if(!messages::Readable(image+Rva,10) || std::memcmp(image+Rva,expected,10) ||
            !messages::Readable(image+0x1c3a36,5) || std::memcmp(image+0x1c3a36,epilogue,5) ||
            !messages::Readable(image+0x45da00,4) || !messages::Readable(image+0x4baa58,4)) return false;
        if(!Guard(image,expected)) return false;
        unsigned char patch[10];std::memset(patch,0x90,sizeof(patch));patch[0]=0xe9;
        // The displacement is relative to the patched engine address.
        const auto delta=static_cast<uint32_t>(reinterpret_cast<uintptr_t>(code_)-reinterpret_cast<uintptr_t>(image+Rva+5));
        std::memcpy(patch+1,&delta,4);
        site_.Clear();
        if(!site_.AddKnown(image+PageRva,Rva-PageRva,expected,patch,10)) return false;
        return site_.Apply(io);
    }
    // True once the site holds its stock bytes and nothing is owed. A
    // failure keeps the site (and its debts) for the next Remove or Install.
    bool Remove() {
        if(site_.Idle()) return true;
        vrv::nativepatch::LivePage io;
        return site_.Revert(io) && site_.Idle();
    }
    // The site holds the guard, or something is still owed or in conflict.
    bool Active() const {return !site_.Idle();}
    vrv::nativepatch::State Current() const {return site_.Current();}
    const Site& Transaction() const {return site_;}
};
inline PlayerGroupGuard playerGroupGuard;
// Two non-relative instruction boundaries in public185. Both observers retain
// every register, flags and x87/SSE state, then execute the original bytes.
// The callback is part of the trampoline; EngineStream makes it inert on
// removal (its image is cleared whether or not the bytes came out).
class Boundary {
public:
    using Callback=void (*)(const uint32_t*);
    using Site=vrv::nativepatch::PageTransaction<1,8>;
private:
    Site site_{};
    unsigned char* image_=nullptr;   // the engine image the trampoline returns to
    unsigned char* code_=nullptr;    // the trampoline: built once, never freed
    Callback callback_=nullptr;
    DWORD rva_=0;
    size_t count_=0;
    unsigned char saved_[6]{};
    bool Same(unsigned char* image,DWORD rva,const unsigned char* signature,size_t n,Callback callback) const {
        return image==image_ && rva==rva_ && n==count_ && callback==callback_ && !std::memcmp(saved_,signature,n);
    }
    // Builds the trampoline for this boundary once. Freeing it here is safe
    // only because no site jumps to it yet.
    bool Trampoline(unsigned char* image,DWORD rva,const unsigned char* signature,size_t n,Callback callback) {
        if(code_) return Same(image,rva,signature,n,callback);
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
        code_=memory;image_=image;rva_=rva;count_=n;callback_=callback;std::memcpy(saved_,signature,n);
        return true;
    }
public:
    Boundary()=default;
    Boundary(const Boundary&)=delete;
    Boundary& operator=(const Boundary&)=delete;
    // The site holds this boundary's jump.
    bool Active() const {return site_.Applied() && site_.Matches(true);}
    bool Install(unsigned char* image,DWORD rva,const unsigned char* signature,size_t n,Callback callback) {
        if(n<5 || n>6 || !callback || (rva&0xfff)+n>0x1000) return false;
        vrv::nativepatch::LivePage io;
        if(site_.Applied()) {
            // A boundary left in place (a removal without write access) is
            // kept when it is the same one.
            site_.Recover(io);
            if(site_.Applied() && !site_.Owes()) return Same(image,rva,signature,n,callback);
        }
        // Settles what an earlier failure still owes; a Conflict stays.
        if(!Remove()) return false;
        if(!messages::Readable(image+rva,n) || std::memcmp(image+rva,signature,n)) return false;
        if(!Trampoline(image,rva,signature,n,callback)) return false;
        unsigned char patch[6];std::memset(patch,0x90,sizeof(patch));patch[0]=0xe9;
        // The displacement is relative to the patched engine address.
        const auto delta=static_cast<uint32_t>(reinterpret_cast<uintptr_t>(code_)-reinterpret_cast<uintptr_t>(image+rva+5));
        std::memcpy(patch+1,&delta,4);
        const DWORD page=rva&~DWORD(0xfff);
        site_.Clear();
        if(!site_.AddKnown(image+page,rva-page,signature,patch,n)) return false;
        return site_.Apply(io);
    }
    // True once the site holds its stock bytes and nothing is owed. A
    // failure keeps the site (and its debts) for the next Remove or Install.
    bool Remove() {
        if(site_.Idle()) return true;
        vrv::nativepatch::LivePage io;
        return site_.Revert(io) && site_.Idle();
    }
    vrv::nativepatch::State Current() const {return site_.Current();}
    const Site& Transaction() const {return site_;}
    ~Boundary() {Remove();}
};
class EngineStream {
    Boundary archive,replay;
    unsigned char* image=nullptr;
    DWORD mainThread=0;
    volatile LONG calls=0,offThread=0;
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
        // Each site holds its stock bytes, or this stream's boundary left
        // there by a removal without write access (taken back below).
        const auto stock=[base](DWORD rva,const unsigned char* bytes,size_t n) {
            return messages::Readable(base+rva,n) && !std::memcmp(base+rva,bytes,n);
        };
        if((!archive.Active() && !stock(0x1db934,send,sizeof(send))) ||
           (!replay.Active() && !stock(0x1dc677,receive,sizeof(receive)))) return false;
        if(!archive.Install(base,0x1db934,send,sizeof(send),atArchive)) return false;
        if(!replay.Install(base,0x1dc677,receive,sizeof(receive),atReplay)) {archive.Remove();return false;}
        mainThread=GetCurrentThreadId();
        image=base;return true;
    }
    // The observers go inert at once (no image), whether or not the bytes
    // came out; whatever is still owed stays with its boundary for the next
    // Remove or Install.
    bool Remove() {image=nullptr;const bool a=archive.Remove(),b=replay.Remove();stream.Clear();rules={};teamRules={};mpiDifficulty=0;teamViews={};localInput={};return a&&b;}
    // T-1108 D4 evidence: observer calls the engine made off the thread
    // that installed the stream.
    void Observed() {InterlockedIncrement(&calls);if(GetCurrentThreadId()!=mainThread) InterlockedIncrement(&offThread);}
    long Calls() const {return calls;}
    long OffThreadCalls() const {return offThread;}
    vrv::nativepatch::State ArchiveState() const {return archive.Current();}
    vrv::nativepatch::State ReplayState() const {return replay.Current();}
};
inline EngineStream engineStream;
}}
