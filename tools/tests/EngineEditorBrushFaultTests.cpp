// Native editor brush hook: the height page's CALL site runs as real x86 code
// in a relocated synthetic image.
//
// T-1108 (docs/NATIVE_PATCH_AUDIT.md D1-D4): the site page is
// PAGE_EXECUTE_READ like engine code, and the hook's VirtualProtect and
// FlushInstructionCache calls go through a fault injector (macros around the
// header include): a refused unlock, flush or protection return at install and
// in removal, transient and persistent. The hook never leaves a half-written
// call, its observer is off after a failed install or any removal, and once
// the fault heals one Remove settles the site with the exact stock bytes and
// PAGE_EXECUTE_READ. The brush callback is pinned in the DLL and is never
// freed; a site another writer changed stays a Conflict for the process.
// Built with VRV_EDITORBRUSH_PREIMAGE against the T-1107 header the fixture
// must fail (that header takes RWX for the original protection after a
// refused restore and forgets the site after a failed removal).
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
#include "EngineEditorBrush.h"
#undef VirtualProtect
#undef FlushInstructionCache

#ifdef VRV_EDITORBRUSH_PREIMAGE
#define NEW_ONLY(statement)
#else
#define NEW_ONLY(statement) statement
#endif
using namespace vrv::editorbrush;
static int checks=0;
static void Check(bool pass,const char* message) {
    ++checks;
    if(!pass) {std::fprintf(stderr,"FAIL: %s\n",message);std::exit(1);}
}
static DWORD Protection(const void* at) {
    MEMORY_BASIC_INFORMATION region={};
    return VirtualQuery(at,&region,sizeof(region))?region.Protect:0;
}
static unsigned char* Target(const unsigned char* at) {
    std::int32_t relative=0;std::memcpy(&relative,at+1,4);
    return const_cast<unsigned char*>(at+5+relative);
}
static int applied=0,appliedButton=-1,observed=0,observedPage=-1,observedButton=-1;
static void __cdecl FakeApply(int button) {++applied;appliedButton=button;}
static void Observe(int page,int button) {++observed;observedPage=page;observedButton=button;}
// The hook is a CALL to the pinned brush callback; calling that callback runs
// the same code the engine would, without executing the synthetic caller's
// continuation. Stock bytes have no callback to count.
static long ObserverRuns(unsigned char* at) {
    if(at[0]!=0xe8||at[5]!=0x90) return 0;
    const int before=observed;
    using Call=void (__cdecl*)(int);
    reinterpret_cast<Call>(Target(at))(0);
    return observed-before;
}
struct Image {
    unsigned char* bytes=nullptr;
    Image() {
        bytes=static_cast<unsigned char*>(VirtualAlloc(nullptr,vrv::messages::EngineImageSize,MEM_RESERVE,PAGE_NOACCESS));
        Check(bytes!=nullptr,"reserve a relocated synthetic engine image");
        Commit(0,4096);
        auto* dos=reinterpret_cast<IMAGE_DOS_HEADER*>(bytes);dos->e_magic=IMAGE_DOS_SIGNATURE;dos->e_lfanew=0x100;
        auto* nt=reinterpret_cast<IMAGE_NT_HEADERS32*>(bytes+0x100);nt->Signature=IMAGE_NT_SIGNATURE;
        nt->FileHeader.Machine=IMAGE_FILE_MACHINE_I386;nt->FileHeader.TimeDateStamp=vrv::messages::EngineTimestamp;
        nt->OptionalHeader.Magic=IMAGE_NT_OPTIONAL_HDR32_MAGIC;nt->OptionalHeader.SizeOfImage=vrv::messages::EngineImageSize;
    }
    unsigned char* Commit(DWORD rva,size_t size) {
        void* at=VirtualAlloc(bytes+(rva&~DWORD(0xfff)),size,MEM_COMMIT,PAGE_READWRITE);
        Check(at!=nullptr,"commit a selected synthetic engine page");
        return bytes+rva;
    }
    void Protect(DWORD rva,DWORD protection) {
        DWORD old=0;Check(VirtualProtect(bytes+(rva&~DWORD(0xfff)),4096,protection,&old)!=FALSE,"change fixture page protection");
    }
    HMODULE Module() const {return reinterpret_cast<HMODULE>(bytes);}
    ~Image() {VirtualFree(bytes,0,MEM_RELEASE);}
};
static void Put(Image& image,DWORD rva,const unsigned char* bytes,size_t size) {
    std::memcpy(image.bytes+rva,bytes,size);
}
// The complete signature table the height page verifies before it is hooked.
static void Signatures(Image& image) {
    image.Commit(kGET,64);image.Commit(kSET,64);image.Commit(kADD,64);
    image.Commit(kREBUILD,64);image.Commit(kREFRESH,64);
    const unsigned char get[]={0x56,0x57,0x8b,0xf2,0x8b,0xf9,0xe8};
    const unsigned char set[]={0x55,0x8b,0xec,0x83,0xec,0x0c,0x53,0x56,0x57,0x0f,0x28,0xc2};
    const unsigned char refresh[]={0x55,0x8b,0xec,0x51,0xf3,0x0f,0x10,0x0d};
    const unsigned char add[]={0x55,0x8b,0xec,0x83,0xec,0x28,0x53,0x8b,0xd9};
    const unsigned char rebuild[]={0x55,0x8b,0xec,0x83,0xec,0x0c,0x53,0x8b,0x5d,0x08};
    Put(image,kGET,get,sizeof(get));
    Put(image,kSET,set,sizeof(set));
    Put(image,kREFRESH,refresh,sizeof(refresh));Put(image,kADD,add,sizeof(add));
    Put(image,kREBUILD,rebuild,sizeof(rebuild));
}
static constexpr DWORD kSite=0x10abc2,kSitePage=0x10abc2&~DWORD(0xfff);
struct SiteBytes {unsigned char* at;unsigned char stock[6];unsigned char patch[6];};
static bool Stock(const SiteBytes& site) {return !std::memcmp(site.at,site.stock,6);}
// The hook's own form: a rel32 call padded with a NOP. The exact bytes are
// captured from the first successful install, so a partial write cannot pass.
static bool Hooked(const SiteBytes& site) {
    return !std::memcmp(site.at,site.patch,6);
}
static bool Settled(const SiteBytes& site) {return Stock(site)&&Protection(site.at)==PAGE_EXECUTE_READ;}
static void Poke(unsigned char* at,const unsigned char* bytes,size_t size) {
    DWORD old=0;Check(VirtualProtect(at,size,PAGE_EXECUTE_READWRITE,&old)!=FALSE,"fixture unlocks a site page");
    std::memcpy(at,bytes,size);DWORD ignored=0;
    Check(VirtualProtect(at,size,old,&ignored)!=FALSE,"fixture locks a site page again");
    FlushInstructionCache(GetCurrentProcess(),at,size);
}
static BrushHook<kHEIGHT>* hook=nullptr;
static HMODULE engineModule=nullptr;
static SiteBytes site{};
static bool Install() {return hook->Install(engineModule,Observe);}
static bool Remove() {return hook->Remove();}
static void Expect(bool ok,const char* label) {Check(ok,label);}
static void Scenarios() {
    using fault::Rule;
    unsigned char* page=reinterpret_cast<unsigned char*>(reinterpret_cast<std::uintptr_t>(site.at)&~std::uintptr_t(0xfff));
    // 1. The protection return is refused for good at install.
    fault::restore=Rule{page,0,-1};
    Expect(!Install(),"install fails while its page protection cannot be given back");
    Expect(Stock(site),"a failed install leaves no half-written call");
    Expect(hook->Image()==nullptr&&ObserverRuns(site.at)==0,"a failed install leaves the observer off");
    fault::Heal();
    Expect(Remove(),"the removal after a refused protection succeeds once healed");
    Expect(Settled(site),"a refused protection at install is settled by the next removal");
    // 2. One flush refused at install.
    fault::flush=Rule{page,0,1};
    if(Install()) {Expect(Hooked(site)&&Protection(site.at)==PAGE_EXECUTE_READ,"an install that succeeded after a refused flush holds the call");Expect(ObserverRuns(site.at)==1,"and its observer is on");}
    else {Expect(Stock(site),"an install failed by a flush leaves no half-written call");Expect(ObserverRuns(site.at)==0,"and its observer off");}
    fault::Heal();
    Expect(Remove(),"the removal after a refused flush succeeds");
    Expect(Settled(site),"a refused flush at install is settled by the next removal");
    // 3. The flush is refused for good at install.
    fault::flush=Rule{page,0,-1};
    Expect(!Install(),"install fails while its flush cannot be given back");
    Expect(Stock(site),"a persistently refused flush leaves no half-written call");
    Expect(hook->Image()==nullptr&&ObserverRuns(site.at)==0,"a persistently refused flush leaves the observer off");
    fault::Heal();
    Expect(Remove(),"the removal after a refused flush is settled once healed");
    Expect(Settled(site),"a persistently refused flush is settled by the next removal");
    // 4. No write access at install: nothing is written.
    fault::unlock=Rule{page,0,-1};
    Expect(!Install(),"install fails without write access");
    Expect(Settled(site),"a refused unlock at install writes nothing");
    Expect(hook->Image()==nullptr&&ObserverRuns(site.at)==0,"an install without write access leaves the observer off");
    fault::Heal();
    Expect(Remove(),"nothing is owed after a refused unlock");
    // 5. One protection return refused at install.
    fault::restore=Rule{page,0,1};
    if(Install()) {Expect(Hooked(site),"an install that succeeded after a transient refusal holds the call");Expect(ObserverRuns(site.at)==1,"and its observer is on");}
    else {Expect(Stock(site),"an install failed by a transient refusal leaves no half-written call");Expect(ObserverRuns(site.at)==0,"and its observer off");}
    fault::Heal();
    Expect(Remove(),"the removal after a transient refusal succeeds");
    Expect(Settled(site),"a transient refusal at install is settled by the next removal");
    // 6. The protection return is refused for good in removal.
    Expect(Install(),"install on a healthy page");
    Expect(Hooked(site),"install writes the whole call");
    Expect(ObserverRuns(site.at)==1,"an installed hook is active");
    fault::restore=Rule{page,0,-1};
    Expect(!Remove(),"removal reports a protection it could not give back");
    Expect(Stock(site),"a failed removal leaves no half-written call");
    Expect(hook->Image()==nullptr&&ObserverRuns(site.at)==0,"a failed removal leaves the observer off");
    fault::Heal();
    Expect(Remove(),"the next removal succeeds once healed");
    Expect(Settled(site),"a refused protection at removal is settled by the next removal");
    // 7. The flush is refused for good in removal.
    Expect(Install(),"install again");
    fault::flush=Rule{page,0,-1};
    Expect(!Remove(),"removal reports a flush it could not make");
    Expect(Stock(site),"a removal with a refused flush leaves no half-written call");
    Expect(hook->Image()==nullptr&&ObserverRuns(site.at)==0,"a removal with a refused flush leaves the observer off");
    fault::Heal();
    Expect(Remove(),"the removal after a refused flush settles it");
    Expect(Settled(site),"a refused flush at removal is settled by the next removal");
    // 8. One flush refused in removal.
    Expect(Install(),"install for a transient removal flush");
    fault::flush=Rule{page,0,1};
    Remove();
    Expect(Stock(site),"a removal with a transient refused flush leaves no half-written call");
    Expect(ObserverRuns(site.at)==0,"a removal with a transient refused flush leaves the observer off");
    fault::Heal();
    Expect(Remove(),"the removal after a transient flush settles it");
    Expect(Settled(site),"a transient flush at removal is settled by the next removal");
    // 9. No write access in removal: the hook stays, its observer goes off,
    //    and the next install takes it back without writing.
    Expect(Install(),"install for a removal without write access");
    fault::unlock=Rule{page,0,-1};
    Expect(!Remove(),"removal without write access reports failure");
    Expect(Hooked(site),"the call it could not write still holds the whole hook");
    Expect(ObserverRuns(site.at)==0,"a removal without write access leaves the observer off");
    fault::Heal();
    Expect(Install(),"the next install takes the hook left in place back");
    Expect(Hooked(site),"the hook taken back holds the whole call");
    Expect(ObserverRuns(site.at)==1,"the hook taken back is active");
    Expect(Remove(),"and is removed");
    Expect(Settled(site),"a removal without write access is settled by the next removal");
    // 10. An install after a debt settles it first.
    fault::restore=Rule{page,0,-1};
    Expect(!Install(),"install leaves a debt");
    fault::Heal();
    Expect(Install(),"an install after a debt settles it and installs");
    Expect(Hooked(site),"the install after a debt holds the whole call");
    Expect(Remove(),"removal after the settled debt");
    Expect(Settled(site),"an install after a debt leaves nothing owed");
}
int main() {
    Image image;
    image.Commit(kSitePage,4096);
    Signatures(image);
    image.Commit(kSITE[kHEIGHT].brush,4);
    auto* slot=reinterpret_cast<void**>(image.bytes+kSITE[kHEIGHT].brush);
    *slot=reinterpret_cast<void*>(&FakeApply);
    const auto pointer=static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(image.bytes+kSITE[kHEIGHT].brush));
    unsigned char call[6]={0xff,0x15};std::memcpy(call+2,&pointer,4);
    auto* at=image.bytes+kSite;
    const unsigned char heightLeft[]={0x6a,0x00,0xeb,0x0b},right[]={0x6a,0x01};
    std::memcpy(at-15,heightLeft,sizeof(heightLeft));std::memcpy(at-2,right,sizeof(right));
    std::memcpy(at,call,sizeof(call));at[6]=0x59;
    image.Protect(kSitePage,PAGE_EXECUTE_READ);
    engineModule=image.Module();
    site.at=at;std::memcpy(site.stock,call,6);
    static BrushHook<kHEIGHT> actual;
    hook=&actual;
    // Unknown engine image: refused before any site is touched.
    ++reinterpret_cast<IMAGE_NT_HEADERS32*>(image.bytes+0x100)->FileHeader.TimeDateStamp;
    Check(!Install(),"unknown engine cannot install the brush hook");
    --reinterpret_cast<IMAGE_NT_HEADERS32*>(image.bytes+0x100)->FileHeader.TimeDateStamp;
    Check(Install(),"production height-page brush hook installs");
    std::memcpy(site.patch,site.at,6);
    Check(hook->Image()==image.bytes&&Hooked(site)&&Protection(site.at)==PAGE_EXECUTE_READ,"the installed call is the pinned brush callback");
    Check(ObserverRuns(site.at)==1&&observed==1&&observedPage==kHEIGHT&&observedButton==0,"the patched CALL runs the native brush, then the observer");
    Check(applied==1&&appliedButton==0,"the engine's own brush is called first");
    unsigned char* code=Target(site.at);
    Check(Install(),"repeated install keeps the hook");
    Check(Remove(),"the brush hook removes");
    Check(Stock(site)&&Settled(site),"removal returns the exact stock call and PAGE_EXECUTE_READ");
    MEMORY_BASIC_INFORMATION region={};
    Check(VirtualQuery(code,&region,sizeof(region))!=0&&region.State==MEM_COMMIT&&region.Protect==PAGE_EXECUTE_READ,
        "the pinned brush callback stays committed read-only after removal (D4)");
    Check(Remove(),"repeated removal is safe");
    Check(Install()&&Remove(),"the brush hook reinstalls and removes");
    NEW_ONLY(Check(hook->Current()==vrv::nativepatch::State::Inactive&&hook->Transaction().Idle(),"a settled brush site owes nothing"));
    Scenarios();
    // A site another writer changed is a Conflict: never written again.
    Check(Install(),"install for the conflict tail");
    const unsigned char foreign[6]={0xcc,0xcc,0xcc,0xcc,0xcc,0x90};
    Poke(site.at,foreign,6);
    Check(!Remove(),"a brush site another writer changed cannot be removed");
    NEW_ONLY(Check(hook->Current()==vrv::nativepatch::State::Conflict,"a brush site another writer changed is a conflict"));
    Check(!std::memcmp(site.at,foreign,6),"the conflicting bytes are left alone");
    Poke(site.at,site.stock,6);
    Check(!Install()&&Stock(site),"a conflict stays even when the stock bytes come back");
    std::printf("PASS: %d editor brush fault-injection checks (%d refused page calls).\n",checks,fault::refused);
    return 0;
}
