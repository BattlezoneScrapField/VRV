// Native radar-grid adapter: a synthetic, digest-verified public185 grid runs
// its CALL site as real x86 code, and the private render copies it reaches.
//
// T-1108 (docs/NATIVE_PATCH_AUDIT.md D1-D4): the call-site page is
// PAGE_EXECUTE_READ like engine code, and the adapter's VirtualProtect and
// FlushInstructionCache calls go through a fault injector (macros around the
// header include): a refused unlock, flush or protection return at install and
// in removal, transient and persistent. The adapter never leaves a half-written
// call, one Remove settles the healed site with the exact stock bytes and
// PAGE_EXECUTE_READ, and a failed removal keeps the private copies the patched
// call can still reach. A site another writer changed stays a Conflict.
// Built with VRV_RADARGRID_PREIMAGE against the T-1107 header the fixture must
// fail (that header takes RWX for the original protection after a refused
// restore).
#include <Windows.h>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <unordered_map>
#include <vector>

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
#include "EngineRadarGrid.h"
#undef VirtualProtect
#undef FlushInstructionCache

#ifdef VRV_RADARGRID_PREIMAGE
#define NEW_ONLY(statement)
#else
#define NEW_ONLY(statement) statement
#endif
using namespace vrv::radargrid;
static int checks=0;
static void Check(bool pass,const char* message) {
    ++checks;
    if(!pass) {std::fprintf(stderr,"FAIL: %s\n",message);std::exit(1);}
}
static DWORD Protection(const void* at) {
    MEMORY_BASIC_INFORMATION region={};
    return VirtualQuery(at,&region,sizeof(region))?region.Protect:0;
}
static unsigned char* JumpTarget(const unsigned char* at) {
    std::int32_t relative=0;std::memcpy(&relative,at+1,4);
    return const_cast<unsigned char*>(at+5+relative);
}
struct Image {
    unsigned char* bytes=nullptr;
    Image() {
        bytes=static_cast<unsigned char*>(VirtualAlloc(nullptr,vrv::messages::EngineImageSize,MEM_RESERVE,PAGE_NOACCESS));
        Check(bytes!=nullptr,"reserve a relocated synthetic engine image");
        Commit(0,4096);
        Commit(ScaleRva,4096);Commit(RadiusRva,4096);
        auto* dos=reinterpret_cast<IMAGE_DOS_HEADER*>(bytes);dos->e_magic=IMAGE_DOS_SIGNATURE;dos->e_lfanew=0x100;
        auto* nt=reinterpret_cast<IMAGE_NT_HEADERS32*>(bytes+0x100);nt->Signature=IMAGE_NT_SIGNATURE;
        nt->FileHeader.Machine=IMAGE_FILE_MACHINE_I386;nt->FileHeader.TimeDateStamp=vrv::messages::EngineTimestamp;
        nt->OptionalHeader.Magic=IMAGE_NT_OPTIONAL_HDR32_MAGIC;nt->OptionalHeader.SizeOfImage=vrv::messages::EngineImageSize;
        *reinterpret_cast<float*>(bytes+ScaleRva)=32.0f;
        *reinterpret_cast<float*>(bytes+InverseRva)=1.0f/32.0f;
        *reinterpret_cast<float*>(bytes+RadiusRva)=128.0f;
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
// FNV-1a over the grid body, with the recorded absolute operands normalized.
// A four-byte span that no rule validates is solved so the synthetic body has
// the production digest.
struct Token {size_t offset;int size;std::uint32_t value;};
static std::vector<Token> Tokens(const unsigned char* body,unsigned base) {
    std::vector<Token> tokens;std::size_t relocation=0;
    for(std::size_t i=0;i<GridBytes;) {
        if(relocation<sizeof(Relocations)/sizeof(Relocations[0])&&i==Relocations[relocation]) {
            tokens.push_back(Token{i,4,Word(body+i)-base});i+=4;++relocation;
        } else {
            tokens.push_back(Token{i,1,body[i]});++i;
        }
    }
    return tokens;
}
static std::uint32_t Forward(std::uint32_t hash,const Token& token) {
    if(token.size==4) {
        for(unsigned b=0;b<4;++b) hash=(hash^((token.value>>(8*b))&255U))*16777619U;
    } else hash=(hash^(token.value&255U))*16777619U;
    return hash;
}
static std::uint32_t Backward(std::uint32_t hash,const Token& token,std::uint32_t inverse) {
    if(token.size==4) {
        for(int b=3;b>=0;--b) hash=(hash*inverse)^((token.value>>(8*b))&255U);
    } else hash=(hash*inverse)^(token.value&255U);
    return hash;
}
static bool ForgeDigest(unsigned char* body,unsigned base,std::size_t at) {
    static const std::uint32_t inverse=[]{
        std::uint32_t value=1;
        for(int i=0;i<5;++i) value*=2U-16777619U*value;
        return value;
    }();
    const auto tokens=Tokens(body,base);
    std::uint32_t start=2166136261U,end=OriginalDigest;
    for(const auto& token:tokens) if(token.offset+static_cast<std::size_t>(token.size)<=at) start=Forward(start,token);
    for(auto it=tokens.rbegin();it!=tokens.rend();++it) if(it->offset>=at+4) end=Backward(end,*it,inverse);
    std::unordered_map<std::uint32_t,unsigned> tail;
    tail.reserve(70000);
    for(unsigned b2=0;b2<256;++b2) for(unsigned b3=0;b3<256;++b3) {
        const std::uint32_t h3=(end*inverse)^b3;
        tail.emplace((h3*inverse)^b2,(b2<<8)|b3);
    }
    for(unsigned b0=0;b0<256;++b0) for(unsigned b1=0;b1<256;++b1) {
        auto found=tail.find(((start^b0)*16777619U^b1)*16777619U);
        if(found==tail.end()) continue;
        body[at]=static_cast<unsigned char>(b0);body[at+1]=static_cast<unsigned char>(b1);
        body[at+2]=static_cast<unsigned char>(found->second>>8);body[at+3]=static_cast<unsigned char>(found->second&255U);
        return Digest(body,base)==OriginalDigest;
    }
    return false;
}
static void BuildBody(Image& image) {
    image.Commit(GridRva,4096);
    auto* body=image.bytes+GridRva;
    std::memset(body,0x90,GridBytes);
    body[0]=0xc3; // the fixture never runs the grid body; a ret keeps it safe.
    for(unsigned offset:Relocations) Word(body+offset,Address(image.bytes)+0x2000+offset);
    for(const auto& call:Calls) {
        body[call.offset]=0xe8;
        Word(body+call.offset+1,Address(image.bytes+call.target)-Address(body+call.offset+5));
    }
    const unsigned reciprocal[]={0x151,0x18d,0x1c9,0x210,0x379,0x3af};
    for(unsigned offset:reciprocal) {
        const unsigned char prefix[]={0xf3,0x0f,0x59,0x05};
        std::memcpy(body+offset,prefix,sizeof(prefix));Word(body+offset+4,Address(image.bytes+InverseRva));
    }
    const unsigned char row[]={0xf3,0x0f,0x59,0x05},vertex[]={0xf3,0x0f,0x58,0x15};
    std::memcpy(body+0x328,row,4);Word(body+0x32c,Address(image.bytes+ScaleRva));
    std::memcpy(body+0x4d7,vertex,4);Word(body+0x4db,Address(image.bytes+0x41d5ac));
    const unsigned char xShift[]={0xc1,0xe1,4},zShift[]={0xc1,0xe0,4},xAdd[]={0x83,0x45,0xdc,16},zAdd[]={0x83,0xc0,16};
    std::memcpy(body+0x3d1,xShift,3);std::memcpy(body+0x313,zShift,3);
    std::memcpy(body+0x4d2,xAdd,4);std::memcpy(body+0x4fe,zAdd,3);
    Check(ForgeDigest(body,Address(image.bytes),0x108),"the synthetic grid reaches the production digest");
    image.bytes[CallRva]=0xe8;
    Word(image.bytes+CallRva+1,Address(body)-Address(image.bytes+CallRva+5));
    image.bytes[CallRva+5]=0xc3; // continuation for the fixture's direct call.
    image.Protect(GridRva,PAGE_EXECUTE_READ);
}
struct SiteBytes {unsigned char* at;unsigned char stock[5];unsigned char patch[5];unsigned char* stockTarget;};
static bool Stock(const SiteBytes& site) {return !std::memcmp(site.at,site.stock,5);}
// The exact production patch bytes are captured from the first successful
// install, so a partial write cannot pass for a whole call.
static bool Hooked(const SiteBytes& site) {return !std::memcmp(site.at,site.patch,5);}
static bool Settled(const SiteBytes& site) {return Stock(site)&&Protection(site.at)==PAGE_EXECUTE_READ;}
static void Poke(unsigned char* at,const unsigned char* bytes,size_t size) {
    DWORD old=0;Check(VirtualProtect(at,size,PAGE_EXECUTE_READWRITE,&old)!=FALSE,"fixture unlocks a site page");
    std::memcpy(at,bytes,size);DWORD ignored=0;
    Check(VirtualProtect(at,size,old,&ignored)!=FALSE,"fixture locks a site page again");
    FlushInstructionCache(GetCurrentProcess(),at,size);
}
static Adapter* adapter=nullptr;
static HMODULE engineModule=nullptr;
static SiteBytes site{};
static bool Install() {return adapter->Apply(Dense,false,engineModule);}
static bool Remove() {return adapter->Remove();}
static bool InvokeSite() {
    bool fault=false;
    __try {reinterpret_cast<void (__cdecl*)()>(site.at)();}
    __except(EXCEPTION_EXECUTE_HANDLER) {fault=true;}
    return !fault;
}
static void Expect(bool ok,const char* label) {Check(ok,label);}
static void Whole(const char* label) {Expect(Stock(site)||Hooked(site),label);}
static void AllHooked(const char* label) {Expect(Hooked(site)&&Protection(site.at)==PAGE_EXECUTE_READ,label);}
static void Scenarios() {
    using fault::Rule;
    unsigned char* page=reinterpret_cast<unsigned char*>(reinterpret_cast<std::uintptr_t>(site.at)&~std::uintptr_t(0xfff));
    // 1. The protection return is refused for good at install.
    fault::restore=Rule{page,0,-1};
    Expect(!Install(),"install fails while its page protection cannot be given back");
    Whole("a failed install leaves no half-written call");
    Expect(!adapter->Installed(),"a failed install leaves the adapter off");
    fault::Heal();
    Expect(Remove(),"the removal after a refused protection succeeds once healed");
    Expect(Settled(site),"a refused protection at install is settled by the next removal");
    // 2. One flush refused at install.
    fault::flush=Rule{page,0,1};
    if(Install()) {AllHooked("an install that succeeded after a refused flush holds the call");Expect(adapter->Installed(),"and the adapter is on");Expect(InvokeSite(),"and its render target runs");}
    else {Whole("an install failed by a flush leaves no half-written call");Expect(!adapter->Installed(),"and the adapter off");}
    fault::Heal();
    Expect(Remove(),"the removal after a refused flush succeeds");
    Expect(Settled(site),"a refused flush at install is settled by the next removal");
    // 3. The flush is refused for good at install.
    fault::flush=Rule{page,0,-1};
    Expect(!Install(),"install fails while its flush cannot be given back");
    Whole("a persistently refused flush leaves no half-written call");
    Expect(!adapter->Installed(),"a persistently refused flush leaves the adapter off");
    fault::Heal();
    Expect(Remove(),"the removal after a refused flush is settled once healed");
    Expect(Settled(site),"a persistently refused flush is settled by the next removal");
    // 4. No write access at install: nothing is written.
    fault::unlock=Rule{page,0,-1};
    Expect(!Install(),"install fails without write access");
    Expect(Settled(site),"a refused unlock at install writes nothing");
    Expect(!adapter->Installed(),"an install without write access leaves the adapter off");
    fault::Heal();
    Expect(Remove(),"nothing is owed after a refused unlock");
    // 5. One protection return refused at install.
    fault::restore=Rule{page,0,1};
    if(Install()) {AllHooked("an install that succeeded after a transient refusal holds the call");Expect(InvokeSite(),"and its render target runs");}
    else {Whole("an install failed by a transient refusal leaves no half-written call");Expect(!adapter->Installed(),"and the adapter off");}
    fault::Heal();
    Expect(Remove(),"the removal after a transient refusal succeeds");
    Expect(Settled(site),"a transient refusal at install is settled by the next removal");
    // 6. The protection return is refused for good in removal.
    Expect(Install(),"install on a healthy page");
    AllHooked("install writes the whole call");
    Expect(InvokeSite(),"an installed adapter renders through its call");
    fault::restore=Rule{page,0,-1};
    Expect(!Remove(),"removal reports a protection it could not give back");
    Whole("a failed removal leaves no half-written call");
    fault::Heal();
    Expect(Remove(),"the next removal succeeds once healed");
    Expect(Settled(site),"a refused protection at removal is settled by the next removal");
    // 7. The flush is refused for good in removal.
    Expect(Install(),"install again");
    fault::flush=Rule{page,0,-1};
    Expect(!Remove(),"removal reports a flush it could not make");
    Whole("a removal with a refused flush leaves no half-written call");
    fault::Heal();
    Expect(Remove(),"the removal after a refused flush settles it");
    Expect(Settled(site),"a refused flush at removal is settled by the next removal");
    // 8. One flush refused in removal.
    Expect(Install(),"install for a transient removal flush");
    fault::flush=Rule{page,0,1};
    Remove();
    Whole("a removal with a transient refused flush leaves no half-written call");
    fault::Heal();
    Expect(Remove(),"the removal after a transient flush settles it");
    Expect(Settled(site),"a transient flush at removal is settled by the next removal");
    // 9. No write access in removal: the call and the private copies stay,
    //    and the next install takes the call back without writing.
    Expect(Install(),"install for a removal without write access");
    AllHooked("install before a removal without write access");
    fault::unlock=Rule{page,0,-1};
    Expect(!Remove(),"removal without write access reports failure");
    Expect(Hooked(site),"the call it could not write still holds the whole hook");
    Expect(InvokeSite(),"a failed removal keeps the private render copies it can still reach");
    fault::Heal();
    Expect(Install(),"the next install takes the hook left in place back");
    AllHooked("the hook taken back holds the whole call");
    Expect(adapter->Installed()&&adapter->Selected()==Dense,"the adapter taken back keeps its density");
    Expect(InvokeSite(),"the hook taken back still renders");
    Expect(Remove(),"and is removed");
    Expect(Settled(site),"a removal without write access is settled by the next removal");
    // 10. An install after a debt settles it first.
    fault::restore=Rule{page,0,-1};
    Expect(!Install(),"install leaves a debt");
    fault::Heal();
    Expect(Install(),"an install after a debt settles it and installs");
    AllHooked("the install after a debt holds the whole call");
    Expect(Remove(),"removal after the settled debt");
    Expect(Settled(site),"an install after a debt leaves nothing owed");
}
int main() {
    Image image;
    BuildBody(image);
    engineModule=image.Module();
    site.at=image.bytes+CallRva;std::memcpy(site.stock,site.at,5);site.stockTarget=image.bytes+GridRva;
    Check(VerifiedGrid(engineModule)==image.bytes,"production verifier accepts the synthetic digest-verified grid");
    Adapter actual;adapter=&actual;
    // Unknown engine image: refused before any site is touched.
    ++reinterpret_cast<IMAGE_NT_HEADERS32*>(image.bytes+0x100)->FileHeader.TimeDateStamp;
    Check(!Install(),"unknown engine cannot install the radar adapter");
    --reinterpret_cast<IMAGE_NT_HEADERS32*>(image.bytes+0x100)->FileHeader.TimeDateStamp;
    Check(Install(),"production dense radar adapter installs");
    Check(adapter->Installed()&&adapter->Selected()==Dense&&adapter->Effective()==Dense,"the installed adapter selects the dense grid");
    Check(site.at[0]==0xe8&&JumpTarget(site.at)!=site.stockTarget&&Protection(site.at)==PAGE_EXECUTE_READ,"the installed call reaches the adapter on a read-only page");
    std::memcpy(site.patch,site.at,5);
    Check(Hooked(site),"the installed call is one complete production patch");
    Check(InvokeSite(),"the patched call renders through a private copy");
    unsigned char* code=JumpTarget(site.at);
    unsigned char* stockTarget=site.stockTarget;
    NEW_ONLY(const unsigned char* copies=adapter->Copies());
    Check(Remove(),"the radar adapter removes");
    Check(Settled(site)&&JumpTarget(site.at)==stockTarget,"removal returns the exact stock call and PAGE_EXECUTE_READ");
    MEMORY_BASIC_INFORMATION region={};
    Check(VirtualQuery(code,&region,sizeof(region))!=0&&region.State==MEM_COMMIT&&region.Protect==PAGE_EXECUTE_READ,
        "the adapter's render entry stays committed read-only after removal (D4)");
    NEW_ONLY(Check(copies!=nullptr&&VirtualQuery(copies,&region,sizeof(region))!=0&&region.State==MEM_COMMIT&&region.Protect==PAGE_EXECUTE_READ,
        "the private render copies stay committed read-only across a settled removal"));
    Check(Remove(),"repeated removal is safe");
    Check(Install()&&InvokeSite()&&Remove(),"the radar adapter reinstalls, renders and removes");
    NEW_ONLY(Check(adapter->Current()==vrv::nativepatch::State::Inactive&&adapter->Transaction().Idle(),"a settled radar site owes nothing"));
    Scenarios();
    // A site another writer changed is a Conflict: never written again.
    Check(Install(),"install for the conflict tail");
    const unsigned char foreign[5]={0xcc,0xcc,0xcc,0xcc,0xcc};
    Poke(site.at,foreign,5);
    Check(!Remove(),"a radar site another writer changed cannot be removed");
    NEW_ONLY(Check(adapter->Current()==vrv::nativepatch::State::Conflict,"a radar site another writer changed is a conflict"));
    Check(!std::memcmp(site.at,foreign,5),"the conflicting bytes are left alone");
    Poke(site.at,site.stock,5);
    Check(!Install()&&Stock(site),"a conflict stays even when the stock bytes come back");
    std::printf("PASS: %d radar grid fault-injection checks (%d refused page calls).\n",checks,fault::refused);
    return 0;
}
