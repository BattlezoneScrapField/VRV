#ifndef HOVER_ACES_H__
#define HOVER_ACES_H__

#include <ScriptUtils.h>

// Hover aces: some hover craft fly like veteran players. Veterans stay in
// the air in a fight by balancing their craft on its thrust (VSR's "1.2
// feel" air control); the game's AI never does that, and a mission DLL
// cannot steer a craft's controls. What it can do is set the craft's
// velocity, so an ace gets the lift a veteran gets from thrust: in a fight
// (an enemy within Range) it rises to Height above the ground and bobs Bob
// metres up and down while its own AI keeps moving, strafing and shooting;
// after HoverSeconds in the air it drops for RestSeconds, then goes up
// again. Vertical velocity supplies lift; airborne aces also bank/pitch
// through native angular velocity while keeping the AI's yaw and controls.
//
// Two groups with their own settings: ENEMY, the computers hostile to the
// human side, and ALLY, the human side's own AI craft and its allied
// computers. A craft a player flies is never lifted.
//
// Settings: Instant Action page 2 (ENEMY options.instant.bool4..11, ALLY
// bool12..19; the pages come from tools/New-InstantPages.ps1, the defaults
// from the map .inf written by tools/New-SkirmishMaps.ps1) or, in
// multiplayer, network.session.ivar105..112 for ENEMY and ivar113/114 (on,
// chance) for ALLY, which shares the other ENEMY values (0 = default).
// Keep the variable numbers and ranges in step with both scripts.
//
// Instant Action also takes changes from the game's Esc menu while it runs
// (PollInstantOptions; the menu block is mod/Data/Config/Escape/
// vrv_escape_aces.cfg): a new chance takes effect at once, on the craft
// already in the field too.
//
// Multiplayer (lockstep): every hover craft draws one synced random number
// (its roll) when it is built, and it is an ace while roll * 100 < its
// side's chance, so every machine picks the same ones. Handles are not used
// for the pick: they change when a game is loaded. The rolls and the craft
// state are saved, so a game loaded from a save and a player joining a
// running game (who gets the host's save) carry on with the same aces.
// Game state and saved timing only; no local input or rendering frame time.
// On supported BZCC builds MPI controls the native per-object suspension
// altitude instead of writing velocity or render endpoints. HVA5 preserves
// the original altitude and returns it on rest, takeover or disabling Aces.
class HoverAces
{
public:
	enum { MAX_CRAFT = 512, NUM_SETTINGS = 8 };
	enum Group { ENEMY = 0, ALLY, NUM_GROUPS, NO_GROUP = -1 };

	struct Settings
	{
		int On;           // 0 = no aces
		int Chance;       // percent of the group's hover craft
		int Height;       // metres above the ground
		int Bob;          // metres up and down around Height
		int HoverSeconds; // in the air this long ...
		int RestSeconds;  // ... then down this long
		int Range;        // metres: an enemy this close starts a hover
		int Lift;         // metres per second: fastest climb
	};

	// The values used when nothing is set.
	static void Defaults(Settings &s);
	// Instant Action page 2. Defaults when a value is out of its range (the
	// page never set them).
	static void FromInstantOptions(int Group, Settings &s);
	// Multiplayer netvars; 0 leaves a setting at its default.
	static void FromNetVars(int Group, Settings &s);

	HoverAces(void);
	~HoverAces(void);
	// Forgets every ace; the settings go back to the defaults.
	void Init(void);
	void SetSettings(int Group, const Settings &s);
	Settings GetSettings(int Group) const {return m_Settings[Group==ALLY?ALLY:ENEMY];}

	// A craft of a team in Group was built (CpuDirector::AddObject).
	void AddObject(Handle h, const char *ObjClass, const char *ODFName, int Group);

	// Called every turn. TeamGroup[t] is the Group of team t, or NO_GROUP.
	void Execute(int Turn, int TPS, const int *TeamGroup);
	// Prediction changes only the current world's native suspension field.
	void PredictNative(int World, int NativeTurn);
	void CopyNativePrediction(int Sequence, int World);

	// Instant Action only (the menu is local): once a second, takes the
	// settings the Esc menu or page 2 changed since the last look.
	// PrimeInstantOptions (at the start and after loading) writes the
	// settings in force into the menu's variables, so the menu shows them;
	// a later change of a value, within its range, applies on top of them.
	void PollInstantOptions(int TPS);
	void PrimeInstantOptions(void);

	bool Save(bool missionSave);
	bool Load(bool missionSave);
	bool PostLoad(bool missionSave);

private:
	Settings m_Settings[NUM_GROUPS];
	bool m_SettingsAnnounced[NUM_GROUPS]; // diagnostic only; never saved
	int m_NumCraft;
	Handle m_Handle[MAX_CRAFT];
	float m_Roll[MAX_CRAFT];     // synced random 0..1: an ace while Roll * 100 < Chance
	bool m_Engaged[MAX_CRAFT];   // an enemy close at the last look
	bool m_Landed[MAX_CRAFT];    // native physics owns the rest phase after touchdown (HVA4)
	float m_NativeBase[MAX_CRAFT]; // original per-object suspension altitude (HVA5)
	bool m_NativeOwned[MAX_CRAFT]; // restore that altitude on rest or takeover
	bool m_Announced[MAX_CRAFT]; // logged its first hover (not saved)
	Vector m_LastPosition[MAX_CRAFT]; // presentation endpoints only, never simulation input
	bool m_PositionSeen[MAX_CRAFT];
	// The menu values seen at the last look (PollInstantOptions; not saved).
	int m_PollTurn;
	bool m_PollPrimed;
	int m_Seen[NUM_GROUPS][NUM_SETTINGS];
	bool m_LoadedSettings; // UI/profile state only; existing save records stay unchanged
	int m_PreferencesSeen[98];
	// Transient source metadata, rebuilt by Execute after load/join. Native
	// pose/altitude snapshots own the actual per-world trajectory.
	int m_PredictionTurn=0, m_PredictionTPS=10, m_PredictionOffset=0;
	int m_PredictionGroup[MAX_TEAMS]={};
	float m_PredictionBase[MAX_CRAFT]={};
	bool m_PredictionReady[MAX_CRAFT]={};
	int m_PredictionTeam[MAX_CRAFT]={};
	struct NativePrediction {
		int sequence=0,tps=10,offset=0;
		Settings settings={};
		float base=0,roll=0;
		bool engaged=false,enabled=false;
	};
	NativePrediction m_NativePrediction[2][MAX_CRAFT]={};
};

#endif // HOVER_ACES_H__
