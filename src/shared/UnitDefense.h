#ifndef UNIT_DEFENSE_H__
#define UNIT_DEFENSE_H__

#include <ScriptUtils.h>
#include "NativeOrderStream.h"
#include <vector>

// Audit X (P0-A01..A05): one planning batch shares the exact results of
// terrain-only queries (height, flatness, line of travel, visibility, map
// boundary) across every order issued in it. Terrain cannot change inside a
// batch: construction flattening, mission-script edits and save/load happen
// between turns. Nested scopes share the outermost batch; the cache is dropped
// when the outermost scope ends. Declare one around a loop that issues several
// Defend/Secure orders between turns; the order entry points declare their own.
#define VRV_DEFENSE_PLAN_SCOPE 1

class DefensePlanScope
{
public:
	DefensePlanScope();
	~DefensePlanScope();
	DefensePlanScope(const DefensePlanScope &) = delete;
	DefensePlanScope &operator=(const DefensePlanScope &) = delete;
};

// VRV's defend orders for a human player's units. The command panel is
// built by the game: every command has a fixed line and a mission DLL
// cannot add a line or a sub-menu, only relabel an existing command (ODF
// modeTextN, tools/New-AiOverrides.ps1) and give its order a new meaning.
//
// - Defend (key 7, local games and a sole MPI host: UnitOrders calls StartDefend() for
//   the local player's selection and MarkHold() for the Hold order the same
//   key gives): combat craft and artillery defend the team's ground instead
//   of hunting, spread evenly over three jobs. Guards patrol the deployed
//   scavengers and extractors away from the base; escorts stay with the
//   scavengers driving about (not the ones at the base); pickets patrol a
//   line kPICKET_DISTANCE out from the recycler on the side facing the
//   enemy; the pickets beyond what the base needs (BaseLineNeed: fewer for
//   each gun at the base) stand on a forward line further out while no
//   enemy is at the base (T-743). The pools at the base are left to the base itself. Each job gets
//   a share of the units in proportion to what it has to look after; heavy
//   and slow craft (assault tanks, walkers, artillery, anything under
//   kHEAVY_SPEED) guard and picket first, fast hover craft escort first.
//   An attacked post gets its own guards and the nearest other guards, a
//   third of all guards; an escort near an attacked post helps it too. An
//   enemy at the base (within kBASE_THREAT of the recycler or factory) is
//   intercepted by two defenders per attacker, pickets first, at most two
//   thirds of all. When the attacker is dead or gone, everyone goes back.
//   A unit that is shot answers an attacker within kLEASH of what it
//   defends. Idle units raid defenseless enemy economy: extractors and
//   deployed scavengers within kRAID_RANGE of the unit and kRAID_LEASH of
//   what it defends, scavengers, service trucks and constructors closer by;
//   a target counts as defenseless with no enemy combat craft, turret or gun
//   tower near it; two units per target, at most half of all units away at
//   once. The jobs refresh themselves: a unit stuck on its way gets a new
//   point, an escort left behind drives after its scavenger, a unit below
//   the repair health (SetRepairRatio) goes to a service pod or the
//   service bay first, and every unit returns to its job afterwards. With
//   no base and nothing to guard the units patrol where they are.
// - Defend Pools (the Hunt command of turrets, slot 6, relabelled "Defend
//   Pools"): the turrets go to the team's deployed scavengers (extractors)
//   except the one nearest the recycler (the base defends that one), each
//   to the pool with the least defense: the friendly turrets and gun towers
//   already there or on their way, so every pool gets one before any gets
//   two and turrets ordered one at a time fill the gaps. Each deploys on
//   the side facing the nearest enemy base; turrets at the same pool fan
//   out to either side. A turret shot on its way answers the shooter at
//   once (an Attack; a turret on a Go To would drive on under fire), then
//   goes on to its place. A turret whose pool is lost goes to another one;
//   one pushed off its place drives back.
//
// Units, scavengers and extractors come from a scan of every object once a
// second, not only from AddObject(): the game does not call AddObject for
// the objects of a loaded game. The scan also serves UnitOrders (enemies,
// service pods). Any other order from the player ends either job. Both
// jobs are saved by SaveTail() (older saves load without them).
// Lockstep-safe: game state only, every team's units are handled the same
// way on every machine (the key 7 trigger is local, so UnitOrders only
// uses it in local games).
class UnitDefense
{
public:
	enum { MAX_UNITS = 65536, MAX_TURRETS = 65536, LEGACY_MAX_UNITS = 192, LEGACY_MAX_TURRETS = 96 };
	// Aggressive is the default (owner's call: Secure Pools should close the
	// enemy's perimeter, not sit by its pools).
	enum SecureMode { SECURE_SIDE, SECURE_MID, SECURE_AGGRESSIVE };
	void SetSecureMode(int Team, int Mode) { if((Team > 0) && (Team < MAX_TEAMS)) m_SecureMode[Team] = ((Mode >= SECURE_SIDE) && (Mode <= SECURE_AGGRESSIVE)) ? Mode : SECURE_AGGRESSIVE; }
	int GetSecureMode(int Team) const { return ((Team > 0) && (Team < MAX_TEAMS)) ? m_SecureMode[Team] : SECURE_AGGRESSIVE; }
	void SetSecureNav(int Team, const int *Values) { if(Team > 0 && Team < MAX_TEAMS) for(int i=0;i<4;++i) m_SecureNav[Team][i]=Values[i]==1?1:0; }
	void SetBaseNav(int Team, Handle Nav) { if(Team > 0 && Team < MAX_TEAMS) m_BaseNav[Team]=Nav; }

	UnitDefense(void);
	void Init(void);

	void AddObject(Handle h, const char *ObjClass);
	// Called every few turns; Turn counts turns since the mission started.
	void Execute(int Turn, int TPS);
	// True while h is on a Defend or Defend Pools job (reactive Go To
	// leaves it alone).
	bool HasJob(Handle h) const;
	void Cancel(Handle h);
	// True while h is on a Defend or Defend Pools job and (Cmd, Who) is part
	// of that job (not a new player order that ends the job).
	bool IsAutonomousOrder(Handle h, int Cmd, Handle Who) const;
	// Starts Defend for h (a combat craft or artillery of a human team).
	// Returns false when h cannot defend.
	bool StartDefend(Handle h);
	bool StartBaseReturn(Handle h);
	bool ReturningToBase(Handle h) const;
	// T-1030 (SRC-903): true while a defended unit or turret is actively on a
	// repair/rearm trip back to base or a service pod.
	bool OnRepairTrip(Handle h) const
	{
		if(!h) return false;
		for(int u = 0; u < m_NumUnits; ++u)
			if((m_Unit[u].h == h) && m_Unit[u].job && ((m_Unit[u].repairSpot != 0) || (m_Unit[u].state == 3)))
				return true;
		for(int t = 0; t < m_NumTurrets; ++t)
			if((m_Turret[t].h == h) && m_Turret[t].job && (m_Turret[t].repairSpot != 0))
				return true;
		return false;
	}
	void CollectRetreatTrips(std::vector<std::pair<Handle, Handle>> &out) const;
	// Perimeter job uses the existing saved turret record; slot stores its
	// depth limit so loaded jobs retain the order's own setting. Computer
	// turrets take it too when Computer is set (AiDispatch hands them over).
	bool StartBaseTurret(Handle h, int Deepness, bool Computer = false);
	bool CanAcceptOrder(int Team, const std::vector<Handle> &Units, bool AllowTurrets) const;
	// Pre-register the complete validated selection before any job is changed.
	bool PrepareOrder(int Team, const std::vector<Handle> &Units, bool AllowTurrets);
	// Starts Secure Pools (key 8) for Turrets of Team: drives to empty
	// enemy-side scrap pools or enemy extractors, prioritizing map-edge pools and routing around mid.
	// Aggressive (the default) closes the enemy base's perimeter first: the
	// turrets ring it evenly, one per post, just outside its own guns' reach,
	// so every way out of the base is covered; pools take what is left.
	int StartSecureTurrets(int Team, const Handle *Turrets, int NumTurrets, const Handle *Pools, int NumPools, int Mode = -1);
	// Starts Secure Pools (key 8) for combat units of Team: distributes all units across
	// empty scrap pools and enemy extractors, routing around mid.
	int StartSecureUnits(int Team, const Handle *Units, int NumUnits, const Handle *Pools, int NumPools);
	// Units of Team that take a Hold order until turn Until start Defend
	// (the older Shift+4 binding also gave the Hold of key 4, and the game clears the
	// selection with the order).
	void MarkHold(int Team, int Until) { m_HoldTeam = Team; m_HoldUntil = Until; }
	// Units and turrets of Team that take a Hunt order until turn Until start
	// Secure Pools (an older binding could also trigger key 6).
	void MarkSecure(int Team, int Until) { m_SecureTeam = Team; m_SecureUntil = Until; }
	// Defend units below this health (0..1) go for repair; 0 never.
	void SetRepairRatio(float Ratio) { m_RepairRatio = Ratio; }
	float RepairRatio(void) const { return m_RepairRatio; }
	// Percentage (10..100) of selected/fresh turrets dispatched on Secure Pools (remainder hold post).
	void SetTurretSecureShare(int Share) { m_TurretSecureShare = (Share < 10) ? 10 : ((Share > 100) ? 100 : Share); }
	int GetTurretSecureShare(void) const { return m_TurretSecureShare; }
	void SetTurretDefendShare(int Share) { m_TurretDefendShare = (Share < 10) ? 10 : ((Share > 100) ? 100 : Share); }
	int GetTurretDefendShare(void) const { return m_TurretDefendShare; }
	// Defend Deepness (10..100 %) of a turret Secure Pools sends to Defend.
	void SetDefendDepth(int Depth) { m_DefendDepth = (Depth < 10) ? 10 : ((Depth > 100) ? 100 : Depth); }
	// Quiet (talkative auto units off, local games): every order is a line
	// on the radio, so guards and pickets take their place once and wait
	// there instead of patrolling (a new point every kPATROL_SECONDS).
	void SetQuiet(bool Quiet) { m_Quiet = Quiet; }

	// From the last scan (once a second), for UnitOrders:
	// an enemy craft, turret or gun tower of Team within Range of Where;
	bool EnemyNear(int Team, const Vector &Where, float Range) const;
	// true when enemy fighters or guns lie along the corridor From -> To;
	bool PathDangerous(int Team, const Vector &From, const Vector &To, Handle IgnoreTarget = 0) const;
	// the enemy craft (economy too), turret or gun tower of Team nearest to
	// Where, anywhere on the map; 0 if none;
	Handle NearestEnemy(int Team, const Vector &Where) const;
	// The best enemy for an attack pick within Range: combat craft and gun
	// towers first, then service craft, then buildings. Distance breaks a tie
	// only inside a tier. 0 if none.
	Handle PriorityTarget(int Team, const Vector &Where, float Range) const;
	// an enemy recycler or factory within Range of Where;
	bool NearEnemyBase(int Team, const Vector &Where, float Range) const;
	// The nearest deployed enemy extractor/scavenger within Range of Where; 0
	// if none. Economy objects are not craft foes, so a pool or a post in
	// front of one never saw it (T-1036, SRC-907).
	Handle SoftEnemyNear(int Team, const Vector &Where, float Range) const;
	// The engine's own Defend for a turret craft that has no VRV post: hold
	// and fire where it stands instead of standing idle (T-1034, SRC-905).
	bool HoldTurretDefend(Handle h);
	// the nearest service/ammo pod within Range of Where with no enemy near it,
	// else the service bay of Team or an ally (Depot true); 0 if none;
	Handle RepairSpot(int Team, const Vector &Where, bool &Depot, float Range, bool NeedHealth = true, bool NeedAmmo = false) const;
	Handle RepairSpot(int Team, const Vector &Where, float Range, bool &Depot, bool NeedHealth = true, bool NeedAmmo = false) const;
	// service pods within Range of Where.
	int PodsNear(const Vector &Where, float Range) const;
	// Sends h for repair/reload at Spot: through a pod, or to the bay.
	static void SendForRepair(Handle h, Handle Spot, bool Depot, bool ReloadOnly = false);
	// Restores Defend on h if it had a Defend job (used when cancelling group Pick Me Up).
	bool RestoreDefendOrder(Handle h);
	// Moves a turret that sat idle in safety for 5 minutes onto active base/pool defense.
	bool RelocateIdleTurret(Handle h, int Deepness);
	// Smart scavenger distribution across safe loose-scrap clusters.
	bool ScrapNear(const Vector &Where, float Range) const;
	int ScavsNearScrap(int Team, const Vector &Where, float Range, Handle Exclude = 0) const;
	Handle PickScrapZone(int Team, Handle Scav, const Vector &From, int MaxPerZone = 2) const;
	// True when an allied unit blocks h's line of fire to Target; sets OutFlankPos.
	bool UnblockLineOfFire(Handle h, Handle Target, Vector &OutFlankPos) const;
	// Shared terrain gate for player defense and CPU turret destinations.
	static bool ReachableGround(const Vector &From, const Vector &Wanted, Vector &Out);
	static bool BaseBuildingSite(const Vector &Home, const Vector &Front, int Role, int Slot,
		const std::vector<Vector> &Occupied, Vector &Out);
	// Shared facing for perimeter positions and automatic recycler deployment.
	Vector EnemySide(int Team, const Vector &Pool) const;
	// Pick the clearest in-reach enemy for a heavy craft executing a reposition move (CMD_GO/FOLLOW/FORMATION/DEFEND).
	Handle ClearMoveTarget(Handle Unit, Handle Preferred = 0) const;
	// Fire at clear in-reach enemies while heavy units reposition; safe to call every tick.
	void HeavyMoveFire();

	bool SaveTail(bool missionSave);
	// TurretsBefore311: the turrets are saved as VRV 0.3.10 and before saved
	// them (UnitOrders' tail is older than HNTE), 56 bytes a turret.
	bool LoadTail(bool missionSave, bool TurretsBefore311 = false);
	bool PostLoadTail(bool missionSave);

private:
	enum { MAX_POSTS = 128, MAX_ROAMERS = 64, MAX_FOES = 512, MAX_SCAV_ENTRIES = 256, MAX_GUNS = 256, MAX_SOFT = 256,
		MAX_PODS = 64, MAX_BASE_FOES = 32, MAX_SCRAP_ZONES = 64 };

	struct Unit
	{
		Handle h;
		int lastCmd;        // command seen at the last look (-1: not yet)
		bool heavy;
		float speed;
		bool job;           // Defend runs
		int role;           // ROLE_*
		Handle post;        // guard: post (extractor); escort: scavenger; secure: pool/extractor
		int slot;           // picket: its place on the line
		int state;          // STATE_*
		Handle target;      // enemy attacked while responding or raiding
		Handle respondPost; // what it defends while responding (0 with respondBase)
		bool respondBase;   // responding to an attack on the base
		float strikeLeash;  // a raid ends when the target gets this far from home
		int orderCmd;       // the order given last
		Handle orderWho;
		float orderX, orderZ;
		float viaX, viaZ;   // edge waypoint before its place on ROLE_SECURE (0 = direct)
		int nextPatrol;     // turn of the next patrol move
		int patrolStep;
		float shotSeen;     // GetLastEnemyShot() seen last
		int startTurn;      // turn Defend started
		float movedX, movedZ; // where it was when it last moved
		int movedTurn;
		int repairStarted;  // turn it went for repair
		int repairRetry;    // no repair trip before this turn
		Handle repairSpot;
		bool repairDepot;
		int flankUntil;     // turn until lateral line-of-fire step finishes
	};

	struct Turret
	{
		Handle h;
		int job;            // TURRET_*
		// the extractor (Defend Pools) or deposit (Secure Pools); a perimeter
		// post keeps the base it rings
		Handle pool;
		int slot;           // pool angle; Secure also stores (accepted mode+1)*kNUM_SLOTS;
		                    // a perimeter post stores its place on the ring
		float x, z;         // its place at the pool (or on the ring)
		float viaX, viaZ;   // edge waypoint before its place (0 = direct)
		int started;
		int deployOrdered;
		int orderCmd;
		float shotSeen;     // GetLastEnemyShot() at the last look
		Handle fight;       // transit enemy; on station, the tracked firing target
		int fightStarted;
		// Defense repair trip: a pod or bay, from transit or a deployed post
		// (not saved: a loaded turret goes straight to its post).
		Handle repairSpot;
		int repairStarted;
		int repairDepot;
	};

	struct Foe
	{
		Handle h;
		int team;
		Vector pos;
		bool soft;          // economy, not a fighter
	};

	// Economy and stationary buildings, from the last scan: strike targets.
	struct Soft
	{
		Handle h;
		int team;
		Vector pos;
		bool deployed;      // an extractor or deployed scavenger
	};

	// A scavenger or extractor of any team, from the last scan.
	struct ScavEntry
	{
		Handle h;
		int team;
		Vector pos;
		bool deployed;
	};

	// A turret or gun tower of any team, from the last scan.
	struct Gun
	{
		Handle h;
		int team;
		Vector pos;
	};

	// A service, repair or ammo pod, from the last scan.
	struct Pod
	{
		Handle h;
		Vector pos;
		bool repair;
		bool ammo;
	};

	// A cluster of loose scrap pieces, from the last scan.
	struct ScrapZone
	{
		Handle sample;
		Vector pos;
		int pieces;
	};

	struct Post
	{
		Handle h;
		Vector pos;
		Handle threat;
		int guards;
		float shotSeen;
		bool atBase;        // within kBASE_RADIUS of the base: the base's own
		int fixedDefenses;  // live stationary guns covering this zone
	};

	// Per-team picture rebuilt every tick.
	struct TeamView
	{
		Post posts[MAX_POSTS];
		int numPosts;
		int numFarPosts;    // posts away from the base
		Handle roamers[MAX_ROAMERS];
		Vector roamerPos[MAX_ROAMERS];
		Handle roamerThreat[MAX_ROAMERS];
		int numRoamers;
		Handle recycler;
		bool hasBase;       // a recycler or factory
		Vector basePos;
		Vector enemyDir;    // unit vector from the base toward the enemy
		float enemyDistance; // from the base to the nearest enemy base; 0 if none
		int fixedDefenses;  // live friendly stationary guns within supporting distance of the base
		Handle baseFoes[MAX_BASE_FOES]; // enemies at the base, nearest first
		int numBaseFoes;
	};

	int Register(Handle h, const char *ObjClass);
	void BeginDefend(int u);
	void Scan(void);
	Handle ThreatNear(int Team, const Vector &Where, float Range) const;
	// An enemy combat craft that can already shoot Where from outside
	// kPOST_THREAT; 0 if none.
	Handle PostAlarm(int Team, const Vector &Where) const;
	int CollectPosts(int Team, Post *Posts, int Max, bool IncludeAllies = false) const;
	void BuildView(int Team, TeamView &V);
	void AssignRoles(int Team, TeamView &V);
	void AssignPosts(int *Members, int N, const TeamView &V);
	void UpdateUnit(int u, const TeamView &V, int TPS);
	void UpdateSecureUnit(int u, const TeamView &V, int TPS);
	void UpdateBaseUnit(int u, const TeamView &V, int TPS);
	bool UpdateRepair(int u, int TPS);
	bool Defended(const Soft &S) const;
	// True while U can leave its place for an attacked post away from the base.
	bool CanHelpPost(const Unit &U, const TeamView &V) const;
	void HelpPosts(int Team, const TeamView &V, int Members);
	void DefendBase(int Team, const TeamView &V, int Members);
	void AssignStrikes(int Team, const TeamView &V, int Members);
	bool CheckOrders(int u);
	bool EngineAttackStep(const Unit &U, int Cmd, Handle Who) const;
	bool EngineStepNear(const Unit &U) const;
	void GiveGoto(int u, const Vector &Where);
	void GiveAttack(int u, Handle Enemy);
	bool HoldDefendDistance(int u, Handle Enemy);
	bool LocalAdvantage(Handle Unit, Handle Enemy) const;
	Handle NearbyDefendTarget(int u, const TeamView &V) const;
	bool ClearFireLane(Handle Unit, Handle Target) const;
	void GateTurretFire(Handle Unit) const;
	void StationFire(int t, int TPS);
	void GiveDefend(int u, Handle Who);
	void Patrol(int u, const TeamView &V, int TPS);
	Vector PicketPlace(const TeamView &V, int Slot) const;
	Vector Home(const Unit &U, const TeamView &V) const;
	int PostIndex(const TeamView &V, Handle h) const;
	int RoamerIndex(const TeamView &V, Handle h) const;

	void StartTurrets(int Team);
	// Aggressive Secure Pools: posts on a ring around every live enemy base,
	// and the turret indices (m_Turret) that took them, marked in Done.
	int StartRingTurrets(int Team, const int *Idx, int Count, char *Done, int Limit);
	// T-1095: no listed pool is free, and the team and its allies hold at
	// least as many of them as everyone else (at least one).
	bool PoolsSecured(int Team, const Handle *Pools, int NumPools) const;
	int StartSecureNav(int Team, const int *Idx, int Count, char *Done, int Limit, bool Turrets);
	int StartRingUnits(int Team, const int *Idx, int Count, char *Done);
	int SecureNavTier(int Team, Handle Nav) const;
	bool BetterSecureNav(int Team, Handle Nav) const;
	Vector SecureUnitCenter(const Unit &U) const;
	bool BeginSecureUnit(int u, Handle Post, int Slot, const Vector &Center);
	bool SendToPoolPlace(int t, Handle Pool, const Vector &Center, int Count, int Team);
	int PoolFortifications(int Team, const Vector &Center) const;
	void RebalancePoolTurrets(int Team);
	bool SecurePoolSafe(int Team, const Vector &From, const Vector &To, Handle Pool, int Mode = -1, bool Combat = false,
		bool FixedOnly = false) const;
	bool SecureRoute(int Team, const Vector &From, const Vector &To, Handle Pool, Vector &Via, int Mode = -1, bool Combat = false) const;
	bool SecureStation(int Team, Handle Turret, Handle Pool, const Vector &Wanted, Vector &Place, Vector &Via, int Mode = -1) const;
	void ResumeDefend(int u);
	void ResumeTurretDefend(int t);
	void UpdateTurret(int t, int TPS);
	void UpdateFreeTurretReload(int t, int TPS);
	static bool HasIncomingServiceTruck(int Team, Handle Target);
	Handle RetaliationTarget(int t, int TPS);
	bool UnitGotoIsJobs(const Unit &U) const;
	bool TurretGotoIsJobs(const Turret &T) const;
	// Shot on its way to a post: dig in where it stands (T-161).
	bool TurretDigInWhenShot(int t, const char *JobTag);
	Handle EnemyBase(int Team, const Vector &Where) const;
	// The team's recycler (else factory): the engine's team slot, with a scan
	// of live friendly base objects when that slot is not filled yet.
	Handle BaseAnchor(int Team, const Vector &Near) const;
	bool IsBaseClass(const char *ObjClass) const;
	int BaseFortifications(int Team, const Vector &Home, float Radius = 350.0f) const;
	bool TransferRuntime(bool Loading, bool Legacy = false, bool TurretsBefore311 = false, bool SecureIntent = false);
	bool PlaceBaseTurret(Handle h, int Deepness, bool Computer, float MinRelocateDistance = 0.0f);
	void RememberSecure(Handle h, int Team, int Mode);
	void ForgetSecure(Handle h);
	void RememberSecureTurrets(int Team, const std::vector<int> &Fresh, int Count,
		const std::vector<char> &Done, int Budget, int Mode);
	void RetrySecure(int TPS);
	// DEF4 sidecar: historical raw Unit/Turret records keep their byte layout.
	struct SecureRequest { Handle h; int team, mode, retryTurn; }; // mode -1: combat craft
	std::vector<SecureRequest> m_SecureRequests;
	bool m_RetrySecure = false;
	bool m_AdoptSecure = false; // Legacy saves acquire intent once objects and team settings are live.

	std::vector<Unit> m_Unit;
	int m_NumUnits;
	std::vector<Turret> m_Turret;
	int m_NumTurrets;
	// DEF5 sidecar, indexed by turret slot. Keep the historical Turret layout.
	struct TurretThreat { Handle h; int hitTurn; float pressure; };
	struct TurretRetaliation
	{
		float health = -1.0f;
		float shot = 0.0f;
		Handle target = 0;
		int targetSince = 0;
		TurretThreat threats[8] = {};
		// Free deployed turret out-of-ammo/critical-health resupply-and-return state (non-serialized).
		int reloadState = 0;       // 0 idle, 1 going to resupply, 2 returning to post
		Handle reloadSpot = 0;
		int reloadDepot = 0;
		int reloadOnly = 1;        // 1 reload-only, 0 health+ammo repair
		int reloadStarted = 0;
		int reloadRetry = 0;
		float reloadHomeX = 0.0f;
		float reloadHomeZ = 0.0f;
	};
	std::vector<TurretRetaliation> m_TurretRetaliation;
	Foe m_Foe[MAX_FOES];
	int m_NumFoes;
	ScavEntry m_ScavEntry[MAX_SCAV_ENTRIES];
	int m_NumScavEntries;
	Gun m_Gun[MAX_GUNS];
	int m_NumGuns;
	// Per-turn snapshot of the safety planner's threat eligibility (runtime
	// only, never serialized). Scan() fills it from the same m_Foe/m_Gun
	// arrays the planner already consumes; SecurePoolSafe and the danger
	// queries use it only while m_ThreatSnapTurn == m_Turn and otherwise fall
	// back to live native queries, so fixtures and direct calls keep their old
	// behavior. Bit 1: a building, bit 2: powered.
	unsigned char m_FoeSnap[MAX_FOES] = {};
	float m_FoeReach[MAX_FOES] = {};
	unsigned char m_GunSnap[MAX_GUNS] = {};
	float m_GunReach[MAX_GUNS] = {};
	unsigned char m_BaseSnapLive[2 * MAX_TEAMS] = {};
	Handle m_BaseSnapHandle[2 * MAX_TEAMS] = {};
	Vector m_BaseSnapPos[2 * MAX_TEAMS] = {};
	float m_BaseSnapKeep[2 * MAX_TEAMS] = {};
	unsigned char m_AlliedSnap[MAX_TEAMS][MAX_TEAMS] = {};
	int m_ThreatSnapTurn = -1;
	Soft m_Soft[MAX_SOFT];
	// Target tier of each m_Soft entry (1 = service craft, 2 = building),
	// rebuilt by Scan. Runtime only: never serialized, so the save record of
	// Soft keeps its byte shape for old saves and MPI peers.
	int m_SoftTier[MAX_SOFT] = {};
	int m_NumSoft;
	Pod m_Pod[MAX_PODS];
	int m_NumPods;
	ScrapZone m_ScrapZone[MAX_SCRAP_ZONES];
	int m_NumScrapZones;
	Handle m_Deposit[MAX_POSTS];
	int m_NumDeposits;
	int m_ScanTurn;     // turn of the last scan (-1: none)
	int m_Turn;
	int m_TPS;
	int m_NextTick;
	int m_HoldTeam;
	int m_HoldUntil;
	int m_SecureTeam;
	int m_SecureUntil;
	float m_RepairRatio;
	int m_TurretSecureShare;
	int m_TurretDefendShare; // Settings saved by the owning UnitOrders tail.
	int m_DefendDepth;       // The owning UnitOrders' Defend Deepness, set by it (not saved here).
	bool m_Quiet;
	bool FormationPlace(int u,const Vector &Wanted,Vector &Out) const;
	bool m_Dirty[MAX_TEAMS];
	int m_NextAssign[MAX_TEAMS];
	int m_LineLog[MAX_TEAMS]; // T-743: last logged base/forward/escort split (log only, not saved)
	// Last shot time seen per post, so a post hit since the last tick counts
	// as attacked (matched by handle).
	Handle m_ShotPost[MAX_POSTS];
	float m_ShotTime[MAX_POSTS];
	int m_NumShotPosts;
	// Loaded by LoadTail(): Defend units to restart after PostLoadTail().
	Handle m_LoadedUnits[LEGACY_MAX_UNITS];
	int m_NumLoadedUnits;
	bool m_RuntimeLoaded;
	int m_SecureNav[MAX_TEAMS][4]; // Team options; outside the historical DEF records.
	Handle m_BaseNav[MAX_TEAMS]; // Automatic Base markers are not player rally points.
	int m_SecureMode[MAX_TEAMS]; // Restored by the owning UnitOrders settings, not the historical DEF2 block.
	mutable int m_FallbackScanTurn = -1; // Per-world fallback object snapshot cache; never serialized.
	mutable std::vector<Handle> m_FallbackScanAll;
};

#endif // UNIT_DEFENSE_H__
