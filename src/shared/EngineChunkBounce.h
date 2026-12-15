#pragma once
#include "EngineMessages.h"
#include "NativePatch.h"
#include <map>
#include <new>

namespace vrv { namespace physics {
// Public BZCC 2.0.185: a Chunk (the "shipbits" a destroyed craft throws,
// RTTI .?AVChunk@@) asks the terrain under it every step (RVA1351b2). When it
// moves into the ground and is lower than ground + [ExplosionClass]
// ChunkExplodeHeight + half its radius, the stock code always ends in its
// vtable+0x12c (RVA135110): the xplChunk explosion, the ChunkScrapClass drop,
// then the chunk is deleted. So every chunk dies on its first touch (T-858).
//
// The hook sits at RVA1352f1, after the engine's own contact test and before
// its ChunkExplodeHeight branch. The rule below answers there: a chunk still
// above the ground (inside the ChunkExplodeHeight band) falls on, a chunk that
// hits hard enough bounces, a slow one takes the stock end. The velocity at
// +0x320 is the one the engine integrates (RVAf86bc, gravity -12.5).
//
// Network games keep the stateless default; local games may cap each chunk.
//
// T-1107 (docs/NATIVE_PATCH_AUDIT.md): the 8 entry bytes are one
// nativepatch::PageTransaction. A refused flush or protection call stays owed
// and the next Remove or Install settles it with the protection the first
// unlock found (the T-1106 header took RWX for it after a refused restore and
// forgot the site). A removal without write access keeps the verified hook
// with its rule off; the next Install arms it again without writing. A site
// another writer changed is a Conflict: never written again. D4: the
// trampoline is built once per process and never freed (the DLL is pinned);
// contacts taken off the installing thread are counted for evidence.
enum class ChunkContact { Explode, Bounce, Fall };

// A drop from 10 m (15.8 m/s) bounces about 3 m, then 1 m high (two to four
// times, with the engine step 0.033..0.1 s), then ends.
constexpr float kCHUNK_RESTITUTION=0.55f; // the share of the speed into the ground it leaves with
constexpr float kCHUNK_FRICTION=0.75f;   // the share of the speed along the ground it keeps
constexpr float kCHUNK_MIN_BOUNCE=5.0f;  // m/s into the ground; slower ends in the stock explosion
constexpr float kCHUNK_SKIN=0.05f;       // m above the touch height that still counts as touching
constexpr float kCHUNK_MIN_RESTITUTION=0.05f, kCHUNK_MAX_RESTITUTION=1.0f;
constexpr int kCHUNK_MAX_BOUNCES=8;

// The player's debris bounce (Ctrl+. > Bulletholes > Debris bounce %, Debris
// bounces; VRV-prefs.txt chunk.bounce/chunk.bounces, ChunkBounceProfile.h).
// kCHUNK_RESTITUTION and no cap are the defaults, the stock-like rule.
struct Settings {
    float restitution=kCHUNK_RESTITUTION;
    int bounces=0; // 0: the speed rule alone ends the bounce; 1..8: that many bounces, then the stock end
};
inline Settings Clamped(Settings s) {
    if(!(s.restitution>=kCHUNK_MIN_RESTITUTION)) s.restitution=kCHUNK_MIN_RESTITUTION;
    if(s.restitution>kCHUNK_MAX_RESTITUTION) s.restitution=kCHUNK_MAX_RESTITUTION;
    if(s.bounces<0) s.bounces=0;
    if(s.bounces>kCHUNK_MAX_BOUNCES) s.bounces=kCHUNK_MAX_BOUNCES;
    return s;
}

inline ChunkContact BounceChunk(const Settings& settings,int bounced,float height,float ground,float radius,const float* normal,float* velocity)
{
    const float into=velocity[0]*normal[0]+velocity[1]*normal[1]+velocity[2]*normal[2];
    // The engine asks only while the chunk moves into the ground; anything
    // else (NaN included) keeps the stock end.
    if(!(into<0.0f)) return ChunkContact::Explode;
    if(height>ground+radius*0.5f+kCHUNK_SKIN) return ChunkContact::Fall;
    if(!(-into>=kCHUNK_MIN_BOUNCE)) return ChunkContact::Explode;
    if(settings.bounces>0 && bounced>=settings.bounces) return ChunkContact::Explode;
    for(int i=0;i<3;++i)
        velocity[i]=kCHUNK_FRICTION*(velocity[i]-into*normal[i])-settings.restitution*into*normal[i];
    return ChunkContact::Bounce;
}

class ChunkBounceHook {
public:
    using Rule=ChunkContact (*)(const Settings& settings,int bounced,float height,float ground,float radius,const float* normal,float* velocity);
    // RVA135272..13535a as the public 2.0.185 runs it: the contact test, the
    // ChunkExplodeHeight branch, the call to the end and the epilogue. The two
    // relocated absolutes (0.5f at RVA41d1d4, 1e-5f at RVA41d090) are checked
    // at the image's own address.
    static constexpr std::uint32_t kBLOCK=0x135272,kENTRY=0x1352f1,kRESUME=0x1352f9,kEPILOGUE=0x135353;
    static constexpr std::uint32_t kHALF=0x41d1d4,kEPSILON=0x41d090,kHALF_AT=0x65,kEPSILON_AT=0x83;
    static constexpr unsigned char kCONTACT[232]={
        0x8b,0x87,0x10,0x04,0x00,0x00,0x0f,0x57,0xc9,0x0f,0x57,0xdb,0x85,0xc0,0x74,0x08,
        0xf3,0x0f,0x10,0x98,0xd8,0x09,0x00,0x00,0xf3,0x0f,0x10,0xaf,0x24,0x03,0x00,0x00,
        0xf3,0x0f,0x10,0xa7,0x20,0x03,0x00,0x00,0x0f,0x28,0xc5,0xf3,0x0f,0x59,0x45,0xf8,
        0x0f,0x28,0xd4,0xf3,0x0f,0x59,0x55,0xf4,0xf3,0x0f,0x10,0xb7,0x28,0x03,0x00,0x00,
        0xf3,0x0f,0x58,0xd0,0x0f,0x28,0xc6,0xf3,0x0f,0x59,0x45,0xfc,0xf3,0x0f,0x58,0xd0,
        0x0f,0x2f,0xca,0x0f,0x86,0x88,0x00,0x00,0x00,0xf3,0x0f,0x10,0x43,0x4c,0x0f,0x28,
        0xcb,0xf3,0x0f,0x10,0x3d,0x00,0x00,0x00,0x00,0xf3,0x0f,0x58,0x4d,0x08,0xf3,0x0f,
        0x59,0xc7,0xf3,0x0f,0x58,0xc8,0x0f,0x2f,0x8f,0x84,0x00,0x00,0x00,0x76,0x62,0xf3,
        0x0f,0x10,0x05,0x00,0x00,0x00,0x00,0x0f,0x2f,0xc3,0x76,0x4b,0xf3,0x0f,0x10,0x45,
        0xf4,0xf3,0x0f,0x59,0xc2,0xf3,0x0f,0x59,0xe7,0xf3,0x0f,0x59,0xef,0xf3,0x0f,0x5c,
        0xe0,0xf3,0x0f,0x59,0xf7,0xf3,0x0f,0x10,0x45,0xf8,0xf3,0x0f,0x59,0xc2,0xf3,0x0f,
        0x11,0xa7,0x20,0x03,0x00,0x00,0xf3,0x0f,0x5c,0xe8,0xf3,0x0f,0x10,0x45,0xfc,0xf3,
        0x0f,0x59,0xc2,0xf3,0x0f,0x5c,0xf0,0xf3,0x0f,0x11,0xaf,0x24,0x03,0x00,0x00,0xf3,
        0x0f,0x11,0xb7,0x28,0x03,0x00,0x00,0x8b,0x07,0x8b,0xcf,0xff,0x90,0x2c,0x01,0x00,
        0x00,0x5f,0x5e,0x5b,0xc9,0xc2,0x04,0x00};
    // The contact block as this image must hold it.
    static void Expected(const unsigned char* image,unsigned char (&block)[sizeof(kCONTACT)]) {
        std::memcpy(block,kCONTACT,sizeof(block));
        const auto half=static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(image+kHALF));
        const auto epsilon=static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(image+kEPSILON));
        std::memcpy(block+kHALF_AT,&half,4);std::memcpy(block+kEPSILON_AT,&epsilon,4);
    }
private:
    using Site=vrv::nativepatch::PageTransaction<1,8>;
    static constexpr std::uint32_t kPAGE=kENTRY&~0xfffu;
    static constexpr size_t kSTUB=71;
    // Chunk's base constructor assigns its sequence at +0x2e0 (RVA1f1298)
    // and birth turn at +0x390 (RVA1f126b); Chunk itself uses that sequence
    // at RVA1353d8. Include both so recycled addresses start a fresh count.
    // Exact map keys preserve counts when many chunks touch in one step.
    struct Track { unsigned sequence=0; int birth=0,count=0; };
    inline static ChunkBounceHook* instance_=nullptr;
    Site site_{};
    unsigned char* image_=nullptr;   // the engine image the trampoline returns to
    unsigned char* code_=nullptr;    // the trampoline: built once, never freed
    Rule rule_=nullptr;
    Settings settings_{};
    bool liveExe_=false;
    DWORD mainThread_=0;
    volatile LONG calls_=0,offThread_=0;
    std::map<unsigned char*,Track> tracked_;
    int* Tracked(unsigned char* chunk) {
        if(settings_.bounces<=0) return nullptr;
        Track &t=tracked_[chunk];
        const unsigned sequence=*reinterpret_cast<const unsigned*>(chunk+0x2e0);
        const int birth=*reinterpret_cast<const int*>(chunk+0x390);
        if(t.sequence!=sequence || t.birth!=birth) t=Track{sequence,birth,0};
        return &t.count;
    }
    // EDI is the chunk, EBX the engine's simulation record (radius at +0x4c),
    // [EBP+8] the ground height and [EBP-0xc] the ground normal.
    static bool __cdecl Contact(unsigned char* chunk,const float* normal,const float* ground,const unsigned char* sim) {
        using vrv::messages::Readable;
        ChunkBounceHook* self=instance_;
        if(!self) return false;
        InterlockedIncrement(&self->calls_);
        if(GetCurrentThreadId()!=self->mainThread_) InterlockedIncrement(&self->offThread_);
        const Rule rule=self->rule_;
        if(!rule) return false;
        if(self->liveExe_) {
            if(reinterpret_cast<std::uintptr_t>(chunk)<0x10000u || reinterpret_cast<std::uintptr_t>(sim)<0x10000u) return false;
        } else if(!Readable(chunk,0x394) || !Readable(sim,0x50)) return false;
        int* bounced=nullptr;
        try { bounced=self->Tracked(chunk); }
        catch(const std::bad_alloc&) { return false; } // Keep the native end on allocation failure.
        const ChunkContact contact=rule(self->settings_,bounced?*bounced:0,
            *reinterpret_cast<const float*>(chunk+0x84),*ground,*reinterpret_cast<const float*>(sim+0x4c),
            normal,reinterpret_cast<float*>(chunk+0x320));
        if(contact==ChunkContact::Bounce && bounced) ++*bounced;
        if(contact==ChunkContact::Explode && bounced) self->tracked_.erase(chunk);
        return contact!=ChunkContact::Explode;
    }
    // Builds the trampoline for this engine image once, from the verified
    // contact block. Freeing it here is safe only because no site jumps to it yet.
    bool Trampoline(unsigned char* image,const unsigned char (&block)[sizeof(kCONTACT)]) {
        if(code_) return image_==image;
        HMODULE owner=nullptr;
        if(!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS|GET_MODULE_HANDLE_EX_FLAG_PIN,
            reinterpret_cast<LPCWSTR>(&Contact),&owner)) return false;
        auto* code=static_cast<unsigned char*>(VirtualAlloc(nullptr,kSTUB,MEM_RESERVE|MEM_COMMIT,PAGE_READWRITE));
        if(!code) return false;
        // Flags, all GPRs and an aligned FXSAVE area: the engine's XMM2..XMM7
        // (the speed into the ground, the speed, 0.5f) and x87 state stay live
        // for its own ChunkExplodeHeight branch.
        const unsigned char prefix[]={0x9c,0x60,0x8b,0xc5,0x8b,0xec,0x81,0xec,0x10,2,0,0,0x83,0xe4,0xf0,
            0x0f,0xae,4,0x24,0x53,0x8d,0x48,0x08,0x51,0x8d,0x48,0xf4,0x51,0x57,0xb8,0,0,0,0,0xff,0xd0,0x83,0xc4,0x10,
            0x0f,0xae,0x0c,0x24,0x8b,0xe5,0x84,0xc0,0x75,0x0f,0x61,0x9d};
        static_assert(sizeof(prefix)==51,"stub layout");
        std::memcpy(code,prefix,sizeof(prefix));
        const auto callback=reinterpret_cast<std::uintptr_t>(&Contact);std::memcpy(code+30,&callback,4);
        // Stock: the original MOVSS (an absolute address, valid anywhere),
        // back into the ChunkExplodeHeight branch.
        std::memcpy(code+51,block+(kENTRY-kBLOCK),8);vrv::messages::Jump(code+59,image+kRESUME);
        // Bounce or fall: the chunk lives on; leave through the epilogue.
        code[64]=0x61;code[65]=0x9d;vrv::messages::Jump(code+66,image+kEPILOGUE);
        DWORD old=0;
        if(!VirtualProtect(code,kSTUB,PAGE_EXECUTE_READ,&old) || !FlushInstructionCache(GetCurrentProcess(),code,kSTUB)) {
            VirtualFree(code,0,MEM_RELEASE);return false;
        }
        code_=code;image_=image;
        return true;
    }
public:
    ChunkBounceHook()=default;
    ChunkBounceHook(const ChunkBounceHook&)=delete;
    ChunkBounceHook& operator=(const ChunkBounceHook&)=delete;
    // InitialSetup and Load can share a live DLL: refresh both settings and
    // counts at that serialized boundary, including an in-session save load.
    // Remove drops the rule, its settings and counts; a verified hook it could
    // not take out (no write access) is armed again by Install without writing.
    bool StartMission(HMODULE module,Rule rule,const Settings& settings=Settings{}) {
        Remove();
        return Install(module,rule,settings);
    }
    bool Install(HMODULE module,Rule rule,const Settings& settings=Settings{}) {
        using vrv::messages::Readable;
        static_assert(sizeof(void*)==4,"Native chunk bounce hook requires x86");
        if(!rule || (instance_ && instance_!=this)) return false;
        const Settings wanted=Clamped(settings);
        vrv::nativepatch::LivePage io;
        if(site_.Applied()) {
            site_.Recover(io);
            if(site_.Applied() && !site_.Owes()) {
                if(reinterpret_cast<unsigned char*>(module)!=image_) return false;
                if(rule_) return rule_==rule && settings_.restitution==wanted.restitution && settings_.bounces==wanted.bounces;
                // A verified hook left in place (a removal without write
                // access) is armed again without writing.
                tracked_.clear();rule_=rule;settings_=wanted;mainThread_=GetCurrentThreadId();
                return true;
            }
        }
        // Settles what an earlier failure still owes; a Conflict stays.
        if(!Remove()) return false;
        auto* image=vrv::messages::VerifiedImage(module);
        if(!image) return false;
        unsigned char block[sizeof(kCONTACT)];Expected(image,block);
        if(!Readable(image+kBLOCK,sizeof(block)) || std::memcmp(image+kBLOCK,block,sizeof(block))) return false;
        MEMORY_BASIC_INFORMATION region={};
        if(!VirtualQuery(image+kENTRY,&region,sizeof(region)) ||
           !(region.Protect&(PAGE_EXECUTE_READ|PAGE_EXECUTE_READWRITE|PAGE_EXECUTE_WRITECOPY))) return false;
        if(!Trampoline(image,block)) return false;
        unsigned char patch[8]={0xe9,0,0,0,0,0x90,0x90,0x90};
        const auto relative=static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(code_)-
            reinterpret_cast<std::uintptr_t>(image+kENTRY+5));std::memcpy(patch+1,&relative,4);
        site_.Clear();
        if(!site_.AddKnown(image+kPAGE,kENTRY-kPAGE,block+(kENTRY-kBLOCK),patch,8)) return false;
        tracked_.clear();
        instance_=this;rule_=rule;settings_=wanted;mainThread_=GetCurrentThreadId();
        liveExe_=(module==GetModuleHandleW(nullptr));
        if(site_.Apply(io)) return true;
        rule_=nullptr;
        return false;
    }
    // True once the entry holds its stock bytes and nothing is owed. A
    // failure keeps the site (and its debts) for the next Remove or Install;
    // the rule is off either way.
    bool Remove() {
        rule_=nullptr;settings_=Settings{};tracked_.clear();
        if(site_.Idle()) return true;
        vrv::nativepatch::LivePage io;
        return site_.Revert(io) && site_.Idle();
    }
    // The entry holds the hook, or something is still owed or in conflict.
    bool Active() const {return !site_.Idle();}
    vrv::nativepatch::State Current() const {return site_.Current();}
    const Site& Transaction() const {return site_;}
    long Calls() const {return calls_;}
    long OffThreadCalls() const {return offThread_;}
};
inline ChunkBounceHook nativeChunkBounce;
} }
