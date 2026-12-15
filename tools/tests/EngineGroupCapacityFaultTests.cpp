// Native group capacity hook: the 6-byte jump at RVA 0xe6ce runs as real x86
// code in a relocated synthetic public185 image.
//
// T-1108 (T-1106 wave III, defects D1/D2/D4 in docs/NATIVE_PATCH_AUDIT.md):
// the site page is PAGE_EXECUTE_READ like engine code, and the hook's
// VirtualProtect and FlushInstructionCache calls go through a fault injector
// (macros around the header include): a refused unlock, flush or protection
// return at install and at removal, transient and persistent. The hook never
// leaves a half-written site, a removal without write access keeps the whole
// jump and the next Install takes it back, and once the fault heals one
// Remove settles it with the exact stock bytes and PAGE_EXECUTE_READ. The
// bridge is built once per object and never freed, so a removed hook keeps
// its code. A site another writer changed is a permanent Conflict. Built with
// VRV_GROUPCAP_PREIMAGE against the T-1107 header (a failed restore makes
// Remove take RWX for the original protection, Remove frees the bridge and
// forgets the site) the fixture must fail.
#include <Windows.h>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <functional>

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
#include "EngineGroupCapacity.h"
#undef VirtualProtect
#undef FlushInstructionCache

#ifdef VRV_GROUPCAP_PREIMAGE
#define NEW_ONLY(statement)
#else
#define NEW_ONLY(statement) statement
#endif
using namespace vrv::groups;
using vrv::messages::Readable;
static int checks=0;
static void Check(bool ok,const char* label) {++checks;if(!ok) {std::fprintf(stderr,"FAIL: %s\n",label);std::exit(1);}}
int GetPlayerHandle(int team) {return team>0 && team<MAX_TEAMS?7:0;}
bool IsTeamplayOn() {return true;}

static unsigned char* Commit(unsigned char* image,DWORD rva,size_t bytes) {
    auto* p=static_cast<unsigned char*>(VirtualAlloc(image+(rva&~0xfffu),((rva&0xfff)+bytes+4095)&~size_t(4095),MEM_COMMIT,PAGE_READWRITE));
    Check(p!=nullptr,"commit bounded synthetic engine region");
    return image+rva;
}
static DWORD Protection(const void* at) {
    MEMORY_BASIC_INFORMATION region={};
    return VirtualQuery(at,&region,sizeof(region))?region.Protect:0;
}
static constexpr DWORD Rva=0xe6ce,PageRva=Rva&~DWORD(0xfff);
static const unsigned char kStock[6]={0x56,0x57,0x8b,0xfa,0x8b,0xf1};
struct SiteBytes {unsigned char* at;size_t n;};
static unsigned char* gEntry=nullptr;
static SiteBytes Site() {return {gEntry,sizeof(kStock)};}
static bool Stock(const SiteBytes& s) {return !std::memcmp(s.at,kStock,s.n);}
// The hook's own form: a rel32 jump over a NOP into the native choice hook.
static bool Hooked(const SiteBytes& s) {
    if(s.at[0]!=0xe9 || s.at[5]!=0x90) return false;
    std::int32_t rel=0;std::memcpy(&rel,s.at+1,4);
    auto* target=s.at+5+rel;
    MEMORY_BASIC_INFORMATION region={};
    return VirtualQuery(target,&region,sizeof(region)) && region.State==MEM_COMMIT &&
        (region.Protect&(PAGE_EXECUTE_READ|PAGE_EXECUTE_READWRITE|PAGE_EXECUTE_WRITECOPY));
}
static bool Settled(const SiteBytes& s) {return Stock(s) && Protection(s.at)==PAGE_EXECUTE_READ;}
// Writes like another writer would, through the real API.
static void Poke(unsigned char* at,const unsigned char* bytes,size_t n) {
    DWORD old=0;Check(VirtualProtect(at,n,PAGE_EXECUTE_READWRITE,&old)!=FALSE,"fixture unlocks a site page");
    std::memcpy(at,bytes,n);DWORD ignored=0;
    Check(VirtualProtect(at,n,old,&ignored)!=FALSE,"fixture locks a site page again");
    FlushInstructionCache(GetCurrentProcess(),at,n);
}
struct Target {
    const char* name;
    SiteBytes site;
    std::function<bool()> install,remove;
};
static void Expect(bool ok,const Target& t,const char* label) {
    char text[256];sprintf_s(text,"%s: %s",t.name,label);Check(ok,text);
}
static void Whole(const Target& t,const char* label) {Expect(Stock(t.site)||Hooked(t.site),t,label);}
static void AllSettled(const Target& t,const char* label) {Expect(Settled(t.site),t,label);}
static void AllHooked(const Target& t,const char* label) {
    Expect(Hooked(t.site) && Protection(t.site.at)==PAGE_EXECUTE_READ,t,label);
}
using Choice=int (__fastcall *)(int,const void*);
// The executed jump is a real engine call path; keep the guard out of main so
// main may hold objects that need unwinding.
static int ChooseOnce(Choice choice,const void* type) {
    __try {return choice(1,type);}
    __except(EXCEPTION_EXECUTE_HANDLER) {return -98;}
}
static void Scenarios(const Target& t,unsigned char* page) {
    using fault::Rule;
    // 1. The protection return is refused for good at install.
    fault::restore=Rule{page,0,-1};
    Expect(!t.install(),t,"install fails while its page protection cannot be given back");
    Whole(t,"a failed install leaves no half-written site");
    fault::Heal();
    Expect(t.remove(),t,"the removal after a refused protection succeeds once healed");
    AllSettled(t,"a refused protection at install is settled by the next removal");
    // 2. One flush refused at install.
    fault::flush=Rule{page,0,1};
    if(t.install()) AllHooked(t,"an install that succeeded after a refused flush holds the jump");
    else Whole(t,"an install failed by a flush leaves no half-written site");
    fault::Heal();
    Expect(t.remove(),t,"the removal after a refused flush succeeds");
    AllSettled(t,"a refused flush at install is settled by the next removal");
    // 2b. The flush is refused for good at install.
    fault::flush=Rule{page,0,-1};
    Expect(!t.install(),t,"install fails while its flush cannot be made");
    Whole(t,"a failed install leaves no half-written site");
    fault::Heal();
    Expect(t.remove(),t,"the removal after a persistent refused flush succeeds");
    AllSettled(t,"a persistent refused flush at install is settled by the next removal");
    // 3. No write access at install: nothing is written (persistent).
    fault::unlock=Rule{page,0,-1};
    Expect(!t.install(),t,"install fails without write access");
    AllSettled(t,"a refused unlock at install writes nothing");
    fault::Heal();
    Expect(t.remove(),t,"nothing is owed after a refused unlock");
    // 3b. One refused unlock at install: the retry takes it.
    fault::unlock=Rule{page,0,1};
    if(t.install()) AllHooked(t,"an install that succeeded after a refused unlock holds the jump");
    else Whole(t,"an install failed by a refused unlock leaves no half-written site");
    fault::Heal();
    Expect(t.remove(),t,"the removal after a refused unlock succeeds");
    AllSettled(t,"a refused unlock at install is settled by the next removal");
    // 4. One protection return refused at install.
    fault::restore=Rule{page,0,1};
    if(t.install()) AllHooked(t,"an install that succeeded after a transient refusal holds the jump");
    else Whole(t,"an install failed by a transient refusal leaves no half-written site");
    fault::Heal();
    Expect(t.remove(),t,"the removal after a transient refusal succeeds");
    AllSettled(t,"a transient refusal at install is settled by the next removal");
    // 5. The protection return is refused for good in removal.
    Expect(t.install(),t,"install on a healthy page");
    AllHooked(t,"install writes the jump");
    fault::restore=Rule{page,0,-1};
    Expect(!t.remove(),t,"removal reports a protection it could not give back");
    Whole(t,"a failed removal leaves no half-written site");
    fault::Heal();
    Expect(t.remove(),t,"the next removal succeeds once healed");
    AllSettled(t,"a refused protection at removal is settled by the next removal");
    // 6. One flush refused in removal.
    Expect(t.install(),t,"install again");
    fault::flush=Rule{page,0,1};
    t.remove();
    Whole(t,"a removal with a refused flush leaves no half-written site");
    fault::Heal();
    Expect(t.remove(),t,"the removal after a refused flush settles it");
    AllSettled(t,"a refused flush at removal is settled by the next removal");
    // 6b. One protection return refused in removal.
    Expect(t.install(),t,"install for a transient removal refusal");
    fault::restore=Rule{page,0,1};
    t.remove();
    Whole(t,"a removal with a refused protection leaves no half-written site");
    fault::Heal();
    Expect(t.remove(),t,"the removal after a refused protection settles it");
    AllSettled(t,"a refused protection at removal is settled");
    // 6c. The flush is refused for good in removal.
    Expect(t.install(),t,"install for a persistent removal flush refusal");
    fault::flush=Rule{page,0,-1};
    Expect(!t.remove(),t,"removal reports a flush it could not make");
    Whole(t,"a removal with a persistent refused flush leaves no half-written site");
    fault::Heal();
    Expect(t.remove(),t,"the removal after a persistent refused flush settles it");
    AllSettled(t,"a persistent refused flush at removal is settled");
    // 7. No write access in removal: the jump stays, and the next install
    //    takes it back without writing.
    Expect(t.install(),t,"install for a removal without write access");
    fault::unlock=Rule{page,0,-1};
    Expect(!t.remove(),t,"removal without write access reports failure");
    Expect(Hooked(t.site),t,"the site it could not write still holds the whole jump");
    Whole(t,"a removal without write access leaves no half-written site");
    fault::Heal();
    Expect(t.install(),t,"the next install takes the jump left in place back");
    AllHooked(t,"the hook taken back holds the jump");
    Expect(t.remove(),t,"and is removed");
    AllSettled(t,"a removal without write access is settled by the next removal");
    // 7b. One unlock refused in removal: the retry takes it.
    Expect(t.install(),t,"install for a transient removal unlock refusal");
    fault::unlock=Rule{page,0,1};
    t.remove();
    Whole(t,"a removal with a refused unlock leaves no half-written site");
    fault::Heal();
    Expect(t.remove(),t,"the removal after a refused unlock settles it");
    AllSettled(t,"a refused unlock at removal is settled");
    // 8. An install after a debt settles it first.
    fault::restore=Rule{page,0,-1};
    Expect(!t.install(),t,"install leaves a debt");
    fault::Heal();
    Expect(t.install(),t,"an install after a debt settles it and installs");
    AllHooked(t,"the install after a debt holds the jump");
    Expect(t.remove(),t,"removal after the settled debt");
    AllSettled(t,"an install after a debt leaves nothing owed");
}
int main() {
    auto* image=static_cast<unsigned char*>(VirtualAlloc(nullptr,vrv::messages::EngineImageSize,MEM_RESERVE,PAGE_NOACCESS));
    Check(image!=nullptr,"reserve relocated public185 image");
    Commit(image,0,4096);
    auto* dos=reinterpret_cast<IMAGE_DOS_HEADER*>(image);dos->e_magic=IMAGE_DOS_SIGNATURE;dos->e_lfanew=0x100;
    auto* nt=reinterpret_cast<IMAGE_NT_HEADERS32*>(image+0x100);nt->Signature=IMAGE_NT_SIGNATURE;
    nt->FileHeader.Machine=IMAGE_FILE_MACHINE_I386;nt->FileHeader.TimeDateStamp=vrv::messages::EngineTimestamp;
    nt->OptionalHeader.Magic=IMAGE_NT_OPTIONAL_HDR32_MAGIC;nt->OptionalHeader.SizeOfImage=vrv::messages::EngineImageSize;
    auto* entryPage=Commit(image,PageRva,4096);
    gEntry=image+Rva;std::memcpy(gEntry,kStock,sizeof(kStock));
    // The native tail of the hooked function: the bridge lands at entry+6.
    const unsigned char tail[]={0xb8,1,0,0,0,0x5f,0x5e,0xc3};
    std::memcpy(gEntry+sizeof(kStock),tail,sizeof(tail));
    Commit(image,0x4a3000,4096);
    auto* globals=Commit(image,0x4a9000,4096);
    int* active=reinterpret_cast<int*>(image+0x4a9b20);
    int* pending=reinterpret_cast<int*>(image+0x4a9620);
    auto** classes=reinterpret_cast<void**>(globals+(0x4a93a0-0x4a9000));
    static alignas(8) unsigned char type[0x24]{};
    const unsigned long classId=0x41504300;
    std::memcpy(type+0x20,&classId,4);
    for(int g=1;g<=5;++g) {active[10+g]=1;pending[10+g]=0;classes[10+g]=type;}
    *reinterpret_cast<int*>(image+0x4a3f1c)=10;
    DWORD previous=0;
    Check(VirtualProtect(entryPage,4096,PAGE_EXECUTE_READ,&previous)!=FALSE,"group capacity entry page is engine code");
    FlushInstructionCache(GetCurrentProcess(),entryPage,4096);
    auto module=reinterpret_cast<HMODULE>(image);
    NativeCapacityHook hook;
    Check(!hook.Install(nullptr),"no module refuses installation");
    Check(hook.Install(module),"native group capacity installs");
    Check(Protection(gEntry)==PAGE_EXECUTE_READ && Hooked(Site()),"the installed hook is a jump into executable code");
    auto choice=reinterpret_cast<Choice>(gEntry);
    Check(ChooseOnce(choice,type)==1,"the installed jump executes the bridge and the real native choice path");
    Check(hook.Active(),"an installed hook is active");
    Check(hook.Remove() && hook.Remove(),"removal is idempotent");
    Check(Stock(Site()) && Protection(gEntry)==PAGE_EXECUTE_READ,"removal restores the exact stock bytes and PAGE_EXECUTE_READ");
    Check(!hook.Active(),"a removed hook is inactive");
#ifndef VRV_GROUPCAP_PREIMAGE
    auto* bridge=static_cast<unsigned char*>(const_cast<void*>(hook.BridgeCode()));
    Check(bridge!=nullptr,"the installed hook has a bridge");
    Check(hook.Install(module) && hook.BridgeCode()==bridge,"the bridge is built once and reused");
    Check(hook.Remove(),"the reused bridge is removed");
    MEMORY_BASIC_INFORMATION region={};
    Check(VirtualQuery(bridge,&region,sizeof(region)) && region.State==MEM_COMMIT && region.Protect==PAGE_EXECUTE_READ,
        "a removed hook keeps its bridge committed and executable");
#endif
    NEW_ONLY(Check(hook.Current()==vrv::nativepatch::State::Inactive && hook.Transaction().Idle(),
        "the settled transaction owes nothing"));
    Target target{"group capacity",Site(),[&]{return hook.Install(module);},[&]{return hook.Remove();}};
    Scenarios(target,entryPage);
    Check(hook.Install(module),"install for the conflict tail");
    const unsigned char foreign[6]={0xcc,0xcc,0xcc,0xcc,0xcc,0xcc};
    Poke(gEntry,foreign,sizeof(foreign));
    Check(!hook.Remove(),"a site another writer changed refuses removal");
    NEW_ONLY(Check(hook.Current()==vrv::nativepatch::State::Conflict,"a changed site is a conflict"));
    Check(!std::memcmp(gEntry,foreign,sizeof(foreign)),"the conflicting bytes are left alone");
    Check(!hook.Install(module) && !std::memcmp(gEntry,foreign,sizeof(foreign)),"a conflicting site is never written again");
    Poke(gEntry,kStock,sizeof(kStock));
    Check(!hook.Install(module) && Stock(Site()),"a conflict stays even when the stock bytes come back");
    std::printf("fault injection: %d refused page calls\n",fault::refused);
    VirtualFree(image,0,MEM_RELEASE);
    std::printf("PASS: %d native group capacity transaction checks.\n",checks);
    return 0;
}
