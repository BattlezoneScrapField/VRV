#define NOMINMAX
#include <Windows.h>
#include "GamePrefs.h"
#include "DamageDirection.h"
#include "GamePrefsHost.h"
#include "IFaceText.h"
#include <atomic>
#include <mutex>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <set>
#include <regex>
#include "camera_features.inc"
namespace fs=std::filesystem;
static fs::path root;
static int checks=0,menuWrites=0,floatWrites=0,screenSaves=0;
static vrv::damagedirection::Settings damageApplied;
static std::map<std::string,int> integers;
static std::map<std::string,float> floats;
static std::map<std::string,std::string> strings;
static std::set<std::string> active;
static std::string Strip(const char *s){return s&&s[0]=='|'?s+1:s?s:"";}
static bool DoesFileExist(const char*){return true;}
static int IFace_GetInteger(const char *k){return integers[k];}
static void IFace_SetInteger(const char *k,int v){integers[k]=v;}
static float IFace_GetFloat(const char *k){return floats[k];}
static void IFace_SetFloat(const char *k,float v){floats[k]=v;++floatWrites;}
static void IFace_SetString(const char *k,const char *v){strings[k]=v;}
static void IFace_Activate(const char *k){active.insert(Strip(k));}
static void IFace_Deactivate(const char *k){active.erase(Strip(k));}
static bool IFace_IsActive(const char *k){return active.count(Strip(k))!=0;}
static float RuntimeHudScale(){return 1;}
static void VrvLog(const char*,...){}
namespace vrv {namespace hitmarker {static void Preview(Kind){}static void EditorOpen(){}} namespace announcer {static void Open(){}} namespace killfeed {static void Open(){}}}
namespace vrv {namespace gameprefs {
struct State;
static fs::path ProfileFile(const wchar_t *name){return root/name;}
static void ApplyDamage(const State&);static void SaveScreen(){++screenSaves;}
static void ApplyTeams(const State&){}static void ApplyWave(const State&){}static void ApplyViewRamp(State&){}static void ApplyHitmarkers(const State&){}
static void WriteMenu(const State&){++menuWrites;}
static void WriteColours(State&){}static void Remake(State&){}static bool WriteStartup(const State&){return true;}
static void SetStatus(const std::string&);
static void ShowChildren(const State&){}static bool Make(State&){return true;}
static void Pick(State&);static void Lit(const State&){}
#include "camera_prefs_state.inc"
static void ApplyDamage(const State&s){damageApplied=vrv::damagedirection::SettingsFromValues(s.mine);}
#include "camera_prefs_store.inc"
#include "camera_prefs_host.inc"
static void Pick(State&s){if(s.line<0)s.line=LineOf("sat.smooth");}
#ifndef VRV_HAS_PREF_DRAG
void Drag(bool,int,int,int,int){}
#endif
}}

// Exercise the real cursor hook and pointer read with deterministic OS edges.
namespace cursor_test {
static bool focused=true,rectOk=true;
static POINT pointer{100,100};
static const unsigned kLEFT=1,kRIGHT=2,kMIDDLE=4,kX=8;
static const size_t kQUEUE=16;
static const UINT kFOLLOW=WM_APP+0x68;
static bool GameInFront(HWND){return focused;}
static bool ClientRect(HWND,RECT&r){r={0,0,820,420};return rectOk;}
static BOOL CursorPos(POINT*p){*p=pointer;return TRUE;}
static BOOL Warp(int x,int y){pointer={x,y};return TRUE;}
static BOOL Post(HWND,UINT,WPARAM,LPARAM){return TRUE;}
static BOOL PostThread(DWORD,UINT,WPARAM,LPARAM){return TRUE;}
static LRESULT Next(HHOOK,int,WPARAM,LPARAM){return 77;}
struct State;static void MouseBack(State&){}
#define GetCursorPos CursorPos
#define SetCursorPos Warp
#define PostMessageW Post
#define PostThreadMessageW PostThread
#define CallNextHookEx Next
#include "camera_cursor.inc"
#undef GetCursorPos
#undef SetCursorPos
#undef PostMessageW
#undef PostThreadMessageW
#undef CallNextHookEx
#ifndef VRV_HAS_HELD_POINTER
static bool HeldPointer(int&,int&,int&,int&){return false;}
#endif
static LRESULT Event(WPARAM kind,LONG x=100,LONG y=100){MSLLHOOKSTRUCT event{};event.pt={x,y};return MouseHook(HC_ACTION,kind,reinterpret_cast<LPARAM>(&event));}
}
static void Check(bool yes,const char *why){++checks;if(!yes){std::fprintf(stderr,"FAIL camera preferences: %s\n",why);std::exit(1);}}
static std::string Saved(){std::ifstream in(root/L"VRV-prefs.txt",std::ios::binary);return std::string(std::istreambuf_iterator<char>(in),{});}
int main(int argc,char **argv){
    Check(argc==2,"isolated fixture directory supplied");root=fs::path(argv[1]);
    using namespace vrv::gameprefs;
    auto&s=Current();s.made=s.restored=true;s.page=6;
    for(int i=0;i<kLINE_COUNT;++i)s.game[i]=kLINES[i].game;
    IFace_Activate(kWINDOW);
    // Click/hold/release: actual host route, no Save on every mouse movement.
    const int row=LineOf("sat.smooth");const auto b=SliderBox(kLINES[row]);
    Click(b.x+3,b.y+4,820,420);
    Check(LiveValue("sat.smooth")==0,"live movement slider press applies its left endpoint");
    Check(menuWrites==0&&!fs::exists(root/L"VRV-prefs.txt"),"drag start does not persist intermediate value");
    Drag(true,b.x+b.w-3,b.y+4,820,420);
    Check(LiveValue("sat.smooth")==200,"held pointer updates live movement amount");
    const int writes=floatWrites;Drag(true,b.x+b.w-3,b.y+4,820,420);
    Check(floatWrites==writes&&menuWrites==0,"unchanged held pointer causes no UI or disk writes");
    Drag(false,0,0,820,420);
    Check(menuWrites==1&&!Saved().empty(),"release saves the final value once");
    Values loaded;Check(Parse(Saved(),loaded)&&ValueOf(loaded,row)==200,"final slider value round-trips through actual profile serializer");
    Drag(false,0,0,820,420);Check(menuWrites==1,"repeated release does not write again");
    const int preset=LineOf("sat.view");Press(s,preset,1);
    Check(LiveValue("sat.pitch")==90&&LiveValue("sat.fov")==60&&LiveValue("sat.height")==400,"Top preset updates the same live/persisted fields");
    const float stamp=LiveValue("sat.viewstamp");Press(s,preset,1);
    Check(LiveValue("sat.viewstamp")!=stamp&&LiveValue("sat.viewcommand")==1,"same preset emits explicit re-apply intent");
    const float resetStamp=LiveValue("sat.viewstamp");s.page=4;Reset(s,-1);
    Check(LiveValue("sat.viewstamp")==resetStamp&&LiveValue("sat.view")==1,"unrelated page Reset never reapplies camera preset");
    s.page=6;
    const int pitch=LineOf("sat.pitch");const auto p=SliderBox(kLINES[pitch]);
    Click(p.x+3,p.y+4,820,420);
    Check(LiveValue("sat.view")==3&&LiveValue("sat.pitch")==0&&LiveValue("sat.fov")==60,"editing angle chooses Own while preserving other view settings");
    const int beforeHide=menuWrites;Hide();
    Check(menuWrites==beforeHide+1&&!Shown(),"closing a panel completes and saves its active gesture");
    Drag(true,p.x+p.w,p.y+4,820,420);Check(LiveValue("sat.pitch")==0,"closed gesture never resumes");
    Show(6);Click(p.x+p.w-3,p.y+4,820,420);const int beforePage=menuWrites;Show(4);
    Check(menuWrites==beforePage+1,"changing pages commits the captured gesture");
    // Cross-field safety is persisted and every live numeric row is captured.
    Show(6);
    for(const auto &l:kLINES)if(HasLiveSlider(l)){
        const auto box=SliderBox(l);Check(SliderLineAt(6,static_cast<float>(box.x+5),static_cast<float>(box.y+5))==LineOf(l.key),"each drawn live slider maps to its own row");
    }
    // Read actual emitted slider rectangles, including their native border.
    const std::string cfg=PanelCfg();
    const std::regex slider("CreateControl\\(\"L([0-9]+)Slider\",\"SLIDER\"\\)\\{[^}]*Position\\(([0-9]+),([0-9]+)\\);Size\\(([0-9]+),([0-9]+)\\);BorderSize\\(([0-9]+)\\)");
    std::vector<vrv::hudtune::Box> sliderBoxes;
    for(auto it=std::sregex_iterator(cfg.begin(),cfg.end(),slider);it!=std::sregex_iterator();++it){
        const auto&m=*it;const int i=std::stoi(m[1]),border=std::stoi(m[6]);
        const vrv::hudtune::Box box{std::stoi(m[2])-border,std::stoi(m[3])-border,std::stoi(m[4])+2*border,std::stoi(m[5])+2*border,0};
        const auto hit=SliderBox(kLINES[i]);
        Check(box.x==hit.x&&box.y==hit.y&&box.w==hit.w&&box.h==hit.h,"actual emitted slider frame matches captured hit rectangle");
        Check(box.x>=0&&box.y>=0&&box.x+box.w<=820&&box.y+box.h<vrv::hudtune::kHELP_Y,"live slider fits above reserved help area");
        sliderBoxes.push_back(box);
    }
    Check(sliderBoxes.size()==12,"every numeric camera row emits exactly one live slider");
    auto apart=[](const vrv::hudtune::Box&a,const vrv::hudtune::Box&b){return a.x+a.w<=b.x||b.x+b.w<=a.x||a.y+a.h<=b.y||b.y+b.h<=a.y;};
    const auto buttons=Buttons(6);
    for(size_t i=0;i<sliderBoxes.size();++i){
        for(const auto&button:buttons)Check(apart(sliderBoxes[i],button),"emitted slider never overlaps a step/reset/tab button");
        for(size_t j=i+1;j<sliderBoxes.size();++j)Check(apart(sliderBoxes[i],sliderBoxes[j]),"emitted sliders never overlap one another");
    }
    s.mine["sat.fov"]=120;s.mine["sat.zoom"]=25;s.mine["sat.minzoom"]=25;s.mine["sat.maxzoom"]=400;
    NormalizeCameraValues(s.mine,"sat.fov");
    Check(LiveValue("sat.zoom")>=86&&LiveValue("sat.minzoom")>=86,"coupled FOV/zoom limits reject an invalid projection");
    // Shell: unchanged marker must still honor reselect, edited pose wins after preset.
    auto shell=[&](){integers[kMENU_SHOWN]=1;integers[kMENU_MADE]=MenuMark();integers[kMENU_VIEW_PICK]=-1;for(int i=0;i<kLINE_COUNT;++i)integers[MenuVar(i)]=integers[MenuWas(i)]=MenuInt(kLINES[i],ValueOf(s.mine,i));};
    shell();integers[kMENU_VIEW_PICK]=2;integers[MenuVar(preset)]=2;
    Check(AdoptMenu(s)>0&&LiveValue("sat.pitch")==45&&LiveValue("sat.yaw")==45,"shell oblique preset adopts all pose fields");
    shell();integers[kMENU_VIEW_PICK]=1;integers[MenuVar(preset)]=1;integers[MenuVar(pitch)]=55;
    Check(AdoptMenu(s)>0&&LiveValue("sat.view")==3&&LiveValue("sat.pitch")==55,"shell slider edited after preset chooses Own and keeps the actual edit");
    shell();integers[kMENU_VIEW_PICK]=1;integers[MenuVar(preset)]=1;
    integers[MenuVar(pitch)]=integers[MenuWas(pitch)]=90;
    integers[MenuVar(LineOf("sat.yaw"))]=integers[MenuWas(LineOf("sat.yaw"))]=0;
    integers[MenuVar(LineOf("sat.fov"))]=80;
    Check(AdoptMenu(s)>0&&LiveValue("sat.view")==3&&LiveValue("sat.pitch")==90&&LiveValue("sat.yaw")==0&&LiveValue("sat.fov")==80,
        "shell FOV edit after Top keeps the preset's other pose fields");
    shell();integers[kMENU_VIEW_PICK]=0;integers[MenuVar(preset)]=0;
    Check(AdoptMenu(s)>0&&LiveValue("sat.view")==0,"explicit shell Game selection wins over retained custom pose");
    // Actual write error must not be shown as saved.
    const auto realRoot=root;root/=L"missing-folder";Show(6);Click(b.x+3,b.y+4,820,420);Drag(false,0,0,820,420);
    Check(strings[kSTATUS_VAR].find("could not be saved")!=std::string::npos,"failed profile write reports live-only value");root=realRoot;
    // Incoming damage uses the real press/reset/adopt paths, not camera variables.
    Show(7);integers["vrv.view.hitflash"]=17;
    const int strength=LineOf("vrv.view.hitflash"),maskSwitch=LineOf("damage.mask"),maskTime=LineOf("damage.duration");
    const int screenBefore=screenSaves;Press(s,strength,4);
    Check(integers["vrv.view.hitflash"]==27&&screenSaves==screenBefore+1&&!s.mine.count("vrv.view.hitflash"),
        "Damage page edits the actual shared integer Screen strength and requests personal persistence");
    Press(s,maskSwitch,0);Check(!damageApplied.mask&&s.mine.at("damage.mask")==0,"mask switch changes the production settings consumer and profile");
    Press(s,maskTime,4);Check(damageApplied.maskTime==16&&s.mine.at("damage.duration")==16,"mask duration is independent and saved");
    Reset(s,maskTime);Check(damageApplied.maskTime==6&&!s.mine.count("damage.duration"),"row reset reapplies mask default and removes only its override");
    shell();integers[MenuVar(strength)]=66;integers[MenuVar(maskSwitch)]=1;
    Check(AdoptMenu(s)>0&&integers["vrv.view.hitflash"]==66&&damageApplied.mask,
        "main-menu Damage settings adopt both the shared Screen value and mask consumer");
    Reset(s,strength);Check(integers["vrv.view.hitflash"]==70&&screenSaves>screenBefore,"shared Screen row resets and persists its actual default");
    Check(!s.mine.count("vrv.view.hitflash"),"Screen values never acquire a second conflicting VRV-prefs owner");
    s.mine.erase("damage.mask");
    {
        using namespace cursor_test;
        auto &cursor=Shared();cursor.game=reinterpret_cast<HWND>(1);cursor.arrow=reinterpret_cast<HWND>(2);cursor.thread=1;
        int x=0,y=0,w=0,h=0;
        cursor.held=kLEFT;Event(WM_LBUTTONUP);
        Check(!HeldPointer(x,y,w,h),"startup-held release never starts a panel drag");
        Event(WM_LBUTTONDOWN,20,30);pointer={40,50};
        Check(HeldPointer(x,y,w,h)&&x==40&&y==50&&w==820&&h==420,"actual owned press tracks current held pointer");
        Check(TakeClick(x,y,w,h)&&x==20&&y==30,"same press retains its original click point");
        pointer={900,-20};Check(HeldPointer(x,y,w,h)&&x==819&&y==0,"held pointer stays within client bounds");
        focused=false;Check(!HeldPointer(x,y,w,h),"focus loss cancels drag");focused=true;
        Check(!HeldPointer(x,y,w,h),"focus return requires a fresh press");
        Event(WM_LBUTTONDOWN);Event(WM_LBUTTONUP);Check(!HeldPointer(x,y,w,h),"LMB release ends drag");
        Event(WM_LBUTTONDOWN);Stop();Check(!HeldPointer(x,y,w,h),"panel Stop ends drag");
        Check(Event(WM_MOUSEWHEEL)==77,"wheel remains native");
    }
    std::printf("PASS: %d production camera preferences/pointer checks\n",checks);
}
