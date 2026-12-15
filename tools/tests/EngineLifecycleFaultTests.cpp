// EngineEvents EventHook and VideoEditing Gate lifecycle under refused page
// calls (T-1109, audit VII wave II). Synthetic x86 sites execute the real
// trampolines. A refused unlock/flush/protection return at install/removal must
// leave no half-written site and settle at the next healed removal; the
// trampoline is never freed (D4); a foreign site is a permanent Conflict.
#include <Windows.h>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace fault {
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
#include "EngineEvents.h"
#include "EngineVideoEditing.h"
#undef VirtualProtect
#undef FlushInstructionCache

#ifdef VRV_LIFECYCLE_PREIMAGE
#define NEW_ONLY(statement)
#else
#define NEW_ONLY(statement) statement
#endif

using namespace vrv::engine185;
static int checks=0;
static void Check(bool ok,const char* what) {
    ++checks;
    if(!ok) {std::fprintf(stderr,"FAIL: %s\n",what);std::exit(1);}
}
static DWORD Protection(const void* at) {
    MEMORY_BASIC_INFORMATION region={};
    return VirtualQuery(at,&region,sizeof(region))?region.Protect:0;
}
static long observerCalls=0,predicateCalls=0;
static void __cdecl CountObserver(const Registers*) {++observerCalls;}
static bool __cdecl Predicate(const Registers*) {++predicateCalls;return false;}
static unsigned char* MakeImage() {
    auto* image=static_cast<unsigned char*>(VirtualAlloc(nullptr,vrv::messages::EngineImageSize,MEM_RESERVE,PAGE_NOACCESS));
    Check(image!=nullptr,"reserve synthetic engine image");
    Check(VirtualAlloc(image,4096,MEM_COMMIT,PAGE_READWRITE)!=nullptr,"commit PE headers");
    auto* dos=reinterpret_cast<IMAGE_DOS_HEADER*>(image);dos->e_magic=IMAGE_DOS_SIGNATURE;dos->e_lfanew=0x100;
    auto* nt=reinterpret_cast<IMAGE_NT_HEADERS32*>(image+0x100);nt->Signature=IMAGE_NT_SIGNATURE;
    nt->FileHeader.Machine=IMAGE_FILE_MACHINE_I386;nt->FileHeader.TimeDateStamp=vrv::messages::EngineTimestamp;
    nt->OptionalHeader.Magic=IMAGE_NT_OPTIONAL_HDR32_MAGIC;nt->OptionalHeader.SizeOfImage=vrv::messages::EngineImageSize;
    const unsigned char prologue[6]={0x55,0x8b,0xec,0x83,0xe4,0xf0};
    const unsigned char hookBody[]={0xb8,0x11,0x11,0x11,0x11,0x8b,0xe5,0x5d,0xc3};
    const unsigned char gateBody[]={0xb8,0x11,0x11,0x11,0x11,0x8b,0xe5,0x5d,0xc2,0x04,0x00};
    const DWORD rvas[]={0x1000u,0x3000u};
    for(DWORD rva : rvas) {
        auto* site=static_cast<unsigned char*>(VirtualAlloc(image+rva,4096,MEM_COMMIT,PAGE_READWRITE));
        Check(site!=nullptr,"commit a synthetic site page");
        std::memcpy(site,prologue,6);
        if(rva==0x3000) std::memcpy(site+6,gateBody,sizeof(gateBody));
        else std::memcpy(site+6,hookBody,sizeof(hookBody));
        DWORD old=0;Check(VirtualProtect(site,4096,PAGE_EXECUTE_READ,&old)!=FALSE,"protect the site page as engine code");
    }
    return image;
}
static void Poke(unsigned char* at,unsigned char value) {
    DWORD old=0;
    Check(VirtualProtect(at,1,PAGE_EXECUTE_READWRITE,&old)!=FALSE,"fixture unlocks a site byte");
    *at=value;
    DWORD ignored=0;
    Check(VirtualProtect(at,1,old,&ignored)!=FALSE,"fixture locks a site byte");
    FlushInstructionCache(GetCurrentProcess(),at,1);
}
static bool Hooked(unsigned char* site) {
    if(site[0]!=0xe9) return false;
    for(int i=5;i<6;++i) if(site[i]!=0x90) return false;
    return true;
}
static unsigned char* Target(unsigned char* site) {
    std::int32_t rel=0;std::memcpy(&rel,site+1,4);return site+5+rel;
}

int main() {
    auto* image=MakeImage();
    const auto module=reinterpret_cast<HMODULE>(image);
    auto* const hookSite=image+0x1000;
    const unsigned char prologue[6]={0x55,0x8b,0xec,0x83,0xe4,0xf0};
    const auto callHook=reinterpret_cast<int (__cdecl*)()>(hookSite);
    auto* const hookPage=image+0x1000;

    EventHook hook;
    Check(hook.Install(module,0x1000,prologue,6,&CountObserver),"EventHook installs");
    observerCalls=0;
    Check(callHook()==0x11111111&&observerCalls==1,"EventHook trampoline runs the observer and the original body");
    Check(hook.Remove()&&!std::memcmp(hookSite,prologue,6),"EventHook removal restores stock bytes");
    callHook();Check(observerCalls==1,"EventHook observer is off after removal");

    // Refused protection at install, settled by a healed removal.
    fault::restore={hookPage,0,-1};
    Check(!hook.Install(module,0x1000,prologue,6,&CountObserver),"EventHook install fails while its protection is refused");
    Check(!std::memcmp(hookSite,prologue,6)&&Protection(hookSite)==PAGE_EXECUTE_READWRITE,
        "a refused protection leaves stock bytes and the debt visible");
    fault::Heal();
    Check(hook.Remove(),"the healed EventHook removal settles the debt");
    Check(!std::memcmp(hookSite,prologue,6)&&Protection(hookSite)==PAGE_EXECUTE_READ,"EventHook settles with stock bytes and PAGE_EXECUTE_READ");

    // Refused protection in removal, settled by the next removal.
    Check(hook.Install(module,0x1000,prologue,6,&CountObserver),"EventHook installs again");
    fault::restore={hookPage,0,-1};
    Check(!hook.Remove()&&!std::memcmp(hookSite,prologue,6)&&Protection(hookSite)==PAGE_EXECUTE_READWRITE,
        "a refused removal keeps the debt");
    fault::Heal();
    Check(hook.Remove()&&Protection(hookSite)==PAGE_EXECUTE_READ,"the next removal settles it");

    // A flush refused at install is owed; a healed removal settles it.
    fault::flush={hookPage,0,-1};
    Check(!hook.Install(module,0x1000,prologue,6,&CountObserver),"EventHook install fails while its flush is refused");
    Check(!std::memcmp(hookSite,prologue,6),"a refused flush leaves the stock bytes");
    fault::Heal();
    Check(hook.Remove(),"the healed removal settles the flush debt");
    Check(!std::memcmp(hookSite,prologue,6)&&Protection(hookSite)==PAGE_EXECUTE_READ,"the flush debt settles to stock and read-only");

    // No write access keeps the hook; the next install takes it back.
    Check(hook.Install(module,0x1000,prologue,6,&CountObserver),"EventHook installs for the no-write case");
    fault::unlock={hookPage,0,-1};
    Check(!hook.Remove()&&Hooked(hookSite),"a removal without write access leaves the whole hook");
    fault::Heal();
    Check(hook.Install(module,0x1000,prologue,6,&CountObserver),"the next EventHook install takes it back");
    observerCalls=0;callHook();Check(observerCalls==1,"the retaken EventHook observer runs");
    Check(hook.Remove(),"the retaken EventHook removes");

    // D4: the trampoline is permanent and reused.
    Check(hook.Install(module,0x1000,prologue,6,&CountObserver),"EventHook installs for the trampoline check");
    unsigned char* hookCode=Target(hookSite);
    Check(hook.Remove(),"remove before the trampoline check");
    Check(Protection(hookCode)==PAGE_EXECUTE_READ,"a removed EventHook keeps its trampoline");
    Check(hook.Install(module,0x1000,prologue,6,&CountObserver)&&Target(hookSite)==hookCode,
        "a reinstalled EventHook reuses the trampoline");
    Check(hook.Remove(),"remove after the trampoline check");

    // Conflict is permanent.
    Check(hook.Install(module,0x1000,prologue,6,&CountObserver),"EventHook installs for the conflict check");
    Poke(hookSite+5,0xcc);
    Check(!hook.Remove()&&hookSite[5]==0xcc,"a foreign EventHook byte is never overwritten");
    Poke(hookSite+5,0x90);
    NEW_ONLY(Check(!hook.Remove()&&hook.Current()==vrv::nativepatch::State::Conflict,"the EventHook conflict stays"));
    Check(!hook.Install(module,0x1000,prologue,6,&CountObserver),"a conflicting EventHook is never rewritten");
    VirtualFree(image,0,MEM_RELEASE);

    image=MakeImage();
    auto* const gateModule=reinterpret_cast<HMODULE>(image);
    auto* const gate=image+0x3000;
    auto* const gatePage=gate;
    using GateCall=int (__thiscall*)(void*,void*);
    const auto callGateNow=reinterpret_cast<GateCall>(gate);
    vrv::video::Gate paint;
    Check(paint.Install(gateModule,0x3000,prologue,6,&Predicate),"Gate installs");
    predicateCalls=0;
    Check(callGateNow(reinterpret_cast<void*>(0x1234),nullptr)==0x11111111&&predicateCalls==1,"Gate trampoline runs the predicate and the original body");
    fault::restore={gatePage,0,-1};
    Check(!paint.Remove(),"a Gate removal with a refused protection is not done");
    fault::Heal();
    Check(paint.Remove(),"the healed Gate removal settles");
    Check(!std::memcmp(gate,prologue,6)&&Protection(gate)==PAGE_EXECUTE_READ,"Gate settles stock and read-only");
    Check(paint.Install(gateModule,0x3000,prologue,6,&Predicate),"Gate installs for the trampoline check");
    unsigned char* gateCode=Target(gate);
    Check(paint.Remove(),"Gate removes before the trampoline check");
    Check(Protection(gateCode)==PAGE_EXECUTE_READ,"a removed Gate keeps its trampoline");
    VirtualFree(image,0,MEM_RELEASE);
    std::printf("PASS: %d EventHook/Gate lifecycle checks (%d refused page calls).\n",checks,fault::refused);
}
