#ifndef CPU_DIRECTOR_H__
#define CPU_DIRECTOR_H__

#include <ScriptUtils.h>

#include "AiDispatch.h"
#include "Portals.h"
#include "Attachments.h"
#include "WorldRules.h"
#include "Carriers.h"
#include "UnitOrders.h"
#include "UnitRadio.h"
#include "HoverAces.h"
#include "CpuTactics.h"
#include "IdleMinesHost.h"
#include "ExtractorRegenHost.h"

// Runs the computer teams of a skirmish: where their bases go, their
// starting forces, alliances, AIP plans, scrap, siege and assault
// reactions, and defeat. Used by Instant.dll for every map that is not a
// stock IA map; meant to be shared with Strategy02.dll for MPI.
//
// Two rule sets:
// - IA rules: the 1.3 Instant Action behavior (scrap rate from the
//   computer force, 40 starting scrap, plain starting force).
// - MPI rules: the 1.3 MPI behavior (MPInstant.cpp): an extra scrap
//   bonus that shrinks with the number of humans, +10 scrap every 2000
//   turns for a large computer force, a bigger starting force, 60
//   starting scrap, separate turret/non-turret skills for both sides.
//
// Everything here is lockstep-safe: it only reads the Settings it is given
// and game state, so every machine in a multiplayer game does the same.
class CpuDirector
{
public:
	enum {
		MAX_CPUS = 14,     // FFA skirmish: human team 1, computers 2..15
		MAX_MPI_CPUS = 10, // multiplayer MPI keeps its existing settings
		FIRST_CPU_TEAM = 6, // non-FFA computers use teams 6..15
		MAX_CPU_SCAVS = 15, // scavs per computer that trigger a cleanup
		MIN_CPU_SCAVS_AFTER_CLEANUP = 5,
		DEFAULT_FIRST_AIP_SWITCH = 180, // seconds
	};

	enum AIPType {
		AIPType0 = 0,
		AIPType1,
		AIPType2,
		AIPType3,
		AIPTypeA,
		AIPTypeL,
		AIPTypeS,
		MAX_AIP_TYPE,
	};

	struct Settings
	{
		int NumWanted;
		bool FfaSkirmish;           // use Player_2..15 as well as Enemy_2..15 bases
		int WantedRace[MAX_CPUS];   // ASCII race letter of each computer asked for
		int WantedGroup[MAX_CPUS];  // alliance group; same group = allies
		const char *AIPBase;        // custom AIP base name, "" for stock
		int HumanRace;              // used in stock AIP names
		const char *RecyclerODF;    // CPU recycler, first letter replaced by the race; "" for *vrecycpu
		const char *Variant;        // ODF suffix of the starting units, e.g. "_vsr" (see GetStartingVariant)
		bool MpiRules;              // MPI rules instead of IA rules (see class comment)
		int Force;                  // 0..3: starting force and scrap cheat of the computers
		int TurretSkill;            // SetSkill() for computer turrets
		int Skill;                  // SetSkill() for other computer units
		int HumanTurretSkill;       // SetSkill() for human-side turrets, -1 = leave alone
		int HumanSkill;             // SetSkill() for other human-side units, -1 = leave alone
		int NumHumans;              // human players, for the MPI scrap bonus
		int FirstAIPSwitch;         // seconds until AIP 0 moves on without a human recycler building; 0 = 180, < 0 = never
		int HumanGroup;             // alliance group of the human side
		bool AiCommander;           // AI Commander option (AiDispatch): named commander and lieutenants
		bool EnhanceAIWeapons;      // T-739 "Enhance AI weapons" (AiDispatch): random starting weapon upgrades, default off
		HoverAces::Settings Hover;     // hover aces of the hostile computers (HoverAces)
		HoverAces::Settings HoverAlly; // ... of the human side and its allied computers
		bool SetAlliances;          // Ally()/UnAlly() by group
		int NumHumanTeams;
		int HumanTeams[MAX_TEAMS];  // teams of the human side; [0] is the commander team
		int NumHumanBases;
		Vector HumanBases[MAX_TEAMS]; // computer bases keep away from these
		// CpuTactics: 1 + the brain (Easy, Medium, Hard), 0 = from Skill.
		int Brain;
		// Computer Scrap: CpuTactics::SCRAP_* + 1, 0 = the force-based income.
		int ScrapLevel;
	};

	CpuDirector(void);

	// Clears all state. Setup() and SetupSingle() call it themselves.
	void Init(void);

	// Picks a base for every wanted computer (Enemy_<team> paths first, then
	// free spawnpoints far from the human bases), builds the starting forces
	// and sets alliances. Call Start() once the human side is built too.
	void Setup(const Settings &s);

	// Stock IA maps: one computer on Team. Call before building its units
	// at the map's labelled paths, then SetRecycler().
	void SetupSingle(int Team, int Race, const Settings &s);
	void SetRecycler(int k, Handle h);

	// Gives every computer its first plan (AIP 0, or 1/3 when a human
	// recycler building already stands). Returns true if a plan was set.
	bool Start(void);

	int NumCPUs(void) const { return m_NumCPUs; }
	int Team(int k) const { return m_CPUTeamNum[k]; }
	int Race(int k) const { return m_CPURace[k]; }
	Handle Recycler(int k) const { return m_CPURecycler[k]; }
	bool IsDefeated(int k) const { return m_CPUDefeated[k] != 0; }
	bool IsHostile(int k) const { return m_CPUGroup[k] != m_HumanGroup; }
	bool IsHumanTeam(int Team) const;
	int FindCPU(int Team) const;
	// IA and MPI use blue for the human side and red for the primary CPU side.
	// Reapply from saved races/groups after loading; other network modes retain native colors.
	void ApplyInstantTeamColors(void) const;

	// Human players in the game, for the MPI scrap bonus (multiplayer
	// counts change as players join and leave).
	void SetNumHumans(int NumHumans) { m_NumHumans = (NumHumans > 0) ? NumHumans : 1; m_Ai.SetNumHumans(m_NumHumans); }

	// A commander attacking a player calls this (a chat taunt). Not saved.
	void SetTauntHandler(AiDispatch::TauntHandler Handler) { m_Ai.SetTauntHandler(Handler); }
	// Computer k's name for chat with the AI Commander on, else NULL.
	const char *LeaderName(int k) const { return ((k >= 0) && (k < m_NumCPUs)) ? m_Ai.LeaderName(m_CPUTeamNum[k]) : NULL; }

	// Sets the AIP of type Type for computer k, or for all of them. Returns
	// true if at least one plan changed.
	bool SetPlan(int k, AIPType Type);
	bool SetAllPlans(AIPType Type);

	// Late game (the human builds artillery or bombers): every computer
	// switches to its late plan once. Returns true if a plan changed.
	bool StartLateGame(void);

	// Object callbacks. AddObject returns true when it switched plans
	// (the human built a recycler building).
	bool AddObject(Handle h, const char *ObjClass, const char *ODFName, float RandomNum);
	void DeleteObject(Handle h, const char *ObjClass);
	// T-972: a world-0 hull hit, for the extractor self-repair timer.
	void ObserveExtractorDamage(Handle h, int TPS);

	// Once per Execute(): scrap income and the AIP switches (first stage,
	// siege, anti-assault). Returns true if any plan changed.
	bool Execute(int TPS);

	// Notes computers that lost their recycler (and factory). Returns how
	// many hostile computers are still in the game, or -1 if there is no
	// hostile computer at all.
	int UpdateDefeats(void);

	void ApplyAlliances(void);

	// The map's starting loose scrap goes away (VSR ivar117 = 1).
	void RemoveLooseScrap(void) { m_Ai.RemoveLooseScrap(); }

	// VSR world rules (see WorldRules.h).
	void SetKeepNavsInside(bool On) { m_World.SetKeepNavsInside(On); }
	// Instant Action: hover aces settings changed in the Esc menu (local
	// games only, see HoverAces::PollInstantOptions).
	void PollHoverOptions(int TPS) { m_Aces.PollInstantOptions(TPS); }
	void PrimeHoverOptions(void) { m_Aces.PrimeInstantOptions(); }
	// Reactive Go To for the local player's combat craft (UnitOrders);
	// local games only.
	void SetReactiveGoto(bool On) { m_Orders.SetReactiveGoto(On); }
	// Mission PreGetIn in world 0 (T-785, see UnitOrders::NoteBoarding).
	void NoteBoarding(Handle Pilot, Handle Craft) { m_Orders.NoteBoarding(Pilot, Craft); }
	// Unit orders settings from the Esc menu (Esc > VRV Orders; Instant Action).
	void SetMenuOrders(bool On) { m_Orders.SetMenuOptions(On); }
	// Chillzone (T-493): new units take no job (UnitOrders::SetLeaveNewUnits).
	void SetLeaveNewUnits(bool On) { m_Orders.SetLeaveNewUnits(On); }
	int Brain(void) const { return m_Tactics.GetBrain(); }
	// AiDispatch's turret defender (see CpuDirector.cpp).
	bool DefendTurret(Handle h, bool Start);
	// T-335: h is run by another controller, so the idle mine planner leaves it
	// alone; and the order on h is one of the director's own (the radio keeps it off the air).
	bool MineCraftBusy(Handle h) const;
	bool OwnsAutonomousOrder(Handle h, int Cmd, Handle Who) const;
	bool EscapeCommand(unsigned long CRC) { return m_Orders.EscapeCommand(CRC); }
	bool NativeCommandKey(int key) { return m_Orders.NativeCommandKey(key); }
	// Shields (UnitOrders::ShieldDamage): every hit, before the hull.
	float ShieldDamage(int World, Handle Victim, float Damage, bool Script) { return m_Orders.ShieldDamage(World, Victim, Damage, Script); }
	void PreOrdnanceHit(Handle Shooter, Handle Victim, int OrdnanceTeam, const char *OrdnanceODF)
	{
		m_World.PreOrdnanceHit(Shooter, Victim, OrdnanceTeam, OrdnanceODF);
	}

	bool Save(bool missionSave);
	bool Load(bool missionSave);
	bool PostLoad(bool missionSave);
	// State added after VRV 0.0.1 (hover aces, hunt fights) goes last in the
	// mission's save, after everything 0.0.1 saved. The game's save reader
	// fails the whole load ("SAVEGAME CORRUPT AT OFFSET") when a DLL reads past
	// its data, so LoadTail() reads only when m_TailVersion says the tail is
	// there; 0.0.1 saves load without it.
	bool SaveTail(bool missionSave);
	bool LoadTail(bool missionSave);
	bool PostLoadTail(bool missionSave);

private:
	void CopyCommonSettings(const Settings &s);
	void SetupCommanders(void);
	bool FindAIPFile(char *AIPFile, size_t AIPFileSize, const char *Base, int k, AIPType Type) const;
	void BuildStartingForce(int k, const Vector &Base);
	void AddScav(int k, Handle scavHandle);
	enum PlanResult { PLAN_SET, PLAN_MISSING, PLAN_BLOCKED };
	PlanResult TryPlan(int k, AIPType Type);
	bool ApplyLateGamePlan(int k);
	Vector BaseFront(int Team, const Vector &Home) const;
	bool PrepareBaseLayout(int k, const char *AIPFile);
	bool FirstSwitch(void);
	Handle NearestSiegeEnemy(int k) const;
	void DeployRecycler(int k);

	bool
		b_first,
		m_MpiRules,
		m_SetAlliances,
		m_PastAIP0,       // the computers moved on from AIP 0
		m_LateGame,
		m_CPUSiegeOn[MAX_CPUS],
		m_CPUAntiAssault[MAX_CPUS],
		m_CPUHaveArmory[MAX_CPUS],
		m_CPUDefeated[MAX_CPUS],
		m_CPUDeployed[MAX_CPUS], // its recycler deployed once
		b_last;

	Handle
		h_first,
		m_CPURecycler[MAX_CPUS],
		m_CPUScavList[MAX_CPUS][MAX_CPU_SCAVS],
		h_last;

	int
		i_first,
		m_NumCPUs,
		m_HumanGroup,
		m_HumanRace,
		m_Force,
		m_TurretSkill,
		m_Skill,
		m_HumanTurretSkill,
		m_HumanSkill,
		m_NumHumans,
		m_FirstAIPSwitch,   // seconds, < 0 = never
		m_TurnCounter,
		m_AssaultCounter,   // human assault tanks and walkers
		m_NumHumanTeams,
		m_HumanTeams[MAX_TEAMS],
		m_CPUTeamNum[MAX_CPUS],
		m_CPURace[MAX_CPUS],
		m_CPUGroup[MAX_CPUS],
		m_CPULastPlan[MAX_CPUS],    // -1 until a plan was set
		m_CPUMissingPlans[MAX_CPUS], // bit per AIPType whose file does not exist
		m_CPUSiegeCounter[MAX_CPUS],
		m_CPUCommBunkerCount[MAX_CPUS],
		m_NumCPUScavs[MAX_CPUS],
		m_CPUDeployTries[MAX_CPUS],
		m_CPUDeployWaits[MAX_CPUS], // DeployWatch.h: checks standing and checks on this deploy order
		m_AIPBaseInts[15],       // custom AIP base (60 bytes), stored as ints for Load/Save
		m_TailVersion,           // kTAIL_VERSION: this save has SaveTail() data. In VRV
		                         // 0.0.1 this was the AIP base's 16th int, always 0.
		m_RecyclerODFInts[16],   // CPU recycler ODF (64 bytes)
		m_VariantInts[4],        // starting variant (16 bytes)
		i_last;

	char *AIPBase(void) { return reinterpret_cast<char *>(m_AIPBaseInts); }
	const char *AIPBase(void) const { return reinterpret_cast<const char *>(m_AIPBaseInts); }
	char *RecyclerODF(void) { return reinterpret_cast<char *>(m_RecyclerODFInts); }
	const char *RecyclerODF(void) const { return reinterpret_cast<const char *>(m_RecyclerODFInts); }
	// VSR AIP extras: difficulty weapons, unit service, patrol/hunt, idle
	// turrets. Saved after the arrays above.
	AiDispatch m_Ai;
	Portals m_Portals;
	Attachments m_Attachments;
	WorldRules m_World;
	Carriers m_Carriers;
	UnitOrders m_Orders;
	UnitRadio m_Radio; // not saved
	HoverAces m_Aces; // saved by SaveTail(), last in the mission data
	CpuTactics m_Tactics; // saved after the APC block (AiDispatch "TC")
	IdleMinesHost m_Mines; // T-335: saved between the APC block and the tactics (AiDispatch "TG")
	ExtractorRegenHost m_Regen; // T-972: saved after the tactics, so older tails still load
	bool m_LoadTail;  // the save being loaded has SaveTail() data (not saved)
	bool m_ApcLoaded; // LoadTail() read the APC block (not saved)
	bool m_TacticsLoaded; // LoadTail() read CpuTactics' block (not saved)
	bool m_MinesLoaded; // LoadTail() read the idle mine block (not saved)
	bool m_RegenLoaded; // LoadTail() read the extractor regen block (not saved)

	char *Variant(void) { return reinterpret_cast<char *>(m_VariantInts); }
	const char *Variant(void) const { return reinterpret_cast<const char *>(m_VariantInts); }
};

#endif // CPU_DIRECTOR_H__
