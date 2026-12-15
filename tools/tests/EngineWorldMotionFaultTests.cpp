// Native per-world motion observer (5-byte CALL at RVA 0x11b528, page
// 0x11b000): the relocated original CALL and the observer run as real x86.
//
// T-1108 (T-1106 wave III, defects D1-D4 in docs/NATIVE_PATCH_AUDIT.md): the
// site page is PAGE_EXECUTE_READ like engine code, and the hook's
// VirtualProtect and FlushInstructionCache calls go through a fault injector
// (macros around the header include): a refused unlock, flush or protection
// return at install and in removal, transient and persistent. The hook never
// leaves a half-written site, a failed removal keeps the site and its debts so
// the next Install or Remove settles them, a site another writer changed is a
// permanent Conflict, and the trampoline is built once and never freed.
// Built with VRV_WORLDMOTION_PREIMAGE against the T-1107 header (a failed
// restore makes Remove take RWX for the original protection, a failed removal
// forgets the site and already-off callback, and the trampoline is freed) the
// fixture must fail.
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
#include "EngineWorldMotion.h"
#undef VirtualProtect
#undef FlushInstructionCache

#ifdef VRV_WORLDMOTION_PREIMAGE
#define NEW_ONLY(statement)
#else
#define NEW_ONLY(statement) statement
#endif

using namespace vrv::physics;
static int checks=0;
static void Check(bool ok,const char* why) {++checks;if(!ok) {std::fprintf(stderr,"FAIL: %s\n",why);std::exit(1);}}
static constexpr DWORD kEntryRva=0x11b528;
static constexpr DWORD kPageRva=kEntryRva&~DWORD(0xfff);
static const unsigned char kOriginal[5]={0xe8,0xef,0xc4,0x05,0x00};
static const unsigned char kSite[8]={0xe8,0xef,0xc4,0x05,0x00,0x8d,0x4d,0xd0};
static unsigned char* image=nullptr;
static vrv::physics::WorldMotionHook hook;
static int observed=0;
static void Observe() {
    ++observed;
    // Deliberately destroy volatile registers and SSE state: the trampoline
    // must restore them for the native caller.
    __asm {xor eax,eax}
    __asm {xor edx,edx}
    __asm {xorps xmm0,xmm0}
}
static DWORD Protection() {
    MEMORY_BASIC_INFORMATION region={};
    return VirtualQuery(image+kPageRva,&region,sizeof(region))?region.Protect:0;
}
static bool Stock() {return !std::memcmp(image+kEntryRva,kSite,sizeof(kSite));}
static bool Hooked() {return image[kEntryRva]==0xe9;}
// The hook replaces the CALL only; the following `lea ecx,[ebp-30]` stays.
static bool WholeSite() {
    return (Stock()||Hooked()) && !std::memcmp(image+kEntryRva+5,kSite+5,3);
}
static bool Settled() {return Stock() && Protection()==PAGE_EXECUTE_READ;}
static unsigned char* Target() {
    std::int32_t relative=0;std::memcpy(&relative,image+kEntryRva+1,4);
    return image+kEntryRva+5+relative;
}
// The fixture writes engine code itself through the real API (no faults).
static void Poke(DWORD rva,const void* bytes,size_t size) {
    DWORD previous=0,ignored=0;
    Check(VirtualProtect(image+rva,size,PAGE_EXECUTE_READWRITE,&previous)!=FALSE,"fixture unlocks the site page");
    std::memcpy(image+rva,bytes,size);
    Check(VirtualProtect(image+rva,size,previous,&ignored)!=FALSE &&
        FlushInstructionCache(GetCurrentProcess(),image+rva,size)!=FALSE,"fixture protects the site page again");
}
// The stocked site calls the original native target at RVA 0x177a1c and then
// resumes at EntryRva+5; the observer runs between the two. Both paths set the
// same native registers, so the caller checks execution and restore separately.
static float nativeFloat=1.25f;
static void BuildTarget(unsigned char* at) {
    const unsigned char setEax[]={0xb8,0xdf,0x9b,0x57,0x13};
    const unsigned char setEdx[]={0xba,0x66,0x55,0x44,0x33};
    std::memcpy(at,setEax,sizeof(setEax));std::memcpy(at+5,setEdx,sizeof(setEdx));
    const unsigned char readXmm[]={0xf3,0x0f,0x10,0x05};
    std::memcpy(at+10,readXmm,sizeof(readXmm));
    const auto address=static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(&nativeFloat));
    std::memcpy(at+14,&address,4);at[18]=0xc3;
}
static void* entry=nullptr;
static unsigned nativeEax=0,nativeEdx=0;
static float nativeXmm=0;
static void CallSite() {
    __asm {
        call dword ptr [entry]
        mov nativeEax,eax
        mov nativeEdx,edx
        movss nativeXmm,xmm0
    }
}
static void ExecuteHook() {
    const int before=observed;
    nativeEax=nativeEdx=0;nativeXmm=0;
    CallSite();
    Check(observed==before+1,"the installed observer runs once for the native call");
    Check(nativeEax==0x13579bdfU && nativeEdx==0x33445566U && nativeXmm==1.25f,
        "the trampoline preserves the native return registers and SSE state");
}
static void ExecuteStock() {
    const int before=observed;
    nativeEax=nativeEdx=0;nativeXmm=0;
    CallSite();
    Check(observed==before,"an absent observer is not called");
    Check(nativeEax==0x13579bdfU && nativeEdx==0x33445566U && nativeXmm==1.25f,
        "the original native call still runs and returns its state");
}
static int Run() {
    using namespace vrv::messages;
    image=static_cast<unsigned char*>(VirtualAlloc(nullptr,EngineImageSize,MEM_RESERVE,PAGE_NOACCESS));
    Check(image!=nullptr,"reserve relocated engine");
    for(DWORD page:std::initializer_list<DWORD>{0u,kPageRva,0x177000u})
        Check(VirtualAlloc(image+page,4096,MEM_COMMIT,PAGE_READWRITE)!=nullptr,"commit fixture page");
    auto* dos=reinterpret_cast<IMAGE_DOS_HEADER*>(image);dos->e_magic=IMAGE_DOS_SIGNATURE;dos->e_lfanew=0x100;
    auto* nt=reinterpret_cast<IMAGE_NT_HEADERS32*>(image+0x100);nt->Signature=IMAGE_NT_SIGNATURE;
    nt->FileHeader.Machine=IMAGE_FILE_MACHINE_I386;nt->FileHeader.TimeDateStamp=EngineTimestamp;
    nt->OptionalHeader.Magic=IMAGE_NT_OPTIONAL_HDR32_MAGIC;nt->OptionalHeader.SizeOfImage=EngineImageSize;
    std::memcpy(image+kEntryRva,kSite,sizeof(kSite));
    image[kEntryRva+8]=0xc3;   // returns after the relocated `lea ecx,[ebp-30]`
    BuildTarget(image+0x177a1c);
    DWORD previous=0;
    Check(VirtualProtect(image+0x177000,4096,PAGE_EXECUTE_READ,&previous)!=FALSE &&
        FlushInstructionCache(GetCurrentProcess(),image+0x177000,4096)!=FALSE,"the native target is engine code");
    Check(VirtualProtect(image+kPageRva,4096,PAGE_EXECUTE_READ,&previous)!=FALSE &&
        FlushInstructionCache(GetCurrentProcess(),image+kPageRva,4096)!=FALSE,"the site page is engine code");
    auto module=reinterpret_cast<HMODULE>(image);entry=image+kEntryRva;
    // ---- Validation -------------------------------------------------------
    ++nt->FileHeader.TimeDateStamp;
    Check(!hook.Install(module,Observe),"unknown engine refuses before patching");
    --nt->FileHeader.TimeDateStamp;
    const unsigned char flipped=static_cast<unsigned char>(image[kEntryRva]^1);Poke(kEntryRva,&flipped,1);
    Check(!hook.Install(module,Observe),"a wrong callsite signature refuses before patching");
    Poke(kEntryRva,kOriginal,1);
    Check(VirtualProtect(image+kPageRva,4096,PAGE_READWRITE,&previous)!=FALSE,"fixture makes the site page writable");
    Check(!hook.Install(module,Observe),"a non-executable site page refuses before patching");
    Check(VirtualProtect(image+kPageRva,4096,PAGE_EXECUTE_READ,&previous)!=FALSE &&
        FlushInstructionCache(GetCurrentProcess(),image+kPageRva,4096)!=FALSE,"fixture makes the site page engine code again");
    Check(Settled() && observed==0,"a refused install writes nothing and leaves the protection alone");
    ExecuteStock();
    const void* page=image+kPageRva;
    // ---- Install faults ---------------------------------------------------
    // 1. The protection return is refused for good: the bytes go back but the
    //    page stays writable until one removal settles the debt.
    fault::restore=fault::Rule{page,0,-1};
    Check(!hook.Install(module,Observe),"install fails while its page protection cannot be given back");
    Check(WholeSite(),"a failed install leaves no half-written site");
    NEW_ONLY(Check(hook.Current()==vrv::nativepatch::State::Pending,"the hook says what it owes"));
    fault::Heal();
    Check(hook.Remove()&&Settled(),"a refused protection at install is settled by the next removal");
    NEW_ONLY(Check(hook.Current()==vrv::nativepatch::State::Inactive && !hook.Active(),"and the hook holds nothing afterwards"));
    // 2. The flush is refused for good: bytes and protection are back, the
    //    debt stays with the hook.
    fault::flush=fault::Rule{page,0,-1};
    Check(!hook.Install(module,Observe),"install fails when its flush is refused");
    Check(WholeSite()&&Protection()==PAGE_EXECUTE_READ,"the bytes are back and the page protected; only the flush is owed");
    Check(!hook.Remove(),"a second removal does not claim success while the flush is owed");
    fault::Heal();
    Check(hook.Remove()&&Settled(),"a refused flush at install is settled by the next removal");
    // 3. No write access: nothing is written, nothing is owed.
    fault::unlock=fault::Rule{page,0,-1};
    Check(!hook.Install(module,Observe),"install fails without write access");
    Check(Settled(),"a refused unlock at install writes nothing");
    Check(hook.Remove(),"nothing is owed after a refused unlock");
    fault::Heal();
    // 4. A transient unlock refusal is retried.
    fault::unlock=fault::Rule{page,0,1};
    Check(hook.Install(module,Observe),"a transient unlock refusal is retried at install");
    Check(Hooked()&&Protection()==PAGE_EXECUTE_READ,"the installed hook holds its jump on a protected page");
    ExecuteHook();
    Check(hook.Remove()&&Settled(),"the hook installed after a retry removes exactly");
    fault::Heal();
    ExecuteStock();
    // 5. A transient protection refusal is retried.
    fault::restore=fault::Rule{page,0,1};
    Check(hook.Install(module,Observe),"a transient protection refusal is retried at install");
    Check(Hooked()&&Protection()==PAGE_EXECUTE_READ,"the retried install holds its jump");
    ExecuteHook();
    Check(hook.Remove()&&Settled(),"the hook after a transient refusal removes exactly");
    fault::Heal();
    // 6. A transient flush refusal is retried.
    fault::flush=fault::Rule{page,0,1};
    Check(hook.Install(module,Observe),"a transient flush refusal is retried at install");
    Check(Hooked(),"the retried install holds its jump");
    ExecuteHook();
    Check(hook.Remove()&&Settled(),"the hook after a transient flush removes exactly");
    fault::Heal();
    // ---- Removal faults ---------------------------------------------------
    // 7. Removal without write access: the whole patch stays, the callback goes
    //    off, and the next install arms it again without writing.
    Check(hook.Install(module,Observe),"install for a removal without write access");
    fault::unlock=fault::Rule{page,0,-1};
    Check(!hook.Remove(),"removal without write access reports failure");
    Check(Hooked()&&Protection()==PAGE_EXECUTE_READ&&!hook.Active(),"the whole patch stays and its callback is off");
    ExecuteStock();
    Check(hook.Install(module,Observe)&&hook.Active(),"the next install takes the hook left in place back");
    ExecuteHook();
    Check(!hook.Remove(),"it is still there and still cannot come out");
    fault::Heal();
    Check(hook.Remove()&&Settled(),"the hook left in place is settled by the next removal");
    // 8. A transient unlock refusal in removal is retried.
    Check(hook.Install(module,Observe),"install for a transient removal refusal");
    fault::unlock=fault::Rule{page,0,1};
    Check(hook.Remove()&&Settled(),"a transient unlock refusal in removal is retried");
    fault::Heal();
    // 9. The protection return is refused for good in removal.
    Check(hook.Install(module,Observe),"install again");
    fault::restore=fault::Rule{page,0,-1};
    Check(!hook.Remove(),"removal reports a protection it could not give back");
    Check(Stock(),"a failed removal puts the exact original bytes back");
    Check(!hook.Remove(),"and a second removal does not claim success while it is owed");
    NEW_ONLY(Check(hook.Current()==vrv::nativepatch::State::Pending,"the hook still says what it owes"));
    fault::Heal();
    Check(hook.Remove()&&Settled(),"a refused protection at removal is settled by the next removal");
    // 10. A transient protection refusal in removal is retried.
    Check(hook.Install(module,Observe),"install for a transient protection removal");
    fault::restore=fault::Rule{page,0,1};
    Check(hook.Remove()&&Settled(),"a transient protection refusal in removal is retried");
    fault::Heal();
    // 11. The flush is refused for good in removal.
    Check(hook.Install(module,Observe),"install again");
    fault::flush=fault::Rule{page,0,-1};
    Check(!hook.Remove(),"removal fails when the flush is refused");
    Check(Stock()&&Protection()==PAGE_EXECUTE_READ,"the bytes and protection are back; only the flush is owed");
    Check(!hook.Remove(),"a second removal keeps the flush debt");
    fault::Heal();
    Check(hook.Remove()&&Settled(),"a refused flush at removal is settled once healed");
    // 12. A transient flush refusal in removal is retried.
    Check(hook.Install(module,Observe),"install for a transient flush removal");
    fault::flush=fault::Rule{page,0,1};
    Check(hook.Remove()&&Settled(),"a transient flush refusal in removal is retried");
    fault::Heal();
    // ---- D4: the trampoline is built once and never freed -----------------
    Check(hook.Install(module,Observe),"install for the trampoline lifetime check");
    unsigned char* first=Target();
    Check(hook.Remove()&&Settled(),"remove before the trampoline lifetime check");
    MEMORY_BASIC_INFORMATION region={};
    Check(VirtualQuery(first,&region,sizeof(region)) && region.State==MEM_COMMIT && region.Protect==PAGE_EXECUTE_READ,
        "a removed hook keeps its trampoline committed and executable");
    Check(hook.Install(module,Observe),"install again for the trampoline reuse check");
    Check(Target()==first,"the reinstalled site jumps to the same trampoline");
    ExecuteHook();
    Check(hook.Remove()&&Settled(),"the trampoline reuse check removal is settled");
#ifndef VRV_WORLDMOTION_PREIMAGE
    // ---- Adversarial schedule: every refused call, from its n-th
    //      occurrence, across one install and one removal -------------------
    {
        int schedules=0;
        for(fault::Rule* rule:{&fault::unlock,&fault::restore,&fault::flush})
        for(int skip=0;skip<6;++skip) for(int fail:{1,2,3,-1}) {
            fault::Heal();*rule=fault::Rule{page,skip,fail};++schedules;
            const bool installed=hook.Install(module,Observe);
            Check(WholeSite(),"a schedule never leaves the site half written");
            if(installed) {Check(Hooked()&&Protection()==PAGE_EXECUTE_READ,"an install that succeeded holds its jump");ExecuteHook();}
            else {Check(Stock(),"a failed install puts the original CALL back");ExecuteStock();}
            hook.Remove();
            Check(WholeSite(),"a removal never leaves the site half written");
            fault::Heal();
            Check(hook.Remove()&&Settled(),"one removal settles every schedule once healed");
        }
        std::printf("adversarial: %d fault schedules across install and removal settle exactly\n",schedules);
    }
#endif
    // ---- Conflict: another writer changed the site ------------------------
    Check(hook.Install(module,Observe),"install for the conflict check");
    const unsigned char foreign=0xcc;Poke(kEntryRva,&foreign,1);
    Check(!hook.Remove(),"a site another writer changed is a conflict");
    Check(image[kEntryRva]==foreign,"the conflicting bytes are left alone");
    Poke(kEntryRva,kOriginal,sizeof(kOriginal));
    NEW_ONLY(Check(hook.Current()==vrv::nativepatch::State::Conflict,"the conflict is permanent"));
    Check(!hook.Remove() && !hook.Install(module,Observe),"a conflict is never written again even when the stock bytes return");
    Check(image[kEntryRva]!=0xe9,"and the stock site is not patched again");
    Check(!hook.Active(),"and the observer stays off");
    std::printf("fault injection: %d refused page calls\n",fault::refused);
    std::printf("PASS: %d native world motion ownership checks.\n",checks);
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
