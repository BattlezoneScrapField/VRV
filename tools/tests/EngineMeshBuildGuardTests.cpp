// T-1101: the two lazy per-mesh builds in MeshRoot drawing (2eb8f4 -> 2ecb40,
// 2ec570 -> 2ec6f0), guarded by one lock with the bit set after the build.
// A relocated fake image carries the exact site and builder bytes. A small
// harness in front of each site loads ECX/EDX/EDI as the engine does, so the
// real stock sequence (or the guard's patch) runs; after Install the builders
// are replaced by slow stubs that record overlapping and early-published
// builds. --stock-control removes the guard and runs the same threads on the
// stock sequence: the fixture must then fail.
//
// T-1106 (audit VI, wave I): the site pages are committed PAGE_EXECUTE_READ,
// like engine code, and the guard's VirtualProtect, FlushInstructionCache and
// pin calls go through a fault injector (macros around the header include):
// a refused unlock, flush or protection return at install, at the second
// site, in the rollback and in removal. After every step whatever the guard
// left in the image (a byte or a page protection) must still be reported as
// its own (Active), and once the fault heals one Remove must settle it with
// the exact stock bytes and protection. Built with VRV_MESHBUILD_PREIMAGE
// against the T-1101 header (bytes left written after a refused flush or
// protection call, ownership recorded only after success) the fixture must
// fail.
#include <Windows.h>
#include <intrin.h>
#include <algorithm>
#include <atomic>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cwchar>
#include <fstream>
#include <initializer_list>
#include <iterator>
#include <memory>
#include <string>
#include <thread>
#include <vector>

namespace fault {
// A rule refuses calls on one page (or any page): `skip` matching calls pass
// first, then `fail` calls are refused (-1: until healed). A refused call
// changes nothing, as the real one does.
struct Rule {const void* page=nullptr;int skip=0,fail=0;};
static Rule unlock,restore,flush,pin;
static int refused=0;
static bool Hit(Rule& rule,const void* at) {
    if(!rule.fail) return false;
    if(rule.page && (reinterpret_cast<std::uintptr_t>(at)&~std::uintptr_t(0xfff))!=reinterpret_cast<std::uintptr_t>(rule.page)) return false;
    if(rule.skip>0) {--rule.skip;return false;}
    if(rule.fail>0) --rule.fail;
    ++refused;
    return true;
}
static void Heal() {unlock=restore=flush=pin=Rule{};}
}
static BOOL WINAPI FaultVirtualProtect(LPVOID at,SIZE_T size,DWORD protection,PDWORD previous) {
    if(fault::Hit(protection==PAGE_EXECUTE_READWRITE?fault::unlock:fault::restore,at)) {SetLastError(ERROR_ACCESS_DENIED);return FALSE;}
    return VirtualProtect(at,size,protection,previous);
}
static BOOL WINAPI FaultFlushInstructionCache(HANDLE process,LPCVOID at,SIZE_T size) {
    if(fault::Hit(fault::flush,at)) {SetLastError(ERROR_ACCESS_DENIED);return FALSE;}
    return FlushInstructionCache(process,at,size);
}
static BOOL WINAPI FaultGetModuleHandleExW(DWORD flags,LPCWSTR name,HMODULE* module) {
    if(fault::Hit(fault::pin,nullptr)) {SetLastError(ERROR_ACCESS_DENIED);return FALSE;}
    return GetModuleHandleExW(flags,name,module);
}
#define VirtualProtect FaultVirtualProtect
#define FlushInstructionCache FaultFlushInstructionCache
#define GetModuleHandleExW FaultGetModuleHandleExW
#include "EngineMeshBuildGuard.h"
#undef VirtualProtect
#undef FlushInstructionCache
#undef GetModuleHandleExW

#ifdef VRV_MESHBUILD_PREIMAGE
#define NEW_ONLY(statement)
#else
#define NEW_ONLY(statement) statement
#endif

using namespace vrv::meshbuild;
static int checks=0;
static void Check(bool ok,const char* why) {++checks;if(!ok){std::fprintf(stderr,"FAIL: %s\n",why);std::exit(1);}}

struct FakeRoot {
    unsigned char bytes[0x600]={};
    volatile LONG inside=0,groupBuilds=0,edgeBuilds=0,groupDone=0,edgeDone=0;
};
static volatile LONG overlaps=0,early=0;
// T-1106 VERIFY: the next build faults after it stored its arrays, like the
// AV at 2ecc65 inside 2ecb40 (the arrays are stored at 2ecb77/2ecb9d first).
static volatile LONG faultNext=0,faultBefore=0;
static bool fastBuilds=false;
static void Stub(unsigned char* root,LONG bit,DWORD arrays,volatile LONG FakeRoot::*done,volatile LONG FakeRoot::*builds) {
    auto* r=reinterpret_cast<FakeRoot*>(root);
    if(InterlockedIncrement(&r->inside)>1) InterlockedIncrement(&overlaps);
    if(*reinterpret_cast<volatile LONG*>(root+FlagsOffset)&bit) InterlockedIncrement(&early);
    InterlockedExchange(&(r->*done),0);
    if(!fastBuilds) Sleep(2);
    InterlockedIncrement(&(r->*builds));
    if(InterlockedExchange(&faultBefore,0)) {InterlockedDecrement(&r->inside);RaiseException(EXCEPTION_ACCESS_VIOLATION,0,0,nullptr);}
    // Like 2ecb9d/2ec74c: the build leaves its arrays at root+0x404 / +0x598.
    *reinterpret_cast<void* volatile*>(root+arrays)=root;
    if(InterlockedExchange(&faultNext,0)) {InterlockedDecrement(&r->inside);RaiseException(EXCEPTION_ACCESS_VIOLATION,0,0,nullptr);}
    InterlockedExchange(&(r->*done),1);
    InterlockedDecrement(&r->inside);
}
static void __fastcall GroupStub(unsigned char* root) {Stub(root,GroupBit,0x404,&FakeRoot::groupDone,&FakeRoot::groupBuilds);}
static void __fastcall EdgeStub(unsigned char* root) {Stub(root,EdgeBit,0x598,&FakeRoot::edgeDone,&FakeRoot::edgeBuilds);}

using Draw=void(__cdecl*)(void*);

// An engine that catches a fault in a draw and goes on.
static bool DrawCaught(Draw draw,unsigned char* root) {
    __try {draw(root);return false;}
    __except(GetExceptionCode()==EXCEPTION_ACCESS_VIOLATION?EXCEPTION_EXECUTE_HANDLER:EXCEPTION_CONTINUE_SEARCH) {return true;}
}
// A draw on another thread that must finish in time. A thread that blocks is
// left behind: the check fails and the process exits.
static bool DrawsWithin(Draw draw,unsigned char* root,DWORD ms) {
    struct Job {Draw draw;unsigned char* root;} job{draw,root};
    const HANDLE thread=CreateThread(nullptr,0,[](void* p)->DWORD {auto* j=static_cast<Job*>(p);j->draw(j->root);return 0;},&job,0,nullptr);
    if(!thread) return false;
    const bool done=WaitForSingleObject(thread,ms)==WAIT_OBJECT_0;
    if(done) CloseHandle(thread);
    return done;
}

// T-1106 wave IV: the stock bit 0x20 path (2ede04 load, 2ede0e or, 2ede14
// store) writes [root+0x328] back without a lock. Here a writer thread reads
// the flags before the first build publishes, waits past it, and stores the
// stale value with 0x20, while four threads keep drawing. Every mesh must
// still be built exactly once: a lost bit may not lead to a rebuild that frees
// arrays under the drawing threads.
static LONG StaleRace(Draw draw,std::vector<FakeRoot>& roots,volatile LONG FakeRoot::*builds) {
    LONG most=0;
    for(auto& root:roots) {
        std::atomic<int> ready{0};std::atomic<bool> go{false},writing{true};std::vector<std::thread> threads;
        auto* flags=reinterpret_cast<volatile LONG*>(root.bytes+FlagsOffset);
        threads.emplace_back([&] {
            ++ready;while(!go.load()) {}
            for(int k=0;k<3;++k) {const LONG stale=*flags;Sleep(3);*flags=stale|0x20;Sleep(1);}
            writing=false;
        });
        // The drawers keep drawing until the writer is done, then once more.
        for(int t=0;t<4;++t) threads.emplace_back([&] {
            ++ready;while(!go.load()) {}
            do {draw(root.bytes);Sleep(0);} while(writing.load());
            draw(root.bytes);
        });
        while(ready.load()<5) {}
        go=true;
        for(auto& thread:threads) thread.join();
        most=(std::max)(most,static_cast<LONG>(root.*builds));
    }
    return most;
}

// N threads released together on one fresh root each round; after its draw
// every thread checks that the arrays it would read are finished.
static LONG Race(Draw draw,std::vector<FakeRoot>& roots,volatile LONG FakeRoot::*done) {
    LONG partial=0;
    for(auto& root:roots) {
        std::atomic<int> ready{0};std::atomic<bool> go{false};std::vector<std::thread> threads;
        for(int t=0;t<8;++t) threads.emplace_back([&] {
            ++ready;while(!go.load()) {}
            draw(root.bytes);
            if(!(root.*done)) InterlockedIncrement(&partial);
        });
        while(ready.load()<8) {}
        go=true;
        for(auto& thread:threads) thread.join();
    }
    return partial;
}

// The site pages are engine code: execute and read only. The fixture itself
// writes them through these helpers (the real API, no faults).
static unsigned char* image=nullptr;
constexpr DWORD kCode=PAGE_EXECUTE_READ;
static void Poke(DWORD rva,const void* bytes,size_t size) {
    DWORD previous=0,ignored=0;
    Check(VirtualProtect(image+rva,size,PAGE_EXECUTE_READWRITE,&previous)!=FALSE,"fixture write access");
    std::memcpy(image+rva,bytes,size);
    Check(VirtualProtect(image+rva,size,previous,&ignored)!=FALSE && FlushInstructionCache(GetCurrentProcess(),image+rva,size)!=FALSE,"fixture protection back");
}
static void Flip(DWORD rva) {const unsigned char b=static_cast<unsigned char>(image[rva]^1);Poke(rva,&b,1);}
static DWORD Protection(DWORD rva) {
    MEMORY_BASIC_INFORMATION region={};
    Check(VirtualQuery(image+rva,&region,sizeof(region))!=0,"query fixture page");
    return region.Protect;
}
static bool Stock() {
    return !std::memcmp(image+GroupSiteRva,GroupSite,sizeof(GroupSite)) && !std::memcmp(image+EdgeSiteRva,EdgeSite,sizeof(EdgeSite));
}
static bool Clean() {return Stock() && Protection(GroupSiteRva)==kCode && Protection(EdgeSiteRva)==kCode;}
static bool GuardBytes(DWORD rva,int join) {return image[rva]==0xe8 && image[rva+5]==0xeb && rva+7+image[rva+6]==rva+join;}
// Whatever the guard left in the image is still reported as its own.
static void Honest(const char* why) {Check(Clean() || guard.Active(),why);}
// The fault heals: one Remove settles every byte and debt, exactly.
static void Settled(const char* why) {
    fault::Heal();
    Check(guard.Remove() && !guard.Active() && Clean(),why);
    NEW_ONLY(Check(guard.Current()==Status::Inactive,"and the guard says inactive only now"));
}

int main(int argc,char** argv) {
    using namespace vrv::messages;
    bool stock=false,faults=true,capacityOnly=false,degradedOnly=false,measureLookups=false;
    for(int i=1;i<argc;++i) {
        if(!std::strcmp(argv[i],"--stock-control")) stock=true;
        // --no-faults: the race and lost-bit oracle alone (for an older header
        // that already fails the fault cases).
        if(!std::strcmp(argv[i],"--no-faults")) faults=false;
        if(!std::strcmp(argv[i],"--capacity-only")) capacityOnly=true;
        if(!std::strcmp(argv[i],"--degraded-only")) degradedOnly=true;
        if(!std::strcmp(argv[i],"--measure-lookups")) measureLookups=true;
    }
    image=static_cast<unsigned char*>(VirtualAlloc(nullptr,EngineImageSize,MEM_RESERVE,PAGE_NOACCESS));
    Check(image!=nullptr,"reserve relocated reviewed image");
    for(DWORD page:{0u,0x2eb000u,0x2ec000u}) Check(VirtualAlloc(image+page,4096,MEM_COMMIT,PAGE_READWRITE)!=nullptr,"commit fixture pages");
    auto* dos=reinterpret_cast<IMAGE_DOS_HEADER*>(image);dos->e_magic=IMAGE_DOS_SIGNATURE;dos->e_lfanew=0x100;
    auto* nt=reinterpret_cast<IMAGE_NT_HEADERS32*>(image+0x100);nt->Signature=IMAGE_NT_SIGNATURE;
    nt->FileHeader.Machine=IMAGE_FILE_MACHINE_I386;nt->FileHeader.TimeDateStamp=EngineTimestamp;
    nt->OptionalHeader.Magic=IMAGE_NT_OPTIONAL_HDR32_MAGIC;nt->OptionalHeader.SizeOfImage=EngineImageSize;
    // Captured from the decrypted public185 image (.saipen/evidence/T-1101/dis.py).
    std::memcpy(image+GroupSiteRva,GroupSite,sizeof(GroupSite));std::memcpy(image+EdgeSiteRva,EdgeSite,sizeof(EdgeSite));
    std::memcpy(image+GroupBuildRva,GroupBuild,sizeof(GroupBuild));std::memcpy(image+EdgeBuildRva,EdgeBuild,sizeof(EdgeBuild));
    std::int32_t relative=0;
    std::memcpy(&relative,GroupSite+15,4);Check(image+GroupSiteRva+19+relative==image+GroupBuildRva,"captured group call reaches 2ecb40");
    std::memcpy(&relative,EdgeSite+22,4);Check(image+EdgeSiteRva+26+relative==image+EdgeBuildRva,"captured edge call reaches 2ec6f0");
    // Harness: mov ecx,[esp+4]; mov edx,[ecx+328h]; <group site>; ret
    const unsigned char groupHead[]={0x8b,0x4c,0x24,0x04,0x8b,0x91,0x28,0x03,0,0};
    std::memcpy(image+GroupSiteRva-sizeof(groupHead),groupHead,sizeof(groupHead));image[GroupSiteRva+GroupJoin]=0xc3;
    // Harness: mov ecx,[esp+4]; push edi; mov edi,ecx; <edge site>; pop edi; ret
    const unsigned char edgeHead[]={0x8b,0x4c,0x24,0x04,0x57,0x8b,0xf9};
    std::memcpy(image+EdgeSiteRva-sizeof(edgeHead),edgeHead,sizeof(edgeHead));image[EdgeSiteRva+EdgeJoin]=0x5f;image[EdgeSiteRva+EdgeJoin+1]=0xc3;
    DWORD ignored=0;
    for(DWORD page:{0x2eb000u,0x2ec000u}) Check(VirtualProtect(image+page,4096,kCode,&ignored)!=FALSE,"site pages are engine code");
    Check(FlushInstructionCache(GetCurrentProcess(),image+0x2eb000,0x2000)!=FALSE,"fixture code visible");
    const auto drawGroups=reinterpret_cast<Draw>(image+GroupSiteRva-sizeof(groupHead));
    const auto drawEdges=reinterpret_cast<Draw>(image+EdgeSiteRva-sizeof(edgeHead));
    auto module=reinterpret_cast<HMODULE>(image);

    ++nt->FileHeader.TimeDateStamp;Check(!guard.Install(module),"reject other engine version");--nt->FileHeader.TimeDateStamp;
    NEW_ONLY(Check(guard.Refused()==Refusal::Engine,"and say so"));
    for(DWORD at:{GroupSiteRva,GroupSiteRva+2,GroupSiteRva+7,GroupSiteRva+10,GroupSiteRva+18,EdgeSiteRva,EdgeSiteRva+2,EdgeSiteRva+11,
                  EdgeSiteRva+17,EdgeSiteRva+25,GroupBuildRva,GroupBuildRva+5,EdgeBuildRva,EdgeBuildRva+13}) {
        Flip(at);Check(!guard.Install(module) && !guard.Active(),"every site and builder signature byte is required");Flip(at);
    }
    Check(Clean(),"a refused install writes nothing and leaves the protection alone");

    // ---- T-1106 fault injection on protected pages -------------------------
    if(faults) {
    // The DLL is pinned before the first write: a refused pin writes nothing.
    fault::pin={nullptr,0,-1};
    Check(!guard.Install(module) && !guard.Active() && Clean(),"a refused pin writes nothing");
    NEW_ONLY(Check(guard.Refused()==Refusal::Pin,"and says the pin was refused"));
    fault::Heal();
    auto* const groupPage=image+0x2eb000;auto* const edgePage=image+0x2ec000;

    // 1. Flush refused at the first site: the audit's case. The replacement
    //    may not stay behind unowned; the original bytes go back and the owed
    //    flush keeps the guard from saying inactive.
    fault::flush={groupPage,0,-1};
    Check(!guard.Install(module),"install refuses when the first site cannot be flushed");
    Honest("a refused flush leaves no unowned replacement (install, first site)");
    NEW_ONLY(Check(Stock() && guard.Current()==Status::Pending && guard.Refused()==Refusal::Write && guard.GroupTransaction().FlushOwed(),
        "the original bytes are back and the flush stays owed"));
    Settled("the owed flush settles once the page allows it");

    // 2. The protection cannot be given back at the first site.
    fault::restore={groupPage,0,-1};
    Check(!guard.Install(module),"install refuses when the protection cannot be given back");
    Honest("a refused protection return leaves no unowned replacement or writable page");
    NEW_ONLY(Check(Stock() && Protection(GroupSiteRva)==PAGE_EXECUTE_READWRITE && guard.Current()==Status::Pending &&
        guard.GroupTransaction().Unlocked() && guard.GroupTransaction().SavedProtection()==kCode,"the exact original protection stays owed"));
    Settled("the owed protection goes back exactly");

    // 3. The second site fails after the first one was written: both go back.
    fault::flush={edgePage,0,-1};
    Check(!guard.Install(module),"install refuses when the second site cannot be flushed");
    Honest("a second site that fails leaves nothing unowned");
    NEW_ONLY(Check(Stock() && guard.GroupTransaction().Idle() && guard.Current()==Status::Pending,"the first site is rolled back"));
    Settled("the second site's debt settles");

    // 4. The second site is refused and so is the rollback of the first.
    fault::unlock={nullptr,1,-1};
    Check(!guard.Install(module),"install refuses when the second site cannot be opened");
    Honest("a refused rollback keeps the first site owned");
    Check(GuardBytes(GroupSiteRva,GroupJoin) && !std::memcmp(image+EdgeSiteRva,EdgeSite,sizeof(EdgeSite)),"one site guarded, the other stock");
    NEW_ONLY(Check(guard.Current()==Status::Partial && guard.Active(),"the guard reports the partial patch"));
    Settled("the rollback is retried and finishes");

    // 5. Removal: the flush after the edge site's stock bytes is refused.
    Check(guard.Install(module) && guard.Active() && Protection(GroupSiteRva)==kCode && Protection(EdgeSiteRva)==kCode,
        "a clean install gives the original protection back");
    fault::flush={edgePage,0,-1};
    Check(!guard.Remove() && guard.Active(),"a removal with a refused flush is not done");
    Honest("a refused flush in removal stays owned");
    NEW_ONLY(Check(Stock() && guard.Current()==Status::Pending,"the stock bytes are back, the flush owed"));
    Settled("the removal's owed flush settles");

    // 6. Removal: the protection cannot be given back.
    Check(guard.Install(module),"install again");
    fault::restore={groupPage,0,-1};
    Check(!guard.Remove() && guard.Active(),"a removal with a refused protection return is not done");
    Honest("a refused protection return in removal stays owned");
    Settled("the removal's owed protection goes back exactly");

    // 7. Removal: write access refused. The guard stays where it is, verified.
    Check(guard.Install(module),"install again");
    fault::unlock={nullptr,0,-1};
    Check(!guard.Remove() && guard.Active() && GuardBytes(GroupSiteRva,GroupJoin) && GuardBytes(EdgeSiteRva,EdgeJoin),
        "a removal without write access keeps both sites and says so");
    NEW_ONLY(Check(guard.Current()==Status::Active,"the guard is still active, not inactive"));
    Settled("the removal finishes once access is given");

    // 8. A transient refusal is retried at once.
    fault::flush={groupPage,0,1};
    Check(guard.Install(module) && guard.Active(),"one refused flush is retried and the install finishes");
    fault::Heal();Check(guard.Remove() && Clean(),"and removes cleanly");

    // 9. An install after a failed one settles the old debt first.
    fault::flush={groupPage,0,-1};
    Check(!guard.Install(module),"install refused");
    fault::Heal();
    Check(guard.Install(module) && GuardBytes(GroupSiteRva,GroupJoin) && GuardBytes(EdgeSiteRva,EdgeJoin),
        "the next install settles the debt and installs");
    Check(guard.Remove() && Clean(),"and removes cleanly");
    NEW_ONLY({
        // 10. Another module's guard in the sites is left alone and named.
        unsigned char other[sizeof(GroupSite)];std::memset(other,0xcc,sizeof(other));
        other[0]=0xe8;const auto target=static_cast<std::uint32_t>(0x1000-(GroupSiteRva+5));std::memcpy(other+1,&target,4);
        other[5]=0xeb;other[6]=static_cast<unsigned char>(GroupJoin-7);
        Poke(GroupSiteRva,other,sizeof(other));
        Check(!guard.Install(module) && guard.Refused()==Refusal::OtherGuard && !guard.Active() &&
            !std::memcmp(image+GroupSiteRva,other,sizeof(other)),"another module's guard is never written over");
        Poke(GroupSiteRva,GroupSite,sizeof(GroupSite));
    })
    std::printf("faults: %d calls refused; install, second site, rollback and removal keep every byte and debt owned, "
        "and settle with the exact stock bytes and protection\n",fault::refused);
    }

    // ---- T-1101 race -------------------------------------------------------
    wchar_t temp[MAX_PATH]={};GetTempPathW(MAX_PATH,temp);
    const std::wstring log=std::wstring(temp)+L"vrv-mesh-build-guard-"+std::to_wstring(GetCurrentProcessId())+L".log";
    DeleteFileW(log.c_str());
    Check(guard.Install(module,log.c_str()) && guard.Active(),"guard patches both lazy build sites");
    Check(guard.Install(module),"install is idempotent");
    NEW_ONLY(Check(guard.Current()==Status::Active && guard.Guarding(),"and reports active"));
    Check(GuardBytes(GroupSiteRva,GroupJoin),"group site: call to the guard, then a short jump to the stock join");
    Check(GuardBytes(EdgeSiteRva,EdgeJoin),"edge site: call to the guard, then a short jump to the stock join");
    Check(Protection(GroupSiteRva)==kCode && Protection(EdgeSiteRva)==kCode,"the code pages keep their protection");
    // The builders become slow stubs: jmp rel32, encoded for where it lands.
    const auto stub=[&](DWORD rva,const void* to) {
        unsigned char jump[5]={0xe9};
        const auto rel=static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(to)-reinterpret_cast<std::uintptr_t>(image+rva+5));
        std::memcpy(jump+1,&rel,4);Poke(rva,jump,5);
    };
    stub(GroupBuildRva,reinterpret_cast<const void*>(&GroupStub));stub(EdgeBuildRva,reinterpret_cast<const void*>(&EdgeStub));
    if(stock) Check(guard.Remove(),"restore the stock sites for the negative control");

    if(measureLookups) {
#ifndef VRV_MESHBUILD_PREIMAGE
        // VRV-802/VRV-811: the completion lookup, measured per draw instead of
        // estimated. Every sample times one full guarded draw of the relocated
        // engine site (steady_clock, its own ~20 ns included). The requested
        // occupancy is a fill target: the table can grow during the fill, so
        // the reached occupancy is printed next to it (the VRV-811 label
        // defect). The hot path keeps one root, so its slot stays in cache; the
        // working-set pass picks random recorded roots; the no-record pass is a
        // mission boundary plus a never-built root, so it pays the build, the
        // insert and the publication; the growth pass times the one draw that
        // doubles the table. Probe statistics name clustered addresses.
        fastBuilds=true;
        std::printf("stage: hot occupancy levels\n");std::fflush(stdout);
        const auto percentiles=[](std::vector<unsigned long long>& samples,const char* label) {
            std::sort(samples.begin(),samples.end());
            unsigned long long total=0;
            for(auto sample:samples) total+=sample;
            const auto at=[&](double q) {
                return samples.empty()?0ull:samples[static_cast<size_t>(q*static_cast<double>(samples.size()-1))];
            };
            std::printf("%s: n %zu mean %.1f p50 %llu p95 %llu p99 %llu p99.9 %llu max %llu ns\n",
                label,samples.size(),samples.empty()?0.0:static_cast<double>(total)/static_cast<double>(samples.size()),
                at(0.50),at(0.95),at(0.99),at(0.999),samples.empty()?0ull:samples.back());
        };
        const auto timeOne=[&](unsigned char* root) {
            const auto start=std::chrono::steady_clock::now();
            drawGroups(root);
            const auto stop=std::chrono::steady_clock::now();
            return static_cast<unsigned long long>(std::chrono::duration_cast<std::chrono::nanoseconds>(stop-start).count());
        };
        std::vector<std::unique_ptr<FakeRoot>> filler;
        const auto fillTo=[&](size_t target) {
            while(Guard::CompletionTable().used<target) {
                filler.emplace_back(new FakeRoot);
                drawGroups(filler.back()->bytes);
            }
        };
        FakeRoot probeRoot;
        auto* probe=&probeRoot;
        drawGroups(probe->bytes);
        for(int level : {25,50,75,95,100}) {
            auto info=Guard::CompletionTable();
            fillTo(info.capacity*static_cast<size_t>(level)/100);
            info=Guard::CompletionTable();
            const auto probes=Guard::Probes();
            std::vector<unsigned long long> samples;samples.reserve(200000);
            volatile LONG sink=0;
            for(int i=0;i<200000;++i) {
                *reinterpret_cast<volatile LONG*>(probe->bytes+FlagsOffset)&=~GroupBit;
                samples.push_back(timeOne(probe->bytes));
                sink+=probe->groupBuilds;
            }
            std::printf("hit occupancy requested %d%% actual %.1f%%: capacity %zu used %zu growths %ld "
                "probe avg %.2f max %zu memory %zu B\n",
                level,info.capacity?100.0*static_cast<double>(info.used)/static_cast<double>(info.capacity):0.0,
                info.capacity,info.used,info.growths,probes.average,probes.longest,info.bytes);
            std::fflush(stdout);
            percentiles(samples,"  hot-record hit");
            std::fflush(stdout);
        }
        if(!filler.empty()) {
            // Same hit path over the whole recorded set: a cold data cache,
            // like a frame that touches many models.
            std::printf("stage: random working-set pass\n");std::fflush(stdout);
            std::vector<unsigned long long> samples;samples.reserve(200000);
            std::uint32_t state=123456789u;
            for(int i=0;i<200000;++i) {
                state=state*1664525u+1013904223u;
                auto* root=filler[state%filler.size()].get();
                *reinterpret_cast<volatile LONG*>(root->bytes+FlagsOffset)&=~GroupBit;
                samples.push_back(timeOne(root->bytes));
            }
            percentiles(samples,"random working-set hit");std::fflush(stdout);
        }
        {
            // No record at all: a mission boundary, then roots never built.
            // The draw builds, records and publishes; this is the cost VRV-812
            // keeps from repeating before every later draw.
            std::printf("stage: no-record pass\n");std::fflush(stdout);
            std::vector<std::unique_ptr<FakeRoot>> cold;
            for(int i=0;i<256;++i) cold.emplace_back(new FakeRoot);
            std::vector<unsigned long long> samples;samples.reserve(256000);
            for(int round=0;round<250;++round) {
                Check(guard.Install(module),"a mission boundary clears the completion records");
                for(auto& root:cold) {
                    *reinterpret_cast<volatile LONG*>(root->bytes+FlagsOffset)&=~GroupBit;
                    *reinterpret_cast<void* volatile*>(root->bytes+0x404)=nullptr;
                }
                for(auto& root:cold) samples.push_back(timeOne(root->bytes));
            }
            percentiles(samples,"no-record draw (build + record)");std::fflush(stdout);
        }
        {
            // The one draw that doubles the table: a growth inside the lock.
            // A mission boundary first: the records of roots the previous pass
            // freed would otherwise match a recycled address and skip the
            // insert (and the growth) this measurement is about.
            std::printf("stage: growth pass\n");std::fflush(stdout);
            Check(guard.Install(module),"a mission boundary before the growth pass");
            for(int round=0;round<2;++round) {
                auto info=Guard::CompletionTable();
                fillTo(info.capacity*7/10);
                info=Guard::CompletionTable();
                auto* grown=new FakeRoot;
                const auto start=std::chrono::steady_clock::now();
                drawGroups(grown->bytes);
                const auto stop=std::chrono::steady_clock::now();
                const auto after=Guard::CompletionTable();
                std::printf("growth latency: capacity %zu -> %zu used %zu, %.2f ms in one draw, memory %zu B\n",
                    info.capacity,after.capacity,after.used,
                    std::chrono::duration<double,std::milli>(stop-start).count(),after.bytes);
                std::fflush(stdout);
                Check(after.capacity>info.capacity,"the measured draw is the one that grew the table");
                filler.emplace_back(grown);
            }
        }
        {
            // Concurrent first draws of new meshes: all threads meet the same
            // unbuilt root and exactly one wins the build.
            std::printf("stage: concurrent first draws\n");std::fflush(stdout);
            constexpr int kThreads=4,kRoots=32;
            std::vector<FakeRoot> roots(kRoots);
            const auto start=std::chrono::steady_clock::now();
            for(auto& root:roots) {
                std::atomic<int> ready{0};std::atomic<bool> go{false};
                std::vector<std::thread> threads;
                for(int t=0;t<kThreads;++t) threads.emplace_back([&] {
                    ++ready;while(!go.load()) {}
                    drawGroups(root.bytes);
                });
                while(ready.load()<kThreads) {}
                go=true;
                for(auto& thread:threads) thread.join();
            }
            const auto stop=std::chrono::steady_clock::now();
            LONG most=0;for(auto& root:roots) most=(std::max)(most,static_cast<LONG>(root.groupBuilds));
            std::printf("concurrent first draws: %d threads x %d roots, %.1f us/root wall, most builds of one root %ld\n",
                kThreads,kRoots,std::chrono::duration<double,std::micro>(stop-start).count()/kRoots,most);
            std::fflush(stdout);
            Check(most==1,"four threads meeting one unbuilt mesh build it once");
        }
        std::printf("PASS: lookup cost measured.\n");
#else
        Check(false,"--measure-lookups needs the new completion table");
#endif
        return EXIT_SUCCESS;
    }
    if(capacityOnly) {
        fastBuilds=true;
#ifdef VRV_MESHBUILD_CAPACITY_TEST
        // VRV-801: the completion guarantee must hold past any fixed table.
        // Fill 16385 distinct roots (one more than the fixed 16384-slot table),
        // then make a new root fault after it stored its array. The growable
        // table records the fault and rebuilds; a fixed table that trusts an
        // overflowed record does not, and this rejects it.
        std::vector<std::unique_ptr<FakeRoot>> many;
        many.reserve(16385);
        for(int i=0;i<16385;++i) {
            many.emplace_back(new FakeRoot);
            drawGroups(many.back()->bytes);
        }
        Check(many.back()->groupBuilds==1 && many.back()->groupDone,"16385 distinct roots each completed once");
        NEW_ONLY(Check(Guard::Counters().completionGrowths>0,"the completion table grew past its first capacity"));
        auto* beyond=new FakeRoot;
        faultNext=1;
        Check(DrawCaught(drawGroups,beyond->bytes) && beyond->groupBuilds==1 && !beyond->groupDone,
            "a fault past the old fixed capacity leaves a partial build");
        Check(*reinterpret_cast<void* volatile*>(beyond->bytes+0x404)!=nullptr,"the array pointer was stored before the fault");
        Check(DrawsWithin(drawGroups,beyond->bytes,5000) && beyond->groupBuilds==2 && beyond->groupDone,
            "capacity exhaustion still rebuilds a partly initialized mesh, never trusts it");
        Check((*reinterpret_cast<LONG*>(beyond->bytes+FlagsOffset)&GroupBit)!=0,"the bit is published only after the rebuilt record");
        delete beyond;
#else
        Check(false,"--capacity-only needs VRV_MESHBUILD_CAPACITY_TEST");
#endif
        std::printf("PASS: %d capacity-exhaustion checks.\n",checks);
        return EXIT_SUCCESS;
    }
    if(degradedOnly) {
#ifdef VRV_MESHBUILD_TEST_GROWTH_FAIL
        // VRV-801/VRV-812: when the heap refuses growth the table cannot keep
        // a record. A completed build is recorded in the bounded journal
        // instead, so it publishes its bit and is not rebuilt before every
        // draw. A build start clears the journal entry, so a faulted build
        // still leaves no completion behind and the next draw rebuilds the
        // partly filled mesh. A recycled root's stale record is overwritten by
        // InProgress exactly as in the growable table.
        FakeRoot few[6];
        for(int i=0;i<5;++i) drawGroups(few[i].bytes);
        // A recycled root must not inherit its predecessor's Completed record
        // when growth is refused; InProgress must overwrite the existing entry.
        FakeRoot* recycled=&few[0];
        drawGroups(recycled->bytes);
        *reinterpret_cast<volatile LONG*>(recycled->bytes+FlagsOffset)&=~GroupBit;
        *reinterpret_cast<void* volatile*>(recycled->bytes+0x404)=nullptr;
        faultNext=1;
        Check(DrawCaught(drawGroups,recycled->bytes) && recycled->groupBuilds==2 && !recycled->groupDone &&
            (*reinterpret_cast<LONG*>(recycled->bytes+FlagsOffset)&GroupBit)==0,
            "a recycled root in degraded mode leaves InProgress and no published bit");
        Check(DrawsWithin(drawGroups,recycled->bytes,5000) && recycled->groupBuilds==3 && recycled->groupDone &&
            (*reinterpret_cast<LONG*>(recycled->bytes+FlagsOffset)&GroupBit)!=0,
            "the recycled root is rebuilt before its bit is published");
        FakeRoot* beyond=&few[5];
        drawGroups(beyond->bytes);
        Check(beyond->groupBuilds==1 && beyond->groupDone &&
            (*reinterpret_cast<LONG*>(beyond->bytes+FlagsOffset)&GroupBit)!=0,
            "a completed degraded build publishes its bit from the journal");
        NEW_ONLY(const LONG degradedBitsPublished=Guard::Counters().degradedBits;)
        drawGroups(beyond->bytes);
        Check(beyond->groupBuilds==1,
            "a degraded mesh is not rebuilt before a draw that already has its bit");
        // A bit lost to a stale stock store is set again from the journal,
        // without a rebuild, exactly like a recorded completion.
        *reinterpret_cast<volatile LONG*>(beyond->bytes+FlagsOffset)&=~GroupBit;
        drawGroups(beyond->bytes);
        Check(beyond->groupBuilds==1 && (*reinterpret_cast<LONG*>(beyond->bytes+FlagsOffset)&GroupBit)!=0,
            "a lost bit over a degraded completed build is repaired without a rebuild");
        NEW_ONLY(Check(Guard::Counters().degradedBits>degradedBitsPublished,"the journal publish is counted"));
        // The degraded steady state: a thousand draws after the refusals must
        // not rebuild the mesh again (a per-draw rebuild is the severe stall
        // this journal exists to prevent).
        for(int i=0;i<1000;++i) drawGroups(beyond->bytes);
        Check(beyond->groupBuilds==1,"a degraded mesh is not rebuilt in the steady state");
        // Eight concurrent readers of a fresh degraded root: one build, no
        // early draw, and the bit published only after the build returned.
        std::vector<FakeRoot> readers(2);
        const LONG partial=Race(drawGroups,readers,&FakeRoot::groupDone);
        LONG most=0;for(auto& r:readers) most=(std::max)(most,static_cast<LONG>(r.groupBuilds));
        std::printf("degraded readers: %ld early draws, most builds of one mesh %ld\n",partial,most);
        Check(partial==0,"no degraded reader draws a mesh before its build finished");
        Check(most==1,"a degraded mesh is built once for eight concurrent readers");
        Check(overlaps==0,"and never built by two threads at once");
        NEW_ONLY(Check(Guard::Counters().completionExhausted>0 && Guard::Counters().degradedBuilds>0,
            "the refused growth and the degraded builds are counted"));

        // VRV-813: journal retention. A lost bit over a finished mesh must
        // never rebuild it: the stock builder frees the arrays first, and a
        // draw that read the bit before it was lost may still be reading
        // them. The reader below stands for that draw; it watches the build's
        // done flag, which a rebuild clears before it refills the arrays.
        const auto bitOf=[](FakeRoot& r) {return (*reinterpret_cast<volatile LONG*>(r.bytes+FlagsOffset)&GroupBit)!=0;};
        const auto lostUnderReader=[&](FakeRoot& r)->bool {
            const LONG before=r.groupBuilds;
            std::atomic<bool> stop{false},freed{false},started{false};
            std::thread reader([&] {started=true;while(!stop.load()) if(!r.groupDone) freed=true;});
            while(!started.load()) {}
            *reinterpret_cast<volatile LONG*>(r.bytes+FlagsOffset)&=~GroupBit;
            drawGroups(r.bytes);
            stop=true;reader.join();
            return !freed.load() && r.groupBuilds==before && bitOf(r);
        };
        // Mixed: a table-recorded mesh (few[1]) and a journaled one (beyond).
        Check(lostUnderReader(few[1]),"a lost bit over a table-recorded mesh is set again under a live reader");
        Check(lostUnderReader(*beyond),"a lost bit over a journaled degraded mesh is set again under a live reader");
        // More than 256 degraded completions after those. The T-1111 ring
        // wrote every completion and pushed the oldest degraded ones out.
        auto* wave=new std::vector<FakeRoot>(300);
        for(auto& r:*wave) drawGroups(r.bytes);
        bool each=true;for(auto& r:*wave) each=each && r.groupBuilds==1 && r.groupDone && bitOf(r);
        Check(each,"300 more degraded meshes are each built once and published");
        NEW_ONLY(Check(Guard::CompletionTable().journal==256 && Guard::CompletionTable().dropped>0,
            "the journal keeps its first 256 degraded completions and counts the rest as dropped"));
        Check(lostUnderReader((*wave)[0]),
            "VRV-813: a lost bit over the oldest degraded completion does not rebuild arrays under a reader (journal wraparound)");
        Check(lostUnderReader(wave->back()),
            "a lost bit over a completion the journal had no room for does not rebuild either");
        NEW_ONLY(Check(Guard::CompletionTable().droppedBits>0,"the bit set over a dropped completion is counted"));
        for(int round=0;round<3;++round) for(size_t i=0;i<wave->size();i+=37) Check(lostUnderReader((*wave)[i]),"every degraded mesh keeps its completion across repeated losses");
        // An interrupted build while completions are being dropped: the fault
        // is recorded, so its partial arrays are rebuilt, never trusted.
        auto* torn=new FakeRoot;
        faultNext=1;
        Check(DrawCaught(drawGroups,torn->bytes) && torn->groupBuilds==1 && !torn->groupDone && !bitOf(*torn),
            "a build that faults while completions are dropped leaves a partial mesh and no bit");
        Check(DrawsWithin(drawGroups,torn->bytes,5000) && torn->groupBuilds==2 && torn->groupDone && bitOf(*torn),
            "the partial mesh is rebuilt: a fault is never taken for a dropped completion");
        NEW_ONLY(Check(Guard::Counters().faultedBuilds>=2,"the faulted builds are counted"));
        // Address reuse: a journaled root recycled (constructor: null arrays,
        // clear bits) whose first build faults is rebuilt, not trusted.
        FakeRoot& reused=(*wave)[5];
        *reinterpret_cast<volatile LONG*>(reused.bytes+FlagsOffset)&=~GroupBit;
        *reinterpret_cast<void* volatile*>(reused.bytes+0x404)=nullptr;
        faultNext=1;
        Check(DrawCaught(drawGroups,reused.bytes) && reused.groupBuilds==2 && !reused.groupDone && !bitOf(reused),
            "a recycled journaled root that faults keeps no completion");
        Check(DrawsWithin(drawGroups,reused.bytes,5000) && reused.groupBuilds==3 && reused.groupDone && bitOf(reused),
            "and is rebuilt on its next draw");
        // Mission lifecycle: an install clears the table, the journal and the
        // dropped state; a fault before the boundary is still remembered, so
        // once completions are dropped again its partial arrays are rebuilt.
        auto* carried=new FakeRoot;
        faultNext=1;
        Check(DrawCaught(drawGroups,carried->bytes) && carried->groupBuilds==1 && !carried->groupDone,"a fault just before a mission boundary");
        Check(guard.Install(module),"an idempotent install is a mission boundary");
        NEW_ONLY(Check(Guard::CompletionTable().journal==0 && Guard::CompletionTable().used==0,"the boundary clears the table and the journal"));
        FakeRoot& old=(*wave)[10];
        *reinterpret_cast<volatile LONG*>(old.bytes+FlagsOffset)&=~GroupBit;
        drawGroups(old.bytes);
        Check(old.groupBuilds==2 && old.groupDone && bitOf(old),"a completion from before the boundary is not trusted (rebuilt once)");
        auto* next=new std::vector<FakeRoot>(270);
        for(auto& r:*next) drawGroups(r.bytes);
        NEW_ONLY(Check(Guard::CompletionTable().dropped>0,"the next mission drops completions again"));
        Check(DrawsWithin(drawGroups,carried->bytes,5000) && carried->groupBuilds==2 && carried->groupDone && bitOf(*carried),
            "a fault from the previous mission is rebuilt even while completions are dropped");
        Check(lostUnderReader((*next)[0]) && lostUnderReader(next->back()),"the next mission's degraded meshes keep their completions");
        Check(overlaps==0,"no two builds of one mesh ever overlap");
        // Last (it is permanent): more faults than the fault set holds. From
        // then on an unrecorded array may be a partial build nobody recorded,
        // so a lost bit over a dropped completion is rebuilt (the conservative
        // T-1109 rule) instead of trusted.
        auto* faults65=new std::vector<FakeRoot>(65);
        for(auto& r:*faults65) {faultNext=1;Check(DrawCaught(drawGroups,r.bytes) && !r.groupDone,"one more fault");}
        NEW_ONLY(Check(Guard::Counters().faultsDropped>0,"a fault the set has no room for is counted"));
        FakeRoot& last=next->back();
        *reinterpret_cast<volatile LONG*>(last.bytes+FlagsOffset)&=~GroupBit;
        drawGroups(last.bytes);
        NEW_ONLY(Check(last.groupBuilds==2 && last.groupDone && bitOf(last),"with a fault unrecorded, an unrecorded array is rebuilt, never trusted"));
        for(auto& r:*faults65) Check(DrawsWithin(drawGroups,r.bytes,5000) && r.groupBuilds==2 && r.groupDone,"every faulted mesh is rebuilt");
        Check(overlaps==0,"and never two builds at once");
        delete faults65;delete next;delete carried;delete torn;delete wave;
#else
        Check(false,"--degraded-only needs VRV_MESHBUILD_TEST_GROWTH_FAIL");
#endif
        std::printf("PASS: %d degraded-capacity checks.\n",checks);
        return EXIT_SUCCESS;
    }

    // One thread: one build, the bit published after it, never built again.
    FakeRoot one;
    drawGroups(one.bytes);drawGroups(one.bytes);drawEdges(one.bytes);drawEdges(one.bytes);
    Check(one.groupBuilds==1 && one.edgeBuilds==1,"each mesh is built once");
    Check((*reinterpret_cast<LONG*>(one.bytes+FlagsOffset)&(GroupBit|EdgeBit))==(GroupBit|EdgeBit),"both bits are set after the builds");
    // The stock sequence publishes the bit first; the control goes on to the race.
    if(!stock) Check(early==0,"a bit is never visible before its build finished");
    const LONG helperBefore=Guard::Counters().helperBuilds;
    if(!stock) Check(Guard::Counters().groupBuilds==1 && Guard::Counters().edgeBuilds==1 && helperBefore==0,"builds on the installing thread are not helper builds");

    // Many threads meet one new mesh: one build, no overlap, nobody draws early.
    std::vector<FakeRoot> roots(24),edges(12);
    const LONG partial=Race(drawGroups,roots,&FakeRoot::groupDone);
    const LONG partialEdges=Race(drawEdges,edges,&FakeRoot::edgeDone);
    LONG most=0;for(auto& r:roots) most=(std::max)(most,static_cast<LONG>(r.groupBuilds));
    for(auto& r:edges) most=(std::max)(most,static_cast<LONG>(r.edgeBuilds));
    std::printf("race: %ld overlapping builds, %ld early bits, %ld+%ld early draws, most builds of one mesh %ld\n",
        overlaps,early,partial,partialEdges,most);
    Check(overlaps==0,"two threads never build the same mesh at once");
    Check(partial==0 && partialEdges==0,"no thread draws a mesh before its build finished");
    Check(most==1,"every new mesh is built exactly once by eight threads");
    Check(Guard::Counters().groupBuilds==25 && Guard::Counters().edgeBuilds==13,"counters see every build");
    Check(Guard::Counters().helperBuilds-helperBefore==36,"builds on other threads count as helper builds");
    Check(Guard::Counters().waited>0,"threads that met a build in progress waited for it");

    // A lost bit (stale stock store) is set again, never rebuilt.
    if(!stock) {
        const LONG groupsBefore=Guard::Counters().groupBuilds,edgesBefore=Guard::Counters().edgeBuilds;
        FakeRoot lost;
        drawGroups(lost.bytes);drawEdges(lost.bytes);
        *reinterpret_cast<volatile LONG*>(lost.bytes+FlagsOffset)&=~(GroupBit|EdgeBit);
        drawGroups(lost.bytes);drawEdges(lost.bytes);
        Check(lost.groupBuilds==1 && lost.edgeBuilds==1,"a lost bit over built arrays is not rebuilt");
        Check((*reinterpret_cast<LONG*>(lost.bytes+FlagsOffset)&(GroupBit|EdgeBit))==(GroupBit|EdgeBit),"and the bits are set again");
        NEW_ONLY(Check(Guard::Counters().lostBits==2,"both lost bits are counted"));
        std::vector<FakeRoot> staleGroups(12),staleEdges(12);
        const LONG mostGroups=StaleRace(drawGroups,staleGroups,&FakeRoot::groupBuilds);
        const LONG mostEdges=StaleRace(drawEdges,staleEdges,&FakeRoot::edgeBuilds);
        LONG lostBits=-1;NEW_ONLY(lostBits=Guard::Counters().lostBits;)
        std::printf("stale writer: most builds of one mesh %ld groups, %ld edges; %ld lost bits set again; %ld overlapping builds\n",
            mostGroups,mostEdges,lostBits,overlaps);
        Check(mostGroups==1 && mostEdges==1,"a stale stock store of the flags never makes a mesh build twice");
        Check(overlaps==0,"and never two builds at once");
        Check(Guard::Counters().groupBuilds-groupsBefore==13 && Guard::Counters().edgeBuilds-edgesBefore==13,"one build per mesh");
    }

    // Group data the stock builder cannot hold is named in the log at once
    // (detection only: the stock build still runs on it).
    unsigned char faces[4*0x14]={},groups[33*0x10]={};
    const auto face=[&](int f,std::uint16_t g){std::memcpy(faces+f*0x14,&g,2);};
    const auto count=[&](int g,std::uint32_t n){std::memcpy(groups+g*0x10+8,&n,4);};
    face(0,0);face(1,1);face(2,1);face(3,0);count(0,6);count(1,6);
    Check(CheckGroups(faces,4,groups,2).shape==Shape::Good,"faces within their groups are good");
    Check(CheckGroups(faces,0,groups,0).shape==Shape::Good,"an empty mesh is good");
    Check(CheckGroups(faces,4,groups,32).shape==Shape::Good,"32 groups fit the builder");
    Check(CheckGroups(faces,4,groups,33).shape==Shape::TooManyGroups,"33 groups overflow the 32 pointers");
    face(3,2);
    auto bad=CheckGroups(faces,4,groups,2);
    Check(bad.shape==Shape::GroupOutOfRange && bad.face==3 && bad.group==2,"a face of a missing group is named");
    face(3,1);
    bad=CheckGroups(faces,4,groups,2);
    Check(bad.shape==Shape::GroupOverfilled && bad.face==3 && bad.group==1,"a group with more faces than its index count is named");
    FakeRoot broken;
    const unsigned four=4,two=2;const unsigned char* facePtr=faces;const unsigned char* groupPtr=groups;
    std::memcpy(broken.bytes+0x378,&four,4);std::memcpy(broken.bytes+0x388,&facePtr,4);
    std::memcpy(broken.bytes+0x390,&two,4);std::memcpy(broken.bytes+0x398,&groupPtr,4);
    drawGroups(broken.bytes);
    Check(Guard::Counters().badGroups==1 && Guard::Counters().lastBadRoot==broken.bytes && Guard::Counters().lastBad.shape==Shape::GroupOverfilled,
        "bad group data is counted before the build");
    Check(broken.groupBuilds==1,"and the stock build still runs on it (detection, not prevention)");
    std::ifstream in(log,std::ios::binary);const std::string text((std::istreambuf_iterator<char>(in)),{});in.close();
    Check(text.find("bad group data (group over its index count; 2 groups, 4 faces, face 3 group 1)")!=std::string::npos,"and written to the log");
    DeleteFileW(log.c_str());
    FakeRoot unread;const unsigned char* wild=reinterpret_cast<const unsigned char*>(image+0x1000);
    std::memcpy(unread.bytes+0x378,&four,4);std::memcpy(unread.bytes+0x388,&wild,4);
    std::memcpy(unread.bytes+0x390,&two,4);std::memcpy(unread.bytes+0x398,&groupPtr,4);
    drawGroups(unread.bytes);
    Check(unread.groupBuilds==1 && Guard::Counters().badGroups==1,"unreadable group data is left to the builder");

    // T-1109 P0-02 (audit VII): a fault inside the stock builder that the
    // engine catches. Heap roots keep the completion records unambiguous
    // (a stack address reused from an earlier subtest could look completed).
    // The lock must come back, so every other draw goes on.
    // A faulted build stored its array pointer before it died, so a non-null
    // array without a recorded completion must be REBUILT, not drawn: the
    // T-1106 guard trusted the pointer and left a partly initialized mesh.
    if(!stock) {
        auto* faulted=new FakeRoot;auto* other=new FakeRoot;
        faultNext=1;
        Check(DrawCaught(drawGroups,faulted->bytes),"a fault inside the builder reaches the engine's handler");
        Check(faulted->groupBuilds==1 && !faulted->groupDone,"and leaves a partial build");
        Check(*reinterpret_cast<void* volatile*>(faulted->bytes+0x404)!=nullptr,"the fault happened after the array pointer was stored");
        Check(DrawsWithin(drawGroups,other->bytes,5000),"a builder fault does not leave the lock held: another mesh still builds");
        Check(other->groupBuilds==1 && other->groupDone,"and that build finishes");
        Check(DrawsWithin(drawEdges,faulted->bytes,5000) && faulted->edgeBuilds==1,"the other build of the faulted mesh goes on");
        Check(DrawsWithin(drawGroups,faulted->bytes,5000) && faulted->groupBuilds==2 && faulted->groupDone,
            "a partly initialized mesh is rebuilt on the next draw, not drawn");
        Check((*reinterpret_cast<LONG*>(faulted->bytes+FlagsOffset)&(GroupBit|EdgeBit))==(GroupBit|EdgeBit),"and its bits are set only after the completed rebuild");
        Check(overlaps==0,"no overlapping build");

        // Fault before the builder stores its arrays: the next draw builds it.
        auto* noalloc=new FakeRoot;
        faultBefore=1;
        Check(DrawCaught(drawGroups,noalloc->bytes),"a fault before allocation reaches the handler");
        Check(noalloc->groupBuilds==1 && !noalloc->groupDone && *reinterpret_cast<void* volatile*>(noalloc->bytes+0x404)==nullptr,
            "the fault left no array pointer");
        Check(DrawsWithin(drawGroups,noalloc->bytes,5000) && noalloc->groupBuilds==2 && noalloc->groupDone,
            "a mesh that faulted before allocation is built on the next draw");

        // A non-null array this guard never recorded (built before install, or
        // by stock while the guard was out) is rebuilt once; the record then
        // makes a later lost bit a bit loss, not a rebuild.
        // Earlier subtests freed FakeRoots whose addresses stay recorded as
        // completed; a new FakeRoot can reuse one and would not be unrecorded.
        // A mission boundary clears those records before this case.
        Check(guard.Install(module),"records from earlier roots clear before the unrecorded case");
        auto* seeded=new FakeRoot;
        *reinterpret_cast<void* volatile*>(seeded->bytes+0x404)=seeded->bytes;
        NEW_ONLY(const LONG reclaimedBefore=Guard::Counters().reclaimed;)
        drawGroups(seeded->bytes);
        Check(seeded->groupBuilds==1 && seeded->groupDone,"an unrecorded non-null array is rebuilt before it is drawn");
        NEW_ONLY(Check(Guard::Counters().reclaimed==reclaimedBefore+1,"the reclaim is counted"));
        *reinterpret_cast<volatile LONG*>(seeded->bytes+FlagsOffset)&=~GroupBit;
        NEW_ONLY(const LONG lostBefore=Guard::Counters().lostBits;)
        drawGroups(seeded->bytes);
        Check(seeded->groupBuilds==1,"a recorded completed build is not rebuilt after a lost bit");
        NEW_ONLY(Check(Guard::Counters().lostBits==lostBefore+1,"and the lost bit is counted"));

        // Address reuse: a MeshRoot recycled at the same address must not
        // inherit a completed record. A guard build marks it in progress
        // before the call; a fault leaves that mark and the next draw rebuilds.
        auto* recycled=new FakeRoot;
        drawGroups(recycled->bytes);
        Check(recycled->groupBuilds==1 && recycled->groupDone,"the old root completed once");
        *reinterpret_cast<volatile LONG*>(recycled->bytes+FlagsOffset)&=~GroupBit;
        *reinterpret_cast<void* volatile*>(recycled->bytes+0x404)=nullptr;
        faultNext=1;
        Check(DrawCaught(drawGroups,recycled->bytes) && recycled->groupBuilds==2 && !recycled->groupDone,
            "a recycled root that faults is marked in progress, not complete");
        Check(DrawsWithin(drawGroups,recycled->bytes,5000) && recycled->groupBuilds==3 && recycled->groupDone,
            "the recycled root is rebuilt instead of inheriting the old completion");
        delete recycled;

        // A mission install clears the records even on its verified fast path;
        // a completed build from the previous mission is rebuilt once, not
        // trusted across a possible address reuse. recycled just released an
        // address with a completed record, so clear first: cleared must build
        // on its first draw.
        Check(guard.Install(module),"records clear before the pre-install root is built");
        auto* cleared=new FakeRoot;
        drawGroups(cleared->bytes);
        Check(cleared->groupBuilds==1 && cleared->groupDone,"the pre-install root built");
        Check(guard.Install(module),"an idempotent install is a mission boundary");
        *reinterpret_cast<volatile LONG*>(cleared->bytes+FlagsOffset)&=~GroupBit;
        drawGroups(cleared->bytes);
        Check(cleared->groupBuilds==2 && cleared->groupDone,"a record from before the install is not trusted");
        delete cleared;
        delete faulted;delete other;delete noalloc;delete seeded;
    }

    Poke(GroupBuildRva,GroupBuild,sizeof(GroupBuild));Poke(EdgeBuildRva,EdgeBuild,sizeof(EdgeBuild));
    if(!stock) {
        Check(guard.Remove() && !guard.Active(),"remove restores both sites");
        Check(Clean(),"the exact stock bytes and protection come back");
        Check(guard.Install(module) && guard.Remove(),"the guard installs again after removal");
        // Last: a foreign write in a guarded site. The guard never writes that
        // site again (even when the bytes look like its own once more) and
        // keeps reporting the conflict.
        Check(guard.Install(module),"install for the conflict case");
        Flip(GroupSiteRva+2);
        const unsigned char foreign=image[GroupSiteRva+2];
        Check(!guard.Remove() && guard.Active(),"a foreign patch is never overwritten");
        Check(image[GroupSiteRva+2]==foreign,"the foreign byte stays");
        Check(!std::memcmp(image+EdgeSiteRva,EdgeSite,sizeof(EdgeSite)),"the untouched site is restored");
        NEW_ONLY(Check(guard.Current()==Status::Conflict,"the guard reports the conflict"));
        Flip(GroupSiteRva+2);
        NEW_ONLY(Check(!guard.Remove() && guard.Active() && guard.Current()==Status::Conflict && GuardBytes(GroupSiteRva,GroupJoin),
            "a site seen changed by someone else is never written again"));
        NEW_ONLY(Check(!guard.Install(module) && guard.Refused()==Refusal::Held,"and the guard does not install over it"));
    }
    std::printf("PASS: %d native mesh build guard checks.\n",checks);
    std::fflush(stdout);return EXIT_SUCCESS;
}
