// Native MPI order stream: the archive/replay boundaries and the player group
// disconnect guard run as real x86 code in a relocated synthetic image.
//
// T-1108 (T-1106 wave III, defects D1-D4 in docs/NATIVE_PATCH_AUDIT.md): the
// site pages are PAGE_EXECUTE_READ like engine code, and the hooks'
// VirtualProtect and FlushInstructionCache calls go through a fault injector
// (macros around the header include): a refused unlock, flush or protection
// return at install and in removal, transient and persistent. A hook never
// leaves a half-written site, its observers are off after any removal, and
// once the fault heals one Remove settles it with the exact stock bytes and
// PAGE_EXECUTE_READ. Built with VRV_ORDERS_PREIMAGE against the T-1107 header
// (a failed restore makes Remove take RWX for the original protection and
// forget the site) the fixture must fail.
#include <Windows.h>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <functional>
#include <numeric>
#include <vector>
#include "NativeOrderStream.h"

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
#include "EngineOrderStream.h"
#undef VirtualProtect
#undef FlushInstructionCache

#ifdef VRV_ORDERS_PREIMAGE
#define NEW_ONLY(statement)
#else
#define NEW_ONLY(statement) statement
#endif
using namespace vrv::orders;
static int checks,world=0;
static bool network=true;
static bool IsNetworkOn() {return network;}
static bool ImServer() {return true;}
static int CountPlayers() {return 2;}
static int GetCurWorld() {return world;}
static void VrvLog(const char*,...) {}
__declspec(naked) static void InvokeArchive(void*,void*) {
    __asm {
        mov eax,[esp+4]
        push ebx
        mov ebx,[esp+12]
        call eax
        pop ebx
        ret
    }
}
#include "native_order_observers.inc"
static void Check(bool ok,const char* label) {++checks;if(!ok) {std::fprintf(stderr,"FAIL: %s\n",label);std::exit(1);}}
struct SaveBuffer {
    std::vector<int> words;size_t cursor=0;bool loading=false;
    bool operator()(int* p,int n) {
        if(n<0) return false;
        if(loading) {if(cursor+n>words.size()) return false;std::memcpy(p,words.data()+cursor,n*4);cursor+=n;}
        else words.insert(words.end(),p,p+n);
        return true;
    }
};
static void Core() {
    Stream sender,a,b,join;
    std::vector<int> command={1,7,100,25,100,0,2048};
    for(int i=1;i<=2048;++i) command.push_back(i);
    Check(sender.Queue(command),"queue a complete 2048-unit selection");
    unsigned char bytes[1404]{};
    // A normal native order precedes each fragment and must remain unchanged.
    const unsigned char native[]={0x86,1,0,0,0,0,0,0,0,0,1,0,0,0};
    bool joined=false;int turn=7;
    for(;;++turn) {
        std::memcpy(bytes,native,sizeof(native));
        const size_t n=sender.Append(bytes+sizeof(native),1402-sizeof(native));
        if(!n) break;
        const size_t count=sizeof(native)+n;bytes[count]=0;
        Check(!std::memcmp(bytes,native,sizeof(native)),"native input survives transport append");
        Check(a.Receive(0,1,turn,bytes,count+1) && b.Receive(0,1,turn,bytes,count+1),"both peers consume the same native turn");
        if(joined) Check(join.Receive(0,1,turn,bytes,count+1),"late join continues a split transaction");
        if(!joined) {
            SaveBuffer save;
            Check(a.TransferState(false,[&](int* p,int k){return save(p,k);}),"snapshot partial selection");
            save.loading=true;
            Check(join.TransferState(true,[&](int* p,int k){return save(p,k);}),"restore partial selection for late join");
            Check(save.cursor==save.words.size(),"join consumes exactly its saved records");joined=true;
        }
    }
    auto aa=a.Take(),bb=b.Take(),jj=join.Take();
    Check(aa.size()==1 && bb.size()==1 && jj.size()==1,"fragmented cohort commits exactly once on every peer");
    Check(aa[0].words==command && aa[0].words==bb[0].words && aa[0].words==jj[0].words,"complete ordered selection survives two peers and late join");
    Check(aa[0].team==1 && aa[0].sender==0 && aa[0].turn==turn-1 && aa[0].turn==bb[0].turn,"sender and application turn come from native history");
    Check(a.Take().empty(),"drain cannot replay a committed command");
    Check(!sender.Queue({}) && !sender.Queue(std::vector<int>(Stream::MaxWords+1,1)),"reject empty and excessive messages");
    Check(!a.Receive(16,1,turn,bytes,10) && !a.Receive(0,0,turn,bytes,10),"invalid native sender/team cannot supply authority");
    Check(!a.Receive(0,1,turn,bytes,3),"truncated native frame rejected before mutation");
    Check(sender.Queue({1,6,2,25,100,0,1,777}),"queue fresh atomic command");
    size_t n=sender.Append(bytes,1402);bytes[n]=0;bytes[n-1]^=1;
    Check(a.Receive(0,1,turn,bytes,n+1) && a.Take().empty(),"corrupt commit digest cannot apply");
    Check(sender.Queue({3,1}) && sender.Queue({3,0}),"queue independent selection transitions");
    n=sender.Append(bytes,1402);bytes[n]=0;
    Check(a.Receive(1,2,turn,bytes,n+1),"other player owns its own stream");
    aa=a.Take();Check(aa.size()==2 && aa[0].team==2 && aa[1].words[1]==0,"other player's FIFO and team remain independent");
    Check(a.Receive(1,2,turn,bytes,n+1) && a.Take().empty(),"replaying the same native turn cannot toggle automation twice");
    sender.Clear();for(size_t i=0;i<Stream::MaxQueued;++i) Check(sender.Queue({3,1}),"bounded pending queue accepts its declared capacity");
    Check(!sender.Queue({3,1}),"queue overflow is reported without dropping older commands");
    unsigned char sentinel[12];std::memset(sentinel,0x7e,sizeof(sentinel));
    Check(sender.Append(sentinel,9)==0 && sentinel[0]==0x7e && sentinel[11]==0x7e,"partial record never overwrites a native tail");
}
static unsigned char* Commit(unsigned char* image,DWORD rva,size_t bytes) {
    auto* p=static_cast<unsigned char*>(VirtualAlloc(image+(rva&~0xfffu),((rva&0xfff)+bytes+4095)&~size_t(4095),MEM_COMMIT,PAGE_READWRITE));
    Check(p!=nullptr,"commit bounded synthetic engine region");return image+rva;
}
static unsigned char* Hook() {
    auto* image=static_cast<unsigned char*>(VirtualAlloc(nullptr,vrv::messages::EngineImageSize,MEM_RESERVE,PAGE_NOACCESS));
    Check(image!=nullptr,"reserve relocated public185 image");Commit(image,0,4096);
    auto* dos=reinterpret_cast<IMAGE_DOS_HEADER*>(image);dos->e_magic=IMAGE_DOS_SIGNATURE;dos->e_lfanew=0x100;
    auto* nt=reinterpret_cast<IMAGE_NT_HEADERS32*>(image+0x100);nt->Signature=IMAGE_NT_SIGNATURE;
    nt->FileHeader.Machine=IMAGE_FILE_MACHINE_I386;nt->FileHeader.TimeDateStamp=vrv::messages::EngineTimestamp;
    nt->OptionalHeader.Magic=IMAGE_NT_OPTIONAL_HDR32_MAGIC;nt->OptionalHeader.SizeOfImage=vrv::messages::EngineImageSize;
    auto* send=Commit(image,0x1db934,32);auto* receive=Commit(image,0x1dc677,32);
    const unsigned char sendBody[]={0x33,0xc0,0x66,0x39,0x43,0x14,0xc3};
    const unsigned char receiveBody[]={0x68,0x1c,6,0,0,0x83,0xc4,4,0xc2,8,0};
    std::memcpy(send,sendBody,sizeof(sendBody));std::memcpy(receive,receiveBody,sizeof(receiveBody));
    auto* globals=Commit(image,0x4baa54,8);
    *reinterpret_cast<int*>(Commit(image,0x45d9fc,4))=1;
    std::vector<unsigned char> players(2*0xf70),manager(0x250),history(2*0x3e010),data(1404);
    players[0x12]=1;players[0xf70+0x12]=2;
    *reinterpret_cast<unsigned char**>(globals)=players.data();*reinterpret_cast<int*>(globals+4)=2;
    *reinterpret_cast<unsigned char**>(manager.data()+0x10)=data.data();
    *reinterpret_cast<unsigned short*>(manager.data()+0x16)=1404;
    *reinterpret_cast<unsigned char**>(manager.data()+0x1f0)=history.data();
    DWORD old=0;VirtualProtect(send,32,PAGE_EXECUTE_READ,&old);VirtualProtect(receive,32,PAGE_EXECUTE_READ,&old);
    auto module=reinterpret_cast<HMODULE>(image);
    ++nt->FileHeader.TimeDateStamp;
    Check(!engineStream.Install(module,NativeArchiveOrders,NativeReplayOrders),"unknown engine cannot install transport");--nt->FileHeader.TimeDateStamp;
    Check(engineStream.Install(module,NativeArchiveOrders,NativeReplayOrders),"production history/archive observers install");
    Check(CanUseTacticalInput(),"a second connected player retains tactical input through the installed native transport");
    Check(engineStream.Install(module,NativeArchiveOrders,NativeReplayOrders),"repeated install preserves the original boundaries");
    Check(stream.Queue({1,8,2,25,100,0,1,999}),"queue production transport message");
    auto* nativeManager=manager.data();
    InvokeArchive(send,nativeManager);
    auto* size=reinterpret_cast<unsigned short*>(manager.data()+0x14);
    Check(*size>0 && *size<1403,"actual archive bridge appends before native terminator");
    data[*size]=0;const int turn=42;
    auto* frame=history.data()+0x3e010+(turn&511)*0x1f0;
    *reinterpret_cast<unsigned char**>(frame+0x20)=data.data();
    *reinterpret_cast<unsigned short*>(frame+0x24)=*size+1;
    using Replay=void (__thiscall*)(void*,int,int);
    auto replay=reinterpret_cast<Replay>(receive);
    world=1;replay(nativeManager,1,turn);Check(stream.Take().empty(),"predicted world cannot admit gameplay commands");
    world=0;replay(nativeManager,1,turn);
    auto messages=stream.Take();
    Check(messages.size()==1 && messages[0].team==2 && messages[0].sender==1 && messages[0].turn==turn,"actual replay bridge uses original ECX and stack sender/turn");
    Check(messages[0].host==1,"host authority comes from the native server index rather than a payload flag");
    Check(messages[0].words.back()==999,"actual relocated trampolines retain complete payload");
    *size=1398;Check(stream.Queue({3,1}),"queue under native buffer pressure");
    InvokeArchive(send,nativeManager);
    Check(*size==1398,"full native input takes priority over VRV traffic");
    Check(engineStream.Remove(),"remove both observers");
    Check(!std::memcmp(send,sendBody,6) && !std::memcmp(receive,receiveBody,5),"restoration returns exact native instructions");
    Check(engineStream.Remove(),"repeated removal is safe");
    Check(engineStream.Install(module,NativeArchiveOrders,NativeReplayOrders) && engineStream.Remove(),"install after mission reload is safe");
    // The stream's trampolines belong to this image: the fault fixture reuses it.
    return image;
}
__declspec(naked) static int InvokePlayerGroup(void*) {
    __asm {
        mov ecx,[esp+4]
        mov eax,13579
        call ecx
        ret
    }
}
static int SafePlayerGroup(void* fn,bool& fault) {
    __try {return InvokePlayerGroup(fn);}
    __except(EXCEPTION_EXECUTE_HANDLER) {fault=true;return 0;}
}
static void DisconnectGuard() {
    auto* image=static_cast<unsigned char*>(VirtualAlloc(nullptr,vrv::messages::EngineImageSize,MEM_RESERVE,PAGE_NOACCESS));
    Check(image!=nullptr,"reserve disconnect fixture image");Commit(image,0,4096);
    auto* dos=reinterpret_cast<IMAGE_DOS_HEADER*>(image);dos->e_magic=IMAGE_DOS_SIGNATURE;dos->e_lfanew=0x100;
    auto* nt=reinterpret_cast<IMAGE_NT_HEADERS32*>(image+0x100);nt->Signature=IMAGE_NT_SIGNATURE;
    nt->FileHeader.Machine=IMAGE_FILE_MACHINE_I386;nt->FileHeader.TimeDateStamp=vrv::messages::EngineTimestamp;
    nt->OptionalHeader.Magic=IMAGE_NT_OPTIONAL_HDR32_MAGIC;nt->OptionalHeader.SizeOfImage=vrv::messages::EngineImageSize;
    auto* index=reinterpret_cast<int*>(Commit(image,0x45da00,4));
    auto* globals=Commit(image,0x4baa54,8);auto* players=Commit(image,0x500000,2*0xf70);
    *reinterpret_cast<unsigned char**>(globals)=players;*reinterpret_cast<int*>(globals+4)=2;
    *reinterpret_cast<int*>(players+0x220)=123;*reinterpret_cast<int*>(players+0xf70+0x220)=456;
    auto* fn=Commit(image,0x1c38f0,0x160);
    const unsigned char prologue[]={0x55,0x8b,0xec,0x53,0x56,0x57,0x90,0x90,0x90,0x90,0x90,0x90};
    std::memcpy(fn,prologue,sizeof(prologue));
    unsigned char imul[]={0x69,0x05,0,0,0,0,0x70,0x0f,0,0};
    const auto indexAddress=reinterpret_cast<uintptr_t>(index);std::memcpy(imul+2,&indexAddress,4);std::memcpy(image+0x1c38fc,imul,10);
    unsigned char read[]={0x05,0x20,0x02,0,0,0x03,0x05,0,0,0,0,0x8b,0,0x5f,0x5e,0x5b,0xc9,0xc3};
    const auto tableAddress=reinterpret_cast<uintptr_t>(globals);std::memcpy(read+7,&tableAddress,4);std::memcpy(image+0x1c3906,read,sizeof(read));
    const unsigned char epilogue[]={0x5f,0x5e,0x5b,0xc9,0xc3};std::memcpy(image+0x1c3a36,epilogue,5);
    DWORD previous=0;Check(VirtualProtect(fn,0x160,PAGE_EXECUTE_READ,&previous)!=FALSE,"protect executable disconnect fixture");
    FlushInstructionCache(GetCurrentProcess(),fn,0x160);
    PlayerGroupGuard guard;Check(guard.Install(reinterpret_cast<HMODULE>(image)),"install actual stale-player machine-code guard");
    for(int local:{0,1}) {*index=local;bool fault=false;Check(SafePlayerGroup(fn,fault)==(local?456:123)&&!fault,"valid player executes the original native table access");}
    for(int local:{-1,static_cast<int>(0xa5a5a5a5),2,16,0x7fffffff}) {
        *index=local;bool fault=false;Check(SafePlayerGroup(fn,fault)==13579&&!fault,"stale or out-of-range player takes the native epilogue without touching the table");
    }
    Check(guard.Remove()&&!std::memcmp(image+0x1c38fc,imul,10),"removing disconnect guard restores every original byte");
    *index=static_cast<int>(0xa5a5a5a5);bool fault=false;SafePlayerGroup(fn,fault);
    Check(fault,"the identical unpatched dump index reproduces the native access violation");
    Check(guard.Install(reinterpret_cast<HMODULE>(image))&&guard.Remove(),"disconnect guard can be reinstalled and removed");
    VirtualFree(image,0,MEM_RELEASE);
}
// --- T-1108: refused page calls at install and removal -----------------------
static DWORD Protection(const void* at) {
    MEMORY_BASIC_INFORMATION region={};
    return VirtualQuery(at,&region,sizeof(region))?region.Protect:0;
}
#ifndef VRV_ORDERS_PREIMAGE
// Writes like another writer would, through the real API.
static void Poke(unsigned char* at,const unsigned char* bytes,size_t n) {
    DWORD old=0;Check(VirtualProtect(at,n,PAGE_EXECUTE_READWRITE,&old)!=FALSE,"fixture unlocks a site page");
    std::memcpy(at,bytes,n);DWORD ignored=0;
    Check(VirtualProtect(at,n,old,&ignored)!=FALSE,"fixture locks a site page again");
    FlushInstructionCache(GetCurrentProcess(),at,n);
}
#endif
struct SiteBytes {unsigned char* at;size_t n;unsigned char stock[10];};
static bool Stock(const SiteBytes& s) {return !std::memcmp(s.at,s.stock,s.n);}
// The hook's own form: a rel32 jump padded with NOPs.
static bool Hooked(const SiteBytes& s) {
    if(s.at[0]!=0xe9) return false;
    for(size_t i=5;i<s.n;++i) if(s.at[i]!=0x90) return false;
    return true;
}
#ifndef VRV_ORDERS_PREIMAGE
static unsigned char* JumpTarget(const SiteBytes& s) {
    std::int32_t rel=0;std::memcpy(&rel,s.at+1,4);return s.at+5+rel;
}
#endif
static bool Settled(const SiteBytes& s) {return Stock(s) && Protection(s.at)==PAGE_EXECUTE_READ;}
struct Target {
    const char* name;
    std::vector<SiteBytes> sites;
    std::function<bool()> install,remove,live; // live: the observers would act (absent for the guard)
};
static void Expect(bool ok,const Target& t,const char* label) {
    char text[256];sprintf_s(text,"%s: %s",t.name,label);Check(ok,text);
}
static void Whole(const Target& t,const char* label) {for(const auto& s:t.sites) Expect(Stock(s)||Hooked(s),t,label);}
static void AllSettled(const Target& t,const char* label) {for(const auto& s:t.sites) Expect(Settled(s),t,label);}
static void AllHooked(const Target& t,const char* label) {
    for(const auto& s:t.sites) Expect(Hooked(s) && Protection(s.at)==PAGE_EXECUTE_READ,t,label);
}
static void Off(const Target& t,const char* label) {if(t.live) Expect(!t.live(),t,label);}
static bool OnPage(const SiteBytes& s,const unsigned char* page) {
    return (reinterpret_cast<std::uintptr_t>(s.at)&~std::uintptr_t(0xfff))==reinterpret_cast<std::uintptr_t>(page);
}
static void Scenarios(const Target& t,unsigned char* page) {
    using fault::Rule;
    // 1. The protection return is refused for good at install.
    fault::restore=Rule{page,0,-1};
    Expect(!t.install(),t,"install fails while its page protection cannot be given back");
    Whole(t,"a failed install leaves no half-written site");
    Off(t,"a failed install leaves the observers off");
    fault::Heal();
    Expect(t.remove(),t,"the removal after a refused protection succeeds once healed");
    AllSettled(t,"a refused protection at install is settled by the next removal");
    // 2. One flush refused at install.
    fault::flush=Rule{page,0,1};
    if(t.install()) AllHooked(t,"an install that succeeded after a refused flush holds every jump");
    else {Whole(t,"an install failed by a flush leaves no half-written site");Off(t,"an install failed by a flush leaves the observers off");}
    fault::Heal();
    Expect(t.remove(),t,"the removal after a refused flush succeeds");
    AllSettled(t,"a refused flush at install is settled by the next removal");
    // 3. No write access at install: nothing is written.
    fault::unlock=Rule{page,0,-1};
    Expect(!t.install(),t,"install fails without write access");
    AllSettled(t,"a refused unlock at install writes nothing");
    Off(t,"an install without write access leaves the observers off");
    fault::Heal();
    Expect(t.remove(),t,"nothing is owed after a refused unlock");
    // 4. One protection return refused at install.
    fault::restore=Rule{page,0,1};
    if(t.install()) {AllHooked(t,"an install that succeeded after a transient refusal holds every jump");if(t.live) Expect(t.live(),t,"and its observers are on");}
    else {Whole(t,"an install failed by a transient refusal leaves no half-written site");Off(t,"and its observers off");}
    fault::Heal();
    Expect(t.remove(),t,"the removal after a transient refusal succeeds");
    AllSettled(t,"a transient refusal at install is settled by the next removal");
    // 5. The protection return is refused for good in removal.
    Expect(t.install(),t,"install on a healthy page");AllHooked(t,"install writes every jump");
    if(t.live) Expect(t.live(),t,"an installed stream is active");
    fault::restore=Rule{page,0,-1};
    Expect(!t.remove(),t,"removal reports a protection it could not give back");
    Whole(t,"a failed removal leaves no half-written site");
    Off(t,"a failed removal leaves the observers off");
    fault::Heal();
    Expect(t.remove(),t,"the next removal succeeds once healed");
    AllSettled(t,"a refused protection at removal is settled by the next removal");
    // 6. One flush refused in removal.
    Expect(t.install(),t,"install again");
    fault::flush=Rule{page,0,1};
    t.remove();
    Whole(t,"a removal with a refused flush leaves no half-written site");
    Off(t,"a removal with a refused flush leaves the observers off");
    fault::Heal();
    Expect(t.remove(),t,"the removal after a refused flush settles it");
    AllSettled(t,"a refused flush at removal is settled by the next removal");
    // 7. No write access in removal: the hook stays, its observers go off,
    //    and the next install takes it back without writing.
    Expect(t.install(),t,"install for a removal without write access");
    fault::unlock=Rule{page,0,-1};
    Expect(!t.remove(),t,"removal without write access reports failure");
    for(const auto& s:t.sites) if(OnPage(s,page)) Expect(Hooked(s),t,"the site it could not write still holds the whole jump");
    Whole(t,"a removal without write access leaves no half-written site");
    Off(t,"a removal without write access leaves the observers off");
    fault::Heal();
    Expect(t.install(),t,"the next install takes the hook left in place back");
    AllHooked(t,"the hook taken back holds every jump");
    if(t.live) Expect(t.live(),t,"the stream taken back is active");
    Expect(t.remove(),t,"and is removed");
    AllSettled(t,"a removal without write access is settled by the next removal");
    // 8. An install after a debt settles it first.
    fault::restore=Rule{page,0,-1};
    Expect(!t.install(),t,"install leaves a debt");
    fault::Heal();
    Expect(t.install(),t,"an install after a debt settles it and installs");
    AllHooked(t,"the install after a debt holds every jump");
    Expect(t.remove(),t,"removal after the settled debt");
    AllSettled(t,"an install after a debt leaves nothing owed");
}
#ifndef VRV_ORDERS_PREIMAGE
static int schedules=0;
// Every refused-call schedule across one install and one removal: the sites
// are never half written, the observers run exactly when the install
// succeeded and are off after any removal, a removal that reports success is
// settled, and one Remove settles every schedule once the fault heals.
static void Sweep(const Target& t,unsigned char* page) {
    fault::Rule* refusals[]={&fault::unlock,&fault::restore,&fault::flush};
    for(fault::Rule* rule:refusals) for(int skip=0;skip<6;++skip) for(int fail:{1,2,3,-1}) {
        ++schedules;fault::Heal();*rule=fault::Rule{page,skip,fail};
        if(t.install()) {AllHooked(t,"sweep: an install that succeeded holds every jump");if(t.live) Expect(t.live(),t,"sweep: its observers are on");}
        else {Whole(t,"sweep: a failed install leaves no half-written site");Off(t,"sweep: a failed install leaves the observers off");}
        const bool removed=t.remove();
        Whole(t,"sweep: a removal leaves no half-written site");
        Off(t,"sweep: the observers are off after any removal");
        if(removed) AllSettled(t,"sweep: a removal that reports success is settled");
        fault::Heal();
        Expect(t.remove(),t,"sweep: one removal settles every schedule once healed");
        AllSettled(t,"sweep: the healed site is stock and PAGE_EXECUTE_READ");
        Expect(t.install(),t,"sweep: the site installs again");
        AllHooked(t,"sweep: the second install holds every jump");
        Expect(t.remove(),t,"sweep: and is removed");
        AllSettled(t,"sweep: the second removal is settled");
    }
}
#endif
#ifndef VRV_ORDERS_PREIMAGE
static DWORD WINAPI ArchiveThread(LPVOID argument) {
    auto** pair=static_cast<void**>(argument);InvokeArchive(pair[0],pair[1]);return 0;
}
static void Ignore(const uint32_t*) {}
#endif
static void Faults(unsigned char* image) {
    auto module=reinterpret_cast<HMODULE>(image);
    // The guard site on the same relocated image (its own page, 0x1c3000).
    auto* index=reinterpret_cast<int*>(Commit(image,0x45da00,4));*index=0;
    auto* fn=Commit(image,0x1c38f0,0x160);
    DWORD previous=0;Check(VirtualProtect(fn,0x160,PAGE_READWRITE,&previous)!=FALSE,"open the guard page for the fixture");
    unsigned char imul[10]={0x69,0x05,0,0,0,0,0x70,0x0f,0,0};
    const auto indexAddress=static_cast<uint32_t>(reinterpret_cast<uintptr_t>(index));std::memcpy(imul+2,&indexAddress,4);
    std::memcpy(image+0x1c38fc,imul,10);
    const unsigned char epilogue[]={0x5f,0x5e,0x5b,0xc9,0xc3};std::memcpy(image+0x1c3a36,epilogue,5);
    Check(VirtualProtect(fn,0x160,PAGE_EXECUTE_READ,&previous)!=FALSE,"guard page is engine code");
    // Live tables for the observers.
    auto* globals=image+0x4baa54;
    std::vector<unsigned char> players(2*0xf70),manager(0x250),history(2*0x3e010),data(1404);
    players[0x12]=1;players[0xf70+0x12]=2;
    *reinterpret_cast<unsigned char**>(globals)=players.data();*reinterpret_cast<int*>(globals+4)=2;
    *reinterpret_cast<unsigned char**>(manager.data()+0x10)=data.data();
    *reinterpret_cast<unsigned short*>(manager.data()+0x16)=1404;
    *reinterpret_cast<unsigned char**>(manager.data()+0x1f0)=history.data();
    auto* size=reinterpret_cast<unsigned short*>(manager.data()+0x14);
    SiteBytes send{image+0x1db934,6,{0x33,0xc0,0x66,0x39,0x43,0x14}};
    SiteBytes receive{image+0x1dc677,5,{0x68,0x1c,6,0,0}};
    SiteBytes guardSite{image+0x1c38fc,10,{}};std::memcpy(guardSite.stock,imul,10);
    Check(Settled(send) && Settled(receive) && Settled(guardSite),"every fault fixture site starts stock and PAGE_EXECUTE_READ");
    PlayerGroupGuard guard;
    auto installStream=[&]{return engineStream.Install(module,NativeArchiveOrders,NativeReplayOrders);};
    auto removeStream=[&]{return engineStream.Remove();};
    auto streamLive=[&]{return engineStream.Active();};
    const Target guardTarget{"player group guard",{guardSite},[&]{return guard.Install(module);},[&]{return guard.Remove();},nullptr};
    const Target archiveTarget{"archive boundary",{send,receive},installStream,removeStream,streamLive};
    const Target replayTarget{"replay boundary",{send,receive},installStream,removeStream,streamLive};
    unsigned char* guardPage=image+0x1c3000;
    unsigned char* archivePage=image+0x1db000;
    unsigned char* replayPage=image+0x1dc000;
    // VRV_ORDERS_STREAM_FIRST: the stream boundaries are checked before the
    // guard, to show the oracle sees their own defects too.
#ifndef VRV_ORDERS_STREAM_FIRST
    Scenarios(guardTarget,guardPage);
#endif
    Scenarios(archiveTarget,archivePage);
    Scenarios(replayTarget,replayPage);
#ifdef VRV_ORDERS_STREAM_FIRST
    Scenarios(guardTarget,guardPage);
#endif
    // A removal that could not take the archive jump out leaves it inert:
    // the next native archive appends nothing.
    Check(installStream(),"install for the inert archive check");
    fault::unlock=fault::Rule{archivePage,0,-1};
    Check(!removeStream(),"archive removal without write access fails");
    Check(Hooked(send),"the archive jump is still in the engine code");
    *size=0;Check(stream.Queue({1,8,2,25,100,0,1,4242}),"queue a message after the failed removal");
    InvokeArchive(send.at,manager.data());
    Check(*size==0,"an observer left in the engine after a removal appends nothing");
    stream.Clear();
    fault::Heal();
    Check(removeStream() && Settled(send) && Settled(receive),"the inert archive jump is settled once healed");
    NEW_ONLY(Check(guard.Current()==vrv::nativepatch::State::Inactive && !guard.Active(),"the settled guard owes nothing"));
#ifndef VRV_ORDERS_PREIMAGE
    Sweep(guardTarget,guardPage);
    Sweep(archiveTarget,archivePage);
    Sweep(replayTarget,replayPage);
    // D4: each trampoline is built once and reused; it is never freed.
    Check(guard.Install(module),"guard installs for the reuse check");
    unsigned char* guardCode=JumpTarget(guardSite);
    Check(installStream(),"stream installs for the reuse check");
    unsigned char* archiveCode=JumpTarget(send);unsigned char* replayCode=JumpTarget(receive);
    Check(guard.Remove() && removeStream(),"removal before the reuse check");
    MEMORY_BASIC_INFORMATION region={};
    Check(VirtualQuery(guardCode,&region,sizeof(region)) && region.State==MEM_COMMIT && region.Protect==PAGE_EXECUTE_READ,"a removed guard keeps its code");
    Check(VirtualQuery(archiveCode,&region,sizeof(region)) && region.State==MEM_COMMIT && region.Protect==PAGE_EXECUTE_READ,"a removed archive boundary keeps its trampoline");
    Check(guard.Install(module) && installStream(),"install again for the reuse check");
    Check(JumpTarget(guardSite)==guardCode && JumpTarget(send)==archiveCode && JumpTarget(receive)==replayCode,"reinstalled sites jump to the same trampolines");
    // Observer calls are counted, and those off the installing thread apart.
    const long calls=engineStream.Calls(),off=engineStream.OffThreadCalls();
    *size=0;InvokeArchive(send.at,manager.data());
    Check(engineStream.Calls()==calls+1 && engineStream.OffThreadCalls()==off,"an archive on the installing thread is counted on it");
    void* pair[2]={send.at,manager.data()};
    HANDLE thread=CreateThread(nullptr,0,ArchiveThread,pair,0,nullptr);
    Check(thread!=nullptr && WaitForSingleObject(thread,10000)==WAIT_OBJECT_0,"an archive runs on another thread");
    CloseHandle(thread);
    Check(engineStream.Calls()==calls+2 && engineStream.OffThreadCalls()==off+1,"an archive off the installing thread is counted apart");
    stream.Clear();
    Check(guard.Remove() && removeStream(),"removal after the counter check");
    Check(Settled(send) && Settled(receive) && Settled(guardSite),"every site settled before the conflict tail");
    // A site another writer changed is a conflict: never written again.
    {
        Check(guard.Install(module),"guard installs for the conflict tail");
        const unsigned char foreign[10]={0xcc,0xcc,0xcc,0xcc,0xcc,0x90,0x90,0x90,0x90,0x90};
        Poke(guardSite.at,foreign,10);
        Check(!guard.Remove() && guard.Current()==vrv::nativepatch::State::Conflict,"a guard site another writer changed is a conflict");
        Check(!std::memcmp(guardSite.at,foreign,10),"the conflicting bytes are left alone");
        Check(!guard.Install(module) && !std::memcmp(guardSite.at,foreign,10),"a conflicting guard site is never written again");
        Poke(guardSite.at,guardSite.stock,10);
        Check(!guard.Install(module) && Stock(guardSite),"a conflict stays even when the stock bytes come back");
        Boundary boundary;
        Check(boundary.Install(image,0x1db934,send.stock,6,Ignore),"a boundary installs for the conflict tail");
        Poke(send.at,foreign,6);
        Check(!boundary.Remove() && boundary.Current()==vrv::nativepatch::State::Conflict,"a boundary site another writer changed is a conflict");
        Check(!boundary.Install(image,0x1db934,send.stock,6,Ignore) && !std::memcmp(send.at,foreign,6),"a conflicting boundary is never written again");
        Poke(send.at,send.stock,6);
    }
    std::printf("adversarial: %d fault schedules across install and removal settle exactly\n",schedules);
#endif
    std::printf("fault injection: %d refused page calls\n",fault::refused);
}
int main() {
    Core();
    unsigned char* image=Hook();
    DisconnectGuard();
    Faults(image);
    VirtualFree(image,0,MEM_RELEASE);
    std::printf("PASS: %d native MPI stream, fragmentation, join and x86 boundary checks.\n",checks);
    return 0;
}
