#include "EngineCommandMarker.h"
#include <cstdio>
#include <cstdlib>
#include <limits>

enum ObjectInfoType {Get_Weapon0Config=10};
static int fixtureWorld=0,player=42,fixtureMask=1,weaponSlot=0;
static bool alive=true;
static int GetCurWorld() {return fixtureWorld;}
static int GetPlayerHandle() {return player;}
static bool IsAround(int owner) {return owner==42;}
static bool IsAlive2(int) {return alive;}
static long GetWeaponMask(int) {return fixtureMask;}
static bool GetObjInfo(int,ObjectInfoType slot,char* name) {
    strcpy_s(name,64,int(slot)==Get_Weapon0Config+weaponSlot?"vrv_glmsl":"gmini");return true;
}
static int IFace_GetInteger(const char*) {return 0;}
static bool IFace_IsActive(const char*) {return false;}
#include "EngineLaserRocket.h"

static int checks=0;
#define CHECK(x) do {if(!(x)) {std::printf("FAIL %s:%d: %s\n",__FILE__,__LINE__,#x);std::exit(1);}++checks;} while(0)
static unsigned char* entry=nullptr;
__declspec(noinline) static unsigned RunGate(unsigned char* missile,unsigned flags) {
    unsigned result=0;
    __asm {
        push esi
        sub esp,16
        mov esi,missile
        mov eax,flags
        push eax
        popfd
        call dword ptr [entry]
        mov result,eax
        add esp,16
        pop esi
    }
    return result;
}

int main() {
    using namespace vrv::laserrocket;
    using vrv::engine185::Registers;
    auto* fake=static_cast<unsigned char*>(VirtualAlloc(nullptr,vrv::messages::EngineImageSize,MEM_RESERVE|MEM_COMMIT,PAGE_EXECUTE_READWRITE));
    CHECK(fake);
    auto* dos=reinterpret_cast<IMAGE_DOS_HEADER*>(fake);dos->e_magic=IMAGE_DOS_SIGNATURE;dos->e_lfanew=0x80;
    auto* nt=reinterpret_cast<IMAGE_NT_HEADERS32*>(fake+0x80);nt->Signature=IMAGE_NT_SIGNATURE;
    nt->FileHeader.Machine=IMAGE_FILE_MACHINE_I386;nt->FileHeader.TimeDateStamp=vrv::messages::EngineTimestamp;
    nt->OptionalHeader.Magic=IMAGE_NT_OPTIONAL_HDR32_MAGIC;nt->OptionalHeader.SizeOfImage=vrv::messages::EngineImageSize;
    unsigned char registry[]={0x8b,0xc1,0x8b,0x0d,0,0,0,0,0xc3};
    const auto operand=reinterpret_cast<std::uintptr_t>(fake+0x100);
    std::memcpy(registry+4,&operand,4);
    std::memcpy(fake+0x14f032,registry,sizeof(registry));std::memcpy(fake+0x14f047,registry,sizeof(registry));
    const unsigned char gate[]={0x8b,0x86,0x1c,0x04,0,0,0x89,0x44,0x24,0x0c,0x9c,0x58,0xc3};
    const unsigned char aim[]={0xf3,0x0f,0x10,0x44,0x24,0x70};
    const unsigned char finish[]={0x8b,0x8c,0x24,0x9c,0,0,0};
    const unsigned char trace[]={0x8d,0x44,0x24,0x20,0x56};
    std::memcpy(fake+0x23d267,gate,sizeof(gate));std::memcpy(fake+0x23d3ed,aim,sizeof(aim));
    std::memcpy(fake+0x23d4b8,finish,sizeof(finish));std::memcpy(fake+0x23d319,trace,sizeof(trace));
    unsigned char clock[0x64]={};*reinterpret_cast<unsigned*>(clock+0x60)=123;
    *reinterpret_cast<unsigned char**>(fake+0x4c8e18)=clock;
    alignas(16) unsigned char missile[0x440]={},kind[0xa8]={};
    strcpy_s(reinterpret_cast<char*>(kind+0x68),64,"vrv_lmsl");
    *reinterpret_cast<unsigned char**>(missile+0x41c)=kind;
    *reinterpret_cast<int*>(missile+0x2e0)=7;*reinterpret_cast<int*>(missile+0x2e4)=42;
    CHECK(Install(reinterpret_cast<HMODULE>(fake)));
    CHECK(overlayRegistered);entry=fake+0x23d267;
    // Execute the actual generated x86 trampoline and original MOV replay.
    // Rising/level-flight JBE flags must now permit steering for this weapon.
    CHECK((RunGate(missile,0x243)&0x41)==0);
    CHECK((RunGate(missile,0x202)&0x41)==0);
    auto* flight=Find(reinterpret_cast<std::uintptr_t>(missile),0);
    CHECK(flight && flight->sequence==7 && flight->tick==123 && !flight->surface);
    // Every vrv_lmsl guides; the local player's weapon selection only gates the dot.
    strcpy_s(reinterpret_cast<char*>(kind+0x68),64,"laserrocket");
    CHECK((RunGate(missile,0x243)&0x41)==0x41); // Native stock behavior unchanged.
    strcpy_s(reinterpret_cast<char*>(kind+0x68),64,"vrv_lmsl");
    fixtureMask=4;weaponSlot=2;CHECK((RunGate(missile,0x243)&0x41)==0);
    // The native trace stores the surface distance at [esp+0x58] and its hit
    // flag at [esp+0x17] when the LaserSim hook runs at 0x23d319.
    alignas(16) unsigned char stack[0xa0]={};
    *reinterpret_cast<Vector3*>(stack+0x70)={0,0,1};
    *reinterpret_cast<Vector3*>(stack+0x80)={10,20,30};
    *reinterpret_cast<float*>(stack+0x58)=80;
    stack[0x17]=1;
    Registers saved{};saved.esi=reinterpret_cast<unsigned>(missile);saved.esp=reinterpret_cast<unsigned>(stack)-4;
    Trace(&saved);flight=Find(saved.esi,0);
    CHECK(flight && flight->traced && flight->traceDistance==80);
    Aim(&saved);flight=Find(saved.esi,0);
    CHECK(flight && flight->surface);CHECK(flight->point.x==10 && flight->point.y==20 && flight->point.z==110);
    CHECK(*reinterpret_cast<float*>(stack+0x4c)==80);
    // TargetScan may have replaced the native distance with an object centre;
    // Aim restores the surface trace for both steering and the dot.
    *reinterpret_cast<float*>(stack+0x4c)=42;
    Aim(&saved);flight=Find(saved.esi,0);
    CHECK(flight && flight->surface && flight->point.z==110);
    CHECK(*reinterpret_cast<float*>(stack+0x4c)==80);
    // No surface under the ray: fly straight along the aim, never onto an
    // object the scan happened to find, and show no dot.
    stack[0x17]=0;
    Trace(&saved);Aim(&saved);flight=Find(saved.esi,0);
    CHECK(flight && !flight->surface && !flight->traced);
    CHECK(flight->point.z==330);
    CHECK(*reinterpret_cast<float*>(stack+0x4c)==300);
    // A new surface trace takes over again.
    stack[0x17]=1;*reinterpret_cast<float*>(stack+0x58)=80;
    Trace(&saved);Aim(&saved);flight=Find(saved.esi,0);
    CHECK(flight && flight->surface && flight->point.z==110);
    // Native distance garbage no longer changes the guided point.
    *reinterpret_cast<float*>(stack+0x4c)=std::numeric_limits<float>::quiet_NaN();
    Aim(&saved);flight=Find(saved.esi,0);
    CHECK(flight && flight->surface && flight->point.z==110);
    Finish(&saved);CHECK(Find(saved.esi,0));
    // Missiles on different prediction worlds cannot share visual identities.
    fixtureWorld=1;RunGate(missile,0x243);CHECK(Find(saved.esi,1) && !Find(saved.esi,1)->surface);
    CHECK(Find(saved.esi,0)->surface);fixtureWorld=0;
    *reinterpret_cast<int*>(missile+0x2e0)=8;Finish(&saved);CHECK(!Find(saved.esi,0));
    CHECK(Find(saved.esi,1));
    // Lost ray hit is cleared every simulation step; sky never leaves an old dot.
    RunGate(missile,0x243);flight=Find(saved.esi,0);CHECK(flight && !flight->surface);
    CHECK(Remove());CHECK(!overlayRegistered && !image && !Find(saved.esi,1));
    CHECK(!std::memcmp(fake+0x23d267,gate,10));CHECK(!std::memcmp(fake+0x23d3ed,aim,6));
    CHECK(!std::memcmp(fake+0x23d4b8,finish,7));CHECK(!std::memcmp(fake+0x23d319,trace,5));
    fake[0x23d3ed]^=1;CHECK(!Install(reinterpret_cast<HMODULE>(fake)));
    CHECK(!overlayRegistered && !image);CHECK(!std::memcmp(fake+0x23d267,gate,10));
    CHECK(Remove());VirtualFree(fake,0,MEM_RELEASE);
    std::printf("PASS: %d native laser rocket checks.\n",checks);
}
