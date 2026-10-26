#include "EngineMessages.h"
bool GetOutputPath(size_t&,wchar_t*) {return false;}
#include "BettyPreferences.h"
#include <cstdio>
#include <cstdlib>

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
    DWORD Protection() const { MEMORY_BASIC_INFORMATION region={}; VirtualQuery(entry,&region,sizeof(region)); return region.Protect; }
    void Byte(size_t offset,unsigned char value) { Protect(PAGE_EXECUTE_READWRITE); entry[offset]=value; Protect(PAGE_EXECUTE_READ); }
    int Emit(int event,int* count) const { return reinterpret_cast<int (__fastcall*)(int,int*)>(entry)(event,count); }
    int Betty(int event,int* count) const { return reinterpret_cast<int (__fastcall*)(int,int*)>(image+TriggerRva)(event,count); }
    ~EngineImage() { VirtualFree(image,0,MEM_RELEASE); }
};

int main()
{
    EngineImage engine;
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
    Check(!std::memcmp(engine.entry,TextEntry,sizeof(TextEntry)),"DLL-lifetime destructor restores entry");
    Check(filter.Install(engine.Module()),"install for ownership test");
    unsigned char owned[sizeof(TextEntry)]; std::memcpy(owned,engine.entry,sizeof(owned));
    engine.Byte(8,0xcc);
    Check(!filter.Remove(),"refuse to overwrite another owner's change");
    Check(engine.entry[8]==0xcc,"preserve another owner's bytes");
    engine.Byte(8,owned[8]);
    Check(filter.Remove(),"restore after original ownership returns");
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
    engine.Byte(TriggerRva-TextRva+5,0x90);
    Check(!triggers.Install(engine.Module()),"unknown Betty queue signature is rejected");
    engine.Byte(TriggerRva-TextRva+5,TriggerCheck[0]);
    std::printf("PASS: %d Betty text/trigger checks (executed x86 trampolines).\n",checks);
}
