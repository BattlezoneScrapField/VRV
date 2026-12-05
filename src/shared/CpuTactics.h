#ifndef CPU_TACTICS_H__
#define CPU_TACTICS_H__

#include <ScriptUtils.h>
#include <vector>

// The computer teams' own tactics, on top of what their AIP plans do
// (docs/AI_TACTICS.md):
//
// - Raids: a few fast craft gather on one side of their base, swing round to
//   the flank of an enemy economy target (extractors, scavengers,
//   constructors, service trucks, power), strike it together and pull back
//   when hurt, outnumbered or done. On Hard a raid falls back through an
//   ambush of its own team, so whoever chases it runs into that.
// - Patrols: a pair of craft loops round the team's own pools and a point
//   in front of its base, and fights what comes close. A pool that was just
//   attacked is patrolled first.
// - Ambushes: a group waits beside the enemy's way in (or beside the
//   team's most exposed pool) and falls on the first enemies that pass.
// - Towers: an idle constructor builds gun towers / gun spires at the team's
//   own pools, the front ones and the attacked ones first, and on Hard also
//   further forward; where the tower needs power and none is near, a power
//   plant comes first. The tower is the race's own build item, so ISDF,
//   Scion, Hadean and Cerberi computers all build theirs. Building is paid
//   from the team's own scrap: the constructor drives to the site while the
//   team saves up for it (the AIP cannot spend what is put aside), so a tower
//   is never a free gift. A tower that falls is built again.
// - Home defence: groups out in the field are called back when the base is
//   attacked.
//
// How much a computer does is its brain (the Difficulty): Easy for a new
// player (late, small, direct raids, a patrol and one tower at a pool),
// Medium the balanced game and Hard a veteran's: earlier and more
// operations, flanks, lures, forward towers, and a posture that follows the
// game (on the back foot it ambushes and fortifies, ahead it raids more;
// with the enemy army out of its base, the base economy is fair game).
//
// Nothing starts before the team has its factory (or five minutes after the
// brain's start): the AIP builds its base first, and its first assault
// gathers idle craft that the tactics would otherwise take (seen in play:
// the factory came only at minute nine). Units are taken only while idle
// and given back (a Stop, or a repair trip) afterwards; the AIP and
// AiDispatch run them again from there. Orders go
// out at priority 1, so the team's AI does not take them mid-operation.
// Lockstep-safe: game state, the synced turn and GetRandomFloat only; the
// state is saved after the APC block (AiDispatch "TC" tag).
class CpuTactics
{
public:
	enum Brain { EASY = 0, MEDIUM, HARD, NUM_BRAINS };
	enum {
		MAX_OPS = 24,
		MAX_OP_UNITS = 6,
		MAX_POINTS = 4,       // patrol waypoints
		MAX_FAILED_SITES = 8, // tower sites that failed recently, per team
		MAX_BUILT_KEPT = 16,  // buildings of its own a team remembers (towers are rebuilt)
		MAX_QUEUE = 4,        // buildings of one tower op: power, requirement, support, tower
	};
	enum OpType { OP_NONE = 0, OP_RAID, OP_PATROL, OP_AMBUSH, OP_TOWER, NUM_OP_TYPES };
	enum Stage { ST_GATHER = 0, ST_MOVE, ST_STRIKE, ST_RETREAT, ST_HOLD, ST_BUILD, ST_PLACE, ST_WAIT, NUM_STAGES };
	// Computer Scrap (Instant Action): -1 keeps the force-based income.
	enum { SCRAP_LEGACY = -1, SCRAP_NONE = 0, SCRAP_LOW, SCRAP_NORMAL, SCRAP_HIGH, SCRAP_MAX, NUM_SCRAP_LEVELS };

	// What each brain does. Times in seconds.
	struct Profile
	{
		int thinkSeconds;   // a new operation is considered this often
		int startSeconds;   // nothing before this far into the game
		int raidMax, raidMin, raidSize, raidCooldown; // raids of raidMin..raidSize craft
		int patrolMax, patrolSize;
		int ambushMax, ambushMin, ambushSize, ambushStart;
		int towerMax;       // towers of its own standing at once, outside the AIP's base
		int towerSave;      // seconds the team may save up for one before giving up
		int homeKeep;       // idle combat craft that always stay home
		float retreatHealth; // average group health that calls a retreat, 0: never
		bool flank;         // gather and swing round, else straight in
		bool smartTargets;  // value against defence, else the nearest
		bool recall;        // groups come home when the base is attacked
		bool outnumbered;   // pull back when clearly outnumbered
		bool lure;          // a raid falls back through an ambush
		bool forwardTowers; // towers further forward than the pools
		bool posture;       // adapt raids and ambushes to the game
	};
	static const Profile &ProfileOf(int Brain);
	// Scrap a computer gets per minute at each Computer Scrap level.
	static int ScrapPerMinute(int Level);
	// The scrap due on Turn at Level, without any state: every machine and a
	// loaded game add exactly the same amounts.
	static int ScrapForTurn(int Level, int Turn, int TPS);

	// Whether a unit is free to take (the dispatcher gives it no job), and
	// whether a team has a service bay or truck for a repair trip.
	typedef bool (*FreeCheck)(const void *Owner, Handle h);

	CpuTactics(void);
	~CpuTactics(void);
	CpuTactics(const CpuTactics &) = delete;
	CpuTactics &operator=(const CpuTactics &) = delete;
	void Init(void);
	void SetFreeCheck(FreeCheck Check, const void *Owner) { m_FreeCheck = Check; m_FreeOwner = Owner; }

	// Game settings: the brain (Difficulty) and Computer Scrap. Saved.
	void Configure(int Brain, int ScrapLevel);
	int GetBrain(void) const { return m_Brain; }
	// A fresh look at the team's standing: Posture -1 behind, 0 even, 1 ahead
	// (Hard only; else 0), and whether enemies are at its base. Game state
	// only, so every machine (a network join too) sees the same.
	void Look(int Team, int &Posture, bool &Threatened);
	int GetScrapLevel(void) const { return m_ScrapLevel; }
	bool IsConfigured(void) const { return m_Configured != 0; }
	// A computer team that plays with these tactics.
	void AddTeam(int Team);

	void Execute(int Turn, int TPS);
	// True for a unit in one of the operations (AiDispatch leaves it alone).
	bool Owns(Handle h) const;
	// True while a wounded/low-ammo unit is on an active tactics retreat/service trip.
	bool IsRetreating(Handle h) const;
	int CountOps(int Team, int Type) const;

	// After the APC block: written always, read when AiDispatch saw "TC".
	bool Save(void);
	bool Load(void);
	void PostLoad(void);

	struct Op
	{
		int type, team, stage, stageTurn, startTurn, lastContact, step, size, kills, side, numPoints, numUnits;
		int bank; // towers: scrap the team has put aside for the building
		Handle target, rig;
		Handle units[MAX_OP_UNITS];
		float goal[2], flank[2], rally[2], site[2];
		float points[2 * MAX_POINTS];
		// Towers: the buildings in turn (queue[pos] is the one now), which of
		// them go up at home (bit per step), and the pool or point they guard.
		char queue[MAX_QUEUE][32];
		int numQueue, pos, homeMask;
		float anchor[2];
	};

private:
	// One look at the world, rebuilt from game state (never saved).
	enum Kind { K_OTHER = 0, K_COMBAT, K_ECON, K_TOWER, K_POWER, K_BASE, K_POOL, K_BUILDING, K_POD };
	struct Thing
	{
		Handle h;
		int team, kind, value;
		bool mobile, fast, heavy, constructor, raider, turret;
		float health;
		Vector pos;
		const char *odf; // GetCachedODFInfo name, NULL when unknown
	};
	struct TeamView
	{
		bool active, hasHome, hasEnemy, threatened;
		Vector home, enemyHome, dir, side;
		float enemyDistance;
		int ownCombat, enemyCombat, enemyCombatAtHome, posture; // posture: -1 back foot, 0 even, 1 ahead
	};

	void Scan(void);
	void BuildView(int Team, TeamView &V) const;
	bool Hostile(int Team, int Other) const;
	bool FreeUnit(const Thing &T, int Team) const;
	int Candidates(int Team, const TeamView &V, int Type, Handle *Out, int Max) const;
	Op *NewOp(int Type, int Team);
	void Think(int Team, const TeamView &V);
	bool BaseStands(int Team);
	bool StartRaid(int Team, const TeamView &V);
	bool StartPatrol(int Team, const TeamView &V);
	bool StartAmbush(int Team, const TeamView &V);
	bool StartTower(int Team, const TeamView &V);
	bool IsScionSpireTeam(int Team) const;
	int TowerLimit(int Team) const;
	int TowersStanding(int Team) const;
	int FieldTowersStanding(int Team, const TeamView &V) const;
	int PowerCredit(int Team) const;
	void KeepBuilt(int Team, Handle h);
	void SaveUp(Op &O, int Cost);
	void Refund(Op &O, int Amount);
	void Waiting(int Team, int Why);
	Handle PickRaidTarget(int Team, const TeamView &V, const Vector &From, float MaxRange, bool Near) const;
	int DefenceAt(int Team, const Vector &Pos, float Range) const;
	int HostileCombatNear(int Team, const Vector &Pos, float Range) const;
	Handle NearestHostile(int Team, const Vector &Pos, float Range, bool CombatOnly) const;
	bool Harassed(Handle h) const;
	bool GroundFor(const Vector &Want, Vector &Out, float Margin) const;
	bool RingSite(int Team, const Vector &Center, const Vector &Toward, const float *Radii, int NumRadii, float Clear,
		Vector &Out, int MaxSwing = 6) const;
	bool BuildingSite(int Team, const Vector &Anchor, const Vector &Toward, Vector &Out, int MaxSwing = 6) const;
	bool SupportNear(int Team, const Vector &Where, char Rule, float Range, Vector &Out) const;
	bool PlaceFor(int Team, const TeamView &V, const char *ODF, const Vector &Anchor, bool Home, Vector &Out) const;
	bool SiteFailed(int Team, const Vector &Pos) const;
	void FailSite(int Team, const Vector &Pos);
	bool TeamProvides(int Team, const char *Name) const;
	bool PickBuild(int Team, Handle Rig, int Role, bool Strong, char *Out, size_t OutSize, bool Met) const;
	bool PickProvider(int Team, Handle Rig, const char *Name, int Depth, char *Out, size_t OutSize) const;
	bool PickSupport(int Team, Handle Rig, char Rule, char *Out, size_t OutSize) const;
	int TowerChoices(int Team, Handle Rig, bool Strong, char Out[][32], int Max) const;
	int Held(int Team) const;

	void Update(Op &O, int Index, const TeamView &V);
	void UpdateRaid(Op &O, const TeamView &V);
	void UpdatePatrol(Op &O, const TeamView &V);
	void UpdateAmbush(Op &O, const TeamView &V);
	void UpdateTower(Op &O, int Index, const TeamView &V);
	bool KeepUnits(Op &O); // drops dead or taken units; false when none are left
	bool Ours(const Op &O, Handle h) const;
	Vector Centroid(const Op &O, float *Health) const;
	void GoAll(Op &O, const Vector &Where);
	void GoHalves(Op &O, const Vector &A, const Vector &B);
	void AttackAll(Op &O, Handle Target);
	void HoldAll(Op &O);
	void Release(Op &O, const char *Why);
	void SetStage(Op &O, int Stage);
	bool Retreating(const Op &O, const TeamView &V, const Vector &Center, float Health) const;
	// A craft under kSERVICE_HEALTH/AMMO leaves its operation for a pod
	// (ServiceTrip.h, T-846), else home, and comes back to the AIP when it is
	// whole.
	bool NeedsService(Handle h) const;
	Handle ServicePod(int Team, const Vector &Where, bool Hurt, const Handle *Taken, int NumTaken) const;
	bool SendForService(int Team, Handle h, Handle *Taken, int &NumTaken);
	// A hurt construction rig with no job goes to a repair pod on its own.
	// Building always wins: a rig with an order is never pulled off the site.
	void RepairIdleRigs(void);
	void RetreatWoundedUnits(void);
	// T-911 (PocketService.h, owner SRC-794), T-1030 (SRC-903): on its own
	// repair/rearm trip a craft spends pocket charges throughout the trip back
	// to base whenever it has charges and was not hit in 15 s (skipping
	// immediately if 0 charges remain), and stocks both back at a bay.
	bool AiPocketService(int Team, Handle h, bool OnTrip = false);
	void TrackServiceTrip(Handle h);
	void TrackRetreatTrip(Handle h);
	void PublishRetreatTrips(void);
	void AiPocketTrips(void);
	void PocketStock(void);
	int ServiceUnits(Op &O);
	// The recycler builds its own service pod when none stands by the base.
	void HomePods(int Team);

	int m_Turn, m_TPS;
	int m_Configured, m_Brain, m_ScrapLevel;
	int m_TeamOn[MAX_TEAMS];
	int m_NextThink[MAX_TEAMS], m_NextRaid[MAX_TEAMS], m_TowersBuilt[MAX_TEAMS], m_NextTower[MAX_TEAMS];
	int m_NextPod[MAX_TEAMS];      // next look at the base's service pods
	int m_PodDoneTurn[MAX_TEAMS];  // the CMD_DONE for a queued pod, 0: none
	int m_Round[MAX_TEAMS]; // which operation a team considers first, in turn
	int m_Started[MAX_TEAMS]; // the team's base stands (a factory): its operations may begin
	float m_FailedSite[MAX_TEAMS][2 * MAX_FAILED_SITES];
	int m_FailedUntil[MAX_TEAMS][MAX_FAILED_SITES];
	Handle m_Built[MAX_TEAMS][MAX_BUILT_KEPT]; // the buildings each team's tactics put up
	Op m_Ops[MAX_OPS];

	// Not saved.
	int m_Waiting[MAX_TEAMS]; // the last reason logged for a team not building
	FreeCheck m_FreeCheck;
	const void *m_FreeOwner;
	Thing *m_Things;
	int m_NumThings, m_MaxThings;
	int m_ScanTurn;
	float m_MinX, m_MaxX, m_MinZ, m_MaxZ;
	TeamView m_View[MAX_TEAMS];
	std::vector<Handle> m_ServiceTrips;
	std::vector<Handle> m_RetreatTrips;
};

#endif // CPU_TACTICS_H__
