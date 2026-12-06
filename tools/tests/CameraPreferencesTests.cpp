#define NOMINMAX
#include <Windows.h>
#include "GamePrefs.h"
#include "CrosshairSize.h"
#include "DamageDirection.h"
#include "GamePrefsHost.h"
#include "ExperimentalPrefs.h"
#include "IFaceText.h"
#include "PresentationDiskCache.h"
#include <atomic>
#include <mutex>
#include <cmath>
#include <string>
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
namespace vrv {namespace radargrid {
static bool available=true;
struct FixtureRenderer {
    int density=100,calls=0;bool airLine=false,routes=false;
    bool Apply(int value,bool line){++calls;if(!available)return false;density=value;airLine=line;return true;}
    void SetRoutes(bool on){routes=on;}
    int Effective()const{return density;}
};
static FixtureRenderer renderer;
}}
namespace vrv {namespace mapheading {
static bool available=true;
struct FixtureStick {
    int percent=-1,calls=0;bool reach=false;
    void Reach(bool on){reach=on;}
    bool Set(int value){++calls;if(!available)return false;percent=value;return true;}
};
static FixtureStick stick;
}}
static std::map<std::string,int> integers;
static std::map<std::string,float> floats;
static std::map<std::string,std::string> strings;
static std::set<std::string> active;
static std::string Strip(const char *s){return s&&s[0]=='|'?s+1:s?s:"";}
static std::string executedPanel;
static bool executedAsMenu=false;
static std::string activeStream="vrv_radar_preview_fixture";
static bool previewFileGone=false;
static bool DoesFileExist(const char *name){
    if(std::string(name)=="fixture_radar_preview.cfg")return !previewFileGone&&activeStream=="vrv_radar_preview_fixture";
    return true;
}
void IFace_Exec(const char *name){
    executedPanel=DoesFileExist(name)?name:std::string("ABORT ")+name;
    executedAsMenu=false;
}
[[maybe_unused]] static void IFace_ExecScaled(const char *name,bool menu){
    IFace_Exec(name);
    executedAsMenu=menu;
}
static bool ExecRuntimeCfg(const std::string &text){
    if(text.size()+4>4096)return false;
    const std::string key="SetActiveStream(\"";const size_t at=text.rfind(key);
    if(at!=std::string::npos){const size_t from=at+key.size();activeStream=text.substr(from,text.find('"',from)-from);}
    return true;
}
static int IFace_GetInteger(const char *k){return integers[k];}
static void IFace_SetInteger(const char *k,int v){integers[k]=v;}
static float IFace_GetFloat(const char *k){return floats[k];}
static void IFace_SetFloat(const char *k,float v){floats[k]=v;++floatWrites;}
static void IFace_SetString(const char *k,const char *v){strings[k]=v;}
static void IFace_Activate(const char *k){active.insert(Strip(k));}
static void IFace_Deactivate(const char *k){active.erase(Strip(k));}
static bool IFace_IsActive(const char *k){return active.count(Strip(k))!=0;}
#ifdef VRV_HAS_SHARED_RADAR_SWITCH
static bool networkGame=false;
static bool IsNetworkOn(){return networkGame;}
namespace VrvPreferences {
static int experimentalSaves=0;
static bool ExperimentalPrimed(){return true;}
static bool PollExperimental(){++experimentalSaves;return true;}
}
#endif
[[maybe_unused]] static float RuntimeHudScale(){return 1;}
static void VrvLog(const char*,...){}
namespace vrv {namespace video {[[maybe_unused]] static void Open(float){} }}
namespace vrv {namespace crosshair {struct Snapshot {int pack=0,size=4,cursorSize=4,cursorSource=0;Tint reticleTint,cursorTint;}; [[maybe_unused]] static Snapshot CurrentSnapshot(){return {};}}}
namespace vrv {namespace extras {[[maybe_unused]] static void CurrentChoices(int out[kSWITCH_COUNT]){for(int i=0;i<kSWITCH_COUNT;++i)out[i]=0;} [[maybe_unused]] static void SyncRaceOverrides(){}}}
namespace vrv {namespace hitmarker {static void Preview(Kind){}static void EditorOpen(){}} namespace announcer {static void Open(){}} namespace killfeed {static void Open(){}} namespace fonttool {[[maybe_unused]] static void Open(){}[[maybe_unused]] static const char* OwnFont(){return "TINY";}[[maybe_unused]] static std::string RaceFontSummary(int,bool){return "Global";}[[maybe_unused]] static bool CopyCurrentFontsToRace(int){return false;}[[maybe_unused]] static void ApplyRaceFonts(int,bool){}}}
namespace vrv {namespace gameprefs {
struct State;
static fs::path ProfileFile(const wchar_t *name){return root/name;}
static void ApplyDamage(const State&);static void SaveScreen(){++screenSaves;}
static void ApplyTeams(const State&){}static void ApplyWave(const State&){}static void ApplyViewRamp(State&){}static void ApplyHitmarkers(const State&){}
static void WriteMenu(const State&){++menuWrites;}
static void WriteColours(State&){}static void Remake(State&){}static bool WriteStartup(const State&){return true;}
static void ApplyRadarColours(State&,bool);
static bool ApplyGridDensity(State&);
static void ApplyRaceProfiles(State&);
static void ShowRacePreviewText(State&);
static void SetStatus(const std::string&);
static void ShowChildren(const State&){}
struct RadarPreview {std::string stream="vrv_radar_preview_fixture",panel="fixture_radar_preview.cfg",lines,sprite,signature;};
static RadarPreview &RadarPreviewState(){static RadarPreview preview;return preview;}
static void MakeRadarPreview(const State&){}
static void Pick(State&);static void Lit(const State&){}
#include "camera_prefs_state.inc"
static void ApplyDamage(const State&s){damageApplied=vrv::damagedirection::SettingsFromValues(s.mine);}
#include "camera_prefs_store.inc"
static std::string ReadAll(const fs::path &path);
static std::string Resource(const char *name){return ReadAll(root/L"resources"/name);}
static DWORD RadarModulePath(HMODULE,wchar_t *buffer,DWORD count){
    const auto path=(root/L"battlezone2.exe").wstring();
    if(path.size()>=count)return 0;wcscpy_s(buffer,count,path.c_str());return static_cast<DWORD>(path.size());
}
#define GetModuleFileNameW RadarModulePath
#include "camera_radar.inc"
#undef GetModuleFileNameW
#include "camera_radar_grid.inc"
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
static bool GameInFront(HWND){return focused;}
static bool ClientRect(HWND,RECT&r){r={0,0,820,420};return rectOk;}
static BOOL CursorPos(POINT*p){*p=pointer;return TRUE;}
static BOOL Warp(int x,int y){pointer={x,y};return TRUE;}
static BOOL PostThread(DWORD,UINT,WPARAM,LPARAM){return TRUE;}
static LRESULT Next(HHOOK,int,WPARAM,LPARAM){return 77;}
struct State;static void MouseBack(State&){}
static void PaintOff(){}
#define GetCursorPos CursorPos
#define SetCursorPos Warp
#define PostThreadMessageW PostThread
#define CallNextHookEx Next
#include "camera_cursor.inc"
#undef GetCursorPos
#undef SetCursorPos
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
    auto&s=Current();s.restored=true;s.page=6;
    for(int i=0;i<kLINE_COUNT;++i)s.game[i]=kLINES[i].game;
    Check(Show(6),"open the preferences panel through the host");
#ifdef VRV_HAS_SCALED_PREFS_PANEL
    Check(!executedAsMenu,"preferences panel uses HUD scale while playing (Ctrl+.)");
#endif
    // Model the centre of a 1708x960 client at 2x menu scale when menuScaled,
    // or direct HUD coordinates (820x420) while playing.
    const auto clickPanel=[](int x,int y){
        if(executedAsMenu)Click(34+2*x,78+2*y,1708,960);
        else Click(x,y,820,420);
    };
    const auto dragPanel=[](bool held,int x,int y){
        if(executedAsMenu)Drag(held,34+2*x,78+2*y,1708,960);
        else Drag(held,x,y,820,420);
    };
    // Click/hold/release: actual host route, no Save on every mouse movement.
    const int row=LineOf("sat.smooth");const auto b=SliderBox(kLINES[row]);
    clickPanel(b.x+3,b.y+4);
    Check(LiveValue("sat.smooth")==0,"live movement slider press applies its left endpoint");
    Check(menuWrites==0&&!fs::exists(root/L"VRV-prefs.txt"),"drag start does not persist intermediate value");
    dragPanel(true,b.x+b.w-3,b.y+4);
    Check(LiveValue("sat.smooth")==200,"held pointer updates live movement amount");
    const int writes=floatWrites;dragPanel(true,b.x+b.w-3,b.y+4);
    Check(floatWrites==writes&&menuWrites==0,"unchanged held pointer causes no UI or disk writes");
    dragPanel(false,0,0);
    Check(menuWrites==1&&!Saved().empty(),"release saves the final value once");
    Values loaded;Check(Parse(Saved(),loaded)&&ValueOf(loaded,row)==200,"final slider value round-trips through actual profile serializer");
    dragPanel(false,0,0);Check(menuWrites==1,"repeated release does not write again");
    const int preset=LineOf("sat.view");Press(s,preset,1);
    Check(LiveValue("sat.pitch")==90&&LiveValue("sat.fov")==60&&LiveValue("sat.height")==400,"Top preset updates the same live/persisted fields");
    const float stamp=LiveValue("sat.viewstamp");Press(s,preset,1);
    Check(LiveValue("sat.viewstamp")!=stamp&&LiveValue("sat.viewcommand")==1,"same preset emits explicit re-apply intent");
    const float resetStamp=LiveValue("sat.viewstamp");s.page=4;Reset(s,-1);
    Check(LiveValue("sat.viewstamp")==resetStamp&&LiveValue("sat.view")==1,"unrelated page Reset never reapplies camera preset");
    s.page=6;
    const int pitch=LineOf("sat.pitch");const auto p=SliderBox(kLINES[pitch]);
    clickPanel(p.x+3,p.y+4);
    Check(LiveValue("sat.view")==3&&LiveValue("sat.pitch")==0&&LiveValue("sat.fov")==60,"editing angle chooses Own while preserving other view settings");
    const int beforeHide=menuWrites;Hide();
    Check(menuWrites==beforeHide+1&&!Shown(),"closing a panel completes and saves its active gesture");
    dragPanel(true,p.x+p.w,p.y+4);Check(LiveValue("sat.pitch")==0,"closed gesture never resumes");
    Show(6);clickPanel(p.x+p.w-3,p.y+4);const int beforePage=menuWrites;Show(4);
    Check(menuWrites==beforePage+1,"changing pages commits the captured gesture");
#ifdef VRV_HAS_SCALED_PREFS_PANEL
    ShowScaled(16,true);
    Check(executedAsMenu,"preferences panel uses the menu canvas when opened from Escape");
    const int tadLine=LineOf("avionics.tadstyle");
    const auto radarButtons=Buttons(16);
    const auto full=std::find_if(radarButtons.begin(),radarButtons.end(),
        [tadLine](const auto& button){return button.code==Code(tadLine,1);});
    Check(full!=radarButtons.end(),"Tactical Radar has a Full contact list button");
    const int beforeRadarClick=floatWrites;
    clickPanel(full->x+full->w/2,full->y+full->h/2);
    Check(LiveValue("avionics.tadstyle")==1&&floatWrites==beforeRadarClick,
          "Tactical Radar Full button uses menu coordinates and updates the local preference");
#endif
    // Cross-field safety is persisted and every live numeric row is captured.
    Show(6);
#ifdef VRV_HAS_SCALED_PREFS_PANEL
    Check(!executedAsMenu,"returning to play remounts the preferences panel at HUD scale");
#endif
    for(const auto &l:kLINES)if(HasLiveSlider(l)){
        const auto box=SliderBox(l);Check(SliderLineAt(l.page,static_cast<float>(box.x+5),static_cast<float>(box.y+5))==LineOf(l.key),"each drawn live slider maps to its own row");
    }
    // Read actual emitted slider rectangles, including their native border.
    const std::string cfg=PanelCfg();
    const std::regex slider("CreateControl\\(\"L([0-9]+)Slider\",\"SLIDER\"\\)\\{[^}]*Position\\(([0-9]+),([0-9]+)\\);Size\\(([0-9]+),([0-9]+)\\);BorderSize\\(([0-9]+)\\)");
    std::vector<vrv::hudtune::Box> sliderBoxes;
    for(auto it=std::sregex_iterator(cfg.begin(),cfg.end(),slider);it!=std::sregex_iterator();++it){
        const auto&m=*it;const int i=std::stoi(m[1]),border=std::stoi(m[6]);
        const vrv::hudtune::Box box{std::stoi(m[2])-border,std::stoi(m[3])-border,std::stoi(m[4])+2*border,std::stoi(m[5])+2*border,kLINES[i].page};
        const auto hit=SliderBox(kLINES[i]);
        Check(box.x==hit.x&&box.y==hit.y&&box.w==hit.w&&box.h==hit.h,"actual emitted slider frame matches captured hit rectangle");
        Check(box.x>=0&&box.y>=0&&box.x+box.w<=820&&box.y+box.h<vrv::hudtune::kHELP_Y,"live slider fits above reserved help area");
        sliderBoxes.push_back(box);
    }
    Check(sliderBoxes.size()==53,"camera, radar and combat visual rows emit exactly one live slider each");
    Show(9);const int bobble=LineOf("third.f2.bobble"),range3=LineOf("third.f3.distance");
    Press(s,bobble,1);
    const int laser=LineOf("third.f3.laser"),single=LineOf("third.f2.single"),pitch3=LineOf("third.f3.pitch");
    Press(s,laser,1);Press(s,single,0);Press(s,pitch3,4);
    Check(vrv::thirdperson::views[1].laser==1 && !vrv::thirdperson::views[0].laser && !vrv::thirdperson::views[0].single &&
        vrv::thirdperson::views[1].single==1 && vrv::thirdperson::views[1].pitch==40 && vrv::thirdperson::views[0].pitch==30,
        "actual UI applies laser beam, one reticle and rigid pitch share to its own view only");
    Reset(s,laser);Reset(s,single);Reset(s,pitch3);
    Check(!vrv::thirdperson::views[1].laser && vrv::thirdperson::views[0].single==1 && vrv::thirdperson::views[1].pitch==30,"T-811 rows reset to their defaults");
    const int size2=LineOf("third.f2.size");const auto sizeSlider=SliderBox(kLINES[size2]);
    clickPanel(sizeSlider.x+sizeSlider.w-3,sizeSlider.y+4);dragPanel(false,0,0);
    Check(vrv::thirdperson::views[0].size==400 && vrv::thirdperson::views[1].size==100,"ring size slider drags live for its own view");
    Reset(s,size2);
    Check(vrv::thirdperson::views[0].bobble==1 && vrv::thirdperson::views[1].bobble==0,"actual UI edits camera bobble independently per third-person view");
    const int yUnlock=LineOf("third.f2.yunlock"),rigid=LineOf("third.f3.rigid");
    Press(s,yUnlock,1);Press(s,rigid,1);
    Check(vrv::thirdperson::views[0].yUnlock==1 && !vrv::thirdperson::views[1].yUnlock &&
        !vrv::thirdperson::views[0].rigid && vrv::thirdperson::views[1].rigid==1,
        "actual UI applies vertical aim and rigid camera independently to each view");
    const auto thirdSlider=SliderBox(kLINES[range3]);clickPanel(thirdSlider.x+thirdSlider.w-3,thirdSlider.y+4);
    dragPanel(false,0,0);
    Check(vrv::thirdperson::views[1].distance==1000 && vrv::thirdperson::views[0].distance==150,"third-person range drag applies live without changing the other view");
    Values thirdSaved;Check(Parse(Saved(),thirdSaved),"third-person settings serialize successfully");
    vrv::thirdperson::SetValues({});vrv::thirdperson::SetValues(thirdSaved);
    Check(vrv::thirdperson::views[0].bobble==1 && vrv::thirdperson::views[1].distance==1000,"saved third-person choices survive a fresh settings load");
    Check(vrv::thirdperson::views[0].yUnlock==1 && !vrv::thirdperson::views[1].yUnlock &&
        !vrv::thirdperson::views[0].rigid && vrv::thirdperson::views[1].rigid==1,
        "both independent camera switches survive actual profile serialization and reload");
    Reset(s,yUnlock);
    Check(!vrv::thirdperson::views[0].yUnlock && vrv::thirdperson::views[1].rigid==1 && !s.mine.count("third.f2.yunlock"),
        "row reset restores only its default-off vertical aim switch");
    Reset(s,rigid);
    Check(!vrv::thirdperson::views[1].rigid && !s.mine.count("third.f3.rigid"),"rigid camera row reset restores its own native default");
    Show(13);const int redRow=LineOf("holes.bloodr"),colorRow=LineOf("holes.bloodteam"),alphaRow=LineOf("holes.bloodalpha"),lifeRow=LineOf("holes.bloodlife"),fadeRow=LineOf("holes.bloodfade"),rangeRow=LineOf("holes.bloodrange");
    const auto redBox=SliderBox(kLINES[redRow]),alphaBox=SliderBox(kLINES[alphaRow]),lifeBox=SliderBox(kLINES[lifeRow]),fadeBox=SliderBox(kLINES[fadeRow]),rangeBox=SliderBox(kLINES[rangeRow]);
    const int beforeBlood=menuWrites;
    Check(LiveValue("holes.bloodteam")==2 && LiveValue("holes.bloodalpha")==80 && LiveValue("holes.bloodlife")==600 && LiveValue("holes.bloodfade")==600 && LiveValue("holes.bloodrange")==600,"Blood colour defaults to Race, Opacity to 80%, and Lifetime/Fade/Range to 600");
    clickPanel(redBox.x+redBox.w-3,redBox.y+4);
    Check(LiveValue("holes.bloodr")==255 && LiveValue("holes.bloodteam")==0 && menuWrites==beforeBlood,"Blood page RGB slider drags live and switches Blood colour to Custom before release");
    dragPanel(false,0,0);
    Check(menuWrites==beforeBlood+1,"releasing Blood page live slider saves once");
    clickPanel(alphaBox.x+3,alphaBox.y+4);dragPanel(false,0,0);
    Check(LiveValue("holes.bloodalpha")==0,"Blood opacity slider updates live and saves");
    clickPanel(lifeBox.x+lifeBox.w-3,lifeBox.y+4);dragPanel(false,0,0);
    clickPanel(fadeBox.x+3,fadeBox.y+4);dragPanel(false,0,0);
    clickPanel(rangeBox.x+rangeBox.w-3,rangeBox.y+4);dragPanel(false,0,0);
    Check(LiveValue("holes.bloodlife")==3600 && LiveValue("holes.bloodfade")==0 && LiveValue("holes.bloodrange")==2000,"Blood Lifetime/Fade/Range sliders update live and save");
    Reset(s,redRow);Reset(s,colorRow);Reset(s,alphaRow);Reset(s,lifeRow);Reset(s,fadeRow);Reset(s,rangeRow);
    Check(LiveValue("holes.bloodr")==80 && LiveValue("holes.bloodteam")==2 && LiveValue("holes.bloodalpha")==80 &&
        LiveValue("holes.bloodlife")==600 && LiveValue("holes.bloodfade")==600 && LiveValue("holes.bloodrange")==600 &&
        LiveValue("holes.bloodcd")==5 && LiveValue("holes.bloodref")==200 &&
        LiveValue("holes.bloodminalpha")==8 && LiveValue("holes.bloodminsize")==35,
        "Blood page row resets restore defaults including 5s cooldown, 200 HP ref and 8%/35% damage floors");
    const int cdRow=LineOf("holes.bloodcd"),refRow=LineOf("holes.bloodref"),minAlphaRow=LineOf("holes.bloodminalpha"),minSizeRow=LineOf("holes.bloodminsize");
    const auto cdBox=SliderBox(kLINES[cdRow]),refBox=SliderBox(kLINES[refRow]),minAlphaBox=SliderBox(kLINES[minAlphaRow]),minSizeBox=SliderBox(kLINES[minSizeRow]);
    clickPanel(cdBox.x+cdBox.w-3,cdBox.y+4);dragPanel(false,0,0);
    clickPanel(refBox.x+refBox.w-3,refBox.y+4);dragPanel(false,0,0);
    clickPanel(minAlphaBox.x+minAlphaBox.w-3,minAlphaBox.y+4);dragPanel(false,0,0);
    clickPanel(minSizeBox.x+minSizeBox.w-3,minSizeBox.y+4);dragPanel(false,0,0);
    Check(LiveValue("holes.bloodcd")==120 && LiveValue("holes.bloodref")==2000 && LiveValue("holes.bloodminalpha")==100 && LiveValue("holes.bloodminsize")==100,
        "Blood cooldown, Full dmg HP and Min dmg opac/size sliders update live and save");
    Reset(s,cdRow);Reset(s,refRow);Reset(s,minAlphaRow);Reset(s,minSizeRow);
    Check(kLINES[cdRow].set==SET_DECIMAL && Shown(kLINES[cdRow],5.f)=="5.0",
        "Blood cooldown uses a decimal-seconds row and prints one decimal place");
    Press(s,cdRow,2); // +0.1 s
    Check(std::fabs(LiveValue("holes.bloodcd")-5.1f)<.001f,"Blood cooldown button adds a tenth of a second");
    Reset(s,cdRow);
    auto apart=[](const vrv::hudtune::Box&a,const vrv::hudtune::Box&b){return a.x+a.w<=b.x||b.x+b.w<=a.x||a.y+a.h<=b.y||b.y+b.h<=a.y;};
    for(int checkPage:{13,14,15}){
        Show(checkPage);
        const auto buttons=Buttons(checkPage);
        for(size_t i=0;i<sliderBoxes.size();++i)if(sliderBoxes[i].code==checkPage){
            for(const auto&button:buttons)Check(apart(sliderBoxes[i],button),"Blood/Pilots/Spray slider never overlaps a button");
            for(size_t j=i+1;j<sliderBoxes.size();++j)if(sliderBoxes[j].code==checkPage)Check(apart(sliderBoxes[i],sliderBoxes[j]),"Blood/Pilots/Spray sliders never overlap one another");
        }
    }
    Show(14);const int pRed=LineOf("holes.pilotr"),pColor=LineOf("holes.pilotteam"),pAlpha=LineOf("holes.pilotalpha");
    const auto pRedBox=SliderBox(kLINES[pRed]),pAlphaBox=SliderBox(kLINES[pAlpha]);
    Check(LiveValue("holes.pilotteam")==2 && LiveValue("holes.pilotalpha")==80,"Pilots colour defaults to Race and Opacity to 80%");
    clickPanel(pRedBox.x+pRedBox.w-3,pRedBox.y+4);
    Check(LiveValue("holes.pilotr")==255 && LiveValue("holes.pilotteam")==0,"Pilots RGB slider switches Pilot colour to Custom without altering Blood colour");
    dragPanel(false,0,0);
    clickPanel(pAlphaBox.x+pAlphaBox.w-3,pAlphaBox.y+4);dragPanel(false,0,0);
    Check(LiveValue("holes.pilotalpha")==100 && LiveValue("holes.bloodteam")==2,"Pilots opacity slider and colour remain independent of hit blood");
    Reset(s,pRed);Reset(s,pColor);Reset(s,pAlpha);
    Check(LiveValue("holes.pilotr")==80 && LiveValue("holes.pilotteam")==2 && LiveValue("holes.pilotalpha")==80,"Pilots row resets restore defaults");
    Show(6);
    for(size_t i=0;i<sliderBoxes.size();++i){
        const auto buttons=Buttons(sliderBoxes[i].code);
        for(const auto&button:buttons)Check(apart(sliderBoxes[i],button),"emitted slider never overlaps a step/reset/tab button");
        for(size_t j=i+1;j<sliderBoxes.size();++j)if(sliderBoxes[i].code==sliderBoxes[j].code)Check(apart(sliderBoxes[i],sliderBoxes[j]),"emitted sliders never overlap one another");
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
    const auto realRoot=root;root/=L"missing-folder";Show(6);clickPanel(b.x+3,b.y+4);dragPanel(false,0,0);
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
    const int aimSwitch=LineOf("damage.aim"),aimRadius=LineOf("damage.aimradius"),aimAlpha=LineOf("damage.aimalpha");
    Press(s,aimSwitch,0);Check(!damageApplied.aim&&damageApplied.icons&&!damageApplied.mask,
        "aim switch leaves both screen-edge switches unchanged");
    Press(s,aimRadius,4);Check(damageApplied.aimRadius==58&&s.mine.at("damage.aimradius")==58,
        "aim geometry changes the live production consumer and saved value");
    Press(s,aimAlpha,2);Check(damageApplied.aimAlpha==79&&damageApplied.maskStrength==30,
        "aim opacity is independent from the mask strength");
    Reset(s,aimRadius);Check(damageApplied.aimRadius==48&&!s.mine.count("damage.aimradius"),
        "aim row reset removes only its own override");
    shell();integers[MenuVar(strength)]=66;integers[MenuVar(maskSwitch)]=1;
    Check(AdoptMenu(s)>0&&integers["vrv.view.hitflash"]==66&&damageApplied.mask,
        "main-menu Damage settings adopt both the shared Screen value and mask consumer");
    shell();integers[MenuVar(aimSwitch)]=1;integers[MenuVar(aimRadius)]=91;integers[MenuVar(aimAlpha)]=53;
    Check(AdoptMenu(s)>0&&damageApplied.aim&&damageApplied.aimRadius==91&&damageApplied.aimAlpha==53,
        "main-menu aim settings adopt into the same live and saved production consumer");
    Reset(s,strength);Check(integers["vrv.view.hitflash"]==70&&screenSaves>screenBefore,"shared Screen row resets and persists its actual default");
    Check(!s.mine.count("vrv.view.hitflash"),"Screen values never acquire a second conflicting VRV-prefs owner");
    s.mine.erase("damage.mask");
#ifdef VRV_HAS_SHARED_RADAR_SWITCH
    // Both settings surfaces read and change the same live native switch.
    const int master=LineOf(vrv::experimental::kRADAR_PREF);
    const char* const playRadar=vrv::experimental::kRADAR_VAR;
    IFace_SetInteger(playRadar,1);
    Check(LiveValue(vrv::experimental::kRADAR_PREF)==1,"Play enables the Tactical Radar panel's actual live value");
    Press(s,master,0);
    Check(!IFace_GetInteger(playRadar)&&!LiveValue(vrv::experimental::kRADAR_PREF)&&VrvPreferences::experimentalSaves==1,
        "Tactical Radar Off disables the Play switch and requests a profile save");
    Press(s,master,1);
    Check(IFace_GetInteger(playRadar)==1&&!s.mine.count(vrv::experimental::kRADAR_PREF)&&LiveValue("avionics.cms")==0,
        "master enable keeps one preference owner and leaves ECM off");
    Reset(s,master);
    Check(!IFace_GetInteger(playRadar)&&!LiveValue(vrv::experimental::kRADAR_PREF),"master reset turns both surfaces off");
    networkGame=true;
    Check(!UsesExperimentalRadar(kLINES[master]),"the experimental Play switch is never read in network games");
    networkGame=false;
#endif
    // Actual radar adapter: its files and live native variables, independent
    // from the camera, HUD palette, reticle and cursor preferences.
    s.mine.clear();s.page=8;s.radarError.clear();
    s.made=false;
    Check(Show(8)&&executedPanel=="fixture_radar_preview.cfg","native panel executes its indexed CFG without exceeding the 4096-byte runtime mount limit");
    // T-653: a layer mounted later (Killfeed) is the active stream; the panel
    // is made again from the preview's own stream, never an Exec of a file
    // the game cannot find (abort, "Internal exception").
    activeStream="vrv_killfeed1";s.made=false;executedPanel.clear();
    Check(Show(8)&&executedPanel=="fixture_radar_preview.cfg"&&activeStream=="vrv_radar_preview_fixture",
        "a later stream does not hide the radar preview's panel from Exec");
    previewFileGone=true;activeStream="vrv_killfeed1";s.made=false;executedPanel.clear();
    Check(Show(8)&&executedPanel==kPANEL_FILE&&RadarPreviewState().signature.empty(),
        "a preview whose files are gone falls back to the plain panel and is made again");
    previewFileGone=false;
    using vrv::crosshair::Picture;
    Picture art;art.w=2;art.h=2;art.srgb=true;
    art.rgba={255,0,0,255, 64,0,0,255, 0,0,255,0, 128,128,128,100};
    const std::string original=vrv::crosshair::PictureDds(art);
    fs::create_directories(root/L"resources");
    fs::create_directories(root/L"bz2r_res"/L"baked"/L"HUD");
    WriteAll(root/L"bz2r_res"/L"baked"/L"HUD"/L"ihrad00.dds",original);
    for(int i=1;i<vrv::hudtune::kSTYLE_COUNT;++i)WriteAll(root/L"resources"/vrv::hudtune::kSTYLES[i].rim,original);
    Check(Act(s,52004)==8,"HUD colours link opens the radar settings page");
    const int lineMode=LineOf("radar.lines.mode"),spriteMode=LineOf("radar.sprite.mode");
    Press(s,lineMode,2);s.mine["radar.lines.hue"]=120;ApplyRadarColours(s,true);
    Check(integers[vrv::hudtune::kSTYLE_COLOURS[0]]==0&&integers[vrv::hudtune::kSTYLE_COLOURS[1]]==255&&
        integers[vrv::hudtune::kSTYLE_COLOURS[2]]==0,"line Colorize applies the selected full-brightness green through native integer variables");
    const auto radarFile=root/L"addon"/vrv::hudtune::kRIM_FOLDER/vrv::hudtune::kRIM_FILE;
    Check(!fs::exists(radarFile),"editing lines alone creates no sprite override");
    Press(s,spriteMode,2);s.mine["radar.sprite.hue"]=120;ApplyRadarColours(s,true);
    Picture projected;Check(vrv::crosshair::DecodeDds(ReadAll(radarFile),projected),"native sprite adapter writes a decodable DDS");
    Check(projected.rgba[0]==0&&projected.rgba[1]==255&&projected.rgba[4]==0&&projected.rgba[5]==64,
        "full sprite colorization includes both bright rim and dark background texels without flattening their light");
    for(size_t at=3;at<art.rgba.size();at+=4)Check(projected.rgba[at]==art.rgba[at],"sprite recolouring preserves each alpha byte");
    Check(ReadAll(root/L"bz2r_res"/L"baked"/L"HUD"/L"ihrad00.dds")==original,"source sprite stays unchanged");
    const auto first=ReadAll(radarFile);ApplyRadarColours(s,true);
    Check(ReadAll(radarFile)==first,"repeated application never compounds the sprite tint");
    const int densityLine=LineOf("radar.grid.density");
    Press(s,densityLine,1);
    Check(vrv::radargrid::renderer.density==200&&s.mine.at("radar.grid.density")==200,"the density row's + steps one stop and reaches the production native adapter and saved settings");
    Press(s,densityLine,1);
    Check(vrv::radargrid::renderer.density==400&&s.mine.at("radar.grid.density")==400,"+ walks the stops to the densest grid");
    Press(s,densityLine,0);
    Check(s.mine.at("radar.grid.density")==200&&vrv::RadarDensityStop(137)==100,"a stop button walks back one step, and a percent between stops settles on the nearer one");
    Check(ReadAll(radarFile)==first&&integers[vrv::hudtune::kSTYLE_COLOURS[1]]==255,"grid changes leave sprite override and live line colour untouched");
    Reset(s,densityLine);
    Check(vrv::radargrid::renderer.density==100&&!s.mine.count("radar.grid.density"),"grid row reset restores Standard and removes only its own override");
    Check(ValueOf(s.mine,lineMode)==2&&ReadAll(radarFile)==first,"resetting grid density preserves both independent colour layers");
    vrv::radargrid::available=false;Press(s,densityLine,0);
    Check(strings[kSTATUS_VAR].find("unavailable")!=std::string::npos&&vrv::radargrid::renderer.density==100,"unsupported native renderer cannot report a successful density change");
    vrv::radargrid::available=true;Reset(s,densityLine);
    const int airLine=LineOf("radar.air.line");
    Check(vrv::radargrid::renderer.airLine,"the airborne line is on by default and reaches the native adapter");
    Press(s,airLine,0);
    Check(!vrv::radargrid::renderer.airLine&&s.mine.at("radar.air.line")==0&&vrv::radargrid::renderer.density==100,"its switch turns only the line off and is saved");
    Check(ReadAll(radarFile)==first&&integers[vrv::hudtune::kSTYLE_COLOURS[1]]==255,"the line's switch leaves the sprite override and line colour untouched");
    Reset(s,airLine);
    Check(vrv::radargrid::renderer.airLine&&!s.mine.count("radar.air.line"),"its reset restores the line and removes only its own override");
    // T-837: the map radar's heading stick, a share of the radar's width.
    const int stickLine=LineOf("radar.map.stick");
    Check(stickLine>=0&&vrv::mapheading::stick.percent==15&&!vrv::mapheading::stick.reach,"the map stick reaches the native patch at its default 15%, radar reach off (T-845)");
    Press(s,stickLine,3);
    Check(vrv::mapheading::stick.percent==static_cast<int>(ValueOf(s.mine,stickLine))&&s.mine.count("radar.map.stick")&&vrv::mapheading::stick.percent!=15,
        "a pressed map stick is saved and reaches the patch");
    Check(strings[kSTATUS_VAR].find("Map stick saved")!=std::string::npos,"its status names the map stick, not the grid");
    Check(vrv::radargrid::renderer.airLine&&vrv::radargrid::renderer.density==100,"the stick leaves the grid and the airborne line alone");
    vrv::mapheading::available=false;Press(s,stickLine,3);
    Check(strings[kSTATUS_VAR].find("unavailable")!=std::string::npos,"a game build without the stick's code says so");
    vrv::mapheading::available=true;Reset(s,stickLine);
    Check(vrv::mapheading::stick.percent==15&&!s.mine.count("radar.map.stick"),"its reset gives the default stick back");
    // T-847: Stick = radar, the tip at the player's radar range.
    const int reachLine=LineOf("radar.map.reach");
    Check(reachLine>=0&&kLINES[reachLine].page==kLINES[stickLine].page&&kLINES[reachLine].column==kLINES[stickLine].column&&kLINES[reachLine].row==kLINES[stickLine].row+1,
        "Stick = radar sits right under Map stick %");
    Press(s,reachLine,1);
    Check(vrv::mapheading::stick.reach&&s.mine.at("radar.map.reach")==1&&vrv::mapheading::stick.percent==15,"a pressed Stick = radar is saved and reaches the patch, the share stays");
    Check(strings[kSTATUS_VAR].find("Stick = radar saved")!=std::string::npos,"its status names the switch");
    Press(s,stickLine,3);
    Check(strings[kSTATUS_VAR].find("range is unknown")!=std::string::npos&&vrv::mapheading::stick.reach,"Map stick % under the switch says when the share still shows");
    Reset(s,stickLine);
    Check(vrv::radargrid::renderer.airLine&&vrv::radargrid::renderer.density==100,"the switch leaves the grid and the airborne line alone");
    Reset(s,reachLine);
    Check(!vrv::mapheading::stick.reach&&!s.mine.count("radar.map.reach")&&vrv::mapheading::stick.percent==15,"its reset turns the radar reach off and keeps the share");
    Values radarSaved;Check(Parse(Saved(),radarSaved)&&radarSaved.count("radar.lines.mode")&&radarSaved.count("radar.sprite.mode"),"both layer settings persist through the production serializer");
    Check(Pressed(kLINES[LineOf("radar.lines.hue")],359,3)==0&&Pressed(kLINES[LineOf("radar.lines.hue")],0,2)==359,"radar hue wraps in both directions");
    Reset(s,spriteMode);Check(ReadAll(radarFile).empty(),"sprite reset removes its owned default override");
    Check(ValueOf(s.mine,lineMode)==2&&integers[vrv::hudtune::kSTYLE_COLOURS[1]]==255,"resetting the sprite mode leaves the live line colour unchanged");
    s.mine.clear();const std::string legacy="VRV-crosshair 1\nstock\nradar 2 200 80 60\n";
    WriteAll(root/L"VRV-crosshair.txt",legacy);AdoptLegacyRadar(s);
    Check(RadarStyle(s.mine,false)==1&&RadarTint(s.mine,false)==vrv::crosshair::MakeTint(2,200,80,60),"old crosshair radar colour migrates over its original grey base");
    Check(!OwnsRadar(s.mine,true)&&ReadAll(root/L"VRV-crosshair.txt")==legacy,"migration changes neither sprite nor reticle/cursor file");
    s.mine["radar.lines.hue"]=10;AdoptLegacyRadar(s);Check(s.mine.at("radar.lines.hue")==10,"legacy migration cannot overwrite an edited radar setting");
    s.mine["radar.sprite.style"]=1;fs::remove(root/L"resources"/vrv::hudtune::kSTYLES[1].rim);ApplyRadarColours(s,true);
    Check(!s.radarError.empty(),"missing original art gives a visible error instead of saved-success evidence");
    {
        using namespace cursor_test;
        auto &cursor=Shared();cursor.game=reinterpret_cast<HWND>(1);cursor.thread=1;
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
