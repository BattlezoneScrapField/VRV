#ifndef AI_DISPATCH_H__
#define AI_DISPATCH_H__

#include <ScriptUtils.h>
#include <vector>

// VSR-style extras for computer teams that run an AIP, configured by the
// AIP and by per-unit "<unit>_config.odf" files (described in VSR's public
// changelog; see docs/BEHAVIOR_SPEC.md section 5):
//
// - [Start] Difficulty = 1..4 (Easy, Medium, Hard, Extreme): the weapon mask
//   cap of a new unit from [<Level>WeaponSlot<n>] WeaponMask1..16, at least
//   MinWeaponMask. The old random per-hardpoint weapon upgrades
//   (weaponName1..16, weapon powerup ODFs) are now opt-in: an AIP must set
//   [Start] EnhanceAIWeapons = true, or the player turns on "Enhance AI
//   weapons" before the game (Instant Action, Play Presets, MPI NOW). Default
//   off: computer units start with the same stock weapons as the player and
//   earn upgrades in play (T-739).
// - [Start] UnitsService = true: every 10 seconds, with the unit's
//   AIServiceChance, a damaged (AIRepairHealthRatio, default 0.15) or empty
//   unit goes to get repaired or reloaded; ODF CanAIRepair / CanAIReload =
//   false opt a unit out.
// - [IdleDispatcher] MaxPatrolUnits / MaxHuntUnits / MaxEscortUnits: a new
//   offensive unit patrols a "<team>Patrol<n>" path with its AIPatrolChance,
//   hunts (random scrap, else the nearest enemy; on the way it looks all
//   around every second and attacks any enemy within 250 m, so it does not
//   drive past one) with its AIHuntChance, or
//   escorts with its AIEscortChance (the team's newest constructor, else its
//   recycler), while the team has fewer than the maximum.
// - Turrets that sit idle are sent, BZ1 style, to defend the base, to guard
//   a scrap pool (the closest, a random or the farthest one, never one by an
//   enemy base), to a scrap field or near an enemy base.
//
// Ideas from AI_Unit's BZCC Stock Expansion (docs/IDEAS_StockExpansion.md),
// for computer teams with a plan, on idle units only (the AIP keeps priority):
// - escorts guard the team's assault units first (two at most each); hurt
//   (under 40 % health) or empty (under 30 % ammo) they go for service;
// - service trucks follow an assault unit (one each), else repair gun towers
//   under 70 % and the recycler, factory and armory under 80 %;
// - an idle fighter more than 450 m from its base returns to the base's edge;
// - APCs attack enemies within 200 m; an idle APC of any team circles the
//   spot it stopped above, on its own orbit radius, pushing clear of the
//   other APCs so two of them never overlap. A Go To (Go To Nav too) is
//   flown to the ordered place and circled there. After a drop the craft
//   waits on the ground at most ApcWaitSeconds() while its soldiers fight.
// - Air Raid: Hunt (command 6) on a human team's APCs. The craft given it
//   together split into squads of two or three; each squad flies an air
//   assault on a target of its own: seen enemy buildings first (extractors
//   preferred), then heavy or slow units, then any unit, then buildings out
//   of sight. A squad moves on when its target falls; an empty raider goes
//   to refill its soldiers and rejoins full. Any other order ends it.
// - an idle fighter with an enemy within 200 m attacks it; under 30 %
//   health it falls back to its base's edge instead;
// - an escort that guards a building or constructor (no assault unit to
//   guard) attacks enemies that come within 200 m of it;
// - AI Commander option (off by default): each computer team gets a name
//   and a commander of its own, "Cmd. <name>", built at its recycler from
//   the team's commander ODF (VRV's "*vcmdr<variant>", a scout the AIP
//   cannot take over; tools/New-AiOverrides.ps1), plus one "Lt. <name>"
//   per human player beyond the first. A lost commander comes back with
//   its lieutenants two minutes later. The commander attacks enemies
//   within 200 m even when busy (with a chat taunt when it goes for a
//   player) and roams the pools away from enemy bases when idle. A
//   lieutenant, when idle, attacks enemies within 200 m (falls back to base
//   under 30 % health), defends the commander one time in four, else roams
//   the pools.
//
// ODF-driven, for every team ([GameObjectClass] of the unit):
// - BZCClasslabel = "DLLPatrolship" / "DLLMinelayer" / "DLLHuntUnit": the
//   unit patrols a random "<team>Patrol<n>" path, lays mines along a random
//   "<team>MLay<n>" path, or hunts.
// - PerceivedTeam = 0..15: the team other units see it as, from the start.
// - ReplaceOnDeath = "<odf>", ReplaceTeam, ReplaceHeight: when the object is
//   destroyed, that ODF is built where it was. ReplaceExplode = false (the
//   default): as soon as the object is destroyed, before it explodes and
//   leaves scrap; true: after its explosion, on the next turn.
//
// Lockstep-safe: only game state, ODF data and GetRandomFloat() go in.
class AiDispatch
{
public:
	enum {
		MAX_UNITS = 256, // tracked computer units
		MAX_SCRAP = 1024, // tracked scrap pieces (hunt targets, starting scrap)
		MAX_REPLACE = 32, // replacements waiting for the next turn
		MAX_REPLACEABLE = 128, // objects replaced before they explode
		MAX_POOLS = 64,        // scrap pools (turrets guard them)
		MAX_ASSAULT = 64,      // assault units of computer teams
		MAX_TOWERS = 64,       // gun towers of computer teams
		MAX_WAITING = 128,     // starting units waiting for their team's plan
	};

	AiDispatch(void);
	~AiDispatch(void);
	void Init(void);

	// The AIP a team now runs (every SetPlan()).
	void SetTeamPlan(int Team, const char *AIPFile);

	// AI Commander option and the number of human players (lieutenants).
	void SetCommanderOption(bool On) { m_CommanderOn = On; }
	bool CommanderOption(void) const { return m_CommanderOn; }
	// T-739: the player's pre-game "Enhance AI weapons" switch (default off).
	// It gives every computer team the old random starting weapon upgrades,
	// as an AIP's own [Start] EnhanceAIWeapons = true does for its team.
	void SetEnhanceWeaponsOption(bool On) { m_EnhanceWeaponsOption = On; }
	bool EnhanceWeaponsOption(void) const { return m_EnhanceWeaponsOption; }
	// The team's starting weapon policy for its plan's own key.
	void ApplyWeaponPolicy(int Team, bool PlanKey);
	// The ODF a team's commander and lieutenants are built from.
	void SetCommanderODF(int Team, const char *ODF);
	// Where the team's leaders are built while it has no recycler building
	// or factory yet (its starting recycler vehicle, or its base).
	void SetCommanderBase(int Team, const Vector &Where);
	// The team's name for chat, or NULL without the AI Commander.
	const char *LeaderName(int Team) const;
	void SetNumHumans(int NumHumans) { m_NumHumans = (NumHumans > 0) ? NumHumans : 1; }

	// Called when a commander attacks a player (a chat taunt). Not saved:
	// set it again after loading.
	typedef void (*TauntHandler)(const char *TeamName);
	void SetTauntHandler(TauntHandler Handler) { m_Taunt = Handler; }

	// Every object added to or removed from the world.
	void AddObject(Handle h, const char *ODFName, const char *ObjClass);
	void DeleteObject(Handle h);

	// Once per Execute().
	void Execute(int TPS);

	// Removes the loose scrap the map started with (VSR ivar117 = 1).
	void RemoveLooseScrap(void);

	bool Save(bool missionSave);
	bool Load(bool missionSave);
	bool PostLoad(bool missionSave);
	// The APC controller's state, after the mission's own tail (CpuDirector),
	// so a loaded game or a network join flies the same circles and assaults.
	// The APC controller gave h this order (UnitRadio keeps it off the air).
	bool OwnsApcOrder(Handle h, int Cmd, Handle Who) const;
	int RequestAirRaid(int Team,const std::vector<Handle>& Units);
	bool SaveApcs(void);
	bool LoadApcs(void);
	void PostLoadApcs(void);
	void PredictNativeApcs(int World, int NativeTurn);
	void CopyNativeApcs(int Sequence, int World);

	// Esc > VRV Heal All: how long an APC that put its soldiers down stays on
	// the ground while they fight, before it calls them back and lifts off.
	// Mission state: saved in the APC block, the same on every machine.
	enum { APC_WAIT_MIN = 10, APC_WAIT_MAX = 120, APC_WAIT_DEFAULT = 30 };
	void SetApcWaitSeconds(int Seconds);
	int ApcWaitSeconds(void) const { return m_ApcWaitSeconds; }

	// Another controller (CpuTactics) that runs some computer units itself:
	// the dispatcher leaves those alone. Not saved: set it again after loading.
	typedef bool (*UnitOwner)(const void *Owner, Handle h);
	void SetUnitOwner(UnitOwner Check, const void *Owner) { m_OwnerCheck = Check; m_Owner = Owner; }
	// A unit of a computer team the dispatcher gives no job of its own: no
	// patrol, hunt, escort, service, APC, turret or leader role.
	bool IsUnassigned(Handle h) const;
	// The block after the APC fields ends with CpuTactics' state when this
	// is true (LoadApcs read the "TC" tag).
	bool TacticsFollow(void) const { return m_TacticsFollow; }
	// The idle mine planner's block (IdleMinesHost) comes between the APC
	// block and the tactics when this is true (LoadApcs read the "TG" tag).
	bool MinesFollow(void) const { return m_MinesFollow; }
	// A DLLMinelayer craft: its belt route comes first, the idle mine planner
	// may take it while it has none (T-335).
	bool IsMinelayer(Handle h) const;
	// Computer turrets take the human side's Defend (UnitDefense's base
	// posts): with Start the defender takes turret h on, else it says whether
	// h holds a job there. Not saved: set it again after loading.
	typedef bool (*TurretDefender)(const void *Owner, Handle h, bool Start);
	void SetTurretDefender(TurretDefender Defender, const void *Owner) { m_TurretDefender = Defender; m_DefenderOwner = Owner; }
	// The hardpoints (bit 0 = hardpoint 1) a computer team's craft may fire
	// at its difficulty: every WeaponMask<n> and MinWeaponMask of the
	// "<Level>WeaponSlot<n>" sections of its config, so an Easy ivtank keeps
	// to its cannon and guns. All five without a difficulty or a config.
	// The weapon choice (T-648, WeaponChoiceHost.h) picks among them.
	int WeaponCap(Handle h) const;

private:
	enum Role { ROLE_NONE = 0, ROLE_PATROL, ROLE_HUNT, ROLE_TURRET, ROLE_MINELAYER, ROLE_ESCORT, ROLE_SERVICER, ROLE_APC,
		ROLE_COMMANDER, ROLE_LIEUTENANT };
	// What the hover controller may do with an APC this turn: stay out of the
	// native process, remember an ordered point, wait out our own Stop, fly
	// round the target to its own flank, or turn in to its landing station.
	enum { APC_NATIVE = 0, APC_HOLD, APC_HELD, APC_ATTACK, APC_FLANK };
	// Air Raid (the Hunt command on a human team's APCs): not raiding, asked
	// to join this turn, raiding with its squad, or gone to refill soldiers.
	enum { APC_RAID_NONE = 0, APC_RAID_JOIN, APC_RAID_ON, APC_RAID_RELOAD };
	// m_ApcDropped: 1 down for our drop, 2 its soldiers called back aboard.
	enum { APC_BOARDING = 2 };

	bool FindConfig(const char *ODFName, char *Config, size_t ConfigSize) const;
	void RandomizeWeapons(Handle h, const char *Config, int Difficulty) const;
	float ConfigFloat(const char *Config, int Difficulty, const char *Name) const;
	bool PickPath(int Team, const char *Kind, char *Path, size_t PathSize) const;
	bool PickMinePath(int Team, char *Path, size_t PathSize) const;
	int AddUnit(Handle h, int Team);
	void AddTeamUnit(Handle h, const char *ODFName, const char *ObjClass, int Team);
	void OrderUnit(int u);
	void BuildReplacements(void);
	bool QueueReplacement(Handle h, bool BeforeExplosion);
	void CheckReplaceable(void);
	void Escort(int u);
	void ServeAssault(int u);
	void MoveApc(int u);
	void StartApcAttack(int u, Handle Target);
	void FlankApc(int u, const Vector &Pos);
	Vector ApcStation(int u, const Vector &Target) const;
	void LiftApc(int u);
	void StartRaids(void);
	bool RaidNext(int u);
	Handle PickRaidTarget(int u, const Vector &From) const;
	int RaidClaims(int Team, Handle Target, int Squad) const;
	int RaidTargetCount(int Team) const;
	void MoveApcs(int TPS);
	struct NativeOrbit {
		int sequence=0,team=0,ring=0,tps=10;
		float x=0,z=0,radius=0,phase=0;
		bool active=false;
	};
	// Transient trajectories are pinned to each native snapshot, never saved
	// or read back into the authoritative APC job/state arrays.
	NativeOrbit m_OrbitSource[MAX_UNITS]={};
	NativeOrbit m_OrbitPrediction[2][MAX_UNITS]={};
	int m_OrbitLastTurn[2]={-1,-1};
	void PublishApcOrbit(int u, int TPS);
	void FlyApcOrbit(Handle h, const NativeOrbit &Plan, const NativeOrbit *Plans);
	bool TransferApcs(bool Loading);
	bool TransferLeads(bool Loading);
	bool TransferTurretFights(bool Loading);
	void Leash(int u);
	void ReactIdle(int u);
	void WatchGuarded(int u);
	int FindUnit(Handle h) const;
	bool IsLeaderAlive(Handle h, int Team) const;
	void SpawnLeaders(int TPS);
	void MakeLeader(int u, int Team, bool IsCommander);
	void LeaderLabel(int u, char *Label, size_t Size) const;
	void KeepLeaderLabels(void);
	char *LeaderODF(int Team) { return (char *)&m_TeamLeaderODFInts[8 * Team]; }
	const char *LeaderODF(int Team) const { return (const char *)&m_TeamLeaderODFInts[8 * Team]; }
	void Commander(int u);
	void Lieutenant(int u);
	bool LeaderManeuver(int u, Handle FightTarget);
	void Unstick(int u, int TPS);
	bool RestartStalledFight(int u, const Vector &Pos, int Command, int Seconds);
	bool TurretUnderFire(int u, int TPS);
	void SonicMorph(int u);
	bool OwnedElsewhere(Handle h) const { return (m_OwnerCheck != NULL) && m_OwnerCheck(m_Owner, h); }
	bool PoolToRoam(int Team, Vector &Where);
	int SafePools(int Team, int *Pools) const;
	bool FallBack(int u);
	const char *TeamName(int Team) const;
	bool PoolForTurret(int u, Vector &Where);
	int CountGuards(Handle Target, int Role) const;
	static void Track(Handle *List, int Max, Handle h);
	Handle RandomScrap(void);
	void Hunt(int u);
	void HuntLook(int u);
	void MoveTurret(int u);
	bool GotoTurret(int u, const Vector &Wanted);
	void CheckTurretTerrain(int u);
	void CheckService(int u);
	int CountRole(int Team, int Role) const;

	bool
		b_first,
		m_TeamHasPlan[MAX_TEAMS],
		m_TeamUnitsService[MAX_TEAMS],
		m_CommanderOn,
		m_TeamHasBase[MAX_TEAMS], // SetCommanderBase() was called
		b_last;
	// Outside the historical raw bool record; the TE extension saves the
	// teams' policy, the TF extension the player's switch after it.
	bool m_TeamEnhanceWeapons[MAX_TEAMS]{};
	bool m_EnhanceWeaponsOption{};

	float
		f_first,
		m_UnitServiceChance[MAX_UNITS],
		m_UnitRepairRatio[MAX_UNITS],
		m_ReplacePos[3 * MAX_REPLACE],
		m_TeamBase[3 * MAX_TEAMS], // SetCommanderBase()
		f_last;

	Handle
		h_first,
		m_Unit[MAX_UNITS],
		m_Scrap[MAX_SCRAP],
		m_TeamConstructor[MAX_TEAMS], // newest constructor, escorted when no assault unit is
		m_Replaceable[MAX_REPLACEABLE], // ReplaceExplode = false objects
		m_UnitTarget[MAX_UNITS],  // what an escort or service truck looks after
		m_Pools[MAX_POOLS],
		m_Assault[MAX_ASSAULT],
		m_Towers[MAX_TOWERS],
		m_TeamCommander[MAX_TEAMS],
		m_Waiting[MAX_WAITING],
		h_last;

	int
		i_first,
		m_TurnCounter,
		m_NumUnits,
		m_NumScrap,
		m_TeamDifficulty[MAX_TEAMS],
		m_TeamMaxPatrol[MAX_TEAMS],
		m_TeamMaxHunt[MAX_TEAMS],
		m_TeamMaxEscort[MAX_TEAMS],
		m_NumReplaceable,
		m_ReplaceableDone[MAX_REPLACEABLE], // 1 once replaced, until it leaves the world
		m_UnitTeam[MAX_UNITS],
		m_UnitRole[MAX_UNITS],
		m_UnitFlags[MAX_UNITS],   // UNIT_* bits
		m_UnitIdleChecks[MAX_UNITS],
		m_NumReplace,
		m_ReplaceTeam[MAX_REPLACE],
		m_ReplaceODFInts[8 * MAX_REPLACE], // ODF names, 32 bytes each
		m_NumHumans,
		m_NumWaiting,
		m_TeamName[MAX_TEAMS],    // 1 + index into the name list, 0 = none yet
		m_UnitName[MAX_UNITS],    // lieutenants: 1 + index into the name list
		m_TeamLeaderTurn[MAX_TEAMS], // turn a lost commander may come back, 0 = not waiting
		m_TeamLeaderODFInts[8 * MAX_TEAMS], // commander ODF names, 32 bytes each
		i_last;

	// APC hover and assault state. Declared after i_last: Save() serializes
	// only the marked ranges, so the old layout stays as it was; SaveApcs()
	// writes this block after the mission tail.
	float
		m_ApcAnchor[2 * MAX_UNITS], // x, z
		m_ApcPhase[MAX_UNITS],
		m_ApcRadius[MAX_UNITS],
		m_ApcStation[2 * MAX_UNITS], // x, z: ordered hold point, else attack station
		m_ApcBearing[MAX_UNITS],     // assault: this APC's side of the target, radians
		m_ApcWaypoint[2 * MAX_UNITS]; // assault: the flank point it is flying to
	int
		m_ApcSeen[MAX_UNITS],
		m_ApcMode[MAX_UNITS],   // APC_*
		m_ApcDropped[MAX_UNITS], // unloaded by our own attack order
		m_ApcRing[MAX_UNITS],   // idle: which of the concentric circles it flies
		m_ApcTarget[MAX_UNITS], // attack target handle
		m_ApcRaid[MAX_UNITS],   // APC_RAID_*
		m_ApcSquad[MAX_UNITS],  // Air Raid: the squad of 2-3 craft it flies with
		m_ApcWaitSeconds;       // APC_WAIT_*: longest stay on the ground after a drop

	// Saved after the APC fields (SaveApcs), so a loaded game or a network
	// join steers the leaders and turrets exactly like the other machines.
	// Leaders: the spot a commander or lieutenant was last seen moving from,
	// and since when (LeaderManeuver: a craft stuck there hops free). The
	// other computer craft use the same fields for Unstick.
	Handle m_LeaderHandle[MAX_UNITS];
	float m_LeaderAnchor[2 * MAX_UNITS]; // x, z
	int m_LeaderAnchorTurn[MAX_UNITS];
	// Turrets: the Go To destination already checked for cliffs and the map
	// edge, so a turret on its way there is not re-planned from mid-route.
	float m_TurretGoal[2 * MAX_UNITS]; // x, z
	int m_TurretGoalSet[MAX_UNITS];
	// Turrets that stopped on their way to fight (TurretUnderFire): the foe,
	// the last enemy hit seen, and the turn the fight began.
	Handle m_TurretFight[MAX_UNITS];
	float m_TurretShot[MAX_UNITS];
	int m_TurretFightTurn[MAX_UNITS];
	// Scion craft with a sonic cannon (SonicMorph): the target an order of
	// ours to morph or unmorph broke off, attacked again once the morph is done.
	Handle m_MorphTarget[MAX_UNITS];
	UnitOwner m_OwnerCheck = NULL; // SetUnitOwner(); never saved
	const void *m_Owner = NULL;
	TurretDefender m_TurretDefender = NULL; // SetTurretDefender(); never saved
	const void *m_DefenderOwner = NULL;
	bool Defended(Handle h) const { return (m_TurretDefender != NULL) && m_TurretDefender(m_DefenderOwner, h, false); }
	bool Defend(Handle h) const { return (m_TurretDefender != NULL) && m_TurretDefender(m_DefenderOwner, h, true); }
	bool m_TacticsFollow = false;  // LoadApcs() read the "TC" tag (not saved)
	bool m_MinesFollow = false;    // LoadApcs() read the "TG" tag (not saved)

	TauntHandler m_Taunt;

	enum { UNIT_CAN_REPAIR = 1, UNIT_CAN_RELOAD = 2 };
};

#endif // AI_DISPATCH_H__
