#ifndef CARRIERS_H__
#define CARRIERS_H__

#include <ScriptUtils.h>

// Carriers and their drones (the Cerberi Demon), written from the comments
// in the Cerberi asset pack's Demon and drone ODFs and VSR's release notes
// (docs/BEHAVIOR_SPEC.md section 9).
//
// A carrier ([GameObjectClass] BZCClasslabel = "carrier") launches drones
// (BZCClasslabel = "drone") from its dispenser weapons. Every new drone joins
// the nearest carrier of its team. Then, once a second:
//
// - idle drones gather under their carrier (defendRange) and defend it;
// - once minAttackForce drones are idle and the carrier has a target (its
//   own, else the nearest enemy within its defendRange), they attack it as a
//   wave; each may pick another enemy within RandomTargetRange of it;
// - a drone whose target is gone goes back to its carrier;
// - a drone idle for droneIdleTime seconds is recalled: it flies back and,
//   within recallRange, goes into the carrier, giving its ammo back;
// - controlRange > 0: a drone farther than that from its carrier goes
//   dormant until a carrier comes in range, and when no enemy is within that
//   range of the carrier all its drones are recalled;
// - maxDrones > 0: drones beyond that number stay dormant;
// - drones within repairRange get HealthRepairAmount / AmmoRepairAmount per
//   second;
// - a drone whose carrier died joins another carrier of its team that comes
//   near (unless [DroneClass] canSwitchCarrier = false); until then it is
//   dormant.
//
// Lockstep-safe: game state, ODF data and the game's random numbers only.
class Carriers
{
public:
	enum { MAX_CARRIERS = 16, MAX_DRONES = 128 };

	Carriers(void);
	void Init(void);

	// Label: the object's BZCClasslabel ("" when none).
	void AddObject(Handle h, const char *ODFName, const char *Label);
	void Execute(int TPS);

	bool Save(bool missionSave);
	bool Load(bool missionSave);
	bool PostLoad(bool missionSave);

private:
	enum DroneState { DRONE_IDLE = 0, DRONE_ATTACK, DRONE_RECALL, DRONE_DORMANT };

	int NearestCarrier(Handle Drone, int Team, bool WithinReach) const;
	void UpdateCarrier(int c);
	void UpdateDrone(int d);
	void LaunchWave(int c, Handle Target);
	void SetDormant(int d);

	float
		f_first,
		m_ControlRange[MAX_CARRIERS],
		m_DefendRange[MAX_CARRIERS],
		m_RecallRange[MAX_CARRIERS],
		m_IdleTime[MAX_CARRIERS],
		m_RepairRange[MAX_CARRIERS],
		m_RandomTargetRange[MAX_DRONES],
		f_last;

	Handle
		h_first,
		m_Carrier[MAX_CARRIERS],
		m_Drone[MAX_DRONES],
		m_DroneTarget[MAX_DRONES],
		h_last;

	int
		i_first,
		m_TurnCounter,
		m_NumCarriers,
		m_NumDrones,
		m_MaxDrones[MAX_CARRIERS],
		m_MinAttackForce[MAX_CARRIERS],
		m_HealthRepair[MAX_CARRIERS],
		m_AmmoRepair[MAX_CARRIERS],
		m_DroneCarrier[MAX_DRONES], // index into m_Carrier, -1 none
		m_DroneState[MAX_DRONES],
		m_DroneIdleSeconds[MAX_DRONES],
		m_DroneCanSwitch[MAX_DRONES],
		i_last;
};

#endif // CARRIERS_H__
