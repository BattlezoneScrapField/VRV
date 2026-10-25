#include "EngineWreck.h"
#include <cstdio>
#include <cstdlib>
#include <initializer_list>
using namespace vrv::messages;
static int checks=0,calls=0,seenHandle=0;
static bool owned=false;
static void Check(bool value,const char* why) {++checks;if(!value){std::fprintf(stderr,"FAIL: %s\n",why);std::exit(1);}}
static bool Decision(int handle) {
    ++calls;seenHandle=handle;
    // Deliberately destroy volatile FP state. A mid-function callback must
    // restore it even though ordinary function-call ABI permits clobbering.
    __asm {fninit}
    __asm {pxor xmm0,xmm0}
    return owned;
}
using Probe=unsigned int (__thiscall*)(void*);
static unsigned int Run(Probe fn,void* actor,float& popped) {
    const float sentinel[4]={1.25f,2.5f,3.75f,5.0f};
    unsigned int result=0;float value=0;
    __asm {
        mov ecx,actor
        lea eax,sentinel
        movups xmm0,[eax]
        fld1
        call fn
        mov result,eax
        fstp value
    }
    popped=value;return result;
}
int main() {
    auto* image=static_cast<unsigned char*>(VirtualAlloc(nullptr,EngineImageSize,MEM_RESERVE,PAGE_NOACCESS));
    Check(image!=nullptr,"reserve relocated engine");
    for(DWORD page:{0U,0x167000U,0x170000U}) Check(VirtualAlloc(image+page,4096,MEM_COMMIT,PAGE_EXECUTE_READWRITE)!=nullptr,"commit proof pages");
    auto* dos=reinterpret_cast<IMAGE_DOS_HEADER*>(image);dos->e_magic=IMAGE_DOS_SIGNATURE;dos->e_lfanew=0x100;
    auto* nt=reinterpret_cast<IMAGE_NT_HEADERS32*>(image+0x100);nt->Signature=IMAGE_NT_SIGNATURE;
    nt->FileHeader.Machine=IMAGE_FILE_MACHINE_I386;nt->FileHeader.TimeDateStamp=EngineTimestamp;
    nt->OptionalHeader.Magic=IMAGE_NT_OPTIONAL_HDR32_MAGIC;nt->OptionalHeader.SizeOfImage=EngineImageSize;
    const unsigned char parser[]={0x8d,0x87,0x76,0x17,0,0,0x50,0x68,0xa5,0xa7,0x24,0x2c};
    std::memcpy(image+0x170b1b,parser,sizeof(parser));
    auto* object=static_cast<unsigned char*>(VirtualAlloc(nullptr,4096,MEM_RESERVE|MEM_COMMIT,PAGE_READWRITE));
    auto* klass=static_cast<unsigned char*>(VirtualAlloc(nullptr,8192,MEM_RESERVE|MEM_COMMIT,PAGE_READWRITE));
    Check(object && klass,"allocate actor and cached prototype");
    *reinterpret_cast<int*>(object+0x2e0)=7;*reinterpret_cast<unsigned char**>(object+0x478)=klass;klass[0x1776]=1;
    auto* function=image+0x167d80;std::memset(function,0x90,80);
    const unsigned char prologue[]={0x53,0x56,0x8b,0xf1,0x8b,0x9e,0x78,4,0,0};
    std::memcpy(function,prologue,sizeof(prologue));
    const unsigned char compare[]={0x80,0xbb,0x76,0x17,0,0,0};std::memcpy(image+0x167db2,compare,sizeof(compare));
    // Record XMM0 inside the native function, then return the real native
    // nonzero/zero decision from the condition flags, without modifying them.
    const unsigned char finish[]={0x0f,0x11,0x86,0,5,0,0,0x0f,0x95,0xc0,0x0f,0xb6,0xc0,0x5e,0x5b,0xc3};
    std::memcpy(image+0x167db9,finish,sizeof(finish));FlushInstructionCache(GetCurrentProcess(),image,EngineImageSize);
    auto native=reinterpret_cast<Probe>(function);auto module=reinterpret_cast<HMODULE>(image);float popped=0;
    Check(Run(native,object,popped)==1 && popped==1,"unmodified cached class produces a stock crash");
    vrv::physics::WreckCrashHook hook;
    ++nt->FileHeader.TimeDateStamp;Check(!hook.Install(module,Decision),"unknown engine refuses");--nt->FileHeader.TimeDateStamp;
    image[0x170b1b]^=1;Check(!hook.Install(module,Decision),"wrong field parser signature refuses");image[0x170b1b]^=1;
    image[0x167db2]^=1;Check(!hook.Install(module,Decision),"conflicting native crash branch refuses");image[0x167db2]^=1;
    Check(hook.Install(module,Decision) && hook.Install(module,Decision),"guarded native branch installs idempotently");
    for(int cycle=0;cycle<8;++cycle) for(bool custom:{false,true}) for(int stock:{0,1}) {
        owned=custom;klass[0x1776]=static_cast<unsigned char>(stock);
        Check(Run(native,object,popped)==(custom?0U:stock),"only an owned custom wreck suppresses the stock crash decision");
        const float expected[4]={1.25f,2.5f,3.75f,5.0f};
        Check(popped==1 && !std::memcmp(object+0x500,expected,sizeof(expected)),"native x87 and SSE values survive the callback");
        Check(klass[0x1776]==stock && seenHandle==7,"shared class byte is unchanged and callback receives this actor handle");
    }
    const int before=calls;
    Check(hook.Remove() && hook.Remove(),"mission end removal is idempotent");
    Check(!std::memcmp(image+0x167db2,compare,sizeof(compare)),"restore exact native decision bytes");
    klass[0x1776]=1;Check(Run(native,object,popped)==1 && calls==before,"native behavior resumes without DLL callbacks");
    Check(hook.Install(module,Decision),"next mission can install again");
    unsigned char patch[7];std::memcpy(patch,image+0x167db2,7);image[0x167db2]^=1;
    Check(!hook.Remove(),"conflicting third-party patch is never overwritten");
    std::memcpy(image+0x167db2,patch,7);owned=true;
    Check(Run(native,object,popped)==1,"retained trampoline disables its callback after conflicting removal");
    Check(hook.Remove(),"owned patch can be restored safely after conflict is resolved");
    VirtualFree(klass,0,MEM_RELEASE);VirtualFree(object,0,MEM_RELEASE);VirtualFree(image,0,MEM_RELEASE);
    std::printf("PASS: %d native wreck crash ownership ABI checks.\n",checks);
}
