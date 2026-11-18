#ifndef INSTANTMISSION_H__
#define INSTANTMISSION_H__

#include "../shared/DllBase.h"
#include "../shared/CpuDirector.h"

// Instant Action, extended by VRV into a skirmish:
//
// - Stock IA maps (they have a "RecyclerEnemy" path) play exactly as in 1.3:
//   one CPU team, everything placed at the map's labelled paths.
// - Any other map (VSR IA maps, multiplayer strat maps wrapped for IA) is a
//   skirmish run by CpuDirector: up to 14 computer teams on FFA maps, each
//   with its own race, AIP and alliance group. FFA also uses Player_2..15
//   bases; other maps keep Enemy_6..15 or free spawnpoints.
//
// Shell variables:
//   options.instant.hisrace     race of computer #1
//   options.instant.int7..int15 race of computers #2..#10 (0 = none)
//   options.instant.int4, int6, int27, int31
//                               race of computers #11..#14 (0 = none); radio
//                               buttons need integer variables
//   options.instant.int16       alliance group of the human (1..15)
//   options.instant.int17..26   alliance group of computers #1..#10
//   options.instant.int0..3     alliance group of computers #11..#14
//   options.instant.float0      this map's computer capacity (1..14)
//   options.instant.string0..2  AIP base name, human recycler, CPU recycler
//   options.instant.bool0       player respawn
//   options.instant.bool2       FFA skirmish: player bases can host computers
//   options.instant.bool3       AI Commander: named commander and lieutenants
//   options.instant.bool1       the VRV option pages are in use (set by the
//                               map .inf); a skirmish always plays by the MPI
//                               rules, with these settings, as the MPI netvars:
//   shell.instant.difficulty   computer skill; human units use skill 3
//   shell.instant.computerforce computer force and scrap cheat
//   shell.instant.playerforce  human starting force (Small/Medium/Large)
//   options.instant.int5        human scrap cheat 0..3     (ivar23)
//   options.instant.float1      seconds before the AI leaves AIP 0
//                               without a human recycler; 0 = 180, < 0 never (ivar26)
//   options.instant.int28       sniper: 0 start only, 1 start and respawn, 2 off (ivar16)
//   options.instant.string3     starting list, e.g. stratstartingvsr.odf (svar6)
class instantMission : public DLLBase
{
private:
	// bools
	bool
		b_first,
		m_StartDone,
		m_SetFirstAIP,
		m_CanRespawn, // true if the user can respawn if died (kill/snipe)
		m_MpiRules,   // skirmish: single player MPI rules
		m_VrvPages,   // VRV's option pages set the MPI settings (options.instant.bool1)

		b_last;

	// floats
	float
		f_first,
		f,
		f_last;

	// handles
	Handle
		h_first,
		m_Obj1,
		m_Player,
		m_Recycler, // Human's m_Recycler
		m_Powerup1,
		m_Powerup2,
		m_Powerup3,
		m_Powerup4,

		h_last;

	int m_GameTPS; // How many turns per second there are (10, 15, 20, or 30)

	// A Map Creator map ([VRV] sandbox in its .inf, MapCreatorHost.h): VRV's
	// core without computers, a base or an end (T-452). Read from the map's
	// own file in the first turn, also of a loaded game, so the saved layout
	// stays as it was.
	bool m_SandboxKnown = false, m_Sandbox = false, m_Editing = false;
	Vector m_SandboxSpot = Vector(0.0f, 0.0f, 0.0f);
	void SandboxStart(void);
	// Chillzone ([VRV] chill, ChillzoneHost.h, T-493): a sandbox without
	// Map Creator's cheats; the race on the main screen picks the craft, a
	// dead pilot comes back in it, and every craft fires the owner's weapons.
	bool m_Chill = false;
	void ChillStart(void);
	// Reads the map's .inf once (also in a loaded game): sandbox, Chillzone.
	void KnowSandbox(void);

	// integers
	int
		i_first,
		m_StratTeam,
		m_DllFlag,
		m_TimeCount,
		m_FriendReinforcementTime,
		m_EndCounter,
		m_CompTeam, // team of computer #1
		m_PowerupCounter,
		m_TurnCounter,
		m_MyForce,
		m_MyGoal,
		m_AwareV13,
		m_CPUTeamRace, // race of computer #1
		m_HumanTeamRace,

		m_CompForce,
		m_Difficulty,
		m_GoalVal,
		m_HumanScrapCheat, // MPI rules: options.instant.int5
		m_SniperMode, // as ivar16: 0 sniper rifle at start only, 1 also on respawn, 2 off

		m_ElapsedGameTime,
		m_LastTauntPrintedAt,

		// UGLY CODE ALERT -- storing a string in an array of ints. Done
		// because that simplifies the load/save code quite a lot.
		// Avert your eyes if you're with the coding style police.
		m_CustomAIPInts[8], // == 64 bytes

		m_Skirmish, // nonzero: VRV skirmish layout (see class comment)

		i_last;

protected:
	bool *b_array;
	int b_count;

	float *f_array;
	int f_count;

	int *h_array;
	int h_count;

	int *i_array;
	int i_count;

private:
	char *m_CustomAIPStr; // Points to m_CustomAIPInts . Use this instead
	int m_CustomAIPStrLen; // size, in bytes, of this buffer

	// The computer teams. Saved after the arrays above.
	CpuDirector m_Cpu;

	// Starting variant of the human recycler; only used during setup.
	char m_Variant[16];

public:
	// Calls made from the outside

	// Constructor
	instantMission(void);

	// Housekeeping functions
	bool Load(bool missionSave);
	bool PostLoad(bool missionSave);
	bool Save(bool missionSave);
	void ProcessCommand(unsigned long CRC) override;
	bool NativeCommandKey(int key) override { return m_Cpu.NativeCommandKey(key); }

	// Callback when an object has been built into the world.
	void AddObject(Handle h);
	void DeleteObject(Handle h);

	EjectKillRetCodes PlayerEjected(Handle DeadObjectHandle);
	EjectKillRetCodes ObjectKilled(int DeadObjectHandle, int KillersHandle);
	EjectKillRetCodes ObjectSniped(int DeadObjectHandle, int KillersHandle);
	void Execute(void);
	void PostRun(void) override;
	virtual void DoGenericStrategy();

	// Anchor ordnance (VSR "DLLAnchor").
	virtual void PreOrdnanceHit(Handle shooterHandle, Handle victimHandle, int ordnanceTeam, const char* pOrdnanceODF);
	// Shields (UnitOrders::ShieldDamage): every hit, before the hull.
	virtual void PreDamage(const int curWorld, Handle h, const char* pContext, DAMAGE &dmg);
#ifdef VRV_TEST_HOOKS
	virtual void PostBulletInit(Handle shooterHandle, const Matrix &ordnanceMat, const Vector &ordnanceVel, int ordnanceTeam, float ordnanceLifespan, const char* pOrdnanceODF);
#endif
	// Chillzone: a picked-up weapon becomes the owner's (ChillzoneHost.h).
	void PostPickupPowerup(const int curWorld, Handle me, Handle powerupHandle) override;
	// Service pods: one picked-up pod stocks one pocket charge, and the unit
	// owes its refresh (ServiceRefresh.h, T-928).
	PrePickupPowerupReturnCodes PrePickupPowerup(const int curWorld, Handle me, Handle powerupHandle) override;
	// A pilot getting into an empty craft: VRV keeps the craft's group (T-785).
	PreGetInReturnCodes PreGetIn(const int curWorld, Handle pilotHandle, Handle emptyCraftHandle) override;

private:
	// Rest of calls are internal functions, thus made private.

	virtual void Setup(void);
	virtual void CreateObjectives();
	virtual void TestObjectives();

	// Taunts once a computer plan changed, except for the very first plan.
	void NotePlanChange(bool Changed);
	// A taunt (TauntTypes) in computer #1's name with the AI Commander on.
	void Taunt(int Type);

	// And set up extra race-specific vehicles at pathpoints in the map.
	void SetupExtraVehicles(void);

	// Builds a starting vehicle on the specified team with either ODF1
	// (preferred, if found) or ODF2 as its name, modified by the
	// race. Sets group, if specified. Returns the handle
	Handle BuildStartingVehicle(int Team, int Race, const char *ODF1, const char *ODF2, const char *Where, int aGrp = -1);
	// As above, at the labelled path if the map has it, otherwise on the
	// ground somewhere between MinRadius and MaxRadius from Near.
	Handle BuildStartingVehicleNear(int Team, int Race, const char *ODF1, const char *ODF2, const char *Where,
		const Vector &Near, float MinRadius, float MaxRadius, int aGrp = -1);

	// Settings for the computer teams, from the IA shell. CPURecy receives
	// the CPU recycler name that s points to.
	void FillCpuSettings(CpuDirector::Settings &s, const Vector &HumanBase, char *CPURecy, size_t CPURecySize);

	// The stock (single CPU, labelled paths) setup.
	void SetupStockCPU(const CpuDirector::Settings &s);

	// Starting units for the human side.
	void SetupHumanForce(const Vector &HumanBase);

	// MPI starting force from the starting list. False when there is no list.
	bool BuildStartingList(const Vector &HumanBase);

	// The player's pilot: the one the human recycler names
	// (PilotRespawnWithSniper / PilotRespawnWithOutSniper), else with the
	// sniper rifle (<race>spilo) or without (<race>suser_m); ISDF's when the
	// race has none.
	void PilotODF(char *Out, size_t OutSize, bool Sniper) const;

	// Reads the starting variant of the human recycler into m_Variant.
	void NoteHumanVariant(void);

	// The human starting recycler from the shell (options.instant.string1);
	// ivrecy_vsr for a skirmish started without one.
	void HumanRecyclerODF(char *Out, size_t OutSize) const;

	// ODF1 (else ODF2) with the race letter; the human side's units as the
	// m_Variant of it when that exists.
	void StartingODF(char *Out, size_t OutSize, int aTeam, int aRace, const char *ODF1, const char *ODF2) const;

	// Local user died. Do (optional) respawn or fail mission
	EjectKillRetCodes PlayerDied(int DeadObjectHandle, bool bSniped);

}; // end of 'class instantMission'

#endif // INSTANTMISSION_H__
