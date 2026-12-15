// VRV-804: the persistent page-write protector used by the LOD gate and the
// editor brush lift. A refused protection return keeps the original protection
// and the debt; the next write retries it and never mistakes the RWX left by
// the failure for the original. A refused unlock writes nothing.
#include <Windows.h>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace fault {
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
#include "EngineLodGate.h"
#undef VirtualProtect
#undef FlushInstructionCache

static int checks=0;
static void Check(bool ok,const char* what) {
    ++checks;
    if(!ok) {std::fprintf(stderr,"FAIL: %s\n",what);std::exit(1);}
}
static DWORD Protection(const void* at) {
    MEMORY_BASIC_INFORMATION region={};
    return VirtualQuery(at,&region,sizeof(region))?region.Protect:0;
}
static unsigned char* Page() {
    auto* page=static_cast<unsigned char*>(VirtualAlloc(nullptr,4096,MEM_COMMIT|MEM_RESERVE,PAGE_READWRITE));
    Check(page!=nullptr,"allocate a page");
    page[0]=0x90;
    DWORD old=0;
    Check(VirtualProtect(page,4096,PAGE_EXECUTE_READ,&old)!=FALSE,"protect the page as engine code");
    return page;
}

int main() {
    // A clean code write restores the found protection.
    fault::Heal();
    {
        auto* page=Page();
        vrv::lodgate::Protector writer;
        const unsigned char value=3;
        Check(writer.Write(page,&value,1,PAGE_EXECUTE_READWRITE,true),"a code byte writes");
        Check(page[0]==3&&Protection(page)==PAGE_EXECUTE_READ&&!writer.Owed(page),"the page is read-only again");
        VirtualFree(page,0,MEM_RELEASE);
    }
    // A refused protection return keeps the debt and the original protection;
    // the next write retries it and never takes the RWX as the original.
    fault::Heal();
    {
        auto* page=Page();
        vrv::lodgate::Protector writer;
        const unsigned char first=4;
        fault::restore={page,0,-1};
        Check(!writer.Write(page,&first,1,PAGE_EXECUTE_READWRITE,true),"a refused return reports failure");
        Check(page[0]==4&&Protection(page)==PAGE_EXECUTE_READWRITE&&writer.Owed(page),"the byte is written and the protection is owed");
        fault::Heal();
        const unsigned char second=5;
        Check(writer.Write(page,&second,1,PAGE_EXECUTE_READWRITE,true),"the next write settles the debt");
        Check(page[0]==5&&Protection(page)==PAGE_EXECUTE_READ&&!writer.Owed(page),
            "the next write restores the original PAGE_EXECUTE_READ, not the failed RWX");
        VirtualFree(page,0,MEM_RELEASE);
    }
    // A refused unlock writes nothing and owes nothing.
    fault::Heal();
    {
        auto* page=Page();
        vrv::lodgate::Protector writer;
        const unsigned char value=6;
        fault::unlock={page,0,-1};
        Check(!writer.Write(page,&value,1,PAGE_EXECUTE_READWRITE,true),"a refused unlock reports failure");
        Check(page[0]==0x90&&Protection(page)==PAGE_EXECUTE_READ&&!writer.Owed(page),"a refused unlock writes nothing");
        fault::Heal();
        VirtualFree(page,0,MEM_RELEASE);
    }
    // A refused flush still restores the protection and reports failure.
    fault::Heal();
    {
        auto* page=Page();
        vrv::lodgate::Protector writer;
        const unsigned char value=7;
        fault::flush={page,0,-1};
        Check(!writer.Write(page,&value,1,PAGE_EXECUTE_READWRITE,true),"a refused flush reports failure");
        Check(page[0]==7&&Protection(page)==PAGE_EXECUTE_READ&&writer.Owed(page),"a refused flush keeps its debt and returns the protection");
        fault::Heal();
        Check(writer.SettleAll()&&!writer.Owed(page),"SettleAll clears the flush debt without a new write");
        VirtualFree(page,0,MEM_RELEASE);
    }
    // Data mode keeps PAGE_READWRITE and skips the instruction cache.
    fault::Heal();
    {
        auto* page=static_cast<unsigned char*>(VirtualAlloc(nullptr,4096,MEM_COMMIT|MEM_RESERVE,PAGE_READWRITE));
        Check(page!=nullptr,"allocate a data page");
        vrv::lodgate::Protector writer;
        const float value=1.5f;
        Check(writer.Write(page,&value,sizeof(value),PAGE_READWRITE,false),"a data word writes");
        Check(!std::memcmp(page,&value,sizeof(value))&&Protection(page)==PAGE_READWRITE&&!writer.Owed(page),
            "a data write keeps PAGE_READWRITE");
        fault::restore={page,1,-1};
        const float next=2.5f;
        Check(!writer.Write(page,&next,sizeof(next),PAGE_READWRITE,false),"a refused data protection reports failure");
        Check(writer.Owed(page),"the data debt is kept");
        fault::Heal();
        const float last=3.5f;
        Check(writer.Write(page,&last,sizeof(last),PAGE_READWRITE,false)&&!writer.Owed(page),"the data debt settles");
        VirtualFree(page,0,MEM_RELEASE);
    }
    std::printf("PASS: %d page-write debt checks (%d refused calls).\n",checks,fault::refused);
    return 0;
}
