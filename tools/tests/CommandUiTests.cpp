// Execute the production UI methods against a deterministic interface shim.
#include "WorldObjectIndex.h"
#include <vector>
#include <map>
#include <string>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <set>
#include <algorithm>
#include <memory>
#include <cmath>
#define private public
#include "UnitOrders.h"
#include "UnitRadio.h"
#include "EngineCommandInput.h"
#include "CommandMarker.h"
#include "EngineCommandCaption.h"
#include "EngineBuildProgress.h"
#include "EngineBuildProgressUi.h"
#undef private
#include "ControllerFixtureInit.h"
#include "EngineOrderStream.h"
#include "ConstructorScout.h"
#include "OrderFormation.h" // ApplyNetworkOrders routes the formation net tag.
// The formation order itself is proved by SatelliteOrdersTests; this fixture
// only proves the network tag reaches the controller.
void UnitOrders::ApplyFormationOrder(int, const std::vector<int>&, bool) {}
bool GetOutputPath(size_t& size,wchar_t*) {size=0;return false;}

struct Object { int team; const char *cls; bool selected; bool alive = true, player = false; int group = 0, command=0; int who=0; bool empty=false; const char *cfg = ""; float x=0.0f, z=0.0f, health=1.0f; };
static std::vector<Object> objects;
static std::map<std::string, int> values;
static std::map<std::string, bool> active;
static std::map<std::string, bool> visible;
static std::vector<std::string> commands;
static bool network;
static bool server = true;
static int players = 2;
static int world = 0;
static bool distinctWorldHandles = false;
static bool reverseObjectScan = false;
static Handle HandleFor(int sequence) { return sequence | (distinctWorldHandles ? (world + 1) << 20 : 0); }
static Object &ObjectFor(Handle h) { return objects[(h & 0xFFFFF) - 1]; }
static std::vector<Handle> roleOrders;
static std::vector<Handle> deployOrders;
static const char *row2 = "Go To Nav";
static const char *row1 = "Follow Me";
static const char *row6 = "";
static int checks, writes, activations, defended, securedUnits, securedTurrets, pods, hunted;
static int localTeamReads, selectionReads, huntTeam, huntMode, huntTPS, huntRepair;
static std::vector<Handle> huntSelection;
static int cancelledHunts, secureTeam, secureMode, secureShare;
static Handle aimed;
static std::vector<Handle> followed;
static Handle existingDefense;
static const int kPLAYER_PRIORITY = 0;
static const int kNEW_UNIT_START_SECONDS = 10; // the starting-force window, as UnitOrders.cpp
static void Check(bool Pass, const char *What)
{
	++checks;
	if(!Pass) { fprintf(stderr, "FAIL: %s\n", What); exit(1); }
}
static int IFace_GetInteger(const char *Name) { return values[Name]; }
static std::string pressedRadio;
static int pressedValue=0;
// Public185 VarInteger's setter notifies even for the same value (333a8d),
// and ICButton's variable observer replaces its in-progress value (323313).
static void IFace_SetInteger(const char *Name, int Value) {
	++writes; values[Name] = Value;
	if(pressedRadio==Name) pressedValue=Value;
}
static void IFace_Activate(const char *Name) {
	++activations; active[Name] = true;
	// Activating a custom root also activates its native-style decoration.
	if(!strncmp(Name,"VrvCommand6",11) && !strchr(Name,'.'))
		for(const char* part : {".Row.Key",".Row.Item.BG1",".Row.Item.BG2"})
			active[std::string(Name)+part]=true;
}
static void IFace_Deactivate(const char *Name) { ++activations; active[Name] = false; }
static bool IFace_IsActive(const char *Name) { return active[Name]; }
static bool IFace_IsVisible(const char *Name) { return visible[Name]; }
static void IFace_ConsoleCmd(const char *Name) {
	commands.push_back(Name);
	if(!strcmp(Name,"control.command.cancel")) vrv::input::NativeContextChanged();
}
static bool satelliteRecipe=false,satellitePlaced=false,satelliteAvailable=false,constructorRecipe=false,modEmptyScout=false;
static bool DoesFileExist(const char* name) { return (satelliteRecipe && !strcmp(name,"vrv_satellite_button.cfg")) ||
    (constructorRecipe && !_strnicmp(name,"ivrvscout",9)) ||
    (modEmptyScout && !_stricmp(name,"ivscoutm_vsr.odf")); }
static bool Vrv185PlaceSatelliteButton() { return satellitePlaced; }
// Windows' key state and foreground window, the production digit reader's
// only inputs: the fixture types into them.
static int fixtureKeys[256];
static bool foreground=true;
static int JetKeyState(int key) { return (key > 0 && key < 256) ? fixtureKeys[key] : 0; }
static bool GameWindowForeground() { return foreground; }
static const char *row3 = "";
static const char *row7 = "", *row8 = "", *rowTilde = "";
static const char *GetBZCCLocalizedString(const char *Prefix, const char *Key) {
	if(strcmp(Prefix,"CommandPanel")) return nullptr;
	if(!strcmp(Key,"MODE_MORPH_SETDEPLOYED")) return "Morphen erzwingen";
	if(!strcmp(Key,"MODE_MORPH_SETUNDEPLOYED")) return "EntMorphen erzwingen";
	return nullptr;
}
static void IFace_GetString(const char *Name, char *Out, int Size) { strncpy_s(Out, Size, !strcmp(Name,"control.command.item~.text")?rowTilde:
	!strcmp(Name,"control.command.item1.text")?row1:!strcmp(Name,"control.command.item6.text")?row6:
	!strcmp(Name,"control.command.item7.text")?row7:!strcmp(Name,"control.command.item8.text")?row8:
	!strcmp(Name,"control.command.item3.text")?row3:row2, _TRUNCATE); }
static bool IsNetworkOn() { return network; }
bool Read(void*,int) {return false;} // Runtime-load failure still retires old UI requests.
static bool ImServer() { return server; }
static int CountPlayers() { return players; }
static int GetCurWorld() { return world; }
static int GetLocalPlayerTeamNumber() { ++localTeamReads; return 1; }
static bool remoteThug=false;
static int GetCommanderTeam(int team) {return remoteThug && team==2 ? 1 : team;}
static int GetTeamNum(Handle h) { return ObjectFor(h).team; }
static int GetGroup(Handle h) { return ObjectFor(h).group; }
static Handle GetPlayerHandle(int) { return HandleFor(1); }
static bool IsTeamAllied(int a,int b) {return a==b;}
static bool IsVisibleTo(Handle,int) {return true;}
static void SetUserTarget(int,Handle) {}
// This fixture has one human team; the teamplay query only has to exist for
// the sliced IsHumanTeam to compile, and it reports no alliance.
static bool IsTeamplayOn() { return false; }
static int GetFirstAlliedTeam(int t) { return t; }
static int GetLastAlliedTeam(int t) { return t; }
static int fixtureScrap = 40;
static int GetScrap(int) { return fixtureScrap; }
static bool IsSelected(Handle h) { ++selectionReads; return ObjectFor(h).selected; }
static bool IsAround(Handle h) { const int seq=h & 0xFFFFF; return seq>0 && (size_t)seq<=objects.size() && h==HandleFor(seq); }
static Handle GetHandle(int sequence) { return sequence>0 && (size_t)sequence<=objects.size() ? HandleFor(sequence) : 0; }
static bool IsAlive2(Handle h) { return IsAround(h) && ObjectFor(h).alive; }
static bool IsPowered(Handle h) { return IsAlive2(h); }
static bool CanEnterSatelliteFromField() { return satelliteAvailable; }
static bool IsPlayer(Handle h) { return ObjectFor(h).player; }
static Handle GetLocalUserSelectHandle() { return aimed; }
static bool IsCraftButNotPerson(Handle h) { return ObjectFor(h).cls && strcmp(ObjectFor(h).cls,"CLASS_BUILDING")!=0; }
static bool IsCraftOrPerson(Handle h) { return IsCraftButNotPerson(h); }
static bool IsBuilding(Handle h) { return ObjectFor(h).cls && !strcmp(ObjectFor(h).cls,"CLASS_BUILDING"); }
static Handle nearestEnemyHandle = 0;
static Handle GetNearestEnemy(Handle,bool,bool,float) { return nearestEnemyHandle; }
// Production UpdateFighter ranks targets (combat > service > building > pilot);
// this MPI/UI fixture keeps its pre-ranking nearest-enemy oracle.
static Handle PriorityEnemyNear(int,const Vector&,float Range,Handle h) { return GetNearestEnemy(h,true,false,Range); }
static void Follow(Handle h,Handle player,int priority) { Check(player==HandleFor(1) && priority==0,"Follow uses player's craft at manual priority"); followed.push_back(h); }
enum { Get_GOClass, Get_CFG };
enum { CMD_NONE, CMD_GO, CMD_FOLLOW, CMD_ATTACK, CMD_SERVICE, CMD_HUNT, CMD_DEFEND,
	CMD_GET_REPAIR, CMD_GET_RELOAD, CMD_RESCUE, CMD_RECYCLE, CMD_STOP, CMD_SCAVENGE,
	CMD_DEPLOY, CMD_UNDEPLOY, CMD_UPGRADE, CMD_BUILD, CMD_DROPOFF };
static Handle GetCurrentWho(Handle h) {return ObjectFor(h).who?HandleFor(ObjectFor(h).who):0;}
static float enemyShot=1,forcedWhere=0,fixtureAmmo=1.0f;
static int reactiveAttacks=0;
static float GetLastEnemyShot(Handle) {return enemyShot;}
static float GetMaxAmmo(Handle) {return 1.0f;}
static float GetAmmo(Handle) {return fixtureAmmo;}
static Handle GetWhoShotMe(Handle) {return HandleFor(1);}
static Vector GetCurrentCommandWhere(Handle) {return Vector(forcedWhere,0,0);}
static void GetPosition(Handle,Vector& p) {p=Vector();}
static Vector GetPosition(Handle h) { const auto &o=ObjectFor(h); return Vector(o.x,0.0f,o.z); }
static Vector GetFront(Handle) {return Vector(0,0,1);}
static bool levelSite=true;
static float TerrainFindFloor(float,float) {return 15.0f;}
static bool TerrainGetHeightAndNormal(const Vector&,float& floor,Vector& normal,bool) {
	floor=15.0f;normal=Vector(0,levelSite?1.0f:0.5f,0);return true;
}
static std::string nativeBuildProduct;
static Vector nativePlacement;
static bool constructorHasListedSlot = false;
struct CachedODFInfo {
	bool exists = false;
	float buildTime = 0.0f;
	char buildItems[11][48] = {};
	char upgradedBuildItems[11][48] = {};
};
static const CachedODFInfo *GetCachedODFInfo(const char *cfg) {
	static CachedODFInfo rigInfo, scoutInfo;
	rigInfo = CachedODFInfo{};
	scoutInfo = CachedODFInfo{};
	if(!cfg) return nullptr;
	if(!_stricmp(cfg, "ivcons_vsr") && constructorHasListedSlot) {
		rigInfo.exists = true;
		strcpy_s(rigInfo.buildItems[8], "ivrvscoutv");
		return &rigInfo;
	}
	if(!_stricmp(cfg, "ivrvscoutv") || !_stricmp(cfg, "ivscoutm_vsr")) {
		scoutInfo.exists = true;
		scoutInfo.buildTime = 10.0f;
		return &scoutInfo;
	}
	return nullptr;
}
static Vector lastGotoSite;
static int gotoCalls = 0, stopCalls = 0;
static std::string spawnedFallbackOdf;
static void Goto(Handle rig, const Vector &site, int priority) {
	Check(priority == 0, "Constructor fallback Goto uses player priority");
	++gotoCalls;
	lastGotoSite = site;
	ObjectFor(rig).command = CMD_GO;
}
static void Stop(Handle rig, int priority) {
	Check(priority == 0, "Constructor fallback Stop uses player priority");
	++stopCalls;
	ObjectFor(rig).command = CMD_STOP;
}
static void AddScrap(int, int delta) { fixtureScrap += delta; }
static Handle BuildObject(const char *odf, int team, const Vector &) {
	spawnedFallbackOdf = odf ? odf : "";
	objects.push_back({team, "CLASS_WINGMAN", false, true, false, 0, CMD_NONE, 0, false, spawnedFallbackOdf.c_str()});
	return HandleFor(static_cast<int>(objects.size()));
}
static void Build(Handle rig,const char* product,int priority) {
	Check(priority==0,"Constructor uses native Build at player priority");
	nativeBuildProduct=product;ObjectFor(rig).command=CMD_BUILD;
}
static void Dropoff(Handle rig,const Vector& site,int priority) {
	Check(priority==0 && ObjectFor(rig).command==CMD_BUILD,"site follows native Build on the next turn");
	nativePlacement=site;ObjectFor(rig).command=CMD_DROPOFF;
}
static void Attack(Handle,Handle,int) {++reactiveAttacks;}
bool UnitOrders::UpdateFighterFight(int,int,int) {return false;}
Handle HealAll::FieldMedic(Handle) const {return 0;}
static void SetCommand(Handle h, int command, int priority) {
	if(command==CMD_DEPLOY) {Check(priority==0,"AutoDeploy uses manual priority");deployOrders.push_back(h);ObjectFor(h).command=command;return;}
	if(command==CMD_DEFEND) {
		Check(priority==kPLAYER_PRIORITY && !strcmp(ObjectFor(h).cls,"CLASS_TURRETTANK"),
			"native Defend fallback targets a turret at player priority");
		ObjectFor(h).command=command;
		return;
	}
	const bool scavenger=!strcmp(ObjectFor(h).cls,"CLASS_SCAVENGER") || !strcmp(ObjectFor(h).cls,"CLASS_SCAVENGERH");
	Check((command == CMD_HUNT || (scavenger && command == CMD_SCAVENGE)) && priority == 0,
		"new scavengers Scavenge and other role orders enter Hunt at player priority");
	if(!strcmp(ObjectFor(h).cls,"CLASS_APC")) return; // Native APC can consume unsupported Hunt before the next dispatch tick.
	roleOrders.push_back(h);
	ObjectFor(h).command=command;
}
static int RequestApcRaid(void*,int,const std::vector<Handle>& units) {
	for(Handle h:units) {roleOrders.push_back(h);ObjectFor(h).command=CMD_GO;}
	return static_cast<int>(units.size());
}
static int GetCurrentCommand(Handle h) {return ObjectFor(h).command;}
static bool IsSquadCraft(Handle) {return false;}
static bool IsDeployed(Handle) {return false;}
static bool HasPilot(Handle h) {return !ObjectFor(h).empty;}
static void RemovePilotAI(Handle h) {ObjectFor(h).empty=true;}
static bool GetObjInfo(Handle h, int info, char *Out) {
	const auto &obj = ObjectFor(h);
	strcpy_s(Out, 64, (info == Get_CFG && obj.cfg && obj.cfg[0]) ? obj.cfg : obj.cls);
	return true;
}
#include "RecyclerDeploy.h"
static void CleanODFName(char*) {}
static bool GetODFStringInherited(const char*,const char *section,const char *key,char *out,size_t size) {
	// Recyclers have an original CraftClass deploy acknowledgement but no
	// VRV-silenced ODF override. A generic fallback would synthesize it twice.
	if(!strcmp(section,"CraftClass")&&!strcmp(key,"user1Msg")) { strcpy_s(out,size,"deployed.wav"); return true; }
	out[0]='\0'; return false;
}
static bool GetAllGameObjectHandles(size_t &Count, Handle *Out)
{
	Count = objects.size();
	if(Out) for(size_t i = 0; i < Count; ++i) Out[i] = HandleFor((int)(reverseObjectScan ? Count - i : i + 1));
	return true;
}
static bool IsClass(const char *Class, const char *Name) { return _stricmp(Class, Name) == 0; }
static bool IsFighterClass(const char *Class);
static bool IsTurretCraft(Handle h) { return IsClass(ObjectFor(h).cls, "CLASS_TURRETTANK"); }
static float CraftSpeed(Handle) { return 24.0f; }
static bool IsHeavyCraft(const char *, float) { return false; }
static void VrvLog(const char *, ...) {}
static float GetHealth(Handle h) { return ObjectFor(h).health; }
static float DistanceXZ(const Vector &a, const Vector &b) { return std::hypot(a.x - b.x, a.z - b.z); }
static std::vector<Handle> restoredPickupOrders;
void UnitOrders::RestorePreviousOrder(Handle h) { restoredPickupOrders.push_back(h); }
static void AddToMessagesBox(const char *) {}
static void ShowVrvMessage(const char *) {}
static std::vector<std::string> audioMessages;
static int AudioMessage(const char *msg, bool = false) { audioMessages.push_back(msg); return 1; }
static std::map<Handle, int> medicModes;
HealAll::HealAll() { memset(this, 0, sizeof(*this)); for(int t=0;t<MAX_TRUCKS;++t) m_TruckMode[t]=-1; }
void HealAll::SetTruckMode(Handle h, int Mode) { medicModes[h] = Mode; }
UnitDefense::UnitDefense() { InitDefenseFixture(*this); m_TurretSecureShare = 50; }
bool UnitDefense::StartDefend(Handle) { ++defended; return true; }
static bool turretPlacementAvailable=true;
bool UnitDefense::StartBaseTurret(Handle,int depth,bool computer) { Check(depth>=10&&depth<=100,"turret Defend carries valid Deepness"); Check(!computer,"player orders never start a computer turret's Defend"); if(!turretPlacementAvailable)return false; ++defended; return true; }
void UnitDefense::Cancel(Handle h) {if(h==existingDefense) existingDefense=0;}
bool UnitDefense::HasJob(Handle h) const {return h==existingDefense;}
int UnitDefense::StartSecureUnits(int team, const Handle *, int Count, const Handle *, int) { secureTeam=team; secureMode=GetSecureMode(team); secureShare=GetTurretSecureShare(); securedUnits += Count; return Count; }
int UnitDefense::StartSecureTurrets(int team, const Handle *, int Count, const Handle *, int, int) { secureTeam=team; secureMode=GetSecureMode(team); secureShare=GetTurretSecureShare(); securedTurrets += Count; return Count; }
UnitOrders::UnitOrders() { InitOrdersFixture(*this); m_PanelMode = -1; m_ReactiveGoto = 1; m_Tail.settings.RepairPercent = 10; m_TurretSecureShare = 50; m_DefendDeepness=40;
    for(auto& state:m_NetworkAuto) {state=NetworkAutomation{};state.build.producer=2;state.build.item=3;}
	
	
}
UnitOrders::~UnitOrders() {}
UnitRadio::UnitRadio() { memset(this, 0, sizeof(*this)); }
enum { DLL_TEAM_SLOT_RECYCLER };
static bool podAvailable=true;
static Handle GetObjectByTeamSlot(int team,int) {
    for(size_t i=0;i<objects.size();++i) if(objects[i].team==team && !strcmp(objects[i].cls,"CLASS_RECYCLER")) return HandleFor((int)i+1);
    return 0;
}
static bool PodODF(Handle h,char *out,size_t size) {if(!h || !podAvailable)return false;strcpy_s(out,size,"ispserv");return true;}
static void TellOwner(Handle,const char *) {++pods;}
void UnitOrders::FlushOptions() {}
void UnitOrders::ShowBuildNames() {}
void UnitOrders::UpdateBuildProgress() {}
void UnitOrders::StackIntoSameGroup(Handle) {}
static std::vector<std::pair<Handle,int>> regrouped;
void UnitOrders::RegroupBoarded(Handle h,int before) { regrouped.push_back({h,before}); }
bool UnitOrders::NeedScrapKeeper(int,Handle,int) const { return false; }
bool HuntTactics::HasJob(Handle) const {return false;}
void HuntTactics::Cancel(Handle) { ++cancelledHunts; }
int HuntTactics::Start(int team,const std::vector<Handle>& units,int mode,int,int tps,UnitDefense&,int repair,const HealAll*) {
	hunted+=(int)units.size(); huntTeam=team; huntMode=mode; huntTPS=tps; huntRepair=repair; huntSelection=units;
	return (int)units.size();
}
namespace vrv {namespace gameprefs {static float keepCommandMenu=0,gotoModePref=2.f;static float LiveValue(const char *key){return !strcmp(key,"command.keepopen")?keepCommandMenu:!strcmp(key,"command.gotomode")?gotoModePref:0.f;}}}
#include "VrvPreferences.h"
static bool IsHumanTeam(int);
namespace vrv { namespace satrts { inline bool IsSatelliteActive() { return false; }
	inline void DescribeNativeSelection(char *out, size_t size) { if(out && size) out[0] = 0; } } }
// The panel role helpers live outside the sliced functions, so the fixture
// repeats them exactly as UnitOrders.cpp defines them (T-711).
static int PanelRole(Handle h)
{
	if(!h || !IsAround(h) || !IsAlive2(h) || IsPlayer(h)) return 0;
	const char *cls=ObjectFor(h).cls;
	if(IsFighterClass(cls)) return 3;
	if(IsTurretCraft(h)) return 11;
	if(!strcmp(cls,"CLASS_SERVICE")||!strcmp(cls,"CLASS_SERVICEH")) return 16;
	if(!strcmp(cls,"CLASS_SCAVENGER")||!strcmp(cls,"CLASS_SCAVENGERH")) return 32;
	if(!strcmp(cls,"CLASS_RECYCLER")) return 4;
	if(vrv::recycler::Vehicle(h)) return 128;
	if(!strcmp(cls,"CLASS_APC")) return 64;
	return 0;
}
static unsigned HuntRoleBit(int Role) { return Role==3?1u:Role==11?2u:Role==16?4u:Role==32?8u:16u; }
static bool IsPerson(Handle) { return false; }
// T-1081 drivable craft (DrivableCraft.h): the Pick Me Up row 8 for one
// selected constructor or service truck, Repair row 7 for one constructor,
// and the network tags 11/12/13; T-1082 tag 14 (Z upgrade, X demolish).
static const int kDRIVABLE_RIG_BUILD_TAG = 11;
static const int kDRIVABLE_PICKUP_TAG = 12;
static const int kDRIVABLE_REPAIR_TAG = 13;
static const int kDRIVABLE_STRUCTURE_TAG = 14;
namespace vrv { namespace drivable {
enum Kind { NONE = 0, RIG, APC, BOMBER, ARTILLERY, SERVICE };
static const int kITEMS = 10;
inline Kind KindOf(Handle h)
{
	if(!h || !IsAround(h)) return NONE;
	const char *cls = ObjectFor(h).cls;
	if(!cls) return NONE;
	if(!strcmp(cls, "CLASS_CONSTRUCTIONRIG") || !strcmp(cls, "CLASS_CONSTRUCTIONRIGT")) return RIG;
	if(!strcmp(cls, "CLASS_APC")) return APC;
	if(!strcmp(cls, "CLASS_BOMBER")) return BOMBER;
	if(!strcmp(cls, "CLASS_ARTILLERY")) return ARTILLERY;
	if(!strcmp(cls, "CLASS_SERVICE") || !strcmp(cls, "CLASS_SERVICEH")) return SERVICE;
	return NONE;
}
inline bool NeedsPickupRow(Kind kind) { return kind == RIG; }
} }
static int pickupRequests = 0, pickupsApplied = 0, rigBuildsApplied = 0;
void UnitOrders::RequestPickup(int) { ++pickupRequests; }
void UnitOrders::ApplyPickup(int, Handle, int) { ++pickupsApplied; }
void UnitOrders::ApplyRigBuild(int, Handle, int, int) { ++rigBuildsApplied; }
static int repairRequests = 0, repairsApplied = 0;
void UnitOrders::RequestRepair(int) { ++repairRequests; }
void UnitOrders::ApplyRepair(int, Handle, Handle, int) { ++repairsApplied; }
static int structuresApplied = 0;
void UnitOrders::ApplyRigStructure(int, Handle, Handle, int, int) { ++structuresApplied; }
static bool autoPocketAvailable = true;
static std::vector<int> autoPocketThresholds;
static bool AutoPocketReady(Handle craft, int hp, int ammo)
{
	autoPocketThresholds={craft,hp,ammo};
	return autoPocketAvailable;
}
#include "mpi_ui_impl.inc"
#include "native_commands_impl.inc"
void UnitOrders::ApplyWaypointNetPacket(int, const vrv::satrts::WaypointPlanner::NetPacket &) {}
static std::vector<int> pocketNetTeams;
void UnitOrders::ApplyPocketNetAction(int team) { pocketNetTeams.push_back(team); }
static std::vector<Handle> autoPocketUses;
void UnitOrders::ApplyPocketAction(Handle craft, bool localAudio)
{
	Check(!localAudio,"a synced remote Portable Service Pod stays local to its owner");
	autoPocketUses.push_back(craft);
}
static int runtimeReleases,killfeedReleases;
static bool cosmeticReleaseOrder=true;
static void ReleaseWorkshopRuntimeData() {cosmeticReleaseOrder=cosmeticReleaseOrder&&killfeedReleases>runtimeReleases;++runtimeReleases;}
namespace vrv { namespace killfeed { static void Release(){++killfeedReleases;} } }
// EditorWheel.h: the wheel's thread leaves with the mission (T-457).
static int wheelStops;
namespace vrv { namespace editorwheel { static void Stop() {++wheelStops;} } }
// HudCursor.h: so does the HUD layout panel's cursor thread (T-468).
static int cursorStops;
namespace vrv { namespace hudcursor { static void Stop() {++cursorStops;} } }
struct instantMission {void PostRun();};
struct Strategy02 {void PostRun();};
#include "mission_postrun_impl.inc"

static void CheckRows(UnitOrders &UI, int Mask, const char *What)
{
	UI.UpdateCommandPanel();
	const bool podOn = (UI.m_Tail.podTeam == GetLocalPlayerTeamNumber());
	const bool expected9Off = ((Mask & 4) != 0) && !podOn;
	const bool expected9On = ((Mask & 4) != 0) && podOn;
	Check(UI.m_PanelMode == Mask && active["VrvCommand7"] == ((Mask & 1) != 0) &&
		active["VrvCommand8"] == ((Mask & 2) != 0) && active["VrvCommand9"] == expected9Off &&
		active["VrvCommand9On"] == expected9On && active["VrvCommand6"] == ((Mask & 1) != 0 && !(Mask & 8) && !IncompatibleHuntSelection(1)) &&
		active["VrvCommand6Turret"] == ((Mask & 8) != 0) && active["VrvCommand6Medic"] == ((Mask & 16) != 0) &&
		active["VrvCommand8Medic"] == ((Mask & 16) != 0) && active["VrvCommand7Medic"] == ((Mask & 16) != 0) &&
		active["VrvCommand6Scavenger"] == ((Mask & 32) != 0) && active["VrvCommand6Apc"] == ((Mask & 64) != 0), What);
}

int main()
{
	{
		auto owner=std::make_unique<UnitOrders>();
		objects={{1,"CLASS_BUILDING",false}};
		owner->m_SatelliteTerminal=HandleFor(1);
		satelliteRecipe=satelliteAvailable=true;
		visible["|BasePanel"]=visible["|BasePanel.Base4"]=active["|BasePanel.Base4"]=true;
		owner->UpdateCommandPanel();
		Check(!active["|VrvSatellite"] && active["|BasePanel.Base4"],"failed placement leaves native slot available");
		satellitePlaced=true;
		owner->UpdateCommandPanel();
		Check(active["|VrvSatellite"] && !active["|BasePanel.Base4"],"powered terminal activates the single top-bar Satellite icon");
		objects[0].alive=false;
		owner->UpdateCommandPanel();
		Check(!active["|VrvSatellite"] && !active["VrvCommand4Satellite"],"losing the terminal hides the Satellite icon");
		satelliteRecipe=satelliteAvailable=satellitePlaced=false;
		objects.clear();active.clear();visible.clear();
	}
	// Exercise the actual UI publisher, including native MPI group toggles
	// and member selection. Simulation-world refreshes cannot overwrite it.
	{
		auto markerOwner=std::make_unique<UnitOrders>();auto& markerUi=*markerOwner;
		for(bool mpi:{false,true}) for(int slot=1;slot<=10;++slot) {
			network=mpi;visible["|CommandPanel"]=true;
			objects={{1,"CLASS_WINGMAN",true,true,false,slot-1},{2,"CLASS_WINGMAN",true}};
			markerUi.UpdateCommandPanel();
			Check(vrv::marker::selectedSlot==slot,"own selected member publishes its exact F-slot in IA and MPI");
			const int uiLocalReads=localTeamReads,uiSelectionReads=selectionReads;
			objects[0].selected=false;markerUi.UpdateCommandPanel(false);
			Check(localTeamReads==uiLocalReads && selectionReads==uiSelectionReads,
				"simulation refresh cannot sample local producer selection for the progress fill");
			Check(vrv::marker::selectedSlot==slot,"simulation refresh leaves local marker selection intact");
			markerUi.UpdateCommandPanel();
			Check(vrv::marker::selectedSlot==0,"foreign selection cannot retain a stale number");
		}
		network=true;objects={{1,"CLASS_WINGMAN",false,true,false,9}};
		values["control.group.select10"]=1;markerUi.UpdateCommandPanel();
		Check(vrv::marker::selectedSlot==10,"MPI native toggle selects F10 without script selection bits");
		values["control.group.select10"]=0;
		objects={{1,"CLASS_WINGMAN",true,true,false,1},{1,"CLASS_WINGMAN",true,true,false,2}};
		markerUi.UpdateCommandPanel();Check(vrv::marker::selectedSlot==0,"mixed groups keep the native box");
		objects[1].group=1;markerUi.UpdateCommandPanel();
		Check(vrv::marker::selectedSlot==2,"several members of one group share its number");
		objects[1].group=-1;markerUi.UpdateCommandPanel();
		Check(vrv::marker::selectedSlot==0,"ungrouped selection keeps native box");
		visible["|CommandPanel"]=false;markerUi.UpdateCommandPanel();
		Check(vrv::marker::selectedSlot==0,"closed panel clears local marker number");
		objects.clear();values.clear();visible.clear();active.clear();network=false;
	}
	for(size_t i=0;i<sizeof(commandCRC)/sizeof(commandCRC[0]);++i) commandCRC[i]=100+static_cast<unsigned long>(i);
#ifdef FIXTURE_CONSTRUCTOR_SCOUT
	{
		auto owner=std::make_unique<UnitOrders>();
		owner->m_HealVars=true;
		owner->m_ReactiveGoto=false;
		constructorRecipe=true;
		objects={{1,"CLASS_CONSTRUCTIONRIGT",true,true,false,0,CMD_NONE,0,false,"ivcons_vsr"}};
		visible["|CommandPanel"]=visible["|CommandPanel.Command3"]=true;
		row3="Build";
		owner->UpdateCommandPanel();
		Check(active["VrvCommand6Scout"] && vrv::input::RowListed(6),"root Constructor has Build Empty Scout on 6");
		// Primary path: rig's [ConstructionRigClass] lists the empty scout (slot 8) ->
		// opens native Build submenu and triggers slot 8 so Recycler buildTime & placement run.
		constructorHasListedSlot = true;
		commands.clear();
		NativeCommandInput(commandCRC[1]);
		owner->ApplyTacticalInput(10);
		Check(!commands.empty() && commands.front()=="control.command.item3.trigger",
			"digit 6 opens native Build menu when rig lists an empty scout slot");
		owner->ApplyTacticalInput(10);
		Check(commands.size()>=2 && commands.back()=="control.command.item8.trigger",
			"next turn triggers the listed empty scout slot for native placement and buildTime");
		// Direct build-list / already-open Build submenu: no "Build" caption,
		// slot 8 already shows Empty Scout -> triggers slot 8 directly without item3.
		row3="Power Generator";row8="Empty Scout";
		commands.clear();
		owner->UpdateCommandPanel();
		NativeCommandInput(commandCRC[1]);
		owner->ApplyTacticalInput(10);
		Check(commands.size()==1 && commands.front()=="control.command.item8.trigger",
			"direct build-list rig triggers listed empty scout slot without clicking item3");
		row3="Build";row8="";
		// Fallback path: mod rig with all slots full (no listed empty scout) drives to
		// level ground, waits Recycler buildTime, spends 20 scrap and spawns empty scout.
		constructorHasListedSlot = false;
		fixtureScrap = 40;
		gotoCalls = 0; stopCalls = 0; spawnedFallbackOdf.clear();
		objects[0].command=CMD_NONE;
		constructorRecipe=false;modEmptyScout=true;
		owner->m_ConstructorScoutPending=0;owner->UpdateCommandPanel();NativeCommandInput(commandCRC[1]);owner->ApplyTacticalInput(10);
		Check(gotoCalls==1 && std::string(owner->m_ConstructorScoutFallbackOdf)=="ivscoutm_vsr",
			"runtime empty scout fallback drives rig to clear level site");
		objects[0].command=CMD_NONE;gotoCalls=0;owner->m_ConstructorScoutFallbackRig=0;owner->m_ConstructorScoutFallbackDoneTurn=0;
		constructorRecipe=true;modEmptyScout=false;
		owner->UpdateCommandPanel();NativeCommandInput(commandCRC[1]);owner->ApplyTacticalInput(10);
		Check(gotoCalls==1 && std::string(owner->m_ConstructorScoutFallbackOdf)=="ivrvscoutv" &&
			lastGotoSite.y>15.0f && lastGotoSite.z>0,
			"private alias fallback picks a raised level site ahead of the rig");
		owner->m_LastTPS = 10;
		owner->m_TurnCounter = 100;
		owner->ApplyTacticalInput(10); // arrives (dist <= 24m) and starts buildTime timer (10s * 10tps = 100 turns)
		Check(stopCalls>=1 && spawnedFallbackOdf.empty() && fixtureScrap==40,
			"fallback waits Recycler buildTime instead of spawning instantly");
		owner->m_TurnCounter = 200;
		owner->ApplyTacticalInput(10);
		Check(spawnedFallbackOdf=="ivrvscoutv" && fixtureScrap==20 && !HasPilot(HandleFor(static_cast<int>(objects.size()))),
			"fallback spends 20 scrap and spawns an empty scout after Recycler buildTime");
		objects[0].command=CMD_NONE;
		owner->m_ConstructorScoutDeliveries.push_back(HandleFor(static_cast<int>(objects.size())));
		owner->ApplyTacticalInput(10);
		Check(!HasPilot(HandleFor(static_cast<int>(objects.size()))),"the construction delivery is empty after native pilot attachment");
		objects[0].command=CMD_NONE;
		levelSite=false;gotoCalls=0;owner->m_ConstructorScoutFallbackRig=0;
		owner->UpdateCommandPanel();NativeCommandInput(commandCRC[1]);owner->ApplyTacticalInput(10);
		Check(gotoCalls==0 && owner->m_ConstructorScoutFallbackRig==0,"Constructor refuses terrain too steep for the scout");
		row3="Service Bay";visible["|CommandPanel.Command6"]=true;
		owner->UpdateCommandPanel();
		Check(!active["VrvCommand6Scout"] && !vrv::input::RowListed(6),"the stock Build submenu keeps its own sixth item");
		// Upgrade submenu with fewer than 6 upgradeable structures (Command6 hidden,
		// rows showing "Extractor 302m" etc.): must NOT inject Build Empty Scout on slot 6!
		visible["|CommandPanel.Command6"]=false;
		visible["|CommandPanel.Command2"]=true;
		row1="Extractor 302m";row2="Extractor 348m";row3="Extractor 368m";
		owner->UpdateCommandPanel();
		Check(!active["VrvCommand6Scout"] && !vrv::input::RowListed(6),
			"Constructor Upgrade submenu with < 6 structures never shows Build Empty Scout on slot 6");
		// Explicit Upgrade submenu header on item~ also suppresses Build Empty Scout.
		row1="Build";row2="Go To Nav";row3="Upgrade";
		rowTilde="Upgrade";
		owner->UpdateCommandPanel();
		Check(!active["VrvCommand6Scout"] && !vrv::input::RowListed(6),
			"Upgrade submenu header on item~ suppresses Build Empty Scout");
		rowTilde="";
		// MPI: the row is available when the constructors' projected/native Build
		// list carries Empty Scout; digit 6 opens the native Build placement UI,
		// which the engine transports as a normal native Build command.
		row1="Follow Me";row2="Go To Nav";row3="Build";
		constructorRecipe=true;constructorHasListedSlot=true;modEmptyScout=false;
		network=true;world=0;fixtureScrap=40;commands.clear();
		objects={{1,"CLASS_CONSTRUCTIONRIGT",true,true,false,0,CMD_NONE,0,false,"ivcons_vsr"}};
		visible["|CommandPanel"]=visible["|CommandPanel.Command2"]=visible["|CommandPanel.Command3"]=true;
		row2="Go To Nav";row3="Build";row6="";row7="";row8="";
		players=1;
		owner->m_ConstructorScoutOffer=0;owner->m_ConstructorScoutPending=0;owner->m_ConstructorScoutMenuRig=0;
		owner->UpdateCommandPanel();
		Check(active["VrvCommand6Scout"] && vrv::input::RowListed(6),
			"MPI Constructor with a native Empty Scout build slot exposes row 6");
		NativeCommandInput(commandCRC[1]);
		owner->ApplyTacticalInput(10);
		Check(!commands.empty() && commands.front()=="control.command.item3.trigger",
			"MPI digit 6 opens the native Build menu through the same UI adapter");
		owner->ApplyTacticalInput(10);
		Check(commands.size()>=2 && commands.back()=="control.command.item8.trigger",
			"MPI next turn triggers the listed Empty Scout slot for native placement and buildTime");
		// MPI direct fallback (third-party rig with no Empty Scout in its ten
		// build slots) is refused instead of mutating local-only state.
		constructorRecipe=false;constructorHasListedSlot=false;modEmptyScout=true;
		row2="Go To Nav";row3="Build";row8="Empty Scout";
		objects={{1,"CLASS_CONSTRUCTIONRIGT",true,true,false,0,CMD_NONE,0,false,"ivcons_vsr"}};
		owner->m_ConstructorScoutOffer=0;owner->m_ConstructorScoutPending=0;owner->m_ConstructorScoutMenuRig=0;
		owner->m_ConstructorScoutFallbackRig=0;owner->m_ConstructorScoutFallbackDoneTurn=0;
		owner->UpdateCommandPanel();
		Check(!active["VrvCommand6Scout"],"MPI Constructor without a listed Empty Scout slot hides the fallback-only row");
		gotoCalls=0;spawnedFallbackOdf.clear();
		NativeCommandInput(commandCRC[1]);owner->ApplyTacticalInput(10);
		Check(gotoCalls==0 && owner->m_ConstructorScoutFallbackRig==0 && spawnedFallbackOdf.empty(),
			"MPI never runs the local-only BuildObject fallback");
		network=false;world=0;players=2;
		row1="Follow Me";row2="Go To Nav";row3="";constructorRecipe=false;constructorHasListedSlot=false;levelSite=true;fixtureScrap=40;
		objects.clear();visible.clear();active.clear();vrv::input::NativeContextChanged();
	}
#endif
	for(int i=0;i<8;++i) commandContextCRC[i]=1000+i;
	for(bool mpi:{false,true}) for(int key:{6,7,8}) for(bool timerBeforeDigit:{false,true}) {
		UnitOrders selectionUi;selectionUi.m_HealVars=true;
		network=mpi;server=true;players=1;world=1;distinctWorldHandles=true;
		row2="Go To Nav";row6="";
		visible["|CommandPanel"]=visible["|CommandPanel.Command2"]=true;
		objects.assign(9,{1,"CLASS_WINGMAN",true});
		selectionUi.ClearTacticalInput();selectionUi.UpdateCommandPanel();
		NativeCommandInput(commandContextCRC[0]); // ~: native list opens immediately.
		row2="Scout";
		if(timerBeforeDigit) selectionUi.PollTacticalInput(true);
		const auto beforeCommands=commands.size();const int beforeOrders=hunted+defended+securedUnits;
		NativeCommandInput(commandCRC[key-5]); // The native handler selects this member.
		for(auto &object:objects) object.selected=false;
		objects[key-1].selected=true;row2="Go To Nav";
		world=0;selectionUi.ApplyTacticalInput(10);
		Check(hunted+defended+securedUnits==beforeOrders&&commands.size()==beforeCommands,
			"F4 tilde 6/7/8 selects a member without issuing an old squad order or closing the panel");
		world=1;selectionUi.PollTacticalInput(true);
		Check(active["VrvCommand7"]&&active["VrvCommand8"],"the selected member's commands remain available after its real UI refresh");
		selectionUi.ClearTacticalInput();
	}
	for(bool mpi:{false,true}) for(int key:{6,7,8}) {
		UnitOrders selectionUi;selectionUi.m_HealVars=true;
		network=mpi;players=1;world=1;distinctWorldHandles=true;
		objects.assign(9,{1,"CLASS_WINGMAN",true});row2="Go To Nav";
		selectionUi.ClearTacticalInput();selectionUi.UpdateCommandPanel();
		NativeCommandInput(commandCRC[key-5]); // Genuine order, then a new member list.
		NativeCommandInput(commandContextCRC[0]);row2="Scout";
		const auto beforeCommands=commands.size();const int beforeOrders=hunted+defended+securedUnits;
		world=0;FlushTacticalMenuClose();selectionUi.ApplyTacticalInput(10);FlushTacticalMenuClose();
		Check(hunted+defended+securedUnits==beforeOrders+9,"a context change preserves the genuine order already accepted for its squad");
		Check(commands.size()==beforeCommands,"an older accepted order cannot close the newly opened member list");
		selectionUi.ClearTacticalInput();
	}
	// A delayed retry from a previous row press must not close a later page.
	CloseTacticalMenu(vrv::input::PanelEpoch());
	Check(MenuCloseRequest(),"a current row press schedules its deferred close retry");
	NativeCommandInput(commandContextCRC[0]);
	const auto beforeRetry=commands.size();FlushTacticalMenuClose();
	Check(commands.size()==beforeRetry&&!MenuCloseRequest(),"opening tilde retires an older pending close without closing the new page");
	CloseTacticalMenu(vrv::input::PanelEpoch());
	const auto beforeValidRetry=commands.size();FlushTacticalMenuClose();FlushTacticalMenuClose();
	Check(commands.size()==beforeValidRetry+1&&!MenuCloseRequest(),"a close retry still runs once when the player has not changed pages");
	CloseTacticalMenu(vrv::input::PanelEpoch());UnitOrders::ClearTacticalInput();
	const auto beforeResetRetry=commands.size();FlushTacticalMenuClose();
	Check(commands.size()==beforeResetRetry,"mission reset discards pending UI closes");
	network=false;players=2;world=0;distinctWorldHandles=false;objects.clear();commands.clear();
	row2="Go To Nav";
	hunted=defended=securedUnits=0;
	network=true; distinctWorldHandles=true; world=2;
	UnitRadio::ObserveSelection({HandleFor(42)});
	world=0;
	Check(SelectedForRadio(HandleFor(42)),"MPI radio resolves selection across visual and simulation handles");
	Check(!SelectedForRadio(HandleFor(43)),"MPI radio does not claim unselected autonomous units");
	UnitRadio::ObserveSelection({});
	Check(!SelectedForRadio(HandleFor(42)),"deselection clears the local radio bridge");
	network=false; distinctWorldHandles=false;
	struct Limit { const char *name; int min, max, initial; };
	const Limit sliders[] = {
		{ "vrv.orders.repairpercent", 1, 50, 25 }, { "vrv.orders.podseconds", 5, 15, 10 },
		{ "vrv.orders.turretsecureshare", 10, 100, 100 }, { "vrv.heal.recycler", 0, 95, 65 },
		{ "vrv.heal.factory", 0, 95, 50 }, { "vrv.heal.buildings", 0, 95, 35 },
		{ "vrv.heal.share", 10, 100, 50 }, { "vrv.heal.patient", 50, 100, 90 }
	};
	for(const Limit &limit : sliders)
	{
		for(int invalid : { INT_MIN, limit.min - 1, limit.max + 1, INT_MAX })
		{
			values[limit.name] = invalid;
			NormalizeMenuSliders();
			Check(values[limit.name] == limit.initial, "corrupt slider value resets to its default before rendering");
		}
		for(int valid : { limit.min, limit.initial, limit.max })
		{
			values[limit.name] = valid;
			const int previousWrites = writes;
			NormalizeMenuSliders();
			Check(values[limit.name] == valid && writes == previousWrites, "valid slider setting survives without a write");
		}
	}
	UnitOrders ui;
	ui.SetAirRaidHandler(RequestApcRaid,&roleOrders);
	visible["|CommandPanel"] = visible["|CommandPanel.Command2"] = true;
	objects.push_back({ 1, "CLASS_WINGMAN", true });
	CheckRows(ui, 3, "combat selection exposes Defend 7 and Secure Pools 8");
	ui.PanelKey(6, 10);
	Check(hunted == 1, "6 dispatches the captured combat selection to Hunt");
	for(int i = 1; i < 512; ++i) objects.push_back({1, "CLASS_WINGMAN", true});
	ui.PanelKey(6, 10);
	Check(hunted == 513, "command-panel Hunt dispatches all 512 selected craft without legacy-array truncation");
	objects.resize(1);
	ui.PanelKey(7, 10);
	Check(defended == 1 && commands.back() == "control.command.cancel", "7 starts Defend for the selected combat craft");
	ui.PanelKey(8, 10);
	Check(securedUnits == 1 && commands.back() == "control.command.cancel", "8 starts Secure Pools for the selected combat craft");
	const int previousActivations = activations;
	for(int i = 0; i < 100; ++i) ui.UpdateCommandPanel();
	Check(activations == previousActivations, "stable selection never toggles rows on later simulation ticks");
	objects[0].cls = "CLASS_MORPHTANK";
	ui.m_HealVars = true;
	row7 = "Force Morph";
	row8 = "Force UnMorph";
	visible["|CommandPanel.Command7"] = visible["|CommandPanel.Command8"] = true;
	active["|CommandPanel.Command7.Item.Text"] = active["|CommandPanel.Command8.Item.Text"] = true;
	CheckRows(ui, 3, "Scion combat units get the tactical rows even when native morph rows are visible");
	Check(!active["|CommandPanel.Command7.Item.Text"] && !active["|CommandPanel.Command8.Item.Text"],
		"Force Morph and Unmorph captions cannot overlap Defend and Secure Pools");
	{
		const int beforeDefend=defended, beforeSecure=securedUnits;
		Check(NativeCommandInput(commandCRC[2]),"Defend consumes the native Force Morph trigger");
		ui.ApplyTacticalInput(10);
		Check(defended==beforeDefend+1 && commands.back()=="control.command.cancel","physical Defend runs and closes its own panel");
		row7="Unlock Morph";
		ui.UpdateCommandPanel();
		Check(NativeCommandInput(commandCRC[2]),"Defend also consumes the native Unlock Morph trigger");
		Check(NativeCommandInput(commandCRC[3]),"Secure Pools consumes the native Force UnMorph trigger");
		ui.ApplyTacticalInput(10);
		Check(defended==beforeDefend+2 && securedUnits==beforeSecure+1,"both Scion tactical orders reach world zero");
		defended=beforeDefend;
		securedUnits=beforeSecure;
		row7="Morphen erzwingen";row8="EntMorphen erzwingen";
		ui.UpdateCommandPanel();
		Check(NativeCommandInput(commandCRC[2]) && NativeCommandInput(commandCRC[3]),"localized Scion morph captions have the same exclusion");
		vrv::input::TakeQueuedKeys();
		row7="Native order";row8="Another native order";
		ui.UpdateCommandPanel();
		Check(!NativeCommandInput(commandCRC[2]) && !NativeCommandInput(commandCRC[3]),"unrelated native captions under tactical rows pass through");
		vrv::input::TakeQueuedKeys();
		row7="Force Morph";row8="Force UnMorph";
	}
	visible["|CommandPanel.Command7"] = visible["|CommandPanel.Command8"] = false;
	ui.UpdateCommandPanel();
	Check(!NativeCommandInput(commandCRC[2]) && !NativeCommandInput(commandCRC[3]),"stale hidden morph captions do not block native dispatch");
	vrv::input::TakeQueuedKeys();
	row2 = "Nav Bravo";
	CheckRows(ui, 0, "nav submenu remains accessible");
	visible["|CommandPanel.Command7"] = visible["|CommandPanel.Command8"] = true;ui.UpdateCommandPanel();
	Check(active["|CommandPanel.Command7.Item.Text"] && active["|CommandPanel.Command8.Item.Text"],
		"native navigation rows restore both captions when tactical ownership ends");
	Check(!NativeCommandInput(commandCRC[2]) && !NativeCommandInput(commandCRC[3]) && vrv::input::TakeQueuedKeys()==0,
		"visible nav digits retain native dispatch even if old morph captions linger");
	row7=row8="";
	ui.ClearTacticalInput();
	ui.m_HealVars = false;
	visible["|CommandPanel.Command7"] = visible["|CommandPanel.Command8"] = false;
	ui.PanelKey(8, 10);
	Check(commands.back() == "control.command.item8.trigger", "nav entry 8 remains a native command");
	row2 = "Go To Nav";
	visible["|CommandPanel.Command2"] = false;
	CheckRows(ui, 0, "stale Go To Nav caption on a hidden native row cannot expose orders");
	visible["|CommandPanel.Command2"] = true;
	// A medic and a scavenger keep their own 6 caption (Heal All, Find Pool) in
	// a local game too; only producers have nothing to order.
	for(const auto &role : std::vector<std::pair<const char*,int>>{{"CLASS_SERVICE",16},{"CLASS_SERVICEH",16},
		{"CLASS_SCAVENGER",32},{"CLASS_SCAVENGERH",32},{"CLASS_FACTORY",0},{"CLASS_ARMORY",0},
		{"CLASS_CONSTRUCTIONRIG",0},{"CLASS_CONSTRUCTIONRIGT",0},{"CLASS_POWERPLANT",0}})
	{
		objects[0].cls = role.first;
		CheckRows(ui, role.second, "local medics and scavengers keep their own 6 order; producers receive no tactical rows");
		const int oldDefended = defended, oldSecured = securedUnits;
		ui.PanelKey(7, 10); ui.PanelKey(8, 10); ui.PanelKey(9, 10);
		Check(defended == oldDefended && securedUnits == oldSecured && pods == 0 &&
			commands.back() == "control.command.item9.trigger", "noncombat keys forward to native production/commands exactly once");
	}
	objects[0].cls = "CLASS_RECYCLER";
	visible["|CommandPanel.Command7"] = visible["|CommandPanel.Command8"] = true;
	CheckRows(ui, 4, "recycler keeps production 7 and 8, puts Auto Pod on 9");
	ui.PanelKey(9, 10);
	Check(pods == 1, "recycler 9 toggles Auto Pod");
	visible["|CommandPanel.Command9"] = true;
	ui.UpdateCommandPanel();
	Check(!active["VrvCommand9"] && !active["VrvCommand9On"] && ui.m_AutoPodUseKey0 &&
		(active["VrvCommand0Pod"] || active["VrvCommand0PodOn"]),
		"a real native production item 9 is never covered; Auto Pod moves to free slot 0 while AutoBuild uses F");
	ui.PanelKey(9, 10);
	Check(pods == 1 && commands.back() == "control.command.item9.trigger", "real native row 9 keeps its original action");
	visible["|CommandPanel.Command0"] = true;
	CheckRows(ui, 0, "when both native production items 9 and 0 exist, neither is covered");
	visible["|CommandPanel.Command7"] = visible["|CommandPanel.Command8"] = visible["|CommandPanel.Command9"] = visible["|CommandPanel.Command0"] = false;
	objects[0].cls = "CLASS_TURRETTANK";
	CheckRows(ui, 11, "turret exposes Defend, Secure Pools and Defend Pools");
	ui.PanelKey(8, 10);
	Check(securedTurrets == 1, "turret 8 starts Secure Pools");
	objects[0].cls = "CLASS_APC";
	CheckRows(ui, 64, "APC selection shows Air Raid on row 6, and nothing on 7 or 8");
	{
		const size_t beforeRaid = roleOrders.size();
		ui.PanelKey(6, 10);
		Check(roleOrders.size() == beforeRaid + 1, "APC 6 gives the Air Raid order without a native row");
	}
	row6 = "Air Raid"; visible["|CommandPanel.Command6"] = true;
	ui.UpdateCommandPanel();
	Check(!active["VrvCommand6Apc"], "a native Air Raid row is reused, never drawn twice");
	row6 = ""; visible["|CommandPanel.Command6"] = false;
	objects[0].cls = "CLASS_WINGMAN";
	objects.push_back({1, "CLASS_SERVICE", true});
	CheckRows(ui, 0, "mixed medic/combat selection has no incompatible tactical rows");
	objects[1].cls = "CLASS_TURRETTANK";
	CheckRows(ui, 3, "mixed turret/combat selection exposes Defend and Secure Pools");
	ui.PanelKey(8, 10);
	Check(securedTurrets == 2 && securedUnits == 2, "mixed compatible selection dispatches to each supported role");
	objects.pop_back();
	objects[0].team = 2;
	CheckRows(ui, 0, "enemy selection exposes no local tactical orders");
	objects[0].team = 1;
	objects[0].selected = false;
	CheckRows(ui, 0, "closed selection exposes no tactical rows");
	active["VrvCommand7"] = active["VrvCommand8"] = active["VrvCommand9"] = true;
	CheckRows(ui, 0, "wrongly activated controls are hidden even when cached mode remains zero");
	objects[0].selected = true;
	visible["|CommandPanel"] = false;
	CheckRows(ui, 0, "hidden native panel hides every independent row");
	visible["|CommandPanel"] = true;
	ui.m_ReactiveGoto = 0;
	CheckRows(ui, 0, "missions without VRV orders leave the panel native");
	ui.m_ReactiveGoto = 1;
	network = true;
	CheckRows(ui, 0, "unfinished network transport never advertises a wrong local order");
	players = 1;
	server = false;
	CheckRows(ui, 0, "a client cannot assume sole-host input authority");
	server = true;
	CheckRows(ui, 3, "sole MPI host exposes combat Hunt, Defend and Secure Pools");
	ui.PanelKey(6, 10); ui.PanelKey(7, 10); ui.PanelKey(8, 10);
	Check(hunted == 514 && defended == 2 && securedUnits == 3, "sole-host combat rows execute their real handlers");
	// A nav beacon (a production building) can share the selection with combat
	// craft in play; it must not wipe their rows or refuse their order (T-711).
	objects.push_back({1, "CLASS_NAVBEACON", true});
	CheckRows(ui, 3, "a selected nav beacon does not hide the combat rows");
	{
		const int oldDefended = defended;
		ui.PanelKey(7, 10);
		Check(defended == oldDefended + 1, "7 defends the combat craft despite the selected nav beacon");
		objects[0].cls = "CLASS_NAVBEACON";
		CheckRows(ui, 0, "a nav beacon alone exposes no tactical rows");
		objects[0].cls = "CLASS_WINGMAN";
	}
	objects.pop_back();
	for(const auto &role : std::vector<std::pair<const char*,int>>{{"CLASS_TURRETTANK",11},
		{"CLASS_SERVICE",16},{"CLASS_SERVICEH",16},{"CLASS_SCAVENGER",32},{"CLASS_SCAVENGERH",32},{"CLASS_APC",64}})
	{
		objects[0].cls = role.first;
		CheckRows(ui, role.second, "MPI role6 caption matches the selected unit role");
		const size_t previous = roleOrders.size();
		ui.PanelKey(6, 10);
		Check(roleOrders.size() == previous + 1 && roleOrders.back() == 1 && commands.back() == "control.command.cancel",
			"MPI role6 changes the selected unit order and closes the selection");
	}
	objects[0].cls = "CLASS_RECYCLER";
	CheckRows(ui, 4, "sole MPI host exposes Recycler Auto Pod 9");
	const int previousPods = pods;
	ui.PanelKey(9, 10);
	Check(pods == previousPods + 1, "sole-host recycler 9 toggles Auto Pod");
	objects[0].cls = "CLASS_TURRETTANK";
	row2 = "Nav Bravo";
	CheckRows(ui, 0, "MPI role6 does not cover a navigation submenu");
	row2 = "Go To Nav";
	players = 2;
	CheckRows(ui, 0, "joining second player immediately removes sole-host tactical inputs");
	const size_t previousRoleOrders = roleOrders.size();
	ui.RoleOrderSelected(10);
	Check(roleOrders.size() == previousRoleOrders, "role6 cannot mutate simulation after another player joins");
	// The engine keeps selection in a visual world. Queue the complete event
	// there, then apply from lockstep after local selection has disappeared.
	objects = {{1,"CLASS_WINGMAN",true}};
	players=1; world=1;
	values["vrv.orders.hunttrigger"]=1;
	const int beforeBridgeHunt=hunted;
	ui.PollTacticalInput();
	Check(hunted==beforeBridgeHunt && SoloTacticalQueue().size()==1 && values["vrv.orders.hunttrigger"]==0,
		"visual callback captures once without changing simulation");
	ui.PollTacticalInput();
	Check(SoloTacticalQueue().size()==1,"repeated visual callbacks do not duplicate one input");
	objects[0].selected=false; world=0;
	ui.ApplyTacticalInput(20);
	Check(hunted==beforeBridgeHunt+1 && huntTPS==20 && SoloTacticalQueue().empty(),
		"lockstep applies the captured cohort without consulting current selection");
	ui.ApplyTacticalInput(20);
	Check(hunted==beforeBridgeHunt+1,"a captured input is applied exactly once");
	for(const char* role:{"CLASS_TURRETTANK","CLASS_SERVICE","CLASS_SCAVENGER"}) {
		objects={{1,role,true}}; world=2; values["vrv.orders.hunttrigger"]=1;
		const auto before=roleOrders.size();
		ui.PollTacticalInput();
		Check(roleOrders.size()==before && SoloTacticalQueue().size()==1,"role6 capture leaves the visual world unchanged");
		objects[0].selected=false;world=0;ui.ApplyTacticalInput(10);
		Check(roleOrders.size()==before+1,"lockstep applies each typed role6 snapshot");
	}
	objects={{1,"CLASS_WINGMAN",true}}; world=1; values["options.instant.bool30"]=1;
	ui.PollTacticalInput(); const int beforeJoined=defended;
	players=2;world=0;ui.ApplyTacticalInput(10);
	Check(defended==beforeJoined && SoloTacticalQueue().empty(),"a joining client revokes queued sole-host input");
	players=1;world=1;values["options.instant.bool30"]=1;ui.PollTacticalInput();
	objects[0].team=2;world=0;ui.ApplyTacticalInput(10);
	Check(defended==beforeJoined,"ownership changes invalidate a captured command before mutation");
	objects={{1,"CLASS_SCAVENGER",true}};world=1;values["vrv.orders.hunttrigger"]=1;ui.PollTacticalInput();
	UnitOrders::ClearTacticalInput();world=0;const auto beforeReset=roleOrders.size();ui.ApplyTacticalInput(10);
	Check(roleOrders.size()==beforeReset,"mission reset cannot replay a stale visual input");
	objects={{1,"CLASS_WINGMAN",true}};world=0;values["vrv.orders.hunttrigger"]=1;ui.PollTacticalInput();
	Check(SoloTacticalQueue().empty(),"lockstep callback never captures local selection as visual input");
	values["vrv.orders.hunttrigger"]=0;
	objects={{1,"CLASS_WINGMAN",false,true,false,1},{1,"CLASS_WINGMAN",false,true,false,2},
		{1,"CLASS_SERVICE",false,true,false,3},{2,"CLASS_WINGMAN",false,true,false,1}};
	values["control.group.select2"]=values["control.group.select3"]=1;
	world=1;values["vrv.orders.hunttrigger"]=1;
	const int beforeGroups=hunted;
	vrv::motion::trace.Reset(true);
	ui.PollTacticalInput();
	Check(SoloTacticalQueue().size()==1,
		"native MPI group toggles capture the union of selected friendly groups without script-selection bits");
	const auto request=SoloTacticalQueue()[0].diagnosticRequest;
	Check(request!=0,"captured production UI request has a local diagnostic correlation identity");
	values["control.group.select2"]=values["control.group.select3"]=0;
	world=0;ui.ApplyTacticalInput(10);
	Check(hunted==beforeGroups+2 && huntSelection==std::vector<Handle>({1,2}),"group snapshot is unaffected by later UI selection changes");
	{
		vrv::motion::Batch observed;vrv::motion::trace.Drain(observed,true);int correlated=0;
		for(int i=0;i<observed.count;++i) if(observed.events[i].kind==vrv::motion::Kind::Request && observed.events[i].request==request) ++correlated;
		Check(correlated==3,"actual UI capture, authority application and result retain one diagnostic request id");
	}
	vrv::motion::trace.Reset(false);
	// Internet MPI uses different engine slots for the same sequence in each
	// world. The old same-handle fixture concealed the real Workshop failure.
	distinctWorldHandles=true;
	for(int visualWorld : {1,2})
	{
		objects={{1,"CLASS_WINGMAN",true},{1,"CLASS_WINGMAN",true}};
		world=visualWorld; values["vrv.orders.hunttrigger"]=1;
		const Handle visualHandle=HandleFor(1); const int before=hunted;
		ui.PollTacticalInput();
		Check(SoloTacticalQueue().size()==1,"collector queues one event from either visual world");
		objects[0].selected=objects[1].selected=false;world=0;
		Check(!IsAround(visualHandle),"fixture rejects the captured visual handle in simulation");
		ui.ApplyTacticalInput(30);
		Check(hunted==before+2 && huntSelection==std::vector<Handle>({HandleFor(1),HandleFor(2)}) && huntTPS==30,
			"both visual worlds resolve the complete selection to simulation handles at30 TPS");
	}
	for(const char* role : {"CLASS_TURRETTANK","CLASS_SERVICE","CLASS_SCAVENGER"})
	{
		objects={{1,role,true}};world=2;values["vrv.orders.hunttrigger"]=1;
		ui.PollTacticalInput();world=0;const auto before=roleOrders.size();ui.ApplyTacticalInput(30);
		Check(roleOrders.size()==before+1 && roleOrders.back()==HandleFor(1),"each role order resolves to its simulation-world handle");
	}
	objects={{1,"CLASS_WINGMAN",true},{1,"CLASS_WINGMAN",true}};
	world=1;values["vrv.orders.hunttrigger"]=1;ui.PollTacticalInput();
	objects.pop_back();world=0;const int beforeMissing=hunted;ui.ApplyTacticalInput(30);
	Check(hunted==beforeMissing,"one vanished sequence rejects the entire batch without applying the surviving subset");
	objects={{1,"CLASS_WINGMAN",true},{1,"CLASS_WINGMAN",true}};
	world=2;values["vrv.orders.hunttrigger"]=1;ui.PollTacticalInput();
	objects[1].team=2;world=0;ui.ApplyTacticalInput(30);
	Check(hunted==beforeMissing,"world resolution preserves complete-batch ownership validation");
	distinctWorldHandles=false;
	for(const auto& mixed:std::vector<std::pair<const char*,const char*>>{{"CLASS_WINGMAN","CLASS_SCAVENGER"},
		{"CLASS_WINGMAN","CLASS_SERVICE"},{"CLASS_SERVICE","CLASS_SCAVENGER"},{"CLASS_TURRETTANK","CLASS_WINGMAN"}}) {
		objects={{1,mixed.first,true},{1,mixed.second,true}};
		const int beforeMixed=hunted;const auto beforeMixedRoles=roleOrders.size();const auto beforeMixedCommands=commands.size();
		ui.PanelKey(6,10);
		Check(hunted==beforeMixed && roleOrders.size()==beforeMixedRoles && commands.size()==beforeMixedCommands,
			"mixed role selection rejects whole Hunt/Heal/Pool request without native fallback or partial order");
		world=1;values["vrv.orders.hunttrigger"]=1;ui.PollTacticalInput();
		Check(SoloTacticalQueue().empty(),"network collector never queues incompatible mixed role6");
	}
	objects={{1,"CLASS_WINGMAN",true},{1,"CLASS_SCAVENGER",true}};
	const int beforeFilteredHunt=hunted;const auto beforeFilteredCommands=commands.size();
	ui.HuntSelected(10);
	Check(hunted==beforeFilteredHunt && commands.size()==beforeFilteredCommands,"Hunt capture cannot silently filter scavengers out of an incompatible selection");
	objects={{1,"CLASS_WINGMAN",true},{1,"CLASS_SERVICE",true}};
	const int beforeFilteredSecure=securedUnits;ui.SecureSelected(10);
	Check(securedUnits==beforeFilteredSecure,"Secure capture cannot silently filter medics out of an incompatible selection");
	UnitRadio radio;
	UnitRadio::Unit unit = {};
	unit.h = 1;
	strcpy_s(radio.m_Type[0].wav[UnitRadio::R_USER1], "build.wav");
	strcpy_s(radio.m_Type[0].wav[UnitRadio::R_OTHER], "other.wav");
	for(const char *cls : { "CLASS_CONSTRUCTIONRIG", "CLASS_CONSTRUCTIONRIGT" })
	{
		objects[0].cls = cls;
		Check(radio.TypeOf(1)==-1,"constructor keeps native radio and is excluded from synthesized acknowledgements");
		Check(strcmp(radio.Wav(unit, radio.ReportFor(unit, CMD_UPGRADE, 2)), "build.wav") == 0,
			"constructor Upgrade uses its existing construction acknowledgement");
	}
	objects[0].cls = "CLASS_WINGMAN";
	Check(radio.ReportFor(unit, CMD_UPGRADE, 2) == UnitRadio::R_OTHER, "other units retain their own Upgrade report");
	objects[0].cls = "CLASS_CONSTRUCTIONRIG";
	radio.m_Type[0].wav[UnitRadio::R_USER1][0] = '\0';
	Check(strcmp(radio.Wav(unit, radio.ReportFor(unit, CMD_UPGRADE, 2)), "other.wav") == 0,
		"constructor without a build voice retains the existing fallback");
	Check(radio.ReportFor(unit, CMD_SCAVENGE, 0) == UnitRadio::R_GO,
		"scavenger Scavenge reports as Go (Yes sir) per original game");
	// The shared simulation path uses an explicit snapshot, even when the
	// local player is another team and nothing is locally selected.
	objects.clear();
	std::vector<Handle> remote;
	for(int i=0;i<2048;++i) { objects.push_back({2,"CLASS_WINGMAN",false}); remote.push_back(i+1); }
	std::reverse(remote.begin(), remote.end());
	const int localReads=localTeamReads, selectedReads=selectionReads;
	const size_t commandCount=commands.size();
	Check(ui.StartHuntOrder(2,remote,HuntTactics::GROUP,20,23)==2048 && huntSelection==remote &&
		huntTeam==2 && huntMode==HuntTactics::GROUP && huntTPS==20 && huntRepair==23,
		"shared Hunt path accepts full remote-team snapshot, explicit mode/policy and canonical order");
	Check(localTeamReads==localReads && selectionReads==selectedReads && commands.size()==commandCount,
		"shared Hunt application reads no local selection/team and emits no UI command");
	Check(ui.StartHuntOrder(2,remote,HuntTactics::DESTROY,20,23)==2048 && huntMode==HuntTactics::DESTROY,
		"shared Hunt accepts Destroy for a remote owning team");
	const int beforeRefusals=hunted;
	Check(ui.StartHuntOrder(1,remote,0,10,10)==0,"wrong owning team refuses whole Hunt before any start");
	objects.back().team=3;
	Check(ui.StartHuntOrder(2,remote,0,10,10)==0,"mixed-owner snapshot refuses whole Hunt"); objects.back().team=2;
	objects.back().alive=false;
	Check(ui.StartHuntOrder(2,remote,0,10,10)==0,"dead selected object refuses whole Hunt"); objects.back().alive=true;
	objects.back().player=true;
	Check(ui.StartHuntOrder(2,remote,0,10,10)==0,"player ship cannot be given autonomous Hunt"); objects.back().player=false;
	objects.back().cls="CLASS_SERVICE";
	Check(ui.StartHuntOrder(2,remote,0,10,10)==0,"medic in captured list refuses incompatible whole Hunt"); objects.back().cls="CLASS_WINGMAN";
	auto duplicate=remote; duplicate.push_back(remote[0]);
	Check(ui.StartHuntOrder(2,duplicate,0,10,10)==0,"duplicate snapshot object refuses whole Hunt");
	Check(ui.StartHuntOrder(0,remote,0,10,10)==0 && ui.StartHuntOrder(MAX_TEAMS,remote,0,10,10)==0 &&
		ui.StartHuntOrder(2,remote,4,10,10)==0 && ui.StartHuntOrder(2,remote,0,0,10)==0 &&
		ui.StartHuntOrder(2,remote,0,10,0)==0 && ui.StartHuntOrder(2,remote,0,10,51)==0 &&
		ui.StartHuntOrder(2,std::vector<Handle>(),0,10,10)==0,"invalid shared Hunt parameters refuse without effects");
	Check(hunted==beforeRefusals,"all shared Hunt refusals leave existing backend jobs untouched");
	const int oldDefenders=defended;
	Check(ui.StartDefendOrder(2,remote)==2048 && defended==oldDefenders+2048,
		"shared Defend accepts every remote-team craft beyond the old controller limit");
	const int oldSecure=securedUnits;
	ui.m_Defense.SetSecureMode(1,UnitDefense::SECURE_SIDE);
	Check(ui.StartSecureOrder(2,remote,UnitDefense::SECURE_MID,70)==2048 && securedUnits==oldSecure+2048 &&
		secureTeam==2 && secureMode==UnitDefense::SECURE_MID && secureShare==70,
		"shared Secure accepts complete remote-team selection and explicit mode/share");
	Check(ui.m_Defense.GetSecureMode(1)==UnitDefense::SECURE_SIDE && ui.m_Defense.GetTurretSecureShare()==50,
		"one team's Secure order preserves other team mode and legacy default share");
	ui.m_Defense.m_TurretSecureShare=0;
	Check(ui.StartSecureOrder(2,remote,UnitDefense::SECURE_MID,50)==2048&&ui.m_Defense.GetTurretSecureShare()==100,
		"invalid inherited default share restores the documented 100 percent rather than clamping to10");
	const int oldCancelled=cancelledHunts, oldDefended=defended, oldSecured=securedUnits;
	objects.back().team=3;
	Check(ui.StartDefendOrder(2,remote)==0 && ui.StartSecureOrder(2,remote,0,50)==0,
		"shared tactical paths reject complete mixed-owner snapshot"); objects.back().team=2;
	Check(ui.StartDefendOrder(2,duplicate)==0 && ui.StartSecureOrder(2,duplicate,0,50)==0 &&
		ui.StartSecureOrder(2,remote,3,50)==0 && ui.StartSecureOrder(2,remote,0,9)==0 &&
		ui.StartSecureOrder(2,remote,0,101)==0,"invalid tactical snapshot/mode/share never partially starts");
	Check(cancelledHunts==oldCancelled && defended==oldDefended && securedUnits==oldSecured,
		"refused Defend/Secure leaves all previous jobs untouched");
	objects.clear(); remote.clear();
	for(int i=0;i<200;++i) { objects.push_back({2,"CLASS_TURRETTANK",false}); remote.push_back(i+1); }
	const int oldTurrets=securedTurrets;
	Check(ui.StartSecureOrder(2,remote,UnitDefense::SECURE_AGGRESSIVE,40)==200 && securedTurrets==oldTurrets+200,
		"shared Secure accepts all200 turrets beyond old32 capture and96 registry limits");
	Check(ui.StartDefendOrder(2,remote,80)==200,"turrets also accept the base-perimeter Defend role");
	const int cancelledBeforeFallback=cancelledHunts;
	turretPlacementAvailable=false;
	Check(ui.StartDefendOrder(2,remote,80)==static_cast<int>(remote.size()) &&
		cancelledHunts==cancelledBeforeFallback+static_cast<int>(remote.size()),
		"turrets with no reachable post take native Defend and leave their previous Hunt jobs");
	Check(std::all_of(objects.begin(),objects.end(),[](const Object& object){return object.command==CMD_DEFEND;}),
		"every selected turret holds and defends in place when post assignment fails");
	turretPlacementAvailable=true;
	Check(localTeamReads==localReads&&selectionReads==selectedReads&&commands.size()==commandCount,
		"all shared tactical entry points remain independent of local team, selection and UI commands");
	objects.clear();
	for(int i=0;i<512;++i) objects.push_back({1,"CLASS_WINGMAN",true});
	const int oldLocalCombat=securedUnits;
	ui.SecureSelected(10);
	Check(securedUnits==oldLocalCombat+512,"local Secure uses the same complete512-unit snapshot without legacy128 truncation");
	objects.clear();
	for(int i=0;i<200;++i) objects.push_back({1,"CLASS_TURRETTANK",true});
	const int oldLocalTurrets=securedTurrets;
	ui.SecureSelected(10);
	Check(securedTurrets==oldLocalTurrets+200,"local Secure uses full200-turret snapshot without legacy32 truncation");
	// F captures only the aimed selectable craft, independent of group selection.
	objects={{1,"CLASS_WINGMAN",true}}; network=false; server=true; players=1;
	world=0;distinctWorldHandles=false;visible["|CommandPanel"]=true;visible["|CommandPanel.Command2"]=true;row2="Go To Nav";
	row6="Hunt";visible["|CommandPanel.Command6"]=true;active["|CommandPanel.Command6"]=true;
	ui.UpdateCommandPanel();
	Check(active["|CommandPanel.Command6"]&&!active["VrvCommand6"],"matching native Hunt row renders once without a custom overlay");
	visible["|CommandPanel.Command6"]=false;ui.UpdateCommandPanel();
	Check(active["VrvCommand6"],"custom Hunt still appears when the native command is absent");
	// A mismatched native caption cannot render beneath a tactical fallback.
	// Its variable remains native-owned; only the text control is hidden.
	const char* nativeSixRoles[]={"CLASS_WINGMAN","CLASS_TURRETTANK","CLASS_SERVICE","CLASS_SCAVENGER","CLASS_APC"};
	const char* nativeSixOverlays[]={"VrvCommand6","VrvCommand6Turret","VrvCommand6Medic","VrvCommand6Scavenger","VrvCommand6Apc"};
	visible["|CommandPanel.Command6"]=true;
	for(int role=0;role<5;++role) {
		objects={{1,nativeSixRoles[role],true}};row6="Native old caption";
		active["|CommandPanel.Command6.Item.Text"]=true;ui.UpdateCommandPanel();
		Check(!active["|CommandPanel.Command6.Item.Text"],"a native caption is hidden underneath every tactical6 fallback");
		Check(vrv::caption::nativeSix.Hidden(),"native text render suppression stays requested even if the engine reactivates the label between UI polls");
		for(int label=0;label<5;++label) Check(active[nativeSixOverlays[label]]==(label==role),"exactly one role6 fallback caption is active");
		Check(!strcmp(row6,"Native old caption") && active["|CommandPanel.Command6"],"native caption variable and command button remain untouched");
		for(const char* part : {".Row.Key",".Row.Item.BG1",".Row.Item.BG2"})
			Check(!active[std::string(nativeSixOverlays[role])+part],"native row6 supplies the key and backdrop once, without a second translucent layer");
		const int stableActivations=activations;ui.UpdateCommandPanel();
		Check(activations==stableActivations,"a stable native-backed role6 does not churn decoration activity");
		visible["|CommandPanel.Command6"]=false;ui.UpdateCommandPanel();
		for(const char* part : {".Row.Key",".Row.Item.BG1",".Row.Item.BG2"})
			Check(active[std::string(nativeSixOverlays[role])+part],"standalone role6 restores its own key and backdrop when native row6 disappears");
		visible["|CommandPanel.Command6"]=true;ui.UpdateCommandPanel();
		for(const char* part : {".Row.Key",".Row.Item.BG1",".Row.Item.BG2"})
			Check(!active[std::string(nativeSixOverlays[role])+part],"native row6 reappearance removes duplicate decoration without hiding the tactical text");
	}
	row2="Nav Bravo";row6="Native submenu entry";ui.UpdateCommandPanel();
	Check(active["|CommandPanel.Command6.Item.Text"] && !strcmp(row6,"Native submenu entry"),"native navigation submenu restores its caption");
	Check(!vrv::caption::nativeSix.Hidden(),"native submenu releases text render suppression");
	row2="Go To Nav";visible["|CommandPanel.Command6"]=false;
	row6="";
	// IA also has visual worlds; menu input must not mutate their controllers.
	objects={{1,"CLASS_WINGMAN",false},{1,"CLASS_TURRETTANK",true}};
	distinctWorldHandles=true;world=2;ui.m_HealVars=true;
	values["vrv.orders.defenddeepness"]=85;values["options.instant.bool30"]=1;
	const int beforeOffline=defended;ui.PollTacticalInput(true);
	Check(defended==beforeOffline&&SoloTacticalQueue().size()==1,"offline visual-world Defend captures once without mutating its controller");
	Check(SoloTacticalQueue()[0].mode==85,"Defend captures live Deepness from the UI instead of a stale world-instance setting");
	objects[1].selected=false;world=0;ui.ApplyTacticalInput(10);
	Check(defended==beforeOffline+1&&SoloTacticalQueue().empty(),"offline turret Defend resolves in simulation after selection is cleared");
	ui.m_HealVars=false;distinctWorldHandles=false;world=0;
	objects={{1,"CLASS_WINGMAN",true},{1,"CLASS_TURRETTANK",true}};
	world=2;distinctWorldHandles=true;row2="Nav Bravo";
	const size_t beforeNativeNav=commands.size();values["vrv.orders.hunttrigger"]=1;ui.PollTacticalInput(true);
	Check(commands.size()==beforeNativeNav+1&&commands.back()=="control.command.item6.trigger"&&SoloTacticalQueue().empty(),
		"mixed combat/turret selection retains native navigation submenu slot6");
	row2="Go To Nav";world=0;distinctWorldHandles=false;
	objects={{1,"CLASS_WINGMAN",false},{1,"CLASS_TURRETTANK",false}};
	existingDefense=2;ui.m_NumNewUnits=1;ui.m_NewUnit[0]=2;ui.m_NewUnitCmd[0]=CMD_GO;ui.m_NewUnitStarting[0]=false;ui.m_NewUnitTurn[0]=0;ui.m_TurnCounter=1000;
	const size_t beforeAuto=roleOrders.size();ui.StartNewUnits(10);
	Check(roleOrders.size()==beforeAuto&&ui.m_NumNewUnits==0,"new-unit automation cannot overwrite a turret's already accepted Defend job");
	ui.StartRoleOrder(1,{2},8);
	Check(existingDefense==0&&roleOrders.back()==2,"explicit Defend Pools still cancels a fresh perimeter job immediately");
	existingDefense=0;
	// T-785: a craft a pilot got into (PreGetIn) waits for its pilot, is
	// regrouped once to its group before, and never takes a new job.
	{
		const auto savedRules=vrv::orders::teamRules[1];
		vrv::orders::teamRules[1].ready=0;
		const int savedStack=ui.m_Tail.settings.StackGroups;ui.m_Tail.settings.StackGroups=1;
		objects={{1,"CLASS_WINGMAN",false,true,true},{1,"CLASS_MORPHTANK",false}};objects[1].empty=true;
		ui.m_NumNewUnits=1;ui.m_NewUnit[0]=2;ui.m_NewUnitCmd[0]=kBOARDED_BASE-(2+1);ui.m_NewUnitStarting[0]=false;
		ui.m_NewUnitTurn[0]=1000;ui.m_TurnCounter=1010;regrouped.clear();
		const int before=defended,beforeSecure=securedUnits;const size_t beforeHunt=roleOrders.size();
		ui.StartNewUnits(10);
		Check(regrouped.empty()&&ui.m_NumNewUnits==1&&ui.m_NewUnitCmd[0]==kBOARDED_BASE-3,"a boarded craft waits while its pilot is still getting in");
		objects[1].empty=false;ui.m_TurnCounter=1012;ui.StartNewUnits(10);
		Check(regrouped.size()==1&&regrouped[0].first==2&&regrouped[0].second==2&&ui.m_NumNewUnits==0,
			"a boarded craft is regrouped once, to the group it had while empty");
		Check(defended==before&&securedUnits==beforeSecure&&roleOrders.size()==beforeHunt,"boarding is not a new unit: no Defend, Secure or Hunt");
		objects[1].empty=true;ui.m_NumNewUnits=1;ui.m_NewUnit[0]=2;ui.m_NewUnitCmd[0]=kBOARDED_BASE;ui.m_NewUnitTurn[0]=1000;
		ui.m_TurnCounter=1000+(int)(kBOARDED_WAIT_SECONDS*10);regrouped.clear();ui.StartNewUnits(10);
		Check(regrouped.empty()&&ui.m_NumNewUnits==0,"a craft whose pilot never got in leaves the queue after the wait");
		objects[1].empty=false;ui.m_NumNewUnits=1;ui.m_NewUnit[0]=2;ui.m_NewUnitCmd[0]=kBOARDED_BASE-1;ui.m_NewUnitTurn[0]=1000;
		ui.m_TurnCounter=1002;ui.m_Tail.settings.StackGroups=0;ui.StartNewUnits(10);
		Check(regrouped.empty()&&ui.m_NumNewUnits==0,"StackGroups off leaves the game's group for a boarded craft");
		ui.m_Tail.settings.StackGroups=savedStack;vrv::orders::teamRules[1]=savedRules;
	}
	// T-778: the opening collector does not depend on scrap discovery, local
	// array order, or the world-specific bits of a native handle.
	{
		const auto savedRules=vrv::orders::teamRules[1];
		vrv::orders::teamRules[1].ready=0;
		for(int phase:{0,2}) for(int reverse:{0,1}) {
			world=phase;distinctWorldHandles=true;
			objects={{2,"CLASS_SCAVENGER",false},{1,"CLASS_SCAVENGER",false},{1,"CLASS_SCAVENGERH",false}};
			UnitOrders opening;opening.m_Tail.settings.ScavAuto=true;opening.m_Tail.settings.NewUnits=UnitOrders::NEW_DEFEND;
			opening.m_NumScavs=3;opening.m_Scav[0]=HandleFor(1);
			opening.m_Scav[1]=HandleFor(reverse?3:2);opening.m_Scav[2]=HandleFor(reverse?2:3);
			opening.m_TurnCounter=1000;opening.m_NumNewUnits=2;
			for(int i=0;i<2;++i) {
				opening.m_NewUnit[i]=HandleFor(reverse?3-i:2+i);opening.m_NewUnitTurn[i]=0;
				opening.m_NewUnitCmd[i]=CMD_NONE;opening.m_NewUnitStarting[i]=false;
			}
			opening.StartNewUnits(10);
			Check(objects[1].command==CMD_SCAVENGE && objects[2].command==CMD_HUNT,
				"first same-team scavenger starts Scavenge without observed scrap; second starts Find Pool");
			const int first=reverse?2:1;
			Check(opening.m_Tail.scavMovedTurn[first]==1000 && opening.m_Tail.scavIdleSince[first]==-1,
				"initial Scavenge starts its own progress clock even at coordinate zero");
			objects[1].command=CMD_FOLLOW;opening.m_NumNewUnits=1;opening.m_NewUnit[0]=HandleFor(2);
			opening.m_NewUnitTurn[0]=0;opening.m_NewUnitCmd[0]=CMD_NONE;opening.StartNewUnits(10);
			Check(objects[1].command==CMD_FOLLOW,"an explicit first-scavenger order wins over its automatic starting role");
		}
		vrv::orders::teamRules[1]=savedRules;world=0;distinctWorldHandles=false;
	}
	// A new turret starts the job chosen in VRV Orders.
	const int jobs[] = { UnitOrders::NEW_TURRET_DEFEND, UnitOrders::NEW_TURRET_POOLS, UnitOrders::NEW_TURRET_SECURE };
	for(int job : jobs)
	{
		objects={{1,"CLASS_WINGMAN",false},{1,"CLASS_TURRETTANK",false}};
		ui.m_NewTurrets=job;ui.m_NumNewUnits=1;ui.m_NewUnit[0]=2;ui.m_NewUnitCmd[0]=CMD_GO;ui.m_NewUnitStarting[0]=false;ui.m_NewUnitTurn[0]=0;ui.m_TurnCounter=1000;
		const int beforeDefend=defended,beforeSecure=securedTurrets;const size_t beforeHunt=roleOrders.size();
		ui.StartNewUnits(10);
		Check(ui.m_NumNewUnits==0,"a new turret leaves the queue once it has its job");
		Check((defended-beforeDefend)==(job==UnitOrders::NEW_TURRET_DEFEND?1:0),"only the Defend choice puts a new turret on a Defend post");
		Check((securedTurrets-beforeSecure)==(job==UnitOrders::NEW_TURRET_SECURE?1:0),"only the Secure Pools choice sends a new turret to a pool");
		Check(roleOrders.size()-beforeHunt==(job==UnitOrders::NEW_TURRET_POOLS?1u:0u),"only the Defend Pools choice gives a new turret the Hunt command");
	}
	ui.m_NewTurrets=UnitOrders::NEW_TURRET_DEFEND;ui.m_Tail.settings.NewUnits=UnitOrders::NEW_OFF;
	objects={{1,"CLASS_WINGMAN",false},{1,"CLASS_TURRETTANK",false}};
	ui.m_NumNewUnits=1;ui.m_NewUnit[0]=2;ui.m_NewUnitCmd[0]=CMD_GO;ui.m_NewUnitStarting[0]=false;ui.m_NewUnitTurn[0]=0;
	{ const int before=defended;const size_t beforeHunt=roleOrders.size();ui.StartNewUnits(10);
	  Check(defended==before&&roleOrders.size()==beforeHunt,"new units Off leaves a new turret as the game made it"); }
	ui.m_Tail.settings.NewUnits=UnitOrders::NEW_DEFEND;
	// A built combat craft and a starting craft use the existing Secure
	// controller, with the owning team's mode rather than the local menu.
	{
		const auto previousRules=vrv::orders::teamRules;
		for(int team : {1,2}) for(const char* cls : {"CLASS_WINGMAN","CLASS_ASSAULTTANK","CLASS_ARTILLERY"}) {
			vrv::orders::teamRules={};
			auto &rules=vrv::orders::teamRules[team];rules.ready=1;VrvPreferences::Defaults(rules.values.data());
			rules.values[3]=UnitOrders::NEW_SECURE;rules.values[15]=UnitDefense::SECURE_MID;rules.values[8]=70;
			objects={{team,"CLASS_WINGMAN",false,true,true},{team,cls,false}};
			ui.m_NewTurrets=UnitOrders::NEW_TURRET_DEFEND;ui.m_SecureMode=UnitDefense::SECURE_SIDE;
			ui.m_NumNewUnits=1;ui.m_NewUnit[0]=2;ui.m_NewUnitCmd[0]=CMD_GO;ui.m_NewUnitStarting[0]=false;ui.m_NewUnitTurn[0]=0;ui.m_TurnCounter=1000;
			const int before=securedUnits,oldDefend=defended;const size_t oldHunt=roleOrders.size();
			ui.StartNewUnits(10);
			Check(securedUnits==before+1 && secureTeam==team && secureMode==UnitDefense::SECURE_MID &&
				defended==oldDefend && roleOrders.size()==oldHunt && ui.m_NumNewUnits==0,
				"new combat Secure Pools dispatches once with its owning-team settings, including artillery and remote teams");
			ui.m_NumNewUnits=1;ui.m_NewUnit[0]=2;ui.m_NewUnitCmd[0]=CMD_GO;ui.m_NewUnitStarting[0]=false;objects[1].command=CMD_ATTACK;
			ui.StartNewUnits(10);
			Check(securedUnits==before+1,"a manual command keeps a new combat craft out of automatic Secure Pools");
			objects[1].command=CMD_NONE;ui.m_NumNewUnits=0;ui.m_TurnCounter=0;
			ui.QueueStartingUnit(2,cls);
			Check(ui.m_NumNewUnits==1,"the starting queue takes an idle starting combat craft exactly once");
			const int oldStartDefend=defended;
			ui.m_TurnCounter=100;ui.StartNewUnits(10);
			Check(defended==oldStartDefend+1 && securedUnits==before+1 && ui.m_NumNewUnits==0,
				"a starting combat craft takes Defend first, not Secure Pools, whatever the new-units setting");
		}
		vrv::orders::teamRules=previousRules;
	}
	// The starting force takes its job as new units do; the player's craft,
	// scavengers, the recycler and a craft already ordered are left out.
	objects={{1,"CLASS_WINGMAN",false,true,true},{1,"CLASS_WINGMAN",false},{1,"CLASS_TURRETTANK",false},{1,"CLASS_SERVICE",false},
		{1,"CLASS_SCAVENGER",false},{1,"CLASS_RECYCLERVEHICLE",false},{1,"CLASS_WINGMAN",false},{1,"CLASS_ARTILLERY",false}};
	objects[6].command=CMD_GO;
	ui.m_NewTurrets=UnitOrders::NEW_TURRET_DEFEND;ui.m_NumNewUnits=0;ui.m_TurnCounter=0;
	for(int pass=0;pass<2;++pass) for(int h=1;h<=(int)objects.size();++h) ui.QueueStartingUnit(h,objects[h-1].cls);
	Check(ui.m_NumNewUnits==4&&ui.m_NewUnit[0]==2&&ui.m_NewUnit[1]==3&&ui.m_NewUnit[2]==4&&ui.m_NewUnit[3]==8,
		"the starting combat craft, turret, truck and artillery join the new units once each");
	{ const int before=defended;const size_t beforeHunt=roleOrders.size();ui.m_TurnCounter=100;ui.StartNewUnits(10);
	  Check(ui.m_NumNewUnits==0&&defended-before==3&&roleOrders.size()-beforeHunt==1&&roleOrders.back()==4,
		"the starting force starts Defend (craft, turret, artillery) and Heal All (truck) at once"); }
	ui.m_NumNewUnits=0;existingDefense=2;ui.QueueStartingUnit(2,"CLASS_WINGMAN");existingDefense=0;
	ui.m_Tail.settings.NewUnits=UnitOrders::NEW_OFF;ui.QueueStartingUnit(2,"CLASS_WINGMAN");
	Check(ui.m_NumNewUnits==1&&ui.m_NewUnit[0]==2,"a starting craft with a job stays out; New units Off still queues the starting force (T-770)");
	ui.m_Tail.settings.NewUnits=UnitOrders::NEW_DEFEND;ui.m_TurnCounter=0;
	objects={{1,"CLASS_RECYCLER",false},{1,"CLASS_RECYCLERVEHICLE",false},{1,"CLASS_WINGMAN",false}};
	distinctWorldHandles=false;world=0;
	UnitRadio nativeRadio;
	Check(nativeRadio.TypeOf(1)==-1&&nativeRadio.TypeOf(2)==-1,"native recycler acknowledgements are excluded from synthesized radio");
	Check(nativeRadio.TypeOf(3)>=0,"other craft retain the existing synthesized radio fallback");
	network=false; objects={{1,"CLASS_WINGMAN",false},{1,"CLASS_TURRETTANK",false},{2,"CLASS_WINGMAN",true}};
	aimed=2; const size_t beforeFollow=followed.size(); ui.FollowAimed(10);ui.ApplyTacticalInput(10);
	Check(followed.size()==beforeFollow+1&&followed.back()==2,"IA F gives Follow me to the aimed unselected unit only");
	for(Handle invalid : {0,3}) { aimed=invalid; ui.FollowAimed(10); }
	objects[1].alive=false; aimed=2; ui.FollowAimed(10); objects[1].alive=true;
	Check(followed.size()==beforeFollow+1,"empty reticle, enemies and dead craft cannot receive Follow");
	network=true; server=true; players=1; distinctWorldHandles=true; world=1; aimed=HandleFor(2);
	ui.FollowAimed(10);
	Check(followed.size()==beforeFollow+1&&SoloTacticalQueue().size()==1,"MPI reticle callback only captures a sequence");
	world=0; ui.ApplyTacticalInput(10);
	Check(followed.size()==beforeFollow+2&&followed.back()==HandleFor(2),"MPI F resolves the aimed identity in the simulation world");
	world=1; aimed=HandleFor(2); ui.FollowAimed(10); world=0; objects[1].team=2; ui.ApplyTacticalInput(10);
	Check(followed.size()==beforeFollow+2,"ownership is checked again when a queued Follow is applied");
	objects[1].team=1; world=1; ui.FollowAimed(10); world=0; players=2; ui.ApplyTacticalInput(10);
	Check(followed.size()==beforeFollow+2&&SoloTacticalQueue().empty(),"joining player invalidates pending local Follow input");
	// With remote peers present F uses native, synchronized selection/orders.
	server=false; world=1; objects[0].selected=false; objects[1].selected=false; objects[2].selected=false;
	aimed=HandleFor(2); const size_t nativeCommands=commands.size(); ui.FollowAimed(10);
	Check(commands.size()==nativeCommands+2&&commands.back()=="control.command.action.trigger"&&SoloTacticalQueue().empty(),"MPI client F requests native reticle selection without a local simulation order");
	visible["|CommandPanel.Command1"]=true;
	ui.PollNativeFollow();
	Check(commands.size()==nativeCommands+2,"native Follow waits for actual selection acknowledgement");
	objects[0].selected=true; ui.PollNativeFollow();
	Check(commands.size()==nativeCommands+2,"native Follow never orders an unrelated selected unit");
	objects[0].selected=false; objects[1].selected=true; row1="Build"; ui.PollNativeFollow();
	Check(commands.size()==nativeCommands+2,"native Follow refuses a production or other command row");
	row1="Follow Me"; visible["|CommandPanel.Command1"]=false; ui.PollNativeFollow();
	Check(commands.size()==nativeCommands+2,"cached Follow caption cannot authorize a hidden row");
	visible["|CommandPanel.Command1"]=true; ui.PollNativeFollow(); ui.PollNativeFollow();
	Check(commands.size()==nativeCommands+3&&commands.back()=="control.command.item1.trigger"&&followed.size()==beforeFollow+2,"MPI client sends native Follow exactly once after the aimed unit is selected");
	ui.FollowAimed(10); objects[1].selected=false; const size_t expired=commands.size();
	for(int i=0;i<15;++i) ui.PollNativeFollow();
	objects[1].selected=true; ui.PollNativeFollow();
	Check(commands.size()==expired,"unacknowledged native selection expires without a delayed surprise order");
	// Native keyboard command dispatch does not emit GUI PressCommand events.
	network=true;server=true;players=1;world=1;distinctWorldHandles=false;
	ui.ClearTacticalInput();ui.m_ReactiveGoto=1;objects={{1,"CLASS_WINGMAN",true}};
	visible["|CommandPanel"]=visible["|CommandPanel.Command2"]=true;row2="Go To Nav";
	for(int key:{6,7,8}) {
		const auto beforeCommands=commands.size();
		Check(ui.NativeCommandKey(key),"native keyboard dispatch consumes an eligible tactical key");
		Check(SoloTacticalQueue().size()==1 && commands.size()==beforeCommands+1 && commands.back()=="control.command.cancel",
			"native keyboard captures once and cancels the native order before returning");
		world=0;ui.ApplyTacticalInput(10);world=1;
		Check(SoloTacticalQueue().empty(),"native keyboard request reaches the authoritative controller once");
	}
	for(const char* nativeMenu:{"Scout","Tank","Nav Beacon","Factory"}) {
		row2=nativeMenu;const auto before=commands.size();
		for(int key:{6,7,8,9}) Check(!ui.NativeCommandKey(key),"unit, producer and navigation submenus retain native numeric input");
		Check(commands.size()==before && SoloTacticalQueue().empty(),"native fallback is not reentered from the mission DLL");
	}
	row2="Go To Nav";players=2;
	Check(!ui.NativeCommandKey(7)&&SoloTacticalQueue().empty(),"joined MPI retains native dispatch instead of sole-host commands");
	players=1;ui.m_ReactiveGoto=0;
	Check(!ui.NativeCommandKey(6),"disabled VRV controller leaves native keyboard input untouched");
	ui.m_ReactiveGoto=1;objects={{1,"CLASS_APC",true}};
	Check(ui.NativeCommandKey(6)&&SoloTacticalQueue().size()==1,"native APC keyboard input reaches the Air Raid adapter");
	ui.ClearTacticalInput();objects={{1,"CLASS_RECYCLER",true}};visible["|CommandPanel.Command9"]=false;
	Check(ui.NativeCommandKey(9)&&PodToggleRequest(),"native recycler key 9 queues Auto Pod without another native order");
	ui.ClearTacticalInput();
	ui.m_HealVars=true;objects={{1,"CLASS_FACTORY",true}};values["vrv.orders.immediatefactory"]=0;
	ui.UpdateCommandPanel();
	Check(ui.m_AutoBuildUseKeyF&&active["VrvCommandFOff"]&&!active["VrvCommandFOn"]&&!active["VrvCommand0Off"]&&!active["VrvCommand0On"],
		"Factory AutoBuild uses slot 11 (F) with an explicit Off caption across all races");
	Check(!ui.NativeCommandKey(0)&&AutoBuildToggleRequest()==0,
		"Factory slot 11 (F) leaves native key 0 untouched");
	Check(ui.ToggleImmediateBuild()&&AutoBuildToggleRequest()==2&&values["vrv.orders.immediatefactory"]==1,
		"Factory slot 11 (F) captures an independent immediate AutoBuild request");
	ui.UpdateCommandPanel();
	Check(active["VrvCommandFOn"]&&!active["VrvCommandFOff"],"producer On caption follows the immediate switch on slot 11 (F)");
	visible["|CommandPanel.Command0"]=true;
	ui.ClearTacticalInput();
	ui.UpdateCommandPanel();
	Check(active["VrvCommandFOn"]&&!active["VrvCommandFOff"]&&!active["VrvCommand0Off"]&&!active["VrvCommand0On"],
		"T-1033: a native 10th production item keeps the active AutoBuild row on slot 11 (F)");
	Check(!ui.NativeCommandKey(0)&&AutoBuildToggleRequest()==0,
		"T-1033: the slot 11 (F) row leaves the native key 0 alone and requests nothing from it");
	Check(ui.m_AutoBuildUseKeyF&&ui.ToggleImmediateBuild()&&AutoBuildToggleRequest()==2&&values["vrv.orders.immediatefactory"]==0,
		"T-1033: the slot 11 (F) row still toggles factory AutoBuild");
	ui.ClearTacticalInput();
	values["vrv.orders.immediatefactory"]=0;
	ui.UpdateCommandPanel();
	visible["|CommandPanel.Command0"]=false;
	objects={{1,"CLASS_FACTORY",true},{1,"CLASS_NAVBEACON",true}};
	objects[0].cfg="fbfact_vsr";
	values["vrv.orders.immediatefactory"]=0;
	ui.UpdateCommandPanel();
	const auto forge=CapturePanelCommand(0,1,2,0,0,0,false);
	Check(active["VrvCommandFOff"] && forge.sequences.size()==1 && GetHandle(forge.sequences[0])==GetHandle(1),
		"Forge AutoBuild remains visible on slot 11 (F) and captures only the factory when its drop-off is also selected");
	objects[1].cls="CLASS_RECYCLER";
	ui.UpdateCommandPanel();
	Check(!active["VrvCommandFOff"] && CapturePanelCommand(0,1,2,0,0,0,false).sequences.empty(),
		"two selected producers leave AutoBuild ambiguous");
	objects={{1,"CLASS_TURRETTANK",true},{1,"CLASS_NAVBEACON",true}};
	const auto guardian=CapturePanelCommand(8,1,0,0,100,0,false);
	Check(guardian.sequences.size()==1 && GetHandle(guardian.sequences[0])==GetHandle(1),
		"Secure Pools carries the selected Guardian without the accompanying nav object");
	objects={{1,"CLASS_WINGMAN",true},{1,"CLASS_WINGMAN",true},{1,"CLASS_NAVBEACON",true}};
	const auto warriors=CapturePanelCommand(8,1,1,0,100,0,false);
	Check(warriors.sequences.size()==2 && GetHandle(warriors.sequences[0])==GetHandle(1) &&
		GetHandle(warriors.sequences[1])==GetHandle(2),
		"Secure Pools keeps the whole Warrior squad when a nav object shares its selection");
	visible["|CommandPanel.Command0"]=true;
	// T-993: Hadean producers keep AutoBuild on slot 11 (key F), leaving key 0 native for Krahanos.
	ui.ClearTacticalInput();
	objects={{1,"CLASS_FACTORY",true}};objects[0].cfg="ebfact2_vsr";
	values["vrv.orders.immediatefactory"]=0;
	ui.UpdateCommandPanel();
	Check(active["VrvCommandFOff"]&&!active["VrvCommandFOn"]&&!active["VrvCommand0Off"]&&!active["VrvCommand0On"],
		"Hadean factory shows AutoBuild [OFF] on slot 11 (F) even when Command0 is occupied");
	Check(!vrv::input::RowListed(0)&&!ui.NativeCommandKey(0),
		"Hadean key 0 stays native for the 10th production item instead of toggling AutoBuild");
	Check(ui.m_AutoBuildUseKeyF&&ui.ToggleImmediateBuild()&&AutoBuildToggleRequest()==2&&values["vrv.orders.immediatefactory"]==1,
		"Hadean slot 11 (F) toggles factory AutoBuild in MPI");
	ui.UpdateCommandPanel();
	Check(active["VrvCommandFOn"]&&!active["VrvCommandFOff"]&&!active["VrvCommand0Off"]&&!active["VrvCommand0On"],
		"Hadean slot 11 (F) reflects AutoBuild [ON] while slot 0 remains inactive");
	// Verify MPI multi-world handoff for Hadean slot 11 (F) across control.command.cancel.
	{
		network=true;server=true;players=1;world=1;distinctWorldHandles=true;
		UnitOrders visual,simulation;visual.m_HealVars=simulation.m_HealVars=true;visual.ClearTacticalInput();
		objects={{1,"CLASS_FACTORY",true}};objects[0].cfg="ebfact2_vsr";
		visible["|CommandPanel"]=visible["|CommandPanel.Command0"]=true;
		values["vrv.orders.immediatefactory"]=0;
		visual.UpdateCommandPanel();
		Check(visual.m_AutoBuildUseKeyF&&!vrv::input::RowListed(0)&&!PublishedTacticalCommands().empty(),
			"Hadean MPI factory publishes its pre-cancel command without capturing key 0");
		Check(visual.ToggleImmediateBuild()&&AutoBuildToggleRequest()==2,
			"Hadean F/click toggle queues MPI factory AutoBuild request");
		objects[0].selected=false;visible["|CommandPanel"]=false;
		visual.UpdateCommandPanel(); // Panel closed before World 0 drains AutoBuildToggleRequest.
		Check(!PublishedTacticalCommands().empty(),
			"Pending MPI AutoBuild request preserves captured producer identity across panel close");
		world=0;simulation.ApplyTacticalInput(10);
		Check(simulation.m_ImmediateBuild[1]==1&&AutoBuildToggleRequest()==0,
			"World 0 applies the Hadean slot 11 AutoBuild request once");
		world=1;objects[0].selected=true;visible["|CommandPanel"]=true;visual.UpdateCommandPanel();
		Check(active["VrvCommandFOn"]&&!active["VrvCommandFOff"],
			"Hadean visual panel shows AutoBuild [ON] on slot 11 after World 0 apply");
		visual.ClearTacticalInput();
		distinctWorldHandles=false;
	}
	// T-1000: Hadean Procreator has 9 native build items (1..9 incl. XYPOS SX)
	// and keeps AutoBuild on slot 11 (key F), leaving slot 0 free for AutoPod.
	{
		network=false;server=true;players=1;world=0;distinctWorldHandles=false;
		UnitOrders solo;solo.m_HealVars=true;solo.m_ReactiveGoto=1;solo.m_Tail.podTeam=-1;solo.ClearTacticalInput();
		objects={{1,"CLASS_RECYCLER",true}};objects[0].cfg="ebrecy_vsr";
		visible["|CommandPanel"]=true;visible["|CommandPanel.Command9"]=true;visible["|CommandPanel.Command0"]=false;
		values["vrv.orders.immediaterecycler"]=0;
		solo.UpdateCommandPanel();
		Check((solo.m_PanelMode & 4)!=0 && solo.m_AutoPodUseKey0 && solo.m_AutoBuildUseKeyF,
			"Hadean Procreator places AutoPod on slot 0 and AutoBuild on slot 11 when Command9 is occupied");
		Check(active["VrvCommand0PodOn"]&&!active["VrvCommand0Pod"]&&!active["VrvCommand9"]&&!active["VrvCommand9On"],
			"Hadean Procreator shows AutoPod [ON] on slot 0 without covering native Command9");
		Check(active["VrvCommandFOff"]&&!active["VrvCommandFOn"]&&!active["VrvCommand0Off"]&&!active["VrvCommand0On"],
			"Hadean Procreator keeps AutoBuild [OFF] on slot 11 (F) alongside slot 0 AutoPod");
		Check(vrv::input::RowListed(0)&&!vrv::input::RowListed(9),
			"Hadean Procreator publishes key 0 for AutoPod and leaves key 9 native for XYPOS SX");
		Check(!solo.NativeCommandKey(9),"key 9 stays native on Hadean Procreator");
		Check(solo.NativeCommandKey(0)&&solo.m_Tail.podTeam==0,"key 0 toggles AutoPod Off on Hadean Procreator");
		solo.UpdateCommandPanel();
		Check(active["VrvCommand0Pod"]&&!active["VrvCommand0PodOn"],"slot 0 AutoPod caption reflects Off state");
		Check(solo.ToggleImmediateBuild()&&solo.m_ImmediateBuild[0]==1,"AutoBuild on F remains independent of slot 0 AutoPod");
		// If Command0 is also occupied (10 native items), never clobber native slot 0.
		visible["|CommandPanel.Command0"]=true;
		solo.UpdateCommandPanel();
		Check((solo.m_PanelMode & 4)==0 && !solo.m_AutoPodUseKey0 && !active["VrvCommand0Pod"] && !active["VrvCommand0PodOn"],
			"AutoPod hides rather than clobbering when both Command9 and Command0 are native items");
		visible["|CommandPanel.Command0"]=false;
		solo.ClearTacticalInput();
	}
	// T-1000 MPI multi-world handoff for Hadean Procreator slot 0 AutoPod (keyboard 0 + click).
	{
		network=true;server=true;players=1;world=1;distinctWorldHandles=true;
		UnitOrders visual,simulation;visual.m_HealVars=simulation.m_HealVars=true;
		visual.m_Tail.podTeam=simulation.m_Tail.podTeam=-1;visual.ClearTacticalInput();
		objects={{1,"CLASS_RECYCLER",true}};objects[0].cfg="ebrecy_vsr";
		visible["|CommandPanel"]=true;visible["|CommandPanel.Command9"]=true;visible["|CommandPanel.Command0"]=false;
		values["vrv.orders.immediaterecycler"]=0;
		visual.UpdateCommandPanel();
		Check(visual.m_AutoPodUseKey0 && vrv::input::RowListed(0) && !vrv::input::RowListed(9),
			"MPI Hadean Procreator publishes key 0 for AutoPod and leaves key 9 native");
		Check(vrv::input::QueueKey(0),"physical key 0 enters the native command queue for Hadean AutoPod");
		objects[0].selected=false;visible["|CommandPanel"]=false;vrv::input::NativeContextChanged();
		visual.UpdateCommandPanel();world=0;
		simulation.ApplyTacticalInput(10);
		Check(simulation.m_Tail.podTeam==0 && simulation.m_ImmediateBuild[0]==0,
			"World 0 routes Hadean Procreator key 0 to AutoPod (key 9 action) without toggling AutoBuild");
		world=1;objects[0].selected=true;visible["|CommandPanel"]=true;visual.UpdateCommandPanel();
		Check(active["VrvCommand0Pod"]&&!active["VrvCommand0PodOn"]&&active["VrvCommandFOff"],
			"MPI visual panel reflects Hadean slot 0 AutoPod Off and slot 11 AutoBuild Off");
		Check(visual.NativeCommandKey(0)&&PodToggleRequest(),"Hadean Procreator slot 0 AutoPod click requests On in MPI");
		objects[0].selected=false;world=0;simulation.ApplyTacticalInput(10);
		Check(simulation.m_Tail.podTeam==1,"World 0 applies Hadean Procreator AutoPod On request");
		world=1;objects[0].selected=true;visual.UpdateCommandPanel();
		Check(active["VrvCommand0PodOn"]&&!active["VrvCommand0Pod"],"MPI visual panel reflects Hadean slot 0 AutoPod On");
		visual.ClearTacticalInput();
		distinctWorldHandles=false;
		visible["|CommandPanel.Command9"]=false;
	}
	visible["|CommandPanel.Command0"]=false;
	ui.ClearTacticalInput();ui.m_HealVars=false;
	// Real native producer input crosses UI/simulation worlds after native
	// dispatch has already cleared selection. Direct NativeCommandKey tests
	// above cannot detect that lost context or the stale visual-world label.
	for(int producer:{1,2}) for(int key:{0,9}) {
		if(key==9 && producer==2) continue;
		network=true;server=true;players=1;world=1;distinctWorldHandles=true;
		UnitOrders visual,simulation;visual.m_HealVars=simulation.m_HealVars=true;
		simulation.m_Tail.podTeam=visual.m_Tail.podTeam=-1;
		visual.ClearTacticalInput();
		objects={{1,producer==1?"CLASS_RECYCLER":"CLASS_FACTORY",true}};
		visible["|CommandPanel"]=visible["|CommandPanel.Command2"]=true;visible["|CommandPanel.Command9"]=false;
		row2="Scavenger";values["vrv.orders.immediaterecycler"]=values["vrv.orders.immediatefactory"]=0;
		visual.UpdateCommandPanel();
		if(key==0) {
			Check(visual.m_AutoBuildUseKeyF && !vrv::input::RowListed(0),
				"universal key F AutoBuild publishes without capturing native key 0");
			Check(visual.ToggleImmediateBuild() && AutoBuildToggleRequest()==producer,
				"slot 11 (F) captures the producer AutoBuild request across worlds");
		} else {
			Check(vrv::input::RowListed(key),"the actual producer row is published before native dispatch");
			Check(vrv::input::QueueKey(key),"native producer key enters the same bridge as tactical digits");
			Check(visual.NativeCommandKey(key),"a GUI notification of the same native press remains accepted");
			Check(!PodToggleRequest() && AutoBuildToggleRequest()==0,"a duplicated native/GUI producer notification cannot toggle twice");
		}
		objects[0].selected=false;visible["|CommandPanel"]=false;vrv::input::NativeContextChanged();
		visual.UpdateCommandPanel();world=0;
		simulation.ApplyTacticalInput(10);
		Check(key==0?simulation.m_ImmediateBuild[producer-1]==1:simulation.m_Tail.podTeam==0,
			"producer input applies the pre-dispatch request after native selection disappears");
		Check(vrv::input::QueuedKeys()==0,"producer input drains once without a stranded native bit");
		simulation.ApplyTacticalInput(10);
		Check(key==0?simulation.m_ImmediateBuild[producer-1]==1:simulation.m_Tail.podTeam==0,
			"a second simulation tick cannot toggle the producer back");
		world=1;objects[0].selected=true;visible["|CommandPanel"]=true;visual.UpdateCommandPanel();
		Check(key==0?active["VrvCommandFOn"]:active["VrvCommand9"],
			"visual captions reflect authoritative AutoBuild On (slot 11) or AutoPod Off after the shared request");
		visual.ClearTacticalInput();
	}
	for(int failure:{0,1,2,3}) {
		network=true;server=true;players=1;world=1;distinctWorldHandles=true;
		UnitOrders visual,simulation;visual.m_HealVars=simulation.m_HealVars=true;visual.ClearTacticalInput();
		objects={{1,"CLASS_RECYCLER",true}};
		visible["|CommandPanel"]=visible["|CommandPanel.Command2"]=true;visible["|CommandPanel.Command9"]=false;row2="Scavenger";
		visual.UpdateCommandPanel();visual.ToggleImmediateBuild();
		if(failure==0) objects[0].alive=false;
		if(failure==1) objects[0].team=2;
		if(failure==2) objects[0].cls="CLASS_FACTORY";
		if(failure==3) players=2;
		world=0;simulation.ApplyTacticalInput(10);
		Check(simulation.m_ImmediateBuild[0]==0 && simulation.m_ImmediateBuild[1]==0,"dead/captured/replaced producers and joined clients reject pending automation");
		visual.ClearTacticalInput();
	}
	{
		network=true;server=true;players=1;world=1;distinctWorldHandles=true;
		UnitOrders visual,simulation;visual.m_HealVars=simulation.m_HealVars=true;
		visual.m_Tail.podTeam=simulation.m_Tail.podTeam=-1;visual.ClearTacticalInput();
		objects={{1,"CLASS_RECYCLER",true}};visible["|CommandPanel"]=visible["|CommandPanel.Command2"]=true;
		visible["|CommandPanel.Command9"]=false;row2="Scavenger";
		visual.UpdateCommandPanel();
		Check(visual.ToggleImmediateBuild() && visual.NativeCommandKey(9),"GUI-only producer buttons capture their two independent requests");
		objects[0].selected=false;world=0;simulation.ApplyTacticalInput(10);
		Check(simulation.m_ImmediateBuild[0]==1 && simulation.m_Tail.podTeam==0,"GUI-only requests reach simulation with no selection in that world");
		world=1;objects[0].selected=true;visual.UpdateCommandPanel();
		Check(active["VrvCommandFOn"] && active["VrvCommand9"],"GUI-only clicks show real simulation state in both producer captions");
		visual.m_Tail.podTeam=0; // Deliberately stale visual copy while simulation turns On.
		Check(visual.NativeCommandKey(9),"AutoPod Off can request On through the same GUI path");
		world=0;simulation.ApplyTacticalInput(10);
		Check(simulation.m_Tail.podTeam==1 && simulation.m_Tail.podNext==0,"AutoPod On arms the authoritative team's next pod build");
		world=1;visual.UpdateCommandPanel();
		Check(active["VrvCommand9On"] && !active["VrvCommand9"],"AutoPod On caption does not read a stale visual Off state");
		visual.NativeCommandKey(9);world=0;simulation.ApplyTacticalInput(10);
		podAvailable=false;world=1;visual.NativeCommandKey(9);world=0;simulation.ApplyTacticalInput(10);
		Check(simulation.m_Tail.podTeam==0,"a recycler with no service-pod recipe remains Off instead of showing a false On");
		podAvailable=true;world=1;
		visual.ClearTacticalInput();
	}
	distinctWorldHandles=false;world=1;ui.m_HealVars=false;
	// The UI owns one selected Scout even when other mission worlds have no
	// script selection, or only remember the mixed F4 group. Those worlds
	// must not hide/relabel the visible rows between UI timer callbacks.
	for(bool mpi:{false,true}) {
		network=mpi;players=1;server=true;world=1;distinctWorldHandles=true;
		objects={{1,"CLASS_WINGMAN",true},{1,"CLASS_TURRETTANK",false}};
		row2="Go To Nav";row6="";
		visible["|CommandPanel"]=visible["|CommandPanel.Command2"]=true;
		visible["|CommandPanel.Command6"]=false;
		ui.m_HealVars=true;ui.UpdateCommandPanel();
		Check(active["VrvCommand6"]&&active["VrvCommand7"]&&active["VrvCommand8"],"UI-selected Scout initially offers Hunt, Defend and Secure Pools");
		const auto initialRows=active;const int initialActivations=activations;
		UnitOrders simulation;
		for(int tick=0;tick<30;++tick) {
			world=tick%3;
			objects[0].selected=false;objects[1].selected=(tick%2)!=0;
			simulation.UpdateCommandPanel(false);
			Check(active==initialRows&&activations==initialActivations,"periodic mission-world updates cannot blink the selected Scout command rows");
		}
		Check(vrv::input::QueueKey(7),"the stable Scout row keeps accepting its keyboard digit between UI refreshes");
		const int previousDefended=defended;world=0;simulation.ApplyTacticalInput(10);
		Check(defended==previousDefended+1,"the stable row retains the UI-selected Scout instead of another world's turret");
		world=2;objects[0].selected=false;objects[1].selected=true;
		ui.PollTacticalInput(true);
		Check(active["VrvCommand6Turret"]&&!active["VrvCommand6"]&&active["VrvCommand7"]&&active["VrvCommand8"],"a real UI selection change updates the role-specific row");
		visible["|CommandPanel"]=false;ui.PollTacticalInput(true);
		Check(!active["VrvCommand6Turret"]&&!active["VrvCommand7"]&&!active["VrvCommand8"],"closing the native panel removes custom rows on the next UI refresh");
		ui.ClearTacticalInput();
	}
	network=false;world=1;distinctWorldHandles=false;ui.m_HealVars=false;

    {
        world=1;network=false;ui.m_HealVars=true;ui.m_ReactiveGoto=1;
        objects={{1,"CLASS_RECYCLER",true}};visible["|CommandPanel"]=true;
        visible["|CommandPanel.Command9"]=false;visible["|CommandPanel.Command0"]=false;
        ui.ClearTacticalInput();memset(fixtureKeys,0,sizeof(fixtureKeys));ui.UpdateCommandPanel();
        fixtureKeys[0x39]=0x8000;ui.PollTacticalInput(true);
        Check(vrv::input::QueuedKeys()&vrv::input::KEY9,"physical9 reaches AutoPod when the engine has no native ninth row");
        const int before=ui.m_Tail.podTeam;world=0;ui.ApplyTacticalInput(10);world=1;
        Check(ui.m_Tail.podTeam!=before,"physical AutoPod9 actually toggles the owning simulation state");
        ui.PollTacticalInput(true);Check(!(vrv::input::QueuedKeys()&vrv::input::KEY9),"holding9 does not toggle AutoPod repeatedly");
        fixtureKeys[0x39]=0;ui.PollTacticalInput(true);
        vrv::input::QueueKey(9);fixtureKeys[0x39]=0x8000;ui.PollTacticalInput(true);
        Check(vrv::input::QueuedKeys()==vrv::input::KEY9,"a native9 and fallback9 coalesce into one toggle");
        fixtureKeys[0x39]=0;ui.PollTacticalInput(true);ui.ClearTacticalInput();
        vrv::gameprefs::keepCommandMenu=1;commands.clear();CloseTacticalMenu(vrv::input::PanelEpoch());FlushTacticalMenuClose();
        Check(commands.empty(),"keep-menu preference suppresses tactical automatic close");
        vrv::gameprefs::keepCommandMenu=0;
    }
	// T-332: hover craft have no native seventh or eighth command, so the
	// engine drops those digits before the panel sees them while VRV draws the
	// Defend and Secure Pools rows. Windows' key state has to reach them, and
	// only them: a native row, a production slot and a squad member keep their
	// digits.
	{
		ui.ClearTacticalInput();ui.m_ReactiveGoto=1;
		network=false;world=1;row2="Go To Nav";
		visible["|CommandPanel"]=visible["|CommandPanel.Command2"]=true;
		visible["|CommandPanel.Command7"]=visible["|CommandPanel.Command8"]=false;
		memset(fixtureKeys,0,sizeof(fixtureKeys));
		objects={{1,"CLASS_WINGMAN",true}};
		ui.UpdateCommandPanel();
		Check(ui.m_PanelMode==3,"a combat group offers Defend 7 and Secure Pools 8");
		fixtureKeys[0x37]=0x8000;
		const int beforeDigit=defended;
		ui.PollTacticalInput(true);
		Check(SoloTacticalQueue().size()==1,"the physical 7 of a drawn row is captured once");
		world=0;ui.ApplyTacticalInput(10);world=1;
		Check(defended==beforeDigit+1,"the captured digit starts the real Defend order for the group");
		ui.PollTacticalInput(true);
		Check(SoloTacticalQueue().empty(),"a held digit gives one order, not one per turn");
		fixtureKeys[0x37]=0;ui.PollTacticalInput(true);
		// A queued native snapshot wins over a later physical-key poll.
		ui.ClearTacticalInput();vrv::input::QueuedKeys()=vrv::input::KEY7;
		fixtureKeys[0x37]=0x8000;ui.PollTacticalInput(true);
		Check(vrv::input::TakeQueuedKeys()==vrv::input::KEY7 && SoloTacticalQueue().empty(),"the native snapshot is preserved instead of recapturing a physical copy");
		fixtureKeys[0x37]=0;ui.ClearTacticalInput();ui.PollTacticalInput(true);
		fixtureKeys[0x38]=0x8000;
		const int beforeSecure=securedUnits;
		ui.PollTacticalInput(true);world=0;ui.ApplyTacticalInput(10);world=1;
		Check(securedUnits==beforeSecure+1,"the physical 8 of a drawn row starts Secure Pools");
		fixtureKeys[0x38]=0;ui.PollTacticalInput(true);
		// The engine's own row 7 (a morph craft): its digit already ran there.
		visible["|CommandPanel.Command7"]=true;
		fixtureKeys[0x37]=0x8000;ui.PollTacticalInput(true);
		Check(SoloTacticalQueue().empty(),"a native row 7 keeps its own digit");
		fixtureKeys[0x37]=0;visible["|CommandPanel.Command7"]=false;ui.PollTacticalInput(true);
		// T-333: a combat group of nine drew Defend 7 and Secure Pools 8 and no
		// key acted on it. With nine selected the engine lists the members on
		// rows 1..9 and VRV's drawn rows covered 7 and 8, so the member list
		// took the digits. The row the player sees has to win.
		objects.clear();for(int i=0;i<9;++i) objects.push_back({1,"CLASS_ASSAULTTANK",true,true,false,0,0});
		ui.ClearTacticalInput();ui.UpdateCommandPanel();
		Check(ui.m_PanelMode==3,"a combat group of nine still offers Defend 7 and Secure Pools 8");
		const int beforeGroup=defended;
		Check(ui.NativeCommandKey(7),"the group's own digit reaches the drawn Defend row");
		world=0;ui.ApplyTacticalInput(10);world=1;
		Check(defended==beforeGroup+9,"Defend orders every craft of the group");
		ui.ClearTacticalInput();
		const int beforeGroupSecure=securedUnits;
		Check(ui.NativeCommandKey(8),"the group's own digit reaches the drawn Secure Pools row");
		world=0;ui.ApplyTacticalInput(10);world=1;
		Check(securedUnits==beforeGroupSecure+9,"Secure Pools sends every craft of the group");
		// The real native callback only queues the digit, then the engine can
		// narrow/clear selection before world zero drains it. Keep the squad
		// and menu settings that were visible when that digit was pressed.
		ui.m_HealVars=true;
		for(bool mpi:{false,true}) for(int key:{6,7,8}) {
			network=mpi;players=1;world=1;distinctWorldHandles=true;
			objects.clear();
			for(int i=0;i<9;++i) objects.push_back({1,i<3?"CLASS_WINGMAN":i<6?"CLASS_ASSAULTTANK":"CLASS_MORPHTANK",true});
			ui.ClearTacticalInput();row2="Go To Nav";
			values["vrv.orders.huntmode"]=HuntTactics::DESTROY;values["vrv.orders.securemode"]=2;
			ui.UpdateCommandPanel();
			Check(vrv::input::QueueKey(key),"the native observer queues the drawn squad order");
			values["vrv.orders.huntmode"]=values["vrv.orders.securemode"]=0;
			for(auto &object:objects) object.selected=false;
			objects[key-1].selected=true;
			row2="Scout"; // Native member selection may also replace the page.
			ui.UpdateCommandPanel();
			if(key>=7) fixtureKeys[0x30+key]=0x8000;
			values[key==6?"vrv.orders.hunttrigger":key==7?"vrv.orders.defendtrigger":"vrv.orders.securetrigger"]=1;
			ui.PollTacticalInput(true);
			const int before=key==6?hunted:key==7?defended:securedUnits;
			world=0;ui.ApplyTacticalInput(10);
			const int after=key==6?hunted:key==7?defended:securedUnits;
			Check(after==before+9,"native dispatch preserves every mixed-squad member across selection/page changes");
			if(key==6) Check(huntMode==HuntTactics::DESTROY,"Hunt retains Destroy across native dispatch and later menu edits");
			if(key==8) Check(secureMode==2,"Secure Pools retains the mode visible before native dispatch");
			ui.ApplyTacticalInput(10);
			Check((key==6?hunted:key==7?defended:securedUnits)==after,"the queued native squad order is applied once");
			Check(!commands.empty()&&commands.back()=="control.command.cancel","the deferred squad order closes the native panel");
			memset(fixtureKeys,0,sizeof(fixtureKeys));world=1;ui.PollTacticalInput(true);
		}
		for(int invalidation:{0,1,2,3}) {
			network=true;players=1;world=1;row2="Go To Nav";
			objects.assign(9,{1,"CLASS_WINGMAN",true});
			ui.ClearTacticalInput();ui.UpdateCommandPanel();
			Check(vrv::input::QueueKey(7),"a squad order is queued before its authority or membership changes");
			if(invalidation==0) players=2;
			if(invalidation==1) objects[8].team=2;
			if(invalidation==2) objects[8].alive=false;
			if(invalidation==3) ui.ClearTacticalInput();
			const int before=defended;
			world=0;ui.ApplyTacticalInput(10);
			Check(defended==before+(invalidation==2?8:0),"Defend keeps eight survivors after a casualty; join, ownership change and reset still reject stale input");
			Check(vrv::input::TakeQueuedKeys()==0,"invalidated squad input cannot replay later");
		}
		distinctWorldHandles=false;world=1;network=false;row2="Go To Nav";
		ui.ClearTacticalInput();objects={{1,"CLASS_WINGMAN",true}};ui.UpdateCommandPanel();
		// A producer: 7 and 8 are production slots, mode 4 has no Defend row.
		objects={{1,"CLASS_RECYCLER",true}};ui.UpdateCommandPanel();
		fixtureKeys[0x37]=0x8000;fixtureKeys[0x38]=0x8000;ui.PollTacticalInput(true);
		Check(SoloTacticalQueue().empty()&&ui.m_PanelMode==4,"production slots 7 and 8 keep their digits");
		fixtureKeys[0x37]=fixtureKeys[0x38]=0;ui.PollTacticalInput(true);
		// A joined game: every digit stays the engine's own.
		objects={{1,"CLASS_WINGMAN",true}};network=true;players=2;ui.UpdateCommandPanel();
		fixtureKeys[0x37]=0x8000;ui.PollTacticalInput(true);
		Check(SoloTacticalQueue().empty(),"a joined MPI client never reads a local digit as an order");
		fixtureKeys[0x37]=0;network=false;players=1;ui.ClearTacticalInput();
	}
	// A visible role-specific row must be owned by the keyboard observer too.
	// Native MPI may omit slot 6 entirely for these classes.
	network=true;server=true;players=1;world=1;distinctWorldHandles=true;
	visible["|CommandPanel"]=visible["|CommandPanel.Command2"]=true;
	visible["|CommandPanel.Command6"]=false;row2="Go To Nav";row6="";ui.m_HealVars=true;
	for(const char* role:{"CLASS_SERVICE","CLASS_SERVICEH","CLASS_SCAVENGER","CLASS_SCAVENGERH","CLASS_APC","CLASS_TURRETTANK"}) {
		objects={{1,role,true}};ui.ClearTacticalInput();ui.UpdateCommandPanel();
		const auto beforeRole=roleOrders.size();
		NativeCommandInput(commandCRC[1]); // Physical item6 through the production observer.
		Check(vrv::input::QueuedKeys()==vrv::input::KEY6,"a displayed MPI role-6 row is published to the native keyboard bridge");
		world=0;ui.ApplyTacticalInput(10);world=1;
		Check(roleOrders.size()==beforeRole+1,"the keyboard starts the same medic/scavenger/APC/turret role as its mouse row");
	}
	objects={{1,"CLASS_WINGMAN",true},{1,"CLASS_TURRETTANK",true}};
	ui.ClearTacticalInput();ui.UpdateCommandPanel();
	Check(!active["VrvCommand6"]&&!active["VrvCommand6Turret"]&&!vrv::input::RowListed(6),"a mixed role group with no visible slot6 cannot advertise a phantom keyboard order");
	for(bool mpi:{false,true}) {
		network=mpi;players=1;world=1;distinctWorldHandles=true;
		objects={{1,"CLASS_WINGMAN",true}};row2="Go To Nav";row6="";
		ui.ClearTacticalInput();ui.UpdateCommandPanel();
		NativeCommandInput(commandCRC[1]);
		Check(ui.NativeCommandKey(7),"an active mission can have native and GUI orders pending at exit");
		UnitRadio::ObserveSelection({HandleFor(1)});
		Check(vrv::input::QueuedKeys()!=0&&!SoloTacticalQueue().empty()&&MenuCloseRequest(),"exit fixture contains each pending input carrier");
		const int releases=runtimeReleases,stops=wheelStops,cursors=cursorStops,feedReleases=killfeedReleases;
		if(mpi) {Strategy02 mission;mission.PostRun();} else {instantMission mission;mission.PostRun();}
		Check(wheelStops==stops+1,"IA and MPI mission end stop the editor wheel's thread before the DLL can go");
		Check(cursorStops==cursors+1,"IA and MPI mission end stop the HUD panel's cursor thread and give the game its mouse back");
		Check(vrv::input::QueuedKeys()==0&&SoloTacticalQueue().empty()&&PublishedTacticalCommands().empty()&&!MenuCloseRequest(),
			"IA and MPI mission end clear native keys, selection snapshots and delayed menu closes");
		Check(RadioSelection().empty()&&runtimeReleases==releases+1,"mission end also clears radio selection and releases runtime data");
		Check(killfeedReleases==feedReleases+1&&cosmeticReleaseOrder,"Killfeed releases before native resources in IA and Strategy PostRun");
		objects={{1,"CLASS_WINGMAN",false}};world=0;
		const int prior=hunted+defended+securedUnits;const auto priorCommands=commands.size();
		ui.ApplyTacticalInput(10);FlushTacticalMenuClose();
		Check(hunted+defended+securedUnits==prior&&commands.size()==priorCommands,"a new mission reusing sequence 1 cannot receive the previous mission's orders or close retry");
	}
	for(bool initialMission:{false,true}) {
		network=false;world=1;objects={{1,"CLASS_WINGMAN",true}};
		ui.ClearTacticalInput();ui.UpdateCommandPanel();NativeCommandInput(commandCRC[1]);
		Check(ui.NativeCommandKey(7),"load fixture captures an old UI order");
		UnitRadio::ObserveSelection({HandleFor(1)});
		world=0;const int beforeWrites=writes;
		Check(ui.Load(initialMission)==initialMission,"load boundary preserves initial/runtime stream semantics");
		Check(SoloTacticalQueue().empty()&&PublishedTacticalCommands().empty()&&vrv::input::QueuedKeys()==0&&!MenuCloseRequest()&&RadioSelection().empty(),
			"authoritative mission load discards UI requests and radio selection from the previous world state");
		Check(writes==beforeWrites,"loading before custom UI preparation does not write unknown interface variables");
	}
	world=1;objects={{1,"CLASS_WINGMAN",true}};ui.ClearTacticalInput();ui.UpdateCommandPanel();
	NativeCommandInput(commandCRC[1]);world=2;
	Check(ui.Load(true)&&vrv::input::QueuedKeys()!=0,"visual-world initialization does not discard the authoritative world's accepted input");
	ui.ClearTacticalInput();
	for(bool mpi:{false,true}) for(int key:{6,7,8}) {
		network=mpi;players=1;world=1;distinctWorldHandles=true;foreground=true;
		visible["|CommandPanel"]=visible["|CommandPanel.Command2"]=true;
		visible["|CommandPanel.Command6"]=visible["|CommandPanel.Command7"]=visible["|CommandPanel.Command8"]=false;
		memset(fixtureKeys,0,sizeof(fixtureKeys));objects.assign(9,{1,"CLASS_WINGMAN",true});row2="Go To Nav";
		ui.ClearTacticalInput();ui.PollTacticalInput(true);
		NativeCommandInput(commandContextCRC[0]);row2="Scout";
		NativeCommandInput(commandCRC[key-5]);
		for(auto& object:objects) object.selected=false;objects[key-1].selected=true;row2="Go To Nav";
		fixtureKeys[0x30+key]=0x8000;const auto beforePress=commands.size();
		ui.PollTacticalInput(true);
		Check(SoloTacticalQueue().empty()&&commands.size()==beforePress,"the member digit still held at the next UI timer cannot become a second tactical order");
		fixtureKeys[0x30+key]=0;ui.PollTacticalInput(true);
		ui.ClearTacticalInput();
	}
	network=true;players=1;world=1;objects={{1,"CLASS_APC",true}};row2="Go To Nav";row6="";
	memset(fixtureKeys,0,sizeof(fixtureKeys));ui.ClearTacticalInput();ui.PollTacticalInput(true);
	fixtureKeys[0x36]=0x8000;ui.PollTacticalInput(true);
	Check(SoloTacticalQueue().size()==1&&SoloTacticalQueue()[0].role==64,"physical 6 reaches Air Raid even when the native panel has no slot6 dispatcher");
	fixtureKeys[0x36]=0;ui.PollTacticalInput(true);ui.ClearTacticalInput();
	for(bool menu:{false,true}) {
		network=false;objects={{1,"CLASS_WINGMAN",true}};memset(fixtureKeys,0,sizeof(fixtureKeys));
		foreground=true;values["options.entered"]=0;ui.PollTacticalInput(true);
		if(menu) values["options.entered"]=1;else foreground=false;
		fixtureKeys[0x37]=0x8000;ui.PollTacticalInput(true);
		foreground=true;values["options.entered"]=0;ui.PollTacticalInput(true);
		Check(SoloTacticalQueue().empty(),"returning from another application or menu cannot reinterpret an already held digit as a new command");
		fixtureKeys[0x37]=0;ui.PollTacticalInput(true);fixtureKeys[0x37]=0x8000;ui.PollTacticalInput(true);
		Check(SoloTacticalQueue().size()==1,"a fresh digit after release still works after a focus/menu transition");
		fixtureKeys[0x37]=0;ui.PollTacticalInput(true);ui.ClearTacticalInput();
	}
	network=false;world=1;objects={{1,"CLASS_WINGMAN",true}};
	memset(fixtureKeys,0,sizeof(fixtureKeys));ui.PollTacticalInput(true);
	NativeCommandInput(commandCRC[2]);fixtureKeys[0x37]=0x8000;
	world=0;Check(ui.Load(true),"new authoritative mission load succeeds while an old digit is held");
	world=1;const auto beforeHeldLoad=commands.size();ui.PollTacticalInput(true);
	Check(SoloTacticalQueue().empty()&&commands.size()==beforeHeldLoad,"a digit held across world replacement cannot become the new mission's first tactical order");
	fixtureKeys[0x37]=0;ui.PollTacticalInput(true);ui.ClearTacticalInput();
	// Execute the production native-MPI application adapter with independent
	// per-peer stream and controller state. Neither peer selects these units.
	network=true;players=2;world=0;distinctWorldHandles=true;
	objects={{1,"CLASS_WINGMAN",false},{2,"CLASS_WINGMAN",false},{2,"CLASS_WINGMAN",false},
		{1,"CLASS_RECYCLER",false},{2,"CLASS_RECYCLER",false}};
	auto storageA=std::make_unique<UnitOrders>(),storageB=std::make_unique<UnitOrders>();
	auto& peerA=*storageA;auto& peerB=*storageB;
	vrv::orders::Stream historyA,historyB;
	int nativeTurn=200;
	const auto deliver=[&](UnitOrders& target,vrv::orders::Stream& history,const std::vector<int>& words,int turn,bool host=false) {
		vrv::orders::Stream sender;Check(sender.Queue(words),"native MPI fixture queues a typed message");
		vrv::orders::stream=history;
		unsigned char frame[1404];size_t n=0;
		while((n=sender.Append(frame,1402))!=0) {frame[n]=0;Check(vrv::orders::stream.Receive(1,2,turn++,frame,n+1,host),"native history authenticates the remote team");}
		target.ApplyNetworkOrders(20);history=vrv::orders::stream;
	};
	for(int key:{6,7,8}) {
		const std::vector<int> order={1,key,key==7?60:2,25,100,0,2,2,3};
		const int before=hunted+defended+securedUnits;
		deliver(peerA,historyA,order,nativeTurn);deliver(peerB,historyB,order,nativeTurn++);
		Check(hunted+defended+securedUnits==before+4,"both peers execute the whole remote 6/7/8 cohort with no local selection");
	}
	const int beforeSpoof=hunted+defended+securedUnits;
	for(auto* peer:{&peerA,&peerB}) {
		auto& history=peer==&peerA?historyA:historyB;
		peer->m_TurnCounter=100;peer->m_NumFighters=3;
		for(int f=0;f<3;++f) peer->m_Fighter[f]=HandleFor(f+1);
		objects[1].command=objects[2].command=CMD_GO;objects[2].who=1;
		deliver(*peer,history,{5,0,1,2},nativeTurn++);
		Check(peer->m_FighterForced[1]==1&&peer->m_FighterForced[0]==0&&peer->m_FighterForced[2]==0&&peer->m_ForcedGotoUntil[1]==180,
			"native forced Go To applies only to the authenticated selected remote fighter");
		deliver(*peer,history,{5,1,1,3},nativeTurn++);
		Check(peer->m_FighterForced[2]==1&&peer->m_ForcedNavUntil[2]==180,"Ctrl Nav keeps a selected pending window and marks an existing Nav order");
		const int before=peer->m_ForcedGotoUntil[1];
		deliver(*peer,history,{5,0,2,2,1},nativeTurn++);
		Check(peer->m_ForcedGotoUntil[1]==before&&peer->m_ForcedGotoUntil[0]==0,"a foreign unit invalidates the entire forced-movement cohort");
		deliver(*peer,history,{5,0,2,2,2},nativeTurn++);
		Check(peer->m_ForcedGotoUntil[1]==before,"duplicate forced-movement identities are rejected");
		peer->m_FighterInGoto[1]=0;enemyShot=1;forcedWhere=0;peer->UpdateFighter(1,20);
		const int beforeAttack=reactiveAttacks;enemyShot=2;peer->UpdateFighter(1,20);
		Check(peer->m_FighterForced[1]==1&&reactiveAttacks==beforeAttack,"the actual reactive controller keeps synchronized forced movement under enemy fire");
		peer->m_TurnCounter=181;forcedWhere=20;peer->UpdateFighter(1,20);
		Check(peer->m_FighterForced[1]==0&&reactiveAttacks==beforeAttack+1,"a new plain Go To after the synchronized window restores normal retaliation");
		objects[0].cls="CLASS_ASSAULTTANK";objects[0].command=CMD_GO;
		const int heavyBefore=reactiveAttacks;
		peer->m_FighterInGoto[0]=0;enemyShot=1;peer->UpdateFighter(0,20);
		enemyShot=3;peer->UpdateFighter(0,20);
		Check(reactiveAttacks==heavyBefore && objects[0].command==CMD_GO,"a heavy assault unit keeps its manual CMD_GO reposition order under fire instead of stopping to Attack");
		objects[0].cls="CLASS_WINGMAN";
	}
	// Offline 3-way Go To / Go To Nav mode (0 = Forced, 1 = React, 2 = Attack Move) + Ctrl override.
	{
		const bool savedNet=network;
		network=false;
		UnitOrders navMode;
		navMode.m_TurnCounter=200;navMode.m_NumFighters=1;navMode.m_Fighter[0]=HandleFor(2);
		objects[1].cls="CLASS_WINGMAN";objects[1].team=2;objects[1].command=CMD_GO;objects[1].who=3;
		objects[0].cls="CLASS_WINGMAN";objects[0].team=1;objects[0].alive=true;
		nearestEnemyHandle=HandleFor(1);
		// Mode 2 (Attack Move): proactively engages visible enemy on Go To Nav without being shot.
		vrv::gameprefs::gotoModePref=2.f;enemyShot=1;
		int before=reactiveAttacks;
		navMode.m_FighterInGoto[0]=0;navMode.m_FighterForced[0]=0;navMode.m_ForceUntil=0;
		navMode.UpdateFighter(0,20);
		Check(reactiveAttacks==before+1 && navMode.m_FighterInGoto[0]==2 && navMode.m_FighterTarget[0]==HandleFor(1),
			"Attack-Move Go To Nav proactively engages a visible nearby enemy");
		// Ctrl forced Go To Nav ignores enemies even in Attack-Move mode.
		before=reactiveAttacks;
		navMode.m_FighterInGoto[0]=0;navMode.m_FighterForced[0]=0;navMode.m_ForceUntil=240;
		navMode.UpdateFighter(0,20);
		Check(reactiveAttacks==before && navMode.m_FighterForced[0]==1,
			"forced Go To Nav ignores nearby enemies in Attack-Move mode");
		// Mode 1 (React): ignores nearby enemy until actually hit.
		vrv::gameprefs::gotoModePref=1.f;navMode.m_ForceUntil=0;enemyShot=1;before=reactiveAttacks;
		navMode.m_FighterInGoto[0]=0;navMode.m_FighterForced[0]=0;
		navMode.UpdateFighter(0,20);
		Check(reactiveAttacks==before,"Reactive Go To Nav does not attack before being hit");
		enemyShot=2;navMode.UpdateFighter(0,20);
		Check(reactiveAttacks==before+1,"Reactive Go To Nav retaliates when hit");
		// Mode 0 (Forced): ignores enemies even when hit.
		vrv::gameprefs::gotoModePref=0.f;enemyShot=1;before=reactiveAttacks;
		navMode.m_FighterInGoto[0]=0;navMode.m_FighterForced[0]=0;
		navMode.UpdateFighter(0,20);
		enemyShot=3;navMode.UpdateFighter(0,20);
		Check(reactiveAttacks==before,"Forced Go To Nav ignores enemies even when hit");
		vrv::gameprefs::gotoModePref=2.f;nearestEnemyHandle=0;network=savedNet;
	}
	deliver(peerA,historyA,{1,7,60,25,100,0,2,1,2},nativeTurn++);
	Check(hunted+defended+securedUnits==beforeSpoof,"one foreign-team unit invalidates the entire remote command");
	for(auto* peer:{&peerA,&peerB}) {
		auto& history=peer==&peerA?historyA:historyB;
		deliver(*peer,history,{1,0,1,0,0,0,1,5},nativeTurn++);
		Check(peer->m_NetworkAuto[2].immediate[0]==1 && peer->m_NetworkAuto[1].immediate[0]==0,"remote AutoBuild toggles only its authenticated team's recycler");
		deliver(*peer,history,{1,9,0,0,0,0,1,5},nativeTurn++);
		Check(peer->m_NetworkAuto[2].podTeam==0 && peer->m_NetworkAuto[1].podTeam==-1,"remote AutoPod Off leaves the other team untouched");
		deliver(*peer,history,{1,9,0,0,0,0,1,5},nativeTurn++);
		Check(peer->m_NetworkAuto[2].podTeam==2,"remote AutoPod On uses its own producer instead of the local player's");
		deliver(*peer,history,{2,3,18,2,19,4,20,1},nativeTurn++);
		Check(peer->m_NetworkAuto[2].recycler==2 && peer->m_NetworkAuto[2].factory==4 && peer->m_NetworkAuto[2].build.producer==1 &&
			peer->m_NetworkAuto[1].factory==3,"remote production choices remain independent from the local team's defaults");
		deliver(*peer,history,{2,2,1,30,2,12},nativeTurn++,true);
		Check(vrv::orders::TeamValue(2,1,0)==30 && vrv::orders::TeamValue(2,2,0)==12 && vrv::orders::TeamValue(1,1,0)==25,
			"commander changes apply to its own team without changing another team's repair rules");
		deliver(*peer,history,{2,2,1,31,2,1000},nativeTurn++,true);
		Check(vrv::orders::TeamValue(2,1,0)==30 && vrv::orders::TeamValue(2,2,0)==12,"invalid scoped settings reject atomically");
		deliver(*peer,history,{2,1,1,31},nativeTurn++);
		Check(vrv::orders::TeamValue(2,1,0)==31 && vrv::orders::TeamValue(1,1,0)==25,"a client changes only its own repair rule");
		deliver(*peer,history,{3,1},nativeTurn++);
		Check(peer->m_NetworkAuto[2].selected==1 && peer->m_NetworkAuto[1].selected==0,"automation consumes replicated per-team selection state");
	}
	for(auto* peer:{&peerA,&peerB}) {
		auto& history=peer==&peerA?historyA:historyB;
		deliver(*peer,history,{2,1,3,3},nativeTurn++);
		Check(vrv::orders::TeamValue(2,3,-1)==3,"new combat Secure policy is an ordinary replicated team setting");
		deliver(*peer,history,{2,1,3,0},nativeTurn++);
		Check(vrv::orders::TeamValue(2,3,-1)==0 && vrv::orders::TeamValue(1,3,-1)==3,
			"Secure to Defend accepts zero atomically and preserves the other team's policy");
	}
	remoteThug=true;
	deliver(peerA,historyA,{2,5,16,1,17,45,9,0,7,0,24,1},nativeTurn++);
	Check(vrv::orders::TeamValue(2,16,-1)==1 && vrv::orders::TeamValue(2,17,-1)==45 &&
		vrv::orders::TeamValue(2,9,-1)==0 && vrv::orders::TeamValue(2,7,-1)==0 && vrv::orders::TeamValue(2,24,-1)==1,
		"Thug controls its own Hunt, Defend, Heal All, Auto Target and new-turret tactics");
	Check(vrv::orders::TeamValue(1,16,-1)==2 && vrv::orders::TeamValue(1,17,-1)==100 && vrv::orders::TeamValue(1,9,-1)==2,
		"Thug tactical edits preserve commander settings");
	const auto deniedBuild=peerA.m_NetworkAuto[2].build.producer;
	deliver(peerA,historyA,{2,1,20,2},nativeTurn++);
	deliver(peerA,historyA,{1,0,1,0,0,0,1,5},nativeTurn++);
	Check(peerA.m_NetworkAuto[2].build.producer==deniedBuild && peerA.m_NetworkAuto[2].immediate[0]==1,
		"Thug cannot change AutoBuild policy or toggle production even for an owned producer");
	deliver(peerA,historyA,{2,1,48,0},nativeTurn++);
	Check(vrv::orders::rules.values[48]==1,"Thug cannot change host-owned Jet physics");
	const int talk=vrv::orders::rules.values[5];
	deliver(peerA,historyA,{2,1,5,1},nativeTurn++);
	Check(vrv::orders::rules.values[5]==talk,"personal radio choices cannot enter shared simulation rules");
	remoteThug=false;vrv::orders::teamRules={};
	{
		auto menuStorage=std::make_unique<UnitOrders>();auto &menuClient=*menuStorage;menuClient.m_HealVars=true;
		vrv::orders::localInput={};
		vrv::orders::rules.ready=1;VrvPreferences::Defaults(vrv::orders::rules.values.data());
		vrv::orders::InitializeTeamRules();
		menuClient.PollNetworkOptions();
		const char *name=VrvPreferences::options[74].name;
		const int idleWrites=writes;
		for(int tick=0;tick<30;++tick) menuClient.PollNetworkOptions();
		pressedRadio=name;pressedValue=1; // mouse down changes ICButton before its bound variable.
		for(int tick=0;tick<10;++tick) menuClient.PollNetworkOptions();
		Check(pressedValue==1 && values[name]==0,"a held radio choice survives multiple UI polls before mouse release");
		Check(writes==idleWrites,"unchanged menu polls send no native variable notifications");
		values[name]=pressedValue;pressedRadio.clear(); // native release commits the held value.
		menuClient.PollNetworkOptions();
		Check(values[name]==1 && vrv::orders::localInput.pending[74]==1,"ordinary mouse release queues the original choice once");
		values[name]=1;menuClient.PollNetworkOptions();
		Check(values[name]==1 && vrv::orders::TeamValue(1,74,-1)==0,"a menu click shows its requested value before lockstep acknowledgement");
		for(int prediction=0;prediction<12;++prediction) {
			auto freshWorld=std::make_unique<UnitOrders>();freshWorld->m_HealVars=true;
			freshWorld->PollNetworkOptions();menuClient.PollNetworkOptions();
			Check(values[name]==1,"a fresh prediction-world observer cannot discard a pending menu click");
		}
		for(int tick=0;tick<30;++tick)menuClient.PollNetworkOptions();
		Check(values[name]==1,"delayed native acknowledgement never snaps a clicked setting back to its old value");
		values[name]=0;menuClient.PollNetworkOptions();values[name]=1;menuClient.PollNetworkOptions();
		const int latestRevision=vrv::orders::localInput.pendingRevision;
		vrv::orders::teamRules[1].values[74]=1;
		vrv::orders::localInput.appliedRevision[1]=latestRevision-2;menuClient.PollNetworkOptions();
		Check(vrv::orders::localInput.pendingRevision==latestRevision,"an older identical-value acknowledgement cannot retire the latest rapid edit");
		vrv::orders::teamRules[1].values[74]=0;menuClient.PollNetworkOptions();
		Check(values[name]==1,"an older acknowledgement cannot overwrite a newer rapid edit");
		vrv::orders::teamRules[1].values[74]=1;vrv::orders::localInput.appliedRevision[1]=latestRevision;menuClient.PollNetworkOptions();
		Check(values[name]==1 && vrv::orders::localInput.pending[74]<0,"the matching native acknowledgement retires the pending value");
		vrv::orders::teamRules[1].values[74]=0;menuClient.PollNetworkOptions();
		Check(values[name]==0,"after acknowledgement later authoritative updates are displayed normally");
		vrv::orders::stream.Clear();
		const char *mode="vrv.orders.secureturretnavmode";
		const char *modeSeen="vrv.orders.secureturretnavmodeseen";
		const char *unitMode="vrv.orders.secureunitnavmode";
		values[modeSeen]=-1;values["vrv.orders.secureunitnavmodeseen"]=-1;
		values[VrvPreferences::options[75].name]=1;
		VrvPreferences::SecureNavUi(false);
		Check(values[mode]==0,"disabled legacy Nav projects only Off even when it remembers Near first");
		values[VrvPreferences::options[75].name]=0;
		menuClient.PollNetworkOptions();
		const int navIdleWrites=writes;
		pressedRadio=mode;pressedValue=2;
		for(int tick=0;tick<10;++tick) menuClient.PollNetworkOptions();
		Check(writes==navIdleWrites && pressedValue==2,"combined Nav radio survives idle native polls while held");
		values[mode]=2;pressedRadio.clear();menuClient.PollNetworkOptions();
		Check(values[mode]==2 && vrv::orders::localInput.pending[74]==1 && vrv::orders::localInput.pending[75]==1,
			"Near first enables Nav and queues its priority in the same menu revision");
		unsigned char navBytes[1404];const auto navSize=vrv::orders::stream.Append(navBytes,1402);navBytes[navSize]=0;
		vrv::orders::Stream navReceiver;
		Check(navReceiver.Receive(0,1,1,navBytes,navSize+1),"combined Nav choices use the existing native stream");
		const auto navMessages=navReceiver.Take();
		Check(navMessages.size()==1 && navMessages[0].words==std::vector<int>({6,vrv::orders::localInput.pendingRevision,2,74,1,75,1}),
			"Nav enable and priority arrive together in one atomic revision");
		Check(values[unitMode]==0 && vrv::orders::TeamValue(1,74,-1)==0,"Nav UI edit preserves the other row and waits for lockstep");
		for(int tick=0;tick<10;++tick) menuClient.PollNetworkOptions();
		Check(values[mode]==2,"combined choice survives delayed acknowledgement");
		values[mode]=0;menuClient.PollNetworkOptions();
		Check(values[name]==0 && values[VrvPreferences::options[75].name]==1,"Off disables Nav and retains the legacy priority");
		values[mode]=1;menuClient.PollNetworkOptions();
		Check(values[name]==1 && values[VrvPreferences::options[75].name]==0 && values[mode]==1,"Far first re-enables Nav with far priority");
		values[unitMode]=2;menuClient.PollNetworkOptions();
		Check(vrv::orders::localInput.pending[76]==1 && vrv::orders::localInput.pending[77]==1 && values[mode]==1,
			"unit Nav is an independent exclusive choice with the same atomic legacy transport");
		vrv::orders::stream.Clear();menuClient.ClearTacticalInput();
		world=1;players=1;objects={{1,"CLASS_WINGMAN",true}};foreground=true;values["options.entered"]=0;
		fixtureKeys[0x11]=0;menuClient.PollForcedGoto();
		fixtureKeys[0x11]=0x8000;menuClient.PollForcedGoto();
		unsigned char forcedBytes[1404];const auto forcedSize=vrv::orders::stream.Append(forcedBytes,1402);
		forcedBytes[forcedSize]=0;vrv::orders::Stream forcedReceiver;
		Check(forcedReceiver.Receive(0,1,1,forcedBytes,forcedSize+1),"local Ctrl selection enters ordinary native history");
		auto force=forcedReceiver.Take();
		Check(force.size()==1&&force[0].words==std::vector<int>({5,1,1,1}),"Ctrl captures Nav-only force and selected sequence identity");
		menuClient.PollForcedGoto();
		Check(vrv::orders::stream.Append(forcedBytes,1402)==0,"held Ctrl does not flood native history");
		values["options.instant.bool31"]=1;menuClient.PollForcedGoto();
		const auto explicitSize=vrv::orders::stream.Append(forcedBytes,1402);forcedBytes[explicitSize]=0;
		Check(forcedReceiver.Receive(0,1,2,forcedBytes,explicitSize+1),"explicit Ctrl Space uses the same native transport");
		force=forcedReceiver.Take();Check(force.size()==1&&force[0].words[1]==0,"Ctrl Space forces ordinary Go To as well as Nav");
		foreground=false;fixtureKeys[0x11]=0;menuClient.PollForcedGoto();fixtureKeys[0x11]=0x8000;menuClient.PollForcedGoto();
		foreground=true;menuClient.PollForcedGoto();
		Check(vrv::orders::stream.Append(forcedBytes,1402)==0,"a Ctrl press owned by another application is not replayed on focus return");
		fixtureKeys[0x11]=0;menuClient.PollForcedGoto();world=0;
	}
	vrv::orders::stream.Clear();vrv::orders::rules={};
	{
		auto deployOwner=std::make_unique<UnitOrders>();auto& deployUi=*deployOwner;deployUi.m_HealVars=true;
		network=false;world=0;row2="Go To Nav";visible["|CommandPanel"]=visible["|CommandPanel.Command2"]=true;
		objects={{1,"CLASS_RECYCLERVEHICLE",true}};
		deployUi.UpdateCommandPanel();
		Check(active["VrvCommand4"] && vrv::input::RowListed(4),"undeployed recycler offers player-controlled AutoDeploy in slot4");
		deployOrders.clear();
		for(int i=0;i<50;++i) {deployUi.UpdateCommandPanel();deployUi.ApplyTacticalInput(30);}
		Check(deployOrders.empty(),"startup, selection and periodic UI updates never deploy a recycler");
		commandContextCRC[4]=commandCRC[5];
		Check(!NativeCommandInput(commandCRC[5]),"keyboard AutoDeploy retains original native dispatch");
		objects[0].selected=false;commands.clear();audioMessages.clear();deployUi.ApplyTacticalInput(30);
		Check(deployOrders.empty(),"keyboard4 waits while the panel's own order settles (T-488)");
		Check(!commands.empty() && commands.back()=="control.command.cancel","keyboard AutoDeploy closes the command panel (T-488)");
		++deployUi.m_TurnCounter;deployUi.ApplyTacticalInput(30);Check(deployOrders.empty(),"AutoDeploy still waits one turn after the press");
		++deployUi.m_TurnCounter;deployUi.ApplyTacticalInput(30);
		Check(deployOrders==std::vector<Handle>{HandleFor(1)},"keyboard4 applies once, two turns later, using the pre-dispatch captured recycler");
		Check(audioMessages==std::vector<std::string>{"deployed.wav"},"the recycler answers AutoDeploy with its own Deploy report");
		deployUi.m_TurnCounter+=2;deployUi.ApplyTacticalInput(30);Check(deployOrders.size()==1 && audioMessages.size()==1,"drained slot4 has no implicit retry");
		objects[0].selected=true;deployUi.UpdateCommandPanel();
		Check(deployUi.NativeCommandKey(4),"GUI AutoDeploy uses the same published row4 queue");
		deployUi.ApplyTacticalInput(30);deployUi.m_TurnCounter+=2;deployUi.ApplyTacticalInput(30);Check(deployOrders.size()==2,"GUI row4 applies one native placement order");
		row2="Scavenger";deployUi.UpdateCommandPanel();
		Check(!active["VrvCommand4"] && !vrv::input::RowListed(4),"production and member submenus keep native slot4");
		// T-448: the undeployed recycler greys Go To Nav; its Deploy row still
		// marks the main menu. A nav list in row 3 does not.
		row2="Go To Nav";visible["|CommandPanel.Command2"]=false;visible["|CommandPanel.Command3"]=true;row3="Deploy";
		deployUi.UpdateCommandPanel();
		Check(active["VrvCommand4"] && vrv::input::RowListed(4),"a greyed Go To Nav row still offers AutoDeploy beside Deploy");
		row3="Nav 1";deployUi.UpdateCommandPanel();
		Check(!active["VrvCommand4"] && !vrv::input::RowListed(4),"the nav list keeps native slot4");
		objects={{1,"CLASS_WINGMAN",true}};row3="Deploy";deployUi.UpdateCommandPanel();
		Check(!active["VrvCommand7"],"the Deploy row alone never exposes combat orders");
		visible["|CommandPanel.Command2"]=true;visible["|CommandPanel.Command3"]=false;row3="";
		objects={{1,"CLASS_RECYCLERVEHICLE",true}};
		row2="Go To Nav";
		objects={{1,"CLASS_WINGMAN",true}};deployUi.UpdateCommandPanel();
		Check(!active["VrvCommand4"] && !vrv::input::RowListed(4),"ordinary combat craft keep native Hold in slot4");
		network=true;world=0;objects={{1,"CLASS_RECYCLERVEHICLE",false},{2,"CLASS_RECYCLERVEHICLE",false}};
		const size_t prior=deployOrders.size();
		deliver(deployUi,historyA,{1,4,0,0,0,0,1,2},nativeTurn++);deployUi.m_TurnCounter+=2;deployUi.IssueAutoDeploys();
		Check(deployOrders.size()==prior+1 && deployOrders.back()==HandleFor(2),"native MPI history deploys the authenticated remote recycler");
		deliver(deployUi,historyA,{1,4,0,0,0,0,1,1},nativeTurn++);deployUi.m_TurnCounter+=2;deployUi.IssueAutoDeploys();
		Check(deployOrders.size()==prior+1,"remote AutoDeploy cannot command a foreign recycler");
		deployUi.ClearTacticalInput();vrv::orders::stream.Clear();network=false;
	}
	// T-1002, T-1091: service trucks expose 6 (Medics), 7 (Defend medics), 8 (Base
	// medics) in IA and MPI without clobbering native orders; 5 stays the native
	// Pick Me Up.
	{
		auto medicOwner=std::make_unique<UnitOrders>();auto& medicUi=*medicOwner;medicUi.m_HealVars=true;
		network=false;world=0;row2="Go To Nav";visible["|CommandPanel"]=visible["|CommandPanel.Command2"]=true;
		visible["|CommandPanel.Command5"]=true;visible["|CommandPanel.Command6"]=true;
		visible["|CommandPanel.Command7"]=visible["|CommandPanel.Command8"]=false;
		row6="Heal All";
		objects={{1,"CLASS_SERVICE",true},{1,"CLASS_SERVICEH",true}};
		medicModes.clear();
		medicUi.UpdateCommandPanel();
		Check(active["VrvCommand6Medic"] && active["VrvCommand7Medic"] && active["VrvCommand8Medic"] &&
			!active["VrvCommand7"] && !active["VrvCommand8"],
			"service trucks expose 6 Medics, 7 Defend medics and 8 Base medics without Defend or Secure rows");
		Check(!vrv::input::RowListed(5) && vrv::input::RowListed(6) && vrv::input::RowListed(7) && vrv::input::RowListed(8),
			"medic panel publishes keys 6, 7 and 8 and leaves 5 to the native Pick Me Up");
		// Key 5 (keyboard via NativeCommandInput) is the engine's own Pick Me Up.
		commandContextCRC[5]=commandCRC[6];
		vrv::input::TakeQueuedKeys();
		Check(!NativeCommandInput(commandCRC[6]) && vrv::input::QueuedKeys()==0,"keyboard 5 on medic stays native Pick Me Up");
		medicUi.ApplyTacticalInput(10);
		Check(medicModes.empty(),"key 5 gives no medic order");
		// Key 6 (keyboard via NativeCommandInput) -> MODE_MEDICS (0). The native
		// 5 retired the rows; the UI timer draws them again.
		medicUi.UpdateCommandPanel();
		Check(!NativeCommandInput(commandCRC[1]) && vrv::input::QueuedKeys()==vrv::input::KEY6,"keyboard 6 on medic is queued");
		medicUi.ApplyTacticalInput(10);
		Check(medicModes[HandleFor(1)]==HealAll::MODE_MEDICS && medicModes[HandleFor(2)]==HealAll::MODE_MEDICS,
			"key 6 assigns MODE_MEDICS to selected service trucks");
		// Key 6 (GUI click via kHUNT_VAR) -> MODE_MEDICS (0).
		medicModes.clear();medicUi.UpdateCommandPanel();
		values["vrv.orders.hunttrigger"]=1;
		medicUi.PollTacticalInput(true);
		medicUi.ApplyTacticalInput(10);
		Check(medicModes[HandleFor(1)]==HealAll::MODE_MEDICS && medicModes[HandleFor(2)]==HealAll::MODE_MEDICS,
			"row 6 click assigns MODE_MEDICS to selected service trucks");
		// Key 7 (GUI click via kDEFEND_VAR) -> MODE_DEFEND (1).
		medicModes.clear();medicUi.UpdateCommandPanel();
		values["options.instant.bool30"]=1;
		medicUi.PollTacticalInput(true);
		medicUi.ApplyTacticalInput(10);
		Check(medicModes[HandleFor(1)]==HealAll::MODE_DEFEND && medicModes[HandleFor(2)]==HealAll::MODE_DEFEND,
			"key 7 assigns MODE_DEFEND to selected service trucks");
		// Key 8 (GUI click via kSECURE_VAR) -> MODE_BASE (2), never Secure Pools.
		medicModes.clear();medicUi.UpdateCommandPanel();
		const int securedBefore=securedUnits;
		values["options.instant.bool29"]=1;
		medicUi.PollTacticalInput(true);
		medicUi.ApplyTacticalInput(10);
		Check(medicModes[HandleFor(1)]==HealAll::MODE_BASE && medicModes[HandleFor(2)]==HealAll::MODE_BASE && securedUnits==securedBefore,
			"key 8 assigns MODE_BASE to selected service trucks");
		// One truck: 8 is Base medics too, not the VRV Pick Me Up row (T-1081).
		objects={{1,"CLASS_SERVICE",true}};
		medicModes.clear();medicUi.UpdateCommandPanel();
		const int pickupsBefore=pickupRequests;
		Check(!active["VrvCommand8Pickup"] && active["VrvCommand8Medic"],"one service truck draws Base medics on 8, no VRV Pick Me Up");
		Check(!NativeCommandInput(commandCRC[3]) && vrv::input::QueuedKeys()==vrv::input::KEY8,"keyboard 8 on one medic is queued");
		medicUi.ApplyTacticalInput(10);
		Check(medicModes[HandleFor(1)]==HealAll::MODE_BASE && pickupRequests==pickupsBefore,
			"keyboard 8 on one service truck assigns MODE_BASE, never a pickup");
		// MPI lockstep transport for remote team medics on keys 6, 7, 8.
		network=true;world=0;objects={{2,"CLASS_SERVICE",false}};
		medicModes.clear();
		deliver(medicUi,historyA,{1,6,1+HealAll::MODE_MEDICS,0,0,16,1,1},nativeTurn++);
		Check(medicModes[HandleFor(1)]==HealAll::MODE_MEDICS,"MPI key 6 applies MODE_MEDICS");
		deliver(medicUi,historyA,{1,7,1+HealAll::MODE_DEFEND,0,0,16,1,1},nativeTurn++);
		Check(medicModes[HandleFor(1)]==HealAll::MODE_DEFEND,"MPI key 7 applies MODE_DEFEND");
		deliver(medicUi,historyA,{1,8,1+HealAll::MODE_BASE,0,0,16,1,1},nativeTurn++);
		Check(medicModes[HandleFor(1)]==HealAll::MODE_BASE,"MPI key 8 with the medic role applies MODE_BASE");
		// Non-medic selection never lists the medic rows.
		network=false;objects={{1,"CLASS_WINGMAN",true}};
		medicUi.UpdateCommandPanel();
		Check(!active["VrvCommand8Medic"] && !active["VrvCommand7Medic"] && !vrv::input::RowListed(5),
			"combat craft never show medic rows or claim key 5");
		// T-1025: Portable Service Pod packet {7} travels through native history and
		// BUILD_DELAY (79) / MIN_SCAVENGERS (82) are Commander-scoped MPI options.
		pocketNetTeams.clear();
		network=true;world=0;
		deliver(medicUi,historyA,{7},nativeTurn++);
		Check(pocketNetTeams.size()==1 && pocketNetTeams[0]==2,"MPI packet {7} delivers Portable Service Pod action for authenticated team");
		autoPocketThresholds.clear();autoPocketUses.clear();
		deliver(medicUi,historyA,{7,34,50,25},nativeTurn++);
		deliver(medicUi,historyA,{7,1,101,25},nativeTurn++);
		Check(autoPocketThresholds.empty() && autoPocketUses.empty(),"automatic pod rejects stale craft and invalid thresholds");
		autoPocketAvailable=false;
		deliver(medicUi,historyA,{7,1,50,25},nativeTurn++);
		Check(autoPocketThresholds==std::vector<int>({HandleFor(1),50,25}) && autoPocketUses.empty(),
			"automatic pod rechecks readiness and both thresholds on receipt");
		autoPocketAvailable=true;
		deliver(medicUi,historyA,{7,1,50,25},nativeTurn++);
		Check(autoPocketUses==std::vector<Handle>({HandleFor(1)}) && pocketNetTeams.size()==1,
			"a ready automatic pod spends one charge for the authenticated remote pilot");
		s_RollRules={};
		deliver(medicUi,historyA,{8,280,1100,44,1,0},nativeTurn++);
		Check(s_RollRules[2]==AirRollValues{280,1100,44,1,0,1,1,8,15,140} && s_RollRules[1]==AirRollValues{},
			"Air Roll settings apply only to the authenticated sender's craft");
		deliver(medicUi,historyA,{8,250,1000,41,0,1,0,1,7,20,160},nativeTurn++);
		const AirRollValues incoming{250,1000,41,0,1,0,1,7,20,160};
		Check(s_RollRules[2]==incoming && s_RollRules[1]==AirRollValues{},
			"the sender alone receives the new switch, height ramp and smoothing");
		deliver(medicUi,historyA,{8,280,1100,44,1},nativeTurn++);
		deliver(medicUi,historyA,{8,361,1100,44,0,1},nativeTurn++);
		deliver(medicUi,historyA,{8,250,1000,41,0,1,0,1,7,20,321},nativeTurn++);
		Check(s_RollRules[2]==incoming,
			"truncated and out-of-range Air Roll settings preserve the last accepted tuning");
		Check(vrv::orders::ScopeOf(VrvPreferences::BUILD_DELAY)==vrv::orders::OptionScope::Commander &&
			vrv::orders::ScopeOf(VrvPreferences::MIN_SCAVENGERS)==vrv::orders::OptionScope::Commander &&
			vrv::orders::CanEdit(VrvPreferences::BUILD_DELAY,false,true) &&
			!vrv::orders::CanEdit(VrvPreferences::MIN_SCAVENGERS,false,false),
			"AutoBuild delay and minimum scavengers are Commander-scoped in MPI");
		medicUi.ClearTacticalInput();vrv::orders::stream.Clear();
	}
	{
		network=true;world=0;players=2;reverseObjectScan=true;
		objects={{1,"CLASS_WINGMAN",false,true,true},{1,"CLASS_WINGMAN",false,true,false,0,CMD_RESCUE},
			{1,"CLASS_WINGMAN",false,true,false,0,CMD_RESCUE}};
		restoredPickupOrders.clear();
		UnitOrders pickupUi;pickupUi.m_TurnCounter=100;
		pickupUi.UpdatePickMeUp(1,10);
		Check(pickupUi.m_RescueUnit[1]==HandleFor(2),
			"MPI Pick Me Up picks the lower shared sequence on an equal score, not scan order");
		Check(restoredPickupOrders==std::vector<Handle>({HandleFor(3)}),
			"MPI Pick Me Up restores the other rescuer in canonical order");
		reverseObjectScan=false;objects.clear();restoredPickupOrders.clear();network=false;
	}
	printf("PASS: %d executed slider-boundary, native MPI and command-panel transition checks.\n", checks);
}
