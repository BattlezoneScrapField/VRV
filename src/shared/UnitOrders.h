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
// - Reactive Go To (local games only, SetReactiveGoto): a combat craft of
//   the local player on a Go To order that an enemy shoots first drops the
//   order and attacks that enemy. Ctrl+Space (bound by
//   tools/New-KeyBindings.ps1: it sets options.instant.bool31, then gives the
//   usual Space order) marks the selected units' Go To as forced: they drive
//   on as before. The order is what gets marked (Go To orders given right
//   after the key), as the game clears the selection with the order; a
//   new plain Go To clears the mark. The key sets an
//   existing engine variable instead of a mission command: a command made
//   with IFace_CreateCommand outlives the mission, and making it again in
//   the next mission aborts the game ("already exists"). Turrets are left alone. Off in network
//   games: the key press is local, and an order the other machines do not
//   see would break lockstep.
//
// Lockstep-safe: game state only.
class UnitOrders
{
public:
	enum { MAX_POOLS = 128, MAX_EXTRACTORS = 128, MAX_SCAVS = 64, MAX_TRUCKS = 32, MAX_FIGHTERS = 128 };

	UnitOrders(void);
	void Init(void);

	void AddObject(Handle h, const char *ObjClass);
	void Execute(int TPS);

	// Reactive Go To for the local player's combat craft (see above).
	void SetReactiveGoto(bool On) { m_ReactiveGoto = On ? 1 : 0; }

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
	void UpdateFighter(int f);
	Handle HealTarget(Handle Truck) const;

	float
		f_first,
		m_FighterWhereX[MAX_FIGHTERS], // destination of the Go To being watched
		m_FighterWhereZ[MAX_FIGHTERS],
		f_last;

	Handle
		h_first,
		m_Pool[MAX_POOLS],
		m_Extractor[MAX_EXTRACTORS],
		m_Scav[MAX_SCAVS],
		m_Truck[MAX_TRUCKS],
		m_TruckTarget[MAX_TRUCKS], // what a Heal All truck repairs now
		m_Fighter[MAX_FIGHTERS],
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
		m_ReactiveGoto,
		m_ForceUntil,                  // Ctrl+Space marks selected Go To units until this turn
		m_NumFighters,
		m_FighterInGoto[MAX_FIGHTERS], // 1 while on a Go To order
		m_FighterForced[MAX_FIGHTERS], // 1: that Go To is forced
		m_FighterShotMs[MAX_FIGHTERS], // GetLastEnemyShot() when the Go To began (ms)
		i_last;
};

#endif // UNIT_ORDERS_H__
