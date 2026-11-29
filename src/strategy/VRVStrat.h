#ifndef STRATEGY_02_H__
#define STRATEGY_02_H__

#include "../shared/DllBase.h"
#include "../shared/CpuDirector.h"
#include "../shared/PlayerRestore.h"
#include "../shared/MpiProbe.h"
#include <set>
#include <string>
#include <vector>

// ST Capture: capturegoal1..16.
const int MAX_CAPTURE_POINTS = 16;

// ivar120: how many new empty ships are kept invulnerable at once.
const int MAX_EMPTY_SHIPS = 32;

class Strategy02 : public DLLBase
{
public:
	// Native factory routing already consumed this legacy typed count record.
	bool LoadWithStartKitCount(int Count);
private:
	bool LoadData(bool missionSave, const int *PrefetchedCount);
	// WARNING: If you make an array in here based on MAX_PLAYERS, be
	// *SURE* to properly shuffle its contents down in the
	// DeletePlayer() call.  Otherwise, things will be incorrectly
	// credited after someone leaves. Arrays based on MAX_TEAMS are not
	// shuffled by default on player deletion


	// Thug Scavenger Objects. -GBD
	struct ThugScavengerClass {
		Handle ThugScavengerObject; // This ThugScavenger.
		int ScavengerTeam; // Save its team.
		//int ScavCurrScrap; // Save curr scrap for giving switching on MPI.
	};
	std::vector<ThugScavengerClass> ThugScavengerList;
	static bool ShouldRemoveThugScavengerObject(const ThugScavengerClass &entry) { 
		char ObjClass[64] = {0};
		GetObjInfo(entry.ThugScavengerObject, Get_GOClass, ObjClass);
		return !IsAround(entry.ThugScavengerObject) || (_stricmp(ObjClass, "CLASS_EXTRACTOR") == 0) || (_stricmp(ObjClass, "CLASS_SILO") == 0); }

	// Thug Pilot Objects.-GBD
	struct ThugPilotClass {
		Handle ThugPilotObject; // This ThugPilot.
		int SwitchTickTimer; // Timer (in ticks) for switching them to their commander's Team.
	};
	std::vector<ThugPilotClass> ThugPilotList;
	static bool ShouldRemoveThugPilotObject(const ThugPilotClass &entry) { return !IsAround(entry.ThugPilotObject) || entry.SwitchTickTimer < 0; }
	int m_GameTPS; // How many turns per second there are (10, 15, 20, or 30)

	int i_first,
		m_TotalGameTime,
		m_RemainingGameTime,
		m_ElapsedGameTime,
		m_KillLimit, // As specified from the shell
		m_PointsForAIKill, // ivar14
		m_KillForAIKill, // ivar15
		m_RespawnWithSniper, // ivar16
		m_TurretAISkill, // ivar17
		m_NonTurretAISkill, // ivar18
		m_StartingVehiclesMask, // ivar7
		m_SpawnedAtTime[MAX_TEAMS],
		//m_Alliances, // ivar23 // No longer used. -GBD //NOTE: Find engine code that sets allowed TeamSlots based on ivar23, make it behave in FFA the same way it does in TeamPlay. -GBD
		m_RecyInvulnerabilityTime, // ivar25, if >0, this is currently active

		m_AllyTeams[MAX_TEAMS], // New alliance var setting. Yay! -GBD
		m_NumSpawnPoints, // Number of Spawn Points. -GBD
		NumCommanders, 
		NextAutoAssignTeam,
		CommanderTeam[MAX_TEAMS],
		ThugCounter[MAX_TEAMS],
		m_HumanScrapCheat, // MPI: ivar23
		m_SniperMode, // ivar16 (VSR): 0 sniper rifle at start only, 1 also on respawn, 2 off
		m_RespawnInvulnerableSecs, // ivar120: respawned pilots cannot be hurt this long
		m_InvulnerableUntil[MAX_TEAMS], // game time (ticks) the team's respawned pilot is safe until
		m_CaptureMode, // ivar53 = 4: ST Capture
		m_CaptureSeconds, // ivar54: seconds of holding to capture a point
		m_CaptureRadius, // meters around a point that count as holding it
		m_NumCapturePoints,
		m_CaptureOwner[MAX_CAPTURE_POINTS], // SideOfTeam() of the holder, -1 none
		m_CaptureSide[MAX_CAPTURE_POINTS], // side capturing it now, -1 none
		m_CaptureProgress[MAX_CAPTURE_POINTS], // seconds held by m_CaptureSide
		m_EmptyShipUntil[MAX_EMPTY_SHIPS], // game time (ticks) m_EmptyShip[] is safe until

		i_last;

	bool
	b_first,
		m_DidInit,
		m_HadMultipleFunctioningTeams,
		m_TeamIsSetUp[MAX_TEAMS],
		m_NotedRecyclerLocation[MAX_TEAMS], // of deployed recycler
		m_GameOver,
		// Flag that we're creating the staring vehicles, so AI skill levels
		// need to be dropped a notch.
		m_CreatingStartingVehicles,
		m_RespawnAtLowAltitude,
		m_bIsFriendlyFireOn,

		m_HasAllies[MAX_TEAMS], // Flag if they have any allies, so we know to end the game or not. -GBD
		m_ThugFlag[MAX_TEAMS], // Flag for if this player is a commander. -GBD
		m_TeamHasCommander[MAX_TEAMS], // Flag for if we've chosen a commander. -GBD
		m_MpiMode, // ivar12 = 1 with teamplay: humans against computer teams (MPI)
		m_CpuStarted, // MPI: computer teams are set up
		m_CaptureSetUp, // ST Capture: points are built
		m_PlayerFriendlyFire, // ivar50: human teammates can hurt you
		m_FaceCenter, // ivar118 > 0: players and starting units face the map center
		m_AlliedPilotTakesShip, // ivar55 != 0: an allied AI pilot takes an empty ship to its own team
//m_SetThugPilotFlag, //Flag to enable/disable the new Thug pilot pregetin call. -GBD
		b_last;

	float
	f_first,
		m_TeamPos[3*(MAX_TEAMS+1)], // Where they started out, used in respawning
		m_FriendlySpawnMaxAlly, // .trn [DLL] FriendlySpawnpointMaxAllyRange
		m_FriendlySpawnMinEnemy, // .trn [DLL] FriendlySpawnpointMinEnemyRange
		m_RandomSpawnMinEnemy, // .trn [DLL] RandomSpawnpointMinEnemyRange
		f_last;

	Handle
	h_first,
		m_RecyclerHandles[MAX_TEAMS],
		m_CapturePoint[MAX_CAPTURE_POINTS],
		m_InvulnerablePilot[MAX_TEAMS], // the team's last respawned pilot (ivar120)
		m_EmptyShip[MAX_EMPTY_SHIPS], // new empty ships, safe until someone gets in (ivar120)
h_last;

	// MPI computer teams. Saved after the arrays above.
	CpuDirector m_Cpu;
	// ivar119: players who rejoin get their ship back. Saved after m_Cpu.
	PlayerRestore m_Restore;

protected:
	bool *b_array;
	int b_count;

	float *f_array;
	int f_count;

	int *h_array;
	int h_count;

	int *i_array;
	int i_count;

public:
	// Calls made from the outside

	// Constructor
	Strategy02(void);

	// Housekeeping functions
	bool Load(bool missionSave);
	bool PostLoad(bool missionSave);
	bool Save(bool missionSave);
	void ProcessCommand(unsigned long CRC) override;
	bool NativeCommandKey(int key) override { return m_Cpu.NativeCommandKey(key); }
	void ChatMessageSent(int Sender, long SentTurn, const char *Message) override;

	// Callback when an object has been built into the world.
	void AddObject(Handle h);
	void DeleteObject(Handle h);

	// Callbacks and helper functions for callbacks
	bool AddPlayer(DPID id, int Team, bool IsNewPlayer);
	void DeletePlayer(DPID id);
	EjectKillRetCodes PlayerEjected(Handle DeadObjectHandle);
	EjectKillRetCodes ObjectKilled(int DeadObjectHandle, int KillersHandle);
	EjectKillRetCodes ObjectSniped(int DeadObjectHandle, int KillersHandle);
	void Execute(void);
	void PostRun(void) override;
	const char *GetNextRandomVehicleODF(int Team);

	// Notification to the DLL: a sniper shell has hit a piloted
	// craft. The exe passes the current world, shooters handle,
	// victim handle, and the ODF string of the ordnance involved in
	// the snipe. Returns a code detailing what to do.
	//
	// !! Note : If DLLs want to do any actions to the world based on this
	// PreSnipe callback, they should (1) Ensure curWorld == 0 (lockstep)
	// -- do NOTHING if curWorld is != 0, and (2) probably queue up an
	// action to do in the next Execute() call.
	virtual PreSnipeReturnCodes PreSnipe(const int curWorld, Handle shooterHandle, Handle victimHandle, int ordnanceTeam, const char* pOrdnanceODF);

	// Notification to the DLL: called when a pilot tries to enter an
	// empty craft, and all other checks (i.e. craft is empty, masks
	// match, etc) have passed. DLLs can prevent that pilot from
	// entering the craft if desired.
	//
	// !! Note : If DLLs want to do any actions to the world based on this
	// PreSnipe callback, they should (1) Ensure curWorld == 0 (lockstep)
	// -- do NOTHING if curWorld is != 0, and (2) probably queue up an
	// action to do in the next Execute() call.
	virtual PreGetInReturnCodes PreGetIn(const int curWorld, Handle pilotHandle, Handle emptyCraftHandle);

	// Anchor ordnance (VSR "DLLAnchor").
	virtual void PreOrdnanceHit(Handle shooterHandle, Handle victimHandle, int ordnanceTeam, const char* pOrdnanceODF);

	// ivar50 (player friendly fire) and ivar120 (respawn invulnerability).
	virtual void PreDamage(const int curWorld, Handle h, const char* pContext, DAMAGE &dmg);
	// Chillzone: a picked-up weapon becomes the owner's (ChillzoneHost.h).
	void PostPickupPowerup(const int curWorld, Handle me, Handle powerupHandle) override;
	// Service pods: one picked-up pod stocks one pocket charge, and the unit
	// owes its refresh (ServiceRefresh.h, T-928).
	PrePickupPowerupReturnCodes PrePickupPowerup(const int curWorld, Handle me, Handle powerupHandle) override;
	// A respawned pilot who fires loses the ivar120 invulnerability.
	virtual void PostBulletInit(Handle shooterHandle, const Matrix &ordnanceMat, const Vector &ordnanceVel, int ordnanceTeam, float ordnanceLifespan, const char* pOrdnanceODF);

private:
	// Rest of calls are internal functions, thus made private.

	// Internal one-time setup
	void Init(void);

	// Gets the initial player vehicle as selected in the shell
	const char *GetInitialPlayerVehicleODF(int Team);

	// Given a race identifier, get the pilot back (used during a respawn)
	const char *GetInitialPlayerPilotODF(char Race);

	// The pilot a team starts or respawns as: the one its recycler names
	// (PilotRespawnWithSniper / PilotRespawnWithOutSniper), else the race's.
	const char *PilotODFForTeam(int Team, bool WithSniper);

	// ivar120: a new empty ship cannot be hurt until someone gets in.
	void NoteEmptyShip(Handle h);

	// Safe team race lookup with offline/instant fallbacks (never returns 0).
	char GetTeamRaceSafe(int Team);

	// Given a race identifier, get the recycler ODF back
	const char *GetInitialRecyclerODF(char Race);

	// Given a race identifier, get the scavenger ODF back
	const char *GetInitialScavengerODF(char Race);

	// Given a race identifier, get the constructor ODF back
	const char *GetInitialConstructorODF(char Race);

	// Given a race identifier, get the healer (service truck) ODF back
	const char *GetInitialHealerODF(char Race);

	// Sets up the side's commander's extra vehicles, such a recycler or
	// more.  Does *not* create the player vehicle for them. [More notes
	// in .cpp file]
	void SetupTeam(int Team);

	// Given an index into the Player list, build everything for a given
	// single player (i.e. a vehicle of some sorts), and set up the team
	// as well as necessary
	Handle SetupPlayer(int Team);
	void PreloadLocalStart();

	// Called from Execute, 1/10 of a second has elapsed. Update everything.
	void UpdateGameTime(void);

	/* // Old code. -GBD
	// Tests if an allied team (A1,A2) has won over the other allied
	// team (B1,B2) Sets gameover if true.
	void TestAlliedGameover(int A1, int A2, int B1, int B2, bool *TeamIsFunctioning);
	*/

	// Check for absence of recycler & factory, gameover if so.
	void ExecuteCheckIfGameOver(void);

	// Which side a team plays for when counting the sides left: its
	// team group in teamplay, all MPI computers together.
	int SideOfTeam(int Team) const;

	// MPI: sets up the computer teams (first Execute), then runs them.
	void SetupCpuTeams(void);
	void ExecuteMpi(void);

	// ST Capture (ivar53 = 4): points at capturegoal1..16, objects from the
	// map .trn [DLL] CaptureTarget<n> (CaptureIsRandom shuffles them).
	void SetupCapture(void);
	void ExecuteCapture(void);

	// Called from Execute(). If Recycler invulnerability is on, then
	// does the job of it.
	void ExecuteRecyInvulnerability(void);

	void ScavengerManagementCode(void); // Thug Managment. -GBD

	// Rebuilds pilot
	EjectKillRetCodes	RespawnPilot(Handle DeadObjectHandle,int Team);

	// Helper function for ObjectKilled/Sniped
	EjectKillRetCodes DeadObject(int DeadObjectHandle, int KillersHandle, bool WasDeadPerson, bool WasDeadAI);

	// Helper function for SetupTeam(), returns an appropriate spawnpoint.
	Vector GetSpawnpointForTeam(int Team);
	MpiProbe m_MpiProbe; // Local diagnostic only; outside all raw save spans.
	struct BoardingObservation { Handle pilot=0,craft=0; int checkTurn=0; };
	BoardingObservation m_BoardingObservation[8]; // Local diagnostics, never serialized.
	int m_BoardingObserved=0;
	// Chillzone ([VRV] chill in the map's .inf, ChillzoneHost.h, T-493): a
	// friendly free-for-all. Read from the map's .inf, never saved.
	bool m_ChillKnown=false, m_Chill=false, m_ChillAllied=false;
	float m_ChillX=0.0f, m_ChillZ=0.0f;
	std::set<int> m_ChillHostile;
	void KnowChill(void);
	void ApplyChillAllies(void);
}; // end of 'class Strategy02'

#endif // STRATEGY_02_H__
