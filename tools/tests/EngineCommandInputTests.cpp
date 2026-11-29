#include "EngineCommandInput.h"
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
    auto* image=static_cast<unsigned char*>(VirtualAlloc(nullptr,vrv::messages::EngineImageSize,MEM_RESERVE,PAGE_NOACCESS));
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
    Check(ebxAfter==0x11223344&&esiAfter==0x22334455&&ediAfter==0x33445566&&beforeMxcsr==afterMxcsr,"native fallback preserves registers and SIMD control state");
    Check(hook.Remove(),"restore native handler");
    Check(!std::memcmp(entry,CommandHook::Entry,6),"restore exact native instructions");
    invoke(0x12345678);Check(nativeCalls==5&&captured==1,"native dispatch survives removal");
    Check(hook.Remove(),"removal is idempotent");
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
    SetEnvironmentVariableA("VRV_NATIVE_COMMAND_PROBE",nullptr);
    VirtualFree(image,0,MEM_RELEASE);
    std::printf("PASS: %d executed x86 native command input checks.\n",checks);
	return 0;
}
