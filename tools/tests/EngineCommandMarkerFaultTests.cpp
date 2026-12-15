// Native command marker: the 5-byte CALL at RVA 0x19ea48 runs as real x86
// code in a relocated synthetic public185 image.
//
// T-1108 (T-1106 wave III, defects D1/D2/D3/D4 in docs/NATIVE_PATCH_AUDIT.md):
// the site page is PAGE_EXECUTE_READ like engine code, and the hook's
// VirtualProtect and FlushInstructionCache calls go through a fault injector
// (macros around the header include): a refused unlock, flush or protection
// return at install and at removal, transient and persistent. The hook never
// leaves a half-written site, a removal without write access keeps the whole
// CALL and the next Install takes it back, and once the fault heals one Remove
// settles it with the exact stock bytes and PAGE_EXECUTE_READ. The proxy is
// inline machine code that is never freed. A site another writer changed is a
// permanent Conflict once the stock bytes come back. Built with
// VRV_COMMANDMARKER_PREIMAGE against the T-1107 header (a failed restore makes
// Remove take RWX for the original protection, Remove forgets the site and
// ignores its restore result) the fixture must fail.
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
#include "EngineCommandMarker.h"
#undef VirtualProtect
#undef FlushInstructionCache

#ifdef VRV_COMMANDMARKER_PREIMAGE
#define NEW_ONLY(statement)
#else
#define NEW_ONLY(statement) statement
#endif
using namespace vrv::marker;
using vrv::messages::Readable;
static int checks=0;
static void Check(bool ok,const char* label) {++checks;if(!ok) {std::fprintf(stderr,"FAIL: %s\n",label);std::exit(1);}}
static float Height(float x,float z) {return x*0.25f-z*0.125f;}
static void Camera(Point& point) {point={0,10,-20};}
static int stockCalls=0;
__declspec(naked) static void NativeStock() {
    __asm {inc stockCalls}
    __asm {ret}
}
static unsigned char* Commit(unsigned char* image,DWORD rva,size_t bytes) {
    auto* p=static_cast<unsigned char*>(VirtualAlloc(image+(rva&~0xfffu),((rva&0xfff)+bytes+4095)&~size_t(4095),MEM_COMMIT,PAGE_READWRITE));
    Check(p!=nullptr,"commit bounded synthetic engine region");
    return image+rva;
}
static DWORD Protection(const void* at) {
    MEMORY_BASIC_INFORMATION region={};
    return VirtualQuery(at,&region,sizeof(region))?region.Protect:0;
}
static constexpr DWORD Rva=0x19ea48,PageRva=Rva&~DWORD(0xfff);
static const unsigned char kStock[5]={0xe8,0x67,0x2d,0x0e,0x00};
static unsigned char gPatch[5]{};
static unsigned char* gSite=nullptr;
struct SiteBytes {unsigned char* at;size_t n;};
static SiteBytes Site() {return {gSite,sizeof(kStock)};}
static bool Stock(const SiteBytes& s) {return !std::memcmp(s.at,kStock,s.n);}
static bool Hooked(const SiteBytes& s) {return !std::memcmp(s.at,gPatch,s.n);}
static bool Settled(const SiteBytes& s) {return Stock(s) && Protection(s.at)==PAGE_EXECUTE_READ;}
static bool Live() {return markerImage!=nullptr;}
static bool Wired(unsigned char* image) {
    const Backend expected{image+0x2c73d0,image+0x2c7680,image+0x2c76c0,image+0x2cdcc0,image+0x2cde60,
        image+0x32df68,image+0x2c93c0,image+0x2c9440,image+0x2c93e0,image+0x2c9500,image+0x281ec5};
    return markerImage==image && originalTerrain==image+0x2817b4 && groundHeight==Height &&
        cameraPosition==Camera && backend.room==expected.room && backend.vertices==expected.vertices &&
        backend.unlockVertices==expected.unlockVertices && backend.indices==expected.indices &&
        backend.unlockIndices==expected.unlockIndices && backend.allocate==expected.allocate &&
        backend.construct==expected.construct && backend.material==expected.material &&
        backend.draw==expected.draw && backend.finish==expected.finish && backend.findSprite==expected.findSprite;
}
static bool Cleared() {
    // A settled removal disowns the painted marker and its pulses. The
    // backend and originalTerrain point into the pinned engine image and stay
    // valid for a draw that already passed the markerImage check.
    bool clear=markerImage==nullptr && whiteSprite<0 && selectedSlot==0;
    for(const auto& pulse:groundPulses) clear=clear && !pulse.active;
    return clear;
}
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
    std::function<bool()> install,remove,live;
};
static void Expect(bool ok,const Target& t,const char* label) {
    char text[256];sprintf_s(text,"%s: %s",t.name,label);Check(ok,text);
}
static void Whole(const Target& t,const char* label) {Expect(Stock(t.site)||Hooked(t.site),t,label);}
static void AllSettled(const Target& t,const char* label) {Expect(Settled(t.site),t,label);}
static void AllHooked(const Target& t,const char* label) {
    Expect(Hooked(t.site) && Protection(t.site.at)==PAGE_EXECUTE_READ,t,label);
}
// The executed CALL is a real engine call path; keep the guard out of main so
// main may hold objects that need unwinding.
static bool InvokeCaller(void* caller) {
    __try {
        reinterpret_cast<void (__cdecl*)()>(caller)();
        return true;
    } __except(EXCEPTION_EXECUTE_HANDLER) {return false;}
}
static void Scenarios(const Target& t,unsigned char* page) {
    using fault::Rule;
    // 1. The protection return is refused for good at install.
    fault::restore=Rule{page,0,-1};
    Expect(!t.install(),t,"install fails while its page protection cannot be given back");
    Whole(t,"a failed install leaves no half-written site");
    Expect(!t.live(),t,"a failed install leaves the marker off");
    fault::Heal();
    Expect(t.remove(),t,"the removal after a refused protection succeeds once healed");
    AllSettled(t,"a refused protection at install is settled by the next removal");
    Expect(!t.live(),t,"the settled marker is cleared");
    // 2. One flush refused at install.
    fault::flush=Rule{page,0,1};
    if(t.install()) {AllHooked(t,"an install that succeeded after a refused flush holds the CALL");Expect(t.live(),t,"and its backend is wired");}
    else {Whole(t,"an install failed by a flush leaves no half-written site");Expect(!t.live(),t,"and its marker is off");}
    fault::Heal();
    Expect(t.remove(),t,"the removal after a refused flush succeeds");
    AllSettled(t,"a refused flush at install is settled by the next removal");
    // 2b. The flush is refused for good at install.
    fault::flush=Rule{page,0,-1};
    Expect(!t.install(),t,"install fails while its flush cannot be made");
    Whole(t,"a failed install leaves no half-written site");
    Expect(!t.live(),t,"a failed install leaves the marker off");
    fault::Heal();
    Expect(t.remove(),t,"the removal after a persistent refused flush succeeds");
    AllSettled(t,"a persistent refused flush at install is settled by the next removal");
    // 3. No write access at install: nothing is written (persistent).
    fault::unlock=Rule{page,0,-1};
    Expect(!t.install(),t,"install fails without write access");
    AllSettled(t,"a refused unlock at install writes nothing");
    Expect(!t.live(),t,"an install without write access leaves the marker off");
    fault::Heal();
    Expect(t.remove(),t,"nothing is owed after a refused unlock");
    // 3b. One refused unlock at install: the retry takes it.
    fault::unlock=Rule{page,0,1};
    if(t.install()) {AllHooked(t,"an install that succeeded after a refused unlock holds the CALL");Expect(t.live(),t,"and its backend is wired");}
    else {Whole(t,"an install failed by a refused unlock leaves no half-written site");Expect(!t.live(),t,"and its marker is off");}
    fault::Heal();
    Expect(t.remove(),t,"the removal after a refused unlock succeeds");
    AllSettled(t,"a refused unlock at install is settled by the next removal");
    // 4. One protection return refused at install.
    fault::restore=Rule{page,0,1};
    if(t.install()) {AllHooked(t,"an install that succeeded after a transient refusal holds the CALL");Expect(t.live(),t,"and its backend is wired");}
    else {Whole(t,"an install failed by a transient refusal leaves no half-written site");Expect(!t.live(),t,"and its marker is off");}
    fault::Heal();
    Expect(t.remove(),t,"the removal after a transient refusal succeeds");
    AllSettled(t,"a transient refusal at install is settled by the next removal");
    // 5. The protection return is refused for good in removal.
    Expect(t.install(),t,"install on a healthy page");
    AllHooked(t,"install writes the CALL");
    Expect(t.live(),t,"an installed marker is wired");
    fault::restore=Rule{page,0,-1};
    Expect(!t.remove(),t,"removal reports a protection it could not give back");
    Whole(t,"a failed removal leaves no half-written site");
    fault::Heal();
    Expect(t.remove(),t,"the next removal succeeds once healed");
    AllSettled(t,"a refused protection at removal is settled by the next removal");
    Expect(!t.live() && Cleared(),t,"a settled removal disowns the marker and clears the pulses");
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
    // 7. No write access in removal: the CALL stays, and the next install
    //    takes it back without writing.
    Expect(t.install(),t,"install for a removal without write access");
    fault::unlock=Rule{page,0,-1};
    Expect(!t.remove(),t,"removal without write access reports failure");
    Expect(Hooked(t.site),t,"the site it could not write still holds the whole CALL");
    Whole(t,"a removal without write access leaves no half-written site");
    fault::Heal();
    Expect(t.install(),t,"the next install takes the CALL left in place back");
    AllHooked(t,"the hook taken back holds the CALL");
    Expect(t.live(),t,"the marker taken back is wired");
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
    AllHooked(t,"the install after a debt holds the CALL");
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
    // The reviewed checks[] table: every page and every byte it validates.
    struct CheckBytes {DWORD rva;unsigned char size,bytes[8];};
    const CheckBytes signatures[]={
        {0x2c73d0,4,{0x85,0xc9,0x7e,0x0b}},
        {0x19ea48,8,{0xe8,0x67,0x2d,0x0e,0,0x83,0xc4,0x14}},
        {0x2817b4,8,{0x55,0x8b,0xec,0x8b,0xca,0x51,0xf3,0x0f}},
        {0x2c7680,8,{0x55,0x8b,0xec,0x56,0x57,0x8b,0x7d,0x0c}},
        {0x2c76c0,8,{0x56,0x8b,0xf1,0x80,0x7e,0x1e,0,0x74}},
        {0x2cdcc0,8,{0x53,0x8b,0xdc,0x83,0xec,8,0x83,0xe4}},
        {0x2cde60,8,{0x56,0x8b,0xf1,0x80,0x7e,0x1c,0,0x74}},
        {0x32df68,3,{0x55,0x8b,0xec}},
        {0x2c93c0,8,{0x56,0x8b,0xf1,0xe8,0x68,0xf6,0xff,0xff}},
        {0x2c9440,4,{0x55,0x8b,0xec,0xa1}},
        {0x2c93e0,8,{0x55,0x8b,0xec,0x8b,0x45,8,0x89,0x81}},
        {0x2c9500,7,{0x55,0x8b,0xec,0x83,0xec,8,0xa1}},
        {0x281ec5,7,{0x55,0x8b,0xec,0x83,0xec,0x14,0xa1}}
    };
    for(const auto& check:signatures) std::memcpy(Commit(image,check.rva,check.size),check.bytes,check.size);
    // The engine function that owns the reviewed CALL: five stack words and a
    // jump into the site, so the site's CALL and its ADD ESP,14h run with the
    // engine's own stack shape (no extra call layer).
    auto* caller=image+0x19ea20;
    for(int word=0;word<5;++word) {caller[word*2]=0x6a;caller[word*2+1]=0x00;}
    caller[10]=0xe9;
    const auto jumpRelative=static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(image+Rva)-
        reinterpret_cast<std::uintptr_t>(caller+10+5));
    std::memcpy(caller+11,&jumpRelative,4);
    image[0x19ea50]=0xc3;
    gSite=image+Rva;
    // The marker image owns one sprite range count; Install validates it.
    *reinterpret_cast<int*>(Commit(image,0xa8b2ecc,4))=1;
    for(DWORD pageRva:{0x2c7000u,0x19e000u,0x281000u,0x2cd000u,0x32d000u,0x2c9000u}) {
        DWORD previous=0;
        Check(VirtualProtect(image+pageRva,4096,PAGE_EXECUTE_READ,&previous)!=FALSE,"signature page is engine code");
        FlushInstructionCache(GetCurrentProcess(),image+pageRva,4096);
    }
    gPatch[0]=0xe8;
    const auto relative=static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(&TerrainProxy)-
        reinterpret_cast<std::uintptr_t>(gSite+5));
    std::memcpy(gPatch+1,&relative,4);
    auto module=reinterpret_cast<HMODULE>(image);
    NativeMarker hook;
    Check(!hook.Install(module,nullptr,Camera) && !hook.Install(module,Height,nullptr),"missing callbacks refuse installation");
    ++nt->FileHeader.TimeDateStamp;Check(!hook.Install(module,Height,Camera),"unreviewed engine refuses installation");--nt->FileHeader.TimeDateStamp;
    for(const auto& check:signatures) {
        unsigned char byte=static_cast<unsigned char>(image[check.rva]^1);
        Poke(image+check.rva,&byte,1);
        Check(!hook.Install(module,Height,Camera),"each native signature is validated");
        byte=static_cast<unsigned char>(byte^1);
        Poke(image+check.rva,&byte,1);
    }
    Check(hook.Install(module,Height,Camera),"native command marker installs");
    Check(Protection(gSite)==PAGE_EXECUTE_READ && Hooked(Site()),"the installed CALL goes to the fixed proxy on executable code");
    Check(Wired(image),"the marker image, terrain, camera and native backend are wired");
    originalTerrain=reinterpret_cast<void*>(&NativeStock);
    const int before=stockCalls;
    Check(InvokeCaller(caller) && stockCalls==before+1,"the installed CALL reaches the proxy and its native tail call");
    NoteGroundOrder(Point{0,0,0});
    Check(hook.Remove() && hook.Remove(),"removal is idempotent");
    Check(Stock(Site()) && Protection(gSite)==PAGE_EXECUTE_READ,"removal restores the exact stock CALL and PAGE_EXECUTE_READ");
#ifndef VRV_COMMANDMARKER_PREIMAGE
    Check(Cleared(),"a settled removal clears markerImage and the pulses");
#endif
    MEMORY_BASIC_INFORMATION region={};
    Check(VirtualQuery(reinterpret_cast<const void*>(&TerrainProxy),&region,sizeof(region)) &&
        region.State==MEM_COMMIT && region.Protect==PAGE_EXECUTE_READ,"a removed marker keeps its proxy committed and executable");
    Check(hook.Install(module,Height,Camera), "the marker installs again for the fault scenarios");
    Check(hook.Remove(),"and is removed again");
    NEW_ONLY(Check(hook.Current()==vrv::nativepatch::State::Inactive && hook.Transaction().Idle(),
        "the settled transaction owes nothing"));
    Target target{"command marker",Site(),[&]{return hook.Install(module,Height,Camera);},[&]{return hook.Remove();},
        []{return Live();}};
    Scenarios(target,image+PageRva);
    Check(hook.Install(module,Height,Camera),"install for the conflict tail");
    const unsigned char foreign[5]={0xcc,0xcc,0xcc,0xcc,0xcc};
    Poke(gSite,foreign,sizeof(foreign));
    Check(!hook.Remove(),"a site another writer changed refuses removal");
    Check(!std::memcmp(gSite,foreign,sizeof(foreign)),"the conflicting bytes are left alone");
    Check(!hook.Install(module,Height,Camera) && !std::memcmp(gSite,foreign,sizeof(foreign)),
        "a conflicting site is never written again");
    NEW_ONLY(Check(hook.Current()==vrv::nativepatch::State::Conflict,"the changed site is a conflict"));
    Poke(gSite,kStock,sizeof(kStock));
    Check(!hook.Install(module,Height,Camera) && Stock(Site()),"a conflict stays even when the stock CALL comes back");
    NEW_ONLY(Check(hook.Current()==vrv::nativepatch::State::Conflict,"the conflict stays recorded"));
    std::printf("fault injection: %d refused page calls\n",fault::refused);
    VirtualFree(image,0,MEM_RELEASE);
    std::printf("PASS: %d native command marker transaction checks.\n",checks);
    return 0;
}
