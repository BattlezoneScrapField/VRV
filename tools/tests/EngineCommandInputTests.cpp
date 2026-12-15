// Production x86 command hook against a relocated synthetic PE.
//
// T-1107 (T-1106 wave III, defects D1/D2 in docs/NATIVE_PATCH_AUDIT.md): the
// handler page is PAGE_EXECUTE_READ like engine code, and the hook's
// VirtualProtect and FlushInstructionCache calls go through a fault injector
// (macros around the header include): a refused unlock, flush or protection
// return at install and in removal, transient and persistent. Whatever the
// hook leaves must still be its own, and once the fault heals one Remove must
// settle it with the exact stock bytes and PAGE_EXECUTE_READ. Built with
// VRV_COMMAND_PREIMAGE against the T-1106 header the fixture must fail.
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
#include "EngineCommandInput.h"
#undef VirtualProtect
#undef FlushInstructionCache
#ifdef VRV_COMMAND_PREIMAGE
#define NEW_ONLY(statement)
#else
#define NEW_ONLY(statement) statement
#endif
#include <cstdio>
#include <cstdlib>
#include <initializer_list>
using namespace vrv::input;
#include "native_commands_impl.inc"
static int checks, nativeCalls, captured;
static unsigned long observed;
static bool eligible=true;
static void Check(bool ok,const char* message) {++checks;if(!ok) {std::fprintf(stderr,"FAIL: %s\n",message);std::exit(1);}}
static bool Capture(unsigned long crc) {observed=crc;if(eligible && crc==0x12345678) {++captured;return true;}return false;}
// x86 bool promises AL; EAX's other bytes are unspecified. Release Dispatch
// can tail-call its observer, carrying these legal upper bits to the bridge.
// The fixture writes engine code itself through the real API (no faults).
static unsigned char* image=nullptr;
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
static bool Stock() {return !std::memcmp(image+CommandHook::Rva,CommandHook::Entry,6);}
static bool Clean() {return Stock() && Protection(CommandHook::Rva)==PAGE_EXECUTE_READ;}
static bool Hooked() {return image[CommandHook::Rva]==0xe9 && image[CommandHook::Rva+5]==0x90;}
static void (__cdecl* threadInvoke)(unsigned long)=nullptr;
static DWORD WINAPI OffThread(void*) {threadInvoke(17);return 0;}
__declspec(naked) static bool DirtyFalse(unsigned long) {
    __asm {
        mov eax,12345600h
        ret
    }
}
__declspec(naked) static bool DirtyTrue(unsigned long) {
    __asm {
        mov eax,12345601h
        ret
    }
}
// Its own function: inline asm that loads EBX must not share a frame the
// optimizer may address through EBX (C4731 once main grew, T-1107).
static __declspec(noinline) void PreserveProbe(void (__cdecl* invoke)(unsigned long),unsigned int& beforeOut,unsigned int& afterOut,
    int& ebxOut,int& esiOut,int& ediOut) {
    unsigned int beforeMxcsr=0,afterMxcsr=0;int ebxAfter=0,esiAfter=0,ediAfter=0;
    __asm {
        stmxcsr beforeMxcsr
        push ebx
        push esi
        push edi
        mov ebx,11223344h
        mov esi,22334455h
        mov edi,33445566h
        push 17
        call invoke
        add esp,4
        mov ebxAfter,ebx
        mov esiAfter,esi
        mov ediAfter,edi
        pop edi
        pop esi
        pop ebx
        stmxcsr afterMxcsr
    }
    beforeOut=beforeMxcsr;afterOut=afterMxcsr;ebxOut=ebxAfter;esiOut=esiAfter;ediOut=ediAfter;
}
int main() {
    for(size_t i=0;i<sizeof(commandCRC)/sizeof(commandCRC[0]);++i) commandCRC[i]=100+static_cast<unsigned long>(i);
    for(int i=0;i<8;++i) commandContextCRC[i]=1000+i;
    commandContextCRC[4]=commandCRC[5];
    commandContextCRC[5]=commandCRC[6];
    PublishRows(KEY4,true);TakeQueuedKeys();
    const auto epoch=PanelEpoch();
    Check(!NativeCommandInput(commandCRC[5]) && TakeQueuedKeys()==KEY4,"AutoDeploy queues slot4 and keeps native dispatch");
    // The recycler's native slot 4 leaves the menu open; the mission closes it
    // only while the panel epoch of the captured row is still current (T-488).
    Check(PanelEpoch()==epoch && RowListed(4),"captured AutoDeploy keeps its panel epoch for the mission's close");
    PublishRows(0,true);TakeQueuedKeys();
    Check(!NativeCommandInput(commandCRC[5]) && TakeQueuedKeys()==0,"unlisted slot4 remains native Hold/member selection");
    PublishRows(KEY5,true);TakeQueuedKeys();
    const auto epoch5=PanelEpoch();
    Check(!NativeCommandInput(commandCRC[6]) && TakeQueuedKeys()==KEY5,"Medics queues slot5 and keeps native dispatch");
    Check(PanelEpoch()==epoch5 && RowListed(5),"captured Medics keeps its panel epoch for the mission's close");
    PublishRows(0,true);TakeQueuedKeys();
    Check(!NativeCommandInput(commandCRC[6]) && TakeQueuedKeys()==0,"unlisted slot5 remains native production/member selection");
    Check(std::strcmp(commandContextNames[0],"control.command.item~.trigger")==0,"tilde observer matches the native SELECT UNIT command");
    for(int key:{6,7,8}) {
        PublishRows(KEY6|KEY7|KEY8,true);PublishSelection(9);TakeQueuedKeys();
        Check(!NativeCommandInput(commandContextCRC[0]),"opening SELECT UNIT retains native dispatch");
        Check(!NativeCommandInput(commandCRC[key-5]),"a member digit retains native dispatch");
        Check(TakeQueuedKeys()==0,"F4 tilde member selection cannot queue the previous tactical row before the UI timer");
    }
    image=static_cast<unsigned char*>(VirtualAlloc(nullptr,vrv::messages::EngineImageSize,MEM_RESERVE,PAGE_NOACCESS));
    Check(image!=nullptr,"reserve relocated native engine image");
    Check(VirtualAlloc(image,4096,MEM_COMMIT,PAGE_READWRITE)!=nullptr,"commit headers");
    auto* dos=reinterpret_cast<IMAGE_DOS_HEADER*>(image);dos->e_magic=IMAGE_DOS_SIGNATURE;dos->e_lfanew=0x100;
    auto* nt=reinterpret_cast<IMAGE_NT_HEADERS32*>(image+0x100);nt->Signature=IMAGE_NT_SIGNATURE;
    nt->FileHeader.Machine=IMAGE_FILE_MACHINE_I386;nt->FileHeader.TimeDateStamp=vrv::messages::EngineTimestamp;
    nt->OptionalHeader.Magic=IMAGE_NT_OPTIONAL_HDR32_MAGIC;nt->OptionalHeader.SizeOfImage=vrv::messages::EngineImageSize;
    auto* entry=image+CommandHook::Rva;
    Check(VirtualAlloc(image+(CommandHook::Rva&~0xfffU),4096,MEM_COMMIT,PAGE_READWRITE)!=nullptr,"commit native handler");
    std::memcpy(entry,CommandHook::Entry,6);
    // Exact native prologue and a cdecl body counting original dispatches.
    unsigned char body[]={0xb8,0,0,0,0,0xff,0x00,0x5d,0xc3};
    const auto countAddress=reinterpret_cast<std::uintptr_t>(&nativeCalls);std::memcpy(body+1,&countAddress,4);
    std::memcpy(entry+6,body,sizeof(body));DWORD old=0;
    Check(VirtualProtect(entry,32,PAGE_EXECUTE_READ,&old)!=FALSE,"protect native handler");
    auto invoke=reinterpret_cast<void (__cdecl*)(unsigned long)>(entry);
    invoke(1);Check(nativeCalls==1,"baseline native dispatch executes");
    {
        CommandHook observer;
        Check(observer.Install(reinterpret_cast<HMODULE>(image),NativeCommandInput),"production observer installs before synthetic callback controls");
        PublishRows(KEY6|KEY7|KEY8,true);TakeQueuedKeys();
        const int before=nativeCalls;
        for(int i=0;i<8;++i) invoke(commandContextCRC[i]);
        for(int i=0;i<5;++i) invoke(commandCRC[i]);
        invoke(0x12345678);
        Check(nativeCalls==before+14,"optimized production observer passes every native command through the actual bridge");
        Check(observer.Remove(),"production observer restores native handler before independent controls");
        TakeQueuedKeys();
        nativeCalls=1; // Each following control starts from its original baseline.
    }
    CommandHook hook;
    Check(!hook.Install(nullptr,Capture),"reject absent image");
    ++nt->FileHeader.TimeDateStamp;Check(!hook.Install(reinterpret_cast<HMODULE>(image),Capture),"reject unknown engine version");--nt->FileHeader.TimeDateStamp;
    // The mission publishes which rows this game offers; the trampoline only
    // queues a listed key and never touches the UI inside the dispatch.
    PublishRows(KEY6|KEY7,false);
    Check(!RowListed(6)&&!RowListed(7),"no authority publishes no rows");
    PublishRows(KEY6|KEY7,true);
    Check(RowListed(6)&&RowListed(7)&&!RowListed(8)&&!RowListed(0),"only the rows this game offers are listed");
    Check(QueueKey(6)&&!QueueKey(8)&&!QueueKey(0),"only a listed key is queued");
    Check(TakeQueuedKeys()==KEY6&&TakeQueuedKeys()==0,"the world-zero drain empties the queue exactly once");
    // The engine's own list turns rows 1..N into the units themselves. Its page
    // carries no VRV row, so every digit stays the engine's there.
    PublishRows(0,true);
    PublishSelection(6);
    Check(NativeUnitRow(6)&&!NativeUnitRow(0),"the unit list owns its member rows");
    Check(!QueueKey(6),"a member row never reaches VRV's order");
    PublishSelection(8);
    Check(NativeUnitRow(7)&&NativeUnitRow(8)&&!NativeUnitRow(9),"keys 7 and 8 stay member rows in a group of eight");
    Check(!QueueKey(7)&&!QueueKey(8),"the visible unit list keeps its digits");
    PublishSelection(10);
    Check(NativeUnitRow(0),"the tenth selected unit owns key 0");
    // T-333: a drawn Defend or Secure Pools row is drawn on top of the engine's
    // member line, so a combat group of seven or more reaches the row the
    // player sees instead of the member hidden underneath it.
    PublishRows(KEY6|KEY7|KEY8,true);
    PublishSelection(9);
    Check(!NativeUnitRow(7)&&!NativeUnitRow(8),"a covered member line is not the visible row");
    Check(QueueKey(7)&&QueueKey(8)&&!QueueKey(9),"a drawn group row keeps its own digit");
    TakeQueuedKeys();
    PublishRows(KEY7,false);
    PublishSelection(9);
    Check(NativeUnitRow(7)&&!QueueKey(7),"a client with no row authority leaves the digits to the engine");
    PublishSelection(0);
    PublishRows(0,true);
    Check(!QueueKey(9),"a key with no VRV row keeps its native action");
    SetEnvironmentVariableA("VRV_NATIVE_COMMAND_PROBE","0");
    Check(!hook.Install(reinterpret_cast<HMODULE>(image),Capture),"the explicit opt-out leaves the native command handler untouched");
    Check(!std::memcmp(entry,CommandHook::Entry,6),"the opt-out preserves the original command bytes");
    SetEnvironmentVariableA("VRV_NATIVE_COMMAND_PROBE",nullptr);
    Check(Clean(),"a refused install writes nothing and leaves the protection alone");

    // ---- T-1107 fault injection on the PAGE_EXECUTE_READ handler page ------
    {
        const auto module=reinterpret_cast<HMODULE>(image);
        const void* page=image+(CommandHook::Rva&~0xfffU);
        auto honest=[&](const char* why) {(void)why;NEW_ONLY(Check(Clean() || hook.Active(),why));};
        auto settled=[&](const char* why) {
            fault::Heal();
            Check(hook.Remove() && Clean(),why);
            NEW_ONLY(Check(!hook.Active() && hook.Current()==vrv::nativepatch::State::Inactive,"and the hook holds nothing afterwards"));
        };
        // 1. Install: the protection does not come back.
        fault::restore={page,0,-1};
        Check(!hook.Install(module,Capture) && Stock(),"install fails when its protection cannot come back, bytes back to stock");
        honest("a protection left writable at install stays owed");
        NEW_ONLY(Check(hook.Current()==vrv::nativepatch::State::Pending,"and the hook says what it owes"));
        settled("a refused protection at install is settled by the next removal");
        // 2. Install: the flush is refused.
        fault::flush={page,0,-1};
        Check(!hook.Install(module,Capture) && Stock(),"install fails when the flush is refused, bytes back to stock");
        NEW_ONLY(Check(hook.Active(),"a refused flush at install stays owed"));
        settled("a refused flush at install is settled by the next removal");
        // 3. Install: write access refused, nothing written.
        fault::unlock={page,0,-1};
        Check(!hook.Install(module,Capture) && Clean(),"refused write access writes nothing");
        NEW_ONLY(Check(!hook.Active(),"and leaves nothing owed"));
        settled("nothing to settle after refused write access");
        // 4. Install: one transient refusal of the protection is retried.
        fault::restore={page,0,1};
        Check(hook.Install(module,Capture) && Hooked() && Protection(CommandHook::Rva)==PAGE_EXECUTE_READ,
            "a transient protection refusal is retried at install");
        settled("the hook installed after a retry removes exactly");
        // 5. Removal: the protection does not come back.
        Check(hook.Install(module,Capture),"install for the removal cases");
        fault::restore={page,0,-1};
        Check(!hook.Remove() && Stock(),"removal fails when its protection cannot come back, stock bytes back");
        honest("a protection left writable at removal stays owed");
        Check(!hook.Remove(),"and a second removal does not claim success while it is owed");
        CommandHook other;
        Check(!other.Install(module,Capture),"no other hook takes a site that is still owed");
        settled("a refused protection at removal is settled once it heals");
        // 6. Removal: the flush is refused.
        Check(hook.Install(module,Capture),"install again");
        fault::flush={page,0,-1};
        Check(!hook.Remove(),"removal fails when the flush is refused");
        NEW_ONLY(Check(hook.Active(),"a refused flush at removal stays owed"));
        settled("a refused flush at removal is settled once it heals");
        // 7. Removal: write access refused; the hook stays, its callback off.
        Check(hook.Install(module,Capture),"install again");
        fault::unlock={page,0,-1};
        Check(!hook.Remove() && Hooked(),"removal without write access keeps the hook bytes");
        NEW_ONLY(Check(hook.Active() && hook.Current()==vrv::nativepatch::State::Active,"and reports them as its own"));
        const int native=nativeCalls,took=captured;
        invoke(0x12345678);
        Check(nativeCalls==native+1 && captured==took,"a hook that could not be removed no longer asks the mission DLL");
        NEW_ONLY(Check(hook.Install(module,Capture),"a verified hook left in place is armed again by the next install");
            invoke(0x12345678);Check(nativeCalls==native+1 && captured==took+1,"and its callback takes the key again"));
        settled("the hook is removed once write access heals");
        // 8. Install after an install that left a debt.
        fault::restore={page,0,-1};
        Check(!hook.Install(module,Capture),"an install that leaves a debt");
        fault::Heal();
        Check(hook.Install(module,Capture) && Hooked() && Protection(CommandHook::Rva)==PAGE_EXECUTE_READ,"the next install settles the debt and installs");
        settled("and removes exactly");
#ifndef VRV_COMMAND_PREIMAGE
        // 9. Adversarial schedule (T-1107 VERIFY): every kind of call, refused
        // from its n-th occurrence for 1, 2, 3 or all later calls, across one
        // install and one removal. The site is never half written, a hook in
        // the image always has an owner that no other hook can displace, the
        // callback is live exactly when the install succeeded, and once the
        // fault heals one Remove settles it and frees the site for another hook.
        {
            int schedules=0;
            for(fault::Rule* kind:{&fault::unlock,&fault::restore,&fault::flush})
            for(int skip=0;skip<6;++skip) for(int fail:{1,2,3,-1}) {
                ++schedules;
                *kind=fault::Rule{page,skip,fail};
                const bool installed=hook.Install(module,Capture);
                Check(Stock() || Hooked(),"a schedule never leaves the site half written");
                Check(!Hooked() || hook.Active(),"a hook in the image is always owned");
                {
                    CommandHook rival;
                    Check(!hook.Active() || !rival.Install(module,Capture),"no other hook displaces an owner with a site or a debt");
                }
                eligible=true;
                const int dispatched=nativeCalls,taken=captured;
                invoke(0x12345678);
                Check(installed?(captured==taken+1 && nativeCalls==dispatched):(captured==taken && nativeCalls==dispatched+1),
                    "the callback is live exactly when the install reported success");
                hook.Remove();
                Check(Stock() || Hooked(),"a removal never leaves the site half written");
                Check(!Hooked() || hook.Active(),"a hook left by a removal is still owned");
                const int after=nativeCalls,still=captured;
                invoke(0x12345678);
                Check(nativeCalls==after+1 && captured==still,"after a removal, even a failed one, the callback is off");
                settled("every schedule settles once the fault heals");
                CommandHook next;
                Check(next.Install(module,Capture) && next.Remove() && Clean(),"and the settled site is free for another hook");
            }
            std::printf("adversarial: %d fault schedules across install and removal settle exactly\n",schedules);
        }
#endif
        std::printf("faults: %d calls refused; every byte and protection the hook changed stays its own and settles exactly\n",fault::refused);
        nativeCalls=1;captured=0;observed=0;eligible=true; // the controls below start from their baseline
    }
    Check(hook.Install(reinterpret_cast<HMODULE>(image),Capture),"a default session installs the trampoline");
    Check(hook.Install(reinterpret_cast<HMODULE>(image),Capture),"installation is idempotent");
    CommandHook second;Check(!second.Install(reinterpret_cast<HMODULE>(image),Capture),"reject a second hook owner");
    invoke(0x12345678);Check(captured==1&&nativeCalls==1&&observed==0x12345678,"handled tactical command skips native action exactly once");
    invoke(17);Check(captured==1&&nativeCalls==2&&observed==17,"other native commands pass through with the original argument");
    eligible=false;invoke(0x12345678);
    Check(captured==1&&nativeCalls==3,"same key in a native submenu retains original dispatch");
    // The native callback has an LTCG register contract; the dispatcher must
    // not leak its C++ callback's volatile registers or floating-point state.
    unsigned int beforeMxcsr=0,afterMxcsr=0;int ebxAfter=0,esiAfter=0,ediAfter=0;
    PreserveProbe(invoke,beforeMxcsr,afterMxcsr,ebxAfter,esiAfter,ediAfter);
    Check(ebxAfter==0x11223344&&esiAfter==0x22334455&&ediAfter==0x33445566&&beforeMxcsr==afterMxcsr,"native fallback preserves registers and SIMD control state");
    // D4 evidence: dispatches off the installing thread are counted.
    NEW_ONLY(Check(hook.Calls()>0 && hook.OffThreadCalls()==0,"dispatches on the installing thread are counted as such"));
    threadInvoke=invoke;
    {
        HANDLE worker=CreateThread(nullptr,0,OffThread,nullptr,0,nullptr);
        Check(worker && WaitForSingleObject(worker,10000)==WAIT_OBJECT_0,"a dispatch on another thread");
        CloseHandle(worker);
    }
    Check(nativeCalls==5,"the other thread's command reaches the engine");
    NEW_ONLY(Check(hook.OffThreadCalls()==1,"is counted off the main thread"));
    unsigned char first[6];std::memcpy(first,entry,6);
    Check(hook.Remove(),"restore native handler");
    Check(!std::memcmp(entry,CommandHook::Entry,6),"restore exact native instructions");
    invoke(0x12345678);Check(nativeCalls==6&&captured==1,"native dispatch survives removal");
    Check(hook.Remove(),"removal is idempotent");
    Check(Clean(),"and the page keeps its protection");
    NEW_ONLY(Check(hook.Install(reinterpret_cast<HMODULE>(image),Capture) && !std::memcmp(entry,first,6) && hook.Remove(),
        "the trampoline is built once and reused, never freed under a thread inside it"));
    CommandHook production;
    Check(production.Install(reinterpret_cast<HMODULE>(image),NativeCommandInput),"install the actual production observer behind the x86 trampoline");
    PublishRows(KEY6|KEY7|KEY8,true);TakeQueuedKeys();
    const int originalDispatches=nativeCalls;
    invoke(commandContextCRC[0]);invoke(commandCRC[1]);
    Check(nativeCalls==originalDispatches+2&&TakeQueuedKeys()==0,"the native trampoline passes tilde and member 6 through without an old tactical request");
    // T-327: ordinary keys must retain native dispatch so Tab, Space and
    // the other digits can continue to close and navigate the native menu.
    {
        bool neverClaims=true;
        for(int i=0;i<8;++i) neverClaims = neverClaims && !NativeCommandInput(commandContextCRC[i]);
        for(int i=0;i<5;++i) neverClaims = neverClaims && !NativeCommandInput(commandCRC[i]);
        neverClaims = neverClaims && !NativeCommandInput(0x5a5a5a5aUL);
        Check(neverClaims,"without a covered morph row, the engine keeps its own dispatch (T-327)");
        const int before=nativeCalls;
        for(int i=0;i<5;++i) invoke(commandCRC[i]);
        Check(nativeCalls==before+5,"every tactical digit still reaches the native dispatcher");
        Check(TakeQueuedKeys()==(RowMask()&(KEY6|KEY7|KEY8)),"only the drawn rows are queued for the mission");
    }
    {
        PublishRows(KEY6|KEY7|KEY8,true,KEY6|KEY7|KEY8);
        const auto morphEpoch=PanelEpoch();
        const int before=nativeCalls;
        invoke(commandCRC[2]);invoke(commandCRC[3]);
        Check(nativeCalls==before && TakeQueuedKeys()==(KEY7|KEY8),"the real trampoline queues 7/8 and skips the covered native morph commands");
        Check(PanelEpoch()==morphEpoch,"covered morph keys leave the panel epoch available for the mission to close");
        invoke(commandCRC[1]);invoke(commandCRC[4]);invoke(commandCRC[0]);
        Check(nativeCalls==before+3 && TakeQueuedKeys()==KEY6,"Hunt, Bailout and Recycle still reach native dispatch");
        invoke(commandContextCRC[6]);invoke(commandCRC[2]);invoke(commandCRC[3]);
        Check(nativeCalls==before+6 && TakeQueuedKeys()==0,"native Tab retires both morph exclusions immediately");
        PublishRows(KEY7|KEY8,false,KEY7|KEY8);
        invoke(commandCRC[2]);invoke(commandCRC[3]);
        Check(nativeCalls==before+8 && TakeQueuedKeys()==0,"without tactical authority both morph keys remain native");
        PublishRows(KEY7|KEY8,true,KEY7|KEY8);
        invoke(commandContextCRC[0]);invoke(commandCRC[2]);invoke(commandCRC[3]);
        Check(nativeCalls==before+11 && TakeQueuedKeys()==0,"tilde and the native squad digits pass through after a morph overlay");
    }
    Check(production.Remove(),"restore after production observer integration test");
    {
        CommandHook abi;
        const int before=nativeCalls;
        Check(abi.Install(reinterpret_cast<HMODULE>(image),DirtyFalse),"install an ABI-valid false observer with dirty upper EAX bytes");
        invoke(commandContextCRC[6]);
        Check(nativeCalls==before+1,"AL=false must preserve native dispatch even when upper EAX bytes are nonzero");
        Check(abi.Remove(),"remove the dirty false observer");
        Check(abi.Install(reinterpret_cast<HMODULE>(image),DirtyTrue),"install an ABI-valid true observer with dirty upper EAX bytes");
        invoke(commandCRC[1]);
        Check(nativeCalls==before+1,"AL=true still claims exactly one dispatch");
        Check(abi.Remove(),"remove the dirty true observer");
    }
    {   // Last: another writer changes the entry.
        CommandHook tail;
        Check(tail.Install(reinterpret_cast<HMODULE>(image),Capture),"next session can install again");
        unsigned char patch[6];std::memcpy(patch,entry,6);
        const unsigned char foreign=static_cast<unsigned char>(patch[5]^1);Poke(CommandHook::Rva+5,&foreign,1);
        Check(!tail.Remove(),"a conflicting third-party patch is never overwritten");
        Check(entry[5]==foreign && Protection(CommandHook::Rva)==PAGE_EXECUTE_READ,"the foreign byte and the page protection stay");
        Poke(CommandHook::Rva,patch,6);
        const int before=nativeCalls,took=captured;eligible=true;
        invoke(0x12345678);
        Check(nativeCalls==before+1 && captured==took,"the retained trampoline is native after a refused removal");
        NEW_ONLY(Check(!tail.Remove() && tail.Current()==vrv::nativepatch::State::Conflict && Hooked(),
            "a site seen changed by another writer is never written again, even when it looks like the hook again"));
        NEW_ONLY(Check(!tail.Install(reinterpret_cast<HMODULE>(image),Capture),"and the hook does not install over it"));
    }
    SetEnvironmentVariableA("VRV_NATIVE_COMMAND_PROBE",nullptr);
    VirtualFree(image,0,MEM_RELEASE);
    std::printf("PASS: %d executed x86 native command input checks.\n",checks);
	return 0;
}
