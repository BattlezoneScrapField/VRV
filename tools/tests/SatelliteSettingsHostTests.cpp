#define NOMINMAX
#include <Windows.h>
#include "EngineMessages.h"
#include "SatelliteRts.h"
#include "GamePrefs.h"
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <set>
using namespace vrv::satrts;
namespace fs=std::filesystem;
using Handle=int;
enum ObjectInfoType {Get_GOClass};
static bool focused=true,pilot=false;
static std::set<std::string> controls;
static int options=0,checks=0;
static fs::path profile;
static vrv::gameprefs::Values livePrefs;
struct RuntimeHostState {
    float (*prefReader)(const char*)=nullptr;
    bool fallbackLoaded=false,satelliteWasOn=false,viewInitialized=false;
    vrv::gameprefs::Values fallbackPrefs;
    SatelliteExitState exitState;
    int lastFpsView[4]={};
};
static RuntimeHostState state;
static RuntimeHostState &Host(){return state;}
static bool GameWindowForeground(){return focused;}
static int IFace_GetInteger(const char*){return options;}
static bool IFace_IsActive(const char *name){return controls.count(name)!=0;}
[[maybe_unused]] static bool IFace_IsVisible(const char *name){return controls.count(name)!=0;}
static Handle GetPlayerHandle(){return 1;}
static bool GetObjInfo(Handle,ObjectInfoType,char *out){strcpy_s(out,64,pilot?"CLASS_PERSON":"CLASS_WINGMAN");return true;}
static void VrvLog(const char*,...){}
namespace vrv {namespace profile {std::wstring Folder(){return ::profile.wstring();}}}
// Complete production functions and their production data RVAs.
#include "satellite_settings_host_impl.inc"
static void Check(bool ok,const char *why){++checks;if(!ok){std::fprintf(stderr,"FAIL Satellite settings host: %s\n",why);std::exit(1);}}
static float ReadLive(const char *key){
    const auto found=livePrefs.find(key);const int line=vrv::gameprefs::LineOf(key);
    return found!=livePrefs.end()?found->second:line>=0?vrv::gameprefs::kLINES[line].game:0;
}
template<class T> static T &At(unsigned char *image,DWORD rva){return *reinterpret_cast<T*>(image+rva);}
int main(int argc,char **argv){
    Check(argc==2,"allocated fixture work directory supplied");
    profile=fs::path(argv[1])/"profile";fs::create_directories(profile);
    struct Spec {const char *key;int Settings::*member;int low,high,initial;};
    const Spec fields[]={
        {"sat.profile",&Settings::profile,0,2,1},{"sat.grid",&Settings::grid,0,2,0},
        {"sat.edge",&Settings::edge,0,2,0},{"sat.drag",&Settings::drag,0,3,3},
        {"sat.invdrag",&Settings::invDrag,0,1,0},{"sat.recenter",&Settings::recenter,0,2,0},
        {"sat.qpath",&Settings::queuePath,0,1,1},{"sat.panspd",&Settings::panSpeedPct,25,300,100},
        {"sat.accel",&Settings::accelPct,0,200,100},{"sat.edgepx",&Settings::edgePx,2,96,24},
        {"sat.dragsens",&Settings::dragSensPct,25,300,100},{"sat.dragpx",&Settings::dragStartPx,2,32,6},
        {"sat.zoomspd",&Settings::zoomSpeedPct,25,300,100},{"sat.smooth",&Settings::smoothPct,0,200,80},
        {"sat.fog",&Settings::fog,0,1,0},{"sat.dist",&Settings::fogDistance,700,2000,1000},
        {"sat.mapframe",&Settings::mapFrame,0,1,1}
    };
    Check(sizeof(fields)/sizeof(fields[0])==17,"all seventeen advertised settings are in the matrix");
    state.prefReader=ReadLive;
    for(const auto &f:fields){
        const int line=vrv::gameprefs::LineOf(f.key);
        Check(line>=0&&vrv::gameprefs::kLINES[line].page==(!strcmp(f.key,"sat.smooth")?6:4),"key is on its actual Satellite/camera page");
        const auto &ui=vrv::gameprefs::kLINES[line];
        Check(ui.low==f.low&&ui.high==f.high&&ui.game==f.initial,"UI range/default matches the independently specified host field");
        for(int value:{f.low,f.high}){
            livePrefs.clear();livePrefs[f.key]=static_cast<float>(value);
            const Settings actual=ReadLiveSettings();
            Check(actual.*(f.member)==value,"production reader routes the changed UI key to its matching setting");
            for(const auto &other:fields)if(strcmp(f.key,other.key))
                Check(actual.*(other.member)==other.initial,"changing one setting does not alter another");
        }
        livePrefs[f.key]=static_cast<float>(f.high+1000);
        Check(ReadLiveSettings().*(f.member)==f.high,"production reader clamps an invalid live value");
    }
    livePrefs.clear();state=RuntimeHostState();
    Check(ReadLiveSettings().edgePx==24&&ReadLiveSettings().smoothPct==80,"no-bridge path uses actual table defaults");
    state=RuntimeHostState();
    {std::ofstream file(profile/"VRV-prefs.txt",std::ios::binary);file<<vrv::gameprefs::Text({{"sat.panspd",175.0f},{"sat.smooth",140.0f}});}
    Check(ReadLiveSettings().panSpeedPct==175&&ReadLiveSettings().smoothPct==140,"actual profile parser feeds the host without a bridge");
    state.prefReader=ReadLive;livePrefs["sat.panspd"]=250.0f;
    Check(ReadLiveSettings().panSpeedPct==250,"live bridge overrides cached profile values immediately");
    livePrefs.clear();
    // Isolated native data span; no game or executable page is modified.
    auto *image=static_cast<unsigned char*>(VirtualAlloc(nullptr,0xa997000,MEM_RESERVE|MEM_COMMIT,PAGE_READWRITE));
    Check(image!=nullptr,"isolated native data image allocated");
    At<int>(image,kRvaCurWorld)=0;At<std::uint32_t>(image,kRvaViewModeTable)=4;
    Check(ResolveInputOwner(CaptureContext(image))==OWNER_SATELLITE,"known-good native Satellite context");
    for(const char *root:{"VrvHudTuner","VrvGamePrefs","VrvAnnouncer","VrvKillfeedSettings","VrvHitEditor"}){
        controls={root};const auto context=CaptureContext(image);
        if(!context.modalMenuOpen)std::fprintf(stderr,"omitted modal root: %s\n",root);
        Check(context.modalMenuOpen&&ResolveInputOwner(context)==OWNER_MODAL_MENU,"every actual settings root suspends Satellite input");
        focused=false;Check(ResolveInputOwner(CaptureContext(image))==OWNER_UNFOCUSED,"lost focus wins over an open panel");
        focused=true;controls.clear();
        Check(ResolveInputOwner(CaptureContext(image))==OWNER_SATELLITE,"closing the panel returns ownership to Satellite");
    }
    options=1;Check(ResolveInputOwner(CaptureContext(image))==OWNER_MODAL_MENU,"Esc options suspend Satellite");options=0;
    controls={"EditMenu"};Check(ResolveInputOwner(CaptureContext(image))==OWNER_EDITOR,"editor wins over Satellite");controls.clear();
    for(const char *chat:{"StatsPanel.GameChatEdit","GameChatEdit","ChatEdit"}){
        controls={chat};Check(ResolveInputOwner(CaptureContext(image))==OWNER_TEXT_INPUT,"chat owns typing");controls.clear();
    }
    At<unsigned char>(image,kRvaNavEditFocused)=1;
    Check(ResolveInputOwner(CaptureContext(image))==OWNER_SATELLITE,"visible native navigation panel does not impersonate text input or block Satellite4");
    At<unsigned char>(image,kRvaNavEditFocused)=0;At<int>(image,kRvaCommandMenuMode)=0x19;
    Check(CaptureContext(image).commandPanelOpen&&CaptureContext(image).textInputActive,"NavEdit keeps menu priority and text ownership");
    At<int>(image,kRvaCommandMenuMode)=0;
    controls={"|CommandPanel"};
    Check(CaptureContext(image).commandPanelOpen,"visible native producer panel owns commands even with native mode zero");
    controls.clear();
    Check(!CaptureContext(image).commandPanelOpen,"closed native panel with mode zero leaves field keys available");
    for(int world=0;world<4;++world){
        At<int>(image,kRvaCurWorld)=world;
        for(int w=0;w<4;++w)At<std::uint32_t>(image,kRvaViewModeTable+w*4)=w==world?4u:0u;
        Check(CaptureContext(image).satelliteView,"context reads the current native world view slot");
        At<std::uint32_t>(image,kRvaViewModeTable+world*4)=2;
        pilot=true;Check(ResolveInputOwner(CaptureContext(image))==OWNER_FPS_PILOT,"pilot FPS stays separate");
        pilot=false;Check(ResolveInputOwner(CaptureContext(image))==OWNER_FPS_VEHICLE,"vehicle FPS stays separate");
    }
    At<int>(image,kRvaCurWorld)=-1;At<std::uint32_t>(image,kRvaViewModeTable)=4;
    Check(CaptureContext(image).satelliteView,"negative world uses a bounded native table index");
    At<int>(image,kRvaCurWorld)=99;Check(CaptureContext(image).satelliteView,"large world uses a bounded native table index");
    Check(!CaptureContext(nullptr).satelliteView,"missing image cannot become a Satellite view");
    Check(VirtualFree(image,0,MEM_RELEASE)!=FALSE,"native data image released");
    std::printf("PASS: %d production Satellite settings/context checks\n",checks);
}
