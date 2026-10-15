#ifndef UNIT_ORDERS_H__
#define UNIT_ORDERS_H__

#include <ScriptUtils.h>

// VRV's extra unit orders, given through the engine's Hunt command (command
// panel; VRV's AI overrides turn canHunt on, tools/New-AiOverrides.ps1):
//
// - Combat craft hunt by themselves (the AttachWingman AI process does it;
//   nothing to do here).
// - A scavenger told to Hunt ("Find Pool") drives to a free scrap pool,
//   preferring one with no enemy near it, and deploys on it. Scavengers
//   ordered together each get their own pool, nearest pairs first. A pool is
//   free when no extractor or deployed scavenger stands on it and no other
//   scavenger is on its way there. A scavenger that circles its pool deploys
//   where it is; one that has not deployed after kGIVE_UP_SECONDS tries the
//   next pool. Orders use priority 0 so the player keeps control.
// - A service truck told to Hunt ("Heal All") repairs its side: its
//   recycler, factory and armory first, then the other friendly buildings,
//   nearest the base first, so it works outward over the map. It leaves out
//   anything with an enemy within kHEAL_DANGER or near an enemy base. With no
//   building to repair it services damaged units around it, else drives back
//   to its recycler and looks again every few seconds. Any other order from
//   the player ends the job.
//
// Lockstep-safe: game state only.
class UnitOrders
{
public:
	enum { MAX_POOLS = 128, MAX_EXTRACTORS = 128, MAX_SCAVS = 64, MAX_TRUCKS = 32 };

	UnitOrders(void);
	void Init(void);

	void AddObject(Handle h, const char *ObjClass);
	void Execute(int TPS);

	bool Save(bool missionSave);
	bool Load(bool missionSave);
	bool PostLoad(bool missionSave);

private:
	int FindPool(Handle Scav) const;
	bool PoolTaken(int p, Handle ExceptScav) const;
	void SendToPool(int s, int p);
	void AssignPools(void);
	void UpdateScav(int s, int TPS);
	void UpdateTruck(int t, int TPS);
	Handle HealTarget(Handle Truck) const;

	Handle
		h_first,
		m_Pool[MAX_POOLS],
		m_Extractor[MAX_EXTRACTORS],
		m_Scav[MAX_SCAVS],
		m_Truck[MAX_TRUCKS],
		m_TruckTarget[MAX_TRUCKS], // what a Heal All truck repairs now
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
		m_TruckJob[MAX_TRUCKS],      // 1 while Heal All runs
		m_TruckOrder[MAX_TRUCKS],    // the command Heal All gave it last
		m_TruckNextLook[MAX_TRUCKS], // turn of its next look around
		i_last;
};

#endif // UNIT_ORDERS_H__
