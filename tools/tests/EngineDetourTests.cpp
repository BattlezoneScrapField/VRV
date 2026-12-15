// Satellite RTS engine detours: the InlineDetour6 and MidFunctionObserver6
// hooks against synthetic x86 engine pages.
//
// T-1108 (T-1106 wave III, defects D1-D4 in docs/NATIVE_PATCH_AUDIT.md): the
// site pages are PAGE_EXECUTE_READ like engine code, and the hooks'
// VirtualProtect and FlushInstructionCache calls go through a fault injector
// (macros around the header include): a refused unlock, flush or protection
// return at install and in removal, transient and persistent. A hook never
// leaves a half-written site, and once the fault heals one Remove settles it
// with the exact stock bytes and PAGE_EXECUTE_READ. Built with
// VRV_DETOUR_PREIMAGE against the T-1107 implementation the fixture must fail
// (that code takes RWX for the original protection after a refused restore,
// forgets the site after a failed removal and frees the trampoline).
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
#include "EngineDetour.h"
#undef VirtualProtect
#undef FlushInstructionCache

#ifdef VRV_DETOUR_PREIMAGE
#define NEW_ONLY(statement)
#else
#define NEW_ONLY(statement) statement
#endif

using namespace vrv::enginehook;
static int checks=0;
static void Check(bool ok,const char* label)
{
    ++checks;
    if(!ok) {std::fprintf(stderr,"FAIL: %s\n",label);std::exit(1);}
}
static DWORD Protection(const void* at)
{
    MEMORY_BASIC_INFORMATION region={};
    return VirtualQuery(at,&region,sizeof(region))?region.Protect:0;
}

static unsigned char* g_bridge=nullptr;
static volatile LONG g_detourCalls=0;
static long g_midCalls=0;
static void __cdecl MidObserver() {++g_midCalls;}
static int __cdecl CountingDetour()
{
    InterlockedIncrement(&g_detourCalls);
    auto original=reinterpret_cast<int (__cdecl*)()>(g_bridge);
    return original?original()+0x1000:0;
}
static const void* const kDetour=reinterpret_cast<const void*>(&CountingDetour);

struct Site {unsigned char* at;size_t wide;const unsigned char* original;};
static bool Stock(const Site& s) {return !std::memcmp(s.at,s.original,s.wide);}
static bool Hooked(const Site& s)
{
    if(s.at[0]!=0xe9) return false;
    for(size_t i=5;i<s.wide;++i) if(s.at[i]!=0x90) return false;
    return true;
}
static bool Settled(const Site& s) {return Stock(s)&&Protection(s.at)==PAGE_EXECUTE_READ;}
static unsigned char* JumpTarget(const Site& s)
{
    std::int32_t relative=0;std::memcpy(&relative,s.at+1,4);
    return s.at+5+relative;
}

static void Expect(bool ok,const char* target,const char* label,const char* suffix="")
{
    char text[256];sprintf_s(text,"%s: %s%s",target,label,suffix);Check(ok,text);
}
static void Whole(const Site& s,const char* target,const char* label) {Expect(Stock(s)||Hooked(s),target,label);}
static void AllSettled(const Site& s,const char* target,const char* label) {Expect(Settled(s),target,label);}

static void InlineScenarios(InlineDetour6& hook,const Site& site,unsigned char* page)
{
    const char* name="inline detour";
    // 1. The protection return is refused for good at install.
    fault::restore=fault::Rule{page,0,-1};
    Expect(!hook.Install(site.at,site.original,kDetour),name,"install fails while its page protection cannot be given back");
    Whole(site,name,"a failed install leaves no half-written site");
    Expect(Protection(site.at)==PAGE_EXECUTE_READWRITE,name,"the refused protection is still owed to the page");
    fault::Heal();
    Expect(hook.Remove(),name,"the removal after a refused protection succeeds once healed");
    AllSettled(site,name,"a refused protection at install is settled by the next removal");
    // 2. One flush refused at install.
    fault::flush=fault::Rule{page,0,1};
    if(hook.Install(site.at,site.original,kDetour)) Expect(Hooked(site),name,"an install that survived a refused flush holds its jump");
    else Whole(site,name,"an install failed by a flush leaves no half-written site");
    fault::Heal();
    Expect(hook.Remove(),name,"the removal after a refused flush succeeds");
    AllSettled(site,name,"a refused flush at install is settled by the next removal");
    // 3. No write access at install: nothing is written.
    fault::unlock=fault::Rule{page,0,-1};
    Expect(!hook.Install(site.at,site.original,kDetour),name,"install fails without write access");
    AllSettled(site,name,"a refused unlock at install writes nothing");
    fault::Heal();
    Expect(hook.Remove(),name,"nothing is owed after a refused unlock");
    // 4. The protection return is refused for good in removal.
    Expect(hook.Install(site.at,site.original,kDetour),name,"install on a healthy page");
    fault::restore=fault::Rule{page,0,-1};
    Expect(!hook.Remove(),name,"removal reports a protection it could not give back");
    Whole(site,name,"a failed removal leaves no half-written site");
    Expect(Protection(site.at)==PAGE_EXECUTE_READWRITE,name,"a failed removal leaves the protection owed");
    fault::Heal();
    Expect(hook.Remove(),name,"the next removal succeeds once healed");
    AllSettled(site,name,"a refused protection at removal is settled by the next removal");
    // 5. No write access in removal: the jump stays whole and is taken back.
    Expect(hook.Install(site.at,site.original,kDetour),name,"install for a removal without write access");
    fault::unlock=fault::Rule{page,0,-1};
    Expect(!hook.Remove(),name,"removal without write access reports failure");
    Expect(Hooked(site),name,"the jump it could not take out is still the whole jump");
    fault::Heal();
    Expect(hook.Install(site.at,site.original,kDetour),name,"the next install takes the hook left in place back");
    Expect(Hooked(site),name,"the hook taken back holds its jump");
    Expect(hook.Remove(),name,"and is removed");
    AllSettled(site,name,"a removal without write access is settled by the next removal");
    // 6. An install after a debt settles it first.
    fault::restore=fault::Rule{page,0,-1};
    Expect(!hook.Install(site.at,site.original,kDetour),name,"install leaves a debt");
    fault::Heal();
    Expect(hook.Install(site.at,site.original,kDetour),name,"an install after a debt settles it and installs");
    Expect(Hooked(site),name,"the install after a debt holds its jump");
    Expect(hook.Remove(),name,"removal after the settled debt");
    AllSettled(site,name,"an install after a debt leaves nothing owed");
}

static void MidScenarios(MidFunctionObserver6& hook,const Site& site,unsigned char* page)
{
    const char* name="mid-function observer";
    // 1. The protection return is refused for good at install.
    fault::restore=fault::Rule{page,0,-1};
    Expect(!hook.Install(site.at,site.original,&MidObserver),name,"install fails while its page protection cannot be given back");
    Whole(site,name,"a failed install leaves no half-written site");
    Expect(Protection(site.at)==PAGE_EXECUTE_READWRITE,name,"the refused protection is still owed to the page");
    fault::Heal();
    Expect(hook.Remove(),name,"the removal after a refused protection succeeds once healed");
    AllSettled(site,name,"a refused protection at install is settled by the next removal");
    // 2. No write access at install: nothing is written.
    fault::unlock=fault::Rule{page,0,-1};
    Expect(!hook.Install(site.at,site.original,&MidObserver),name,"install fails without write access");
    AllSettled(site,name,"a refused unlock at install writes nothing");
    fault::Heal();
    Expect(hook.Remove(),name,"nothing is owed after a refused unlock");
    // 3. The protection return is refused for good in removal.
    Expect(hook.Install(site.at,site.original,&MidObserver),name,"install on a healthy page");
    fault::restore=fault::Rule{page,0,-1};
    Expect(!hook.Remove(),name,"removal reports a protection it could not give back");
    Whole(site,name,"a failed removal leaves no half-written site");
    Expect(Protection(site.at)==PAGE_EXECUTE_READWRITE,name,"a failed removal leaves the protection owed");
    fault::Heal();
    Expect(hook.Remove(),name,"the next removal succeeds once healed");
    AllSettled(site,name,"a refused protection at removal is settled by the next removal");
    // 4. The observer runs on the installed path and stops on removal.
    Expect(hook.Install(site.at,site.original,&MidObserver),name,"install for the round-trip check");
    g_midCalls=0;
    Check(reinterpret_cast<int (__cdecl*)()>(site.at)()==0x11111111,"the observed function still returns its own value");
    Check(g_midCalls==1,"the observer runs once on the installed path");
    Expect(hook.Remove(),name,"remove after the round-trip check");
    Check(reinterpret_cast<int (__cdecl*)()>(site.at)()==0x11111111,"the stock function still returns its own value");
    Check(g_midCalls==1,"the observer is off after removal");
    AllSettled(site,name,"the round-trip check leaves the site settled");
}

static DWORD WINAPI CallTarget(LPVOID argument)
{
    auto* fn=reinterpret_cast<int (__cdecl*)()>(argument);
    return static_cast<DWORD>(fn());
}

int main()
{
    // Inline detour target: the standard six-byte prologue and a real body.
    auto* inlinePage=static_cast<unsigned char*>(VirtualAlloc(nullptr,4096,MEM_COMMIT|MEM_RESERVE,PAGE_READWRITE));
    Check(inlinePage!=nullptr,"allocate the inline detour page");
    unsigned char inlineStock[6]={0x55,0x8b,0xec,0x83,0xe4,0xf0};
    std::memcpy(inlinePage,inlineStock,sizeof(inlineStock));
    const unsigned char inlineBody[]={0xb8,0x11,0x11,0x11,0x11,0x8b,0xe5,0x5d,0xc3};
    std::memcpy(inlinePage+6,inlineBody,sizeof(inlineBody));
    DWORD previous=0;
    Check(VirtualProtect(inlinePage,4096,PAGE_EXECUTE_READ,&previous)!=FALSE,"protect the inline detour page as engine code");
    const Site inlineSite{inlinePage,sizeof(inlineStock),inlineStock};
    Check(Settled(inlineSite),"the inline detour site starts stock and PAGE_EXECUTE_READ");
    Check(reinterpret_cast<int (__cdecl*)()>(inlinePage)()==0x11111111,"the stock inline target returns its own value");

    InlineDetour6 hook;
    Check(hook.Install(inlinePage,inlineStock,kDetour),"the production inline detour installs");
    Check(hook.bridge!=nullptr,"the detour exposes its original-instructions bridge");
    g_bridge=hook.bridge;
    Check(Hooked(inlineSite)&&Protection(inlinePage)==PAGE_EXECUTE_READ,"the installed site holds one jump on a read-only page");
    g_detourCalls=0;
    Check(reinterpret_cast<int (__cdecl*)()>(inlinePage)()==0x11111111+0x1000,"the detour reaches the relocated original instructions");
    Check(g_detourCalls==1,"the detour ran once");
    Check(hook.Install(inlinePage,inlineStock,kDetour),"repeated install is idempotent");
    Check(hook.Remove()&&Settled(inlineSite),"remove restores the exact stock site");
    g_detourCalls=0;
    Check(reinterpret_cast<int (__cdecl*)()>(inlinePage)()==0x11111111&&g_detourCalls==0,"stock target runs without the detour after removal");
    Check(hook.Install(inlinePage,inlineStock,kDetour)&&hook.Remove(),"the detour reinstalls and removes");

    InlineScenarios(hook,inlineSite,inlinePage);

    // D4: the bridge is built once and never freed.
    Check(hook.Install(inlinePage,inlineStock,kDetour),"install for the bridge lifetime check");
    unsigned char* bridge=hook.bridge;
    MEMORY_BASIC_INFORMATION region={};
    Check(VirtualQuery(bridge,&region,sizeof(region))&&region.State==MEM_COMMIT&&region.Protect==PAGE_EXECUTE_READ,"the installed bridge is executable code");
    Check(hook.Remove(),"remove before the bridge lifetime check");
    Check(hook.bridge==bridge,"a removed detour keeps its bridge pointer");
    Check(VirtualQuery(bridge,&region,sizeof(region))&&region.State==MEM_COMMIT&&region.Protect==PAGE_EXECUTE_READ,"a removed detour keeps its bridge code");
    Check(hook.Install(inlinePage,inlineStock,kDetour)&&hook.bridge==bridge,"a reinstalled detour reuses the same bridge");
    Check(hook.Remove()&&Settled(inlineSite),"the bridge lifetime check leaves the site settled");

    // D4: entries are counted, and those off the installing thread apart.
    Check(hook.Install(inlinePage,inlineStock,kDetour),"install for the off-thread counter check");
    NEW_ONLY(const long calls=hook.Calls(); const long off=hook.OffThreadCalls();)
    g_bridge=hook.bridge;
    g_detourCalls=0;
    Check(reinterpret_cast<int (__cdecl*)()>(inlinePage)()==0x11111111+0x1000,"a call on the installing thread runs the detour");
    NEW_ONLY(Check(hook.Calls()==calls+1&&hook.OffThreadCalls()==off,"a call on the installing thread is counted on it"));
    HANDLE thread=CreateThread(nullptr,0,CallTarget,inlinePage,0,nullptr);
    Check(thread!=nullptr&&WaitForSingleObject(thread,10000)==WAIT_OBJECT_0,"a detour call runs on another thread");
    CloseHandle(thread);
    NEW_ONLY(Check(hook.Calls()==calls+2&&hook.OffThreadCalls()==off+1,"a call off the installing thread is counted apart"));
    Check(hook.Remove()&&Settled(inlineSite),"remove after the counter check");

    // A site another writer changed is a conflict for the rest of the process.
    {
        Check(hook.Install(inlinePage,inlineStock,kDetour),"install for the conflict check");
        unsigned char installed[6];std::memcpy(installed,inlinePage,6);
        const unsigned char foreign[6]={0xe9,0,0,0,0,0xcc};
        previous=0;Check(VirtualProtect(inlinePage,6,PAGE_EXECUTE_READWRITE,&previous)!=FALSE,"fixture unlocks the site page");
        std::memcpy(inlinePage,foreign,6);
        DWORD ignored=0;Check(VirtualProtect(inlinePage,6,previous,&ignored)!=FALSE,"fixture locks the site page");
        FlushInstructionCache(GetCurrentProcess(),inlinePage,6);
        Check(!hook.Remove(),"a site another writer changed is a conflict");
        Check(!std::memcmp(inlinePage,foreign,6),"the conflicting bytes are left alone");
        previous=0;VirtualProtect(inlinePage,6,PAGE_EXECUTE_READWRITE,&previous);
        std::memcpy(inlinePage,installed,6);
        VirtualProtect(inlinePage,6,previous,&ignored);
        FlushInstructionCache(GetCurrentProcess(),inlinePage,6);
        Check(!hook.Remove(),"a conflict stays even when the original bytes come back");
        Check(!hook.Install(inlinePage,inlineStock,kDetour),"a conflicting site is never written again");
        NEW_ONLY(Check(hook.Current()==vrv::nativepatch::State::Conflict,"the site keeps its conflict state"));
    }

    // Mid-function observer target: one complete six-byte instruction.
    auto* midPage=static_cast<unsigned char*>(VirtualAlloc(nullptr,4096,MEM_COMMIT|MEM_RESERVE,PAGE_READWRITE));
    Check(midPage!=nullptr,"allocate the mid-function observer page");
    unsigned char midStock[6]={0xb8,0x11,0x11,0x11,0x11,0x90};
    std::memcpy(midPage,midStock,sizeof(midStock));
    midPage[6]=0xc3;
    Check(VirtualProtect(midPage,4096,PAGE_EXECUTE_READ,&previous)!=FALSE,"protect the observer page as engine code");
    const Site midSite{midPage,sizeof(midStock),midStock};
    Check(Settled(midSite),"the mid-function site starts stock and PAGE_EXECUTE_READ");
    Check(reinterpret_cast<int (__cdecl*)()>(midPage)()==0x11111111,"the stock observed function returns its own value");

    MidFunctionObserver6 wasd;
    Check(wasd.Install(midPage,midStock,&MidObserver),"the production mid-function observer installs");
    Check(Hooked(midSite)&&Protection(midPage)==PAGE_EXECUTE_READ,"the observed site holds one jump on a read-only page");
    Check(reinterpret_cast<int (__cdecl*)()>(midPage)()==0x11111111&&g_midCalls==1,"the observer preserves the original instruction and state");
    Check(wasd.Remove()&&Settled(midSite),"remove restores the exact stock site");
    Check(reinterpret_cast<int (__cdecl*)()>(midPage)()==0x11111111&&g_midCalls==1,"the observer is off after removal");
    Check(wasd.Install(midPage,midStock,&MidObserver)&&wasd.Remove(),"the observer reinstalls and removes");

    MidScenarios(wasd,midSite,midPage);

    // D4: the observer stub is built once and never freed.
    Check(wasd.Install(midPage,midStock,&MidObserver),"install for the observer stub lifetime check");
    unsigned char* stub=JumpTarget(midSite);
    Check(VirtualQuery(stub,&region,sizeof(region))&&region.State==MEM_COMMIT&&region.Protect==PAGE_EXECUTE_READ,"the installed observer stub is executable code");
    Check(wasd.Remove(),"remove before the observer stub lifetime check");
    Check(VirtualQuery(stub,&region,sizeof(region))&&region.State==MEM_COMMIT&&region.Protect==PAGE_EXECUTE_READ,"a removed observer keeps its stub code");
    Check(wasd.Install(midPage,midStock,&MidObserver)&&JumpTarget(midSite)==stub,"a reinstalled observer reuses the same stub");
    Check(wasd.Remove()&&Settled(midSite),"the observer stub lifetime check leaves the site settled");

    // D4: observer entries are counted, off the installing thread apart.
    Check(wasd.Install(midPage,midStock,&MidObserver),"install for the observer counter check");
    NEW_ONLY(const long midCalls=wasd.Calls(); const long midOff=wasd.OffThreadCalls();)
    Check(reinterpret_cast<int (__cdecl*)()>(midPage)()==0x11111111,"a call on the installing thread runs the observer");
    NEW_ONLY(Check(wasd.Calls()==midCalls+1&&wasd.OffThreadCalls()==midOff,"an observer call on the installing thread is counted on it"));
    thread=CreateThread(nullptr,0,CallTarget,midPage,0,nullptr);
    Check(thread!=nullptr&&WaitForSingleObject(thread,10000)==WAIT_OBJECT_0,"an observer call runs on another thread");
    CloseHandle(thread);
    NEW_ONLY(Check(wasd.Calls()==midCalls+2&&wasd.OffThreadCalls()==midOff+1,"an observer call off the installing thread is counted apart"));
    Check(wasd.Remove()&&Settled(midSite),"remove after the observer counter check");

    // The same conflict contract for the observer stub.
    {
        Check(wasd.Install(midPage,midStock,&MidObserver),"observer install for the conflict check");
        const unsigned char foreign[6]={0xcc,0xcc,0xcc,0xcc,0xcc,0xcc};
        previous=0;Check(VirtualProtect(midPage,6,PAGE_EXECUTE_READWRITE,&previous)!=FALSE,"fixture unlocks the observer page");
        std::memcpy(midPage,foreign,6);
        DWORD ignored=0;Check(VirtualProtect(midPage,6,previous,&ignored)!=FALSE,"fixture locks the observer page");
        FlushInstructionCache(GetCurrentProcess(),midPage,6);
        Check(!wasd.Remove(),"an observed site another writer changed is a conflict");
        Check(!std::memcmp(midPage,foreign,6),"the conflicting observer bytes are left alone");
        previous=0;VirtualProtect(midPage,6,PAGE_EXECUTE_READWRITE,&previous);
        std::memcpy(midPage,midStock,6);
        VirtualProtect(midPage,6,previous,&ignored);
        FlushInstructionCache(GetCurrentProcess(),midPage,6);
        Check(!wasd.Remove(),"an observer conflict stays even when the stock bytes come back");
        Check(!wasd.Install(midPage,midStock,&MidObserver),"a conflicting observer site is never written again");
        NEW_ONLY(Check(wasd.Current()==vrv::nativepatch::State::Conflict,"the observed site keeps its conflict state"));
    }

    std::printf("PASS: %d Satellite detour checks (%d refused page calls).\n",checks,fault::refused);
}
