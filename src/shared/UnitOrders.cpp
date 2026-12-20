#include "UnitOrders.h"
#include "AutoBuildOpening.h"
#include "NativeJet.h"
#include "AiScriptPause.h"
#include "EngineJet.h"
#include "AirRoll.h"
#include "EnginePhysics.h"
#include "WorkshopBootstrap.h"
#include "MapUtils.h"
#include "ObjectScan.h"
#include "SkirmishLayout.h"
#include "VrvLog.h"
#include "VrvMessages.h"
#include "VrvPreferences.h"
#include "UnitRadio.h"
#include "ClassicWrecks.h"
#include "TargetHud.h"
#include "GaugeHud.h"
#include "Untouchable.h"
#include "MotionTrace.h"
#include "FrameGuard.h"
#include "FrameAttribution.h"
#include "PerformanceCapture.h"
#include "DefensePlanTelemetry.h"
#include "GeneratedBuildIdentity.h"
#include "EngineCommandInput.h"
#include "EngineCommandCaption.h"
#include "ConstructorScout.h"
#include "EngineBuildProgress.h"
#include "EngineBuildProgressUi.h"
#include "EngineRowState.h"
#include "CommandMarker.h"
#include "EngineOrderStream.h"
#include "RecyclerDeploy.h"
#include "EditorWheel.h"
#include "EditorEnvironment.h"
#include "EditorTerrainHost.h"
#include "EditorSaveHost.h"
#include "PortableMapHost.h"
#include "EditorPathHost.h"
#include "SoundPointsHost.h"
#include "EditorPreviewHost.h"
#include "EditorBrushHost.h"
#include "EditorLoad.h"
#include "EngineCheats.h"
#include "HudTunerHost.h"
#include "HudBoxesHost.h"
#include "HitmarkerHost.h"
#include "DamageDirectionHost.h"
#include "CombatEvents.h"
#include "PocketService.h"
#include "ScrapRestore.h"
#include "ScrapRestoreHost.h"
#include "ServiceTrip.h"
#include "ServiceRefresh.h"
#include "AvionicsHost.h"
#include "AnnouncerHost.h"
#include "FontToolHost.h"
#include "KillfeedHost.h"
#include "CrosshairHost.h"
#include "ExtrasHost.h"
#include "GamePrefsHost.h"
#include "DrivableCraft.h"
#include "VideoEditingHost.h"
#include "CameraPodPhysics.h"
#include "SatelliteRtsHost.h"
#include "SatelliteFogHost.h"
#include "ComBunkerToggle.h"
#include "AutoTargetPick.h"

#include <AiCmds.h>
#include "AiJetHost.h"
#include "PilotRetreat.h"
#include "EnginePilotRetreat.h"
#include "EngineMortarBike.h"
#include "RetreatBoost.h"
#include "EngineRetreatBoost.h"
#include "EngineThirdPerson.h"
#include "DoubleStats.h"

#include <math.h>
#include <cmath>
#include <climits>
#include <stdio.h>
#include <string.h>
#include <map>
#include <set>
#include <string>

static std::string ConstructorScoutFor(Handle rig);
static bool ConstructorScoutListed(Handle rig);
static void CloseTacticalMenu(std::uint64_t ExpectedEpoch);

// Scavenger orders are looked at every this many turns.
static const int kCHECK_TURNS = 2;
// A scavenger this close to its pool (or stopped within kSTOPPED_DISTANCE)
// is told to deploy where it stands, again every kSETTLE_SECONDS until it
// has. (A deploy order aimed at the pool from afar is ignored or ends in
// circling the pool's center.)
static const float kDEPLOY_DISTANCE = 20.0f;
static const float kSTOPPED_DISTANCE = 40.0f;
static const int kSETTLE_SECONDS = 6;
// A scavenger deployed this close to its pool sits on it (pools are wide).
static const float kON_POOL_DISTANCE = 40.0f;

// Orders to a player's unit use priority 0: priority 1 is a script lock that
// takes the unit out of the player's hands (gone from the unit list, cannot
// be selected) until the order ends.
static const int kPLAYER_PRIORITY = 0;
// An extractor this close to a pool stands on it.
static const float kPOOL_TAKEN_DISTANCE = 20.0f;
// Enemies this close to a pool make it a second choice.
static const float kPOOL_DANGER_DISTANCE = 150.0f;
// A scavenger that has not deployed after this long tries another pool.
// Covers long pool drives (up to ~1.5 km around terrain detours) without aborting short.
static const int kGIVE_UP_SECONDS = 150;
// Pools tried for one order.
static const int kMAX_TRIES = 3;
// Pools looked at for enemies, nearest first.
static const int kPOOLS_CHECKED_FOR_ENEMIES = 5;

// Ctrl+Space marks the selected units on Go To for this long.
// Go To orders that units take within this long after Ctrl+Space are
// forced. The key sets the flag and gives the order together, the order
// reaches the units a turn or two later, and the selection is gone by
// then, so the order itself is what gets marked.
static const float kFORCE_WINDOW_SECONDS = 1.0f;
// A Go To whose destination moves this far is a new order.
static const float kNEW_GOTO_DISTANCE = 5.0f;
// Set to 1 by the Ctrl+Space binding; read and cleared here. An unused
// shell variable that exists for the whole session.
static const char *kFORCE_GOTO_VAR = "options.instant.bool31";
// m_FighterInGoto while a reactive Go To unit fights; it drives on after.
static const int kGOTO_FIGHTING = 2;
// The fight ends this far from where the unit turned, or after this long.
static const float kRESUME_LEASH = 250.0f;
static const int kRESUME_MAX_FIGHT_SECONDS = 90;
// After a kill, an enemy that hit it meanwhile this close is next.
static const float kANSWER_RANGE = 200.0f;
// A Go To that ends this close needs no resuming.
static const float kRESUME_DONE = 15.0f;
// Command panel lines read for the log (control.command.item<n>.text), and
// how many layouts one mission logs at most.
static const int kPANEL_LINES = 10;
static const int kPANEL_LOG_MAX = 64;
// Set to 1 by key 7 (Defend); read and cleared here.
static const char *kDEFEND_VAR = "options.instant.bool30";
// Set to 1 by key 8 (Secure Pools); read and cleared here.
static const char *kSECURE_VAR = "options.instant.bool29";
static const char *kHUNT_VAR = "vrv.orders.hunttrigger";
static const char *kOPT_HUNT_MODE_VAR = "vrv.orders.huntmode";
static const char *kOPT_DEFEND_DEPTH_VAR = "vrv.orders.defenddeepness";
// APC ground wait after a drop, seconds (AiDispatch::APC_WAIT_*).
static const char *kOPT_APC_WAIT_VAR = "vrv.orders.apcwait";
// Esc > Play > VRV Screen (UnitOrders::ScreenEffects).
static const char *kHIT_FLASH_VAR = "vrv.view.hitflash"; // red screen when hit, % opacity
static const char *kHIT_TIME_VAR = "vrv.view.hittime"; // and its length, tenths of a second
static const char *const kHIT_COLOUR_VARS[3] = { "vrv.view.hitred", "vrv.view.hitgreen", "vrv.view.hitblue" };
// A pod flash: strength, tenths of a second, red, green, blue.
static const char *const kPOD_FLASH_VARS[5] = { "vrv.view.podflash", "vrv.view.podtime", "vrv.view.podred", "vrv.view.podgreen", "vrv.view.podblue" };
static const char *const kAMMO_FLASH_VARS[5] = { "vrv.view.ammoflash", "vrv.view.ammotime", "vrv.view.ammored", "vrv.view.ammogreen", "vrv.view.ammoblue" };
// The player's shield back whole (UnitOrders::Shields): a faint flash in its colour.
static const char *const kSHIELD_FLASH_VARS[5] = { "vrv.view.shieldflash", "vrv.view.shieldtime", "vrv.view.shieldred", "vrv.view.shieldgreen", "vrv.view.shieldblue" };
static const int kAPC_WAIT_MIN = 10, kAPC_WAIT_MAX = 120, kAPC_WAIT_DEFAULT = 30;
static const char *kESCAPE_LANDING_VAR = "vrv.escape.landing";
// Go To Nav (line 2) with Ctrl held, either way round (Ctrl+2 then the nav,
// or 2 then Ctrl with the nav's number), is forced. The game's key bindings
// never see Ctrl with a number key, so local games read it from Windows:
// a Go To Nav within this long of Ctrl being down is forced, and so are
// the ones the other selected units take within kFORCE_WINDOW_SECONDS.
extern "C" __declspec(dllimport) short __stdcall GetAsyncKeyState(int vKey);
#pragma comment(lib, "user32.lib")
// A key's state from Windows (the jet keys, UnitOrders::PlayerJets and
// JetKeys); 0 for no key.
static int JetKeyState(int Key)
{
	return (Key > 0) && (Key < 256) ? GetAsyncKeyState(Key) : 0;
}
// The game's own window is in front. A digit typed into another application
// (a chat window, the browser) is not an order.
static bool GameWindowForeground(void)
{
	DWORD owner = 0;
	GetWindowThreadProcessId(GetForegroundWindow(), &owner);
	return owner == GetCurrentProcessId();
}
// Diagnose lost menu input without changing the engine's key or order state.
static void TracePhysicalMenuKeys()
{
	static const bool enabled=DoesFileExist("vrv_input_trace.enable.txt");
	if(!enabled) return;
	static unsigned int held=0;
	DWORD foreground=0;
	GetWindowThreadProcessId(GetForegroundWindow(),&foreground);
	if(foreground!=GetCurrentProcessId()) {held=0;return;}
	const struct {int vk;const char* name;} keys[]={
		{0x09,"Tab"},{0x20,"Space"},{0x30,"0"},{0x31,"1"},{0x32,"2"},{0x33,"3"},
		{0x34,"4"},{0x35,"5"},{0x36,"6"},{0x37,"7"},{0x38,"8"},{0x39,"9"},
		{0x57,"W"},{0x41,"A"},{0x53,"S"},{0x44,"D"},{0x1b,"Esc"},
		{0x70,"F1"},{0x71,"F2"},{0x10,"Shift"},{0x11,"Ctrl"},{0x12,"Alt"}};
	for(unsigned int i=0;i<sizeof(keys)/sizeof(keys[0]);++i) {
		const unsigned int bit=1u<<i;
		const bool down=(GetAsyncKeyState(keys[i].vk)&0x8000)!=0;
		if(down && !(held&bit)) VrvLog("Input key down: %s panel=%d",keys[i].name,
			IFace_IsVisible("|CommandPanel")?1:0);
		if(down) held|=bit;else held&=~bit;
	}
}
// The jet page's Bind buttons: the next key pressed becomes jet key 1 or 2.
static const char *const kJET_BIND_COMMANDS[2] = { "script.vrv.jet.bind1", "script.vrv.jet.bind2" };
// T-917: the Hotkeys page's Bind button for the pocket service charge.
static const char *const kFLIGHT_BIND_COMMANDS[] = {
    "script.vrv.pocket.bind", "script.vrv.airroll.bindleft", "script.vrv.airroll.bindright"
};
static constexpr int kFLIGHT_KEY_OPTIONS[] = {
    VrvPreferences::POCKET_KEY, VrvPreferences::ROLL_LEFT, VrvPreferences::ROLL_RIGHT
};
static constexpr const char *kFLIGHT_KEY_NAMES[] = {
    VrvPreferences::kPOCKET_KEY_NAME, VrvPreferences::kROLL_KEY_NAMES[0], VrvPreferences::kROLL_KEY_NAMES[1]
};
static constexpr int kAIR_ROLL_PACKET = 8;
using AirRollValues = std::array<int, VrvPreferences::COUNT - VrvPreferences::ROLL_RATE>;
static constexpr size_t kLegacyAirRollCount = 5;
static std::array<AirRollValues, MAX_TEAMS> s_RollRules;
static AirRollValues s_OfferedRollRules;
static int s_OfferedRollTeam = 0;
static Handle s_LevelRollShip = 0;
static bool s_RollVars = false;

static bool ValidAirRollValues(const AirRollValues &values)
{
    for(size_t i = 0; i < values.size(); ++i)
        if(!VrvPreferences::Valid(VrvPreferences::ROLL_RATE + static_cast<int>(i), values[i]))
            return false;
    return true;
}

static void RestoreLegacyAirRollDefaults(AirRollValues &values)
{
    if(values == AirRollValues{}) return;
    for(size_t i = kLegacyAirRollCount; i < values.size(); ++i)
        values[i] = VrvPreferences::options[VrvPreferences::ROLL_RATE + i].initial;
}

static AirRollValues MenuAirRollValues(bool readMenu = true)
{
    AirRollValues values{};
    for(size_t i = 0; i < values.size(); ++i)
    {
        const int index = VrvPreferences::ROLL_RATE + static_cast<int>(i);
        const auto &option = VrvPreferences::options[index];
        const int value = readMenu && s_RollVars ? IFace_GetInteger(option.name) : option.initial;
        values[i] = VrvPreferences::Valid(index, value) ? value : option.initial;
    }
    return values;
}

static vrv::airroll::Settings AirRollSettings(const AirRollValues &values)
{
    if(!values[0]) return {};
    return {values[0], values[1], values[2], values[3] != 0, values[4] != 0,
        values[5] != 0, values[6] != 0, values[7], values[8], values[9]};
}
// Ctrl+, in a local game (TestCheats): the game's own test cheats at once,
// each a switch of its own, as the owner types them in the console.
static const char *const kTEST_CHEATS[5] = { "game.cheat bzbody", "game.cheat bztnt", "game.cheat bzfree", "game.cheat bzradar", "game.cheat bzeditor" };
static const int kVK_COMMA = 0xBC;
static const int kVK_PERIOD = 0xBE; // Ctrl+.: the HUD layout panel (HudTunerHost.h)
// The HUD layout panel's keys while it shows.
static const int kVK_LEFT = 0x25, kVK_UP = 0x26, kVK_RIGHT = 0x27, kVK_DOWN = 0x28, kVK_RETURN = 0x0D, kVK_BACK = 0x08;
static const int kVK_PRIOR = 0x21, kVK_NEXT = 0x22; // Page Up and Page Down: its pages
static const int kVK_SHIFT = 0x10;
static const int kVK_CONTROL = 0x11;
static const float kCTRL_NAV_SECONDS = 4.0f;
// Units that take the Hold order this soon after key 7 start Defend.
static const float kHOLD_WINDOW_SECONDS = 1.0f;

// Hunt: an enemy this close is attacked on the way, and only when it is
// this much closer than the hunt's own target (as AiDispatch's hunters).
static const float kHUNT_SCAN_RANGE = 250.0f;
static const float kHUNT_SWITCH_SHARE = 0.6f;
// Marker of the SaveTail() block ("HNT1"); a VRV 0.0.1 save has none.
static const int kTAIL_TAG = 0x31544E48;

// Marker of the SaveTail() block from VRV 0.0.2 on ("HNT2"): the hunt
// fights, then m_Tail and UnitDefense's jobs; "HNT3" adds m_Build last.
static const int kTAIL_TAG2 = 0x32544E48;
static const int kTAIL_TAG3 = 0x33544E48;
// "HNT4": Heal All (HealAll::SaveTail) after m_Build.
static const int kTAIL_TAG4 = 0x34544E48;
// "HNT5": execution state needed to resume the same turn after a network join.
static const int kTAIL_TAG5 = 0x35544E48;
// "HNT6": HNT5 followed by the save's Auto Target setting.
static const int kTAIL_TAG6 = 0x36544E48;
static const int kTAIL_TAG7 = 0x37544E48; // HNT6 followed by Secure Pools mode.
static const int kTAIL_TAG8 = 0x38544E48; // HNT7 followed by Hunt mode and dynamic cohorts.
static const int kTAIL_TAG9 = 0x39544E48; // HNT8 followed by turret Defend depth.
static const int kTAIL_TAG10 = 0x41544E48; // HNTA: independent AutoBuild choices and next Cap producer.
static const int kTAIL_TAG11 = 0x42544E48; // HNTB: independent Defend Pools turret share.
static const int kTAIL_TAG12 = 0x43544E48; // HNTC: AutoBaseNav setting, anchors and beacons.
static const int kTAIL_TAG13 = 0x44544E48; // HNTD: HNTC, then the APC block (AiDispatch::SaveApcs) after this tail.
static const int kTAIL_TAG14 = 0x45544E48; // HNTE: HNTD followed by the new-turret job; the APC block still follows.
static const int kTAIL_TAG15 = 0x46544E48; // HNTF: HNTE followed by the players' jets (TransferJets, 5 ints a team); the APC block still follows.
static const int kTAIL_TAG16 = 0x47544E48; // HNTG: HNTF with 7 ints a team (each burn's length and use, the cooldown by the share used).
static const int kJET_TRANSFER_INTS = 7; // TransferJets: ints a team from HNTG on
static const int kTAIL_TAG17 = 0x48544E48; // HNTH: HNTG followed by the craft's shields (TransferShields).
// HNTI: HNTH followed by every team's Secure Pools mode (UnitDefense). The
// sole MPI host sets its own team's mode from its menu and its orders; a
// player joining later read none and ran that team's secure units on the
// default mode, apart from the host.
static const int kTAIL_TAG18 = 0x49544E48;
// HNTJ: HNTI followed by the turn of each Heal All truck's last order (the
// handoff window, HealAll::PlayerOrder): a player joining later had none and
// ended a medic's job on a command still queued, which the host kept.
static const int kTAIL_TAG19 = 0x4A544E48;
// HNTK: HNTJ record sizes; Jet flag bit 1 distinguishes exact native
// microsecond clocks from the local IA turn clocks in the same seven fields.
static const int kTAIL_TAG20 = 0x4B544E48;
static const int kTAIL_TAG21 = 0x4C544E48; // HNTL: independent immediate AutoBuild toggles.
static const int kTAIL_TAG22 = 0x4D544E48; // HNTM: native MPI input and per-team automation.
static const int kTAIL_TAG23 = 0x4E544E48; // HNTN: scoped team rules and MPI damage difficulty.
static const int kTAIL_TAG24 = 0x4F544E48; // HNTO: Secure Pools Nav settings after the unchanged HNTN prefix.
static const int kTAIL_TAG25 = 0x50544E48; // HNTP: scoped scout ownership and forced movement windows.
static const int kTAIL_TAG26 = 0x51544E48; // HNTQ: Satellite RTS waypoint queues and non-destructive control groups.
static const int kTAIL_TAG27 = 0x52544E48; // HNTR: the scrap-cap wait for AutoBuild at Cap.
static const int kTAIL_TAG28 = 0x53544E48; // HNTS: AI Jet clocks/attitude and its shared switch.
static const int kTAIL_TAG29 = 0x54544E48; // HNTT: Double HP & Double Ammo.
static const int kTAIL_TAG30 = 0x55544E48; // HNTU: per-Armory free-scout timers.
static const int kTAIL_TAG31 = 0x56544E48; // HNTV: per-bay free-pod clocks and construction bonus.
static const int kTAIL_TAG32 = 0x57544E48; // HNTW: per-craft pocket service charges (T-914).
static const int kTAIL_TAG33 = 0x58544E48; // HNTX: Concurrent Scrap toggle and Min scavengers count.
static const int kTAIL_TAG34 = 0x59544E48; // HNTY: per-truck Heal All mode overrides (T-1002).
static const int kTAIL_TAG35 = 0x5A544E48; // HNTZ: Untouchable states, extended MPI rules (79/80/82), and HostPolicy mask (T-1025).
static const int kTAIL_TAG36 = 0x31554E48; // HNU1: exact Untouchable timers and physics state.
static const int kTAIL_TAG37 = 0x32554E48; // HNU2: player Air Roll rules for network joins.
static const int kTAIL_TAG38 = 0x33554E48; // HNU3: Air Roll switches, clearance ramp and response.
static const int kTAIL_TAG39 = 0x34554E48; // HNU4: Pick Me Up trips and driven constructors' build jobs (T-1081).
static const int kTAIL_TAG40 = 0x35554E48; // HNU5: HNU4 with the driven constructors' demolitions (T-1082).
static const int kTAIL_TAG41 = 0x36554E48; // HNU6: HNU5 with the driven service trucks' patients (T-1083).
static const int kTAIL_TAG42 = 0x37554E48; // HNU7: HNU6 with the landings, seat triggers, rigs packing up and last driven craft (T-1081).
// T-1081 VRV order stream messages (DrivableCraft.h).
static const int kDRIVABLE_RIG_BUILD_TAG = 11; // {11, item 1..10, rig sequence}
static const int kDRIVABLE_PICKUP_TAG = 12;    // {12, craft sequence}
static const int kDRIVABLE_REPAIR_TAG = 13;    // {13, rig sequence, building sequence}
static const int kDRIVABLE_STRUCTURE_TAG = 14; // {14, 1 upgrade (Z) or 2 demolish (X), rig sequence, building sequence}
static bool LocalCommandPanelOpen(void);

// Scavenger autonomy: a pass every few seconds; a free pool this close to a
// scavenger that is at least this healthy; pools this close to an enemy
// recycler or factory are left alone, and so is a pool a scavenger could
// not deploy on, for this long.
static const int kAUTO_SECONDS = 2;
static const float kAUTO_POOL_RANGE = 2000.0f;
static const float kAUTO_DEPLOY_HEALTH = 0.5f;
static const float kAUTO_ENEMY_BASE = 400.0f;
static const int kAUTO_POOL_RETRY_SECONDS = 120;
// Idle this long: it scavenges. Idle again within kSCAVENGE_FAILED_SECONDS
// of that (no scrap left): it drives home, to within kHOME_DISTANCE of the
// recycler, and scavenges again from there every kHOME_RETRY_SECONDS.
static const int kIDLE_SECONDS = 5;
static const int kSCAVENGE_FAILED_SECONDS = 20;
static const int kHOME_RETRY_SECONDS = 30;
// The same while quiet (Settings::Talkative off): each try is a radio line.
static const int kHOME_RETRY_SECONDS_QUIET = 120;
static const float kHOME_DISTANCE = 120.0f;
// A scavenger on Scavenge that moved less than this in this long finds no
// scrap either.
static const float kSCAVENGE_MOVED = 10.0f;
static const int kSCAVENGE_STUCK_SECONDS = 30;
// Loose scrap this close to the recycler keeps one scavenger collecting it
// (a scavenger on Scavenge within this plus 100 m of the base counts).
static const float kHOME_SCRAP_RANGE = 300.0f;
// Repair trips: service pods this close count; repaired at this health; a
// trip ends after this long; the bay repairs units this close to it; after
// a trip that did not repair it, or with nowhere to go, it tries again after
// these.
static const float kREPAIR_POD_RANGE = 400.0f;
static const float kREPAIRED = 0.9f;
static const int kREPAIR_MAX_SECONDS = 60;
static const float kREPAIR_AT_DEPOT = 40.0f;
// A trip that did not repair it: the audit log (vrv_audit_logs/VRV1.log,
// T-710) shows a scavenger back from the service bay at 0 % going straight
// back every 5 s, over and over: the bay could not repair it, and the short
// retry left it circling instead of working. Wait longer, and longer still
// when nothing at all was repaired.
static const int kREPAIR_AGAIN_SECONDS = 20;
static const int kREPAIR_DEAD_SECONDS = 120;
static const int kREPAIR_RETRY_SECONDS = 20;
enum { SCAV_NONE, SCAV_POOL, SCAV_REPAIR };
enum { IDLE_SCAVENGE, IDLE_SCAVENGED, IDLE_HOME };

// Hunt refresh: a hunter left idle this long hunts again.
static const int kHUNT_IDLE_SECONDS = 5;
// Hunt that stands: the AI processes of assault tanks and rocket tanks
// (AssaultTankProcess, SupportProcess) take the Hunt command VRV's AI
// overrides give them (canHunt) and stand still on it. A hunter that has
// moved less than this in this long on Hunt, shooting at nothing, is hunted
// for by VRV (HuntStands).
static const float kHUNT_STALL_MOVED = 10.0f;
static const int kHUNT_STALL_SECONDS = 5;

// Auto Service Pod: Shift+P sets this (an unused shell variable, as
// kFORCE_GOTO_VAR); at most this many pods near the recycler.
static const char *kPOD_VAR = "options.instant.bool23";
static const int kMAX_AUTO_PODS = 8;
static const float kAUTO_POD_RADIUS = 200.0f;

// Esc > VRV Orders: the variables, their ranges and the defaults. Autonomy
// is stored as "off" so that a profile that never set it (0) has it on.
static const char *kOPT_AUTO_OFF_VAR = "options.instant.bool20";
static const char *kOPT_REPAIR_VAR = "vrv.orders.repairpercent";
static const char *kOPT_POD_VAR = "vrv.orders.podseconds";
static const char *kOPT_NEW_UNITS_VAR = "options.instant.bool24";
static const char *kOPT_STACK_OFF_VAR = "options.instant.bool25";
static const char *kOPT_TALK_VAR = "options.instant.bool27";
// AutoBuild: 0 off, 1..9 the recycler's build item, 11..19 the factory's.
static const char *kOPT_BUILD_VAR = "options.instant.bool28";
static const char *kOPT_BUILD_RECYCLER = "vrv.orders.buildrecycleritem";
static const char *kOPT_BUILD_FACTORY = "vrv.orders.buildfactoryitem";
static const char *kOPT_BUILD_PRIORITY = "vrv.orders.buildpriority";
static const char *kOPT_BUILD_DELAY = "vrv.orders.builddelay";
static const char *kOPT_MIN_SCAVENGERS = "vrv.orders.minscavengers";
static const int kBUILD_FACTORY_BASE = 10;
// The names of the recycler's and the factory's build items 1..9 for the
// menu. No stock page or map uses these; 11..14 only another mod's own
// pages (workshop 2319157982, which VRV does not load); 6, 7 and 10 are
// left alone (that mod's maps set string10).
static const int kRECYCLER_NAME_STRINGS[9] = { 29, 30, 31, 4, 9, 11, 12, 13, 14 };
static const int kFACTORY_NAME_STRINGS[9] = { 20, 21, 22, 23, 24, 25, 26, 27, 28 };
static const char *kFACTORY_NAME_STRING10 = "vrv.orders.buildfactoryname10";
// AutoBuild: orders to the producer use this priority (see AutoBuildStep);
// a build that has not started this long after its CMD_DONE is given up.
static const int kBUILD_PRIORITY = 1;
static const float kBUILD_START_SECONDS = 4.0f;
static const char *const kPRODUCER_NAME[] = { "off", "recycler", "factory" };
// Set to 1 once a game has written the settings: before that the values
// are the profile's untouched zeros, or clamped by the menu's ranges.
static const char *kOPT_SET_VAR = "options.instant.bool26";
static const int kREPAIR_PERCENT_MIN = 1, kREPAIR_PERCENT_MAX = 50, kREPAIR_PERCENT_DEFAULT = 25;
static const int kBUILD_DELAY_MAX = 60; // seconds the AutoBuild cap may wait before it spends
static const int kPOD_SECONDS_MIN = 5, kPOD_SECONDS_MAX = 15, kPOD_SECONDS_DEFAULT = 10;
// Esc > VRV Orders > Heal All: every options.instant variable is taken, so
// the page has variables of its own, made by this file
// (mod\Data\Config\Escape, written by tools\New-InstantPages.ps1). The DLL
// runs it at the start of every mission, as the escape screen does; making
// a variable that is there already does nothing from a cfg file (VSR runs
// its vsrbasesetup.cfg the same way). Reading a variable that does not
// exist would crash, so nothing is read without the file.
static const char *kHEAL_VARS_CFG = "vrv_heal_vars.cfg";
static const char *kESCAPE_ORDERS_CFG = "vrv_escape_orders.cfg";
static const char *kOPT_HEAL_MODE_VAR = "vrv.heal.mode";
static const char *kOPT_HEAL_RECYCLER_VAR = "vrv.heal.recycler";
static const char *kOPT_HEAL_FACTORY_VAR = "vrv.heal.factory";
static const char *kOPT_HEAL_BUILDINGS_VAR = "vrv.heal.buildings";
static const char *kOPT_HEAL_SHARE_VAR = "vrv.heal.share";
static const char *kOPT_HEAL_PATIENT_VAR = "vrv.heal.patient";
static const char *kOPT_AUTOTARGET_VAR = "vrv.orders.autotarget";
static const char *kOPT_TURRET_SECURE_SHARE_VAR = "vrv.orders.turretsecureshare";
static const char *kOPT_TURRET_DEFEND_SHARE_VAR = "vrv.orders.turretdefendshare";
static const char *kOPT_SECURE_MODE_VAR = "vrv.orders.securemode";
enum { kTURRET_SECURE_SHARE_DEFAULT = 100, kTURRET_SECURE_SHARE_MIN = 10, kTURRET_SECURE_SHARE_MAX = 100 };
// Defend Pools sends this share of the turrets by default (the rest hold).
static const int kTURRET_DEFEND_SHARE_DEFAULT = 100;
// The job a newly built turret starts (UnitOrders::NEW_TURRET_*).
static const char *kOPT_NEW_TURRETS_VAR = "vrv.orders.newturrets";
static const char *const kNEW_TURRETS_NAME[] = { "Defend", "Defend Pools", "Secure Pools" };

// New units: a craft built this long after the start is new; it starts its
// job this long after it was built (the game has put it in a group then).
static const int kNEW_UNIT_START_SECONDS = 10;
static const char *const kNEW_UNITS_NAME[] = { "Defend", "Hunt", "off", "Secure Pools" };
static const float kNEW_UNIT_SECONDS = 1.5f;
// A craft a pilot of a human team got into (NoteBoarding, T-785): its
// m_NewUnitCmd is kBOARDED_BASE - (its group before + 1), at most -100, and
// it waits for its pilot this long.
static const int kBOARDED_BASE = -100;
static const float kBOARDED_WAIT_SECONDS = 5.0f;
static const int kNEW_UNIT_EXIT_SECONDS = 20;

static bool IsClass(const char *ObjClass, const char *Name)
{
	return _stricmp(ObjClass, Name) == 0;
}

// A deterministic tie-break for spatial choices. A local handle/array index
// is not an identity shared by peers; coincident positions remain tied.
static int CompareOrderPlace(Handle a, Handle b)
{
	Vector pa(0,0,0), pb(0,0,0);
	GetPosition(a, pa); GetPosition(b, pb);
	if(pa.x != pb.x) return pa.x < pb.x ? -1 : 1;
	if(pa.z != pb.z) return pa.z < pb.z ? -1 : 1;
	if(pa.y != pb.y) return pa.y < pb.y ? -1 : 1;
	return 0;
}

// A team a human plays (computer teams follow their AI plan).
static bool IsHumanTeam(int Team)
{
	if((Team <= 0) || (Team >= MAX_TEAMS))
		return false;
	if(GetPlayerHandle(Team) != 0)
		return true;
	if(IsTeamplayOn())
	{
		const int first = GetFirstAlliedTeam(Team), last = GetLastAlliedTeam(Team);
		for(int t = first; (t > 0) && (t < MAX_TEAMS) && (t <= last); ++t)
			if(GetPlayerHandle(t) != 0)
				return true;
	}
	return false;
}

// The Service Pod a recycler builds (its build item with classLabel
// "servicepod"). False when it has none.
static bool PodODF(Handle Recycler, char *Out, size_t OutSize)
{
	char cfg[64] = "";
	Out[0] = '\0';
	if((Recycler == 0) || !GetObjInfo(Recycler, Get_CFG, cfg))
		return false;
	return FindBuildItem(cfg, "servicepod", Out, OutSize);
}

static bool IsTurretCraft(Handle h)
{
	char objClass[64] = "";
	GetObjInfo(h, Get_GOClass, objClass);
	return IsClass(objClass, "CLASS_TURRETTANK");
}

// Craft that fight: reactive Go To and Hunt apply to these and to turrets.
static bool IsFighterClass(const char *ObjClass)
{
	return IsClass(ObjClass, "CLASS_WINGMAN") || IsClass(ObjClass, "CLASS_HOVER") ||
		IsClass(ObjClass, "CLASS_ASSAULTTANK") || IsClass(ObjClass, "CLASS_ASSAULTHOVER") ||
		IsClass(ObjClass, "CLASS_WALKER") || IsClass(ObjClass, "CLASS_MORPHTANK") ||
		IsClass(ObjClass, "CLASS_ARTILLERY");
}

// The role a selected object gives the command panel; 0 means VRV never
// orders it. A nav beacon, a production building or a wreck can sit in the
// selection and used to zero the common role of every unit selected with it,
// which hid every VRV row and let the engine's own 6 (Hunt) reach the medics
// and the scavengers (T-711).
static int PanelRole(Handle h)
{
	if((h == 0) || !IsAround(h) || !IsAlive2(h) || IsPlayer(h)) return 0;
	char cls[64] = "";
	GetObjInfo(h, Get_GOClass, cls);
	if(IsFighterClass(cls)) return 3;
	if(IsTurretCraft(h)) return 11;
	if(IsClass(cls, "CLASS_SERVICE") || IsClass(cls, "CLASS_SERVICEH")) return 16;
	if(IsClass(cls, "CLASS_SCAVENGER") || IsClass(cls, "CLASS_SCAVENGERH")) return 32;
	if(IsClass(cls, "CLASS_RECYCLER")) return 4;
	if(vrv::recycler::Vehicle(h)) return 128;
	if(IsClass(cls, "CLASS_APC")) return 64;
	return 0;
}

// The incompatibility bit of one PanelRole: combat (1, 2) and support
// (4, 8, 16) never share one tactical row.
static unsigned HuntRoleBit(int Role)
{
	return Role == 3 ? 1u : Role == 11 ? 2u : Role == 16 ? 4u : Role == 32 ? 8u : 16u;
}

static bool IsBaseCraft(Handle h)
{
	if((h == 0) || !IsAround(h))
		return false;
	char objClass[64] = "";
	GetObjInfo(h, Get_GOClass, objClass);
	return IsClass(objClass, "CLASS_RECYCLERVEHICLE") || IsClass(objClass, "CLASS_RECYCLER") ||
		IsClass(objClass, "CLASS_CONSTRUCTIONRIG") || IsClass(objClass, "CLASS_CONSTRUCTIONRIGT");
}

static bool IsSquadCraft(Handle h)
{
	if(IsPlayer(h))
		return false;
	if((h == 0) || !IsAround(h) || !IsCraftButNotPerson(h) || IsPlayer(h) || IsDeployed(h))
		return false;
	if(IsBuilding(h) || IsBaseCraft(h))
		return false;
	char objClass[64] = "";
	GetObjInfo(h, Get_GOClass, objClass);
	if(IsClass(objClass, "CLASS_SERVICEPOD"))
		return false;
	return true;
}

static float DistanceTo(Handle a, Handle b)
{
	Vector pa, pb;
	GetPosition(a, pa);
	GetPosition(b, pb);
	return sqrtf(DistanceSquared3(pa, pb));
}

// Tells the local player about their own scavenger.
static void TellOwner(Handle Scav, const char *Text)
{
	if(GetTeamNum(Scav) == GetLocalPlayerTeamNumber())
		ShowVrvMessage(Text);
}

// A slot in Array (Count entries used) that is free or whose object is
// gone; -1 when full.
static int FreeSlot(Handle *Array, int &Count, int Max)
{
	int i = 0;
	while((i < Count) && (Array[i] != 0) && IsAround(Array[i]))
		++i;
	if(i >= Max)
		return -1;
	if(i == Count)
		++Count;
	return i;
}


// SetIntegerRange does not repair an existing profile value. Normalize the
// slider variables before any escape page can draw, including in multiplayer
// where local menu values must never become simulation settings.
static void NormalizeMenuSliders(void)
{
	const struct Slider { const char *name; int min, max, initial; } sliders[] = {
		{ kOPT_DEFEND_DEPTH_VAR, 10, 100, 40 },
		{ kOPT_APC_WAIT_VAR, 10, 120, 30 },
		{ kHIT_FLASH_VAR, 0, 100, 5 },
		{ kHIT_TIME_VAR, 1, 20, 1 },
		{ kPOD_FLASH_VARS[1], 1, 20, 1 },
		{ kAMMO_FLASH_VARS[1], 1, 20, 1 },
		{ kSHIELD_FLASH_VARS[1], 1, 20, 3 },
		{ "vrv.jet.thrust", 10, 80, 60 },
		{ "vrv.jet.burn", 1, 30, 6 },
		{ "vrv.jet.ground", 1, 10, 4 },
		{ "vrv.jet.cooldown", 0, 300, 100 },
		{ kOPT_REPAIR_VAR, 1, 50, 25 },
		{ kOPT_POD_VAR, 5, 15, 10 },
		{ kOPT_TURRET_SECURE_SHARE_VAR, 10, 100, kTURRET_SECURE_SHARE_DEFAULT },
		{ kOPT_TURRET_DEFEND_SHARE_VAR, 10, 100, kTURRET_DEFEND_SHARE_DEFAULT },
		{ kOPT_HEAL_RECYCLER_VAR, 0, 95, 65 },
		{ kOPT_HEAL_FACTORY_VAR, 0, 95, 50 },
		{ kOPT_HEAL_BUILDINGS_VAR, 0, 95, 35 },
		{ kOPT_HEAL_SHARE_VAR, 10, 100, 50 },
		{ kOPT_HEAL_PATIENT_VAR, 50, 100, 90 },
		{ "vrv.orders.minscavengers", 0, 10, 1 },
		{ "vrv.orders.portablepodhp", 0, 100, 50 },
		{ "vrv.orders.portablepodammo", 0, 100, 25 }
	};
	for(size_t i = 0; i < sizeof(sliders) / sizeof(sliders[0]); ++i)
	{
		const int value = IFace_GetInteger(sliders[i].name);
		if((value < sliders[i].min) || (value > sliders[i].max))
			IFace_SetInteger(sliders[i].name, sliders[i].initial);
	}
}

static bool CanUseTacticalInput(void)
{
	return !IsNetworkOn() || vrv::orders::engineStream.Active() || (ImServer() && CountPlayers() == 1);
}

static bool CanEnterSatelliteFromField()
{
	using namespace vrv::satrts;
	return GetCurWorld() == 0 && CanUseTacticalInput() && !IsSatelliteActive() &&
		!CommandPanelOpen() && IFace_GetInteger("options.entered") == 0 &&
		!IFace_IsActive("EditMenu") && !IFace_IsActive("StatsPanel.GameChatEdit") &&
		!IFace_IsActive("GameChatEdit") && !IFace_IsActive("ChatEdit");
}

UnitOrders::UnitOrders(void) : m_MenuOptions(false), m_OptionsPrimed(false), m_HealVars(false), m_FlashShip(0), m_FlashHealth(0), m_FlashAmmo(0),
	m_FlashUntil(-1), m_ScreenLimit(-1), m_StartLimit(-1.0f), m_JetLogged(0), m_JetControlsLogged(0), m_JetHud(-1), m_JetLit(-1)
{
	for(int t = 0; t < MAX_TEAMS; ++t) { m_JetShip[t] = 0; m_JetCraft[t] = -1; m_JetBurnTurns[t] = 0; JetBoost::Reset(m_Jets[t]); }
	JetBoost::BindStart(m_JetBind, 0);
	m_JetNamed[0] = m_JetNamed[1] = -1;
	m_CheatKeyDown = false;
	m_CheatsRestored = false;
	vrv::editorkey::Reset(m_EditorKey);
	m_ShieldBack = false;
	m_GlintsLeft = Shield::kGLINTS_PER_TURN;
	m_ShieldHud = m_ShieldLit = m_UntouchableHud = m_UntouchableLit = m_TargetHud = m_TargetFile = -1;
	m_TargetHpLit = m_TargetAmmoLit = m_TargetLit = -100;
	m_PocketHud = m_PspCharges = m_PspMode = m_PspFill = -1;
	m_PocketKeyDown = false;
	m_PocketTailLoaded = false;
	m_UntouchableTailLoaded = false;
	m_ExtendedParityLoaded = false;
	m_PocketBind.slot = 0;
	for(int &name : m_PocketNamed) name = -1;
	static_assert(_countof(m_PreferencesSeen)==VrvPreferences::COUNT,"Order preference history must fit every setting");
	Init();
	m_HealVars = DoesFileExist(kHEAL_VARS_CFG);
	s_RollVars = m_HealVars;
	if(m_HealVars)
	{
		IFace_Exec(kHEAL_VARS_CFG);
		// What the player changed in the main menu's Options, before any of it shows.
		const int adopted = VrvPreferences::AdoptMenu();
		if(adopted > 0)
			VrvLog("Orders: main menu Options: %d setting(s) taken into the profile", adopted);
		else if(adopted < 0)
			VrvLog("Orders: main menu Options: the profile cannot be written");
		VrvPreferences::ApplyExperimental();
		VrvPreferences::ApplyHudSharp();
		NormalizeMenuSliders();
		// Mission commands survive mission/DLL reloads in the engine VarSys.
		// A VarSys guard (not a DLL static) prevents duplicate registration.
		if(IFace_GetInteger("script.vrv.escape.ready") != 1)
		{
			const char *commands[] = { "script.vrv.escape.enter", "script.vrv.escape.leave", "script.vrv.escape.play", "script.vrv.escape.orders", "script.vrv.escape.heal" };
			for(size_t i=0;i<_countof(commands);++i) IFace_CreateCommand(commands[i]);
			IFace_CreateInteger("script.vrv.escape.ready", 1);
		}
		int profile[VrvPreferences::COUNT];
		bool upgradeProfile = false;
		VrvPreferences::Load(profile, nullptr, &upgradeProfile);
		if(upgradeProfile && !VrvPreferences::Store(profile, IsNetworkOn()))
			VrvLog("Air Roll: could not update the profile and main-menu key names");
		IFace_SetInteger(kESCAPE_LANDING_VAR, profile[VrvPreferences::ORDERS-1]);
		// Graphics: Default FOV (on entry) 90 and Anisotropic Filtering 16
		// until the player picks others in Esc > Graphics, which the
		// preference poll (HoverAces) then remembers. Local games only: a
		// network game leaves the player's own settings.
		if(!IsNetworkOn())
		{
			VrvPreferences::Apply(profile, VrvPreferences::GRAPHICS, VrvPreferences::COUNT,true);
			VrvLog("Orders: graphics defaults: FOV %d, anisotropic filtering %d", profile[VrvPreferences::FOV],
				profile[VrvPreferences::ANISOTROPY]);
		}
		else
		{
			// MPI: load only personal bindings/screen/LOD preferences from profile;
			// leave simulation rules and stock graphics (FOV/Anisotropy) untouched.
			VrvPreferences::Apply(profile, 0, VrvPreferences::ORDERS, true);
			VrvPreferences::Apply(profile, VrvPreferences::LOD, VrvPreferences::COUNT, true);
			VrvPreferences::Capture(m_PreferencesSeen, 0, VrvPreferences::ORDERS);
			VrvPreferences::Capture(m_PreferencesSeen, VrvPreferences::LOD, VrvPreferences::COUNT);
		}
		if(IFace_GetInteger("script.vrv.escape.refreshready")!=1)
		{
			IFace_CreateCommand("script.vrv.escape.refresh");
			IFace_SetInteger("script.vrv.escape.refreshready",1);
		}
		if(IFace_GetInteger("script.vrv.escape.pages.ready") != 1)
		{
			for(const auto* command:{"script.vrv.escape.openorders","script.vrv.escape.openheal","script.vrv.escape.openaces","script.vrv.escape.openscreen","script.vrv.escape.openjet","script.vrv.escape.openkeys","script.vrv.escape.opencrosshair","script.vrv.escape.openextras","script.vrv.escape.openprefs","script.vrv.escape.openroll","script.vrv.escape.opentactical","script.vrv.escape.opengame","script.vrv.escape.defaults"})
				IFace_CreateCommand(command);
			IFace_SetInteger("script.vrv.escape.pages.ready",1);
		}
		if(IFace_GetInteger("script.vrv.jet.ready") != 1)
		{
			for(const auto *command : kJET_BIND_COMMANDS) IFace_CreateCommand(command);
			IFace_SetInteger("script.vrv.jet.ready", 1);
		}
		if(IFace_GetInteger("script.vrv.pocket.ready") != 1)
		{
			for(const char *command : kFLIGHT_BIND_COMMANDS) IFace_CreateCommand(command);
			IFace_SetInteger("script.vrv.pocket.ready", 1);
		}
		if(IFace_GetInteger("script.vrv.tactical.ready") != 1)
		{
			IFace_CreateCommand("script.vrv.tactical.refresh");
			IFace_CreateInteger("script.vrv.tactical.ready",1);
		}
		if(IFace_GetInteger("script.vrv.tactical.keys.ready") != 1)
		{
			const char* commands[]={"script.vrv.tactical.key0","script.vrv.tactical.key4","script.vrv.tactical.key5","script.vrv.tactical.key6","script.vrv.tactical.key7","script.vrv.tactical.key8","script.vrv.tactical.key9","script.vrv.tactical.followaimed"};
			for(const auto* command:commands)IFace_CreateCommand(command);
			IFace_CreateInteger("script.vrv.tactical.keys.ready",1);
			VrvLog("Tactical commands: registered in this process");
		}
		else VrvLog("Tactical commands: the session already holds their names");
	}
}

static bool &PodToggleRequest(void);
static int &AutoBuildToggleRequest(void);

// ProcessCommand runs synchronously from UI events even while Esc pauses
// Execute. Escape events change presentation; tactical events enter the local
// command adapter before the engine can clear its selection.
bool UnitOrders::EscapeCommand(unsigned long CRC)
{
	if(CRC==CalcCRC("script.vrv.escape.refresh")) {RefreshEscape();return true;}
	for(int k = 0; k < 2; ++k)
	{
		if(CRC != CalcCRC(kJET_BIND_COMMANDS[k])) continue;
		if(m_HealVars)
		{
			JetBoost::BindStart(m_JetBind, k + 1);
			IFace_SetString(VrvPreferences::kJET_KEY_NAMES[k], "PRESS A KEY");
			m_JetNamed[k] = -1;
		}
		return true;
	}
	for(int key = 0; key < _countof(kFLIGHT_BIND_COMMANDS); ++key)
	{
		if(CRC != CalcCRC(kFLIGHT_BIND_COMMANDS[key])) continue;
		if(m_HealVars)
		{
			if(m_PocketBind.slot > 0) m_PocketNamed[m_PocketBind.slot - 1] = -1;
			JetBoost::BindStart(m_PocketBind, key + 1);
			IFace_SetString(kFLIGHT_KEY_NAMES[key], "PRESS A KEY");
		}
		return true;
	}
	if(CRC==CalcCRC("script.vrv.escape.openprefs"))
	{
		// "Ctrl+. menu >>" on VRV Screen (T-507): the menu closes as its
		// Resume does, then the Ctrl+. panel shows (HudTunerHost.h).
		vrv::hudtune::ShowAfterEscape();
		IFace_ConsoleCmd("mission.resume");
		VrvLog("Escape: the Ctrl+. panel shows once the menu has closed");
		return true;
	}
	int page=-1;
	if(CRC==CalcCRC("script.vrv.escape.openaces")) page=0;
	if(CRC==CalcCRC("script.vrv.escape.openorders")) page=1;
	if(CRC==CalcCRC("script.vrv.escape.openheal")) page=2;
	if(CRC==CalcCRC("script.vrv.escape.opengame")) page=3;
	if(CRC==CalcCRC("script.vrv.escape.openscreen")) page=4;
	if(CRC==CalcCRC("script.vrv.escape.openjet")) page=5;
	if(CRC==CalcCRC("script.vrv.escape.openkeys")) page=6;
	if(CRC==CalcCRC("script.vrv.escape.opencrosshair")) page=7;
	if(CRC==CalcCRC("script.vrv.escape.openextras")) page=8;
	if(CRC==CalcCRC("script.vrv.escape.openroll")) page=9;
	if(CRC==CalcCRC("script.vrv.escape.opentactical")) page=10;
	const bool defaults=CRC==CalcCRC("script.vrv.escape.defaults");
	if(page>=0 || defaults)
	{
		if(!m_HealVars) return true;
		if(page!=3 && page!=6 && page!=7 && page!=8 && page!=9 && page!=10 && !CanUseTacticalInput())
		{
			ShowVrvMessage("VRV command transport is unavailable for this engine.");
			return true;
		}
		if(defaults)
		{
			int values[VrvPreferences::COUNT]; VrvPreferences::Defaults(values);
			VrvPreferences::Apply(values,0,VrvPreferences::GRAPHICS); // the game's graphics are not VRV's to reset
			VrvPreferences::Apply(values,VrvPreferences::SECURE_NAV,VrvPreferences::COUNT);
			return true; // Simulation polling applies the edits after the UI event.
		}
		VrvLog("Escape: page %d opens (tab %d, network %d, entered %d)",page,IFace_GetInteger("options.page"),
			IsNetworkOn()?1:0,IFace_GetInteger("options.entered"));
		if(page==10 && (IsNetworkOn() || !vrv::hudtune::ShowInEscape(16))) return true;
		if(page!=10) vrv::hudtune::HideInEscape();
		for(const auto* name:{"|NoPauseGame","|VrvEscapeNetwork","|EscapePlay","|VrvEscapeAces","|VrvEscapeGraphic","|VrvEscapeOrders","|VrvEscapeHeal","|VrvEscapeScreen","|VrvEscapeJet","|VrvEscapeKeys","|VrvEscapeCrosshair","|VrvEscapeExtras","|VrvEscapeHover"}) IFace_Deactivate(name);
		IFace_SetInteger("vrv.escape.observedopen",1);
		IFace_SetInteger("vrv.escape.tabseen",IFace_GetInteger("options.page"));
		IFace_SetInteger("vrv.escape.custom",page==3?-1:page);
		if(page==3)
		{
			if(IsNetworkOn()) {IFace_SetInteger("options.page",4);IFace_Activate("|NoPauseGame");IFace_Activate("|VrvEscapeNetwork");}
			else {IFace_Activate("|EscapePlay");IFace_Activate("|VrvEscapeAces");IFace_Deactivate("|EscapePlay.AchMovCreGroup");}
		}
		else if(page==0) IFace_Activate("|VrvEscapeHover");
		else if(page==4) IFace_Activate("|VrvEscapeScreen");
		else if(page==5) IFace_Activate("|VrvEscapeJet");
		else if(page==6 || page==9) {
			IFace_Activate("|VrvEscapeKeys");
			if(page==9) {
				IFace_Deactivate("|VrvEscapeKeys.Keys.Page0");
				IFace_Activate("|VrvEscapeKeys.Keys.Page2");
			}
		}
		else if(page==7) IFace_Activate("|VrvEscapeCrosshair");
		else if(page==8) IFace_Activate("|VrvEscapeExtras");
		else if(page!=10) IFace_Activate(page==1?"|VrvEscapeOrders":"|VrvEscapeHeal");
		return true;
	}
	if(CRC == CalcCRC("script.vrv.tactical.refresh")) { PollTacticalInput(true); return true; }
	if(CRC == CalcCRC("script.vrv.tactical.satellite")) {
		if(CanEnterSatelliteFromField() &&
			vrv::combunker::FindFriendlyPoweredCommTerminal(GetLocalPlayerTeamNumber())) vrv::satrts::EnterSatellite();
		UpdateCommandPanel();
		return true;
	}
	if(CRC == CalcCRC("script.vrv.tactical.followaimed")) {
		UpdateCommandPanel();
		if(m_AutoBuildUseKeyF && ToggleImmediateBuild()) return true;
		FollowAimed(m_LastTPS>0?m_LastTPS:10);
		return true;
	}
	if(CRC == CalcCRC("script.vrv.tactical.key0")) { UpdateCommandPanel(); VrvLog("Tactical command: key0, panel kind %d", m_AutoBuildPanelKind); ToggleImmediateBuild(); return true; }
	if(CRC == CalcCRC("script.vrv.tactical.autopod")) {
		UpdateCommandPanel();
		VrvLog("Tactical command: autopod, panel mode %d", m_PanelMode);
		if(m_PanelMode & 4) {
			if(!IsNetworkOn()) PanelKey(m_AutoPodUseKey0 ? 0 : 9, m_LastTPS>0?m_LastTPS:10);
			else {
				const int podBit = m_AutoPodUseKey0 ? vrv::input::KEY0 : vrv::input::KEY9;
				if(!(vrv::input::QueuedKeys() & podBit)) PodToggleRequest() = true;
			}
		}
		return true;
	}
	if(CRC == CalcCRC("script.vrv.tactical.key4")) {
		UpdateCommandPanel();
		if (vrv::satrts::IsSatelliteActive()) {
			vrv::satrts::ExitSatellite();
			return true;
		}
		// This event belongs to a command row (including native production,
		// Hold and squad members). Bare field entry is sampled separately.
		if(!NativeCommandKey(4)) IFace_ConsoleCmd("control.command.item4.trigger");
		return true;
	}
	if(CRC == CalcCRC("script.vrv.tactical.key5")) {
		UpdateCommandPanel();
		VrvLog("Tactical command: key5, panel mode %d", m_PanelMode);
		// T-1091: VRV draws no row 5; a service truck's 5 is the native Pick Me Up.
		if(!NativeCommandKey(5)) IFace_ConsoleCmd("control.command.item5.trigger");
		return true;
	}
	for(int key=6;key<=9;++key)
	{
		char name[64];sprintf_s(name,"script.vrv.tactical.key%d",key);
		if(CRC!=CalcCRC(name))continue;
		VrvLog("Tactical command: key%d, panel mode %d", key, m_PanelMode);
		// The Build Empty Scout row is a VRV control on a construction rig's
		// page, not a native item: a mouse click and the keyboard both come
		// through this event. Queue the same key the native input path queues
		// and let the world-0 turn give the native Build order.
		if(key==8 && m_PickupOffer && CanUseTacticalInput()) {
			if(!(vrv::input::QueuedKeys() & vrv::input::KEY8)) vrv::input::QueueKey(8);
			return true;
		}
		if(key==7 && m_RepairOffer && CanUseTacticalInput()) {
			if(!(vrv::input::QueuedKeys() & vrv::input::KEY7)) vrv::input::QueueKey(7);
			return true;
		}
		if(key==6 && m_ConstructorScoutOffer) {
			const Handle rig = m_ConstructorScoutOffer;
			UpdateCommandPanel();
			if(!m_ConstructorScoutOffer && rig && CanUseTacticalInput() && IsAround(rig) && IsAlive2(rig) &&
				GetTeamNum(rig)==GetLocalPlayerTeamNumber() && !IsPlayer(rig) &&
				(IsNetworkOn() ? ConstructorScoutListed(rig) : !ConstructorScoutFor(rig).empty())) {
				m_ConstructorScoutOffer = rig;
			}
			if(m_ConstructorScoutOffer) {
				if(!(vrv::input::QueuedKeys() & vrv::input::KEY6)) vrv::input::QueueKey(6);
				return true;
			}
		}
		if(!IsNetworkOn() && key==9) PanelKey(key,m_LastTPS>0?m_LastTPS:10);
		else if(key<9)
		{
			const char* flags[]={kHUNT_VAR,kDEFEND_VAR,kSECURE_VAR};
			IFace_SetInteger(flags[key-6],1);PollTacticalInput(true);
		}
		// Auto Pod is team state owned by the simulation instance. The UI
		// world only validates the selected recycler by the visible panel row,
		// then asks world 0 to toggle it.
		else
		{
			// The row is visible only after the UI timer refreshed this mode.
			if((m_PanelMode & 4) && !m_AutoPodUseKey0) {
				if(!(vrv::input::QueuedKeys() & vrv::input::KEY9)) PodToggleRequest() = true;
			}
			else IFace_ConsoleCmd("control.command.item9.trigger");
		}
		return true;
	}
	const bool enter=CRC==CalcCRC("script.vrv.escape.enter");
	const bool leave=CRC==CalcCRC("script.vrv.escape.leave");
	int choice=-1;
	if(CRC==CalcCRC("script.vrv.escape.play")) choice=0;
	if(CRC==CalcCRC("script.vrv.escape.orders")) choice=1;
	if(CRC==CalcCRC("script.vrv.escape.heal")) choice=2;
	if(!enter && !leave && choice<0) return false;
	if(!m_HealVars) return true;
	if(choice>=0)
	{
		IFace_SetInteger(kESCAPE_LANDING_VAR, choice);
		if(!IsNetworkOn())
		{
			int profile[VrvPreferences::COUNT]; VrvPreferences::Load(profile);
			profile[VrvPreferences::ORDERS-1]=choice;
			VrvPreferences::Store(profile);
		}
		return true;
	}
	if(leave)
	{
		vrv::hudtune::HideInEscape();
		VrvLog("Escape: leave (entered %d, page %d, custom %d)",IFace_GetInteger("options.entered"),
			IFace_GetInteger("options.page"),IFace_GetInteger("vrv.escape.custom"));
		for(const auto* name:{"|VrvEscapeAces","|VrvEscapeGraphic","|VrvEscapeOrders","|VrvEscapeHeal","|VrvEscapeScreen","|VrvEscapeJet","|VrvEscapeKeys","|VrvEscapeCrosshair","|VrvEscapeExtras","|VrvEscapeHover","|VrvEscapeNetwork"}) IFace_Deactivate(name);
		FlushOptions(); return true;
	}
	// Native MPI always enters on Game. Do not apply an Instant Action
	// landing preference on top of that native window.
	if(IsNetworkOn())
	{
		for(const auto* name:{"|EscapePlay","|VrvEscapeAces","|VrvEscapeGraphic","|VrvEscapeOrders","|VrvEscapeHeal","|VrvEscapeScreen","|VrvEscapeJet","|VrvEscapeKeys","|VrvEscapeCrosshair","|VrvEscapeExtras","|VrvEscapeHover"}) IFace_Deactivate(name);
		IFace_SetInteger("options.page",4);
		IFace_Activate("|NoPauseGame"); IFace_Activate("|VrvEscapeNetwork");
		return true;
	}
	// With remote players, retain native landing until settings have a shared
	// turn transport. A sole host can use the same pages as local play.
	if(!CanUseTacticalInput()) return true;
	int mode=IFace_GetInteger(kESCAPE_LANDING_VAR);
	if(mode<0 || mode>2) { mode=0; IFace_SetInteger(kESCAPE_LANDING_VAR,0); }
	VrvLog("Escape: enter (landing %d, tab %d, custom %d, entered %d)",mode,IFace_GetInteger("options.page"),
		IFace_GetInteger("vrv.escape.custom"),IFace_GetInteger("options.entered"));
	// The game's escape window calls this command from its own ActivationSelf
	// handler, so a click inside the panel can arrive here again while the
	// very page it would open is already open. Tearing that page down and
	// building it again between a press and its release threw the click away:
	// a toggle answered only after the button was held and the mouse moved
	// over it for a while (T-405). Only the identical page is left alone; a
	// different landing or tab still switches.
	if(mode>0)
	{
		const char* shown=mode==1?"VrvEscapeOrders":"VrvEscapeHeal";
		if((IFace_GetInteger("vrv.escape.custom")==mode) && IFace_IsActive(shown))
		{
			VrvLog("Escape: page %d stays open, activation re-entry ignored",mode);
			return true;
		}
	}
	IFace_Deactivate("|VrvEscapeGraphic"); IFace_Deactivate("|VrvEscapeOrders"); IFace_Deactivate("|VrvEscapeHeal"); IFace_Deactivate("|VrvEscapeScreen"); IFace_Deactivate("|VrvEscapeJet"); IFace_Deactivate("|VrvEscapeKeys"); IFace_Deactivate("|VrvEscapeCrosshair"); IFace_Deactivate("|VrvEscapeExtras"); IFace_Deactivate("|VrvEscapeHover");
	if(mode==0)
	{
		IFace_Activate("|EscapePlay"); IFace_Activate("|VrvEscapeAces");
		IFace_Deactivate("|EscapePlay.AchMovCreGroup");
	}
	else
	{
		IFace_Deactivate("|EscapePlay"); IFace_Deactivate("|VrvEscapeAces");
		IFace_Activate(mode==1?"|VrvEscapeOrders":"|VrvEscapeHeal");
	}
	return true;
}

// The editor's Sun, Light & Fog and Weather windows (EditorEnvironment.h,
// local games): only the window of the page VRV's tab chose shows, and each
// change of their sliders goes to the engine as its command. VRV's variables
// exist once its tabs do (vrv_editor_env.cfg), so nothing is read before.
static vrv::editorenv::State s_EditorEnv;
static int s_EditorEnvSent;
static void EditorEnvironment(bool editorOpen)
{
	using namespace vrv::editorenv;
	// T-837: UI ticks since a sun change that the ground has not taken yet (0 none).
	static int s_RelightWait = 0, s_Relights = 0;
	if(!editorOpen || !IFace_IsActive(kTABS + 1))
	{
		// A dragged slider sends a command a tick: one line for the whole visit.
		if(s_EditorEnvSent) VrvLog("Editor: %d editor commands sent", s_EditorEnvSent);
		s_EditorEnvSent = 0;
		s_RelightWait = 0;
		Reset(s_EditorEnv);
		return;
	}
	const int page = IFace_GetInteger("editor.page");
	if(page != kSUN_PAGE && IFace_IsActive(kSUN_WINDOW + 1)) IFace_Deactivate(kSUN_WINDOW);
	if(page != kAIR_PAGE && IFace_IsActive(kAIR_WINDOW + 1)) IFace_Deactivate(kAIR_WINDOW);
	if(page != kWEATHER_PAGE && IFace_IsActive(kWEATHER_WINDOW + 1)) IFace_Deactivate(kWEATHER_WINDOW);
	Step(s_EditorEnv, [](const char *name) { return IFace_GetInteger(name); },
		[](const char *line) {
			IFace_ConsoleCmd(line);
			if(!s_EditorEnvSent++) VrvLog("Editor: first change: %s", line);
			if(LightsGround(line)) s_RelightWait = 1; // the ground follows once the slider rests
		});
	// T-837: the ground keeps the light it was built with; the sun's place
	// and colour and the shadow colour reached it only with the next brush
	// stroke. The engine's own terrain.recomputevalues builds the whole
	// ground's light again: once, kRELIGHT_TICKS UI ticks after the last
	// change (a drag sends a change a tick).
	if(s_RelightWait && ++s_RelightWait > kRELIGHT_TICKS)
	{
		s_RelightWait = 0;
		const std::uint64_t start = vrv::motion::Trace::Now();
		IFace_ConsoleCmd("terrain.recomputevalues");
		const unsigned long long ms = static_cast<unsigned long long>((vrv::motion::Trace::Now() - start) / 1000);
		if(s_Relights++ < 3 || ms >= 100) VrvLog("Editor: the ground lit again for the sun (%llu ms)", ms);
	}
	// T-717: the owner found the Sun sliders without a live sky. The three
	// sun settings go out again every other tick while the Sun page is up, so
	// a drag always reaches the engine (a value the engine clamped, or one
	// equal to the remembered number, sent nothing before).
	static int s_SunTicks = 0;
	if(page == kSUN_PAGE && IFace_IsActive(kSUN_WINDOW + 1))
	{
		if(++s_SunTicks % 2 == 0)
		{
			char line[96];
			for(const Setting &s : kSETTINGS)
			{
				if(strcmp(s.command, "sun.angle") && strcmp(s.command, "sun.period") && strcmp(s.command, "sun.size")) continue;
				int values[4] = { 0, 0, 0, 0 };
				const int n = VarCount(s);
				for(int k = 0; k < n; ++k) values[k] = IFace_GetInteger(s.vars[k]);
				if(s.kind == kDAYTIME) values[1] = IFace_GetInteger(kSPEED_VAR);
				Line(s, values, line, sizeof(line));
				IFace_ConsoleCmd(line);
			}
		}
	}
	else s_SunTicks = 0;
}

// Audit X (P1-E04): a low-frequency process memory line. NtQueryInformation
// ProcessVmCounters is read dynamically so no extra import library is needed;
// the largest free region is walked once a minute through VirtualQuery, which
// is the expensive part and stays out of every frame path.
static void LogProcessMemory()
{
	// Audit XI P1-10: prefer the documented K32GetProcessMemoryInfo counters
	// (bytes, exact layout) and fall back to NtQueryInformationProcess only
	// when kernel32 does not export it. The NtQuery struct order is corrected
	// to PROCESS_VM_COUNTERS and PrivateUsage is kept as pages in that path.
	typedef BOOL (WINAPI *K32MemFn)(HANDLE, PVOID, DWORD);
	typedef LONG (NTAPI *NtQueryVmFn)(HANDLE, UINT, PVOID, ULONG, PULONG);
	struct ProcMemCountersEx
	{
		DWORD cb;
		DWORD pageFaults;
		SIZE_T peakWorkingSet, workingSet;
		SIZE_T quotaPeakPaged, quotaPaged, quotaPeakNonPaged, quotaNonPaged;
		SIZE_T pagefile, peakPagefile, privateBytes;
	};
	struct VmCounters
	{
		ULONG_PTR virtualSize, peakVirtual, pageFaults;
		ULONG_PTR peakWorkingSet, workingSet;
		ULONG_PTR quotaPeakPaged, quotaPaged, quotaPeakNonPaged, quotaNonPaged;
		ULONG_PTR pagefile, peakPagefile, privatePages;
	};
	static K32MemFn k32 = nullptr;
	static NtQueryVmFn query = nullptr;
	static bool resolved = false;
	if(!resolved)
	{
		resolved = true;
		if(HMODULE kernel32 = GetModuleHandleW(L"kernel32.dll"))
			k32 = reinterpret_cast<K32MemFn>(GetProcAddress(kernel32, "K32GetProcessMemoryInfo"));
		if(HMODULE ntdll = GetModuleHandleW(L"ntdll.dll"))
			query = reinterpret_cast<NtQueryVmFn>(GetProcAddress(ntdll, "NtQueryInformationProcess"));
	}
	ProcMemCountersEx mem = {};
	mem.cb = sizeof(mem);
	const bool haveMem = k32 && k32(GetCurrentProcess(), &mem, sizeof(mem));
	VmCounters vm = {};
	ULONG returned = 0;
	const bool haveVm = query && query(GetCurrentProcess(), 3, &vm, sizeof(vm), &returned) == 0;
	// The walk covers the actual process address space, not a hardcoded 2 GiB
	// ceiling, so a Large Address Aware build reports its real free range.
	SYSTEM_INFO si = {};
	GetSystemInfo(&si);
	const std::uintptr_t maximum = reinterpret_cast<std::uintptr_t>(si.lpMaximumApplicationAddress);
	std::uintptr_t largestFree = 0;
	std::uintptr_t address = 0x10000;
	const ULONGLONG scanStart = GetTickCount64();
	while(address < maximum)
	{
		MEMORY_BASIC_INFORMATION info = {};
		if(VirtualQuery(reinterpret_cast<LPCVOID>(address), &info, sizeof(info)) != sizeof(info)) break;
		if(info.State == MEM_FREE && info.RegionSize > largestFree) largestFree = info.RegionSize;
		const std::uintptr_t next = address + (info.RegionSize ? info.RegionSize : 0x10000u);
		if(next <= address) break;
		address = next;
	}
	const double scanMs = static_cast<double>(GetTickCount64() - scanStart);
	if(haveMem)
		VrvLog("Memory: ws %.1f MiB, private %.1f MiB, virt %.1f MiB (peak %.1f), largest free %.1f MiB (scan %.1f ms), pagefile %.1f MiB, faults %llu",
			static_cast<double>(mem.workingSet) / 1048576.0,
			static_cast<double>(mem.privateBytes) / 1048576.0,
			static_cast<double>(haveVm ? vm.virtualSize : mem.privateBytes) / 1048576.0,
			static_cast<double>(haveVm ? vm.peakVirtual : mem.peakWorkingSet) / 1048576.0,
			static_cast<double>(largestFree) / 1048576.0, scanMs,
			static_cast<double>(mem.pagefile) / 1048576.0,
			static_cast<unsigned long long>(mem.pageFaults));
	else if(haveVm)
		VrvLog("Memory: ws %.1f MiB, private %.1f MiB, virt %.1f MiB (peak %.1f), largest free %.1f MiB (scan %.1f ms), pagefile %.1f MiB, faults %llu",
			static_cast<double>(vm.workingSet) / 1048576.0,
			static_cast<double>(vm.privatePages) * 4096.0 / 1048576.0,
			static_cast<double>(vm.virtualSize) / 1048576.0,
			static_cast<double>(vm.peakVirtual) / 1048576.0,
			static_cast<double>(largestFree) / 1048576.0, scanMs,
			static_cast<double>(vm.pagefile) / 1048576.0,
			static_cast<unsigned long long>(vm.pageFaults));
	else
		VrvLog("Memory: largest free %.1f MiB (scan %.1f ms; process counters unavailable)",
			static_cast<double>(largestFree) / 1048576.0, scanMs);
}

// Native escape handlers may already be cached when a mission DLL loads.
// Observe actual native page changes from an independent UI timer instead of
// relying on a second definition of EscapePanel replacing those handlers.
#ifdef VRV_TEST_HOOKS
void VrvTestUiTick(); // EditorTerrainTest.cpp: test scenarios that need the editor open
#endif
void UnitOrders::RefreshEscape(void)
{
	// The UI timer runs about once a frame. Nothing logged its cost, so a frame
	// that took half a second could not be pinned on VRV or on the engine
	// (T-786). This writes one line for a tick that took 50 ms or more, on every
	// path out of here, and splits it into the per-frame updates below. Local
	// because the tests cut this function out of the file (orders_impl.inc).
	struct Watch
	{
		vrv::perf::AttrScope uiAttrScope{vrv::perf::AttrBucket::RenderPrep};
		std::uint64_t start = vrv::motion::Trace::Now();
		std::uint64_t updates = 0;
		std::uint64_t tHudTune = 0, tHit = 0, tDmg = 0, tAv = 0, tXh = 0, tKf = 0, tEx = 0, tEd = 0, tSnd = 0;
		int escape = 0, editor = 0;
		// T-1066: the UI timer runs about once a frame, so the interval between
		// two ticks is the frame the player sees. The engine reports that frame
		// only as a whole ("Program took N ms for 1.0f render cycle"), and the
		// customer's 1 FPS frames carried ten simulation turns each while every
		// VRV watchdog stayed silent: no UI tick reached 50 ms and no Defend turn
		// reached 20 ms. This line divides such a frame into the UI tick's own
		// cost, the DLL's own work in the turns the engine ran (Update(), which
		// no Phase scope covers; DllBase.cpp sums it) and the rest: the engine's
		// render, its native simulation and its native hooks.
		void Frame(std::uint64_t us)
		{
			static std::uint64_t lastFrame = 0, lastLog = 0, lastReport = 0, lastMemory = 0;
			static unsigned long long windowTurns = 0, windowAttrFrames = 0;
			static unsigned long long windowAttrUs[vrv::perf::kAttrBucketCount] = {};
			static unsigned long long windowTurnTotal = 0, windowTurnMaximum = 0;
			static unsigned windowTurnCalls = 0;
			static int lastTurn = -1, logged = 0;
			static unsigned seenEpoch = 0;
			using FrameClass = vrv::performance::FrameWindow::FrameClass;
			static FrameClass lastClass = FrameClass::Unknown;
			static bool classInit = false;
			const unsigned curEpoch = vrv::perf::WatchEpoch();
			if(curEpoch != seenEpoch) {
				seenEpoch = curEpoch;
				lastFrame = 0;
				lastLog = 0;
				lastTurn = -1;
				logged = 0;
				lastReport = 0;
				lastMemory = 0;
				windowTurns = 0;
				windowAttrFrames = 0;
				for(int i = 0; i < vrv::perf::kAttrBucketCount; ++i) windowAttrUs[i] = 0;
				windowTurnTotal = windowTurnMaximum = 0;
				windowTurnCalls = 0;
				lastClass = FrameClass::Unknown;
				classInit = false;
				vrv::performance::frameWindow.Reset();
			}
			const int turn = vrv::physics::NativeJetTurn(reinterpret_cast<unsigned char*>(GetModuleHandleW(nullptr)));
			const std::uint64_t now = vrv::motion::Trace::Now();
			const std::uint64_t frame = lastFrame ? now - lastFrame : 0;
			const int turns = (turn >= 0 && lastTurn >= 0) ? turn - lastTurn : -1;
			// Audit X (P0-E01) / Audit XI (P1-04): the render thread feeds the
			// continuous distribution and each frame is classified by the best
			// lifecycle evidence the UI tick owns. A state change is explicitly
			// marked as a transition, never inferred from frame duration.
			DWORD fgPid = 0;
			if(HWND fg = GetForegroundWindow()) GetWindowThreadProcessId(fg, &fgPid);
			const int focused = (fgPid != 0 && fgPid == GetCurrentProcessId()) ? 1 : 0;
			const bool gameplay = (focused != 0) && (escape == 0) && (GetCurWorld() == 0);
			const FrameClass cls = vrv::perf::LoadingActive() ? FrameClass::Loading
				: (gameplay ? FrameClass::Foreground
					: (escape != 0 ? FrameClass::Escape : FrameClass::Background));
			if(!classInit) { classInit = true; lastClass = cls; }
			else if(cls != lastClass) {
				// Verified lifecycle evidence: Escape/focus/world just changed.
				// The few frames straddling the change are Transition frames.
				vrv::performance::frameWindow.MarkTransition(3);
				lastClass = cls;
			}
			vrv::performance::frameWindow.SetState(cls);
			if(gameplay && turns > 0) windowTurns += static_cast<unsigned long long>(turns);
			if(lastMemory == 0 || now - lastMemory >= 60000000ULL)
			{
				lastMemory = now;
				LogProcessMemory();
			}
			// `frame` spans [lastFrame, now], which contains THIS UI tick (`us`)
			// and matches the RenderPrep/FilesystemVfs scopes just flushed into attrSnap.
			const std::uint64_t tick = us;
			lastFrame = now;
			lastTurn = turn;
			// The interval between two ticks is the frame the player saw: it arms
			// the presentation guard for the next tick's rebuilds (T-1066).
			vrv::perf::Frame(static_cast<unsigned>((std::min)(frame, static_cast<std::uint64_t>(600000)) / 1000), now);
			// Taken every frame, logged only on a slow one: the DLL's own
			// per-turn work, object-index stats, and exclusive attribution inside this frame.
			std::uint64_t turnTotal = 0, turnMaximum = 0;
			std::uint32_t turnCalls = 0;
			vrv::motion::turnCost.Take(turnTotal, turnMaximum, turnCalls);
			const auto idxStats = vrv::worldindex::TakeStats();
			const auto attrSnap = vrv::perf::attribution.TakeFrame(frame);
			if(gameplay)
			{
				++windowAttrFrames;
				for(int i = 0; i < vrv::perf::kAttrBucketCount; ++i)
					windowAttrUs[i] += attrSnap.buckets[i].exclusiveUs;
				windowTurnTotal += turnTotal;
				if(turnMaximum > windowTurnMaximum) windowTurnMaximum = turnMaximum;
				windowTurnCalls += turnCalls;
			}
			// Audit XI P1-05: bounded pre-stall flight recorder. One fixed record
			// per UI tick, no allocation and no I/O; read only on a stall.
			struct FlightRecord {
				std::uint64_t atUs;
				std::uint64_t attrExclUs;
				unsigned frameMs, tickMs;
				int turns;
				std::int16_t world;
				std::uint8_t cls;
			};
			static FlightRecord flight[64] = {};
			static unsigned flightNext = 0, flightCount = 0;
			flight[flightNext].atUs = now;
			flight[flightNext].attrExclUs = attrSnap.measuredExclusiveUs;
			flight[flightNext].frameMs = static_cast<unsigned>((std::min)(frame, static_cast<std::uint64_t>(600000)) / 1000);
			flight[flightNext].tickMs = static_cast<unsigned>((std::min)(tick, static_cast<std::uint64_t>(600000)) / 1000);
			flight[flightNext].turns = turns;
			flight[flightNext].world = static_cast<std::int16_t>(GetCurWorld());
			flight[flightNext].cls = static_cast<std::uint8_t>(cls);
			flightNext = (flightNext + 1) % 64;
			if(flightCount < 64) ++flightCount;
			// Audit XI (P1-04): one bounded window report per 10 s of WALL time,
			// not per 10 s of foreground gameplay. Durations and counts are
			// reported per lifecycle class; only the inclusive foreground class
			// drives the primary FPS/percentiles. A multi-second foreground
			// stall stays in fg count/sum/max. The attribution line below is an
			// explicitly labelled UI-watch average, not a Present-frame join.
			if(lastReport == 0 || now - lastReport >= 10000000ULL)
			{
				lastReport = now;
				const auto summary = vrv::performance::frameWindow.Take();
				const auto &fg = summary.classes[static_cast<int>(FrameClass::Foreground)];
				const auto &esc = summary.classes[static_cast<int>(FrameClass::Escape)];
				const auto &bg = summary.classes[static_cast<int>(FrameClass::Background)];
				const auto &tr = summary.classes[static_cast<int>(FrameClass::Transition)];
				const auto &ld = summary.classes[static_cast<int>(FrameClass::Loading)];
				const auto &un = summary.classes[static_cast<int>(FrameClass::Unknown)];
				const unsigned long long windowTurnCount = windowTurns;
				const double tpsFg = fg.sumUs > 0
					? static_cast<double>(windowTurnCount) * 1000000.0 / static_cast<double>(fg.sumUs) : 0.0;
				const double tpsWall = summary.intervalUs > 0
					? static_cast<double>(windowTurnCount) * 1000000.0 / static_cast<double>(summary.intervalUs) : 0.0;
				windowTurns = 0;
				const std::uint64_t total = fg.presents + esc.presents + bg.presents + tr.presents + ld.presents + un.presents;
				if(total > 0)
					VrvLog("Perf window: wall %.2fs (fg %.2fs esc %.2fs bg %.2fs trans %.2fs load %.2fs unknown %.2fs), presents fg %llu esc %llu bg %llu trans %llu load %llu unknown %llu, fg fps %.1f, p50 %.1f, p95 %.1f, p99 %.1f, p99.9 %.1f ms, 1%% low %.1f fps, 0.1%% low %.1f fps, slowest 1%% mean %.1f ms (%.1f fps), slowest 0.1%% mean %.1f ms (%.1f fps), fg min %.1f max %.1f ms, long %llu (>=500ms included), trimmed fg %llu (<500ms only), turns %llu (%.1f tps of fg time, %.1f tps of wall), attr samples %llu, focus %d esc %d, world %d, map %s, build %s",
						static_cast<double>(summary.intervalUs) / 1000000.0,
						static_cast<double>(fg.sumUs) / 1000000.0, static_cast<double>(esc.sumUs) / 1000000.0,
						static_cast<double>(bg.sumUs) / 1000000.0, static_cast<double>(tr.sumUs) / 1000000.0,
						static_cast<double>(ld.sumUs) / 1000000.0, static_cast<double>(un.sumUs) / 1000000.0,
						static_cast<unsigned long long>(fg.presents), static_cast<unsigned long long>(esc.presents),
						static_cast<unsigned long long>(bg.presents), static_cast<unsigned long long>(tr.presents),
						static_cast<unsigned long long>(ld.presents), static_cast<unsigned long long>(un.presents),
						fg.fps, fg.p50Us / 1000.0, fg.p95Us / 1000.0, fg.p99Us / 1000.0, fg.p999Us / 1000.0,
						summary.low1Fps, summary.low01Fps,
						summary.slow1AvgUs / 1000.0, summary.slow1AvgFps,
						summary.slow01AvgUs / 1000.0, summary.slow01AvgFps,
						fg.minUs / 1000.0, fg.maxUs / 1000.0,
						static_cast<unsigned long long>(fg.longFrames),
						static_cast<unsigned long long>(summary.trimmedPresents),
						windowTurnCount, tpsFg, tpsWall,
						static_cast<unsigned long long>(windowAttrFrames), focused, escape,
						GetCurWorld(), GetMissionFilename() ? GetMissionFilename() : "?", VRV_BUILD_ID_STR);
				if(windowAttrFrames > 0)
				{
					const auto bucket = [&](vrv::perf::AttrBucket b) {
						return static_cast<double>(windowAttrUs[static_cast<int>(b)]) / 1000.0 / static_cast<double>(windowAttrFrames);
					};
					VrvLog("Perf UI-watch: %llu UI tick(s) (not Present frames), avg excl(ms): dll %.2f msn %.2f nav %.2f rig %.2f prep %.2f hook %.2f vfs %.2f presWait %.2f unattr %.2f; turn max %.1f ms in %u call(s), total %.1f ms",
						static_cast<unsigned long long>(windowAttrFrames), bucket(vrv::perf::AttrBucket::DllUpdate),
						bucket(vrv::perf::AttrBucket::MissionExecute),
						bucket(vrv::perf::AttrBucket::NativeNavigation),
						bucket(vrv::perf::AttrBucket::NativeBuilderPlanPath),
						bucket(vrv::perf::AttrBucket::RenderPrep),
						bucket(vrv::perf::AttrBucket::HookOutsideUpdate),
						bucket(vrv::perf::AttrBucket::FilesystemVfs),
						bucket(vrv::perf::AttrBucket::DxgiPresentWait),
						bucket(vrv::perf::AttrBucket::Unattributed),
						static_cast<double>(windowTurnMaximum) / 1000.0, windowTurnCalls,
						static_cast<double>(windowTurnTotal) / 1000.0);
					windowAttrFrames = 0;
					for(int i = 0; i < vrv::perf::kAttrBucketCount; ++i) windowAttrUs[i] = 0;
					windowTurnTotal = windowTurnMaximum = 0;
					windowTurnCalls = 0;
				}
			}
			if(frame < 250 * 1000) return;
			// Bounded output: the first three frames of a stall, then one per
			// two seconds, and nothing after two hundred lines per mission.
			if((logged >= 3 && now - lastLog < 2000000ULL) || logged >= 200) return;
			++logged;
			lastLog = now;
			// Audit XI P1-05: on an exceptional stall (> 500 ms) publish one
			// bounded pre-stall snapshot from the ring plus the recent defense
			// plan costs. Formatting is a few hundred bytes; VrvLog enqueues it
			// asynchronously (the slow frame never waits for disk I/O).
			if(frame >= 500 * 1000)
			{
				unsigned long long defUs[8] = {};
				const int defN = VrvRecentPlanDurations(defUs, 8);
				char defText[192] = "";
				int off = 0;
				for(int i = 0; i < defN && off >= 0 && off < static_cast<int>(sizeof(defText)) - 24; ++i)
					off += snprintf(defText + off, sizeof(defText) - static_cast<std::size_t>(off),
						"%s%.1f", i ? " " : "", static_cast<double>(defUs[i]) / 1000.0);
				char ringText[512] = "";
				off = 0;
				const unsigned n = flightCount < 12 ? flightCount : 12;
				for(unsigned i = 0; i < n && off >= 0 && off < static_cast<int>(sizeof(ringText)) - 40; ++i)
				{
					const unsigned at = (flightNext + 64 - n + i) % 64;
					const auto &r = flight[at];
					off += snprintf(ringText + off, sizeof(ringText) - static_cast<std::size_t>(off),
						"%s%u/%u%s/t%d", i ? " " : "", r.frameMs, r.tickMs,
						vrv::performance::FrameWindow::FrameClassName(
							static_cast<vrv::performance::FrameWindow::FrameClass>(r.cls)), r.turns);
				}
				VrvLog("Stall trace: %llu ms, %d turn(s), world %d, map %s, build %s; recent frame/tick/class/turns: %s; defense plan ms newest-first: %s",
					static_cast<unsigned long long>(frame / 1000), turns, GetCurWorld(),
					GetMissionFilename() ? GetMissionFilename() : "?", VRV_BUILD_ID_STR,
					n ? ringText : "none", defN ? defText : "none");
			}
			size_t objects = 0;
			GetAllGameObjectHandles(objects, nullptr);
			const auto &b = attrSnap.buckets;
			char extraCpu[64] = "";
			if(attrSnap.offThreadExclusiveUs > 0 || attrSnap.asyncExclusiveUs > 0) {
				snprintf(extraCpu, sizeof(extraCpu), " cpu=%.1f offThr=%.1f",
					static_cast<double>(attrSnap.cpuThreadTotalUs) / 1000.0,
					static_cast<double>(attrSnap.offThreadExclusiveUs + attrSnap.asyncExclusiveUs) / 1000.0);
			}
			VrvLog("Frame: %llu ms, %d turn(s), the DLL's own %llu ms in %u call(s) (max %llu ms), the UI tick %llu ms, world %d, %zu object(s), objIdx hit=%llu build=%llu inv=%llu, focus=%d esc=%d | excl(ms): dll=%.1f msn=%.1f nav=%.1f rig=%.1f prep=%.1f hook=%.1f vfs=%.1f presWait=%.1f unattr=%.1f ovlp=%.1f%s",
				static_cast<unsigned long long>(frame / 1000), turns,
				static_cast<unsigned long long>(turnTotal / 1000), static_cast<unsigned>(turnCalls),
				static_cast<unsigned long long>(turnMaximum / 1000),
				static_cast<unsigned long long>(tick / 1000), GetCurWorld(), objects,
				static_cast<unsigned long long>(idxStats.hits),
				static_cast<unsigned long long>(idxStats.builds),
				static_cast<unsigned long long>(idxStats.invalidations),
				focused, escape,
				static_cast<double>(b[static_cast<int>(vrv::perf::AttrBucket::DllUpdate)].exclusiveUs) / 1000.0,
				static_cast<double>(b[static_cast<int>(vrv::perf::AttrBucket::MissionExecute)].exclusiveUs) / 1000.0,
				static_cast<double>(b[static_cast<int>(vrv::perf::AttrBucket::NativeNavigation)].exclusiveUs) / 1000.0,
				static_cast<double>(b[static_cast<int>(vrv::perf::AttrBucket::NativeBuilderPlanPath)].exclusiveUs) / 1000.0,
				static_cast<double>(b[static_cast<int>(vrv::perf::AttrBucket::RenderPrep)].exclusiveUs) / 1000.0,
				static_cast<double>(b[static_cast<int>(vrv::perf::AttrBucket::HookOutsideUpdate)].exclusiveUs) / 1000.0,
				static_cast<double>(b[static_cast<int>(vrv::perf::AttrBucket::FilesystemVfs)].exclusiveUs) / 1000.0,
				static_cast<double>(b[static_cast<int>(vrv::perf::AttrBucket::DxgiPresentWait)].exclusiveUs) / 1000.0,
				static_cast<double>(b[static_cast<int>(vrv::perf::AttrBucket::Unattributed)].exclusiveUs) / 1000.0,
				static_cast<double>(attrSnap.overlapExcessUs) / 1000.0,
				extraCpu);
		}
		~Watch()
		{
			const std::uint64_t us = vrv::motion::Trace::Now() - start;
			uiAttrScope.End();
			Frame(us);
			if(us < 50 * 1000) return;
			VrvLog("UI tick: %llu ms, the per-frame updates %llu ms (escape %d, editor %d; hudtune %llu hit %llu dmg %llu av %llu xh %llu kf %llu ex %llu ed %llu snd %llu)",
				static_cast<unsigned long long>(us / 1000),
				static_cast<unsigned long long>(updates / 1000), escape, editor,
				static_cast<unsigned long long>(tHudTune / 1000),
				static_cast<unsigned long long>(tHit / 1000),
				static_cast<unsigned long long>(tDmg / 1000),
				static_cast<unsigned long long>(tAv / 1000),
				static_cast<unsigned long long>(tXh / 1000),
				static_cast<unsigned long long>(tKf / 1000),
				static_cast<unsigned long long>(tEx / 1000),
				static_cast<unsigned long long>(tEd / 1000),
				static_cast<unsigned long long>(tSnd / 1000));
		}
	} watch;
	if(!m_HealVars) return;
#ifdef VRV_TEST_HOOKS
	VrvTestUiTick();
#endif
	// The 30 ms UI timer also runs with the command panel closed. Capture
	// settings here; tactical selection polling must not gate menu edits.
	if(IsNetworkOn() && CanUseTacticalInput()) {PollNetworkOptions();PollForcedGoto();}
	else if(!IsNetworkOn()) {if(m_OptionsPrimed) VrvPreferences::SecureNavUi(true); if(!VrvPreferences::PollExperimental()) VrvLog("Experimental settings: could not write VRV-experimental.txt");}
	if(!VrvPreferences::PollHudSharp()) VrvLog("HUD/MapRadar filter: could not write VRV-hudsharp.txt");
	const bool open=IFace_GetInteger("options.entered")!=0;
	watch.escape=open?1:0;
	const bool wasOpen=IFace_GetInteger("vrv.escape.observedopen")!=0;
	const int tab=IFace_GetInteger("options.page");
	int custom=IFace_GetInteger("vrv.escape.custom");
	const bool nativeReturned=custom>=0 &&
		(IFace_IsActive("NoPauseGame") || IFace_IsActive("EscapePlay"));
	if((!open && wasOpen) || (open && (!wasOpen || tab!=IFace_GetInteger("vrv.escape.tabseen") || nativeReturned)))
	{
		vrv::hudtune::HideInEscape();
		VrvLog("Escape UI: open %d, tab %d, previous custom %d",open?1:0,tab,custom);
		for(const auto* name:{"|VrvEscapeAces","|VrvEscapeGraphic","|VrvEscapeOrders","|VrvEscapeHeal","|VrvEscapeScreen","|VrvEscapeJet","|VrvEscapeKeys","|VrvEscapeCrosshair","|VrvEscapeExtras","|VrvEscapeHover","|VrvEscapeNetwork"}) IFace_Deactivate(name);
		custom=-1;
		IFace_SetInteger("vrv.escape.custom",-1);
		IFace_SetInteger("vrv.escape.observedopen",open?1:0);
		IFace_SetInteger("vrv.escape.tabseen",open?tab:-1);
	}
	// The jet's HUD sits at the bottom right of the game's view: over a menu
	// it lands elsewhere, and the editor and the bunker view showed it over
	// theirs (seen in play). This timer runs while the game is paused too:
	// hidden with the menu or with the game's own gauge, shown again by the
	// next turn's JetHud.
	const bool statusActive = (m_JetHud == 1 || m_ShieldHud == 1 || m_UntouchableHud == 1 || m_TargetHud == 1 || m_PocketHud == 1)
		? IFace_IsActive("StatusPanel") : true;
	if((m_JetHud == 1) && (open || !statusActive)) { IFace_Deactivate("|VrvJetHud"); m_JetHud = -1; }
	if((m_ShieldHud == 1) && (open || !statusActive))
	{
		IFace_Deactivate("|VrvShieldHud");
		m_ShieldHud = -1;
	}
	if((m_UntouchableHud == 1) && (open || !statusActive))
	{
		IFace_Deactivate("|VrvUntouchableHud");
		m_UntouchableHud = -1;
		m_UntouchableLit = -1;
	}
	if((m_TargetHud == 1) && (open || !statusActive))
	{
		IFace_Deactivate((std::string("|") + TargetHudRoot()).c_str());
		m_TargetHud = -1;
	}
	// The pocket discs share the bottom corner. PocketHud runs on the
	// simulation turn, which stops while the local game is paused, so a paused
	// menu would keep the discs drawn over it (T-918). The next turn's
	// PocketHud shows them again.
	if((m_PocketHud == 1) && (open || !statusActive || IFace_IsActive("EscapePlay") || IFace_IsActive("NoPauseGame")))
	{
		IFace_Deactivate("|VrvPocketHud");
		m_PocketHud = -1;
		m_PspCharges = m_PspMode = m_PspFill = -1;
	}
	JetKeys(open);
	PocketKey(open);
	if(!IsNetworkOn()) { TestCheats(); EditorKey(); }
	// Ctrl+. and the panel's keys: the HUD layout panel, network games too
	// (it changes this machine's display only).
	{
		const bool front = GameWindowForeground();
		const auto held = [front](int key) { return front && (JetKeyState(key) & 0x8000) != 0; };
		vrv::hudtune::Keys keys = {};
		keys.toggle = held(kVK_CONTROL) && held(kVK_PERIOD);
		keys.up = held(kVK_UP);
		keys.down = held(kVK_DOWN);
		keys.left = held(kVK_LEFT);
		keys.right = held(kVK_RIGHT);
		keys.enter = held(kVK_RETURN);
		keys.back = held(kVK_BACK);
		keys.pageUp = held(kVK_PRIOR);
		keys.pageDown = held(kVK_NEXT);
		const std::uint64_t htStart = vrv::motion::Trace::Now();
		vrv::hudtune::Update(keys);
		watch.tHudTune = vrv::motion::Trace::Now() - htStart;
	}
	const std::uint64_t updatesStarted = vrv::motion::Trace::Now();
	// The objective box's and the scoreboard's switches for the next start (HudBoxes.h).
	vrv::hudboxes::Update();
	// The hitmarker: a mark outlives its turn, its settings' files and the
	// menu's hiding (Hitmarker.h).
	{ const auto t0 = vrv::motion::Trace::Now(); vrv::hitmarker::Update(); watch.tHit = vrv::motion::Trace::Now() - t0; }
	{ const auto t0 = vrv::motion::Trace::Now(); vrv::damagedirection::Update(); watch.tDmg = vrv::motion::Trace::Now() - t0; }
	{ const auto t0 = vrv::motion::Trace::Now(); vrv::avionics::Update([this](int target) { return TargetShieldFraction(target); }); watch.tAv = vrv::motion::Trace::Now() - t0; }
	vrv::satfog::Update(); // Satellite-only fog and range (T-615).
	vrv::announcer::Update();
	// Crosshair style must settle before Killfeed's first empty-feed Prepare()
	// so Killfeed doesn't mount twice on ticks 1 and 2 (T-1028).
	{ const auto t0 = vrv::motion::Trace::Now(); vrv::crosshair::Update(); watch.tXh = vrv::motion::Trace::Now() - t0; }
	{ const auto t0 = vrv::motion::Trace::Now(); vrv::killfeed::Update(); watch.tKf = vrv::motion::Trace::Now() - t0; }
	vrv::video::Update();
	vrv::fonttool::Update(); // The Font Tool's page (FontToolHost.h).
	// And the extras (Extras.h).
	{ const auto t0 = vrv::motion::Trace::Now(); vrv::extras::Update(); watch.tEx = vrv::motion::Trace::Now() - t0; }
	// The wheel zooms the editor's camera (EditorWheel.h, local games).
	const bool editing = !IsNetworkOn() && IFace_IsActive("EditMenu");
	{
		const auto t0 = vrv::motion::Trace::Now();
		vrv::editorwheel::Update(editing);
		if(editing || m_EditorUiWasOpen || !m_EditorUiSynced)
		{
			EditorEnvironment(editing);
			vrv::editorpreview::Update(editing); // The brush overlay at a high camera (EditorPreviewHost.h).
			vrv::editorbrush::RememberLastFolder(editing); // Load starts at the last saved map (T-723).
			vrv::editorbrush::BoostPressure(editing); // Blend 10x at every pressure (T-837).
			// The Mirror and Shape tabs change the saved map (EditorTerrainHost.h).
			vrv::editorterrain::Update(editing, editing && IFace_IsActive(vrv::editorenv::kTABS + 1));
			vrv::editorpath::Update(editing);
			m_EditorUiSynced = true;
		}
		vrv::editorsave::Update(editing);
		vrv::portable::Update(editing); // The Portable tab (PortableMapHost.cpp).
		m_EditorUiWasOpen = editing;
		watch.tEd = vrv::motion::Trace::Now() - t0;
	}
	// Sound points: the editor's Sounds tab and the points' sounds (T-838).
	{ const auto t0 = vrv::motion::Trace::Now(); vrv::soundpoints::Update(editing, open); watch.tSnd = vrv::motion::Trace::Now() - t0; }
	watch.updates = vrv::motion::Trace::Now() - updatesStarted;
	watch.editor = editing ? 1 : 0;
	if(!open) return;
	if(!wasOpen && !IsNetworkOn())
	{
		const int landing=IFace_GetInteger(kESCAPE_LANDING_VAR);
		if(landing==1 || landing==2) EscapeCommand(CalcCRC(landing==1?"script.vrv.escape.openorders":"script.vrv.escape.openheal"));
		custom=IFace_GetInteger("vrv.escape.custom");
	}
	const bool play=custom<0 && tab==0;
	const bool game=custom<0 && IsNetworkOn() && tab==4;
	// T-705: the LOD models switch stands on the game's Graphic Options page.
	// The page's own events only arrive when the tab is clicked, and the menu
	// can open on the Graphic tab already, so the timer shows the block by tab.
	// The game's own pages cross-fade: until the Play page is gone and the
	// Graphic page is up, the block would float over Play options (seen in a
	// player's screenshot during a switch), so both pages are asked.
	const bool lod=custom<0 && tab==1 && IFace_IsActive("EscapeGraphic") && !IFace_IsActive("EscapePlay");
	if(IFace_IsActive("VrvEscapeGraphic")!=lod) {if(lod) IFace_Activate("|VrvEscapeGraphic");else IFace_Deactivate("|VrvEscapeGraphic");}
	if(IFace_IsActive("VrvEscapeAces")!=play) {if(play) IFace_Activate("|VrvEscapeAces");else IFace_Deactivate("|VrvEscapeAces");}
	if(IFace_IsActive("VrvEscapeNetwork")!=game) {if(game) IFace_Activate("|VrvEscapeNetwork");else IFace_Deactivate("|VrvEscapeNetwork");}
}

UnitOrders::~UnitOrders(void)
{
	vrv::buildprogress::ui.Remove();
	vrv::satfog::Release();
	vrv::damagedirection::Release();
	vrv::avionics::Release();
	vrv::killfeed::Release();
	vrv::announcer::Release();
	vrv::fonttool::Release();
	PersistMenuPreferences(); // Also retain edits made immediately before Quit.
	vrv::editorsave::Release(); // A map picture still running gives the camera back (T-837).
	vrv::editorbrush::Release(); // The editor's brush call as it was (EditorBrushHost.h).
	vrv::editorpath::Shutdown();
	vrv::soundpoints::Release(); // Every sound point's sound stops (T-838).
}

void UnitOrders::Init(void)
{
	VrvLog("VRV %s: mission DLL active", VRV_VERSION_STR);
    if(GetCurWorld() == 0)
    {
        s_RollRules = {};
        s_OfferedRollTeam = 0;
        s_LevelRollShip = 0;
    }
	vrv::pilotretreat::boarding.clear();
	// VRV's runtime data is mounted for this mission; a cache filled before
	// that mount (or in the previous mission) can hold stock Factory/Recycler
	// build lists. Read them again for this mission's files.
	ClearCachedODFInfo();
	PersistMenuPreferences(); // The engine can reuse the mission object for a new game.
	vrv::hudtune::Begin(); // The player's HUD layout again at the first UI tick.
	vrv::hudboxes::Begin(); // And the boxes' switches (HudBoxes.h).
	vrv::crosshair::Begin(); // And the crosshair pack (Crosshair.h).
	vrv::hitmarker::Begin(); // The hitmarker and its window (Hitmarker.h).
	vrv::damagedirection::Begin();
	vrv::avionics::Begin();
	vrv::satfog::Begin();
	vrv::announcer::Begin();
	vrv::killfeed::Begin();
	vrv::fonttool::Begin();
	vrv::extras::Begin(); // And the extras (Extras.h).
	vrv::soundpoints::Begin(); // This map's sound points, found again (T-838).
	vrv::satrts::SetPreferenceReader(&vrv::gameprefs::LiveValue);
	m_Waypoints.Reset();
	m_ArcNoMorph.Reset();
	m_LastFpsSelectionCount = 0;
	memset(m_LastFpsSelection, 0, sizeof(m_LastFpsSelection));
	m_FpsWaypointKeyDown = false;
	m_SatelliteTerminal = 0;
	if(GetCurWorld() == 0) {
		vrv::satrts::Groups().Reset();
		vrv::aijet::ClearScanCache();
		vrv::untouchable::Reset();
		vrv::retreatboost::ClearOrdersTrips();
	}
	memset(&f_first, 0, (&f_last - &f_first) * sizeof(float));
	memset(&h_first, 0, (&h_last - &h_first) * sizeof(Handle));
	memset(&i_first, 0, (&i_last - &i_first) * sizeof(int));
	memset(m_HuntTarget, 0, sizeof(m_HuntTarget));
	memset(m_FighterGotoWho, 0, sizeof(m_FighterGotoWho));
	m_CtrlSeen = -1;
	m_CtrlUsed = -1;
	m_CtrlOrderUntil = -1;
	memset(m_HuntStillX, 0, sizeof(m_HuntStillX));
	memset(m_HuntStillZ, 0, sizeof(m_HuntStillZ));
	memset(m_HuntDriven, 0, sizeof(m_HuntDriven));
	memset(m_HuntFlankUntil, 0, sizeof(m_HuntFlankUntil));
	memset(m_HuntRepairSpot, 0, sizeof(m_HuntRepairSpot));
	memset(m_HuntRepairDepot, 0, sizeof(m_HuntRepairDepot));
	memset(m_HuntRepairStarted, 0, sizeof(m_HuntRepairStarted));
	memset(m_HuntRepairRetry, 0, sizeof(m_HuntRepairRetry));
	memset(m_FighterPrevCmd, 0, sizeof(m_FighterPrevCmd));
	memset(m_FighterPrevWho, 0, sizeof(m_FighterPrevWho));
	memset(m_FighterPrevX, 0, sizeof(m_FighterPrevX));
	memset(m_FighterPrevZ, 0, sizeof(m_FighterPrevZ));
	memset(m_RescueUnit, 0, sizeof(m_RescueUnit));
	memset(m_RescueWindowUntil, 0, sizeof(m_RescueWindowUntil));
	m_Shift4Turn = -1000;
	for(int f = 0; f < MAX_FIGHTERS; ++f)
		m_HuntStillTurn[f] = -1;
	memset(m_FighterTarget, 0, sizeof(m_FighterTarget));
	memset(m_FighterBreakX, 0, sizeof(m_FighterBreakX));
	memset(m_FighterBreakZ, 0, sizeof(m_FighterBreakZ));
	memset(m_FighterBreakTurn, 0, sizeof(m_FighterBreakTurn));
	memset(m_FighterHeavyHandle, 0, sizeof(m_FighterHeavyHandle));
	memset(m_FighterHeavyValue, 0, sizeof(m_FighterHeavyValue));
	m_PanelSeen[0] = '\0';
	m_PanelLogged = 0;
	m_PanelMode = -1;
	m_Defense.Init();
	ResetTail();
	memset(m_NewUnit, 0, sizeof(m_NewUnit));
	memset(m_NewUnitTurn, 0, sizeof(m_NewUnitTurn));
	memset(m_NewUnitCmd, 0, sizeof(m_NewUnitCmd));
	memset(m_NewUnitStarting, 0, sizeof(m_NewUnitStarting));
	m_NumNewUnits = 0;
	m_PodDoneTurn = 0;
	m_PodCheck = false;
	m_LastTPS = 10;
	m_MenuOptions = false;
	m_TailLoaded = false;
	m_ApcTailFollows = false;
	m_OptionsPrimed = false;
	m_SecureMode = UnitDefense::SECURE_AGGRESSIVE;
	memset(m_SecureNav,0,sizeof(m_SecureNav)); // the default: close the enemy perimeter
	m_HuntMode = HuntTactics::ADAPTIVE;
	m_DefendDeepness = 100;
	m_ApcWaitSeconds = kAPC_WAIT_DEFAULT;
	m_LeaveNewUnits = false;
	m_PodHintOn = false;
	m_PodHint = 0;
	m_PodHintName[0] = '\0';
	m_NativeFollowSequence = m_NativeFollowFrames = 0;
	m_Hunt.Init();
	m_Waypoints.Reset();
	m_ArcNoMorph.Reset();
	if(GetCurWorld()==0) vrv::satrts::Groups().Reset();
	m_OptionsTurn = 0;
	m_OptionsSeen = m_Tail.settings;
	memset(&m_Build, 0, sizeof(m_Build));
	m_Build.producer = AUTOBUILD_FACTORY;
	m_Build.item = 3;
	m_AutoRecyclerItem = 1;
	m_AutoFactoryItem = 3;
	m_AutoBuildNext = AUTOBUILD_FACTORY;
	m_ImmediateBuild[0]=m_ImmediateBuild[1]=0;m_AutoBuildPanelKind=0;m_AutoBuildUseKeyF=false;m_AutoPodUseKey0=false;
	m_CapFullTurn=-1;m_BuildDelay=0;m_MinScavengers=vrv::autobuild::kOPENING_DEFAULT_SCAVENGERS;m_MinScavengersLoaded=false;m_ParallelScrap=-1;
	for(int t=0;t<MAX_TEAMS;++t) m_NetworkCapFullTurn[t]=-1;
	m_ExtendedParityLoaded=false;
	for(auto& state:m_NetworkAuto) {state=NetworkAutomation{};state.build.producer=AUTOBUILD_FACTORY;state.build.item=3;}
	m_AutomationTeam=0;
	
	
	VrvPreferences::Defaults(m_PreferencesSeen);
	static_assert(_countof(m_PreferencesSeen) == VrvPreferences::COUNT, "Preference field count");
	m_BuildNamesRecycler = -1;
	m_BuildNamesFactory = -1;
	m_BuildSeen = -1;
	m_Heal.Init();
	m_HealSeen = m_Heal.GetSettings();
	m_AutoTarget = 0;
	m_AutoTargetSeen = 0;
	m_AutoTargetLast = 0;
	m_AutoTargetTurn = -1000;
	m_AutoTargetPlayer = 0;
	m_AutoTargetScanTurn = -1000;
	m_AutoTargetDist = 0.0f;
	m_AutoTargetReach = 0.0f;
	m_AutoTargetBanned = 0;
	m_AutoTargetBanTurn = -1000;
	m_TurretSecureShare = kTURRET_SECURE_SHARE_DEFAULT;
	m_TurretSecureShareSeen = kTURRET_SECURE_SHARE_DEFAULT;
	m_Defense.SetTurretSecureShare(m_TurretSecureShare);
	m_TurretDefendShare = kTURRET_DEFEND_SHARE_DEFAULT;
	m_Defense.SetTurretDefendShare(m_TurretDefendShare);
	m_AutoBaseNav = 1;
	memset(m_BaseNav, 0, sizeof(m_BaseNav));
	memset(m_BaseNavKnown, 0, sizeof(m_BaseNavKnown));
	memset(m_BaseNavPosition, 0, sizeof(m_BaseNavPosition));
	m_NewTurrets = NEW_TURRET_SECURE;
	memset(m_ScoutPainted, 0, sizeof(m_ScoutPainted));
	for(int team=0;team<MAX_TEAMS;++team) m_ScoutPaintTurn[team]=-1000;
	memset(m_ForcedGotoUntil,0,sizeof(m_ForcedGotoUntil));
	memset(m_ForcedNavUntil,0,sizeof(m_ForcedNavUntil));
	
}

void UnitOrders::ResetTail(void)
{
	m_ArmoryScouts.timers.clear();
	m_ServicePods.timers.clear();
	m_HpPercent = m_AmmoPercent = 100;
	memset(&m_Tail, 0, sizeof(m_Tail));
	// Resolve the new game's team after its recycler exists. Saved 0 remains
	// an explicit Off and overwrites this default when a save is loaded.
	m_Tail.podTeam = -1;
	m_Tail.settings.ScavAuto = 1;
	m_Tail.settings.RepairPercent = kREPAIR_PERCENT_DEFAULT;
	m_Tail.settings.PodSeconds = kPOD_SECONDS_DEFAULT;
	m_Tail.settings.NewUnits = NEW_SECURE;
	m_Tail.settings.StackGroups = 1;
	m_Tail.settings.Talkative = 0;
	m_MinScavengers = vrv::autobuild::kOPENING_DEFAULT_SCAVENGERS;
	for(int s = 0; s < MAX_SCAVS; ++s)
	{
		m_Tail.scavIdleSince[s] = -1;
		m_Tail.scavResumePool[s] = -1;
	}
	for(int f = 0; f < MAX_FIGHTERS; ++f)
		m_Tail.huntIdleSince[f] = -1;
}

int UnitOrders::RegisterFighter(Handle h, const char *ObjClass)
{
	if((h == 0) || !(IsFighterClass(ObjClass) || IsClass(ObjClass, "CLASS_TURRETTANK")))
		return -1;
	for(int f = 0; f < m_NumFighters; ++f)
		if(m_Fighter[f] == h)
			return f;
	int u = FreeSlot(m_Fighter, m_NumFighters, MAX_FIGHTERS);
	if((u < 0) && IsHumanTeam(GetTeamNum(h)))
	{
		// Evict an AI-team or turret entry so human-team combat craft are never dropped.
		for(int f = 0; f < m_NumFighters; ++f)
		{
			if((m_Fighter[f] != 0) && (!IsHumanTeam(GetTeamNum(m_Fighter[f])) || IsTurretCraft(m_Fighter[f])))
			{
				u = f;
				break;
			}
		}
	}
	if(u >= 0)
	{
		m_Fighter[u] = h;
		m_FighterInGoto[u] = 0;
		m_FighterForced[u] = 0;
		m_ForcedGotoUntil[u] = m_ForcedNavUntil[u] = 0;
		m_FighterTarget[u] = 0;
		m_FighterGotoWho[u] = 0;
		m_HuntTarget[u] = 0;
		m_HuntStillTurn[u] = -1;
		m_HuntDriven[u] = 0;
		m_HuntFlankUntil[u] = 0;
		m_HuntRepairSpot[u] = 0;
		m_HuntRepairDepot[u] = 0;
		m_HuntRepairStarted[u] = 0;
		m_HuntRepairRetry[u] = 0;
		m_FighterPrevCmd[u] = CMD_NONE;
		m_FighterPrevWho[u] = 0;
		m_FighterPrevX[u] = 0.0f;
		m_FighterPrevZ[u] = 0.0f;
		m_Tail.huntOn[u] = 0;
		m_Tail.huntIdleSince[u] = -1;
	}
	return u;
}

void UnitOrders::AddObject(Handle h, const char *ObjClass)
{
	char scoutCfg[64] = {};
	const bool emptyScout=m_TurnCounter>0 && GetCurWorld()==0 && IsFighterClass(ObjClass) && !IsPlayer(h) &&
		GetObjInfo(h, Get_CFG, scoutCfg) && vrv::constructorscout::IsAlias(scoutCfg);
	if(emptyScout) m_ConstructorScoutDeliveries.push_back(h);
	// T-1083: a soldier the engine releases from an APC whose squad VRV keeps.
	if(m_TurnCounter > 0 && GetCurWorld() == 0) vrv::drivable::NoteNewPerson(h);
	m_Defense.AddObject(h, ObjClass);
	// A craft a human team built: it gets its job soon (StartNewUnits). The
	// starting force comes from the start-up sweep (QueueStartingUnit).
	if(!emptyScout && m_ReactiveGoto && (m_NumNewUnits < MAX_NEW_UNITS) && (m_TurnCounter > kNEW_UNIT_START_SECONDS * m_LastTPS) &&
		(IsFighterClass(ObjClass) || IsClass(ObjClass, "CLASS_ARTILLERY") || IsClass(ObjClass, "CLASS_TURRETTANK") ||
		IsClass(ObjClass, "CLASS_SCAVENGER") || IsClass(ObjClass, "CLASS_SCAVENGERH") ||
		IsClass(ObjClass, "CLASS_SERVICE") || IsClass(ObjClass, "CLASS_SERVICEH")) &&
		IsHumanTeam(GetTeamNum(h)))
	{
		m_NewUnit[m_NumNewUnits] = h;
		m_NewUnitTurn[m_NumNewUnits] = m_TurnCounter;
		m_NewUnitCmd[m_NumNewUnits] = -1;
		m_NewUnitStarting[m_NumNewUnits] = false;
		++m_NumNewUnits;
	}
	if(IsClass(ObjClass, "CLASS_DEPOSIT"))
	{
		const int p = FreeSlot(m_Pool, m_NumPools, MAX_POOLS);
		if(p >= 0)
			m_Pool[p] = h;
	}
	else if(IsClass(ObjClass, "CLASS_EXTRACTOR"))
	{
		const int e = FreeSlot(m_Extractor, m_NumExtractors, MAX_EXTRACTORS);
		if(e >= 0)
			m_Extractor[e] = h;
	}
	else if(IsFighterClass(ObjClass) || IsClass(ObjClass, "CLASS_TURRETTANK"))
		RegisterFighter(h, ObjClass);
	else if(IsClass(ObjClass, "CLASS_SERVICE") || IsClass(ObjClass, "CLASS_SERVICEH"))
	{
		if(IsHumanTeam(GetTeamNum(h)))
			m_Heal.AddObject(h, ObjClass);
	}
	else if(IsClass(ObjClass, "CLASS_SCAVENGER") || IsClass(ObjClass, "CLASS_SCAVENGERH"))
	{
		const int team = GetTeamNum(h);
		if(IsHumanTeam(team))
		{
			m_AutoScavPendingSpawn[team] = 0;
			m_LastAutoScavTurn[team] = 0;
		}
		const int s = FreeSlot(m_Scav, m_NumScavs, MAX_SCAVS);
		if(s >= 0)
		{
			m_Scav[s] = h;
			m_ScavPool[s] = -1;
			m_ScavTries[s] = 0;
			m_ScavDeployOrdered[s] = 0;
			m_Tail.scavAuto[s] = SCAV_NONE;
			m_Tail.scavIdleSince[s] = -1;
			m_Tail.scavIdleStep[s] = IDLE_SCAVENGE;
			m_Tail.scavIdleTurn[s] = 0;
			m_Tail.scavRepairSpot[s] = 0;
			m_Tail.scavRepairRetry[s] = 0;
			m_Tail.scavResumePool[s] = -1;
		}
	}
}

bool UnitOrders::PoolTaken(int p, Handle ExceptScav) const
{
	const Handle pool = m_Pool[p];
	for(int e = 0; e < m_NumExtractors; ++e)
	{
		const Handle x = m_Extractor[e];
		if((x != 0) && IsAround(x) && (DistanceTo(x, pool) < kPOOL_TAKEN_DISTANCE))
			return true;
	}
	// A scavenger that already deployed on it (it is an extractor now).
	for(int s = 0; s < m_NumScavs; ++s)
	{
		const Handle other = m_Scav[s];
		if((other == 0) || (other == ExceptScav) || !IsAround(other))
			continue;
		if(m_ScavPool[s] == p)
			return true;
		if(IsDeployed(other) && (DistanceTo(other, pool) < kPOOL_TAKEN_DISTANCE))
			return true;
	}
	return false;
}

// The nearest free pool; of the few nearest, one without enemies near it
// first. -1 when there is none.
int UnitOrders::FindPool(Handle Scav) const
{
	int order[MAX_POOLS];
	float dist[MAX_POOLS];
	int count = 0;
	for(int p = 0; p < m_NumPools; ++p)
	{
		if((m_Pool[p] == 0) || !IsAround(m_Pool[p]) || PoolTaken(p, Scav))
			continue;
		const float d = DistanceTo(Scav, m_Pool[p]);
		// Distance, then synchronized pool position, never registration order.
		int i = count++;
		while((i > 0) && ((dist[i - 1] > d) ||
			((dist[i - 1] == d) && CompareOrderPlace(m_Pool[order[i - 1]], m_Pool[p]) > 0)))
		{
			dist[i] = dist[i - 1];
			order[i] = order[i - 1];
			--i;
		}
		dist[i] = d;
		order[i] = p;
	}
	if(count == 0)
		return -1;

	auto ambiguous = [&](int i) {
		return (i > 0 && CompareOrderPlace(m_Pool[order[i-1]], m_Pool[order[i]]) == 0) ||
			(i+1 < count && CompareOrderPlace(m_Pool[order[i]], m_Pool[order[i+1]]) == 0);
	};
	const int team = GetTeamNum(Scav);
	for(int i = 0; (i < count) && (i < kPOOLS_CHECKED_FOR_ENEMIES); ++i)
	{
		if(ambiguous(i)) continue;
		Vector pos;
		GetPosition(m_Pool[order[i]], pos);
		if(!EnemyPresentNear(team, pos, kPOOL_DANGER_DISTANCE))
			return order[i];
	}
	for(int i = 0; i < count; ++i) if(!ambiguous(i)) return order[i];
	return -1;
}

void UnitOrders::SendToPool(int s, int p)
{
	const Handle scav = m_Scav[s];
	const Handle pool = m_Pool[p];
	Vector where;
	GetPosition(pool, where);
	m_ScavPool[s] = p;
	m_ScavStarted[s] = m_TurnCounter;
	m_ScavDeployOrdered[s] = 0;
	// Drive to the pool's center; it deploys once it is there.
	Goto(scav, where, kPLAYER_PRIORITY);
	VrvLog("Find Pool: team %d scavenger %d -> pool at (%.0f, %.0f), %.0f m", GetTeamNum(scav), scav, where.x, where.z,
		DistanceTo(scav, pool));
}

void UnitOrders::UpdateScav(int s, int TPS)
{
	const Handle scav = m_Scav[s];
	const int command = GetCurrentCommand(scav);
#ifdef VRV_TRACE_SCAVS
	if((m_TurnCounter % (2 * TPS)) == 0 && (m_TurnCounter < 120 * TPS))
	{
		char cls[64] = "";
		GetObjInfo(scav, Get_GOClass, cls);
		const int tp = m_ScavPool[s];
		VrvLog("trace scav %d team %d: cmd %d, deployed %d, class %s, selected %d, pool %d at %.0f m", scav, GetTeamNum(scav),
			command, IsDeployed(scav) ? 1 : 0, cls, IsSelected(scav) ? 1 : 0, tp, (tp >= 0) ? DistanceTo(scav, m_Pool[tp]) : -1.0f);
	}
	// Trace build: the human scavenger gets "Find Pool" after 10 seconds.
	if((m_TurnCounter == 10 * TPS) && (GetTeamNum(scav) == 1) && (m_ScavPool[s] < 0))
	{
		SetCommand(scav, CMD_HUNT, kPLAYER_PRIORITY);
	}
#endif
	// A manual Satellite task owns the scavenger: an old pool job is off and
	// none of its deploy steps may pull the craft off the player's route.
	if(m_Waypoints.HasActiveQueue(scav))
	{
		if(m_Tail.scavAuto[s] == SCAV_REPAIR)
		{
			// The ScavAutonomy pass skips a queued scavenger, so a repair trip
			// that began before the order has to be dropped here.
			VrvLog("Scavenger autonomy: scavenger %d got a manual Satellite order on its repair trip", scav);
			m_Tail.scavAuto[s] = SCAV_NONE;
			m_Tail.scavResumePool[s] = -1;
		}
		if(m_ScavPool[s] >= 0)
		{
			VrvLog("Find Pool: scavenger %d got a manual Satellite order, job off", scav);
			m_ScavPool[s] = -1;
			m_Tail.scavAuto[s] = SCAV_NONE;
		}
		return;
	}

	char objClass[64];
	objClass[0] = '\0';
	GetObjInfo(scav, Get_GOClass, objClass);
	const bool deployed = IsDeployed(scav) || IsClass(objClass, "CLASS_EXTRACTOR");

	// New "Find Pool" (Hunt) orders are handed out by AssignPools().
	if(command == CMD_HUNT)
		return;

	const int p = m_ScavPool[s];
	if(p < 0)
		return;

	const Handle pool = m_Pool[p];
	if(deployed)
	{
		// On the pool: done. Anywhere else: pack up and drive on.
		if((pool == 0) || !IsAround(pool) || (DistanceTo(scav, pool) <= kON_POOL_DISTANCE) ||
			IsClass(objClass, "CLASS_EXTRACTOR"))
		{
			VrvLog("Find Pool: scavenger %d deployed (%s)", scav, objClass);
			m_ScavPool[s] = -1;
			m_Tail.scavAuto[s] = SCAV_NONE;
			return;
		}
		if(command != CMD_UNDEPLOY)
		{
			VrvLog("Find Pool: scavenger %d deployed %.0f m off its pool, packing up", scav, DistanceTo(scav, pool));
			SetCommand(scav, CMD_UNDEPLOY, kPLAYER_PRIORITY);
		}
		m_ScavDeployOrdered[s] = 0;
		return;
	}
	// The player gave another order: the job is off.
	if((command != CMD_DEPLOY) && (command != CMD_GO) && (command != CMD_NONE) && (command != CMD_UNDEPLOY))
	{
		VrvLog("Find Pool: scavenger %d got command %d, job off", scav, command);
		m_ScavPool[s] = -1;
		m_Tail.scavAuto[s] = SCAV_NONE;
		return;
	}

	const bool lost = (pool == 0) || !IsAround(pool) || PoolTaken(p, scav);
	const bool tooLong = (m_TurnCounter - m_ScavStarted[s]) > (kGIVE_UP_SECONDS * TPS);
	if(lost || tooLong)
	{
		m_ScavPool[s] = -1;
		// The autonomy's own job: that pool is left alone for a while and
		// the scavenger goes back to scavenging.
		const bool autoJob = (m_Tail.scavAuto[s] == SCAV_POOL);
		if(autoJob)
		{
			m_Tail.scavAuto[s] = SCAV_NONE;
			if(tooLong && !lost)
				m_Tail.poolRetry[p] = m_TurnCounter + kAUTO_POOL_RETRY_SECONDS * TPS;
		}
		const int next = (!autoJob && (++m_ScavTries[s] < kMAX_TRIES)) ? FindPool(scav) : -1;
		if(next < 0)
		{
			// No pool for it: it scavenges instead of standing about.
			VrvLog("Find Pool: scavenger %d found no pool to deploy on, scavenges", scav);
			SetCommand(scav, CMD_SCAVENGE, kPLAYER_PRIORITY);
			return;
		}
		SendToPool(s, next);
		return;
	}

	Vector where;
	GetPosition(pool, where);
	const float dist = DistanceTo(scav, pool);
	if((dist <= kDEPLOY_DISTANCE) || ((command == CMD_NONE) && (dist <= kSTOPPED_DISTANCE)))
	{
		// m_ScavDeployOrdered: the turn it first deployed here (0 = not yet).
		if((m_ScavDeployOrdered[s] == 0) ||
			(((m_TurnCounter - m_ScavDeployOrdered[s]) % (kSETTLE_SECONDS * TPS)) < kCHECK_TURNS))
		{
			if(m_ScavDeployOrdered[s] == 0)
				m_ScavDeployOrdered[s] = m_TurnCounter;
			Deploy(scav);
			VrvLog("Find Pool: scavenger %d %.0f m from its pool, deploying", scav, dist);
		}
		return;
	}
	m_ScavDeployOrdered[s] = 0;
	// Stopped short of the pool, or just packed up: drive on.
	if(command == CMD_NONE)
		Goto(scav, where, kPLAYER_PRIORITY);
}

// Every scavenger that just got "Find Pool" gets its own pool: the closest
// scavenger-pool pair first, then the next closest among the rest, so a
// group spreads over the nearest free pools instead of racing for one.
void UnitOrders::AssignPools(void)
{
	int hunters[MAX_SCAVS];
	int numHunters = 0;
	for(int s = 0; s < m_NumScavs; ++s)
	{
		const Handle scav = m_Scav[s];
		if((scav == 0) || !IsAround(scav) || m_Waypoints.HasActiveQueue(scav) || (GetCurrentCommand(scav) != CMD_HUNT))
			continue;
		char objClass[64] = "";
		GetObjInfo(scav, Get_GOClass, objClass);
		if(IsDeployed(scav) || IsClass(objClass, "CLASS_EXTRACTOR"))
		{
			Stop(scav, kPLAYER_PRIORITY);
			continue;
		}
		m_ScavPool[s] = -1;
		m_ScavTries[s] = 0;
		m_Tail.scavAuto[s] = SCAV_NONE;
		hunters[numHunters++] = s;
	}

	while(numHunters > 0)
	{
		int bestH = -1;
		int bestP = -1;
		bool ambiguous = false;
		float bestDist = 1.0e30f;
		for(int h = 0; h < numHunters; ++h)
		{
			const int p = FindPool(m_Scav[hunters[h]]);
			if(p < 0)
				continue;
			const float d = DistanceTo(m_Scav[hunters[h]], m_Pool[p]);
			const int place = bestH >= 0 ? CompareOrderPlace(m_Scav[hunters[h]], m_Scav[hunters[bestH]]) : -1;
			const int pool = (bestH >= 0 && place == 0) ? CompareOrderPlace(m_Pool[p], m_Pool[bestP]) : 0;
			if(d < bestDist || (d == bestDist && (place < 0 || (place == 0 && pool < 0))))
			{
				bestDist = d;
				bestH = h;
				bestP = p;
				ambiguous = false;
			}
			else if(d == bestDist && place == 0 && pool == 0) ambiguous = true;
		}
		if(bestH < 0)
		{
			// No pool left for the rest: they scavenge instead.
			for(int h = 0; h < numHunters; ++h)
			{
				SetCommand(m_Scav[hunters[h]], CMD_SCAVENGE, kPLAYER_PRIORITY);
				VrvLog("Find Pool: no free pool for scavenger %d, scavenges", m_Scav[hunters[h]]);
			}
			return;
		}
		if(ambiguous) return; // Keep the native request until there is a shared spatial winner.
		SendToPool(hunters[bestH], bestP);
		hunters[bestH] = hunters[--numHunters];
	}
}

// Reactive Go To: a combat craft of the local player on a Go To order that
// an enemy shot first turns on that enemy, unless its Go To is forced, and
// drives on to its Go To when the fight is over.
void UnitOrders::UpdateFighter(int f, int TPS)
{
	const Handle h = m_Fighter[f];
	// Units owned by WaypointPlanner (including VRV formations) manage their
	// own attack-move engagement and seat recovery; Reactive Go To must never
	// hijack them or resume an older single-point destination.
	if(m_Waypoints.HasActiveQueue(h))
	{
		m_FighterInGoto[f] = 0;
		m_FighterForced[f] = 0;
		return;
	}

	const int command = GetCurrentCommand(h);
	if((m_FighterInGoto[f] == kGOTO_FIGHTING) && UpdateFighterFight(f, command, TPS))
		return;
	if(command != CMD_GO)
	{
		m_FighterInGoto[f] = 0;
		m_FighterForced[f] = 0;
		return;
	}
	const int shotMs = (int)(GetLastEnemyShot(h) * 1000.0f);
	const Vector where = GetCurrentCommandWhere(h);
	const Handle who = GetCurrentWho(h);
	const bool started = !m_FighterInGoto[f];
	// A Go To Nav has the nav as its target, and its place follows the
	// unit's route: only a new target is a new order then.
	const bool moved = (who != m_FighterGotoWho[f]) || ((who == 0) &&
		((fabsf(where.x - m_FighterWhereX[f]) > kNEW_GOTO_DISTANCE) || (fabsf(where.z - m_FighterWhereZ[f]) > kNEW_GOTO_DISTANCE)));
	if(started || moved)
	{
		// A new Go To order: forced when Ctrl+Space or Ctrl+2 came with it.
		// Hits from before the Go To began do not count.
		if(started)
			m_FighterShotMs[f] = shotMs;
		m_FighterInGoto[f] = 1;
		m_FighterWhereX[f] = where.x;
		m_FighterWhereZ[f] = where.z;
		m_FighterGotoWho[f] = who;
		// Go To Nav with Ctrl: a fresh Ctrl press, or the same order going
		// to the other selected units.
		const bool ctrlRecent = (m_CtrlSeen >= 0) && (m_CtrlSeen > m_CtrlUsed) &&
			((m_TurnCounter - m_CtrlSeen) <= (int)(kCTRL_NAV_SECONDS * TPS));
		const bool forcedNav = (who != 0) && (ctrlRecent || (m_TurnCounter <= m_CtrlOrderUntil));
		if((who != 0) && ctrlRecent)
		{
			m_CtrlUsed = m_CtrlSeen;
			m_CtrlOrderUntil = m_TurnCounter + (int)(kFORCE_WINDOW_SECONDS * TPS);
		}
		const bool networkForced=IsNetworkOn() &&
			((m_ForcedGotoUntil[f]>0 && m_TurnCounter<=m_ForcedGotoUntil[f]) ||
			(who!=0 && m_ForcedNavUntil[f]>0 && m_TurnCounter<=m_ForcedNavUntil[f]));
		m_FighterForced[f] = (networkForced || (!IsNetworkOn() && ((m_TurnCounter <= m_ForceUntil) || forcedNav))) ? 1 : 0;
		VrvLog("Go To: unit %d to (%.0f, %.0f), target %d%s", h, where.x, where.z, who,
			m_FighterForced[f] ? ", forced" : "");
	}
	char objClass[64] = "";
	GetObjInfo(h, Get_GOClass, objClass);
	const bool heavyClass = !strcmp(objClass, "CLASS_ASSAULTTANK") || !strcmp(objClass, "CLASS_ASSAULTHOVER") ||
		!strcmp(objClass, "CLASS_WALKER") || !strcmp(objClass, "CLASS_ARTILLERY") ||
		!strcmp(objClass, "CLASS_TRACKEDVEHICLE");
	const bool outOfAmmo = (GetMaxAmmo(h) > 0.0f) && (GetAmmo(h) <= 0.08f) && !m_Heal.FieldMedic(h);
	if(m_FighterForced[f] || outOfAmmo)
		return;
	// Default Go To and Go To Nav mode: 0 = Forced, 1 = Reactive when hit, 2 = Attack Move.
	// Networked games stay on Reactive (1) in UpdateFighter for lockstep parity.
	const int gotoMode = IsNetworkOn() ? 1 : static_cast<int>(vrv::gameprefs::LiveValue("command.gotomode") + 0.5f);
	if(gotoMode <= 0)
		return;

	const auto isPilot = [](Handle x) {
		char c[64] = "";
		return (x != 0) && GetObjInfo(x, Get_GOClass, c) && (strcmp(c, "CLASS_PERSON") == 0);
	};
	const int team = GetTeamNum(h);
	Handle target = 0;
	Handle pilotFallback = 0;
	if(shotMs > m_FighterShotMs[f])
	{
		m_FighterShotMs[f] = shotMs;
		if(!heavyClass || (gotoMode >= 2))
		{
			const Handle shooter = GetWhoShotMe(h);
			if((shooter != 0) && IsAlive2(shooter))
			{
				const int other = GetTeamNum(shooter);
				if((other != 0) && (other != team) && !IsTeamAllied(team, other))
				{
					if(!isPilot(shooter))
						target = shooter;
					else
						pilotFallback = shooter;
				}
			}
		}
	}
	if((target == 0) && ((gotoMode >= 2) || (pilotFallback != 0)))
	{
		Vector nearPos(0, 0, 0);
		GetPosition(h, nearPos);
		const Handle enemy = PriorityEnemyNear(team, nearPos, 180.0f, h);
		if((enemy != 0) && IsAlive2(enemy) && (IsCraftOrPerson(enemy) || IsBuilding(enemy)))
		{
			const int other = GetTeamNum(enemy);
			if((other != 0) && (other != team) && !IsTeamAllied(team, other) && IsVisibleTo(enemy, team))
				target = enemy;
		}
	}
	if(target == 0)
		target = pilotFallback;
	if(target == 0)
		return;

	Attack(h, target, kPLAYER_PRIORITY);
	Vector pos;
	GetPosition(h, pos);
	m_FighterInGoto[f] = kGOTO_FIGHTING;
	m_FighterTarget[f] = target;
	m_FighterBreakX[f] = pos.x;
	m_FighterBreakZ[f] = pos.z;
	m_FighterBreakTurn[f] = m_TurnCounter;
	VrvLog("%s Go To: unit %d drops its Go To and attacks %d", gotoMode >= 2 ? "Attack-Move" : "Reactive", h, target);
}

// A reactive Go To unit in its fight. Returns false when the player gave a
// new Go To (UpdateFighter takes it as one), true otherwise.
bool UnitOrders::UpdateFighterFight(int f, int Command, int TPS)
{
	const Handle h = m_Fighter[f];

	if(Command == CMD_GO)
	{
		m_FighterInGoto[f] = 0;
		return false;
	}
	const bool outOfAmmo = (GetMaxAmmo(h) > 0.0f) && (GetAmmo(h) <= 0.08f) && !m_Heal.FieldMedic(h);
	if(outOfAmmo)
	{
		ResumeGoto(f);
		return true;
	}
	Vector pos;
	GetPosition(h, pos);
	// Loaded from a save: the fight started now, here.
	if(m_FighterBreakTurn[f] == 0)
	{
		m_FighterBreakTurn[f] = m_TurnCounter;
		m_FighterBreakX[f] = pos.x;
		m_FighterBreakZ[f] = pos.z;
	}
	const float dx = pos.x - m_FighterBreakX[f];
	const float dz = pos.z - m_FighterBreakZ[f];
	const bool tooFar = (dx * dx + dz * dz) > (kRESUME_LEASH * kRESUME_LEASH);
	const bool tooLong = (m_TurnCounter - m_FighterBreakTurn[f]) > (kRESUME_MAX_FIGHT_SECONDS * TPS);

	if(Command == CMD_ATTACK)
	{
		const Handle who = GetCurrentWho(h);
		if((m_FighterTarget[f] != 0) && (who != m_FighterTarget[f]))
		{
			if(IsAlive2(m_FighterTarget[f]))
			{
				// An Attack order of the player's own.
				m_FighterInGoto[f] = 0;
				m_FighterTarget[f] = 0;
				return true;
			}
			// Target died and native AI auto-retargeted nearby: finish or continue reactive fight below.
		}
		else
		{
			if(tooFar || tooLong)
				ResumeGoto(f);
			return true;
		}
	}
	else if(Command != CMD_NONE)
	{
		// Another order of the player's own.
		m_FighterInGoto[f] = 0;
		m_FighterTarget[f] = 0;
		return true;
	}

	// The fight is over. Whoever hit it meanwhile and is close is next.
	// Pilots are strictly lowest priority: prefer any non-pilot enemy in range first.
	const auto isPilot = [](Handle x) {
		char c[64] = "";
		return (x != 0) && GetObjInfo(x, Get_GOClass, c) && (strcmp(c, "CLASS_PERSON") == 0);
	};
	Handle pilotShooter = 0;
	const int shotMs = (int)(GetLastEnemyShot(h) * 1000.0f);
	if((shotMs > m_FighterShotMs[f]) && !tooFar && !tooLong)
	{
		m_FighterShotMs[f] = shotMs;
		const Handle shooter = GetWhoShotMe(h);
		if((shooter != 0) && (shooter != m_FighterTarget[f]) && IsAlive2(shooter) && (DistanceTo(h, shooter) < kANSWER_RANGE))
		{
			const int team = GetTeamNum(h);
			const int other = GetTeamNum(shooter);
			if((other != 0) && (other != team) && !IsTeamAllied(team, other))
			{
				if(!isPilot(shooter))
				{
					Attack(h, shooter, kPLAYER_PRIORITY);
					m_FighterTarget[f] = shooter;
					VrvLog("Reactive Go To: unit %d attacks %d next", h, shooter);
					return true;
				}
				pilotShooter = shooter;
			}
		}
	}
	const int gotoMode = IsNetworkOn() ? 1 : static_cast<int>(vrv::gameprefs::LiveValue("command.gotomode") + 0.5f);
	if(((gotoMode >= 2 && !m_FighterForced[f]) || (pilotShooter != 0)) && !tooFar && !tooLong)
	{
		const int team = GetTeamNum(h);
		Vector nearPos(0, 0, 0);
		GetPosition(h, nearPos);
		const Handle enemy = PriorityEnemyNear(team, nearPos, 180.0f, h);
		if((enemy != 0) && (enemy != m_FighterTarget[f]) && IsAlive2(enemy) &&
			(IsCraftOrPerson(enemy) || IsBuilding(enemy)))
		{
			const int other = GetTeamNum(enemy);
			if((other != 0) && (other != team) && !IsTeamAllied(team, other) && IsVisibleTo(enemy, team))
			{
				Attack(h, enemy, kPLAYER_PRIORITY);
				m_FighterTarget[f] = enemy;
				VrvLog("Attack-Move Go To: unit %d attacks %d next", h, enemy);
				return true;
			}
		}
	}
	if(pilotShooter != 0)
	{
		Attack(h, pilotShooter, kPLAYER_PRIORITY);
		m_FighterTarget[f] = pilotShooter;
		VrvLog("Reactive Go To: unit %d attacks %d next", h, pilotShooter);
		return true;
	}
	ResumeGoto(f);
	return true;
}

// Back on the way to the Go To the fight interrupted.
void UnitOrders::ResumeGoto(int f)
{
	const Handle h = m_Fighter[f];

	Vector pos;
	GetPosition(h, pos);
	// Go To Nav: back to the nav, wherever it is now.
	const Handle who = m_FighterGotoWho[f];
	if((who != 0) && IsAround(who))
	{
		Vector wpos;
		GetPosition(who, wpos);
		m_FighterWhereX[f] = wpos.x;
		m_FighterWhereZ[f] = wpos.z;
	}
	const float x = m_FighterWhereX[f];
	const float z = m_FighterWhereZ[f];
	m_FighterTarget[f] = 0;
	m_FighterBreakTurn[f] = 0;
	m_FighterShotMs[f] = (int)(GetLastEnemyShot(h) * 1000.0f);
	if(((pos.x - x) * (pos.x - x) + (pos.z - z) * (pos.z - z)) < (kRESUME_DONE * kRESUME_DONE))
	{
		m_FighterInGoto[f] = 0;
		Stop(h, kPLAYER_PRIORITY);
		return;
	}
	if((who != 0) && IsAround(who))
		Goto(h, who, kPLAYER_PRIORITY);
	else
		Goto(h, Vector(x, TerrainFindFloor(x, z), z), kPLAYER_PRIORITY);
	// Still the same Go To: UpdateFighter goes on watching it.
	m_FighterInGoto[f] = 1;
	VrvLog("Reactive Go To: unit %d drives on to (%.0f, %.0f)", h, x, z);
}

// Heavy units (Walkers & Treaded) repositioning via Go To, Follow, Formation,
// Defend, Forced Go To, or legacy Hunt movement legs keep firing at clear-lane targets.
void UnitOrders::HeavyMoveFire()
{
	const float now = GetTime();
	for(int f = 0; f < m_NumFighters; ++f)
	{
		const Handle h = m_Fighter[f];
		if(!h || (m_HuntRepairSpot[f] != 0) || !IsAround(h) || !IsAlive2(h) || IsPlayer(h)) continue;
		const int cmd = GetCurrentCommand(h);
		if((cmd != CMD_GO) && (cmd != CMD_FOLLOW) && (cmd != CMD_FORMATION) && (cmd != CMD_DEFEND)) continue;
		if(m_Defense.HasJob(h) || m_Hunt.HasJob(h)) continue;
		if(m_FighterHeavyHandle[f] != h)
		{
			char cls[64] = "";
			GetObjInfo(h, Get_GOClass, cls);
			m_FighterHeavyValue[f] = IsHeavyCraft(cls, CraftSpeed(h));
			m_FighterHeavyHandle[f] = h;
		}
		if(!m_FighterHeavyValue[f]) continue;
		Handle preferred = m_HuntTarget[f];
		if(!preferred) {
			const float shot = GetLastEnemyShot(h);
			if(shot > 0.0f && (now - shot) < 4.0f) preferred = GetWhoShotMe(h);
		}
		const Handle target = m_Defense.ClearMoveTarget(h, preferred);
		if(target) FireAt(h, target, true);
	}
}

// Capture the whole selection before the engine clears it. One accepted
// order is one cohort even when multiple F-key groups were selected.
static std::vector<Handle> CaptureLocalSelection(int Team)
{
	size_t count = 0;
	GetAllGameObjectHandles(count, NULL);
	std::vector<Handle> handles(count), selected;
	if(count && GetAllGameObjectHandles(count, handles.data()))
		for(size_t i = 0; i < count; ++i)
		{
			const Handle h = handles[i];
			if(!h || !IsAround(h) || !IsAlive2(h) || GetTeamNum(h) != Team || !IsSelected(h) || IsPlayer(h)) continue;
			selected.push_back(h);
		}
	// MPI's command-group selection is held by GroupPanel's own toggle vars;
	// it need not set GameObject's script-selection bit. Read those only in
	// the local collector, then carry an immutable unit snapshot to world zero.
	if(selected.empty() && IsNetworkOn())
	{
		bool groups[10] = {};
		for(int i=0;i<10;++i) { char name[64]; sprintf_s(name,"control.group.select%d",i+1); groups[i]=IFace_GetInteger(name)==1; }
		for(size_t i=0;i<count;++i)
		{
			const Handle h=handles[i];
			if(!h || !IsAround(h) || !IsAlive2(h) || IsPlayer(h) || GetTeamNum(h)!=Team) continue;
			const int group=GetGroup(h);
			if(group>=0 && group<10 && groups[group]) selected.push_back(h);
		}
	}
	return selected;
}

static bool ConstructorScoutListed(Handle rig)
{
	char cls[64] = {}, cfg[64] = {};
	if(!GetObjInfo(rig, Get_GOClass, cls) ||
		(!IsClass(cls,"CLASS_CONSTRUCTIONRIG") && !IsClass(cls,"CLASS_CONSTRUCTIONRIGT")) ||
		!GetObjInfo(rig, Get_CFG, cfg) || !cfg[0]) return false;
	for(char &c:cfg) if(c>='A' && c<='Z') c=static_cast<char>(c-'A'+'a');
	const CachedODFInfo *info = GetCachedODFInfo(cfg);
	if(!info || !info->exists) return false;
	for(int slot = 1; slot <= 10; ++slot)
		for(const char *listed : { info->buildItems[slot], info->upgradedBuildItems[slot] })
			if(listed && listed[0] && vrv::constructorscout::IsAlias(listed) &&
				DoesFileExist((std::string(listed) + ".odf").c_str()))
				return true;
	return false;
}

static std::string ConstructorScoutFor(Handle rig)
{
	char cls[64] = {}, cfg[64] = {};
	if(!GetObjInfo(rig, Get_GOClass, cls) ||
		(!IsClass(cls,"CLASS_CONSTRUCTIONRIG") && !IsClass(cls,"CLASS_CONSTRUCTIONRIGT")) ||
		!GetObjInfo(rig, Get_CFG, cfg) || !cfg[0]) return {};
	for(char &c:cfg) if(c>='A' && c<='Z') c=static_cast<char>(c-'A'+'a');
	if(cfg[0]<'a' || cfg[0]>'z') return {};
	// Prefer an empty scout already listed in the rig's [ConstructionRigClass]
	// buildItem1..10 (injected by ProjectConstructorBuildItems or shipped by a
	// mod) so native placement hologram, build laser and Recycler buildTime run.
	if(const CachedODFInfo *rigInfo = GetCachedODFInfo(cfg); rigInfo && rigInfo->exists) {
		for(int slot = 1; slot <= 10; ++slot)
			for(const char *listed : { rigInfo->buildItems[slot], rigInfo->upgradedBuildItems[slot] })
				if(listed && listed[0] && vrv::constructorscout::IsAlias(listed) &&
					DoesFileExist((std::string(listed) + ".odf").c_str()))
					return listed;
	}
	const bool vsr=strstr(cfg,"vsr")!=nullptr;
	const std::string race(1,cfg[0]);
	const std::vector<std::string> candidates=vsr?
		std::vector<std::string>{race+"vscoutm_vsr",race+"vscoutm",vrv::constructorscout::Alias(cfg[0],true),vrv::constructorscout::Alias(cfg[0],false)}:
		std::vector<std::string>{race+"vscoutm",race+"vscoutm_vsr",vrv::constructorscout::Alias(cfg[0],false),vrv::constructorscout::Alias(cfg[0],true)};
	for(const auto& scout:candidates)
		if(DoesFileExist((scout+".odf").c_str())) return scout;
	return {};
}

static bool ConstructorRootMenu()
{
	// Never overwrite a native 6th slot (e.g. Build submenu with 6+ items),
	// and never offer Build Empty Scout inside non-root submenus such as
	// Upgrade or Go To Nav when fewer than 6 targets exist.
	if(IFace_IsVisible("|CommandPanel.Command6"))
		return false;
	const auto matchesCaption = [](const char *text, const char *fallback, const char *k1, const char *k2) {
		if(!text || !text[0]) return false;
		if(_stricmp(text, fallback) == 0) return true;
		for(const char *key : { k1, k2 }) {
			if(!key) continue;
			const char *loc = GetBZCCLocalizedString("CommandPanel", key);
			if(loc && loc[0] && _stricmp(text, loc) == 0) return true;
		}
		return false;
	};
	char header[80] = {};
	IFace_GetString("control.command.item~.text", header, sizeof(header));
	if(matchesCaption(header, "Upgrade", "MODE_UPGRADE", "CMD_UPGRADE") ||
		matchesCaption(header, "Go To Nav", "MODE_GO_TO_NAV", "CMD_GO_TO_NAV") ||
		matchesCaption(header, "Select Nav", "MODE_SELECT_NAV", nullptr) ||
		matchesCaption(header, "Demolish", "MODE_DEMOLISH", "CMD_DEMOLISH"))
		return false;
	// Positive root-menu match: Constructor root menu shows Go To Nav on slot 2
	// and/or Build on slots 1..5; a direct build-list rig exposes Empty Scout on
	// slots 1..0. Upgrade lists ("Extractor 302m") match none of these.
	char row2[80] = {};
	IFace_GetString("control.command.item2.text", row2, sizeof(row2));
	if(IFace_IsVisible("|CommandPanel.Command2") &&
		matchesCaption(row2, "Go To Nav", "MODE_GO_TO_NAV", "CMD_GO_TO_NAV"))
		return true;
	for(int s = 1; s <= 5; ++s) {
		char var[48], text[80] = {};
		sprintf_s(var, "control.command.item%d.text", s);
		IFace_GetString(var, text, sizeof(text));
		if(matchesCaption(text, "Build", "MODE_BUILD", "CMD_BUILD"))
			return true;
	}
	for(int s = 0; s <= 9; ++s) {
		char var[48], text[80] = {};
		sprintf_s(var, "control.command.item%d.text", s);
		IFace_GetString(var, text, sizeof(text));
		for(const char *p = text; *p; ++p)
			if(_strnicmp(p, "scout", 5) == 0)
				return true;
	}
	return false;
}

void UnitOrders::StartConstructorScout()
{
	const Handle rig=m_ConstructorScoutOffer;
	if(m_ConstructorScoutPending || m_ConstructorScoutMenuRig || m_ConstructorScoutFallbackRig ||
		!rig || !IsAround(rig) || !IsAlive2(rig) ||
		GetTeamNum(rig)!=GetLocalPlayerTeamNumber() || IsPlayer(rig))return;
	const auto scout=ConstructorScoutFor(rig);
	if(scout.empty()) {
		VrvLog("Constructor: no empty scout ODF for rig %d; Build Empty Scout stays off", rig);
		return;
	}
	const int team = GetLocalPlayerTeamNumber();
	if(GetScrap(team) < 20) {
		VrvLog("Constructor: rig %d needs 20 scrap for %s (team %d has %d)", rig, scout.c_str(), team, GetScrap(team));
		ShowVrvMessage("Build Empty Scout needs 20 scrap.");
		return;
	}
	const int command=GetCurrentCommand(rig);
	if(command==CMD_BUILD || command==CMD_DROPOFF) {
		VrvLog("Constructor: rig %d is already building (command %d)", rig, command);
		return;
	}
	int listedSlot = 0;
	char rigCfg[64] = {};
	if(GetObjInfo(rig, Get_CFG, rigCfg) && rigCfg[0]) {
		if(const CachedODFInfo *rigInfo = GetCachedODFInfo(rigCfg); rigInfo && rigInfo->exists) {
			for(int slot = 1; slot <= 10; ++slot) {
				if((rigInfo->buildItems[slot][0] && _stricmp(rigInfo->buildItems[slot], scout.c_str()) == 0) ||
					(rigInfo->upgradedBuildItems[slot][0] && _stricmp(rigInfo->upgradedBuildItems[slot], scout.c_str()) == 0)) {
					listedSlot = slot;
					break;
				}
			}
		}
	}
	// Primary path: open the Constructor's native Build placement preview for
	// the Empty Scout slot so the player chooses the exact location and the
	// rig performs its full laser build animation with Recycler buildTime.
	// In MPI this is the normal native Build command path; the direct
	// BuildObject fallback stays local-only and is refused here.
	if(IsNetworkOn() && listedSlot == 0) {
		VrvLog("Constructor: rig %d lists no Empty Scout slot; MPI uses the native Build menu only", rig);
		ShowVrvMessage("Build Empty Scout: this constructor's Build menu has no Empty Scout slot.");
		return;
	}
	if(listedSlot >= 1 && listedSlot <= 10) {
		const auto isBuildCaption = [](const char *caption) {
			if(!caption || !caption[0]) return false;
			if(_stricmp(caption, "Build") == 0) return true;
			for(const char *key : { "MODE_BUILD", "CMD_BUILD" }) {
				const char *loc = GetBZCCLocalizedString("CommandPanel", key);
				if(loc && loc[0] && _stricmp(caption, loc) == 0) return true;
			}
			return false;
		};
		const auto hasScoutCaption = [](const char *caption) {
			for(const char *p = caption; p && *p; ++p)
				if(_strnicmp(p, "scout", 5) == 0) return true;
			return false;
		};
		int buildMenuSlot = 0;
		for(int s = 1; s <= 5; ++s) {
			char var[48], text[80] = {};
			sprintf_s(var, "control.command.item%d.text", s);
			IFace_GetString(var, text, sizeof(text));
			if(isBuildCaption(text)) { buildMenuSlot = s; break; }
		}
		const int slotKey = (listedSlot == 10) ? 0 : listedSlot;
		char slotVar[48], slotText[80] = {};
		sprintf_s(slotVar, "control.command.item%d.text", slotKey);
		IFace_GetString(slotVar, slotText, sizeof(slotText));
		if(buildMenuSlot == 0 && hasScoutCaption(slotText)) {
			// Direct build-list page (or already inside Build submenu): pick the scout slot directly.
			char pickCmd[64];
			sprintf_s(pickCmd, "control.command.item%d.trigger", slotKey);
			IFace_ConsoleCmd(pickCmd);
			VrvLog("Constructor: opened native Build placement for %s (rig %d, slot %d, direct)",
				scout.c_str(), rig, listedSlot);
			return;
		}
		if(buildMenuSlot == 0) buildMenuSlot = 3;
		char openCmd[64];
		sprintf_s(openCmd, "control.command.item%d.trigger", buildMenuSlot);
		IFace_ConsoleCmd(openCmd);
		slotText[0] = '\0';
		IFace_GetString(slotVar, slotText, sizeof(slotText));
		if(hasScoutCaption(slotText)) {
			char pickCmd[64];
			sprintf_s(pickCmd, "control.command.item%d.trigger", slotKey);
			IFace_ConsoleCmd(pickCmd);
			VrvLog("Constructor: opened native Build placement for %s (rig %d, slot %d, immediate)",
				scout.c_str(), rig, listedSlot);
		} else {
			m_ConstructorScoutMenuRig = rig;
			m_ConstructorScoutMenuSlot = listedSlot;
			m_ConstructorScoutMenuAge = 0;
			VrvLog("Constructor: opening native Build placement for %s (rig %d, slot %d)",
				scout.c_str(), rig, listedSlot);
		}
		return;
	}
	// Fallback only when a third-party mod constructor fills all 10 buildItem
	// slots without an Empty Scout: drive to a clear site and construct using
	// the scout's Recycler buildTime.
	const Vector origin=GetPosition(rig), heading=GetFront(rig);
	const float yaw=std::atan2(heading.x,heading.z);
	if(!std::isfinite(origin.x) || !std::isfinite(origin.y) || !std::isfinite(origin.z) || !std::isfinite(yaw)) return;
	for(float distance:{14.0f,20.0f,28.0f,36.0f}) for(float bearing:{0.0f,-0.6f,0.6f,-1.2f,1.2f,-2.0f,2.0f,3.14159f}) {
		Vector site(origin.x+std::sin(yaw+bearing)*distance,origin.y,origin.z+std::cos(yaw+bearing)*distance);
		Vector normal{};
		float terrain=0.0f;
		if(!TerrainGetHeightAndNormal(site,terrain,normal,true) || !(normal.y>=0.88f) || !std::isfinite(terrain))continue;
		float lowest=terrain, highest=terrain;
		for(float x:{-4.0f,4.0f}) for(float z:{-4.0f,4.0f}) {
			const float floor=TerrainFindFloor(site.x+x,site.z+z);
			lowest=(std::min)(lowest,floor);
			highest=(std::max)(highest,floor);
		}
		if(highest-lowest>2.4f)continue;
		site.y=highest+0.75f;
		m_ConstructorScoutSite=site;
		CloseTacticalMenu(vrv::input::PanelEpoch());
		m_ConstructorScoutFallbackRig = rig;
		m_ConstructorScoutFallbackDoneTurn = 0;
		strcpy_s(m_ConstructorScoutFallbackOdf, scout.c_str());
		Goto(rig, site, kPLAYER_PRIORITY);
		VrvLog("Constructor: fallback Build Empty Scout %s for rig %d at %.1f %.1f %.1f (all 10 build slots occupied)",
			scout.c_str(), rig, site.x, site.y, site.z);
		return;
	}
	VrvLog("Constructor: no buildable site within 36 m of rig %d for %s", rig, scout.c_str());
	ShowVrvMessage("Build Empty Scout needs clearer ground near the Constructor.");
}

void UnitOrders::UpdateConstructorScouts()
{
	// The engine can attach its AI after AddObject returns. Clear the pilot on
	// the first complete turn, while preserving any craft the player boarded.
	for(Handle scout:m_ConstructorScoutDeliveries) {
		char cfg[64] = {};
		if(IsAround(scout) && IsAlive2(scout) && !IsPlayer(scout) && HasPilot(scout) &&
			GetObjInfo(scout,Get_CFG,cfg) &&
			(vrv::constructorscout::IsAlias(cfg) || (m_ConstructorScoutFallbackOdf[0] && _stricmp(cfg, m_ConstructorScoutFallbackOdf) == 0)))
			RemovePilotAI(scout);
	}
	m_ConstructorScoutDeliveries.clear();
	if(m_ConstructorScoutMenuRig) {
		const Handle rig = m_ConstructorScoutMenuRig;
		const int slot = m_ConstructorScoutMenuSlot;
		const int localTeam = GetLocalPlayerTeamNumber();
		if(!IsAround(rig) || !IsAlive2(rig) || GetTeamNum(rig) != localTeam || IsPlayer(rig) ||
			slot < 1 || slot > 10 || !IFace_IsVisible("|CommandPanel") || ++m_ConstructorScoutMenuAge > 6) {
			m_ConstructorScoutMenuRig = 0;
			m_ConstructorScoutMenuSlot = 0;
			m_ConstructorScoutMenuAge = 0;
		} else {
			const int slotKey = (slot == 10) ? 0 : slot;
			char slotVar[48], slotText[80] = {};
			sprintf_s(slotVar, "control.command.item%d.text", slotKey);
			IFace_GetString(slotVar, slotText, sizeof(slotText));
			bool ready = !ConstructorRootMenu() || m_ConstructorScoutMenuAge >= 1;
			for(const char *p = slotText; !ready && *p; ++p)
				if(_strnicmp(p, "scout", 5) == 0) ready = true;
			if(ready) {
				char pickCmd[64];
				sprintf_s(pickCmd, "control.command.item%d.trigger", slotKey);
				IFace_ConsoleCmd(pickCmd);
				VrvLog("Constructor: triggered native Build placement slot %d (key %d) for rig %d", slot, slotKey, rig);
				m_ConstructorScoutMenuRig = 0;
				m_ConstructorScoutMenuSlot = 0;
				m_ConstructorScoutMenuAge = 0;
			}
		}
	}
	const Handle rig=m_ConstructorScoutPending;
	m_ConstructorScoutPending=0;
	if(rig && IsAround(rig) && IsAlive2(rig) && GetTeamNum(rig)==GetLocalPlayerTeamNumber()) {
		const int command=GetCurrentCommand(rig);
		if(command!=CMD_RECYCLE && command!=CMD_DEPLOY && command!=CMD_UNDEPLOY) {
			Dropoff(rig,m_ConstructorScoutSite,kPLAYER_PRIORITY);
			VrvLog("Constructor: native Dropoff for rig %d at %.1f %.1f %.1f (command before %d, after %d)",
				rig,m_ConstructorScoutSite.x,m_ConstructorScoutSite.y,m_ConstructorScoutSite.z,command,GetCurrentCommand(rig));
		}
	}
	if(!m_ConstructorScoutFallbackRig) return;
	const Handle fbRig = m_ConstructorScoutFallbackRig;
	const int team = GetLocalPlayerTeamNumber();
	if(!IsAround(fbRig) || !IsAlive2(fbRig) || GetTeamNum(fbRig) != team || IsPlayer(fbRig)) {
		m_ConstructorScoutFallbackRig = 0;
		m_ConstructorScoutFallbackDoneTurn = 0;
		return;
	}
	const int cmd = GetCurrentCommand(fbRig);
	if(m_ConstructorScoutFallbackDoneTurn == 0) {
		if(cmd != CMD_GO && cmd != CMD_NONE && cmd != CMD_STOP) {
			m_ConstructorScoutFallbackRig = 0;
			return;
		}
		const Vector rp = GetPosition(fbRig);
		const float dx = rp.x - m_ConstructorScoutSite.x, dz = rp.z - m_ConstructorScoutSite.z;
		if((dx * dx + dz * dz) <= 24.0f * 24.0f || cmd == CMD_NONE) {
			Stop(fbRig, kPLAYER_PRIORITY);
			const int tps = m_LastTPS > 0 ? m_LastTPS : 20;
			float buildSec = 0.0f;
			if(const CachedODFInfo *scoutInfo = GetCachedODFInfo(m_ConstructorScoutFallbackOdf); scoutInfo && scoutInfo->exists && scoutInfo->buildTime > 0.0f)
				buildSec = scoutInfo->buildTime;
			else
				buildSec = (strstr(m_ConstructorScoutFallbackOdf, "vsr") || strstr(m_ConstructorScoutFallbackOdf, "vrvscoutv")) ? 10.0f : 15.0f;
			m_ConstructorScoutFallbackDoneTurn = m_TurnCounter + (std::max)(1, static_cast<int>(std::lround(buildSec * tps)));
		}
		return;
	}
	if(cmd != CMD_NONE && cmd != CMD_STOP) {
		m_ConstructorScoutFallbackRig = 0;
		m_ConstructorScoutFallbackDoneTurn = 0;
		return;
	}
	if(m_TurnCounter < m_ConstructorScoutFallbackDoneTurn) return;
	m_ConstructorScoutFallbackRig = 0;
	m_ConstructorScoutFallbackDoneTurn = 0;
	if(GetScrap(team) < 20) {
		ShowVrvMessage("Build Empty Scout needs 20 scrap.");
		return;
	}
	AddScrap(team, -20);
	Vector spawnPos = m_ConstructorScoutSite;
	spawnPos.y = TerrainFindFloor(spawnPos.x, spawnPos.z) + vrv::constructorscout::kBuildClearance;
	const Handle built = BuildObject(m_ConstructorScoutFallbackOdf, team, spawnPos);
	if(built && IsAround(built)) {
		RemovePilotAI(built);
		m_ConstructorScoutDeliveries.push_back(built);
		VrvLog("Constructor: built empty scout %s (%d) for rig %d (-20 scrap)",
			m_ConstructorScoutFallbackOdf, built, fbRig);
	} else {
		AddScrap(team, 20);
		VrvLog("Constructor: failed to spawn empty scout %s for rig %d; refunded 20 scrap",
			m_ConstructorScoutFallbackOdf, fbRig);
	}
}

static std::vector<Handle> CaptureTacticalSelection(int Team, bool AllowTurrets)
{
	// A nav beacon or a building that shares the selection is not part of the
	// cohort; it used to refuse the whole press (T-711). A genuine mix of
	// orderable roles still refuses the order as one cohort.
	std::vector<Handle> orderable;
	for(Handle h:CaptureLocalSelection(Team))
	{
		if(PanelRole(h)==0) continue;
		char cls[64]="";GetObjInfo(h,Get_GOClass,cls);
		if(!IsFighterClass(cls) && !(AllowTurrets && IsTurretCraft(h))) return {};
		orderable.push_back(h);
	}
	return orderable;
}

// A producer and its drop-off can both be selected by the native menu.
static Handle SelectedAutoBuildProducer(const std::vector<Handle>& selection, int& kind)
{
	kind = 0;
	Handle producer = 0;
	for(Handle h : selection)
	{
		char cls[64] = "";
		GetObjInfo(h, Get_GOClass, cls);
		const int candidate = IsClass(cls,"CLASS_RECYCLER") ? 1 : IsClass(cls,"CLASS_FACTORY") ? 2 : 0;
		if(!candidate)
		{
			if(PanelRole(h)) return 0;
			continue;
		}
		if(producer) return 0;
		producer = h;
		kind = candidate;
	}
	return producer;
}

static bool IncompatibleHuntSelection(int Team)
{
	unsigned roles=0;
	for(Handle h:CaptureLocalSelection(Team))
	{
		const int role=PanelRole(h);
		// An object VRV never orders (a nav beacon, a building) does not make
		// the selection incompatible with Hunt (T-711).
		if(role) roles|=HuntRoleBit(role);
	}
	return (roles&(roles-1))!=0;
}

int UnitOrders::StartHuntOrder(int Team, const std::vector<Handle> &Units, int Mode, int TPS, int RepairPercent)
{
	if(Team <= 0 || Team >= MAX_TEAMS || Units.empty() || Mode < HuntTactics::CHAOS || Mode > HuntTactics::DESTROY ||
		TPS <= 0 || RepairPercent < kREPAIR_PERCENT_MIN || RepairPercent > kREPAIR_PERCENT_MAX)
		return 0;
	// Validate the entire snapshot before HuntTactics cancels an existing job.
	// Preserve the caller's canonical order; local handle values are not IDs.
	std::set<Handle> unique;
	for(Handle h : Units)
	{
		if(!h || !IsAround(h) || !IsAlive2(h) || IsPlayer(h) || GetTeamNum(h) != Team || !unique.insert(h).second)
			return 0;
		char cls[64] = "";
		GetObjInfo(h, Get_GOClass, cls);
		if(!IsFighterClass(cls)) return 0;
	}
	for(Handle h : Units) m_Waypoints.RemoveUnit(h);
	const int effectiveRepair = vrv::hostpolicy::SessionEffective(vrv::hostpolicy::AutoRepair) ? RepairPercent : 0;
	return m_Hunt.Start(Team, Units, Mode, m_TurnCounter, TPS, m_Defense, effectiveRepair, &m_Heal);
}

int UnitOrders::StartDefendOrder(int Team, const std::vector<Handle> &Units, int Deepness)
{
    // Audit X: every turret in this one order shares the batch's exact terrain
    // results; the batch ends before the next frame can change the map.
    DefensePlanScope planScope;
    m_DefendSelectionAccepted=false;
    if(Deepness<10 || Deepness>100 || Team<=0 || Team>=MAX_TEAMS || !IsHumanTeam(Team)) return 0;
    // A beacon/building can share a native squad selection; a casualty can
    // disappear between capture and application. Neither cancels the survivors.
    std::vector<Handle> combat;std::set<Handle> seen;
    for(Handle h:Units) {
        if(!h || !IsAround(h) || !IsAlive2(h)) continue;
        if(GetTeamNum(h)!=Team || IsPlayer(h) || !seen.insert(h).second) return 0;
        if(PanelRole(h)==0) continue;
        char cls[64]="";GetObjInfo(h,Get_GOClass,cls);
        if(!IsFighterClass(cls) && !IsTurretCraft(h)) return 0;
        combat.push_back(h);
    }
    if(!m_Defense.PrepareOrder(Team,combat,true)) {
        VrvLog("Defend: team %d refuses selection (%d captured, %d live combat units, depth %d)",Team,(int)Units.size(),(int)combat.size(),Deepness);
        return 0;
    }
    m_DefendSelectionAccepted=true;
    if(vrv::orders::teamRules[Team].ready) vrv::orders::teamRules[Team].values[17]=Deepness;
    int started=0;
    for(Handle h:combat) {
        // T-1034 (SRC-905): a turret craft that finds no VRV post still takes
        // the engine's own Defend instead of reporting that it has nothing to
        // defend and keeping its old orders.
        const bool took=IsTurretCraft(h)?(m_Defense.StartBaseTurret(h,Deepness)||m_Defense.HoldTurretDefend(h)):m_Defense.StartDefend(h);
        if(took) {
            m_Waypoints.RemoveUnit(h);m_Hunt.Cancel(h);++started;
        } else {
            Vector pos;GetPosition(h,pos);char cls[64]="";GetObjInfo(h,Get_GOClass,cls);
            VrvLog("Defend: suitable unit %d %s at (%.0f,%.0f,%.0f), depth %d: no base post accepted; previous orders retained",h,cls,pos.x,pos.y,pos.z,Deepness);
        }
    }
    return started;
}

int UnitOrders::StartSecureOrder(int Team, const std::vector<Handle> &Units, int Mode, int TurretShare)
{
	DefensePlanScope planScope;
	if(Mode < UnitDefense::SECURE_SIDE || Mode > UnitDefense::SECURE_AGGRESSIVE ||
		TurretShare < kTURRET_SECURE_SHARE_MIN || TurretShare > kTURRET_SECURE_SHARE_MAX) return 0;
	std::vector<Handle> combat, turrets;
	combat.reserve(Units.size()); turrets.reserve(Units.size());
	if(!m_Defense.PrepareOrder(Team, Units, true)) return 0;
	if(vrv::orders::teamRules[Team].ready) {
		vrv::orders::teamRules[Team].values[8]=TurretShare;
		vrv::orders::teamRules[Team].values[15]=Mode;
	}
	for(Handle h : Units)
	{
		if(IsTurretCraft(h)) turrets.push_back(h);
		else combat.push_back(h);
	}
	m_Defense.SetSecureMode(Team, Mode);
	for(Handle h : Units) m_Waypoints.RemoveUnit(h);
	for(Handle h : combat) m_Hunt.Cancel(h);
	int previousShare = m_Defense.GetTurretSecureShare();
	if(previousShare < kTURRET_SECURE_SHARE_MIN || previousShare > kTURRET_SECURE_SHARE_MAX)
		previousShare = kTURRET_SECURE_SHARE_DEFAULT;
	m_Defense.SetTurretSecureShare(TurretShare);
	m_Defense.SetDefendDepth(vrv::orders::TeamValue(Team,17,m_DefendDeepness));
	int accepted = 0;
	if(!turrets.empty()) accepted += m_Defense.StartSecureTurrets(Team, turrets.data(), (int)turrets.size(), m_Pool, m_NumPools);
	if(!combat.empty()) accepted += m_Defense.StartSecureUnits(Team, combat.data(), (int)combat.size(), m_Pool, m_NumPools);
	m_Defense.SetTurretSecureShare(previousShare);
	return accepted;
}

void UnitOrders::HuntSelected(int TPS)
{
	FlushOptions(); // Include a mode selected while the Esc menu paused polling.
	const int team = GetLocalPlayerTeamNumber();
	const std::vector<Handle> selected = CaptureTacticalSelection(team, false);
	if(selected.empty()) { if(CaptureLocalSelection(team).empty()) IFace_ConsoleCmd("control.command.item6.trigger"); return; }
	VrvOrders::Command command = { VrvOrders::Hunt,team,m_HuntMode,m_Tail.settings.RepairPercent,0,0,selected };
	const int accepted = ApplyTacticalOrder(command,TPS);
	if(accepted != (int)selected.size()) VrvLog("Hunt: refused selection of %d craft", (int)selected.size());
	IFace_ConsoleCmd("control.command.cancel");
}

// Native Hunt (including new-unit automation and older saves) also uses
// the dynamic controller. The engine's own command stream carries CMD_HUNT to
// every peer, so the simulation world adopts it in network games too; each
// cohort's seats come from synchronized craft state, never from the order a
// list happened to be built in. Local selection and settings stay outside MPI.
void UnitOrders::AdoptHunts(int TPS)
{
	if(!vrv::hostpolicy::SessionEffective(vrv::hostpolicy::TacticalOrders)) return;
	static std::vector<Handle> handles;
	if(!vrv::worldindex::CopyHandles(handles, [](size_t &c, Handle *p) { return GetAllGameObjectHandles(c, p); })) return;
	const size_t count = handles.size();
	bool human[MAX_TEAMS]{};
	bool anyHuman = false;
	for(int team = 1; team < MAX_TEAMS; ++team)
		if(IsHumanTeam(team)) { human[team] = true; anyHuman = true; }
	if(!anyHuman) return;
	std::vector<Handle> pending[MAX_TEAMS];
	for(size_t i = 0; i < count; ++i)
	{
		const Handle h = handles[i];
		const int team = GetTeamNum(h);
		if(team <= 0 || team >= MAX_TEAMS || !human[team]) continue;
		if(GetCurrentCommand(h) != CMD_HUNT || m_Hunt.HasJob(h) || m_Defense.HasJob(h)) continue;
		char cls[64] = ""; GetObjInfo(h, Get_GOClass, cls);
		if(IsFighterClass(cls)) pending[team].push_back(h);
	}
	for(int team = 1; team < MAX_TEAMS; ++team)
	{
		if(pending[team].empty()) continue;
		if(vrv::motion::trace.Enabled()) vrv::motion::trace.Request(vrv::motion::RequestStage::NativeAdopt,GetCurWorld(),m_TurnCounter,
			team,6,static_cast<int>(pending[team].size()),m_HuntMode,pending[team][0]);
		m_Hunt.Start(team, pending[team], vrv::orders::TeamValue(team,16,m_HuntMode), m_TurnCounter, TPS, m_Defense,
			vrv::hostpolicy::SessionEffective(vrv::hostpolicy::AutoRepair) ? vrv::orders::TeamValue(team,1,m_Tail.settings.RepairPercent) : 0, &m_Heal);
	}
}

// Key 7: selected combat craft start Defend (protecting
// scavengers, extractors, and base).
void UnitOrders::DefendSelected(int TPS)
{
	FlushOptions();
	const int team = GetLocalPlayerTeamNumber();
	const std::vector<Handle> selected = CaptureTacticalSelection(team, true);
	if(selected.empty())
	{
		if(CaptureLocalSelection(team).empty()) IFace_ConsoleCmd("control.command.item7.trigger");
		return;
	}
	VrvOrders::Command command = { VrvOrders::Defend,team,m_DefendDeepness,0,0,0,selected };
	const int started = ApplyTacticalOrder(command,TPS);
	VrvLog("Defend: key 7, %d selected, %d started", (int)selected.size(), started);
	IFace_ConsoleCmd("control.command.cancel");
}

// key 8: the local player's selected combat craft and turrets start
// Secure Pools: distributing across empty edge scrap pools and enemy
// extractors, routing around the map center.
void UnitOrders::SecureSelected(int TPS)
{
	FlushOptions();
	const int team = GetLocalPlayerTeamNumber();
	const std::vector<Handle> selected = CaptureTacticalSelection(team, true);
	if(selected.empty())
	{
		if(CaptureLocalSelection(team).empty()) IFace_ConsoleCmd("control.command.item8.trigger");
		return;
	}
	VrvOrders::Command command = { VrvOrders::Secure,team,m_SecureMode,0,m_TurretSecureShare,0,selected };
	const int started = ApplyTacticalOrder(command,TPS);
	VrvLog("Secure Pools: key 8, %d selected, %d accepted", (int)selected.size(), started);
	IFace_ConsoleCmd("control.command.cancel");
}

// Local games: the command panel's lines for the selected unit, once per
// unit type and layout. The panel shows the engine's commands in the
// engine's order; this records which number each one got.
void UnitOrders::LogPanel(void)
{
	if(m_PanelLogged >= kPANEL_LOG_MAX)
		return;
	char lines[512];
	lines[0] = '\0';
	bool any = false;
	for(int n = 1; n <= kPANEL_LINES; ++n)
	{
		const int key = (n == 10) ? 0 : n;
		char name[48];
		char text[48] = "";
		sprintf_s(name, "control.command.item%d.text", key);
		IFace_GetString(name, text, sizeof(text));
		if(text[0] == '\0')
			continue;
		any = true;
		char part[64];
		sprintf_s(part, "%s%d %s", (lines[0] != '\0') ? " | " : "", key, text);
		// Ten long captions would overrun the line, and strcat_s ends the game.
		if(strlen(lines) + strlen(part) < sizeof(lines))
			strcat_s(lines, part);
	}
	if(!any || (strcmp(lines, m_PanelSeen) == 0))
		return;
	strcpy_s(m_PanelSeen, lines);

	// Which unit it is: the first selected one of the local team.
	static std::vector<Handle> handles;
	size_t count = 0;
	GetAllGameObjectHandles(count, NULL);
	handles.resize(count + 1);
	if((count == 0) || !GetAllGameObjectHandles(count, &handles[0]))
		count = 0;
	const int team = GetLocalPlayerTeamNumber();
	char cfg[64] = "?";
	for(size_t i = 0; i < count; ++i)
	{
		const Handle h = handles[i];
		if((GetTeamNum(h) == team) && IsSelected(h) && GetObjInfo(h, Get_CFG, cfg))
			break;
	}
	++m_PanelLogged;
	VrvLog("Panel %s: %s", cfg, lines);
}

// Root controls stay independent of the engine, which recursively activates
// CommandPanel's children when changing selection. Native item text alone is
// insufficient: the engine retains captions for rows it has hidden.
// A sole host has no remote input to synchronize. Settings, hardware modifiers
// and build automation retain their separate offline-only boundary.
struct SoloTacticalCommand
{
	int key, team, mode, repair, share, role;
	std::vector<int> sequences;
	std::uint64_t diagnosticRequest=0; // Local trace correlation only; never saved or used to decide an order.
	std::uint64_t panelEpoch=0; // Local UI lifetime only; never a simulation decision.
	int inputBit=-1; // Local key bit override (e.g. KEY0 for Hadean AutoPod); -1 uses KeyBit(key).
};

static std::vector<SoloTacticalCommand> &SoloTacticalQueue(void)
{
	static std::vector<SoloTacticalCommand> commands;
	return commands;
}

// Prepared outside native dispatch. While a digit is queued this immutable
// snapshot survives the engine changing its member selection or menu page.
static std::vector<SoloTacticalCommand> &PublishedTacticalCommands(void)
{
	static std::vector<SoloTacticalCommand> commands;
	return commands;
}

// UI worlds do not own the simulation's pod switch. Publish its actual state
// once world zero has applied the requests; this cache never drives gameplay.
static int &PublishedPodTeam(void)
{
	static int team = -1;
	return team;
}
static bool &PublishedPodReady(void)
{
	static bool ready = false;
	return ready;
}

static SoloTacticalCommand CapturePanelCommand(int Key, int Team, int Mode, int Repair, int Share, int Role, bool Menu)
{
	SoloTacticalCommand command = { Key, Team, Mode, Repair, Share, Role, {} };
	command.panelEpoch=vrv::input::PanelEpoch();
	if(Menu && Key >= 6 && Key <= 8 && Role != 16)
	{
		const int mode=IFace_GetInteger(Key==8?kOPT_SECURE_MODE_VAR:Key==7?kOPT_DEFEND_DEPTH_VAR:kOPT_HUNT_MODE_VAR);
		if(Key==7 ? (mode>=10 && mode<=100) : (mode>=0 && mode<=(Key==6?HuntTactics::DESTROY:UnitDefense::SECURE_AGGRESSIVE))) command.mode=mode;
		const int repair=IFace_GetInteger(kOPT_REPAIR_VAR), share=IFace_GetInteger(Key==6?kOPT_TURRET_DEFEND_SHARE_VAR:kOPT_TURRET_SECURE_SHARE_VAR);
		if(repair>=kREPAIR_PERCENT_MIN && repair<=kREPAIR_PERCENT_MAX) command.repair=repair;
		if(share>=10 && share<=100) command.share=share;
	}
	// Base medics (8 on a service truck, T-1091) take the trucks themselves.
	auto selected = (Key == 8 && Role != 16) ? CaptureTacticalSelection(Team, true) : CaptureLocalSelection(Team);
	if(Key == 0)
	{
		int kind = 0;
		const Handle producer = SelectedAutoBuildProducer(selected, kind);
		if(!producer || kind != Mode) return command;
		selected.assign(1, producer);
	}
	// Carry sequence identities between visual and simulation worlds; a bad
	// identity invalidates the whole selection rather than silently filtering it.
	for(Handle h:selected)
	{
		const int sequence=h & 0xFFFFF;
		if(!sequence || GetHandle(sequence)!=h) { command.sequences.clear(); break; }
		command.sequences.push_back(sequence);
	}
	return command;
}

// The SDK returns zero when the reticle has no selectable unit. Collect
// only in the local input callback; never query the reticle in simulation.
void UnitOrders::FollowAimed(int /*TPS*/)
{
	m_NativeFollowFrames=0;
	if(!m_ReactiveGoto) return;
	const Handle h = GetLocalUserSelectHandle();
	const int team = GetLocalPlayerTeamNumber();
	if(!h || !IsAround(h) || !IsAlive2(h) || IsPlayer(h) || GetTeamNum(h)!=team || !IsCraftButNotPerson(h)) return;
	if(IsNetworkOn() && !CanUseTacticalInput())
	{
		// Multiplayer already transports native selection and Follow Me.
		// Select through that path, then wait for its actual panel/selection
		// acknowledgement; never inject a local handle into lockstep.
		const int sequence=h & 0xFFFFF;
		if(!sequence || GetHandle(sequence)!=h) return;
		m_NativeFollowSequence=sequence; m_NativeFollowFrames=12;
		IFace_ConsoleCmd("control.command.cancel");
		IFace_ConsoleCmd("control.command.action.trigger");
		return;
	}
	{
		const int sequence = h & 0xFFFFF;
		if(!sequence || GetHandle(sequence)!=h || SoloTacticalQueue().size()>=64) return;
		SoloTacticalQueue().push_back({1,team,0,0,0,0,{sequence}});
	}
}

void UnitOrders::PollNativeFollow(void)
{
	if(m_NativeFollowFrames<=0) return;
	--m_NativeFollowFrames;
	const int team=GetLocalPlayerTeamNumber();
	const Handle h=GetHandle(m_NativeFollowSequence);
	if(!IsAround(h) || !IsAlive2(h) || GetTeamNum(h)!=team || IsPlayer(h)) { m_NativeFollowFrames=0; return; }
	const auto selection=CaptureLocalSelection(team);
	if(selection.size()!=1 || selection[0]!=h) return;
	char row[80]=""; IFace_GetString("control.command.item1.text",row,sizeof(row));
	if(!IFace_IsVisible("|CommandPanel.Command1") || _stricmp(row,"Follow Me")!=0) return;
	m_NativeFollowFrames=0;
	IFace_ConsoleCmd("control.command.item1.trigger");
	VrvLog("Follow me: native MPI input, team %d unit sequence %d",team,m_NativeFollowSequence);
}

int UnitOrders::StartFollowOrder(int Team, const std::vector<Handle> &Units)
{
	if(Team<=0 || Team>=MAX_TEAMS || Units.size()!=1) return 0;
	const Handle h=Units[0], player=GetPlayerHandle(Team);
	if(!player || !IsAround(player) || !IsAlive2(player) || !IsAround(h) || !IsAlive2(h) ||
		IsPlayer(h) || GetTeamNum(h)!=Team || !IsCraftButNotPerson(h)) return 0;
	m_Waypoints.RemoveUnit(h);
	m_Hunt.Cancel(h);
	m_Defense.Cancel(h);
	Follow(h,player,kPLAYER_PRIORITY);
	VrvLog("Follow me: team %d unit %d -> player %d",Team,h,player);
	return 1;
}

// Key 9 in MPI is processed by the UI world, whose UnitOrders instance does
// not own the simulation's m_Tail. Static storage is shared by every world
// instance in this DLL, like SoloTacticalQueue; world 0 consumes the request.
static bool &PodToggleRequest(void)
{
	static bool request = false;
	return request;
}
static int &AutoBuildToggleRequest(void)
{
	static int request=0;
	return request;
}
// A row press is handled inside the panel's own dispatch, where a cancel is
// dropped and the command menu stays open behind the order. The press also
// asks for a close, and world zero issues it on the next turn from Execute.
static bool &MenuCloseRequest(void)
{
	static bool request=false;
	return request;
}

static std::uint64_t &MenuCloseEpoch(void)
{
	static std::uint64_t epoch=0;
	return epoch;
}

static void CloseTacticalMenu(std::uint64_t ExpectedEpoch)
{
	if(vrv::gameprefs::LiveValue("command.keepopen")>0.5f) return;
	if(ExpectedEpoch!=vrv::input::PanelEpoch()) return;
	IFace_ConsoleCmd("control.command.cancel");
	MenuCloseRequest()=true;
	// The native cancel itself retires the rows. A later context change must
	// invalidate this retry instead of closing the newly opened member list.
	MenuCloseEpoch()=vrv::input::PanelEpoch();
}

// AutoDeploy waits two turns (T-488). On the turn of the press the engine
// still settles the panel's own order for the selected recycler: a deploy
// given then was gone at once (its command 0 on every later turn, seen in
// play), one given two turns later held (command 10, CMD_DEPLOY). Not saved:
// a game saved inside those two turns loses the press.
struct PendingDeploy { int team; std::vector<Handle> units; int turn; };
static std::vector<PendingDeploy> &PendingDeploys() { static std::vector<PendingDeploy> pending; return pending; }

static void FlushTacticalMenuClose(void)
{
	if(vrv::gameprefs::LiveValue("command.keepopen")>0.5f) {MenuCloseRequest()=false;return;}
	if(!MenuCloseRequest()) return;
	MenuCloseRequest()=false;
	if(MenuCloseEpoch()==vrv::input::PanelEpoch()) IFace_ConsoleCmd("control.command.cancel");
}

void UnitOrders::ClearTacticalInput(bool InterfaceReady)
{
	vrv::orders::localInput={};
	vrv::orders::localInput.ctrlDown=(JetKeyState(0x11)&0x8000)!=0;
	SoloTacticalQueue().clear();
	PendingDeploys().clear();
	PublishedTacticalCommands().clear();
	PublishedPodReady()=false;
	vrv::input::TakeQueuedKeys();
	vrv::input::NativeSeenKeys()=0;
	// A key already held across load/end is not a new press in the next UI.
	for(int key=6;key<=8;++key) if(JetKeyState(0x30+key)&0x8000)
		vrv::input::NativeSeenKeys() |= vrv::input::KeyBit(key);
	vrv::input::NativeContextChanged();
	MenuCloseRequest()=false;
	PodToggleRequest() = false;
	AutoBuildToggleRequest()=0;
	if(InterfaceReady)
	{
		IFace_SetInteger(kHUNT_VAR,0);
		IFace_SetInteger(kDEFEND_VAR,0);
		IFace_SetInteger(kSECURE_VAR,0);
		IFace_SetInteger(kFORCE_GOTO_VAR,0);
	}
}

bool UnitOrders::ToggleImmediateBuild(void)
{
	if(!m_ReactiveGoto || !vrv::hostpolicy::SessionEffective(vrv::hostpolicy::AutoBuild) ||
		!CanUseTacticalInput() || !m_HealVars ||
		m_AutoBuildPanelKind<1 || m_AutoBuildPanelKind>2) return false;
	if(vrv::input::QueuedKeys() & vrv::input::KEY0) return true; // Same native press already captured.
	const int kind=m_AutoBuildPanelKind;
	if(IsNetworkOn()) AutoBuildToggleRequest()^=1<<(kind-1);
	else m_ImmediateBuild[kind-1]=m_ImmediateBuild[kind-1]?0:1;
	const char* var=kind==1?"vrv.orders.immediaterecycler":"vrv.orders.immediatefactory";
	const int next=IFace_GetInteger(var)==1?0:1;
	IFace_SetInteger(var,next);
	IFace_ConsoleCmd("control.command.cancel");
	return true;
}

// Collect only from local UI events/visual callbacks. Local group toggles and
// selection flags never enter the simulation application path.
bool UnitOrders::NativeCommandKey(int Key)
{
	if((Key!=0 && Key!=4 && (Key<5 || Key>9)) || !CanUseTacticalInput()) return false;
	UpdateCommandPanel();
	if(Key==6 && m_ConstructorScoutOffer) return vrv::input::QueueKey(6);
	if(Key==8 && m_PickupOffer) return vrv::input::QueueKey(8);
	if(Key==7 && m_RepairOffer) return vrv::input::QueueKey(7);
	if(!m_ReactiveGoto) return false;
	if(Key==4) return (m_PanelMode & 128) && vrv::input::QueueKey(4);
	if(Key==5) return false; // T-1091: the medic rows moved to 6, 7 and 8
	if(Key==0) {
		if(m_AutoPodUseKey0 && (m_PanelMode & 4)) {
			if(vrv::input::QueuedKeys() & vrv::input::KEY0) return true;
			if(IsNetworkOn()) PodToggleRequest()=true;
			else ToggleAutoPods();
			return true;
		}
		return !m_AutoBuildUseKeyF && ToggleImmediateBuild();
	}
	if(Key==9 && m_AutoPodUseKey0) return false;
	// Ordinary unit/build/nav menus must reach the original native handler.
	const int mask=Key==6?121:Key==7?17:Key==8?18:4;
	if(!(m_PanelMode & mask)) return false;
	if(Key==9)
	{
		if(vrv::input::QueuedKeys() & vrv::input::KEY9) return true;
		if(IsNetworkOn()) PodToggleRequest()=true;
		else ToggleAutoPods();
	}
	else
	{
		const char* flags[]={kHUNT_VAR,kDEFEND_VAR,kSECURE_VAR};
		IFace_SetInteger(flags[Key-6],1);
		PollTacticalInput(true);
	}
	return true;
}

// Capture modifiers only at the local UI boundary. The native history supplies
// sender/team and the selected sequence identities; simulation never reads keys.
void UnitOrders::PollForcedGoto()
{
	if(!IsNetworkOn() || !m_ReactiveGoto || !CanUseTacticalInput()) return;
	const bool down=(JetKeyState(0x11)&0x8000)!=0;
	const bool edge=down && !vrv::orders::localInput.ctrlDown;
	vrv::orders::localInput.ctrlDown=down;
	const bool explicitForce=IFace_GetInteger(kFORCE_GOTO_VAR)!=0;
	if(explicitForce && (JetKeyState(0x10)&0x8000)!=0 && !vrv::satrts::IsSatelliteActive()) return;
	IFace_SetInteger(kFORCE_GOTO_VAR,0);
	if((!edge && !explicitForce) || !GameWindowForeground() || IFace_GetInteger("options.entered")) return;
	std::vector<int> words={5,explicitForce?0:1,0};
	for(Handle h:CaptureLocalSelection(GetLocalPlayerTeamNumber())) {
		const int sequence=h&0xfffff;
		if(!sequence || GetHandle(sequence)!=h) return;
		words.push_back(sequence);
	}
	words[2]=static_cast<int>(words.size())-3;
	if(words[2] && !vrv::orders::stream.Queue(words)) ShowVrvMessage("VRV command queue is full; retry the order.");
}

void UnitOrders::PollTacticalInput(bool UiEvent)
{
	if(UiEvent || GetCurWorld()!=0) PollNativeFollow();
	if((GetCurWorld() == 0 && !UiEvent) || !m_ReactiveGoto) return;
	if(IsNetworkOn() && vrv::orders::engineStream.Active()) PollNetworkOptions();
	PollForcedGoto();
	UnitRadio::ObserveSelection(CaptureLocalSelection(GetLocalPlayerTeamNumber()));
	UpdateCommandPanel();
	// Digits 6/7/8 reach the engine as mode_select entries, and the engine acts
	// only on a digit whose own row exists: hover craft have no seventh or
	// eighth command, so the Defend and Secure Pools rows VRV draws for them
	// never saw the key while a combat group (T-332) showed exactly those rows.
	// Windows' key state reads the press the engine dropped. Nothing is taken
	// from a native row, a production slot or a squad member: the row must be
	// VRV's own, the engine must have no row of that number, and an open menu,
	// another application or a joined game leaves the digits to the engine.
	{
		static unsigned int held = 0;
		const struct { int vk, key, mask; const char *row, *flag; } digits[] = {
			{ 0x36, 6, 121, "|CommandPanel.Command6", kHUNT_VAR },
			{ 0x37, 7, 17, "|CommandPanel.Command7", kDEFEND_VAR },
			{ 0x38, 8, 18, "|CommandPanel.Command8", kSECURE_VAR },
            { 0x39, 9, 4, "|CommandPanel.Command9", nullptr },
            { 0x30, 0, 0, "|CommandPanel.Command0", nullptr } };
		const bool take = GameWindowForeground() && IFace_GetInteger("options.entered") == 0;
		for(unsigned int i = 0; i < sizeof(digits) / sizeof(digits[0]); ++i)
		{
			const unsigned int bit = 1u << i;
			const int nativeBit=vrv::input::KeyBit(digits[i].key);
			if((JetKeyState(digits[i].vk) & 0x8000) == 0) {
				held &= ~bit;vrv::input::NativeSeenKeys() &= ~nativeBit;continue;
			}
			if(held & bit) continue;
			held |= bit;
			// Track edges even while another application/menu owns input. A held
			// key is not a fresh gameplay press when focus returns. Likewise the
			// native SELECT UNIT digit was already consumed before this timer.
			if(!take || (vrv::input::NativeSeenKeys() & nativeBit)) continue;
			if(digits[i].key==6 && m_ConstructorScoutOffer) {
				vrv::input::QueueKey(6);
				continue;
			}
			if(digits[i].key==8 && m_PickupOffer) {
				vrv::input::QueueKey(8);
				continue;
			}
			if(digits[i].key==7 && m_RepairOffer) {
				vrv::input::QueueKey(7);
				continue;
			}
			if(IFace_IsVisible(digits[i].row) || (digits[i].key==0 ? !vrv::input::RowListed(0) : ((m_PanelMode & digits[i].mask) == 0)) ||
				(digits[i].key==9 && m_AutoPodUseKey0)) continue;
			if(digits[i].key==6 && !(IFace_IsActive("VrvCommand6") || IFace_IsActive("VrvCommand6Turret") ||
				IFace_IsActive("VrvCommand6Medic") || IFace_IsActive("VrvCommand6Scavenger") || IFace_IsActive("VrvCommand6Apc"))) continue;
			VrvLog("Panel digit %d: Windows key, panel mode %d", digits[i].key, m_PanelMode);
			// The observer already holds the pre-dispatch squad. Re-capturing now
			// would replace it with the member the native handler just selected.
			if(vrv::input::QueuedKeys() & vrv::input::KeyBit(digits[i].key)) continue;
			if(digits[i].flag) IFace_SetInteger(digits[i].flag,1);
            else vrv::input::QueueKey(digits[i].key);
		}
	}
	const char *flags[] = { kHUNT_VAR, kDEFEND_VAR, kSECURE_VAR };
	for(int i = 0; i < 3; ++i)
	{
		if(!IFace_GetInteger(flags[i])) continue;
		IFace_SetInteger(flags[i], 0);
		const int key = 6 + i;
		if(vrv::input::QueuedKeys() & vrv::input::KeyBit(key)) continue;
		if(key == 6 && IncompatibleHuntSelection(GetLocalPlayerTeamNumber()))
		{
			char row[80]=""; IFace_GetString("control.command.item2.text",row,sizeof(row));
			if(IFace_IsVisible("|CommandPanel.Command2") && _stricmp(row,"Go To Nav")==0) continue;
		}
		const int mask = key == 6 ? 121 : key == 7 ? 17 : 18;
		if(!CanUseTacticalInput() || !(m_PanelMode & mask))
		{
			char row[80]="";IFace_GetString("control.command.item2.text",row,sizeof(row));
			if(_stricmp(row,"Go To Nav")==0 && IFace_IsVisible("|CommandPanel.Command2") &&
				IncompatibleHuntSelection(GetLocalPlayerTeamNumber()))
			{
				VrvLog("MPI input: rejected key %d, incompatible selection",key);
				continue;
			}
			char command[64]; sprintf_s(command,"control.command.item%d.trigger",key);
			IFace_ConsoleCmd(command);
			continue;
		}
		const bool medicOrder = (m_PanelMode & 16) != 0;
		const int orderMode = medicOrder ? (1 + (key == 6 ? HealAll::MODE_MEDICS : key == 7 ? HealAll::MODE_DEFEND : HealAll::MODE_BASE)) :
			(key == 8 ? m_SecureMode : key == 7 ? m_DefendDeepness : m_HuntMode);
		const int orderRole = (key == 6 || medicOrder) ? (m_PanelMode & 120) : 0;
		SoloTacticalCommand command = CapturePanelCommand(key, GetLocalPlayerTeamNumber(),
			orderMode, m_Tail.settings.RepairPercent,
			key == 6 ? m_TurretDefendShare : m_TurretSecureShare, orderRole, m_HealVars);
		if(command.sequences.empty() || SoloTacticalQueue().size() >= 64) continue;
		VrvLog("Tactical input: captured key %d, team %d, %d units, world %d, network %d",key,command.team,(int)command.sequences.size(),GetCurWorld(),IsNetworkOn()?1:0);
		if(vrv::motion::trace.Enabled()) command.diagnosticRequest=vrv::motion::trace.Request(vrv::motion::RequestStage::Captured,
			GetCurWorld(),m_TurnCounter,command.team,key,static_cast<int>(command.sequences.size()),command.mode,command.sequences[0]);
		const auto closeEpoch=command.panelEpoch;
		SoloTacticalQueue().push_back(std::move(command));
		vrv::input::PublishRows(0,false); // A later native copy of this press has no row to queue.
		const bool trace=DoesFileExist("vrv_input_trace.enable.txt");
		const bool visible=trace && IFace_IsVisible("|CommandPanel");
		CloseTacticalMenu(closeEpoch);
		if(trace) VrvLog("Tactical cancel world=%d panelBefore=%d panelAfter=%d",GetCurWorld(),
			visible?1:0,IFace_IsVisible("|CommandPanel")?1:0);
	}
}

void UnitOrders::IssueAutoDeploys()
{
	auto &pending = PendingDeploys();
	for(size_t i = 0; i < pending.size();)
	{
		if(m_TurnCounter < pending[i].turn) { ++i; continue; }
		const PendingDeploy d = pending[i];
		pending.erase(pending.begin() + i);
		const int ordered = vrv::recycler::Request(d.team, d.units);
		VrvLog("AutoDeploy: team %d, %d of %d recycler(s) ordered to deploy", d.team, ordered, static_cast<int>(d.units.size()));
		// The recycler answers as to its own Deploy ([CraftClass] user1Msg,
		// "Deploying underway"): an order from the mission plays no report.
		char cfg[64] = "", wav[64] = "";
		if(ordered > 0 && d.team == GetLocalPlayerTeamNumber() && GetObjInfo(d.units[0], Get_CFG, cfg) && cfg[0] &&
			GetODFStringInherited(cfg, "CraftClass", "user1Msg", wav, sizeof(wav)) && wav[0]) AudioMessage(wav);
	}
}
void UnitOrders::ApplyTacticalInput(int TPS)
{
	if(GetCurWorld() != 0) return;
	UpdateConstructorScouts();
	if(!CanUseTacticalInput()) { ClearTacticalInput(); return; }
	const bool network=IsNetworkOn() && vrv::orders::engineStream.Active();
	if(network) ApplyNetworkOrders(TPS);
	const int buildRequest=AutoBuildToggleRequest();AutoBuildToggleRequest()=0;
	const bool podRequest=PodToggleRequest();PodToggleRequest()=false;
	const int tactical=vrv::input::KEY0|vrv::input::KEY4|vrv::input::KEY5|vrv::input::KEY6|vrv::input::KEY7|vrv::input::KEY8|vrv::input::KEY9;
	const int queued=vrv::input::QueuedKeys() & tactical;
	vrv::input::QueuedKeys() &= ~tactical;
	if((queued & vrv::input::KEY6) && m_ConstructorScoutOffer) StartConstructorScout();
	if((queued & vrv::input::KEY8) && m_PickupOffer) RequestPickup(TPS);
	if((queued & vrv::input::KEY7) && m_RepairOffer) RequestRepair(TPS);
	for(const auto &command:PublishedTacticalCommands())
	{
		const bool requested=(command.key==0 && (buildRequest & (1<<(command.mode-1)))) || (command.key==9 && podRequest);
		const int bit = command.inputBit >= 0 ? command.inputBit : vrv::input::KeyBit(command.key);
		if((!(queued & bit) && !requested) || SoloTacticalQueue().size()>=64) continue;
		SoloTacticalQueue().push_back(command);
		CloseTacticalMenu(command.panelEpoch);
	}
	std::vector<SoloTacticalCommand> commands;
	commands.swap(SoloTacticalQueue());
	for(const auto &command : commands)
	{
		if(network) {
			std::vector<int> words={1,command.key,command.mode,command.repair,command.share,command.role,static_cast<int>(command.sequences.size())};
			words.insert(words.end(),command.sequences.begin(),command.sequences.end());
			if(!vrv::orders::stream.Queue(words)) ShowVrvMessage("VRV command queue is full; retry the order.");
			continue;
		}
		if(command.key==0 || command.key==9)
		{
			if(command.team<=0 || command.team>=MAX_TEAMS || command.team!=GetLocalPlayerTeamNumber() || command.sequences.size()!=1) continue;
			const Handle h=GetHandle(command.sequences[0]);
			if(!h || !IsAround(h) || !IsAlive2(h) || IsPlayer(h) || GetTeamNum(h)!=command.team) continue;
			char cls[64]="";GetObjInfo(h,Get_GOClass,cls);
			const int kind=IsClass(cls,"CLASS_RECYCLER")?1:IsClass(cls,"CLASS_FACTORY")?2:0;
			if(command.key==0 && kind && kind==command.mode) {
				m_ImmediateBuild[kind-1]=m_ImmediateBuild[kind-1]?0:1;
				VrvLog("AutoBuild: producer %d kind %d immediate %s",h,kind,m_ImmediateBuild[kind-1]?"on":"off");
			} else if(command.key==9 && kind==1) ToggleAutoPods();
			continue;
		}
		std::vector<Handle> units;
		units.reserve(command.sequences.size());
		for(int sequence : command.sequences) units.push_back(GetHandle(sequence));
		const auto action = command.key == 4 ? VrvOrders::AutoDeploy : command.key == 1 ? VrvOrders::Follow :
			(command.key == 5 || (command.key == 6 && command.role) || ((command.key == 7 || command.key == 8) && command.role == 16)) ? VrvOrders::Role :
			command.key == 6 ? VrvOrders::Hunt : command.key == 7 ? VrvOrders::Defend : VrvOrders::Secure;
		VrvOrders::Command acceptedCommand = { action,command.team,command.mode,command.repair,command.share,command.role,units };
		vrv::motion::RequestContext diagnosticContext(command.diagnosticRequest);
		if(vrv::motion::trace.Enabled()) vrv::motion::trace.Request(vrv::motion::RequestStage::ApplyBegin,GetCurWorld(),m_TurnCounter,
			command.team,command.key,static_cast<int>(command.sequences.size()),command.mode,command.sequences.empty()?0:command.sequences[0]);
		if(command.key==7 && command.role!=16)m_DefendSelectionAccepted=false;
		const int accepted = ApplyTacticalOrder(acceptedCommand,TPS);
		if(vrv::motion::trace.Enabled()) vrv::motion::trace.Request(vrv::motion::RequestStage::Applied,GetCurWorld(),m_TurnCounter,
			command.team,command.key,accepted,command.mode,command.sequences.empty()?0:command.sequences[0]);
		if(command.key==7 && command.role!=16 && accepted==0 && command.team==GetLocalPlayerTeamNumber())
			ShowVrvMessage(m_DefendSelectionAccepted ? "Defend: no reachable base post found; existing orders kept." :
				"Defend: select combat units or mobile turrets; existing orders kept.");
		VrvLog("Tactical input: applied key %d, team %d, %d selected, %d accepted, world %d, role %d",command.key,command.team,(int)command.sequences.size(),accepted,GetCurWorld(),command.role);
	}
	IssueAutoDeploys();
	const int localTeam=GetLocalPlayerTeamNumber();
	const bool validTeam=localTeam>0 && localTeam<MAX_TEAMS;
	PublishedPodTeam()=network && validTeam?m_NetworkAuto[localTeam].podTeam:m_Tail.podTeam;PublishedPodReady()=true;
	if(m_HealVars) {
		const int immediate0 = network && validTeam?m_NetworkAuto[localTeam].immediate[0]:m_ImmediateBuild[0];
		const int immediate1 = network && validTeam?m_NetworkAuto[localTeam].immediate[1]:m_ImmediateBuild[1];
		if(IFace_GetInteger("vrv.orders.immediaterecycler")!=immediate0)
			IFace_SetInteger("vrv.orders.immediaterecycler",immediate0);
		if(IFace_GetInteger("vrv.orders.immediatefactory")!=immediate1)
			IFace_SetInteger("vrv.orders.immediatefactory",immediate1);
	}
}

static bool NetworkSharedOption(int index)
{
	return vrv::orders::ScopeOf(index)==vrv::orders::OptionScope::Host;
}

void UnitOrders::PollNetworkOptions()
{
	if(!m_HealVars || !vrv::orders::rules.ready) return;
	const int rollTeam = GetLocalPlayerTeamNumber();
	if(rollTeam > 0 && rollTeam < MAX_TEAMS && vrv::orders::engineStream.Active() &&
		!IFace_GetInteger("options.entered"))
	{
		const auto values = MenuAirRollValues();
		const auto &applied = s_RollRules[rollTeam];
		const bool newTeam = rollTeam != s_OfferedRollTeam;
		if(newTeam && values == (applied == AirRollValues{} ? MenuAirRollValues(false) : applied))
		{
			s_OfferedRollTeam = rollTeam;
			s_OfferedRollRules = values;
		}
		else if(newTeam || values != s_OfferedRollRules)
		{
			std::vector<int> packet{kAIR_ROLL_PACKET};
			packet.insert(packet.end(), values.begin(), values.end());
			if(vrv::orders::stream.Queue(packet))
			{
				s_OfferedRollTeam = rollTeam;
				s_OfferedRollRules = values;
			}
		}
	}
	VrvPreferences::SecureNavUi(true);
	VrvPreferences::Changed(m_PreferencesSeen,0,VrvPreferences::ORDERS);
	VrvPreferences::Changed(m_PreferencesSeen,VrvPreferences::LOD,VrvPreferences::COUNT);
	const int team=GetLocalPlayerTeamNumber();
	if(team<=0 || team>=MAX_TEAMS) return;
	if(vrv::orders::localInput.team!=team) {vrv::orders::localInput={};vrv::orders::localInput.team=team;}
	if(vrv::orders::localInput.pendingRevision>0 &&
		vrv::orders::localInput.appliedRevision[team]==vrv::orders::localInput.pendingRevision) {
		vrv::orders::localInput.pending.fill(-1);vrv::orders::localInput.pendingRevision=0;
	}
	const auto& state=vrv::orders::teamViews[team];
	const bool commander=GetCommanderTeam(team)==team;
	const int revision=vrv::orders::nextMenuRevision==INT_MAX?1:vrv::orders::nextMenuRevision+1;
	std::vector<int> edits={6,revision,0};
	for(int index=0;index<VrvPreferences::COUNT;++index) {
		const bool build=index>=18 && index<=20;
		const auto scope=vrv::orders::ScopeOf(index);
		if(scope==vrv::orders::OptionScope::Personal || index==6) continue;
		const auto& option=VrvPreferences::options[index];
		const int published=build?(index==18?state.recycler:index==19?state.factory:state.priority):
			(!NetworkSharedOption(index)?vrv::orders::TeamValue(team,index,vrv::orders::rules.values[index]):vrv::orders::rules.values[index]);
		const int current=IFace_GetInteger(option.name);
		if(!vrv::orders::CanEdit(index,ImServer(),commander)) {
			if(vrv::orders::localInput.seen[index]>=0 && current!=vrv::orders::localInput.seen[index])
				ShowVrvMessage(scope==vrv::orders::OptionScope::Host ? "Shared rules are controlled by the host." : "Base production is controlled by your commander.");
			if(current!=published) IFace_SetInteger(option.name,published);
			vrv::orders::localInput.seen[index]=published;vrv::orders::localInput.pending[index]=-1;continue;
		}
		if(vrv::orders::localInput.seen[index]<0 || (current==vrv::orders::localInput.seen[index] && vrv::orders::localInput.pending[index]<0)) {
			// Native VarInteger notifies even on an equal-value write. ICButton
			// then reloads its bound value, erasing a radio's mouse-down state
			// before release. Idle 30 ms polls must leave that state untouched.
			if(current!=published) IFace_SetInteger(option.name,published);
			vrv::orders::localInput.seen[index]=published;
		} else if(current!=vrv::orders::localInput.seen[index] && current>=option.min && current<=option.max) {
			edits.push_back(index);edits.push_back(current);++edits[2];
		}
	}
	if(edits[2] && vrv::orders::stream.Queue(edits)) {
		vrv::orders::nextMenuRevision=revision;vrv::orders::localInput.pendingRevision=revision;
		for(size_t i=3;i<edits.size();i+=2) vrv::orders::localInput.seen[edits[i]]=vrv::orders::localInput.pending[edits[i]]=edits[i+1];
	}
	VrvPreferences::SecureNavUi(false);
	const int selected=IFace_IsVisible("|CommandPanel") || !CaptureLocalSelection(team).empty()?1:0;
	if(selected!=vrv::orders::localInput.selectionSeen && vrv::orders::stream.Queue({3,selected})) vrv::orders::localInput.selectionSeen=selected;
	ShowBuildNames();
}

void UnitOrders::ApplyNetworkOrders(int TPS)
{
	using namespace vrv::orders;
	if(!rules.ready) {VrvPreferences::Defaults(rules.values.data());rules.ready=1;}
	InitializeTeamRules();
	for(const auto& message:stream.Take()) {
		const auto& w=message.words;
		const int team=message.team;
		if(team<=0 || team>=MAX_TEAMS || w.empty()) continue;
		if(w[0] == vrv::formation::kNetTag) {
			ApplyFormationOrder(team, w, true);
			continue;
		}
		if(w[0] == kDRIVABLE_PICKUP_TAG) {
			if(w.size() != 2 || w[1] <= 0 || w[1] > 0xfffff) continue;
			const Handle craft = GetHandle(w[1]);
			if(craft && IsAround(craft) && GetTeamNum(craft) == team && !IsPlayer(craft)) ApplyPickup(team, craft, TPS);
			continue;
		}
		if(w[0] == kDRIVABLE_REPAIR_TAG) {
			if(w.size() != 3 || w[1] <= 0 || w[1] > 0xfffff || w[2] <= 0 || w[2] > 0xfffff) continue;
			const Handle rig = GetHandle(w[1]), target = GetHandle(w[2]);
			if(rig && target && IsAround(rig) && GetTeamNum(rig) == team && (!IsPlayer(rig) || GetPlayerHandle(team) == rig))
				ApplyRepair(team, rig, target, TPS);
			continue;
		}
		if(w[0] == kDRIVABLE_STRUCTURE_TAG) {
			if(w.size() != 4 || (w[1] != 1 && w[1] != 2) || w[2] <= 0 || w[2] > 0xfffff || w[3] <= 0 || w[3] > 0xfffff) continue;
			const Handle rig = GetHandle(w[2]), target = GetHandle(w[3]);
			if(rig && target && GetPlayerHandle(team) == rig) ApplyRigStructure(team, rig, target, w[1], TPS);
			continue;
		}
		if(w[0] == kDRIVABLE_RIG_BUILD_TAG) {
			if(w.size() != 3 || w[1] < 1 || w[1] > vrv::drivable::kITEMS || w[2] <= 0 || w[2] > 0xfffff) continue;
			const Handle rig = GetHandle(w[2]);
			if(rig && GetPlayerHandle(team) == rig) ApplyRigBuild(team, rig, w[1], TPS);
			continue;
		}
		if(w[0]==vrv::satrts::WaypointPlanner::kNetTag) {
			vrv::satrts::WaypointPlanner::NetPacket pkt{};
			if(vrv::satrts::WaypointPlanner::DecodeNetPacket(w.data(),w.size(),pkt))
				ApplyWaypointNetPacket(team,pkt);
			continue;
		}
		if(w[0]==5) {
			if(w.size()<4 || (w[1]!=0 && w[1]!=1) || w[2]<1 || w[2]>MAX_FIGHTERS || w.size()!=size_t(3+w[2])) continue;
			std::vector<int> fighters;std::set<int> seen;bool valid=true;
			for(size_t i=3;i<w.size();++i) {
				if(w[i]<=0 || w[i]>0xfffff || !seen.insert(w[i]).second) {valid=false;break;}
				const Handle h=GetHandle(w[i]);
				if(!IsAround(h) || !IsAlive2(h) || IsPlayer(h) || GetTeamNum(h)!=team) {valid=false;break;}
				for(int f=0;f<m_NumFighters;++f) if(m_Fighter[f]==h) {fighters.push_back(f);break;}
			}
			if(!valid) continue;
			for(int f:fighters) {
				int& until=w[1]?m_ForcedNavUntil[f]:m_ForcedGotoUntil[f];
				until=m_TurnCounter+4*TPS;
				if(GetCurrentCommand(m_Fighter[f])==CMD_GO && (!w[1] || GetCurrentWho(m_Fighter[f])!=0)) m_FighterForced[f]=1;
			}
			continue;
		}
		if(w[0]==3) {
			if(w.size()==2 && (w[1]==0 || w[1]==1)) m_NetworkAuto[team].selected=w[1];
			continue;
		}
		if(w[0]==2 || w[0]==6) {
			const size_t start=w[0]==6?3:2;
			if(w.size()<start || (w[0]==6 && w[1]<=0)) continue;
			const int count=w[start-1];
			if(count<1 || count>VrvPreferences::COUNT || w.size()!=start+2*count) continue;
			bool valid=true;
			std::set<int> seen;
			for(size_t i=start;i<w.size();i+=2) {
				const int index=w[i],value=w[i+1];
				if(index<0 || index>=VrvPreferences::COUNT || ScopeOf(index)==OptionScope::Personal ||
					!CanEdit(index,message.host!=0,GetCommanderTeam(team)==team) ||
					!seen.insert(index).second || value<VrvPreferences::options[index].min || value>VrvPreferences::options[index].max) {valid=false;break;}
			}
			if(!valid) continue;
			for(size_t i=start;i<w.size();i+=2) {
				const int index=w[i],value=w[i+1];auto& state=m_NetworkAuto[team];
				if(index==3 && TeamValue(team,index,rules.values[index])!=value)
					VrvLog("MPI new units: team %d policy %d revision %d native turn %d",team,value,w[0]==6?w[1]:0,message.turn);
				if(index==18) state.recycler=value;
				else if(index==19) state.factory=value;
				else if(index==20) {if(state.build.producer!=value) state.next=value;state.build.producer=value;}
				else if(ScopeOf(index)!=OptionScope::Host) teamRules[team].values[index]=value;
				else rules.values[index]=value;
			}
			if(w[0]==6) localInput.appliedRevision[team]=w[1];
			VrvLog("MPI rules: team %d applied %d setting(s), native turn %d",team,count,message.turn);
			continue;
		}
		if(w[0]==4) {
			if(w.size()!=2 || w[1]<=0 || w[1]>0xfffff || !TeamValue(team,7,rules.values[7])) continue;
			const Handle target=GetHandle(w[1]);
			if(IsAround(target) && IsAlive2(target) && GetTeamNum(target)>0 && GetTeamNum(target)!=team &&
				!IsTeamAllied(team,GetTeamNum(target)) && IsVisibleTo(target,team)) SetUserTarget(team,target);
			continue;
		}
		if(w[0] == kAIR_ROLL_PACKET) {
			AirRollValues values{};
			const bool legacy = w.size() == kLegacyAirRollCount + 1;
			if(!legacy && w.size() != values.size() + 1) continue;
			std::copy(w.begin() + 1, w.end(), values.begin());
			if(legacy) RestoreLegacyAirRollDefaults(values);
			if(ValidAirRollValues(values)) s_RollRules[team] = values;
			continue;
		}
		if(w[0]==7) {
			if(w.size()==1) ApplyPocketNetAction(team);
			else if(w.size()==4) ApplyAutoPocketNetAction(team,w[1],w[2],w[3]);
			continue;
		}
		if(w[0]!=1 || w.size()<7 || w[6]<1 || w[6]>65536 || w.size()!=size_t(7+w[6])) continue;
		const int key=w[1];if(key!=0 && key!=1 && key!=4 && (key<5 || key>9)) continue;
		std::vector<Handle> units;std::set<int> seen;
		for(size_t i=7;i<w.size();++i) {
			if(w[i]<=0 || w[i]>0xfffff || !seen.insert(w[i]).second) {units.clear();break;}
			const Handle h=GetHandle(w[i]);
			if(!h || !IsAround(h) || !IsAlive2(h) || IsPlayer(h) || GetTeamNum(h)!=team) {units.clear();break;}
			units.push_back(h);
		}
		if(units.empty()) continue;
		int accepted=0;
		if((key==0 || key==9) && units.size()==1) {
			if(GetCommanderTeam(team)!=team) continue;
			char cls[64]="";GetObjInfo(units[0],Get_GOClass,cls);
			const int kind=IsClass(cls,"CLASS_RECYCLER")?1:IsClass(cls,"CLASS_FACTORY")?2:0;
			auto& state=m_NetworkAuto[team];
			if(key==0 && kind && w[2]==kind) {state.immediate[kind-1]^=1;accepted=1;}
			if(key==9 && kind==1) {
				ExchangeAutomation(state);m_AutomationTeam=team;ToggleAutoPods();m_AutomationTeam=0;ExchangeAutomation(state);accepted=1;
			}
		} else if(key!=0 && key!=9) {
			const auto action=key==4?VrvOrders::AutoDeploy:key==1?VrvOrders::Follow:
				(key==5 || (key==6 && w[5]) || ((key==7 || key==8) && w[5]==16))?VrvOrders::Role:
				key==6?VrvOrders::Hunt:key==7?VrvOrders::Defend:VrvOrders::Secure;
			const VrvOrders::Command command={action,team,w[2],w[3],w[4],w[5],units};
			accepted=ApplyTacticalOrder(command,TPS);
		}
		VrvLog("MPI order: key %d team %d native turn %d selected %d accepted %d",key,team,message.turn,w[6],accepted);
	}
	const auto& r=rules.values;
	m_Tail.settings={r[0]?0:1,r[1],r[2],r[3],r[4]?0:1,r[5]};
	m_Heal.GetSettings()={r[9],r[10],r[11],r[12],r[13],r[14]};
	m_HuntMode=r[16];m_SecureMode=r[15];m_DefendDeepness=r[17];m_TurretSecureShare=r[8];m_TurretDefendShare=r[21];
	m_AutoTarget=r[7];m_AutoBaseNav=r[22];m_ApcWaitSeconds=r[23];m_NewTurrets=r[24];
	m_Defense.SetTurretSecureShare(m_TurretSecureShare);m_Defense.SetTurretDefendShare(m_TurretDefendShare);
	for(int team=1;team<MAX_TEAMS;++team) if(IsHumanTeam(team)) m_Defense.SetSecureMode(team,TeamValue(team,15,m_SecureMode));
	for(int team=1;team<MAX_TEAMS;++team) teamViews[team]={m_NetworkAuto[team].recycler,m_NetworkAuto[team].factory,m_NetworkAuto[team].build.producer};
}

bool UnitOrders::TransferScopedRules(bool Loading)
{
	using namespace vrv::orders;
	const auto transfer=[Loading](int* data,int count) {return Loading?Read(data,count):Write(data,count);};
	if(!transfer(&mpiDifficulty,1) || mpiDifficulty<0 || mpiDifficulty>2) return false;
	for(auto& state:teamRules) {
		if(!transfer(&state.ready,1) || state.ready<0 || state.ready>1 || !transfer(state.values.data(),74)) return false;
		if(state.ready) for(int i=0;i<74;++i) if(!VrvPreferences::Valid(i,state.values[i])) return false;
	}
	return true;
}

// Append to HNTN rather than widening its 74-value rule records. Historical
// saves and late joins must consume exactly the original prefix bytes.
bool UnitOrders::TransferSecureNav(bool Loading)
{
	const auto transfer=[Loading](int *data) {
		if(!(Loading?Read(data,4):Write(data,4))) return false;
		for(int i=0;i<4;++i) if(data[i]<0 || data[i]>1) return false;
		return true;
	};
	if(!transfer(m_SecureNav) || !transfer(vrv::orders::rules.values.data()+74)) return false;
	for(auto &state:vrv::orders::teamRules) if(!transfer(state.values.data()+74)) return false;
	m_Defense.SetSecureNav(GetLocalPlayerTeamNumber(),m_SecureNav);
	return true;
}

// HNTZ (T-1025): transfers synced MPI rules added after index 73 (79 BUILD_DELAY,
// 80 AI_JET, 82 MIN_SCAVENGERS), per-team cap waits, ScrapRestore cooldowns,
// recent combat LastHits (15s/30s hit-block), in-flight AI MDM bombs, and the
// authoritative HostPolicy mask (last) so late joiners match the host exactly.
bool UnitOrders::TransferExtendedRules(bool Loading, bool Legacy)
{
	using namespace vrv::orders;
	const auto transfer=[Loading](int *data,int count) {return Loading?Read(data,count):Write(data,count);};
	static constexpr int kSharedIdx[3] = { VrvPreferences::BUILD_DELAY, VrvPreferences::AI_JET, VrvPreferences::MIN_SCAVENGERS };
	static constexpr int kTeamIdx[2] = { VrvPreferences::BUILD_DELAY, VrvPreferences::MIN_SCAVENGERS };
	if(Loading)
	{
		m_ExtendedParityLoaded = false;
		vrv::scrap::Pending().clear();
		vrv::combat::PendingHits().clear();
		vrv::mdm::PendingBombs().clear();
	}
	int sharedVals[3] = {};
	if(!Loading)
	{
		for(int i = 0; i < 3; ++i)
		{
			const int idx = kSharedIdx[i];
			const int val = rules.values[idx];
			sharedVals[i] = VrvPreferences::Valid(idx, val) ? val : VrvPreferences::options[idx].initial;
		}
	}
	if(!transfer(sharedVals, 3)) return false;
	if(Loading)
	{
		for(int i = 0; i < 3; ++i)
		{
			const int idx = kSharedIdx[i];
			if(!VrvPreferences::Valid(idx, sharedVals[i])) return false;
			rules.values[idx] = sharedVals[i];
		}
	}
	for(auto &state : teamRules)
	{
		int vals[2] = {};
		if(!Loading)
		{
			for(int i = 0; i < 2; ++i)
			{
				const int idx = kTeamIdx[i];
				const int val = state.values[idx];
				vals[i] = VrvPreferences::Valid(idx, val) ? val : VrvPreferences::options[idx].initial;
			}
		}
		if(!transfer(vals, 2)) return false;
		if(Loading)
		{
			for(int i = 0; i < 2; ++i)
			{
				const int idx = kTeamIdx[i];
				if(!VrvPreferences::Valid(idx, vals[i])) return false;
				state.values[idx] = vals[i];
			}
		}
	}
	// Per-team AutoBuild cap wait turns so 2+ human commanders never overwrite each other.
	if(!transfer(m_NetworkCapFullTurn, MAX_TEAMS)) return false;
	if(Loading)
	{
		for(int t = 0; t < MAX_TEAMS; ++t)
			if(m_NetworkCapFullTurn[t] < -1) return false;
	}
	// ScrapRestore 30 s ground-scrap cooldowns per craft.
	if(Loading)
	{
		int count = 0;
		if(!Read(&count, 1) || count < 0 || count > vrv::scrap::kMAX_SAVED) return false;
		for(int i = 0; i < count; ++i)
		{
			vrv::scrap::SavedState rec;
			if(!Read(&rec.handle, 1) || !rec.handle) return false;
			if(Legacy) {
				int ms = 0;
				if(!Read(&ms, 1)) return false;
				rec.cooldown = ms / 1000.0;
			} else if(!Read(static_cast<void *>(&rec.cooldown), sizeof(rec.cooldown))) return false;
			if(!std::isfinite(rec.cooldown) || rec.cooldown < 0.0 || rec.cooldown > 3600.0) return false;
			vrv::scrap::Pending().push_back(rec);
		}
	}
	else
	{
		std::vector<vrv::scrap::SavedState> ordered;
		for(const auto &entry : vrv::scrap::States())
		{
			if(!entry.first || entry.second.cooldown <= 0.0) continue;
			if(!std::isfinite(entry.second.cooldown) || entry.second.cooldown > 3600.0) return false;
			ordered.push_back({entry.first, entry.second.cooldown});
		}
		std::sort(ordered.begin(), ordered.end(), [](const auto &a, const auto &b) {
			const unsigned sa = static_cast<unsigned>(a.handle) & 0xfffffu, sb = static_cast<unsigned>(b.handle) & 0xfffffu;
			return (sa != sb) ? (sa < sb) : (a.handle < b.handle);
		});
		int count = static_cast<int>(ordered.size());
		if(count > vrv::scrap::kMAX_SAVED) return false;
		if(!Write(&count, 1)) return false;
		for(auto &entry : ordered)
			if(!Write(&entry.handle, 1) || !Write(static_cast<void *>(&entry.cooldown), sizeof(entry.cooldown))) return false;
	}
	// Recent combat LastHits (for pocket 15 s / scrap 30 s hit-block and CPU tactics).
	if(Loading)
	{
		int count = 0;
		if(!Read(&count, 1) || count < 0 || count > vrv::combat::kMAX_SAVED_HITS) return false;
		for(int i = 0; i < count; ++i)
		{
			int handles[2] = {};
			double age = 0.0;
			if(!Read(handles, 2) || !handles[0]) return false;
			if(Legacy) {
				int ms = 0;
				if(!Read(&ms, 1)) return false;
				age = ms / 1000.0;
			} else if(!Read(static_cast<void *>(&age), sizeof(age))) return false;
			if(!std::isfinite(age) || age < 0.0 || age > vrv::combat::kMAX_SAVED_HIT_AGE_MS / 1000.0) return false;
			vrv::combat::PendingHits().push_back({ handles[0], handles[1], age });
		}
	}
	else
	{
		const double now = static_cast<double>(GetTime());
		std::vector<vrv::combat::SavedHit> ordered;
		for(const auto &entry : vrv::combat::LastHits())
		{
			if(!entry.first || entry.second.at <= 0.0 || now < entry.second.at) continue;
			const double age = now - entry.second.at;
			if(age > vrv::combat::kMAX_SAVED_HIT_AGE_MS / 1000.0) continue;
			if(!std::isfinite(age)) return false;
			ordered.push_back({ entry.first, entry.second.owner, age });
		}
		std::sort(ordered.begin(), ordered.end(), [](const auto &a, const auto &b) {
			const unsigned sa = static_cast<unsigned>(a.victim) & 0xfffffu, sb = static_cast<unsigned>(b.victim) & 0xfffffu;
			return (sa != sb) ? (sa < sb) : (a.victim < b.victim);
		});
		int count = static_cast<int>(ordered.size());
		if(count > vrv::combat::kMAX_SAVED_HITS) return false;
		if(!Write(&count, 1)) return false;
		for(auto &rec : ordered)
		{
			int handles[2] = {rec.victim, rec.owner};
			if(!Write(handles, 2) || !Write(static_cast<void *>(&rec.age), sizeof(rec.age))) return false;
		}
	}
	// In-flight AI MDM bombs for deterministic proximity detonation across join/load.
	if(Loading)
	{
		int count = 0;
		if(!Read(&count, 1) || count < 0 || count > vrv::mdm::kMAX_SAVED) return false;
		for(int i = 0; i < count; ++i)
		{
			int ints[4] = {};
			float floats[4] = {};
			if(!Read(ints, 4) || !Read(floats, 4)) return false;
			if(!ints[0] || ints[1] < 0 || ints[1] >= MAX_TEAMS || ints[2] < 0 || ints[2] > 1000000 ||
				(ints[3] != 0 && ints[3] != 1) ||
				!std::isfinite(floats[0]) || floats[0] < 0.0f ||
				!std::isfinite(floats[1]) || !std::isfinite(floats[2]) || !std::isfinite(floats[3]))
				return false;
			vrv::mdm::Bomb b;
			b.handle = ints[0];
			b.team = ints[1];
			b.ticks = ints[2];
			b.isAi = ints[3] != 0;
			b.closestDist = floats[0];
			b.lastPos = Vector(floats[1], floats[2], floats[3]);
			vrv::mdm::PendingBombs().push_back(b);
		}
	}
	else
	{
		std::vector<vrv::mdm::Bomb> ordered;
		for(const auto &b : vrv::mdm::ActiveBombs())
			if(b.handle) ordered.push_back(b);
		std::sort(ordered.begin(), ordered.end(), [](const auto &a, const auto &b) {
			const unsigned sa = static_cast<unsigned>(a.handle) & 0xfffffu, sb = static_cast<unsigned>(b.handle) & 0xfffffu;
			return (sa != sb) ? (sa < sb) : (a.handle < b.handle);
		});
		int count = static_cast<int>(ordered.size());
		if(count > vrv::mdm::kMAX_SAVED) return false;
		if(!Write(&count, 1)) return false;
		for(const auto &b : ordered)
		{
			int ints[4] = { b.handle, (b.team >= 0 && b.team < MAX_TEAMS) ? b.team : 0, (std::max)(0, (std::min)(1000000, b.ticks)), b.isAi ? 1 : 0 };
			float floats[4] = {
				(std::isfinite(b.closestDist) && b.closestDist >= 0.0f) ? b.closestDist : 1e9f,
				std::isfinite(b.lastPos.x) ? b.lastPos.x : 0.0f,
				std::isfinite(b.lastPos.y) ? b.lastPos.y : 0.0f,
				std::isfinite(b.lastPos.z) ? b.lastPos.z : 0.0f
			};
			if(!Write(ints, 4) || !Write(floats, 4)) return false;
		}
	}
	int policyMask = static_cast<int>(vrv::hostpolicy::SessionMask());
	if(!transfer(&policyMask, 1)) return false;
	if(Loading)
	{
		const auto mask = static_cast<vrv::hostpolicy::Mask>(policyMask);
		if(!vrv::hostpolicy::Valid(mask)) return false;
		vrv::hostpolicy::SetSessionMask(mask);
		m_ExtendedParityLoaded = true;
	}
	return true;
}

void UnitOrders::ConvertExtendedRules(void)
{
	if(!m_ExtendedParityLoaded)
		return;
	m_ExtendedParityLoaded = false;
	vrv::scrap::States().clear();
	for(const auto &rec : vrv::scrap::Pending())
	{
		Handle h = rec.handle;
		ConvertHandles(&h, 1);
		if(!h) continue;
		vrv::scrap::Of(h).cooldown = rec.cooldown;
	}
	vrv::scrap::Pending().clear();
	const double now = static_cast<double>(GetTime());
	vrv::combat::LastHits().clear();
	for(const auto &rec : vrv::combat::PendingHits())
	{
		Handle victim = rec.victim, owner = rec.owner;
		ConvertHandles(&victim, 1);
		if(owner) ConvertHandles(&owner, 1);
		if(!victim) continue;
		const double at = (now > rec.age) ? (now - rec.age) : (std::min)(now, 0.001);
		if(at > 0.0) vrv::combat::LastHits()[victim] = { owner, at };
	}
	vrv::combat::PendingHits().clear();
	vrv::mdm::ActiveBombs().clear();
	for(auto b : vrv::mdm::PendingBombs())
	{
		ConvertHandles(&b.handle, 1);
		if(!b.handle) continue;
		vrv::mdm::ActiveBombs().push_back(b);
	}
	vrv::mdm::PendingBombs().clear();
}

void UnitOrders::ExchangeAutomation(NetworkAutomation& s)
{
	using std::swap;
	swap(m_Build,s.build);swap(m_AutoRecyclerItem,s.recycler);swap(m_AutoFactoryItem,s.factory);swap(m_AutoBuildNext,s.next);
	for(int i=0;i<2;++i) swap(m_ImmediateBuild[i],s.immediate[i]);
	swap(m_Tail.podTeam,s.podTeam);swap(m_Tail.podNext,s.podNext);swap(m_PodDoneTurn,s.podDone);
	const bool check=s.podCheck!=0;s.podCheck=m_PodCheck?1:0;m_PodCheck=check;
}

void UnitOrders::NetworkAutomationStep(int TPS)
{
	for(int team=1;team<MAX_TEAMS;++team) {
		if(!IsHumanTeam(team) || GetCommanderTeam(team)!=team) continue;
		auto& state=m_NetworkAuto[team];ExchangeAutomation(state);std::swap(m_CapFullTurn,m_NetworkCapFullTurn[team]);m_AutomationTeam=team;
		const int podSeconds=m_Tail.settings.PodSeconds;
		const int buildDelay=m_BuildDelay;
		const int minScavengers=m_MinScavengers;
		m_Tail.settings.PodSeconds=vrv::orders::TeamValue(team,2,podSeconds);
		m_BuildDelay=vrv::orders::TeamValue(team,79,buildDelay);
		m_MinScavengers=vrv::orders::TeamValue(team,82,minScavengers);
		AutoPods(TPS);AutoBuildDone();AutoPodDone();
		if((m_TurnCounter % (kCHECK_TURNS*((TPS>kCHECK_TURNS)?TPS/kCHECK_TURNS:1)))==0) AutoBuildStep(TPS);
		m_Tail.settings.PodSeconds=podSeconds;
		m_BuildDelay=buildDelay;
		m_MinScavengers=minScavengers;
		m_AutomationTeam=0;std::swap(m_CapFullTurn,m_NetworkCapFullTurn[team]);ExchangeAutomation(state);
	}
}

bool UnitOrders::TransferNetworkOrders(bool Loading)
{
	static_assert(vrv::orders::OptionCount==VrvPreferences::COUNT,"Network options must fit the complete preference table");
	static_assert(VrvPreferences::BUILD_DELAY==79 && VrvPreferences::MIN_SCAVENGERS==82,"NetworkAutomationStep option indices must match VrvPreferences");
	if(Loading) VrvPreferences::Defaults(vrv::orders::rules.values.data());
	const auto transfer=[Loading](auto* data,int count) {return Loading?Read(data,count):Write(data,count);};
	for(auto& state:m_NetworkAuto) {
		if(!transfer(reinterpret_cast<unsigned char*>(&state),sizeof(state))) return false;
		if(state.recycler<1 || state.recycler>9 || state.factory<1 || state.factory>10 || state.next<0 || state.next>2 ||
			state.build.producer<0 || state.build.producer>2 || state.build.state<0 || state.build.state>BUILD_BUSY ||
			state.immediate[0]<0 || state.immediate[0]>1 || state.immediate[1]<0 || state.immediate[1]>1 ||
			state.selected<0 || state.selected>1 || state.podTeam<-1 || state.podTeam>=MAX_TEAMS) return false;
		state.build.odf[sizeof(state.build.odf)-1]='\0';
	}
	if(!transfer(&vrv::orders::rules.ready,1) || !transfer(vrv::orders::rules.values.data(),74) ||
		vrv::orders::rules.ready<0 || vrv::orders::rules.ready>1) return false;
	if(vrv::orders::rules.ready) for(int i=0;i<74;++i)
		if(vrv::orders::rules.values[i]<VrvPreferences::options[i].min || vrv::orders::rules.values[i]>VrvPreferences::options[i].max) return false;
	return vrv::orders::stream.TransferState(Loading,[&](int* data,int n) {return transfer(data,n);});
}

void UnitOrders::UpdateBuildProgress()
{
	static bool s_PanelCleared = false;
	if(!IFace_IsVisible("|CommandPanel"))
	{
		if(!s_PanelCleared)
		{
			for(int key=0;key<10;++key) vrv::buildprogress::ui.Set(key,0.0f);
			s_PanelCleared = true;
		}
		return;
	}
	s_PanelCleared = false;
	float buildProgress[10]{};
	const int localTeam = GetLocalPlayerTeamNumber();
	const auto buildSelection = CaptureLocalSelection(localTeam);
	const Handle buildProducer = buildSelection.size()==1 ? buildSelection.front() : 0;
	bool matched = false;
	if(buildProducer != 0)
	{
		vrv::buildprogress::ReadRows(GetModuleHandleW(nullptr), buildProducer, buildProgress, &matched);
	}
	if(!matched)
	{
		const Handle recy = BuildProducer(localTeam, AUTOBUILD_RECYCLER);
		if(recy != 0 && recy != buildProducer)
		{
			float recyProgress[10]{};
			bool recyMatched = false;
			if(vrv::buildprogress::ReadRows(GetModuleHandleW(nullptr), recy, recyProgress, &recyMatched) && recyMatched)
			{
				matched = true;
				std::memcpy(buildProgress, recyProgress, sizeof(buildProgress));
			}
		}
	}
	if(!matched)
	{
		const Handle fact = BuildProducer(localTeam, AUTOBUILD_FACTORY);
		if(fact != 0 && fact != buildProducer)
		{
			float factProgress[10]{};
			bool factMatched = false;
			if(vrv::buildprogress::ReadRows(GetModuleHandleW(nullptr), fact, factProgress, &factMatched) && factMatched)
			{
				matched = true;
				std::memcpy(buildProgress, factProgress, sizeof(buildProgress));
			}
		}
	}
	for(int key=0;key<10;++key) vrv::buildprogress::ui.Set(key,buildProgress[key]);
	vrv::buildprogress::ui.Refresh();
}

void UnitOrders::UpdateCommandPanel(bool UiEvent)
{
	// Controls are process-wide, but each mission world has its own selection.
	// Only a UI refresh/press may publish their rows and capture the selection.
	// A periodic simulation repaint hid the single craft's 6/7/8 between UI
	// timer ticks in both IA and MPI (T-338).
	if(!UiEvent) return;
	UpdateBuildProgress();
	int mode = 0;
	int selectedCount=0;
	unsigned roleBits=0;
	m_AutoBuildPanelKind=0;
	m_AutoBuildUseKeyF=false;
	m_AutoPodUseKey0=false;
	const int localTeam = GetLocalPlayerTeamNumber();
	const bool panelUp=IFace_IsVisible("|CommandPanel");
	const auto selection=panelUp?CaptureLocalSelection(localTeam):std::vector<Handle>{};
	const bool constructorScoutReady = CanUseTacticalInput() && selection.size()==1 &&
		(IsNetworkOn() ? ConstructorScoutListed(selection.front()) : !ConstructorScoutFor(selection.front()).empty());
	const Handle constructor=m_HealVars && selection.size()==1 && ConstructorRootMenu() &&
		constructorScoutReady?selection.front():0;
	// Only local UI events publish this presentation state. Several selected
	// groups, an ungrouped member or a closed panel retain the stock marker.
	unsigned markerMask=0;
	for(Handle h:selection) {
		const int group=GetGroup(h);
		if(group<0 || group>=10) {markerMask=0;break;}
		markerMask|=1u<<group;
	}
	vrv::marker::selectedSlot=vrv::marker::Slot(markerMask);
	if(IFace_IsVisible("|CommandPanel") && IncompatibleHuntSelection(localTeam))
	{
		char row[80]="";IFace_GetString("control.command.item2.text",row,sizeof(row));
		if(_stricmp(row,"Go To Nav")==0 && IFace_IsVisible("|CommandPanel.Command2")) IFace_Deactivate("|CommandPanel.Command6");
	}
	if(m_ReactiveGoto && CanUseTacticalInput() && panelUp)
	{
		int common = 255;
		bool orderable = false;
		if(m_ReactiveGoto) roleBits=0;
		for(Handle h : selection)
		{
			++selectedCount;
			// Auto Pod builds native commands on the host's own recycler, so a
			// sole host can use it like a local game. This block already requires
			// sole-host input authority; joining clients never reach it.
			// Defend, Secure Pools, the role rows and the APC Air Raid all come
			// from this role; 0 is an object VRV never orders.
			const int role = PanelRole(h);
			// A nav beacon, a building or a wreck selected with the craft takes
			// no row and must not zero the rows of the craft (T-711).
			if(role == 0) continue;
			roleBits |= HuntRoleBit(role);
			common &= role;
			orderable = true;
		}
		if(orderable) mode = common;
		int producerKind = 0;
		if(const Handle producer = SelectedAutoBuildProducer(selection, producerKind))
		{
			m_AutoBuildPanelKind = producerKind;
			// AutoBuild uses slot 11 (key F) across every race and producer,
			// leaving key 0 free for native 10th production items (or AutoPod).
			m_AutoBuildUseKeyF = true;
		}
	}
	if(IsNetworkOn() && GetCommanderTeam(localTeam)!=localTeam) {mode&=~4;m_AutoBuildPanelKind=0;m_AutoBuildUseKeyF=false;m_AutoPodUseKey0=false;}
	if(!vrv::hostpolicy::SessionEffective(vrv::hostpolicy::TacticalOrders)) mode &= 4;
	if(!vrv::hostpolicy::SessionEffective(vrv::hostpolicy::AutoPods)) { mode &= ~4; m_AutoPodUseKey0 = false; }
	if(!vrv::hostpolicy::SessionEffective(vrv::hostpolicy::AutoBuild)) { m_AutoBuildPanelKind = 0; m_AutoBuildUseKeyF = false; }
	const int offered=mode;
	// Nav/build submenus keep the same selection. Check an actually visible
	// main-menu row as well as its caption before exposing tactical orders.
	// An undeployed recycler greys its Go To Nav row, so its main menu is
	// also recognised by its own row 3, Deploy (T-448).
	if(mode & 251)
	{
		char row[80] = "";
		IFace_GetString("control.command.item2.text", row, sizeof(row));
		char third[80] = "";
		IFace_GetString("control.command.item3.text", third, sizeof(third));
		const bool navRow=IFace_IsVisible("|CommandPanel.Command2") && _stricmp(row, "Go To Nav") == 0;
		const bool deployRow=mode==128 && IFace_IsVisible("|CommandPanel.Command3") && _stricmp(third, "Deploy") == 0;
		if(!navRow && !deployRow)
			mode = 0;
	}
	// For recycler (bit 4), keep AutoPod on slot 9 unless a real 9th native
	// production item occupies Command9. When slot 0 is free (e.g. Hadean
	// Procreator whose AutoBuild uses slot 11 / key F), place AutoPod on slot 0.
	if((mode & 4) && IFace_IsVisible("|CommandPanel.Command9"))
	{
		if(!IFace_IsVisible("|CommandPanel.Command0") && (m_AutoBuildPanelKind == 0 || m_AutoBuildUseKeyF))
			m_AutoPodUseKey0 = true;
		else
			mode &= ~4;
	}
	// Never cover a real 10th native production item (key 0) with AutoBuild:
	// the row moves to slot 11 (key F) instead of vanishing (T-1033, SRC-904).
	// The owner's panel row stayed away whenever a producer's ODF also lists a
	// tenth item, and nothing said why. Slot 11 is VRV's own row on every
	// producer page, so key 0 stays native and AutoBuild stays reachable.
	if(m_AutoBuildPanelKind != 0 && !m_AutoBuildUseKeyF && IFace_IsVisible("|CommandPanel.Command0"))
		m_AutoBuildUseKeyF = true;
	if(m_AutoBuildPanelKind == 0)
		m_AutoBuildUseKeyF = false;
	m_PanelMode = mode;
	const bool showDeploy=(mode & 128)!=0;
	if(IFace_IsActive("VrvCommand4")!=showDeploy) {
		if(showDeploy) IFace_Activate("VrvCommand4");else IFace_Deactivate("VrvCommand4");
	}
	// The base bar owns the Satellite icon. AutoDeploy still owns command row 4.
	const char* satelliteButton="|VrvSatellite";
	const bool showSatellite = IFace_IsVisible("|BasePanel") && CanEnterSatelliteFromField() && m_SatelliteTerminal &&
		IsAround(m_SatelliteTerminal) && IsAlive2(m_SatelliteTerminal) &&
		GetTeamNum(m_SatelliteTerminal) == localTeam && IsPowered(m_SatelliteTerminal);
	if(DoesFileExist("vrv_satellite_button.cfg")) {
		const bool active=IFace_IsActive(satelliteButton);
		if(showSatellite && (active || Vrv185PlaceSatelliteButton())) {
			if(IFace_IsVisible("|BasePanel.Base4")) IFace_Deactivate("|BasePanel.Base4");
			if(!active) IFace_Activate(satelliteButton);
		} else if(active) {
			IFace_Deactivate(satelliteButton);
		}
	}
	const bool showPod = (mode & 4) != 0;
	const bool showPod9 = showPod && !m_AutoPodUseKey0;
	const bool showPod0 = showPod && m_AutoPodUseKey0;
	const int podTeam=IsNetworkOn() && PublishedPodReady()?PublishedPodTeam():m_Tail.podTeam;
	const bool podOn = (podTeam < 0) || (podTeam == localTeam);
	const char *names[] = { "VrvCommand7", "VrvCommand8", "VrvCommand9", "VrvCommand9On", "VrvCommand6",
		"VrvCommand6Turret", "VrvCommand6Medic", "VrvCommand6Scavenger", "VrvCommand6Apc",
		"VrvCommand8Medic", "VrvCommand7Medic", "VrvCommand0Pod", "VrvCommand0PodOn" };
	char nativeSix[80]="";
	IFace_GetString("control.command.item6.text",nativeSix,sizeof(nativeSix));
	const bool nativeSixVisible=IFace_IsVisible("|CommandPanel.Command6");
	const bool nativeHunt=nativeSixVisible && _stricmp(nativeSix,"Hunt")==0;
	const bool nativeTurret=nativeSixVisible && _stricmp(nativeSix,"Defend Pools")==0;
	// T-1091: a service truck's rows are 6 Medics, 7 Defend medics, 8 Base
	// medics; its native 5 stays Pick Me Up (canRescue, RuntimeFx.h).
	const bool nativeMedic=nativeSixVisible && _stricmp(nativeSix,"Medics")==0;
	const bool nativeScav=nativeSixVisible && _stricmp(nativeSix,"Find Pool")==0;
	const bool nativeApc=nativeSixVisible && _stricmp(nativeSix,"Air Raid")==0;
	const bool huntOffered=(mode & 1)!=0 && !(mode & 8) && !IncompatibleHuntSelection(localTeam);
	const bool roleOffered=(mode & 120)!=0;
	const bool shows[] = { (mode & 1) != 0, (mode & 2) != 0, showPod9 && !podOn, showPod9 && podOn,
		huntOffered && !nativeHunt,
		(mode & 8) != 0 && !nativeTurret, (mode & 16) != 0 && !nativeMedic, (mode & 32) != 0 && !nativeScav,
		(mode & 64) != 0 && !nativeApc,
		(mode & 16) != 0, (mode & 16) != 0, showPod0 && !podOn, showPod0 && podOn };
	// A mismatched native caption is still visible under the fallback. Hide
	// only that label while our tactical row owns it and restore it for
	// native/submenu rows.
	const bool customSix=shows[4] || shows[5] || shows[6] || shows[7] || shows[8];
	const bool customSeven=shows[0] || shows[10];
	const bool customEight=shows[1] || shows[9];
	vrv::caption::nativeSix.SetHidden(customSix);
	vrv::caption::nativeSeven.SetHidden(customSeven);
	vrv::caption::nativeEight.SetHidden(customEight);
	static bool textOwned[4]={};
	// Row 5 is never VRV's now; a caption an older layout hid comes back.
	const bool customText[]={false,customSix,customSeven,customEight};
	for(int row=0;row<4;++row) {
		char text[80],button[64];
		sprintf_s(text,"|CommandPanel.Command%d.Item.Text",row+5);
		sprintf_s(button,"|CommandPanel.Command%d",row+5);
		if(customText[row]) {
			if(IFace_IsActive(text)) {IFace_Deactivate(text);textOwned[row]=true;}
		} else if(textOwned[row] && IFace_IsVisible(button)) {
			if(!IFace_IsActive(text)) IFace_Activate(text);
			textOwned[row]=false;
		}
	}
	for(int i = 0; i < 13; ++i)
	{
		const bool show = shows[i];
		// Reconcile real activity even after a panel recreation, not just our
		// cached mode. Stable rows are never reactivated on every game turn.
		if(IFace_IsActive(names[i]) == show) continue;
		if(show) IFace_Activate(names[i]);
		else IFace_Deactivate(names[i]);
	}
	// A native row already paints its key and translucent backdrop. Keep the
	// custom caption, but paint its decoration only for a standalone fallback.
	// Custom roots are activated above; reconcile children afterwards because
	// root activation recursively enables them, including on panel recreation.
	for(int i=0;i<11;++i) if((i<2 || i>=4) && shows[i]) {
		const bool nativeVisible=(i==0 || i==10)?IFace_IsVisible("|CommandPanel.Command7"):
			(i==1 || i==9)?IFace_IsVisible("|CommandPanel.Command8"):nativeSixVisible;
		const bool standalone=!nativeVisible;
		for(const char* part : {".Row.Key",".Row.Item.BG1",".Row.Item.BG2"}) {
			char child[80];sprintf_s(child,"%s%s",names[i],part);
			if(IFace_IsActive(child)==standalone) continue;
			if(standalone) IFace_Activate(child);else IFace_Deactivate(child);
		}
	}
	const bool immediateOn=m_HealVars && m_AutoBuildPanelKind && IFace_GetInteger(m_AutoBuildPanelKind==1?
		"vrv.orders.immediaterecycler":"vrv.orders.immediatefactory")==1;
	for(int slot=0;slot<2;++slot) for(int on=0;on<2;++on) {
		const char* name=slot?(on?"VrvCommandFOn":"VrvCommandFOff"):(on?"VrvCommand0On":"VrvCommand0Off");
		const bool show=m_HealVars && m_AutoBuildPanelKind!=0 && (m_AutoBuildUseKeyF==(slot!=0)) && immediateOn==(on!=0);
		if(IFace_IsActive(name)==show) continue;
		if(show) IFace_Activate(name);else IFace_Deactivate(name);
	}
	// Which of the added rows the engine has active. A button that never
	// fires and a control that never activated look the same from outside;
	// the log names the state the panel took and changes only when it does.
	int rows = 0;
	const char *rowNames[] = { "VrvCommand6", "VrvCommand6Turret", "VrvCommand6Medic", "VrvCommand6Scavenger", "VrvCommand6Apc",
		"VrvCommand7", "VrvCommand8", "VrvCommand9", "VrvCommand9On", "VrvCommand0Off", "VrvCommand0On", "VrvCommand4",
		"VrvCommandFOff", "VrvCommandFOn", "VrvCommand8Medic", "VrvCommand7Medic", "VrvCommand0Pod", "VrvCommand0PodOn" };
	for(int i = 0; i < (int)(sizeof(rowNames) / sizeof(rowNames[0])); ++i)
		if(IFace_IsActive(rowNames[i])) rows |= 1 << i;
	// The selection and the offered roles count too: a row that should show
	// but stays off logs nothing when only the active rows are compared.
	const int panelVisible=IFace_IsVisible("|CommandPanel")?1:0;
	const int row2Visible=IFace_IsVisible("|CommandPanel.Command2")?1:0;
	const int row3Visible=IFace_IsVisible("|CommandPanel.Command3")?1:0;
	const long long signature=(long long)rows|(long long)(offered&255)<<20|(long long)(m_PanelMode&255)<<28|(long long)(selectedCount&255)<<36|
		(long long)panelVisible<<44|(long long)row2Visible<<45|(long long)row3Visible<<46;
	static long long lastSignature = -1;
	if(signature != lastSignature)
	{
		lastSignature = signature;
		VrvLog("Panel rows: 4=%d 6=%d turret=%d medic=%d scav=%d apc=%d 7=%d 8=%d 9=%d 9on=%d 0off=%d 0on=%d foff=%d fon=%d mode=%d offered=%d kind=%d world=%d team=%d selected=%d reactive=%d menu=%d transport=%d panel=%d row2=%d row3=%d",
			(rows & 2048) != 0, (rows & 1) != 0, (rows & 2) != 0, (rows & 4) != 0, (rows & 8) != 0, (rows & 16) != 0,
			(rows & 32) != 0, (rows & 64) != 0, (rows & 128) != 0, (rows & 256) != 0, (rows & 512) != 0, (rows & 1024) != 0,
			(rows & 4096) != 0, (rows & 8192) != 0,
			m_PanelMode, offered, m_AutoBuildPanelKind,GetCurWorld(),localTeam,selectedCount,m_ReactiveGoto?1:0,m_HealVars?1:0,
			CanUseTacticalInput()?1:0,panelVisible,row2Visible,row3Visible);
		VrvLog("Panel roles: bits=%u orderable mode=%d selected=%d", roleBits, mode, selectedCount);
		// T-866: every group key opened this panel with nothing selected for
		// minutes in the owner's game, between failed Auto pod starts and the
		// next good one. Name the native side, the group vars and the pod state.
		if(panelVisible && (selectedCount == 0))
		{
			char native[200] = "";
			vrv::satrts::DescribeNativeSelection(native, sizeof(native));
			char vars[11] = "";
			for(int g = 0; g < 10; ++g)
			{
				char name[40];
				sprintf_s(name, "control.group.select%d", g + 1);
				vars[g] = (IFace_GetInteger(name) == 1) ? '1' : '0';
			}
			VrvLog("Panel empty: %s, group vars %s, pod team %d done turn %d check %d",
				native, vars, m_Tail.podTeam, m_PodDoneTurn, m_PodCheck ? 1 : 0);
		}
	}
	// What the keyboard may queue this turn.
	const bool authority = m_ReactiveGoto && m_HealVars && CanUseTacticalInput();
	const bool showScout=constructor!=0 && mode==0;
	if(IFace_IsActive("VrvCommand6Scout")!=showScout) {
		if(showScout) IFace_Activate("VrvCommand6Scout"); else IFace_Deactivate("VrvCommand6Scout");
	}
	if(!(vrv::input::QueuedKeys() & vrv::input::KEY6)) m_ConstructorScoutOffer=showScout?constructor:0;
	// T-1081: one selected constructor of this team offers Pick Me Up on row 8;
	// its native slot 5 is Demolish. A service truck keeps the native Pick Me
	// Up on 5 and its medic rows on 6-8 (T-1091).
	// A constructor offers it on its root page only: in its Build list 7 and 8
	// are buildings. Row 7 there is Repair (DrivableCraft.h).
	const Handle single=panelUp && m_HealVars && CanUseTacticalInput() && selection.size()==1 &&
		GetTeamNum(selection.front())==localTeam && !IsPlayer(selection.front())?selection.front():0;
	const vrv::drivable::Kind singleKind=single?vrv::drivable::KindOf(single):vrv::drivable::NONE;
	const bool rigRoot=singleKind==vrv::drivable::RIG && ConstructorRootMenu();
	const Handle pickup=single && vrv::drivable::NeedsPickupRow(singleKind) &&
		(singleKind!=vrv::drivable::RIG || rigRoot)?single:0;
	if(IFace_IsActive("VrvCommand8Pickup")!=(pickup!=0)) {
		if(pickup) IFace_Activate("VrvCommand8Pickup"); else IFace_Deactivate("VrvCommand8Pickup");
	}
	if(!(vrv::input::QueuedKeys() & vrv::input::KEY8)) m_PickupOffer=pickup;
	const Handle repair=rigRoot?single:0;
	if(IFace_IsActive("VrvCommand7Repair")!=(repair!=0)) {
		if(repair) IFace_Activate("VrvCommand7Repair"); else IFace_Deactivate("VrvCommand7Repair");
	}
	if(!(vrv::input::QueuedKeys() & vrv::input::KEY7)) m_RepairOffer=repair;
	int published = (showScout?vrv::input::KEY6:0) | (pickup?vrv::input::KEY8:0) | (repair?vrv::input::KEY7:0);
	bool mixedSupport=false;
	if(authority)
	{
		// A mixed combat/support selection draws no VRV row, but the engine's
		// own 6 is Hunt for everything selected: keep it from the medics and
		// the scavengers (T-711). The press is then refused, not misapplied.
		mixedSupport=(roleBits&3)!=0 && (roleBits&(4|8|16))!=0;
		if(mixedSupport) published |= vrv::input::KEY6;
		if(huntOffered || roleOffered) published |= vrv::input::KEY6;
		if((mode & 16) != 0) published |= vrv::input::KEY7 | vrv::input::KEY8;
		if((mode & 1) != 0) published |= vrv::input::KEY7;
		if((mode & 2) != 0) published |= vrv::input::KEY8;
		if((mode & 4) != 0) published |= m_AutoPodUseKey0 ? vrv::input::KEY0 : vrv::input::KEY9;
		if(m_AutoBuildPanelKind != 0 && !m_AutoBuildUseKeyF) published |= vrv::input::KEY0;
		if(showDeploy) published |= vrv::input::KEY4;
	}
	// Scion morph orders have their own side effects under Defend and Secure
	// Pools. Block only those live native commands when a tactical row covers them.
	const auto isMorphCaption = [](const char *caption, const char *key, const char *english)
	{
		if(_stricmp(caption, english) == 0) return true;
		const char *localized = GetBZCCLocalizedString("CommandPanel", key);
		return localized && localized[0] && _stricmp(caption, localized) == 0;
	};
	int coveredMorphRows = 0;
	if((published & vrv::input::KEY7) && shows[0] && IFace_IsVisible("|CommandPanel.Command7"))
	{
		char caption[80] = "";
		IFace_GetString("control.command.item7.text", caption, sizeof(caption));
		if(isMorphCaption(caption, "MODE_MORPH_SETDEPLOYED", "Force Morph") ||
			isMorphCaption(caption, "MODE_MORPH_UNLOCK", "Unlock Morph"))
			coveredMorphRows |= vrv::input::KEY7;
	}
	if((published & vrv::input::KEY8) && IFace_IsVisible("|CommandPanel.Command8"))
	{
		char caption[80] = "";
		IFace_GetString("control.command.item8.text", caption, sizeof(caption));
		if(isMorphCaption(caption, "MODE_MORPH_SETUNDEPLOYED", "Force UnMorph"))
			coveredMorphRows |= vrv::input::KEY8;
	}
	vrv::input::PublishRows(published, authority || showScout || pickup || repair, coveredMorphRows);
	// QueueKey only sets a bit inside the engine callback. Publish identities
	// and settings beforehand, and never replace them while that bit is pending.
	// Re-reading IsSelected after native dispatch lost the full group (T-334).
	if(!vrv::input::QueuedKeys() && !AutoBuildToggleRequest() && !PodToggleRequest())
	{
		auto &commands=PublishedTacticalCommands();
		commands.clear();
		for(int key:{0,4,5,6,7,8,9})
		{
			const bool autoBuildCommand=(key==0 && authority && m_AutoBuildPanelKind!=0);
			const bool autoPodCommand=(key==9 && authority && (mode & 4)!=0);
			if(!(published & vrv::input::KeyBit(key)) && !autoBuildCommand && !autoPodCommand) continue;
			// A refused mixed selection must not queue a Hunt over its support units.
			if(key==6 && (mixedSupport || showScout)) continue;
			if(key==8 && pickup) continue;
			if(key==7 && repair) continue;
			const bool medicOrder = ((mode & 16) != 0) && (key == 6 || key == 7 || key == 8);
			const int cmdMode = medicOrder ? (1 + (key == 6 ? HealAll::MODE_MEDICS : key == 7 ? HealAll::MODE_DEFEND : HealAll::MODE_BASE)) :
				(key==0?m_AutoBuildPanelKind:key==8?m_SecureMode:key==7?m_DefendDeepness:m_HuntMode);
			const int cmdRole = (key == 6 || medicOrder) ? (mode & 120) : 0;
			auto command=CapturePanelCommand(key,localTeam,
				cmdMode,m_Tail.settings.RepairPercent,
				key==6?m_TurretDefendShare:m_TurretSecureShare,cmdRole,m_HealVars);
			if(key==0 && m_AutoBuildUseKeyF) command.inputBit=0;
			else if(key==9 && m_AutoPodUseKey0) command.inputBit=vrv::input::KEY0;
			if(!command.sequences.empty()) commands.push_back(std::move(command));
		}
	}
	// The engine lists the selected units on rows 1..N while its own page is up
	// (the SELECT UNIT list of a squad, a nav or a build submenu). Those keys
	// belong to that list; the keyboard hook compares against this count so
	// squad member selection keeps working there. A drawn VRV row covers the
	// engine's line at its number instead of sharing it, which is what a combat
	// group of seven or more was missing at Defend 7 and Secure Pools 8 (T-333).
	vrv::input::PublishSelection(selectedCount);
}

void UnitOrders::PanelKey(int Key, int TPS)
{
	UpdateCommandPanel();
	if((m_PanelMode & 16) && (Key >= 6 && Key <= 8))
	{
		if(CanUseTacticalInput())
		{
			const int team = GetLocalPlayerTeamNumber();
			const auto selected = CaptureLocalSelection(team);
			const int medicMode = 1 + (Key == 6 ? HealAll::MODE_MEDICS : Key == 7 ? HealAll::MODE_DEFEND : HealAll::MODE_BASE);
			VrvOrders::Command command = { VrvOrders::Role, team, medicMode, 0, 0, 16, selected };
			if(ApplyTacticalOrder(command, TPS))
			{
				VrvLog("Medic order: key %d, mode %d, %d selected", Key, medicMode - 1, (int)selected.size());
				IFace_ConsoleCmd("control.command.cancel");
			}
		}
	}
	else if((m_PanelMode & 120) && (Key == 6)) RoleOrderSelected(TPS);
	else if((m_PanelMode & 1) && (Key == 6)) HuntSelected(TPS);
	else if((m_PanelMode & 1) && (Key == 7)) DefendSelected(TPS);
	else if((m_PanelMode & 2) && (Key == 8)) SecureSelected(TPS);
	else if((m_PanelMode & 4) && ((!m_AutoPodUseKey0 && Key == 9) || (m_AutoPodUseKey0 && Key == 0))) ToggleAutoPods();
	else
	{
		char row[80]="";IFace_GetString("control.command.item2.text",row,sizeof(row));
		if(Key>=6 && Key<=8 && _stricmp(row,"Go To Nav")==0 && IFace_IsVisible("|CommandPanel.Command2") &&
			IncompatibleHuntSelection(GetLocalPlayerTeamNumber())) return;
		char cmd[64];
		sprintf_s(cmd, "control.command.item%d.trigger", Key);
		IFace_ConsoleCmd(cmd);
	}
	UpdateCommandPanel();
}

// MPI's native panel omits Hunt, which carries these three role orders.
// Validate the entire captured selection before changing any unit's order.
void UnitOrders::RoleOrderSelected(int TPS)
{
	if(!CanUseTacticalInput()) return;
	const int team = GetLocalPlayerTeamNumber();
	const auto selected = CaptureLocalSelection(team);
	VrvOrders::Command command = { VrvOrders::Role,team,0,0,0,m_PanelMode & 120,selected };
	const int accepted = ApplyTacticalOrder(command, TPS);
	if(accepted)
	{
		VrvLog("Role order: key 6, mask %d, %d selected", m_PanelMode, (int)selected.size());
		IFace_ConsoleCmd("control.command.cancel");
	}
}

int UnitOrders::StartRoleOrder(int Team, const std::vector<Handle> &Units, int Role, int TurretShare, int MedicMode)
{
	if(Team <= 0 || Team >= MAX_TEAMS || Units.empty() || (Role != 8 && Role != 16 && Role != 32 && Role != 64)) return 0;
	if(Role == 8 && TurretShare == 0) TurretShare = 50; // Native MPI role commands carry no local menu setting.
	if(Role == 8 && (TurretShare < 10 || TurretShare > 100)) return 0;
	if(Role == 16 && (MedicMode < 0 || MedicMode > HealAll::NUM_MODES)) return 0;
	std::set<Handle> seen;
	for(Handle h : Units)
	{
		if(!IsAround(h) || !IsAlive2(h) || IsPlayer(h) || GetTeamNum(h) != Team || !seen.insert(h).second) return 0;
		char cls[64] = ""; GetObjInfo(h, Get_GOClass, cls);
		if(!((Role == 8 && IsTurretCraft(h)) ||
			(Role == 16 && (IsClass(cls,"CLASS_SERVICE") || IsClass(cls,"CLASS_SERVICEH"))) ||
			(Role == 32 && (IsClass(cls,"CLASS_SCAVENGER") || IsClass(cls,"CLASS_SCAVENGERH"))) ||
			(Role == 64 && IsClass(cls,"CLASS_APC")))) return 0;
	}
	if(Role == 64) {
		// APC's native process need not retain CMD_HUNT until AiDispatch's
		// next update. The validated simulation request enters that owner now.
		if(!m_AirRaidHandler || !m_AirRaidOwner || GetCurWorld()!=0) return 0;
		const int accepted=m_AirRaidHandler(m_AirRaidOwner,Team,Units);
		if(accepted==static_cast<int>(Units.size())) for(Handle h:Units) m_Defense.Cancel(h);
		return accepted;
	}
	if(Role == 8) {
		if(vrv::orders::teamRules[Team].ready) vrv::orders::teamRules[Team].values[21]=TurretShare;
		else m_Defense.SetTurretDefendShare(TurretShare);
	}
	for(Handle h : Units)
	{
		if(Role == 16 && MedicMode > 0) m_Heal.SetTruckMode(h, MedicMode - 1);
		m_Waypoints.RemoveUnit(h);
		m_Defense.Cancel(h);
		SetCommand(h, CMD_HUNT, kPLAYER_PRIORITY);
	}
	return (int)Units.size();
}

int UnitOrders::ApplyTacticalOrder(const VrvOrders::Command &Command, int TPS)
{
	vrv::motion::Scope timing(vrv::motion::Phase::InputApply,vrv::motion::trace.Enabled()?GetCurWorld():-1,m_TurnCounter);
	if((TPS <= 0) || !vrv::hostpolicy::SessionEffective(vrv::hostpolicy::TacticalOrders)) return 0;
	switch(Command.action)
	{
	case VrvOrders::Hunt: return StartHuntOrder(Command.team,Command.units,Command.mode,TPS,Command.repair);
	case VrvOrders::Defend: return StartDefendOrder(Command.team,Command.units,Command.mode ? Command.mode : 100);
	case VrvOrders::Secure: return StartSecureOrder(Command.team,Command.units,Command.mode,Command.share);
	case VrvOrders::Role: return StartRoleOrder(Command.team,Command.units,Command.role,Command.share,Command.role == 16 ? Command.mode : 0);
	case VrvOrders::Follow: return StartFollowOrder(Command.team,Command.units);
	case VrvOrders::AutoDeploy:
		if(!vrv::recycler::Eligible(Command.team,Command.units) || PendingDeploys().size()>=16) return 0;
		PendingDeploys().push_back({Command.team,Command.units,m_TurnCounter+2});
		return static_cast<int>(Command.units.size());
	default: return 0;
	}
}

void UnitOrders::Execute(int TPS)
{
	vrv::motion::Scope timing(vrv::motion::Phase::Orders,vrv::motion::trace.Enabled()?GetCurWorld():-1,m_TurnCounter);
	const int timingWorld=vrv::motion::trace.Enabled()?GetCurWorld():-1;
	const auto inputTiming=vrv::motion::trace.Begin();
	if(GetCurWorld()==0) TracePhysicalMenuKeys();
	if(TPS <= 0)
		TPS = 10;
	m_LastTPS = TPS;
	const bool localInputs = !IsNetworkOn();
	const bool nativeNetwork=IsNetworkOn() && vrv::orders::engineStream.Active();
	const bool localAutomation = localInputs || (GetCurWorld()==0 && CanUseTacticalInput() && !nativeNetwork);
	// The engine's command dispatch only queues the tactical keys; the panel
	// and the orders stay here, after the UI state settles. No IFace call runs
	// inside the dispatch: re-entering the command machinery from its own
	// callback is what left both keys and mouse commands rejected in T-321.
	// World zero owns the simulation, so a queued key becomes an order on the
	// same turn the player pressed it.
	if(GetCurWorld()==0)
	{
		vrv::pilotretreat::BoardOffered();
		// The order was given from the panel's dispatch, where a cancel is
		// dropped: close the menu here, after the UI state has settled.
		FlushTacticalMenuClose();
		// Producer and tactical keys all use their pre-dispatch snapshot.
	}
	ApplyTacticalInput(TPS);
	ProcessSatelliteWaypoints(TPS);
	// The native UI timer owns the shared command rows. Simulation worlds
	// have different selection flags and cannot repaint that local panel.
	if(localAutomation) UpdateCommandPanel(false);
	if(GetCurWorld() == 0) UpdateBuildProgress();
	if(m_HealVars && (localInputs || GetCurWorld()==0)) ScreenEffects();
	PlayerJets(TPS);
	Shields(TPS);
	PocketServicePods(TPS);
	UntouchableStep(TPS);
	if(m_ReactiveGoto && localInputs)
	{
		if(IFace_GetInteger(kHUNT_VAR) != 0)
		{
			IFace_SetInteger(kHUNT_VAR, 0);
			PanelKey(6, TPS);
		}
		if(localInputs && (IFace_GetInteger(kFORCE_GOTO_VAR) != 0) && ((JetKeyState(0x10) & 0x8000) == 0))
		{
			IFace_SetInteger(kFORCE_GOTO_VAR, 0);
			m_ForceUntil = m_TurnCounter + (int)(kFORCE_WINDOW_SECONDS * TPS);
			VrvLog("Forced Go To: Ctrl+Space");
		}
		const int defendVar = localInputs ? IFace_GetInteger(kDEFEND_VAR) : 0;
		if(defendVar != 0)
		{
			IFace_SetInteger(kDEFEND_VAR, 0);
			m_Shift4Turn = m_TurnCounter;
			PanelKey(7, TPS);
		}
		const int secureVar = localInputs ? IFace_GetInteger(kSECURE_VAR) : 0;
		if(secureVar != 0)
		{
			IFace_SetInteger(kSECURE_VAR, 0);
			PanelKey(8, TPS);
		}
		const bool podTriggered = localInputs && (IFace_GetInteger(kPOD_VAR) != 0);
		if(podTriggered)
		{
			IFace_SetInteger(kPOD_VAR, 0);
			PanelKey(9, TPS);
		}
	}

	vrv::motion::trace.Timed(vrv::motion::Phase::OrdersInput,timingWorld,m_TurnCounter,inputTiming);
	// T-1083: fire in an APC's or a bomber's seat, sampled every turn (a click
	// can be shorter than kCHECK_TURNS); UpdateDrivable handles the press.
	if(m_ReactiveGoto && GetCurWorld() == 0) vrv::drivable::SampleTriggers();
	if((++m_TurnCounter % kCHECK_TURNS) != 0)
	{
		// T-1003: Walkers and Treaded repositioning must aim/fire every tick, not
		// every kCHECK_TURNS, so FireAt keeps torso/turret tracking continuously.
		m_Defense.HeavyMoveFire();
		m_Hunt.HeavyMoveFire();
		HeavyMoveFire();
		return;
	}
	if(!localInputs)
	{
		// Preserve native queue/command shortcuts in MP. Console triggers
		// enter the engine's synchronized order stream; no DLL order is given.
		const char *flags[] = { kDEFEND_VAR, kSECURE_VAR, kHUNT_VAR };
		const char *commands[] = { "control.command.item7.trigger", "control.command.item8.trigger", "control.command.item6.trigger" };
		for(int i = 0; !CanUseTacticalInput() && i < 3; ++i)
			if(IFace_GetInteger(flags[i]) != 0)
			{
				IFace_SetInteger(flags[i], 0);
				IFace_ConsoleCmd(commands[i]);
			}
		IFace_SetInteger(kPOD_VAR, 0); // Network pod transport is still pending.
		// Forced movement is consumed at the UI boundary and replayed natively.
	}

	// Refresh medic assignments and retreat state before hunters choose resupply.
	{
		vrv::motion::Scope phase(vrv::motion::Phase::Heal,timingWorld,m_TurnCounter);
		m_Heal.Execute(m_TurnCounter, TPS, m_Defense);
	}
	if(m_ReactiveGoto)
	{
		{
			vrv::motion::Scope phase(vrv::motion::Phase::FreePods,timingWorld,m_TurnCounter);
			FreeServicePods(TPS);
			FreeArmoryScouts(TPS);
		}
		const auto targetingTiming=vrv::motion::trace.Begin();
		if(localAutomation && m_MenuOptions)
		{
			Options(TPS);
			PersistMenuPreferences();
		}
		if(GetCurWorld() == 0 && m_ParallelScrap >= 0)
			vrv::parallelscrap::ApplyLive(GetModuleHandleW(nullptr), m_ParallelScrap != 0);
		if(m_TurnCounter % TPS < kCHECK_TURNS) {
			UpdateBaseNav();
			UpdateIdleAutoDefend(TPS);
		}
		if(m_TurnCounter % ((TPS + 1) / 2 > 0 ? (TPS + 1) / 2 : 1) < kCHECK_TURNS) {
			EnforceArcNoMorph(TPS);
		}
		const int localTeam = GetLocalPlayerTeamNumber();
		for(int team = 1; team < MAX_TEAMS; ++team)
		{
			if(!IsHumanTeam(team))
				continue;
			UpdatePickMeUp(team, TPS);
		}
		if(GetCurWorld() == 0)
		{
			UpdateDrivable(TPS);
			UpdateRigMenu(TPS);
		}
		if(localInputs || GetCurWorld()==0)
			for(int team=1;team<MAX_TEAMS;++team) if(IsHumanTeam(team)) UpdateScoutPaint(team,TPS);
		// The player's target is set on this machine alone (SetUserTarget is
		// no lockstep input): with other players each machine would pick its
		// own player's target only, and their weapons would part.
		if(CanUseTacticalInput() && (!IsNetworkOn() || GetCurWorld()==0))
			UpdateAutoTarget(localTeam, TPS);
		if((m_TurnCounter % TPS) < kCHECK_TURNS)
			UpdatePodHint(localTeam);
		vrv::motion::trace.Timed(vrv::motion::Phase::Targeting,timingWorld,m_TurnCounter,targetingTiming);
		{
			vrv::motion::Scope phase(vrv::motion::Phase::NewUnits,timingWorld,m_TurnCounter);
			StartNewUnits(TPS);
		}
		// A local game adopts in every world it runs; a network game adopts in
		// the lockstep world only, where each peer sees the same native
		// CMD_HUNT and the same synchronized craft state.
		if(localInputs || (GetCurWorld() == 0)) AdoptHunts(TPS);
		// The controller consumes saved world state, never local input. Existing
		// host-created jobs must also progress after a subsequent player joins.
		m_Hunt.Execute(m_TurnCounter, TPS, m_Defense, false, &m_Heal);
		if((m_TurnCounter % (3 * TPS)) < kCHECK_TURNS)
		{
			vrv::motion::Scope phase(vrv::motion::Phase::GroupRefresh,timingWorld,m_TurnCounter);
			// Ensure all human-team fighters (including loaded saves or >128 total map units)
			// are registered in m_Fighter, and consolidate split groups if StackGroups is on.
			static std::vector<Handle> allH;
			size_t nAll = 0;
			GetAllGameObjectHandles(nAll, NULL);
			if(nAll > 0)
			{
				allH.resize(nAll);
				if(GetAllGameObjectHandles(nAll, &allH[0]))
				{
					// A fighter's slot index sets its hunter scan phase, so
					// registration order may not follow this peer's scan
					// order. Shared object sequence first, slot bits last.
					std::sort(allH.begin(), allH.begin() + nAll, [](Handle a, Handle b) {
						const unsigned sa = static_cast<unsigned>(a) & 0xfffffu, sb = static_cast<unsigned>(b) & 0xfffffu;
						return (sa != sb) ? (sa < sb) : (a < b);
					});
					for(size_t i = 0; i < nAll; ++i)
					{
						const Handle oh = allH[i];
						if(!IsCraftButNotPerson(oh) || !IsAlive2(oh) || !IsHumanTeam(GetTeamNum(oh)))
							continue;
						char cls[64] = "";
						GetObjInfo(oh, Get_GOClass, cls);
						if(IsFighterClass(cls))
							RegisterFighter(oh, cls);
						else if(IsClass(cls, "CLASS_SERVICE") || IsClass(cls, "CLASS_SERVICEH"))
							m_Heal.AddObject(oh, cls); // CPU medics use AiDispatch.
						// The starting force predates SetupPlayer, so AddObject could
						// not yet identify its human team: it starts its job here.
						if(m_TurnCounter <= kNEW_UNIT_START_SECONDS * TPS)
							QueueStartingUnit(oh, cls);
					}
				}
			}
			// Consolidate split groups only when StackGroups is on.
			{
				for(int team = 1; team < MAX_TEAMS; ++team)
				{
					if(IsHumanTeam(team) && !vrv::orders::TeamValue(team,4,m_Tail.settings.StackGroups?0:1))
						ConsolidateGroups(team);
				}
			}
		}
		// Ctrl down now, or pressed since the last look.
		if(localInputs && ((GetAsyncKeyState(kVK_CONTROL) & 0x8001) != 0))
			m_CtrlSeen = m_TurnCounter;
		const auto fightersTiming=vrv::motion::trace.Begin();
		for(int f = 0; f < m_NumFighters; ++f)
		{
			if(m_Fighter[f] == 0)
				continue;
			if(!IsAround(m_Fighter[f]))
			{
				m_Fighter[f] = 0;
				continue;
			}
			const Handle fh = m_Fighter[f];

			// The player flies it now (jumped in from another craft): never an
			// order of ours (seen in play: "Go To" again and again in the
			// message box while the player's craft was low on health).
			if(IsPlayer(fh))
			{
				m_FighterInGoto[f] = 0;
				m_FighterForced[f] = 0;
				m_HuntRepairSpot[f] = 0;
				m_HuntFlankUntil[f] = 0;
				continue;
			}
			if(m_Hunt.HasJob(fh)) continue;
			const int fteam = GetTeamNum(fh);
			if(IsHumanTeam(fteam) && IsAlive2(fh))
			{
				if(UpdateFighterResupply(f, TPS) || UpdateBaseReturn(f)) continue;
				const int fcmd = GetCurrentCommand(fh);
				if((fcmd != CMD_RESCUE) && (fcmd != CMD_GET_REPAIR) && (fcmd != CMD_GET_RELOAD) && (m_HuntRepairSpot[f] == 0))
				{
					m_FighterPrevCmd[f] = fcmd;
					m_FighterPrevWho[f] = GetCurrentWho(fh);
					const Vector w = GetCurrentCommandWhere(fh);
					m_FighterPrevX[f] = w.x;
					m_FighterPrevZ[f] = w.z;
				}
				if(m_Waypoints.HasActiveQueue(fh) || (m_HuntRepairSpot[f] != 0) || (fcmd == CMD_GET_REPAIR) || (fcmd == CMD_GET_RELOAD))
				{
					m_FighterInGoto[f] = 0;
					m_FighterForced[f] = 0;
				}
				else if(!m_Defense.HasJob(fh))
					UpdateFighter(f, TPS);
			}
		}
		while((m_NumFighters > 0) && (m_Fighter[m_NumFighters - 1] == 0))
			--m_NumFighters;
		vrv::motion::trace.Timed(vrv::motion::Phase::Fighters,timingWorld,m_TurnCounter,fightersTiming);
		if((m_TurnCounter % (5 * kCHECK_TURNS)) == 0)
			LogPanel();
	}
	HeavyMoveFire();
	// Hunters look around once a second each, spread over the turns.
	{
		vrv::motion::Scope phase(vrv::motion::Phase::HunterUpdate,timingWorld,m_TurnCounter);
		const int checksPerSecond = (TPS > kCHECK_TURNS) ? (TPS / kCHECK_TURNS) : 1;
		const int check = m_TurnCounter / kCHECK_TURNS;
		for(int f = 0; f < m_NumFighters; ++f)
		{
			if((m_Fighter[f] == 0) || (((check + f) % checksPerSecond) != 0))
				continue;
			if(!IsAround(m_Fighter[f]))
			{
				m_HuntTarget[f] = 0;
				continue;
			}
			if(IsPlayer(m_Fighter[f]))
			{
				m_HuntRepairSpot[f] = 0;
				continue;
			}
			if(!m_HuntRepairSpot[f] && IsAlive2(m_Fighter[f]) &&
				!m_Hunt.HasJob(m_Fighter[f]) && !m_Waypoints.HasActiveQueue(m_Fighter[f]))
				UpdateHunter(f, TPS);
		}
	}

	const auto scavTiming=vrv::motion::trace.Begin();
	AssignPools();
	for(int s = 0; s < m_NumScavs; ++s)
	{
		if(m_Scav[s] == 0)
			continue;
		if(!IsAround(m_Scav[s]))
		{
			m_Scav[s] = 0;
			m_ScavPool[s] = -1;
			continue;
		}
		UpdateScav(s, TPS);
	}
	while((m_NumScavs > 0) && (m_Scav[m_NumScavs - 1] == 0))
		--m_NumScavs;
	vrv::motion::trace.Timed(vrv::motion::Phase::Scavengers,timingWorld,m_TurnCounter,scavTiming);

	// The shared automation settings also apply to defenders in MPI.
	m_Defense.SetRepairRatio((m_ReactiveGoto && vrv::hostpolicy::SessionEffective(vrv::hostpolicy::AutoRepair)) ? (m_Tail.settings.RepairPercent / 100.0f) : 0.0f);
	m_Defense.SetQuiet(Quiet());
	m_Defense.SetDefendDepth(m_DefendDeepness); // turrets Secure Pools sends to Defend
	{
		vrv::motion::Scope phase(vrv::motion::Phase::Defense,timingWorld,m_TurnCounter);
		m_Defense.Execute(m_TurnCounter, TPS);
	}
	vrv::motion::Scope automationTiming(vrv::motion::Phase::Automation,timingWorld,m_TurnCounter);
	if(m_ReactiveGoto && localAutomation)
	{
		AutoPods(TPS);
		AutoBuildDone();
		AutoPodDone();
		if((m_TurnCounter % (kCHECK_TURNS * ((TPS > kCHECK_TURNS) ? (TPS / kCHECK_TURNS) : 1))) == 0)
			AutoBuildStep(TPS);
	}
	if(m_ReactiveGoto && nativeNetwork && GetCurWorld()==0) NetworkAutomationStep(TPS);
	// This loop depends on synchronized unit orders and world state only.
	if(m_ReactiveGoto && !m_LeaveNewUnits)
		ScavAutonomy(TPS);
	if(GetCurWorld() == 0)
	{
		std::vector<vrv::retreatboost::TripGoal> retreatTrips;
		const auto addSpotTrip = [&](Handle unit, Handle spot, bool fallbackWhere, float fbX, float fbZ) {
			if(!unit || !IsAround(unit) || !IsAlive2(unit) || IsPlayer(unit)) return;
			vrv::retreatboost::TripGoal tg;
			tg.seq = static_cast<std::uint32_t>(unit) & 0xfffffu;
			if(spot && (spot != unit) && IsAround(spot))
			{
				Vector sp; GetPosition(spot, sp);
				tg.goalX = sp.x; tg.goalZ = sp.z; tg.hasGoal = true;
			}
			else if(fallbackWhere && std::isfinite(fbX) && std::isfinite(fbZ) &&
				(std::fabs(fbX) > 0.01f || std::fabs(fbZ) > 0.01f))
			{
				tg.goalX = fbX; tg.goalZ = fbZ; tg.hasGoal = true;
			}
			retreatTrips.push_back(tg);
		};
		std::vector<std::pair<Handle, Handle>> defTrips;
		m_Defense.CollectRetreatTrips(defTrips);
		for(const auto &dt : defTrips)
			addSpotTrip(dt.first, dt.second, false, 0.0f, 0.0f);
		m_Hunt.ForEachRepairTrip([&](Handle unit, Handle spot, const Vector &goal) {
			addSpotTrip(unit, spot, true, goal.x, goal.z);
		});
		m_Heal.ForEachRetreatTruck(m_TurnCounter, [&](Handle unit, float gx, float gz) {
			addSpotTrip(unit, 0, true, gx, gz);
		});
		for(int f = 0; f < m_NumFighters; ++f)
			if(m_Fighter[f] && (m_HuntRepairSpot[f] != 0))
				addSpotTrip(m_Fighter[f], m_HuntRepairSpot[f], false, 0.0f, 0.0f);
		for(int s = 0; s < m_NumScavs; ++s)
			if(m_Scav[s] && (m_Tail.scavAuto[s] == SCAV_REPAIR))
				addSpotTrip(m_Scav[s], 0, false, 0.0f, 0.0f);
		vrv::retreatboost::SetOrdersTrips(std::move(retreatTrips));
	}
}

bool UnitOrders::IsAutonomousOrder(Handle h, int Cmd, Handle Who, bool IncludeOwner) const
{
	if((h == 0) || !IsAround(h))
		return false;
	if(m_Defense.IsAutonomousOrder(h, Cmd, Who))
		return true;
	if(m_Hunt.Owns(h, Cmd, Who)) return true;
	if(m_Heal.IsAutonomousOrder(h, Cmd))
		return true;
	if(IncludeOwner && m_OwnerCheck && m_OwnerCheck(m_Owner, h, Cmd, Who))
		return true;
	for(int f = 0; f < m_NumFighters; ++f)
	{
		if(m_Fighter[f] != h)
			continue;
		if(m_HuntRepairSpot[f] && (Cmd == CMD_GO || Cmd == CMD_GET_REPAIR || Cmd == CMD_GET_RELOAD))
			return true;
		if(m_FighterInGoto[f] == kGOTO_FIGHTING)
		{
			if((Cmd == CMD_NONE) || ((Cmd == CMD_ATTACK) && (Who == m_FighterTarget[f])))
				return true;
		}
		if(m_Tail.huntOn[f])
		{
			if((Cmd == CMD_HUNT) || (Cmd == CMD_NONE) || (Cmd == CMD_GET_REPAIR) || (Cmd == CMD_GET_RELOAD) ||
				(Cmd == CMD_MORPH_SETUNDEPLOYED) || (Cmd == CMD_MORPH_UNLOCK))
				return true;
			if((Cmd == CMD_GO) && ((m_HuntDriven[f] == 2) || (m_HuntFlankUntil[f] != 0) || (m_HuntRepairSpot[f] != 0)))
				return true;
			if((Cmd == CMD_ATTACK) && ((Who == m_HuntTarget[f]) || (m_HuntTarget[f] == 0) ||
				((Who != 0) && IsAround(Who) && (DistanceTo(h, Who) <= kHUNT_SCAN_RANGE))))
				return true;
		}
		break;
	}
	for(int s = 0; s < m_NumScavs; ++s)
	{
		if(m_Scav[s] != h)
			continue;
		if((m_ScavPool[s] >= 0) && ((Cmd == CMD_GO) || (Cmd == CMD_DEPLOY) || (Cmd == CMD_UNDEPLOY) || (Cmd == CMD_NONE)))
			return true;
		if((m_Tail.scavAuto[s] == SCAV_REPAIR) && ((Cmd == CMD_GO) || (Cmd == CMD_GET_REPAIR) || (Cmd == CMD_NONE)))
			return true;
		break;
	}
	return false;
}

void UnitOrders::RestorePreviousOrder(Handle h)
{
	if((h == 0) || !IsAround(h))
		return;
	if(m_Defense.RestoreDefendOrder(h))
		return;
	if(m_Hunt.Restore(h)) return;
	for(int f = 0; f < m_NumFighters; ++f)
	{
		if(m_Fighter[f] != h)
			continue;
		if(m_Tail.huntOn[f])
		{
			SetCommand(h, CMD_HUNT, kPLAYER_PRIORITY);
			return;
		}
		if(m_FighterInGoto[f])
		{
			ResumeGoto(f);
			return;
		}
		const int prev = m_FighterPrevCmd[f];
		const Handle who = m_FighterPrevWho[f];
		if((prev == CMD_ATTACK) && (who != 0) && IsAround(who))
		{
			Attack(h, who, kPLAYER_PRIORITY);
			return;
		}
		if(((prev == CMD_DEFEND) || (prev == CMD_FOLLOW)) && (who != 0) && IsAround(who))
		{
			Defend2(h, who, kPLAYER_PRIORITY);
			return;
		}
		if(prev == CMD_GO)
		{
			Goto(h, SafeGroundNear(m_FighterPrevX[f], m_FighterPrevZ[f], 20.0f), kPLAYER_PRIORITY);
			return;
		}
		break;
	}
	for(int s = 0; s < m_NumScavs; ++s)
	{
		if(m_Scav[s] != h)
			continue;
		if(m_ScavPool[s] >= 0)
			SendToPool(s, m_ScavPool[s]);
		else
			SetCommand(h, CMD_SCAVENGE, kPLAYER_PRIORITY);
		return;
	}
	char objClass[64] = "";
	GetObjInfo(h, Get_GOClass, objClass);
	if(IsClass(objClass, "CLASS_SERVICE") || IsClass(objClass, "CLASS_SERVICEH"))
	{
		SetCommand(h, CMD_HUNT, kPLAYER_PRIORITY);
		return;
	}
	Stop(h, kPLAYER_PRIORITY);
}

// Pick Me Up: a whole or healthy craft goes for the player before a
// barely-alive one, however close the wreck is; the lower floor is only
// used when the group has nothing above it.
static const float kPICKUP_HEALTHY = 0.7f;
static const float kPICKUP_MIN = 0.4f;

// Smart Pick Me Up (CMD_RESCUE): when a group of 2+ units gets CMD_RESCUE,
// only the single best unit keeps CMD_RESCUE and comes to pick up the player;
// all other units in the group immediately resume their previous orders/jobs.
void UnitOrders::UpdatePickMeUp(int Team, int TPS)
{
	const Handle player = GetPlayerHandle(Team);
	if(player == 0)
		return;
	static std::vector<Handle> handles;
	if(!vrv::worldindex::CopyHandles(handles, [](size_t &c, Handle *p) { return GetAllGameObjectHandles(c, p); }))
		return;
	const size_t count = handles.size();
	const auto before = [](Handle a, Handle b) {
		const unsigned sa = static_cast<unsigned>(a) & 0xfffffu, sb = static_cast<unsigned>(b) & 0xfffffu;
		return (sa != sb) ? (sa < sb) : (a < b);
	};
	std::vector<Handle> rescue;
	rescue.reserve(16);
	for(size_t i = 0; i < count; ++i)
	{
		const Handle h = handles[i];
		if((h == player) || (GetTeamNum(h) != Team) || !IsCraftButNotPerson(h) || !IsAlive2(h))
			continue;
		if(GetCurrentCommand(h) == CMD_RESCUE)
			rescue.push_back(h);
	}
	std::sort(rescue.begin(), rescue.end(), before);
	if(rescue.size() > 64) rescue.resize(64);
	const int numRescue = static_cast<int>(rescue.size());
	if(numRescue == 0)
	{
		if((m_RescueUnit[Team] != 0) && (m_TurnCounter > m_RescueWindowUntil[Team]))
			m_RescueUnit[Team] = 0;
		return;
	}
	if(numRescue == 1)
	{
		const Handle only = rescue[0];
		if((m_RescueUnit[Team] != 0) && (m_RescueUnit[Team] != only) && IsAround(m_RescueUnit[Team]) &&
			(GetCurrentCommand(m_RescueUnit[Team]) == CMD_RESCUE))
		{
			if(m_TurnCounter <= m_RescueWindowUntil[Team])
			{
				RestorePreviousOrder(only);
				return;
			}
			RestorePreviousOrder(m_RescueUnit[Team]);
		}
		m_RescueUnit[Team] = only;
		m_RescueWindowUntil[Team] = m_TurnCounter + TPS;
		return;
	}
	// 2+ units on CMD_RESCUE: pick the single best unit for the player.
	Vector ppos;
	GetPosition(player, ppos);
	Handle best = 0;
	float bestScore = 1.0e30f;
	std::vector<int> tier(rescue.size(), 0);
	int bestTier = 0;
	for(int i = 0; i < numRescue; ++i)
	{
		const float health = GetHealth(rescue[i]);
		tier[i] = (health >= kPICKUP_HEALTHY) ? 2 : (health >= kPICKUP_MIN) ? 1 : 0;
		if(tier[i] > bestTier)
			bestTier = tier[i];
	}
	if((m_RescueUnit[Team] != 0) && (m_TurnCounter <= m_RescueWindowUntil[Team]))
	{
		for(int i = 0; i < numRescue; ++i)
			if((rescue[i] == m_RescueUnit[Team]) && (tier[i] == bestTier))
				best = m_RescueUnit[Team];
	}
	if(best == 0)
	{
		for(int i = 0; i < numRescue; ++i)
		{
			const Handle h = rescue[i];
			if(tier[i] < bestTier)
				continue; // a barely-alive craft never drives off while a whole one can go
			char objClass[64] = "";
			GetObjInfo(h, Get_GOClass, objClass);
			Vector upos;
			GetPosition(h, upos);
			float score = DistanceXZ(upos, ppos);
			if(IsFighterClass(objClass))
				score -= 400.0f;
			if(IsClass(objClass, "CLASS_HOVER") || IsClass(objClass, "CLASS_ASSAULTHOVER"))
				score -= 90.0f;
			score -= GetHealth(h) * 120.0f;
			if((best == 0) || (score < bestScore) || ((score == bestScore) && before(h, best)))
			{
				best = h;
				bestScore = score;
			}
		}
	}
	m_RescueUnit[Team] = best;
	m_RescueWindowUntil[Team] = m_TurnCounter + TPS;
	for(int i = 0; i < numRescue; ++i)
	{
		if(rescue[i] == best)
			continue;
		RestorePreviousOrder(rescue[i]);
		VrvLog("Pick Me Up: group rescue keeps unit %d, restores unit %d", best, rescue[i]);
	}
}

// ---------------------------------------------------------------- T-1081
// Drivable constructors, APCs, bombers, artillery and service trucks
// (DrivableCraft.h). The orders change the game in world 0 only, from the VRV
// order stream in a network game; the build list is this machine's UI.

static const char *DrivableName(Handle h, char *out, size_t size)
{
	char cfg[64] = "";
	out[0] = '\0';
	if(h && GetObjInfo(h, Get_CFG, cfg) && cfg[0]) vrv::drivable::UnitName(cfg, out, size);
	if(!out[0]) strcpy_s(out, size, "The craft");
	return out;
}

void UnitOrders::RequestPickup(int TPS)
{
	const Handle craft = m_PickupOffer;
	const int team = GetLocalPlayerTeamNumber();
	if(!craft || !IsAround(craft) || !IsAlive2(craft) || GetTeamNum(craft) != team || IsPlayer(craft)) return;
	if(IsNetworkOn() && vrv::orders::engineStream.Active())
	{
		const int sequence = craft & 0xFFFFF;
		if(!sequence || GetHandle(sequence) != craft) return;
		if(!vrv::orders::stream.Queue({ kDRIVABLE_PICKUP_TAG, sequence })) ShowVrvMessage("VRV command queue is full; retry the order.");
		return;
	}
	ApplyPickup(team, craft, TPS);
}

void UnitOrders::ApplyPickup(int Team, Handle Craft, int TPS)
{
	if(GetCurWorld() != 0) return;
	const bool ok = vrv::drivable::StartPickup(Team, Craft, m_TurnCounter, TPS);
	VrvLog("Pick Me Up: team %d craft %d %s", Team, Craft, ok ? "on its way" : "refused");
	if(Team != GetLocalPlayerTeamNumber()) return;
	char name[64], text[128];
	DrivableName(Craft, name, sizeof(name));
	sprintf_s(text, ok ? "Pick Me Up: %s is on its way." : "Pick Me Up: %s cannot come.", name);
	ShowVrvMessage(text);
}

void UnitOrders::ApplyRigBuild(int Team, Handle Rig, int Item, int TPS)
{
	if(GetCurWorld() != 0) return;
	using namespace vrv::drivable;
	Offer offers[kITEMS];
	const bool known = Rig && IsAround(Rig) && Item >= 1 && Item <= kITEMS && Offers(Rig, Team, offers) > 0;
	RigJob made;
	const StartResult result = FindRepair(Rig) || FindDemolition(Rig) ? BUSY : Start(Team, Rig, Item, m_TurnCounter, TPS, &made);
	VrvLog("Rig build: team %d rig %d item %d result %d odf %s engine %d seconds %.1f paid %d", Team, Rig, Item,
		static_cast<int>(result), known ? offers[Item - 1].odf : "-", result == STARTED ? made.native : -1,
		result == STARTED ? made.seconds : 0.0f, result == STARTED ? made.cost : 0);
	m_RigMenuRefresh = 0;
	if(Team != GetLocalPlayerTeamNumber() || result == NO_RIG) return;
	const char *name = known && offers[Item - 1].listed ? offers[Item - 1].name : "That slot";
	char text[160] = "";
	switch(result)
	{
	case STARTED: sprintf_s(text, "Building %s: %d scrap paid.", name, made.cost); break;
	case NO_ITEM: sprintf_s(text, "This constructor has nothing on key %d.", Item % 10); break;
	case LOCKED: sprintf_s(text, "%s is not available yet.", name); break;
	case NO_SCRAP: sprintf_s(text, "Not enough scrap: %s costs %d.", name, known ? offers[Item - 1].cost : 0); break;
	case NO_ROOM: sprintf_s(text, "No room ahead for %s: drive on to flat, empty ground.", name); break;
	case BUSY: strcpy_s(text, "The constructor is already building."); break;
	case FULL: strcpy_s(text, "Too many buildings under construction."); break;
	case REFUSED: sprintf_s(text, "%s cannot be built now: power, prerequisites or scrap.", name); break;
	default: break;
	}
	if(text[0]) ShowVrvMessage(text);
}

// The constructor's own voice when a repair begins: unused lines of the stock
// ISDF and Scion constructors (owner's pick, T-1081). Local sound only.
static void RepairVoice(Handle Rig)
{
	char cfg[64] = "";
	const bool scion = Rig && GetObjInfo(Rig, Get_CFG, cfg) && (cfg[0] == 'f' || cfg[0] == 'F');
	const char *wav = scion ? "fvcons06.wav" : "ivcons07.wav";
	if(DoesFileExist(wav)) AudioMessage(wav);
}

// In a network game a Repair order goes through the VRV order stream (true);
// false: apply it at once.
static bool StreamRepairOrder(Handle Rig, Handle Target)
{
	if(!IsNetworkOn() || !vrv::orders::engineStream.Active()) return false;
	const int rig = Rig & 0xFFFFF, target = Target & 0xFFFFF;
	if(!rig || !target || GetHandle(rig) != Rig || GetHandle(target) != Target) return true;
	if(!vrv::orders::stream.Queue({ kDRIVABLE_REPAIR_TAG, rig, target })) ShowVrvMessage("VRV command queue is full; retry the order.");
	return true;
}

// Row 7 Repair on the selected AI constructor.
void UnitOrders::RequestRepair(int TPS)
{
	const Handle rig = m_RepairOffer;
	const int team = GetLocalPlayerTeamNumber();
	if(!rig || !IsAround(rig) || !IsAlive2(rig) || GetTeamNum(rig) != team || IsPlayer(rig)) return;
	const Handle target = vrv::drivable::PickRepairTarget(team, rig);
	if(!target) { ShowVrvMessage("Repair: no damaged building here. Target one (T) or look at it."); return; }
	if(!StreamRepairOrder(rig, target) && CanUseTacticalInput()) ApplyRepair(team, rig, target, TPS);
}

// F on the list of the constructor this machine's player drives.
void UnitOrders::RequestOwnRigRepair(int TPS)
{
	const int team = GetLocalPlayerTeamNumber();
	const Handle rig = team > 0 && team < MAX_TEAMS ? GetPlayerHandle(team) : 0;
	if(!rig || vrv::drivable::KindOf(rig) != vrv::drivable::RIG) return;
	const Handle target = vrv::drivable::PickRepairTarget(team, rig);
	if(!target) { ShowVrvMessage("Repair: no damaged building here. Target one (T) or look at it."); return; }
	if(!StreamRepairOrder(rig, target) && CanUseTacticalInput()) ApplyRepair(team, rig, target, TPS);
}

void UnitOrders::ApplyRepair(int Team, Handle Rig, Handle Target, int TPS)
{
	if(GetCurWorld() != 0) return;
	using namespace vrv::drivable;
	const int price = IsAround(Target) ? RepairCost(Target) : 0;
	RepairNote began{};
	const RepairResult result = FindJob(Rig) ? REPAIR_BUSY : OrderRepair(Team, Rig, Target, m_TurnCounter, TPS, &began);
	VrvLog("Repair: team %d rig %d target %d result %d price %d scrap now %d", Team, Rig, Target, static_cast<int>(result), price, GetScrap(Team));
	m_RigMenuRefresh = 0;
	if(Team != GetLocalPlayerTeamNumber()) return;
	char name[64], text[160] = "";
	DrivableName(Target, name, sizeof(name));
	switch(result)
	{
	case REPAIR_STARTED: sprintf_s(text, "Repair initiated: %s, %d scrap.", name, began.cost); RepairVoice(Rig); break;
	case REPAIR_COMING: sprintf_s(text, "Repair: the constructor is on its way to %s (about %d scrap).", name, price); break;
	case REPAIR_NO_TARGET: strcpy_s(text, "Repair: that is not a friendly building."); break;
	case REPAIR_WHOLE: sprintf_s(text, "Repair: %s is not damaged.", name); break;
	case REPAIR_TOO_FAR: sprintf_s(text, "Repair: get within %.0f m of %s.", kREPAIR_REACH, name); break;
	case REPAIR_NO_SCRAP: sprintf_s(text, "Not enough scrap: repairing %s costs %d.", name, price); break;
	case REPAIR_BUSY: strcpy_s(text, "Repair: the constructor is busy, or another one repairs that building."); break;
	case REPAIR_FULL: strcpy_s(text, "Repair: too many repairs under way."); break;
	default: break;
	}
	if(text[0]) ShowVrvMessage(text);
}

// Z (Action 1) or X (2) on the list of the constructor this machine's player
// drives: the building goes in the order, picked here (DrivableCraft.h).
void UnitOrders::RequestOwnRigStructure(int Action, int TPS)
{
	using namespace vrv::drivable;
	const int team = GetLocalPlayerTeamNumber();
	const Handle rig = team > 0 && team < MAX_TEAMS ? GetPlayerHandle(team) : 0;
	if(!rig || KindOf(rig) != RIG || (Action != 1 && Action != 2)) return;
	const Handle target = Action == 1 ? PickUpgradeTarget(team, rig) : PickDemolishTarget(team, rig);
	if(!target)
	{
		ShowVrvMessage(Action == 1 ? "Upgrade: target one of your buildings that upgrades (T) or look at it."
			: "Demolish: target one of your buildings (T) or look at it.");
		return;
	}
	if(IsNetworkOn() && vrv::orders::engineStream.Active())
	{
		const int r = rig & 0xFFFFF, b = target & 0xFFFFF;
		if(r && b && GetHandle(r) == rig && GetHandle(b) == target &&
			!vrv::orders::stream.Queue({ kDRIVABLE_STRUCTURE_TAG, Action, r, b }))
			ShowVrvMessage("VRV command queue is full; retry the order.");
		return;
	}
	if(CanUseTacticalInput()) ApplyRigStructure(team, rig, target, Action, TPS);
}

void UnitOrders::ApplyRigStructure(int Team, Handle Rig, Handle Target, int Action, int TPS)
{
	if(GetCurWorld() != 0) return;
	using namespace vrv::drivable;
	char name[64] = "", text[160] = "";
	if(Target && IsAround(Target)) DrivableName(Target, name, sizeof(name));
	else strcpy_s(name, "That building");
	const bool local = Team == GetLocalPlayerTeamNumber();
	if(Action == 1)
	{
		RigJob made;
		char up[48] = "", upName[48] = "";
		int price = 0;
		UpgradeOf(Target, up, &price);
		const UpgradeResult result = OrderUpgrade(Team, Rig, Target, m_TurnCounter, TPS, &made);
		VrvLog("Rig upgrade: team %d rig %d target %d result %d odf %s paid %d seconds %.1f scrap now %d", Team, Rig, Target,
			static_cast<int>(result), up[0] ? up : "-", result == UPGRADE_STARTED ? made.cost : 0,
			result == UPGRADE_STARTED ? made.seconds : 0.0f, GetScrap(Team));
		m_RigMenuRefresh = 0;
		if(!local || result == UPGRADE_NO_RIG) return;
		if(up[0]) UnitName(up, upName, sizeof(upName));
		switch(result)
		{
		case UPGRADE_STARTED: sprintf_s(text, "Upgrading %s to %s: %d scrap paid.", name, upName, made.cost); break;
		case UPGRADE_NO_TARGET: strcpy_s(text, "Upgrade: that is not one of your buildings."); break;
		case UPGRADE_NONE: sprintf_s(text, "%s has no upgrade.", name); break;
		case UPGRADE_UNDEPLOYED: strcpy_s(text, "Deploy the constructor to upgrade."); break;
		case UPGRADE_TOO_FAR: sprintf_s(text, "Upgrade: get within %.0f m of %s.", kREPAIR_REACH, name); break;
		case UPGRADE_NO_SCRAP: sprintf_s(text, "Not enough scrap: upgrading %s costs %d.", name, price); break;
		case UPGRADE_BUSY: strcpy_s(text, "Upgrade: the constructor or that building is busy."); break;
		case UPGRADE_FULL: strcpy_s(text, "Too many buildings under construction."); break;
		case UPGRADE_REFUSED: sprintf_s(text, "%s cannot be upgraded now: power, prerequisites or scrap.", name); break;
		default: break;
		}
	}
	else
	{
		Demolition made;
		const DemolishResult result = OrderDemolish(Team, Rig, Target, m_TurnCounter, TPS, &made);
		const int seconds = result == DEMOLISH_STARTED && TPS > 0 ? (made.done - made.started + TPS - 1) / TPS : 0;
		VrvLog("Rig demolish: team %d rig %d target %d result %d value %d seconds %d shown %d", Team, Rig, Target,
			static_cast<int>(result), result == DEMOLISH_STARTED ? made.value : 0, seconds, result == DEMOLISH_STARTED ? made.shown : 0);
		m_RigMenuRefresh = 0;
		if(!local || result == DEMOLISH_NO_RIG) return;
		switch(result)
		{
		case DEMOLISH_STARTED: sprintf_s(text, "Demolishing %s: %d scrap back in %d s.", name, made.value, seconds); break;
		case DEMOLISH_NO_TARGET: strcpy_s(text, "Demolish: that is not one of your buildings."); break;
		case DEMOLISH_LOCKED: sprintf_s(text, "%s cannot be demolished.", name); break;
		case DEMOLISH_UNDEPLOYED: strcpy_s(text, "Deploy the constructor to demolish."); break;
		case DEMOLISH_TOO_FAR: sprintf_s(text, "Demolish: get within %.0f m of %s.", kREPAIR_REACH, name); break;
		case DEMOLISH_BUSY: strcpy_s(text, "Demolish: the constructor or that building is busy."); break;
		case DEMOLISH_FULL: strcpy_s(text, "Demolish: too many under way."); break;
		default: break;
		}
	}
	if(text[0]) ShowVrvMessage(text);
}

void UnitOrders::UpdateDrivable(int TPS)
{
	if(GetCurWorld() != 0 || TPS <= 0) return;
	using namespace vrv::drivable;
	const int local = GetLocalPlayerTeamNumber();
	const auto pickupNote = [local](const Note &note)
	{
		char name[64], text[128] = "";
		VrvLog("Pick Me Up: team %d craft %d event %d", note.team, note.craft, static_cast<int>(note.event));
		if(note.team != local) return;
		DrivableName(note.craft, name, sizeof(name));
		if(note.event == EV_PICKUP_GAVE_UP) sprintf_s(text, "Pick Me Up: %s could not reach you.", name);
		else if(note.event == EV_PICKUP_LOST) strcpy_s(text, "Pick Me Up: the craft was lost.");
		if(text[0]) ShowVrvMessage(text);
	};
	UpdatePickups(m_TurnCounter, TPS, pickupNote);
	for(int team = 1; team < MAX_TEAMS; ++team)
	{
		if(!IsHumanTeam(team)) continue;
		// A flying Pick Me Up is taken over before its crew jumps in the air;
		// any other is finished when the engine does not seat the pilot.
		if(m_RescueUnit[team] && AdoptFlyerRescue(team, m_RescueUnit[team], m_TurnCounter, TPS))
			VrvLog("Pick Me Up: team %d flyer %d comes down for its pilot", team, m_RescueUnit[team]);
		else if(m_RescueUnit[team]) CompleteNativeRescue(team, m_RescueUnit[team], pickupNote);
	}
	if(SweepPending()) SweepShows();
	UpdateRepairs(m_TurnCounter, TPS, [local](const RepairNote &note)
	{
		VrvLog("Repair: team %d rig %d target %d event %d cost %d refund %d", note.team, note.rig, note.target,
			static_cast<int>(note.event), note.cost, note.refund);
		if(note.team != local) return;
		char name[64], text[160] = "";
		DrivableName(note.target, name, sizeof(name));
		if(note.event == RP_BEGAN) { sprintf_s(text, "Repair initiated: %s, %d scrap.", name, note.cost); RepairVoice(note.rig); }
		else if(note.event == RP_DONE) sprintf_s(text, "%s repaired.", name);
		else if(note.event == RP_NO_SCRAP) sprintf_s(text, "Not enough scrap: repairing %s costs %d.", name, note.cost);
		else if(note.event == RP_GAVE_UP) sprintf_s(text, "Repair: the constructor could not reach %s.", name);
		else if(note.refund > 0) sprintf_s(text, "Repair of %s stopped: %d scrap returned.", name, note.refund);
		else sprintf_s(text, "Repair of %s stopped.", name);
		ShowVrvMessage(text);
	});
	// An APC, bomber or Archer its player stepped out of comes down.
	for(int team = 1; team < MAX_TEAMS; ++team)
	{
		const Handle now = GetPlayerHandle(team), was = m_DrivenWas[team];
		if(was && was != now && IsAround(was) && !HasPilot(was) && NeedsLanding(KindOf(was)))
		{
			VrvLog("Drivable: team %d left craft %d at height %.1f; letting it down", team, was, HeightOf(was));
			StartLanding(was, m_TurnCounter, TPS);
		}
		m_DrivenWas[team] = now;
	}
	// Any other empty APC, bomber or Archer left in the air comes down too:
	// the crew of a native Pick Me Up can bail out at 77 m (T-1081 probe v5).
	if(TPS > 0 && (m_TurnCounter % (2 * TPS)) == 0)
	{
		size_t count = 0;
		GetAllGameObjectHandles(count, NULL);
		std::vector<Handle> all(count);
		if(count && GetAllGameObjectHandles(count, all.data()))
		{
			std::sort(all.begin(), all.end(), HandleBefore);
			for(size_t i = 0; i < count && i < all.size(); ++i)
			{
				const Handle h = all[i];
				if(!h || HasPilot(h) || IsPlayer(h) || IsDeployed(h) || IsDeploying(h)) continue;
				if(!NeedsLanding(KindOf(h)) || HeightOf(h) <= 3.0f * kLAND_CLEARANCE) continue;
				StartLanding(h, m_TurnCounter, TPS);
			}
		}
	}
	UpdateDemolitions(m_TurnCounter, [local](const DemolishNote &note)
	{
		VrvLog("Rig demolish: team %d rig %d target %d event %d value %d", note.team, note.rig, note.target,
			static_cast<int>(note.event), note.value);
		if(note.team != local) return;
		char name[64] = "", text[160] = "";
		if(note.target && IsAround(note.target)) DrivableName(note.target, name, sizeof(name));
		else strcpy_s(name, "the building");
		if(note.event == DM_DONE) sprintf_s(text, "%s demolished: %d scrap returned.", name, note.value);
		else if(note.event == DM_LOST) strcpy_s(text, "Demolish stopped: the building is gone.");
		else sprintf_s(text, "Demolish of %s stopped.", name);
		ShowVrvMessage(text);
	});
	UpdateLandings(m_TurnCounter, TPS, [](Handle craft, float height, int deploys)
	{
		VrvLog("Drivable: craft %d set down at height %.1f (%d deploy calls)", craft, height, deploys);
	});
	// T-1083: the service truck a player drives services as its AI would.
	UpdateDrivenService(m_TurnCounter, TPS, kCHECK_TURNS, [local](int team, Handle truck, Handle patient, int event)
	{
		const Duty &d = Duties()[team];
		VrvLog("Driven service: team %d truck %d patient %d event %d (healed %ld, ammo %ld)", team, truck, patient, event, d.healed, d.armed);
		if(event == 1) vrv::servicefx::Emit(patient);
		if(team != local || event == 3) return;
		char name[64] = "", text[128] = "";
		DrivableName(patient, name, sizeof(name));
		if(event == 1) sprintf_s(text, "Servicing %s.", name);
		else sprintf_s(text, "%s serviced.", name);
		ShowVrvMessage(text);
	});
	// The refresh shows on the patient every 2 s while the truck works on it.
	if((m_TurnCounter % (2 * TPS)) >= TPS && (m_TurnCounter % (2 * TPS)) < TPS + kCHECK_TURNS)
		for(int team = 1; team < MAX_TEAMS; ++team)
			if(const Handle patient = DrivenPatient(team)) vrv::servicefx::Emit(patient);
	UpdateSeatFire(TPS);
	UpdateJobs(m_TurnCounter, [this, local, TPS](const JobNote &note)
	{
		VrvLog("Rig build: team %d rig %d event %d odf %s building %d", note.team, note.rig, static_cast<int>(note.event), note.odf, note.building);
		if(note.event == JOB_BUILT && !note.upgrade) StartPackUp(note.team, note.rig, m_TurnCounter, TPS);
		if(note.team != local) return;
		char name[48], text[160] = "";
		UnitName(note.odf, name, sizeof(name));
		if(note.upgrade && note.event == JOB_BUILT) sprintf_s(text, "Upgraded to %s.", name);
		else if(note.upgrade && note.cost > 0) sprintf_s(text, "Upgrade to %s stopped: %d scrap returned.", name, note.cost);
		else if(note.upgrade) sprintf_s(text, "Upgrade to %s stopped.", name);
		else if(note.event == JOB_BUILT) sprintf_s(text, "%s built.", name);
		else if(note.event == JOB_CANCELLED && note.cost > 0) sprintf_s(text, "%s cancelled: %d scrap returned.", name, note.cost);
		else if(note.event == JOB_CANCELLED) sprintf_s(text, "%s cancelled.", name);
		else sprintf_s(text, "%s could not be placed: %d scrap returned.", name, note.cost);
		ShowVrvMessage(text);
	});
	UpdatePackUps(m_TurnCounter, [](int team, Handle rig, bool packed)
	{
		VrvLog("Rig build: team %d rig %d %s", team, rig, packed ? "packs up" : "stays deployed");
	});
	PoseBuilders(TPS);
}

// T-1083: fire in an APC's seat sends its soldiers out and calls them back;
// in a bomber's seat it drops the bomb (DrivableCraft.h). The press comes
// from the craft's synchronized controls (SampleTriggers), so every machine
// applies it in world 0; the messages are this machine's.
void UnitOrders::UpdateSeatFire(int TPS)
{
	if(GetCurWorld() != 0 || TPS <= 0) return;
	using namespace vrv::drivable;
	const int local = GetLocalPlayerTeamNumber();
	const auto squadNote = [local](const SquadNote &note)
	{
		VrvLog("APC squad: team %d apc %d event %d aboard %d out %d", note.team, note.apc, static_cast<int>(note.event), note.aboard, note.out);
		if(note.team != local || GetPlayerHandle(local) != note.apc) return;
		char text[128] = "";
		switch(note.event)
		{
		case SQ_OUT: sprintf_s(text, "%d soldiers out. Fire again to call them back.", note.out); break;
		case SQ_EMPTY: strcpy_s(text, "No soldiers aboard: replenish them at your Recycler."); break;
		case SQ_RECALL: sprintf_s(text, "Soldiers called back: %d returning.", note.out); break;
		case SQ_ABOARD:
			if(note.out > 0) sprintf_s(text, "%d soldiers aboard; %d too far to come back.", note.aboard, note.out);
			else sprintf_s(text, "All soldiers aboard (%d).", note.aboard);
			break;
		case SQ_REFILLED: sprintf_s(text, "Squad replenished: %d soldiers aboard.", note.aboard); break;
		default: break;
		}
		if(text[0]) ShowVrvMessage(text);
	};
	UpdateSquads(m_TurnCounter, TPS, kCHECK_TURNS, squadNote);
	for(int team = 1; team < MAX_TEAMS; ++team)
	{
		const Handle me = GetPlayerHandle(team);
		const Kind kind = me ? KindOf(me) : NONE;
		if(kind == APC) TrackSquad(me);
		// The Archer's cockpit eye hangs on its folding gun (EngineThirdPerson.h).
		if(team == local) vrv::thirdperson::foldingEyeCraft = kind == ARTILLERY ? me : 0;
		// This machine's player learns the controls when taking the seat.
		if(team == local && me != m_SeatHint)
		{
			m_SeatHint = me;
			const Squad *squad = kind == APC ? FindSquad(me) : nullptr;
			char text[160] = "";
			if(squad) sprintf_s(text, "APC: fire sends the soldiers out, fire again calls them back (%d aboard, %d out).", squad->aboard, squad->out);
			else if(kind == BOMBER) strcpy_s(text, "Bomber: fire drops the bomb from the air; land by your Bomb Bay to reload. It falls with the Bay.");
			else if(kind == RIG) strcpy_s(text, "Constructor: Deploy to build with 1-0, upgrade with Z, demolish with X. C then F repairs.");
			else if(kind == ARTILLERY) strcpy_s(text, "Archer: Deploy sets it down and unfolds the gun; fire once it stands. Deploy again lifts it off.");
			else if(kind == SERVICE)
			{
				const ServiceTerms terms = TermsOf(me);
				if(terms.health > 0.0f || terms.ammo > 0.0f)
					sprintf_s(text, "Service Truck: stop within %.0f m of a damaged unit or building to service it.", terms.range);
			}
			if(text[0]) ShowVrvMessage(text);
		}
		// The engine destroys a bomber the moment its Bomb Bay dies, the player
		// coming out as a pilot (probe baydeath-1); a failing bay is announced.
		if(team == local)
		{
			const Handle bay = kind == BOMBER ? GetObjectByTeamSlot(team, DLL_TEAM_SLOT_BOMBERBAY) : 0;
			const long hull = bay ? GetMaxHealth(bay) : 0, left = bay ? GetCurHealth(bay) : 0;
			if(hull <= 0 || left * 2 > hull) m_BayWarned = false;
			else if(left * 4 <= hull && !m_BayWarned)
			{
				m_BayWarned = true;
				char text[128] = "";
				sprintf_s(text, "Bomb Bay at %ld%%: if it falls, this bomber goes down with it.", left * 100 / hull);
				VrvLog("Bomber: team %d bomber %d warned, Bomb Bay %d at %ld/%ld", team, me, bay, left, hull);
				ShowVrvMessage(text);
			}
		}
		if(!TakePress(team)) continue;
		if(kind == APC) SquadClick(team, me, m_TurnCounter, squadNote);
		else if(kind == BOMBER)
		{
			Handle bomb = 0;
			const BombResult result = DropBomb(team, me, &bomb);
			VrvLog("Bomber: team %d bomber %d result %d bomb %d height %.1f ammo %ld/%ld", team, me, static_cast<int>(result), bomb,
				HeightOf(me), GetCurAmmo(me), GetMaxAmmo(me));
			if(team != local) continue;
			char text[128] = "";
			switch(result)
			{
			case BOMB_AWAY: strcpy_s(text, "Bomb away."); break;
			case BOMB_NOT_LOADED: strcpy_s(text, "Bomb not loaded: land by your Bomb Bay to reload."); break;
			case BOMB_LOW: sprintf_s(text, "Too low to drop the bomb: climb above %.0f m.", kBOMB_MIN_HEIGHT); break;
			default: strcpy_s(text, "The bomb could not be dropped."); break;
			}
			ShowVrvMessage(text);
		}
	}
	UpdateBombLoads(m_TurnCounter, TPS, kCHECK_TURNS, [local](int team, Handle bomber)
	{
		VrvLog("Bomber: team %d bomber %d loaded at the Bomb Bay", team, bomber);
		if(team == local) ShowVrvMessage("Bomb loaded.");
	});
}

// T-1081: the rig works while it builds or repairs. The engine draws the
// construction itself (EngineRigBuild.h); its "cons" loop is posed here every
// turn because the walker's own controller turns back to idle at once (probe
// v4: SetAnimation alone held for under a second). About 15 frames a second,
// as the native idle runs. World 0 on every machine.
void UnitOrders::PoseBuilders(int TPS)
{
	using namespace vrv::drivable;
	const auto pose = [this, TPS](Handle rig, int since)
	{
		if(!rig || !IsAround(rig) || m_TurnCounter < since) return;
		const float frames = SetAnimation(rig, "cons", 0);
		if(!(frames > 1.0f)) return;
		const long long turns = static_cast<long long>(m_TurnCounter - since);
		SetAnimationFrame(rig, "cons", static_cast<int>(turns * 15 / (TPS > 0 ? TPS : 10) % static_cast<long long>(frames)));
		StartAnimation(rig);
	};
	for(const auto &job : Jobs()) pose(job.rig, job.start);
	for(const auto &job : Repairs()) if(job.started) pose(job.rig, job.started);
	for(const auto &job : Demolitions()) pose(job.rig, job.started);
}

// This machine's build list for the constructor its player drives. Digits
// reach it through the native command hook while it is armed, else through
// the keyboard poll; the choice goes to world 0 like any other VRV order.
void UnitOrders::UpdateRigMenu(int TPS)
{
	if(GetCurWorld() != 0 || TPS <= 0) return;
	using namespace vrv::drivable;
	static const char *const kMENU_CFG = "vrv_rigbuild.cfg", *const kMENU = "VrvRigBuild";
	const int team = GetLocalPlayerTeamNumber();
	const Handle me = team > 0 && team < MAX_TEAMS ? GetPlayerHandle(team) : 0;
	const bool driving = me && KindOf(me) == RIG;
	const bool panel = IFace_IsVisible("|CommandPanel");
	const bool keys = GameWindowForeground() && IFace_GetInteger("options.entered") == 0;
	// Letters on this machine's keyboard: C opens and closes the list of the
	// constructor the player drives, F on it repairs, Z upgrades, X demolishes
	// (bits 10..13 of the poll).
	const int letters = keys && driving ? ((GetAsyncKeyState('C') & 0x8000) ? 1 << 10 : 0) | ((GetAsyncKeyState('F') & 0x8000) ? 1 << 11 : 0) |
		((GetAsyncKeyState('Z') & 0x8000) ? 1 << 12 : 0) | ((GetAsyncKeyState('X') & 0x8000) ? 1 << 13 : 0) : 0;
	const int freshLetters = letters & ~m_RigMenuHeld;
	// The list comes with Deploy and goes with it (T-1085): a C pressed while the
	// rig stood used to keep it on screen after it packed up. C opens and closes
	// it only on a rig that drives, for F.
	const bool standing = driving && (IsDeployed(me) || IsDeploying(me));
	if(!driving || standing) m_RigMenuOpen = false;
	else if((freshLetters & (1 << 10)) && !panel) m_RigMenuOpen = !m_RigMenuOpen;
	const bool rig = standing || m_RigMenuOpen;
	const bool wasShown = m_RigMenuRig != 0;
	if(rig && !m_RigMenuLoaded)
	{
		m_RigMenuLoaded = true;
		if(DoesFileExist(kMENU_CFG)) IFace_ExecScaled(kMENU_CFG, false);
		else VrvLog("Rig build: %s is missing; the build list stays off", kMENU_CFG);
	}
	const bool show = rig && !panel && DoesFileExist(kMENU_CFG);
	if(show != wasShown)
	{
		if(show) IFace_Activate(kMENU); else IFace_Deactivate(kMENU);
		VrvLog("Rig build: list %s (rig %d, team %d)", show ? "shown" : "hidden", me, team);
		m_RigMenuRig = show ? me : 0;
		m_RigMenuRefresh = 0;
	}
	else if(show && m_RigMenuRig != me) { m_RigMenuRig = me; m_RigMenuRefresh = 0; }
	const bool building = show && FindJob(me) != nullptr;
	// Digits order buildings only from a deployed rig; else they stay the engine's.
	vrv::input::RigMenuArmed() = show && !building && standing ? 1 : 0;
	// Keys: the hook's swallowed digits, then the poll's fresh presses.
	int pressed = vrv::input::TakeRigMenuKeys();
	int held = 0;
	for(int d = 0; d < 10; ++d) if(keys && (GetAsyncKeyState('0' + d) & 0x8000)) held |= 1 << d;
	const int fresh = held & ~m_RigMenuHeld;
	m_RigMenuHeld = held | letters;
	if(show && (freshLetters & (1 << 11)) && CanUseTacticalInput()) { RequestOwnRigRepair(TPS); m_RigMenuRefresh = 0; }
	if(show && (freshLetters & (1 << 12)) && CanUseTacticalInput()) { RequestOwnRigStructure(1, TPS); m_RigMenuRefresh = 0; }
	if(show && (freshLetters & (1 << 13)) && CanUseTacticalInput()) { RequestOwnRigStructure(2, TPS); m_RigMenuRefresh = 0; }
	// A digit the hook never saw opened the engine's own panel over the list:
	// close it again and take the key.
	if(wasShown && panel && fresh && rig && standing)
	{
		IFace_ConsoleCmd("control.command.cancel");
		pressed |= fresh;
	}
	else if(show && !building && standing) pressed |= fresh;
	if(!show || building || !pressed) pressed = 0;
	if(pressed && !IsDeployed(me) && !IsDeploying(me))
	{
		// Buildings rise from a deployed rig; the list C opened only repairs.
		ShowVrvMessage("Deploy the constructor to build; F repairs.");
		pressed = 0;
	}
	if(pressed)
	{
		int item = 0;
		for(int d = 1; d <= 10 && !item; ++d) if(pressed & (1 << (d % 10))) item = d;
		if(IsNetworkOn() && vrv::orders::engineStream.Active())
		{
			const int sequence = me & 0xFFFFF;
			if(sequence && GetHandle(sequence) == me &&
				!vrv::orders::stream.Queue({ kDRIVABLE_RIG_BUILD_TAG, item, sequence }))
				ShowVrvMessage("VRV command queue is full; retry the order.");
		}
		else if(CanUseTacticalInput()) ApplyRigBuild(team, me, item, TPS);
		m_RigMenuRefresh = 0;
	}
	if(!show) return;
	// The list's text: twice a second, and at once after a change.
	if(m_RigMenuRefresh && m_TurnCounter - m_RigMenuRefresh < (TPS + 1) / 2) return;
	m_RigMenuRefresh = m_TurnCounter ? m_TurnCounter : 1;
	Offer offers[kITEMS];
	Offers(me, team, offers);
	char text[96];
	sprintf_s(text, "Constructor (scrap %d)", GetScrap(team));
	IFace_SetString("vrv.rigbuild.title", text);
	const float progress = Progress(me, m_TurnCounter);
	const float mending = RepairProgress(me);
	if(progress >= 0.0f)
	{
		const RigJob *job = FindJob(me);
		char name[48];
		UnitName(job ? job->odf : "", name, sizeof(name));
		sprintf_s(text, job && job->item == kUPGRADE_ITEM ? "Upgrading to %s  %d%%" : "Building %s  %d%%", name, static_cast<int>(progress * 100.0f));
	}
	else if(const Demolition *down = FindDemolition(me))
	{
		char name[64];
		DrivableName(down->target, name, sizeof(name));
		sprintf_s(text, "Demolishing %s  %d%%", name, static_cast<int>(DemolishShare(*down, m_TurnCounter) * 100.0f));
	}
	else if(mending >= 0.0f)
	{
		const Repair *job = FindRepair(me);
		char name[64];
		DrivableName(job ? job->target : 0, name, sizeof(name));
		sprintf_s(text, "Repairing %s  %d%%", name, static_cast<int>(mending * 100.0f));
	}
	else strcpy_s(text, standing ? "Pick 1-0; Deploy drives" : "Deploy to build; C closes");
	IFace_SetString("vrv.rigbuild.status", text);
	// A row that cannot be ordered now is grey, as in the command panel; its key
	// says why. F names what it would repair now and its price.
	{
		const Handle aim = PickRepairTarget(team, me);
		char name[64], line[96] = "", price[16] = "";
		if(aim)
		{
			int missing = 0;
			const int cost = RepairCost(aim, &missing);
			const long most = GetMaxHealth(aim);
			DrivableName(aim, name, sizeof(name));
			sprintf_s(line, "Repair %s %d%%", name, most > 0 ? static_cast<int>(100 - (100LL * missing) / most) : 0);
			sprintf_s(price, "%d", cost);
		}
		else strcpy_s(line, "Repair: no target");
		IFace_SetString("vrv.rigbuild.repair", line);
		IFace_SetString("vrv.rigbuild.repaircost", price);
		vrv::rowstate::Set("VrvRigBuild.Repair", aim && FlatDistance(me, aim) <= kREPAIR_REACH);
	}
	// The Z row names what Z would upgrade and the price; the X row what X
	// would demolish and the scrap it gives back.
	{
		const Handle aim = PickUpgradeTarget(team, me);
		char up[48] = "", upName[48] = "", line[128] = "", price[16] = "";
		int cost = 0;
		const bool upgrades = aim && UpgradeOf(aim, up, &cost);
		if(upgrades)
		{
			UnitName(up, upName, sizeof(upName));
			sprintf_s(line, "Upgrade to %s", upName);
			sprintf_s(price, "%d", cost);
		}
		else strcpy_s(line, "Upgrade: no target");
		IFace_SetString("vrv.rigbuild.upgrade", line);
		IFace_SetString("vrv.rigbuild.upgradecost", price);
		vrv::rowstate::Set("VrvRigBuild.Upgrade", upgrades && standing && FlatDistance(me, aim) <= kREPAIR_REACH);
	}
	{
		const Handle aim = PickDemolishTarget(team, me);
		char name[64], line[128] = "", value[16] = "";
		if(aim)
		{
			int back = 0;
			float seconds = 0.0f;
			DemolishTerms(aim, back, seconds);
			DrivableName(aim, name, sizeof(name));
			sprintf_s(line, "Demolish %s", name);
			sprintf_s(value, "+%d", back);
		}
		else strcpy_s(line, "Demolish: no target");
		IFace_SetString("vrv.rigbuild.demolish", line);
		IFace_SetString("vrv.rigbuild.demolishvalue", value);
		vrv::rowstate::Set("VrvRigBuild.Demolish", aim && standing && CanDemolish(aim) && FlatDistance(me, aim) <= kREPAIR_REACH);
	}
	for(int slot = 1; slot <= kITEMS; ++slot)
	{
		const Offer &o = offers[slot - 1];
		char item[40], cost[40], row[40];
		sprintf_s(item, "vrv.rigbuild.item%d", slot % 10);
		sprintf_s(cost, "vrv.rigbuild.cost%d", slot % 10);
		sprintf_s(row, "VrvRigBuild.Item%d", slot % 10);
		IFace_SetString(item, o.name);
		if(o.listed) { char value[16]; sprintf_s(value, "%d", o.cost); IFace_SetString(cost, value); }
		else IFace_SetString(cost, "");
		// As in the command panel: what the team cannot build yet is grey and a
		// slot without an item has no row (T-1087).
		vrv::rowstate::Set(row, !o.listed || o.unlocked);
		if(IFace_IsActive(row) != o.listed) { if(o.listed) IFace_Activate(row); else IFace_Deactivate(row); }
	}
}

bool UnitOrders::TransferDrivable(bool Loading, bool WithDemolitions, bool WithDuties, bool WithSeats)
{
	const auto transfer = [Loading](int *data, int count) { return Loading ? Read(data, count) : Write(data, count); };
	if(!vrv::drivable::TransferState(Loading, transfer, WithDemolitions, WithDuties, WithSeats)) return false;
	// HNU7: the craft each player drove at the last check. The one a player left
	// since then is let down (UpdateDrivable), on a machine that joins now too.
	if(!WithSeats) return true;
	for(int team = 0; team < MAX_TEAMS; ++team)
	{
		int craft = static_cast<int>(m_DrivenWas[team]);
		if(!transfer(&craft, 1)) return false;
		if(Loading) m_DrivenWas[team] = static_cast<Handle>(craft);
	}
	return true;
}

struct RadarJammer
{
	Vector pos;
	int team, dampFilter, scannerFilter;
	float range;
};

static bool JammerTeamFilter(int Filter, int Owner, int Other)
{
	const bool same = Owner == Other;
	const bool allied = same || IsTeamAllied(Owner,Other);
	switch(Filter)
	{
	case 0: return true;
	case 1: return same;
	case 2: return allied;
	case 3: return !allied;
	case 4: return !same;
	default: return false;
	}
}

static std::vector<RadarJammer> TargetJammers(const std::vector<Handle> &Objects)
{
	std::vector<RadarJammer> jammers;
	for(Handle h : Objects)
	{
		if(!h || !IsAround(h) || !IsAlive2(h) || !IsPowered(h)) continue;
		char cls[64] = "", cfg[64] = "", value[64] = "";
		GetObjInfo(h,Get_GOClass,cls);
		if(!IsClass(cls,"CLASS_JAMMER")) continue;
		RadarJammer jammer;
		GetPosition(h,jammer.pos); jammer.team=GetTeamNum(h);
		jammer.range=100.0f; jammer.dampFilter=2; jammer.scannerFilter=3;
		if(GetObjInfo(h,Get_CFG,cfg))
		{
			if(GetODFStringInherited(cfg,"JammerTowerClass","jammerRange",value,sizeof(value))) jammer.range=(float)atof(value);
			if(GetODFStringInherited(cfg,"JammerTowerClass","DampTeamFilter",value,sizeof(value))) jammer.dampFilter=atoi(value);
			if(GetODFStringInherited(cfg,"JammerTowerClass","JamScannerTeamFilter",value,sizeof(value))) jammer.scannerFilter=atoi(value);
		}
		if(jammer.team > 0 && jammer.range > 0 && jammer.range < 1000000.0f) jammers.push_back(jammer);
	}
	return jammers;
}

static bool JammerBlocksTarget(int Team, const Vector &Observer, int TargetTeam, const Vector &Target,
	const std::vector<RadarJammer> &Jammers)
{
	for(const RadarJammer &jammer : Jammers)
	{
		const float range2=jammer.range*jammer.range;
		if(JammerTeamFilter(jammer.dampFilter,jammer.team,TargetTeam) && DistanceSquared3(Target,jammer.pos)<=range2) return true;
		if(JammerTeamFilter(jammer.scannerFilter,jammer.team,Team) && DistanceSquared3(Observer,jammer.pos)<=range2) return true;
	}
	return false;
}

// Easy: while the player's own craft is badly hurt, the nearest service pod
// (else the service bay) carries an objective marker, "Pick up pod". A pod
// that is taken or gone hands the marker to the next one; once the craft is
// whole again the marker goes. HUD only: the player is never given an order
// (those showed up as "Go To" again and again in the message box).
void UnitOrders::UpdatePodHint(int Team)
{
	const Handle player = GetPlayerHandle(Team);
	const bool alive = (player != 0) && IsAround(player) && IsAlive2(player) && IsCraftButNotPerson(player);
	if(!m_PodHintOn || IsNetworkOn() || !alive)
	{
		ClearPodHint(Team);
		return;
	}
	const float health = GetHealth(player);
	const float low = (m_Tail.settings.RepairPercent / 100.0f > 0.3f) ? m_Tail.settings.RepairPercent / 100.0f : 0.3f;
	if(health >= kREPAIRED)
	{
		ClearPodHint(Team);
		return;
	}
	// The marked pod stays marked while it is there.
	if((m_PodHint != 0) && IsAround(m_PodHint))
		return;
	ClearPodHint(Team);
	// Still badly hurt: the nearest pod there is now.
	if(health >= low)
		return;
	Vector pos;
	GetPosition(player, pos);
	bool depot = false;
	const Handle spot = m_Defense.RepairSpot(Team, pos, 5000.0f, depot, true, false);
	if(spot == 0)
		return;
	const char *name = GetObjectiveName(spot);
	strcpy_s(m_PodHintName, (name != NULL) ? name : "");
	m_PodHint = spot;
	SetObjectiveName(spot, depot ? "Repair at Service Bay" : "Pick up pod");
	SetObjectiveOn(spot, Team);
	VrvLog("Pod hint: player at %.0f %%, marks %s %d (%.0f m)", 100.0f * health, depot ? "service bay" : "pod", spot,
		DistanceTo(player, spot));
}

void UnitOrders::ClearPodHint(int Team)
{
	if(m_PodHint == 0)
		return;
	if(IsAround(m_PodHint))
	{
		SetObjectiveOff(m_PodHint, Team);
		if(m_PodHintName[0])
			SetObjectiveName(m_PodHint, m_PodHintName);
	}
	m_PodHint = 0;
	m_PodHintName[0] = '\0';
}

void UnitOrders::UpdateAutoTarget(int Team, int TPS)
{
	if(!vrv::orders::TeamValue(Team,7,m_AutoTarget) || (Team <= 0) || (Team >= MAX_TEAMS))
		return;
	const Handle player = GetPlayerHandle(Team);
	if((player == 0) || !IsAround(player) || !IsAlive2(player))
		return;
	// A pilot boarding another craft must not inherit the previous craft's
	// learned radar limit or rejected target.
	if(player != m_AutoTargetPlayer)
	{
		m_AutoTargetPlayer = player;
		m_AutoTargetReach = m_AutoTargetDist = 0.0f;
		m_AutoTargetLast = m_AutoTargetBanned = 0;
		m_AutoTargetTurn = m_AutoTargetScanTurn = -1000;
	}
	const Handle cur = GetUserTarget(Team);
	bool keepCurrent = false;
	if((cur != 0) && IsAround(cur) && (GetCurHealth(cur) > 0))
	{
		const int curTeam = GetTeamNum(cur);
		if((curTeam > 0) && (curTeam != Team) && !IsTeamAllied(Team, curTeam))
			keepCurrent = true;
	}
	// The engine dropped our pick within moments (seen in play: past the
	// pilot's own sight the lock blinks and resets). Learn that reach, and
	// leave that target alone a while, so the lock never flickers.
	if((cur == 0) && (m_AutoTargetLast != 0) && IsAround(m_AutoTargetLast) && (GetCurHealth(m_AutoTargetLast) > 0) &&
		((m_TurnCounter - m_AutoTargetTurn) < 5 * TPS))
	{
		const float learned = (m_AutoTargetDist > 75.0f) ? (m_AutoTargetDist - 15.0f) : 60.0f;
		if((m_AutoTargetReach <= 0.0f) || (learned < m_AutoTargetReach))
		{
			m_AutoTargetReach = learned;
			VrvLog("Auto Target: the engine dropped a lock at %.0f m; reach now %.0f m", m_AutoTargetDist, m_AutoTargetReach);
		}
		m_AutoTargetBanned = m_AutoTargetLast;
		m_AutoTargetBanTurn = m_TurnCounter;
		m_AutoTargetLast = 0;
	}
	if((m_TurnCounter - m_AutoTargetScanTurn) < ((TPS >= 4) ? (TPS / 2) : 1))
		return;
	m_AutoTargetScanTurn = m_TurnCounter;

	static std::vector<Handle> handles;
	size_t count = 0;
	GetAllGameObjectHandles(count, NULL);
	if(count == 0)
		return;
	handles.resize(count);
	if(!GetAllGameObjectHandles(count, &handles[0]))
		return;

	Vector ppos, front;
	GetPosition(player, ppos);
	GetLookFront(player, front);
	const Handle shooter = GetWhoShotMe(player);
	const std::vector<RadarJammer> jammers=TargetJammers(handles);
	// Use this craft's full radar range; 180 m is only a fallback for a
	// missing/invalid ODF value. Native visibility and jammers still gate it.
	float reach = 180.0f;
	char playerCfg[64] = "", scan[32] = "";
	if(GetObjInfo(player, Get_CFG, playerCfg) && (playerCfg[0] != '\0'))
	{
		char *dot = strrchr(playerCfg, '.');
		if((dot != NULL) && (_stricmp(dot, ".odf") == 0))
			*dot = '\0';
		if(GetODFStringInherited(playerCfg, "CraftClass", "rangeScan", scan, sizeof(scan)))
		{
			const float radar = (float)atof(scan);
			if(std::isfinite(radar) && radar > 0.0f)
				reach = radar;
		}
	}
	if((m_AutoTargetReach > 0.0f) && (m_AutoTargetReach < reach))
		reach = m_AutoTargetReach;

	// Who fights right now (T-650, AutoTargetPick.h): the engine remembers
	// the last shooter of every object and when an enemy last hit it.
	const float now = GetTime();
	const Handle playerHitBy = vrv::autotarget::Recent(GetLastEnemyShot(player), now) ? shooter : 0;
	static std::vector<std::pair<Handle, int> > dealt;
	dealt.clear();
	for(size_t i = 0; i < count; ++i)
	{
		const Handle f = handles[i];
		if((f == 0) || (f == player) || !IsAround(f))
			continue;
		const int fTeam = GetTeamNum(f);
		if((fTeam <= 0) || ((fTeam != Team) && !IsTeamAllied(Team, fTeam)))
			continue;
		if(!vrv::autotarget::Recent(GetLastEnemyShot(f), now))
			continue;
		const Handle by = GetWhoShotMe(f);
		if(by == 0)
			continue;
		size_t k = 0;
		while((k < dealt.size()) && (dealt[k].first != by))
			++k;
		if(k == dealt.size())
			dealt.push_back(std::make_pair(by, 0));
		++dealt[k].second;
	}

	Handle best = 0;
	vrv::autotarget::Candidate bestPick;
	float bestDist = 0.0f;
	for(size_t i = 0; i < count; ++i)
	{
		const Handle h = handles[i];
		if((h == 0) || (h == player) || !IsAround(h) || (GetCurHealth(h) <= 0))
			continue;
		if(!keepCurrent && (h == m_AutoTargetLast) && ((m_TurnCounter - m_AutoTargetTurn) < 3 * TPS))
			continue;
		if((h == m_AutoTargetBanned) && ((m_TurnCounter - m_AutoTargetBanTurn) < 15 * TPS))
			continue;
		const int other = GetTeamNum(h);
		if((other <= 0) || (other == Team) || IsTeamAllied(Team, other))
			continue;
		if(!IsVisibleTo(h, Team))
			continue;
		char objClass[64] = "";
		GetObjInfo(h, Get_GOClass, objClass);
		const bool fights = IsFighterClass(objClass) || IsClass(objClass, "CLASS_TURRETTANK") ||
			IsClass(objClass, "CLASS_TURRET");
		const bool support = IsClass(objClass, "CLASS_SCAVENGER") ||
			IsClass(objClass, "CLASS_SCAVENGERH") || IsClass(objClass, "CLASS_SERVICE") ||
			IsClass(objClass, "CLASS_SERVICEH") || IsClass(objClass, "CLASS_CONSTRUCTIONRIG") ||
			IsClass(objClass, "CLASS_CONSTRUCTIONRIGT") || IsClass(objClass, "CLASS_RECYCLERVEHICLE");
		if(!fights && !support && !IsCraftButNotPerson(h))
			continue;
		Vector epos;
		GetPosition(h, epos);
		if(JammerBlocksTarget(Team,ppos,other,epos,jammers)) continue;
		const float d = DistanceXZ(ppos, epos);
		if(d > reach)
			continue;
		vrv::autotarget::Candidate pick;
		pick.playerShot = GetLastEnemyShot(h);
		pick.hitByPlayer = GetWhoShotMe(h) == player && vrv::autotarget::Recent(pick.playerShot, now);
		pick.distance = d;
		if(d > 1.0f)
			pick.facing = ((epos.x - ppos.x) / d) * front.x + ((epos.z - ppos.z) / d) * front.z;
		pick.combat = fights;
		for(size_t k = 0; k < dealt.size(); ++k)
			if(dealt[k].first == h)
				pick.hitsDealt = dealt[k].second;
		pick.hitPlayer = (h == playerHitBy);
		pick.underFire = vrv::autotarget::Recent(GetLastEnemyShot(h), now);
		const Handle aim = GetTarget(h);
		if((aim != 0) && IsAround(aim))
		{
			const int aimTeam = GetTeamNum(aim);
			pick.aimsAtUs = (aimTeam > 0) && ((aimTeam == Team) || IsTeamAllied(Team, aimTeam));
		}
		if((best == 0) || vrv::autotarget::Better(pick, bestPick))
		{
			best = h;
			bestPick = pick;
			bestDist = d;
		}
	}
	// Keep a live manual/automatic lock until a confirmed recent player hit
	// gives a better target. Never issue the same lock every scan.
	if(best != 0 && best != cur && (!keepCurrent || bestPick.hitByPlayer))
	{
		VrvLog("Auto Target: unit %d, %s, activity %d (hit player %d, hits %d, aims %d, under fire %d), %.0f m", best,
			(vrv::autotarget::Tier(bestPick) == 0) ? "fighting combat unit" : (bestPick.combat ? "combat unit" : "support craft"),
			vrv::autotarget::Activity(bestPick), bestPick.hitPlayer ? 1 : 0, bestPick.hitsDealt, bestPick.aimsAtUs ? 1 : 0,
			bestPick.underFire ? 1 : 0, bestDist);
		if(IsNetworkOn()) {
			if(!vrv::orders::stream.Queue({4,best & 0xfffff})) return;
		} else SetUserTarget(Team, best);
		m_AutoTargetLast = best;
		m_AutoTargetTurn = m_TurnCounter;
		m_AutoTargetDist = bestDist;
	}
}

static int CompareScoutPlace(Handle a,Handle b)
{
	const int place=CompareOrderPlace(a,b);if(place) return place;
	const int ta=GetTeamNum(a),tb=GetTeamNum(b);if(ta!=tb) return ta<tb?-1:1;
	char ca[64]="",cb[64]="";GetObjInfo(a,Get_CFG,ca);GetObjInfo(b,Get_CFG,cb);
	return _stricmp(ca,cb);
}

void UnitOrders::UpdateScoutPaint(int Team, int TPS)
{
	if((Team <= 0) || (Team >= MAX_TEAMS))
		return;
	if((m_TurnCounter - m_ScoutPaintTurn[Team]) < ((TPS >= 4) ? (TPS / 2) : 1))
		return;
	m_ScoutPaintTurn[Team] = m_TurnCounter;

	static std::vector<Handle> handles;
	size_t count = 0;
	GetAllGameObjectHandles(count, NULL);
	handles.resize(count);
	if(count && !GetAllGameObjectHandles(count, handles.data()))
		return;
	// Spatial order is shared by peers; raw handle enumeration is world-local.
	std::sort(handles.begin(),handles.end(),[](Handle a,Handle b) {return CompareScoutPlace(a,b)<0;});
	const std::vector<RadarJammer> jammers=TargetJammers(handles);

	const Handle player = GetPlayerHandle(Team);
	const float kScoutRadarRange = 450.0f;

	Handle scouts[32];
	Vector scoutPos[32];
	int numScouts = 0;

	Handle enemies[256];
	Vector enemyPos[256];
	bool enemyPriority[256];
	int numEnemies = 0;

	for(size_t i = 0; i < count; ++i)
	{
		const Handle h = handles[i];
		if((h == 0) || !IsAround(h) || (GetCurHealth(h) <= 0) ||
			(i>0 && CompareScoutPlace(handles[i-1],h)==0) || (i+1<count && CompareScoutPlace(h,handles[i+1])==0))
			continue;
		const int t = GetTeamNum(h);
		if(t <= 0)
			continue;
		if((t == Team) || IsTeamAllied(Team, t))
		{
			if((h == player) || (numScouts >= 32) || !IsCraftButNotPerson(h) || !IsAlive2(h))
				continue;
			char cfg[64] = "";
			if(GetObjInfo(h, Get_CFG, cfg) && IsScoutODF(cfg))
			{
				scouts[numScouts] = h;
				GetPosition(h, scoutPos[numScouts]);
				++numScouts;
			}
		}
		else if(numEnemies < 256)
		{
			char objClass[64] = "";
			GetObjInfo(h, Get_GOClass, objClass);
			const bool combatTarget = IsFighterClass(objClass) || IsClass(objClass, "CLASS_TURRETTANK") ||
				IsClass(objClass, "CLASS_TURRET") || IsClass(objClass, "CLASS_SCAVENGER") ||
				IsClass(objClass, "CLASS_SCAVENGERH") || IsClass(objClass, "CLASS_EXTRACTOR") ||
				IsClass(objClass, "CLASS_SERVICE") || IsClass(objClass, "CLASS_SERVICEH") ||
				IsClass(objClass, "CLASS_CONSTRUCTIONRIG") || IsClass(objClass, "CLASS_CONSTRUCTIONRIGT") ||
				IsClass(objClass, "CLASS_RECYCLERVEHICLE");
			if(!combatTarget && !IsCraftButNotPerson(h) && !IsBuilding(h))
				continue;
			enemies[numEnemies] = h;
			GetPosition(h, enemyPos[numEnemies]);
			enemyPriority[numEnemies] = combatTarget;
			++numEnemies;
		}
	}

	Handle desired[MAX_SCOUT_PAINTED];
	int numDesired = 0;

	for(int s = 0; s < numScouts; ++s)
	{
		const Handle sh = scouts[s];
		const Vector &spos = scoutPos[s];
		Handle curTarget = GetTarget(sh);
		if(curTarget == 0)
			curTarget = GetCurrentWho(sh);

		Handle chosen = 0;
		float bestScore = 1.0e30f;

		for(int e = 0; e < numEnemies; ++e)
		{
			const float d = DistanceXZ(spos, enemyPos[e]);
			if(d > kScoutRadarRange)
				continue;
			const Handle eh = enemies[e];
			if(JammerBlocksTarget(Team,spos,GetTeamNum(eh),enemyPos[e],jammers)) continue;
			SetVisibleTo(eh, Team, true);

			bool alreadyChosen = false;
			for(int k = 0; k < numDesired; ++k)
			{
				if(desired[k] == eh)
				{
					alreadyChosen = true;
					break;
				}
			}

			float score = d + (enemyPriority[e] ? 0.0f : 160.0f) + (alreadyChosen ? 250.0f : 0.0f);
			if(eh == curTarget)
				score -= 300.0f;
			if((chosen == 0) || (score < bestScore))
			{
				chosen = eh;
				bestScore = score;
			}
		}

		if((chosen != 0) && (numDesired < MAX_SCOUT_PAINTED))
		{
			bool exists = false;
			for(int k = 0; k < numDesired; ++k)
			{
				if(desired[k] == chosen)
				{
					exists = true;
					break;
				}
			}
			if(!exists)
				desired[numDesired++] = chosen;
		}
	}

	// Clear any previously scout-painted targets that are dead or no longer painted.
	for(int i = 0; i < MAX_SCOUT_PAINTED; ++i)
	{
		const Handle oldH = m_ScoutPainted[Team][i];
		if(oldH == 0)
			continue;
		bool keep = false;
		if(IsAround(oldH) && (GetCurHealth(oldH) > 0))
		{
			const int other = GetTeamNum(oldH);
			if((other > 0) && (other != Team) && !IsTeamAllied(Team, other))
			{
				for(int k = 0; k < numDesired; ++k)
				{
					if(desired[k] == oldH)
					{
						keep = true;
						break;
					}
				}
			}
		}
		if(!keep)
		{
			if(IsAround(oldH))
				SetObjectiveOff(oldH,Team);
			m_ScoutPainted[Team][i] = 0;
		}
	}

	// Paint newly acquired scout targets on radar and HUD without touching UserTarget (T).
	for(int k = 0; k < numDesired; ++k)
	{
		const Handle newH = desired[k];
		bool tracked = false;
		for(int i = 0; i < MAX_SCOUT_PAINTED; ++i)
		{
			if(m_ScoutPainted[Team][i] == newH)
			{
				tracked = true;
				break;
			}
		}
		if(tracked)
			continue;
		if(IsObjectiveOn(newH, Team))
			continue;
		for(int i = 0; i < MAX_SCOUT_PAINTED; ++i)
		{
			if(m_ScoutPainted[Team][i] == 0)
			{
				SetObjectiveOn(newH,Team);
				m_ScoutPainted[Team][i] = newH;
				break;
			}
		}
	}
}









static int MaxVisibleSquadGroup(void)
{
	return SkirmishLayout::LastSquadGroup(IsTeamplayOn());
}

void UnitOrders::StackIntoSameGroup(Handle h)
{
	if((h == 0) || !IsAround(h) || IsPlayer(h) || !IsSquadCraft(h))
		return;
	const int before = GetGroup(h);
	const int chosen = SetAutomaticSquadGroup(h);
	if(chosen > 0 && chosen != before)
		VrvLog("StackGroups: new unit %d joined group %d", h, chosen);
}

// The engine's own boarding (2.0.185, 0x16cd13 -> 0x16cfed) gives a craft a
// pilot of a human team gets into the first EMPTY group of that team, so
// every Empty Scout VRV had stacked left its group alone once boarded
// (T-785). PreGetIn notes the craft and its group in world 0; the next look
// sees the pilot aboard and puts it back (RegroupBoarded).
void UnitOrders::NoteBoarding(Handle Pilot, Handle Craft)
{
	if(!m_ReactiveGoto || (Pilot == 0) || (Craft == 0) || !IsAround(Craft) || IsPlayer(Pilot))
		return;
	const int team = GetTeamNum(Pilot);
	if(!IsHumanTeam(team))
		return;
	for(int i = 0; i < m_NumNewUnits; ++i)
		if((m_NewUnit[i] == Craft) && (m_NewUnitCmd[i] <= kBOARDED_BASE))
			return; // already waiting for its pilot
	if(m_NumNewUnits >= MAX_NEW_UNITS)
		return;
	// Another team's group number means nothing to this team.
	const int group = (GetTeamNum(Craft) == team) ? GetGroup(Craft) : -1;
	const int before = ((group >= 0) && (group <= 10)) ? group : -1;
	m_NewUnit[m_NumNewUnits] = Craft;
	m_NewUnitTurn[m_NumNewUnits] = m_TurnCounter;
	m_NewUnitCmd[m_NumNewUnits] = kBOARDED_BASE - (before + 1);
	m_NewUnitStarting[m_NumNewUnits] = false;
	++m_NumNewUnits;
}

// A boarded craft goes back to the visible group it had while empty, if
// other craft of its team are still there and there is room; otherwise it
// joins a group of its own type like a new unit. Group 0 (base) and an
// ungrouped craft are the player's choice: the craft then joins by type.
void UnitOrders::RegroupBoarded(Handle h, int GroupBefore)
{
	if((h == 0) || !IsAround(h) || IsPlayer(h) || !IsSquadCraft(h))
		return;
	const int now = GetGroup(h);
	if((GroupBefore >= 1) && (GroupBefore <= MaxVisibleSquadGroup()))
	{
		if(GroupBefore == now)
			return;
		const int team = GetTeamNum(h);
		int members = 0;
		std::vector<Handle> handles;
		size_t count = 0;
		GetAllGameObjectHandles(count, NULL);
		handles.resize(count + 1);
		if(count && !GetAllGameObjectHandles(count, &handles[0]))
			return;
		for(size_t i = 0; i < count; ++i)
		{
			const Handle other = handles[i];
			if((other != h) && (GetTeamNum(other) == team) && IsAround(other) && IsCraftButNotPerson(other) &&
				!IsBuilding(other) && (GetGroup(other) == GroupBefore))
				++members;
		}
		if((members > 0) && (members < 10))
		{
			SetGroup(h, GroupBefore);
			VrvLog("StackGroups: boarded unit %d back to group %d (the game chose %d)", h, GroupBefore, now);
			return;
		}
	}
	const int chosen = SetAutomaticSquadGroup(h);
	if((chosen > 0) && (chosen != now))
		VrvLog("StackGroups: boarded unit %d joined group %d (the game chose %d)", h, chosen, now);
}

void UnitOrders::ConsolidateGroups(int Team)
{
	const int maxGroup = MaxVisibleSquadGroup();
	struct Recovery { Handle h; int oldGroup; char role[64]; Vector pos; };
	std::vector<Recovery> pending;
	std::vector<Handle> handles;
	size_t count = 0;
	GetAllGameObjectHandles(count, NULL);
	handles.resize(count + 1);
	if(count && !GetAllGameObjectHandles(count, &handles[0]))
		return;
	for(size_t i = 0; i < count; ++i)
	{
		const Handle h = handles[i];
		if(GetTeamNum(h) != Team || !IsAlive2(h))
			continue;
		if(IsBaseCraft(h))
			continue;
		// Zero is an intentional ungrouped unit too. Preserve it and every
		// visible player group; only recover inaccessible teammate slots.
		if(!IsSquadCraft(h) || GetGroup(h) <= maxGroup)
			continue;
		Recovery entry={}; entry.h=h; entry.oldGroup=GetGroup(h);
		UnitGroupRoleKey(h,entry.role,sizeof(entry.role)); GetPosition(h,entry.pos);
		if(std::isfinite(entry.pos.x) && std::isfinite(entry.pos.y) && std::isfinite(entry.pos.z)) pending.push_back(entry);
	}
	// Allocation changes group counts, so snapshot and order the complete
	// recovery set before assigning anything. Native handles never rank it.
	const auto before=[](const Recovery &a,const Recovery &b) {
		if(a.oldGroup!=b.oldGroup) return a.oldGroup<b.oldGroup;
		const int role=_stricmp(a.role,b.role); if(role) return role<0;
		if(a.pos.x!=b.pos.x) return a.pos.x<b.pos.x;
		if(a.pos.z!=b.pos.z) return a.pos.z<b.pos.z;
		return a.pos.y<b.pos.y;
	};
	std::sort(pending.begin(),pending.end(),before);
	for(size_t i=0;i<pending.size();)
	{
		size_t end=i+1;
		while(end<pending.size() && !before(pending[i],pending[end]) && !before(pending[end],pending[i])) ++end;
		// Indistinguishable craft take one group together. Reserving the whole
		// batch avoids a local winner for the last slot of a partly full group.
		const int chosen=end-i<=10 ? SetAutomaticSquadGroup(pending[i].h,(int)(end-i)) : -1;
		if(chosen>0)
			for(size_t j=i;j<end;++j)
			{
				if(j!=i) SetGroup(pending[j].h,chosen);
				VrvLog("ConsolidateGroups: recovered inaccessible unit %d from %d to %d",pending[j].h,pending[j].oldGroup,chosen);
			}
		i=end;
	}
}

// Talkative auto units off (local games). A VRV order to a player's unit
// goes at priority 0, and at priority 0 the unit says its radio line (goMsg,
// attackMsg...) as if the player had ordered it; SetVerbose(false) only
// silences priority 1 (GBD LUA.md, AI Orders), which takes the unit out of
// the player's hands (kPLAYER_PRIORITY). So quiet means fewer orders: no
// patrol rounds (UnitDefense::SetQuiet), and idle scavengers at home try
// again less often (kHOME_RETRY_SECONDS_QUIET). Attack and kill reports are
// silent in the ODFs instead (tools/New-AiOverrides.ps1).
bool UnitOrders::Talkative(void) const
{
	return IsNetworkOn() && m_HealVars ? IFace_GetInteger("options.instant.bool27")==1 : m_Tail.settings.Talkative!=0;
}

bool UnitOrders::Quiet(void) const
{
	return m_ReactiveGoto && !m_Tail.settings.Talkative;
}

// New units of the local team start their VRV job, and with StackGroups
// join a group of their own type (see UnitOrders.h).
void UnitOrders::StartNewUnits(int TPS)
{
	int kept = 0;
	for(int i = 0; i < m_NumNewUnits; ++i)
	{
		const Handle h = m_NewUnit[i];
		if((h == 0) || !IsAround(h) || IsPlayer(h))
			continue;
		// A craft a pilot got into (NoteBoarding): regroup it once the pilot
		// is aboard. It gets no new job: boarding is not a new unit.
		if(m_NewUnitCmd[i] <= kBOARDED_BASE)
		{
			if(!HasPilot(h))
			{
				if((m_TurnCounter - m_NewUnitTurn[i]) < (int)(kBOARDED_WAIT_SECONDS * TPS))
				{
					m_NewUnit[kept] = h;
					m_NewUnitTurn[kept] = m_NewUnitTurn[i];
					m_NewUnitCmd[kept] = m_NewUnitCmd[i];
					m_NewUnitStarting[kept] = m_NewUnitStarting[i];
					++kept;
				}
				continue;
			}
			if(!vrv::orders::TeamValue(GetTeamNum(h),4,m_Tail.settings.StackGroups?0:1))
				RegroupBoarded(h, kBOARDED_BASE - m_NewUnitCmd[i] - 1);
			continue;
		}
		// Explicit tactical jobs take ownership immediately, even while the
		// engine still reports the factory's initial CMD_GO or idle command.
		if(m_Defense.HasJob(h) || m_Hunt.HasJob(h) || m_Waypoints.HasActiveQueue(h)) continue;
		const int command = GetCurrentCommand(h);
		if(m_NewUnitCmd[i] < 0)
		{
			m_NewUnitCmd[i] = command; // what the game gave it
			// Choose the initial group once, before waiting for rollout. A
			// player's later group move must not be undone when rollout ends.
			if(!vrv::orders::TeamValue(GetTeamNum(h),4,m_Tail.settings.StackGroups?0:1) && IsSquadCraft(h) &&
				(command == CMD_NONE || command == CMD_GO || command == CMD_STOP))
				StackIntoSameGroup(h);
		}
		// Chillzone: grouped, no job (SetLeaveNewUnits).
		if(m_LeaveNewUnits)
			continue;
		if((m_TurnCounter - m_NewUnitTurn[i]) < (int)(kNEW_UNIT_SECONDS * TPS))
		{
			m_NewUnit[kept] = h;
			m_NewUnitTurn[kept] = m_NewUnitTurn[i];
			m_NewUnitCmd[kept] = m_NewUnitCmd[i];
			m_NewUnitStarting[kept] = m_NewUnitStarting[i];
			++kept;
			continue;
		}
		// Still driving out of the factory on the game's first Go To: its job
		// starts when it is out (a Defend started now ends at the next look,
		// "got command 3, job off"), at most kNEW_UNIT_EXIT_SECONDS later.
		if((command == CMD_GO) && (command == m_NewUnitCmd[i]) &&
			((m_TurnCounter - m_NewUnitTurn[i]) < kNEW_UNIT_EXIT_SECONDS * TPS))
		{
			m_NewUnit[kept] = h;
			m_NewUnitTurn[kept] = m_NewUnitTurn[i];
			m_NewUnitCmd[kept] = m_NewUnitCmd[i];
			m_NewUnitStarting[kept] = m_NewUnitStarting[i];
			++kept;
			continue;
		}
		Settings set = m_Tail.settings;
		const int team=GetTeamNum(h);
		set.ScavAuto=!vrv::orders::TeamValue(team,0,set.ScavAuto?0:1);
		set.NewUnits=vrv::orders::TeamValue(team,3,set.NewUnits);
		char objClass[64] = "";
		GetObjInfo(h, Get_GOClass, objClass);
		const bool scav = IsClass(objClass, "CLASS_SCAVENGER") || IsClass(objClass, "CLASS_SCAVENGERH");
		char odf[64] = "";
		GetObjInfo(h, Get_CFG, odf);
		// The starting force defends first, whatever the new-units setting says:
		// an autonomous opening must not drive allied craft at the enemy before
		// the player has given an order (SRC-613). Medics keep Heal All below.
		if(m_NewUnitStarting[i] &&
			(IsFighterClass(objClass) || IsClass(objClass, "CLASS_ARTILLERY")) && m_Defense.StartDefend(h))
		{
			VrvLog("New unit: %s %d (command %d) starts Defend (starting force)", odf, h, command);
			continue;
		}
		if(set.NewUnits == NEW_OFF)
			continue;
		// A command other than the game's first one (or none) is the player's.
		if((command != CMD_NONE) && (command != CMD_STOP) && (command != m_NewUnitCmd[i]))
		{
			VrvLog("New unit: %s %d has command %d from the player, left alone", odf, h, command);
			continue;
		}
		const bool truck = IsClass(objClass, "CLASS_SERVICE") || IsClass(objClass, "CLASS_SERVICEH");
		const bool turret = IsClass(objClass, "CLASS_TURRETTANK");
		const bool artillery = IsClass(objClass, "CLASS_ARTILLERY");
		const char *job = NULL;
		// The opening's first scavenger collects immediately, even before
		// loose scrap has been discovered. The second starts Find Pool.
		// Shared creation sequence, not registration order or local handle bits.
		if(scav && set.ScavAuto)
		{
			bool firstScav = true;
			int ownSlot = -1;
			for(int s = 0; s < m_NumScavs; ++s)
			{
				const Handle other = m_Scav[s];
				if(other == h) ownSlot = s;
				if(other && IsAround(other) && IsAlive2(other) && !IsDeployed(other) && GetTeamNum(other) == team &&
					(static_cast<unsigned>(other) & 0xfffff) < (static_cast<unsigned>(h) & 0xfffff)) firstScav = false;
			}
			SetCommand(h, firstScav ? CMD_SCAVENGE : CMD_HUNT, kPLAYER_PRIORITY);
			if(firstScav && ownSlot >= 0)
			{
				Vector pos; GetPosition(h, pos);
				m_Tail.scavMovedX[ownSlot] = pos.x; m_Tail.scavMovedZ[ownSlot] = pos.z;
				m_Tail.scavMovedTurn[ownSlot] = m_TurnCounter;
				m_Tail.scavIdleSince[ownSlot] = -1;
			}
			job = firstScav ? "Scavenge (first scavenger)" : "Find Pool";
		}
		// A turret starts the job chosen for new turrets; Defend Pools takes
		// one that Defend or Secure Pools cannot (no base, no free pool).
		else if(turret && (vrv::orders::TeamValue(team,24,m_NewTurrets) == NEW_TURRET_DEFEND) &&
			m_Defense.StartBaseTurret(h, vrv::orders::TeamValue(team,17,m_DefendDeepness)))
			job = "Defend";
		else if(turret && (vrv::orders::TeamValue(team,24,m_NewTurrets) == NEW_TURRET_SECURE) &&
			(m_Defense.StartSecureTurrets(team, &h, 1, m_Pool, m_NumPools, vrv::orders::TeamValue(team,15,m_SecureMode)) > 0))
			job = "Secure Pools";
		else if(IsFighterClass(objClass) && set.NewUnits == NEW_SECURE &&
			StartSecureOrder(team, {h}, vrv::orders::TeamValue(team,15,m_SecureMode),
				vrv::orders::TeamValue(team,8,m_TurretSecureShare)) > 0)
			job = "Secure Pools";
		else if(scav || truck || turret || (IsFighterClass(objClass) && !artillery && (set.NewUnits == NEW_HUNT)))
		{
			// Find Pool, Heal All, Defend Pools and Hunt are the Hunt command.
			SetCommand(h, CMD_HUNT, kPLAYER_PRIORITY);
			job = scav ? "Find Pool" : (truck ? "Heal All" : (turret ? "Defend Pools" : "Hunt"));
		}
		else if((IsFighterClass(objClass) || artillery) && m_Defense.StartDefend(h))
			job = "Defend";
		if(job != NULL)
			VrvLog("New unit: %s %d (command %d) starts %s", odf, h, command, job);
	}
	m_NumNewUnits = kept;
}

// A craft of a human team's starting force joins the new units, so it takes
// its job as if just built and the game starts autonomous. Not the player,
// not scavengers (scavenger autonomy sends them), not one with an order or a
// job already (a unit the player ordered before the sweep keeps it).
void UnitOrders::QueueStartingUnit(Handle h, const char *ObjClass)
{
	if(!m_ReactiveGoto || (m_NumNewUnits >= MAX_NEW_UNITS) ||
		(h == 0) || !IsAround(h) || IsPlayer(h) || !IsHumanTeam(GetTeamNum(h)))
		return;
	// T-770: the starting force takes Defend even when the player switched
	// new-unit autonomy off; that setting is about units built later.
	if(!IsFighterClass(ObjClass) && !IsClass(ObjClass, "CLASS_TURRETTANK") &&
		!IsClass(ObjClass, "CLASS_SERVICE") && !IsClass(ObjClass, "CLASS_SERVICEH"))
		return;
	// Chillzone's map craft hold from the first turn: they still join groups.
	if(((GetCurrentCommand(h) != CMD_NONE) && !m_LeaveNewUnits) || m_Defense.HasJob(h) || m_Hunt.HasJob(h))
		return;
	for(int i = 0; i < m_NumNewUnits; ++i)
		if(m_NewUnit[i] == h)
			return;
	m_NewUnit[m_NumNewUnits] = h;
	m_NewUnitTurn[m_NumNewUnits] = m_TurnCounter;
	m_NewUnitCmd[m_NumNewUnits] = -1;
	m_NewUnitStarting[m_NumNewUnits] = true; // the game's starting force
	++m_NumNewUnits;
}


// --------------------------------------------------------------------------
// Scavenger autonomy (see UnitOrders.h)

void UnitOrders::ScavAutonomy(int TPS)
{
	if(m_TurnCounter < m_Tail.nextAuto)
		return;
	m_Tail.nextAuto = m_TurnCounter + kAUTO_SECONDS * TPS;

	bool teams[MAX_TEAMS];
	memset(teams, 0, sizeof(teams));
	for(int s = 0; s < m_NumScavs; ++s)
	{
		const Handle scav = m_Scav[s];
		if((scav != 0) && IsAround(scav) && IsHumanTeam(GetTeamNum(scav)))
			teams[GetTeamNum(scav)] = true;
	}

	for(int team = 1; team < MAX_TEAMS; ++team)
	{
		if(!teams[team])
			continue;
		// Loose scrap by the base and nobody collecting it there: one
		// scavenger (KeepScrapNearBase below) does, before any takes a pool.
		const bool needKeeper = NeedScrapKeeper(team, 0, TPS);
		// Pools free and safe for this team: -1 not looked at yet.
		signed char poolOk[MAX_POOLS];
		memset(poolOk, -1, sizeof(poolOk));
		int bestS = -1, bestP = -1;
		bool ambiguous = false;
		float bestScore = 1.0e30f;
		bool idle[MAX_SCAVS];
		bool stuckScav[MAX_SCAVS];
		bool ready[MAX_SCAVS];
		memset(idle, 0, sizeof(idle));
		memset(stuckScav, 0, sizeof(stuckScav));
		memset(ready, 0, sizeof(ready));
		for(int s = 0; s < m_NumScavs; ++s)
		{
			const Handle scav = m_Scav[s];
			if((scav == 0) || !IsAround(scav) || (GetTeamNum(scav) != team))
				continue;
			if(m_Waypoints.HasActiveQueue(scav))
			{
				m_Tail.scavIdleSince[s] = -1;
				continue; // A manual Satellite resource area owns this scavenger.
			}
			char objClass[64] = "";
			GetObjInfo(scav, Get_GOClass, objClass);
			if(IsDeployed(scav) || IsClass(objClass, "CLASS_EXTRACTOR"))
			{
				m_Tail.scavIdleSince[s] = -1;
				continue;
			}
			const int command = GetCurrentCommand(scav);
			Vector pos;
			GetPosition(scav, pos);
			if((command != CMD_SCAVENGE) || (fabsf(pos.x - m_Tail.scavMovedX[s]) > kSCAVENGE_MOVED) ||
				(fabsf(pos.z - m_Tail.scavMovedZ[s]) > kSCAVENGE_MOVED))
			{
				m_Tail.scavMovedX[s] = pos.x;
				m_Tail.scavMovedZ[s] = pos.z;
				m_Tail.scavMovedTurn[s] = m_TurnCounter;
			}
			// On Scavenge but going nowhere: no scrap within its reach.
			const bool stuck = (command == CMD_SCAVENGE) && (m_ScavPool[s] < 0) && (m_Tail.scavAuto[s] == SCAV_NONE) &&
				((m_TurnCounter - m_Tail.scavMovedTurn[s]) >= kSCAVENGE_STUCK_SECONDS * TPS);
			const bool standing = (command == CMD_NONE) && (m_ScavPool[s] < 0) && (m_Tail.scavAuto[s] == SCAV_NONE);
			if(!standing)
				m_Tail.scavIdleSince[s] = -1;
			else if(m_Tail.scavIdleSince[s] < 0)
				m_Tail.scavIdleSince[s] = m_TurnCounter;
			if(vrv::orders::TeamValue(team,0,m_Tail.settings.ScavAuto?0:1))
				continue;
			if(ScavRepair(s, TPS))
				continue;
			ready[s] = true;
			// With autonomy enabled, one healthy scavenger takes a free pool
			// before loose-scrap redistribution. Hold, Go To and Follow stay
			// manual, and so does Scavenge while there is scrap to collect: only
			// a scavenger standing about or out of scrap goes for a pool (seen in
			// play: scavengers ordered to Scavenge were sent to pools).
			idle[s] = stuck || (standing && ((m_TurnCounter - m_Tail.scavIdleSince[s]) >= kIDLE_SECONDS * TPS));
			stuckScav[s] = stuck;
			const float health = GetHealth(scav);
			if((m_ScavPool[s] < 0) && (m_Tail.scavAuto[s] == SCAV_NONE) &&
				(standing || stuck) && (health >= kAUTO_DEPLOY_HEALTH))
			{
				for(int p = 0; p < m_NumPools; ++p)
				{
					if((m_Pool[p] == 0) || !IsAround(m_Pool[p]))
						continue;
					const float d = DistanceTo(scav, m_Pool[p]);
					if(d > kAUTO_POOL_RANGE)
						continue;
					const float score = d / health;
					if(score > bestScore)
						continue;
					if(poolOk[p] < 0)
					{
						Vector where;
						GetPosition(m_Pool[p], where);
						poolOk[p] = ((m_TurnCounter >= m_Tail.poolRetry[p]) && !PoolTaken(p, 0) &&
							!m_Defense.EnemyNear(team, where, kPOOL_DANGER_DISTANCE) &&
							!m_Defense.NearEnemyBase(team, where, kAUTO_ENEMY_BASE)) ? 1 : 0;
					}
					if(poolOk[p] == 0)
						continue;
					if(score == bestScore && bestS >= 0)
					{
						const int place = CompareOrderPlace(scav, m_Scav[bestS]);
						const int pool = place == 0 ? CompareOrderPlace(m_Pool[p], m_Pool[bestP]) : 0;
						if(place > 0 || (place == 0 && pool > 0)) continue;
						if(place == 0 && pool == 0) { ambiguous = true; continue; }
					}
					bestScore = score;
					bestS = s;
					bestP = p;
					ambiguous = false;
				}
			}
		}
		if(ambiguous) bestS = -1;
		// The scrap by the base first: the free scavenger nearest the base
		// collects it (the one picked for a pool too, which then waits).
		int keeper = -1;
		if(needKeeper)
		{
			keeper = KeepScrapNearBase(team, idle, stuckScav);
			if(keeper == bestS)
				bestS = -1;
		}
		// One scavenger per team and pass deploys.
		if(bestS >= 0)
		{
			VrvLog("Scavenger autonomy: team %d scavenger %d (%.0f %%) takes a free pool", team, m_Scav[bestS],
				100.0f * GetHealth(m_Scav[bestS]));
			SendToPool(bestS, bestP);
			m_Tail.scavAuto[bestS] = SCAV_POOL;
			m_Tail.scavIdleSince[bestS] = -1;
		}
		// Choose first, act second. A provisional pool winner must not skip
		// its scrap work merely because it appeared earlier in a local array.
		for(int s = 0; s < m_NumScavs; ++s)
		{
			if(!ready[s] || s == bestS || s == keeper) continue;
			const Handle scav = m_Scav[s];
			Vector pos; GetPosition(scav, pos);
			if(GetCurrentCommand(scav) == CMD_SCAVENGE && m_ScavPool[s] < 0 && m_Tail.scavAuto[s] == SCAV_NONE &&
				m_Defense.ScavsNearScrap(team, pos, 95.0f, scav) >= 2)
			{
				const Handle zone = m_Defense.PickScrapZone(team, scav, pos, 2);
				if(zone && IsAround(zone))
				{
					Vector where; GetPosition(zone, where);
					if(DistanceXZ(pos, where) > 120.0f)
					{
						Goto(scav, SafeGroundNear(where.x, where.z, 25.0f), kPLAYER_PRIORITY);
						m_Tail.scavIdleStep[s] = IDLE_SCAVENGE;
						m_Tail.scavMovedTurn[s] = m_TurnCounter;
						VrvLog("Scavenger autonomy: scavenger %d spreads to scrap zone at (%.0f, %.0f)", scav, where.x, where.z);
						continue;
					}
				}
			}
			if(idle[s])
			{
				// This pass already used the one-pool-per-pass slot; let healthy
				// standing scavengers wait one pass for the next free pool before
				// falling back to loose-scrap Scavenge.
				if((bestS >= 0) && !stuckScav[s] && (GetCurrentCommand(scav) == CMD_NONE) &&
					(GetHealth(scav) >= kAUTO_DEPLOY_HEALTH))
					continue;
				ScavIdle(s, TPS, stuckScav[s]);
			}
		}
	}
}

// True when loose scrap lies within kHOME_SCRAP_RANGE of Team's recycler and
// none of its scavengers (Exclude aside) is collecting there: on Scavenge,
// moving, near the base, or driving to scrap there.
bool UnitOrders::NeedScrapKeeper(int Team, Handle Exclude, int TPS) const
{
	const Handle recy = GetObjectByTeamSlot(Team, DLL_TEAM_SLOT_RECYCLER);
	if((recy == 0) || !IsAround(recy))
		return false;
	Vector home;
	GetPosition(recy, home);
	if(!m_Defense.ScrapNear(home, kHOME_SCRAP_RANGE))
		return false;
	for(int s = 0; s < m_NumScavs; ++s)
	{
		const Handle scav = m_Scav[s];
		if((scav == 0) || (scav == Exclude) || !IsAround(scav) || (GetTeamNum(scav) != Team) || IsDeployed(scav))
			continue;
		const int command = GetCurrentCommand(scav);
		const bool collecting = (command == CMD_SCAVENGE) && ((m_TurnCounter - m_Tail.scavMovedTurn[s]) < kSCAVENGE_STUCK_SECONDS * TPS);
		const bool going = (command == CMD_GO) && (m_ScavPool[s] < 0) && (m_Tail.scavIdleStep[s] == IDLE_SCAVENGE) &&
			(DistanceXZ(GetCurrentCommandWhere(scav), home) < kHOME_SCRAP_RANGE + 100.0f);
		if((collecting && (DistanceTo(scav, recy) < kHOME_SCRAP_RANGE + 100.0f)) || going)
			return false;
	}
	return true;
}

// Sends the free scavenger of Team nearest its base (standing, out of scrap,
// or picked for a pool) to the loose scrap there. Returns its index, -1 if
// there is none.
int UnitOrders::KeepScrapNearBase(int Team, const bool *Idle, const bool *Stuck)
{
	const Handle recy = GetObjectByTeamSlot(Team, DLL_TEAM_SLOT_RECYCLER);
	if((recy == 0) || !IsAround(recy))
		return -1;
	Vector home;
	GetPosition(recy, home);
	int best = -1;
	bool ambiguous = false;
	float bestDistance = 1.0e30f;
	for(int s = 0; s < m_NumScavs; ++s)
	{
		const Handle scav = m_Scav[s];
		if((scav == 0) || !IsAround(scav) || (GetTeamNum(scav) != Team) || IsDeployed(scav) || m_Waypoints.HasActiveQueue(scav) ||
			(m_ScavPool[s] >= 0) || (m_Tail.scavAuto[s] != SCAV_NONE) || (GetHealth(scav) < kAUTO_DEPLOY_HEALTH))
			continue;
		const int command = GetCurrentCommand(scav);
		if(!Idle[s] && !Stuck[s] && (command != CMD_NONE) && (command != CMD_SCAVENGE))
			continue; // Hold, Go To, Follow: the player's
		const float d = DistanceTo(scav, recy);
		const int place = best >= 0 ? CompareOrderPlace(scav, m_Scav[best]) : -1;
		if(d < bestDistance || (d == bestDistance && place < 0))
		{
			bestDistance = d;
			best = s;
			ambiguous = false;
		}
		else if(d == bestDistance && place == 0) ambiguous = true;
	}
	if(best < 0 || ambiguous)
		return -1;
	const Handle scav = m_Scav[best];
	const Handle zone = m_Defense.PickScrapZone(Team, scav, home, 3);
	Vector zpos = home;
	if((zone != 0) && IsAround(zone))
		GetPosition(zone, zpos);
	if((zone != 0) && (DistanceXZ(zpos, home) < kHOME_SCRAP_RANGE) && (DistanceTo(scav, zone) > 95.0f))
	{
		Goto(scav, SafeGroundNear(zpos.x, zpos.z, 25.0f), kPLAYER_PRIORITY);
		m_Tail.scavIdleStep[best] = IDLE_SCAVENGE;
	}
	else
	{
		SetCommand(scav, CMD_SCAVENGE, kPLAYER_PRIORITY);
		m_Tail.scavIdleStep[best] = IDLE_SCAVENGED;
	}
	m_Tail.scavIdleTurn[best] = m_TurnCounter;
	m_Tail.scavIdleSince[best] = -1;
	m_Tail.scavMovedTurn[best] = m_TurnCounter;
	VrvLog("Scavenger autonomy: team %d scavenger %d collects the loose scrap by the base (%.0f, %.0f)", Team, scav, zpos.x, zpos.z);
	return best;
}

// Low health: to a service pod or the service bay, then back to what it
// did. True while the scavenger is on that trip (or was just sent).
bool UnitOrders::ScavRepair(int s, int TPS)
{
	if(!vrv::hostpolicy::SessionEffective(vrv::hostpolicy::AutoRepair))
		return false;
	const Handle scav = m_Scav[s];
	const int command = GetCurrentCommand(scav);
	const float health = GetHealth(scav);
	// A manual Satellite task owns the scavenger. An automatic repair trip
	// already under way is dropped too: its first leg is a plain Go To, so it
	// would otherwise keep steering the craft past the player's route.
	if(m_Waypoints.HasActiveQueue(scav))
	{
		if(m_Tail.scavAuto[s] == SCAV_REPAIR)
		{
			VrvLog("Scavenger autonomy: scavenger %d got a manual Satellite order on its repair trip", scav);
			m_Tail.scavAuto[s] = SCAV_NONE;
			m_Tail.scavResumePool[s] = -1;
		}
		return false;
	}
	if(m_Tail.scavAuto[s] == SCAV_REPAIR)
	{
		const Handle spot = m_Tail.scavRepairSpot[s];
		if((command != CMD_NONE) && (command != CMD_GO) && (command != CMD_GET_REPAIR))
		{
			VrvLog("Scavenger autonomy: scavenger %d got command %d on its repair trip", scav, command);
			m_Tail.scavAuto[s] = SCAV_NONE;
			m_Tail.scavResumePool[s] = -1;
			return false;
		}
		const bool healed = health >= kREPAIRED;
		const bool gone = (spot == 0) || !IsAround(spot);
		const bool tooLong = (m_TurnCounter - m_Tail.scavRepairStarted[s]) > kREPAIR_MAX_SECONDS * TPS;
		if(!healed && !gone && !tooLong)
		{
			if(m_Tail.scavRepairDepot[s])
			{
				Vector at;
				GetPosition(spot, at);
				const float dist = DistanceTo(scav, spot);
				if(dist > 55.0f)
				{
					if(command != CMD_GO)
						Goto(scav, SafeGroundNear(at.x, at.z, 35.0f), kPLAYER_PRIORITY);
					return true;
				}
				if((command == CMD_NONE) && (dist > kREPAIR_AT_DEPOT))
					Goto(scav, SafeGroundNear(at.x, at.z, 22.0f), kPLAYER_PRIORITY);
				return true;
			}
			if(command != CMD_NONE)
				return true; // on its way
		}
		VrvLog("Scavenger autonomy: scavenger %d back from repair at %.0f %%", scav, 100.0f * health);
		m_Tail.scavAuto[s] = SCAV_NONE;
		m_Tail.scavRepairSpot[s] = 0;
		const int again = healed ? 0 : ((health <= 0.05f) ? kREPAIR_DEAD_SECONDS : kREPAIR_AGAIN_SECONDS);
		m_Tail.scavRepairRetry[s] = m_TurnCounter + again * TPS;
		ScavResume(s);
		return true;
	}

	if((health >= vrv::orders::TeamValue(GetTeamNum(scav),1,m_Tail.settings.RepairPercent) / 100.0f) || (m_TurnCounter < m_Tail.scavRepairRetry[s]))
		return false;
	// Only from its own work: scavenging, standing about, or a pool job.
	const bool own = (command == CMD_SCAVENGE) || (command == CMD_NONE) ||
		((m_ScavPool[s] >= 0) && ((command == CMD_GO) || (command == CMD_DEPLOY)));
	if(!own)
		return false;
	bool depot = false;
	Vector pos;
	GetPosition(scav, pos);
	const Handle spot = m_Defense.RepairSpot(GetTeamNum(scav), pos, kREPAIR_POD_RANGE, depot);
	if(spot == 0)
	{
		m_Tail.scavRepairRetry[s] = m_TurnCounter + kREPAIR_RETRY_SECONDS * TPS;
		return false;
	}
	m_Tail.scavResumePool[s] = m_ScavPool[s];
	m_ScavPool[s] = -1;
	m_Tail.scavAuto[s] = SCAV_REPAIR;
	m_Tail.scavRepairSpot[s] = spot;
	m_Tail.scavRepairDepot[s] = depot ? 1 : 0;
	m_Tail.scavRepairStarted[s] = m_TurnCounter;
	UnitDefense::SendForRepair(scav, spot, depot);
	VrvLog("Scavenger autonomy: scavenger %d at %.0f %% goes for repair (%s)", scav, 100.0f * health,
		depot ? "service bay" : "service pod");
	return true;
}

// After a repair trip: the pool job it broke off, else scavenging.
void UnitOrders::ScavResume(int s)
{
	const int p = m_Tail.scavResumePool[s];
	m_Tail.scavResumePool[s] = -1;
	if((p >= 0) && (p < m_NumPools) && (m_Pool[p] != 0) && IsAround(m_Pool[p]) && !PoolTaken(p, m_Scav[s]))
	{
		SendToPool(s, p);
		m_Tail.scavAuto[s] = SCAV_POOL;
		return;
	}
	SetCommand(m_Scav[s], CMD_SCAVENGE, kPLAYER_PRIORITY);
}

// A scavenger standing about: direct it to an underserved safe scrap cluster
// anywhere on the map first; only drive home to the recycler when no safe
// loose scrap remains.
void UnitOrders::ScavIdle(int s, int TPS, bool Stuck)
{
	const Handle scav = m_Scav[s];
	const int team = GetTeamNum(scav);
	Vector pos;
	GetPosition(scav, pos);
	const Handle zoneScrap = m_Defense.PickScrapZone(team, scav, pos, 2);
	if((zoneScrap != 0) && IsAround(zoneScrap))
	{
		Vector zpos;
		GetPosition(zoneScrap, zpos);
		if(DistanceXZ(pos, zpos) > 95.0f)
		{
			Goto(scav, SafeGroundNear(zpos.x, zpos.z, 25.0f), kPLAYER_PRIORITY);
			m_Tail.scavIdleStep[s] = IDLE_SCAVENGE;
		}
		else
		{
			SetCommand(scav, CMD_SCAVENGE, kPLAYER_PRIORITY);
			m_Tail.scavIdleStep[s] = IDLE_SCAVENGED;
		}
		m_Tail.scavIdleTurn[s] = m_TurnCounter;
		m_Tail.scavIdleSince[s] = -1;
		m_Tail.scavMovedTurn[s] = m_TurnCounter;
		VrvLog("Scavenger autonomy: scavenger %d sent to underserved scrap zone (%d)", scav, zoneScrap);
		return;
	}
	const int since = m_TurnCounter - m_Tail.scavIdleTurn[s];
	const int retry = (Quiet() ? kHOME_RETRY_SECONDS_QUIET : kHOME_RETRY_SECONDS) * TPS;
	int &step = m_Tail.scavIdleStep[s];
	if(Stuck && (step != IDLE_HOME))
		step = IDLE_SCAVENGED;
	else if(Stuck && (since < retry))
		return; // home, waiting
	if(!Stuck && ((step == IDLE_SCAVENGE) || ((step == IDLE_SCAVENGED) && (since >= kSCAVENGE_FAILED_SECONDS * TPS)) ||
		((step == IDLE_HOME) && (since >= retry))))
	{
		SetCommand(scav, CMD_SCAVENGE, kPLAYER_PRIORITY);
		VrvLog("Scavenger autonomy: scavenger %d stands about, scavenges", scav);
		step = IDLE_SCAVENGED;
	}
	else if((step == IDLE_SCAVENGED) || Stuck)
	{
		step = IDLE_HOME;
		const Handle recy = GetObjectByTeamSlot(team, DLL_TEAM_SLOT_RECYCLER);
		if((recy != 0) && (DistanceTo(scav, recy) > kHOME_DISTANCE))
		{
			Vector home;
			GetPosition(recy, home);
			Goto(scav, GroundNear(home, 30.0f, 60.0f), kPLAYER_PRIORITY);
			VrvLog("Scavenger autonomy: scavenger %d has nothing to scavenge, drives home", scav);
		}
	}
	else
		return; // home, waiting
	m_Tail.scavIdleTurn[s] = m_TurnCounter;
	m_Tail.scavIdleSince[s] = -1;
}

// --------------------------------------------------------------------------
// Auto Service Pod (Shift+P)

void UnitOrders::ToggleAutoPods(void)
{
	if(!vrv::hostpolicy::SessionEffective(vrv::hostpolicy::AutoPods))
		return;
	const int team = m_AutomationTeam?m_AutomationTeam:GetLocalPlayerTeamNumber();
	const Handle recy = GetObjectByTeamSlot(team, DLL_TEAM_SLOT_RECYCLER);
	if(m_Tail.podTeam < 0 || m_Tail.podTeam == team)
	{
		m_Tail.podTeam = 0;
		if(recy != 0)
			TellOwner(recy, "Recycler: auto Service Pod off.");
		VrvLog("Auto pods: off");
		return;
	}
	char odf[64];
	if(!PodODF(recy, odf, sizeof(odf)))
	{
		ShowVrvMessage("Recycler: no Service Pod to build.");
		VrvLog("Auto pods: team %d's recycler %d builds no service pod", team, recy);
		return;
	}
	m_Tail.podTeam = team;
	m_Tail.podNext = 0;
	const int podSeconds = vrv::orders::TeamValue(team, 2, m_Tail.settings.PodSeconds);
	char text[96];
	sprintf_s(text, "Recycler: a Service Pod every %d s.", podSeconds);
	TellOwner(recy, text);
	VrvLog("Auto pods: on, team %d builds %s every %d s", team, odf, podSeconds);
}

// While the recycler is deployed and idle, the team has the pod's scrap and
// fewer than kMAX_AUTO_PODS pods lie near it, the recycler builds a pod
// itself: Build() and, at the next look, CMD_DONE (AutoPodDone), both at
// priority 1 like AutoBuild's.
// Keep the initial base anchor even after the recycler moves or is replaced.
// Every machine uses world state; local menu edits are admitted by Options().
void UnitOrders::UpdateBaseNav(void)
{
	for(int team = 1; team < MAX_TEAMS; ++team)
	{
		if(!IsHumanTeam(team)) continue;
		if(!m_BaseNavKnown[team])
		{
			const Handle recy = GetObjectByTeamSlot(team, DLL_TEAM_SLOT_RECYCLER);
			if(!recy || !IsAround(recy)) continue;
			Vector base;
			const int command = GetCurrentCommand(recy);
			if(command == CMD_DROPOFF || command == CMD_DEPLOY) base = GetCurrentCommandWhere(recy);
			else GetPosition(recy, base);
			if(!std::isfinite(base.x) || !std::isfinite(base.z)) continue;
			base.y = TerrainFindFloor(base.x, base.z);
			if(!std::isfinite(base.y)) continue;
			m_BaseNavPosition[3*team] = base.x;
			m_BaseNavPosition[3*team+1] = base.y;
			m_BaseNavPosition[3*team+2] = base.z;
			m_BaseNavKnown[team] = true;
		}
		Handle &nav = m_BaseNav[team];
		m_Defense.SetBaseNav(team,nav);
		if(nav && IsAround(nav))
		{
			char objClass[64] = "";
			GetObjInfo(nav, Get_GOClass, objClass);
			if(GetTeamNum(nav) != team || !IsClass(objClass, "CLASS_NAVBEACON")) nav = 0;
		}
		if(!vrv::orders::TeamValue(team,22,m_AutoBaseNav))
		{
			if(nav && IsAround(nav)) RemoveObject(nav);
			nav = 0;
			continue;
		}
		Vector base(m_BaseNavPosition[3*team], m_BaseNavPosition[3*team+1], m_BaseNavPosition[3*team+2]);
		Handle service=GetObjectByTeamSlot(team,DLL_TEAM_SLOT_SERVICE);
		const auto repairing=[team](Handle h) {
			if(!h || !IsAround(h) || !IsAlive2(h) || GetTeamNum(h)!=team || !IsPowered(h)) return false;
			char cls[64]="";GetObjInfo(h,Get_GOClass,cls);
			return IsClass(cls,"CLASS_SUPPLYDEPOT"); // Service Bay, Dower, inherited mod variants.
		};
		if(!repairing(service)) {
			service=0;size_t count=0;GetAllGameObjectHandles(count,NULL);std::vector<Handle> handles(count);
			float best=1.0e30f;
			if(count && GetAllGameObjectHandles(count,handles.data())) for(Handle h:handles) if(repairing(h)) {
				Vector at;GetPosition(h,at);const float distance=DistanceXZ(at,base);
				Vector old(0,0,0);if(service) GetPosition(service,old);
				const unsigned sa=static_cast<unsigned>(h)&0xfffffu,sb=static_cast<unsigned>(service)&0xfffffu;
				const bool before=(at.x<old.x) || (at.x==old.x && (at.z<old.z ||
					(at.z==old.z && (sa!=sb ? sa<sb : h<service))));
				if(!service || distance<best || (distance==best && before)) {service=h;best=distance;}
			}
		}
		if(service) GetPosition(service,base);
		// A repair building is a tall tower: its own position can stand well
		// above the ground, and the owner saw the Base NAV hang in the air.
		// The marker belongs on the ground at the building's x/z.
		if(service && std::isfinite(base.x) && std::isfinite(base.z))
		{
			const float ground = TerrainFindFloor(base.x, base.z);
			if(std::isfinite(ground)) base.y = ground;
		}
		if(nav && IsAround(nav)) {
			Vector old;GetPosition(nav,old);
			if(DistanceXZ(old,base)>0.01f || fabsf(old.y-base.y)>0.01f) {
				Matrix pose;GetPosition(nav,pose);pose.posit=base;SetPosition(nav,pose);
				// The beacon can be nudged away from its spot every turn (a slope,
				// the building), so the same place is put back again and again:
				// only a new place is worth a line (T-786: 1 411 identical ones).
				static float loggedBase[MAX_TEAMS][3] = {};
				if(DistanceXZ(Vector(loggedBase[team][0],0.0f,loggedBase[team][2]),base)>0.5f ||
					fabsf(loggedBase[team][1]-base.y)>0.5f) {
					loggedBase[team][0]=base.x;loggedBase[team][1]=base.y;loggedBase[team][2]=base.z;
					VrvLog("AutoBaseNav: team %d Base moves to %s at (%.0f, %.0f)",team,service?"repair building":"initial base",base.x,base.z);
				}
			}
			continue;
		}
		nav = BuildObject("ibnav", team, base);
		if(nav)
		{
			SetObjectiveName(nav, "Base");
			m_Defense.SetBaseNav(team,nav);
			VrvLog("AutoBaseNav: team %d Base at (%.0f, %.0f)", team, base.x, base.z);
		}
	}
}

// Supply depots of every race make one free pod per mission minute while
// the team has its power. A new bay supplies its bonus immediately, then
// follows its saved sixty-second clock. Only the private free-pod alias
// consumes the two-pod local/team limit; recycler/manual purchases are separate.
void UnitOrders::FreeServicePods(int TPS)
{
	if(GetCurWorld()!=0 || TPS<=0 || m_TurnCounter<0 || m_TurnCounter%TPS ||
		!DoesODFExist("vrv_free_servicepod"))return;
	static std::vector<Handle> all;
	if(!vrv::worldindex::CopyHandles(all, [](size_t &c, Handle *p) { return GetAllGameObjectHandles(c, p); })) return;
	std::vector<Handle> pods;
	for(const Handle h:all) {
		char config[64]={};if(!h || !IsAround(h))continue;
		GetObjInfo(h,Get_CFG,config);CleanODFName(config);
		if(!strcmp(config,"vrv_free_servicepod"))pods.push_back(h);
	}
	std::vector<vrv::armoryscouts::Site> bays;
	for(const Handle bay:all) {
		char kind[64]={};
		if(!bay || !IsAround(bay) || !IsAlive2(bay))continue;
		GetObjInfo(bay,Get_GOClass,kind);
		if(!IsClass(kind,"CLASS_SUPPLYDEPOT"))continue;
		// Keep an unpowered live bay's clock: toggling power must not award
		// another construction bonus. The stock gate below suppresses output.
		const int team=GetTeamNum(bay);if(team<=0 || team>=MAX_TEAMS)continue;
		Matrix place;GetPosition(bay,place);
		bays.push_back({bay,team,place.posit.x,place.posit.y,place.posit.z});
	}
	// Object enumeration/handles can differ after join. Adjacent depots share
	// stock, so use world position/team to choose their production order.
	m_ServicePods.Step(m_TurnCounter,TPS,std::move(bays),[&](const vrv::armoryscouts::Site& bay) {
		if(!IsPowered(bay.handle) || GetPower(bay.team)<0)return 2;
		int stock=0,owned=0;
		for(const Handle pod:pods)if(IsAround(pod)) {
			if(GetTeamNum(pod)==bay.team)++owned;
			Vector p;GetPosition(pod,p);
			const float dx=p.x-bay.x,dz=p.z-bay.z;
			if(dx*dx+dz*dz<=30.f*30.f)++stock;
		}
		return (std::max)(stock,owned);
	},[&](const vrv::armoryscouts::Site& bay) {
		Matrix place;GetPosition(bay.handle,place);
		int stock=0;
		for(Handle pod:pods)if(IsAround(pod)) {
			Vector p;GetPosition(pod,p);const float dx=p.x-bay.x,dz=p.z-bay.z;
			if(dx*dx+dz*dz<=30.f*30.f)++stock;
		}
		place.posit.x+=20.f*place.front.x+(stock?3.f:-3.f)*place.right.x;
		place.posit.z+=20.f*place.front.z+(stock?3.f:-3.f)*place.right.z;
		place.posit.y=TerrainFindFloor(place.posit.x,place.posit.z)+0.5f;
		const Handle pod=BuildObject("vrv_free_servicepod",bay.team,place);
		if(pod)pods.push_back(pod);
	},60,2);
}

void UnitOrders::FreeArmoryScouts(int TPS)
{
	if(GetCurWorld()!=0 || TPS<=0 || m_TurnCounter<0 || m_TurnCounter%TPS)return;
	static std::vector<Handle> all;
	if(!vrv::worldindex::CopyHandles(all, [](size_t &c, Handle *p) { return GetAllGameObjectHandles(c, p); }) || all.size()>65536)return;
	const size_t count=all.size();
	std::vector<vrv::armoryscouts::Site> sites;
	std::vector<Handle> stock;
	for(size_t i=0;i<count && i<all.size();++i) {
		const Handle h=all[i];if(!h || !IsAround(h))continue;
		char config[64]="",kind[64]="";GetObjInfo(h,Get_CFG,config);CleanODFName(config);
		if(vrv::armoryscouts::IsStock(config) && !HasPilot(h))stock.push_back(h);
		const int team=GetTeamNum(h);if(team<=0 || team>=MAX_TEAMS || !IsAlive2(h))continue;
		GetObjInfo(h,Get_GOClass,kind);
		if(!IsClass(kind,"CLASS_ARMORY") && h!=GetObjectByTeamSlot(team,DLL_TEAM_SLOT_ARMORY))continue;
		Vector pos;GetPosition(h,pos);sites.push_back({h,team,pos.x,pos.y,pos.z});
	}
	m_ArmoryScouts.Step(m_TurnCounter,TPS,std::move(sites),[&](const vrv::armoryscouts::Site& site){
		int nearby=0;
		for(Handle h:stock)if(IsAround(h) && !HasPilot(h) && GetTeamNum(h)==site.team) {
			Vector pos;GetPosition(h,pos);const float dx=pos.x-site.x,dz=pos.z-site.z;
			if(dx*dx+dz*dz<=vrv::armoryscouts::kRange*vrv::armoryscouts::kRange)++nearby;
		}
		return nearby;
	},[&](const vrv::armoryscouts::Site& site){
		const auto alias=vrv::armoryscouts::Alias(GetRace(site.handle));
		if(!DoesODFExist(alias.c_str()))return;
		// The Armory hands its free empty scout out of the front bay, the way
		// its crates leave the building (T-910). A native Build order is not an
		// Armory production path: the engine drops it even for the Armory's own
		// stock items, so the craft is created empty at the bay instead.
		Matrix bay;GetPosition(site.handle,bay);
		bay.posit.x+=16.f*bay.front.x;
		bay.posit.z+=16.f*bay.front.z;
		bay.posit.y=TerrainFindFloor(bay.posit.x,bay.posit.z)+0.5f;
		Handle scout=BuildEmptyCraftNear(site.handle,alias.c_str(),site.team,14.f,18.f);
		if(scout) {
			SetPosition(scout,bay);
			stock.push_back(scout);
			VrvLog("Armory empty scout: team %d armory %d launches scout %d %s out of the bay (free, every 300s, cap5 in80m)",site.team,site.handle,scout,alias.c_str());
			return;
		}
		// A crowded bay must not swallow the five-minute bonus.
		scout=BuildEmptyCraftNear(site.handle,alias.c_str(),site.team,25.f,50.f);
		if(scout) {stock.push_back(scout);VrvLog("Armory empty scout: team %d armory %d bay blocked, spawned scout %d %s nearby (free, every 300s, cap5 in80m)",site.team,site.handle,scout,alias.c_str());}
	});
}

// Automatic production uses Build(), which is a native build order and closes
// the player's command panel. In a local game it must wait while the player is
// composing an order in that panel instead of interrupting it. In a network
// game the decision must stay identical on every peer, so the panel (a local
// UI fact) never gates it.
static bool LocalCommandPanelOpen(void)
{
	// Only a command menu being composed pauses production (T-929, SRC-810).
	// A producer's or constructor's page can stay visible with the native menu
	// mode zero, and pausing on that visibility alone kept AutoBuild and Auto
	// Pods idle for as long as the player left the page up.
	return !IsNetworkOn() && vrv::satrts::CommandMenuComposing();
}

// A menu that is being composed must not own automatic production for good:
// after this many seconds the step runs anyway, so a stuck native menu mode
// cannot leave the recycler idle for the rest of the game (T-929, SRC-810).
// Stateless on purpose: every peer reads the same turn.
static bool ProductionMenuWait(int Turn, int TPS)
{
	if(!LocalCommandPanelOpen())
		return false;
	const int window = 15 * ((TPS > 0) ? TPS : 1);
	return ((Turn % window) != 0);
}

static bool ProductionDoneWait(int Turn, int TPS, int QueuedTurn)
{
	if(!LocalCommandPanelOpen())
		return false;
	const int safeTps = (TPS > 0) ? TPS : 1;
	const int window = 15 * safeTps;
	// If Build() broke through an open menu on the 15 s boundary, finish its
	// paired CMD_DONE immediately instead of deadlocking another 15 seconds.
	if(QueuedTurn >= 0 && (QueuedTurn % window) == 0 && (Turn - QueuedTurn) <= safeTps)
		return false;
	// Never let an already-queued Build() sit unstarted for 15 s while a menu
	// stays open (otherwise the native production queue guard cancels it).
	if(QueuedTurn >= 0 && (Turn - QueuedTurn) >= 2 * safeTps)
		return false;
	return ((Turn % window) != 0);
}

static bool ProducerIdle(Handle h)
{
	if((h == 0) || IsBusy(h))
		return false;
	const int cmd = GetCurrentCommand(h);
	return (cmd == CMD_NONE) || (cmd == CMD_DROPOFF) || (cmd == CMD_GO) || (cmd == CMD_STOP);
}

static const char *AutoBuildItem(const CachedODFInfo &Producer, int Slot)
{
	return Producer.upgradedBuildItems[Slot][0] ? Producer.upgradedBuildItems[Slot] : Producer.buildItems[Slot];
}

void UnitOrders::AutoPods(int TPS)
{
	if(TPS > 0) m_LastTPS = TPS;
	if(!vrv::hostpolicy::SessionEffective(vrv::hostpolicy::AutoPods) || ProductionMenuWait(m_TurnCounter, TPS)) return;
	if(m_Tail.podTeam < 0)
	{
		const int owner = m_AutomationTeam?m_AutomationTeam:GetLocalPlayerTeamNumber();
		if(owner <= 0 || owner >= MAX_TEAMS) return;
		const Handle recy = GetObjectByTeamSlot(owner,DLL_TEAM_SLOT_RECYCLER);
		char odf[64];
		if(!recy || !IsAround(recy) || !PodODF(recy,odf,sizeof(odf))) return;
		m_Tail.podTeam = owner;
		m_Tail.podNext = m_TurnCounter + m_Tail.settings.PodSeconds * TPS;
		VrvLog("Auto pods: on by default, team %d builds %s every %d s",owner,odf,m_Tail.settings.PodSeconds);
	}
	const int team = m_Tail.podTeam;
	if(team == 0)
		return;
	const Handle recy = GetObjectByTeamSlot(team, DLL_TEAM_SLOT_RECYCLER);
	if(m_PodCheck && (recy != 0))
	{
		m_PodCheck = false;
		int selected = 0;
		const int done = SelectedOnDone(team, recy, selected);
		if(done > 0)
			VrvLog("Auto pods: the CMD_DONE reached %d selected unit(s)", done);
		if(!IsBusy(recy))
			VrvLog("Auto pods: the recycler did not start the pod (command %d)", GetCurrentCommand(recy));
	}
	if((m_TurnCounter < m_Tail.podNext) || (recy == 0))
		return;
	m_Tail.podNext = m_TurnCounter + m_Tail.settings.PodSeconds * TPS;
	char objClass[64] = "";
	GetObjInfo(recy, Get_GOClass, objClass);
	if(!IsClass(objClass, "CLASS_RECYCLER") || !ProducerIdle(recy) ||
		(m_Build.state != BUILD_IDLE && m_Build.kind == AUTOBUILD_RECYCLER))
		return; // the player's own build (or AutoBuild's) first
	if(m_Build.producer != AUTOBUILD_OFF && GetMaxScrap(team)>0 && GetScrap(team)>=GetMaxScrap(team))
		return; // At Cap, the player's selected unit has priority over a service pod.
	char odf[64];
	if(!PodODF(recy, odf, sizeof(odf)))
		return;
	char cost[16];
	const int scrap = GetODFStringInherited(odf, "GameObjectClass", "scrapCost", cost, sizeof(cost)) ? atoi(cost) : 0;
	if(GetScrap(team) < scrap)
		return;
	if(m_ImmediateBuild[0])
	{
		// Only yield to Recycler immediate AutoBuild when it can afford (or is
		// within one pod's scrap of affording) its chosen item; never stall
		// Auto Pod indefinitely while scrap is well below the unit's cost.
		char recyCfg[64] = "";
		GetObjInfo(recy, Get_CFG, recyCfg);
		if(recyCfg[0])
		{
			const CachedODFInfo *rInfo = GetCachedODFInfo(recyCfg);
			const int slot = (m_AutoRecyclerItem >= 1 && m_AutoRecyclerItem <= 10) ? m_AutoRecyclerItem : 1;
			const char *recyItem = (rInfo && rInfo->exists) ? AutoBuildItem(*rInfo, slot) : NULL;
			if(recyItem && recyItem[0] && CanTeamBuildODF(team, recyItem))
			{
				const CachedODFInfo *uInfo = GetCachedODFInfo(recyItem);
				if(uInfo && uInfo->exists)
				{
					const auto live = vrv::autobuild::ResolveLiveBuild(recyItem, team, uInfo->scrapCost);
					if(live.scrapCost > 0 && GetScrap(team) + scrap >= live.scrapCost)
						return;
				}
			}
		}
	}
	Vector where;
	GetPosition(recy, where);
	const int near = m_Defense.PodsNear(where, kAUTO_POD_RADIUS);
	if(near >= kMAX_AUTO_PODS)
		return;
	vrv::satrts::KeepProductionSelection();
	Build(recy, odf, kBUILD_PRIORITY);
	// Build() closes the player's command panel; restore the selection now.
	vrv::satrts::RestoreProductionSelection();
	m_PodDoneTurn = m_TurnCounter + 1;
	VrvLog("Auto pods: team %d recycler builds %s (%d scrap; %d pod(s) near)", team, odf, scrap, near);
}

// The CMD_DONE that starts the pod's build, at the look after the Build.
void UnitOrders::AutoPodDone(void)
{
	if((m_PodDoneTurn == 0) || (m_TurnCounter < m_PodDoneTurn))
		return;
	if(!vrv::hostpolicy::SessionEffective(vrv::hostpolicy::AutoPods) || ProductionDoneWait(m_TurnCounter, m_LastTPS, m_PodDoneTurn - 1)) return;
	const Handle recy = (m_Tail.podTeam != 0) ? GetObjectByTeamSlot(m_Tail.podTeam, DLL_TEAM_SLOT_RECYCLER) : 0;
	if(recy == 0 || !IsAround(recy)) { m_PodDoneTurn = 0; return; }
	// A player/native command may already have started a different job since
	// the pod was queued. Never send our older completion into that job.
	if(IsBusy(recy)) { m_PodDoneTurn=0; return; }
	// Preserve the player's selection even when a menu opens between the stages.

	m_PodDoneTurn = 0;
	vrv::satrts::KeepProductionSelection();
	SetCommand(recy, CMD_DONE, kBUILD_PRIORITY);
	vrv::satrts::RestoreProductionSelection();
	m_PodCheck = true;
}

// True when Team has at least one live mobile scavenger (not deployed as an extractor).
bool UnitOrders::HasLiveScavenger(int Team) const
{
	for(int s = 0; s < m_NumScavs; ++s)
	{
		const Handle h = m_Scav[s];
		if((h == 0) || !IsAround(h) || (GetTeamNum(h) != Team) || (GetCurHealth(h) <= 0) || IsDeployed(h))
			continue;
		char objClass[64] = "";
		GetObjInfo(h, Get_GOClass, objClass);
		if(IsClass(objClass, "CLASS_SCAVENGER") || IsClass(objClass, "CLASS_SCAVENGERH"))
			return true;
	}
	static std::vector<Handle> handles;
	if(!vrv::worldindex::CopyHandles(handles, [](size_t &c, Handle *p) { return GetAllGameObjectHandles(c, p); }))
		return false;
	const size_t count = handles.size();
	for(size_t i = 0; i < count; ++i)
	{
		const Handle h = handles[i];
		if((h == 0) || !IsAround(h) || (GetTeamNum(h) != Team) || (GetCurHealth(h) <= 0) || IsDeployed(h))
			continue;
		char objClass[64] = "";
		GetObjInfo(h, Get_GOClass, objClass);
		if(IsClass(objClass, "CLASS_SCAVENGER") || IsClass(objClass, "CLASS_SCAVENGERH"))
			return true;
	}
	return false;
}

// Mobile, non-deployed scavengers of the team on the field (excludes deployed extractors).
int UnitOrders::CountScavengers(int Team) const
{
	static std::vector<Handle> handles;
	if(!vrv::worldindex::CopyHandles(handles, [](size_t &c, Handle *p) { return GetAllGameObjectHandles(c, p); }))
		return 0;
	const size_t count = handles.size();
	int found = 0;
	for(size_t i = 0; i < count; ++i)
	{
		const Handle h = handles[i];
		if((h == 0) || !IsAround(h) || (GetTeamNum(h) != Team) || (GetCurHealth(h) <= 0) || IsDeployed(h))
			continue;
		char objClass[64] = "";
		GetObjInfo(h, Get_GOClass, objClass);
		if(IsClass(objClass, "CLASS_SCAVENGER") || IsClass(objClass, "CLASS_SCAVENGERH"))
			++found;
	}
	return found;
}

bool UnitOrders::HasSquadSpace(int Team) const
{
	static std::vector<Handle> handles;
	if(!vrv::worldindex::CopyHandles(handles, [](size_t &c, Handle *p) { return GetAllGameObjectHandles(c, p); }))
		return true;
	const size_t count = handles.size();
	int squads = 0;
	for(size_t i = 0; i < count; ++i)
		if((GetTeamNum(handles[i]) == Team) && IsAlive2(handles[i]) && IsSquadCraft(handles[i]))
			++squads;
	return squads < MaxVisibleSquadGroup() * 10;
}

// The local team's selected units (but Producer), and how many of them
// are on CMD_DONE: a CMD_DONE at priority 0 reached them.
int UnitOrders::SelectedOnDone(int Team, Handle Producer, int &Selected) const
{
	Selected = 0;
	int done = 0;
	static std::vector<Handle> handles;
	if(!vrv::worldindex::CopyHandles(handles, [](size_t &c, Handle *p) { return GetAllGameObjectHandles(c, p); }))
		return 0;
	const size_t count = handles.size();
	for(size_t i = 0; i < count; ++i)
	{
		const Handle h = handles[i];
		if((h == Producer) || (GetTeamNum(h) != Team) || !IsSelected(h))
			continue;
		++Selected;
		if(GetCurrentCommand(h) == CMD_DONE)
			++done;
	}
	return done;
}

// --------------------------------------------------------------------------
// AutoBuild at Cap (see UnitOrders.h)

void UnitOrders::AutoBuildOptions(bool Initial)
{
	if(!m_HealVars) return;
	if(!Initial || !m_TailLoaded)
	{
		const int priority = IFace_GetInteger(kOPT_BUILD_PRIORITY);
		const int recycler = IFace_GetInteger(kOPT_BUILD_RECYCLER);
		const int factory = IFace_GetInteger(kOPT_BUILD_FACTORY);
		if(priority >= AUTOBUILD_OFF && priority <= AUTOBUILD_FACTORY)
		{
			if(Initial || priority != m_Build.producer) m_AutoBuildNext = priority;
			m_Build.producer = priority;
		}
		if(recycler >= 1 && recycler <= 9) m_AutoRecyclerItem = recycler;
		if(factory >= 1 && factory <= 10) m_AutoFactoryItem = factory;
	}
	const int delay = IFace_GetInteger(kOPT_BUILD_DELAY);
	if((delay >= 0) && (delay <= kBUILD_DELAY_MAX)) m_BuildDelay = delay;
	IFace_SetInteger(kOPT_BUILD_DELAY, m_BuildDelay);
	const int minScavengers = IFace_GetInteger(kOPT_MIN_SCAVENGERS);
	m_MinScavengers = vrv::autobuild::ClampedMinimum(minScavengers);
	IFace_SetInteger(kOPT_MIN_SCAVENGERS, m_MinScavengers);
	m_Build.item = m_Build.producer == AUTOBUILD_RECYCLER ? m_AutoRecyclerItem : m_AutoFactoryItem;
	IFace_SetInteger(kOPT_BUILD_PRIORITY,m_Build.producer);
	IFace_SetInteger(kOPT_BUILD_RECYCLER,m_AutoRecyclerItem);
	IFace_SetInteger(kOPT_BUILD_FACTORY,m_AutoFactoryItem);
	// Keep the historical preference as a migration/compatibility mirror.
	const int mirrorItem = m_Build.item > 9 ? 9 : m_Build.item;
	m_BuildSeen = m_Build.producer == AUTOBUILD_OFF ? 0 : mirrorItem+(m_Build.producer == AUTOBUILD_FACTORY ? 10 : 0);
	IFace_SetInteger(kOPT_BUILD_VAR,m_BuildSeen);
}

Handle UnitOrders::BuildProducer(int Team, int Kind) const
{
	const Handle h = GetObjectByTeamSlot(Team, (Kind == AUTOBUILD_RECYCLER) ? DLL_TEAM_SLOT_RECYCLER : DLL_TEAM_SLOT_FACTORY);
	if(h == 0 || !IsAround(h) || !IsAlive2(h))
		return 0;
	char objClass[64] = "";
	GetObjInfo(h, Get_GOClass, objClass);
	return (IsClass(objClass, "CLASS_RECYCLER") || IsClass(objClass, "CLASS_FACTORY")) ? h : 0;
}

// The menu's names of the recycler's (1..9) and the factory's (1..10) build
// items (empty without the producer), written again when a producer or its ODF changes.
void UnitOrders::ShowBuildNames(void)
{
	static char s_LastCfg[2][64] = { "", "" };
	const int team = GetLocalPlayerTeamNumber();
	for(int kind = AUTOBUILD_RECYCLER; kind <= AUTOBUILD_FACTORY; ++kind)
	{
		const Handle producer = BuildProducer(team, kind);
		Handle &shown = (kind == AUTOBUILD_RECYCLER) ? m_BuildNamesRecycler : m_BuildNamesFactory;
		char cfg[64] = "";
		if(producer != 0)
			GetObjInfo(producer, Get_CFG, cfg);
		char *lastCfg = s_LastCfg[kind - 1];
		if((producer == shown) && (_stricmp(cfg, lastCfg) == 0))
			continue;
		shown = producer;
		strcpy_s(lastCfg, 64, cfg);
		const int *strings = (kind == AUTOBUILD_RECYCLER) ? kRECYCLER_NAME_STRINGS : kFACTORY_NAME_STRINGS;
		const int maxSlot = (kind == AUTOBUILD_FACTORY) ? 10 : 9;
		// The same cached list AutoBuildStep builds from, so a Recycler or
		// Factory whose ODFs a mod changed shows the names it will build
		// (FactoryClass and ConstructionRigClass, through inheritance).
		const CachedODFInfo *info = (cfg[0] != '\0') ? GetCachedODFInfo(cfg) : NULL;
		for(int n = 1; n <= maxSlot; ++n)
		{
			char var[48];
			if(n <= 9)
				sprintf_s(var, "options.instant.string%d", strings[n - 1]);
			else
				strcpy_s(var, kFACTORY_NAME_STRING10);
			const char *odf = ((info != NULL) && info->exists) ? AutoBuildItem(*info, n) : "";
			char name[64] = "";
			if((odf[0] != '\0') && !GetODFStringInherited(odf, "GameObjectClass", "unitName", name, sizeof(name)))
				strcpy_s(name, odf);
			char formatted[64];
			if(_stricmp(name, "CONSTRUCTOR") == 0)
				strcpy_s(formatted, "Construct");
			else if(_stricmp(name, "SERVICE TRUCK") == 0)
				strcpy_s(formatted, "Serv Truck");
			else if(_stricmp(name, "SERVICE POD") == 0)
				strcpy_s(formatted, "Serv Pod");
			else if(_stricmp(name, "EMPTY SCOUT") == 0)
				strcpy_s(formatted, "Scout (E)");
			else if(_strnicmp(name, "SERVICE ", 8) == 0)
				sprintf_s(formatted, "Serv %s", name + 8);
			else if(_strnicmp(name, "EMPTY ", 6) == 0)
				sprintf_s(formatted, "%s (E)", name + 6);
			else
				strcpy_s(formatted, name);
			IFace_SetString(var, formatted);
		}
	}
}

// The producer builds the unit itself: Build() queues it and a CMD_DONE at
// the next look starts it (GBD's LUA.md, Build), both at priority 1 (a
// CMD_DONE at priority 0 reached the units the player had selected). The
// Build takes the player's selection away, so it waits until nothing is
// selected. Once a second: with the scrap full and the producer idle, the
// next one is queued; a build that does not start within
// kBUILD_START_SECONDS is given up.
void UnitOrders::AutoBuildStep(int TPS)
{
	if(TPS > 0) m_LastTPS = TPS;
	if(!vrv::hostpolicy::SessionEffective(vrv::hostpolicy::AutoBuild) || ProductionMenuWait(m_TurnCounter, TPS)) return;
	const int team = m_AutomationTeam?m_AutomationTeam:GetLocalPlayerTeamNumber();
	const bool full = GetMaxScrap(team) > 0 && GetScrap(team) >= GetMaxScrap(team);
	const int delay = (m_BuildDelay < 0) ? 0 : (m_BuildDelay > kBUILD_DELAY_MAX ? kBUILD_DELAY_MAX : m_BuildDelay);
	// The wait runs from the turn the scrap was first seen full: the player keeps
	// it for an item of their own, and AutoBuild spends it only after the wait.
	if(full && (m_Build.producer != AUTOBUILD_OFF))
	{
		if(m_CapFullTurn < 0)
		{
			m_CapFullTurn = m_TurnCounter;
			if(delay > 0) VrvLog("AutoBuild: scrap full (%d), holding it for %d s", GetMaxScrap(team), delay);
		}
	}
	else m_CapFullTurn = -1;
	const auto enabled=[&](int kind) {return kind>=1 && kind<=2 && (m_ImmediateBuild[kind-1] || (m_Build.producer!=AUTOBUILD_OFF && full));};
	int kind = m_AutoBuildNext >= AUTOBUILD_RECYCLER && m_AutoBuildNext <= AUTOBUILD_FACTORY ? m_AutoBuildNext : m_Build.producer;
	if(kind<1 || kind>2) kind=AUTOBUILD_RECYCLER;
	Handle planned = enabled(kind) ? BuildProducer(team,kind) : 0;
	if(!planned || !ProducerIdle(planned) || (IsBuilding(planned) && !IsPowered(planned)))
	{
		kind = kind == AUTOBUILD_RECYCLER ? AUTOBUILD_FACTORY : AUTOBUILD_RECYCLER;
		planned = enabled(kind)?BuildProducer(team,kind):0;
	}
	Handle producer = m_Build.state != BUILD_IDLE ? BuildProducer(team,m_Build.kind) : planned;
	if((m_Build.state != BUILD_IDLE) && (producer == 0))
	{
		VrvLog("AutoBuild: %s lost while it built %s", kPRODUCER_NAME[m_Build.kind], m_Build.odf);
		m_Build.state = BUILD_IDLE;
		return;
	}
	switch(m_Build.state)
	{
	case BUILD_QUEUED:
		if((m_TurnCounter - m_Build.stateTurn) > (int)(kBUILD_START_SECONDS * TPS))
		{
			VrvLog("AutoBuild: %s queued %s timed out before CMD_DONE", kPRODUCER_NAME[m_Build.kind], m_Build.odf);
			m_Build.state = BUILD_IDLE;
			break;
		}
		return; // its CMD_DONE comes at the next look (AutoBuildDone)
	case BUILD_DONE_SENT:
	{
		// Did the CMD_DONE reach anyone else? (It did at priority 0.)
		int selected = 0;
		const int done = SelectedOnDone(team, producer, selected);
		if((m_Build.checked == 0) && (done > 0))
			VrvLog("AutoBuild: the CMD_DONE reached %d selected unit(s)", done);
		m_Build.checked = 1;
		if(IsBusy(producer))
		{
			m_Build.state = BUILD_BUSY;
			m_Build.stateTurn = m_TurnCounter;
			VrvLog("AutoBuild: %s builds %s", kPRODUCER_NAME[m_Build.kind], m_Build.odf);
		}
		else
		{
			const int cmd = GetCurrentCommand(producer);
			const int waited = m_TurnCounter - m_Build.stateTurn;
			if((waited > (int)(kBUILD_START_SECONDS * TPS)) ||
				((waited >= TPS) && (cmd != CMD_BUILD) && (cmd != CMD_DONE)))
			{
				m_Build.state = BUILD_IDLE;
				VrvLog("AutoBuild: %s did not start %s (command %d)", kPRODUCER_NAME[m_Build.kind], m_Build.odf, cmd);
			}
		}
		return;
	}
	case BUILD_BUSY:
		if(IsBusy(producer))
		{
			// Native producers own their running jobs. Monitor the next queued
			// order while both can continue producing independently.
			if(!planned || planned == producer || !ProducerIdle(planned) ||
				(IsBuilding(planned) && !IsPowered(planned)) || !enabled(kind)) return;
			m_Build.state = BUILD_IDLE;
			producer = planned;
			break;
		}
		if(m_Build.kind == AUTOBUILD_RECYCLER && m_AutoScavPendingSpawn[team])
		{
			const CachedODFInfo *doneInfo = GetCachedODFInfo(m_Build.odf);
			if(doneInfo && doneInfo->exists &&
				(IsClass(doneInfo->baseClassLabel, "scavenger") || IsClass(doneInfo->baseClassLabel, "scavengerh")))
				m_LastAutoScavTurn[team] = m_TurnCounter;
		}
		m_Build.state = BUILD_IDLE;
		VrvLog("AutoBuild: %s finished %s", kPRODUCER_NAME[m_Build.kind], m_Build.odf);
		return;
	default:
		break;
	}

	if(!HasSquadSpace(team))
		return;
	// With AutoBuild at Cap on, mobile field scavengers come before any capped unit
	// up to the configured minimum (AutoBuildOpening.h, Esc > Play > VRV Orders;
	// 0 disables, default 1; deployed extractors are excluded). Otherwise the capped
	// unit spends full scrap and nothing can bring more (T-660, T-990, T-994).
	if(m_Build.producer != AUTOBUILD_OFF)
	{
		const Handle recy = BuildProducer(team, AUTOBUILD_RECYCLER);
		const char *scavenger = NULL;
		std::string scavengerBuildOdf;
		int scavengerCost = 0;
		char rcfg[64] = "";
		if(recy != 0)
			GetObjInfo(recy, Get_CFG, rcfg);
		const CachedODFInfo *recyInfo = (recy != 0) ? GetCachedODFInfo(rcfg) : NULL;
		if((recyInfo != NULL) && recyInfo->exists)
		{
			for(int item = 1; item <= 9; ++item)
			{
				const char *cand = recyInfo->buildItems[item];
				if((cand == NULL) || (cand[0] == '\0'))
					continue;
				const CachedODFInfo *itemInfo = GetCachedODFInfo(cand);
				if((itemInfo == NULL) || !itemInfo->exists || itemInfo->isBuilding)
					continue;
				if(!IsClass(itemInfo->baseClassLabel, "scavenger") && !IsClass(itemInfo->baseClassLabel, "scavengerh"))
					continue;
				if(CanTeamBuildODF(team, cand))
				{
					scavenger = cand;
					const auto live = vrv::autobuild::ResolveLiveBuild(cand, team, itemInfo->scrapCost);
					scavengerBuildOdf = live.odf;
					scavengerCost = live.scrapCost;
				}
				break;
			}
		}
		const int haveScrap = GetScrap(team);
		const bool affordable = (scavengerCost <= 0) || (haveScrap >= scavengerCost);
		const bool recyclerFree = (recy != 0) && (!IsBuilding(recy) || IsPowered(recy)) && ProducerIdle(recy);
		const int rawScavengers = CountScavengers(team);
		const bool justFinishedScav = m_AutoScavPendingSpawn[team] && (m_LastAutoScavTurn[team] > 0) && (m_TurnCounter >= m_LastAutoScavTurn[team]) && ((m_TurnCounter - m_LastAutoScavTurn[team]) < 2 * TPS);
		const int scavengers = rawScavengers + (justFinishedScav ? 1 : 0);
		const int minScavengers = vrv::autobuild::ClampedMinimum(m_MinScavengers);
		const vrv::autobuild::Opening opening = vrv::autobuild::OpeningStep(static_cast<int>(GetTime()), scavengers,
			minScavengers, recy != 0, scavenger != NULL, recyclerFree, affordable);
		const bool belowMinimum = (minScavengers > 0) && ((scavengers < minScavengers) || (!justFinishedScav && !HasLiveScavenger(team)));
		if((opening == vrv::autobuild::Opening::Build) ||
			((opening == vrv::autobuild::Opening::None) && belowMinimum && (scavenger != NULL) && recyclerFree && affordable))
		{
			const char *buildArg = scavengerBuildOdf.empty() ? scavenger : scavengerBuildOdf.c_str();
			vrv::satrts::KeepProductionSelection();
			Build(recy, buildArg, kBUILD_PRIORITY);
			vrv::satrts::RestoreProductionSelection();
			m_Build.kind = AUTOBUILD_RECYCLER;
			m_Build.state = BUILD_QUEUED;
			m_Build.stateTurn = m_TurnCounter;
			m_Build.checked = 0;
			m_AutoScavPendingSpawn[team] = 1;
			m_LastAutoScavTurn[team] = 0;
			strcpy_s(m_Build.odf, scavenger);
			VrvLog("AutoBuild: team %d has %d scavenger(s), recycler queues %s (scrap %d/%d)", team, scavengers, buildArg,
				haveScrap, scavengerCost);
			return;
		}
		if(opening == vrv::autobuild::Opening::Hold)
			return;
	}

	const int maxScrap = GetMaxScrap(team);
	const int curScrap = GetScrap(team);
	int chosenKind = 0;
	Handle chosenProducer = 0;
	const char *chosenODF = NULL;
	std::string chosenBuildODF;
	int chosenItem = 0;
	int chosenWanted = 0;
	const int firstKind = (m_AutoBuildNext >= AUTOBUILD_RECYCLER && m_AutoBuildNext <= AUTOBUILD_FACTORY)
		? m_AutoBuildNext : ((m_Build.producer >= AUTOBUILD_RECYCLER && m_Build.producer <= AUTOBUILD_FACTORY) ? m_Build.producer : AUTOBUILD_RECYCLER);
	const int candidateKinds[2] = { firstKind, (firstKind == AUTOBUILD_RECYCLER) ? AUTOBUILD_FACTORY : AUTOBUILD_RECYCLER };
	for(int ci = 0; ci < 2 && chosenODF == NULL; ++ci)
	{
		const int candKind = candidateKinds[ci];
		if(!enabled(candKind))
			continue;
		const int candWanted = (candKind == AUTOBUILD_RECYCLER) ? m_AutoRecyclerItem : m_AutoFactoryItem;
		const int maxSlot = (candKind == AUTOBUILD_FACTORY) ? 10 : 9;
		if(candWanted < 1 || candWanted > maxSlot)
			continue;
		const Handle candProd = BuildProducer(team, candKind);
		if(candProd == 0)
			continue;
		if(IsBuilding(candProd) && !IsPowered(candProd))
			continue;
		// A wait set on the page holds only the capped builds: the player's window
		// to keep the full scrap for an item of their own.
		if(!m_ImmediateBuild[candKind-1] && (delay > 0) && ((m_CapFullTurn < 0) || ((m_TurnCounter - m_CapFullTurn) < (delay * TPS))))
			continue;
		if(!m_ImmediateBuild[candKind-1] && ((maxScrap <= 0) || (curScrap < maxScrap)))
			continue;
		if(!ProducerIdle(candProd))
			continue; // the player's own build first
		if(candKind == AUTOBUILD_RECYCLER && m_PodDoneTurn != 0)
			continue;
		char cfg[64] = "";
		GetObjInfo(candProd, Get_CFG, cfg);
		const CachedODFInfo *prodInfo = GetCachedODFInfo(cfg);
		if((prodInfo == NULL) || !prodInfo->exists)
			continue;
		const char *wantedCand = AutoBuildItem(*prodInfo, candWanted);
		const CachedODFInfo *wantedInfo = ((wantedCand != NULL) && (wantedCand[0] != '\0')) ? GetCachedODFInfo(wantedCand) : NULL;
		const bool wantedValid = (wantedInfo != NULL) && wantedInfo->exists && !wantedInfo->isBuilding;
		const auto wantedLive = wantedValid ? vrv::autobuild::ResolveLiveBuild(wantedCand, team, wantedInfo->scrapCost)
			: vrv::autobuild::ResolvedBuild{};
		if(wantedValid && CanTeamBuildODF(team, wantedCand))
		{
			if((wantedLive.scrapCost <= 0) || (wantedLive.scrapCost <= curScrap))
			{
				chosenKind = candKind;
				chosenProducer = candProd;
				chosenODF = wantedCand;
				chosenBuildODF = wantedLive.odf;
				chosenItem = candWanted;
				chosenWanted = candWanted;
				break;
			}
			// T-1096: immediate AutoBuild short of the chosen unit's scrap builds the
			// best unit ranked below it that the scrap pays for now (below); it
			// waits for the chosen one only when nothing ranked below is affordable.
		}
		if(m_ImmediateBuild[candKind-1] && !wantedValid)
			continue; // An empty/invalid immediate slot skips to the other producer instead of substituting.
		// T-1014: when the configured item is tech-locked (or unaffordable at full Cap),
		// fall back to the highest-cost available combat unit ranked below it
		// (never spam constructors, tugs, APCs, scavengers, or pods). T-1096: the
		// same when immediate AutoBuild cannot pay for it yet.
		const int wantedCost = wantedValid ? wantedLive.scrapCost : 0;
		int bestItem = 0, bestCost = -1;
		const char *bestODF = NULL;
		std::string bestBuildODF;
		// A unit this producer could pay for once the scrap comes in (it fits
		// under the team's cap): immediate AutoBuild holds its turn for it.
		bool waitFits = wantedValid && CanTeamBuildODF(team, wantedCand) && ((maxScrap <= 0) || (wantedCost <= maxScrap));
		for(int item = 1; item <= maxSlot; ++item)
		{
			if(item == candWanted)
				continue;
			if(!wantedValid && (item > candWanted))
				continue;
			const char *cand = AutoBuildItem(*prodInfo, item);
			if((cand == NULL) || (cand[0] == '\0'))
				continue;
			const CachedODFInfo *itemInfo = GetCachedODFInfo(cand);
			if((itemInfo == NULL) || !itemInfo->exists || itemInfo->isBuilding)
				continue;
			if(!IsCombatClassLabelName(itemInfo->baseClassLabel))
				continue;
			if(!CanTeamBuildODF(team, cand))
				continue;
			const auto candLive = vrv::autobuild::ResolveLiveBuild(cand, team, itemInfo->scrapCost);
			const int cost = candLive.scrapCost;
			if(wantedValid && (wantedCost > 0) && ((cost > wantedCost) || ((cost == wantedCost) && (item > candWanted))))
				continue;
			if((cost > 0) && (cost > curScrap))
			{
				waitFits = waitFits || (maxScrap <= 0) || (cost <= maxScrap);
				continue;
			}
			const bool better = (bestODF == NULL) ||
				(cost > bestCost) ||
				((cost == bestCost) && (((item < candWanted) != (bestItem < candWanted)) ? (item < candWanted) : (item > bestItem)));
			if(better)
			{
				bestItem = item;
				bestCost = cost;
				bestODF = cand;
				bestBuildODF = candLive.odf;
			}
		}
		if(bestODF != NULL)
		{
			chosenKind = candKind;
			chosenProducer = candProd;
			chosenODF = bestODF;
			chosenBuildODF = bestBuildODF;
			chosenItem = bestItem;
			chosenWanted = candWanted;
			break;
		}
		// Nothing it can pay for now: on its turn an immediate producer keeps the
		// turn for what fits under the cap, so the other producer cannot starve it
		// (T-1014). A unit above the cap never blocks the other producer.
		if(m_ImmediateBuild[candKind-1] && (ci == 0) && waitFits)
			break;
	}
	if(chosenODF == NULL)
		return;

	const char *buildArg = chosenBuildODF.empty() ? chosenODF : chosenBuildODF.c_str();
	vrv::satrts::KeepProductionSelection();
	Build(chosenProducer, buildArg, kBUILD_PRIORITY);
	vrv::satrts::RestoreProductionSelection();
	if(m_ImmediateBuild[chosenKind-1]) VrvLog("AutoBuild: %s immediate queues %s at scrap %d",kPRODUCER_NAME[chosenKind],buildArg,curScrap);
	m_Build.kind = chosenKind;
	m_AutoBuildNext = chosenKind == AUTOBUILD_RECYCLER ? AUTOBUILD_FACTORY : AUTOBUILD_RECYCLER;
	m_Build.state = BUILD_QUEUED;
	m_Build.stateTurn = m_TurnCounter;
	m_Build.checked = 0;
	strcpy_s(m_Build.odf, chosenODF);
	if(chosenItem != chosenWanted)
		VrvLog("AutoBuild: %s (%d), %s item %d locked or short of scrap -> fallback item %d (%s)",
			m_ImmediateBuild[chosenKind-1] ? "immediate" : "scrap full", curScrap, kPRODUCER_NAME[m_Build.kind],
			chosenWanted, chosenItem, buildArg);
	else if(!m_ImmediateBuild[chosenKind-1])
		VrvLog("AutoBuild: scrap full (%d), %s queues %s", maxScrap, kPRODUCER_NAME[m_Build.kind], buildArg);
}

// The CMD_DONE that starts a queued build, at the look after the Build.
void UnitOrders::AutoBuildDone(void)
{
	if((m_Build.state != BUILD_QUEUED) || (m_TurnCounter <= m_Build.stateTurn))
		return;
	if(!vrv::hostpolicy::SessionEffective(vrv::hostpolicy::AutoBuild) || ProductionDoneWait(m_TurnCounter, m_LastTPS, m_Build.stateTurn)) return;
	const int team = m_AutomationTeam?m_AutomationTeam:GetLocalPlayerTeamNumber();
	const Handle producer = BuildProducer(team, m_Build.kind);
	if(producer==0 || IsBusy(producer))
	{
		m_Build.state=BUILD_IDLE;
		return;
	}

	m_Build.state = BUILD_DONE_SENT;
	m_Build.stateTurn = m_TurnCounter;
	if(producer != 0) {
        vrv::satrts::KeepProductionSelection();
        SetCommand(producer, CMD_DONE, kBUILD_PRIORITY);
        vrv::satrts::RestoreProductionSelection();
    }
}

// --------------------------------------------------------------------------
// Esc > VRV Orders (Instant Action)

static void ReadHealMenu(HealAll::Settings &S)
{
	S.Mode = IFace_GetInteger(kOPT_HEAL_MODE_VAR);
	S.RecyclerPercent = IFace_GetInteger(kOPT_HEAL_RECYCLER_VAR);
	S.FactoryPercent = IFace_GetInteger(kOPT_HEAL_FACTORY_VAR);
	S.BuildingsPercent = IFace_GetInteger(kOPT_HEAL_BUILDINGS_VAR);
	S.BaseShare = IFace_GetInteger(kOPT_HEAL_SHARE_VAR);
	S.PatientPercent = IFace_GetInteger(kOPT_HEAL_PATIENT_VAR);
}

static void WriteHealMenu(const HealAll::Settings &S)
{
	IFace_SetInteger(kOPT_HEAL_MODE_VAR, S.Mode);
	IFace_SetInteger(kOPT_HEAL_RECYCLER_VAR, S.RecyclerPercent);
	IFace_SetInteger(kOPT_HEAL_FACTORY_VAR, S.FactoryPercent);
	IFace_SetInteger(kOPT_HEAL_BUILDINGS_VAR, S.BuildingsPercent);
	IFace_SetInteger(kOPT_HEAL_SHARE_VAR, S.BaseShare);
	IFace_SetInteger(kOPT_HEAL_PATIENT_VAR, S.PatientPercent);
}

static void LogHeal(const char *When, const HealAll::Settings &S)
{
	VrvLog("Orders: %sHeal All %s; base calls: recycler below %d %%, factory below %d %%, other buildings below %d %%, "
		"%d %% of the trucks; medics repair below %d %%", When, HealAll::ModeName(S.Mode), S.RecyclerPercent,
		S.FactoryPercent, S.BuildingsPercent, S.BaseShare, S.PatientPercent);
}

// Heal All's page: a new game takes the menu's values, a loaded one its
// own (from the first look, as Options); then every change in the menu.
void UnitOrders::HealOptions(void)
{
	if(!m_HealVars)
		return;
	HealAll::Settings &heal = m_Heal.GetSettings();
	if(!m_OptionsPrimed)
	{
		if(!m_Heal.Loaded())
		{
			ReadHealMenu(heal);
			HealAll::CheckSettings(heal);
		}
		WriteHealMenu(heal);
		m_HealSeen = heal;
		LogHeal("", heal);
		return;
	}
	HealAll::Settings now;
	ReadHealMenu(now);
	if(memcmp(&now, &m_HealSeen, sizeof(now)) == 0)
		return;
	HealAll::Settings check = now;
	HealAll::CheckSettings(check);
	// Only the values that changed and are in range.
	if((now.Mode != m_HealSeen.Mode) && (check.Mode == now.Mode))
		heal.Mode = now.Mode;
	if((now.RecyclerPercent != m_HealSeen.RecyclerPercent) && (check.RecyclerPercent == now.RecyclerPercent))
		heal.RecyclerPercent = now.RecyclerPercent;
	if((now.FactoryPercent != m_HealSeen.FactoryPercent) && (check.FactoryPercent == now.FactoryPercent))
		heal.FactoryPercent = now.FactoryPercent;
	if((now.BuildingsPercent != m_HealSeen.BuildingsPercent) && (check.BuildingsPercent == now.BuildingsPercent))
		heal.BuildingsPercent = now.BuildingsPercent;
	if((now.BaseShare != m_HealSeen.BaseShare) && (check.BaseShare == now.BaseShare))
		heal.BaseShare = now.BaseShare;
	if((now.PatientPercent != m_HealSeen.PatientPercent) && (check.PatientPercent == now.PatientPercent))
		heal.PatientPercent = now.PatientPercent;
	m_HealSeen = now;
	LogHeal("changed in the menu: ", heal);
}

void UnitOrders::Options(int TPS)
{
	Settings &set = m_Tail.settings;
	if(m_HealVars && m_OptionsPrimed) VrvPreferences::SecureNavUi(true);
	if(!m_OptionsPrimed)
	{
		if(m_HealVars && !m_TailLoaded && IsNetworkOn())
		{
			int defaults[VrvPreferences::COUNT]; VrvPreferences::Defaults(defaults);
			VrvPreferences::Apply(defaults,0,VrvPreferences::ORDERS);
			VrvPreferences::Apply(defaults,VrvPreferences::SECURE_NAV,VrvPreferences::COUNT);
			IFace_SetInteger(kOPT_SET_VAR,1);
		}
		if(m_HealVars && !m_TailLoaded && !IsNetworkOn())
		{
			int profile[VrvPreferences::COUNT];
			VrvPreferences::Load(profile);
			VrvPreferences::Apply(profile, 0, VrvPreferences::ORDERS,true);
			VrvPreferences::Apply(profile,VrvPreferences::SECURE_NAV,VrvPreferences::COUNT,true);
			IFace_SetInteger(kOPT_SET_VAR, 1);
		}
		// Pitch and Steer are the player's own input and the screen effects
		// the player's own view, not mission state: a loaded game or a network
		// join takes them from the profile as well (the defaults in a network
		// game), never from the pilot's last values.
		if(m_HealVars && (m_TailLoaded || IsNetworkOn()))
		{
			int profile[VrvPreferences::COUNT];
			VrvPreferences::Load(profile);
			VrvPreferences::Apply(profile, VrvPreferences::INPUT_PITCH, VrvPreferences::INPUT_STEER + 1,true);
			VrvPreferences::Apply(profile, VrvPreferences::SCREEN, VrvPreferences::SCREEN_END,true);
			VrvPreferences::Apply(profile, VrvPreferences::JET, VrvPreferences::JET_END,true);
			VrvPreferences::Apply(profile, VrvPreferences::LOD, VrvPreferences::LOD + 1,true);
			VrvPreferences::Apply(profile, VrvPreferences::POCKET_KEY, VrvPreferences::POCKET_KEY + 1,true);
			VrvPreferences::Apply(profile, VrvPreferences::POCKET_AUTO, VrvPreferences::COUNT,true);
			if(m_TailLoaded && !IsNetworkOn() && !m_MinScavengersLoaded)
				VrvPreferences::Apply(profile, VrvPreferences::MIN_SCAVENGERS, VrvPreferences::MIN_SCAVENGERS + 1,true);
		}
		// A new game takes the menu's values; a loaded one keeps its own.
		if(!m_TailLoaded && (IFace_GetInteger(kOPT_SET_VAR) == 1))
		{
			const int off = IFace_GetInteger(kOPT_AUTO_OFF_VAR);
			const int percent = IFace_GetInteger(kOPT_REPAIR_VAR);
			const int seconds = IFace_GetInteger(kOPT_POD_VAR);
			const int newUnits = IFace_GetInteger(kOPT_NEW_UNITS_VAR);
			set.ScavAuto = (off == 1) ? 0 : 1;
			if((newUnits >= NEW_DEFEND) && (newUnits <= NEW_SECURE))
				set.NewUnits = newUnits;
			set.StackGroups = (IFace_GetInteger(kOPT_STACK_OFF_VAR) == 1) ? 0 : 1;
			set.Talkative = (IFace_GetInteger(kOPT_TALK_VAR) == 1) ? 1 : 0;
			const int build = IFace_GetInteger(kOPT_BUILD_VAR);
			m_Build.producer = AUTOBUILD_OFF;
			m_Build.item = 0;
			if((build >= 1) && (build <= 9))
			{
				m_Build.producer = AUTOBUILD_RECYCLER;
				m_Build.item = build;
			}
			else if((build >= kBUILD_FACTORY_BASE + 1) && (build <= kBUILD_FACTORY_BASE + 9))
			{
				m_Build.producer = AUTOBUILD_FACTORY;
				m_Build.item = build - kBUILD_FACTORY_BASE;
			}
			if((percent >= kREPAIR_PERCENT_MIN) && (percent <= kREPAIR_PERCENT_MAX))
				set.RepairPercent = percent;
			if((seconds >= kPOD_SECONDS_MIN) && (seconds <= kPOD_SECONDS_MAX))
				set.PodSeconds = seconds;
		}
		if(m_HealVars)
		{
			if(!m_TailLoaded) m_AutoBaseNav = IFace_GetInteger("vrv.orders.autobasenav") == 1 ? 1 : 0;
			IFace_SetInteger("vrv.orders.autobasenav", m_AutoBaseNav);
			if(!m_TailLoaded)
				m_AutoTarget = (IFace_GetInteger(kOPT_AUTOTARGET_VAR) == 1) ? 1 : 0;
			m_AutoTargetSeen = m_AutoTarget;
			IFace_SetInteger(kOPT_AUTOTARGET_VAR, m_AutoTarget);
			int share = m_TailLoaded ? m_TurretSecureShare : IFace_GetInteger(kOPT_TURRET_SECURE_SHARE_VAR);
			if((share < kTURRET_SECURE_SHARE_MIN) || (share > kTURRET_SECURE_SHARE_MAX))
				share = kTURRET_SECURE_SHARE_DEFAULT;
			m_TurretSecureShare = share;
			m_TurretSecureShareSeen = share;
			IFace_SetInteger(kOPT_TURRET_SECURE_SHARE_VAR, m_TurretSecureShare);
			m_Defense.SetTurretSecureShare(m_TurretSecureShare);
			if(!m_TailLoaded) m_TurretDefendShare = IFace_GetInteger(kOPT_TURRET_DEFEND_SHARE_VAR);
			if(m_TurretDefendShare < 10 || m_TurretDefendShare > 100) m_TurretDefendShare = kTURRET_DEFEND_SHARE_DEFAULT;
			IFace_SetInteger(kOPT_TURRET_DEFEND_SHARE_VAR, m_TurretDefendShare);
			m_Defense.SetTurretDefendShare(m_TurretDefendShare);
			for(int i=0;i<4;++i)
			{
				const char *name=VrvPreferences::options[VrvPreferences::SECURE_NAV+i].name;
				if(!m_TailLoaded) m_SecureNav[i]=IFace_GetInteger(name)==1?1:0;
				IFace_SetInteger(name,m_SecureNav[i]);
				m_PreferencesSeen[VrvPreferences::SECURE_NAV+i]=m_SecureNav[i];
			}
			m_Defense.SetSecureNav(GetLocalPlayerTeamNumber(),m_SecureNav);
			VrvPreferences::SecureNavUi(false);
			if(!m_TailLoaded) m_SecureMode = IFace_GetInteger(kOPT_SECURE_MODE_VAR);
			if((m_SecureMode < UnitDefense::SECURE_SIDE) || (m_SecureMode > UnitDefense::SECURE_AGGRESSIVE)) m_SecureMode = UnitDefense::SECURE_AGGRESSIVE;
			IFace_SetInteger(kOPT_SECURE_MODE_VAR, m_SecureMode);
			m_Defense.SetSecureMode(GetLocalPlayerTeamNumber(), m_SecureMode);
			if(!m_TailLoaded) m_HuntMode = IFace_GetInteger(kOPT_HUNT_MODE_VAR);
			if(m_HuntMode < HuntTactics::CHAOS || m_HuntMode > HuntTactics::DESTROY) m_HuntMode = HuntTactics::ADAPTIVE;
			IFace_SetInteger(kOPT_HUNT_MODE_VAR, m_HuntMode);
			if(!m_TailLoaded) m_DefendDeepness=IFace_GetInteger(kOPT_DEFEND_DEPTH_VAR);
			if(m_DefendDeepness<10 || m_DefendDeepness>100) m_DefendDeepness=100;
			IFace_SetInteger(kOPT_DEFEND_DEPTH_VAR,m_DefendDeepness);
			if(!m_TailLoaded) m_NewTurrets = IFace_GetInteger(kOPT_NEW_TURRETS_VAR);
			if((m_NewTurrets < NEW_TURRET_DEFEND) || (m_NewTurrets > NEW_TURRET_SECURE)) m_NewTurrets = NEW_TURRET_SECURE;
			IFace_SetInteger(kOPT_NEW_TURRETS_VAR, m_NewTurrets);
			if(!m_TailLoaded) m_ApcWaitSeconds = IFace_GetInteger(kOPT_APC_WAIT_VAR);
			if((m_ApcWaitSeconds < kAPC_WAIT_MIN) || (m_ApcWaitSeconds > kAPC_WAIT_MAX)) m_ApcWaitSeconds = kAPC_WAIT_DEFAULT;
			IFace_SetInteger(kOPT_APC_WAIT_VAR, m_ApcWaitSeconds);
		}
		IFace_SetInteger(kOPT_AUTO_OFF_VAR, set.ScavAuto ? 0 : 1);
		IFace_SetInteger(kOPT_REPAIR_VAR, set.RepairPercent);
		IFace_SetInteger(kOPT_POD_VAR, set.PodSeconds);
		IFace_SetInteger(kOPT_NEW_UNITS_VAR, set.NewUnits);
		IFace_SetInteger(kOPT_STACK_OFF_VAR, set.StackGroups ? 0 : 1);
		IFace_SetInteger(kOPT_TALK_VAR, set.Talkative);
		if(!m_TailLoaded && m_ParallelScrap < 0)
			m_ParallelScrap = vrv::parallelscrap::Enabled() >= 0 ? vrv::parallelscrap::Enabled() : (!IsNetworkOn() && IFace_GetInteger("vrv.match.concurrentextractor") != 0 ? 1 : 0);
		if(!IsNetworkOn() && m_ParallelScrap >= 0)
			IFace_SetInteger("vrv.match.concurrentextractor", m_ParallelScrap);
		if(m_HealVars && m_MinScavengersLoaded)
			IFace_SetInteger(kOPT_MIN_SCAVENGERS, vrv::autobuild::ClampedMinimum(m_MinScavengers));
		AutoBuildOptions(true);
		m_BuildSeen = (m_Build.producer == AUTOBUILD_OFF) ? 0 :
			(m_Build.item + ((m_Build.producer == AUTOBUILD_FACTORY) ? kBUILD_FACTORY_BASE : 0));
		IFace_SetInteger(kOPT_BUILD_VAR, m_BuildSeen);
		IFace_SetInteger(kOPT_SET_VAR, 1);
		m_OptionsSeen = set;
		HealOptions(); // its first look, before m_OptionsPrimed
		m_OptionsPrimed = true;
		if(m_HealVars)
		{
			static_assert(_countof(m_PreferencesSeen)==VrvPreferences::COUNT,"Orders preference history must fit every setting");
			VrvPreferences::Capture(m_PreferencesSeen, 0, VrvPreferences::ORDERS);
			VrvPreferences::Capture(m_PreferencesSeen, VrvPreferences::SECURE_NAV, VrvPreferences::COUNT);
		}
		m_OptionsTurn = m_TurnCounter;
		VrvLog("Orders: scavenger autonomy %s, repair below %d %%, auto pods every %d s, new units %s, new turrets %s, stacked groups %s, "
			"auto target %s, turret secure %d %%, talkative %s", set.ScavAuto ? "on" : "off", set.RepairPercent, set.PodSeconds, kNEW_UNITS_NAME[set.NewUnits],
			kNEW_TURRETS_NAME[m_NewTurrets], set.StackGroups ? "on" : "off", m_AutoTarget ? "on" : "off", m_TurretSecureShare, set.Talkative ? "on" : "off");
		VrvLog("Orders: AutoBuild at Cap: %s, item %d", kPRODUCER_NAME[m_Build.producer], m_Build.item);
		ShowBuildNames();
		return;
	}
	if((m_TurnCounter - m_OptionsTurn) < TPS)
		return;
	m_OptionsTurn = m_TurnCounter;
	HealOptions();
	if(m_HealVars)
	{
		m_AutoBaseNav = IFace_GetInteger("vrv.orders.autobasenav") == 1 ? 1 : 0;
		for(int i=0;i<4;++i) m_SecureNav[i]=IFace_GetInteger(VrvPreferences::options[VrvPreferences::SECURE_NAV+i].name)==1?1:0;
		m_Defense.SetSecureNav(GetLocalPlayerTeamNumber(),m_SecureNav);
		const int mode = IFace_GetInteger(kOPT_SECURE_MODE_VAR);
		const int defendShare = IFace_GetInteger(kOPT_TURRET_DEFEND_SHARE_VAR);
		if(defendShare >= 10 && defendShare <= 100 && defendShare != m_TurretDefendShare)
		{
			m_TurretDefendShare = defendShare;
			m_Defense.SetTurretDefendShare(defendShare);
		}
		const int huntMode = IFace_GetInteger(kOPT_HUNT_MODE_VAR);
		const int depth=IFace_GetInteger(kOPT_DEFEND_DEPTH_VAR);
		if(depth>=10 && depth<=100) m_DefendDeepness=depth;
		const int newTurrets = IFace_GetInteger(kOPT_NEW_TURRETS_VAR);
		if((newTurrets >= NEW_TURRET_DEFEND) && (newTurrets <= NEW_TURRET_SECURE) && (newTurrets != m_NewTurrets))
		{
			m_NewTurrets = newTurrets;
			VrvLog("Orders: changed in the menu: new turrets %s", kNEW_TURRETS_NAME[m_NewTurrets]);
		}
		const int apcWait = IFace_GetInteger(kOPT_APC_WAIT_VAR);
		if((apcWait >= kAPC_WAIT_MIN) && (apcWait <= kAPC_WAIT_MAX)) m_ApcWaitSeconds = apcWait;
		if(huntMode >= HuntTactics::CHAOS && huntMode <= HuntTactics::DESTROY) m_HuntMode = huntMode;
		if((mode >= UnitDefense::SECURE_SIDE) && (mode <= UnitDefense::SECURE_AGGRESSIVE) && (mode != m_SecureMode))
		{
			m_SecureMode = mode;
			m_Defense.SetSecureMode(GetLocalPlayerTeamNumber(), mode);
			VrvLog("Orders: Secure Pools mode %d", mode);
		}
		m_Defense.SetSecureMode(GetLocalPlayerTeamNumber(), m_SecureMode);
		const int autoTarget = (IFace_GetInteger(kOPT_AUTOTARGET_VAR) == 1) ? 1 : 0;
		if(autoTarget != m_AutoTargetSeen)
		{
			m_AutoTargetSeen = autoTarget;
			m_AutoTarget = autoTarget;
			VrvLog("Orders: changed in the menu: auto target %s", m_AutoTarget ? "on" : "off");
		}
		const int share = IFace_GetInteger(kOPT_TURRET_SECURE_SHARE_VAR);
		if((share >= kTURRET_SECURE_SHARE_MIN) && (share <= kTURRET_SECURE_SHARE_MAX) && (share != m_TurretSecureShareSeen))
		{
			m_TurretSecureShareSeen = share;
			m_TurretSecureShare = share;
			m_Defense.SetTurretSecureShare(m_TurretSecureShare);
			VrvLog("Orders: changed in the menu: turret secure share %d %%", m_TurretSecureShare);
		}
	}
	// Independent AutoBuild rows and the starting producer.
	AutoBuildOptions(false);
	ShowBuildNames();
	Settings now;
	now.ScavAuto = (IFace_GetInteger(kOPT_AUTO_OFF_VAR) == 1) ? 0 : 1;
	now.RepairPercent = IFace_GetInteger(kOPT_REPAIR_VAR);
	now.PodSeconds = IFace_GetInteger(kOPT_POD_VAR);
	now.NewUnits = IFace_GetInteger(kOPT_NEW_UNITS_VAR);
	now.StackGroups = (IFace_GetInteger(kOPT_STACK_OFF_VAR) == 1) ? 0 : 1;
	now.Talkative = (IFace_GetInteger(kOPT_TALK_VAR) == 1) ? 1 : 0;
	if(memcmp(&now, &m_OptionsSeen, sizeof(now)) == 0)
		return;
	if(now.ScavAuto != m_OptionsSeen.ScavAuto)
		set.ScavAuto = now.ScavAuto;
	if((now.RepairPercent != m_OptionsSeen.RepairPercent) && (now.RepairPercent >= kREPAIR_PERCENT_MIN) &&
		(now.RepairPercent <= kREPAIR_PERCENT_MAX))
		set.RepairPercent = now.RepairPercent;
	if((now.PodSeconds != m_OptionsSeen.PodSeconds) && (now.PodSeconds >= kPOD_SECONDS_MIN) && (now.PodSeconds <= kPOD_SECONDS_MAX))
		set.PodSeconds = now.PodSeconds;
	if((now.NewUnits != m_OptionsSeen.NewUnits) && (now.NewUnits >= NEW_DEFEND) && (now.NewUnits <= NEW_SECURE))
		set.NewUnits = now.NewUnits;
	if(now.StackGroups != m_OptionsSeen.StackGroups)
		set.StackGroups = now.StackGroups;
	if(now.Talkative != m_OptionsSeen.Talkative)
		set.Talkative = now.Talkative;
	m_OptionsSeen = now;
	VrvLog("Orders: changed in the menu: scavenger autonomy %s, repair below %d %%, auto pods every %d s, new units %s, "
		"stacked groups %s, talkative %s", set.ScavAuto ? "on" : "off", set.RepairPercent, set.PodSeconds,
		kNEW_UNITS_NAME[set.NewUnits], set.StackGroups ? "on" : "off", set.Talkative ? "on" : "off");
}

// Pod screen effects and the stock-hit compatibility fallback (Esc > Play >
// Screen). DamageDirectionHost replaces hit feedback with four HUD edges when
// its native adapter is available. The engine ignores SetColorFade in a
// network game. SetColorFade(
// ratio, rate, colour) raises the screen's colour to at least `ratio`
// (shown up to 1), sets the colour and fades it as e^(-rate * t) (measured
// in play on a clean screen: (0.3, 1) shows 1.6 s, (1, 4) 0.7 s, (0.5, 1)
// 1.8 s); it never lowers what is shown. The red screen when hit is the
// game's own (a heavy hit shows over 2 s) and lands after this turn: under
// fire it came back every turn, and the screen stayed red at 0 % (seen in
// play). Its strength is therefore the game's own limit on screen colours
// (VrvPreferences::StoreLimit, the strongest of the three strengths, from
// the next game start; until VRV writes it, VRV\Config\LocalPrefs.ini at
// 5 %). In the turns after a hit the menu's length sets how fast what the
// limit lets show fades, the menu's colour recolours it, and 0 % clears it
// at once in colour 0. A pod that repairs or rearms the ship (a jump of a
// tenth of its health or ammo in one turn) flashes in the pod's colour for
// the menu's length (until 6 % is shown).
static const float kHIT_FASTEST = 25.0f, kFADE_SEEN = 0.06f;
// The limit this game started with, in hundredths, for the session's later
// missions (by then VRV may have written the next one); -1 before the first.
static const char *kSTART_LIMIT_VAR = "vrv.view.startlimit";
// SetColorFade takes the SDK's colour, 0xAARRGGBB (ScriptUtils.h RGB). Not
// RGB() here: windows.h (VrvPreferences.h) makes it a Windows COLORREF,
// 0x00BBGGRR, and the red when hit went to the game as blue (seen in play:
// red and blue flickered under fire).
static unsigned long MenuColour(const char *const Vars[3])
{
	int c[3];
	for(int i = 0; i < 3; ++i)
	{
		c[i] = IFace_GetInteger(Vars[i]);
		c[i] = (c[i] < 0) ? 0 : (c[i] > 255) ? 255 : c[i];
	}
	return 0xFF000000UL | ((unsigned long)c[0] << 16) | ((unsigned long)c[1] << 8) | (unsigned long)c[2];
}
// The limit in the LocalPrefs.ini the game finds in its data (VRV's own
// ahead of the game's empty one), for a game that started without the
// profile's.
static float FoundLimit(void)
{
	if(!DoesFileExist("LocalPrefs.ini"))
		return VrvPreferences::kGAME_FADE_LIMIT;
	size_t length = 0;
	LoadFile("LocalPrefs.ini", NULL, length);
	if((length == 0) || (length > 64 * 1024))
		return VrvPreferences::kGAME_FADE_LIMIT;
	std::string text(length, '\0');
	if(!LoadFile("LocalPrefs.ini", &text[0], length))
		return VrvPreferences::kGAME_FADE_LIMIT;
	text.resize(strnlen(text.c_str(), length));
	return VrvPreferences::ParseLimit(text.c_str());
}

// In Internet MPI GetPlayerHandle() can return a visual-world handle (T-303)
// whose upper world bits differ from world 0's authoritative craft returned by
// GetPlayerHandle(localTeam). Resolve world 0's handle first in network play.
static Handle LocalPlayerHandle(void)
{
	if(IsNetworkOn())
	{
		const int team = GetLocalPlayerTeamNumber();
		if((team > 0) && (team < MAX_TEAMS))
		{
			const Handle h = GetPlayerHandle(team);
			if(h != 0)
				return h;
		}
	}
	return GetPlayerHandle();
}

static const Shield::State *FindShieldReadOnly(const std::map<Handle, Shield::State> &Shields, Handle Target)
{
	if(!Target)
		return nullptr;
	const auto direct = Shields.find(Target);
	if(direct != Shields.end())
		return &direct->second;
	const unsigned seq = static_cast<unsigned>(Target) & 0xfffffu;
	for(const auto &entry : Shields)
		if((static_cast<unsigned>(entry.first) & 0xfffffu) == seq)
			return &entry.second;
	return nullptr;
}

void UnitOrders::ScreenEffects(void)
{
	if(!vrv::hostpolicy::SessionEffective(vrv::hostpolicy::ScreenEffects))
	{
		m_ShieldBack = false;
		m_FlashUntil = -1;
		return;
	}
	const Handle ship = LocalPlayerHandle();
	const long health = (ship != 0) ? GetCurHealth(ship) : 0, ammo = (ship != 0) ? GetCurAmmo(ship) : 0;
	const long maxHealth = (ship != 0) ? GetMaxHealth(ship) : 0, maxAmmo = (ship != 0) ? GetMaxAmmo(ship) : 0;
	const bool same = (ship != 0) && (ship == m_FlashShip);
	const bool hit = same && (health < m_FlashHealth);
	const bool repaired = same && (maxHealth > 0) && (health - m_FlashHealth >= maxHealth / 10);
	const bool rearmed = same && (maxAmmo > 0) && (ammo - m_FlashAmmo >= maxAmmo / 10);
	m_FlashShip = ship;
	m_FlashHealth = health;
	m_FlashAmmo = ammo;
	// The limit this game started with, read before VRV writes the next one
	// (a file newer than the game is not the one it read).
	if(m_StartLimit < 0.0f)
	{
		const int known = IFace_GetInteger(kSTART_LIMIT_VAR);
		if(known >= 0)
			m_StartLimit = (float)known / 100.0f;
		else
		{
			m_StartLimit = VrvPreferences::StartLimit(FoundLimit());
			IFace_SetInteger(kSTART_LIMIT_VAR, (int)(m_StartLimit * 100.0f + 0.5f));
		}
		VrvLog("Screen: this game started with the colour limit %.2f", m_StartLimit);
	}
	// The game's limit for its next start: the strongest flash asked for.
	int limit = vrv::damagedirection::ReplacesNativeFlash() ? 0 : IFace_GetInteger(kHIT_FLASH_VAR);
	for(const char *const *pod : { kPOD_FLASH_VARS, kAMMO_FLASH_VARS, kSHIELD_FLASH_VARS })
	{
		const int strength = IFace_GetInteger(pod[0]);
		limit = (strength > limit) ? strength : limit;
	}
	limit = (limit < 0) ? 0 : (limit > 100) ? 100 : limit;
	if(limit != m_ScreenLimit)
	{
		m_ScreenLimit = limit;
		if(VrvPreferences::StoreLimit(limit))
			VrvLog("Screen: the game's colour limit from its next start: %d %%", limit);
		else
			VrvLog("Screen: addon\\LocalPrefs.ini is the player's own or cannot be written; the game's colour limit stays");
	}
	const bool shieldBack = m_ShieldBack;
	m_ShieldBack = false;
	if(repaired || rearmed || shieldBack)
	{
		const char *const *pod = shieldBack ? kSHIELD_FLASH_VARS : repaired ? kPOD_FLASH_VARS : kAMMO_FLASH_VARS;
		const int strength = IFace_GetInteger(pod[0]), tenths = IFace_GetInteger(pod[1]);
		if((strength > 0) && (strength <= 100) && (tenths > 0))
		{
			const float level = (float)strength / 100.0f;
			const float rate = (level > kFADE_SEEN) ? logf(level / kFADE_SEEN) * 10.0f / (float)tenths : 10.0f;
			SetColorFade(level, rate, MenuColour(pod + 2));
			m_FlashUntil = -1;
			return;
		}
	}
	// The four incoming-damage edges own hit feedback once the native
	// replacement is installed. Pod flashes above keep their existing path.
	if(vrv::damagedirection::ReplacesNativeFlash()) {m_FlashUntil=-1;return;}
	const int percent = IFace_GetInteger(kHIT_FLASH_VAR), tenths = IFace_GetInteger(kHIT_TIME_VAR);
	const unsigned long colour = MenuColour(kHIT_COLOUR_VARS);
	if(hit)
		m_FlashUntil = m_TurnCounter + 1;
	if(m_TurnCounter > m_FlashUntil)
		return;
	// What shows is at most the limit the game started with.
	if((percent <= 0) || (m_StartLimit <= kFADE_SEEN))
		SetColorFade(0.0f, 1000.0f, 0);
	else
	{
		const float rate = logf(m_StartLimit / kFADE_SEEN) * 10.0f / (float)((tenths > 0) ? tenths : 1);
		SetColorFade(0.0f, (rate < kHIT_FASTEST) ? rate : kHIT_FASTEST, colour);
	}
	if(m_TurnCounter == m_FlashUntil)
		m_FlashUntil = -1;
}

// Jets (JetBoost.h): the jet key pushes a hover craft a player flies along
// its own up with the thrust for the burn, once per cooldown, anywhere: off
// the ground up, off a wall away from it, leaning in the air the way it
// leans. The game's physics carries it from there. Only velocity is added,
// never set: the player keeps the attitude and the rest of the motion.
// A local game takes the player's rules (Esc > Play > Jet >>) and keys,
// read from Windows as Ctrl is. MPI consumes an independent synchronized
// input bit at native weapon physics, with per-craft burn/cooldown copied
// with engine prediction snapshots. Its rules are shared defaults.
// The game's own bindings are its engine's actions, so VRV's page binds two
// keys of its own (JetKeys): any key or mouse button, Alt and none by
// default. A key the game uses keeps its own action as well.
static const char *const kJET_VARS[7] = { "vrv.jet.on", "vrv.jet.thrust", "vrv.jet.burn", "vrv.jet.ground", "vrv.jet.cooldown", "vrv.jet.key1", "vrv.jet.key2" };
// The HUD by the hull and ammo gauge (vrv_jet_hud.cfg, GaugeHud.h, made for
// the HUD scale and run by WorkshopBootstrap): a band of segments along
// the ammo arc's outer edge that light from the bottom up as the cooldown
// runs, "JET <seconds>" while it runs and "JET" when ready. It shows only
// while the game shows its own gauge (StatusPanel): not in the editor, the
// bunker view or a menu.
static const int kJET_SEGMENTS = 10;
static const char *kJET_HUD_VAR = "vrv.jet.hud";
static int MenuValue(const char *Var, int Min, int Max)
{
	const int value = IFace_GetInteger(Var);
	return (value < Min) ? Min : (value > Max) ? Max : value;
}
// Whether a weapon is a special one (wpnCategory "SPEC": mines, flares, a
// blink, a switch of the craft's own), through the ODFs it inherits from
// ([WeaponClass] classLabel naming another ODF). Remembered per ODF; the
// game's data is the same on every machine.
static bool SpecialWeapon(const char *Odf)
{
	static std::map<std::string, bool> known;
	const auto found = known.find(Odf);
	if(found != known.end())
		return found->second;
	bool special = false;
	char file[80] = "";
	strcpy_s(file, Odf);
	for(int depth = 0; depth < 8; ++depth)
	{
		char category[16] = "", label[64] = "";
		if(!OpenODF(file))
			break;
		GetODFString(file, "WeaponClass", "wpnCategory", sizeof(category), category, "");
		GetODFString(file, "WeaponClass", "classLabel", sizeof(label), label, "");
		CloseODF(file);
		if(category[0])
		{
			special = _strnicmp(category, "SPEC", 4) == 0;
			break;
		}
		if(!label[0] || !DoesODFExist(label))
			break;
		sprintf_s(file, "%s.odf", label);
	}
	known[Odf] = special;
	return special;
}
// Whether a craft has a special weapon fitted in one of its five slots.
static bool HasSpecialWeapon(Handle Ship)
{
	static const ObjectInfoType kSLOTS[5] = { Get_Weapon0ODF, Get_Weapon1ODF, Get_Weapon2ODF, Get_Weapon3ODF, Get_Weapon4ODF };
	for(const ObjectInfoType slot : kSLOTS)
	{
		char odf[64] = "";
		if(GetObjInfo(Ship, slot, odf) && odf[0] && SpecialWeapon(odf))
			return true;
	}
	return false;
}
// Native Special is an additional Jet trigger only when no special weapon
// is fitted. A craft with one keeps that trigger for its ability; configured
// Jet keys remain independent. Each world's craft controls carry the native
// synchronized input, so the same policy applies in IA and MPI physics.
static bool JetControl(Handle Ship)
{
	return (GetControls(Ship).special != 0) && !HasSpecialWeapon(Ship);
}
// Hover craft, morph tanks, assault hover craft, Camera Pods and a player's
// pilot share the Jet clock. Tracked and walking hulls never get Jet: HOVER
// means flying, not walking or crawling.
static bool JetCraft(Handle Ship)
{
	char kind[64] = {};
	if(!Ship)return false;
	if(IsPerson(Ship))return IsPlayer(Ship)!=0;
	return GetObjInfo(Ship, Get_GOClass, kind) &&
		(!_stricmp(kind, "CLASS_HOVER") || !_stricmp(kind, "CLASS_WINGMAN") || !_stricmp(kind, "CLASS_MORPHTANK") ||
		 !_stricmp(kind, "CLASS_ASSAULTHOVER") || !_stricmp(kind, "CLASS_COMMVEHICLE") || !_stricmp(kind, "CLASS_COMMVEHICLEH"));
}
// The player's own rules, from the page's variables.
static JetBoost::Rules LocalJetRules(void)
{
	JetBoost::Rules r = JetBoost::DefaultRules();
	r.on = IFace_GetInteger(kJET_VARS[0]) == 1;
	r.thrust = MenuValue(kJET_VARS[1], 10, 80);
	r.burn = MenuValue(kJET_VARS[2], 1, 30);
	// vrv.jet.ground (the old start height) is no longer on the page: anywhere.
	r.cool = MenuValue(kJET_VARS[4], 0, 300);
	return r;
}
// Jet: the HUD of the state shown, NULL hides it. The band's segments carry
// the state; T-1013 removed the "JET" word and its seconds counter by the
// owner's request.
void UnitOrders::JetHud(const JetBoost::State *Jet)
{
	const bool show = (Jet != NULL) && m_HealVars && (IFace_GetInteger(kJET_HUD_VAR) == 1) && IFace_IsActive("StatusPanel");
	if((show ? 1 : 0) != m_JetHud)
	{
		m_JetHud = show ? 1 : 0;
		m_JetLit = -1;
		if(show) IFace_Activate("|VrvJetHud");
		else IFace_Deactivate("|VrvJetHud");
	}
	if(!show)
		return;
	// Charging: the segments filled so far in faint yellow (Dim); ready:
	// all of them in full yellow (Seg), seen at a glance.
	const bool ready = Jet->coolLeft <= 0;
	const int lit = ready ? kJET_SEGMENTS + 1 : (int)(JetBoost::Readiness(*Jet) * (float)kJET_SEGMENTS + 0.001f);
	if(lit != m_JetLit)
	{
		for(int i = 1; i <= kJET_SEGMENTS; ++i)
		{
			char name[48];
			sprintf_s(name, "|VrvJetHud.Seg%d", i);
			if(ready) IFace_Activate(name);
			else IFace_Deactivate(name);
			sprintf_s(name, "|VrvJetHud.Dim%d", i);
			if(!ready && (i <= lit)) IFace_Activate(name);
			else IFace_Deactivate(name);
		}
		m_JetLit = lit;
	}
}
// The jet seen and heard, by the craft's race (the first letter of its ODF:
// i ISDF, f Scion, e Hadean, c Cerberi; anything else ISDF): its sound
// (sound/jet_<race>.wav, tools/New-JetSounds.py) where the burn starts,
// heard from the craft, and a puff (Data/Effects/vrv_jet_<race>.odf) every
// other turn under the middle of its hull box, so a trail is left behind.
// The lockstep world only: the puffs are explosions, and one sound a burn.
void UnitOrders::JetTrail(Handle Ship, int Team)
{
	if((GetCurWorld() != 0) || !vrv::hostpolicy::SessionEffective(vrv::hostpolicy::JetEffects))
		return;
	const int turn = m_JetBurnTurns[Team]++;
	char cfg[64] = "";
	if(!GetObjInfo(Ship, Get_CFG, cfg) || !cfg[0])
		return;
	const char *race = "isdf";
	switch(cfg[0])
	{
	case 'f': race = "scion"; break;
	case 'e': race = "hadean"; break;
	case 'c': race = "cerberi"; break;
	default: break;
	}
	char name[48];
	if(turn == 0)
	{
		sprintf_s(name, "jet_%s.wav", race);
		StartAudio3D(name, Ship, AUDIO_CAT_ENGINE, false, false);
	}
	if(turn % 2)
		return;
	if(char *colon = strchr(cfg, ':'))
		*colon = '\0';
	const vrv::wreck::Box &box = ClassicWreckBox(cfg);
	Matrix pose;
	GetPosition(Ship, pose);
	const Vector local = vrv::wreck::Add(box.frame.posit, vrv::wreck::Rotate(box.frame, Vector(0.0f, -box.half.y, 0.0f)));
	sprintf_s(name, "vrv_jet_%s", race);
	BuildExplosion(name, vrv::wreck::Add(pose.posit, vrv::wreck::Rotate(pose, local)));
}

// Old saves may retain the former native JetPack. New MPI thrust uses an
// independent craft component and never needs any of the five weapon slots.
static bool NativeJetName(const char* name)
{
	return !_stricmp(name,vrv::jet::Weapon) || !_stricmp(name,"vrv_nativejet.odf");
}
// Forced weapon creation crashes when the slot has no model node: the engine
// passes that null pointer to RVA2e2690 and faults at 0x2e269c. Ask the live
// instance which slots really have one. If the engine build cannot be read the
// answer is "none", so no slot is ever chosen on an unverified guess. The read
// is repeated every turn: a handle may be recycled by the next craft, and a
// cached answer would then describe a model that no longer exists.
static void NativeJetNodes(Handle ship,bool (&node)[5])
{
	void* nodes[5]={};
	const bool known=vrv::physics::CraftSlotNodes(ship,nodes);
	for(int i=0;i<5;++i) node[i]=known && nodes[i]!=nullptr;
}
// Old saved candidates may contain a Jet weapon. It must never add a second
// impulse beside the slot-free ability, or respond to native Special/Jump.
static void NativeJetInputForImage(unsigned char* object,unsigned char* image)
{
    using vrv::messages::Readable;
    const bool liveExe=image && image==reinterpret_cast<unsigned char*>(GetModuleHandleW(nullptr));
    if(liveExe ? (reinterpret_cast<std::uintptr_t>(object)<0x10000u) : !Readable(object,0x728)) return;
    const Handle ship=*reinterpret_cast<const Handle*>(object+0x2e0);
    auto* list=*reinterpret_cast<unsigned char**>(object+0x4b8);
    if(!list || (liveExe ? (reinterpret_cast<std::uintptr_t>(list)<0x10000u) : !Readable(list,0x84))) return;
    const ObjectInfoType slots[]={Get_Weapon0ODF,Get_Weapon1ODF,Get_Weapon2ODF,Get_Weapon3ODF,Get_Weapon4ODF};
    for(int slot=0;slot<5;++slot) {
        auto* weapon=*reinterpret_cast<unsigned char**>(list+0x70+4*slot);
        if(!weapon || (liveExe ? (reinterpret_cast<std::uintptr_t>(weapon)<0x10000u) : !Readable(weapon,0x4d0)) ||
           *reinterpret_cast<void***>(weapon)!=reinterpret_cast<void**>(image+0x3d82e4)) continue;
        char name[64]="";GetObjInfo(ship,slots[slot],name);
        if(!NativeJetName(name)) continue;
        weapon[0x444]=weapon[0x4c8]=weapon[0x4c9]=0;
        *reinterpret_cast<float*>(weapon+0x4cc)=0;
    }
}
// This is the craft's native per-world physics boundary, not mission Execute.
// Use the same own-up velocity impulse as native JetPack (RVA1df2f), with a
// component clock copied together with the craft at the native snapshot copy.
static void NativePilotRetreatInput(unsigned char* object)
{
    auto* image=reinterpret_cast<unsigned char*>(GetModuleHandleW(nullptr));
    const Handle pilot=*reinterpret_cast<const Handle*>(object+0x2e0);
    if(IsPlayer(pilot) || !IsPerson(pilot))return;
    // World and turn bound the decision to one per pilot every few turns (T-820).
    int turn=vrv::physics::NativeJetTurn(image);
#ifdef VRV_TEST_HOOKS
    // A/B probe only: the old cost, one decision and scan on every call.
    static const bool everyCall=[]{char v[8]="";size_t n=0;return getenv_s(&n,v,sizeof(v),"VRV_PILOT_EVERY_CALL")==0 && v[0]=='1';}();
    if(everyCall)turn=-1;
#endif
    vrv::pilotretreat::Motion motion;
    vrv::pilotretreat::Control(pilot,[object](const Vector& from,const Vector& to) {
        if(!vrv::thirdperson::sceneTrace)return false;
        vrv::marker::Point origin{from.x,from.y,from.z},direction{to.x-from.x,to.y-from.y,to.z-from.z},normal{};
        const float length=std::sqrt(direction.x*direction.x+direction.y*direction.y+direction.z*direction.z);
        if(!std::isfinite(length))return false;
        if(length<.001f)return true;
        direction.x/=length;direction.y/=length;direction.z/=length;
        float distance=length;
        const bool hit=vrv::thirdperson::Trace(origin,direction,distance,normal,object);
        return !hit || (std::isfinite(distance) && distance>=length-.02f);
    },GetCurWorld(),turn,&motion);
    // Turn toward the plan's enemy, then project home onto the turned axes.
    // Never SetPosition here: it is a teleport (EnginePilotRetreat.h Face).
    if(motion.active) {
        const Vector enemy=GetPosition(motion.target);
        const auto* posit=reinterpret_cast<const float*>(object+0x80);
        if(vrv::pilotinput::Face(object,enemy.x-posit[0],enemy.z-posit[2]))
            motion=vrv::pilotretreat::Drive(pilot,{motion.home,motion.target,motion.walk});
    }
    vrv::pilotinput::Apply(object,motion);
    if(vrv::pilotinput::NeedsAiStand(object,GetCurWorld(),turn,motion.active && motion.walk)) {
        unsigned long plainMask=0;
        if(vrv::pilotinput::NonAssaultWeaponMask(object,plainMask))
            SetWeaponMask(pilot,static_cast<long>(plainMask));
        vrv::pilotinput::ApplyStand(object);
    }
#ifdef VRV_TEST_HOOKS
    static Handle watched=0;static int logged=-1;
    if(!watched)watched=pilot;
    if(pilot==watched && turn>=0 && turn%20==0 && logged!=turn) {
        logged=turn;const auto& scene=vrv::pilotretreat::scenes[GetCurWorld()&3];
        const auto known=scene.plans.find(pilot);const bool has=known!=scene.plans.end();
        VrvLog("TEST retreat input: turn %d pilot %d command %d who %d target %d scene %d plan %d/%d currentHome %d active %d steer %+.3f throttle %+.3f strafe %+.3f fire %d reason %d nativeSteer %+.3f yaw %+.3f pitch %+.3f inputPitch %+.3f nativeLook %+.3f nativeFire %d walking %d vy %+.2f",
            turn,pilot,static_cast<int>(GetCurrentCommand(pilot)),GetCurrentWho(pilot),GetTarget(pilot),scene.turn,
            has?known->second.home:0,has?known->second.target:0,
            vrv::pilotretreat::Home(pilot,GetTeamNum(pilot),GetCurrentCommand(pilot)),motion.active?1:0,
            motion.steer,motion.throttle,motion.strafe,motion.fire?1:0,static_cast<int>(vrv::pilotretreat::reason),
            *reinterpret_cast<float*>(object+0x710),*reinterpret_cast<float*>(object+0x330),motion.pitch,
            *reinterpret_cast<float*>(object+0x714),*reinterpret_cast<float*>(object+0x7a0),object[0x726]?1:0,motion.walk?1:0,GetVelocity(pilot).y);
    }
#endif
}
static void NativePilotRetreatFacing(unsigned char* object)
{
    const Handle pilot=*reinterpret_cast<const Handle*>(object+0x2e0);
    const int turn=vrv::physics::NativeJetTurn(reinterpret_cast<unsigned char*>(GetModuleHandleW(nullptr)));
    const auto& scene=vrv::pilotretreat::scenes[GetCurWorld()&3];
    if(turn<scene.turn || turn-scene.turn>=vrv::pilotretreat::kEVERY_TURNS)return;
    const auto known=scene.plans.find(pilot);
    if(known==scene.plans.end() || !vrv::pilotretreat::Drive(pilot,known->second).active)return;
    // Person physics may have turned the body toward its walk during Sim; the
    // turn is put back before the draw snapshot, still without a teleport.
    const Vector enemy=GetPosition(known->second.target);
    const auto* posit=reinterpret_cast<const float*>(object+0x80);
    vrv::pilotinput::Face(object,enemy.x-posit[0],enemy.z-posit[2]);
#ifdef VRV_TEST_HOOKS
    static int logged=-1;
    if(turn%20==0 && logged!=turn) {
        logged=turn;Matrix read;GetPosition(pilot,read);
        VrvLog("TEST retreat facing: turn %d pilot %d world %d API %.3f/%.3f raw %.3f/%.3f quat %.3f/%.3f flags %#x",
            turn,pilot,GetCurWorld(),read.front.x,read.front.z,
            *reinterpret_cast<float*>(object+0x70),*reinterpret_cast<float*>(object+0x78),
            *reinterpret_cast<float*>(object+0x310),*reinterpret_cast<float*>(object+0x318),*reinterpret_cast<unsigned*>(object+0xfc));
    }
#endif
}
static float AirborneRollAuthority(Handle ship, Matrix &pose, const vrv::airroll::Settings &settings)
{
    if(!settings.enabled || !ship || !IsAround(ship) || !IsAlive2(ship) || !IsCraftButNotPerson(ship))
        return 0.0f;
    char kind[64] = {};
    if(!GetObjInfo(ship, Get_GOClass, kind) ||
        vrv::untouchable::Classify(kind, true, false) != vrv::untouchable::UnitKind::Hover ||
        (IsDeployed(ship) && !IsClass(kind, "CLASS_MORPHTANK"))) return 0.0f;
    const float *altitude = vrv::physics::HoverAltitudeFast(ship);
    if(!altitude) return 0.0f;
    GetPosition(ship, pose);
    if(!std::isfinite(pose.posit.x) || !std::isfinite(pose.posit.z)) return 0.0f;
    const float terrain = TerrainFindFloor(pose.posit.x, pose.posit.z);
    const float groundAuthority = vrv::airroll::RollAuthority(pose.posit.y, terrain, *altitude, settings);
    if(groundAuthority == 0.0f) return 0.0f;
    float surface = terrain;
    Vector normal;
    if(TerrainGetHeightAndNormal(pose.posit, surface, normal, true) && surface > terrain)
        return vrv::airroll::RollAuthority(pose.posit.y, surface, *altitude, settings);
    return groundAuthority;
}

static vrv::airroll::Input LocalAirRollInput(Handle ship)
{
    using vrv::airroll::Input;
    if(s_LevelRollShip != ship) s_LevelRollShip = 0;
    if(!s_RollVars || !ship) return Input::Idle;
    const auto held = [](int setting) {
        const int key = IFace_GetInteger(VrvPreferences::options[setting].name);
        if((key == 'Q' || key == 'E') && ((JetKeyState(VK_CONTROL) | JetKeyState(VK_SHIFT)) & 0x8000))
            return false;
        return (JetKeyState(key) & 0x8000) != 0;
    };
    const bool left = held(VrvPreferences::ROLL_LEFT);
    const bool right = held(VrvPreferences::ROLL_RIGHT);
    if(left == right && !s_LevelRollShip) return Input::Idle;
    if(!GameWindowForeground() || !IFace_IsActive("StatusPanel") ||
        IFace_GetInteger("options.entered") || vrv::satrts::IsSatelliteActive() ||
        vrv::video::FreeCameraActive() || IFace_IsActive("EditMenu") ||
        IFace_IsActive("StatsPanel.GameChatEdit") || IFace_IsActive("GameChatEdit") || IFace_IsActive("ChatEdit"))
    {
        s_LevelRollShip = 0;
        return Input::Idle;
    }
    Matrix pose;
    const auto settings = AirRollSettings(MenuAirRollValues());
    if(AirborneRollAuthority(ship, pose, settings) == 0.0f)
    {
        s_LevelRollShip = 0;
        return Input::Idle;
    }
    if(left != right)
    {
        s_LevelRollShip = ship;
        return left ? Input::Left : Input::Right;
    }
    if(!settings.levelOnRelease ||
        (pose.up.y > 0.0f && std::fabs(pose.right.y) < 0.015f && std::fabs(GetOmega(ship).z) < 0.1f))
    {
        s_LevelRollShip = 0;
        return Input::Idle;
    }
    return Input::Level;
}

static unsigned char NativeAirRollInput()
{
    return IsNetworkOn() ? static_cast<unsigned char>(LocalAirRollInput(GetPlayerHandle())) : 0;
}

static void ApplyAirRoll(Handle ship, vrv::airroll::Input input, float seconds, bool network)
{
    if(input == vrv::airroll::Input::Idle) return;
    const int team = GetTeamNum(ship);
    if(network && (team <= 0 || team >= MAX_TEAMS)) return;
    const auto values = network ? s_RollRules[team] : MenuAirRollValues();
    const auto settings = AirRollSettings(values);
    Matrix pose;
    const float authority = AirborneRollAuthority(ship, pose, settings);
    if(authority == 0.0f) return;
    Vector omega = GetOmega(ship);
    const float z = vrv::airroll::StepOmegaZ(omega.z, pose.right.y, pose.up.y, seconds, input, settings, authority);
    if(z == omega.z || !std::isfinite(z)) return;
    omega.z = z;
    SetOmega(ship, omega);
}

static void NativeJetPhysicsForImage(unsigned char* object,const unsigned char* time,unsigned char* image)
{
    using vrv::messages::Readable;
    const bool liveExe=image && image==reinterpret_cast<unsigned char*>(GetModuleHandleW(nullptr));
    if(liveExe ? (reinterpret_cast<std::uintptr_t>(object)<0x10000u || reinterpret_cast<std::uintptr_t>(time)<0x10000u)
               : (!Readable(object,0x2e4) || !Readable(time,0x23))) return;
    const auto gravityReadable=[&]() -> bool {
        if(!liveExe) return Readable(image+0x465ce8,sizeof(float));
        static unsigned char* verifiedImg=nullptr;
        if(verifiedImg==image) return true;
        if(!Readable(image+0x465ce8,sizeof(float))) return false;
        verifiedImg=image;
        return true;
    };
    const Handle ship=*reinterpret_cast<const Handle*>(object+0x2e0);
    const auto key=reinterpret_cast<std::uintptr_t>(object);
    if(!time[0x22]) {
        if(vrv::jet::jetTrace.Enabled() && IsPlayer(ship))
            vrv::jet::jetTrace.Physics(GetCurWorld(),false,false,false,true);
        return;
    }
    const bool player=IsPlayer(ship);
    const bool network=IsNetworkOn();
    const unsigned char drive = player && network ? vrv::physics::NativePlayerDriveInput(object,image) : 0;
    if(player && liveExe)
    {
        const auto roll = network ? static_cast<vrv::airroll::Input>(drive >> 1) : LocalAirRollInput(ship);
        ApplyAirRoll(ship, roll, *reinterpret_cast<const float*>(time), network);
    }
    bool podGravityApplied=false;
    if(player&&!IsNetworkOn()&&vrv::podphysics::gravity>=0&&!IsDeployed(ship)) {
        char cls[64]={};
        if(GetObjInfo(ship,Get_GOClass,cls)&&vrv::podphysics::PodClass(cls)&&gravityReadable()) {
            podGravityApplied=true;
            const float push=vrv::podphysics::GravityImpulse(*reinterpret_cast<const float*>(image+0x465ce8),vrv::podphysics::gravity,*reinterpret_cast<const float*>(time));
            if(push!=0){const float impulse[]={0,push,0};using Impulse=void (__thiscall*)(void*,const float*);reinterpret_cast<Impulse>(image+0x1d2d8)(object,impulse);}
        }
    }
    const auto isMorphTank=[](Handle h) {
        char cls[64]={};
        return GetObjInfo(h,Get_GOClass,cls) && !_stricmp(cls,"CLASS_MORPHTANK");
    };
    // T-1016 (Untouchable): lighter hovercraft glide longer in the air (up to 25% gravity reduction).
    // Strictly restricted to genuinely airborne HoverCraft so TrackedVehicles (Service Trucks,
    // Scavengers, Assault Tanks, Recyclers), Walkers, and grounded/pad-parked craft never lift off.
    // Morphed Scion craft (CLASS_MORPHTANK) remain airborne hovercraft (T-1029).
	if(!podGravityApplied && IsAlive2(ship) && (!IsDeployed(ship) || isMorphTank(ship)) &&
	   vrv::untouchable::KindOf(ship)==vrv::untouchable::UnitKind::Hover &&
	   (liveExe || Readable(object,0x330))) {
		const float uBonus=vrv::untouchable::BonusOf(ship);
		if(uBonus>0.0f) {
			const float velY=*reinterpret_cast<const float*>(object+0x324);
			if(((velY < -0.25f) || (velY > 0.75f)) && gravityReadable()) {
				const float posX=*reinterpret_cast<const float*>(object+0x80);
				const float posY=*reinterpret_cast<const float*>(object+0x84);
				const float posZ=*reinterpret_cast<const float*>(object+0x88);
				const float hoverH=(liveExe || Readable(object+0x850,sizeof(float))) ? *reinterpret_cast<const float*>(object+0x850) : 2.0f;
				if(std::isfinite(posX) && std::isfinite(posZ) &&
				   vrv::untouchable::AirborneGlideEligible(vrv::untouchable::UnitKind::Hover,posY,TerrainFindFloor(posX,posZ),hoverH,velY)) {
					const float worldG=*reinterpret_cast<const float*>(image+0x465ce8);
					const float push=vrv::podphysics::GravityImpulse(worldG,worldG*(1.0f-uBonus),*reinterpret_cast<const float*>(time));
					if(push!=0){const float impulse[]={0,push,0};using Impulse=void (__thiscall*)(void*,const float*);reinterpret_cast<Impulse>(image+0x1d2d8)(object,impulse);}
				}
			}
		}
	}
    if(!vrv::hostpolicy::SessionEffective(vrv::hostpolicy::Jet)) return;
    if(!player && vrv::aiscript::Paused(IsNetworkOn()))return;
    // IA player thrust is still owned by PlayerJets. AI uses the same native
    // per-world impulse path in both IA and MPI.
    if(player && !IsNetworkOn()) return;
    JetBoost::State old;
    if(!vrv::jet::physicsStates.Read(key,ship,old)) JetBoost::Reset(old);
    // T-1029 (SRC-902): morphed Scion craft (CLASS_MORPHTANK with IsDeployed == true)
    // remain airborne hovercraft and keep Jet for both players and computer AI.
    // Deployed non-morph craft (such as deployed Camera Pods) stay grounded.
    if(!IsAlive2(ship) || !JetCraft(ship) || (player && IsDeployed(ship) && !isMorphTank(ship))) return;
    const int elapsed=vrv::jet::Microseconds(*reinterpret_cast<const float*>(time));
    bool held=player && ((drive & 1) != 0 || JetControl(ship));
    auto rules=IsNetworkOn()?JetBoost::DefaultRules():vrv::aijet::localRules;
    if(IsNetworkOn() && vrv::orders::rules.ready) {
        const auto& settings=vrv::orders::rules.values;
        rules.on=settings[48]!=0;rules.thrust=settings[49];rules.burn=settings[50];rules.cool=settings[52];
    }
    if(!player) {
        const bool enabled=IsNetworkOn() ? (!vrv::orders::rules.ready || vrv::orders::rules.values[vrv::aijet::OptionIndex]!=0) : vrv::aijet::localEnabled;
        // Bound geometry/path sampling to every fourth native turn; active
        // burns still advance and steer on every physics substep.
        // Retreating craft stay low in ground-effect veteran boost instead of vertical combat hops.
        const bool retreating = vrv::retreatboost::IsManagedRetreat(ship);
        held=!retreating && (old.burnLeft>0 || vrv::physics::NativeJetTurn(image)%4==0) &&
            vrv::aijet::Control(ship,key,old,rules,enabled,elapsed);
        rules.latch=enabled && rules.on && !retreating && vrv::aijet::Eligible(ship) && !vrv::hover::jetProtected.count(ship&0xfffff);
    }
    const float push=vrv::jet::physicsStates.Step(key,ship,held,elapsed,rules);
    if(player) {
        const int world=GetCurWorld();
        vrv::jet::jetTrace.Physics(world,true,held,push>0,elapsed>0);
        if(vrv::jet::jetTrace.Enabled()) {
            JetBoost::State current;
            if(vrv::jet::physicsStates.Read(key,ship,current))
                vrv::jet::jetTrace.Event(world,vrv::physics::NativeJetTurn(image),held,push>0,current.burnLeft);
        }
    }
    if(push<=0) return;
    const auto* up=reinterpret_cast<const float*>(object+0x60);
    const auto* front=reinterpret_cast<const float*>(object+0x70);
    float impulse[3];
    if(!JetBoost::Impulse(IsPerson(ship),push,up,front,impulse))return;
    using Impulse=void (__thiscall*)(void*,const float*);
    reinterpret_cast<Impulse>(image+0x1d2d8)(object,impulse);
    static unsigned int logged=0;
    const int world=GetCurWorld();
    if(world>=0 && world<3 && !(logged&(1U<<world))) {
        logged|=1U<<world;VrvLog("Native Jet ability: world %d player %d, own-up physics; no weapon slot",world,ship);
    }
}
static void NativeJetPhysics(unsigned char* object,const unsigned char* time)
{
    NativeJetPhysicsForImage(object,time,reinterpret_cast<unsigned char*>(GetModuleHandleW(nullptr)));
}
static void NativeJetCopy(unsigned char* target,const unsigned char* source)
{
    if(!target || !source || target[0x382]<source[0x382]) return;
    // The guarded native counterpart link has just read/written these GameObjects.
    // No SDK lookup or local input is needed inside the snapshot operation.
    const auto sourceKey=reinterpret_cast<std::uintptr_t>(source);
    const int sourceHandle=*reinterpret_cast<const int*>(source+0x2e0);
    const bool copiedJet=vrv::jet::jetTrace.Enabled() && vrv::jet::physicsStates.Has(sourceKey,sourceHandle);
    vrv::jet::physicsStates.Copy(reinterpret_cast<std::uintptr_t>(target),*reinterpret_cast<const int*>(target+0x2e0),
        sourceKey,sourceHandle);
    if(vrv::jet::jetTrace.Enabled()) vrv::jet::jetTrace.Copy(GetCurWorld(),copiedJet);
}
static void NativeJetInput(unsigned char* object)
{
	NativeJetInputForImage(object,reinterpret_cast<unsigned char*>(GetModuleHandleW(nullptr)));
}
// This is the local outgoing-input boundary only. The resulting bit, rather
// than OS keys or menu variables, is what remote/prediction worlds consume.
static bool NativeJetKeyHeld()
{
	if(!IsNetworkOn() || !IFace_IsActive("StatusPanel") || IFace_GetInteger("options.entered")) return false;
	DWORD process=0; GetWindowThreadProcessId(GetForegroundWindow(),&process);
	if(process!=GetCurrentProcessId()) return false;
	return (JetKeyState(MenuValue(kJET_VARS[5],0,255))&0x8000) ||
	       (JetKeyState(MenuValue(kJET_VARS[6],0,255))&0x8000);
}
static void NativeRetreatBoostLog(int handle, signed char side, float distToGoal)
{
    VrvLog("AI veteran retreat boost: unit %d engages %s turbo (%.0f m to destination)",
        handle, (side < 0) ? "W+A+E (2 o'clock)" : "W+D+E (10 o'clock)", distToGoal);
}
static bool NativeRetreatBoostQuery(int handle, int deployState, float posX, float posZ,
    bool hasHintDir, float hintDirX, float hintDirZ, vrv::retreatboost::QueryResult &out)
{
    if(vrv::aiscript::Paused(IsNetworkOn())) return false;
    const Handle h = static_cast<Handle>(handle);
    if(!h || !IsAround(h) || !IsAlive2(h) || IsPlayer(h)) return false;
    if(deployState != 0)
    {
        char cls[64] = "";
        if(!GetObjInfo(h, Get_GOClass, cls) || !IsClass(cls, "CLASS_MORPHTANK"))
            return false;
    }

    float goalX = 0.0f, goalZ = 0.0f;
    bool hasGoal = false;
    bool retreating = vrv::retreatboost::LookupManagedTrip(handle, goalX, goalZ, hasGoal);
    const int cmd = GetCurrentCommand(h);

    if(!retreating)
    {
        if((cmd == CMD_GET_REPAIR) || (cmd == CMD_GET_RELOAD))
        {
            retreating = true;
            const Handle who = GetCurrentWho(h);
            if(who && IsAround(who))
            {
                Vector wp; GetPosition(who, wp);
                goalX = wp.x; goalZ = wp.z; hasGoal = true;
            }
            else
            {
                const Vector w = GetCurrentCommandWhere(h);
                if(std::isfinite(w.x) && std::isfinite(w.z) &&
                    (std::fabs(w.x) > 0.01f || std::fabs(w.z) > 0.01f))
                {
                    goalX = w.x; goalZ = w.z; hasGoal = true;
                }
            }
        }
        else if((cmd == CMD_GO) || (cmd == CMD_FOLLOW))
        {
            const float hp = GetHealth(h);
            const float maxA = GetMaxAmmo(h);
            const bool needs = (hp < 0.92f) || ((maxA > 0.0f) && (GetAmmo(h) < 0.75f));
            if(needs)
            {
                const Handle who = GetCurrentWho(h);
                if(who && IsAround(who))
                {
                    char wcls[64] = "";
                    if(GetObjInfo(who, Get_GOClass, wcls))
                    {
                        const bool serviceTarget =
                            IsClass(wcls, "CLASS_POWERUP_SERVICE") ||
                            IsClass(wcls, "CLASS_POWERUP_REPAIR") ||
                            IsClass(wcls, "CLASS_POWERUP_RELOAD") ||
                            IsClass(wcls, "CLASS_SUPPLYDEPOT") ||
                            ((IsClass(wcls, "CLASS_SERVICE") || IsClass(wcls, "CLASS_SERVICEH") ||
                              IsClass(wcls, "CLASS_SERVICETRUCK")) &&
                             IsTeamAllied(GetTeamNum(h), GetTeamNum(who)));
                        if(serviceTarget)
                        {
                            retreating = true;
                            Vector wp; GetPosition(who, wp);
                            goalX = wp.x; goalZ = wp.z; hasGoal = true;
                        }
                    }
                }
                else if(cmd == CMD_GO)
                {
                    const int team = GetTeamNum(h);
                    const Handle bay = (team > 0 && team < MAX_TEAMS) ? GetObjectByTeamSlot(team, DLL_TEAM_SLOT_SERVICE) : 0;
                    if(bay && IsAround(bay))
                    {
                        Vector bp; GetPosition(bay, bp);
                        const Vector w = GetCurrentCommandWhere(h);
                        const float ddx = w.x - bp.x, ddz = w.z - bp.z;
                        if(std::isfinite(ddx) && std::isfinite(ddz) && (ddx * ddx + ddz * ddz) <= 55.0f * 55.0f)
                        {
                            retreating = true;
                            goalX = w.x; goalZ = w.z; hasGoal = true;
                        }
                    }
                }
            }
        }
    }
    else if(!hasGoal)
    {
        const Handle who = GetCurrentWho(h);
        if(who && IsAround(who))
        {
            Vector wp; GetPosition(who, wp);
            goalX = wp.x; goalZ = wp.z; hasGoal = true;
        }
        else if((cmd == CMD_GO) || (cmd == CMD_GET_REPAIR) || (cmd == CMD_GET_RELOAD))
        {
            const Vector w = GetCurrentCommandWhere(h);
            if(std::isfinite(w.x) && std::isfinite(w.z) &&
                ((cmd == CMD_GO) || std::fabs(w.x) > 0.01f || std::fabs(w.z) > 0.01f))
            {
                goalX = w.x; goalZ = w.z; hasGoal = true;
            }
        }
    }

    if(!retreating) return false;
    if((cmd == CMD_ATTACK) || (cmd == CMD_DEPLOY) || (cmd == CMD_STOP) || (cmd == CMD_BUILD))
        return false;

    float probeX = 0.0f, probeZ = 0.0f;
    if(hasHintDir)
    {
        probeX = hintDirX; probeZ = hintDirZ;
    }
    else if(hasGoal)
    {
        probeX = goalX - posX; probeZ = goalZ - posZ;
    }
    const float pLen = std::hypot(probeX, probeZ);
    if(!(pLen > 0.001f)) return false;
    probeX /= pLen; probeZ /= pLen;

    const float groundY = TerrainFindFloor(posX, posZ);
    const float aheadY = TerrainFindFloor(posX + probeX * 22.0f, posZ + probeZ * 22.0f);
    const float farY = TerrainFindFloor(posX + probeX * 45.0f, posZ + probeZ * 45.0f);
    if(!std::isfinite(groundY) || !std::isfinite(aheadY) || !std::isfinite(farY))
        return false;

    out.retreating = true;
    out.hasGoal = hasGoal;
    out.goalX = goalX;
    out.goalZ = goalZ;
    out.groundY = groundY;
    out.aheadSlope = (aheadY - groundY) / 22.0f;
    out.farSlope = (farY - groundY) / 45.0f;
    out.terrainReady = true;
    return true;
}
static bool NativeJetInputReady()
{
    const bool retreat=vrv::pilotinput::adapter.Install(GetModuleHandleW(nullptr),NativePilotRetreatInput,NativePilotRetreatFacing);
    static int retreatLogged=-1;
    if(retreatLogged!=(retreat?1:0)) {
        retreatLogged=retreat?1:0;VrvLog("Pilot retreat input: %s",retreat?"active":"unavailable (engine signature or patch conflict)");
    }
    const bool mbike=vrv::mortarbike::adapter.Install(GetModuleHandleW(nullptr),GetCurWorld);
    static int mbikeLogged=-1;
    if(mbikeLogged!=(mbike?1:0)) {
        mbikeLogged=mbike?1:0;VrvLog("Mortar bike chase adapter: %s",mbike?"active":"unavailable (engine signature or patch conflict)");
    }
    const bool rboost=vrv::retreatboost::adapter.Install(GetModuleHandleW(nullptr),GetCurWorld,NativeRetreatBoostQuery,NativeRetreatBoostLog);
    static int rboostLogged=-1;
    if(rboostLogged!=(rboost?1:0)) {
        rboostLogged=rboost?1:0;VrvLog("AI veteran retreat boost: %s",rboost?"active (diagonal strafe-jump nose-down turbo)":"unavailable (engine signature or patch conflict)");
    }
	const bool ok=vrv::physics::nativeJetInput.Install(GetModuleHandleW(nullptr),NativeJetInput,NativeJetKeyHeld,NativeJetPhysics,NativeJetCopy,NativeAirRollInput);
	static int logged=-1;
	if(logged!=(ok?1:0)) {
		logged=ok?1:0;
		VrvLog("Native jet input hook: %s",ok?"active (independent native Jet bit; Jump/Special preserved)":"unavailable (engine version/signature or patch conflict)");
	}
	return ok;
}
void UnitOrders::UpdateNativeJetSave(int Team)
{
    if(m_JetCraft[Team]<=-2) vrv::physics::ReadNativeJetState(m_JetShip[Team],m_Jets[Team]);
}
void UnitOrders::RestoreNativeJets()
{
    vrv::jet::physicsStates.Clear();
    for(int team=0;team<MAX_TEAMS;++team)
        if(m_JetCraft[team]<=-2 && m_JetShip[team]) {
            vrv::physics::RestoreNativeJetState(m_JetShip[team],m_Jets[team]);m_JetCraft[team]=-2;
        }
    for(auto& saved:m_AiJetSave) {
        ConvertHandles(&saved.ship,1);vrv::aijet::Restore(saved);
    }
    m_AiJetSave.clear();
}
void UnitOrders::NativePlayerJets(int TPS)
{
    if(GetCurWorld()!=0) return;
    if(!NativeJetInputReady() || !vrv::hostpolicy::SessionEffective(vrv::hostpolicy::Jet)) { JetHud(nullptr); return; }
    static bool traceMarkerChecked=false;
    if(!traceMarkerChecked) {
        traceMarkerChecked=true;
        if(DoesFileExist("vrv_jet_trace.enable.txt")) vrv::jet::jetTrace.Enable();
    }
    if(vrv::jet::jetTrace.Enabled()) {
        static int elapsed=0,reports=0,intervals=0;
        if(++elapsed>=TPS) {
            elapsed=0;
            ++intervals;
            const auto s=vrv::jet::jetTrace.Take();
            const bool active=s.encodedHeld || s.decodedHeld ||
                s.world[0].held || s.world[1].held || s.world[2].held ||
                s.world[0].pushed || s.world[1].pushed || s.world[2].pushed;
            if((active || intervals<=5) && reports++<180)
                VrvLog("JetTrace enc=%u/%u dec=%u/%u w0=%u,%u,%u,%u,%u,%u,%u w1=%u,%u,%u,%u,%u,%u,%u w2=%u,%u,%u,%u,%u,%u,%u",
                    s.encodedHeld,s.encoded,s.decodedHeld,s.decoded,
                    s.world[0].physical,s.world[0].skipped,s.world[0].held,s.world[0].pushed,s.world[0].invalidTime,s.world[0].copies,s.world[0].jetCopies,
                    s.world[1].physical,s.world[1].skipped,s.world[1].held,s.world[1].pushed,s.world[1].invalidTime,s.world[1].copies,s.world[1].jetCopies,
                    s.world[2].physical,s.world[2].skipped,s.world[2].held,s.world[2].pushed,s.world[2].invalidTime,s.world[2].copies,s.world[2].jetCopies);
            static int turnReports=0;
            for(unsigned i=0;i<s.eventCount && turnReports<512;++i,++turnReports) {
                const auto& e=s.events[i];
                VrvLog("JetTurn world=%d turn=%d held=%d push=%d burnLeftUs=%d",e.world,e.turn,e.held,e.pushed,e.burnLeft);
            }
            if(s.eventDropped && turnReports<512)
                VrvLog("JetTurn dropped=%u",s.eventDropped);
        }
    }
    if(m_HealVars) BindNativeJetKeys(MenuValue(kJET_VARS[5],0,255),MenuValue(kJET_VARS[6],0,255));
    // The no-argument SDK getter follows the displayed craft. Its world-local
    // handle can differ from the authoritative team craft processed here.
    const int localTeam=GetLocalPlayerTeamNumber();
    bool traceHud=false;
    if(vrv::jet::jetTrace.Enabled()) {
        static int elapsed=0,reports=0;
        if(++elapsed>=TPS && reports<30) {elapsed=0;++reports;traceHud=true;}
    }
    bool shown=false;
    for(int team=1;team<MAX_TEAMS;++team) {
        const Handle ship=GetPlayerHandle(team);
        const bool craft=JetCraft(ship),alive=craft && IsAlive2(ship);
        if(traceHud && team==localTeam)
            VrvLog("JetHudProbe team=%d ship=%d display=%d craft=%d alive=%d vars=%d hud=%d panel=%d",
                team,ship,GetPlayerHandle(),craft?1:0,alive?1:0,m_HealVars?1:0,
                m_HealVars?IFace_GetInteger(kJET_HUD_VAR):-1,IFace_IsActive("StatusPanel")?1:0);
        if(!craft || !alive) {m_JetShip[team]=0;JetBoost::Reset(m_Jets[team]);m_JetCraft[team]=-1;continue;}
        if(ship==m_JetShip[team] && m_JetCraft[team]==-1) {
            // Legacy Jet records used whole turns. New network records use
            // exact microseconds, marked independently of local IA records.
            const auto restored=vrv::jet::MicroUnits(m_Jets[team],TPS);
            vrv::physics::RestoreNativeJetState(ship,restored);
        }
        m_JetShip[team]=ship;m_JetCraft[team]=-2;
        const bool readable=vrv::physics::ReadNativeJetState(ship,m_Jets[team],true);
        if(traceHud && team==localTeam)
            VrvLog("JetHudState team=%d read=%d burnLeftUs=%d coolLeftUs=%d armed=%d",team,readable?1:0,
                m_Jets[team].burnLeft,m_Jets[team].coolLeft,m_Jets[team].armed?1:0);
        if(!readable) continue;
        const auto hud=vrv::jet::TurnUnits(m_Jets[team],TPS);
        if(m_Jets[team].burnLeft>0) JetTrail(ship,team);else m_JetBurnTurns[team]=0;
        if(team==localTeam) {JetHud(&hud);shown=true;}
    }
    if(!shown) JetHud(nullptr);
}
void UnitOrders::PlayerJets(int TPS)
{
	const bool network = IsNetworkOn();
	if(network) { NativePlayerJets(TPS); return; }
	NativeJetInputReady();
	if(!vrv::hostpolicy::SessionEffective(vrv::hostpolicy::Jet)) { JetHud(NULL); return; }
	vrv::aijet::localRules=LocalJetRules();
	vrv::aijet::localEnabled=IFace_GetInteger("vrv.jet.ai")!=0 && !IFace_IsActive("EditMenu");
	const bool local = CanUseTacticalInput() && m_HealVars;
	const JetBoost::Rules rules = local ? LocalJetRules() : JetBoost::NetworkRules();
	const Handle me = GetPlayerHandle();
	const int key1 = local ? MenuValue(kJET_VARS[5], 0, 255) : 0, key2 = local ? MenuValue(kJET_VARS[6], 0, 255) : 0;
	bool shown = false;
	for(int team = 0; team < MAX_TEAMS; ++team)
	{
		// A network game: every team's player; a local one: the player.
		const Handle ship = network ? GetPlayerHandle(team) : ((me != 0) && (GetTeamNum(me) == team) ? me : 0);
		JetBoost::State &jet = m_Jets[team];
		if(ship != m_JetShip[team])
		{
			m_JetShip[team] = ship;
			m_JetCraft[team] = -1;
			JetBoost::Reset(jet);
		}
		if(m_JetCraft[team]<=-2) {m_Jets[team]=vrv::jet::TurnUnits(m_Jets[team],TPS);m_JetCraft[team]=-1;}
		if(m_JetCraft[team] < 0)
			m_JetCraft[team] = JetCraft(ship) ? 1 : 0;
		if(!m_JetCraft[team] || !IsAlive2(ship))
		{
			JetBoost::Reset(jet);
			continue;
		}
		const bool own = ship == me;
		// T-1029 (SRC-902): morphed Scion craft (CLASS_MORPHTANK with
		// IsDeployed == true) remain hovercraft and keep Jet + Jet HUD.
		char jetCls[64] = {};
		if(!rules.on || (IsDeployed(ship) && (!GetObjInfo(ship, Get_GOClass, jetCls) || _stricmp(jetCls, "CLASS_MORPHTANK"))))
			continue;
		const bool control = JetControl(ship);
		const bool held = control || (own && local && (((JetKeyState(key1) & 0x8000) != 0) || ((JetKeyState(key2) & 0x8000) != 0)));
		if(control && !(m_JetControlsLogged & (1 << team)))
		{
			m_JetControlsLogged |= 1 << team;
			VrvLog("Jet: team %d presses the game's Special Weapon (unit %d, world %d, network %d)", team, ship, GetCurWorld(), network ? 1 : 0);
		}
		Matrix pose;
		GetPosition(ship, pose);
		const Vector pos = pose.posit;
		const bool lit = jet.armed && held;
		const float push = JetBoost::Turn(jet, held, pos.y - TerrainFindFloor(pos.x, pos.z), rules, TPS);
		if(own)
		{
			JetHud(&jet);
			shown = true;
		}
		if(push <= 0.0f)
		{
			if(GetCurWorld() == 0)
				m_JetBurnTurns[team] = 0;
			continue;
		}
		const float up[]={pose.up.x,pose.up.y,pose.up.z},front[]={pose.front.x,pose.front.y,pose.front.z};
		float impulse[3];if(!JetBoost::Impulse(IsPerson(ship),push,up,front,impulse))continue;
		Vector vel = GetVelocity(ship);
		vel.x += impulse[0];
		vel.y += impulse[1];
		vel.z += impulse[2];
		SetVelocity(ship, vel);
		JetTrail(ship, team);
		if(lit && !(m_JetLogged & (1 << team)))
		{
			m_JetLogged |= 1 << team;
			VrvLog("Jet: team %d unit %d burns (%s rules, keys %d/%d), thrust %d m/s2 for %d.%d s along up (%.2f, %.2f, %.2f), cooldown %d.%d s",
				team, ship, local ? "own" : "network", key1, key2, rules.thrust, rules.burn / 10, rules.burn % 10, pose.up.x, pose.up.y, pose.up.z,
				rules.cool / 10, rules.cool % 10);
		}
	}
	if(!shown)
		JetHud(NULL);
}

// The jet keys on VRV's page (UI timer, RefreshEscape, also while the game is
// paused): their names (VrvPreferences::KeyName), and after a Bind button
// the next key pressed taken into its slot (JetBoost::BindPick). Esc, or the
// menu or the page closing, gives up and the old key stays.
void UnitOrders::JetKeys(bool Open)
{
	if(m_JetBind.slot > 0)
	{
		const int slot = m_JetBind.slot - 1;
		const int key = (Open && IFace_IsActive("VrvEscapeJet")) ?
			JetBoost::BindPick(m_JetBind, [](int Key) { return (JetKeyState(Key) & 0x8001) != 0; }) : -1;
		if(key != 0)
		{
			m_JetBind.slot = 0;
			m_JetNamed[slot] = -1;
			if(key > 0)
			{
				IFace_SetInteger(VrvPreferences::options[VrvPreferences::JET_KEY + slot].name, key);
				char name[48];
				VrvPreferences::KeyName(key, name, sizeof(name));
				VrvLog("Jet: key %d bound to %s (%d)", slot + 1, name, key);
			}
		}
	}
	for(int k = 0; k < 2; ++k)
	{
		if(m_JetBind.slot == k + 1) continue;
		const int key = IFace_GetInteger(VrvPreferences::options[VrvPreferences::JET_KEY + k].name);
		if(key == m_JetNamed[k]) continue;
		char name[48];
		VrvPreferences::KeyName(key, name, sizeof(name));
		IFace_SetString(VrvPreferences::kJET_KEY_NAMES[k], name);
		m_JetNamed[k] = key;
	}
}

// T-917: the pocket service charge's key on VRV's Hotkeys page (UI timer,
// also while the game is paused): its name (VrvPreferences::KeyName), and
// after the page's Bind the next key pressed taken into it
// (JetBoost::BindPick). Esc, or the menu closing, gives up and the old key
// stays; Clear (`vrv.pocket.key 0`) means no key.
void UnitOrders::PocketKey(bool Open)
{
    if(m_PocketBind.slot > 0)
    {
        const int slot = m_PocketBind.slot - 1;
        const char *page = slot == 0 ? "VrvEscapeKeys.Keys.Page0" : "VrvEscapeKeys.Keys.Page2";
        const int key = Open && IFace_IsActive("VrvEscapeKeys") && IFace_IsActive(page) ?
            JetBoost::BindPick(m_PocketBind, [](int code) { return (JetKeyState(code) & 0x8001) != 0; }) : -1;
        if(key != 0)
        {
            m_PocketBind.slot = 0;
            m_PocketNamed[slot] = -1;
            if(key > 0)
                IFace_SetInteger(VrvPreferences::options[kFLIGHT_KEY_OPTIONS[slot]].name, key);
        }
    }
    for(int slot = 0; slot < _countof(kFLIGHT_KEY_OPTIONS); ++slot)
    {
        if(m_PocketBind.slot == slot + 1) continue;
        const int key = IFace_GetInteger(VrvPreferences::options[kFLIGHT_KEY_OPTIONS[slot]].name);
        if(key == m_PocketNamed[slot]) continue;
        char name[48];
        VrvPreferences::KeyName(key, name, sizeof(name));
        IFace_SetString(kFLIGHT_KEY_NAMES[slot], name);
        m_PocketNamed[slot] = key;
    }
}

// Ctrl+, in a local game (UI timer, RefreshEscape): the test cheats
// (kTEST_CHEATS) at once, once per press: all on, or all off when the editor
// cheat is already on. A map loaded from inside the editor leaves
// EditorLoad.h's marker, and the first turn of the next mission in the same
// process makes sure the cheats are on: the editing session survives the
// load, not the whole game. A player who never switched the cheats on has no
// marker, so the editor stays shut.
//
// T-837: a local load keeps the cheats (only a network session clears them,
// EngineCheats.h), so sending each command again switched a player's cheats
// OFF at every reload. The commands now go only to cheats in the other state.
void UnitOrders::TestCheats(void)
{
	const auto read = [](const char *cheat) { return vrv::cheats::State(cheat); };
	const auto send = [](const char *cheat) { IFace_ConsoleCmd(cheat); };
	// One-shot from the menu, but ask every tick: a mission may mark itself
	// after the first UI tick (the preferences fixture does).
	// Consume the editor-load marker ONLY until cheats are restored once,
	// avoiding 33 Hz CreateFileW/DeleteFileW NTFS disk syscalls all match long.
	const bool fromEditor = !m_CheatsRestored ? vrv::editorload::Seen() : false;
	const bool mapCreator = TakeMapCreatorCheats();
	if(mapCreator)
	{
		m_CheatsRestored = true;
		// A map opened from Map Creator: the cheats on in the first turn, so
		// Ctrl+E opens the editor without Ctrl+, first. That is an editing
		// session; the marker then carries it over its own map loads.
		const int sent = vrv::cheats::Set(kTEST_CHEATS, 5, true, read, send);
		m_EditorAutoOpen = 1;
		ShowVrvMessage("Map Creator: the editor opens by itself (cheats are on: bzbody, bztnt, bzfree, bzradar, bzeditor). Save under a new name.");
		VrvLog("Test cheats: on for a map opened from Map Creator (%d switched, editor cheat %d); the editor opens by itself", sent, vrv::cheats::State("game.cheat bzeditor"));
	}
	else if(!m_CheatsRestored)
	{
		m_CheatsRestored = true;
		if(fromEditor)
		{
			// The editor was open when this map loaded. Its session keeps the
			// cheats it already had, so the player does not switch them again.
			const int sent = vrv::cheats::Set(kTEST_CHEATS, 5, true, read, send);
			m_EditorAutoOpen = 1;
			ShowVrvMessage("VRV: the editor was open at the map load; test cheats on and the editor reopens.");
			VrvLog("Test cheats: on after a map load from the editor (%d switched, editor cheat %d); the editor reopens", sent, vrv::cheats::State("game.cheat bzeditor"));
		}
	}
	const bool down = ((JetKeyState(kVK_CONTROL) & 0x8000) != 0) && ((JetKeyState(kVK_COMMA) & 0x8000) != 0);
	if(down && !m_CheatKeyDown && !vrv::video::FreeCameraActive())
	{
		const int was = vrv::cheats::State("game.cheat bzeditor");
		const int sent = vrv::cheats::Switch(kTEST_CHEATS, 5, "game.cheat bzeditor", read, send);
		ShowVrvMessage(was < 0 ? "VRV: test cheats switched (bzbody, bztnt, bzfree, bzradar, bzeditor)" :
			was ? "VRV: test cheats off (bzbody, bztnt, bzfree, bzradar, bzeditor)" : "VRV: test cheats on (bzbody, bztnt, bzfree, bzradar, bzeditor)");
		VrvLog("Test cheats: Ctrl+, %s bzbody, bztnt, bzfree, bzradar, bzeditor (%d commands)", was < 0 ? "switched" : was ? "turned off" : "turned on", sent);
	}
	m_CheatKeyDown = down;
}

// Ctrl+K in a local game (UI timer, RefreshEscape): the game's own editor
// switch, mission.edit, at one press. The game opens the editor only while the
// bzeditor cheat is on, and VRV never switches a cheat on its own.
//
// Ctrl+E is the game's own key and is not read here at all: with the cheat off
// it does nothing, which is what an honest game is supposed to do. VRV used to
// switch bzeditor on when Ctrl+E stayed dead (T-765); that let a player without
// cheats into the editor and is gone (T-787).
void UnitOrders::EditorKey(void)
{
	using namespace vrv::editorkey;
	// The marker makes a map loaded from the editor keep the cheats it had
	// (EditorLoad.h); it is written only while the editor is open.
	const bool editorOpen = IFace_IsActive("EditMenu") != 0;
	vrv::editorload::Note(editorOpen);
	// -startedit at the game's level, for a map VRV itself opened: the editor
	// comes up on the first turn, before the mission script can spawn units
	// (T-765). One retry, in case the editor UI was not ready yet.
	if(m_EditorAutoOpen > 0 && --m_EditorAutoOpen == 0)
	{
		if(IFace_IsActive("EditMenu")) m_EditorAutoOpen = 0;
		else
		{
			IFace_ConsoleCmd("mission.edit");
			if(!m_EditorAutoRetried)
			{
				m_EditorAutoRetried = true;
				m_EditorAutoOpen = 15;
				VrvLog("Editor key: the map was opened for editing; mission.edit sent before play");
			}
			else
			{
				m_EditorAutoOpen = 0;
				VrvLog("Editor key: the editor did not open by itself; Ctrl+E still opens it");
			}
		}
	}
	const bool front = GameWindowForeground();
	const bool pressed = front && ((JetKeyState(kVK_CONTROL) & 0x8000) != 0) && ((JetKeyState(kVK_K) & 0x8000) != 0);
	const bool allowed = !vrv::video::FreeCameraActive();
	if(Step(m_EditorKey, pressed, [allowed](const char *line) { if(allowed) IFace_ConsoleCmd(line); }) == kSENT && allowed)
		VrvLog("Editor key: Ctrl+K sent mission.edit (the game opens the editor only with the bzeditor cheat on)");
	// Ctrl+E stays the game's own key: it opens the editor only with the
	// bzeditor cheat on, which the player sets. VRV sends nothing on it and
	// never switches a cheat on its own for a player who has none (T-787).
}

// Shields (ShieldCore.h): every craft's shield takes a hit before its hull,
// on the same rules on every machine (DefaultRules: 10 % of the hull, whole
// again 60 s after the last hit). The lockstep world (0) keeps the shields
// and alone shows them (ShieldShimmer builds objects, which must be the same
// on every machine). The visual worlds (1, 2), which the game simulates
// ahead on handles of their own, take a copy of the lockstep world's shield
// each turn, never saved: a visual handle saved for a joining player landed
// on whatever craft it converted to. Damage a script deals (the game's or
// VRV's own) is the script's.
static const char kSHIELD_GLINT[] = "vrv_shieldglint";
static const Shield::Rules &ShieldRules(void)
{
	static const Shield::Rules rules = Shield::DefaultRules();
	return rules;
}
Shield::State &UnitOrders::ShieldOf(Handle h)
{
	auto found = m_Shields.find(h);
	if(found == m_Shields.end())
	{
		Shield::State s;
		Shield::Start(s, GetMaxHealth(h), ShieldRules());
		found = m_Shields.emplace(h, s).first;
	}
	return found->second;
}
// A visual world's copy of a craft's shield: the lockstep world's shield of
// the same object (its handle there has the same 20-bit sequence), else a
// whole one.
Shield::State &UnitOrders::VisualShieldOf(Handle h)
{
	auto found = m_VisualShields.find(h);
	if(found != m_VisualShields.end())
		return found->second;
	for(const auto &e : m_Shields)
		if((e.first & 0xFFFFF) == (h & 0xFFFFF))
			return m_VisualShields.emplace(h, e.second).first->second;
	Shield::State s;
	Shield::Start(s, GetMaxHealth(h), ShieldRules());
	return m_VisualShields.emplace(h, s).first->second;
}
float UnitOrders::ShieldDamage(int World, Handle Victim, float Damage, bool Script)
{
	if((World == 0) && (Damage > 0.0f) && (Victim != 0))
		vrv::untouchable::NoteDamage(Victim);
	const Shield::Rules &rules = ShieldRules();
	const bool shieldsOn = rules.on && vrv::hostpolicy::SessionEffective(vrv::hostpolicy::Shields);
	if(!shieldsOn || (Damage <= 0.0f) || Script || (!IsCraftButNotPerson(Victim) && !IsPerson(Victim)))
		return Damage;
	const int TPS = (m_LastTPS > 0) ? m_LastTPS : 10;
	Shield::State &s = (World == 0) ? ShieldOf(Victim) : VisualShieldOf(Victim);
	const int before = Shield::Quarter(s.points, s.capacity);
	float absorbed = 0.0f;
	bool broke = false;
	const float hull = Shield::Hit(s, Damage, rules, TPS, absorbed, broke);
	// A quarter of it gone shows on the craft; breaking, all over it.
	if((World == 0) && (absorbed > 0.0f) && (broke || (Shield::Quarter(s.points, s.capacity) != before)))
		ShieldShimmer(Victim, broke ? 14 : 5);
	return hull;
}
// The glints of a shield: on points of the craft's hull box (its mesh's
// bounds, turned as the craft is, ClassicWreckBox), faces first, then the
// corners; a little ahead of where it is, as the craft moves on while they
// last. Points: how many, 1 .. 14.
void UnitOrders::ShieldShimmer(Handle h, int Points)
{
	if(!vrv::hostpolicy::SessionEffective(vrv::hostpolicy::ShieldEffects))
		return;
	char cfg[64] = "";
	if(!GetObjInfo(h, Get_CFG, cfg) || !cfg[0])
		return;
	Points = Shield::TakeGlints(m_GlintsLeft, Points);
	if(Points <= 0)
		return;
	const vrv::wreck::Box &box = ClassicWreckBox(cfg);
	Matrix pose;
	GetPosition(h, pose);
	const Vector ahead = vrv::wreck::Scale(GetVelocity(h), 0.1f);
	static const int kPOINTS[14] = { 4, 22, 10, 16, 12, 14, 0, 26, 8, 18, 2, 24, 6, 20 };
	for(int i = 0; (i < Points) && (i < 14); ++i)
	{
		const int index = kPOINTS[i];
		const float sx = (float)(index % 3 - 1), sy = (float)((index / 3) % 3 - 1), sz = (float)(index / 9 - 1);
		const Vector local = vrv::wreck::Add(box.frame.posit, vrv::wreck::Rotate(box.frame, Vector(sx * box.half.x, sy * box.half.y, sz * box.half.z)));
		BuildExplosion(kSHIELD_GLINT, vrv::wreck::Add(vrv::wreck::Add(pose.posit, vrv::wreck::Rotate(pose, local)), ahead));
	}
}
// One turn of every shield: the recharges run, a shield back whole shows
// on its craft, and the player's own makes the screen flash (ScreenEffects).
// Craft that are gone drop out.
void UnitOrders::Shields(int TPS)
{
	(void)TPS;
	m_VisualShields.clear();
	const Handle me = LocalPlayerHandle();
	const bool shows = GetCurWorld() == 0;
	// The room is new here, for this turn's recharges and again after them for
	// the next turn's hits: never saved, and the same on a machine that joins.
	if(shows)
		m_GlintsLeft = Shield::kGLINTS_PER_TURN;
	if(vrv::hostpolicy::SessionEffective(vrv::hostpolicy::Shields))
	{
		for(auto it = m_Shields.begin(); it != m_Shields.end();)
		{
			if(!IsAround(it->first))
			{
				it = m_Shields.erase(it);
				continue;
			}
			if(Shield::Turn(it->second))
			{
				if(shows)
					ShieldShimmer(it->first, 14);
				if((it->first == me) || ((me != 0) && ((it->first & 0xfffff) == (me & 0xfffff))))
					m_ShieldBack = true;
			}
			++it;
		}
	}
	if(shows)
		m_GlintsLeft = Shield::kGLINTS_PER_TURN;
	if(shows || !IsNetworkOn())
		ShieldHud();
}
// The shield HUD (vrv_shield_hud.cfg, GaugeHud.h, WorkshopBootstrap runs
// it): the player's own shield as a band along the hull gauge's outer
// edge, ten segments lit for what is left from the top down (dim while a
// broken one recharges, filling as it runs), and the target's hull and
// shield along its camera view (TargetHud). Only while the game shows its
// own gauge (StatusPanel).
static const int kSHIELD_SEGMENTS = 10;
static const char *kSHIELD_HUD_VAR = "vrv.shield.hud";
void UnitOrders::ShieldHud(void)
{
	const Handle me = LocalPlayerHandle();
	const bool hud = m_HealVars && (IFace_GetInteger(kSHIELD_HUD_VAR) == 1) && IFace_IsActive("StatusPanel") &&
		(me != 0) && (IsCraftButNotPerson(me) || IsPerson(me));
	TargetHud(hud);
	const bool show = hud && ShieldRules().on && vrv::hostpolicy::SessionEffective(vrv::hostpolicy::Shields);
	if((show ? 1 : 0) != m_ShieldHud)
	{
		m_ShieldHud = show ? 1 : 0;
		m_ShieldLit = -1;
		if(show) IFace_Activate("|VrvShieldHud");
		else IFace_Deactivate("|VrvShieldHud");
	}
	if(!show)
		return;
	// The band: 0..10 lit, or 100 + 0..10 dim while a broken one recharges.
	// Looked up, never made (the ship is this machine's own); one not hit
	// yet is whole.
	Shield::State whole = { 1.0f, 1.0f, 0 };
	const Shield::State *known = FindShieldReadOnly(m_Shields, me);
	const Shield::State &own = known ? *known : whole;
	const int TPS = (m_LastTPS > 0) ? m_LastTPS : 10;
	const int lit = (own.points > 0.0f) ? (int)(Shield::Share(own) * (float)kSHIELD_SEGMENTS + 0.999f) :
		100 + (int)(Shield::Recharged(own, ShieldRules().recharge * TPS) * (float)kSHIELD_SEGMENTS);
	if(lit != m_ShieldLit)
	{
		for(int i = 1; i <= kSHIELD_SEGMENTS; ++i)
		{
			char name[48];
			sprintf_s(name, "|VrvShieldHud.Seg%d", i);
			if((lit < 100) && (i <= lit)) IFace_Activate(name);
			else IFace_Deactivate(name);
			sprintf_s(name, "|VrvShieldHud.Dim%d", i);
			if((lit >= 100) && (i <= lit - 100)) IFace_Activate(name);
			else IFace_Deactivate(name);
		}
		m_ShieldLit = lit;
	}
}

// T-1016 (SRC-889): Cumulative "Untouchable" mobility buff for every mobile
// unit (combat and service). Accumulates only during actual movement without
// damage (0 -> +25% over 5 minutes), scales movement/agility physics and
// reduces effective craft weight, and resets to 0 for 30 s on any hit.
void UnitOrders::UntouchableStep(int TPS)
{
	const bool worldZero = (GetCurWorld() == 0);
	if(worldZero)
	{
		const double dt = 1.0 / ((TPS > 0) ? TPS : 10);
		const HMODULE mod = GetModuleHandleW(nullptr);
		size_t count = 0;
		GetAllGameObjectHandles(count, nullptr);
		if((count > 0) && (count <= (1u << 20)))
		{
			static std::vector<Handle> handles;
			handles.resize(count);
			size_t fetched = handles.size();
			if(GetAllGameObjectHandles(fetched, handles.data()) && (fetched <= handles.size()))
			{
				std::sort(handles.begin(), handles.begin() + fetched, [](Handle a, Handle b) {
					const unsigned sa = static_cast<unsigned>(a) & 0xfffffu, sb = static_cast<unsigned>(b) & 0xfffffu;
					return (sa != sb) ? (sa < sb) : (a < b);
				});
				auto &states = vrv::untouchable::States();
				for(size_t i = 0; i < fetched; ++i)
				{
					const Handle h = handles[i];
					if((h == 0) || !IsAround(h))
						continue;
					const bool craft = IsCraftButNotPerson(h);
					const bool person = !craft && IsPerson(h);
					if(!craft && !person)
						continue;
					const bool piloted = IsAlive2(h);
					if(person && !piloted)
						continue;
					if(craft && !piloted)
					{
						if(GetCurHealth(h) <= 0)
							continue;
						auto it = states.find(h);
						if(it != states.end())
							vrv::untouchable::PauseUnpiloted(it->second, dt);
						continue;
					}
					auto &st = states[h];
					vrv::untouchable::IndexHandle(h);
					if(st.kind == vrv::untouchable::UnitKind::None)
					{
						char cls[64] = "";
						GetObjInfo(h, Get_GOClass, cls);
						st.kind = vrv::untouchable::Classify(cls, craft, person);
						if(st.kind == vrv::untouchable::UnitKind::None)
						{
							vrv::untouchable::Forget(h);
							continue;
						}
					}
					const auto kind = st.kind;
					Vector pos(0, 0, 0);
					GetPosition(h, pos);
					vrv::untouchable::Step(st, pos.x, pos.y, pos.z, dt);
					const float bonus = vrv::untouchable::Bonus(st);
					const bool dep = craft && IsDeployed(h);
					const bool reentered = craft && !st.lastPiloted;
					st.lastPiloted = true;
					const bool dirty = (std::fabs(bonus - st.lastAppliedBonus) > 1e-5f) || (dep != st.lastDeployed) || reentered;
					if(kind == vrv::untouchable::UnitKind::Hover)
					{
						if(!st.hasHover || dirty)
						{
							if(float *fields = vrv::physics::HoverParametersFast(mod, h))
							{
								vrv::untouchable::ApplyHover(st, fields);
								st.lastAppliedBonus = bonus;
								st.lastDeployed = dep;
							}
						}
					}
					else if(kind == vrv::untouchable::UnitKind::Tracked)
					{
						if(!st.hasTracked || dirty)
						{
							if(float *fields = vrv::physics::TrackedParametersFast(mod, h))
							{
								vrv::untouchable::ApplyTracked(st, fields);
								st.lastAppliedBonus = bonus;
								st.lastDeployed = dep;
							}
						}
					}
					else
					{
						if(bonus > 0.0f)
						{
							Vector vel = GetVelocity(h);
							const float hspd = std::hypot(vel.x, vel.z);
							const float baseSpd = CraftSpeed(h);
							bool changed = false;
							if((hspd >= vrv::untouchable::kMIN_MOVE_SPEED) && (baseSpd > 0.0f))
							{
								const float cap = baseSpd * (1.0f + bonus);
								if(hspd < cap)
								{
									const float target = (std::min)(cap, hspd * (1.0f + bonus * 0.4f));
									const float ratio = target / hspd;
									vel.x *= ratio;
									vel.z *= ratio;
									changed = true;
								}
							}
							if(person && (vel.y < -1.0f))
							{
								vel.y += 12.5f * bonus * static_cast<float>(dt);
								changed = true;
							}
							if(changed)
								SetVelocity(h, vel);
						}
					}
				}
				auto &seq = vrv::untouchable::SeqHandles();
				for(auto it = states.begin(); it != states.end();)
				{
					const Handle eh = it->first;
					const bool keepCraft = IsAround(eh) && IsCraftButNotPerson(eh) && (GetCurHealth(eh) > 0);
					const bool keepPerson = IsAround(eh) && !IsCraftButNotPerson(eh) && IsPerson(eh) && IsAlive2(eh);
					if(!keepCraft && !keepPerson)
					{
						const auto seqIt = seq.find(eh & 0xfffff);
						if(seqIt != seq.end() && seqIt->second == eh) seq.erase(seqIt);
						it = states.erase(it);
					}
					else
						++it;
				}
			}
		}
	}
	if(worldZero || !IsNetworkOn())
		UntouchableHud();
}

void UnitOrders::UntouchableHud(void)
{
	const Handle me = LocalPlayerHandle();
	const bool craft = (me != 0) && IsCraftButNotPerson(me);
	const bool person = (me != 0) && !craft && IsPerson(me);
	char cls[64] = "";
	if(me != 0)
		GetObjInfo(me, Get_GOClass, cls);
	const bool eligible = vrv::untouchable::Classify(cls, craft, person) != vrv::untouchable::UnitKind::None;
	const bool show = m_HealVars && IFace_IsActive("StatusPanel") && eligible;
	if((show ? 1 : 0) != m_UntouchableHud)
	{
		m_UntouchableHud = show ? 1 : 0;
		m_UntouchableLit = -1;
		if(show) IFace_Activate("|VrvUntouchableHud");
		else IFace_Deactivate("|VrvUntouchableHud");
	}
	if(!show)
		return;
	vrv::untouchable::State own;
	vrv::untouchable::ReadState(me, own);
	int full = 0, charging = 0;
	vrv::untouchable::HudSegments(own, full, charging);
	const int key = full * 16 + charging;
	if(key != m_UntouchableLit)
	{
		for(int i = 1; i <= vrv::untouchable::kHUD_SEGMENTS; ++i)
		{
			char name[48];
			sprintf_s(name, "|VrvUntouchableHud.Seg%d", i);
			if(i <= full) IFace_Activate(name);
			else IFace_Deactivate(name);
			sprintf_s(name, "|VrvUntouchableHud.Dim%d", i);
			if(i == charging) IFace_Activate(name);
			else IFace_Deactivate(name);
		}
		m_UntouchableLit = key;
	}
}

// A friendly service pod (or bay) within the pocket charge bay range of a
// craft: the engine classes CpuTactics sends craft to (ServiceTrip::Serves).
// The whole scene is scanned, so a bay the engine added at load counts too;
// ObjectScan's warning applies, so callers ask this now and then, not every
// unit every turn.
static bool AtServiceBay(Handle Craft, int Team)
{
	size_t count = 0;
	GetAllGameObjectHandles(count, nullptr);
	if((count == 0) || (count > (1u << 20)))
		return false;
	std::vector<Handle> handles(count);
	size_t fetched = handles.size();
	if(!GetAllGameObjectHandles(fetched, handles.data()) || (fetched > handles.size()))
		return false;
	Vector at(0, 0, 0), pod(0, 0, 0);
	GetPosition(Craft, at);
	for(size_t i = 0; i < fetched; ++i)
	{
		const Handle h = handles[i];
		if(!h || (h == Craft) || !IsAround(h))
			continue;
		const int team = GetTeamNum(h);
		if((team > 0) && (team != Team) && !IsTeamAllied(Team, team))
			continue;
		char cls[64] = "";
		if(!GetObjInfo(h, Get_GOClass, cls))
			continue;
		bool ammo = false, repair = false;
		if(!vrv::servicetrip::Serves(cls, ammo, repair))
			continue;
		GetPosition(h, pod);
		if(DistanceXZ(at, pod) <= vrv::pocket::kBAY_RANGE)
			return true;
	}
	return false;
}

// The last hit on a craft, as the damage hook recorded it (0: never hit).
static double LastHitOf(Handle h)
{
	const auto &hits = vrv::combat::LastHits();
	const auto it = hits.find(h);
	return (it != hits.end()) ? it->second.at : 0.0;
}

static bool AutoPocketReady(Handle Craft, int HpPercent, int AmmoPercent)
{
	if(!vrv::pocket::NeedsAutoService(vrv::scrap::HealthOf(Craft), vrv::scrap::MaxHealthOf(Craft),
		vrv::scrap::AmmoOf(Craft), vrv::scrap::MaxAmmoOf(Craft), HpPercent, AmmoPercent))
		return false;
	const auto &charges = vrv::pocket::Charges();
	const auto entry = charges.find(Craft);
	return vrv::pocket::Ready(entry == charges.end() ? vrv::pocket::State{} : entry->second,
		GetTime(), LastHitOf(Craft));
}

// One pocket charge gives what a stock service pod gives (PocketService.h
// kSERVICE_HEAL): the pod's serviceUp on the hull and on the ammo pool,
// clamped to their maxima — not a whole hull (owner T-1013: "as if a real
// Service Pod was used"; the 100/100 fill was too generous).
static void ServicePodRestore(Handle h)
{
	const long health = vrv::scrap::HealthOf(h), maxHealth = vrv::scrap::MaxHealthOf(h);
	long newHealth = health + vrv::pocket::kSERVICE_HEAL;
	if((maxHealth > 0) && (newHealth > maxHealth))
		newHealth = maxHealth;
	if(newHealth > health)
		SetCurHealth(h, newHealth);
	const long ammo = vrv::scrap::AmmoOf(h), maxAmmo = vrv::scrap::MaxAmmoOf(h);
	if(maxAmmo <= 0)
		return;
	long newAmmo = ammo + vrv::pocket::kSERVICE_HEAL;
	if(newAmmo > maxAmmo)
		newAmmo = maxAmmo;
	if(newAmmo > ammo)
		SetCurAmmo(h, newAmmo);
}

// The pocket service charges (PocketService.h, T-911, owner SRC-794): every
// craft's cooldown runs once a turn; the player stocks up only at a friendly
// service bay with hull and ammo already whole, and Q spends a charge, which
// repairs and reloads the craft as a service pod does. Blocked while a hit is
// 15 s old at most, and 60 s between two uses (T-1013). The ground scrap
// bonus's own 30 s timer runs with them (ScrapRestore.h, T-916/T-1013).
void UnitOrders::ApplyPocketAction(Handle Craft, bool LocalAudio)
{
	if((Craft == 0) || !IsAround(Craft) || !IsAlive2(Craft) || !(IsCraftButNotPerson(Craft) || IsPerson(Craft)))
		return;
	auto &state = vrv::pocket::Of(Craft);
	const double now = GetTime();
	if(vrv::pocket::Use(state, now, LastHitOf(Craft)))
	{
		// T-1013: the pod's own 1500/1500, not a whole hull.
		ServicePodRestore(Craft);
		// T-912: the pod's own green-blue refresh, now from the pocket.
		vrv::servicefx::Emit(Craft);
		// T-914 (SRC-796): the service pod's own recording, as its
		// pickup plays it. 11025 Hz is the shipped wave's rate.
		if(LocalAudio)
			StartAudio2D2("vrv_servicepod_pickup.wav", 1.0f, 0.0f, 11025.0f, false, false, false, true);
		VrvLog("Pocket service: craft %d spends a charge, %d left", Craft, state.charges);
	}
	else if(state.charges <= 0)
	{
		// T-923 (SRC-805): an empty pocket's SCRAP indicator is the
		// ground scrap bonus, and the owner wants Q to absorb it on the
		// spot instead of waiting for the next ground scrap. The same
		// tenth of what is missing comes back, on the same 60 s timer.
		auto &scrap = vrv::scrap::Of(Craft);
		const long health = vrv::scrap::HealthOf(Craft), maxHealth = vrv::scrap::MaxHealthOf(Craft);
		const long ammo = vrv::scrap::AmmoOf(Craft), maxAmmo = vrv::scrap::MaxAmmoOf(Craft);
		const bool missing = vrv::scrap::NeedsRestore(health, maxHealth, ammo, maxAmmo);
		// T-933 (SRC-814): the owner's rule is to eat a scrap lying on
		// the ground, so the craft must have one within kABSORB_RANGE.
		// With none in reach Q does nothing at all: no bonus and no
		// cooldown is spent. The piece is found before Take, because a
		// refused take must not eat it either.
		const Handle loose = vrv::scrap::NearestLoose(Craft);
		if(!loose)
			VrvLog("Scrap bonus: craft %d has no loose scrap within %.0f m", Craft, (double)vrv::scrap::kABSORB_RANGE);
		else if(vrv::scrap::Take(scrap, now, LastHitOf(Craft), state.charges, missing))
		{
			// T-927 (SRC-808): the absorb spends the loose piece, so it
			// is taken off the map instead of lying there.
			vrv::scrap::ConsumeLoose(loose);
			const long newHealth = vrv::scrap::Restored(health, maxHealth);
			const long newAmmo = vrv::scrap::Restored(ammo, maxAmmo);
			if(newHealth > health)
				SetCurHealth(Craft, newHealth);
			if(newAmmo > ammo)
				SetCurAmmo(Craft, newAmmo);
			vrv::servicefx::Emit(Craft);
			if(LocalAudio)
				StartAudio2D2("vrv_servicepod_pickup.wav", 1.0f, 0.0f, 11025.0f, false, false, false, true);
			VrvLog("Scrap bonus: craft %d absorbs the scrap %d, hull %ld->%ld ammo %ld->%ld", Craft, loose, health, newHealth, ammo, newAmmo);
		}
	}
}

void UnitOrders::ApplyPocketNetAction(int Team)
{
	if((GetCurWorld() != 0) || (Team <= 0) || (Team >= MAX_TEAMS))
		return;
	const Handle craft = GetPlayerHandle(Team);
	ApplyPocketAction(craft, Team == GetLocalPlayerTeamNumber());
}

void UnitOrders::ApplyAutoPocketNetAction(int Team, int Sequence, int HpPercent, int AmmoPercent)
{
	if((GetCurWorld() != 0) || (Team <= 0) || (Team >= MAX_TEAMS) || (Sequence <= 0) || (Sequence > 0xfffff) ||
		!VrvPreferences::Valid(VrvPreferences::POCKET_AUTO_HP, HpPercent) ||
		!VrvPreferences::Valid(VrvPreferences::POCKET_AUTO_AMMO, AmmoPercent))
		return;
	const Handle craft = GetPlayerHandle(Team);
	if(((static_cast<unsigned>(craft) & 0xfffffu) == static_cast<unsigned>(Sequence)) && IsAround(craft) &&
		IsAlive2(craft) && (IsCraftButNotPerson(craft) || IsPerson(craft)) && AutoPocketReady(craft, HpPercent, AmmoPercent))
		ApplyPocketAction(craft, Team == GetLocalPlayerTeamNumber());
}

void UnitOrders::PocketServicePods(int TPS)
{
	if(GetCurWorld() != 0)
		return;
	const int tps = (TPS > 0) ? TPS : 10;
	const double dt = 1.0 / tps;
	for(auto &entry : vrv::pocket::Charges())
		vrv::pocket::Tick(entry.second, dt);
	vrv::scrap::Turn(dt);
	const auto refillCraft = [&](Handle h) {
		if((h == 0) || !IsAround(h) || !IsAlive2(h) || !(IsCraftButNotPerson(h) || IsPerson(h)))
			return;
		auto &state = vrv::pocket::Of(h);
		const bool hullFull = GetCurHealth(h) >= GetMaxHealth(h);
		const bool ammoFull = (GetMaxAmmo(h) <= 0.0f) || (GetAmmo(h) >= 1.0f);
		// The bay scan is heavy; a stock check once a second is enough.
		if((state.charges < vrv::pocket::kMAX_CHARGES) && hullFull && ammoFull && ((m_TurnCounter % tps) == 0) &&
			AtServiceBay(h, GetTeamNum(h)) && vrv::pocket::Refill(state, true, hullFull, ammoFull))
			VrvLog("Pocket service: craft %d stocks two charges at a service bay", h);
	};
	const Handle me = LocalPlayerHandle();
	const bool craft = (me != 0) && IsAround(me) && IsAlive2(me) && (IsCraftButNotPerson(me) || IsPerson(me));
	const bool network = IsNetworkOn();
	if(network)
	{
		for(int team = 1; team < MAX_TEAMS; ++team)
			if(IsHumanTeam(team)) refillCraft(GetPlayerHandle(team));
	}
	else if(craft)
	{
		refillCraft(me);
	}
	// T-1030 (SRC-903): AI craft on a repair/rearm trip back to base or a pod
	// (Defend, Hunt, Scavenger autonomy, or native CMD_GET_REPAIR/CMD_GET_RELOAD)
	// activate Portable Service Pod along the entire trip while charges > 0,
	// skipping immediately if 0 charges remain. Runs once per second in world 0
	// in shared object-sequence order for MPI lockstep determinism.
	if((m_TurnCounter % tps) == 0)
	{
		size_t nAll = 0;
		GetAllGameObjectHandles(nAll, NULL);
		if(nAll > 0)
		{
			std::vector<Handle> all(nAll);
			GetAllGameObjectHandles(nAll, all.data());
			std::sort(all.begin(), all.begin() + nAll, [](Handle a, Handle b) {
				const unsigned sa = static_cast<unsigned>(a) & 0xfffffu, sb = static_cast<unsigned>(b) & 0xfffffu;
				return (sa != sb) ? (sa < sb) : (a < b);
			});
			const double now = GetTime();
			for(size_t i = 0; i < nAll; ++i)
			{
				const Handle h = all[i];
				if((h == 0) || !IsAround(h) || !IsAlive2(h) || IsPlayer(h) || !IsCraftButNotPerson(h))
					continue;
				const int team = GetTeamNum(h);
				if((team <= 0) || (team >= MAX_TEAMS))
					continue;
				const bool humanTeam = IsHumanTeam(team);
				if(humanTeam)
				{
					const auto it = vrv::pocket::Charges().find(h);
					if((it != vrv::pocket::Charges().end()) && (it->second.charges < vrv::pocket::kMAX_CHARGES))
						refillCraft(h);
				}
				if(!vrv::pocket::HasCharges(h))
					continue;
				const float maxAmmo = GetMaxAmmo(h), ammo = (maxAmmo > 0.0f) ? GetAmmo(h) : 1.0f;
				if(!vrv::pocket::NeedsTripService(GetHealth(h), ammo, maxAmmo))
					continue;
				const int cmd = GetCurrentCommand(h);
				const bool nativeTrip = (cmd == CMD_GET_REPAIR) || (cmd == CMD_GET_RELOAD);
				bool managedTrip = false;
				if(humanTeam)
				{
					managedTrip = m_Defense.OnRepairTrip(h) || m_Hunt.OnRepairTrip(h);
					for(int f = 0; !managedTrip && (f < m_NumFighters); ++f)
						if((m_Fighter[f] == h) && (m_HuntRepairSpot[f] != 0))
							managedTrip = true;
					for(int s = 0; !managedTrip && (s < m_NumScavs); ++s)
						if((m_Scav[s] == h) && (m_Tail.scavAuto[s] == SCAV_REPAIR))
							managedTrip = true;
				}
				bool turretInPlace = false;
				if(!nativeTrip && !managedTrip)
				{
					char cls[64] = "";
					if(GetObjInfo(h, Get_GOClass, cls) && IsClass(cls, "CLASS_TURRETTANK"))
					{
						const float baseRatio = humanTeam ? m_Defense.RepairRatio() : 0.0f;
						const float teamRatio = (baseRatio > 0.0f) ? vrv::orders::TeamPercent(team, 1, baseRatio) : 0.0f;
						// Spend a pocket charge in place whenever below team repair ratio
						// (at least 45% so critical turrets hold ground instead of retreating)
						// or dry on ammo; hit-block / 60 s cooldown keeps the turret waiting in place.
						const float hpTrigger = (teamRatio > 0.45f) ? teamRatio : 0.45f;
						const bool needHp = GetHealth(h) < hpTrigger;
						const bool needAmmo = (maxAmmo > 0.0f) && (ammo <= 0.02f);
						if(needHp || needAmmo)
							turretInPlace = true;
					}
				}
				if(!nativeTrip && !managedTrip && !turretInPlace)
					continue;
				auto &state = vrv::pocket::Of(h);
				if(!vrv::pocket::Use(state, now, LastHitOf(h)))
					continue;
				ServicePodRestore(h);
				vrv::servicefx::Emit(h);
				VrvLog("Pocket service: AI %s %d (team %d) uses a charge %s (%d left)",
					turretInPlace ? "turret" : "craft", h, team,
					turretInPlace ? "in place" : "on its repair trip", state.charges);
				if(nativeTrip && !managedTrip)
				{
					const float afterAmmo = (maxAmmo > 0.0f) ? GetAmmo(h) : 1.0f;
					if(!vrv::pocket::NeedsTripService(GetHealth(h), afterAmmo, maxAmmo))
						Stop(h, 0);
				}
			}
		}
	}
	// The player's own key (CapsLock by default; 0 none): a fresh press,
	// in the game's own window, while no text box has it. In 2+ player MPI
	// the press travels over vrv::orders::stream (packet {7}) so every peer
	// executes ApplyPocketNetAction on the same lockstep world-0 turn (T-1025).
	if(craft)
	{
		const int key = MenuValue(VrvPreferences::options[VrvPreferences::POCKET_KEY].name, 0, 255);
		const bool down = (JetKeyState(key) & 0x8000) != 0;
		const bool fresh = down && !m_PocketKeyDown;
		m_PocketKeyDown = down;
		if(fresh && GameWindowForeground() && CanUseTacticalInput() && !IFace_GetInteger("options.entered") &&
			!vrv::satrts::IsSatelliteActive() && !IFace_IsActive("EditMenu") &&
			!IFace_IsActive("StatsPanel.GameChatEdit") && !IFace_IsActive("GameChatEdit") && !IFace_IsActive("ChatEdit"))
		{
			if(network)
			{
				if(vrv::orders::engineStream.Active())
					vrv::orders::stream.Queue({7});
				else if(ImServer() && (CountPlayers() == 1))
					ApplyPocketAction(me, true);
			}
			else
			{
				ApplyPocketAction(me, true);
			}
		}
		else if(m_HealVars && (IFace_GetInteger(VrvPreferences::options[VrvPreferences::POCKET_AUTO].name) == 1))
		{
			const int hp = MenuValue(VrvPreferences::options[VrvPreferences::POCKET_AUTO_HP].name, 0, 100);
			const int ammo = MenuValue(VrvPreferences::options[VrvPreferences::POCKET_AUTO_AMMO].name, 0, 100);
			if(AutoPocketReady(me, hp, ammo))
			{
				if(!network || (!vrv::orders::engineStream.Active() && ImServer() && (CountPlayers() == 1)))
					ApplyPocketAction(me, true);
				else if(vrv::orders::engineStream.Active() && CanUseTacticalInput() && ((m_TurnCounter % tps) == 0))
				{
					// Recheck the same craft and both thresholds when the native stream delivers it.
					const int sequence = static_cast<int>(static_cast<unsigned>(me) & 0xfffffu);
					if(sequence) vrv::orders::stream.Queue({7, sequence, hp, ammo});
				}
			}
		}
	}
	PocketHud();
}

// The shell's own pages (the pause menu's Options screen and the game's main
// menu) leave StatusPanel active, so the pocket discs were drawn over the
// page (owner screenshot, 17.11.26). The Jet, Shield and Target HUDs hide on
// the Esc menu already; the shell needs its page roots tested too.
static bool ShellPageOpen(void)
{
	static const char *const roots[] = { "VrvShellPlay", "VrvShellOrders", "VrvShellHeal", "VrvShellScreen", "VrvShellJet", "VrvShellKeys" };
	for(const char *root : roots)
		if(IFace_IsActive(root))
			return true;
	for(int page = 1; page < vrv::hudtune::kPAGES; ++page)
	{
		char name[32];
		sprintf_s(name, "VrvShellPrefs%d", page);
		if(IFace_IsActive(name))
			return true;
	}
	return false;
}

// The Portable Service Pod row (T-1013, owner's mock; vrv_pocket_hud.cfg,
// GaugeHud.h PspHudFiles): the weapon panel's bottom row, a weapon-style
// band with the pod icon and the two charges as cells — light blue while
// carried, grey while spent. With both spent the cells go, the icon turns to
// the scrap icon and the row reads "use scrap" (the ground scrap bonus,
// ScrapRestore.h). The row keeps the weapon rows' standard colours while a
// use is possible and greys out while one is not; the fill runs across the
// cells like a building row: cyan for the 60 s use cooldown, orange for the
// 15 s hit block, whitish for the scrap's 30 s cooldown or hit block. Only
// while the game shows its own gauge and no menu covers it.
void UnitOrders::PocketHud(void)
{
	const Handle me = LocalPlayerHandle();
	const bool menu = (IFace_GetInteger("options.entered") != 0) || IFace_IsActive("EscapePlay") ||
		IFace_IsActive("NoPauseGame") || ShellPageOpen();
	const bool show = m_HealVars && !menu && IFace_IsActive("StatusPanel") && (me != 0) && (IsCraftButNotPerson(me) || IsPerson(me));
	if((show ? 1 : 0) != m_PocketHud)
	{
		m_PocketHud = show ? 1 : 0;
		m_PspCharges = m_PspMode = m_PspFill = -1;
		if(show) IFace_Activate("|VrvPocketHud");
		else IFace_Deactivate("|VrvPocketHud");
	}
	if(!show)
		return;
	// Strictly read-only: never insert a handle into lockstep Charges()/States()
	// from local HUD polling (would desync SaveTail/TransferPocket in MPI).
	const vrv::pocket::State defaultPocket{};
	const auto pocketIt = vrv::pocket::Charges().find(me);
	const auto &state = (pocketIt != vrv::pocket::Charges().end()) ? pocketIt->second : defaultPocket;
	const double now = GetTime();
	const double lastHit = LastHitOf(me);
	const int charges = state.charges;
	// 0 a use is possible, 1 the 60 s use cooldown (cyan), 2 a hit block on
	// a charge (orange), 3 the scrap bonus is possible, 4 the scrap is
	// blocked (whitish).
	int mode = 0, fill = 0;
	if(charges > 0)
	{
		const double useLeft = (state.cooldown > 0.0) ? state.cooldown : 0.0;
		double hitLeft = 0.0;
		if((lastHit > 0.0) && (now >= lastHit))
			hitLeft = vrv::pocket::kHIT_BLOCK - (now - lastHit);
		if(hitLeft > useLeft)
		{
			mode = 2;
			fill = vrv::hud::PspFill(1.0 - hitLeft / vrv::pocket::kHIT_BLOCK);
		}
		else if(useLeft > 0.0)
		{
			mode = 1;
			fill = vrv::hud::PspFill(1.0 - useLeft / vrv::pocket::kUSE_COOLDOWN);
		}
	}
	else
	{
		const vrv::scrap::State defaultScrap{};
		const auto scrapIt = vrv::scrap::States().find(me);
		const auto &scrap = (scrapIt != vrv::scrap::States().end()) ? scrapIt->second : defaultScrap;
		const bool missing = vrv::scrap::MissingOf(me);
		if(vrv::scrap::Ready(scrap, now, lastHit, charges, missing)) mode = 3;
		else
		{
			mode = 4;
			fill = vrv::scrap::RingArcs(scrap, now, lastHit, vrv::hud::kPSP_FILL_SEGMENTS);
		}
	}
	if((charges != m_PspCharges) || (mode != m_PspMode) || (fill != m_PspFill))
	{
		m_PspCharges = charges;
		m_PspMode = mode;
		m_PspFill = fill;
		const auto toggle = [](const char *name, bool on) {
			if(on) IFace_Activate(name);
			else IFace_Deactivate(name);
		};
		const bool available = (mode == 0) || (mode == 3);
		toggle("|VrvPocketHud.Bg", available);
		toggle("|VrvPocketHud.BgDim", !available);
		toggle("|VrvPocketHud.IconPod", charges > 0);
		toggle("|VrvPocketHud.IconScrap", charges <= 0);
		const int spent = vrv::pocket::kMAX_CHARGES - charges;
		for(int i = 1; i <= vrv::pocket::kMAX_CHARGES; ++i)
		{
			const bool carried = (charges > 0) && (i > spent);
			char name[48];
			sprintf_s(name, "|VrvPocketHud.Full%d", i);
			toggle(name, available && carried);
			sprintf_s(name, "|VrvPocketHud.Wait%d", i);
			toggle(name, !available && carried);
			sprintf_s(name, "|VrvPocketHud.Dim%d", i);
			toggle(name, (charges > 0) && !carried);
		}
		toggle("|VrvPocketHud.UseScrap", charges <= 0);
		for(int k = 1; k <= vrv::hud::kPSP_FILL_SEGMENTS; ++k)
		{
			char name[48];
			sprintf_s(name, "|VrvPocketHud.FillCyan%d", k);
			toggle(name, (mode == 1) && (k <= fill));
			sprintf_s(name, "|VrvPocketHud.FillOrange%d", k);
			toggle(name, (mode == 2) && (k <= fill));
			sprintf_s(name, "|VrvPocketHud.FillWhite%d", k);
			toggle(name, (mode == 4) && (k <= fill));
		}
	}
}

// The player's pocket charges in a save (T-914, SRC-796; HNTW, kTAIL_TAG32):
// the count, then each craft's handle, carried charges and the cooldown left
// in milliseconds. The handles are the save's; LoadTail keeps the pool as it
// read it in vrv::pocket::Pending() and PostLoadTail converts it once the
// engine knows the new handles.
bool UnitOrders::TransferPocket(bool Loading)
{
	if(Loading)
	{
		m_PocketTailLoaded = false;
		vrv::pocket::Pending().clear();
		int count = 0;
		if(!Read(&count, 1) || (count < 0) || (count > vrv::pocket::kMAX_SAVED))
			return false;
		for(int i = 0; i < count; ++i)
		{
			vrv::pocket::SavedCharge record;
			if(!Read(&record.handle, 1) || !Read(&record.charges, 1) || !Read(&record.cooldown, 1))
				return false;
			// Nothing outside the rules reaches the pool, so a corrupt block
			// cannot hand a craft more charges or a longer cooldown.
			if(!record.handle || (record.charges < 0) || (record.charges > vrv::pocket::kMAX_CHARGES) ||
				(record.cooldown < 0) || (record.cooldown > 3600000))
				return false;
			vrv::pocket::Pending().push_back(record);
		}
		m_PocketTailLoaded = true;
		return true;
	}
	int count = 0;
	for(const auto &entry : vrv::pocket::Charges())
		if(entry.first)
			++count;
	if(count > vrv::pocket::kMAX_SAVED)
		return false;
	if(!Write(&count, 1))
		return false;
	for(const auto &entry : vrv::pocket::Charges())
	{
		if(!entry.first)
			continue;
		int handle = entry.first, charges = entry.second.charges;
		int cooldown = (int)(entry.second.cooldown * 1000.0 + 0.5);
		if((charges < 0) || (charges > vrv::pocket::kMAX_CHARGES) || (cooldown < 0) || (cooldown > 3600000))
			return false;
		if(!Write(&handle, 1) || !Write(&charges, 1) || !Write(&cooldown, 1))
			return false;
	}
	return true;
}

// The saved pool takes the engine's current handles. A craft the save named
// and this session does not rebuild starts whole on first use; nothing else
// keeps a stale handle.
void UnitOrders::ConvertPocket(void)
{
	if(!m_PocketTailLoaded)
		return;
	m_PocketTailLoaded = false;
	vrv::pocket::Charges().clear();
	for(const auto &record : vrv::pocket::Pending())
	{
		int handle = record.handle;
		ConvertHandles(&handle, 1);
		if(!handle)
			continue;
		vrv::pocket::State &state = vrv::pocket::Of(handle);
		state.charges = record.charges;
		state.cooldown = record.cooldown / 1000.0;
	}
	vrv::pocket::Pending().clear();
}

// Preserve the exact timers and physics baseline. Rounding timers or
// reconstructing a baseline from boosted floats can change the next tick.
bool UnitOrders::TransferUntouchable(bool Loading, bool Legacy)
{
	using namespace vrv::untouchable;
	const auto transfer = [Loading](auto *data, int count) {
		return Loading ? Read(data, count) : Write(data, count);
	};
	const auto exact = [&](SavedState &record) {
		auto &state = record.state;
		int meta[3] = {record.handle, static_cast<int>(state.kind),
			(state.hasPos ? 1 : 0) | (state.hasHover ? 2 : 0) |
			(state.hasTracked ? 4 : 0) | (state.lastDeployed ? 8 : 0)};
		double timers[2] = {state.moveSeconds, state.lockout};
		float values[5] = {state.x, state.y, state.z, state.lastAppliedBonus, state.loadedAppliedBonus};
		if(!transfer(meta, 3) || !transfer(static_cast<void *>(timers), sizeof(timers)) || !transfer(values, 5))
			return false;
		if(!meta[0] || meta[1] < 0 || meta[1] > static_cast<int>(UnitKind::Other) ||
			meta[2] < 0 || meta[2] > 15 ||
			!std::isfinite(timers[0]) || timers[0] < 0.0 || timers[0] > kRAMP_SECONDS ||
			!std::isfinite(timers[1]) || timers[1] < 0.0 || timers[1] > kHIT_LOCKOUT ||
			!std::isfinite(values[0]) || !std::isfinite(values[1]) || !std::isfinite(values[2]) ||
			!(values[3] == -1.0f || (values[3] >= 0.0f && values[3] <= kMAX_BONUS)) ||
			!(values[4] >= 0.0f && values[4] <= kMAX_BONUS))
			return false;
		record.handle = meta[0];
		state.kind = static_cast<UnitKind>(meta[1]);
		state.hasPos = (meta[2] & 1) != 0;
		state.hasHover = (meta[2] & 2) != 0;
		state.hasTracked = (meta[2] & 4) != 0;
		state.lastDeployed = (meta[2] & 8) != 0;
		state.moveSeconds = timers[0];
		state.lockout = timers[1];
		state.x = values[0]; state.y = values[1]; state.z = values[2];
		state.lastAppliedBonus = values[3];
		state.loadedAppliedBonus = values[4];
		if(state.hasHover && (!transfer(state.hoverBase, kHOVER_FIELDS) || !transfer(state.hoverLast, kHOVER_FIELDS)))
			return false;
		return !state.hasTracked ||
			(transfer(state.trackedBase, kTRACKED_FIELDS) && transfer(state.trackedLast, kTRACKED_FIELDS));
	};
	const auto legacy = [](SavedState &record) {
		int ints[5] = {};
		float pos[3] = {};
		if(!Read(ints, 5) || !Read(pos, 3) || !ints[0] || ints[1] < 0 || ints[1] > 300000 ||
			ints[2] < 0 || ints[2] > 30000 || (ints[3] != 0 && ints[3] != 1) ||
			ints[4] < 0 || ints[4] > 250000 ||
			!std::isfinite(pos[0]) || !std::isfinite(pos[1]) || !std::isfinite(pos[2]))
			return false;
		record.handle = ints[0];
		record.state.moveSeconds = ints[1] / 1000.0;
		record.state.lockout = ints[2] / 1000.0;
		record.state.hasPos = ints[3] != 0;
		record.state.loadedAppliedBonus = ints[4] / 1000000.0f;
		record.state.x = pos[0]; record.state.y = pos[1]; record.state.z = pos[2];
		return true;
	};
	if(Loading)
	{
		m_UntouchableTailLoaded = false;
		Pending().clear();
		int count = 0;
		if(!Read(&count, 1) || count < 0 || count > kMAX_SAVED)
			return false;
		std::vector<SavedState> pending(count);
		for(auto &entry : pending)
			if(!(Legacy ? legacy(entry) : exact(entry))) return false;
		Pending().swap(pending);
		m_UntouchableTailLoaded = true;
		return true;
	}
	std::vector<int> ordered;
	ordered.reserve(States().size());
	for(const auto &entry : States())
		if(entry.first) ordered.push_back(entry.first);
	std::sort(ordered.begin(), ordered.end(), [](int a, int b) {
		const unsigned sa = static_cast<unsigned>(a) & 0xfffffu, sb = static_cast<unsigned>(b) & 0xfffffu;
		return (sa != sb) ? (sa < sb) : (a < b);
	});
	int count = static_cast<int>(ordered.size());
	if(count > kMAX_SAVED || !Write(&count, 1))
		return false;
	for(int handle : ordered)
	{
		SavedState entry{handle, States().at(handle)};
		if(!exact(entry)) return false;
	}
	return true;
}

void UnitOrders::ConvertUntouchable(void)
{
	using namespace vrv::untouchable;
	if(!m_UntouchableTailLoaded)
		return;
	m_UntouchableTailLoaded = false;
	Reset();
	for(const auto &rec : Pending())
	{
		Handle h = rec.handle;
		ConvertHandles(&h, 1);
		if(!h)
			continue;
		States()[h] = rec.state;
		IndexHandle(h);
	}
	Pending().clear();
}


// mission's runtime projection made for this window): its hull over the
float UnitOrders::TargetShieldFraction(Handle target) const
{
	if(!ShieldRules().on || !vrv::hostpolicy::SessionEffective(vrv::hostpolicy::Shields) ||
		(!IsCraftButNotPerson(target) && !IsPerson(target))) return -1.0f;
	const auto known = m_Shields.find(target);
	return known != m_Shields.end() ? Shield::Share(known->second) : 1.0f;
}

// The target's bars along its camera view (TargetHud.h, the file the
// view (red for a foe, green for an ally), its shield under it (a craft's,
// while shields are on), lit from the left for what is left; hidden without
// a target with a hull. After the HUD layout panel moved the view its bars
// are another window (TargetHudRoot), lit afresh.
void UnitOrders::TargetHud(bool Hud)
{
	if(m_TargetFile < 0)
	{
		m_TargetFile = DoesFileExist(vrv::hud::kTARGET_HUD_CFG) ? 1 : 0;
		VrvLog("Target HUD: %s", m_TargetFile ? "bars along the target camera view" : "no file this mission");
	}
	static int s_Generation = 0;
	int generation = 0;
	char root[96] = "|";
	sprintf_s(root, "|%s", TargetHudRoot(&generation));
	if(generation != s_Generation)
	{
		s_Generation = generation;
		if(m_TargetHud == 1) m_TargetHud = -1;
	}
	const Handle target = GetUserTarget();
	const bool show = Hud && vrv::hostpolicy::SessionEffective(vrv::hostpolicy::TargetHud) && (m_TargetFile == 1) && (target != 0) && IsAround(target) && (GetMaxHealth(target) > 0);
	if((show ? 1 : 0) != m_TargetHud)
	{
		static int s_Logged = 0;
		if(show && (s_Logged++ < 3))
		{
			char cfg[64] = "";
			GetObjInfo(target, Get_CFG, cfg);
			VrvLog("Target HUD: shown for %s", cfg);
		}
		m_TargetHud = show ? 1 : 0;
		m_TargetHpLit = m_TargetAmmoLit = m_TargetLit = -100;
		if(show) IFace_Activate(root);
		else IFace_Deactivate(root);
	}
	if(!show)
		return;
	const int segments = vrv::hud::kTARGET_SEGMENTS;
	const float health = GetHealth(target);
	const int hp = (health <= 0.0f) ? 0 : ((health >= 1.0f) ? segments : (int)(health * (float)segments + 0.999f));
	// A foe's hull red on the view's edge; an ally's green a bar higher, and
	// its ammo blue on the edge (the owner's sketch).
	const bool ally = IsAlly(GetPlayerHandle(), target);
	const float ammo = (ally && (GetMaxAmmo(target) > 0)) ? GetAmmo(target) : 0.0f;
	const int lit = (ammo <= 0.0f) ? 0 : ((ammo >= 1.0f) ? segments : (int)(ammo * (float)segments + 0.999f));
	char name[128];
	if(hp + (ally ? 1000 : 0) != m_TargetHpLit)
	{
		for(int i = 1; i <= segments; ++i)
		{
			sprintf_s(name, "%s.Hp%d", root, i);
			if(!ally && (i <= hp)) IFace_Activate(name);
			else IFace_Deactivate(name);
			sprintf_s(name, "%s.Ally%d", root, i);
			if(ally && (i <= hp)) IFace_Activate(name);
			else IFace_Deactivate(name);
			sprintf_s(name, "%s.AllyBack%d", root, i);
			if(ally) IFace_Activate(name);
			else IFace_Deactivate(name);
		}
		m_TargetHpLit = hp + (ally ? 1000 : 0);
		m_TargetAmmoLit = -100;
	}
	if((ally ? lit : -1) != m_TargetAmmoLit)
	{
		for(int i = 1; i <= segments; ++i)
		{
			sprintf_s(name, "%s.Ammo%d", root, i);
			if(ally && (i <= lit)) IFace_Activate(name);
			else IFace_Deactivate(name);
		}
		m_TargetAmmoLit = ally ? lit : -1;
	}
	// Looked up, never made: the target is this machine's own, and a shield
	// made here (its capacity from the hull now) would be this machine's
	// alone. One not hit yet is whole.
	const float share = TargetShieldFraction(target);
	const int shield = share <= 0.0f ? -1 : (int)(share * (float)segments + 0.999f);
	if(shield != m_TargetLit)
	{
		for(int i = 1; i <= segments; ++i)
		{
			sprintf_s(name, "%s.ShBack%d", root, i);
			if(shield > 0) IFace_Activate(name);
			else IFace_Deactivate(name);
			sprintf_s(name, "%s.Sh%d", root, i);
			if(i <= shield) IFace_Activate(name);
			else IFace_Deactivate(name);
		}
		m_TargetLit = shield;
	}
}

void UnitOrders::PersistMenuPreferences(void)
{
	if(m_HealVars) VrvPreferences::PollHudSharp();
	if(m_MenuOptions && m_OptionsPrimed && m_HealVars && !IsNetworkOn())
	{
		VrvPreferences::Changed(m_PreferencesSeen, 0, VrvPreferences::ORDERS);
		VrvPreferences::Changed(m_PreferencesSeen,VrvPreferences::SECURE_NAV,VrvPreferences::COUNT);
		VrvPreferences::PollExperimental();
	}
}

void UnitOrders::FlushOptions(void)
{
	if(!m_MenuOptions || IsNetworkOn()) return;
	m_OptionsTurn = m_TurnCounter - 1;
	Options(1); // Save may be requested while simulation polling is paused.
	PersistMenuPreferences();
}


// Hunt that looks around (see UnitOrders.h), and Hunt refresh: a hunter of
// a human team that the game leaves idle hunts again, one it leaves
// standing on Hunt is hunted for by VRV (local games).
bool UnitOrders::UpdateBaseReturn(int f)
{
    const Handle h=m_Fighter[f];const int team=GetTeamNum(h);
    if(!IsHumanTeam(team) || IsPlayer(h) || IsTurretCraft(h) || m_Waypoints.HasActiveQueue(h) ||
        m_Defense.ReturningToBase(h) || m_HuntRepairSpot[f]) return false;
    const int command=GetCurrentCommand(h);const Handle who=GetCurrentWho(h);
    if(command!=CMD_GO && command!=CMD_DEFEND) return false;
    if(m_Defense.HasJob(h) && m_Defense.IsAutonomousOrder(h,command,who)) return false;
    const Handle nav=m_BaseNav[team],recycler=GetObjectByTeamSlot(team,DLL_TEAM_SLOT_RECYCLER),
        service=GetObjectByTeamSlot(team,DLL_TEAM_SLOT_SERVICE);
    bool home=false;
    for(Handle target:{nav,recycler,service}) if(target && IsAround(target)) {
        if(who==target) home=true;
        else if(command==CMD_GO && who==0 && target==nav) {
            Vector at;GetPosition(target,at);
            home=home || DistanceXZ(at,GetCurrentCommandWhere(h))<2.0f;
        }
    }
    if(!home || !m_Defense.StartBaseReturn(h)) return false;
    m_Hunt.Cancel(h);m_FighterInGoto[f]=m_FighterForced[f]=0;m_HuntTarget[f]=0;m_HuntFlankUntil[f]=0;
    VrvLog("Return Base: unit %d takes resupply and base defense assignment",h);
    return true;
}

bool UnitOrders::UpdateFighterResupply(int f, int TPS)
{
	const Handle h = m_Fighter[f];
	const int team = GetTeamNum(h);
	if(IsTurretCraft(h) || m_Defense.HasJob(h)) return false;
	const int command = GetCurrentCommand(h);

	// A critical fighter interrupts its tactical order for a service trip.
	// Retain the needs in the saved depot field alongside the route kind.
	enum { POD = 0, DEPOT = 1, HOME = 2, ROUTE = 3, HULL = 4, AMMO = 8 };
	const float health = GetHealth(h);
	const bool usesAmmo = GetMaxAmmo(h) > 0.0f;
	const float ammo = usesAmmo ? GetAmmo(h) : 1.0f;
	const int repairPercent = vrv::orders::TeamValue(team, 1, m_Tail.settings.RepairPercent);
	const bool repairOn = vrv::hostpolicy::SessionEffective(vrv::hostpolicy::AutoRepair);
	const bool needHealth = repairPercent > 0 && health <= repairPercent / 100.0f;
	const bool needAmmo = usesAmmo && ammo <= 0.08f;
	const Handle spot = m_HuntRepairSpot[f];
	if(!spot && (!repairOn || (!needHealth && !needAmmo) || m_TurnCounter < m_HuntRepairRetry[f]))
		return false;
	const bool queued = m_Waypoints.HasActiveQueue(h);
	const auto remember = [&] {
		m_FighterPrevCmd[f] = command;
		m_FighterPrevWho[f] = GetCurrentWho(h);
		const Vector where = GetCurrentCommandWhere(h);
		m_FighterPrevX[f] = where.x;
		m_FighterPrevZ[f] = where.z;
	};
	const auto restore = [&] {
		if(queued) return; // The waypoint planner sends the saved head again.
		if(m_Tail.huntOn[f]) {
			SetCommand(h, CMD_HUNT, kPLAYER_PRIORITY);
			return;
		}
		const int previous = m_FighterPrevCmd[f];
		const Handle target = m_FighterPrevWho[f];
		const bool liveTarget = target && IsAround(target) && IsAlive2(target);
		switch(previous) {
		case CMD_FOLLOW:
			if(liveTarget) Follow(h, target, kPLAYER_PRIORITY);
			else Stop(h, kPLAYER_PRIORITY);
			break;
		case CMD_ATTACK:
			if(liveTarget) Attack(h, target, kPLAYER_PRIORITY);
			else Stop(h, kPLAYER_PRIORITY);
			break;
		case CMD_DEFEND:
			if(liveTarget) Defend2(h, target, kPLAYER_PRIORITY);
			else Defend(h, kPLAYER_PRIORITY);
			break;
		case CMD_FORMATION:
			if(liveTarget) {
				const float x = m_FighterPrevX[f], z = m_FighterPrevZ[f];
				SetCommand(h, CMD_FORMATION, kPLAYER_PRIORITY, target, Vector(x, TerrainFindFloor(x, z), z));
			} else Stop(h, kPLAYER_PRIORITY);
			break;
		case CMD_HUNT:
			SetCommand(h, CMD_HUNT, kPLAYER_PRIORITY);
			break;
		case CMD_GO:
			if(liveTarget) Goto(h, target, kPLAYER_PRIORITY);
			else {
				const float x = m_FighterPrevX[f], z = m_FighterPrevZ[f];
				Goto(h, Vector(x, TerrainFindFloor(x,z), z), kPLAYER_PRIORITY);
			}
			break;
		default: Stop(h, kPLAYER_PRIORITY); break;
		}
	};
	const auto home = [&] {
		for(int slot : {DLL_TEAM_SLOT_RECYCLER, DLL_TEAM_SLOT_FACTORY}) {
			const Handle base = GetObjectByTeamSlot(team, slot);
			if(base && IsAround(base) && IsAlive2(base)) return base;
		}
		return Handle(0);
	};
	const auto findService = [&](int needs, Handle base, bool& depot) {
		Vector at;
		GetPosition(base ? base : h, at);
		Handle spot = m_Defense.RepairSpot(team, at, base ? 350.0f : 750.0f,
			depot, (needs & HULL) != 0, (needs & AMMO) != 0);
		if(!spot && !base)
			spot = m_Defense.RepairSpot(team, at, 1000000.0f,
				depot, (needs & HULL) != 0, (needs & AMMO) != 0);
		return spot;
	};

	const int previousNeeds = spot ? m_HuntRepairDepot[f] & (HULL | AMMO) : 0;
	int needs = previousNeeds;
	if(spot && !needs) {
		// Older saves carry the route only.
		if(repairPercent > 0 && health < kREPAIRED) needs |= HULL;
		if(usesAmmo && ammo < 0.85f) needs |= AMMO;
	}
	if(needHealth) needs |= HULL;
	if(needAmmo) needs |= AMMO;
	if(health >= kREPAIRED) needs &= ~HULL;
	if(!usesAmmo || ammo >= 0.85f) needs &= ~AMMO;
	if(spot) {
		const int route = m_HuntRepairDepot[f] & ROUTE;
		const int spotTeam = IsAround(spot) ? GetTeamNum(spot) : -1;
		const bool liveSpot = spotTeam == 0 || spotTeam == team || (spotTeam > 0 && IsTeamAllied(team,spotTeam));
		Vector at(0,0,0);
		if(liveSpot) GetPosition(spot, at);
		const bool onLeg = command == CMD_GO && liveSpot &&
			DistanceXZ(GetCurrentCommandWhere(h), at) <= (route == POD ? 2.0f : 55.0f);
		const bool servicing = (command == CMD_GET_REPAIR || command == CMD_GET_RELOAD) && GetCurrentWho(h) == spot;
		if(!onLeg && !servicing && command != CMD_NONE && command != CMD_STOP) {
			remember();
			if(command != CMD_HUNT) m_Tail.huntOn[f] = 0;
		}
		if(!repairOn || !needs) {
			m_HuntRepairSpot[f] = 0;
			m_HuntRepairDepot[f] = 0;
			m_HuntRepairRetry[f] = 0;
			restore();
			return true;
		}

		const bool reloadOnly = (needs & AMMO) != 0 && (needs & HULL) == 0;
		m_HuntRepairDepot[f] = route | needs;
		const bool timedOut = route != HOME && m_TurnCounter - m_HuntRepairStarted[f] > kREPAIR_MAX_SECONDS * TPS;
		if(!liveSpot || timedOut || (previousNeeds && previousNeeds != needs) ||
			(route == HOME && m_TurnCounter >= m_HuntRepairRetry[f])) {
			bool depot = false;
			const Handle base = home();
			const Handle next = findService(needs, base, depot);
			if(next && next != spot) {
				m_HuntRepairSpot[f] = next;
				m_HuntRepairDepot[f] = (depot ? DEPOT : POD) | needs;
				m_HuntRepairStarted[f] = m_TurnCounter;
				UnitDefense::SendForRepair(h, next, depot, reloadOnly);
				return true;
			}
			m_HuntRepairRetry[f] = m_TurnCounter + kREPAIR_AGAIN_SECONDS * TPS;
			if(base && base != spot && (next != spot || timedOut)) {
				m_HuntRepairSpot[f] = base;
				m_HuntRepairDepot[f] = HOME | needs;
				GetPosition(base, at);
				Goto(h, SafeGroundNear(at.x, at.z, 35.0f), kPLAYER_PRIORITY);
				return true;
			}
			if(!liveSpot) {
				m_HuntRepairSpot[f] = h; // No base left. Hold here and retry service.
				m_HuntRepairDepot[f] = HOME | needs;
				Stop(h, kPLAYER_PRIORITY);
				return true;
			}
			m_HuntRepairStarted[f] = m_TurnCounter;
		}
		if(route == HOME) {
			if(DistanceTo(h, spot) > 55.0f) {
				if(!onLeg) Goto(h, SafeGroundNear(at.x, at.z, 35.0f), kPLAYER_PRIORITY);
			} else if(!onLeg && command != CMD_NONE && command != CMD_STOP) {
				Stop(h, kPLAYER_PRIORITY);
			}
		} else if(!onLeg && !servicing) {
			UnitDefense::SendForRepair(h, spot, route == DEPOT, reloadOnly);
		} else if(onLeg && route == DEPOT && DistanceTo(h, spot) <= kREPAIR_AT_DEPOT) {
			UnitDefense::SendForRepair(h, spot, true, reloadOnly);
		}
		return true;
	}

	if(command != CMD_GET_REPAIR && (command != CMD_GET_RELOAD || needHealth)) {
		const Handle base = home();
		bool depot = false;
		const Handle service = findService(needs, base, depot);
		if(service || base) {
			const bool reloadOnly = (needs & AMMO) != 0 && (needs & HULL) == 0;
			if(m_FighterInGoto[f] == kGOTO_FIGHTING) {
				m_FighterPrevCmd[f] = CMD_GO;
				m_FighterPrevWho[f] = m_FighterGotoWho[f];
				m_FighterPrevX[f] = m_FighterWhereX[f];
				m_FighterPrevZ[f] = m_FighterWhereZ[f];
			} else {
				remember();
			}
			if(command == CMD_FOLLOW || command == CMD_FORMATION ||
				(command == CMD_ATTACK && GetCurrentWho(h) != m_HuntTarget[f]))
				m_Tail.huntOn[f] = 0;
			m_HuntRepairSpot[f] = service ? service : base;
			m_HuntRepairDepot[f] = needs | (service ? (depot ? DEPOT : POD) : HOME);
			m_HuntRepairStarted[f] = m_TurnCounter;
			m_HuntRepairRetry[f] = m_TurnCounter + kREPAIR_RETRY_SECONDS * TPS;
			m_HuntTarget[f] = m_FighterTarget[f] = 0;
			m_HuntFlankUntil[f] = 0;
			m_FighterInGoto[f] = m_FighterForced[f] = 0;
			if(service) UnitDefense::SendForRepair(h, service, depot, reloadOnly);
			else {
				Vector at;
				GetPosition(base, at);
				Goto(h, SafeGroundNear(at.x, at.z, 35.0f), kPLAYER_PRIORITY);
			}
			VrvLog("Critical resupply: unit %d (hp %.0f%%, ammo %.0f%%) leaves command %d",
				h, 100.0f * health, 100.0f * ammo, command);
			return true;
		}
		m_HuntRepairRetry[f] = m_TurnCounter + kREPAIR_RETRY_SECONDS * TPS;
	}

	return false;
}

void UnitOrders::UpdateHunter(int f, int TPS)
{
	const Handle h = m_Fighter[f];

	const int team = GetTeamNum(h);
	const int command = GetCurrentCommand(h);
	if(m_ReactiveGoto && IsHumanTeam(team) && !m_Defense.HasJob(h) && !IsTurretCraft(h))
	{
		// Lateral line-of-fire unblocking while attacking.
		if(m_HuntFlankUntil[f] != 0)
		{
			if(command != CMD_NONE && command != CMD_GO &&
				(command != CMD_ATTACK || GetCurrentWho(h) != m_HuntTarget[f]))
			{
				// A new explicit order supersedes the pending autonomous flank.
				m_HuntFlankUntil[f] = 0;
				m_HuntTarget[f] = 0;
				m_HuntDriven[f] = 0;
				m_Tail.huntOn[f] = 0;
				return;
			}
			if(m_TurnCounter < m_HuntFlankUntil[f])
				return;
			m_HuntFlankUntil[f] = 0;
			if((m_HuntTarget[f] != 0) && IsAround(m_HuntTarget[f]))
			{
				Attack(h, m_HuntTarget[f], kPLAYER_PRIORITY);
				return;
			}
		}
		else if(command == CMD_ATTACK && m_HuntDriven[f] && m_HuntTarget[f] == GetCurrentWho(h))
		{
			// Only a Hunt leg owned by VRV may replace Attack with a flank.
			// The shared terrain/spacing proxy can keep rejecting a gun tower's
			// lane; running it on a direct player Attack caused endless 2 s Go To
			// interruptions instead of letting the native attack process fight.
			const Handle who = GetCurrentWho(h);
			Vector flankPos;
			if((who != 0) && m_Defense.UnblockLineOfFire(h, who, flankPos))
			{
				if(m_HuntTarget[f] == 0)
					m_HuntTarget[f] = who;
				Goto(h, flankPos, kPLAYER_PRIORITY);
				m_HuntFlankUntil[f] = m_TurnCounter + 2 * TPS;
				return;
			}
		}
	}

	if(m_ReactiveGoto)
	{
		if(command != CMD_HUNT)
			m_HuntStillTurn[f] = -1;
		if(command == CMD_HUNT)
		{
			m_Tail.huntOn[f] = 1;
			m_Tail.huntIdleSince[f] = -1;
		}
		else if(command == CMD_NONE)
		{
			if(m_Tail.huntOn[f] && (m_HuntTarget[f] == 0) && IsHumanTeam(team) && !m_Defense.HasJob(h) && !IsTurretCraft(h))
			{
				if(m_Tail.huntIdleSince[f] < 0)
					m_Tail.huntIdleSince[f] = m_TurnCounter;
				else if((m_TurnCounter - m_Tail.huntIdleSince[f]) >= kHUNT_IDLE_SECONDS * TPS)
				{
					if(!m_HuntDriven[f] || !HuntNearest(f))
						SetCommand(h, CMD_HUNT, kPLAYER_PRIORITY);
					m_Tail.huntIdleSince[f] = -1;
					VrvLog("Hunt: team %d unit %d stood idle, hunts again", team, h);
					return;
				}
			}
		}
		else if(!((command == CMD_ATTACK) && (m_HuntTarget[f] != 0)) &&
			!((command == CMD_GO) && (m_HuntDriven[f] == 2) && (m_HuntTarget[f] != 0)) &&
			(command != CMD_GET_REPAIR) && (command != CMD_GET_RELOAD))
		{
			m_Tail.huntOn[f] = 0;
			m_Tail.huntIdleSince[f] = -1;
			m_HuntDriven[f] = 0;
		}
	}
	if(m_HuntTarget[f] != 0)
	{
		const Handle target = m_HuntTarget[f];
		// If SupportProcess / AssaultTankProcess ignored Attack(h, target, 0) on a
		// distant enemy and left command == CMD_HUNT, drive toward target via Goto!
		if((command == CMD_HUNT) && m_HuntDriven[f] && IsAround(target))
		{
			Vector tpos;
			GetPosition(target, tpos);
			Goto(h, SafeGroundNear(tpos.x, tpos.z, 25.0f), kPLAYER_PRIORITY);
			m_HuntDriven[f] = 2;
			return;
		}
		const bool approaching = (m_HuntDriven[f] == 2) && (command == CMD_GO);
		const bool onTarget = ((command == CMD_ATTACK) && (GetCurrentWho(h) == target)) || approaching;
		if(onTarget && IsAround(target))
		{
			if(m_HuntDriven[f])
			{
				if(HuntLookAround(f, target))
					return;
				if(approaching)
				{
					const float d = DistanceTo(h, target);
					if(d <= 175.0f)
					{
						Attack(h, target, kPLAYER_PRIORITY);
						m_HuntDriven[f] = 1;
					}
					else
					{
						Vector tpos;
						GetPosition(target, tpos);
						const Vector w = GetCurrentCommandWhere(h);
						if(DistanceXZ(tpos, w) > 45.0f)
							Goto(h, SafeGroundNear(tpos.x, tpos.z, 25.0f), kPLAYER_PRIORITY);
					}
				}
			}
			return;
		}
		m_HuntTarget[f] = 0;
		if(onTarget || (command == CMD_NONE) || (command == CMD_HUNT))
		{
			if(!m_HuntDriven[f] || !HuntNearest(f))
				SetCommand(h, CMD_HUNT, kPLAYER_PRIORITY);
			return;
		}
		// Any other command is the player's: it stands.
		m_HuntDriven[f] = 0;
	}
	if((command != CMD_HUNT) || m_Defense.HasJob(h) || IsTurretCraft(h))
		return;
	if(m_ReactiveGoto && IsHumanTeam(team) && HuntStands(f, TPS))
		return;
	HuntLookAround(f, GetTarget(h));
}

// An enemy within kHUNT_SCAN_RANGE that is not Current and clearly closer
// than it (or any, without Current) gets an Attack. True when it did.
bool UnitOrders::HuntLookAround(int f, Handle Current)
{
	const Handle h = m_Fighter[f];

	Vector huntPos(0, 0, 0);
	GetPosition(h, huntPos);
	const Handle enemy = PriorityEnemyNear(GetTeamNum(h), huntPos, kHUNT_SCAN_RANGE, h);
	if((enemy == 0) || (enemy == Current))
		return false;
	const float d = DistanceTo(h, enemy);
	if((Current != 0) && IsAround(Current) && (d >= kHUNT_SWITCH_SHARE * DistanceTo(h, Current)))
		return false;
	Attack(h, enemy, kPLAYER_PRIORITY);
	m_HuntTarget[f] = enemy;
	if(m_HuntDriven[f] == 2)
		m_HuntDriven[f] = 1;
	VrvLog("Hunt: team %d unit %d attacks %d on its way (%.0f m)", GetTeamNum(h), h, enemy, d);
	return true;
}

// A hunter on Hunt that has not moved for kHUNT_STALL_SECONDS (1s for heavy
// units whose AI process ignores Hunt) and shoots at nothing: VRV hunts for
// it from now on. True when it attacks or drives toward an enemy.
bool UnitOrders::HuntStands(int f, int TPS)
{
	const Handle h = m_Fighter[f];

	Vector pos;
	GetPosition(h, pos);
	const Handle target = GetTarget(h);
	// A target in rangeScan (e.g. 250 m) beyond weapon reach (e.g. mortar
	// 200 m) still holds GetTarget != 0; only count a close fight as active.
	const bool activeTarget = (target != 0) && IsAround(target) && (DistanceTo(h, target) <= 185.0f);
	if((m_HuntStillTurn[f] < 0) || activeTarget || (fabsf(pos.x - m_HuntStillX[f]) > kHUNT_STALL_MOVED) ||
		(fabsf(pos.z - m_HuntStillZ[f]) > kHUNT_STALL_MOVED))
	{
		m_HuntStillX[f] = pos.x;
		m_HuntStillZ[f] = pos.z;
		m_HuntStillTurn[f] = m_TurnCounter;
		return false;
	}
	char objClass[64] = "";
	GetObjInfo(h, Get_GOClass, objClass);
	const bool heavyClass = IsClass(objClass, "CLASS_ASSAULTTANK") || IsClass(objClass, "CLASS_WALKER") ||
		IsClass(objClass, "CLASS_ARTILLERY") || IsClass(objClass, "CLASS_ASSAULTHOVER");
	const int stallSec = heavyClass ? 1 : kHUNT_STALL_SECONDS;
	if((m_TurnCounter - m_HuntStillTurn[f]) < stallSec * TPS)
		return false;
	m_HuntStillTurn[f] = -1;
	if(!m_HuntDriven[f])
	{
		char odf[64] = "";
		GetObjInfo(h, Get_CFG, odf);
		VrvLog("Hunt: team %d unit %d (%s) stands on Hunt, VRV hunts for it", GetTeamNum(h), h, odf);
	}
	m_HuntDriven[f] = 1;
	return HuntNearest(f);
}

// VRV's hunt: an Attack on the nearest enemy on the map (or Goto approach
// when a heavy unit's AI process cannot perceive a distant target). False
// when there is none.
bool UnitOrders::HuntNearest(int f)
{
	const Handle h = m_Fighter[f];

	Vector pos;
	GetPosition(h, pos);
	const int team = GetTeamNum(h);
	Handle enemy = m_Defense.PriorityTarget(team, pos, 1.0e6f);
	if(enemy == 0)
		enemy = PriorityEnemyNear(team, pos, 1.0e6f, h);
	if(enemy == 0)
		return false;
	const float d = DistanceTo(h, enemy);
	m_HuntTarget[f] = enemy;
	char objClass[64] = "";
	GetObjInfo(h, Get_GOClass, objClass);
	const bool supportHeavy = IsClass(objClass, "CLASS_ASSAULTTANK") || IsClass(objClass, "CLASS_WALKER") ||
		IsClass(objClass, "CLASS_ARTILLERY");
	if(supportHeavy && (d > 175.0f))
	{
		Vector epos;
		GetPosition(enemy, epos);
		Goto(h, SafeGroundNear(epos.x, epos.z, 25.0f), kPLAYER_PRIORITY);
		m_HuntDriven[f] = 2;
		VrvLog("Hunt: team %d heavy unit %d approaches distant %d (%.0f m)", GetTeamNum(h), h, enemy, d);
		return true;
	}
	Attack(h, enemy, kPLAYER_PRIORITY);
	m_HuntDriven[f] = 1;
	VrvLog("Hunt: team %d unit %d hunts %d (%.0f m)", GetTeamNum(h), h, enemy, d);
	return true;
}


// --------------------------------------------------------------------------
// Load / save

bool UnitOrders::Save(bool missionSave)
{
	if(missionSave)
		return true;
	FlushOptions();
	m_Heal.Export(m_Truck, m_TruckTarget, m_TruckJob, m_TruckOrder, m_TruckNextLook, m_NumTrucks, MAX_TRUCKS);
	bool ret = true;
	ret = ret && Write(&f_first + 1, (int)(&f_last - &f_first - 1));
	ret = ret && Write(&h_first + 1, (int)(&h_last - &h_first - 1));
	ret = ret && Write(&i_first + 1, (int)(&i_last - &i_first - 1));
	return ret;
}

bool UnitOrders::Load(bool missionSave)
{
	// A full state replacement invalidates local menu/selection snapshots,
	// including on failed loads. Prediction-world initialization must not
	// clear the authoritative world's input, and custom UI may not exist yet.
	if(GetCurWorld()==0)
	{
		m_ConstructorScoutOffer=0;
		m_PickupOffer=0;
		m_RigMenuRig=0;
		m_RigMenuRefresh=0;
		m_RigMenuHeld=0;
		m_RepairOffer=0;
		m_RigMenuOpen=false;
		memset(m_DrivenWas,0,sizeof(m_DrivenWas));
		m_SeatHint=0;
		m_BayWarned=false;
		vrv::input::RigMenuArmed()=0;
		vrv::input::RigMenuKeys()=0;
		m_ConstructorScoutPending=0;
		m_ConstructorScoutMenuRig=0;
		m_ConstructorScoutMenuSlot=0;
		m_ConstructorScoutMenuAge=0;
		m_ConstructorScoutFallbackRig=0;
		m_ConstructorScoutFallbackDoneTurn=0;
		for(int t=0;t<MAX_TEAMS;++t) { m_AutoScavPendingSpawn[t]=0; m_LastAutoScavTurn[t]=-10000; }
		m_ConstructorScoutDeliveries.clear();
		m_IdleDefend.Clear();
		m_FpsShiftGroundKeyDown = false;
		ClearTacticalInput(false);
		UnitRadio::ObserveSelection({});
	}
	if(missionSave)
		return true;
	bool ret = true;
	ret = ret && Read(&f_first + 1, (int)(&f_last - &f_first - 1));
	ret = ret && Read(&h_first + 1, (int)(&h_last - &h_first - 1));
	ret = ret && Read(&i_first + 1, (int)(&i_last - &i_first - 1));
	return ret;
}

bool UnitOrders::PostLoad(bool missionSave)
{
	m_ConstructorScoutDeliveries.clear();
	m_ArcNoMorph.Reset();
	if(missionSave)
		return true;
	ConvertHandles(&h_first + 1, (int)(&h_last - &h_first - 1));
	// A save from before HNT4 has its Heal All trucks in the old arrays.
	if(!m_Heal.Loaded())
		m_Heal.Import(m_Truck, m_TruckTarget, m_TruckJob, m_NumTrucks);
	return true;
}

bool UnitOrders::SaveTail(bool missionSave)
{
	if(missionSave)
		return true;
	FlushOptions();
	if(m_ParallelScrap < 0)
		m_ParallelScrap = vrv::parallelscrap::Enabled() >= 0 ? vrv::parallelscrap::Enabled() : (!IsNetworkOn() && IFace_GetInteger("vrv.match.concurrentextractor") != 0 ? 1 : 0);
	int tag = kTAIL_TAG42;
	bool ret = Write(&tag, 1);
	ret = ret && Write(m_HuntTarget, MAX_FIGHTERS);
	ret = ret && Write(&m_Tail, (int)sizeof(m_Tail));
	ret = ret && m_Defense.SaveTail(missionSave);
	ret = ret && Write(&m_Build, (int)sizeof(m_Build));
	ret = ret && m_Heal.SaveTail(missionSave);
	ret = ret && TransferRuntime(false);
	ret = ret && Write(&m_AutoTarget, 1);
	ret = ret && Write(&m_SecureMode, 1);
	ret = ret && Write(&m_HuntMode, 1);
	ret = ret && m_Hunt.Save();
	ret = ret && Write(&m_DefendDeepness, 1);
	ret = ret && Write(&m_AutoRecyclerItem,1);
	ret = ret && Write(&m_AutoFactoryItem,1);
	ret = ret && Write(&m_AutoBuildNext,1);
	ret = ret && Write(&m_TurretDefendShare,1);
	ret = ret && Write(&m_AutoBaseNav,1);
	ret = ret && Write(m_BaseNav,MAX_TEAMS);
	ret = ret && Write(m_BaseNavKnown,MAX_TEAMS);
	ret = ret && Write(m_BaseNavPosition,3*MAX_TEAMS);
	ret = ret && Write(&m_NewTurrets,1);
	ret = ret && TransferJets(false, kJET_TRANSFER_INTS);
	ret = ret && TransferShields(false);
	for(int team = 0; team < MAX_TEAMS; ++team)
	{
		int mode = m_Defense.GetSecureMode(team);
		ret = ret && Write(&mode, 1);
	}
	ret = ret && m_Heal.TransferOrderTurns(false);
	ret = ret && Write(m_ImmediateBuild,2);
	ret = ret && TransferNetworkOrders(false);
	ret = ret && TransferScopedRules(false);
	ret = ret && TransferSecureNav(false);
	ret = ret && TransferScoutOrders(false);
	ret = ret && TransferWaypoints(false);
	ret = ret && Write(&m_CapFullTurn,1);
	ret = ret && TransferAiJets(false);
	ret = ret && TransferDoubleStats(false);
	ret = ret && TransferArmoryScouts(false);
	ret = ret && m_ServicePods.TransferState(false,[](int* data,int count){return Write(data,count);});
	ret = ret && TransferPocket(false);
	ret = ret && TransferMatchState(false);
	ret = ret && m_Heal.TransferTruckModes(false);
	ret = ret && TransferUntouchable(false);
	ret = ret && TransferExtendedRules(false);
	ret = ret && TransferAirRollRules(false);
	ret = ret && TransferDrivable(false);
	return ret;
}

bool UnitOrders::TransferAirRollRules(bool loading, bool legacy)
{
    auto rules = loading ? decltype(s_RollRules){} : s_RollRules;
    for(auto &values : rules)
    {
        const int count = static_cast<int>(legacy ? kLegacyAirRollCount : values.size());
        const bool ok = loading ? Read(values.data(), count) : Write(values.data(), count);
        if(legacy && loading) RestoreLegacyAirRollDefaults(values);
        if(!ok || (values != AirRollValues{} && !ValidAirRollValues(values))) return false;
    }
    if(loading)
    {
        s_RollRules = rules;
        s_OfferedRollTeam = 0;
        s_LevelRollShip = 0;
    }
    return true;
}

// HNTP extends HNTO without changing any previous field widths. Objective
// ownership is simulation state: after a join, only VRV-owned marks may clear.
bool UnitOrders::TransferScoutOrders(bool Loading)
{
	const auto transfer=[Loading](auto* data,int count) {return Loading?Read(data,count):Write(data,count);};
	for(int team=0;team<MAX_TEAMS;++team)
		if(!transfer(m_ScoutPainted[team],MAX_SCOUT_PAINTED) || !transfer(&m_ScoutPaintTurn[team],1)) return false;
	if(!transfer(m_ForcedGotoUntil,MAX_FIGHTERS) || !transfer(m_ForcedNavUntil,MAX_FIGHTERS)) return false;
	for(int f=0;f<MAX_FIGHTERS;++f) if(m_ForcedGotoUntil[f]<0 || m_ForcedNavUntil[f]<0) return false;
	return true;
}

template<class T>
static bool TransferOrderState(bool Loading, T *Data, int Count)
{
	return Loading ? Read(Data, Count) : Write(Data, Count);
}

// Keep the added block separate from all old save layouts. The same field
// list reads and writes it; UI observations and hardware input stay local.
bool UnitOrders::TransferRuntime(bool Loading)
{
	bool ret = true;
	ret = ret && TransferOrderState(Loading, m_FighterGotoWho, MAX_FIGHTERS);
	ret = ret && TransferOrderState(Loading, m_HuntStillX, MAX_FIGHTERS);
	ret = ret && TransferOrderState(Loading, m_HuntStillZ, MAX_FIGHTERS);
	ret = ret && TransferOrderState(Loading, m_HuntStillTurn, MAX_FIGHTERS);
	ret = ret && TransferOrderState(Loading, m_HuntDriven, MAX_FIGHTERS);
	ret = ret && TransferOrderState(Loading, m_HuntFlankUntil, MAX_FIGHTERS);
	ret = ret && TransferOrderState(Loading, m_HuntRepairSpot, MAX_FIGHTERS);
	ret = ret && TransferOrderState(Loading, m_HuntRepairDepot, MAX_FIGHTERS);
	ret = ret && TransferOrderState(Loading, m_HuntRepairStarted, MAX_FIGHTERS);
	ret = ret && TransferOrderState(Loading, m_HuntRepairRetry, MAX_FIGHTERS);
	ret = ret && TransferOrderState(Loading, m_FighterPrevCmd, MAX_FIGHTERS);
	ret = ret && TransferOrderState(Loading, m_FighterPrevWho, MAX_FIGHTERS);
	ret = ret && TransferOrderState(Loading, m_FighterPrevX, MAX_FIGHTERS);
	ret = ret && TransferOrderState(Loading, m_FighterPrevZ, MAX_FIGHTERS);
	ret = ret && TransferOrderState(Loading, m_RescueUnit, MAX_TEAMS);
	ret = ret && TransferOrderState(Loading, m_RescueWindowUntil, MAX_TEAMS);
	ret = ret && TransferOrderState(Loading, m_FighterTarget, MAX_FIGHTERS);
	ret = ret && TransferOrderState(Loading, m_FighterBreakX, MAX_FIGHTERS);
	ret = ret && TransferOrderState(Loading, m_FighterBreakZ, MAX_FIGHTERS);
	ret = ret && TransferOrderState(Loading, m_FighterBreakTurn, MAX_FIGHTERS);
	ret = ret && TransferOrderState(Loading, m_NewUnit, MAX_NEW_UNITS);
	ret = ret && TransferOrderState(Loading, m_NewUnitTurn, MAX_NEW_UNITS);
	ret = ret && TransferOrderState(Loading, m_NewUnitCmd, MAX_NEW_UNITS);
	ret = ret && TransferOrderState(Loading, &m_NumNewUnits, 1);
	ret = ret && TransferOrderState(Loading, &m_PodDoneTurn, 1);
	ret = ret && TransferOrderState(Loading, &m_PodCheck, 1);
	ret = ret && TransferOrderState(Loading, &m_LastTPS, 1);
	ret = ret && TransferOrderState(Loading, &m_TurretSecureShare, 1);
	if(Loading && ((m_NumNewUnits < 0) || (m_NumNewUnits > MAX_NEW_UNITS) || (m_LastTPS <= 0)))
		return false;
	if(Loading)
		m_Defense.SetTurretSecureShare(m_TurretSecureShare);
	return ret;
}

// The players' jets in a save and a network join: each team's burn and
// cooldown and the ship they belong to, so a joining player continues them
// as the others do. Ints a team: 5 in HNTF (burn left, cooldown left and
// total, armed, ship), 7 from HNTG on (then the burn's length and use; an
// HNTF burn under way counts as all of its length used).
bool UnitOrders::TransferJets(bool Loading, int Ints)
{
	if((Ints != 5) && (Ints != kJET_TRANSFER_INTS))
		return false;
	int data[MAX_TEAMS * kJET_TRANSFER_INTS];
	for(int t = 0; !Loading && (t < MAX_TEAMS); ++t)
	{
		UpdateNativeJetSave(t);
		const JetBoost::State &s = m_Jets[t];
		int *d = data + Ints * t;
		d[0] = s.burnLeft; d[1] = s.coolLeft; d[2] = s.coolTotal;
		d[3] = (s.armed ? 1 : 0) | ((m_JetCraft[t]<=-2) ? 2 : 0); d[4] = (int)m_JetShip[t];
		if(Ints > 5) { d[5] = s.burnTotal; d[6] = s.burnUsed; }
	}
	if(!TransferOrderState(Loading, data, MAX_TEAMS * Ints))
		return false;
	for(int t = 0; Loading && (t < MAX_TEAMS); ++t)
	{
		const int *d = data + Ints * t;
		const int total = (Ints > 5) ? d[5] : d[0], used = (Ints > 5) ? d[6] : 0;
		const int limit=(d[3]&2)?300000000:100000;
		if(d[3]<0 || d[3]>3 || (d[0] < 0) || (d[1] < 0) || (d[2] < 0) || (d[1] > d[2]) || (d[0] > limit) || (d[2] > limit) ||
			(total < d[0]) || (used < 0) || (used > total) || (total > limit))
			return false;
		JetBoost::State &s = m_Jets[t];
		s.burnLeft = d[0]; s.coolLeft = d[1]; s.coolTotal = d[2]; s.armed = (d[3]&1) != 0;
		s.burnTotal = total; s.burnUsed = used;
		m_JetShip[t] = (Handle)d[4];
		m_JetCraft[t] = (d[3]&2)?-3:-1;
	}
	return true;
}

// The craft's shields in a save and a network join (HNTH on): every craft
// whose shield has been hit, what it holds and its recharge, so a joining
// player's craft take hits as everyone else's do. Craft not in the list
// carry a whole shield.
bool UnitOrders::TransferShields(bool Loading)
{
	int count = (int)m_Shields.size();
	if(!TransferOrderState(Loading, &count, 1) || (count < 0) || (count > 100000))
		return false;
	std::vector<int> ints(2 * (size_t)count + 1);
	std::vector<float> floats(2 * (size_t)count + 1);
	size_t at = 0;
	for(auto it = m_Shields.begin(); !Loading && (it != m_Shields.end()); ++it, ++at)
	{
		ints[2 * at] = (int)it->first; ints[2 * at + 1] = it->second.rechargeLeft;
		floats[2 * at] = it->second.capacity; floats[2 * at + 1] = it->second.points;
	}
	if(count && (!TransferOrderState(Loading, ints.data(), 2 * count) || !TransferOrderState(Loading, floats.data(), 2 * count)))
		return false;
	if(!Loading)
		return true;
	m_Shields.clear();
	for(int i = 0; i < count; ++i)
	{
		const float capacity = floats[2 * i], points = floats[2 * i + 1];
		if(!std::isfinite(capacity) || !std::isfinite(points) || (capacity < 0.0f) || (points < 0.0f) || (points > capacity) || (ints[2 * i + 1] < 0))
			return false;
		Shield::State s;
		s.capacity = capacity; s.points = points; s.rechargeLeft = ints[2 * i + 1];
		m_Shields[(Handle)ints[2 * i]] = s;
	}
	return true;
}

// "HNT1" (VRV 0.0.1 test builds after the release): the hunt fights only;
// "HNT2": also m_Tail and the Defend jobs; "HNT3": then m_Build; "HNT4":
// then Heal All.
bool UnitOrders::LoadTail(bool missionSave)
{
	m_AiJetSave.clear();
	memset(m_ScoutPainted,0,sizeof(m_ScoutPainted));
	for(int team=0;team<MAX_TEAMS;++team) m_ScoutPaintTurn[team]=-1000;
	memset(m_ForcedGotoUntil,0,sizeof(m_ForcedGotoUntil));
	memset(m_ForcedNavUntil,0,sizeof(m_ForcedNavUntil));
	m_AutoBaseNav = 1;
	memset(m_BaseNav, 0, sizeof(m_BaseNav));
	memset(m_BaseNavKnown, 0, sizeof(m_BaseNavKnown));
	memset(m_BaseNavPosition, 0, sizeof(m_BaseNavPosition));
	m_NewTurrets = NEW_TURRET_SECURE;
	m_TurretDefendShare = kTURRET_DEFEND_SHARE_DEFAULT;
	m_Defense.SetTurretDefendShare(m_TurretDefendShare);
	m_AutoRecyclerItem=1; m_AutoFactoryItem=3; m_AutoBuildNext=AUTOBUILD_FACTORY; m_ImmediateBuild[0]=m_ImmediateBuild[1]=0;
	m_CapFullTurn=-1; m_BuildDelay=0; m_MinScavengers=vrv::autobuild::kOPENING_DEFAULT_SCAVENGERS; m_MinScavengersLoaded=false; m_ParallelScrap=-1;
	for(int t = 0; t < MAX_TEAMS; ++t) m_NetworkCapFullTurn[t] = -1;
	m_ExtendedParityLoaded = false;
	m_NativeFollowSequence=m_NativeFollowFrames=0;
	for(int t = 0; t < MAX_TEAMS; ++t) { m_JetShip[t] = 0; m_JetCraft[t] = -1; m_JetBurnTurns[t] = 0; JetBoost::Reset(m_Jets[t]); }
	m_Shields.clear();
	m_Hunt.Init();
	m_Waypoints.Reset();
	m_ArcNoMorph.Reset();
	if(GetCurWorld()==0) vrv::satrts::Groups().Reset();
	m_HuntMode = HuntTactics::ADAPTIVE;
	m_DefendDeepness = 40; // saves from before the Deepness field (HNT9) keep 40
	m_AutoTarget = 0;
	m_AutoTargetPlayer = m_AutoTargetLast = m_AutoTargetBanned = 0;
	m_AutoTargetScanTurn = m_AutoTargetTurn = m_AutoTargetBanTurn = -1000;
	m_AutoTargetDist = m_AutoTargetReach = 0.0f;
	m_SecureMode = UnitDefense::SECURE_AGGRESSIVE;
	memset(m_SecureNav,0,sizeof(m_SecureNav));
	m_TurretSecureShare = kTURRET_SECURE_SHARE_DEFAULT;
	memset(m_HuntTarget, 0, sizeof(m_HuntTarget));
	memset(m_FighterHeavyHandle, 0, sizeof(m_FighterHeavyHandle));
	memset(m_FighterHeavyValue, 0, sizeof(m_FighterHeavyValue));
	ResetTail();
	memset(&m_Build, 0, sizeof(m_Build));
	m_Heal.Init();
	m_TailLoaded = false;
	m_PocketTailLoaded = false;
	m_UntouchableTailLoaded = false;
	m_ApcTailFollows = false;
	m_OptionsPrimed = false;
	vrv::drivable::Reset();
	if(missionSave)
		return m_Defense.LoadTail(true);
	int tag = 0;
	if(!Read(&tag, 1) || ((tag != kTAIL_TAG) && (tag != kTAIL_TAG2) && (tag != kTAIL_TAG3) && (tag != kTAIL_TAG4) && (tag != kTAIL_TAG5) && (tag != kTAIL_TAG6) && (tag != kTAIL_TAG7) && (tag != kTAIL_TAG8) && (tag != kTAIL_TAG9) && (tag != kTAIL_TAG10) && (tag != kTAIL_TAG11) && (tag != kTAIL_TAG12) && (tag != kTAIL_TAG13) && (tag != kTAIL_TAG14) && (tag != kTAIL_TAG15) && (tag != kTAIL_TAG16) && (tag != kTAIL_TAG17) && (tag != kTAIL_TAG18) && (tag != kTAIL_TAG19) && (tag != kTAIL_TAG20) && (tag != kTAIL_TAG21) && (tag != kTAIL_TAG22) && (tag != kTAIL_TAG23) && (tag != kTAIL_TAG24) && (tag != kTAIL_TAG25) && (tag != kTAIL_TAG26) && (tag != kTAIL_TAG27) && (tag != kTAIL_TAG28) && (tag != kTAIL_TAG29) && (tag != kTAIL_TAG30) && (tag != kTAIL_TAG31) && (tag != kTAIL_TAG32) && (tag != kTAIL_TAG33) && (tag != kTAIL_TAG34) && (tag != kTAIL_TAG35) && (tag != kTAIL_TAG36) && (tag != kTAIL_TAG37) && (tag != kTAIL_TAG38) && (tag != kTAIL_TAG39) && (tag != kTAIL_TAG40) && (tag != kTAIL_TAG41) && (tag != kTAIL_TAG42)))
		return true; // a VRV 0.0.1 save: nobody is between hunt fights
	// HNTJ is HNTI with the Heal All trucks' order turns last; HNTI is HNTH with every team's Secure Pools mode last; HNTH is HNTG with the shields last; HNTG is HNTF with 7 ints a jet; HNTF is HNTE with the jets last; HNTE is HNTD with the new-turret job last; HNTD is HNTC with the APC
	// block after the whole mission tail; HNTC preserves the complete HNTB
	// prefix, then appends its own block.
	// HNTZ adds the extended MPI rules and policy mask. HNU1 keeps exact Untouchable state.
	const bool legacyUntouchable=tag==kTAIL_TAG35;
	// HNU4 is HNU3 with the Pick Me Up trips and rig build jobs last (T-1081);
	// HNU5 is HNU4 with the demolitions after them (T-1082); HNU6 is HNU5 with
	// the driven service trucks' patients last (T-1083); HNU7 is HNU6 with the
	// landings, the seat triggers, the rigs packing up and the last driven craft last (T-1081).
	const bool hasSeats = tag == kTAIL_TAG42;
	const bool hasDuties = hasSeats || tag == kTAIL_TAG41;
	const bool hasDemolitions = hasDuties || tag == kTAIL_TAG40;
	const bool hasDrivable = hasDemolitions || tag == kTAIL_TAG39;
	if(hasDrivable) tag = kTAIL_TAG38;
	const bool legacyAirRoll = tag == kTAIL_TAG37;
	const bool hasAirRollRules = legacyAirRoll || tag == kTAIL_TAG38;
	s_RollRules = {};
	s_OfferedRollTeam = 0;
	s_LevelRollShip = 0;
	const bool hasMpiParity=legacyUntouchable || tag==kTAIL_TAG36 || hasAirRollRules;
	if(hasMpiParity)tag=kTAIL_TAG34;
	// HNTY is HNTX with per-truck Heal All mode overrides last (T-1002).
	const bool hasTruckModes=tag==kTAIL_TAG34;
	if(hasTruckModes)tag=kTAIL_TAG33;
	// HNTX is HNTW with Concurrent Scrap toggle and Min scavengers count last.
	const bool hasMatchState=tag==kTAIL_TAG33;
	if(hasMatchState)tag=kTAIL_TAG32;
	// HNTW is HNTV with each craft's pocket service charges last.
	const bool hasPocket=tag==kTAIL_TAG32;
	if(hasPocket)tag=kTAIL_TAG31;
	const bool hasServicePods=tag==kTAIL_TAG31;
	if(hasServicePods)tag=kTAIL_TAG30;
	const bool hasArmoryScouts=tag==kTAIL_TAG30;
	if(hasArmoryScouts)tag=kTAIL_TAG29;
	const bool hasDoubleStats=tag==kTAIL_TAG29;
	if(hasDoubleStats) tag=kTAIL_TAG28;
	const bool hasAiJets=tag==kTAIL_TAG28;
	if(hasAiJets) tag=kTAIL_TAG27;
	const bool hasCapWait=tag==kTAIL_TAG27;
	if(hasCapWait) tag=kTAIL_TAG26;
	const bool hasWaypoints=tag==kTAIL_TAG26;
	if(hasWaypoints) tag=kTAIL_TAG25;
	const bool hasScoutOrders=tag==kTAIL_TAG25;
	if(hasScoutOrders) tag=kTAIL_TAG24;
	const bool hasSecureNav=tag==kTAIL_TAG24;
	if(hasSecureNav) tag=kTAIL_TAG23;
	const bool hasScoped=tag==kTAIL_TAG23;
	if(hasScoped) tag=kTAIL_TAG22;
	const bool hasNetwork=tag==kTAIL_TAG22;
	if(hasNetwork) tag=kTAIL_TAG21;
	const bool hasImmediate=tag==kTAIL_TAG21;
	if(hasImmediate) tag=kTAIL_TAG20;
	if(tag==kTAIL_TAG20) tag=kTAIL_TAG19;
	const bool hasOrderTurns = tag == kTAIL_TAG19;
	if(hasOrderTurns) tag = kTAIL_TAG18;
	const bool hasTeamModes = tag == kTAIL_TAG18;
	if(hasTeamModes) tag = kTAIL_TAG17;
	const bool hasShields = tag == kTAIL_TAG17;
	if(hasShields) tag = kTAIL_TAG16;
	const int jetInts = (tag == kTAIL_TAG16) ? kJET_TRANSFER_INTS : (tag == kTAIL_TAG15) ? 5 : 0;
	const bool hasJets = jetInts != 0;
	if(hasJets) tag = kTAIL_TAG14;
	const bool hasNewTurrets = tag == kTAIL_TAG14;
	if(hasNewTurrets) tag = kTAIL_TAG13;
	m_ApcTailFollows = tag == kTAIL_TAG13;
	if(m_ApcTailFollows) tag = kTAIL_TAG12;
	const bool hasBaseNav = tag == kTAIL_TAG12;
	if(hasBaseNav) tag = kTAIL_TAG11;
	if(!Read(m_HuntTarget, MAX_FIGHTERS))
	{
		memset(m_HuntTarget, 0, sizeof(m_HuntTarget));
		return false;
	}
	if(tag == kTAIL_TAG)
		return true;
	if(!Read(&m_Tail, (int)sizeof(m_Tail)))
	{
		ResetTail();
		return false;
	}
	// Settings out of range (a damaged save) fall back to the defaults.
	Settings &set = m_Tail.settings;
	set.ScavAuto = set.ScavAuto ? 1 : 0;
	set.StackGroups = set.StackGroups ? 1 : 0;
	set.Talkative = set.Talkative ? 1 : 0;
	if((set.RepairPercent < kREPAIR_PERCENT_MIN) || (set.RepairPercent > kREPAIR_PERCENT_MAX))
		set.RepairPercent = kREPAIR_PERCENT_DEFAULT;
	if((set.PodSeconds < kPOD_SECONDS_MIN) || (set.PodSeconds > kPOD_SECONDS_MAX))
		set.PodSeconds = kPOD_SECONDS_DEFAULT;
	if((set.NewUnits < NEW_DEFEND) || (set.NewUnits > NEW_SECURE))
		set.NewUnits = NEW_SECURE;
	m_TailLoaded = true;
	// The turrets' record grew in VRV 0.3.11, the release that brought HNTE.
	if(!m_Defense.LoadTail(missionSave, !hasNewTurrets))
		return false;
	if(tag == kTAIL_TAG2)
		return true;
	if(!Read(&m_Build, (int)sizeof(m_Build)))
	{
		memset(&m_Build, 0, sizeof(m_Build));
		return false;
	}
	m_Build.odf[sizeof(m_Build.odf) - 1] = '\0';
	if((m_Build.producer < AUTOBUILD_OFF) || (m_Build.producer > AUTOBUILD_FACTORY) || (m_Build.item < 0) || (m_Build.item > 9))
		memset(&m_Build, 0, sizeof(m_Build));
	if(m_Build.item >= 1 && m_Build.item <= 9)
	{
		if(m_Build.producer == AUTOBUILD_RECYCLER) m_AutoRecyclerItem=m_Build.item;
		if(m_Build.producer == AUTOBUILD_FACTORY) m_AutoFactoryItem=m_Build.item;
	}
	m_AutoBuildNext=m_Build.producer;
	// A build under way goes on by itself; this side waits for it to end.
	if((tag != kTAIL_TAG5) && (tag != kTAIL_TAG6) && (tag != kTAIL_TAG7) && (tag != kTAIL_TAG8) && (tag != kTAIL_TAG9) && (tag != kTAIL_TAG10) && (tag != kTAIL_TAG11) && (m_Build.state != BUILD_IDLE))
		m_Build.state = BUILD_BUSY;
	if(tag == kTAIL_TAG3)
		return true;
	// The trucks' record grew in VRV 0.3.14, the release that brought HNTH.
	if(!m_Heal.LoadTail(missionSave, !hasShields))
		return false;
	if(((tag == kTAIL_TAG5) || (tag == kTAIL_TAG6) || (tag == kTAIL_TAG7) || (tag == kTAIL_TAG8) || (tag == kTAIL_TAG9) || ((tag == kTAIL_TAG10 || tag == kTAIL_TAG11))) && !TransferRuntime(true)) return false;
	if(((tag == kTAIL_TAG6) || (tag == kTAIL_TAG7) || (tag == kTAIL_TAG8) || (tag == kTAIL_TAG9) || ((tag == kTAIL_TAG10 || tag == kTAIL_TAG11))) && !Read(&m_AutoTarget, 1)) return false;
	if(((tag == kTAIL_TAG7) || (tag == kTAIL_TAG8) || (tag == kTAIL_TAG9) || ((tag == kTAIL_TAG10 || tag == kTAIL_TAG11))) && !Read(&m_SecureMode, 1)) return false;
	if(tag == kTAIL_TAG8 || tag == kTAIL_TAG9 || (tag == kTAIL_TAG10 || tag == kTAIL_TAG11))
	{
		if(!Read(&m_HuntMode, 1) || !m_Hunt.Load()) return false;
		if(m_HuntMode < HuntTactics::CHAOS || m_HuntMode > HuntTactics::DESTROY) return false;
	}
	if((tag == kTAIL_TAG9 || (tag == kTAIL_TAG10 || tag == kTAIL_TAG11)) && (!Read(&m_DefendDeepness,1) || m_DefendDeepness<10 || m_DefendDeepness>100)) return false;
	if((tag == kTAIL_TAG10 || tag == kTAIL_TAG11))
	{
		if(!Read(&m_AutoRecyclerItem,1) || !Read(&m_AutoFactoryItem,1) || !Read(&m_AutoBuildNext,1)) return false;
		if(m_AutoRecyclerItem<1 || m_AutoRecyclerItem>9 || m_AutoFactoryItem<1 || m_AutoFactoryItem>10 ||
			m_AutoBuildNext<AUTOBUILD_OFF || m_AutoBuildNext>AUTOBUILD_FACTORY) return false;
	}
	if(tag == kTAIL_TAG11)
	{
		if(!Read(&m_TurretDefendShare,1) || m_TurretDefendShare < 10 || m_TurretDefendShare > 100) return false;
	}
	if(hasBaseNav)
	{
		if(!Read(&m_AutoBaseNav,1) || m_AutoBaseNav < 0 || m_AutoBaseNav > 1 ||
			!Read(m_BaseNav,MAX_TEAMS) || !Read(m_BaseNavKnown,MAX_TEAMS) ||
			!Read(m_BaseNavPosition,3*MAX_TEAMS)) return false;
		for(int i=0;i<3*MAX_TEAMS;++i) if(!std::isfinite(m_BaseNavPosition[i])) return false;
	}
	if(hasNewTurrets && (!Read(&m_NewTurrets,1) || (m_NewTurrets < NEW_TURRET_DEFEND) || (m_NewTurrets > NEW_TURRET_SECURE)))
		return false;
	if(hasJets && !TransferJets(true, jetInts))
		return false;
	if(hasShields && !TransferShields(true))
		return false;
	for(int team = 0; hasTeamModes && (team < MAX_TEAMS); ++team)
	{
		int mode = 0;
		if(!Read(&mode, 1))
			return false;
		m_Defense.SetSecureMode(team, mode);
	}
	if(hasOrderTurns && !m_Heal.TransferOrderTurns(true))
		return false;
	if(hasImmediate && (!Read(m_ImmediateBuild,2) || m_ImmediateBuild[0]<0 || m_ImmediateBuild[0]>1 || m_ImmediateBuild[1]<0 || m_ImmediateBuild[1]>1)) return false;
	if(hasNetwork && !TransferNetworkOrders(true)) return false;
	if(hasScoped) {if(!TransferScopedRules(true)) return false;}
	else {vrv::orders::teamRules={};vrv::orders::mpiDifficulty=1;}
	if(hasSecureNav) {if(!TransferSecureNav(true)) return false;}
	else {
		memset(m_SecureNav,0,sizeof(m_SecureNav));
		for(int i=74;i<78;++i) {vrv::orders::rules.values[i]=0;for(auto &state:vrv::orders::teamRules) state.values[i]=0;}
		m_Defense.SetSecureNav(GetLocalPlayerTeamNumber(),m_SecureNav);
	}
	if(hasScoutOrders && !TransferScoutOrders(true)) return false;
	if(hasWaypoints && !TransferWaypoints(true)) return false;
	if(hasCapWait && (!Read(&m_CapFullTurn,1) || m_CapFullTurn < -1)) return false;
	if(hasAiJets && !TransferAiJets(true)) return false;
	if(hasDoubleStats) { if(!TransferDoubleStats(true)) return false; }
	else { m_HpPercent = m_AmmoPercent = 100; }
	if(hasArmoryScouts && !TransferArmoryScouts(true))return false;
	if(hasServicePods && !m_ServicePods.TransferState(true,[](int* data,int count){return Read(data,count);}))return false;
	if(hasPocket && !TransferPocket(true))return false;
	if(hasMatchState && !TransferMatchState(true))return false;
	if(hasTruckModes && !m_Heal.TransferTruckModes(true))return false;
	if(hasMpiParity && !TransferUntouchable(true, legacyUntouchable))return false;
	if(hasMpiParity && !TransferExtendedRules(true, legacyUntouchable))return false;
	if(hasAirRollRules && !TransferAirRollRules(true, legacyAirRoll))return false;
	if(hasDrivable && !TransferDrivable(true, hasDemolitions, hasDuties, hasSeats)) { vrv::drivable::Reset(); return false; }
	m_Defense.SetTurretDefendShare(m_TurretDefendShare);
	if((m_SecureMode < UnitDefense::SECURE_SIDE) || (m_SecureMode > UnitDefense::SECURE_AGGRESSIVE)) m_SecureMode = UnitDefense::SECURE_AGGRESSIVE;
	m_AutoTarget = (m_AutoTarget == 1) ? 1 : 0;
	return true;
}

bool UnitOrders::PostLoadTail(bool missionSave)
{
	if(missionSave)
		return true;
	ConvertHandles(m_BaseNav, MAX_TEAMS);
	ConvertHandles(m_JetShip, MAX_TEAMS);
	vrv::drivable::ConvertAll([](Handle &h) { ConvertHandles(&h, 1); });
	ConvertHandles(m_DrivenWas, MAX_TEAMS);
	for(int team=0;team<MAX_TEAMS;++team) ConvertHandles(m_ScoutPainted[team],MAX_SCOUT_PAINTED);
	RestoreNativeJets();
	if(!m_Shields.empty())
	{
		std::map<Handle, Shield::State> converted;
		for(const auto &e : m_Shields) { Handle h = e.first; ConvertHandles(&h, 1); converted[h] = e.second; }
		m_Shields.swap(converted);
	}
	ConvertHandles(m_HuntTarget, MAX_FIGHTERS);
	m_Hunt.PostLoad();
	vrv::doublestats::NotePostLoad(m_HpPercent, m_AmmoPercent);
	if(m_ParallelScrap >= 0) {
		vrv::parallelscrap::SetEnabled(m_ParallelScrap);
		if(GetCurWorld() == 0) vrv::parallelscrap::ApplyLive(GetModuleHandleW(nullptr), m_ParallelScrap != 0);
	}
	if(!m_TailLoaded)
		return true;
	ConvertHandles(m_Tail.scavRepairSpot, MAX_SCAVS);
	ConvertHandles(m_FighterGotoWho, MAX_FIGHTERS);
	ConvertHandles(m_HuntRepairSpot, MAX_FIGHTERS);
	ConvertHandles(m_FighterPrevWho, MAX_FIGHTERS);
	ConvertHandles(m_RescueUnit, MAX_TEAMS);
	ConvertHandles(m_FighterTarget, MAX_FIGHTERS);
	ConvertHandles(m_NewUnit, MAX_NEW_UNITS);
	bool ret = m_Defense.PostLoadTail(missionSave);
	ret = m_Heal.PostLoadTail(missionSave) && ret;
	static auto convertOne = [](int h) -> int {
		if(!h) return 0;
		Handle tmp = static_cast<Handle>(h);
		ConvertHandles(&tmp, 1);
		return static_cast<int>(tmp);
	};
	m_Waypoints.ConvertHandles(convertOne);
	m_ArmoryScouts.ConvertHandles(convertOne);
	m_ServicePods.ConvertHandles(convertOne);
	ConvertPocket();
	ConvertUntouchable();
	ConvertExtendedRules();
	if(GetCurWorld() == 0) vrv::satrts::Groups().ConvertHandles(convertOne);
	return ret;
}

bool UnitOrders::TransferDoubleStats(bool Loading)
{
	if(!Loading)
	{
		m_HpPercent = vrv::doublestats::HpPercent();
		m_AmmoPercent = vrv::doublestats::AmmoPercent();
	}
	// Two ints, as before: an old save's 0/1 is still read (100%/200%) by
	// doublestats::Percent.
	int stats[2] = { m_HpPercent, m_AmmoPercent };
	if(!TransferOrderState(Loading, stats, 2))
		return false;
	if(Loading)
	{
		m_HpPercent = stats[0];
		m_AmmoPercent = stats[1];
	}
	return true;
}

bool UnitOrders::TransferMatchState(bool Loading)
{
	if(!Loading && m_ParallelScrap < 0 && vrv::parallelscrap::Enabled() >= 0)
		m_ParallelScrap = vrv::parallelscrap::Enabled();
	int state[2] = { m_ParallelScrap == 1 ? 1 : 0, vrv::autobuild::ClampedMinimum(m_MinScavengers) };
	if(!TransferOrderState(Loading, state, 2))
		return false;
	if(Loading)
	{
		if(state[0] < 0 || state[0] > 1 || state[1] != vrv::autobuild::ClampedMinimum(state[1]))
			return false;
		m_ParallelScrap = state[0];
		m_MinScavengers = state[1];
		m_MinScavengersLoaded = true;
	}
	return true;
}

// HNTS appends records; no earlier save field or network rule width grows.
bool UnitOrders::TransferAiJets(bool Loading)
{
	if(!Loading) m_AiJetSave=vrv::aijet::Capture();
	int enabled=IsNetworkOn()?(!vrv::orders::rules.ready || vrv::orders::rules.values[VrvPreferences::AI_JET]!=0):IFace_GetInteger("vrv.jet.ai");
	int count=static_cast<int>(m_AiJetSave.size());
	if(!TransferOrderState(Loading,&enabled,1) || enabled<0 || enabled>1 ||
	   !TransferOrderState(Loading,&count,1) || count<0 || count>4096) return false;
	if(Loading) {
		m_AiJetSave.resize(count);vrv::orders::rules.values[VrvPreferences::AI_JET]=enabled;
		vrv::aijet::localEnabled=enabled!=0;
		if(!IsNetworkOn()) IFace_SetInteger("vrv.jet.ai",enabled);
	}
	std::set<int> seen;
	for(auto& e:m_AiJetSave) {
		int data[8]={e.ship,e.state.burnLeft,e.state.burnTotal,e.state.burnUsed,e.state.coolLeft,e.state.coolTotal,e.state.armed?1:0,0};
		float tilt[2]={e.tilt.x,e.tilt.z};
		if(!TransferOrderState(Loading,data,8) || !TransferOrderState(Loading,tilt,2)) return false;
		if(!data[0] || !seen.insert(data[0]).second || data[1]<0 || data[1]>data[2] ||
		   data[2]>300000000 || data[3]<0 || data[3]>data[2] || data[4]<0 || data[4]>data[5] ||
		   data[5]>300000000 || data[6]<0 || data[6]>1 || data[7]!=0 ||
		   !std::isfinite(tilt[0]) || !std::isfinite(tilt[1]) || std::hypot(tilt[0],tilt[1])>0.35f) return false;
		if(Loading) {e.ship=data[0];e.state={data[1],data[2],data[3],data[4],data[5],data[6]!=0};e.tilt={tilt[0],0,tilt[1]};}
	}
	return true;
}

static bool RaycastCameraGround(Vector &outGround)
{
	Vector camPos(0, 0, 0), camDir(0, 0, 1);
	GetCameraPosition(camPos, camDir);
	const float len = sqrtf(camDir.x * camDir.x + camDir.y * camDir.y + camDir.z * camDir.z);
	if(len < 1e-4f) return false;
	camDir.x /= len; camDir.y /= len; camDir.z /= len;
	float prevT = 1.0f;
	for(float t = 4.0f; t <= 450.0f; t += 3.0f)
	{
		const float px = camPos.x + camDir.x * t;
		const float py = camPos.y + camDir.y * t;
		const float pz = camPos.z + camDir.z * t;
		const float floorY = TerrainFindFloor(px, pz);
		if(py - floorY <= 0.0f)
		{
			float lo = prevT, hi = t;
			for(int k = 0; k < 6; ++k)
			{
				const float mid = 0.5f * (lo + hi);
				const float mx = camPos.x + camDir.x * mid;
				const float my = camPos.y + camDir.y * mid;
				const float mz = camPos.z + camDir.z * mid;
				if(my - TerrainFindFloor(mx, mz) > 0.0f) lo = mid; else hi = mid;
			}
			const float hitT = 0.5f * (lo + hi);
			outGround.x = camPos.x + camDir.x * hitT;
			outGround.z = camPos.z + camDir.z * hitT;
			outGround.y = TerrainFindFloor(outGround.x, outGround.z);
			return std::isfinite(outGround.x) && std::isfinite(outGround.y) && std::isfinite(outGround.z);
		}
		prevT = t;
	}
	return false;
}

void UnitOrders::SubmitFormationOrder(int Team, const vrv::satrts::HostOrderRequest& Request, bool Network)
{
	using namespace vrv;
	if(Request.unitCount < 1 || Request.unitCount > formation::kMaxUnits ||
		!std::isfinite(Request.pos.x) || !std::isfinite(Request.pos.z) ||
		fabsf(Request.pos.x) > 32768.0f || fabsf(Request.pos.z) > 32768.0f) return;
	const bool native = Request.kind == satrts::HREQ_NATIVE_GROUND;
	const bool append = Request.kind == satrts::HREQ_WAYPOINT_APPEND;
	const auto order = native ? Request.groundOrder :
		(Request.wpKind == satrts::WP_ATTACK
			? (Request.groundOrder == formation::AttackMove ? formation::AttackMove : formation::ContextAttack)
			: (Request.groundOrder == formation::AttackMove ? formation::AttackMove
				: Request.groundOrder == formation::ForcedMove ? formation::ForcedMove : formation::Move));
	std::vector<int> words{formation::kNetTag, order, (native ? 2 : 0) | (append ? 1 : 0),
		static_cast<int>(std::lround(Request.pos.x * 100.0f)), static_cast<int>(std::lround(Request.pos.z * 100.0f))};
	const auto settings = satrts::ReadFormationSettings();
	words.insert(words.end(), settings.begin(), settings.end());
	for(int i = 0; i < Request.unitCount; ++i) {
		const Handle h = Request.units[i];
		if(!Network) words.push_back(h);
		else if(const int sequence = h & 0xfffff; sequence && GetHandle(sequence) == h) words.push_back(sequence);
	}
	if(Network) {
		if(words.size() > 5 + formation::SettingCount && !orders::stream.Queue(words))
			ShowVrvMessage("VRV command queue is full; retry the order.");
	} else ApplyFormationOrder(Team, words, false);
}

void UnitOrders::ApplyFormationOrder(int Team, const std::vector<int>& Words, bool Network)
{
	using namespace vrv;
	using namespace satrts;
	constexpr size_t firstUnit = 5 + formation::SettingCount;
	if(!hostpolicy::SessionEffective(hostpolicy::SatelliteOrders) || Team <= 0 || Team >= MAX_TEAMS ||
		Words.size() <= firstUnit || Words.size() > firstUnit + formation::kMaxUnits ||
		Words[1] < formation::Move || Words[1] > formation::ContextAttack || Words[2] < 0 || Words[2] > 2 ||
		Words[3] < -3276800 || Words[3] > 3276800 || Words[4] < -3276800 || Words[4] > 3276800) return;
	const bool append = Words[2] == 1;
	const bool native = Words[2] == 2;
	const auto order = static_cast<formation::Order>(Words[1]);
	formation::Settings settings{};
	for(int i = 0; i < formation::SettingCount; ++i) {
		const int value = Words[5 + i];
		const auto& range = formation::settings[i];
		if(value < range.minimum || value > range.maximum) return;
		settings[i] = value;
	}
	const Vec3 goal{Words[3] * 0.01f, 0, Words[4] * 0.01f};
	std::vector<int> identities(Words.begin() + firstUnit, Words.end());
	std::sort(identities.begin(), identities.end());
	identities.erase(std::unique(identities.begin(), identities.end()), identities.end());
	std::vector<formation::Member> members;
	for(int id : identities) {
		if(Network ? (id <= 0 || id > 0xfffff) : (id == 0)) continue;
		const Handle h = Network ? GetHandle(id) : id;
		if(!h || !IsAround(h) || !IsAlive2(h) || IsPlayer(h) || GetTeamNum(h) != Team || !IsCraftButNotPerson(h)) continue;
		char cls[64] = {};
		GetObjInfo(h, Get_GOClass, cls);
		if(RoleForClass(cls) == UNIT_STATIC) continue;
		const Vector p = GetPosition(h);
		Vec3 from{p.x, p.y, p.z};
		if(native) {
			if(GetCurrentCommand(h) != CMD_GO || GetCurrentWho(h)) continue;
			const Vector accepted = GetCurrentCommandWhere(h);
			if(formation::DistanceSq({accepted.x, accepted.y, accepted.z}, goal) > 16.0f) continue;
		} else if(append) {
			if(const auto* existing = m_Waypoints.Find(h); existing && existing->count > 0) {
				if(existing->count >= WaypointPlanner::kMaxWaypoints) continue;
				const auto& tail = existing->nodes[existing->count - 1];
				if(!tail.target) from = tail.pos;
			} else if(GetCurrentCommand(h) == CMD_GO && !GetCurrentWho(h)) {
				const Vector where = GetCurrentCommandWhere(h);
				from = {where.x, where.y, where.z};
			}
		}
		if(std::isfinite(from.x) && std::isfinite(from.y) && std::isfinite(from.z)) members.push_back({h, from});
	}
	if(members.empty()) return;
	const auto slots = formation::Plan(members, goal, settings,
		{GetTerrainMinX(), GetTerrainMaxX(), GetTerrainMinZ(), GetTerrainMaxZ()},
		[](float x, float z) { return TerrainFindFloor(x, z); }, FormationReachable);
	std::set<Handle> assigned;
	for(const auto& slot : slots) {
		const Handle h = slot.unit;
		char cls[64] = {};
		GetObjInfo(h, Get_GOClass, cls);
		const bool harvest = order == formation::ContextAttack && RoleForClass(cls) == UNIT_SCAVENGER;
		const WaypointKind kind = harvest ? WP_ATTACK :
			(order == formation::AttackMove || order == formation::ContextAttack) ? WP_FORMATION_ATTACK : WP_FORMATION_MOVE;
		const bool preserve = append && !m_Waypoints.HasActiveQueue(h) && GetCurrentCommand(h) == CMD_GO && !GetCurrentWho(h);
		const Vector old = preserve ? GetCurrentCommandWhere(h) : Vector(0, 0, 0);
		const Vec3 prior{old.x, old.y, old.z};
		if(!m_Waypoints.EnqueueGroup(&h, nullptr, 1, Team, kind, slot.destination, 0, append, preserve, &prior)) continue;
		if(!append) {
			m_Waypoints.SetFormationOrigin(h, goal);
			m_Waypoints.SetReactiveMove(h, order == formation::Move, (int)(GetLastEnemyShot(h) * 1000.0f));
		} else if(order == formation::Move) {
			const auto* q = m_Waypoints.Find(h);
			if(q && !q->reactiveMove) m_Waypoints.SetReactiveMove(h, true, (int)(GetLastEnemyShot(h) * 1000.0f));
		}
		assigned.insert(h);
		NoteVrvGoto(h, slot.destination);
		m_Hunt.Cancel(h);
		m_Defense.Cancel(h);
	}
	if(!assigned.empty() && !append) NoteFormationOrigin(goal);
	if(native) for(const auto& member : members) {
		if(assigned.count(member.unit)) continue;
		m_Waypoints.RemoveUnit(member.unit);
		m_Hunt.Cancel(member.unit);
		m_Defense.Cancel(member.unit);
		Stop(member.unit, kPLAYER_PRIORITY);
	}
	if(GetCurWorld() != 0 || Team != GetLocalPlayerTeamNumber()) return;
	if(!assigned.empty() && !native) {
		for(const auto& slot : slots) {
			if(!assigned.count(slot.unit)) continue;
			marker::NoteGroundOrder({slot.destination.x,
				TerrainFindFloor(slot.destination.x, slot.destination.z), slot.destination.z});
		}
	}
	if(assigned.size() != members.size())
		ShowVrvMessage("Formation: some units have no reachable place.");
}

void UnitOrders::ApplyWaypointNetPacket(int Team, const vrv::satrts::WaypointPlanner::NetPacket &Pkt)
{
	using namespace vrv::satrts;
	if(!vrv::hostpolicy::SessionEffective(vrv::hostpolicy::SatelliteOrders)) return;
	if(Team <= 0 || Team >= MAX_TEAMS || Pkt.unitCount <= 0 || Pkt.unitCount > 10) return;
	if(!std::isfinite(Pkt.pos.x) || !std::isfinite(Pkt.pos.z) ||
		fabsf(Pkt.pos.x) > 32768.0f || fabsf(Pkt.pos.z) > 32768.0f) return;

	int resolved[10] = {};
	Vec3 unitPos[10] = {};
	int validCount = 0;
	std::set<int> seen;
	for(int i = 0; i < Pkt.unitCount; ++i)
	{
		const int seqOrH = Pkt.units[i];
		if(seqOrH == 0) continue;
		const Handle h = (seqOrH > 0 && seqOrH <= 0xFFFFF && GetHandle(seqOrH) != 0) ? GetHandle(seqOrH) : static_cast<Handle>(seqOrH);
		if(!h || !IsAround(h) || !IsAlive2(h) || IsPlayer(h) || GetTeamNum(h) != Team || !IsCraftButNotPerson(h))
			continue;
		if(!seen.insert(h).second) continue;
		Vector up(0, 0, 0);
		GetPosition(h, up);
		resolved[validCount] = h;
		unitPos[validCount] = { up.x, up.y, up.z };
		++validCount;
	}
	if(validCount <= 0) return;

	if(Pkt.op == NET_WP_POP)
	{
		for(int i = 0; i < validCount; ++i)
		{
			const auto *queue = m_Waypoints.Find(resolved[i]);
			if(queue && queue->count == 1)
			{
				m_Hunt.Cancel(resolved[i]);
				m_Defense.Cancel(resolved[i]);
				Stop(resolved[i], kPLAYER_PRIORITY);
			}
		}
		m_Waypoints.PopTailForUnits(resolved, validCount);
		return;
	}
	if(Pkt.op == NET_WP_CLEAR)
	{
		m_Waypoints.ClearUnits(resolved, validCount);
		if(Pkt.targetHandle == -2)
		{
			for(int i = 0; i < validCount; ++i)
			{
				m_Hunt.Cancel(resolved[i]);
				m_Defense.Cancel(resolved[i]);
				Stop(resolved[i], kPLAYER_PRIORITY);
			}
		}
		return;
	}

	int targetH = 0;
	if(Pkt.targetHandle != 0)
	{
		const Handle th = (Pkt.targetHandle > 0 && Pkt.targetHandle <= 0xFFFFF && GetHandle(Pkt.targetHandle) != 0)
			? GetHandle(Pkt.targetHandle) : static_cast<Handle>(Pkt.targetHandle);
		if(th && IsAround(th) && IsAlive2(th)) targetH = th;
	}

	for(int i = 0; i < validCount; ++i)
	{
		m_Hunt.Cancel(resolved[i]);
		m_Defense.Cancel(resolved[i]);
	}

	Vec3 goal = { Pkt.pos.x, TerrainFindFloor(Pkt.pos.x, Pkt.pos.z), Pkt.pos.z };
	const bool append = (Pkt.op == NET_WP_APPEND);

	bool busyWithNativeGoto = false;
	Vec3 existingGoal = {};
	if(append && !m_Waypoints.HasActiveQueue(resolved[0]) && GetCurrentCommand(resolved[0]) == CMD_GO)
	{
		const Vector curWhere = GetCurrentCommandWhere(resolved[0]);
		if(std::isfinite(curWhere.x) && std::isfinite(curWhere.z) && (fabsf(curWhere.x) > 0.01f || fabsf(curWhere.z) > 0.01f))
		{
			busyWithNativeGoto = true;
			existingGoal = { curWhere.x, TerrainFindFloor(curWhere.x, curWhere.z), curWhere.z };
		}
	}

	const int queued = m_Waypoints.EnqueueGroup(resolved, unitPos, validCount, Team, Pkt.kind, goal, targetH,
		append, busyWithNativeGoto, busyWithNativeGoto ? &existingGoal : nullptr);
	if(queued > 0 && Pkt.targetHandle == 0 && Pkt.kind != WP_FOLLOW && Team == GetLocalPlayerTeamNumber())
		vrv::marker::NoteGroundOrder({goal.x, goal.y, goal.z});
}

void UnitOrders::ProcessSatelliteWaypoints(int TPS)
{
	using namespace vrv::satrts;
	// Drain every turn, including blocked input contexts: an old field press
	// must not enter Satellite after closing a menu or leaving the view.
	const bool fpsKey4Press = GetCurWorld() == 0 && TakeFpsKey4Press();
	const bool satelliteKey4Press = GetCurWorld() == 0 && PopComBunkerToggleRequest();
	const bool network = IsNetworkOn() && vrv::orders::engineStream.Active();
	if(network && GetCurWorld() != 0) return;

	const int localTeam = GetLocalPlayerTeamNumber();
	if(GetCurWorld() == 0 && m_TurnCounter % (std::max)(1, TPS / 2) == 0) {
		m_SatelliteTerminal = CanUseTacticalInput() ?
			vrv::combunker::FindFriendlyPoweredCommTerminal(localTeam) : 0;
	}
	if(CanUseTacticalInput() && localTeam > 0 && localTeam < MAX_TEAMS)
	{
		if (satelliteKey4Press)
		{
			if (IsSatelliteActive())
			{
				ExitSatellite();
			}
			else
			{
				const Handle bunker = vrv::combunker::FindFriendlyPoweredCommTerminal(localTeam);
				if (bunker != 0) EnterSatellite();
			}
		}
		// A bare Key 4 in the field never reaches the command panel: the engine
		// reports number keys only through an open menu. World zero reads the
		// frame's fresh press here, after the menu, Esc, editor and text boxes
		// have taken their keys.
		if (fpsKey4Press && CanEnterSatelliteFromField())
		{
			if (vrv::combunker::FindFriendlyPoweredCommTerminal(localTeam) != 0) EnterSatellite();
		}
		// The Satellite panel's Logout is a native command; the dispatcher only
		// marks it, and this turn arms the host's fallback.
		if (vrv::input::SatelliteLogoutRequests())
		{
			vrv::input::SatelliteLogoutRequests() = 0;
			NoteSatelliteLogout();
		}
		// The Satellite panel's Logout (and VRV's Key 4 exit) leaves the view
		// through the engine's terminal session; the host restores the view the
		// player came from when there is no session to end.
		ApplySatelliteExitFallback();
		const auto curSel = CaptureLocalSelection(localTeam);
		if(!curSel.empty())
		{
			m_LastFpsSelectionCount = (int)(curSel.size() > 10 ? 10 : curSel.size());
			for(int i = 0; i < m_LastFpsSelectionCount; ++i) m_LastFpsSelection[i] = curSel[i];
		}

		// FPS ground-aimed waypoint append: Ctrl+Shift+Space while in FPS view.
		const bool satOrdersAllowed = vrv::hostpolicy::SessionEffective(vrv::hostpolicy::SatelliteOrders);
		const bool noTextFocus = !IFace_IsActive("EditMenu") && !IFace_IsActive("StatsPanel.GameChatEdit") &&
			!IFace_IsActive("GameChatEdit") && !IFace_IsActive("ChatEdit");
		const bool ctrlShiftSpace = satOrdersAllowed && GameWindowForeground() && !IFace_GetInteger("options.entered") &&
			noTextFocus && !IsSatelliteActive() &&
			((JetKeyState(0x11) & 0x8000) != 0) &&
			((JetKeyState(0x10) & 0x8000) != 0) &&
			((JetKeyState(0x20) & 0x8000) != 0);
		if(ctrlShiftSpace && !m_FpsWaypointKeyDown)
		{
			IFace_SetInteger(kFORCE_GOTO_VAR, 0);
			Vector ground(0, 0, 0);
			int units[10] = {};
			int count = 0;
			if(!curSel.empty())
			{
				count = (int)(curSel.size() > 10 ? 10 : curSel.size());
				for(int i = 0; i < count; ++i) units[i] = curSel[i];
			}
			else
			{
				for(int i = 0; i < m_LastFpsSelectionCount && count < 10; ++i)
				{
					const Handle h = m_LastFpsSelection[i];
					if(h && IsAround(h) && IsAlive2(h) && GetTeamNum(h) == localTeam && !IsPlayer(h))
						units[count++] = h;
				}
			}
			if(count > 0 && RaycastCameraGround(ground))
			{
				SelectLocalUnits(units, count);
				HostOrderRequest request{};
				request.kind = HREQ_WAYPOINT_APPEND;
				request.pos = {ground.x, ground.y, ground.z};
				request.unitCount = count;
				std::copy_n(units, count, request.units);
				SubmitFormationOrder(localTeam, request, network);
			}
		}
		m_FpsWaypointKeyDown = ctrlShiftSpace;
		// FPS Shift+Space (without Ctrl): ignore any hovered unit under the
		// reticle and issue a ground Go To / Attack-Move formation order right
		// to the aimed ground point so units can be positioned among enemies.
		// Require an active command panel selection (or the hook-captured Space
		// trigger armed while the command panel was open) so ordinary FPS jump
		// or chat typing never steals previously selected units.
		const bool shiftGroundDown = satOrdersAllowed && GameWindowForeground() && !IFace_GetInteger("options.entered") &&
			noTextFocus && !IsSatelliteActive() && IFace_IsVisible("|CommandPanel") && !curSel.empty() &&
			((JetKeyState(0x11) & 0x8000) == 0) &&
			((JetKeyState(0x10) & 0x8000) != 0) &&
			((JetKeyState(0x20) & 0x8000) != 0);
		const bool shiftGroundQueued = vrv::input::TakeShiftGroundOrder() && satOrdersAllowed && noTextFocus && !IsSatelliteActive();
		if(!m_FpsShiftGroundKeyDown && (shiftGroundDown || shiftGroundQueued))
		{
			IFace_SetInteger(kFORCE_GOTO_VAR, 0);
			Vector ground(0, 0, 0);
			int units[10] = {};
			int count = 0;
			if(!curSel.empty())
			{
				count = (int)(curSel.size() > 10 ? 10 : curSel.size());
				for(int i = 0; i < count; ++i) units[i] = curSel[i];
			}
			else if(shiftGroundQueued)
			{
				for(int i = 0; i < m_LastFpsSelectionCount && count < 10; ++i)
				{
					const Handle h = m_LastFpsSelection[i];
					if(h && IsAround(h) && IsAlive2(h) && GetTeamNum(h) == localTeam && !IsPlayer(h))
						units[count++] = h;
				}
			}
			if(count > 0 && RaycastCameraGround(ground))
			{
				const int gotoMode = IsNetworkOn() ? 1 : static_cast<int>(vrv::gameprefs::LiveValue("command.gotomode") + 0.5f);
				HostOrderRequest request{};
				request.kind = HREQ_WAYPOINT_REPLACE;
				request.wpKind = WP_MOVE;
				request.targetHandle = 0;
				request.groundOrder = (gotoMode >= 2) ? vrv::formation::AttackMove
					: (gotoMode <= 0 ? vrv::formation::ForcedMove : vrv::formation::Move);
				request.pos = {ground.x, ground.y, ground.z};
				request.unitCount = count;
				std::copy_n(units, count, request.units);
				SubmitFormationOrder(localTeam, request, network);
				if(!curSel.empty() && vrv::gameprefs::LiveValue("command.keepopen") < 0.5f)
					IFace_ConsoleCmd("control.command.cancel");
				else
					SelectLocalUnits(units, count);
				VrvLog("FPS Shift+Space: ground order for %d unit(s) at (%.0f, %.0f) (ignored unit hover)",
					count, ground.x, ground.z);
			}
		}
		m_FpsShiftGroundKeyDown = shiftGroundDown;
		PollGroundOrderWatch();

		HostOrderRequest req{};
		while(PopOrderRequest(req))
		{
			if(!satOrdersAllowed || req.unitCount <= 0) continue;
			if(req.kind == HREQ_NATIVE_GROUND ||
				((req.kind == HREQ_WAYPOINT_REPLACE || req.kind == HREQ_WAYPOINT_APPEND) &&
				 req.targetHandle == 0 && (req.wpKind == WP_MOVE || req.wpKind == WP_ATTACK))) {
				SubmitFormationOrder(localTeam, req, network);
				continue;
			}
			{
				// Each order the player gives in Satellite, with the craft it
				// went to and what they were doing (T-837). 64 lines a mission.
				static int logged = 0;
				if(m_TurnCounter < 2 * TPS) logged = 0;
				if(GetCurWorld() == 0 && logged < 64)
				{
					++logged;
					std::string craft;
					for(int i = 0; i < req.unitCount && i < 10; ++i)
					{
						char odf[64] = "?", item[96];
						if(!IsAround(req.units[i]) || !GetObjInfo(req.units[i], Get_CFG, odf)) strcpy_s(odf, "?");
						sprintf_s(item, " %s %d cmd %d;", odf, req.units[i], IsAround(req.units[i]) ? GetCurrentCommand(req.units[i]) : -1);
						craft += item;
					}
					char aim[64] = "-";
					const bool hasAim = req.targetHandle != 0 && req.targetHandle != -1 && IsAround(req.targetHandle);
					if(hasAim && !GetObjInfo(req.targetHandle, Get_CFG, aim)) strcpy_s(aim, "?");
					VrvLog("Satellite order: request %d kind %d at turn %d, %d craft:%s target %s team %d, at %.0f %.0f",
						static_cast<int>(req.kind), static_cast<int>(req.wpKind), m_TurnCounter, req.unitCount, craft.c_str(), aim,
						hasAim ? GetTeamNum(req.targetHandle) : -1, req.pos.x, req.pos.z);
				}
			}
			WaypointPlanner::NetPacket pkt{};
			pkt.team = localTeam;
			pkt.kind = req.wpKind;
			pkt.pos = req.pos;
			pkt.unitCount = req.unitCount > 10 ? 10 : req.unitCount;
			for(int i = 0; i < pkt.unitCount; ++i)
				pkt.units[i] = network ? (req.units[i] & 0xFFFFF) : req.units[i];

			if(req.kind == HREQ_QUEUE_POP_TAIL)
			{
				pkt.op = NET_WP_POP;
			}
			else if(req.kind == HREQ_QUEUE_CLEAR_STOP)
			{
				pkt.op = NET_WP_CLEAR;
				pkt.targetHandle = -2;
			}
			else if(req.kind == HREQ_WAYPOINT_REPLACE && req.targetHandle == -1)
			{
				pkt.op = NET_WP_CLEAR;
				pkt.targetHandle = 0;
			}
			else
			{
				pkt.op = (req.kind == HREQ_WAYPOINT_APPEND) ? NET_WP_APPEND : NET_WP_REPLACE;
				pkt.targetHandle = (req.targetHandle != 0 && network) ? (req.targetHandle & 0xFFFFF) : req.targetHandle;
			}

			if(network)
			{
				std::int32_t words[16] = {};
				const int nw = WaypointPlanner::EncodeNetPacket(pkt, words, 16);
				if(nw > 0) vrv::orders::stream.Queue(std::vector<int>(words, words + nw));
			}
			else
			{
				ApplyWaypointNetPacket(localTeam, pkt);
			}
		}
	}

	if(!IsNetworkOn() || GetCurWorld() == 0)
	{
		if(!vrv::hostpolicy::SessionEffective(vrv::hostpolicy::SatelliteOrders))
			return;
		WaypointDispatch dispatches[64] = {};
		const int nDisp = m_Waypoints.StepAll(m_TurnCounter, TPS,
			[this, TPS](int unitH, int targetH) -> WaypointPlanner::UnitRuntimeQuery {
				WaypointPlanner::UnitRuntimeQuery q{};
				if(unitH == 0 || !IsAround(unitH) || !IsAlive2(unitH)) return q;
				q.alive = true;
				q.team = GetTeamNum(unitH);
				q.isPlayerHoppedIn = IsPlayer(unitH);
				q.currentCmd = GetCurrentCommand(unitH);
				q.currentTarget = GetCurrentWho(unitH);
				for(int f = 0; f < m_NumFighters; ++f)
					if(m_Fighter[f] == unitH) { q.resupplying = m_HuntRepairSpot[f] != 0; break; }
				char cls[64] = {};
				GetObjInfo(unitH, Get_GOClass, cls);
				q.role = RoleForClass(cls);
				if(q.currentCmd == CMD_GO)
				{
					const Vector goal = GetCurrentCommandWhere(unitH);
					q.commandPosition = {goal.x, goal.y, goal.z};
					q.commandPositionKnown = true;
				}
				Vector p(0, 0, 0);
				GetPosition(unitH, p);
				q.pos = { p.x, p.y, p.z };
				q.targetAlive = (targetH != 0) && IsAround(targetH) && IsAlive2(targetH);
				if(q.targetAlive)
				{
					q.targetRelationKnown = true;
					q.targetAllied = GetTeamNum(targetH) == q.team || IsTeamAllied(q.team, GetTeamNum(targetH));
					const Vector target = GetPosition(targetH);
					q.targetPosition = {target.x, target.y, target.z};
				}
				const auto *queue = m_Waypoints.Find(unitH);
				const int scanEvery = TPS > 4 ? TPS / 4 : 1;
				if(queue && queue->count > 0 && q.role == UNIT_COMBAT && !queue->engagedTarget &&
					(queue->nodes[0].kind == WP_PATROL || queue->nodes[0].kind == WP_FORMATION_ATTACK ||
					(queue->nodes[0].kind == WP_ATTACK && queue->nodes[0].target == 0)) &&
					(!queue->headDispatched || m_TurnCounter - queue->lastScanTick >= scanEvery))
				{
					q.scannedForEnemy = true;
					const bool armed = GetMaxAmmo(unitH) <= 0.0f || GetAmmo(unitH) > 0.08f || m_Heal.FieldMedic(unitH);
					const Handle enemy = armed ? GetNearestEnemy(unitH, true, false, 180.0f) : 0;
					// Only craft and buildings: a team's spawn point, pod or nav is
					// "alive" with a team too, and a fight with it never ends (T-839).
					if(enemy && IsAlive2(enemy) && (IsCraftOrPerson(enemy) || IsBuilding(enemy)) && GetTeamNum(enemy) != q.team &&
						!IsTeamAllied(q.team, GetTeamNum(enemy)) && IsVisibleTo(enemy, q.team)) q.nearbyEnemy = enemy;
				}
				else if(queue && queue->count > 0 && q.role == UNIT_COMBAT && !queue->engagedTarget &&
					queue->reactiveMove && queue->nodes[0].kind == WP_FORMATION_MOVE)
				{
					const int shotMs = (int)(GetLastEnemyShot(unitH) * 1000.0f);
					if(shotMs > queue->reactiveShotMs)
					{
						m_Waypoints.SetReactiveMove(unitH, true, shotMs);
						const bool armed = GetMaxAmmo(unitH) <= 0.0f || GetAmmo(unitH) > 0.08f || m_Heal.FieldMedic(unitH);
						Handle shooter = armed ? GetWhoShotMe(unitH) : 0;
						char scls[64] = "";
						if(shooter && GetObjInfo(shooter, Get_GOClass, scls) && strcmp(scls, "CLASS_PERSON") == 0)
						{
							const Handle nonPilot = GetNearestEnemy(unitH, true, false, 180.0f);
							if(nonPilot && IsAlive2(nonPilot) && (IsCraftOrPerson(nonPilot) || IsBuilding(nonPilot)) &&
								GetTeamNum(nonPilot) != q.team && !IsTeamAllied(q.team, GetTeamNum(nonPilot)) && IsVisibleTo(nonPilot, q.team))
								shooter = nonPilot;
						}
						if(shooter && IsAlive2(shooter) && (IsCraftOrPerson(shooter) || IsBuilding(shooter)) &&
							GetTeamNum(shooter) != q.team && !IsTeamAllied(q.team, GetTeamNum(shooter)))
							q.nearbyEnemy = shooter;
					}
				}
				if(queue && queue->count > 0 && IsFormationLeg(queue->nodes[0].kind))
					q.arrivalRadius = vrv::formation::kArrivalRadius;
				return q;
			}, dispatches, 64);

		// Why an order ended before its goal, in VRV.log (T-837: Q worked on
		// one craft and did nothing on another). At most 64 lines a mission.
		{
			static int logged = 0;
			if(m_TurnCounter < 2 * TPS) logged = 0;
			WaypointPlanner::Drop drops[WaypointPlanner::kMaxDrops];
			const int nDrops = m_Waypoints.TakeDrops(drops, WaypointPlanner::kMaxDrops);
			for(int i = 0; i < nDrops && GetCurWorld() == 0 && logged < 64; ++i, ++logged)
			{
				const WaypointPlanner::Drop &d = drops[i];
				char odf[64] = "?";
				if(!IsAround(d.unit) || !GetObjInfo(d.unit, Get_CFG, odf)) strcpy_s(odf, "?");
				const char *why = d.reason == WaypointPlanner::DROP_NATIVE ? "another order took it" :
					d.reason == WaypointPlanner::DROP_IDLE ? "it stayed idle after the order was sent 3 times" :
					d.reason == WaypointPlanner::DROP_STALL ? "no progress for 6 s" : "it left the order (hopped in, changed team or is static)";
				VrvLog("Satellite order: %s %d dropped at turn %d, %s (command %d, sent %d, role %d)",
					odf, d.unit, m_TurnCounter, why, d.command, d.expected, static_cast<int>(d.role));
			}
		}

		for(int i = 0; i < nDisp; ++i)
		{
			const WaypointDispatch &d = dispatches[i];
			if(d.unit == 0 || !IsAround(d.unit) || !IsAlive2(d.unit) || IsPlayer(d.unit)) continue;
			switch(d.op)
			{
			case WP_EXEC_GOTO_POS:
				NoteVrvGoto(d.unit, d.pos);
				Goto(d.unit, Vector(d.pos.x, TerrainFindFloor(d.pos.x, d.pos.z), d.pos.z), kPLAYER_PRIORITY);
				break;
			case WP_EXEC_ATTACK_OBJ:
				if(d.target != 0 && IsAround(d.target)) Attack(d.unit, d.target, kPLAYER_PRIORITY);
				break;
			case WP_EXEC_DEFEND_OBJ:
				if(d.target != 0 && IsAround(d.target)) Defend2(d.unit, d.target, kPLAYER_PRIORITY);
				break;
			case WP_EXEC_FOLLOW_OBJ:
				if(d.target != 0 && IsAround(d.target)) Follow(d.unit, d.target, kPLAYER_PRIORITY);
				break;
			case WP_EXEC_STOP:
				Stop(d.unit, kPLAYER_PRIORITY);
				break;
			case WP_EXEC_SCAVENGE_POS:
				SetCommand(d.unit, CMD_SCAVENGE, kPLAYER_PRIORITY, 0,
					Vector(d.pos.x, TerrainFindFloor(d.pos.x, d.pos.z), d.pos.z));
				break;
			case WP_EXEC_SERVICE_OBJ:
				if(d.target != 0 && IsAround(d.target)) Service(d.unit, d.target, kPLAYER_PRIORITY);
				break;
			case WP_EXEC_GUARD_POS:
				Defend(d.unit, kPLAYER_PRIORITY);
				break;
			default:
				break;
			}
		}

		if(GetCurWorld() == 0)
		{
			// Visual overlay publishing is presentation-only. One scheduler
			// serves the periodic rebuild and command-triggered requests; its
			// exact wall-clock interval coalesces a catch-up burst into one
			// publication and never exceeds the configured Paths rate.
			const std::uint64_t nowUs = vrv::motion::Trace::Now();
			if(vrv::satrts::PathRefreshDue(TPS, m_TurnCounter, nowUs))
			{
				vrv::motion::Scope overlay(vrv::motion::Phase::OverlayPublish, 0, m_TurnCounter);
				PublishOrderVisuals(localTeam);
			}
		}
	}
}

static bool UnitCarriesArcCannon(Handle h)
{
	for(int w = 0; w < 5; ++w)
	{
		char odf[64] = "";
		if(!GetObjInfo(h, static_cast<ObjectInfoType>(Get_Weapon0ODF + w), odf) || !odf[0])
			continue;
		if(vrv::arcnomorph::IsArcWeaponOdf(odf))
			return true;
		const CachedODFInfo *info = GetCachedODFInfo(odf);
		for(int c = 0; (info != NULL) && info->exists && (c < info->numClassLabels); ++c)
			if(vrv::arcnomorph::IsArcWeaponOdf(info->classChain[c]))
				return true;
	}
	return false;
}

void UnitOrders::EnforceArcNoMorph(int TPS)
{
	(void)TPS;
	if(GetCurWorld() != 0)
		return;
	static std::vector<Handle> all;
	if(!vrv::worldindex::CopyHandles(all, [](size_t &c, Handle *p) { return GetAllGameObjectHandles(c, p); }))
	{
		m_ArcNoMorph.Reset();
		return;
	}
	std::sort(all.begin(), all.end(), [](Handle a, Handle b) {
		const unsigned sa = static_cast<unsigned>(a) & 0xfffffu, sb = static_cast<unsigned>(b) & 0xfffffu;
		return (sa != sb) ? (sa < sb) : (a < b);
	});
	m_ArcNoMorph.Prune([](int h) { return h != 0 && IsAround(h) && IsAlive2(h); });

	for(Handle h : all)
	{
		if(!h || !IsAround(h) || !IsAlive2(h))
			continue;
		char cls[64] = "";
		if(!GetObjInfo(h, Get_GOClass, cls))
			continue;
		const bool isMorph = IsClass(cls, "CLASS_MORPHTANK");
		if(!isMorph)
			continue;
		const bool isPlayer = IsPlayer(h);
		const bool hasArc = !isPlayer && HasPilot(h) && UnitCarriesArcCannon(h);
		const int team = GetTeamNum(h);
		const int cmd = GetCurrentCommand(h);
		const Handle who = GetCurrentWho(h);
		const Vector where = (cmd == CMD_GO) ? GetCurrentCommandWhere(h) : Vector(0.0f, 0.0f, 0.0f);
		const int priority = IsHumanTeam(team) ? kPLAYER_PRIORITY
			: ((cmd == CMD_ATTACK || cmd == CMD_GO || cmd == CMD_MORPH_SETDEPLOYED) ? 1 : 0);

		vrv::arcnomorph::PendingOrder resume{};
		const vrv::arcnomorph::Action act = m_ArcNoMorph.Step(
			h, isMorph, isPlayer, hasArc,
			IsDeployed(h), IsDeploying(h),
			cmd, who, where.x, where.y, where.z, priority, resume);

		if(act == vrv::arcnomorph::ActionForceUnmorph)
		{
			SetCommand(h, CMD_MORPH_SETUNDEPLOYED, priority);
		}
		else if(act == vrv::arcnomorph::ActionUnlock)
		{
			SetCommand(h, CMD_MORPH_UNLOCK, priority);
		}
		else if(act == vrv::arcnomorph::ActionResumeOrder && resume.active)
		{
			const int p = IsHumanTeam(team) ? kPLAYER_PRIORITY : resume.priority;
			if(resume.cmd == CMD_ATTACK && resume.who != 0 && IsAround(resume.who) && IsAlive2(resume.who))
				Attack(h, resume.who, p);
			else if(resume.cmd == CMD_GO && std::isfinite(resume.x) && std::isfinite(resume.z))
				Goto(h, Vector(resume.x, TerrainFindFloor(resume.x, resume.z), resume.z), p);
			else if(resume.cmd == CMD_FOLLOW && resume.who != 0 && IsAround(resume.who) && IsAlive2(resume.who))
				Follow(h, resume.who, p);
			else if(resume.cmd == CMD_DEFEND && resume.who != 0 && IsAround(resume.who) && IsAlive2(resume.who))
				Defend2(h, resume.who, p);
			else if(resume.cmd == CMD_HUNT)
				SetCommand(h, CMD_HUNT, p);
		}
	}
}

void UnitOrders::UpdateIdleAutoDefend(int TPS)
{
	if(GetCurWorld() != 0 || !m_ReactiveGoto || TPS <= 0 ||
		!vrv::hostpolicy::SessionEffective(vrv::hostpolicy::TacticalOrders))
		return;
	static std::vector<Handle> all;
	if(!vrv::worldindex::CopyHandles(all, [](size_t &c, Handle *p) { return GetAllGameObjectHandles(c, p); })) return;
	std::sort(all.begin(), all.end(), [](Handle a, Handle b) {
		const unsigned sa = static_cast<unsigned>(a) & 0xfffffu, sb = static_cast<unsigned>(b) & 0xfffffu;
		return (sa != sb) ? (sa < sb) : (a < b);
	});

	m_IdleDefend.BeginSweep();
	for(Handle h : all)
	{
		if(!h || !IsAround(h) || !IsAlive2(h) || IsPlayer(h) || !IsCraftButNotPerson(h) || !HasPilot(h))
			continue;
		const int team = GetTeamNum(h);
		if(team <= 0 || !IsHumanTeam(team)) continue;
		char cls[64] = "";
		if(!GetObjInfo(h, Get_GOClass, cls)) continue;
		const bool isTurret = IsClass(cls, "CLASS_TURRETTANK");
		const bool isCombat = !isTurret && IsFighterClass(cls);
		if(!isTurret && !isCombat) continue;

		const int cmd = GetCurrentCommand(h);
		bool idleEligible = false;
		if(isCombat)
		{
			idleEligible = !m_Defense.HasJob(h) && !m_Hunt.HasJob(h) && !m_Waypoints.HasActiveQueue(h) &&
				(cmd == CMD_NONE || cmd == CMD_STOP || cmd == CMD_DEFEND);
		}
		else
		{
			// Mobile turrets: idle when free on CMD_NONE/STOP/DEFEND/DEPLOY, OR when
			// stationed on a long-captured backline pool with zero combat activity.
			idleEligible = !m_Hunt.HasJob(h) && !m_Waypoints.HasActiveQueue(h) &&
				(cmd == CMD_NONE || cmd == CMD_STOP || cmd == CMD_DEFEND || cmd == CMD_DEPLOY || cmd == CMD_HUNT);
		}
		const Vector pos = GetPosition(h);
		const float shot = GetLastEnemyShot(h);
		const Handle nearEnemy = idleEligible ? GetNearestEnemy(h, true, false, vrv::idledefend::kSafeRadius) : 0;
		const bool safe = (nearEnemy == 0);
		if(!m_IdleDefend.Observe(h, pos.x, pos.z, shot, idleEligible, safe, m_TurnCounter, TPS))
			continue;

		if(isCombat)
		{
			if(m_Defense.StartDefend(h))
			{
				VrvLog("Idle Auto-Defend: combat unit %d idle in safety 5 min -> Defend", h);
			}
		}
		else
		{
			if(m_Defense.RelocateIdleTurret(h, vrv::orders::TeamValue(team,17,m_DefendDeepness)))
			{
				m_IdleDefend.ResetUnit(h, m_TurnCounter, 60, TPS);
				VrvLog("Idle Auto-Defend: turret %d quiet in safety 5 min -> Defend", h);
			}
			else
			{
				// Already on the best available post; recheck after 60 s instead of thrashing.
				m_IdleDefend.ResetUnit(h, m_TurnCounter, 60, TPS);
			}
		}
	}
	m_IdleDefend.EndSweep();
}

void UnitOrders::PublishOrderVisuals(int localTeam)
{
	using namespace vrv::satrts;
	PoolOrderCue pools[MAX_SCAVS];
	int poolCount = 0;
	for(int s = 0; s < m_NumScavs; ++s) {
		const Handle scav = m_Scav[s];
		if(!scav || !IsAround(scav) || !IsAlive2(scav) || IsDeployed(scav)) continue;
		const int team = GetTeamNum(scav);
		if(team <= 0 || (team != localTeam && !IsTeamAllied(team, localTeam))) continue;
		const int command = GetCurrentCommand(scav);
		const Handle who = GetCurrentWho(scav);
		const int assigned = m_ScavPool[s];
		const Handle reserved = assigned >= 0 && assigned < m_NumPools ? m_Pool[assigned] : 0;
		if(reserved && IsAround(reserved) && (!who || who == reserved) &&
			(command == CMD_GO || command == CMD_DEPLOY || command == CMD_UNDEPLOY)) {
			pools[poolCount++] = {scav, reserved};
			continue;
		}
		if(m_Waypoints.HasActiveQueue(scav)) continue;
		if(command != CMD_DEPLOY && command != CMD_GO) continue;
		const Vector where = GetCurrentCommandWhere(scav);
		Handle closest = 0;
		float best = 144.0f;
		for(int p = 0; p < m_NumPools; ++p) {
			const Handle pool = m_Pool[p];
			if(!pool || !IsAround(pool)) continue;
			if(pool == who) { closest = pool; break; }
			if(who || command != CMD_DEPLOY) continue;
			const Vector pos = GetPosition(pool);
			const float distance = vrv::formation::DistanceSq({where.x, where.y, where.z}, {pos.x, pos.y, pos.z});
			if(distance < best) { closest = pool; best = distance; }
		}
		if(closest) pools[poolCount++] = {scav, closest};
	}
	PublishPoolOrders(pools, poolCount);
	PublishOverlayState(m_Waypoints, localTeam);
}

bool UnitOrders::TransferWaypoints(bool Loading)
{
	using namespace vrv::satrts;
	int qCount = Loading ? 0 : m_Waypoints.TrackedUnitCount();
	if(!TransferOrderState(Loading, &qCount, 1) || qCount < 0 || qCount > WaypointPlanner::kMaxTrackedUnits)
		return false;
	if(Loading)
	{
		m_Waypoints.Reset();
	m_ArcNoMorph.Reset();
		m_Waypoints.SetTrackedUnitCount(qCount);
	}
	for(int i = 0; i < qCount; ++i)
	{
		UnitQueue *slot = m_Waypoints.MutableTrackedSlot(i);
		if(!slot) return false;
		int header[6] = {};
		if(!Loading)
		{
			header[0] = slot->unit;
			header[1] = slot->team;
			header[2] = slot->count;
			header[3] = slot->headDispatched ? 1 : 0;
			header[4] = slot->dispatchTick;
			header[5] = slot->lastProgressTick;
		}
		if(!TransferOrderState(Loading, header, 6)) return false;
		if(Loading)
		{
			if(header[2] < 0 || header[2] > WaypointPlanner::kMaxWaypoints || header[1] < 0 || header[1] >= MAX_TEAMS)
				return false;
			slot->unit = header[0];
			slot->team = header[1];
			slot->count = header[2];
			slot->headDispatched = (header[3] != 0);
			slot->dispatchTick = header[4];
			slot->lastProgressTick = header[5];
		}
		if(!TransferOrderState(Loading, &slot->lastDistSq, 1) || !std::isfinite(slot->lastDistSq))
			return false;
		for(int n = 0; n < slot->count; ++n)
		{
			int nodeInts[2] = { static_cast<int>(slot->nodes[n].kind), slot->nodes[n].target };
			float nodePos[3] = { slot->nodes[n].pos.x, slot->nodes[n].pos.y, slot->nodes[n].pos.z };
			if(!TransferOrderState(Loading, nodeInts, 2) || !TransferOrderState(Loading, nodePos, 3))
				return false;
			if(Loading)
			{
				if(nodeInts[0] < WP_MOVE || nodeInts[0] > WP_FORMATION_ATTACK) return false;
				if(!std::isfinite(nodePos[0]) || !std::isfinite(nodePos[1]) || !std::isfinite(nodePos[2])) return false;
				slot->nodes[n].kind = static_cast<WaypointKind>(nodeInts[0]);
				slot->nodes[n].target = nodeInts[1];
				slot->nodes[n].pos = { nodePos[0], nodePos[1], nodePos[2] };
			}
		}
	}

	SelectionController &groups = Groups();
	for(int s = 1; s <= SelectionController::kMaxGroupSlots; ++s)
	{
		SelectionController::ControlGroup *g = groups.MutableGroup(s);
		if(!g) return false;
		int meta[2] = { g->bound ? 1 : 0, g->count };
		if(!TransferOrderState(Loading, meta, 2)) return false;
		if(Loading)
		{
			if(meta[1] < 0 || meta[1] > SelectionController::kMaxUnitsPerGroup) return false;
			g->bound = (meta[0] != 0) && (meta[1] > 0);
			g->count = meta[1];
		}
		if(g->count > 0 && !TransferOrderState(Loading, g->handles, g->count))
			return false;
	}
	return true;
}

bool UnitOrders::TransferArmoryScouts(bool Loading)
{
	return m_ArmoryScouts.TransferState(Loading,[Loading](int* data,int count){return Loading?Read(data,count):Write(data,count);});
}
