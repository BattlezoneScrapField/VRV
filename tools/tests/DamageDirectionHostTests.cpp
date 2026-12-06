#include "DamageDirection.h"
#include "HostPolicy.h"
#include "GamePrefs.h"
#include "PresentationDiskCache.h"
#include <filesystem>
#include <fstream>
#include <iterator>
namespace vrv {namespace profile {static std::wstring profileFolder;static std::wstring Folder(){return profileFolder;}}}
#include "EngineDamageFlash.h"
#include <cstdio>
#include <cstdlib>
#include <set>
#include <map>
#include <utility>
using namespace vrv::damagedirection;
static int checks=0,fixtureWorld=0,player=10,fadeCalls=0,mounts=0;
static double clockNow=1;
static LONGLONG renderMicros=1000000;
static float hudScale=2;
static int viewportLeft=50,viewportTop=20,viewportRight=1970,viewportBottom=1100;
static bool mountOk=true,alive=true,satellite=false,positionOk=true;
static unsigned char* fixtureImage=nullptr;
static std::map<std::string,int> values={{"vrv.view.hitflash",70},{"vrv.view.hittime",6},{"vrv.view.hitred",255}};
static std::set<std::string> visible={"StatusPanel"};
static std::map<std::string,std::pair<int,int>> positions;
static std::map<int,Vec> objects={{10,{0,0,0}},{20,{0,0,100}},{30,{100,0,0}},{40,{-100,0,0}}};
static std::map<std::string,std::string> mounted;
static int GetCurWorld(){return fixtureWorld;}
static double GetTime(){return clockNow;}
static int GetLocalPlayerTeamNumber(){return 1;}
static int GetPlayerHandle(int){return player;}
static bool IsAlive(int h){return h&&alive;}
static long fixtureMaxHealth=40;
static long GetMaxHealth(int){return fixtureMaxHealth;}
static bool IsAround(int h){return objects.count(h)!=0;}
static Vec GetPosition(int h){return objects.at(h);}
static int IFace_GetInteger(const char* key){return values[key];}
static bool IFace_IsActive(const char* key){return visible.count(key)!=0;}
static void IFace_Deactivate(const char* key){visible.erase(key);}
static void IFace_Activate(const char* key){visible.insert(key);}
static float RuntimeHudScale(){return hudScale;}
static bool MountDamageDirectionFiles(const std::map<std::string,std::string>& files,const std::string&,int) {
    ++mounts;if(!mountOk)return false;mounted=files;return true;
}
static bool Vrv185IFaceSetPosition(const char* key,int x,int y){positions[key]={x,y};return positionOk;}
static bool Vrv185GetHudViewport(int& l,int& t,int& r,int& b){l=viewportLeft;t=viewportTop;r=viewportRight;b=viewportBottom;return true;}
static float fixtureReticleX=960,fixtureReticleY=540;static bool reticleOk=true;
static bool Vrv185GetReticleScreenPosition(float& x,float& y){if(!reticleOk)return false;x=fixtureReticleX;y=fixtureReticleY;return true;}
using VrvReticleDrawCallback=void (__cdecl*)();
static VrvReticleDrawCallback fixtureReticleCb=nullptr;
static void Vrv185AddReticleDrawCallback(VrvReticleDrawCallback cb){fixtureReticleCb=cb;}
static void Vrv185RemoveReticleDrawCallback(VrvReticleDrawCallback cb){if(fixtureReticleCb==cb)fixtureReticleCb=nullptr;}
namespace vrv {namespace combat {
using RenderObserver=void (*)();
static RenderObserver fixtureRenderCb=nullptr;
static void AddRenderObserver(RenderObserver fn){fixtureRenderCb=fn;}
static void RemoveRenderObserver(RenderObserver fn){if(fixtureRenderCb==fn)fixtureRenderCb=nullptr;}
}}
static void VrvLog(const char*,...){}
namespace vrv {namespace satrts {static bool IsSatelliteActive(){return satellite;}}}
// T-1066: the slow-frame guard (FrameGuard.h) is stripped with the host's
// includes, so the fixture drives the same entry point.
static bool slowFrame=false;
namespace vrv {namespace perf {static bool Slow(){return slowFrame;}}}
static HMODULE FixtureModule(const wchar_t*){return reinterpret_cast<HMODULE>(fixtureImage);}
static BOOL FixtureCounter(LARGE_INTEGER* value){value->QuadPart=renderMicros;return TRUE;}
static BOOL FixtureFrequency(LARGE_INTEGER* value){value->QuadPart=1000000;return TRUE;}
#define GetModuleHandleW FixtureModule
#define QueryPerformanceCounter FixtureCounter
#define QueryPerformanceFrequency FixtureFrequency
#include "damage_host_impl.inc"
#undef QueryPerformanceFrequency
#undef QueryPerformanceCounter
#undef GetModuleHandleW
static void Check(bool ok,int line,const char* expression){++checks;if(!ok){std::fprintf(stderr,"FAIL line %d: %s\n",line,expression);std::exit(1);}}
#define CHECK(x) Check(bool(x),__LINE__,#x)
static void Store(DWORD rva,const void* bytes,size_t count) {
    const DWORD page=rva&~0xfffUL;
    CHECK(VirtualAlloc(fixtureImage+page,((rva-page+count+4095)/4096)*4096,MEM_COMMIT,PAGE_EXECUTE_READWRITE)!=nullptr);
    std::memcpy(fixtureImage+rva,bytes,count);
}
static void InitialImage() {
    fixtureImage=static_cast<unsigned char*>(VirtualAlloc(nullptr,vrv::messages::EngineImageSize,MEM_RESERVE,PAGE_NOACCESS));CHECK(fixtureImage);
    IMAGE_DOS_HEADER dos={};dos.e_magic=IMAGE_DOS_SIGNATURE;dos.e_lfanew=0x80;Store(0,&dos,sizeof(dos));
    IMAGE_NT_HEADERS32 nt={};nt.Signature=IMAGE_NT_SIGNATURE;nt.FileHeader.Machine=IMAGE_FILE_MACHINE_I386;
    nt.FileHeader.TimeDateStamp=vrv::messages::EngineTimestamp;nt.OptionalHeader.Magic=IMAGE_NT_OPTIONAL_HDR32_MAGIC;
    nt.OptionalHeader.SizeOfImage=vrv::messages::EngineImageSize;Store(0x80,&nt,sizeof(nt));
    const unsigned char first[]={0x51,0x8b,0xc4,0x0f,0x28,0xca,0xc7,0,0,0,0xff,0xff,0xf3,0x0f,0x59,0x47,0x14,
        0xe8,0x42,0x4a,0x0e,0,0x83,0xc4,4,0xc3};Store(0x140c7d,first,sizeof(first));
    const unsigned char second[]={0x51,0x8b,0xc4,0xc7,0,0,0,0xff,0xff,0xf3,0x0f,0x10,0x46,0x14,0xf3,0x0f,0x59,0xc1,
        0xf3,0x0f,0x5e,0x87,0x64,5,0,0,0xe8,0x3b,0x83,0x0b,0,0xf3,0x0f,0x10,0x4e,0x14,0x83,0xc4,4,0xc3};Store(0x16d37b,second,sizeof(second));
    unsigned char fade[]={0xff,5,0,0,0,0,0xc3};auto* counter=&fadeCalls;std::memcpy(fade+2,&counter,4);Store(0x2256d5,fade,sizeof(fade));
    unsigned char cameraLoad[]={0x8b,0x15,0,0,0,0};auto* slot=fixtureImage+0x5fc298;std::memcpy(cameraLoad+2,&slot,4);Store(0xda71c,cameraLoad,sizeof(cameraLoad));
    auto* camera=fixtureImage+0x600000;Store(0x5fc298,&camera,4);
    float transform[16]={1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1};Store(0x600050,transform,sizeof(transform));
}
// Execute both captured instruction sequences, including caller-owned color
// argument allocation/cleanup, before/after the production five-byte patches.
static void CallFade(int which) {
    alignas(16) unsigned char actor[0x570]={},damage[32]={};
    *reinterpret_cast<float*>(actor+0x564)=100;*reinterpret_cast<float*>(damage+0x14)=10;
    void* entry=fixtureImage+(which==0?0x140c7d:0x16d37b);void* a=actor;void* d=damage;
    if(which==0) {
        __asm {push edi}
        __asm {mov edi,d}
        __asm {call entry}
        __asm {pop edi}
    } else {
        __asm {push esi}
        __asm {push edi}
        __asm {mov esi,d}
        __asm {mov edi,a}
        __asm {call entry}
        __asm {pop edi}
        __asm {pop esi}
    }
}
static bool Lit(Edge e){return visible.count(S().root+EdgeId(e))!=0;}
static bool AimLit(Edge e){return visible.count(S().aimRoot+EdgeId(e))!=0;}
static void Hit(int owner=20,int source=0,float amount=10){ObserveDamage(fixtureWorld,player,owner,source,amount);Update();}
// A small hit and a big one, from where the fixture's objects stand (T-656).
static void CheckStrength(){
    S().timeline.Reset();
    const double now=GetTime();
    ObserveDamage(fixtureWorld,player,20,0,.1f);
    const float faint=(std::max)({S().timeline.peak[0],S().timeline.peak[1],S().timeline.peak[2],S().timeline.peak[3]});
    CHECK(faint>FaintestHit-.001f&&faint<FaintestHit+.001f);
    S().timeline.Reset();
    ObserveDamage(fixtureWorld,player,20,0,1000);
    const float big=(std::max)({S().timeline.peak[0],S().timeline.peak[1],S().timeline.peak[2],S().timeline.peak[3]});
    CHECK(big>.3f&&big>faint);
    CHECK(S().timeline.start[0]==now||S().timeline.start[1]==now||S().timeline.start[2]==now||S().timeline.start[3]==now);
    S().timeline.Reset();
}
int main() {
    InitialImage();CallFade(0);CallFade(1);CHECK(fadeCalls==2);
    NativeDamageFlash adapter;CHECK(adapter.Install(reinterpret_cast<HMODULE>(fixtureImage)));CHECK(adapter.Active());
    CHECK(adapter.Install(reinterpret_cast<HMODULE>(fixtureImage)));CallFade(0);CallFade(1);CHECK(fadeCalls==2);
    CHECK(adapter.Remove());CallFade(0);CallFade(1);CHECK(fadeCalls==4);
    // Reject either mismatched call before changing the first one.
    fixtureImage[FadeSites[1].rva]=0xcc;CHECK(!adapter.Install(reinterpret_cast<HMODULE>(fixtureImage)));
    CHECK(!std::memcmp(fixtureImage+FadeSites[0].rva,FadeSites[0].call.data(),5));fixtureImage[FadeSites[1].rva]=0xe8;
    CHECK(adapter.Install(reinterpret_cast<HMODULE>(fixtureImage)));fixtureImage[FadeSites[0].rva]=0xcc;
    CHECK(!adapter.Remove());CHECK(fixtureImage[FadeSites[0].rva]==0xcc);
    CHECK(!std::memcmp(fixtureImage+FadeSites[1].rva,FadeSites[1].call.data(),5));
    std::memcpy(fixtureImage+FadeSites[0].rva,FadeSites[0].call.data(),5);CHECK(adapter.Remove());
    Begin();CHECK(fixtureReticleCb!=nullptr&&vrv::combat::fixtureRenderCb!=nullptr);
    Update();CHECK(ReplacesNativeFlash());CHECK(mounted.size()==static_cast<size_t>(1+3*EdgeCount));CHECK(!Lit(Top));
    CheckStrength();
    Hit();CHECK(Lit(Top)&&!Lit(Right)&&!Lit(Bottom)&&!Lit(Left));
    CHECK(AimLit(Top)&&!AimLit(Right)&&!AimLit(Bottom)&&!AimLit(Left));
    CHECK(positions.at(S().root+"T")==std::make_pair(946,36));
    CHECK(positions.at(S().aimRoot+"T")==std::make_pair(926,422));
    CHECK(visible.count(S().root+"T.F"+std::to_string(FadeLevels-1)));
    CHECK(visible.count(S().aimRoot+"T.F"+std::to_string(FadeLevels-1)));
    // Reticle follower moves aim arrows immediately on render frames without calling Update().
    fixtureReticleX=1200;fixtureReticleY=600;
    fixtureReticleCb();
    CHECK(positions.at(S().aimRoot+"T")==std::make_pair(1166,482));
    fixtureReticleX=960;fixtureReticleY=540;
    fixtureReticleCb();
    CHECK(positions.at(S().aimRoot+"T")==std::make_pair(926,422));
    // Render frames advance all three fades at a fixed simulation tick.
    const int full=FadeLevels-1;
    renderMicros+=60000;
    vrv::combat::fixtureRenderCb();
    CHECK(S().shown[Top]>=0&&S().shown[Top]<full);
    CHECK(S().maskShown[Top]>=0&&S().maskShown[Top]<full);
    CHECK(S().aimShown[Top]>=0&&S().aimShown[Top]<full);
    const auto edgePosition=positions.at(S().root+"T"),maskPosition=positions.at(S().maskRoot+"T");
    viewportLeft+=20;viewportRight+=20;viewportTop+=15;viewportBottom+=15;
    vrv::combat::fixtureRenderCb();
    CHECK(positions.at(S().root+"T")==std::make_pair(edgePosition.first+20,edgePosition.second+15));
    CHECK(positions.at(S().maskRoot+"T")==std::make_pair(maskPosition.first+20,maskPosition.second+15));
    viewportLeft-=20;viewportRight-=20;viewportTop-=15;viewportBottom-=15;
    clockNow=1.3;vrv::combat::fixtureRenderCb();CHECK(visible.count(S().aimRoot+"T.F"+std::to_string(FadeLevels/2-1)));
    clockNow=1.61;Update();CHECK(!AimLit(Top)&&!Lit(Top));
    clockNow=1.7;reticleOk=false;Hit();CHECK(Lit(Top)&&!AimLit(Top));
    reticleOk=true;fixtureReticleX=1600;Update();CHECK(AimLit(Top));
    CHECK(positions.at(S().aimRoot+"T")==std::make_pair(1566,422));
    fixtureReticleX=3000;Update();CHECK(Lit(Top)&&!AimLit(Top)&&!S().failed&&ReplacesNativeFlash());
    fixtureReticleX=960;
    Update();CHECK(AimLit(Top));
    clockNow=1.75;Hit(20,30);CHECK(Lit(Right)); // source outranks remote owner
    CHECK(positions.at(S().root+"R")==std::make_pair(1914,496));
    clockNow=2.0;Update();CHECK(Lit(Top)&&Lit(Right)&&AimLit(Right));
    clockNow=2.4;Update();CHECK(!Lit(Top)&&!Lit(Right)&&!AimLit(Top)&&!AimLit(Right));
    fixtureWorld=1;Hit();fixtureWorld=0;Update();CHECK(!Lit(Top));
    ObserveDamage(0,99,20,0,10);Update();CHECK(!Lit(Top));
    for(float amount:{0.f,-1.f,std::numeric_limits<float>::quiet_NaN(),std::numeric_limits<float>::infinity()}) {Hit(20,0,amount);CHECK(!Lit(Top));}
    float invalid[12]={};Store(0x600050,invalid,sizeof(invalid));Hit();CHECK(!Lit(Top));
    // Roll the camera by90 degrees: fixtureWorld-left becomes local top (up),
    // fixtureWorld-right becomes local bottom. Forward remains forward.
    float rolled[12]={0,1,0,0,-1,0,0,0,0,0,1,0};Store(0x600050,rolled,sizeof(rolled));
    Hit(30);CHECK(Lit(Bottom)&&!Lit(Right));
    clockNow+=1;Update();Hit(0);CHECK(Lit(Top)&&Lit(Right)&&Lit(Bottom)&&Lit(Left));
    CHECK(positions.at(S().root+"B")==std::make_pair(946,1044));CHECK(positions.at(S().root+"L")==std::make_pair(66,496));
    values["options.entered"]=1;Update();CHECK(!Lit(Top));values["options.entered"]=0;Update();CHECK(Lit(Top));
    satellite=true;Update();CHECK(!Lit(Top));satellite=false;
    visible.erase("StatusPanel");Update();CHECK(!Lit(Top));visible.insert("StatusPanel");
    positionOk=false;Update();CHECK(!Lit(Top));CHECK(!ReplacesNativeFlash()&&S().failed);
    positionOk=true;Begin();Update();Hit();
    player=99;objects[99]={};Update();CHECK(!Lit(Top));player=10;Update();
    Hit();clockNow=0;Update();CHECK(!Lit(Top));
    clockNow=2;Hit();values["vrv.view.hitflash"]=0;Update();CHECK(!Lit(Top));
    CHECK(ReplacesNativeFlash());values["vrv.view.hitflash"]=70;Update();
    alive=false;Update();CHECK(!Lit(Top));alive=true;
    hudScale=3;Update();CHECK(S().scale==3);hudScale=0;Update();CHECK(!Lit(Top));hudScale=2;
    Release();CHECK(!ReplacesNativeFlash()&&fixtureReticleCb==nullptr&&vrv::combat::fixtureRenderCb==nullptr);CallFade(0);CallFade(1);CHECK(fadeCalls==6);
    mountOk=false;Begin();Update();CHECK(!ReplacesNativeFlash());CHECK(S().failed);CallFade(0);CHECK(fadeCalls==7);
    mountOk=true;Begin();fixtureImage[FadeSites[1].rva]=0xcc;Update();CHECK(!ReplacesNativeFlash());CHECK(S().failed);
    CHECK(fixtureImage[FadeSites[0].rva]==0xe8);fixtureImage[FadeSites[1].rva]=0xe8;Release();
    mountOk=true;Begin();Update();
    Settings custom;custom.maskTime=20;custom.size=150;custom.gap=20;custom.shiftX=30;custom.aimTime=20;
    SetSettings(custom);Update();Hit();
    CHECK(visible.count(S().maskRoot+"T")!=0&&Lit(Top));
    CHECK(positions.at(S().root+"T")==std::make_pair(974,60));
    clockNow+=.7;Update();CHECK(!Lit(Top)&&visible.count(S().maskRoot+"T")!=0);
    CHECK(AimLit(Top)); // its own longer duration outlives the edge icon
    custom.mask=0;SetSettings(custom);Update();CHECK(visible.count(S().maskRoot+"T")==0);
    Hit();CHECK(Lit(Top));custom.icons=0;custom.mask=1;SetSettings(custom);Update();
    CHECK(!Lit(Top)&&visible.count(S().maskRoot+"T")!=0);
    const int beforeResize=mounts;viewportRight=1330;viewportBottom=740;Update();
    CHECK(mounts==beforeResize+1&&S().viewportWidth==1280&&S().viewportHeight==720);
    CHECK(mounted.size()==static_cast<size_t>(1+3*EdgeCount)&&mounted.count("VrvDamageAim"+std::to_string(S().generation)+"T.dds")==1);
    CHECK(mounted.at("vrv_damage_direction"+std::to_string(S().generation)+".cfg").find("Size(640,90)")!=std::string::npos);
    viewportRight=1970;viewportBottom=1100;
    // Every switch independently owns its layer, including the aim-only case.
    for(int layer=0;layer<3;++layer) {
        Settings only;only.icons=layer==0;only.mask=layer==1;only.aim=layer==2;
        only.aimShiftX=13;only.aimShiftY=-7;only.aimRadius=60;
        SetSettings(only);Update();Hit();
        CHECK(Lit(Top)==(layer==0));CHECK((visible.count(S().maskRoot+"T")!=0)==(layer==1));
        CHECK(AimLit(Top)==(layer==2));
        if(layer==2)CHECK(positions.at(S().aimRoot+"T")==std::make_pair(952,384));
    }
    Settings independent;independent.aimAlpha=0;SetSettings(independent);Update();Hit();
    CHECK(!AimLit(Top)&&Lit(Top)&&visible.count(S().maskRoot+"T"));
    for(int size:{25,300}) {
        independent.aimSize=size;independent.aimLength=size;independent.aimThickness=size;independent.aimAlpha=80;
        hudScale=size==25?.5f:8.f;SetSettings(independent);Update();Hit();
        CHECK(AimLit(Top)&&!S().failed&&ReplacesNativeFlash());
        for(const auto& asset:mounted)if(asset.first.find("VrvDamageAim")==0)CHECK(asset.second.substr(0,4)=="DDS ");
    }
    hudScale=2;
    Release();
    const auto profile=std::filesystem::temp_directory_path()/("VRV-damage-profile-"+std::to_string(GetCurrentProcessId())+"-"+std::to_string(GetTickCount64()));
    CHECK(std::filesystem::create_directory(profile));vrv::profile::profileFolder=profile.wstring();
    {std::ofstream file(profile/L"VRV-prefs.txt");file<<vrv::gameprefs::Text({{"damage.icons",0.f},{"damage.strength",42.f},{"damage.duration",19.f},{"damage.shiftx",27.f},
        {"damage.aim",0.f},{"damage.aimsize",135.f},{"damage.aimshiftx",-22.f},{"damage.aimalpha",61.f},{"damage.aimtime",14.f}});}
    Begin();CHECK(!CurrentSettings().icons&&CurrentSettings().maskStrength==42&&CurrentSettings().maskTime==19&&CurrentSettings().shiftX==27);
    CHECK(!CurrentSettings().aim&&CurrentSettings().aimSize==135&&CurrentSettings().aimShiftX==-22&&CurrentSettings().aimAlpha==61&&CurrentSettings().aimTime==14);
    Release();
    CHECK(std::filesystem::remove(profile/L"VRV-prefs.txt"));CHECK(std::filesystem::remove(profile));vrv::profile::profileFolder.clear();
    // T-1025: HostPolicy ScreenEffects off suppresses incoming-damage HUD and restores stock flash.
    {
        Begin();Update();CHECK(ReplacesNativeFlash());Hit();CHECK(Lit(Top));
        vrv::hostpolicy::Mask mask=vrv::hostpolicy::DefaultMask;
        vrv::hostpolicy::Set(mask,vrv::hostpolicy::ScreenEffects,false);
        vrv::hostpolicy::SyncSession(true,vrv::hostpolicy::Encode(mask).c_str());
        Update();CHECK(!Lit(Top)&&!ReplacesNativeFlash());
        Hit();CHECK(!Lit(Top));
        vrv::hostpolicy::ResetSession();
        Release();
    }
    // T-1066: a rebuild the slow-frame guard holds back is not a failure; the
    // mounted set stays and the rebuild happens after the frames recover.
    {
        Begin();Update();Hit();
        CHECK(S().ready&&!S().failed);
        const int before=mounts;
        Settings changed;changed.icons=S().settings.icons?0:1;
        SetSettings(changed);
        slowFrame=true;Update();
        CHECK(S().ready&&!S().failed);
        CHECK(mounts==before);
        slowFrame=false;Update();
        CHECK(S().ready&&!S().failed);
        CHECK(mounts>before);
        Release();
    }
    CHECK(VirtualFree(fixtureImage,0,MEM_RELEASE));
    std::printf("PASS: %d production incoming-damage host/native checks\n",checks);
}
