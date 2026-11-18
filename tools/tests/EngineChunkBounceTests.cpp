#include "EngineChunkBounce.h"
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
    auto* image=static_cast<unsigned char*>(VirtualAlloc(nullptr,EngineImageSize,MEM_RESERVE,PAGE_NOACCESS));
    Check(image!=nullptr,"reserve relocated engine");
    for(DWORD page:{0U,0x135000U,0x41d000U}) Check(VirtualAlloc(image+page,4096,MEM_COMMIT,PAGE_EXECUTE_READWRITE)!=nullptr,"commit proof pages");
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
    image[0x13534f]^=1;Check(!hook.Install(module,Rule),"different end call (vtable slot) refuses");image[0x13534f]^=1;
    image[ChunkBounceHook::kENTRY]^=1;Check(!hook.Install(module,Rule),"conflicting patch at the entry refuses");image[ChunkBounceHook::kENTRY]^=1;
    image[ChunkBounceHook::kBLOCK+ChunkBounceHook::kEPSILON_AT]^=4;Check(!hook.Install(module,Rule),"absolute not in this image refuses");
    image[ChunkBounceHook::kBLOCK+ChunkBounceHook::kEPSILON_AT]^=4;
    Check(!hook.Install(module,nullptr),"no rule refuses");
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

    // Mission end.
    Check(hook.Install(module,Rule),"the default settings install again");
    const int asked=rules;
    Check(hook.Remove() && hook.Remove(),"mission end removal is idempotent");
    Check(!std::memcmp(image+ChunkBounceHook::kBLOCK,block,sizeof(block)),"restore the exact native bytes");
    Height(chunk)=touch-0.1f;Set(chunk,2,-10,1);explosions=0;
    Check(Run(chunk,probe)==1 && explosions==1 && rules==asked,"native behavior resumes without DLL callbacks");
    Check(hook.Install(module,Rule),"next mission can install again");
    unsigned char patch[8];std::memcpy(patch,image+ChunkBounceHook::kENTRY,8);image[ChunkBounceHook::kENTRY+7]^=1;
    Check(!hook.Remove(),"a conflicting third-party patch is never overwritten");
    std::memcpy(image+ChunkBounceHook::kENTRY,patch,8);explosions=0;Set(chunk,2,-10,1);
    Check(Run(chunk,probe)==1 && explosions==1 && rules==asked,"the retained trampoline is stock after a refused removal");
    Check(hook.Remove(),"the owned patch restores once the conflict is gone");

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
}
