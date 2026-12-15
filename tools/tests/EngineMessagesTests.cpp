// Betty text/trigger filters: the production x86 hooks against a relocated
// synthetic PE.
//
// T-1108 (T-1106 wave III, defects D1-D4 in docs/NATIVE_PATCH_AUDIT.md): the
// site pages are PAGE_EXECUTE_READ like engine code, and the filters'
// VirtualProtect and FlushInstructionCache calls go through a fault injector
// (macros around the header include): a refused unlock, flush or protection
// return at install and in removal, transient and persistent. A filter never
// leaves a half-written site, a removal without write access leaves the hook
// pass-through and inert, and once the fault heals one Remove settles it with
// the exact stock bytes and PAGE_EXECUTE_READ. Built with VRV_MESSAGES_PREIMAGE
// against the T-1107 header the fixture must fail (that header takes RWX for
// the original protection after a refused restore, forgets the site and frees
// the trampoline).
#include <Windows.h>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>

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
#include "EngineMessages.h"
#undef VirtualProtect
#undef FlushInstructionCache

#ifdef VRV_MESSAGES_PREIMAGE
#define NEW_ONLY(statement)
#else
#define NEW_ONLY(statement) statement
#endif

bool GetOutputPath(size_t&,wchar_t*) {return false;}
#include "BettyPreferences.h"

using namespace vrv::messages;
using Handle=int;
static bool commNetwork=false,commPowered=false;
static int commSounds=0,commAnimations=0;
bool IsNetworkOn() {return commNetwork;}
static bool IsTeamplayOn() {return false;}
static int GetLocalPlayerTeamNumber() {return 1;}
static int GetCommanderTeam(int team) {return team;}
static bool IsAround(int h) {return h==1;}
static int GetTeamNum(int) {return 1;}
static int GetPower(int) {return commPowered?1:-1;}
static void SetAnimation(int,const char*,int) {++commAnimations;}
static void StartAnimation(int) {}
static char GetRaceOfTeam(int) {return 'i';}
static bool DoesFileExist(const char*) {return true;}
static bool OpenODF(const char*) {return true;}
static void CloseODF(const char*) {}
static void GetODFString(const char*,const char*,const char*,size_t size,char* out,const char*) {strcpy_s(out,size,"abetty13.wav");}
static int StartSoundEffect(const char*) {++commSounds;return 1;}
struct WorldRules {int m_NumComms=1,m_Comm[4]={1};bool m_CommPowered[4]={};void UpdateComms();};
#include "world_betty_impl.inc"
static int checks=0;
void Check(bool condition,const char* message)
{
    ++checks;
    if(!condition) { std::fprintf(stderr,"FAIL: %s\n",message); std::exit(1); }
}
static DWORD Protection(const void* at)
{
    MEMORY_BASIC_INFORMATION region={};
    return VirtualQuery(at,&region,sizeof(region))?region.Protect:0;
}

struct EngineImage {
    unsigned char* image;
    unsigned char* entry;
    IMAGE_NT_HEADERS32* nt;
    EngineImage()
    {
        image=static_cast<unsigned char*>(VirtualAlloc(nullptr,EngineImageSize,MEM_RESERVE,PAGE_NOACCESS));
        Check(image!=nullptr,"reserve relocated engine image");
        Check(VirtualAlloc(image,4096,MEM_COMMIT,PAGE_READWRITE)!=nullptr,"commit PE headers");
        entry=image+TextRva;
        Check(VirtualAlloc(image+(TextRva&~0xfffU),4096,MEM_COMMIT,PAGE_EXECUTE_READWRITE)!=nullptr,"commit text page");
        auto* dos=reinterpret_cast<IMAGE_DOS_HEADER*>(image);
        dos->e_magic=IMAGE_DOS_SIGNATURE; dos->e_lfanew=0x100;
        nt=reinterpret_cast<IMAGE_NT_HEADERS32*>(image+0x100);
        nt->Signature=IMAGE_NT_SIGNATURE;
        nt->FileHeader.Machine=IMAGE_FILE_MACHINE_I386;
        nt->FileHeader.TimeDateStamp=EngineTimestamp;
        nt->OptionalHeader.Magic=IMAGE_NT_OPTIONAL_HDR32_MAGIC;
        nt->OptionalHeader.SizeOfImage=EngineImageSize;
        std::memcpy(entry,TextEntry,sizeof(TextEntry));
        std::memcpy(entry+TextExitOffset,TextExit,sizeof(TextExit));
        // A real x86 callee with the engine's exact prologue and register ABI:
        // count text output through EDX, return the received ECX, unwind.
        const unsigned char body[]={0xff,0x02,0x8b,0xc1,0x81,0xc4,0x9c,0,0,0,0x5d,0xc3};
        std::memcpy(entry+sizeof(TextEntry),body,sizeof(body));
        // Betty has an independent register-argument queue. Its first CALL
        // must still reach the original game-mode helper after relocation.
        auto* trigger=image+TriggerRva;
        std::memcpy(trigger,TriggerEntry,sizeof(TriggerEntry));
        std::memcpy(trigger+5,TriggerCheck,sizeof(TriggerCheck));
        const unsigned char enqueue[]={0xff,0x02,0x8b,0xc1,0xc3};
        std::memcpy(trigger+10,enqueue,sizeof(enqueue));trigger[0x4b]=0xc3;
        std::int32_t callOffset=0;std::memcpy(&callOffset,TriggerEntry+1,4);
        auto* helper=trigger+5+callOffset;
        Check(VirtualAlloc(reinterpret_cast<void*>(reinterpret_cast<std::uintptr_t>(helper)&~0xfffU),4096,MEM_COMMIT,PAGE_EXECUTE_READWRITE)!=nullptr,"commit Betty mode helper");
        const unsigned char mode[]={0xb8,5,0,0,0,0xc3};std::memcpy(helper,mode,sizeof(mode));
        Check(VirtualAlloc(image+(QueueHeadRva&~0xfffU),8192,MEM_COMMIT,PAGE_READWRITE)!=nullptr,"commit dedicated Betty ring state");
        *reinterpret_cast<std::uintptr_t*>(image+QueueHeadRva)=reinterpret_cast<std::uintptr_t>(image+QueueBeginRva);
        *reinterpret_cast<std::uintptr_t*>(image+QueueTailRva)=reinterpret_cast<std::uintptr_t>(image+QueueBeginRva);
        Protect(PAGE_EXECUTE_READ);
    }
    HMODULE Module() const { return reinterpret_cast<HMODULE>(image); }
    void Protect(DWORD protection) { DWORD old=0; Check(VirtualProtect(entry,0x10d,protection,&old)!=FALSE,"protect text page"); }
    DWORD Protection() const { return ::Protection(entry); }
    void Byte(size_t offset,unsigned char value) { Protect(PAGE_EXECUTE_READWRITE); entry[offset]=value; Protect(PAGE_EXECUTE_READ); }
    int Emit(int event,int* count) const { return reinterpret_cast<int (__fastcall*)(int,int*)>(entry)(event,count); }
    int Betty(int event,int* count) const { return reinterpret_cast<int (__fastcall*)(int,int*)>(image+TriggerRva)(event,count); }
    ~EngineImage() { VirtualFree(image,0,MEM_RELEASE); }
};

struct Site {
    unsigned char* at;
    size_t wide;
    const unsigned char* original;
};
static bool Stock(const Site& site) {return !std::memcmp(site.at,site.original,site.wide);}
// The text jump is rel32 padded with NOPs; the Betty queue entry is the same
// five-byte CALL form as the stock prologue, so only its opcode is fixed.
static bool Hooked(const Site& site)
{
    if(site.at[0]!=0xe9) return false;
    for(size_t i=5;i<site.wide;++i) if(site.at[i]!=0x90) return false;
    return true;
}
static bool Settled(const Site& site) {return Stock(site)&&Protection(site.at)==PAGE_EXECUTE_READ;}
static unsigned char* JumpTarget(const Site& site)
{
    std::int32_t relative=0;std::memcpy(&relative,site.at+1,4);
    return site.at+5+relative;
}
static DWORD WINAPI TextOnAnotherThread(LPVOID argument)
{
    auto* engine=static_cast<EngineImage*>(argument);
    int count=0;
    engine->Emit(4,&count);
    return 0;
}

int main()
{
    EngineImage engine;
    const Site text{engine.entry,sizeof(TextEntry),TextEntry};
    const Site trigger{engine.image+TriggerRva,sizeof(TriggerEntry),TriggerEntry};
    unsigned char* const textPage=engine.image+(TextRva&~0xfffU);
    unsigned char* const queuePage=engine.image+(TriggerRva&~0xfffU);
    Check(TextAddress(engine.Module())==engine.entry,"locate by RVA at relocated base");
    TextFilter filter;
    Check(!filter.Install(nullptr),"reject null image");
    Check(!filter.Install(reinterpret_cast<HMODULE>(1)),"reject unreadable image");
    ++engine.nt->FileHeader.TimeDateStamp;
    Check(!filter.Install(engine.Module()),"reject other engine version");
    --engine.nt->FileHeader.TimeDateStamp;
    --engine.nt->OptionalHeader.SizeOfImage;
    Check(!filter.Install(engine.Module()),"reject different image layout");
    ++engine.nt->OptionalHeader.SizeOfImage;
    engine.nt->FileHeader.Machine=IMAGE_FILE_MACHINE_AMD64;
    Check(!filter.Install(engine.Module()),"reject x64 image");
    engine.nt->FileHeader.Machine=IMAGE_FILE_MACHINE_I386;
    engine.nt->OptionalHeader.Magic=IMAGE_NT_OPTIONAL_HDR64_MAGIC;
    Check(!filter.Install(engine.Module()),"reject invalid optional header");
    engine.nt->OptionalHeader.Magic=IMAGE_NT_OPTIONAL_HDR32_MAGIC;
    auto* dos=reinterpret_cast<IMAGE_DOS_HEADER*>(engine.image);
    dos->e_lfanew=-1;
    Check(!filter.Install(engine.Module()),"reject malformed PE offset");
    dos->e_lfanew=0x100;
    engine.Byte(0,0xe9);
    Check(!filter.Install(engine.Module()),"reject preexisting entry detour");
    Check(engine.entry[0]==0xe9,"leave conflicting patch intact");
    engine.Byte(0,TextEntry[0]);
    engine.Byte(TextExitOffset,0x90);
    Check(!filter.Install(engine.Module()),"reject mismatched function tail");
    engine.Byte(TextExitOffset,TextExit[0]);
    engine.Protect(PAGE_READONLY);
    Check(!filter.Install(engine.Module()),"reject nonexecutable text");
    engine.Protect(PAGE_NOACCESS);
    Check(!filter.Install(engine.Module()),"reject inaccessible text without crashing");
    engine.Protect(PAGE_EXECUTE_READ);

    int count=0;
    Check(engine.Emit(4,&count)==4 && count==1,"baseline ammo event emits text");
    const DWORD before=engine.Protection();
    Check(filter.Install(engine.Module()),"install production filter");
    Check(engine.Protection()==before,"restore code page protection after install");
    Check(filter.Install(engine.Module()),"repeated install is idempotent");
    TextFilter conflicting;
    Check(!conflicting.Install(engine.Module()),"second owner cannot stack filter");
    for(int event=-1;event<=32;++event) {
        count=0;
        engine.Emit(event,&count);
        Check(count==0,"suppress every Betty HUD/chat event, including under-attack and destruction");
    }
    // Suppressed events never dereference the object, even when it is invalid.
    engine.Emit(4,nullptr); engine.Emit(6,nullptr); engine.Emit(7,nullptr); engine.Emit(8,nullptr);
    filter.SetEnabled(true);
    count=0;
    Check(engine.Emit(7,&count)==7 && count==1,"enabling Betty text executes the original native function without repatching it");
    filter.SetEnabled(false);engine.Emit(7,&count);
    Check(count==1,"disabling Betty again immediately suppresses native text");
    Check(filter.Remove(),"remove production filter");
    Check(engine.Protection()==before,"restore code page protection after removal");
    Check(!std::memcmp(engine.entry,TextEntry,sizeof(TextEntry)),"restore exact original bytes");
    count=0; engine.Emit(4,&count); engine.Emit(6,&count); engine.Emit(7,&count); engine.Emit(8,&count);
    Check(count==4,"stock ammo and damage-critical text returns after mission end");
    Check(filter.Remove(),"repeated removal is idempotent");
    for(int mission=0;mission<8;++mission) {
        TextFilter next;
        Check(next.Install(engine.Module()),"subsequent mission installs filter");
        count=0; engine.Emit(4,&count); engine.Emit(5,&count); engine.Emit(6,&count); engine.Emit(7,&count); engine.Emit(8,&count);
        Check(count==0,"subsequent mission suppresses all Betty text");
    }
    Check(Settled(text),"the last mission's destructor restores the entry");

    // --- refused page calls at install and removal ---------------------------
    {
        // A protection return refused for good at install leaves the page
        // writable and the original bytes back; the same owner settles it.
        TextFilter failed;
        fault::restore=fault::Rule{textPage,0,-1};
        Check(!failed.Install(engine.Module()),"install fails while its page protection cannot be given back");
        Check(Stock(text),"a failed install leaves the exact original bytes");
        Check(Protection(text.at)==PAGE_EXECUTE_READWRITE,"the refused protection is still owed to the page");
        NEW_ONLY(Check(failed.Current()==vrv::nativepatch::State::Pending,"the refused protection is a pending debt"));
        count=0;engine.Emit(4,&count);
        Check(count==1,"a failed install does not leave text suppressed");
        fault::Heal();
        Check(failed.Remove(),"the removal after a refused protection succeeds once healed");
        Check(Settled(text),"a refused protection at install is settled by the next removal");
    }
    {
        // A flush refused for good at install: bytes are back, the flush and
        // the original protection are still owed, and a healed Remove settles.
        TextFilter failed;
        fault::flush=fault::Rule{textPage,0,-1};
        Check(!failed.Install(engine.Module()),"install fails while the instruction cache cannot be flushed");
        Check(Stock(text),"a refused flush leaves the exact original bytes");
        Check(Protection(text.at)==PAGE_EXECUTE_READ,"a refused flush still returns the page protection");
        NEW_ONLY(Check(failed.Current()==vrv::nativepatch::State::Pending,"the refused flush is a pending debt"));
        fault::Heal();
        Check(failed.Remove(),"the removal after a refused flush succeeds once healed");
        Check(Settled(text),"a refused flush at install is settled by the next removal");
    }
    {
        // No write access at install: nothing is written, nothing is owed.
        TextFilter failed;
        fault::unlock=fault::Rule{textPage,0,-1};
        Check(!failed.Install(engine.Module()),"install fails without write access");
        Check(Settled(text),"a refused unlock at install writes nothing");
        count=0;engine.Emit(4,&count);
        Check(count==1,"a refused unlock leaves the stock text path running");
        fault::Heal();
        Check(failed.Remove(),"nothing is owed after a refused unlock");
    }
    {
        // A protection return refused for good in removal: the original bytes
        // are back, the page is still writable, and the next Remove settles.
        TextFilter failed;
        Check(failed.Install(engine.Module()),"install on a healthy page");
        fault::restore=fault::Rule{textPage,0,-1};
        Check(!failed.Remove(),"removal reports a protection it could not give back");
        Check(Stock(text),"a failed removal leaves the exact original bytes");
        Check(Protection(text.at)==PAGE_EXECUTE_READWRITE,"a failed removal leaves the protection owed");
        fault::Heal();
        Check(failed.Remove(),"the next removal succeeds once healed");
        Check(Settled(text),"a refused protection at removal is settled by the next removal");
    }
    {
        // No write access in removal: the hook stays, but it is pass-through,
        // and the next install takes it back without writing.
        TextFilter failed;
        Check(failed.Install(engine.Module()),"install for a removal without write access");
        fault::unlock=fault::Rule{textPage,0,-1};
        Check(!failed.Remove(),"removal without write access reports failure");
        Check(Hooked(text)&&Protection(text.at)==PAGE_EXECUTE_READ,"the jump it could not take out is still the whole jump");
        count=0;engine.Emit(4,&count);
        Check(count==1,"a hook left by a failed removal runs the original text path");
        fault::Heal();
        Check(failed.Install(engine.Module()),"the next install takes the hook left in place back");
        count=0;engine.Emit(4,&count);
        Check(count==0,"the filter taken back suppresses text again");
        Check(failed.Remove(),"and is removed");
        Check(Settled(text),"a removal without write access is settled by the next removal");
    }
    {
        // D4: the trampoline is built once and never freed, so no thread can
        // be left inside freed code after a mission.
        TextFilter owner;
        Check(owner.Install(engine.Module()),"install for the trampoline lifetime check");
        unsigned char* code=JumpTarget(text);
        MEMORY_BASIC_INFORMATION region={};
        Check(VirtualQuery(code,&region,sizeof(region)) && region.State==MEM_COMMIT && region.Protect==PAGE_EXECUTE_READ,"the installed filter has executable trampoline code");
        Check(owner.Remove(),"remove before the trampoline lifetime check");
        Check(VirtualQuery(code,&region,sizeof(region)) && region.State==MEM_COMMIT && region.Protect==PAGE_EXECUTE_READ,"a removed filter keeps its trampoline code");
        Check(owner.Install(engine.Module())&&JumpTarget(text)==code,"a reinstalled filter reuses the same trampoline");
        Check(owner.Remove(),"remove after the trampoline lifetime check");
        Check(Settled(text),"the trampoline lifetime check leaves the entry settled");
    }
    {
        // D4: calls are counted, and those off the installing thread apart.
        TextFilter owner;
        Check(owner.Install(engine.Module()),"install for the off-thread counter check");
        NEW_ONLY(const long calls=owner.Calls(); const long off=owner.OffThreadCalls();
            Check(calls==0&&off==0,"a fresh filter has not dispatched"));
        count=0;engine.Emit(4,&count);
        NEW_ONLY(Check(owner.Calls()==calls+1&&owner.OffThreadCalls()==off,"a text call on the installing thread is counted on it"));
        HANDLE thread=CreateThread(nullptr,0,TextOnAnotherThread,&engine,0,nullptr);
        Check(thread!=nullptr&&WaitForSingleObject(thread,10000)==WAIT_OBJECT_0,"a text call runs on another thread");
        CloseHandle(thread);
        NEW_ONLY(Check(owner.Calls()==calls+2&&owner.OffThreadCalls()==off+1,"a text call off the installing thread is counted apart"));
        Check(owner.Remove(),"remove after the counter check");
        Check(Settled(text),"the counter check leaves the entry settled");
    }
    // A site another writer changed is a conflict for the rest of the
    // process: it is never written again, even when the bytes look ours.
    {
        TextFilter conflict;
        Check(conflict.Install(engine.Module()),"install for the conflict check");
        unsigned char owned[sizeof(TextEntry)];std::memcpy(owned,engine.entry,sizeof(owned));
        engine.Byte(8,0xcc);
        Check(!conflict.Remove(),"a site another writer changed is a conflict");
        Check(engine.entry[8]==0xcc,"the conflicting byte is left alone");
        engine.Byte(8,owned[8]);
        Check(!conflict.Remove(),"a conflict stays even when the original bytes come back");
        Check(!conflict.Install(engine.Module()),"a conflicting site is never written again");
        NEW_ONLY(Check(conflict.Current()==vrv::nativepatch::State::Conflict,"the site keeps its conflict state"));
    }
    Check(engine.entry[0]==0xe9,"the conflicting tail leaves the foreign owner's jump in place");

    TriggerFilter triggers;
    count=0;Check(engine.Betty(3,&count)==3&&count==1,"baseline Betty event reaches the separate radio queue");
    Check(triggers.Install(engine.Module()),"install guarded Betty trigger filter");
    triggers.SetEnabled(false);
    for(int event=0;event<16;++event) engine.Betty(event,&count);
    Check(count==1,"IA Off prevents Betty events from reaching the radio queue");
    // In particular the suppressed path never dereferences the event payload.
    engine.Betty(0,nullptr);
    triggers.SetEnabled(true);
    Check(engine.Betty(12,&count)==12&&count==2,"On and MPI pass through the relocated original CALL and queue body");
    for(bool network:{false,true}) for(int ia:{0,1}) for(int mpi:{0,1}) {
        vrv::betty::Preferences choice;choice.ia=ia;choice.mpi=mpi;
        triggers.SetEnabled(choice.TriggersEnabled(network));
        int delivered=0;engine.Betty(7,&delivered);
        Check(delivered==(network?mpi:ia),"each mode's own Betty toggle gates the executed native radio path");
        commNetwork=network;commPowered=true;commSounds=commAnimations=0;
        vrv::betty::Current()=choice;WorldRules comms;comms.UpdateComms();
        Check(commSounds==(network?mpi:ia),"satellite Betty sounds obey the same mode-specific audio switch");
        Check(commAnimations==1,"muting local Betty never skips the satellite's gameplay animation/state update");
    }
    triggers.SetEnabled(true);
    auto* head=reinterpret_cast<std::uintptr_t*>(engine.image+QueueHeadRva);
    auto* tail=reinterpret_cast<std::uintptr_t*>(engine.image+QueueTailRva);
    *tail=reinterpret_cast<std::uintptr_t>(engine.image+QueueBeginRva+20);
    triggers.SetEnabled(false);
    Check(*head==*tail,"Off also discards already pending Betty announcements");
    *head=1;const auto originalTail=*tail;
    Check(!triggers.ClearPending()&&*head==1&&*tail==originalTail,"invalid queue pointers are refused without writes");
    *head=reinterpret_cast<std::uintptr_t>(engine.image+QueueBeginRva);
    *tail=*head+1;
    Check(!triggers.ClearPending(),"misaligned ring pointers are refused");
    *tail=*head;
    int otherPresentation=0;engine.Emit(4,&otherPresentation);
    engine.Betty(7,&count);
    Check(otherPresentation==1&&count==2,"the Betty queue gate leaves an unrelated native entry point callable");
    Check(triggers.Remove()&&!std::memcmp(engine.image+TriggerRva,TriggerEntry,sizeof(TriggerEntry)),"mission end restores the original Betty queue entry");
    Check(engine.Betty(7,&count)==7&&count==3,"stock Betty queue returns after removal");
    {
        // The same per-mission debt repair covers the trigger site.
        TriggerFilter failed;
        fault::restore=fault::Rule{queuePage,0,-1};
        Check(!failed.Install(engine.Module()),"trigger install fails while its protection cannot be given back");
        Check(!std::memcmp(engine.image+TriggerRva,TriggerEntry,sizeof(TriggerEntry)),"a failed trigger install leaves the original CALL");
        fault::Heal();
        Check(failed.Remove(),"the trigger removal after a refused protection succeeds once healed");
        Check(Protection(engine.image+TriggerRva)==PAGE_EXECUTE_READ,"a refused trigger protection is settled by the next removal");
        unsigned char* code=nullptr;
        Check(failed.Install(engine.Module()),"trigger install for the trampoline lifetime check");
        code=JumpTarget(trigger);
        Check(failed.Remove(),"trigger remove before the trampoline lifetime check");
        MEMORY_BASIC_INFORMATION region={};
        Check(VirtualQuery(code,&region,sizeof(region))&&region.State==MEM_COMMIT&&region.Protect==PAGE_EXECUTE_READ,"a removed trigger filter keeps its trampoline code");
    }
    engine.Byte(TriggerRva-TextRva+5,0x90);
    Check(!triggers.Install(engine.Module()),"unknown Betty queue signature is rejected");
    engine.Byte(TriggerRva-TextRva+5,TriggerCheck[0]);
    std::printf("PASS: %d Betty text/trigger checks (executed x86 trampolines, %d refused page calls).\n",checks,fault::refused);
}
