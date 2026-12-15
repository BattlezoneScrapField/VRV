#ifndef HEAL_ALL_H__
#define HEAL_ALL_H__

#include <ScriptUtils.h>
#include "NativeOrderStream.h"

class UnitDefense;

// Heal All: the job a service truck takes on the Hunt command (VRV's AI
// overrides label it "Heal All", tools/New-AiOverrides.ps1). Any other order
// from the player ends it. What the trucks do (Settings::Mode):
//
// - Medics: the team's Heal All trucks are spread evenly over friendly
//   combat craft, the way a medic sticks to a heavy: each truck follows its
//   patient (Follow) and restores health and ammunition (Service). Heavy
//   craft are serviced first, then its other patient and nearby units.
//   Hull repair starts below Settings::PatientPercent, ammo below 85%.
//   Heavy craft (assault
//   tanks, walkers, artillery, anything slower than kHEAVY_SPEED) out in the
//   field get the first two medics each, then the other craft in the field,
//   then the craft at the base; more trucks than that go round again, so no
//   craft has two more medics than another of its kind. A truck keeps its
//   patient while the share allows it, and takes another one as soon as its
//   patient dies. Re-planned every kPLAN_SECONDS.
// - Defend medics: the same, but the patients are friendly units on
//   Defend (UnitDefense), around the base and the scavengers.
// - Base (default): repair the base, then whatever else needs it (VRV 0.1.0): another
//   badly hurt truck nearby, the recycler, factory and armory, the other
//   buildings nearest the base first, then damaged units around the truck;
//   nothing with an enemy near it. With nothing to repair it waits at the
//   recycler. Medics with no patient do the same.
//   Allied commander/Thug craft and buildings are eligible in both directions;
//   a truck without its own recycler waits at a living allied recycler.
//
// Base calls, in every mode: a recycler below Settings::RecyclerPercent, a
// factory below FactoryPercent, another building below BuildingsPercent
// (0: never) call Settings::BaseShare percent of the team's trucks, the
// nearest first, spread over the calls, the recycler first. Medics mode
// reserves one truck for each heavy craft in the field before base calls.
// They repair it
// until it is whole (kHEALED), enemies or not, then go back to their job.
//
// Lockstep-safe: game state only, every team's trucks are handled the same
// way on every machine. The settings come from the Esc menu in local games
// (UnitOrders), else they are the defaults. Saved with SaveTail().
class HealAll
{
public:
	enum { MAX_TRUCKS = 32 };
	enum { MODE_MEDICS, MODE_DEFEND, MODE_BASE, NUM_MODES };

	struct Settings
	{
		int Mode;             // MODE_*
		int RecyclerPercent;  // 0..95: base call below this health, 0 never
		int FactoryPercent;   // 0..95
		int BuildingsPercent; // 0..95: any other building
		int BaseShare;        // 10..100: percent of the trucks a base call takes
		int PatientPercent;   // 50..100: medics repair units below this health
	};

	HealAll(void);
	void Init(void);
	static void DefaultSettings(Settings &S);
	// Out of range values (a menu without a range, a damaged save) become
	// the defaults. True when nothing had to change.
	static bool CheckSettings(Settings &S);
	static const char *ModeName(int Mode);

	Settings &GetSettings(void) { return m_Settings; }
	Settings SettingsForTeam(int Team) const {
		using vrv::orders::TeamValue;
		return {TeamValue(Team,9,m_Settings.Mode),TeamValue(Team,10,m_Settings.RecyclerPercent),
			TeamValue(Team,11,m_Settings.FactoryPercent),TeamValue(Team,12,m_Settings.BuildingsPercent),
			TeamValue(Team,13,m_Settings.BaseShare),TeamValue(Team,14,m_Settings.PatientPercent)};
	}

	void AddObject(Handle h, const char *ObjClass);
	// Explicit per-truck Heal All mode from command panel 5/6/7 (T-1002):
	// MODE_MEDICS (6), MODE_DEFEND (7), MODE_BASE (8), or -1 to inherit team Settings::Mode.
	void SetTruckMode(Handle h, int Mode);
	int TruckMode(Handle h) const;
	// Every turn; Turn counts turns since the mission started. Defend's last
	// scan gives the units on Defend.
	void Execute(int Turn, int TPS, const UnitDefense &Defense);
	bool IsAutonomousOrder(Handle h, int Cmd) const;
	// A nearby, active Medics truck assigned to this heavy craft. Zero when
	// it is retreating, answering a base call, or following a manual order.
	Handle FieldMedic(Handle Patient) const;
	template<class Emit>
	void ForEachRetreatTruck(int Turn, Emit &&emit) const {
		for(int t = 0; t < m_NumTrucks; ++t)
			if(m_Truck[t].h && m_Truck[t].job && (m_Truck[t].retreatUntil > Turn))
				emit(m_Truck[t].h, m_Truck[t].goX, m_Truck[t].goZ);
	}

	// VRV 0.1.0 saves keep the trucks in UnitOrders' own data: Export()
	// fills those arrays before a save, Import() takes them over from a save
	// that has no SaveTail() block of this class (after ConvertHandles).
	void Export(Handle *Trucks, Handle *Targets, int *Jobs, int *Orders, int *NextLooks, int &Count, int Max) const;
	void Import(const Handle *Trucks, const Handle *Targets, const int *Jobs, int Count);

	bool SaveTail(bool missionSave);
	// TrucksBefore314: the trucks are saved as VRV 0.3.13 and before saved
	// them (UnitOrders' tail is older than HNTH), 36 bytes a truck.
	bool LoadTail(bool missionSave, bool TrucksBefore314 = false);
	bool PostLoadTail(bool missionSave);
	bool Loaded(void) const { return m_Loaded; }
	// The turn of each truck's last order (m_OrderTurn), at the end of
	// UnitOrders' tail from HNTJ on: a joining player keeps the handoff
	// window the others keep.
	bool TransferOrderTurns(bool Loading);
	// Per-truck Heal All mode override (m_TruckMode), appended in HNTY (T-1002).
	bool TransferTruckModes(bool Loading);

private:
	enum { ROLE_NONE, ROLE_BASE, ROLE_MEDIC };
	enum { MAX_PATIENTS = 192, MAX_CALLS = 8 };

	struct Truck
	{
		Handle h;
		int job;          // 1 while Heal All runs
		int role;         // ROLE_*
		Handle patient;   // ROLE_MEDIC: the craft it sticks to
		Handle call;      // ROLE_BASE: the building it repairs
		Handle target;    // what it repairs now (Service), 0 none
		int order;        // the command Heal All gave it last
		Handle orderWho;  // and its target
		int nextLook;     // turn of its next look around
		int retreatUntil; // ROLE_MEDIC: falling back until this turn
		float goX, goZ;   // where its own Go To goes (0 0: none of ours)
	};

	struct Patient
	{
		Handle h;
		int tier;   // TIER_*: who gets medics first
		int need;   // trucks it gets in this plan
		int have;
		float x, z;
	};
	enum { TIER_HEAVY_FIELD, TIER_FIELD, TIER_HEAVY_BASE, TIER_BASE, NUM_TIERS };

	void Plan(int Team, int TPS, const UnitDefense &Defense);
	int BaseCalls(int Team, Handle *Calls, int Max) const;
	int FindPatients(int Team, const UnitDefense &Defense, int Mode);
	int FindPatients(int Team, const UnitDefense &Defense) { return FindPatients(Team, Defense, SettingsForTeam(Team).Mode); }
	int EffectiveMode(int t, int DefaultMode) const { return (t >= 0 && t < MAX_TRUCKS && m_TruckMode[t] >= 0 && m_TruckMode[t] < NUM_MODES) ? m_TruckMode[t] : DefaultMode; }
	void Share(int Medics);
	void Look(int t, int TPS);
	void LookMedic(int t);
	void GoMedic(int t, const Vector &To);
	void LookBase(int t, int TPS);
	Handle HealNear(int t) const;
	Handle HealTarget(Handle Truck) const;
	void Give(int t, int Command, Handle Who);
	bool PlayerOrder(int t, int Command) const;

	Settings m_Settings;
	Truck m_Truck[MAX_TRUCKS];
	int m_NumTrucks;
	int m_PlanTurn[MAX_TEAMS]; // turn of the team's next plan
	int m_Turn;
	int m_TPS;                 // turns per second, from Execute
	bool m_Loaded; // the trucks came from a save of this class

	// When each truck last got an order from Heal All. A queued command can
	// still show the previous order for a few turns; the job is not the
	// player's during that handoff. Saved apart (TransferOrderTurns).
	int m_OrderTurn[MAX_TRUCKS];
	// Per-truck mode override (-1 inherit team Settings::Mode, else MODE_*).
	// Saved apart (TransferTruckModes) so legacy Truck records stay byte-exact.
	int m_TruckMode[MAX_TRUCKS];

	// Not saved: rebuilt by every plan.
	Patient m_Patient[MAX_PATIENTS];
	int m_NumPatients;
};

#endif // HEAL_ALL_H__
