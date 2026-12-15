// Native wreck crash decision (RVA 0x153046) with real x86 register and FP
// state: only an owned custom wreck suppresses the stock crash, and x87/SSE
// values survive the mid-function callback.
//
// T-1107 (T-1106 wave III, defects D1/D2 in docs/NATIVE_PATCH_AUDIT.md): the
// site page is committed PAGE_EXECUTE_READ like engine code, and the hook's
// VirtualProtect and FlushInstructionCache calls go through a fault injector
// (macros around the header include): a refused unlock, flush or protection
// return at install and in removal, transient and persistent. Whatever the
// hook leaves (a byte or a page protection) must still be its own, and once
// the fault heals one Remove must settle it with the exact stock bytes and
// PAGE_EXECUTE_READ. Built with VRV_WRECK_PREIMAGE against the T-1106 header
// (a failed restore makes Remove take RWX for the original protection and
// forget the site) the fixture must fail.
#include <Windows.h>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <initializer_list>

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
#include "EngineWreck.h"
#undef VirtualProtect
#undef FlushInstructionCache

#ifdef VRV_WRECK_PREIMAGE
#define NEW_ONLY(statement)
#else
#define NEW_ONLY(statement) statement
#endif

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
static Probe threadFn=nullptr;
static void* threadActor=nullptr;
static unsigned int threadResult=0;
static DWORD WINAPI OffThread(void*) {float value=0;threadResult=Run(threadFn,threadActor,value);return 0;}

constexpr DWORD kSite=0x153046,kSitePage=0x153000;
constexpr DWORD kCode=PAGE_EXECUTE_READ;
static const unsigned char compare[]={0x80,0xba,0xf5,0x16,0,0,0};
static unsigned char* image=nullptr;
static vrv::physics::WreckCrashHook hook;
// The fixture writes engine code itself through the real API (no faults).
static void Poke(DWORD rva,const void* bytes,size_t size) {
    DWORD previous=0,ignored=0;
    Check(VirtualProtect(image+rva,size,PAGE_EXECUTE_READWRITE,&previous)!=FALSE,"fixture write access");
    std::memcpy(image+rva,bytes,size);
    Check(VirtualProtect(image+rva,size,previous,&ignored)!=FALSE && FlushInstructionCache(GetCurrentProcess(),image+rva,size)!=FALSE,"fixture protection back");
}
static DWORD Protection(DWORD rva) {
    MEMORY_BASIC_INFORMATION region={};
    Check(VirtualQuery(image+rva,&region,sizeof(region))!=0,"query fixture page");
    return region.Protect;
}
static bool Stock() {return !std::memcmp(image+kSite,compare,sizeof(compare));}
static bool Clean() {return Stock() && Protection(kSite)==kCode;}
static bool Hooked() {return image[kSite]==0xe9 && image[kSite+5]==0x90 && image[kSite+6]==0x90;}
// Whatever the hook left in the image is still reported as its own.
static void Honest(const char* why) {
    (void)why;
    NEW_ONLY(Check(Clean() || hook.Active(),why));
}
// The fault heals: one Remove settles every byte and debt, exactly.
static void Settled(const char* why) {
    fault::Heal();
    Check(hook.Remove() && Clean(),why);
    NEW_ONLY(Check(!hook.Active() && hook.Current()==vrv::nativepatch::State::Inactive,"and the hook holds nothing afterwards"));
}

int main() {
    image=static_cast<unsigned char*>(VirtualAlloc(nullptr,EngineImageSize,MEM_RESERVE,PAGE_NOACCESS));
    Check(image!=nullptr,"reserve relocated engine");
    for(DWORD page:std::initializer_list<DWORD>{0,kSitePage,0x15b000}) Check(VirtualAlloc(image+page,4096,MEM_COMMIT,PAGE_READWRITE)!=nullptr,"commit proof pages");
    auto* dos=reinterpret_cast<IMAGE_DOS_HEADER*>(image);dos->e_magic=IMAGE_DOS_SIGNATURE;dos->e_lfanew=0x100;
    auto* nt=reinterpret_cast<IMAGE_NT_HEADERS32*>(image+0x100);nt->Signature=IMAGE_NT_SIGNATURE;
    nt->FileHeader.Machine=IMAGE_FILE_MACHINE_I386;nt->FileHeader.TimeDateStamp=EngineTimestamp;
    nt->OptionalHeader.Magic=IMAGE_NT_OPTIONAL_HDR32_MAGIC;nt->OptionalHeader.SizeOfImage=EngineImageSize;
    const unsigned char parser[]={0x8d,0x87,0xf5,0x16,0,0,0x50,0x68,0xa5,0xa7,0x24,0x2c};
    std::memcpy(image+0x15b801,parser,sizeof(parser));
    auto* object=static_cast<unsigned char*>(VirtualAlloc(nullptr,4096,MEM_RESERVE|MEM_COMMIT,PAGE_READWRITE));
    auto* klass=static_cast<unsigned char*>(VirtualAlloc(nullptr,8192,MEM_RESERVE|MEM_COMMIT,PAGE_READWRITE));
    Check(object && klass,"allocate actor and cached prototype");
    *reinterpret_cast<int*>(object+0x2e0)=7;*reinterpret_cast<unsigned char**>(object+0x478)=klass;klass[0x16f5]=1;
    auto* function=image+0x153014;std::memset(function,0x90,80);
    const unsigned char prologue[]={0x53,0x56,0x8b,0xf1,0x8b,0x96,0x78,4,0,0};
    std::memcpy(function,prologue,sizeof(prologue));
    std::memcpy(image+kSite,compare,sizeof(compare));
    // Record XMM0 inside the native function, then return the real native
    // nonzero/zero decision from the condition flags, without modifying them.
    const unsigned char finish[]={0x0f,0x11,0x86,0,5,0,0,0x0f,0x95,0xc0,0x0f,0xb6,0xc0,0x5e,0x5b,0xc3};
    std::memcpy(image+0x15304d,finish,sizeof(finish));
    // The site page is engine code: execute and read only.
    DWORD ignored=0;
    Check(VirtualProtect(image+kSitePage,4096,kCode,&ignored)!=FALSE,"the site page is engine code");
    Check(FlushInstructionCache(GetCurrentProcess(),image+kSitePage,4096)!=FALSE,"fixture code visible");
    auto native=reinterpret_cast<Probe>(function);auto module=reinterpret_cast<HMODULE>(image);float popped=0;
    Check(Run(native,object,popped)==1 && popped==1,"unmodified cached class produces a stock crash");
    ++nt->FileHeader.TimeDateStamp;Check(!hook.Install(module,Decision),"unknown engine refuses");--nt->FileHeader.TimeDateStamp;
    image[0x15b801]^=1;Check(!hook.Install(module,Decision),"wrong field parser signature refuses");image[0x15b801]^=1;
    const unsigned char flipped=static_cast<unsigned char>(image[kSite]^1);Poke(kSite,&flipped,1);
    Check(!hook.Install(module,Decision),"conflicting native crash branch refuses");Poke(kSite,compare,1);
    Check(Clean(),"a refused install writes nothing and leaves the protection alone");

    // ---- T-1107 fault injection on the PAGE_EXECUTE_READ site page ---------
    const void* page=image+kSitePage;
    // 1. Install: the protection does not come back.
    fault::restore={page,0,-1};
    Check(!hook.Install(module,Decision),"install fails when its protection cannot come back");
    Check(Stock(),"and its bytes went back to stock");
    Honest("a protection left writable at install stays owed");
    NEW_ONLY(Check(hook.Current()==vrv::nativepatch::State::Pending,"and the hook says what it owes"));
    Settled("a refused protection at install is settled by the next removal");
    // 2. Install: the flush is refused.
    fault::flush={page,0,-1};
    Check(!hook.Install(module,Decision),"install fails when the flush is refused");
    Check(Stock(),"and its bytes went back to stock");
    NEW_ONLY(Check(hook.Active(),"a refused flush at install stays owed"));
    Settled("a refused flush at install is settled by the next removal");
    // 3. Install: write access refused, nothing written.
    fault::unlock={page,0,-1};
    Check(!hook.Install(module,Decision) && Clean(),"refused write access writes nothing");
    NEW_ONLY(Check(!hook.Active(),"and leaves nothing owed"));
    Settled("nothing to settle after refused write access");
    // 4. Install: one transient refusal of the protection is retried.
    fault::restore={page,0,1};
    Check(hook.Install(module,Decision),"a transient protection refusal is retried at install");
    Check(Hooked() && Protection(kSite)==kCode,"and the site carries the hook on a protected page");
    Settled("the hook installed after a retry removes exactly");
    // 5. Removal: the protection does not come back.
    Check(hook.Install(module,Decision),"install for the removal cases");
    fault::restore={page,0,-1};
    Check(!hook.Remove(),"removal fails when its protection cannot come back");
    Check(Stock(),"and the stock bytes are back");
    Honest("a protection left writable at removal stays owed");
    Check(!hook.Remove(),"and a second removal does not claim success while it is owed");
    Settled("a refused protection at removal is settled once it heals");
    // 6. Removal: the flush is refused.
    Check(hook.Install(module,Decision),"install again");
    fault::flush={page,0,-1};
    Check(!hook.Remove(),"removal fails when the flush is refused");
    NEW_ONLY(Check(hook.Active(),"a refused flush at removal stays owed"));
    Settled("a refused flush at removal is settled once it heals");
    // 7. Removal: write access refused; the hook stays, its callback off.
    Check(hook.Install(module,Decision),"install again");
    fault::unlock={page,0,-1};
    Check(!hook.Remove() && Hooked(),"removal without write access keeps the hook bytes");
    NEW_ONLY(Check(hook.Active() && hook.Current()==vrv::nativepatch::State::Active,"and reports them as its own"));
    owned=true;klass[0x16f5]=1;
    const int quiet=calls;
    Check(Run(native,object,popped)==1 && calls==quiet,"a hook that could not be removed no longer asks the mission DLL");
    // The next mission finds its verified hook still in place and arms it
    // again without writing (write access is still refused).
    NEW_ONLY(Check(hook.Install(module,Decision) && Run(native,object,popped)==0 && calls==quiet+1,
        "a verified hook left in place is armed again by the next install"));
    Settled("the hook is removed once write access heals");
    // 8. Install after an install that left a debt.
    fault::restore={page,0,-1};
    Check(!hook.Install(module,Decision),"an install that leaves a debt");
    fault::Heal();
    Check(hook.Install(module,Decision) && Hooked() && Protection(kSite)==kCode,"the next install settles the debt and installs");
    Settled("and removes exactly");
    // 9. Adversarial schedule (T-1107 VERIFY): every kind of call, refused
    // from its n-th occurrence for 1, 2, 3 or all later calls, across one
    // install and one removal. Whatever each step returns, the site is never
    // half written, a hook in the image is always owned and inert unless the
    // install succeeded, and once the fault heals one Remove settles it.
#ifndef VRV_WRECK_PREIMAGE
    {
        int schedules=0;
        for(fault::Rule* kind:{&fault::unlock,&fault::restore,&fault::flush})
        for(int skip=0;skip<6;++skip) for(int fail:{1,2,3,-1}) {
            ++schedules;
            *kind=fault::Rule{page,skip,fail};
            const bool installed=hook.Install(module,Decision);
            Check(Stock() || Hooked(),"a schedule never leaves the site half written");
            Check(!Hooked() || hook.Active(),"a hook in the image is always owned");
            owned=true;klass[0x16f5]=1;
            const int asked=calls;
            const unsigned int stock=Run(native,object,popped);
            Check(installed?(stock==0 && calls==asked+1):(stock==1 && calls==asked),
                "the callback is live exactly when the install reported success");
            hook.Remove();
            Check(Stock() || Hooked(),"a removal never leaves the site half written");
            Check(!Hooked() || hook.Active(),"a hook left by a removal is still owned");
            const int after=calls;
            Check(Run(native,object,popped)==1 && calls==after,"after a removal, even a failed one, the callback is off");
            Settled("every schedule settles once the fault heals");
        }
        std::printf("adversarial: %d fault schedules across install and removal settle exactly\n",schedules);
    }
#endif
    std::printf("faults: %d calls refused; every byte and protection the hook changed stays its own and settles exactly\n",fault::refused);

    // ---- Behaviour and ABI --------------------------------------------------
    Check(hook.Install(module,Decision) && hook.Install(module,Decision),"guarded native branch installs idempotently");
    Check(Protection(kSite)==kCode,"the code page keeps its protection");
    for(int cycle=0;cycle<8;++cycle) for(bool custom:{false,true}) for(int stock:{0,1}) {
        owned=custom;klass[0x16f5]=static_cast<unsigned char>(stock);
        Check(Run(native,object,popped)==(custom?0U:stock),"only an owned custom wreck suppresses the stock crash decision");
        const float expected[4]={1.25f,2.5f,3.75f,5.0f};
        Check(popped==1 && !std::memcmp(object+0x500,expected,sizeof(expected)),"native x87 and SSE values survive the callback");
        Check(klass[0x16f5]==stock && seenHandle==7,"shared class byte is unchanged and callback receives this actor handle");
    }
    // D4 evidence: the hook counts decisions taken off the thread that
    // installed it (a trampoline freed under such a thread would crash it).
    NEW_ONLY(Check(hook.OffThreadCalls()==0 && hook.Calls()>=32,"decisions on the installing thread are counted as such"));
    threadFn=native;threadActor=object;owned=false;klass[0x16f5]=1;
    HANDLE worker=CreateThread(nullptr,0,OffThread,nullptr,0,nullptr);
    Check(worker && WaitForSingleObject(worker,10000)==WAIT_OBJECT_0 && threadResult==1,"a decision on another thread");
    CloseHandle(worker);
    NEW_ONLY(Check(hook.OffThreadCalls()==1,"is counted off the main thread"));
    unsigned char first[7];std::memcpy(first,image+kSite,7);
    const int before=calls;
    Check(hook.Remove() && hook.Remove(),"mission end removal is idempotent");
    Check(Clean(),"restore exact native decision bytes and protection");
    klass[0x16f5]=1;Check(Run(native,object,popped)==1 && calls==before,"native behavior resumes without DLL callbacks");

    // ---- Last: another writer changes the site ------------------------------
    Check(hook.Install(module,Decision),"next mission can install again");
    unsigned char patch[7];std::memcpy(patch,image+kSite,7);
    NEW_ONLY(Check(!std::memcmp(patch,first,7),"the trampoline is built once and reused, never freed under a thread inside it"));
    const unsigned char foreign=static_cast<unsigned char>(patch[0]^1);Poke(kSite,&foreign,1);
    Check(!hook.Remove(),"conflicting third-party patch is never overwritten");
    Check(image[kSite]==foreign,"the foreign byte stays");
    Check(Protection(kSite)==kCode,"and the page keeps its protection");
    Poke(kSite,patch,7);owned=true;
    Check(Run(native,object,popped)==1,"retained trampoline disables its callback after conflicting removal");
    NEW_ONLY(Check(!hook.Remove() && hook.Current()==vrv::nativepatch::State::Conflict && Hooked(),
        "a site seen changed by another writer is never written again, even when it looks like the hook again"));
    NEW_ONLY(Check(!hook.Install(module,Decision),"and the hook does not install over it"));
    VirtualFree(klass,0,MEM_RELEASE);VirtualFree(object,0,MEM_RELEASE);
    std::printf("PASS: %d native wreck crash ownership ABI checks.\n",checks);
    // Explicit: with /O2 the inline-asm probe is inlined into main, and MSVC
    // then returns whatever EAX holds (printf's count) instead of zero.
    return 0;
}
