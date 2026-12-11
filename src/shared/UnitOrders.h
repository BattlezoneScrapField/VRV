#ifndef UNIT_ORDERS_H__
#define UNIT_ORDERS_H__

#include <ScriptUtils.h>
#include "HuntTactics.h"
#include "TacticalOrder.h"
#include "MotionTrace.h"
#include "ArmoryScouts.h"
#include "IdleAutoDefend.h"
#include "ArcNoMorph.h"
#include "AutoBuildOpening.h"
#include "AutoBuildLoadout.h"
#include "EngineParallelScrap.h"

#include "HealAll.h"
#include "JetBoost.h"
#include "AiJet.h"
#include "PocketService.h"
#include "ScrapRestore.h"
#include "CombatEvents.h"
#include "MdmState.h"
#include "ShieldCore.h"
#include "HostPolicy.h"
#include "Untouchable.h"
#include <map>
#include "UnitDefense.h"
#include "EditorKey.h"
#include "SatelliteRts.h"

namespace vrv { namespace satrts { struct HostOrderRequest; } }

// Stamped by build.cmd from VERSION; "dev" for an ad-hoc compile.
#ifndef VRV_VERSION_STR
#define VRV_VERSION_STR "dev"
#endif

// VRV's extra unit orders, given through the engine's Hunt command (command
// panel; VRV's AI overrides turn canHunt on, tools/New-AiOverrides.ps1):
//
// - Combat craft hunt by themselves (the AttachWingman AI process), but the
//   game's Hunt heads for a target it picked and drives past enemies on the
//   way. Every second a fighter on Hunt (any team, network games too) looks
//   all around itself: an enemy within kHUNT_SCAN_RANGE that is not its
//   target, and is clearly closer than the target, gets an Attack; when that
//   enemy is dead (or the unit idles) it goes back to Hunt. Another order
//   from the player ends it. Saved with SaveTail().
// - A scavenger told to Hunt ("Find Pool") drives to a free scrap pool,
//   preferring one with no enemy near it, and deploys on it. Scavengers
//   ordered together each get their own pool, nearest pairs first. A pool is
//   free when no extractor or deployed scavenger stands on it and no other
//   scavenger is on its way there. A scavenger that circles its pool deploys
//   where it is; one that has not deployed after kGIVE_UP_SECONDS tries the
//   next pool. Scavengers left without a pool scavenge instead (no message).
//   Orders use priority 0 so the player keeps control.
// - Scavenger autonomy (human teams; local Esc settings or MP defaults): a
//   scavenger never stands about unless told to (Hold). Every few seconds
//   each team sends one scavenger that is scavenging or idle to a free pool
//   within kAUTO_POOL_RANGE that has no enemy near it and is not near an
//   enemy base: of all such pairs the nearest, a healthy scavenger before a
//   hurt one (none below kAUTO_DEPLOY_HEALTH); the deploy itself is a Find
//   Pool job. A pool it could not deploy on is left alone for a while. An
//   idle scavenger scavenges; one that is idle again soon after (no scrap
//   left), or that has not moved for kSCAVENGE_STUCK_SECONDS on Scavenge,
//   drives home to the recycler and scavenges again from there now and
//   then. A scavenger below the repair health goes to a service pod or
//   the service bay (when the team has one), then back to what it did.
// - Hunt refresh (human teams): a unit on Hunt that the game
//   leaves idle hunts again after kHUNT_IDLE_SECONDS. One that stands on
//   Hunt (assault and rocket tanks: their AI process does not hunt) is
//   hunted for by VRV: an Attack on the nearest enemy on the map, the next
//   one after the kill, closer enemies met on the way first.
// - Quiet auto units (local games): every VRV order is a line on the radio
//   (priority 0 talks as a player's order; SetVerbose only silences
//   priority 1, which takes the unit out of the player's hands). Unless
//   Settings::Talkative, VRV gives fewer orders: Defend guards and pickets
//   take their place once instead of patrolling, idle scavengers at home
//   try to scavenge again less often. The attack and kill reports of every
//   combat craft are silent in VRV's ODF copies (tools/New-AiOverrides.ps1),
// - Auto Service Pod (key 9 on a selected recycler; local games and a sole
//   MPI host): switches the local team's recycler to build a Service Pod (its
//   build item with classLabel "servicepod") every Settings::PodSeconds,
//   while it is deployed and idle, the team has the scrap and fewer than
//   kMAX_AUTO_PODS pods lie near the recycler, and the player has nothing
//   selected (Build and CMD_DONE at priority 1, as AutoBuild). In MPI the UI
//   world validates the visible row and passes the request to the simulation
//   instance through PodToggleRequest(); older bindings may still set
//   options.instant.bool23, which the local loop reads.
// - New units (all human teams): a craft built after
//   the start starts its VRV job kNEW_UNIT_SECONDS later unless the player
//   ordered it first (it still has the command the game gave it when it
//   was built, or none; a new scavenger scavenges by itself; one driving
//   out of its factory on the game's Go To starts when it is out): scavengers
//   Find Pool (else they scavenge), service
//   trucks Heal All, turrets the New turrets job, combat craft Defend or
//   Hunt (artillery Defend), as Settings::NewUnits says. With StackGroups it
//   also joins the first group of its own type that has room
//   (SetBestGroup), instead of taking a group of its own. The starting
//   force (all but the player and the scavengers, which scavenger autonomy
//   sends) takes its job the same way at the start (QueueStartingUnit), so
//   the player has only the recycler to deploy.
// - AutoBuild at Cap (local games, the local team; Esc > VRV Orders): when
//   the team's scrap is full (GetMaxScrap), independently selected recycler
//   and factory items alternate, starting with the highlighted producer.
//   An unavailable/busy producer yields to the other; native builds can run
//   in parallel. Each makes its chosen build item (buildItem1..9 of its ODF, not a
//   building), while the producer is idle: the producer builds it itself
//   (Build and CMD_DONE at priority 1, AutoBuildStep; only while the player
//   has nothing selected, as a Build takes the selection away), paying as it
//   always does, and the unit drives out of it. Then, at Cap again, the next one.
//   The menu has a row of
//   items for each producer and shows their names (the player's race):
//   kRECYCLER_NAME_STRINGS and kFACTORY_NAME_STRINGS, filled while the game
//   runs, as the game stands still in the Esc menu. A wait set on the page
//   (vrv.orders.builddelay, 0..60 s) holds the capped builds until the scrap
//   has been full that long, so the player can keep it for a chosen item;
//   0 spends it at once.
// - Settings (Esc > VRV Orders in Instant Action, SetMenuOptions; other
//   games keep the defaults): scavenger autonomy on/off
//   (options.instant.bool20, 0 = on), the repair health in percent (bool21),
//   the auto pod interval in seconds (bool22), new units Defend / Hunt /
//   Off / Secure Pools (bool24: 0 / 1 / 2 / 3), group stacking (bool25, 0 = on) and
//   talkative auto units (bool27, 1 = on) and AutoBuild (vrv.orders.buildpriority,
//   buildrecycleritem, buildfactoryitem; bool28 mirrors the old primary choice); bool26 is
//   1 once a game wrote them (a fresh profile gets the defaults). A new
//   game takes VRV-preferences.txt values (Factory 3 Tank when unset), a loaded one its own; the menu shows the
//   game's values and changes apply at once (polled once a second). The
//   repair health also applies to Defend units (UnitDefense::SetRepairRatio).
// - A service truck told to Hunt ("Heal All"): a medic of the team's
//   combat craft, or it repairs the base (HealAll.h; settings on their own
//   page, Esc > VRV Orders > Heal All).
// - Reactive Go To (SetReactiveGoto): a combat craft or
//   turret of a human team on a Go To order (Space, or Go To Nav on
//   line 2, which goes to the nav beacon as a target) that an enemy shoots
//   first drops the order and attacks that enemy. Ctrl+Space (bound by
//   tools/New-KeyBindings.ps1: it sets options.instant.bool31, then gives the
//   usual Space order) marks the selected units' Go To as forced: they drive
//   on as before. The order is what gets marked (Go To orders given right
//   after the key), as the game clears the selection with the order; a
//   new plain Go To clears the mark. A Go To Nav given with Ctrl, either
//   way round (Ctrl+2 then the nav, or 2 then Ctrl with the nav's number),
//   is forced too: the game's bindings never see Ctrl with a number key, so
//   the DLL reads Ctrl from Windows (GetAsyncKeyState; local games only)
//   and forces a Go To Nav that comes within kCTRL_NAV_SECONDS of Ctrl. When the fight is over (the enemy is
//   dead, or the unit got kRESUME_LEASH away from where it turned), it
//   drives on to its Go To, answering every attacker on the way the same
//   way. The key sets an
//   existing engine variable instead of a mission command: a command made
//   with IFace_CreateCommand outlives the mission, and making it again in
//   the next mission aborts the game ("already exists"). The forced modifiers
//   are local-only; ordinary reactive Go To uses synchronized world state.
// - Defend and Defend Pools: UnitDefense.h. Defend is key 7 and Secure Pools
//   is key 8 (local games): the bindings (tools/New-KeyBindings.ps1) set
//   options.instant.bool30 and bool29, read and cleared here; the local player's
//   selected craft start Defend or Secure Pools. Undeployed recyclers offer
//   explicit AutoDeploy on key 4; other units keep stock Hold.
//   The command panel stays the engine's.
// - Command panel log (local games): the panel's lines for the selected
//   unit go to VRV.log once per unit type and layout ("Panel ivtank_vsr:
//   1 Attack | 2 Go To | ..."), so slot numbers are known from play.
//
// Autonomy, Hunt refresh, pickup and group recovery run on all human teams.
// Selection keys, hardware modifiers, live menu settings and auto builds are local.
// Runtime state is versioned after VRV 0.0.1 data (SaveTail), so old saves keep
// loading. Turrets on Hunt are Defend Pools (UnitDefense), never hunters.
class UnitOrders
{
public:
	enum { MAX_POOLS = 128, MAX_EXTRACTORS = 128, MAX_SCAVS = 64, MAX_TRUCKS = 32, MAX_FIGHTERS = 128 };

	UnitOrders(void);
	~UnitOrders(void);
	void Init(void);

	void AddObject(Handle h, const char *ObjClass);
	// A pilot of a human team is getting into an empty craft (mission
	// PreGetIn, world 0). The game then moves the craft to its own first
	// empty group (T-785); the next look puts it back (RegroupBoarded).
	void NoteBoarding(Handle Pilot, Handle Craft);
	void Execute(int TPS);

	// Enables world-state automation; local input is separately guarded by
	// IsNetworkOn(). The integer stays in its original saved-layout position.
	void SetReactiveGoto(bool On) { m_ReactiveGoto = On ? 1 : 0; }
	// The settings come from and show in the Esc menu (Instant Action).
	void SetMenuOptions(bool On) { m_MenuOptions = On; }
	// Talkative: units report VRV's orders on the radio too (UnitRadio).
	bool Talkative(void) const;
	bool Shift4JustPressed(void) const { return (m_TurnCounter > 0) && (m_Shift4Turn == m_TurnCounter); }
	// IncludeOwner=false asks only this controller, excluding external owners.
	bool IsAutonomousOrder(Handle h, int Cmd, Handle Who, bool IncludeOwner = true) const;
	bool SilentHuntOrder(Handle h,int Cmd,Handle Who) const { return m_Hunt.Destroying(h) && m_Hunt.Owns(h,Cmd,Who); }
	// A computer turret on the base's Defend posts (AiDispatch hands them
	// over), Deepness 10..100 % as the player's Defend; and whether h holds
	// a Defend job.
	bool StartComputerTurret(Handle h, int Deepness) { return m_Defense.StartBaseTurret(h, Deepness, true); }
	// ... or on Secure Pools, as the player's Shift+6 (the side mode).
	bool StartComputerSecure(int Team, Handle h) { return m_Defense.StartSecureTurrets(Team, &h, 1, NULL, 0) > 0; }
	bool HasDefendJob(Handle h) const { return m_Defense.HasJob(h); }
	bool EscapeCommand(unsigned long CRC);
	// Shields (ShieldCore.h): a hit of Damage on Victim, in World, takes from
	// its shield first (the mission's PreDamage); what goes on to the hull.
	// Script: damage a script deals, which the shield leaves alone.
	float ShieldDamage(int World, Handle Victim, float Damage, bool Script);
	void RefreshEscape(void); // local presentation observer; independent of cached native events
	// Simulation entry point for a fully captured/authorized command. Does not
	// read local selection, hardware, interface values or profile settings.
	// The caller owns sender authorization and common-turn delivery. This does
	// not enable an MPI adapter; mode/repair policy must be supplied explicitly.
	int StartHuntOrder(int Team, const std::vector<Handle> &Units, int Mode, int TPS, int RepairPercent);
	int StartDefendOrder(int Team, const std::vector<Handle> &Units, int Deepness = 100);
	int StartSecureOrder(int Team, const std::vector<Handle> &Units, int Mode, int TurretShare);
	int StartRoleOrder(int Team, const std::vector<Handle> &Units, int Role, int TurretShare = 50, int MedicMode = 0);
	int ApplyTacticalOrder(const VrvOrders::Command &Command, int TPS);
	// Local UI input capture and lockstep application are separate. The
	// local bridge is enabled only for a sole host; multi-client transport must
	// supply the same explicit simulation calls through the MPI intent journal.
	void PollTacticalInput(bool UiEvent = false);
	bool NativeCommandKey(int Key);
	bool ToggleImmediateBuild(void);
	void ApplyTacticalInput(int TPS);
	// AutoDeploy's recyclers ordered two turns after the press (T-488).
	void IssueAutoDeploys();
	void PollNetworkOptions();
	void ApplyNetworkOrders(int TPS);
	void PollForcedGoto();
	bool TransferScoutOrders(bool Loading);
	bool TransferScopedRules(bool Loading);
	bool TransferSecureNav(bool Loading);
	void NetworkAutomationStep(int TPS);
	bool TransferNetworkOrders(bool Loading);
	static void ClearTacticalInput(bool InterfaceReady = true);

	// Esc > VRV Orders.
	struct Settings
	{
		int ScavAuto;      // 1: scavenger autonomy on
		int RepairPercent; // 1..50: below this health go for repair
		int PodSeconds;    // 5..15: auto Service Pod interval
		int NewUnits;      // NEW_*: the job a newly built unit starts
		int StackGroups;   // 1: a new unit joins a group of its own type
		int Talkative;     // 1: units on VRV jobs talk on the radio as usual
	};
	enum { NEW_DEFEND, NEW_HUNT, NEW_OFF, NEW_SECURE };
	// Esc > VRV Orders: the job a newly built turret starts (unless NEW_OFF).
	enum { NEW_TURRET_DEFEND, NEW_TURRET_POOLS, NEW_TURRET_SECURE };

	bool Save(bool missionSave);
	bool Load(bool missionSave);
	bool PostLoad(bool missionSave);
	// State added after VRV 0.0.1, saved last in the mission data so its
	// saves still load (CpuDirector::SaveTail).
	bool SaveTail(bool missionSave);
	bool LoadTail(bool missionSave);
	// The loaded tail is HNTD or HNTE: AiDispatch::LoadApcs() reads the block after it.
	bool ApcTailFollows(void) const { return m_ApcTailFollows; }
	// Esc > VRV Heal All: the APC ground wait after a drop. The mission value
	// lives in AiDispatch's APC block; CpuDirector hands it over both ways.
	int ApcWaitSeconds(void) const { return m_ApcWaitSeconds; }
	// Easy computers (Instant Action): a marker on the nearest service pod
	// while the player's own craft is badly hurt (UpdatePodHint).
	void SetPodHint(bool On) { m_PodHintOn = On; }
	void SetApcWaitSeconds(int Seconds) { m_ApcWaitSeconds = Seconds; }
	// Chillzone (T-493): new units, the map's and the spawners', take no job
	// (they still join groups) and scavengers no autonomy; the mission holds
	// the map's. Set from the map's .inf on every machine.
	void SetLeaveNewUnits(bool On) { m_LeaveNewUnits = On; }
	// Another controller that gives this side's units orders of its own (the
	// APCs of AiDispatch): its orders count as autonomous for the radio.
	typedef bool (*OrderOwner)(const void *Owner, Handle h, int Cmd, Handle Who);
	void SetOrderOwner(OrderOwner Check, const void *Owner) { m_OwnerCheck = Check; m_Owner = Owner; }
	using AirRaidHandler=int (*)(void*,int,const std::vector<Handle>&);
	void SetAirRaidHandler(AirRaidHandler handler,void* owner) {m_AirRaidHandler=handler;m_AirRaidOwner=owner;}
	bool PostLoadTail(bool missionSave);

private:
	int FindPool(Handle Scav) const;
	bool PoolTaken(int p, Handle ExceptScav) const;
	void SendToPool(int s, int p);
	void AssignPools(void);
	void UpdateScav(int s, int TPS);
	void UpdateFighter(int f, int TPS);
	void HeavyMoveFire();
	bool UpdateFighterFight(int f, int Command, int TPS);
	void ResumeGoto(int f);
	void UpdateHunter(int f, int TPS);
	bool UpdateBaseReturn(int f);
	bool UpdateFighterResupply(int f, int TPS);
	bool HuntLookAround(int f, Handle Current);
	bool HuntStands(int f, int TPS);
	bool HuntNearest(int f);
	void LogPanel(void);
	void UpdateCommandPanel(bool UiEvent = true);
	void UpdateBuildProgress();
	void PanelKey(int Key, int TPS);
	void HuntSelected(int TPS);
	void RoleOrderSelected(int TPS);
	void AdoptHunts(int TPS);
	void DefendSelected(int TPS);
	void SecureSelected(int TPS);
	void ScavAutonomy(int TPS);
	bool ScavRepair(int s, int TPS);
	void ScavIdle(int s, int TPS, bool Stuck);
	bool NeedScrapKeeper(int Team, Handle Exclude, int TPS) const;
	int KeepScrapNearBase(int Team, const bool *Idle, const bool *Stuck);
	void ScavResume(int s);
	void ToggleAutoPods(void);
	void AutoPods(int TPS);
	void FreeServicePods(int TPS);
	void FreeArmoryScouts(int TPS);
	void UpdateBaseNav(void);
	void Options(int TPS);
	void HealOptions(void);
	void FlushOptions(void);
	void PersistMenuPreferences(void);
	void ScreenEffects(void);
	void PlayerJets(int TPS);
	void NativePlayerJets(int TPS);
	void UpdateNativeJetSave(int Team);
	void RestoreNativeJets();
	bool TransferAiJets(bool Loading);
	bool TransferDoubleStats(bool Loading);
	bool TransferArmoryScouts(bool Loading);
	vrv::armoryscouts::State m_ArmoryScouts;
	vrv::armoryscouts::State m_ServicePods;
	void ResetTail(void);
	bool TransferRuntime(bool Loading);
	void StartNewUnits(int TPS);
	void QueueStartingUnit(Handle h, const char *ObjClass);
	bool Quiet(void) const;
	void AutoBuildStep(int TPS);
	void AutoBuildOptions(bool Initial);
	void AutoBuildDone(void);
	void AutoPodDone(void);
	int SelectedOnDone(int Team, Handle Producer, int &Selected) const;
	bool HasLiveScavenger(int Team) const;
	int CountScavengers(int Team) const;
	bool HasSquadSpace(int Team) const;
	void ShowBuildNames(void);
	Handle BuildProducer(int Team, int Kind) const;
	int RegisterFighter(Handle h, const char *ObjClass);
	void UpdatePickMeUp(int Team, int TPS);
	void RestorePreviousOrder(Handle h);
	void StackIntoSameGroup(Handle h);
	void RegroupBoarded(Handle h, int GroupBefore);
	void ConsolidateGroups(int Team);
	void UpdateAutoTarget(int Team, int TPS);
	void UpdatePodHint(int Team);
	void ClearPodHint(int Team);
	void UpdateScoutPaint(int Team, int TPS);

	float
		f_first,
		m_FighterWhereX[MAX_FIGHTERS], // destination of the Go To being watched
		m_FighterWhereZ[MAX_FIGHTERS],
		f_last;

	Handle
		h_first,
		m_Pool[MAX_POOLS],
		m_Extractor[MAX_EXTRACTORS],
		m_Scav[MAX_SCAVS],
		m_Truck[MAX_TRUCKS],       // VRV 0.1.0's Heal All, kept for its saves (HealAll::Export)
		m_TruckTarget[MAX_TRUCKS],
		m_Fighter[MAX_FIGHTERS],
		h_last;

	int
		i_first,
		m_TurnCounter,
		m_NumPools,
		m_NumExtractors,
		m_NumScavs,
		m_ScavPool[MAX_SCAVS],    // pool index it is sent to, -1 none
		m_ScavStarted[MAX_SCAVS], // turn the job started
		m_ScavTries[MAX_SCAVS],   // pools tried for this order
		m_ScavDeployOrdered[MAX_SCAVS],
		m_NumTrucks,
		m_TruckJob[MAX_TRUCKS],      // the same
		m_TruckOrder[MAX_TRUCKS],
		m_TruckNextLook[MAX_TRUCKS],
		m_ReactiveGoto,
		m_ForceUntil,                  // Ctrl+Space marks selected Go To units until this turn
		m_NumFighters,
		m_FighterInGoto[MAX_FIGHTERS], // 1 while on a Go To order, 2 while it fights and will drive on
		m_FighterForced[MAX_FIGHTERS], // 1: that Go To is forced
		m_FighterShotMs[MAX_FIGHTERS], // GetLastEnemyShot() when the Go To began (ms)
		i_last;

	// Saved by SaveTail().
	Handle m_HuntTarget[MAX_FIGHTERS];    // the enemy it left Hunt for, 0 = none
	// Saved by SaveTail() from VRV 0.0.2 on (Tail; HNT2), as raw bytes: a
	// change to this struct needs a new tag, or older saves stop loading.
	struct Tail
	{
		Settings settings;
		int scavAuto[MAX_SCAVS];      // SCAV_* job of the autonomy
		int scavIdleSince[MAX_SCAVS]; // turn it was first seen idle, -1 busy
		int scavIdleStep[MAX_SCAVS];  // IDLE_*: what an idle scavenger does next
		int scavIdleTurn[MAX_SCAVS];  // turn of the last idle order
		Handle scavRepairSpot[MAX_SCAVS];
		int scavRepairDepot[MAX_SCAVS];
		int scavRepairStarted[MAX_SCAVS];
		int scavRepairRetry[MAX_SCAVS]; // no repair trip before this turn
		int scavResumePool[MAX_SCAVS];  // the pool job a repair trip broke off, -1 none
		float scavMovedX[MAX_SCAVS];    // where it was when it last moved
		float scavMovedZ[MAX_SCAVS];
		int scavMovedTurn[MAX_SCAVS];
		int poolRetry[MAX_POOLS];       // the autonomy leaves the pool alone until this turn
		int huntOn[MAX_FIGHTERS];       // 1 while the unit is on Hunt
		int huntIdleSince[MAX_FIGHTERS];
		int podTeam;                    // auto pods: -1 new-game default pending, 0 off, >0 owning team
		int podNext;                    // turn of the next pod
		int nextAuto;                   // turn of the next autonomy pass
	} m_Tail;
	// AutoBuild at Cap; saved by SaveTail() after UnitDefense's jobs (HNT3).
	enum { AUTOBUILD_OFF, AUTOBUILD_RECYCLER, AUTOBUILD_FACTORY };
	enum { BUILD_IDLE, BUILD_QUEUED, BUILD_DONE_SENT, BUILD_BUSY };
	struct AutoBuild
	{
		int producer;   // AUTOBUILD_*: Off or the user's first producer
		int item;       // compatibility mirror of that producer's selected buildItemN
		int kind;       // the producer of the build under way
		int state;      // BUILD_*
		int stateTurn;  // turn the state began
		int checked;    // the CMD_DONE check is logged
		char odf[64];   // the unit under way
	} m_Build;
	struct NetworkAutomation {
		AutoBuild build{};
		int recycler=1,factory=3,next=2,immediate[2]={0,0};
		int podTeam=-1,podNext=0,podDone=0,podCheck=0,selected=0;
	};
	NetworkAutomation m_NetworkAuto[MAX_TEAMS]{};
	int m_NetworkCapFullTurn[MAX_TEAMS]; // HNTZ: per-team AutoBuild cap wait turn (-1 none).
	int m_AutomationTeam=0; // Temporary deterministic team context, never serialized.
	void ExchangeAutomation(NetworkAutomation& State);
	// Runtime state follows in HNT5/HNT6; menu observation fields stay local.
	Handle m_BuildNamesRecycler; // the producers whose item names the menu shows
	Handle m_BuildNamesFactory;
	int m_BuildSeen;             // the menu's value seen last
	enum { MAX_NEW_UNITS = 128 };
	Handle m_NewUnit[MAX_NEW_UNITS]; // built lately, waiting for their job
	int m_NewUnitTurn[MAX_NEW_UNITS];
	int m_NewUnitCmd[MAX_NEW_UNITS]; // the command the game gave it first, -1 not seen yet, -2 boarded (Turn = its group before)
	bool m_NewUnitStarting[MAX_NEW_UNITS]; // queued as the game's starting force (SRC-613)
	int m_NumNewUnits;
	int m_PodDoneTurn;  // the pod's CMD_DONE is due at this turn, 0 none
	bool m_PodCheck;    // log what the CMD_DONE did, at the next look
	int m_LastTPS;
	bool m_DefendSelectionAccepted = false; // feedback only; never serialized
	bool m_MenuOptions;   // settings from the Esc menu
	bool m_TailLoaded;    // m_Tail came from a save
	bool m_ApcTailFollows; // the save being loaded has the APC block (not saved)
	OrderOwner m_OwnerCheck = nullptr; // SetOrderOwner(); never saved
	const void *m_Owner = nullptr;
	AirRaidHandler m_AirRaidHandler=nullptr; // Local controller wiring, never saved.
	void* m_AirRaidOwner=nullptr;
	bool m_OptionsPrimed; // the menu shows m_Tail.settings
	int m_PreferencesSeen[98]; // local only; never placed in a raw save block
	int m_SecureMode; // HNT7, separate from historical raw settings
	Settings m_OptionsSeen;
	int m_OptionsTurn;

	// Saved by the HNT5 tail, except UI observations and keyboard modifiers.
	Handle m_FighterGotoWho[MAX_FIGHTERS]; // the Go To's target object (Go To Nav: the nav), 0 = a place
	int m_CtrlSeen;                        // last turn Ctrl was down (local games), -1 never
	int m_CtrlUsed;                        // the m_CtrlSeen a forced Go To Nav took
	int m_CtrlOrderUntil;                  // the other units of that order until this turn
	// Hunt that stands (local games): where the hunter was when it last
	// moved on Hunt (turn -1: not looked at), and 1 once VRV hunts for it
	// (after a load the game's Hunt gets another go first).
	float m_HuntStillX[MAX_FIGHTERS];
	float m_HuntStillZ[MAX_FIGHTERS];
	int m_HuntStillTurn[MAX_FIGHTERS];
	int m_HuntDriven[MAX_FIGHTERS];
	int m_HuntFlankUntil[MAX_FIGHTERS];
	Handle m_HuntRepairSpot[MAX_FIGHTERS];
	int m_HuntRepairDepot[MAX_FIGHTERS];
	int m_HuntRepairStarted[MAX_FIGHTERS];
	int m_HuntRepairRetry[MAX_FIGHTERS];
	int m_FighterPrevCmd[MAX_FIGHTERS];
	Handle m_FighterPrevWho[MAX_FIGHTERS];
	float m_FighterPrevX[MAX_FIGHTERS];
	float m_FighterPrevZ[MAX_FIGHTERS];
	Handle m_RescueUnit[MAX_TEAMS];
	int m_RescueWindowUntil[MAX_TEAMS];
	int m_Shift4Turn;
	Handle m_FighterTarget[MAX_FIGHTERS]; // the enemy it turned on
	float m_FighterBreakX[MAX_FIGHTERS];  // where it turned
	float m_FighterBreakZ[MAX_FIGHTERS];
	int m_FighterBreakTurn[MAX_FIGHTERS];
	char m_PanelSeen[512];                // panel lines logged last
	int m_PanelLogged;
	int m_PanelMode; // local UI only: bits 1 Defend, 2 Secure Pools, 4 Auto Pod
	UnitDefense m_Defense;
	// Heal All; saved by SaveTail() after m_Build (HNT4). Its settings are
	// read from the menu as m_Tail.settings are.
	HealAll m_Heal;
	HealAll::Settings m_HealSeen; // the menu's values seen last
	bool m_HealVars;              // the menu's variables exist (kHEAL_VARS_CFG)
	// Screen effects (local view, never saved): the player's ship, health
	// and ammo last turn, and the last turn the hit flash is set to the menu's;
	// the game's colour limit written to LocalPrefs.ini (%, -1 none yet) and
	// the one this game started with (-1 not read yet).
	Handle m_FlashShip;
	long m_FlashHealth, m_FlashAmmo;
	int m_FlashUntil;
	int m_ScreenLimit;
	float m_StartLimit;
	// Jets (PlayerJets), by team: the player's ship, whether it is a hover
	// craft (-1: not looked at since a load), its burn and cooldown
	// (JetBoost.h; saved, TransferJets), and the teams the log has a first
	// burn of (bits, local); what the HUD shows (vrv_jet_hud.cfg): shown at
	// all, lit segments and the seconds of the cooldown (-1: not set yet).
	Handle m_JetShip[MAX_TEAMS];
	int m_JetCraft[MAX_TEAMS];
	JetBoost::State m_Jets[MAX_TEAMS];
	int m_JetLogged, m_JetControlsLogged;
	int m_JetHud, m_JetLit;
	void JetHud(const JetBoost::State *Jet);
	// The jet seen and heard (JetTrail, the lockstep world): the turns each
	// team's jet has burned on end (0: not burning), so a burn's start plays
	// its race's sound and every other turn leaves a puff. Not saved.
	int m_JetBurnTurns[MAX_TEAMS];
	void JetTrail(Handle Ship, int Team);
	bool TransferJets(bool Loading, int Ints);
	// The jet keys on VRV's page: a Bind in progress, and the key each
	// slot's name shows (-1: none shown yet).
	JetBoost::Bind m_JetBind;
	int m_JetNamed[2];
	void JetKeys(bool Open);
	// T-917: the pocket service charge's key on VRV's Hotkeys page: a Bind in
	// progress and the key the name shows (-1: none shown yet).
	JetBoost::Bind m_PocketBind;
	int m_PocketNamed[3];
	void PocketKey(bool Open);
	// Shields (ShieldCore.h) of every craft, by its lockstep handle: whole
	// until its first hit; saved (TransferShields, HNTH on). The
	// player's came back whole this turn (ScreenEffects flashes for it); what
	// the HUD shows (vrv_shield_hud.cfg): shown at all, the player's band lit
	// (-1: not set yet); the target's bars along its camera view (TargetHud.h):
	// shown at all, its hull, ammo (an ally's) and shield lit (-100: not set
	// yet, -1: none), whether this mission has their file (-1: not looked
	// yet). The map itself is last.
	bool m_ShieldBack;
	int m_GlintsLeft; // of this turn's Shield::kGLINTS_PER_TURN
	int m_ShieldHud, m_ShieldLit, m_UntouchableHud, m_UntouchableLit, m_TargetHud, m_TargetHpLit, m_TargetAmmoLit, m_TargetLit, m_TargetFile;
	Shield::State &ShieldOf(Handle h);
	Shield::State &VisualShieldOf(Handle h);
	void Shields(int TPS);
	void ShieldShimmer(Handle h, int Points);
	void ShieldHud(void);
	void UntouchableStep(int TPS);
	void UntouchableHud(void);
	void TargetHud(bool Hud);
	float TargetShieldFraction(Handle target) const;
	void StartConstructorScout();
	void UpdateConstructorScouts();
	// T-1081 drivable constructors, APCs, bombers, artillery and service
	// trucks (DrivableCraft.h): Pick Me Up row 8 and a driven rig's build list.
	void RequestPickup(int TPS);
	void ApplyPickup(int Team, Handle Craft, int TPS);
	void ApplyRigBuild(int Team, Handle Rig, int Item, int TPS);
	void RequestRepair(int TPS);
	void ApplyRepair(int Team, Handle Rig, Handle Target, int TPS);
	void RequestOwnRigRepair(int TPS);
	// T-1082: Z upgrades and X demolishes a building from the driven rig.
	void RequestOwnRigStructure(int Action, int TPS);
	void ApplyRigStructure(int Team, Handle Rig, Handle Target, int Action, int TPS);
	void UpdateDrivable(int TPS);
	void PoseBuilders(int TPS);
	void UpdateSeatFire(int TPS);
	void UpdateRigMenu(int TPS);
	bool TransferDrivable(bool Loading, bool WithDemolitions = true, bool WithDuties = true);
	bool TransferShields(bool Loading);
	// Pocket service charges (PocketService.h, T-911, SRC-794; T-914,
	// SRC-796): the player's pool, refilled at a friendly service pod with
	// hull and ammo whole or one at a time by a picked-up pod, spent with Q;
	// what the HUD discs (vrv_pocket_hud.cfg) show: shown at all, how many are
	// carried, whether they can be spent and how many cooldown arcs are lit
	// (-1: not set yet); Q seen down last turn. A save's pool waits in
	// vrv::pocket::Pending() between LoadTail and PostLoadTail, where the
	// handles convert: outside this object, because the session clears the
	// live pool in between.
	int m_PocketHud, m_PspCharges, m_PspMode, m_PspFill;
	bool m_PocketKeyDown;
	bool m_PocketTailLoaded;
	bool m_UntouchableTailLoaded;
	bool m_ExtendedParityLoaded;
	void PocketServicePods(int TPS);
	void ApplyPocketAction(Handle Craft, bool LocalAudio);
	void ApplyPocketNetAction(int Team);
	void ApplyAutoPocketNetAction(int Team, int Sequence, int HpPercent, int AmmoPercent);
	void PocketHud(void);
	bool TransferPocket(bool Loading);
	bool TransferMatchState(bool Loading);
	void ConvertPocket(void);
	bool TransferUntouchable(bool Loading, bool Legacy = false);
	void ConvertUntouchable(void);
	bool TransferExtendedRules(bool Loading, bool Legacy = false);
	bool TransferAirRollRules(bool Loading, bool Legacy = false);
	void ConvertExtendedRules(void);
	// The ground scrap bonus (ScrapRestore.h, T-916, SRC-798; T-1013): while
	// the pocket is empty, a ground scrap the player takes restores a tenth
	// of what its hull and ammo are missing, once every 30 s and never
	// within 30 s of a hit; Q absorbs it on the spot (T-923, SRC-805). It
	// shows in the Portable Service Pod row (vrv_pocket_hud.cfg): the row
	// reads "use scrap" and its fill runs white while it is blocked.
	// Ctrl+, down at the last look, and the once-per-mission restore of the
	// test cheats a map load switched off (TestCheats, local games).
	bool m_CheatKeyDown;
	bool m_CheatsRestored;
	void TestCheats(void);
	// Ctrl+K: the editor at one press, with no cheat switched by VRV
	// (EditorKey.h, local games). Ctrl+E is left to the game (T-787).
	vrv::editorkey::State m_EditorKey;
	// A map opened from Map Creator, or loaded while the editor was open:
	// the editor opens by itself, before the first turn can run the mission
	// script (the game's -startedit behaviour, T-765 follow-up).
	int m_EditorAutoOpen = 0;
	bool m_EditorAutoRetried = false;
	bool m_EditorUiSynced = false;
	bool m_EditorUiWasOpen = false;
	void EditorKey(void);
	int m_AutoTarget;
	int m_AutoTargetSeen;
	Handle m_AutoTargetLast;
	int m_AutoTargetTurn;
	Handle m_AutoTargetPlayer;
	int m_AutoTargetScanTurn;
	// Local only, never saved: how far the last pick was, and the reach the
	// engine allows (0: not learned yet), from a pick it dropped at once.
	float m_AutoTargetDist, m_AutoTargetReach;
	Handle m_AutoTargetBanned;
	int m_AutoTargetBanTurn;
	int m_TurretSecureShare;
	int m_TurretSecureShareSeen;
	enum { MAX_SCOUT_PAINTED = 16 };
	Handle m_ScoutPainted[MAX_TEAMS][MAX_SCOUT_PAINTED];
	int m_ScoutPaintTurn[MAX_TEAMS];
	int m_ForcedGotoUntil[MAX_FIGHTERS]{};
	int m_ForcedNavUntil[MAX_FIGHTERS]{};
	int m_HuntMode; // HNT8; new orders use this mode, existing cohorts retain theirs.
	int m_DefendDeepness; // HNT9; each perimeter job also retains its own depth.
	int m_ApcWaitSeconds; // saved by AiDispatch (APC block), not in this tail.
	// Not saved: the mission sets it from the map each turn.
	bool m_LeaveNewUnits;
	// The pod hint: local HUD state only, never saved or lockstep input.
	bool m_PodHintOn;
	Handle m_PodHint;
	char m_PodHintName[64];
	int m_AutoRecyclerItem, m_AutoFactoryItem, m_AutoBuildNext; // HNTA, independent rows and next Cap producer.
	int m_ImmediateBuild[2]; // HNTL: Recycler/Factory cost-based AutoBuild switches.
	int m_CapFullTurn = -1; // HNTR: turn the scrap was first seen full, -1 not full.
	int m_BuildDelay = 0; // seconds the cap waits before spending (Esc > VRV Orders).
	int m_MinScavengers = vrv::autobuild::kOPENING_DEFAULT_SCAVENGERS; // minimum opening scavengers, 0..10.
	bool m_MinScavengersLoaded = false; // local load flag: true when HNTX supplied m_MinScavengers.
	int m_ParallelScrap = -1; // HNTX: -1 legacy/unset, 0 sequential, 1 concurrent scrap.
	int m_AutoBuildPanelKind; // local selected producer, never serialized.
	bool m_AutoBuildUseKeyF = false; // local Hadean slot 11 (F), never serialized.
	bool m_AutoPodUseKey0 = false; // local AutoPod slot 0 when Command9 is native and slot 0 is free, never serialized.
	int m_TurretDefendShare; // HNTB: independent Defend Pools dispatch share.
	int m_AutoBaseNav; // HNTC: initial base anchors and generated nav handles.
	int m_SecureNav[4]{}; // HNTO: separate turret/unit Nav switches and priorities.
	Handle m_BaseNav[MAX_TEAMS];
	bool m_BaseNavKnown[MAX_TEAMS];
	float m_BaseNavPosition[3 * MAX_TEAMS];
	int m_NewTurrets; // HNTE: NEW_TURRET_*, the job a newly built turret starts.
	void FollowAimed(int TPS);
	void PollNativeFollow(void);
	int m_NativeFollowSequence, m_NativeFollowFrames; // UI state only, never saved.
	int StartFollowOrder(int Team, const std::vector<Handle> &Units);
	HuntTactics m_Hunt;
	std::vector<vrv::aijet::Saved> m_AiJetSave;
	std::map<Handle, Shield::State> m_Shields;
	// The visual worlds' copies (VisualShieldOf), dropped every turn, never
	// saved.
	std::map<Handle, Shield::State> m_VisualShields;
	vrv::satrts::WaypointPlanner m_Waypoints;
	Handle m_LastFpsSelection[10]{};
	int m_LastFpsSelectionCount = 0;
	bool m_FpsWaypointKeyDown = false;
	bool m_FpsShiftGroundKeyDown = false;
	Handle m_SatelliteTerminal = 0;
	void ProcessSatelliteWaypoints(int TPS);
	void UpdateIdleAutoDefend(int TPS);
	void EnforceArcNoMorph(int TPS);
	vrv::arcnomorph::Tracker m_ArcNoMorph;
	void ApplyWaypointNetPacket(int Team, const vrv::satrts::WaypointPlanner::NetPacket &Pkt);
	void SubmitFormationOrder(int Team, const vrv::satrts::HostOrderRequest &Request, bool Network);
	void ApplyFormationOrder(int Team, const std::vector<int>& Words, bool Network);
	void PublishOrderVisuals(int localTeam);
	bool TransferWaypoints(bool Loading);
	// Health and ammo multipliers in percent, 100 = unchanged (DoubleStats.h).
	int m_HpPercent = 100, m_AmmoPercent = 100;
	Handle m_FighterHeavyHandle[MAX_FIGHTERS]{};
	bool m_FighterHeavyValue[MAX_FIGHTERS]{};
	Handle m_ConstructorScoutOffer = 0;
	Handle m_PickupOffer = 0;        // the craft the row 8 Pick Me Up sends
	Handle m_RigMenuRig = 0;         // the driven rig whose build list is up
	int m_RigMenuRefresh = 0;        // turn the list's text was last written
	int m_RigMenuHeld = 0;           // digits held, polled (bit N = key N)
	bool m_RigMenuLoaded = false;    // vrv_rigbuild.cfg ran in this mission
	bool m_RigBuildMode[MAX_TEAMS] = {}; // the team's driven rig shows its list
	unsigned char m_RigDeployWas[MAX_TEAMS] = {}; // last turn's deploy input/state
	Handle m_RepairOffer = 0;        // the AI constructor the row 7 Repair sends
	bool m_RigMenuOpen = false;      // C opened this machine's rig list
	Handle m_DrivenWas[MAX_TEAMS] = {}; // the craft each team's player sat in last turn
	Handle m_SeatHint = 0; // the seat this machine's player was told about (APC, bomber)
	bool m_BayWarned = false; // this machine's bomber pilot was told the Bomb Bay is failing
	Handle m_ConstructorScoutPending = 0;
	Handle m_ConstructorScoutMenuRig = 0;
	int m_ConstructorScoutMenuSlot = 0;
	int m_ConstructorScoutMenuAge = 0;
	Vector m_ConstructorScoutSite = {};
	Handle m_ConstructorScoutFallbackRig = 0;
	int m_ConstructorScoutFallbackDoneTurn = 0;
	char m_ConstructorScoutFallbackOdf[64] = {};
	int m_LastAutoScavTurn = -10000;
	int m_AutoScavPendingSpawn = 0;
	std::vector<Handle> m_ConstructorScoutDeliveries;
	vrv::idledefend::Tracker m_IdleDefend;
};

#endif // UNIT_ORDERS_H__
