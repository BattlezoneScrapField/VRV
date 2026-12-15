// Native production queue guard (RVA 0x12b9db size 6, RVA 0x12bb29 size 8,
// both on page 0x12b000): the two bridges run as real x86 code and the two
// sites are one transaction.
//
// T-1108 (T-1106 wave III, defects D1-D4 in docs/NATIVE_PATCH_AUDIT.md): the
// site page is PAGE_EXECUTE_READ like engine code, and the guard's
// VirtualProtect and FlushInstructionCache calls go through a fault injector
// (macros around the header include): a refused unlock, flush or protection
// return at install and in removal, transient and persistent. A guard never
// leaves a half-written site, a failed removal keeps the sites and their debts
// so the next Install or Remove settles them, a site another writer changed is
// a permanent Conflict, and the two bridges are built once and never freed.
// Built with VRV_BUILDQUEUE_PREIMAGE against the T-1107 header (a failed
// restore makes Remove take RWX for the original protection, a failed removal
// forgets the sites and the bridge page is freed) the fixture must fail.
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
#include "EngineBuildQueue.h"
#undef VirtualProtect
#undef FlushInstructionCache

#ifdef VRV_BUILDQUEUE_PREIMAGE
#define NEW_ONLY(statement)
#else
#define NEW_ONLY(statement) statement
#endif

using namespace vrv::production;
static int checks=0;
static void Check(bool ok,const char* why) {++checks;if(!ok) {std::fprintf(stderr,"FAIL: %s\n",why);std::exit(1);}}
static constexpr DWORD kPageRva=0x12b000;
static constexpr DWORD kSites[2]={0x12b9db,0x12bb29};
static constexpr int kSizes[2]={6,8};
static const unsigned char kOriginal[2][8]={
    {0x8b,0x8e,0x9c,4,0,0},{0x8b,0,0x8b,0x90,0x64,6,0,0}};
static unsigned char* image=nullptr;
static vrv::production::BuildQueueGuard hook;
static DWORD Protection() {
    MEMORY_BASIC_INFORMATION region={};
    return VirtualQuery(image+kPageRva,&region,sizeof(region))?region.Protect:0;
}
static bool Stock(int i) {return !std::memcmp(image+kSites[i],kOriginal[i],kSizes[i]);}
// The guard's own form: a rel32 jump padded with NOPs.
static bool Hooked(int i) {
    const unsigned char* at=image+kSites[i];
    if(at[0]!=0xe9) return false;
    for(int n=5;n<kSizes[i];++n) if(at[n]!=0x90) return false;
    return true;
}
static bool WholeSites() {return (Stock(0)||Hooked(0)) && (Stock(1)||Hooked(1));}
static bool Settled() {return Stock(0) && Stock(1) && Protection()==PAGE_EXECUTE_READ;}
static unsigned char* Target(int i) {
    std::int32_t relative=0;std::memcpy(&relative,image+kSites[i]+1,4);
    return image+kSites[i]+5+relative;
}
// The fixture writes engine code itself through the real API (no faults).
static void Poke(DWORD rva,const void* bytes,size_t size) {
    DWORD previous=0,ignored=0;
    Check(VirtualProtect(image+rva,size,PAGE_EXECUTE_READWRITE,&previous)!=FALSE,"fixture unlocks the site page");
    std::memcpy(image+rva,bytes,size);
    Check(VirtualProtect(image+rva,size,previous,&ignored)!=FALSE &&
        FlushInstructionCache(GetCurrentProcess(),image+rva,size)!=FALSE,"fixture protects the site page again");
}
static void Flip(DWORD rva) {
    unsigned char byte=image[rva];byte^=1;Poke(rva,&byte,1);
}
// The bridges execute the relocated original instructions and their native
// no-refund continuation. They run as real x86 through the patched sites.
static void* startSite=nullptr;
static void* refundSite=nullptr;
static void* startObject=nullptr;
static void* refundBox=nullptr;
static unsigned startEcx=0,refundEdx=0;
__declspec(naked) static void CallStart() {
    __asm {
        push esi
        mov esi,dword ptr [startObject]
        mov edx,1
        call dword ptr [startSite]
        mov startEcx,ecx
        pop esi
        ret
    }
}
__declspec(naked) static void CallRefund() {
    __asm {
        push ebx
        push edi
        mov eax,dword ptr [refundBox]
        call dword ptr [refundSite]
        mov refundEdx,edx
        pop edi
        pop ebx
        ret
    }
}
__declspec(naked) static void CallStartNull() {
    __asm {
        push ebx
        push edi
        push esi
        mov edx,0
        call dword ptr [startSite]
        pop esi
        pop edi
        pop ebx
        ret
    }
}
static void Execute() {
    static unsigned char object[0x4a0]={};
    static unsigned char recipe[0x668]={};
    static void* box=nullptr;
    startObject=object;refundBox=&box;
    *reinterpret_cast<unsigned*>(object+0x49c)=0x12345678;
    *reinterpret_cast<int*>(recipe+0x664)=17;
    box=recipe;
    const unsigned before=rejectedQueues;
    startEcx=0;refundEdx=0;
    CallStart();
    Check(startEcx==0x12345678,"the installed start bridge executes the relocated original class read");
    CallRefund();
    Check(refundEdx==17,"the installed refund bridge executes the relocated original cost read");
    Check(rejectedQueues==before,"a valid queue is never cancelled by the bridge");
    // The native cancel continuation at 0x12bb65 is entered with EDI=class and
    // EBX=0; the fixture puts a return there for the rejection checks.
    const unsigned char stub=0xc3;Poke(0x12bb65,&stub,1);
    box=nullptr;
    CallStartNull();
    Check(rejectedQueues==before+1,"a null front takes the native cancellation continuation");
    CallRefund();
    Check(rejectedQueues==before+2,"a null queued class is cancelled without an unknown refund");
    const unsigned char clear[]={0x8d,0x8e,0x60,8,0,0,0xe8,0x74,0xd5,0xee,0xff};
    Poke(0x12bb65,clear,sizeof(clear));
}
static int Run() {
    using namespace vrv::messages;
    image=static_cast<unsigned char*>(VirtualAlloc(nullptr,EngineImageSize,MEM_RESERVE,PAGE_NOACCESS));
    Check(image!=nullptr,"reserve relocated reviewed image");
    for(DWORD page:std::initializer_list<DWORD>{0u,kPageRva,0x4a3000u})
        Check(VirtualAlloc(image+page,4096,MEM_COMMIT,PAGE_READWRITE)!=nullptr,"commit fixture page");
    auto* dos=reinterpret_cast<IMAGE_DOS_HEADER*>(image);dos->e_magic=IMAGE_DOS_SIGNATURE;dos->e_lfanew=0x100;
    auto* nt=reinterpret_cast<IMAGE_NT_HEADERS32*>(image+0x100);nt->Signature=IMAGE_NT_SIGNATURE;
    nt->FileHeader.Machine=IMAGE_FILE_MACHINE_I386;nt->FileHeader.TimeDateStamp=EngineTimestamp;
    nt->OptionalHeader.Magic=IMAGE_NT_OPTIONAL_HDR32_MAGIC;nt->OptionalHeader.SizeOfImage=EngineImageSize;
    const unsigned char frame[]={0x55,0x8b,0xec,0x81,0xec,0x9c,0,0,0};
    const unsigned char savedStart[]={0x53,0x56,0x8b,0xf1,0x57};
    const unsigned char savedRefund[]={0x53,0x56,0x8b,0xf1,0x33,0xdb,0x57};
    const unsigned char clear[]={0x8d,0x8e,0x60,8,0,0,0xe8,0x74,0xd5,0xee,0xff};
    const unsigned char reset[]={0x21,0x9e,0x74,8,0,0};
    const unsigned char flags[]={0x66,0x89,0x9e,0x78,8,0,0};
    std::memcpy(image+0x12b995,frame,sizeof(frame));std::memcpy(image+0x12bae7,frame,sizeof(frame));
    std::memcpy(image+0x12b9a8,savedStart,sizeof(savedStart));std::memcpy(image+0x12bafa,savedRefund,sizeof(savedRefund));
    std::memcpy(image+0x12b9db,kOriginal[0],kSizes[0]);std::memcpy(image+0x12bb29,kOriginal[1],kSizes[1]);
    std::memcpy(image+0x12bb65,clear,sizeof(clear));std::memcpy(image+0x12bb70,reset,sizeof(reset));std::memcpy(image+0x12bb80,flags,sizeof(flags));
    // The bridges return into this page.
    image[0x12b9e1]=0xc3;image[0x12bb31]=0xc3;
    // The world data the producer queue path reads from the engine image.
    *reinterpret_cast<int*>(image+0x4a3f1c)=16;
    auto module=reinterpret_cast<HMODULE>(image);
    startSite=image+kSites[0];refundSite=image+kSites[1];
    DWORD previous=0;
    Check(VirtualProtect(image+kPageRva,4096,PAGE_EXECUTE_READ,&previous)!=FALSE &&
        FlushInstructionCache(GetCurrentProcess(),image+kPageRva,4096)!=FALSE,"the site page is engine code");
    // ---- Validation -------------------------------------------------------
    ++nt->FileHeader.TimeDateStamp;
    Check(!hook.Install(module),"unknown engine refuses before patching");
    --nt->FileHeader.TimeDateStamp;
    for(DWORD site:{0x12b995u,0x12bae7u,0x12b9a8u,0x12bafau,0x12bb65u,0x12bb70u,0x12bb80u,0x12b9dbu,0x12bb29u}) {
        Flip(site);Check(!hook.Install(module),"every frame and instruction signature is required");Flip(site);
    }
    Check(Settled(),"a refused install writes nothing and leaves the protection alone");
    const void* page=image+kPageRva;
    // ---- Install faults ---------------------------------------------------
    // 1. The protection return is refused for good: the bytes go back but the
    //    page stays writable until one removal settles the debt.
    fault::restore=fault::Rule{page,0,-1};
    Check(!hook.Install(module),"install fails while its page protection cannot be given back");
    Check(WholeSites(),"a failed install leaves no half-written site");
    NEW_ONLY(Check(hook.Current()==vrv::nativepatch::State::Pending,"the guard says what it owes"));
    fault::Heal();
    Check(hook.Remove()&&Settled(),"a refused protection at install is settled by the next removal");
    NEW_ONLY(Check(hook.Current()==vrv::nativepatch::State::Inactive && !hook.Active(),"and the guard holds nothing afterwards"));
    // 2. The flush is refused for good: bytes and protection are back, the
    //    debt stays with the guard.
    fault::flush=fault::Rule{page,0,-1};
    Check(!hook.Install(module),"install fails when its flush is refused");
    Check(WholeSites()&&Protection()==PAGE_EXECUTE_READ,"the bytes are back and the page protected; only the flush is owed");
    Check(!hook.Remove(),"a second removal does not claim success while the flush is owed");
    fault::Heal();
    Check(hook.Remove()&&Settled(),"a refused flush at install is settled by the next removal");
    // 3. No write access: nothing is written, nothing is owed.
    fault::unlock=fault::Rule{page,0,-1};
    Check(!hook.Install(module),"install fails without write access");
    Check(Settled(),"a refused unlock at install writes nothing");
    Check(hook.Remove(),"nothing is owed after a refused unlock");
    fault::Heal();
    // 4. A transient unlock refusal is retried.
    fault::unlock=fault::Rule{page,0,1};
    Check(hook.Install(module),"a transient unlock refusal is retried at install");
    Check(Hooked(0)&&Hooked(1)&&Protection()==PAGE_EXECUTE_READ,"the installed guard holds both jumps on a protected page");
    Execute();
    Check(hook.Remove()&&Settled(),"the guard installed after a retry removes exactly");
    fault::Heal();
    // 5. A transient protection refusal is retried.
    fault::restore=fault::Rule{page,0,1};
    Check(hook.Install(module),"a transient protection refusal is retried at install");
    Check(Hooked(0)&&Hooked(1)&&Protection()==PAGE_EXECUTE_READ,"the retried install holds both jumps");
    Execute();
    Check(hook.Remove()&&Settled(),"the guard after a transient refusal removes exactly");
    fault::Heal();
    // 6. A transient flush refusal is retried.
    fault::flush=fault::Rule{page,0,1};
    Check(hook.Install(module),"a transient flush refusal is retried at install");
    Check(Hooked(0)&&Hooked(1),"the retried install holds both jumps");
    Check(hook.Remove()&&Settled(),"the guard after a transient flush removes exactly");
    fault::Heal();
    // ---- Removal faults ---------------------------------------------------
    // 7. Removal without write access: the whole patch stays and the next
    //    install takes it back without writing.
    Check(hook.Install(module),"install for a removal without write access");
    fault::unlock=fault::Rule{page,0,-1};
    Check(!hook.Remove(),"removal without write access reports failure");
    Check(Hooked(0)&&Hooked(1)&&Protection()==PAGE_EXECUTE_READ,"the whole patch stays on the protected page");
    Check(hook.Install(module),"the next install takes the guard left in place back");
    Execute();
    Check(!hook.Remove(),"it is still there and still cannot come out");
    fault::Heal();
    Check(hook.Remove()&&Settled(),"the guard left in place is settled by the next removal");
    // 8. A transient unlock refusal in removal is retried.
    Check(hook.Install(module),"install for a transient removal refusal");
    fault::unlock=fault::Rule{page,0,1};
    Check(hook.Remove()&&Settled(),"a transient unlock refusal in removal is retried");
    fault::Heal();
    // 9. The protection return is refused for good in removal.
    Check(hook.Install(module),"install again");
    fault::restore=fault::Rule{page,0,-1};
    Check(!hook.Remove(),"removal reports a protection it could not give back");
    Check(Stock(0)&&Stock(1),"a failed removal puts the exact original bytes back");
    Check(!hook.Remove(),"and a second removal does not claim success while it is owed");
    NEW_ONLY(Check(hook.Current()==vrv::nativepatch::State::Pending,"the guard still says what it owes"));
    fault::Heal();
    Check(hook.Remove()&&Settled(),"a refused protection at removal is settled by the next removal");
    // 10. A transient protection refusal in removal is retried.
    Check(hook.Install(module),"install for a transient protection removal");
    fault::restore=fault::Rule{page,0,1};
    Check(hook.Remove()&&Settled(),"a transient protection refusal in removal is retried");
    fault::Heal();
    // 11. The flush is refused for good in removal.
    Check(hook.Install(module),"install again");
    fault::flush=fault::Rule{page,0,-1};
    Check(!hook.Remove(),"removal fails when the flush is refused");
    Check(Stock(0)&&Stock(1)&&Protection()==PAGE_EXECUTE_READ,"the bytes and protection are back; only the flush is owed");
    Check(!hook.Remove(),"a second removal keeps the flush debt");
    fault::Heal();
    Check(hook.Remove()&&Settled(),"a refused flush at removal is settled once healed");
    // 12. A transient flush refusal in removal is retried.
    Check(hook.Install(module),"install for a transient flush removal");
    fault::flush=fault::Rule{page,0,1};
    Check(hook.Remove()&&Settled(),"a transient flush refusal in removal is retried");
    fault::Heal();
    // ---- D4: the bridges are built once and never freed -------------------
    Check(hook.Install(module),"install for the bridge lifetime check");
    unsigned char* first0=Target(0);unsigned char* first1=Target(1);
    Check(hook.Remove()&&Settled(),"remove before the bridge lifetime check");
    MEMORY_BASIC_INFORMATION region={};
    Check(VirtualQuery(first0,&region,sizeof(region)) && region.State==MEM_COMMIT && region.Protect==PAGE_EXECUTE_READ,
        "a removed guard keeps its first bridge committed and executable");
    Check(VirtualQuery(first1,&region,sizeof(region)) && region.State==MEM_COMMIT && region.Protect==PAGE_EXECUTE_READ,
        "and its second bridge");
    Check(hook.Install(module),"install again for the bridge reuse check");
    Check(Target(0)==first0 && Target(1)==first1,"reinstalled sites jump to the same bridges");
    Execute();
    Check(hook.Remove()&&Settled(),"the bridge reuse check removal is settled");
#ifndef VRV_BUILDQUEUE_PREIMAGE
    // ---- Adversarial schedule: every refused call, from its n-th
    //      occurrence, across one install and one removal -------------------
    {
        int schedules=0;
        for(fault::Rule* rule:{&fault::unlock,&fault::restore,&fault::flush})
        for(int skip=0;skip<6;++skip) for(int fail:{1,2,3,-1}) {
            fault::Heal();*rule=fault::Rule{page,skip,fail};++schedules;
            const bool installed=hook.Install(module);
            Check(WholeSites(),"a schedule never leaves a site half written");
            if(installed) Check(Hooked(0)&&Hooked(1)&&Protection()==PAGE_EXECUTE_READ,"an install that succeeded holds both jumps");
            hook.Remove();
            Check(WholeSites(),"a removal never leaves a site half written");
            fault::Heal();
            Check(hook.Remove()&&Settled(),"one removal settles every schedule once healed");
        }
        std::printf("adversarial: %d fault schedules across install and removal settle exactly\n",schedules);
    }
#endif
    // ---- Conflict: another writer changed a site --------------------------
    Check(hook.Install(module),"install for the conflict check");
    const unsigned char foreign=0xcc;Poke(kSites[0],&foreign,1);
    Check(!hook.Remove(),"a site another writer changed is a conflict");
    Check(image[kSites[0]]==foreign,"the conflicting bytes are left alone");
    Poke(kSites[0],kOriginal[0],kSizes[0]);
    NEW_ONLY(Check(hook.Current()==vrv::nativepatch::State::Conflict,"the conflict is permanent"));
    Check(!hook.Remove() && !hook.Install(module),"a conflict is never written again even when the stock bytes return");
    Check(image[kSites[0]]!=0xe9,"and the stock site is not patched again");
    std::printf("fault injection: %d refused page calls\n",fault::refused);
    std::printf("PASS: %d native production queue ownership checks.\n",checks);
    return 0;
}
static EXCEPTION_RECORD* faultRecord=nullptr;
static int Filter(EXCEPTION_POINTERS* info) {faultRecord=info->ExceptionRecord;return EXCEPTION_EXECUTE_HANDLER;}
int main() {
    __try {return Run();}
    __except(Filter(GetExceptionInformation())) {
        std::fprintf(stderr,"EXCEPTION %08lx at %p\n",faultRecord->ExceptionCode,faultRecord->ExceptionAddress);
        return 2;
    }
}
