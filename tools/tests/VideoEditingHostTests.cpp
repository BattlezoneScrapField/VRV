// Execute the production camera callback and numeric editor dispatch with a bounded SDK shim.
#include "VideoEditing.h"
#include "VideoCaptureSettings.h"
#include "VideoEditingUi.h"
#include "AiScriptPause.h"
#include "EngineEvents.h"
#include "VideoEditingClockNative.h"
#include <cstdio>
#include <cstdlib>
using Handle=int;
static bool occupiedPod=false,networked=false,pressedKeys[256]={};
static int viewMode=10,saveCalls=0;
static LONGLONG counter=100;
static bool FakeCounter(LARGE_INTEGER* now){now->QuadPart=counter;counter+=100;return true;}
#define QueryPerformanceCounter FakeCounter
static Handle GetPlayerHandle(){return 1;}
static bool IsNetworkOn(){return networked;}
static bool IFace_IsActive(const char*){return false;}
static float TerrainFindFloor(float,float){return -10000;}
static void AddToMessagesBox(const char*){}
static void VrvLog(const char*,...){}
namespace vrv { namespace video {
struct State {
    Config config;Rig rig;bool cameraReady=true,rigPod=false,lensOwned=false,mouse=false,open=false,mask=false,releaseKeys=false;
    int section=0,row=0,binding=-1;Handle rigPlayer=0;
    double scale=1,resume=1;TimeScaleClock timeClock;float originalFov=75;
    unsigned char* image=nullptr,*lensCamera=nullptr;LONG mouseX=0,mouseY=0;
    LARGE_INTEGER lastPose{},frequency{1000};std::string status;
};
static State state;
static State& S(){return state;}
static bool Pod(){return occupiedPod;}
static int Mode(){return viewMode;}
static bool KeysFree(){return true;}
static bool Down(int key){return pressedKeys[key];}
static bool TimeAllowed(){return !networked&&Pod();}
static std::vector<int> SectionRows(){std::vector<int> out;for(int i=0;i<static_cast<int>(Rows().size());++i)if(Rows()[i].section==S().section)out.push_back(i);return out;}
static void SetScale(double value){S().scale=value;}
static void SaveNow(){++saveCalls;}
static void Refresh(){}
static void RestoreLens(){S().lensOwned=false;}
static void SetFov(unsigned char*,float){}
static void ApplyPodPhysics(){}
static void Update(){}
static float NativePhysicsValue(const std::string&){return 12;}
static void Hide(){}
static void BoardPod(){}
static void CaptureAction(int){}
static void BeginPathEdit(){}
#include "video_host_impl.inc"
} }
using namespace vrv::video;
static int checks=0;
static void Check(bool ok,const char* why){++checks;if(!ok){std::fprintf(stderr,"FAIL: %s\n",why);std::exit(1);}}
static unsigned char camera[0x600]={};
static void Reset(unsigned char* image) {
    state=State{};state.image=image;viewMode=10;occupiedPod=networked=false;saveCalls=0;counter=100;
    memset(pressedKeys,0,sizeof(pressedKeys));memset(camera,0,sizeof(camera));
    float* pose=reinterpret_cast<float*>(camera+0x50);pose[0]=pose[5]=pose[10]=pose[15]=1;pose[13]=20;
    *reinterpret_cast<float*>(camera+0x3c8)=75*static_cast<float>(Radians);
    *reinterpret_cast<unsigned char**>(image+0x5fc298)=camera;
    state.config.values["free.accel"]=state.config.values["free.brake"]=state.config.values["free.moveSmooth"]=0;
    state.config.values["free.speed"]=50;state.config.values["pod.speed"]=3;
}
static void Tick(){vrv::engine185::Registers r{};r.edi=static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(camera));Pose(&r);}
int main(){
    auto* image=static_cast<unsigned char*>(VirtualAlloc(nullptr,0xb000000,MEM_RESERVE,PAGE_NOACCESS));
    Check(image!=nullptr,"reserve camera image");
    for(DWORD rva:{0x5fc000U,0x6d8000U,0xa87b000U})Check(VirtualAlloc(image+rva,0x1000,MEM_COMMIT,PAGE_READWRITE)!=nullptr,"commit camera globals");
    const auto nativeClock=InstallNativeClock(image);Check(nativeClock!=nullptr,"install exact relocated public185 TimeManager update");
    Check(VirtualAlloc(image+0x4c8000,0x1000,MEM_COMMIT,PAGE_READWRITE)!=nullptr,"commit native main-clock identity");
    Reset(image);occupiedPod=true;
    alignas(16) unsigned char clock[0xe0]={};
    *reinterpret_cast<unsigned char**>(image+0x4c8e18)=clock;
    const auto real=[&](int at)->double&{return *reinterpret_cast<double*>(clock+at);};
    const auto scalar=[&](int at)->float&{return *reinterpret_cast<float*>(clock+at);};
    real(0x18)=.05;real(0x80)=real(0x90)=100;real(0x98)=98;scalar(0xc8)=20;
    double expectedTime=2;vrv::engine185::Registers tick{};tick.ecx=static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(clock));
    alignas(16) unsigned char stock[sizeof(clock)];
    real(0x80)+=.01;real(0xa0)=.05;memcpy(stock,clock,sizeof(clock));
    Clock(&tick);nativeClock(clock);nativeClock(stock);
    Check(!memcmp(stock,clock,sizeof(clock)),"untouched normal speed preserves the entire native clock result including stock drift correction");
    real(0x80)=real(0x90)=100;real(0x98)=98;real(0xa0)=0;
    for(const double scale:{.5,2.,1.,0.,1.,.25,1.}) {
        state.scale=scale;
        if(scale==1)real(0xa0)=.05; // pending native clock catch-up from the prior altered rate
        for(int frame=0;frame<120;++frame) {
            const double dt=frame%3==0?.007:frame%3==1?.013:.011;
            *reinterpret_cast<int*>(clock+0x68)=static_cast<int>(std::floor(expectedTime/.05));
            real(0x80)+=dt;expectedTime+=dt*scale;Clock(&tick);nativeClock(clock);
            Check(std::fabs(real(0x80)-real(0x98)-expectedTime)<1e-8,"native simulation clock preserves continuous scaled time and normal-speed return");
            Check(std::fabs(scalar(0xa8)-dt*scale)<1e-7,"actual native frame delta agrees with scaled simulation progress");
            Check(scale==0?scalar(0xac)>1e29:std::fabs(scalar(0xac)-1/(dt*scale))<.001,"native inverse delta remains paired with effective frame duration");
            const double shown=(*reinterpret_cast<int*>(clock+0x68)+scalar(0xb8))*.05;
            Check(std::fabs(shown-expectedTime)<1e-6,"native interpolation reconstructs the same position as the scaled timeline");
        }
    }
    // A native pause owns its own time offset; director scaling must not double it.
    state.scale=.5;clock[0xd0]=1;real(0x80)+=.02;Clock(&tick);nativeClock(clock);
    Check(std::fabs(real(0x80)-real(0x98)-expectedTime)<1e-8,"native pause preserves simulation time without applying the director offset twice");
    clock[0xd0]=0;
    networked=true;state.scale=.5;real(0x80)+=.01;real(0xa0)=.05;memcpy(stock,clock,sizeof(clock));
    Clock(&tick);nativeClock(clock);nativeClock(stock);
    Check(!memcmp(stock,clock,sizeof(clock))&&state.scale==1,"multiplayer cannot inherit local clock scaling or suppress native clock correction");
    networked=false;
    for(bool pod:{false,true}) {
        Reset(image);occupiedPod=pod;state.config.values["pod.enabled"]=0;
        pressedKeys['W']=true;Tick();Tick();
        auto* pose=reinterpret_cast<float*>(camera+0x50);
        Check(std::fabs(pose[14]-5.05f)<.001,"real Shift+F12 callback uses Free speed even from a Pod with pod profile disabled");
        Check(state.rig.ready&&std::fabs(state.rig.fov-75)<.001,"Free lens initializes independently of craft");
        pressedKeys['W']=false;const float stop=pose[14];Tick();Check(pose[14]==stop,"zero brake and position lag stop the actual callback immediately");
        state.config.values["speed.preset.0"]=123;const float podSpeed=state.config.Get("pod.speed");
        ActionAt(SpeedOne);Check(state.config.Get("free.speed")==123&&state.config.Get("pod.speed")==podSpeed,"real speed action changes only Free settings inside and outside a Pod");
    }
    Reset(image);occupiedPod=true;state.config.values["free.enabled"]=0;pressedKeys['W']=true;Tick();
    Check(!state.rig.ready,"disabling Free enhancement cannot be overridden by occupied Pod");
    Reset(image);Tick();state.section=3;state.row=0;Change(0,1);
    Check(state.rig.fov==75&&state.config.Get("pod.fov")==76,"editing Pod lens cannot change the active Free lens");
    state.section=1;Change(0,1);Check(state.rig.fov==76,"editing Free lens updates the active Free camera immediately");
    Reset(image);state.config.values["free.accel"]=1;pressedKeys['W']=true;Tick();Tick();
    Check(state.rig.velocity.z>0&&state.rig.velocity.z<10,"one-second acceleration produces a slow start through actual callback");
    state.config.values["free.brake"]=1;pressedKeys['W']=false;const double velocity=state.rig.velocity.z;Tick();
    Check(std::fabs(state.rig.velocity.z/velocity-std::exp(-.1))<1e-6,"braking follows configured exponential time constant");
    Reset(image);state.config.values["free.moveSmooth"]=1;pressedKeys['W']=true;Tick();Tick();
    Check(state.rig.position.z<state.rig.target.z&&state.rig.velocity.z==50,"position smoothing remains separate from acceleration");
    pressedKeys['W']=false;const double shown=state.rig.position.z;Tick();
    Check(state.rig.velocity.z==0&&state.rig.position.z>shown,"position lag continues after instant velocity braking");
    Reset(image);state.section=0;state.row=1;
    const int expected[]={100,110,115,116,115,110,100,50};
    for(int i=0;i<8;++i){Pressed(30+i);Check(state.config.Get("free.speed")==expected[i],"signed quick buttons change selected value by the displayed absolute amount");}
    state.row=4;Pressed(30);Check(state.config.Get("free.accel")==5,"quick increments respect setting maximum");
    Pressed(37);Check(state.config.Get("free.accel")==0,"quick decrements respect setting minimum");
    Change(4,1);Check(std::fabs(state.config.Get("free.accel")-.05f)<1e-6,"ordinary plus retains fractional time step");
    state.section=5;state.row=0;const int binding=state.config.Key(0);Pressed(30);
    Check(state.config.Key(0)==binding&&state.binding<0,"numeric quick buttons cannot alter a shortcut or start binding capture");
    state.section=8;state.row=0;Pressed(33);Check(state.config.Get(vrv::podphysics::Key(0))==13,"native Pod physics increments start from effective native value");
    Check(saveCalls>0,"numeric edits use existing profile persistence");
    Reset(image);state.section=11;    state.row=0;Change(0,-5);
    Check(state.config.Get("capture.fps")==0&&frames::CaptureSettings(state.config).fps.numerator==24,"the panel selects the exact 24 fps preset");
    state.row=10;const int beforeRefusal=saveCalls;Change(10,-1);
    Check(state.config.Get("capture.ordered")==1&&saveCalls==beforeRefusal&&!state.status.empty(),"the panel refuses to drop ordered passes while separate layers remain selected");
    state.row=5;Change(5,-1);
    Check(state.config.Get("capture.layer.effects")==0&&!frames::CaptureSettings(state.config).Selected(frames::Effects),"the panel clears a single recorded layer without touching the others");
    VirtualFree(image,0,MEM_RELEASE);std::printf("PASS: %d executed camera host and quick-value checks.\n",checks);
}
