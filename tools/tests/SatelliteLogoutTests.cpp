#include "EngineEvents.h"
#include "EngineCommandInput.h"
#include "OrderFormation.h"
#include "SatelliteRts.h"
#include <atomic>
#include <cstdio>
#include <cstdlib>
#include <initializer_list>
#include <utility>
#include "SatelliteViewNative.h"

static unsigned char* fixtureImage=nullptr;
static bool failCamera=false;
static int checks=0;
static void Check(bool ok,const char* message){++checks;if(!ok){std::fprintf(stderr,"FAIL native Satellite Logout: %s\n",message);std::exit(1);}}
static HMODULE FixtureModule(LPCWSTR){return reinterpret_cast<HMODULE>(fixtureImage);}
static void VrvLog(const char*,...){}
static bool KeyDown(int){return false;}
static void OnBeforePlayerWasd(){}
static void HookedSatelliteUpdate(){}
static void HookedCommandProcess(){}
static void RenderWaypointOverlays(){}
// Native view.set.satellite is cheat-gated. The SDK call can therefore do
// nothing in an ordinary saved game even when a friendly bunker exists.
static int consoleCalls=0;
static void IFace_ConsoleCmd(const char*){++consoleCalls;}
static bool IsSatelliteActive();
void NoteSatelliteLogout();
static double mockNow=10;
static double NowSeconds(){return mockNow;}
static LRESULT CALLBACK ThreadGetMsgHook(int,WPARAM,LPARAM){return 0;}
struct BoundaryHook {
    bool camera=false,active=false;
    bool Install(unsigned char*,const unsigned char*,const void*){active=!(camera&&failCamera);return active;}
    bool Remove(){active=false;return true;}
    long Calls() const{return 0;}
    long OffThreadCalls() const{return 0;}
};
using namespace vrv::satrts;
struct RuntimeHostState {
    unsigned char* image=nullptr;bool installed=false,overlayRegistered=false,camSynced=false,lastFocusValid=false,satelliteWasOn=false;
    HHOOK msgHook=nullptr;BoundaryHook wasdHook,satUpdateHook,cmdProcessHook;
    vrv::engine185::EventHook satelliteControlHook;
    TransitionLatch latch;MouseDragTracker mouseDrag;FpsKey4Edge key4Edge;SatelliteExitState exitState;
    std::atomic<bool> comBunkerKey4Enabled{false},fpsKey4Press{false},comBunkerTogglePending{false};
    int lastFpsView[4]={1,1,1,1},overlayCount=0;InputOwner owner=OWNER_UNFOCUSED;
    std::vector<vrv::formation::Slot> formationPlaces;
    std::vector<std::pair<int,int>> orderCues,poolOrders;
    unsigned routeGeneration=1;
    int routeWorld=-1;
    struct { void Reset(){} } routeClock;
};
static RuntimeHostState& Host(){static RuntimeHostState host;return host;}
#define GetModuleHandleW FixtureModule
#include "satellite_logout_impl.inc"
#undef GetModuleHandleW
static bool IsSatelliteActive(){return fixtureImage&&*reinterpret_cast<unsigned*>(fixtureImage+kRvaViewModeTable)==4;}
static void ConsumeView(unsigned char* clock){
    *reinterpret_cast<int*>(clock+0x60)=*reinterpret_cast<int*>(clock+0x68)+1;
    reinterpret_cast<void(__cdecl*)()>(fixtureImage+0x116f91)();
}
static void PrepareView(int fps){
    auto* stack=reinterpret_cast<int*>(fixtureImage+0xa87b6d0);
    for(int i=0;i<24;++i)stack[i]=-1;
    *reinterpret_cast<int*>(fixtureImage+kRvaCurWorld)=0;
    *reinterpret_cast<int*>(fixtureImage+0xa87b474+fps*44)=0;
    *reinterpret_cast<int*>(fixtureImage+0xa87b474+4*44)=4;
    reinterpret_cast<void(__fastcall*)(int)>(fixtureImage+0x117585)(fps);
}

static void PrepareInstall(){Host().overlayRegistered=true;Host().msgHook=reinterpret_cast<HHOOK>(1);Host().satUpdateHook.camera=true;}
static void CleanRemove(){Host().overlayRegistered=false;Host().msgHook=nullptr;RemoveHooks();}
int main(){
    using namespace vrv::messages;
    fixtureImage=static_cast<unsigned char*>(VirtualAlloc(nullptr,EngineImageSize,MEM_RESERVE,PAGE_NOACCESS));
    Check(fixtureImage!=nullptr,"reserve relocated engine fixture");
    for(DWORD page:{0U,0x1b2000U,0x14f000U,0xa87b000U,0xa87c000U,0x4c8000U,0x116000U,0x117000U,0x45d000U,0x4b0000U})
        Check(VirtualAlloc(fixtureImage+page,4096,MEM_COMMIT,PAGE_EXECUTE_READWRITE)!=nullptr,"commit native scope fixture page");
    auto* dos=reinterpret_cast<IMAGE_DOS_HEADER*>(fixtureImage);dos->e_magic=IMAGE_DOS_SIGNATURE;dos->e_lfanew=0x100;
    auto* nt=reinterpret_cast<IMAGE_NT_HEADERS32*>(fixtureImage+0x100);nt->Signature=IMAGE_NT_SIGNATURE;
    nt->FileHeader.Machine=IMAGE_FILE_MACHINE_I386;nt->FileHeader.TimeDateStamp=EngineTimestamp;
    nt->OptionalHeader.Magic=IMAGE_NT_OPTIONAL_HDR32_MAGIC;nt->OptionalHeader.SizeOfImage=EngineImageSize;
    std::memcpy(fixtureImage+kRvaRegister3DOverlay,kReg3DSig,4);std::memcpy(fixtureImage+kRvaUnregister3DOverlay,kReg3DSig,4);
    // Exact public185 control.satellite scope handler through its return.
    // Only its absolute request-byte operand is relocated. The name-edit
    // branch is outside this fixture and is deliberately never invoked.
    const unsigned char native[]={0x55,0x8b,0xec,0xb8,0x2f,0x92,0x6b,0x3a,0x39,0x45,0x08,0x74,0x12,0x81,0x7d,0x08,
        0xea,0x5f,0x95,0xbc,0x75,0x07,0xc6,0x05,0x00,0xcc,0x65,0x0b,0x01,0x5d,0xc3};
    auto* handler=fixtureImage+0x1b2455;std::memcpy(handler,native,sizeof(native));
    auto* requested=fixtureImage+0xa87cc00;const auto requestAddress=reinterpret_cast<std::uintptr_t>(requested);
    std::memcpy(handler+24,&requestAddress,4);
    using ScopeHandler=void (__cdecl*)(unsigned long);auto dispatch=reinterpret_cast<ScopeHandler>(handler);
    dispatch(0xbc955fea);Check(*requested==1,"known-good native handler receives real Logout CRC");*requested=0;
    PrepareInstall();InstallHooks();Check(Host().installed,"production Satellite installer succeeds");
    unsigned char clock[128]={};*reinterpret_cast<unsigned char**>(fixtureImage+kRvaSimClockPtr)=clock;
    *reinterpret_cast<int*>(clock+0x68)=126;
    auto* ring=reinterpret_cast<int*>(fixtureImage+kRvaViewCommandRing);for(int i=0;i<128;++i)ring[i]=-1;
    auto* viewPending=reinterpret_cast<unsigned*>(fixtureImage+kRvaViewCommandPending);*viewPending=0;
    IFace_ConsoleCmd("view.set.satellite");Check(ring[127]==-1&&*viewPending==0,"closed console cheat gate leaves the native request ring unchanged");consoleCalls=0;
    Check(EnterSatellite()&&ring[127]==4&&*viewPending==1,"eligible Key4 queues native Satellite request with console cheat gate closed");
    Check(!consoleCalls,"bunker entry does not depend on cheat-only view.set.satellite");
    *reinterpret_cast<int*>(clock+0x68)=127;Check(EnterSatellite()&&ring[0]==4,"native view request ring wraps after slot127");
    *reinterpret_cast<unsigned char**>(fixtureImage+kRvaSimClockPtr)=nullptr;
    Check(!EnterSatellite(),"missing engine clock cannot report a successful view request");
    native_view_fixture::Install(fixtureImage);
    *reinterpret_cast<unsigned char**>(fixtureImage+kRvaSimClockPtr)=clock;
    for(int fps:{0,1}){
        PrepareView(fps);Host().lastFpsView[0]=fps;Host().exitState.Reset();mockNow=10;
        Check(EnterSatellite(),"request Satellite over an existing FPS priority slot");ConsumeView(clock);
        Check(IsSatelliteActive(),"actual native consumer makes Satellite outrank FPS");
        PushViewRequest(fixtureImage,fps);ConsumeView(clock);
        Check(IsSatelliteActive(),"known-bad control: adding FPS cannot remove higher-priority Satellite");
        PushViewRequest(fixtureImage,0x104);ConsumeView(clock);
        Check(*reinterpret_cast<int*>(fixtureImage+kRvaViewModeTable)==fps,"known-good native remove4 restores the existing FPS slot");
        EnterSatellite();ConsumeView(clock);
        Check(ExitSatellite(),"Key4 exit reaches production logout path");
        ring[0]=-1;ApplySatelliteExitFallback();Check(ring[0]==0x104,"sessionless Key4 exit queues removal immediately without a timer");
        ConsumeView(clock);
        Check(*reinterpret_cast<int*>(fixtureImage+kRvaViewModeTable)==fps,"Key4 exit removes Satellite instead of leaving the player trapped");
        EnterSatellite();ConsumeView(clock);Host().exitState.Reset();
        auto* terminal=reinterpret_cast<int*>(fixtureImage+kRvaActiveTerminal);*terminal=1;
        Check(ExitSatellite(),"real terminal exit reaches production logout path");ring[0]=-1;
        ApplySatelliteExitFallback();Check(ring[0]==-1,"real terminal receives one native session turn before fallback");
        ApplySatelliteExitFallback();Check(ring[0]==0x104,"next turn restores FPS without a wall-clock delay");
        ConsumeView(clock);*terminal=0;
        Check(*reinterpret_cast<int*>(fixtureImage+kRvaViewModeTable)==fps,"terminal session fallback restores existing FPS slot");
        EnterSatellite();ConsumeView(clock);mockNow=11;Host().exitState.Reset();
        vrv::input::SatelliteLogoutRequests()=0;dispatch(0xbc955fea);
        Check(vrv::input::SatelliteLogoutRequests()==1,"actual Logout button scope reaches exit observer");
        NoteSatelliteLogout();mockNow=11.41;ApplySatelliteExitFallback();ConsumeView(clock);
        Check(*reinterpret_cast<int*>(fixtureImage+kRvaViewModeTable)==fps,"Logout button removes Satellite and restores the existing FPS slot");
    }
    *requested=0;
    vrv::input::SatelliteLogoutRequests()=0;dispatch(0xdeadbeef);
    Check(!*requested&&!vrv::input::SatelliteLogoutRequests(),"other scope commands leave native and fallback requests alone");
    dispatch(0xbc955fea);
    Check(*requested==1,"observer preserves original native Logout request");
    Check(vrv::input::SatelliteLogoutRequests()==1,"actual native scope dispatch also arms world-zero Logout fallback");
    SatelliteExitState exit;exit.Request(true,10);
    Check(exit.Take(true,10),"terminal-less exit has no artificial grace period");
    auto& host=Host();
    host.formationPlaces.push_back({1,{0,0,0}});
    host.orderCues.emplace_back(1,2);
    host.poolOrders.emplace_back(1,3);
    const auto routeGeneration=host.routeGeneration;
    CleanRemove();Check(!std::memcmp(handler,native,8),"production removal restores complete native prologue");
    Check(host.formationPlaces.empty()&&host.orderCues.empty()&&host.poolOrders.empty()&&host.routeGeneration==routeGeneration+1,
          "production removal clears formation and order overlays and invalidates cached routes");
    vrv::input::SatelliteLogoutRequests()=0;*requested=0;dispatch(0xbc955fea);
    Check(*requested==1&&!vrv::input::SatelliteLogoutRequests(),"removed observer leaves native handler intact");
    *requested=0;failCamera=true;PrepareInstall();InstallHooks();
    Check(!Host().installed&&Host().image==nullptr,"failed sibling hook rejects whole installation");
    dispatch(0xbc955fea);Check(*requested==1&&!vrv::input::SatelliteLogoutRequests(),"failed install rolls back Logout observer");CleanRemove();failCamera=false;
    PrepareInstall();InstallHooks();Check(Host().installed,"next mission can reinstall native Logout observer");CleanRemove();
    VirtualFree(fixtureImage,0,MEM_RELEASE);
    std::printf("PASS: %d actual x86 Satellite scope, native request, observer lifecycle and fallback checks\n",checks);
}
