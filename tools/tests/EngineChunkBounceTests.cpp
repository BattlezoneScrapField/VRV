// Shipbits bounce (T-858) with the engine's real contact block and x86
// register/FP state.
//
// T-1107 (T-1106 wave III, defects D1/D2 in docs/NATIVE_PATCH_AUDIT.md): the
// entry page is committed PAGE_EXECUTE_READ like engine code, and the hook's
// VirtualProtect and FlushInstructionCache calls go through a fault injector
// (macros around the header include): a refused unlock, flush or protection
// return at install and in removal, transient and persistent. Whatever the
// hook leaves must still be its own, and once the fault heals one Remove must
// settle it with the exact stock bytes and PAGE_EXECUTE_READ. Built with
// VRV_CHUNK_PREIMAGE against the T-1106 header the fixture must fail.
#include <Windows.h>
#include <cstdint>
namespace fault {
// A rule refuses calls on one page: `skip` matching calls pass first, then
// `fail` calls are refused (-1: until healed). A refused call changes nothing.
struct Rule {const void* page=nullptr;int skip=0,fail=0;};
static Rule unlock,restore,flush;
static int refused=0;
static bool Hit(Rule& rule,const void* at) {
    if(!rule.fail) return false;
    if(rule.page && (reinterpret_cast<std::uintptr_t>(at)&~std::uintptr_t(0xfff))!=reinterpret_cast<std::uintptr_t>(rule.page)) return false;
    if(rule.skip>0) {--rule.skip;return false;}
    if(rule.fail>0) --rule.fail;
    ++refused;
    return true;
}
static void Heal() {unlock=restore=flush=Rule{};}
}
static BOOL WINAPI FaultVirtualProtect(LPVOID at,SIZE_T size,DWORD protection,PDWORD previous) {
    if(fault::Hit(protection==PAGE_EXECUTE_READWRITE?fault::unlock:fault::restore,at)) {SetLastError(ERROR_ACCESS_DENIED);return FALSE;}
    return VirtualProtect(at,size,protection,previous);
}
static BOOL WINAPI FaultFlushInstructionCache(HANDLE process,LPCVOID at,SIZE_T size) {
    if(fault::Hit(fault::flush,at)) {SetLastError(ERROR_ACCESS_DENIED);return FALSE;}
    return FlushInstructionCache(process,at,size);
}
#define VirtualProtect FaultVirtualProtect
#define FlushInstructionCache FaultFlushInstructionCache
#include "EngineChunkBounce.h"
#undef VirtualProtect
#undef FlushInstructionCache
#ifdef VRV_CHUNK_PREIMAGE
#define NEW_ONLY(statement)
#else
#define NEW_ONLY(statement) statement
#endif
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <initializer_list>
#include <string>
static std::wstring fixtureOutput;
static bool GetOutputPath(size_t& size,wchar_t* text) {
    if(fixtureOutput.empty()) {size=0;return false;}
    size=fixtureOutput.size()+1;
    if(text) wcscpy_s(text,size,fixtureOutput.c_str());
    return true;
}
#include "ChunkBounceProfile.h"
using namespace vrv::messages;
using vrv::physics::ChunkBounceHook;
using vrv::physics::ChunkContact;
using vrv::physics::Settings;
// Written behind the optimizer's back (from engine code the fixture calls through asm).
static int checks=0;
static volatile int rules=0,explosions=0;
static void Check(bool value,const char* why) {++checks;if(!value){std::fprintf(stderr,"FAIL: %s\n",why);std::exit(1);}}
static void __fastcall Explode(unsigned char*) {++explosions;}
// MSVC does not count a CALL inside __asm as clobbering XMM registers: once it
// inlined the asm, /O2 kept 1.0f in XMM2 across the engine block and the
// fixture failed, not the hook. Every asm helper is reached through a volatile
// pointer, so the ordinary x86 ABI (all XMM registers volatile) holds.
static void Clobber() {
    // Deliberately destroy volatile FP state: the engine's XMM2..XMM7 and its
    // x87 stack are live at the hook and must come back.
    __asm {fninit}
    __asm {pxor xmm2,xmm2}
    __asm {pxor xmm4,xmm4}
    __asm {pxor xmm7,xmm7}
}
static void (*volatile clobber)()=&Clobber;
static ChunkContact Rule(const Settings& settings,int bounced,float height,float ground,float radius,const float* normal,float* velocity) {
    ++rules;clobber();
    return vrv::physics::BounceChunk(settings,bounced,height,ground,radius,normal,velocity);
}
static ChunkContact Other(const Settings&,int,float,float,float,const float*,float*) {return ChunkContact::Explode;}

// The fixture's own prologue in front of the real contact block: the engine's
// frame (ground at [EBP+8], normal at [EBP-0xc]) from a probe record in EBX.
struct Probe {unsigned char sim[0x50];float ground,normal[3];};
using Step=void (__thiscall*)(void*,Probe*);
static Step step=nullptr;
static float RunStep(unsigned char* chunk,Probe* probe) {
    float value=0;Step fn=step;
    __asm {
        fld1
        push probe
        mov ecx,chunk
        call fn
        fstp value
    }
    return value;
}
static float (*volatile runStep)(unsigned char*,Probe*)=&RunStep;
static float Run(unsigned char* chunk,Probe* probe) {return runStep(chunk,probe);}
static float* Velocity(unsigned char* chunk) {return reinterpret_cast<float*>(chunk+0x320);}
static float& Height(unsigned char* chunk) {return *reinterpret_cast<float*>(chunk+0x84);}
static void Set(unsigned char* chunk,float x,float y,float z) {Velocity(chunk)[0]=x;Velocity(chunk)[1]=y;Velocity(chunk)[2]=z;}
static bool Near(float a,float b) {return std::fabs(a-b)<=1e-4f*(1.0f+std::fabs(b));}
// The fixture writes engine code itself through the real API (no faults).
static unsigned char* image=nullptr;
static void Poke(DWORD rva,const void* bytes,size_t size) {
    DWORD previous=0,ignored=0;
    Check(VirtualProtect(image+rva,size,PAGE_EXECUTE_READWRITE,&previous)!=FALSE,"fixture write access");
    std::memcpy(image+rva,bytes,size);
    Check(VirtualProtect(image+rva,size,previous,&ignored)!=FALSE && FlushInstructionCache(GetCurrentProcess(),image+rva,size)!=FALSE,"fixture protection back");
}
static void Flip(DWORD rva,unsigned char mask) {const unsigned char value=static_cast<unsigned char>(image[rva]^mask);Poke(rva,&value,1);}
static DWORD Protection(DWORD rva) {
    MEMORY_BASIC_INFORMATION region={};
    Check(VirtualQuery(image+rva,&region,sizeof(region))!=0,"query fixture page");
    return region.Protect;
}
static unsigned char stockBlock[sizeof(ChunkBounceHook::kCONTACT)];
static bool Stock() {return !std::memcmp(image+ChunkBounceHook::kBLOCK,stockBlock,sizeof(stockBlock));}
static bool Clean() {return Stock() && Protection(ChunkBounceHook::kENTRY)==PAGE_EXECUTE_READ;}
static bool Hooked() {const unsigned char* e=image+ChunkBounceHook::kENTRY;return e[0]==0xe9 && e[5]==0x90 && e[6]==0x90 && e[7]==0x90;}
static unsigned char* threadChunk=nullptr;
static Probe* threadProbe=nullptr;
static float threadResult=0;
static DWORD WINAPI OffThread(void*) {threadResult=Run(threadChunk,threadProbe);return 0;}

int main(int argc,char** argv) {
    Check(argc==2,"temporary profile argument");
    Check(Near(vrv::physics::ReadProfile().restitution,0.55f),"no profile keeps defaults");
    fixtureOutput=std::filesystem::path(argv[1]).wstring();
    const auto prefs=std::filesystem::path(fixtureOutput)/L"VRV-prefs.txt";
    std::filesystem::remove(prefs);
    auto write=[&](const char* text) {std::ofstream out(prefs,std::ios::binary);out<<text;Check(out.good(),"write temporary preferences");};
    Check(Near(vrv::physics::ReadProfile().restitution,0.55f) && vrv::physics::ReadProfile().bounces==0,"missing file keeps defaults");
    write("VRV-prefs 1\nchunk.bounce 90\nchunk.bounces 2\n");
    const Settings tuned=vrv::physics::ReadProfile();
    Check(Near(tuned.restitution,0.9f) && tuned.bounces==2,"read both settings from the profile file");
    write("VRV-prefs 1\nchunk.bounce 5\nchunk.bounces 8\n");
    Check(Near(vrv::physics::ReadProfile().restitution,0.05f) && vrv::physics::ReadProfile().bounces==8,"minimum restitution and maximum cap");
    write("VRV-prefs 1\nchunk.bounce 100\nchunk.bounces 0\n");
    Check(Near(vrv::physics::ReadProfile().restitution,1.0f) && vrv::physics::ReadProfile().bounces==0,"maximum restitution and speed-only cap");
    write("VRV-prefs 1\nchunk.bounce 101\nchunk.bounces -1\n");
    Check(Near(vrv::physics::ReadProfile().restitution,0.55f) && vrv::physics::ReadProfile().bounces==0,"invalid values retain defaults");
    write("VRV-prefs 1\nShowFPS 1\n");
    Check(Near(vrv::physics::ReadProfile().restitution,0.55f) && vrv::physics::ReadProfile().bounces==0,"older preferences keep defaults");
    write("another-file 1\nchunk.bounce 90\nchunk.bounces 2\n");
    Check(Near(vrv::physics::ReadProfile().restitution,0.55f) && vrv::physics::ReadProfile().bounces==0,"wrong file header keeps defaults");
    image=static_cast<unsigned char*>(VirtualAlloc(nullptr,EngineImageSize,MEM_RESERVE,PAGE_NOACCESS));
    Check(image!=nullptr,"reserve relocated engine");
    for(DWORD page:{0U,0x135000U,0x41d000U}) Check(VirtualAlloc(image+page,4096,MEM_COMMIT,PAGE_READWRITE)!=nullptr,"commit proof pages");
    auto* dos=reinterpret_cast<IMAGE_DOS_HEADER*>(image);dos->e_magic=IMAGE_DOS_SIGNATURE;dos->e_lfanew=0x100;
    auto* nt=reinterpret_cast<IMAGE_NT_HEADERS32*>(image+0x100);nt->Signature=IMAGE_NT_SIGNATURE;
    nt->FileHeader.Machine=IMAGE_FILE_MACHINE_I386;nt->FileHeader.TimeDateStamp=EngineTimestamp;
    nt->OptionalHeader.Magic=IMAGE_NT_OPTIONAL_HDR32_MAGIC;nt->OptionalHeader.SizeOfImage=EngineImageSize;
    const float half=0.5f,epsilon=1e-5f;
    std::memcpy(image+ChunkBounceHook::kHALF,&half,4);std::memcpy(image+ChunkBounceHook::kEPSILON,&epsilon,4);
    // The engine's contact block at its own address, its absolutes pointing
    // into this image, behind a prologue that ends exactly where it starts.
    unsigned char block[sizeof(ChunkBounceHook::kCONTACT)];ChunkBounceHook::Expected(image,block);
    std::memcpy(image+ChunkBounceHook::kBLOCK,block,sizeof(block));
    const unsigned char prologue[]={0x55,0x8b,0xec,0x83,0xec,0x0c,0x53,0x56,0x57,0x8b,0xf9,0x8b,0x5d,0x08,
        0x8b,0x43,0x50,0x89,0x45,0x08,0x8b,0x43,0x54,0x89,0x45,0xf4,0x8b,0x43,0x58,0x89,0x45,0xf8,0x8b,0x43,0x5c,0x89,0x45,0xfc};
    static_assert(sizeof(prologue)==38,"prologue ends at the contact block");
    std::memcpy(image+ChunkBounceHook::kBLOCK-sizeof(prologue),prologue,sizeof(prologue));
    std::memcpy(stockBlock,block,sizeof(block));
    // The entry page is engine code: execute and read only.
    DWORD ignored=0;
    Check(VirtualProtect(image+0x135000,4096,PAGE_EXECUTE_READ,&ignored)!=FALSE,"the entry page is engine code");
    FlushInstructionCache(GetCurrentProcess(),image,EngineImageSize);
    step=reinterpret_cast<Step>(image+ChunkBounceHook::kBLOCK-sizeof(prologue));

    auto* chunk=static_cast<unsigned char*>(VirtualAlloc(nullptr,4096,MEM_RESERVE|MEM_COMMIT,PAGE_READWRITE));
    auto* explosion=static_cast<unsigned char*>(VirtualAlloc(nullptr,4096,MEM_RESERVE|MEM_COMMIT,PAGE_READWRITE));
    auto* probe=static_cast<Probe*>(VirtualAlloc(nullptr,4096,MEM_RESERVE|MEM_COMMIT,PAGE_READWRITE));
    void* vtable[0x200/4]={};vtable[0x12c/4]=reinterpret_cast<void*>(&Explode);
    Check(chunk && explosion && probe,"allocate chunk, explosion class and probe");
    *reinterpret_cast<void***>(chunk)=vtable;*reinterpret_cast<unsigned char**>(chunk+0x410)=explosion;
    float& explodeHeight=*reinterpret_cast<float*>(explosion+0x9d8);
    float& radius=*reinterpret_cast<float*>(probe->sim+0x4c);
    radius=2.0f;probe->ground=10.0f;probe->normal[0]=0;probe->normal[1]=1;probe->normal[2]=0;
    const float touch=probe->ground+radius*0.5f; // 11

    // Stock, no hook: the first touch ends the chunk; with ChunkExplodeHeight
    // 0 the engine first writes 0.5v - n(v.n).
    explodeHeight=0;Height(chunk)=touch-0.1f;Set(chunk,2,-10,1);explosions=0;
    Check(Run(chunk,probe)==1 && explosions==1,"stock chunk explodes on its first touch");
    Check(Near(Velocity(chunk)[0],1) && Near(Velocity(chunk)[1],5) && Near(Velocity(chunk)[2],0.5f),"stock velocity write");

    ChunkBounceHook hook;auto module=reinterpret_cast<HMODULE>(image);
    ++nt->FileHeader.TimeDateStamp;Check(!hook.Install(module,Rule),"unknown engine refuses");--nt->FileHeader.TimeDateStamp;
    Flip(0x13534f,1);Check(!hook.Install(module,Rule),"different end call (vtable slot) refuses");Flip(0x13534f,1);
    Flip(ChunkBounceHook::kENTRY,1);Check(!hook.Install(module,Rule),"conflicting patch at the entry refuses");Flip(ChunkBounceHook::kENTRY,1);
    Flip(ChunkBounceHook::kBLOCK+ChunkBounceHook::kEPSILON_AT,4);Check(!hook.Install(module,Rule),"absolute not in this image refuses");
    Flip(ChunkBounceHook::kBLOCK+ChunkBounceHook::kEPSILON_AT,4);
    Check(!hook.Install(module,nullptr),"no rule refuses");
    Check(Clean(),"a refused install writes nothing and leaves the protection alone");

    // ---- T-1107 fault injection on the PAGE_EXECUTE_READ entry page --------
    {
        const void* page=image+0x135000;
        auto honest=[&](const char* why) {(void)why;NEW_ONLY(Check(Clean() || hook.Active(),why));};
        auto settled=[&](const char* why) {
            fault::Heal();
            Check(hook.Remove() && Clean(),why);
            NEW_ONLY(Check(!hook.Active() && hook.Current()==vrv::nativepatch::State::Inactive,"and the hook holds nothing afterwards"));
        };
        // 1. Install: the protection does not come back.
        fault::restore={page,0,-1};
        Check(!hook.Install(module,Rule),"install fails when its protection cannot come back");
        Check(Stock(),"and its bytes went back to stock");
        honest("a protection left writable at install stays owed");
        NEW_ONLY(Check(hook.Current()==vrv::nativepatch::State::Pending,"and the hook says what it owes"));
        settled("a refused protection at install is settled by the next removal");
        // 2. Install: the flush is refused.
        fault::flush={page,0,-1};
        Check(!hook.Install(module,Rule) && Stock(),"install fails when the flush is refused, bytes back to stock");
        NEW_ONLY(Check(hook.Active(),"a refused flush at install stays owed"));
        settled("a refused flush at install is settled by the next removal");
        // 3. Install: write access refused, nothing written.
        fault::unlock={page,0,-1};
        Check(!hook.Install(module,Rule) && Clean(),"refused write access writes nothing");
        NEW_ONLY(Check(!hook.Active(),"and leaves nothing owed"));
        settled("nothing to settle after refused write access");
        // 4. Install: one transient refusal of the protection is retried.
        fault::restore={page,0,1};
        Check(hook.Install(module,Rule) && Hooked() && Protection(ChunkBounceHook::kENTRY)==PAGE_EXECUTE_READ,
            "a transient protection refusal is retried at install");
        settled("the hook installed after a retry removes exactly");
        // 5. Removal: the protection does not come back.
        Check(hook.Install(module,Rule),"install for the removal cases");
        fault::restore={page,0,-1};
        Check(!hook.Remove() && Stock(),"removal fails when its protection cannot come back, stock bytes back");
        honest("a protection left writable at removal stays owed");
        Check(!hook.Remove(),"and a second removal does not claim success while it is owed");
        settled("a refused protection at removal is settled once it heals");
        // 6. Removal: the flush is refused.
        Check(hook.Install(module,Rule),"install again");
        fault::flush={page,0,-1};
        Check(!hook.Remove(),"removal fails when the flush is refused");
        NEW_ONLY(Check(hook.Active(),"a refused flush at removal stays owed"));
        settled("a refused flush at removal is settled once it heals");
        // 7. Removal: write access refused; the hook stays, its rule off.
        Check(hook.Install(module,Rule),"install again");
        fault::unlock={page,0,-1};
        Check(!hook.Remove() && Hooked(),"removal without write access keeps the hook bytes");
        NEW_ONLY(Check(hook.Active() && hook.Current()==vrv::nativepatch::State::Active,"and reports them as its own"));
        explodeHeight=0;Height(chunk)=touch-0.1f;Set(chunk,2,-10,1);explosions=0;rules=0;
        Check(Run(chunk,probe)==1 && explosions==1 && rules==0,"a hook that could not be removed no longer asks the rule");
        NEW_ONLY(Height(chunk)=touch-0.1f;Set(chunk,2,-10,1);explosions=0;
            Check(hook.Install(module,Rule) && Run(chunk,probe)==1 && explosions==0 && rules==1,
            "a verified hook left in place is armed again by the next install"));
        NEW_ONLY(Height(chunk)=touch-0.1f;Set(chunk,2,-10,1);explosions=0;
            Check(hook.StartMission(module,Rule,Settings{0.9f,0}) && Run(chunk,probe)==1 && explosions==0 && Near(Velocity(chunk)[1],9.0f),
            "a mission start refreshes the settings of a hook it could not take out"));
        settled("the hook is removed once write access heals");
        // 8. Install after an install that left a debt.
        fault::restore={page,0,-1};
        Check(!hook.Install(module,Rule),"an install that leaves a debt");
        fault::Heal();
        Check(hook.Install(module,Rule) && Hooked() && Protection(ChunkBounceHook::kENTRY)==PAGE_EXECUTE_READ,"the next install settles the debt and installs");
        settled("and removes exactly");
#ifndef VRV_CHUNK_PREIMAGE
        // 9. Adversarial schedule (T-1107 VERIFY): every kind of call, refused
        // from its n-th occurrence for 1, 2, 3 or all later calls, across one
        // install and one removal. The site is never half written, a hook in
        // the image is always owned, the rule is live exactly when the install
        // succeeded, and once the fault heals one Remove settles it.
        {
            int schedules=0;
            for(fault::Rule* kind:{&fault::unlock,&fault::restore,&fault::flush})
            for(int skip=0;skip<6;++skip) for(int fail:{1,2,3,-1}) {
                ++schedules;
                *kind=fault::Rule{page,skip,fail};
                const bool installed=hook.Install(module,Rule);
                Check(Stock() || Hooked(),"a schedule never leaves the site half written");
                Check(!Hooked() || hook.Active(),"a hook in the image is always owned");
                explodeHeight=0;Height(chunk)=touch-0.1f;Set(chunk,2,-10,1);explosions=0;
                const int asked=rules;
                Check(Run(chunk,probe)==1 && (installed?(explosions==0 && rules==asked+1):(explosions==1 && rules==asked)),
                    "the rule is live exactly when the install reported success");
                hook.Remove();
                Check(Stock() || Hooked(),"a removal never leaves the site half written");
                Check(!Hooked() || hook.Active(),"a hook left by a removal is still owned");
                Height(chunk)=touch-0.1f;Set(chunk,2,-10,1);explosions=0;
                const int after=rules;
                Check(Run(chunk,probe)==1 && explosions==1 && rules==after,"after a removal, even a failed one, the rule is off");
                settled("every schedule settles once the fault heals");
            }
            std::printf("adversarial: %d fault schedules across install and removal settle exactly\n",schedules);
        }
#endif
        std::printf("faults: %d calls refused; every byte and protection the hook changed stays its own and settles exactly\n",fault::refused);
    }
    Check(hook.Install(module,Rule) && hook.Install(module,Rule),"guarded contact installs idempotently");
    Check(!hook.Install(module,Other),"a second rule never replaces the first");
    ChunkBounceHook second;Check(!second.Install(module,Rule),"one hook per process");
    Check(image[ChunkBounceHook::kENTRY]==0xe9,"entry jumps to the trampoline");

    for(int cycle=0;cycle<4;++cycle) {
        // A hard hit bounces: no end, v' = 0.75(v - n(v.n)) - 0.55 n(v.n).
        explodeHeight=0;Height(chunk)=touch-0.1f;Set(chunk,2,-10,1);explosions=0;rules=0;
        Check(Run(chunk,probe)==1,"x87 survives a bounce");
        Check(explosions==0 && rules==1,"a hard hit bounces instead of exploding");
        Check(Near(Velocity(chunk)[0],1.5f) && Near(Velocity(chunk)[1],5.5f) && Near(Velocity(chunk)[2],0.75f),"bounce velocity");
        // A slow hit takes the stock end, with the engine's own XMM values.
        Set(chunk,2,-3,1);
        Check(Run(chunk,probe)==1,"x87 survives the stock end");
        Check(explosions==1 && rules==2,"a slow hit explodes");
        Check(Near(Velocity(chunk)[0],1) && Near(Velocity(chunk)[1],1.5f) && Near(Velocity(chunk)[2],0.5f),
            "the engine's XMM2..XMM7 survive the rule: stock velocity write after it");
        // Inside a ChunkExplodeHeight band, above the ground: it falls on.
        explodeHeight=3;Height(chunk)=touch+1;Set(chunk,0,-6,0);explosions=0;
        Check(Run(chunk,probe)==1 && explosions==0 && rules==3,"a chunk above the ground in its explode band falls on");
        Check(Velocity(chunk)[1]==-6,"falling chunk keeps its velocity");
        // On the ground with ChunkExplodeHeight: a slow hit is the stock end, no velocity write.
        Height(chunk)=touch;Set(chunk,0,-2,0);
        Check(Run(chunk,probe)==1 && explosions==1 && rules==4 && Velocity(chunk)[1]==-2,"slow hit with explode height is the stock end");
        // The engine never asks for a chunk leaving the ground or above its band.
        explodeHeight=0;Height(chunk)=touch-0.1f;Set(chunk,0,5,0);explosions=0;
        Check(Run(chunk,probe)==1 && explosions==0 && rules==4,"a chunk moving away is not asked");
        Height(chunk)=touch+0.5f;Set(chunk,0,-20,0);
        Check(Run(chunk,probe)==1 && explosions==0 && rules==4,"a chunk in the air is not asked");
    }

    // A chunk dropped from 10 m over flat ground, stepped like the engine
    // (position by velocity, then gravity -12.5): a few bounces, then its end.
    for(float dt:{0.033f,0.05f,0.1f}) {
        explodeHeight=0;Height(chunk)=touch+10;Set(chunk,1,0,0);explosions=0;
        int bounces=0,steps=0;float last=0;
        while(!explosions && steps<2000) {
            Height(chunk)+=Velocity(chunk)[1]*dt;Velocity(chunk)[1]-=12.5f*dt;++steps;
            const float before=Velocity(chunk)[1];
            Run(chunk,probe);
            if(!explosions && before<0 && Velocity(chunk)[1]>0) {++bounces;last=Velocity(chunk)[1];}
        }
        std::printf("drop from 10 m, step %.3f s: %d bounces, last %.2f m/s up, end after %d steps\n",dt,bounces,last,steps);
        Check(explosions==1 && bounces>=2 && bounces<=4,"a 10 m drop bounces two to four times and then ends");
    }

    // T-859: the player's settings (Ctrl+. > Bulletholes). A bounce leaves
    // with its own share of the hit speed, and a cap ends the chunk.
    Check(hook.Remove(),"remove before the tuned install");
    Check(hook.Install(module,Rule,tuned),"install settings read from the profile file");
    Check(hook.Install(module,Rule,Settings{0.9f,2}),"the same settings are idempotent");
    Check(!hook.Install(module,Rule,Settings{0.5f,2}),"different settings never reuse the installed trampoline");
    {   // The page's 90 percent: 0.75(v - n(v.n)) - 0.9 n(v.n) = 9 m/s up from 10.
        explodeHeight=0;Height(chunk)=touch-0.1f;Set(chunk,2,-10,1);explosions=0;
        Check(Run(chunk,probe)==1 && explosions==0 && Near(Velocity(chunk)[1],9.0f),"the tuned restitution writes its own bounce");
        // The page's two bounces: the third contact is the stock end.
        Set(chunk,0,-10,0);Check(Run(chunk,probe)==1 && explosions==0,"the second bounce under the cap bounces");
        Set(chunk,0,-10,0);Check(Run(chunk,probe)==1 && explosions==1,"the cap ends the chunk on its next contact");
        // A new chunk (a fresh address) starts its own count.
        auto* other=static_cast<unsigned char*>(VirtualAlloc(nullptr,4096,MEM_RESERVE|MEM_COMMIT,PAGE_READWRITE));
        Check(other!=nullptr,"allocate a second chunk");
        *reinterpret_cast<void***>(other)=vtable;*reinterpret_cast<unsigned char**>(other+0x410)=explosion;
        Height(other)=touch-0.1f;Set(other,0,-10,0);explosions=0;
        Check(Run(other,probe)==1 && explosions==0,"another chunk's count is its own");
        VirtualFree(other,0,MEM_RELEASE);
    }
    {
        auto* pair=static_cast<unsigned char*>(VirtualAlloc(nullptr,8192,MEM_RESERVE|MEM_COMMIT,PAGE_READWRITE));
        Check(pair!=nullptr,"allocate chunks whose old table slots collide");
        for(int i=0;i<2;++i) {
            auto* c=pair+i*4096;
            *reinterpret_cast<void***>(c)=vtable;*reinterpret_cast<unsigned char**>(c+0x410)=explosion;
            *reinterpret_cast<unsigned*>(c+0x2e0)=100+i;
            Height(c)=touch-0.1f;
        }
        for(int hit=0;hit<3;++hit) for(int i=0;i<2;++i) {
            auto* c=pair+i*4096;Set(c,0,-10,0);explosions=0;
            Check(Run(c,probe)==1 && explosions==(hit==2?1:0),"interleaved chunks retain independent caps");
        }
        auto* c=pair;
        Set(c,0,-10,0);explosions=0;Run(c,probe);
        ++*reinterpret_cast<unsigned*>(c+0x2e0);
        for(int hit=0;hit<3;++hit) {
            Set(c,0,-10,0);explosions=0;
            Check(Run(c,probe)==1 && explosions==(hit==2?1:0),"recycled address with new sequence starts fresh");
        }
        Set(c,0,-10,0);Run(c,probe);
        ++*reinterpret_cast<int*>(c+0x390);
        for(int hit=0;hit<3;++hit) {
            Set(c,0,-10,0);explosions=0;
            Check(Run(c,probe)==1 && explosions==(hit==2?1:0),"new birth turn starts fresh even if a sequence is restored");
        }
        VirtualFree(pair,0,MEM_RELEASE);
    }
    write("VRV-prefs 1\nchunk.bounce 60\nchunk.bounces 1\n");
    const Settings loaded=vrv::physics::ReadProfile();
    Check(hook.StartMission(module,Rule,loaded),"mission load replaces the old settings");
    Height(chunk)=touch-0.1f;Set(chunk,0,-10,0);explosions=0;
    Check(Run(chunk,probe)==1 && explosions==0 && Near(Velocity(chunk)[1],6.0f),"loaded profile changes restitution");
    Set(chunk,0,-10,0);
    Check(Run(chunk,probe)==1 && explosions==1,"loaded profile changes the cap");
    Set(chunk,0,-10,0);Run(chunk,probe);
    Check(hook.StartMission(module,Rule,loaded),"same-settings load refreshes the hook");
    Set(chunk,0,-10,0);explosions=0;
    Check(Run(chunk,probe)==1 && explosions==0,"same-settings load resets old counts");
    Check(hook.Remove(),"remove the tuned install");

    // D4 evidence: contacts off the installing thread are counted.
    Check(hook.Install(module,Rule),"the default settings install again");
    NEW_ONLY(Check(hook.Calls()>0 && hook.OffThreadCalls()==0,"contacts on the installing thread are counted as such"));
    threadChunk=chunk;threadProbe=probe;explodeHeight=0;Height(chunk)=touch-0.1f;Set(chunk,2,-10,1);explosions=0;
    {
        HANDLE worker=CreateThread(nullptr,0,OffThread,nullptr,0,nullptr);
        Check(worker && WaitForSingleObject(worker,10000)==WAIT_OBJECT_0 && threadResult==1,"a contact on another thread");
        CloseHandle(worker);
    }
    NEW_ONLY(Check(hook.OffThreadCalls()==1,"is counted off the main thread"));
    unsigned char first[8];std::memcpy(first,image+ChunkBounceHook::kENTRY,8);

    // Mission end.
    const int asked=rules;
    Check(hook.Remove() && hook.Remove(),"mission end removal is idempotent");
    Check(!std::memcmp(image+ChunkBounceHook::kBLOCK,block,sizeof(block)),"restore the exact native bytes");
    Height(chunk)=touch-0.1f;Set(chunk,2,-10,1);explosions=0;
    Check(Run(chunk,probe)==1 && explosions==1 && rules==asked,"native behavior resumes without DLL callbacks");
    Check(Clean(),"restore the page protection");
    Check(hook.Install(module,Rule),"next mission can install again");
    unsigned char patch[8];std::memcpy(patch,image+ChunkBounceHook::kENTRY,8);
    NEW_ONLY(Check(!std::memcmp(patch,first,8),"the trampoline is built once and reused, never freed under a thread inside it"));
    Flip(ChunkBounceHook::kENTRY+7,1);
    Check(!hook.Remove(),"a conflicting third-party patch is never overwritten");
    Check(image[ChunkBounceHook::kENTRY+7]==(patch[7]^1) && Protection(ChunkBounceHook::kENTRY)==PAGE_EXECUTE_READ,
        "the foreign byte and the page protection stay");
    Poke(ChunkBounceHook::kENTRY,patch,8);explosions=0;Set(chunk,2,-10,1);
    Check(Run(chunk,probe)==1 && explosions==1 && rules==asked,"the retained trampoline is stock after a refused removal");
    NEW_ONLY(Check(!hook.Remove() && hook.Current()==vrv::nativepatch::State::Conflict && Hooked(),
        "a site seen changed by another writer is never written again, even when it looks like the hook again"));
    NEW_ONLY(Check(!hook.Install(module,Rule),"and the hook does not install over it"));

    // The rule alone.
    const Settings stock;
    float n[3]={0,1,0},v[3]={0,-10,0};
    Check(vrv::physics::BounceChunk(stock,0,10.0f,10.0f,0.0f,n,v)==ChunkContact::Bounce && Near(v[1],5.5f),"rule: hard hit bounces");
    v[0]=0;v[1]=NAN;v[2]=0;Check(vrv::physics::BounceChunk(stock,0,10.0f,10.0f,0.0f,n,v)==ChunkContact::Explode,"rule: NaN is the stock end");
    v[1]=-4.9f;Check(vrv::physics::BounceChunk(stock,0,10.0f,10.0f,0.0f,n,v)==ChunkContact::Explode && v[1]==-4.9f,"rule: below the bounce speed ends");
    v[1]=-5.0f;Check(vrv::physics::BounceChunk(stock,0,10.0f,10.0f,0.0f,n,v)==ChunkContact::Bounce,"rule: at the bounce speed bounces");
    const float slope=std::sqrt(0.5f);float m[3]={slope,slope,0},w[3]={0,-10,0};
    Check(vrv::physics::BounceChunk(stock,0,10.0f,10.0f,0.0f,m,w)==ChunkContact::Bounce && w[0]>0 && w[0]*m[0]+w[1]*m[1]>0,"rule: a slope throws it off the slope");
    // T-859: the page's ranges are clamped and a cap of n allows n bounces.
    Check(Near(vrv::physics::Clamped(Settings{2.0f,0}).restitution,1.0f) &&
        Near(vrv::physics::Clamped(Settings{-1.0f,0}).restitution,vrv::physics::kCHUNK_MIN_RESTITUTION) &&
        vrv::physics::Clamped(Settings{0.5f,-3}).bounces==0 &&
        vrv::physics::Clamped(Settings{0.5f,99}).bounces==vrv::physics::kCHUNK_MAX_BOUNCES,"settings: the page's ranges clamp");
    v[1]=-10.0f;Check(vrv::physics::BounceChunk(Settings{0.55f,2},2,10.0f,10.0f,0.0f,n,v)==ChunkContact::Explode && v[1]==-10.0f,"rule: the cap ends the chunk at the last counted bounce");
    v[1]=-10.0f;Check(vrv::physics::BounceChunk(Settings{0.55f,2},1,10.0f,10.0f,0.0f,n,v)==ChunkContact::Bounce,"rule: under the cap it bounces");
    VirtualFree(probe,0,MEM_RELEASE);VirtualFree(explosion,0,MEM_RELEASE);VirtualFree(chunk,0,MEM_RELEASE);VirtualFree(image,0,MEM_RELEASE);
    std::printf("PASS: %d native chunk bounce ABI checks.\n",checks);
    return 0;
}
