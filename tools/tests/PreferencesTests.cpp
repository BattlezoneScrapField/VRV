#include <map>
#include <string>
#include <vector>
#include <cstring>
#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <set>
#define private public
#include "UnitOrders.h"
#include "EditorLoad.h"
#include "EngineCheats.h" // T-837: the cheats' state; this program is not the game, so it reads -1
#include "HoverAces.h"
#include "NativeHover.h"
#undef private
#include "ControllerFixtureInit.h"
#include "VrvPreferences.h"
#include "EngineCommandInput.h"
#include "EngineBuildProgressUi.h"
#include "NativeOrderStream.h"
// T-1066: the escape watchdog arms the presentation guard and names the native
// turn in its Frame: line. This program is not the game -- there is no engine
// image and no turn counter -- so the guard is the real one and the turn is -1.
#include "FrameGuard.h"
#include "FrameAttribution.h"
namespace vrv { namespace physics { inline int NativeJetTurn(unsigned char*) { return -1; } } }
static std::map<std::string,int> menu;
static std::wstring output;
static std::vector<unsigned char> bytes;
static size_t cursor;
static bool network;
static bool server;
static int players=2;
static int checks,failures,tacticalPolls,panelKeyCalls,panelRefreshes;
static int commandRegistrations;
// The byte-buffer fixture has no engine object registry. Physics/native
// snapshot behavior is executed separately by EnginePhysicsTests.
void UnitOrders::UpdateNativeJetSave(int) {}
int GetCurWorld() { return 0; }
#ifndef Get_GOClass
constexpr int Get_GOClass = 0;
#endif
bool GetAllGameObjectHandles(size_t &count, Handle *handles);
#include "WorldObjectIndex.h"
bool IsAround(Handle);
bool IsAlive2(Handle);
int GetTeamNum(Handle);
bool IsPowered(Handle);
bool GetObjInfo(Handle, int, char*);

#include "ComBunkerToggle.h"

static bool friendlyPoweredTerminal=false;
inline bool GetAllGameObjectHandles(size_t &count, Handle *handles) { count = friendlyPoweredTerminal?1:0; if(count&&handles)handles[0]=901; return true; }
inline bool IsAround(Handle h) { return friendlyPoweredTerminal&&h==901; }
inline bool IsAlive2(Handle h) { return IsAround(h); }
inline int GetTeamNum(Handle h) { return IsAround(h)?1:0; }
inline bool IsPowered(Handle h) { return IsAround(h); }
inline bool IsPlayer(Handle) { return false; }
static std::string ConstructorScoutFor(Handle) { return {}; }
static bool ConstructorScoutListed(Handle) { return false; }
inline bool GetObjInfo(Handle h, int, char *out) { if(!IsAround(h))return false;strcpy_s(out,64,"CLASS_COMMBUNKER");return true; }
// The panel's slot-4 satellite row asks the field-entry rule; this fixture
// exercises preferences, not the satellite, so the row stays out.
inline bool CanEnterSatelliteFromField() { return false; }

namespace vrv {
namespace doublestats {
    inline void NotePostLoad(int,int) {}
// Percentages, 100 = unchanged (DoubleStats.h).
inline int hp = 100, ammo = 100;
inline int HpPercent() { return hp; }
inline int AmmoPercent() { return ammo; }
}
namespace aijet {inline bool localEnabled=true;static std::vector<Saved> captured;inline std::vector<Saved> Capture(){return captured;} inline void ClearScanCache() {} }
namespace gameprefs { inline float LiveValue(const char*) { return 0.0f; } }
namespace satfog {
static int updates=0;
inline void Begin() {}
inline void Update() { ++updates; }
inline void Release() {}
}
namespace satrts {
static SelectionController s_stubGroups;
inline SelectionController &Groups() { return s_stubGroups; }
inline void SetPreferenceReader(float (*)(const char *)) {}
static bool satelliteActive=false;static int satelliteExits=0,satelliteEnters=0;
inline bool IsSatelliteActive() { return satelliteActive; }
inline bool ExitSatellite(){++satelliteExits;satelliteActive=false;return true;}
inline bool EnterSatellite(){++satelliteEnters;satelliteActive=true;return true;}
inline void DescribeNativeSelection(char *out,size_t size){if(out&&size) out[0]=0;}
}
}
static std::set<std::string> activeControls;
static float fixtureTime = 100.0f;
float GetTime() { return fixtureTime; }
bool IsNetworkOn() { return network; }
static bool CanUseTacticalInput() { return !network || (server && players==1); }
void UnitOrders::PollNetworkOptions() {} // Native transport is exercised by CommandUiTests.
void UnitOrders::PollForcedGoto() {} // Native transport is exercised by CommandUiTests.
static void AddToMessagesBox(const char*) {}
static void ShowVrvMessage(const char*) {}
static int GetLocalPlayerTeamNumber() { return 1; }
bool GetOutputPath(size_t &size,wchar_t *p) { size=output.size()+1; if(p) wcscpy_s(p,size,output.c_str()); return true; }
int IFace_GetInteger(const char *key) { return menu[key]; }
void IFace_SetInteger(const char *key,int value) { menu[key]=value; }
static bool DoesFileExist(const char*) { return true; }
static void IFace_Exec(const char*) {
    for(int i=0;i<VrvPreferences::ORDERS;++i) if(!menu.count(VrvPreferences::options[i].name)) menu[VrvPreferences::options[i].name]=VrvPreferences::options[i].initial;
}
static void IFace_CreateCommand(const char* name) {
    const std::string prefix=std::string(name)+".";
    for(const auto& entry:menu) if(entry.first.compare(0,prefix.size(),prefix)==0) {fprintf(stderr,"Command conflicts with variable scope: %s\n",name);exit(1);}
    ++commandRegistrations;
}
static void IFace_CreateInteger(const char *name,int value) { menu[name]=value; }
static void IFace_Activate(const char *name) { activeControls.insert(name); }
static void IFace_Deactivate(const char *name) { activeControls.erase(name); }
static bool IFace_IsActive(const char *name) {return activeControls.count(name[0]=='|'?name:std::string("|")+name)!=0;}
static unsigned long CalcCRC(const char *name) { unsigned long hash=2166136261u; while(*name) { hash^=(unsigned char)*name++; hash*=16777619u; } return hash; }
static int hoverSettingsLogs;
static void VrvLog(const char* format,...) {if(strncmp(format,"Hover aces (%s):",16)==0) ++hoverSettingsLogs;}
static std::vector<Handle> convertedHandles;
void ConvertHandles(Handle* handles,int count) {for(int i=0;i<count;++i)convertedHandles.push_back(handles[i]);}
bool Write(const void *p,int n) { const auto *b=(const unsigned char*)p; bytes.insert(bytes.end(),b,b+n); return true; }
bool Read(void *p,int n) { if(n<0 || cursor+n>bytes.size()) return false; memcpy(p,bytes.data()+cursor,n); cursor+=n; return true; }
UnitDefense::UnitDefense() { Init(); }
void UnitDefense::Init() { InitDefenseFixture(*this); for(int team=1;team<MAX_TEAMS;++team) SetSecureMode(team,SECURE_AGGRESSIVE); }
bool UnitDefense::SaveTail(bool) { int marker=1234; return Write(&marker,1); }
bool UnitDefense::LoadTail(bool mission, bool) { int marker; return mission || (Read(&marker,1) && marker==1234); }
bool UnitDefense::PostLoadTail(bool) { return true; }
void UnitOrders::RestoreNativeJets() {}
HealAll::HealAll() { Init(); }
void HealAll::Init() { memset(this,0,sizeof(*this)); DefaultSettings(m_Settings); for(int t=0;t<MAX_TRUCKS;++t) m_TruckMode[t]=-1; }
const char *HealAll::ModeName(int) { return "fixture"; }
void HealAll::SetTruckMode(Handle, int) {}
bool HealAll::SaveTail(bool) { return Write(&m_Settings,(int)sizeof(m_Settings)); }
bool HealAll::LoadTail(bool, bool) { m_Loaded=true; for(int t=0;t<MAX_TRUCKS;++t) m_TruckMode[t]=-1; return Read(&m_Settings,(int)sizeof(m_Settings)); }
bool HealAll::PostLoadTail(bool) { return true; }
bool HealAll::TransferOrderTurns(bool Loading) { return Loading ? Read(m_OrderTurn,MAX_TRUCKS) : Write(m_OrderTurn,MAX_TRUCKS); }
bool HealAll::TransferTruckModes(bool Loading) {
	if(!Loading) return Write(m_TruckMode,MAX_TRUCKS);
	if(!Read(m_TruckMode,MAX_TRUCKS)) return false;
	for(int t=0;t<MAX_TRUCKS;++t) if(m_TruckMode[t]<-1 || m_TruckMode[t]>=NUM_MODES) return false;
	return true;
}
void UnitOrders::ShowBuildNames() {}
void UnitOrders::PollTacticalInput(bool) {++tacticalPolls;}
static bool customKey4=false;static int forwardedKey4=0;
bool UnitOrders::NativeCommandKey(int key) {if(key==4){++forwardedKey4;return customKey4;}return false;}
void UnitOrders::PanelKey(int,int) {++panelKeyCalls;}
void UnitOrders::UpdateCommandPanel(bool UiEvent) {if(UiEvent) ++panelRefreshes;}
static int followAimedCalls=0;
void UnitOrders::FollowAimed(int) {++followAimedCalls;}
static std::vector<std::string> consoleCommands;
static void IFace_ConsoleCmd(const char *command) { consoleCommands.push_back(command); }
static int jetKeys[256];
static int JetKeyState(int key) { return (key>0 && key<256) ? jetKeys[key] : 0; }
static bool gameForeground=true; // UnitOrders.cpp: the game's window in front
static bool GameWindowForeground() { return gameForeground; }
static bool mapCreatorCheats=false; // WorkshopBootstrap: a map opened from Map Creator
static bool TakeMapCreatorCheats() { const bool take=mapCreatorCheats; mapCreatorCheats=false; return take; }
static std::map<std::string,std::string> strings;
static void IFace_SetString(const char *key,const char *value) { strings[key]=value; }
static int wheelOpen=-1; // EditorWheel.h: the last editor state the UI tick gave the wheel
namespace vrv { namespace editorwheel { static void Update(bool editorOpen) { wheelOpen=editorOpen?1:0; } } }
static int terrainOpen=-1,terrainTabs=-1; // EditorTerrainHost.h: what the UI tick gave the Mirror and Shape tabs
namespace vrv { namespace editorterrain { static void Update(bool editorOpen,bool tabsMade) { terrainOpen=editorOpen?1:0; terrainTabs=tabsMade?1:0; } } }
// EditorSaveHost.h: the Save dialog and picture live in the game; this fixture has no objects or filesystem.
namespace vrv { namespace editorsave { static void Update(bool) {} static void Release() {} } }
// EditorPreviewHost.h: the green brush lift is written to the running engine.
namespace vrv { namespace editorpreview { static void Update(bool) {} } }
// The path host has its own executable fixture; keep the production caller
// linked here as for the other editor services.
namespace vrv { namespace editorpath { static void Update(bool) {} static void Shutdown() {} } }
// SoundPointsHost.h: the sound points play and list files in the game only (T-838).
namespace vrv { namespace soundpoints { static void Begin() {} static void Update(bool,bool) {} static void Release() {} } }
static int brushReleases=0; // EditorBrushHost.h: the mission's end takes the live brush's hook out
namespace vrv { namespace editorbrush { static void Release() { ++brushReleases; } static void RememberLastFolder(bool) {} static void BoostPressure(bool) {} } }
#include "HudTuner.h"
static int hudBegins=0,hudKey=-1,hudKeys=-1,hudOpenRequests=0; // HudTunerHost.h: what the UI tick gave the HUD layout panel
static int pausePrefsPage=0;
namespace vrv { namespace hudtune { static void Begin() { ++hudBegins; }
    static void ShowAfterEscape() { ++hudOpenRequests; }
    static bool ShowInEscape(int page) { pausePrefsPage=page; return true; }
    static void HideInEscape() { pausePrefsPage=0; }
    static void Update(const Keys &k) { hudKey=k.toggle?1:0; hudKeys=(k.up?1:0)|(k.down?2:0)|(k.left?4:0)|(k.right?8:0)|(k.enter?16:0)|(k.back?32:0); } } }
static int boxBegins=0,boxUpdates=0; // HudBoxesHost.h: the objective box's and the scoreboard's switches
namespace vrv { namespace hudboxes { static void Begin() { ++boxBegins; } static void Update() { ++boxUpdates; } } }
static int crosshairBegins=0,crosshairUpdates=0; // CrosshairHost.h: the crosshair pack for the next start
namespace vrv { namespace crosshair { static void Begin() { ++crosshairBegins; } static void Update() { ++crosshairUpdates; } } }
static int hitBegins=0,hitUpdates=0; // HitmarkerHost.h: the hitmarker and its window (Hitmarker.h)
namespace vrv { namespace hitmarker { static void Begin() { ++hitBegins; } static void Update() { ++hitUpdates; } } }
namespace vrv { namespace damagedirection { static void Begin(){} static void Update(){} static void Release(){} } }
namespace vrv { namespace avionics { static void Begin(){} template<class Reader> static void Update(Reader){} static void Release(){} } }
// T-1081 DrivableCraft.h: the mission start clears the drivable jobs and the
// load converts their handles; this fixture holds none.
namespace vrv { namespace drivable { static void Reset(){} template<class C> static void ConvertAll(C){} } }
namespace vrv { namespace portable { static void Update(bool) {} } }
bool UnitOrders::TransferDrivable(bool, bool, bool, bool) { return true; }
float UnitOrders::TargetShieldFraction(Handle) const {return -1.0f;}
static int announcerBegins=0,announcerUpdates=0,announcerReleases=0;
namespace vrv { namespace announcer {
static void Begin(){++announcerBegins;}static void Update(){++announcerUpdates;}static void Release(){++announcerReleases;}
} }
static int extrasBegins=0,extrasUpdates=0; // ExtrasHost.h: the extras for the next start
static int killfeedBegins=0,killfeedUpdates=0,killfeedReleases=0;
namespace vrv { namespace killfeed {
static void Begin(){++killfeedBegins;}static void Update(){++killfeedUpdates;}static void Release(){++killfeedReleases;}
} }
static int fontToolUpdates=0; // FontToolHost.h: the Font Tool's page (T-629)
static bool freeCamera=false;
namespace vrv { namespace video { static void Update(){} static bool FreeCameraActive(){return freeCamera;} } }
namespace vrv { namespace fonttool {
static void Begin(){}static void Update(){++fontToolUpdates;}static void Release(){}
} }
namespace vrv { namespace extras { static void Begin() { ++extrasBegins; } static void Update() { ++extrasUpdates; } } }
namespace vrv { namespace pilotretreat { static std::map<Handle,Handle> boarding; } }
static void ClearCachedODFInfo() {}
static const char *TargetHudRoot(int * = nullptr) { return "VrvTargetHud"; } // WorkshopBootstrap: the target bars' window
#include "EditorEnvironment.h"
#include "RetreatBoost.h"
// Audit X: RefreshEscape feeds the always-on frame window and names the map
// through the engine export; this program has no engine, so the map name is a
// fixture constant and the memory walk is not part of the preference checks.
#include "PerformanceCapture.h"
#include "DefensePlanTelemetry.h"
// This fixture extracts UnitOrders methods but not UnitDefense; the real
// defense decision ring is linked only into the game DLLs.
int VrvRecentPlanDurations(unsigned long long*, int) { return 0; }
#include "GeneratedBuildIdentity.h"
static void LogProcessMemory() {}
#define GetMissionFilename() "fixture.bzn"
#include "orders_impl.inc"
#include "hover_impl.inc"
struct MenuOperation {const char *kind,*value;};
#include "escape_events.inc"
template<size_t N> static void MenuEvent(UnitOrders &u,const MenuOperation (&operations)[N]) {
    for(const auto &op:operations) {
        if(!strcmp(op.kind,"Cmd")) u.EscapeCommand(CalcCRC(op.value));
        else if(!strcmp(op.kind,"FadeIn")||!strcmp(op.kind,"Activate")) IFace_Activate(op.value);
        else IFace_Deactivate(op.value);
    }
    u.RefreshEscape();
}
static bool OnlyPage(const char *name) {
    for(const auto *page:{"|EscapePlay","|VrvEscapeAces","|VrvEscapeOrders","|VrvEscapeHeal","|VrvEscapeScreen","|VrvEscapeKeys","|VrvEscapeCrosshair","|VrvEscapeExtras","|VrvEscapeHover","|NoPauseGame","|VrvEscapeNetwork"})
        if(activeControls.count(page)!=(strcmp(page,name)==0)) return false;
    return true;
}
static void Check(bool good,const char *label) { ++checks; if(!good) { ++failures; fprintf(stderr,"FAIL: %s\n",label); } }
static void Prime(UnitOrders &u) { u.m_MenuOptions=true; u.Options(1); }
static void Poll(UnitOrders &u) {
    u.m_TurnCounter+=20; u.Options(1);
    // The production Execute/Save/destructor hook persists these menu changes.
    u.~UnitOrders(); new(&u) UnitOrders(); u.m_MenuOptions=false;
}
static void ClearFile() { wchar_t path[1100]; VrvPreferences::Path(path,_countof(path)); _wremove(path); menu.clear(); }
int main(int argc,char **argv) {
    {
        UnitOrders ui;friendlyPoweredTerminal=true;
        const int oldEnters=vrv::satrts::satelliteEnters,oldRefreshes=panelRefreshes;
        const auto oldCommands=consoleCommands;
        for(int mode:{0,1,2}){
            ui.m_PanelMode=mode;vrv::satrts::satelliteActive=false;
            consoleCommands.clear();const int forwarded=forwardedKey4;
            ui.EscapeCommand(CalcCRC("script.vrv.tactical.key4"));
            Check(vrv::satrts::satelliteEnters==oldEnters&&!vrv::satrts::satelliteActive,"native factory, Hold and member4 never enter Satellite even with a powered terminal");
            Check(forwardedKey4==forwarded+1&&consoleCommands.size()==1&&consoleCommands[0]=="control.command.item4.trigger","actual FPS row4 reaches native command forwarding exactly once");
        }
        customKey4=true;consoleCommands.clear();ui.m_PanelMode=128;
        ui.EscapeCommand(CalcCRC("script.vrv.tactical.key4"));
        Check(consoleCommands.empty()&&vrv::satrts::satelliteEnters==oldEnters,"AutoDeploy handler retains its custom row4 without native double dispatch or Satellite entry");
        customKey4=false;friendlyPoweredTerminal=false;forwardedKey4=0;
        panelRefreshes=oldRefreshes;consoleCommands=oldCommands;
    }
    {UnitOrders sat;const int previousExits=vrv::satrts::satelliteExits,previousPanelKeys=panelKeyCalls,previousRefreshes=panelRefreshes;const auto previousCommands=consoleCommands;
     vrv::satrts::satelliteActive=true;sat.m_PanelMode=128;
     sat.EscapeCommand(CalcCRC("script.vrv.tactical.key4"));
     Check(vrv::satrts::satelliteExits==previousExits+1&&panelKeyCalls==previousPanelKeys,"actual Key4 command exits Satellite even when an FPS panel owns slot4");vrv::satrts::satelliteActive=false;panelRefreshes=previousRefreshes;panelKeyCalls=previousPanelKeys;consoleCommands=previousCommands;}
    {
        struct GuardedHover { HoverAces hover; unsigned int after[2]; } guard;
        guard.after[0]=0x13579bdu; guard.after[1]=0x2468aceu;
        guard.hover.Init();
        Check(guard.after[0]==0x13579bdu && guard.after[1]==0x2468aceu,"initializing all 34 Hover preferences cannot overwrite the next object");
    }
    if(argc!=2) return 2;
    {
        UnitOrders ui; menu["options.entered"]=1; menu["options.page"]=0;
        menu["vrv.escape.landing"]=0; activeControls.clear();
        ui.EscapeCommand(CalcCRC("script.vrv.escape.opengame"));
        MenuEvent(ui,navAdvanced);
        Check(OnlyPage("|VrvEscapeHover"),"generated Play Advanced button opens full Aces settings exclusively");
        ui.EscapeCommand(CalcCRC("script.vrv.escape.opengame"));
        MenuEvent(ui,navScreen);
        Check(OnlyPage("|VrvEscapeScreen"),"generated Play Screen button opens the screen effects page exclusively");
        MenuEvent(ui,screenBack);
        Check(activeControls.count("|EscapePlay")&&activeControls.count("|VrvEscapeAces")&&!activeControls.count("|VrvEscapeScreen"),"generated Screen Back restores Play and its Aces block");
        MenuEvent(ui,navScreen);
        const int openRequests=hudOpenRequests;
        consoleCommands.clear();
        MenuEvent(ui,screenPrefs);
        Check(hudOpenRequests==openRequests+1 && consoleCommands.size()==1 && consoleCommands[0]=="mission.resume",
            "generated settings entry requests the Ctrl+. panel and resumes from Esc");
        // T-499: VRV Screen's Crosshair >> opens VRV Crosshair, its << Screen VRV Screen again, its << Play the Play page.
        MenuEvent(ui,navScreen); MenuEvent(ui,screenCrosshair);
        Check(OnlyPage("|VrvEscapeCrosshair"),"generated Screen Crosshair button opens the crosshair page exclusively");
        MenuEvent(ui,crosshairScreen);
        Check(OnlyPage("|VrvEscapeScreen"),"generated Crosshair Screen button opens the screen effects page again");
        MenuEvent(ui,screenCrosshair); MenuEvent(ui,crosshairBack);
        Check(activeControls.count("|EscapePlay")&&activeControls.count("|VrvEscapeAces")&&!activeControls.count("|VrvEscapeCrosshair"),"generated Crosshair Back restores Play and its Aces block");
        // T-497: VRV Screen's Extras >> opens VRV Extras, its << Screen VRV Screen again, its << Play the Play page.
        MenuEvent(ui,navScreen); MenuEvent(ui,screenExtras);
        Check(OnlyPage("|VrvEscapeExtras"),"generated Screen Extras button opens the extras page exclusively");
        MenuEvent(ui,extrasScreen);
        Check(OnlyPage("|VrvEscapeScreen"),"generated Extras Screen button opens the screen effects page again");
        MenuEvent(ui,screenExtras); MenuEvent(ui,extrasBack);
        Check(activeControls.count("|EscapePlay")&&activeControls.count("|VrvEscapeAces")&&!activeControls.count("|VrvEscapeExtras"),"generated Extras Back restores Play and its Aces block");
        MenuEvent(ui,navKeys);
        Check(OnlyPage("|VrvEscapeKeys"),"generated Play Hotkeys button opens the hotkeys page exclusively");
        MenuEvent(ui,keysBack);
        Check(activeControls.count("|EscapePlay")&&activeControls.count("|VrvEscapeAces")&&!activeControls.count("|VrvEscapeKeys"),"generated Hotkeys Back restores Play and its Aces block");
        MenuEvent(ui,navOrders);
        Check(OnlyPage("|VrvEscapeOrders"),"generated Play Orders button selects Orders exclusively after observer refresh");
        // Model the second click already queued while the old page was active.
        MenuEvent(ui,navHeal);
        Check(OnlyPage("|VrvEscapeHeal"),"queued click on both generated navigation buttons leaves only Heal active");
        for(int i=0;i<10;++i) {
            MenuEvent(ui,healOrders);Check(OnlyPage("|VrvEscapeOrders"),"generated Heal to Orders transition stays exclusive");
            MenuEvent(ui,ordersHeal);Check(OnlyPage("|VrvEscapeHeal"),"generated Orders to Heal transition stays exclusive");
        }
        MenuEvent(ui,healOrders);MenuEvent(ui,ordersBack);
        Check(activeControls.count("|EscapePlay")&&activeControls.count("|VrvEscapeAces")&&!activeControls.count("|VrvEscapeOrders")&&!activeControls.count("|VrvEscapeHeal"),"generated Back restores only Play and its Aces block");
        Check(menu["vrv.escape.landing"]==0,"navigation buttons do not change the landing preference");
        const int polls=tacticalPolls,keys=panelKeyCalls;
        ui.EscapeCommand(CalcCRC("script.vrv.tactical.key7"));
        Check(tacticalPolls==polls+1&&panelKeyCalls==keys,"IA Defend button captures input rather than mutating its UI-world controller");
        activeControls.clear();menu.clear();
    }
    {
        UnitOrders ui;network=false;ui.m_ReactiveGoto=1;ui.m_HealVars=true;ui.m_AutoBuildPanelKind=2;
        menu["vrv.orders.immediatefactory"]=0;
        const size_t prior=consoleCommands.size();
        Check(ui.EscapeCommand(CalcCRC("script.vrv.tactical.key0"))&&panelRefreshes==1&&ui.m_ImmediateBuild[1]==1&&
            menu["vrv.orders.immediatefactory"]==1&&consoleCommands.size()==prior+1&&
            consoleCommands.back()=="control.command.cancel","AutoBuild button reaches its own synchronous adapter and closes menu");
        Check(ui.EscapeCommand(CalcCRC("script.vrv.tactical.key0"))&&panelRefreshes==2&&ui.m_ImmediateBuild[1]==0&&
            menu["vrv.orders.immediatefactory"]==0&&consoleCommands.size()==prior+2&&
            consoleCommands.back()=="control.command.cancel",
            "AutoBuild button toggles Off and closes menu immediately on first toggle");
        // T-993 / T-995: F toggles AutoBuild on Hadean slot 11 without calling FollowAimed, closing menu on both On and Off.
        const int priorFollow=followAimedCalls;
        ui.m_AutoBuildUseKeyF=true;
        Check(ui.EscapeCommand(CalcCRC("script.vrv.tactical.followaimed"))&&panelRefreshes==3&&ui.m_ImmediateBuild[1]==1&&
            menu["vrv.orders.immediatefactory"]==1&&consoleCommands.size()==prior+3&&
            consoleCommands.back()=="control.command.cancel"&&followAimedCalls==priorFollow,
            "Hadean slot 11 F key toggles AutoBuild On and closes menu without triggering FollowAimed");
        Check(ui.EscapeCommand(CalcCRC("script.vrv.tactical.followaimed"))&&panelRefreshes==4&&ui.m_ImmediateBuild[1]==0&&
            menu["vrv.orders.immediatefactory"]==0&&consoleCommands.size()==prior+4&&
            consoleCommands.back()=="control.command.cancel"&&followAimedCalls==priorFollow,
            "Hadean slot 11 F key toggles AutoBuild Off and closes menu immediately");
        ui.m_AutoBuildUseKeyF=false;
        Check(ui.EscapeCommand(CalcCRC("script.vrv.tactical.followaimed"))&&panelRefreshes==5&&ui.m_ImmediateBuild[1]==0&&
            followAimedCalls==priorFollow+1,
            "Non-Hadean F key still triggers FollowAimed without toggling AutoBuild");
        // T-1000: Hadean Procreator slot 0 AutoPod uses script.vrv.tactical.autopod while key 9 passes through natively.
        ui.m_PanelMode=4;ui.m_AutoPodUseKey0=true;
        const size_t beforePod=consoleCommands.size();
        Check(ui.EscapeCommand(CalcCRC("script.vrv.tactical.autopod")),
            "AutoPod click command is handled on Hadean Procreator");
        Check(consoleCommands.size()==beforePod,
            "AutoPod click does not fire native item9 trigger");
        ui.m_AutoPodUseKey0=false;
    }
    {
        // Jet keys: the generated Bind buttons; the UI timer takes the next key pressed (a pedal's F15), never the
        // click itself or a key already down; Esc and a closed menu give up; the names follow the keys.
        UnitOrders ui; menu["options.entered"]=1; menu["options.page"]=0; activeControls.clear(); memset(jetKeys,0,sizeof(jetKeys));
        ui.EscapeCommand(CalcCRC("script.vrv.escape.openjet"));
        ui.RefreshEscape();
        Check(activeControls.count("|VrvEscapeJet") && menu["vrv.jet.key1"]==0x12 && strings["vrv.jet.name1"]=="ALT" && strings["vrv.jet.name2"]=="-",
            "the jet page shows Alt and no second key by default");
        jetKeys[1]=0x8000; MenuEvent(ui,jetBind2);
        Check(strings["vrv.jet.name2"]=="PRESS A KEY","Bind asks for a key in its slot");
        ui.RefreshEscape(); jetKeys[1]=0; ui.RefreshEscape();
        Check(menu["vrv.jet.key2"]==0,"the click on Bind is no key");
        jetKeys[0x7E]=0x8000; ui.RefreshEscape();
        Check(menu["vrv.jet.key2"]==0x7E && strings["vrv.jet.name2"]=="F15" && menu["vrv.jet.key1"]==0x12 && strings["vrv.jet.name1"]=="ALT",
            "a pedal's F15 becomes jet key 2; key 1 stays Alt");
        MenuEvent(ui,jetBind1); ui.RefreshEscape();
        Check(menu["vrv.jet.key1"]==0x12,"a key still down as Bind asks is not taken");
        jetKeys[0x7E]=0; ui.RefreshEscape(); jetKeys['Q']=0x8000; jetKeys[0xA4]=0x8000; ui.RefreshEscape();
        Check(menu["vrv.jet.key1"]=='Q' && strings["vrv.jet.name1"]=="Q","Q pressed after Bind becomes jet key 1");
        jetKeys['Q']=0; jetKeys[0xA4]=0; MenuEvent(ui,jetBind1); jetKeys[0x1B]=0x8000; ui.RefreshEscape();
        Check(menu["vrv.jet.key1"]=='Q' && strings["vrv.jet.name1"]=="Q","Esc keeps the old key");
        jetKeys[0x1B]=0; MenuEvent(ui,jetBind1); jetKeys[1]=0x8000; ui.RefreshEscape(); jetKeys[0x12]=0x8000; jetKeys[0xA4]=0x8000; ui.RefreshEscape();
        Check(menu["vrv.jet.key1"]==0x12 && strings["vrv.jet.name1"]=="ALT","the left mouse button never binds; left Alt binds as Alt");
        jetKeys[1]=jetKeys[0x12]=jetKeys[0xA4]=0; MenuEvent(ui,jetBind2); jetKeys[0x05]=0x0001; ui.RefreshEscape();
        Check(menu["vrv.jet.key2"]==0x05 && strings["vrv.jet.name2"]=="MOUSE4","a quick tap between two looks binds too (mouse button 4)");
        jetKeys[0x05]=0; MenuEvent(ui,jetBind2); menu["options.entered"]=0; ui.RefreshEscape(); jetKeys['G']=0x8000; ui.RefreshEscape();
        Check(menu["vrv.jet.key2"]==0x05 && strings["vrv.jet.name2"]=="MOUSE4","closing the menu gives the Bind up");
        menu["vrv.jet.key1"]=0; ui.RefreshEscape();
        Check(strings["vrv.jet.name1"]=="-","a cleared key shows as none");
        activeControls.clear();menu.clear();strings.clear();memset(jetKeys,0,sizeof(jetKeys));
    }
    {
        // Ctrl+, (local games, the UI timer): the five test cheats once per press.
        UnitOrders ui; menu["options.entered"]=0; activeControls.clear(); memset(jetKeys,0,sizeof(jetKeys)); consoleCommands.clear();
        jetKeys[0xBC]=0x8000; ui.RefreshEscape();
        Check(consoleCommands.empty(),"a comma alone switches no cheat");
        jetKeys[0x11]=0x8000; ui.RefreshEscape(); ui.RefreshEscape();
        Check(consoleCommands.size()==5 && consoleCommands[0]=="game.cheat bzbody" && consoleCommands[4]=="game.cheat bzeditor",
            "Ctrl+, switches bzbody, bztnt, bzfree, bzradar and bzeditor once while held");
        jetKeys[0xBC]=0; ui.RefreshEscape(); jetKeys[0xBC]=0x8000; ui.RefreshEscape();
        Check(consoleCommands.size()==10,"pressed again, they switch again");
        network=true; jetKeys[0xBC]=0; ui.RefreshEscape(); jetKeys[0xBC]=0x8000; ui.RefreshEscape(); network=false;
        Check(consoleCommands.size()==10,"no cheats in a network game");
        jetKeys[0xBC]=jetKeys[0x11]=0; ui.RefreshEscape(); consoleCommands.clear();
        mapCreatorCheats=true; ui.RefreshEscape(); ui.RefreshEscape();
        Check(consoleCommands.size()==6 && consoleCommands[4]=="game.cheat bzeditor" && consoleCommands[5]=="mission.edit","a map from Map Creator gets the cheats once and opens its editor, without Ctrl+,");
        memset(jetKeys,0,sizeof(jetKeys)); consoleCommands.clear(); menu.clear(); activeControls.clear();
    }
    {
        // The mouse wheel zooms only while the editor is open in a local game (T-457).
        UnitOrders ui; menu["options.entered"]=0; activeControls.clear(); wheelOpen=-1;
        ui.RefreshEscape();
        Check(wheelOpen==0,"no editor, no wheel zoom");
        activeControls.insert("|EditMenu"); ui.RefreshEscape();
        Check(wheelOpen==1,"the open editor turns the wheel zoom on");
        network=true; ui.RefreshEscape(); network=false;
        Check(wheelOpen==0,"a network game keeps the wheel to itself");
        activeControls.clear(); ui.RefreshEscape();
        Check(wheelOpen==0,"leaving the editor turns the wheel zoom off");
        menu.clear();
    }
    {
        // The Mirror and Shape tabs (T-469, EditorTerrainHost.h) run in the open editor of a local game, their
        // buttons only once VRV's tabs exist.
        UnitOrders ui; menu["options.entered"]=0; activeControls.clear(); terrainOpen=terrainTabs=-1;
        ui.RefreshEscape();
        Check(terrainOpen==0 && terrainTabs==0,"no editor, no terrain tools");
        activeControls.insert("|EditMenu"); ui.RefreshEscape();
        Check(terrainOpen==1 && terrainTabs==0,"the editor without VRV's tabs has no terrain buttons");
        activeControls.insert("|VrvEditorTabs"); ui.RefreshEscape();
        Check(terrainOpen==1 && terrainTabs==1,"the open editor with VRV's tabs runs the terrain buttons");
        network=true; ui.RefreshEscape(); network=false;
        Check(terrainOpen==0 && terrainTabs==0,"a network game keeps the terrain tools off");
        activeControls.clear(); ui.RefreshEscape();
        Check(terrainOpen==0 && terrainTabs==0,"leaving the editor stops the terrain tools");
        menu.clear();
    }
    {
        // The HUD layout panel (T-468, HudTunerHost.h) sees Ctrl+. in front of the game, network games too:
        // what it changes is this player's screen only.
        UnitOrders ui; menu["options.entered"]=0; activeControls.clear(); memset(jetKeys,0,sizeof(jetKeys)); hudKey=-1;
        ui.RefreshEscape();
        Check(hudKey==0,"no keys, no Ctrl+.");
        {
            // T-501: the boxes' switches at every UI tick, network games too (the scoreboard is theirs).
            const int before=boxUpdates,crosshairBefore=crosshairUpdates,extrasBefore=extrasUpdates,annBefore=announcerUpdates,feedBefore=killfeedUpdates,fontBefore=fontToolUpdates,fogBefore=vrv::satfog::updates; ui.RefreshEscape(); network=true; ui.RefreshEscape(); network=false;
            Check(fontToolUpdates==fontBefore+2,"the Font Tool's page advances in local and network UI ticks (T-629)");
            Check(vrv::satfog::updates==fogBefore+2,"Satellite fog adapter receives both local and network UI ticks");
            Check(announcerUpdates==annBefore+2,"announcer presentation advances in both local and network UI ticks");
            Check(killfeedUpdates==feedBefore+2,"independent Killfeed presentation advances in local and network UI ticks");
            Check(boxUpdates==before+2,"the UI tick takes the objective box's and the scoreboard's switches, network games too");
            Check(crosshairUpdates==crosshairBefore+2,"the UI tick takes the crosshair pack (T-499), network games too");
            Check(extrasUpdates==extrasBefore+2,"the UI tick takes the extras (T-497), network games too");
        }
        jetKeys[0x11]=jetKeys[0xBE]=0x8000; ui.RefreshEscape();
        Check(hudKey==1,"Ctrl+. reaches the HUD layout panel");
        network=true; ui.RefreshEscape(); network=false;
        Check(hudKey==1,"a network game keeps Ctrl+. for the panel");
        gameForeground=false; ui.RefreshEscape(); gameForeground=true;
        Check(hudKey==0,"Ctrl+. in another window is not the game's");
        jetKeys[0x11]=0; ui.RefreshEscape();
        Check(hudKey==0,"a lone . is not Ctrl+.");
        memset(jetKeys,0,sizeof(jetKeys)); ui.RefreshEscape();
        Check(hudKeys==0,"no panel keys held");
        jetKeys[0x26]=jetKeys[0x28]=jetKeys[0x25]=jetKeys[0x27]=jetKeys[0x0D]=jetKeys[0x08]=0x8000; ui.RefreshEscape();
        Check(hudKeys==63,"the arrows, Enter and Backspace reach the panel");
        gameForeground=false; ui.RefreshEscape(); gameForeground=true;
        Check(hudKeys==0,"keys in another window are not the panel's");
        memset(jetKeys,0,sizeof(jetKeys)); menu.clear();
    }
    {
        // The editor's Sun and Light & Fog windows (T-460, EditorEnvironment.h): VRV's sliders' variables go to
        // the engine as commands, only after the first look, only what changed, only while VRV's tabs exist.
        using namespace vrv::editorenv;
        UnitOrders ui; menu.clear(); menu["options.entered"]=0; activeControls.clear(); consoleCommands.clear();
        activeControls.insert("|EditMenu"); menu["vrv.editor.sun.angle"]=50; ui.RefreshEscape();
        Check(consoleCommands.empty(),"an editor without VRV's tabs has no VRV variables to read");
        for(const auto &s:kSETTINGS) for(int k=0;k<VarCount(s);++k) menu[s.vars[k]]=100;
        activeControls.insert("|VrvEditorTabs"); ui.RefreshEscape();
        Check(consoleCommands.empty(),"the first look remembers the sliders and sends nothing (the map's sky stays)");
        menu["vrv.editor.sun.angle"]=12; ui.RefreshEscape();
        Check(consoleCommands.size()==1 && consoleCommands[0]=="sun.angle 0.1200",
            "a moved slider sends its command: 12 degrees of a day of 3.6 hours (100 degrees an hour) are its hour 0.12");
        ui.RefreshEscape();
        Check(consoleCommands.size()==1,"a slider left alone sends nothing again");
        menu["vrv.editor.fog.red"]=255; menu["vrv.editor.fog.green"]=0; menu["vrv.editor.fog.blue"]=255; ui.RefreshEscape();
        Check(consoleCommands.size()==2 && consoleCommands[1]=="sky.fogColor 255 0 255","a preset's three colour values make one command");
        menu["vrv.editor.fog.start"]=900; menu["vrv.editor.fog.end"]=300; ui.RefreshEscape();
        Check(consoleCommands.size()==3 && consoleCommands[2]=="sky.fogRange 900 901","fog never ends before it starts");
        menu["vrv.editor.sun.red"]=400; menu["vrv.editor.visibility"]=0; ui.RefreshEscape();
        Check(consoleCommands.size()==5 && consoleCommands[3]=="sun.color 255 100 100" && consoleCommands[4]=="sky.visibilityRange 50",
            "values outside a setting's range go at its edge");
        menu["editor.page"]=kSUN_PAGE; activeControls.insert(kSUN_WINDOW); activeControls.insert(kAIR_WINDOW); ui.RefreshEscape();
        Check(activeControls.count(kSUN_WINDOW) && !activeControls.count(kAIR_WINDOW),"the Sun tab's page keeps only the Sun window");
        menu["editor.page"]=3; ui.RefreshEscape();
        Check(!activeControls.count(kSUN_WINDOW),"a stock tab (Water) hides VRV's window");
        network=true; menu["vrv.editor.sun.angle"]=70; ui.RefreshEscape(); network=false;
        Check(consoleCommands.size()==5,"a network game sends nothing");
        activeControls.erase("|EditMenu"); ui.RefreshEscape(); activeControls.insert("|EditMenu"); menu["vrv.editor.sun.angle"]=33; ui.RefreshEscape();
        Check(consoleCommands.size()==5,"the editor opened again only remembers the sliders");
        menu["vrv.editor.sun.angle"]=34; ui.RefreshEscape();
        Check(consoleCommands.size()==6 && consoleCommands[5]=="sun.angle 0.3400","and sends the next change");
        menu["vrv.editor.sun.speed"]=240; ui.RefreshEscape();
        Check(consoleCommands.size()==8 && consoleCommands[6]=="sun.period 1.5000" && consoleCommands[7]=="sun.angle 0.1417",
            "a sun of 240 degrees an hour turns once in 1.5 real hours, and its place is sent again on that day (T-466)");
        menu["vrv.editor.sun.angle"]=180; menu["vrv.editor.sun.speed"]=0; ui.RefreshEscape();
        Check(consoleCommands.size()==10 && consoleCommands[8]=="sun.period 100000.0000" && consoleCommands[9]=="sun.angle 50000.0000",
            "speed 0 stands the sun (a period of 100000 hours), noon still half its day");
        menu["vrv.editor.sun.speed"]=900; menu["vrv.editor.sun.angle"]=400; ui.RefreshEscape();
        Check(consoleCommands.size()==12 && consoleCommands[10]=="sun.period 1.0000" && consoleCommands[11]=="sun.angle 0.9972",
            "speed and place stop at their edges: 360 degrees an hour, 359 degrees");
        // T-837: the ground keeps the light it was built with; once the sun's sliders rest, one
        // terrain.recomputevalues builds it again (kRELIGHT_TICKS UI ticks after the last change).
        for(int i=0;i<6;++i) ui.RefreshEscape();
        Check(consoleCommands.size()==12,"the ground waits while the sun may still move (T-837)");
        ui.RefreshEscape();
        Check(consoleCommands.size()==13 && consoleCommands[12]=="terrain.recomputevalues","the ground takes the sun's light once the sliders rest (T-837)");
        for(int i=0;i<12;++i) ui.RefreshEscape();
        Check(consoleCommands.size()==13,"the ground is lit once for one change");
        Check(LightsGround("sun.color 1 2 3") && LightsGround("sky.ambientColor 0 0 0") && LightsGround("sun.period 1.0") && !LightsGround("sky.fogColor 1 2 3") && !LightsGround("sun.size 4"),
            "the sun's place, period and colour and the shadow colour light the ground; fog and the sun's size do not");
        consoleCommands.pop_back();
        // The Weather window (T-453): the rain, splat, dome, reflection, sprite and star names 2.0.206.10's
        // editor binds and 185 keeps behind the console, each with the arity docs/iface/FUNCTIONS.md measured.
        menu["vrv.editor.rain.cut"]=900; ui.RefreshEscape();
        Check(consoleCommands.size()==13 && consoleCommands[12]=="rain.cutDist 900",
            "the rain's far distance is one number");
        menu["vrv.editor.rain.red"]=10; menu["vrv.editor.rain.green"]=20; menu["vrv.editor.rain.blue"]=30; ui.RefreshEscape();
        Check(consoleCommands.size()==14 && consoleCommands[13]=="rain.domeColor 10 20 30",
            "the rain's colour is three numbers, one command");
        menu["vrv.editor.splat.ground.green"]=7; ui.RefreshEscape();
        Check(consoleCommands.size()==15 && consoleCommands[14]=="splat.ground.color 100 7 100",
            "a ground splat's colour is three numbers");
        menu["vrv.editor.dome.blue"]=0; ui.RefreshEscape();
        Check(consoleCommands.size()==16 && consoleCommands[15]=="dome.ambient 100 100 0",
            "the dome's ambient light is three numbers");
        menu["vrv.editor.chrome.alpha"]=128; ui.RefreshEscape();
        Check(consoleCommands.size()==17 && consoleCommands[16]=="chrome.color 100 100 100 128",
            "the reflection is four numbers, as 2.0.206.10's own chrome.color 0 0 0 255");
        menu["vrv.editor.sprites.azim"]=270; ui.RefreshEscape();
        Check(consoleCommands.size()==18 && consoleCommands[17]=="sprites.azim 270","a sky sprite's turn is one number");
        menu["vrv.editor.stars.distance"]=1500; ui.RefreshEscape();
        Check(consoleCommands.size()==19 && consoleCommands[18]=="stars.distance 1500","the stars' distance is one number");
        menu["vrv.editor.sky.tilesize"]=0; ui.RefreshEscape();
        Check(consoleCommands.size()==20 && consoleCommands[19]=="sky.tileSize 1","the sky's tiling stops at one");
        menu["editor.page"]=kWEATHER_PAGE;
        activeControls.insert(kSUN_WINDOW); activeControls.insert(kAIR_WINDOW); activeControls.insert(kWEATHER_WINDOW); ui.RefreshEscape();
        Check(!activeControls.count(kSUN_WINDOW) && !activeControls.count(kAIR_WINDOW) && activeControls.count(kWEATHER_WINDOW),
            "the Weather tab's page keeps only the Weather window");
        menu.clear(); activeControls.clear(); consoleCommands.clear();
    }
    {
        using namespace vrv::autostart;
        Check(EditingRequested(L"\"C:\\Game Files\\battlezone2.exe\" map.bzn /EDIT"), "explicit edit option survives a quoted executable path");
        Check(EditingRequested(L"battlezone2.exe\t-startedit map.bzn"), "startedit accepts a dash and tab separator");
        Check(!EditingRequested(L"battlezone2.exe edit startedit /editor /edit=false /fast"), "ordinary words and longer options do not request editing");
        Check(!EditingRequested(L"\"C:\\edit\\battlezone2.exe\" \"my /edit map.bzn\""), "edit inside a path is not an option");
        Check(Parse(L"battlezone2.exe /fast -mpi-fast")==Mode::MpiNow && Parse(L"battlezone2.exe playnow")==Mode::PlayNow,
            "shared command lexer preserves automatic start options and MPI priority");
        wchar_t previous[32768] = {};
        const DWORD previousCount=GetEnvironmentVariableW(L"VRV_EDITOR_LAUNCH_PID",previous,32768);
        Check(previousCount<32768,"launch stamp fits the environment buffer");
        SetEnvironmentVariableW(L"VRV_EDITOR_LAUNCH_PID",nullptr);
        Check(!vrv::editorload::TakeLaunchRequest(L"battlezone2.exe /fast"),"ordinary startup never arms editing");
        Check(vrv::editorload::TakeLaunchRequest(L"battlezone2.exe /edit"),"explicit launch authorizes the first editing mission");
        Check(!vrv::editorload::TakeLaunchRequest(L"battlezone2.exe /edit"),"a later mission cannot reuse startup editing intent");
        SetEnvironmentVariableW(L"VRV_EDITOR_LAUNCH_PID",L"not-this-process");
        Check(!vrv::editorload::TakeLaunchRequest(L"battlezone2.exe"),"an inherited stamp cannot authorize ordinary startup");
        Check(vrv::editorload::TakeLaunchRequest(L"battlezone2.exe -startedit"),"a different process stamp permits this process's explicit request");
        SetEnvironmentVariableW(L"VRV_EDITOR_LAUNCH_PID",previousCount?previous:nullptr);
    }
    {
        // Ctrl+K (T-464, EditorKey.h): one press sends the game's editor command. The
        // editor stays gated by the bzeditor cheat and VRV never switches a cheat on
        // (T-721 correction): without cheats the command does nothing.
        using namespace vrv::editorkey;
        UnitOrders ui; menu.clear(); menu["options.entered"]=0; activeControls.clear(); consoleCommands.clear();
        memset(jetKeys,0,sizeof(jetKeys));
        const auto press=[&]() { jetKeys[0x11]=0x8000; jetKeys[kVK_K]=0x8000; ui.RefreshEscape(); jetKeys[0x11]=0; jetKeys[kVK_K]=0; };
        jetKeys[0x11]=0x8000; jetKeys[kVK_K]=0x8000; ui.RefreshEscape();
        Check(consoleCommands.size()==1 && consoleCommands[0]=="mission.edit","Ctrl+K asks for the editor as Ctrl+E does");
        ui.RefreshEscape();
        Check(consoleCommands.size()==1,"held down it is one press");
        jetKeys[0x11]=0; jetKeys[kVK_K]=0; activeControls.insert("|EditMenu"); ui.RefreshEscape();
        for(int i=0;i<40;++i) ui.RefreshEscape();
        Check(consoleCommands.size()==1,"the editor opened: no cheat was sent");
        press();
        Check(consoleCommands.size()==2 && consoleCommands[1]=="mission.edit","Ctrl+K in the editor closes it");
        activeControls.erase("|EditMenu"); ui.RefreshEscape();
        consoleCommands.clear(); press();
        for(int i=0;i<40;++i) ui.RefreshEscape();
        Check(consoleCommands.size()==1 && consoleCommands[0]=="mission.edit",
            "the editor stayed shut without cheats: Ctrl+K never switches one on");
        consoleCommands.clear(); gameForeground=false; press(); gameForeground=true;
        Check(consoleCommands.empty(),"Ctrl+K typed into another window is not the editor");
        network=true; press(); network=false;
        Check(consoleCommands.empty(),"a network game has no editor key");
        jetKeys[kVK_K]=0x8000; ui.RefreshEscape(); jetKeys[kVK_K]=0; ui.RefreshEscape();
        Check(consoleCommands.empty(),"plain K stays the game's weapon link");
        gameForeground=true;freeCamera=true;jetKeys[0x11]=jetKeys['K']=0x8000;
        UnitOrders cameraKeys;cameraKeys.EditorKey();
        Check(consoleCommands.empty(),"Ctrl+K cannot open the editor while flying Shift+F12 camera");
        freeCamera=false;cameraKeys.EditorKey();
        Check(consoleCommands.empty(),"held Ctrl+K cannot fire when leaving free camera");
        jetKeys['K']=0;cameraKeys.EditorKey();jetKeys['K']=0x8000;cameraKeys.EditorKey();
        Check(consoleCommands.size()==1&&consoleCommands[0]=="mission.edit","a fresh editor shortcut works after leaving camera");
        consoleCommands.clear();jetKeys['K']=0;jetKeys[0xBC]=0x8000;freeCamera=true;
        cameraKeys.m_CheatsRestored=true;cameraKeys.TestCheats();
        Check(consoleCommands.empty(),"Ctrl+, cannot change cheats while flying free camera");
        freeCamera=false;cameraKeys.TestCheats();Check(consoleCommands.empty(),"held cheat shortcut stays suppressed after camera exit");
        jetKeys[0xBC]=0;cameraKeys.TestCheats();jetKeys[0xBC]=0x8000;cameraKeys.TestCheats();
        Check(consoleCommands.size()==5,"fresh cheat shortcut works after camera exit");
        jetKeys[0x11]=jetKeys[0xBC]=0;consoleCommands.clear();
        menu.clear(); activeControls.clear(); consoleCommands.clear();
    }
    const std::string root=argv[1]; output.assign(root.begin(),root.end()); output+=L"\\";
    ClearFile();
    {
        UnitOrders ui; const int registered=commandRegistrations;
        UnitOrders second;
        Check(commandRegistrations==registered,"repeated missions do not re-register persistent Escape commands");
        for(int mode=0;mode<3;++mode) {
            const char *choice=mode==0?"script.vrv.escape.play":(mode==1?"script.vrv.escape.orders":"script.vrv.escape.heal");
            ui.EscapeCommand(CalcCRC(choice));
            Check(menu["vrv.escape.landing"]==mode,"one landing choice replaces the previous radio value immediately while paused");
            ui.EscapeCommand(CalcCRC("script.vrv.escape.enter"));
            Check(activeControls.count("|EscapePlay")==size_t(mode==0) && activeControls.count("|VrvEscapeAces")==size_t(mode==0) &&
                activeControls.count("|VrvEscapeOrders")==size_t(mode==1) && activeControls.count("|VrvEscapeHeal")==size_t(mode==2),"Escape opens exactly the chosen page without Execute polling");
            int profile[VrvPreferences::COUNT]; VrvPreferences::Load(profile);
            Check(profile[VrvPreferences::ORDERS-1]==mode,"landing selection persists before simulation resumes");
        }
        UnitOrders next;
        Check(menu["vrv.escape.landing"]==2,"a fresh mission restores the landing preference");
        menu["vrv.escape.landing"]=999; ui.EscapeCommand(CalcCRC("script.vrv.escape.enter"));
        Check(menu["vrv.escape.landing"]==0 && activeControls.count("|EscapePlay"),"invalid landing defaults to standard Play");
        const auto prior=activeControls;
        Check(!ui.EscapeCommand(CalcCRC("unrelated.command")) && activeControls==prior,"foreign interface commands are left to the mission base");
        ui.EscapeCommand(CalcCRC("script.vrv.escape.openroll"));
        Check(activeControls.count("|VrvEscapeKeys") && activeControls.count("|VrvEscapeKeys.Keys.Page2") &&
            !activeControls.count("|EscapePlay"),"Air Roll opens its own settings directly from Play");
        ui.EscapeCommand(CalcCRC("script.vrv.escape.opentactical"));
        Check(pausePrefsPage==16 && !activeControls.count("|VrvEscapeKeys") &&
            !activeControls.count("|EscapePlay"),"Tactical Radar opens in the paused Play menu");
        ui.EscapeCommand(CalcCRC("script.vrv.escape.opengame"));
        Check(pausePrefsPage==0 && activeControls.count("|EscapePlay"),"Tactical Radar returns to Play");
        network=true; menu["vrv.escape.landing"]=2; ui.EscapeCommand(CalcCRC("script.vrv.escape.enter"));
        Check(activeControls.count("|NoPauseGame") && activeControls.count("|VrvEscapeNetwork") && !activeControls.count("|EscapePlay") && !activeControls.count("|VrvEscapeOrders") && !activeControls.count("|VrvEscapeHeal"),"MPI entry keeps Game alone even when the SP landing preference is Heal");
        server=true; players=1;
        for(int landing=0;landing<3;++landing) {
            menu["vrv.escape.landing"]=landing;activeControls.insert("|NoPauseGame");activeControls.insert("|VrvEscapeOrders");
            ui.EscapeCommand(CalcCRC("script.vrv.escape.enter"));
            Check(activeControls.count("|NoPauseGame") && activeControls.count("|VrvEscapeNetwork") && !activeControls.count("|EscapePlay") && !activeControls.count("|VrvEscapeOrders") && !activeControls.count("|VrvEscapeHeal") && !activeControls.count("|VrvEscapeHover"),"every MPI reopen removes the previous custom page and retains only native Game");
        }
        ui.EscapeCommand(CalcCRC("script.vrv.escape.openorders"));
        Check(activeControls.count("|VrvEscapeOrders") && !activeControls.count("|NoPauseGame"),"sole MPI host can open Orders from Game");
        ui.EscapeCommand(CalcCRC("script.vrv.escape.openheal"));
        Check(activeControls.count("|VrvEscapeHeal") && !activeControls.count("|VrvEscapeOrders"),"sole MPI host opens Heal without overlapping Orders");
        ui.EscapeCommand(CalcCRC("script.vrv.escape.openaces"));
        Check(activeControls.count("|VrvEscapeHover") && !activeControls.count("|VrvEscapeHeal"),"MPI opens full enemy/ally Aces settings");
        ui.EscapeCommand(CalcCRC("script.vrv.escape.opengame"));
        Check(activeControls.count("|NoPauseGame") && activeControls.count("|VrvEscapeNetwork") && !activeControls.count("|VrvEscapeHover"),"MPI Back returns to Game and its navigation");
        menu["options.instant.bool27"]=1; menu["vrv.heal.patient"]=99;
        ui.EscapeCommand(CalcCRC("script.vrv.escape.defaults"));
        Check(menu["options.instant.bool27"]==0 && menu["vrv.heal.patient"]==90,"MPI restore defaults includes quiet autonomous radio and Heal All");
        players=2; const auto multi=activeControls;
        ui.EscapeCommand(CalcCRC("script.vrv.escape.openaces"));
        Check(activeControls==multi,"remote-player sessions do not accept unsynchronized live settings");
        server=false;
        menu["options.entered"]=1;
        menu["options.page"]=4;
        MenuEvent(ui,networkKeys);
        Check(OnlyPage("|VrvEscapeKeys"),"a network client opens Hotkeys from the Game tab");
        MenuEvent(ui,keysBack);
        Check(activeControls.count("|NoPauseGame") && activeControls.count("|VrvEscapeNetwork") &&
            !activeControls.count("|VrvEscapeKeys"),"network Hotkeys Back restores Game and its navigation");
        server=true;players=1;activeControls.insert("|EscapePanel");menu["options.entered"]=1;menu["options.page"]=4;menu["vrv.escape.observedopen"]=0;
        ui.RefreshEscape();
        Check(activeControls.count("|VrvEscapeNetwork") && !activeControls.count("|VrvEscapeOrders"),"independent UI observer shows MPI navigation without patched native callbacks");
        ui.EscapeCommand(CalcCRC("script.vrv.escape.openorders"));ui.RefreshEscape();
        Check(activeControls.count("|VrvEscapeOrders") && !activeControls.count("|NoPauseGame"),"UI observer keeps an explicitly opened custom page");
        menu["options.page"]=0;activeControls.insert("|EscapePlay");ui.RefreshEscape();
        Check(!activeControls.count("|VrvEscapeOrders") && activeControls.count("|VrvEscapeAces"),"cached native Play handler cannot leave Orders underneath");
        menu["options.page"]=4;activeControls.erase("|EscapePlay");activeControls.insert("|NoPauseGame");ui.RefreshEscape();
        Check(!activeControls.count("|VrvEscapeAces") && activeControls.count("|VrvEscapeNetwork"),"native Game transition removes Play overlay and restores navigation");
        activeControls.erase("|EscapePanel");menu["options.entered"]=0;ui.RefreshEscape();
        Check(!activeControls.count("|VrvEscapeNetwork") && !activeControls.count("|VrvEscapeOrders"),"closing native Esc also closes every custom root");
        network=false;
    }
    ClearFile();
    {
        network=true; server=true; players=1;
        UnitOrders mpi; Prime(mpi);
        Check(!mpi.Talkative() && mpi.m_Build.item==3,"new MPI host starts with explicit quiet radio and Factory Tank defaults");
        menu["options.instant.bool27"]=1; menu["vrv.heal.patient"]=84;
        mpi.m_TurnCounter+=20; mpi.Options(1);
        Check(mpi.Talkative() && mpi.m_Heal.GetSettings().PatientPercent==84,"MPI simulation applies menu radio and Heal changes");
        mpi.EscapeCommand(CalcCRC("script.vrv.escape.defaults"));
        mpi.m_TurnCounter+=20; mpi.Options(1);
        Check(!mpi.Talkative() && mpi.m_Heal.GetSettings().PatientPercent==90,"MPI simulation applies restored defaults");
        network=false;
    }
    ClearFile();
    {
        UnitOrders u;
        Check(u.m_HuntMode==HuntTactics::ADAPTIVE && u.m_Heal.GetSettings().Mode==HealAll::MODE_BASE,
            "fresh controllers default to Hunt Adaptive and Heal All Base");
        Check(u.m_Tail.podTeam==-1,"new game enables Auto Pod pending recycler/team creation");
        Check(u.m_Tail.settings.RepairPercent==25,"new-game repair threshold is25 percent");
        Check(u.m_Tail.settings.NewUnits==UnitOrders::NEW_SECURE,"new combat craft default to Secure Pools");
        Check(u.m_Build.producer==UnitOrders::AUTOBUILD_FACTORY && u.m_Build.item==3,"fresh AutoBuild default is Factory 3 Tank");
        Check(u.m_AutoRecyclerItem==1,"fresh Recycler AutoBuild selects slot1 Scavenger");
        Prime(u); Check(menu["options.instant.bool28"]==13,"Tank 3 is selected in the fresh menu");
        Check(menu["options.instant.bool24"]==3,"fresh menu selects Secure Pools for new combat craft");
        Check(u.m_AutoBaseNav==1&&menu["vrv.orders.autobasenav"]==1,"AutoBaseNav starts enabled");
        Check(u.m_NewTurrets==UnitOrders::NEW_TURRET_SECURE&&menu["vrv.orders.newturrets"]==2,"new turrets start Secure Pools by default");
        Check(menu["inputbind.pitch.scale"]==4&&menu["inputbind.steer.scale"]==7,"native Pitch and Steer default to40 and70 percent");
        Check(menu["vrv.orders.buildrecycleritem"]==1,"fresh Recycler menu selects slot1 Scavenger");
        menu["vrv.orders.buildfactoryitem"]=7; menu["vrv.orders.buildrecycleritem"]=4; menu["vrv.orders.repairpercent"]=27; menu["vrv.heal.mode"]=2;
        menu["vrv.orders.autotarget"]=1; menu["vrv.orders.turretsecureshare"]=80;
        menu["vrv.orders.turretdefendshare"]=30;
        menu["vrv.orders.autobasenav"]=0;menu["inputbind.pitch.scale"]=3;menu["inputbind.steer.scale"]=6;
        menu["vrv.orders.securemode"]=2;
        menu["vrv.orders.huntmode"]=2;
        menu["vrv.orders.defenddeepness"]=85;
        menu["vrv.orders.newturrets"]=0; // explicit Defend must survive the new Secure default.
    } // Quit while paused must persist the current menu, without a simulation tick.
    menu.clear();
    {
        UnitOrders next; Prime(next);
        Check(next.m_Build.producer==UnitOrders::AUTOBUILD_FACTORY && next.m_Build.item==7,"chosen AutoBuild survives a new game process menu");
        Check(next.m_AutoRecyclerItem==4&&next.m_AutoFactoryItem==7,"independent producer choices both survive a fresh session");
        Check(next.m_Tail.settings.RepairPercent==27 && next.m_Heal.GetSettings().Mode==2,"Orders and Heal All survive a fresh session");
        Check(next.m_AutoTarget==1 && next.m_TurretSecureShare==80,"Auto Target and turret share survive a fresh session");
        Check(next.m_TurretDefendShare==30&&next.m_Defense.GetTurretDefendShare()==30,"Defend Pools share persists independently of Secure Pools");
        Check(next.m_AutoBaseNav==0&&menu["inputbind.pitch.scale"]==3&&menu["inputbind.steer.scale"]==6,"Base nav Off and custom native input scales survive a new session");
        Check(next.m_Defense.GetSecureMode(1)==2,"Secure Pools mode survives a fresh session and affects the controller");
        Check(next.m_HuntMode==2,"Hunt mode survives a fresh game session");
        Check(next.m_DefendDeepness==85,"Defend Deepness survives a fresh game session");
        Check(next.m_NewTurrets==UnitOrders::NEW_TURRET_DEFEND,"an explicit Defend choice survives the Secure Pools default in a fresh session");
        menu["vrv.orders.buildpriority"]=0; Poll(next);
    }
    menu.clear();
    { UnitOrders off; Prime(off); Check(off.m_Build.producer==UnitOrders::AUTOBUILD_OFF,"explicit Off is remembered rather than forced back to Tank"); }
    // A loaded game keeps its mission settings but takes Pitch and Steer from
    // the profile, not the pilot's stale values, and never stores those back.
    menu.clear();
    {
        UnitOrders loaded; loaded.m_TailLoaded=true;
        menu["inputbind.pitch.scale"]=1; menu["inputbind.steer.scale"]=1;
        Prime(loaded);
        Check(menu["inputbind.pitch.scale"]==3&&menu["inputbind.steer.scale"]==6,"a loaded game applies the profile's Pitch and Steer");
        loaded.PersistMenuPreferences();
    }
    menu.clear();
    { UnitOrders next; Prime(next); Check(menu["inputbind.pitch.scale"]==3&&menu["inputbind.steer.scale"]==6,"the pilot's stale input scales never overwrite the profile"); }
    // The engine reads 0 before its input variables exist: never stored.
    ClearFile(); menu.clear();
    {
        UnitOrders zero; Prime(zero);
        menu["inputbind.pitch.scale"]=0; menu["inputbind.steer.scale"]=0; zero.PersistMenuPreferences();
    }
    menu.clear();
    { UnitOrders next; Prime(next); Check(menu["inputbind.pitch.scale"]==4&&menu["inputbind.steer.scale"]==7,"a 0 input scale is never kept; Pitch and Steer stay 40 and 70 percent"); }
    { UnitOrders reused; Prime(reused); menu["vrv.orders.buildpriority"]=2;menu["vrv.orders.buildfactoryitem"]=5; reused.Init(); Prime(reused);
      Check(reused.m_Build.item==5,"mission object reuse retains paused menu edits"); }
    ClearFile();
    {
        UnitOrders source; Prime(source);
        source.m_Tail.podTeam=0; // An explicit player Off belongs to the save.
        menu["vrv.orders.defenddeepness"]=60;
        menu["vrv.orders.buildfactoryitem"]=8;menu["vrv.orders.buildrecycleritem"]=6; source.m_AutoBuildNext=UnitOrders::AUTOBUILD_RECYCLER;
        menu["vrv.orders.autotarget"]=1; menu["vrv.orders.turretsecureshare"]=70;
        menu["vrv.orders.turretdefendshare"]=90;
        menu["vrv.heal.patient"]=77; menu["vrv.orders.repairpercent"]=24;
        menu["vrv.orders.securemode"]=1;
        menu["vrv.orders.huntmode"]=1;
        menu["vrv.orders.autobasenav"]=0;
        menu["vrv.orders.newturrets"]=1;
        source.m_BaseNavKnown[1]=true;source.m_BaseNav[1]=123;
        source.m_BaseNavPosition[3]=140;source.m_BaseNavPosition[4]=5;source.m_BaseNavPosition[5]=-220;
        source.m_Jets[3].burnLeft=2;source.m_Jets[3].burnTotal=8;source.m_Jets[3].burnUsed=6;source.m_Jets[3].coolLeft=17;source.m_Jets[3].coolTotal=30;source.m_Jets[3].armed=false;source.m_JetShip[3]=321;
        { Shield::State hit; hit.capacity=200; hit.points=50; hit.rechargeLeft=300; source.m_Shields[654]=hit; }
        // Another team's Secure Pools mode (the sole host's own orders for it).
        source.m_Defense.SetSecureMode(4,UnitDefense::SECURE_SIDE);
        // A medic's last order from Heal All, inside the handoff window.
        source.m_Heal.m_OrderTurn[2]=777;
        source.m_ImmediateBuild[0]=1;source.m_ImmediateBuild[1]=0;
        source.m_CapFullTurn=321; // the AutoBuild cap wait's turn, HNTR
        source.m_ArmoryScouts.timers={{111,1,45000}};
        source.m_ServicePods.timers={{-222,1,9000}};
        source.m_ParallelScrap=1;menu["vrv.orders.minscavengers"]=7;
        source.m_Heal.m_TruckMode[1]=HealAll::MODE_DEFEND;
        bytes.clear(); Check(source.SaveTail(false),"save captures menu changes made while paused");
        const auto save=bytes;
        bytes.clear(); Check(source.TransferPocket(false),"measure appended pocket charges before corrupting a free-bay clock");
        const auto pocketBytes=bytes.size();
        bytes.clear(); Check(source.TransferMatchState(false),"measure appended HNTX match state before corrupting a free-bay clock");
        const auto matchBytes=bytes.size();
        bytes.clear(); Check(source.m_Heal.TransferTruckModes(false),"measure appended HNTY truck modes before corrupting a free-bay clock");
        const auto truckModeBytes=bytes.size();
        bytes.clear(); Check(source.TransferUntouchable(false),"measure appended HNU1 untouchable state before corrupting a free-bay clock");
        const auto untouchableBytes=bytes.size();
        bytes.clear(); Check(source.TransferExtendedRules(false),"measure appended HNU1 extended rules before corrupting a free-bay clock");
        const auto extRulesBytes=bytes.size();
        bytes.clear(); Check(source.TransferAirRollRules(false),"measure appended Air Roll state before corrupting a free-bay clock");
        const auto rollBytes=bytes.size();
        {
            bytes=save;int invalid=-1;memcpy(bytes.data()+bytes.size()-rollBytes-extRulesBytes-untouchableBytes-truckModeBytes-matchBytes-pocketBytes-sizeof(invalid),&invalid,sizeof(invalid));
            cursor=0;UnitOrders badClock;
            Check(!badClock.LoadTail(false),"negative free-bay cooldown in HNTV is rejected");
        }
        bytes=save;
        int global[VrvPreferences::COUNT]; VrvPreferences::Defaults(global); global[6]=12; global[7]=0; global[8]=20; global[VrvPreferences::MIN_SCAVENGERS]=2; VrvPreferences::Store(global);
        menu.clear(); menu["vrv.match.concurrentextractor"]=0; vrv::parallelscrap::SetEnabled(0);
        UnitOrders restored; cursor=0; Check(restored.LoadTail(false),"versioned settings reload"); Prime(restored);
        Check(restored.m_ParallelScrap==1 && menu["vrv.match.concurrentextractor"]==1 && restored.m_MinScavengers==7 && menu["vrv.orders.minscavengers"]==7,
            "HNTX restores saved Concurrent Scrap and Min scavengers independently of changed menu/profile values");
        Check(restored.m_ServicePods.timers.size()==1 && restored.m_ServicePods.timers[0].handle==-222 &&
            restored.m_ServicePods.timers[0].next==9000,"HNTV preserves the exact free-bay cooldown and bonus history");
        int bonus=0;
        convertedHandles.clear();Check(restored.PostLoadTail(false),"producer cooldown handles join with the mission tail");
        Check(vrv::parallelscrap::Enabled()==1,
            "PostLoadTail restores live Concurrent Scrap state after restart");
        Check(std::find(convertedHandles.begin(),convertedHandles.end(),-222)!=convertedHandles.end() &&
            restored.m_ServicePods.timers[0].handle==-222,"negative native handles are converted rather than erased and re-awarded a bonus");
        restored.m_ServicePods.Step(8999,30,{{-222,1,0,0,0}},[](const vrv::armoryscouts::Site&){return 0;},
            [&](const vrv::armoryscouts::Site&){++bonus;},60,2);
        Check(bonus==0,"save/load does not award the construction bonus again");
        Check(restored.m_Tail.podTeam==0,"loading a save preserves explicit Auto Pod Off despite the new default");
        Check(restored.m_Build.item==8 && restored.m_Build.producer==UnitOrders::AUTOBUILD_FACTORY,"save owns AutoBuild rather than global preferences");
        Check(restored.m_AutoRecyclerItem==6&&restored.m_AutoFactoryItem==8&&restored.m_AutoBuildNext==UnitOrders::AUTOBUILD_RECYCLER,
            "save retains both row choices and the next producer in the Cap cycle");
        Check(restored.m_AutoTarget==1 && menu["vrv.orders.autotarget"]==1,"save owns Auto Target");
        Check(restored.m_TurretSecureShare==70 && menu["vrv.orders.turretsecureshare"]==70,"save turret share is not overwritten by the menu");
        Check(restored.m_TurretDefendShare==90&&menu["vrv.orders.turretdefendshare"]==90,"save owns its separate Defend Pools share");
        Check(restored.m_AutoBaseNav==0&&restored.m_BaseNav[1]==123&&restored.m_BaseNavKnown[1]&&restored.m_BaseNavPosition[5]==-220,
            "HNTC save retains explicit Off, original base anchor and the generated nav handle");
        Check(menu["vrv.orders.securemode"]==1 && restored.m_Defense.GetSecureMode(1)==1,"save owns Secure Pools mode instead of the profile");
        Check(menu["vrv.orders.huntmode"]==1 && restored.m_HuntMode==1,"save owns Hunt mode instead of new-game profile");
        Check(menu["vrv.orders.defenddeepness"]==60 && restored.m_DefendDeepness==60,"HNT9 save owns Deepness instead of new-game preferences");
        Check(restored.m_NewTurrets==UnitOrders::NEW_TURRET_POOLS&&menu["vrv.orders.newturrets"]==1,"HNTE save owns the new-turret job");
        Check(restored.m_Jets[3].burnLeft==2&&restored.m_Jets[3].burnTotal==8&&restored.m_Jets[3].burnUsed==6&&restored.m_Jets[3].coolLeft==17&&
            restored.m_Jets[3].coolTotal==30&&!restored.m_Jets[3].armed&&restored.m_JetShip[3]==321&&restored.m_JetCraft[3]==-1,
            "HNTG: a joining player continues each team's jet burn, its use and cooldown");
        Check(restored.m_Shields.size()==1&&restored.m_Shields.count(654)&&restored.m_Shields[654].capacity==200&&restored.m_Shields[654].points==50&&
            restored.m_Shields[654].rechargeLeft==300,"HNTH: a joining player continues every craft's shield and its recharge");
        Check(restored.m_Defense.GetSecureMode(4)==UnitDefense::SECURE_SIDE,
            "HNTI: a joining player runs every team's Secure Pools mode as the host does");
        Check(restored.m_Heal.m_OrderTurn[2]==777,"HNTJ: a joining player keeps each medic's handoff window as the host does");
        Check(restored.m_ImmediateBuild[0]==1&&restored.m_ImmediateBuild[1]==0,"save/join preserves independent producer AutoBuild switches");
        Check(restored.m_CapFullTurn==321,"HNTR: a joining player continues the AutoBuild cap wait");
        Check(restored.m_Heal.GetSettings().PatientPercent==77 && restored.m_Tail.settings.RepairPercent==24,"save owns Heal All and repair settings");
        VrvPreferences::Load(global); Check(global[6]==12 && global[7]==0 && global[8]==20 && global[VrvPreferences::MIN_SCAVENGERS]==2,"merely loading a save does not replace global preferences");
        {
            UnitOrders nativeSource;
            auto& nativeState=nativeSource.m_Jets[3];
            nativeState.burnLeft=450001;nativeState.burnTotal=600000;nativeState.burnUsed=149999;
            nativeState.coolLeft=2499984;nativeState.coolTotal=2499984;nativeState.armed=false;
            nativeSource.m_JetShip[3]=321;nativeSource.m_JetCraft[3]=-2;
            bytes.clear();Check(nativeSource.SaveTail(false),"HNTK saves exact sub-turn native Jet state");
            UnitOrders nativeRestored;cursor=0;Check(nativeRestored.LoadTail(false),"HNTK native Jet state loads");
            const auto& loaded=nativeRestored.m_Jets[3];
            Check(loaded.burnLeft==450001&&loaded.burnTotal==600000&&loaded.burnUsed==149999&&
                loaded.coolLeft==2499984&&loaded.coolTotal==2499984&&!loaded.armed&&nativeRestored.m_JetCraft[3]==-3,
                "save/join never rounds native microseconds into whole turns and marks native restore pending");
        }
        bytes=save; int originalTag; memcpy(&originalTag,bytes.data(),sizeof(originalTag));
        auto historical=save;
        Check(originalTag==kTAIL_TAG42,"HNU7 announces the landings and seat triggers after the complete HNU6 prefix");
        if(originalTag==kTAIL_TAG42) {
            // This fixture's drivable state is stubbed empty: HNU7, HNU6, HNU5 and HNU4 carry the same bytes here.
            originalTag=kTAIL_TAG41;memcpy(historical.data(),&originalTag,4);
            bytes=historical;cursor=0;UnitOrders hnu6;
            Check(hnu6.LoadTail(false)&&cursor==bytes.size(),"an HNU6 save still loads after HNU7");
        }
        Check(originalTag==kTAIL_TAG41,"HNU6 announces the driven service trucks' patients after the complete HNU5 prefix");
        if(originalTag==kTAIL_TAG41) {
            originalTag=kTAIL_TAG40;memcpy(historical.data(),&originalTag,4);
            bytes=historical;cursor=0;UnitOrders hnu5;
            Check(hnu5.LoadTail(false)&&cursor==bytes.size(),"an HNU5 save still loads after HNU6");
        }
        Check(originalTag==kTAIL_TAG40,"HNU5 announces the driven constructors' demolitions after the complete HNU4 prefix");
        if(originalTag==kTAIL_TAG40) {
            originalTag=kTAIL_TAG39;memcpy(historical.data(),&originalTag,4);
            bytes=historical;cursor=0;UnitOrders hnu4;
            Check(hnu4.LoadTail(false)&&cursor==bytes.size(),"an HNU4 save still loads after HNU5");
        }
        Check(originalTag==kTAIL_TAG39,"HNU4 announces drivable crews, pickups and rig jobs after the complete HNU3 prefix");
        if(originalTag==kTAIL_TAG39) {
            bytes.clear();Check(restored.TransferDrivable(false),"measure appended HNU4 drivable state");
            historical.resize(historical.size()-bytes.size());
            originalTag=kTAIL_TAG38;memcpy(historical.data(),&originalTag,4);
        }
        Check(originalTag==kTAIL_TAG38,"HNU3 announces Air Roll rules after the complete HNU1 prefix");
        if(originalTag==kTAIL_TAG38) {
            historical.resize(historical.size()-rollBytes);
            originalTag=0x31554E48;memcpy(historical.data(),&originalTag,4);
        }
        Check(originalTag==0x31554E48,"HNU1 announces exact Untouchable state and extended MPI rules");
        if(originalTag==0x31554E48) {
            bytes=historical;int badPolicy=-1;memcpy(bytes.data()+bytes.size()-sizeof(badPolicy),&badPolicy,sizeof(badPolicy));
            cursor=0;UnitOrders invalidParity;Check(!invalidParity.LoadTail(false),"invalid HostPolicy mask in HNU1 is rejected");
            historical.resize(historical.size()-extRulesBytes-untouchableBytes);
            originalTag=0x59544E48;memcpy(historical.data(),&originalTag,4);bytes=historical;cursor=0;
            Check(restored.LoadTail(false)&&cursor==bytes.size()&&!restored.m_UntouchableTailLoaded,
                "HNTY consumes exactly its old bytes without reading the newer extensions");
        }
        Check(originalTag==0x59544E48 && restored.m_Heal.m_TruckMode[1]==HealAll::MODE_DEFEND,"HNTY announces and restores per-truck Heal All modes");
        if(originalTag==0x59544E48) {
            bytes=historical;int badMode=9;memcpy(bytes.data()+bytes.size()-sizeof(badMode),&badMode,sizeof(badMode));
            cursor=0;UnitOrders invalidHnty;Check(!invalidHnty.LoadTail(false),"out-of-range truck mode in HNTY is rejected");
            bytes.clear();Check(restored.m_Heal.TransferTruckModes(false),"measure appended HNTY truck modes");
            historical.resize(historical.size()-bytes.size());
            originalTag=0x58544E48;memcpy(historical.data(),&originalTag,4);bytes=historical;cursor=0;
            Check(restored.LoadTail(false)&&cursor==bytes.size()&&restored.m_Heal.m_TruckMode[1]==-1,
                "HNTX consumes exactly its old bytes without reading HNTY");
        }
        Check(originalTag==0x58544E48,"HNTX announces the appended Concurrent Scrap and Min scavengers state");
        if(originalTag==0x58544E48) {
            bytes=historical;int badMin=11;memcpy(bytes.data()+bytes.size()-sizeof(badMin),&badMin,sizeof(badMin));
            cursor=0;UnitOrders invalidHntx;Check(!invalidHntx.LoadTail(false),"out-of-range Min scavengers in HNTX is rejected");
            bytes.clear();Check(restored.TransferMatchState(false),"measure appended HNTX match state");
            historical.resize(historical.size()-bytes.size());
            originalTag=0x57544E48;memcpy(historical.data(),&originalTag,4);bytes=historical;cursor=0;
            Check(restored.LoadTail(false)&&cursor==bytes.size()&&restored.m_ParallelScrap==-1&&!restored.m_MinScavengersLoaded,
                "HNTW consumes exactly its old bytes without reading HNTX");
        }
        Check(originalTag==0x57544E48,"HNTW announces the appended pocket service charges");
        if(originalTag==0x57544E48) {
            bytes.clear();Check(restored.TransferPocket(false),"measure appended pocket service charges");
            historical.resize(historical.size()-bytes.size());
            originalTag=0x56544E48;memcpy(historical.data(),&originalTag,4);bytes=historical;cursor=0;
            Check(restored.LoadTail(false)&&cursor==bytes.size()&&vrv::pocket::Pending().empty(),
                "HNTV consumes exactly its old bytes and starts pocket charges without reading the next record");
        }
        Check(originalTag==0x56544E48,"HNTV announces the appended free-bay timers");
        if(originalTag==0x56544E48) {
            bytes.clear();Check(restored.m_ServicePods.TransferState(false,[](int* data,int count){return Write(data,count);}),"measure appended free-bay timers");
            historical.resize(historical.size()-bytes.size());
            originalTag=0x55544E48;memcpy(historical.data(),&originalTag,4);bytes=historical;cursor=0;
            Check(restored.LoadTail(false)&&cursor==bytes.size()&&restored.m_ServicePods.timers.empty(),
                "HNTU consumes exactly its old bytes and starts free-bay clocks without reading the next record");
        }
        Check(originalTag==0x55544E48,"HNTU announces the appended independent Armory timers");
        if(originalTag==0x55544E48) {
            bytes.clear();Check(restored.TransferArmoryScouts(false),"measure appended Armory timers");
            historical.resize(historical.size()-bytes.size());
            originalTag=0x54544E48;memcpy(historical.data(),&originalTag,4);bytes=historical;cursor=0;
            Check(restored.LoadTail(false)&&cursor==bytes.size()&&restored.m_ArmoryScouts.timers.empty(),"HNTT consumes no Armory bytes and starts its timers fresh");
        }
        if(originalTag==0x54544E48) {
            historical.resize(historical.size()-2*sizeof(int));
            originalTag=0x53544E48;memcpy(historical.data(),&originalTag,4);bytes=historical;cursor=0;
            restored.m_HpPercent=restored.m_AmmoPercent=200;
            Check(restored.LoadTail(false)&&cursor==bytes.size()&&restored.m_HpPercent==100&&restored.m_AmmoPercent==100,
                "HNTS consumes its original bytes and clears flags left from a newer save");
        }
        Check(originalTag==0x53544E48,"HNTS announces the appended AI Jet state");
        if(originalTag==0x53544E48) {
            bytes.clear();Check(restored.TransferAiJets(false),"measure the appended AI Jet state without widening older records");
            historical.resize(historical.size()-bytes.size());
            originalTag=0x52544E48;memcpy(historical.data(),&originalTag,4);bytes=historical;cursor=0;
            UnitOrders old27;Check(old27.LoadTail(false)&&cursor==bytes.size(),"HNTR consumes exactly its original bytes without AI Jet state");
        }
        Check(originalTag==0x52544E48 && restored.ApcTailFollows(),"HNTR announces the AutoBuild cap wait and preserves the APC block");
        if(originalTag==0x52544E48) {
            historical.resize(historical.size()-sizeof(int));
            originalTag=0x51544E48;memcpy(historical.data(),&originalTag,4);bytes=historical;cursor=0;
            UnitOrders old26;Check(old26.LoadTail(false)&&cursor==bytes.size()&&old26.m_CapFullTurn==-1,
                "HNTQ reads its original layout without taking the cap-wait turn");
        }
        Check(originalTag==0x51544E48 && restored.ApcTailFollows(),"HNTQ announces satellite waypoint and RTS group state and preserves the APC block");
        if(originalTag==0x51544E48) {
            bytes.clear();Check(restored.TransferWaypoints(false),"measure the independently tagged satellite waypoint and group tail");
            historical.resize(historical.size()-bytes.size());
            originalTag=0x50544E48;memcpy(historical.data(),&originalTag,4);bytes=historical;cursor=0;
            UnitOrders old25;Check(old25.LoadTail(false)&&cursor==bytes.size(),
                "HNTP reads its original layout without taking satellite waypoint bytes");
        }
        Check(originalTag==0x50544E48 && restored.ApcTailFollows(),"HNTP announces scoped scout state and preserves the APC block");
        if(originalTag==0x50544E48) {
            bytes.clear();Check(restored.TransferScoutOrders(false),"measure the independently tagged scouting and movement tail");
            historical.resize(historical.size()-bytes.size());
            originalTag=0x4F544E48;memcpy(historical.data(),&originalTag,4);bytes=historical;cursor=0;
            UnitOrders old24;Check(old24.LoadTail(false)&&cursor==bytes.size()&&old24.m_ForcedGotoUntil[0]==0&&old24.m_ScoutPainted[1][0]==0,
                "HNTO reads its original Nav layout without taking scout or movement bytes");
        }
        if(originalTag==0x4F544E48) {
            bytes.clear();Check(restored.TransferSecureNav(false),"measure the independently tagged Nav settings tail");
            historical.resize(historical.size()-bytes.size());
            originalTag=0x4E544E48;memcpy(historical.data(),&originalTag,4);bytes=historical;cursor=0;
            UnitOrders old23;Check(old23.LoadTail(false)&&cursor==bytes.size()&&old23.m_SecureNav[0]==0&&old23.m_SecureNav[2]==0,
                "HNTN reads its exact original 74-value layout and starts Nav integration off");
        }
        if(originalTag==0x4E544E48) {
            bytes.clear();Check(restored.TransferScopedRules(false),"measure the independently tagged scoped-rule tail");
            historical.resize(historical.size()-bytes.size());
            originalTag=0x4D544E48;memcpy(historical.data(),&originalTag,4);bytes=historical;cursor=0;
            UnitOrders old22;Check(old22.LoadTail(false)&&cursor==bytes.size()&&vrv::orders::mpiDifficulty==1,
                "HNTM reads no scoped-rule bytes and retains unscaled historical multiplayer damage");
        }
        if(originalTag==0x4D544E48) {
            bytes.clear();Check(restored.TransferNetworkOrders(false),"measure the independently tagged network tail");
            historical.resize(historical.size()-bytes.size());
            originalTag=0x4C544E48;memcpy(historical.data(),&originalTag,4);bytes=historical;cursor=0;
            UnitOrders old21;Check(old21.LoadTail(false)&&cursor==bytes.size()&&old21.ApcTailFollows(),
                "HNTL loads exactly its old layout without reading a network tail");
        }
        if(originalTag==0x4C544E48) {
            historical.resize(historical.size()-2*sizeof(int));
            originalTag=0x4B544E48;memcpy(historical.data(),&originalTag,4);bytes=historical;cursor=0;
            UnitOrders old20;Check(old20.LoadTail(false)&&cursor==bytes.size()&&old20.m_ImmediateBuild[0]==0&&old20.m_ImmediateBuild[1]==0,
                "HNTK loads exactly its old layout with both new producer switches off");
        }
        if(originalTag==0x4B544E48) {
            // HNTI is HNTJ without the Heal All trucks' order turns at its end.
            historical.resize(historical.size()-HealAll::MAX_TRUCKS*sizeof(int));
            const int tag18=0x49544E48;memcpy(historical.data(),&tag18,4);bytes=historical;cursor=0;
            UnitOrders old18;Check(old18.LoadTail(false)&&cursor==bytes.size()&&old18.m_Defense.GetSecureMode(4)==UnitDefense::SECURE_SIDE&&
                old18.m_Heal.m_OrderTurn[2]==0,"HNTI loads its exact layout and reads no order turns");
            originalTag=tag18;
        }
        if(originalTag==0x49544E48) {
            // HNTH is HNTI without every team's Secure Pools mode at its end.
            historical.resize(historical.size()-MAX_TEAMS*sizeof(int));
            const int tag17=0x48544E48;memcpy(historical.data(),&tag17,4);bytes=historical;cursor=0;
            UnitOrders old17;Check(old17.LoadTail(false)&&cursor==bytes.size()&&old17.m_Shields.size()==1&&
                old17.m_Defense.GetSecureMode(4)==UnitDefense::SECURE_AGGRESSIVE,"HNTH loads its exact layout; other teams' Secure Pools modes stay the default");
            originalTag=tag17;
        }
        if(originalTag==0x48544E48) {
            // HNTG is HNTH without the shields at its end: their count, then a handle and recharge, a capacity and points each.
            historical.resize(historical.size()-(sizeof(int)+2*sizeof(int)+2*sizeof(float)));
            const int tag16=0x47544E48;memcpy(historical.data(),&tag16,4);bytes=historical;cursor=0;
            UnitOrders old16;Check(old16.LoadTail(false)&&cursor==bytes.size()&&old16.m_Shields.empty()&&old16.m_Jets[3].burnTotal==8,
                "HNTG loads its exact layout and starts every shield whole");
            originalTag=tag16;
        }
        if(originalTag==0x47544E48) {
            // HNTF is HNTG with five ints a jet: no burn length and use.
            const size_t at=historical.size()-MAX_TEAMS*7*sizeof(int);
            std::vector<int> jets(MAX_TEAMS*7); memcpy(jets.data(),historical.data()+at,jets.size()*sizeof(int));
            historical.resize(at);
            for(int t=0;t<MAX_TEAMS;++t) { const auto *b=(const unsigned char*)&jets[7*t]; historical.insert(historical.end(),b,b+5*sizeof(int)); }
            const int tag15=0x46544E48;memcpy(historical.data(),&tag15,4);bytes=historical;cursor=0;
            UnitOrders old15;Check(old15.LoadTail(false)&&cursor==bytes.size()&&old15.m_Jets[3].coolLeft==17&&old15.m_Jets[3].burnLeft==2&&
                old15.m_Jets[3].burnTotal==2&&old15.m_Jets[3].burnUsed==0,"HNTF loads its five ints a jet; a burn under way counts from what is left");
            originalTag=tag15;
        }
        if(originalTag==0x46544E48) {
            // HNTE is HNTF without the players' jets at its end.
            historical.resize(historical.size()-MAX_TEAMS*5*sizeof(int));const int tag14=0x45544E48;memcpy(historical.data(),&tag14,4);bytes=historical;cursor=0;
            UnitOrders old14;Check(old14.LoadTail(false)&&cursor==bytes.size()&&old14.ApcTailFollows()&&old14.m_NewTurrets==UnitOrders::NEW_TURRET_POOLS&&
                old14.m_Jets[3].coolLeft==0&&old14.m_JetShip[3]==0,"HNTE loads its exact layout, still has the APC block and starts every jet ready");
            originalTag=tag14;
        }
        if(originalTag==0x45544E48) {
            // HNTD is HNTE without the new-turret job at its end.
            historical.resize(historical.size()-sizeof(int));const int tag13=0x44544E48;memcpy(historical.data(),&tag13,4);bytes=historical;cursor=0;
            UnitOrders old13;Check(old13.LoadTail(false)&&cursor==bytes.size()&&old13.ApcTailFollows()&&old13.m_NewTurrets==UnitOrders::NEW_TURRET_SECURE,
                "HNTD loads its exact layout, still has the APC block and defaults new turrets to Secure Pools");
            originalTag=tag13;
        }
        if(originalTag==0x44544E48) {
            // The orders bytes of HNTD are HNTC's; the APC block is written after them by CpuDirector.
            const int tag12=0x43544E48;memcpy(historical.data(),&tag12,4);bytes=historical;cursor=0;
            UnitOrders old12;Check(old12.LoadTail(false)&&cursor==bytes.size()&&!old12.ApcTailFollows()&&old12.m_BaseNav[1]==123,
                "HNTC loads its exact layout and reads no APC block");
            originalTag=tag12;
        }
        if(originalTag==0x43544E48) {
            historical.resize(historical.size()-(sizeof(int)+MAX_TEAMS*(sizeof(Handle)+sizeof(bool)+3*sizeof(float))));
            const int tag11=0x42544E48;memcpy(historical.data(),&tag11,4);bytes=historical;cursor=0;
            UnitOrders old11;Check(old11.LoadTail(false)&&cursor==bytes.size()&&old11.m_AutoBaseNav==1,
                "HNTB loads its exact historical prefix and defaults base navigation on");
            originalTag=tag11;
        }
        if(originalTag==0x42544E48) {
            historical.resize(historical.size()-4);const int tag10=0x41544E48;
            memcpy(historical.data(),&tag10,4);bytes=historical;cursor=0;
            UnitOrders old10;Check(old10.LoadTail(false)&&cursor==bytes.size()&&old10.m_TurretDefendShare==100,
                "HNTA loads without the new share and defaults Defend Pools to100 percent");
            originalTag=tag10;
        }
        if(originalTag==0x41544E48) {
            historical.resize(historical.size()-12);const int tag9=0x39544E48;
            memcpy(historical.data(),&tag9,4);bytes=historical;cursor=0;
            UnitOrders old9;Check(old9.LoadTail(false)&&cursor==bytes.size()&&old9.m_AutoFactoryItem==8&&old9.m_AutoRecyclerItem==1,
                "HNT9 migration retains its selected producer and defaults the new independent second row");
            originalTag=tag9;
        }
        if(originalTag==0x39544E48) {
            historical.resize(historical.size()-4); const int tag8=0x38544E48;
            memcpy(historical.data(),&tag8,4); bytes=historical; cursor=0;
            UnitOrders old8; Check(old8.LoadTail(false)&&old8.m_DefendDeepness==40&&cursor==bytes.size(),"HNT8 reads no new field and defaults Deepness to40");
            originalTag=tag8;
        }
        const int tag5=0x35544E48; memcpy(bytes.data(),&tag5,sizeof(tag5));
        if(originalTag==0x36544E48) bytes.resize(bytes.size()-4);
        if(originalTag==0x37544E48) bytes.resize(bytes.size()-8);
        if(originalTag==0x38544E48) bytes.resize(bytes.size()-32); // two old settings, mode, empty dynamic header.
        cursor=0;
        UnitOrders old; Check(old.LoadTail(false),"HNT5 save without appended Auto Target still loads");
        Check(cursor==bytes.size(),"HNT5 consumes exactly its historical byte layout");
        if(originalTag==0x37544E48 || originalTag==0x38544E48) {
            bytes=historical; const int tag6=0x36544E48; memcpy(bytes.data(),&tag6,sizeof(tag6)); bytes.resize(bytes.size()-(originalTag==0x38544E48?28:4)); cursor=0;
            UnitOrders old6; Check(old6.LoadTail(false) && old6.m_AutoTarget==1,"HNT6 retains Auto Target without requiring a Secure mode record");
            Check(cursor==bytes.size(),"HNT6 consumes exactly its historical byte layout");
        } else { Check(true,"HNT6 legacy source"); Check(true,"HNT6 legacy source layout"); }
        if(originalTag==0x38544E48) {
            bytes=historical; const int tag7=0x37544E48; memcpy(bytes.data(),&tag7,sizeof(tag7)); bytes.resize(bytes.size()-24); cursor=0;
            UnitOrders old7; Check(old7.LoadTail(false) && old7.m_SecureMode==1 && old7.m_Hunt.Size()==0,"HNT7 keeps Secure Pools and starts with no Hunt cohorts");
            Check(cursor==bytes.size(),"HNT7 consumes exactly its historical byte layout");
        }
        bytes=save; bytes.pop_back(); cursor=0; UnitOrders bad;
        Check(!bad.LoadTail(false),"truncated new settings block is rejected");
    }
    ClearFile();
    {
        HoverAces h;
        auto settings=h.GetSettings(HoverAces::ENEMY);
        const int logs=hoverSettingsLogs;
        h.SetSettings(HoverAces::ENEMY,settings);
        Check(hoverSettingsLogs==logs+1,"initial default hover settings are announced once");
        for(int turn=0;turn<3600;++turn) h.SetSettings(HoverAces::ENEMY,settings);
        Check(hoverSettingsLogs==logs+1,"unchanged network hover rules do not write every turn");
        settings.Height=100;
        h.SetSettings(HoverAces::ENEMY,settings);
        Check(h.GetSettings(HoverAces::ENEMY).Height==30 && hoverSettingsLogs==logs+2,
            "changed hover settings clamp and announce immediately");
        h.SetSettings(HoverAces::ENEMY,settings);
        Check(hoverSettingsLogs==logs+2,"equivalent clamped settings do not repeat diagnostics");
        settings.On=0;
        h.SetSettings(HoverAces::ENEMY,settings);
        h.SetSettings(HoverAces::ENEMY,settings);
        Check(!h.GetSettings(HoverAces::ENEMY).On && hoverSettingsLogs==logs+3,
            "disabling hover announces once and keeps the effective rule");
        h.SetSettings(HoverAces::ALLY,settings);
        Check(hoverSettingsLogs==logs+4,"ally diagnostics have an independent first announcement");
        h.Init();h.SetSettings(HoverAces::ENEMY,h.GetSettings(HoverAces::ENEMY));
        Check(hoverSettingsLogs==logs+5,"a fresh mission announces default settings again");
    }
    {
        HoverAces h; h.PrimeInstantOptions(); menu["options.instant.bool5"]=83; menu["options.instant.bool12"]=0;
        Check(h.m_Settings[0].Bob==2&&h.m_Settings[0].Lift==6&&h.m_Settings[0].Height==12,"fresh Aces defaults use moderate bob, lift and height");
    }
    menu.clear();
    {
        HoverAces next; next.PrimeInstantOptions();
        Check(next.m_Settings[0].Chance==83 && next.m_Settings[1].On==0,"enemy and ally Hover Aces survive a fresh session");
        menu["options.instant.bool5"]=42; menu["options.instant.bool14"]=21;
        next.m_NumCraft=1;next.m_Handle[0]=42;next.m_Roll[0]=0.1f;next.m_Engaged[0]=true;next.m_Landed[0]=true;
        next.m_NativeBase[0]=2.75f;next.m_NativeOwned[0]=true;
        bytes.clear(); Check(next.Save(false),"hover save captures paused menu edits"); const auto save=bytes;
        int global[VrvPreferences::COUNT]; VrvPreferences::Load(global); global[VrvPreferences::ORDERS+1]=10; VrvPreferences::Store(global);
        menu.clear(); HoverAces loaded; bytes=save; cursor=0; Check(loaded.Load(false),"hover settings reload"); loaded.PrimeInstantOptions();
        Check(loaded.m_Settings[0].Chance==42 && loaded.m_Settings[1].Height==21,"saved Hover Aces override profile defaults");
        Check(loaded.m_Landed[0],"HVA4 keeps native landing ownership across save/join");
        Check(loaded.m_NativeBase[0]==2.75f && loaded.m_NativeOwned[0] && cursor==save.size(),
            "HVA5 keeps the original native suspension and ownership across save/join");
        bytes=save;const int oldBob=20,oldLift=30;
        memcpy(bytes.data()+(2+3)*sizeof(int),&oldBob,sizeof(int));
        memcpy(bytes.data()+(2+7)*sizeof(int),&oldLift,sizeof(int));cursor=0;
        HoverAces oldMotion;Check(oldMotion.Load(false)&&oldMotion.m_Settings[0].Bob==6&&oldMotion.m_Settings[0].Lift==12,
            "old maximum-motion saves load and clamp to the new moderate limits");
        bytes=save;const int hva4=0x34415648;memcpy(bytes.data(),&hva4,4);bytes.resize(bytes.size()-sizeof(float)-sizeof(bool));cursor=0;
        HoverAces old4;Check(old4.Load(false) && old4.m_Landed[0] && !old4.m_NativeOwned[0] && cursor==bytes.size(),
            "HVA4 reads exactly its old landing block without native suspension records");
        bytes=save;const int hva3=0x33415648;memcpy(bytes.data(),&hva3,4);bytes.resize(bytes.size()-sizeof(float)-2*sizeof(bool));cursor=0;
        HoverAces legacy;Check(legacy.Load(false) && !legacy.m_Landed[0] && cursor==bytes.size(),"HVA3 remains readable without reading a nonexistent landing block");
        bytes=save;bytes.pop_back();cursor=0;HoverAces truncated;
        Check(!truncated.Load(false) && truncated.m_NumCraft==0,"truncated HVA5 ownership records fail without partial aces");
        VrvPreferences::Load(global); Check(global[VrvPreferences::ORDERS+1]==10,"hover save loading does not overwrite session defaults");
        // Every Advanced slider at 1 (Height below its 4 m floor): the menu gets the settings back.
        for(int b=4;b<=19;++b) {char name[48];sprintf_s(name,"options.instant.bool%d",b);menu[name]=1;}
        loaded.PollInstantOptions(1);
        Check(menu["options.instant.bool6"]==loaded.m_Settings[0].Height&&loaded.m_Settings[0].Height>=4&&menu["options.instant.bool10"]>=50,
            "out-of-range menu values are replaced by the settings in force");
        Check(loaded.m_Settings[0].Chance==1,"an in-range value the menu shows is still taken");
    }
    ClearFile();
    {
        int global[VrvPreferences::COUNT]; VrvPreferences::Defaults(global); global[6]=17; VrvPreferences::Store(global);
        network=true; UnitOrders u; u.m_MenuOptions=true; u.m_OptionsPrimed=true;
        HoverAces h; h.m_PollPrimed=true; menu["vrv.orders.buildfactoryitem"]=9; menu["options.instant.bool5"]=99;
    }
    network=false; int global[VrvPreferences::COUNT]; VrvPreferences::Load(global);
    Check(global[6]==17 && global[VrvPreferences::ORDERS+1]==30,"network sessions never write local simulation preferences");
    wchar_t path[1100]; VrvPreferences::Path(path,_countof(path)); FILE *f=NULL; _wfopen_s(&f,path,L"w");
    fputs("VRV-preferences 3\nvrv.pocket.key 81\n",f);fclose(f);
    bool upgrade=false;
    Check(VrvPreferences::Load(global,nullptr,&upgrade) && upgrade && global[VrvPreferences::POCKET_KEY]==20 &&
        global[VrvPreferences::ROLL_LEFT]==81 && global[VrvPreferences::ROLL_RIGHT]==69,
        "the old Q Pod default migrates to CapsLock and Q/E belong to Air Roll");
    _wfopen_s(&f,path,L"w");fputs("VRV-preferences 3\nvrv.pocket.key 80\n",f);fclose(f);
    VrvPreferences::Load(global);
    Check(global[VrvPreferences::POCKET_KEY]==80,"migration preserves a custom Pod binding");
    global[VrvPreferences::POCKET_KEY]=81;
    global[VrvPreferences::ROLL_LEFT]=65;
    global[VrvPreferences::ROLL_ACCELERATION]=1200;
    global[VrvPreferences::ROLL_ENABLED]=0;
    global[VrvPreferences::ROLL_START_HEIGHT]=12;
    global[VrvPreferences::ROLL_RESPONSE]=260;
    Check(VrvPreferences::Store(global) && VrvPreferences::Load(global,nullptr,&upgrade) && !upgrade &&
        global[VrvPreferences::POCKET_KEY]==81 && global[VrvPreferences::ROLL_LEFT]==65 &&
        global[VrvPreferences::ROLL_ACCELERATION]==1200 &&
        global[VrvPreferences::ROLL_ENABLED]==0 && global[VrvPreferences::ROLL_START_HEIGHT]==12 &&
        global[VrvPreferences::ROLL_RESPONSE]==260,"current profiles persist keys, roll mode and response without migration");
    _wfopen_s(&f,path,L"w");
    fputs("VRV-preferences 1\noptions.instant.bool28 18\nvrv.orders.repairpercent 10\n",f);fclose(f);
    VrvPreferences::Load(global);
    Check(global[VrvPreferences::BUILD_FACTORY]==8&&global[VrvPreferences::BUILD_RECYCLER]==1&&global[VrvPreferences::BUILD_PRIORITY]==2,
        "old single-selector preferences migrate to two independent rows and the same first producer");
    Check(global[1]==25,"old profile's10-percent default migrates to the requested25-percent default");
    global[1]=10;VrvPreferences::Store(global);VrvPreferences::Load(global);
    Check(global[1]==10,"a new profile can still explicitly select10 percent without later migration overriding it");
    _wfopen_s(&f,path,L"w");
    fputs("VRV-preferences 1\noptions.instant.bool28 10\nvrv.orders.repairpercent 999\nvrv.heal.mode 1\nunknown.setting 5\n",f); fclose(f);
    VrvPreferences::Load(global);
    Check(global[6]==13 && global[1]==25 && global[9]==1,"malformed preferences keep valid fields and default invalid ones");
    // Graphics defaults: FOV 90, anisotropic filtering 16; a value the player
    // chose is kept; Auto Target is on by default.
    Check(global[VrvPreferences::FOV]==90 && global[VrvPreferences::ANISOTROPY]==16,"a profile without them gets FOV 90 and anisotropic filtering 16");
    Check(global[7]==1,"Auto Target is on by default");
    global[VrvPreferences::FOV]=75; global[VrvPreferences::ANISOTROPY]=4; VrvPreferences::Store(global);
    bool seen[VrvPreferences::COUNT]; VrvPreferences::Load(global,seen);
    Check(global[VrvPreferences::FOV]==75 && global[VrvPreferences::ANISOTROPY]==4 && seen[VrvPreferences::FOV],"the player's own FOV and filtering are kept");
    VrvPreferences::Defaults(global);
    Check(global[16]==HuntTactics::ADAPTIVE && global[9]==HealAll::MODE_BASE,
        "Defaults selects Hunt Adaptive and Heal All Base");
    {
        global[16]=HuntTactics::DESTROY;VrvPreferences::Store(global);VrvPreferences::Load(global);
        Check(global[16]==HuntTactics::DESTROY,"Destroy persists as fourth Hunt preference");
        UnitOrders source;Prime(source);Check(source.m_HuntMode==HuntTactics::DESTROY,"fresh session reads Destroy from the profile");
        bytes.clear();Check(source.SaveTail(false),"HNTR saves Destroy without a layout change");
        global[16]=HuntTactics::GROUP;VrvPreferences::Store(global);
        UnitOrders restored;cursor=0;Check(restored.LoadTail(false),"HNTQ restores Destroy");Prime(restored);
        Check(restored.m_HuntMode==HuntTactics::DESTROY && menu["vrv.orders.huntmode"]==HuntTactics::DESTROY,
            "saved Destroy overrides a different new-game profile on load/join");
        global[16]=4;VrvPreferences::Store(global);VrvPreferences::Load(global);
        Check(global[16]==HuntTactics::ADAPTIVE,"invalid fifth Hunt preference retains the established default");
        VrvPreferences::Defaults(global);
    }
    // Turret shares: 100 % by default; a profile from before New turrets
    // stored the old 50 % defaults, which become 100 %.
    Check(!strcmp(VrvPreferences::options[VrvPreferences::SECURE_SHARE].name,"vrv.orders.turretsecureshare") &&
        !strcmp(VrvPreferences::options[VrvPreferences::DEFEND_SHARE].name,"vrv.orders.turretdefendshare") &&
        global[VrvPreferences::SECURE_SHARE]==100 && global[VrvPreferences::DEFEND_SHARE]==100,"Secure Pools and Defend Pools send all turrets by default");
    _wfopen_s(&f,path,L"w");
    fputs("VRV-preferences 1\nvrv.orders.turretsecureshare 50\nvrv.orders.turretdefendshare 50\noptions.instant.bool28 13\n",f); fclose(f);
    VrvPreferences::Load(global);
    Check(global[VrvPreferences::SECURE_SHARE]==100 && global[VrvPreferences::DEFEND_SHARE]==100,"an older profile's 50 % shares become the new 100 % default");
    global[VrvPreferences::SECURE_SHARE]=50; VrvPreferences::Store(global); VrvPreferences::Load(global);
    Check(global[VrvPreferences::SECURE_SHARE]==50,"a share chosen after that stays as chosen");
    // Base calls: recycler 65 %, factory 50 %, other buildings 35 % by default;
    // a profile from before 0.3.12 with the old defaults takes the new ones once.
    VrvPreferences::Defaults(global);
    Check(!strcmp(VrvPreferences::options[VrvPreferences::HEAL_RECYCLER].name,"vrv.heal.recycler") &&
        !strcmp(VrvPreferences::options[VrvPreferences::HEAL_FACTORY].name,"vrv.heal.factory") &&
        !strcmp(VrvPreferences::options[VrvPreferences::HEAL_BUILDINGS].name,"vrv.heal.buildings") &&
        global[VrvPreferences::HEAL_RECYCLER]==65 && global[VrvPreferences::HEAL_FACTORY]==50 && global[VrvPreferences::HEAL_BUILDINGS]==35,
        "base calls default to recycler 65 %, factory 50 %, other buildings 35 %");
    _wfopen_s(&f,path,L"w");
    fputs("VRV-preferences 1\nvrv.heal.recycler 50\nvrv.heal.factory 30\nvrv.heal.buildings 0\n",f); fclose(f);
    VrvPreferences::Load(global);
    Check(global[VrvPreferences::HEAL_RECYCLER]==65 && global[VrvPreferences::HEAL_FACTORY]==50 && global[VrvPreferences::HEAL_BUILDINGS]==35,
        "an older profile's base-call defaults become the new ones");
    _wfopen_s(&f,path,L"w");
    fputs("VRV-preferences 1\nvrv.heal.recycler 65\nvrv.heal.factory 20\nvrv.heal.buildings 10\n",f); fclose(f);
    VrvPreferences::Load(global);
    Check(global[VrvPreferences::HEAL_RECYCLER]==65 && global[VrvPreferences::HEAL_FACTORY]==20 && global[VrvPreferences::HEAL_BUILDINGS]==10,
        "base-call values the player chose in an older profile are kept");
    global[VrvPreferences::HEAL_FACTORY]=30; global[VrvPreferences::HEAL_BUILDINGS]=0; VrvPreferences::Store(global); VrvPreferences::Load(global);
    Check(global[VrvPreferences::HEAL_FACTORY]==30 && global[VrvPreferences::HEAL_BUILDINGS]==0,
        "the old values chosen again after the migration stay as chosen");
    // Talkative AI: the game's taunt switch, off by default; the landing page
    // stays the last orders setting.
    VrvPreferences::Defaults(global);
    Check(!strcmp(VrvPreferences::options[VrvPreferences::TAUNTS].name,"options.play.taunts") && global[VrvPreferences::TAUNTS]==0 &&
        !strcmp(VrvPreferences::options[VrvPreferences::ORDERS-1].name,"vrv.escape.landing"),"Talkative AI is off by default");
    _wfopen_s(&f,path,L"w"); fputs("VRV-preferences 2\noptions.play.taunts 1\n",f); fclose(f);
    VrvPreferences::Load(global);
    Check(global[VrvPreferences::TAUNTS]==1,"Talkative AI switched on stays on");
    // Before a mission's first taunt (InitTaunts): the game's own switch,
    // on by default, takes the profile's choice; off without a choice.
    menu["options.play.taunts"]=1;VrvPreferences::ApplyTaunts();
    Check(menu["options.play.taunts"]==1,"a chosen Talkative AI reaches the game-start taunt");
    _wfopen_s(&f,path,L"w"); fputs("VRV-preferences 2\n",f); fclose(f);
    menu["options.play.taunts"]=1;VrvPreferences::ApplyTaunts();
    Check(menu["options.play.taunts"]==0,"the game-start taunt is silent unless Talkative AI was chosen");
    // Damage edges:70%,0.6s; service pods5%,0.1s and ammo pods off.
    VrvPreferences::Defaults(global);
    Check(!strcmp(VrvPreferences::options[VrvPreferences::HIT_FLASH].name,"vrv.view.hitflash") && global[VrvPreferences::HIT_FLASH]==70 &&
        !strcmp(VrvPreferences::options[VrvPreferences::HIT_TIME].name,"vrv.view.hittime") && global[VrvPreferences::HIT_TIME]==6 &&
        !strcmp(VrvPreferences::options[VrvPreferences::POD_FLASH].name,"vrv.view.podflash") && global[VrvPreferences::POD_FLASH]==5 &&
        !strcmp(VrvPreferences::options[VrvPreferences::POD_FLASH+1].name,"vrv.view.podtime") && global[VrvPreferences::POD_FLASH+1]==1 &&
        !strcmp(VrvPreferences::options[VrvPreferences::AMMO_FLASH].name,"vrv.view.ammoflash") && global[VrvPreferences::AMMO_FLASH]==0 &&
        VrvPreferences::HIT_TIME<VrvPreferences::SCREEN_END && VrvPreferences::SCREEN_END<VrvPreferences::ORDERS,
        "Damage edges are visible and brief; pod defaults and preference layout stay stable");
    // Jet: on, thrust 30 m/s2 for 0.8 s from below 4 m, keys Alt and none; the player's own, shown in the main menu too.
    Check(!strcmp(VrvPreferences::options[VrvPreferences::JET].name,"vrv.jet.on") && global[VrvPreferences::JET]==1 &&
        !strcmp(VrvPreferences::options[VrvPreferences::JET+1].name,"vrv.jet.thrust") && global[VrvPreferences::JET+1]==60 &&
        !strcmp(VrvPreferences::options[VrvPreferences::JET+2].name,"vrv.jet.burn") && global[VrvPreferences::JET+2]==6 &&
        !strcmp(VrvPreferences::options[VrvPreferences::JET+3].name,"vrv.jet.ground") && global[VrvPreferences::JET+3]==4 &&
        !strcmp(VrvPreferences::options[VrvPreferences::JET+4].name,"vrv.jet.cooldown") && global[VrvPreferences::JET+4]==100 &&
        VrvPreferences::JET_KEY==VrvPreferences::JET+5 &&
        !strcmp(VrvPreferences::options[VrvPreferences::JET_KEY].name,"vrv.jet.key1") && global[VrvPreferences::JET_KEY]==0x12 &&
        !strcmp(VrvPreferences::options[VrvPreferences::JET_KEY+1].name,"vrv.jet.key2") && global[VrvPreferences::JET_KEY+1]==0 &&
        VrvPreferences::JET_END==VrvPreferences::JET+7 && VrvPreferences::JET_END<VrvPreferences::ORDERS &&
        !strcmp(VrvPreferences::options[VrvPreferences::ORDERS-1].name,"vrv.escape.landing") &&
        !strcmp(VrvPreferences::options[VrvPreferences::ORDERS].name,"options.instant.bool4") &&
        !strcmp(VrvPreferences::options[VrvPreferences::GRAPHICS].name,"options.graphics.defaultfov") &&
        VrvPreferences::MenuSetting(VrvPreferences::JET+1) && VrvPreferences::MenuSetting(VrvPreferences::JET_KEY+1),
        "Jet is on by default at 60 m/s2 for 0.6 s, 10 s after a whole burn, on Alt, before the landing page");
    {
        char name[48];
        VrvPreferences::KeyName(0x7E,name,sizeof(name)); const bool f15=!strcmp(name,"F15");
        VrvPreferences::KeyName(0x12,name,sizeof(name)); const bool alt=!strcmp(name,"ALT");
        VrvPreferences::KeyName(0,name,sizeof(name)); const bool none=!strcmp(name,"-");
        VrvPreferences::KeyName(0x21,name,sizeof(name)); const bool pageUp=!strcmp(name,"PAGEUP");
        VrvPreferences::KeyName('Q',name,sizeof(name));
        Check(f15 && alt && none && pageUp && !strcmp(name,"Q"),"jet keys are named without spaces: F15, ALT, - (none), PAGEUP, Q");
    }
    _wfopen_s(&f,path,L"w"); fputs("VRV-preferences 2\nvrv.view.hitflash 0\n",f); fclose(f);
    VrvPreferences::Load(global);
    Check(global[VrvPreferences::HIT_FLASH]==0,"Hit flash switched off stays off");
    _wfopen_s(&f,path,L"w"); fputs("VRV-preferences 2\nvrv.view.hitflash 100\nvrv.view.podflash 60\nvrv.view.ammoflash 45\n",f); fclose(f);
    VrvPreferences::Load(global);
    Check(global[VrvPreferences::HIT_FLASH]==70 && global[VrvPreferences::POD_FLASH]==5 && global[VrvPreferences::AMMO_FLASH]==45,
        "an ancient default-only profile gets current edge opacity; pod migration and custom ammo remain separate");
    global[VrvPreferences::HIT_FLASH]=100; VrvPreferences::Store(global); VrvPreferences::Load(global);
    Check(global[VrvPreferences::HIT_FLASH]==100,"100 % chosen after that stays as chosen");
    // The 0.3.12 defaults (hit 25 %, service pods 10 % for 0.2 s) become the
    // 0.3.14 ones once; other values and a version 3 profile stay.
    _wfopen_s(&f,path,L"w"); fputs("VRV-preferences 2\nvrv.view.hittime 1\nvrv.view.hitflash 25\nvrv.view.podflash 10\nvrv.view.podtime 2\n",f); fclose(f);
    VrvPreferences::Load(global);
    Check(global[VrvPreferences::HIT_FLASH]==70 && global[VrvPreferences::POD_FLASH]==5 && global[VrvPreferences::POD_FLASH+1]==1,
        "a version 2 default profile gets current edge opacity and the unchanged faint pod defaults");
    _wfopen_s(&f,path,L"w"); fputs("VRV-preferences 2\nvrv.view.hittime 3\nvrv.view.hitflash 30\nvrv.view.podflash 12\nvrv.view.podtime 4\n",f); fclose(f);
    VrvPreferences::Load(global);
    Check(global[VrvPreferences::HIT_FLASH]==30 && global[VrvPreferences::POD_FLASH]==12 && global[VrvPreferences::POD_FLASH+1]==4 &&
        global[VrvPreferences::HIT_TIME]==3,"screen values the player chose in a version 2 profile are kept");
    global[VrvPreferences::HIT_FLASH]=25; global[VrvPreferences::POD_FLASH]=10; global[VrvPreferences::POD_FLASH+1]=2;
    VrvPreferences::Store(global); VrvPreferences::Load(global);
    Check(global[VrvPreferences::HIT_FLASH]==25 && global[VrvPreferences::POD_FLASH]==10 && global[VrvPreferences::POD_FLASH+1]==2,
        "25 %, 10 % and 0.2 s chosen in a version 3 profile stay as chosen");
    // The main menu's Options: Store keeps addon\VRV Menu\vrv_menu_values.cfg,
    // VRV's settings without the game's input scales.
    {
        wchar_t folder[1100], values[1200]; VrvPreferences::MenuFolder(folder,_countof(folder));
        swprintf_s(values,L"%s\\vrv_menu_values.cfg",folder);
        char text[8192]={}; _wfopen_s(&f,values,L"r"); Check(f!=NULL,"Store writes the main menu's values");
        if(f) { fread(text,1,sizeof(text)-1,f); fclose(f); }
        Check(strstr(text,"Cmd(\"vrv.view.hitflash 25\");\n")!=NULL && strstr(text,"Cmd(\"vrv.view.podtime 2\");\n")!=NULL &&
            strstr(text,"Cmd(\"vrv.orders.minscavengers 1\");\n")!=NULL &&
            strstr(text,"Cmd(\"vrv.escape.landing ")!=NULL && strstr(text,"Cmd(\"options.play.taunts ")!=NULL,
            "the main menu's values are the profile's VRV settings");
        Check(!strstr(text,"inputbind.") && !strstr(text,"options.instant.bool4 ") && !strstr(text,"options.graphics.") && !strstr(text,"vrv.menu.shown"),
            "the main menu's values leave out the input scales, hover aces, graphics and the shown mark");
        // The jet keys' names are text: bare, "-" (no key) read as a number
        // in play ("Error : (col 15) Numeric value required", 2026-10-22).
        Check(strstr(text,"Cmd(\"vrv.jet.name2 '-'\");\n")!=NULL && strstr(text,"Cmd(\"vrv.jet.name1 '")!=NULL && !strstr(text,"Cmd(\"vrv.jet.name2 -\")"),
            "the jet keys' names are quoted as the game's own cfgs quote text");
        // The next mission takes what changed there into the profile, once.
        for(int i=0;i<VrvPreferences::COUNT;++i) menu[VrvPreferences::options[i].name]=global[i];
        menu["vrv.view.hitflash"]=7; menu["vrv.heal.recycler"]=999; menu["inputbind.pitch.scale"]=9; menu["options.instant.bool5"]=77;
        menu["vrv.airroll.response"]=225;
        menu[VrvPreferences::kMENU_SHOWN]=0;
        Check(VrvPreferences::AdoptMenu()==0,"nothing is taken while the main menu's Options were not opened");
        menu[VrvPreferences::kMENU_SHOWN]=1; network=true;
        Check(VrvPreferences::AdoptMenu()==1 && menu[VrvPreferences::kMENU_SHOWN]==0,
            "a network game adopts the main menu Air Roll edit once");
        int adopted[VrvPreferences::COUNT]; VrvPreferences::Load(adopted);
        Check(adopted[VrvPreferences::ROLL_RESPONSE]==225 && adopted[VrvPreferences::HIT_FLASH]==global[VrvPreferences::HIT_FLASH] &&
            adopted[VrvPreferences::ORDERS+1]==global[VrvPreferences::ORDERS+1],
            "the network startup writes only the permitted Air Roll fields");
        network=false;
        menu[VrvPreferences::kMENU_SHOWN]=1;
        Check(VrvPreferences::AdoptMenu()==1 && menu[VrvPreferences::kMENU_SHOWN]==0,"the one valid change made there is taken");
        VrvPreferences::Load(adopted);
        Check(adopted[VrvPreferences::HIT_FLASH]==7 && adopted[VrvPreferences::HEAL_RECYCLER]==global[VrvPreferences::HEAL_RECYCLER] &&
            adopted[VrvPreferences::INPUT_PITCH]==global[VrvPreferences::INPUT_PITCH] && adopted[VrvPreferences::ORDERS+1]==global[VrvPreferences::ORDERS+1],
            "an invalid value, the input scales and the hover aces stay the profile's");
        memset(text,0,sizeof(text)); _wfopen_s(&f,values,L"r"); if(f) { fread(text,1,sizeof(text)-1,f); fclose(f); }
        Check(strstr(text,"Cmd(\"vrv.view.hitflash 7\");\n")!=NULL,"the main menu shows the taken value next time");
        Check(VrvPreferences::AdoptMenu()==0,"taken once");
        global[VrvPreferences::HIT_FLASH]=7;
        // T-990: minimum AutoBuild scavengers (0..10, default 1) travels through the main menu too.
        Check(VrvPreferences::MenuSetting(VrvPreferences::MIN_SCAVENGERS) &&
            VrvPreferences::Valid(VrvPreferences::MIN_SCAVENGERS,0) &&
            VrvPreferences::Valid(VrvPreferences::MIN_SCAVENGERS,10) &&
            !VrvPreferences::Valid(VrvPreferences::MIN_SCAVENGERS,11),"minimum scavengers is a 0..10 menu setting");
        menu["vrv.orders.minscavengers"]=4; menu[VrvPreferences::kMENU_SHOWN]=1;
        Check(VrvPreferences::AdoptMenu()==1 && menu[VrvPreferences::kMENU_SHOWN]==0,"main menu minimum scavengers edit is adopted");
        VrvPreferences::Load(adopted);
        Check(adopted[VrvPreferences::MIN_SCAVENGERS]==4,"adopted minimum scavengers value persists in profile");
        menu["vrv.orders.minscavengers"]=1; menu[VrvPreferences::kMENU_SHOWN]=1;
        Check(VrvPreferences::AdoptMenu()==1,"minimum scavengers restores default");

        Check(adopted[VrvPreferences::POCKET_AUTO]==0 && adopted[VrvPreferences::POCKET_AUTO_HP]==50 &&
            adopted[VrvPreferences::POCKET_AUTO_AMMO]==25,"automatic pod first-use defaults are Off, 50 HP and 25 ammo");
        menu["vrv.orders.portablepod"]=1;
        menu["vrv.orders.portablepodhp"]=40;
        menu["vrv.orders.portablepodammo"]=15;
        menu[VrvPreferences::kMENU_SHOWN]=1;
        Check(VrvPreferences::AdoptMenu()==3,"the main menu accepts the pod switch and both thresholds independently");
        VrvPreferences::Load(adopted);
        Check(adopted[VrvPreferences::POCKET_AUTO]==1 && adopted[VrvPreferences::POCKET_AUTO_HP]==40 &&
            adopted[VrvPreferences::POCKET_AUTO_AMMO]==15,"the profile remembers all three automatic pod settings");
        for(int i=VrvPreferences::POCKET_AUTO; i<=VrvPreferences::POCKET_AUTO_AMMO; ++i)
            menu[VrvPreferences::options[i].name]=VrvPreferences::options[i].initial;
        menu[VrvPreferences::kMENU_SHOWN]=1;
        Check(VrvPreferences::AdoptMenu()==3,"the three pod settings can be restored to defaults");
    }
    // The game's colour limit: VRV's own addon\LocalPrefs.ini, never the player's.
    {
        wchar_t prefs[1100]; VrvPreferences::LimitPath(prefs,_countof(prefs)); _wremove(prefs);
        Check(VrvPreferences::StoreLimit(20),"the colour limit is written into a new addon folder");
        char text[1024]={}; _wfopen_s(&f,prefs,L"r"); fread(text,1,sizeof(text)-1,f); fclose(f);
        Check(!strncmp(text,VrvPreferences::kLIMIT_MARK,strlen(VrvPreferences::kLIMIT_MARK)) && strstr(text,"[UserPrefs]\nMaxColorFade = 0.20\n"),
            "LocalPrefs.ini holds VRV's mark and the limit as the game's fraction");
        Check(VrvPreferences::StoreLimit(0) && VrvPreferences::StartLimit()==VrvPreferences::kGAME_FADE_LIMIT,
            "VRV's file is rewritten; one written while the game runs counts from the next start");
        Check(VrvPreferences::StartLimit(0.05f)==0.05f,"without the profile's file at the start, the limit the game found in its data");
        Check(VrvPreferences::ParseLimit("// x\r\n[UserPrefs]\r\nMaxColorFade = 0.05\r\n")==0.05f &&
            VrvPreferences::ParseLimit("[UserPrefs]\r\n")==VrvPreferences::kGAME_FADE_LIMIT,"VRV's own LocalPrefs.ini reads as 5 %, the game's empty one as its own");
        memset(text,0,sizeof(text)); _wfopen_s(&f,prefs,L"r"); fread(text,1,sizeof(text)-1,f); fclose(f);
        Check(strstr(text,"MaxColorFade = 0.01\n")!=NULL,"0 % is the limit 0.01, never 0");
        // The settings pages' start-up settings (GamePrefs.h, T-494) under the limit: each writer keeps the other's part.
        _wremove(prefs);
        Check(VrvPreferences::StoreStartup("ShowFPS = true\n",0.05f),"start-up settings make VRV's file");
        memset(text,0,sizeof(text)); _wfopen_s(&f,prefs,L"r"); fread(text,1,sizeof(text)-1,f); fclose(f);
        Check(!strncmp(text,VrvPreferences::kLIMIT_MARK,strlen(VrvPreferences::kLIMIT_MARK)) && strstr(text,"MaxColorFade = 0.05\n") &&
            strstr(text,"MaxColorFade = 0.05\n// VRV: Ctrl+. > Start-up, read as the game starts\nShowFPS = true\n"),"a new file has the limit the game found, then the start-up settings");
        Check(VrvPreferences::StoreLimit(30),"the limit written again");
        memset(text,0,sizeof(text)); _wfopen_s(&f,prefs,L"r"); fread(text,1,sizeof(text)-1,f); fclose(f);
        Check(strstr(text,"MaxColorFade = 0.30\n// VRV: Ctrl+. > Start-up, read as the game starts\nShowFPS = true\n")!=NULL,"the limit keeps the start-up settings");
        Check(VrvPreferences::StoreStartup("AudioMultiplier_WEAPON = 1.50\n",0.05f),"other start-up settings");
        memset(text,0,sizeof(text)); _wfopen_s(&f,prefs,L"r"); fread(text,1,sizeof(text)-1,f); fclose(f);
        Check(strstr(text,"MaxColorFade = 0.30\n") && strstr(text,"AudioMultiplier_WEAPON = 1.50\n") && !strstr(text,"ShowFPS"),"the start-up settings keep the limit and replace their own");
        Check(VrvPreferences::StoreStartup("",0.05f),"no start-up settings");
        memset(text,0,sizeof(text)); _wfopen_s(&f,prefs,L"r"); fread(text,1,sizeof(text)-1,f); fclose(f);
        Check(strstr(text,"MaxColorFade = 0.30\n") && !strstr(text,"Start-up"),"none under the limit");
        _wfopen_s(&f,prefs,L"w"); fputs("[UserPrefs]\nMaxColorFade = 0.5\n",f); fclose(f);
        Check(!VrvPreferences::StoreStartup("ShowFPS = true\n",0.05f),"the player's own LocalPrefs.ini takes no start-up settings");
        Check(!VrvPreferences::StoreLimit(80),"the player's own LocalPrefs.ini is never rewritten");
        memset(text,0,sizeof(text)); _wfopen_s(&f,prefs,L"r"); fread(text,1,sizeof(text)-1,f); fclose(f);
        Check(!strcmp(text,"[UserPrefs]\nMaxColorFade = 0.5\n"),"the player's own LocalPrefs.ini stays as it is");
        _wremove(prefs);
    }
    network=true;_wfopen_s(&f,path,L"w"); fputs("VRV-preferences 2\noptions.play.taunts 1\n",f); fclose(f);
    menu["options.play.taunts"]=1;VrvPreferences::ApplyTaunts();network=false;
    Check(menu["options.play.taunts"]==1,"a network game retains the player's personal taunt choice");
    // Turret Defend Deepness: 100 % by default; a version 1 profile's 40 % becomes 100 % once.
    VrvPreferences::Defaults(global);
    Check(!strcmp(VrvPreferences::options[VrvPreferences::DEFEND_DEEPNESS].name,"vrv.orders.defenddeepness") &&
        global[VrvPreferences::DEFEND_DEEPNESS]==100,"turret Defend Deepness defaults to 100 %");
    _wfopen_s(&f,path,L"w");
    fputs("VRV-preferences 1\nvrv.orders.defenddeepness 40\n",f); fclose(f);
    VrvPreferences::Load(global);
    Check(global[VrvPreferences::DEFEND_DEEPNESS]==100,"an older profile's 40 % Deepness becomes 100 %");
    global[VrvPreferences::DEFEND_DEEPNESS]=40; VrvPreferences::Store(global); VrvPreferences::Load(global);
    Check(global[VrvPreferences::DEFEND_DEEPNESS]==40,"40 % chosen after that stays as chosen");
    {
        network=false;ClearFile();menu.clear();vrv::orders::teamRules={};
        UnitOrders nav;Prime(nav);
        for(int i=0;i<4;++i)menu[VrvPreferences::options[74+i].name]=1;
        nav.m_TurnCounter+=100;nav.Options(10);nav.PersistMenuPreferences();
        VrvPreferences::Load(global);
        for(int i=0;i<4;++i) Check(global[74+i]==1&&nav.m_SecureNav[i]==1,"each Nav switch and priority persists in the player profile");
        using namespace vrv::orders;
        for(int t=0;t<16;++t) {teamRules[t].ready=1;VrvPreferences::Defaults(teamRules[t].values.data());}
        teamRules[1].values[74]=1;teamRules[1].values[75]=1;teamRules[2].values[76]=1;teamRules[2].values[77]=1;
        bytes.clear();Check(nav.SaveTail(false),"Nav settings save with distinct host and teammate preferences");
        const auto saved=bytes;teamRules={};cursor=0;UnitOrders joined;
        Check(joined.LoadTail(false)&&cursor==bytes.size(),"HNTO consumes exactly its extended save/join layout");
        for(int i=0;i<4;++i) Check(joined.m_SecureNav[i]==1,"save/join retains all four local Nav settings");
        Check(TeamValue(1,74,0)==1&&TeamValue(1,75,0)==1&&TeamValue(2,74,0)==0&&TeamValue(2,77,0)==1,
            "save/join retains independent Nav policies for each teammate");
        Check(ScopeOf(74)==OptionScope::Team&&ScopeOf(77)==OptionScope::Team&&CanEdit(74,false,false),
            "ordinary teammates can edit their own Nav settings");
        bytes.clear();Check(nav.TransferScoutOrders(false),"measure the appended scouting block before corrupting a Nav setting");
        const auto scoutBytes=bytes.size();
        bytes.clear();Check(nav.TransferWaypoints(false),"measure the appended waypoints block before corrupting a Nav setting");
        const auto waypointBytes=bytes.size();
        bytes.clear();Check(nav.TransferAiJets(false),"measure the AI Jet block before legacy corruption checks");
        const auto jetBytes=bytes.size();bytes.clear();Check(nav.TransferArmoryScouts(false),"measure the Armory timer extension before legacy corruption checks");
        const auto armoryBytes=bytes.size();bytes.clear();
        Check(nav.m_ServicePods.TransferState(false,[](int* data,int count){return Write(data,count);}),"measure the free-bay extension before legacy corruption checks");
        const auto freeBayBytes=bytes.size();
        bytes.clear();Check(nav.TransferPocket(false),"measure the pocket extension before legacy corruption checks");
        const auto pocketTailBytes=bytes.size();
        bytes.clear();Check(nav.TransferMatchState(false),"measure the HNTX match-state extension before legacy corruption checks");
        const auto matchTailBytes=bytes.size();
        bytes.clear();Check(nav.m_Heal.TransferTruckModes(false),"measure the HNTY truck-mode extension before legacy corruption checks");
        const auto truckModeTailBytes=bytes.size();
        bytes.clear();Check(nav.TransferUntouchable(false),"measure the HNU1 untouchable extension before legacy corruption checks");
        const auto untouchableTailBytes=bytes.size();
        bytes.clear();Check(nav.TransferExtendedRules(false),"measure the HNU1 extended-rules extension before legacy corruption checks");
        const auto extRulesTailBytes=bytes.size();
        bytes.clear();Check(nav.TransferAirRollRules(false),"measure the HNU2 Air Roll extension before legacy corruption checks");
        const auto laserBytes=3*sizeof(int)+jetBytes+armoryBytes+freeBayBytes+pocketTailBytes+matchTailBytes+truckModeTailBytes+untouchableTailBytes+extRulesTailBytes+bytes.size();
        bytes=saved;bytes[bytes.size()-laserBytes-waypointBytes-scoutBytes-1]=2;cursor=0;UnitOrders corrupt;
        Check(!corrupt.LoadTail(false),"invalid Nav options in the extended tail are rejected");
        bytes=saved;cursor=0;UnitOrders validAgain;Check(validAgain.LoadTail(false),"restore shared rules after the deliberately invalid load");
        nav.m_ScoutPainted[1][0]=123;nav.m_ScoutPainted[2][0]=456;
        nav.m_ScoutPaintTurn[1]=777;nav.m_ForcedGotoUntil[0]=900;nav.m_ForcedNavUntil[1]=950;
        bytes.clear();Check(nav.SaveTail(false),"scoped scout ownership and selected forced windows save");
        const auto scoutSave=bytes;cursor=0;UnitOrders scoutJoin;
        Check(scoutJoin.LoadTail(false)&&cursor==bytes.size()&&scoutJoin.m_ScoutPainted[1][0]==123&&scoutJoin.m_ScoutPainted[2][0]==456&&
            scoutJoin.m_ScoutPaintTurn[1]==777&&scoutJoin.m_ForcedGotoUntil[0]==900&&scoutJoin.m_ForcedNavUntil[1]==950,
            "a join preserves independent scout ownership, cadence and pending forced movement");
        bytes=scoutSave;bytes.pop_back();cursor=0;UnitOrders shortScout;
        Check(!shortScout.LoadTail(false),"a truncated HNTP extension refuses the save");
        bytes=scoutSave;int negative=-1;memcpy(bytes.data()+bytes.size()-laserBytes-waypointBytes-sizeof(int),&negative,sizeof(int));cursor=0;UnitOrders badScout;
        Check(!badScout.LoadTail(false),"invalid negative forced-movement windows refuse the save");
        teamRules={};
    }
    {
        network=false;ClearFile();menu.clear();vrv::orders::teamRules={};
        for(int hp : {100,130,200}) for(int ammo : {100,130,200}) {
            UnitOrders source,restored;
            vrv::doublestats::hp=hp;vrv::doublestats::ammo=ammo;
            bytes.clear();Check(source.SaveTail(false),"each DoubleStats combination saves through the production tail");
            const auto saved=bytes;cursor=0;
            Check(restored.LoadTail(false)&&cursor==bytes.size()&&restored.m_HpPercent==hp&&restored.m_AmmoPercent==ammo,
                "each independent DoubleStats flag survives the complete save layout");
            bytes=saved;bytes.pop_back();cursor=0;
            Check(!restored.LoadTail(false),"truncated DoubleStats flags reject a partial save");
            bytes.clear();cursor=0;restored.m_HpPercent=restored.m_AmmoPercent=200;
            Check(restored.LoadTail(false)&&restored.m_HpPercent==100&&restored.m_AmmoPercent==100,
                "a pre-tail legacy save clears stale DoubleStats flags");
        }
        vrv::doublestats::hp=vrv::doublestats::ammo=100;
    }
    {
        network=false;ClearFile();menu.clear();vrv::orders::teamRules={};
        UnitOrders nav;Prime(nav);
        menu["vrv.orders.secureturretnavmode"]=2;
        menu["vrv.orders.secureunitnavmode"]=1;
        nav.m_TurnCounter+=100;nav.Options(10);nav.PersistMenuPreferences();
        VrvPreferences::Load(global);
        Check(global[74]==1 && global[75]==1 && global[76]==1 && global[77]==0,
            "exclusive Near/Far UI choices persist through the existing four profile flags");
        menu["vrv.orders.secureturretnavmode"]=0;nav.RefreshEscape();
        nav.m_TurnCounter+=100;nav.Options(10);nav.PersistMenuPreferences();VrvPreferences::Load(global);
        Check(global[74]==0 && global[75]==1 && menu["vrv.orders.secureturretnavmode"]==0,
            "paused solo Off captures without discarding the remembered priority");
        bytes.clear();Check(nav.SaveTail(false),"exclusive UI choices save without changing the legacy layout");
        cursor=0;UnitOrders restored;Check(restored.LoadTail(false),"exclusive Nav choices load through the existing tail");
        menu["vrv.orders.secureturretnavmode"]=2;Prime(restored);
        Check(menu["vrv.orders.secureturretnavmode"]==0 && menu["vrv.orders.secureunitnavmode"]==1,
            "a loaded save republishes its own choices instead of a stale UI selection");
    }
    {
        // Native handles can be negative; neither save/join nor AI clocks
        // may reject those valid objects (the last game's logs contain them).
        UnitOrders source;network=false;menu["vrv.jet.ai"]=0;
        vrv::aijet::Saved ai;ai.ship=-371154210;ai.state={450000,600000,150000,2500000,2500000,false};ai.tilt={0.2f,0,-0.1f};
        vrv::aijet::captured={ai};bytes.clear();Check(source.TransferAiJets(false),"AI Jet saves a valid negative native handle");
        const auto saved=bytes;cursor=0;UnitOrders joined;
        Check(joined.TransferAiJets(true) && cursor==bytes.size() && joined.m_AiJetSave.size()==1 &&
            joined.m_AiJetSave[0].ship==ai.ship && joined.m_AiJetSave[0].state.burnLeft==450000 &&
            joined.m_AiJetSave[0].tilt.z==-0.1f && !vrv::aijet::localEnabled && menu["vrv.jet.ai"]==0,
            "AI Jet save/join retains exact fuel, bank and Off switch");
        bytes=saved;bytes.pop_back();cursor=0;Check(!joined.TransferAiJets(true),"a truncated AI Jet record refuses the save");
        bytes=saved;int badCount=4097;memcpy(bytes.data()+sizeof(int),&badCount,sizeof(int));cursor=0;
        Check(!joined.TransferAiJets(true),"corrupt AI Jet counts cannot allocate an unbounded vector");
        vrv::aijet::captured.clear();menu["vrv.jet.ai"]=1;
        Check(vrv::orders::ScopeOf(VrvPreferences::AI_JET)==vrv::orders::OptionScope::Host &&
            !vrv::orders::CanEdit(VrvPreferences::AI_JET,false,true) &&
            vrv::orders::CanEdit(VrvPreferences::AI_JET,true,false),"AI Jet is controlled by the MPI host and travels over shared rules");
    }
    {
        // T-1018: Experimental write failures must report -1 from AdoptMenu and
        // false from PollExperimental instead of silently swallowing disk errors.
        network=false;ClearFile();menu.clear();
        const std::wstring expPath=vrv::experimental::FilePath(vrv::profile::Folder());
        _wremove(expPath.c_str());
        CreateDirectoryW(expPath.c_str(),nullptr);
        menu[VrvPreferences::kMENU_SHOWN]=1;
        menu[vrv::experimental::kRAGDOLL_VAR]=1;
        menu[vrv::experimental::kRADAR_VAR]=0;
        Check(VrvPreferences::AdoptMenu()==-1,"AdoptMenu reports -1 when VRV-experimental.txt cannot be written");
        VrvPreferences::ExperimentalPrimed()=false;
        VrvPreferences::ApplyExperimental();
        menu[vrv::experimental::kRADAR_VAR]=1;
        Check(!VrvPreferences::PollExperimental(),"PollExperimental reports false when VRV-experimental.txt cannot be written");
        RemoveDirectoryW(expPath.c_str());
        menu[vrv::experimental::kRADAR_VAR]=0;
        Check(VrvPreferences::PollExperimental(),"PollExperimental succeeds once VRV-experimental.txt is writable again");
        menu[VrvPreferences::kMENU_SHOWN]=1;
        menu[vrv::experimental::kRAGDOLL_VAR]=1;
        Check(VrvPreferences::AdoptMenu()==1,"AdoptMenu returns changed count once VRV-experimental.txt is writable");
        _wremove(expPath.c_str());
    }
    {
        // T-1025: HNU1 transfers Untouchable states, extended synced MPI rules
        // (79 BUILD_DELAY, 80 AI_JET, 82 MIN_SCAVENGERS) per-team & shared, and HostPolicy mask.
        network=true;vrv::orders::teamRules={};
        VrvPreferences::Defaults(vrv::orders::rules.values.data());
        vrv::orders::rules.ready=1;
        vrv::orders::rules.values[VrvPreferences::BUILD_DELAY]=15;
        vrv::orders::rules.values[VrvPreferences::AI_JET]=0;
        vrv::orders::rules.values[VrvPreferences::MIN_SCAVENGERS]=4;
        vrv::orders::teamRules[1].ready=1;
        VrvPreferences::Defaults(vrv::orders::teamRules[1].values.data());
        vrv::orders::teamRules[1].values[VrvPreferences::BUILD_DELAY]=27;
        vrv::orders::teamRules[1].values[VrvPreferences::MIN_SCAVENGERS]=6;
        vrv::hostpolicy::Mask mask=vrv::hostpolicy::DefaultMask;
        vrv::hostpolicy::Set(mask,vrv::hostpolicy::AutoPods,false);
        vrv::hostpolicy::Set(mask,vrv::hostpolicy::HitSounds,false);
        vrv::hostpolicy::SyncSession(true,vrv::hostpolicy::Encode(mask).c_str());
        UnitOrders out;bytes.clear();
        out.m_NetworkCapFullTurn[1]=420;
        out.m_NetworkCapFullTurn[2]=990;
        vrv::untouchable::Reset();
        auto &u = vrv::untouchable::States()[77];
        u.moveSeconds=120.0;u.hasPos=true;u.x=5.0f;u.y=2.0f;u.z=-3.0f;u.lastAppliedBonus=0.10f;
        vrv::scrap::Reset();
        const double cooldown=17.25 + 1.0 / 30.0;
        vrv::scrap::Of(88).cooldown=cooldown;
        fixtureTime=200.0f;
        vrv::combat::Reset();
        const double hitTime=188.5 + 1.0 / 30.0;
        vrv::combat::NoteHit(55, 88, 40.0f, hitTime);
        vrv::combat::NoteHit(55, 99, 40.0f, 100.0); // >35s old: pruned on save
        vrv::mdm::Reset();
        vrv::mdm::Bomb bomb; bomb.handle=66; bomb.team=5; bomb.ticks=14; bomb.closestDist=22.5f; bomb.lastPos=Vector(10.0f,2.0f,-5.0f); bomb.isAi=true;
        vrv::mdm::ActiveBombs().push_back(bomb);
        const AirRollValues roll1{280, 1150, 50, 1, 0, 1, 1, 9, 20, 250},
            roll2{180, 780, 45, 0, 1, 0, 0, 12, 25, 130};
        s_RollRules[1]=roll1; s_RollRules[2]=roll2;
        Check(out.SaveTail(false),"HNU3 full tail saves cleanly");
        const auto saved=bytes;
        // Reset live globals to prove LoadTail + PostLoadTail restore everything
        // and that Reset() between LoadTail and PostLoadTail preserves Pending buffers.
        VrvPreferences::Defaults(vrv::orders::rules.values.data());
        vrv::orders::teamRules={};
        vrv::hostpolicy::SetSessionMask(vrv::hostpolicy::DefaultMask);
        vrv::untouchable::Reset();
        vrv::scrap::Reset();
        vrv::combat::Reset();
        vrv::mdm::Reset();
        cursor=0;UnitOrders in;
        Check(in.LoadTail(false)&&cursor==bytes.size(),"HNU3 full tail loads completely");
        Check(s_RollRules[1]==roll1 && s_RollRules[2]==roll2,"different players' Air Roll settings survive a join independently");
        vrv::untouchable::Reset();
        vrv::scrap::Reset();
        vrv::combat::Reset();
        vrv::mdm::Reset();
        Check(vrv::orders::rules.values[VrvPreferences::BUILD_DELAY]==15 &&
            vrv::orders::rules.values[VrvPreferences::AI_JET]==0 &&
            vrv::orders::rules.values[VrvPreferences::MIN_SCAVENGERS]==4,
            "shared extended MPI rules (79/80/82) survive HNU1 save/join");
        Check(vrv::orders::teamRules[1].values[VrvPreferences::BUILD_DELAY]==27 &&
            vrv::orders::teamRules[1].values[VrvPreferences::MIN_SCAVENGERS]==6,
            "per-team commander extended MPI rules (79/82) survive HNU1 save/join");
        Check(in.m_NetworkCapFullTurn[1]==420 && in.m_NetworkCapFullTurn[2]==990 && in.m_NetworkCapFullTurn[3]==-1,
            "per-team AutoBuild cap wait turns survive HNU1 save/join independently");
        Check(vrv::hostpolicy::SessionMask()==mask &&
            !vrv::hostpolicy::SessionEffective(vrv::hostpolicy::AutoPods) &&
            !vrv::hostpolicy::SessionEffective(vrv::hostpolicy::HitSounds) &&
            vrv::hostpolicy::SessionEffective(vrv::hostpolicy::Jet),
            "authoritative HostPolicy mask survives HNU1 save/join");
        Check(in.PostLoadTail(false) && vrv::untouchable::States().count(77)==1 &&
            vrv::untouchable::States().at(77).moveSeconds==120.0 &&
            vrv::untouchable::States().at(77).lastAppliedBonus==0.10f,
            "Untouchable state survives full HNU1 SaveTail/LoadTail/PostLoadTail round-trip exactly after Reset()");
        Check(vrv::scrap::States().count(88)==1 && vrv::scrap::States().at(88).cooldown==cooldown,
            "ScrapRestore cooldown survives HNU1 save/join exactly after Reset()");
        Check(vrv::combat::LastHits().count(88)==1 && vrv::combat::LastHits().at(88).owner==55 &&
            vrv::combat::LastHits().at(88).at==hitTime && vrv::combat::LastHits().count(99)==0,
            "recent combat hit time survives HNU1 save/join exactly and stale entries prune cleanly");
        Check(vrv::mdm::ActiveBombs().size()==1 && vrv::mdm::ActiveBombs()[0].handle==66 &&
            vrv::mdm::ActiveBombs()[0].team==5 && vrv::mdm::ActiveBombs()[0].ticks==14 &&
            std::fabs(vrv::mdm::ActiveBombs()[0].closestDist-22.5f)<1e-4f && vrv::mdm::ActiveBombs()[0].isAi,
            "in-flight AI MDM bombs survive HNU1 save/join even with intervening Reset()");
        bytes=saved;bytes.pop_back();cursor=0;UnitOrders truncated;
        Check(!truncated.LoadTail(false),"truncated HNU3 tail refuses");
        bytes.clear();Check(out.TransferAirRollRules(false),"measure HNU3 suffix for legacy load");
        const auto airRollTailBytes=bytes.size();
        bytes=saved;bytes.resize(bytes.size()-airRollTailBytes);
        std::memcpy(bytes.data(),&kTAIL_TAG37,sizeof(kTAIL_TAG37));
        s_RollRules[1]=roll1; s_RollRules[2]=roll2;
        Check(out.TransferAirRollRules(false,true),"write the archived HNU2 layout");
        cursor=0;UnitOrders legacyRoll;
        Check(legacyRoll.LoadTail(false) && cursor==bytes.size() &&
            s_RollRules[1]==AirRollValues{280,1150,50,1,0,1,1,8,15,140} &&
            s_RollRules[2]==AirRollValues{180,780,45,0,1,1,1,8,15,140},
            "HNU2 loads the old per-player values with new Air Roll defaults");
        bytes=saved;bytes.resize(bytes.size()-airRollTailBytes);
        std::memcpy(bytes.data(),&kTAIL_TAG36,sizeof(kTAIL_TAG36));
        cursor=0;UnitOrders legacy;
        Check(legacy.LoadTail(false)&&cursor==bytes.size() && s_RollRules[1]==AirRollValues{},
            "the full HNU1 record loads with default Air Roll settings");
        vrv::hostpolicy::ResetSession();
        vrv::untouchable::Reset();
        vrv::scrap::Reset();
        vrv::combat::Reset();
        vrv::mdm::Reset();
        // T-1025: MPI startup loads personal POCKET_KEY & LOD from profile without modifying simulation rules.
        ClearFile();
        int personal[VrvPreferences::COUNT]; VrvPreferences::Defaults(personal);
        personal[VrvPreferences::POCKET_KEY]='G';
        personal[VrvPreferences::LOD]=0;
        personal[VrvPreferences::BUILD_FACTORY]=9; // Commander/sim rule: must not overwrite MPI defaults
        network=false; VrvPreferences::Store(personal);
        menu.clear();
        network=true;
        UnitOrders mpiLocal;
        Check(menu[VrvPreferences::options[VrvPreferences::POCKET_KEY].name]=='G' &&
            menu[VrvPreferences::options[VrvPreferences::LOD].name]==0 &&
            menu[VrvPreferences::options[VrvPreferences::BUILD_FACTORY].name]!=9,
            "MPI startup applies local personal POCKET_KEY and LOD without leaking simulation preferences");
        network=false;

        // Pixel-sharp HUD & Menu vs bilinear toggle (Esc > Graphic):
        // persists to VRV-hudsharp.txt, fires LiveSink immediately in both IA and MPI,
        // and shows VrvEscapeGraphic directly on Esc > Graphic.
        {
            const std::wstring hsPath = vrv::hudsharp::FilePath(vrv::profile::Folder());
            _wremove(hsPath.c_str());
            VrvPreferences::HudSharpPrimed() = false;
            static int liveCalls = 0;
            static int liveLast = -1;
            liveCalls = 0; liveLast = -1;
            vrv::hudsharp::LiveSink() = [](bool on) { ++liveCalls; liveLast = on ? 1 : 0; };

            menu.clear(); activeControls.clear();
            UnitOrders hsUi;
            Check(menu[vrv::hudsharp::kVAR] == 1 && liveCalls == 1 && liveLast == 1,
                  "HUD/MapRadar/Menu pixel-sharp defaults On and notifies live sink on mission start");

            // Esc > Graphic -> VrvEscapeGraphic shown (hosts both LOD and Pixel-sharp switches).
            menu["options.entered"] = 1;
            menu["options.page"] = 1;
            menu["vrv.escape.custom"] = -1;
            activeControls.insert("|EscapeGraphic");
            hsUi.RefreshEscape();
            Check(activeControls.count("|VrvEscapeGraphic") == 1,
                  "Esc > Graphic shows VrvEscapeGraphic");

            // Toggle OFF (Bilinear) live -> updates LiveSink immediately and persists to VRV-hudsharp.txt.
            menu[vrv::hudsharp::kVAR] = 0;
            hsUi.RefreshEscape();
            Check(liveCalls == 2 && liveLast == 0 &&
                  vrv::hudsharp::LoadFromFolder(vrv::profile::Folder()).enabled == 0,
                  "Toggling HUD/MapRadar/Menu filter OFF notifies live sink and writes VRV-hudsharp.txt");

            // Reload in MPI: preserves saved OFF choice and allows live toggle back ON in MPI.
            network = true;
            VrvPreferences::HudSharpPrimed() = false;
            menu.clear(); activeControls.clear();
            UnitOrders hsMpi;
            Check(menu[vrv::hudsharp::kVAR] == 0 && liveCalls == 3 && liveLast == 0,
                  "MPI mission start preserves saved bilinear preference from VRV-hudsharp.txt");
            menu["options.entered"] = 1;
            menu["options.page"] = 1;
            menu["vrv.escape.custom"] = -1;
            activeControls.insert("|EscapeGraphic");
            menu[vrv::hudsharp::kVAR] = 1;
            hsMpi.RefreshEscape();
            Check(activeControls.count("|VrvEscapeGraphic") == 1 &&
                  liveCalls == 4 && liveLast == 1 &&
                  vrv::hudsharp::LoadFromFolder(vrv::profile::Folder()).enabled == 1,
                  "MPI Esc > Graphic shows VrvEscapeGraphic and persists live toggle back ON");

            vrv::hudsharp::LiveSink() = nullptr;
            _wremove(hsPath.c_str());
            network = false;
        }
    }
    printf("%s: %d executed settings persistence/save checks, %d failures.\n",failures?"FAIL":"PASS",checks,failures);
    return failures?1:0;
}
