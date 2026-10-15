#include "UnitOrders.h"
#include "MapUtils.h"
#include "ObjectScan.h"
#include "VrvLog.h"

#include <AiCmds.h>

#include <math.h>
#include <stdio.h>
#include <string.h>

// Scavenger orders are looked at every this many turns.
static const int kCHECK_TURNS = 2;
// A scavenger this close to its pool (or stopped within kSTOPPED_DISTANCE)
// is told to deploy where it stands, again every kSETTLE_SECONDS until it
// has. (A deploy order aimed at the pool from afar is ignored or ends in
// circling the pool's center.)
static const float kDEPLOY_DISTANCE = 20.0f;
static const float kSTOPPED_DISTANCE = 40.0f;
static const int kSETTLE_SECONDS = 6;
// A scavenger deployed this close to its pool sits on it (pools are wide).
static const float kON_POOL_DISTANCE = 40.0f;

// Orders to a player's unit use priority 0: priority 1 is a script lock that
// takes the unit out of the player's hands (gone from the unit list, cannot
// be selected) until the order ends.
static const int kPLAYER_PRIORITY = 0;
// An extractor this close to a pool stands on it.
static const float kPOOL_TAKEN_DISTANCE = 20.0f;
// Enemies this close to a pool make it a second choice.
static const float kPOOL_DANGER_DISTANCE = 150.0f;
// A scavenger that has not deployed after this long tries another pool.
static const int kGIVE_UP_SECONDS = 90;
// Pools tried for one order.
static const int kMAX_TRIES = 3;
// Pools looked at for enemies, nearest first.
static const int kPOOLS_CHECKED_FOR_ENEMIES = 5;

// Heal All: at this health a target counts as repaired.
static const float kHEALED = 0.98f;
// Targets with an enemy craft this close, or this close to an enemy
// recycler or factory, are left out.
static const float kHEAL_DANGER = 150.0f;
static const float kHEAL_ENEMY_BASE = 400.0f;
// Damaged units this close to the truck are serviced when no building is.
static const float kHEAL_UNITS_NEAR = 150.0f;
// A truck this close to its recycler is home.
static const float kHEAL_HOME = 60.0f;
// Ctrl+Space marks the selected units on Go To for this long.
// Go To orders that units take within this long after Ctrl+Space are
// forced. The key sets the flag and gives the order together, the order
// reaches the units a turn or two later, and the selection is gone by
// then, so the order itself is what gets marked.
static const float kFORCE_WINDOW_SECONDS = 1.0f;
// A Go To whose destination moves this far is a new order.
static const float kNEW_GOTO_DISTANCE = 5.0f;
// Set to 1 by the Ctrl+Space binding; read and cleared here. An unused
// shell variable that exists for the whole session.
static const char *kFORCE_GOTO_VAR = "options.instant.bool31";

// Seconds between looks: while repairing (is it still safe?) and when idle.
static const int kHEAL_BUSY_LOOK_SECONDS = 5;
static const int kHEAL_IDLE_LOOK_SECONDS = 5;

static bool IsClass(const char *ObjClass, const char *Name)
{
	return _stricmp(ObjClass, Name) == 0;
}

// Craft that fight: reactive Go To applies to these (not turrets).
static bool IsFighterClass(const char *ObjClass)
{
	return IsClass(ObjClass, "CLASS_WINGMAN") || IsClass(ObjClass, "CLASS_HOVER") ||
		IsClass(ObjClass, "CLASS_ASSAULTTANK") || IsClass(ObjClass, "CLASS_ASSAULTHOVER") ||
		IsClass(ObjClass, "CLASS_WALKER") || IsClass(ObjClass, "CLASS_MORPHTANK");
}

static float DistanceTo(Handle a, Handle b)
{
	Vector pa, pb;
	GetPosition(a, pa);
	GetPosition(b, pb);
	return sqrtf(DistanceSquared3(pa, pb));
}

// Tells the local player about their own scavenger.
static void TellOwner(Handle Scav, const char *Text)
{
	if(GetTeamNum(Scav) == GetLocalPlayerTeamNumber())
		AddToMessagesBox(Text);
}

// A slot in Array (Count entries used) that is free or whose object is
// gone; -1 when full.
static int FreeSlot(Handle *Array, int &Count, int Max)
{
	int i = 0;
	while((i < Count) && (Array[i] != 0) && IsAround(Array[i]))
		++i;
	if(i >= Max)
		return -1;
	if(i == Count)
		++Count;
	return i;
}


UnitOrders::UnitOrders(void)
{
	Init();
}

void UnitOrders::Init(void)
{
	memset(&f_first, 0, (&f_last - &f_first) * sizeof(float));
	memset(&h_first, 0, (&h_last - &h_first) * sizeof(Handle));
	memset(&i_first, 0, (&i_last - &i_first) * sizeof(int));
}

void UnitOrders::AddObject(Handle h, const char *ObjClass)
{
	if(IsClass(ObjClass, "CLASS_DEPOSIT"))
	{
		const int p = FreeSlot(m_Pool, m_NumPools, MAX_POOLS);
		if(p >= 0)
			m_Pool[p] = h;
	}
	else if(IsClass(ObjClass, "CLASS_EXTRACTOR"))
	{
		const int e = FreeSlot(m_Extractor, m_NumExtractors, MAX_EXTRACTORS);
		if(e >= 0)
			m_Extractor[e] = h;
	}
	else if(IsFighterClass(ObjClass))
	{
		const int u = FreeSlot(m_Fighter, m_NumFighters, MAX_FIGHTERS);
		if(u >= 0)
		{
			m_Fighter[u] = h;
			m_FighterInGoto[u] = 0;
			m_FighterForced[u] = 0;
		}
	}
	else if(IsClass(ObjClass, "CLASS_SERVICE") || IsClass(ObjClass, "CLASS_SERVICEH"))
	{
		const int t = FreeSlot(m_Truck, m_NumTrucks, MAX_TRUCKS);
		if(t >= 0)
		{
			m_Truck[t] = h;
			m_TruckTarget[t] = 0;
			m_TruckJob[t] = 0;
		}
	}
	else if(IsClass(ObjClass, "CLASS_SCAVENGER") || IsClass(ObjClass, "CLASS_SCAVENGERH"))
	{
		const int s = FreeSlot(m_Scav, m_NumScavs, MAX_SCAVS);
		if(s >= 0)
		{
			m_Scav[s] = h;
			m_ScavPool[s] = -1;
			m_ScavTries[s] = 0;
			m_ScavDeployOrdered[s] = 0;
		}
	}
}

bool UnitOrders::PoolTaken(int p, Handle ExceptScav) const
{
	const Handle pool = m_Pool[p];
	for(int e = 0; e < m_NumExtractors; ++e)
	{
		const Handle x = m_Extractor[e];
		if((x != 0) && IsAround(x) && (DistanceTo(x, pool) < kPOOL_TAKEN_DISTANCE))
			return true;
	}
	// A scavenger that already deployed on it (it is an extractor now).
	for(int s = 0; s < m_NumScavs; ++s)
	{
		const Handle other = m_Scav[s];
		if((other == 0) || (other == ExceptScav) || !IsAround(other))
			continue;
		if(m_ScavPool[s] == p)
			return true;
		if(IsDeployed(other) && (DistanceTo(other, pool) < kPOOL_TAKEN_DISTANCE))
			return true;
	}
	return false;
}

// The nearest free pool; of the few nearest, one without enemies near it
// first. -1 when there is none.
int UnitOrders::FindPool(Handle Scav) const
{
	int order[MAX_POOLS];
	float dist[MAX_POOLS];
	int count = 0;
	for(int p = 0; p < m_NumPools; ++p)
	{
		if((m_Pool[p] == 0) || !IsAround(m_Pool[p]) || PoolTaken(p, Scav))
			continue;
		const float d = DistanceTo(Scav, m_Pool[p]);
		// Insertion sort by distance.
		int i = count++;
		while((i > 0) && (dist[i - 1] > d))
		{
			dist[i] = dist[i - 1];
			order[i] = order[i - 1];
			--i;
		}
		dist[i] = d;
		order[i] = p;
	}
	if(count == 0)
		return -1;

	const int team = GetTeamNum(Scav);
	for(int i = 0; (i < count) && (i < kPOOLS_CHECKED_FOR_ENEMIES); ++i)
	{
		Vector pos;
		GetPosition(m_Pool[order[i]], pos);
		if(EnemyNear(team, pos, kPOOL_DANGER_DISTANCE, 0, false) == 0)
			return order[i];
	}
	return order[0];
}

void UnitOrders::SendToPool(int s, int p)
{
	const Handle scav = m_Scav[s];
	const Handle pool = m_Pool[p];
	Vector where;
	GetPosition(pool, where);
	m_ScavPool[s] = p;
	m_ScavStarted[s] = m_TurnCounter;
	m_ScavDeployOrdered[s] = 0;
	// Drive to the pool's center; it deploys once it is there.
	Goto(scav, where, kPLAYER_PRIORITY);
	VrvLog("Find Pool: team %d scavenger %d -> pool at (%.0f, %.0f), %.0f m", GetTeamNum(scav), scav, where.x, where.z,
		DistanceTo(scav, pool));
}

void UnitOrders::UpdateScav(int s, int TPS)
{
	const Handle scav = m_Scav[s];
	const int command = GetCurrentCommand(scav);
#ifdef VRV_TRACE_SCAVS
	if((m_TurnCounter % (2 * TPS)) == 0 && (m_TurnCounter < 120 * TPS))
	{
		char cls[64] = "";
		GetObjInfo(scav, Get_GOClass, cls);
		const int tp = m_ScavPool[s];
		VrvLog("trace scav %d team %d: cmd %d, deployed %d, class %s, selected %d, pool %d at %.0f m", scav, GetTeamNum(scav),
			command, IsDeployed(scav) ? 1 : 0, cls, IsSelected(scav) ? 1 : 0, tp, (tp >= 0) ? DistanceTo(scav, m_Pool[tp]) : -1.0f);
	}
	// Trace build: the human scavenger gets "Find Pool" after 10 seconds.
	if((m_TurnCounter == 10 * TPS) && (GetTeamNum(scav) == 1) && (m_ScavPool[s] < 0))
	{
		SetCommand(scav, CMD_HUNT, kPLAYER_PRIORITY);
	}
#endif

	char objClass[64];
	objClass[0] = '\0';
	GetObjInfo(scav, Get_GOClass, objClass);
	const bool deployed = IsDeployed(scav) || IsClass(objClass, "CLASS_EXTRACTOR");

	// New "Find Pool" (Hunt) orders are handed out by AssignPools().
	if(command == CMD_HUNT)
		return;

	const int p = m_ScavPool[s];
	if(p < 0)
		return;

	const Handle pool = m_Pool[p];
	if(deployed)
	{
		// On the pool: done. Anywhere else: pack up and drive on.
		if((pool == 0) || !IsAround(pool) || (DistanceTo(scav, pool) <= kON_POOL_DISTANCE) ||
			IsClass(objClass, "CLASS_EXTRACTOR"))
		{
			VrvLog("Find Pool: scavenger %d deployed (%s)", scav, objClass);
			m_ScavPool[s] = -1;
			return;
		}
		if(command != CMD_UNDEPLOY)
		{
			VrvLog("Find Pool: scavenger %d deployed %.0f m off its pool, packing up", scav, DistanceTo(scav, pool));
			SetCommand(scav, CMD_UNDEPLOY, kPLAYER_PRIORITY);
		}
		m_ScavDeployOrdered[s] = 0;
		return;
	}
	// The player gave another order: the job is off.
	if((command != CMD_DEPLOY) && (command != CMD_GO) && (command != CMD_NONE) && (command != CMD_UNDEPLOY))
	{
		VrvLog("Find Pool: scavenger %d got command %d, job off", scav, command);
		m_ScavPool[s] = -1;
		return;
	}

	const bool lost = (pool == 0) || !IsAround(pool) || PoolTaken(p, scav);
	const bool tooLong = (m_TurnCounter - m_ScavStarted[s]) > (kGIVE_UP_SECONDS * TPS);
	if(lost || tooLong)
	{
		m_ScavPool[s] = -1;
		const int next = (++m_ScavTries[s] < kMAX_TRIES) ? FindPool(scav) : -1;
		if(next < 0)
		{
			Stop(scav, 0);
			TellOwner(scav, "Scavenger: could not deploy on a pool.");
			return;
		}
		SendToPool(s, next);
		return;
	}

	Vector where;
	GetPosition(pool, where);
	const float dist = DistanceTo(scav, pool);
	if((dist <= kDEPLOY_DISTANCE) || ((command == CMD_NONE) && (dist <= kSTOPPED_DISTANCE)))
	{
		// m_ScavDeployOrdered: the turn it first deployed here (0 = not yet).
		if((m_ScavDeployOrdered[s] == 0) ||
			(((m_TurnCounter - m_ScavDeployOrdered[s]) % (kSETTLE_SECONDS * TPS)) < kCHECK_TURNS))
		{
			if(m_ScavDeployOrdered[s] == 0)
				m_ScavDeployOrdered[s] = m_TurnCounter;
			Deploy(scav);
			VrvLog("Find Pool: scavenger %d %.0f m from its pool, deploying", scav, dist);
		}
		return;
	}
	m_ScavDeployOrdered[s] = 0;
	// Stopped short of the pool, or just packed up: drive on.
	if(command == CMD_NONE)
		Goto(scav, where, kPLAYER_PRIORITY);
}

// Every scavenger that just got "Find Pool" gets its own pool: the closest
// scavenger-pool pair first, then the next closest among the rest, so a
// group spreads over the nearest free pools instead of racing for one.
void UnitOrders::AssignPools(void)
{
	int hunters[MAX_SCAVS];
	int numHunters = 0;
	for(int s = 0; s < m_NumScavs; ++s)
	{
		const Handle scav = m_Scav[s];
		if((scav == 0) || !IsAround(scav) || (GetCurrentCommand(scav) != CMD_HUNT))
			continue;
		char objClass[64] = "";
		GetObjInfo(scav, Get_GOClass, objClass);
		if(IsDeployed(scav) || IsClass(objClass, "CLASS_EXTRACTOR"))
		{
			Stop(scav, kPLAYER_PRIORITY);
			continue;
		}
		m_ScavPool[s] = -1;
		m_ScavTries[s] = 0;
		hunters[numHunters++] = s;
	}

	while(numHunters > 0)
	{
		int bestH = -1;
		int bestP = -1;
		float bestDist = 1.0e30f;
		for(int h = 0; h < numHunters; ++h)
		{
			const int p = FindPool(m_Scav[hunters[h]]);
			if(p < 0)
				continue;
			const float d = DistanceTo(m_Scav[hunters[h]], m_Pool[p]);
			if(d < bestDist)
			{
				bestDist = d;
				bestH = h;
				bestP = p;
			}
		}
		if(bestH < 0)
		{
			// No pool left for the rest.
			for(int h = 0; h < numHunters; ++h)
			{
				Stop(m_Scav[hunters[h]], kPLAYER_PRIORITY);
				TellOwner(m_Scav[hunters[h]], "Scavenger: no free pool found.");
			}
			return;
		}
		SendToPool(hunters[bestH], bestP);
		hunters[bestH] = hunters[--numHunters];
	}
}

// Heal All: what Truck repairs next. Its recycler, factory and armory
// first; then the friendly building nearest its base; then a damaged unit
// around it. Targets near enemies or an enemy base are left out. 0: none.
Handle UnitOrders::HealTarget(Handle Truck) const
{
	static std::vector<Handle> handles;
	static std::vector<Vector> dangers; // enemy craft
	static std::vector<Vector> bases;   // enemy recyclers and factories
	const int team = GetTeamNum(Truck);
	Vector truckPos;
	GetPosition(Truck, truckPos);

	size_t count = 0;
	GetAllGameObjectHandles(count, NULL);
	handles.resize(count);
	if((count == 0) || !GetAllGameObjectHandles(count, &handles[0]))
		count = 0;

	dangers.clear();
	bases.clear();
	for(size_t i = 0; i < count; ++i)
	{
		const Handle h = handles[i];
		const int t = GetTeamNum(h);
		if((t == 0) || (t == team) || IsTeamAllied(team, t) || !IsCraftOrPerson(h) || !IsAlive2(h))
			continue;
		Vector pos;
		GetPosition(h, pos);
		dangers.push_back(pos);
	}
	for(int t = 1; t < MAX_TEAMS; ++t)
	{
		if((t == team) || IsTeamAllied(team, t))
			continue;
		static const int slots[] = { DLL_TEAM_SLOT_RECYCLER, DLL_TEAM_SLOT_FACTORY };
		for(int b = 0; b < 2; ++b)
		{
			const Handle h = GetObjectByTeamSlot(t, slots[b]);
			if(h == 0)
				continue;
			Vector pos;
			GetPosition(h, pos);
			bases.push_back(pos);
		}
	}

	struct Safety
	{
		static bool Check(const Vector &Pos)
		{
			for(size_t d = 0; d < dangers.size(); ++d)
				if(DistanceSquared3(dangers[d], Pos) < kHEAL_DANGER * kHEAL_DANGER)
					return false;
			for(size_t b = 0; b < bases.size(); ++b)
				if(DistanceSquared3(bases[b], Pos) < kHEAL_ENEMY_BASE * kHEAL_ENEMY_BASE)
					return false;
			return true;
		}
	};

	// The main buildings, in order.
	static const int mainSlots[] = { DLL_TEAM_SLOT_RECYCLER, DLL_TEAM_SLOT_FACTORY, DLL_TEAM_SLOT_ARMORY };
	for(int m = 0; m < 3; ++m)
	{
		const Handle h = GetObjectByTeamSlot(team, mainSlots[m]);
		if((h == 0) || (GetHealth(h) >= kHEALED))
			continue;
		Vector pos;
		GetPosition(h, pos);
		if(Safety::Check(pos))
			return h;
	}

	// The rest: buildings nearest the base, else units near the truck.
	Vector basePos = truckPos;
	const Handle recy = GetObjectByTeamSlot(team, DLL_TEAM_SLOT_RECYCLER);
	if(recy != 0)
		GetPosition(recy, basePos);
	Handle building = 0;
	float buildingDist = 1.0e30f;
	Handle unit = 0;
	float unitHealth = kHEALED;
	for(size_t i = 0; i < count; ++i)
	{
		const Handle h = handles[i];
		const int t = GetTeamNum(h);
		if((h == Truck) || (t == 0) || ((t != team) && !IsTeamAllied(team, t)))
			continue;
		const float health = GetHealth(h);
		if((health <= 0.0f) || (health >= kHEALED))
			continue;
		const bool isBuilding = IsBuilding(h);
		if(!isBuilding && !IsCraftButNotPerson(h))
			continue;
		Vector pos;
		GetPosition(h, pos);
		if(isBuilding)
		{
			const float d = DistanceSquared3(pos, basePos);
			if((d < buildingDist) && Safety::Check(pos))
			{
				buildingDist = d;
				building = h;
			}
		}
		else if((health < unitHealth) && (DistanceSquared3(pos, truckPos) < kHEAL_UNITS_NEAR * kHEAL_UNITS_NEAR))
		{
			unitHealth = health;
			unit = h;
		}
	}
	return (building != 0) ? building : unit;
}

void UnitOrders::UpdateTruck(int t, int TPS)
{
	const Handle truck = m_Truck[t];
	const int command = GetCurrentCommand(truck);
	if(command == CMD_HUNT)
	{
		// A new "Heal All".
		m_TruckJob[t] = 1;
		m_TruckTarget[t] = 0;
		m_TruckOrder[t] = CMD_HUNT;
		m_TruckNextLook[t] = 0;
	}
	if(!m_TruckJob[t])
		return;
	// A Service order of the player's own (another target) counts as well.
	const Handle who = (command == CMD_SERVICE) ? GetCurrentWho(truck) : 0;
	const bool playerService = (who != 0) && (m_TruckTarget[t] != 0) && (who != m_TruckTarget[t]);
	if(((command != CMD_NONE) && (command != m_TruckOrder[t])) || playerService)
	{
		// The player gave another order: the job is off.
		VrvLog("Heal All: truck %d got command %d, job off", truck, command);
		m_TruckJob[t] = 0;
		m_TruckTarget[t] = 0;
		return;
	}

	const Handle target = m_TruckTarget[t];
	const bool working = (target != 0) && IsAround(target) && (GetHealth(target) < kHEALED) && (command == CMD_SERVICE);
	if(m_TurnCounter < m_TruckNextLook[t])
	{
		if(working || (command == CMD_GO))
			return;
		if((command == CMD_NONE) && (target == 0))
			return; // home and idle until the next look
	}

	const Handle next = HealTarget(truck);
	if(next != 0)
	{
		if((next != target) || !working)
		{
			Service(truck, next, kPLAYER_PRIORITY);
			char odf[64] = "";
			GetObjInfo(next, Get_CFG, odf);
			VrvLog("Heal All: truck %d repairs %s (%.0f %%)", truck, odf, 100.0f * GetHealth(next));
		}
		m_TruckTarget[t] = next;
		m_TruckOrder[t] = CMD_SERVICE;
		m_TruckNextLook[t] = m_TurnCounter + kHEAL_BUSY_LOOK_SECONDS * TPS;
		return;
	}

	// Nothing to repair: back to the recycler, then wait there.
	m_TruckTarget[t] = 0;
	m_TruckNextLook[t] = m_TurnCounter + kHEAL_IDLE_LOOK_SECONDS * TPS;
	const Handle recy = GetObjectByTeamSlot(GetTeamNum(truck), DLL_TEAM_SLOT_RECYCLER);
	if((recy != 0) && (DistanceTo(truck, recy) > kHEAL_HOME))
	{
		if(command != CMD_GO)
		{
			Vector home;
			GetPosition(recy, home);
			Goto(truck, GroundNear(home, 25.0f, 40.0f), kPLAYER_PRIORITY);
		}
		m_TruckOrder[t] = CMD_GO;
		return;
	}
	if(command != CMD_NONE)
		Stop(truck, kPLAYER_PRIORITY);
	m_TruckOrder[t] = CMD_NONE;
}

// Reactive Go To: a combat craft of the local player on a Go To order that
// an enemy shot first turns on that enemy, unless its Go To is forced.
void UnitOrders::UpdateFighter(int f)
{
	const Handle h = m_Fighter[f];
	if(GetCurrentCommand(h) != CMD_GO)
	{
		m_FighterInGoto[f] = 0;
		m_FighterForced[f] = 0;
		return;
	}
	const int shotMs = (int)(GetLastEnemyShot(h) * 1000.0f);
	const Vector where = GetCurrentCommandWhere(h);
	const bool started = !m_FighterInGoto[f];
	const bool moved = (fabsf(where.x - m_FighterWhereX[f]) > kNEW_GOTO_DISTANCE) ||
		(fabsf(where.z - m_FighterWhereZ[f]) > kNEW_GOTO_DISTANCE);
	if(started || moved)
	{
		// A new Go To order: forced when Ctrl+Space came with it. Hits from
		// before the Go To began do not count.
		if(started)
			m_FighterShotMs[f] = shotMs;
		m_FighterInGoto[f] = 1;
		m_FighterWhereX[f] = where.x;
		m_FighterWhereZ[f] = where.z;
		m_FighterForced[f] = (m_TurnCounter <= m_ForceUntil) ? 1 : 0;
		if(m_FighterForced[f])
			VrvLog("Forced Go To: unit %d to (%.0f, %.0f)", h, where.x, where.z);
	}
	if(m_FighterForced[f] || (shotMs <= m_FighterShotMs[f]))
		return;
	m_FighterShotMs[f] = shotMs;

	const Handle shooter = GetWhoShotMe(h);
	if((shooter == 0) || !IsAlive2(shooter))
		return;
	const int team = GetTeamNum(h);
	const int other = GetTeamNum(shooter);
	if((other == 0) || (other == team) || IsTeamAllied(team, other))
		return;
	Attack(h, shooter, kPLAYER_PRIORITY);
	m_FighterInGoto[f] = 0;
	VrvLog("Reactive Go To: unit %d drops its Go To and attacks %d", h, shooter);
}

void UnitOrders::Execute(int TPS)
{
	if(TPS <= 0)
		TPS = 10;
	if((++m_TurnCounter % kCHECK_TURNS) != 0)
		return;

	if(m_ReactiveGoto)
	{
		// Ctrl+Space was pressed: mark the selected units' Go To as forced.
		if(IFace_GetInteger(kFORCE_GOTO_VAR) != 0)
		{
			IFace_SetInteger(kFORCE_GOTO_VAR, 0);
			m_ForceUntil = m_TurnCounter + (int)(kFORCE_WINDOW_SECONDS * TPS);
			VrvLog("Forced Go To: Ctrl+Space");
		}
		const int localTeam = GetLocalPlayerTeamNumber();
		for(int f = 0; f < m_NumFighters; ++f)
		{
			if(m_Fighter[f] == 0)
				continue;
			if(!IsAround(m_Fighter[f]))
			{
				m_Fighter[f] = 0;
				continue;
			}
			if(GetTeamNum(m_Fighter[f]) == localTeam)
				UpdateFighter(f);
		}
		while((m_NumFighters > 0) && (m_Fighter[m_NumFighters - 1] == 0))
			--m_NumFighters;
	}
	AssignPools();
	for(int s = 0; s < m_NumScavs; ++s)
	{
		if(m_Scav[s] == 0)
			continue;
		if(!IsAround(m_Scav[s]))
		{
			m_Scav[s] = 0;
			m_ScavPool[s] = -1;
			continue;
		}
		UpdateScav(s, TPS);
	}
	while((m_NumScavs > 0) && (m_Scav[m_NumScavs - 1] == 0))
		--m_NumScavs;

	for(int t = 0; t < m_NumTrucks; ++t)
	{
		if(m_Truck[t] == 0)
			continue;
		if(!IsAround(m_Truck[t]))
		{
			m_Truck[t] = 0;
			m_TruckJob[t] = 0;
			continue;
		}
		UpdateTruck(t, TPS);
	}
	while((m_NumTrucks > 0) && (m_Truck[m_NumTrucks - 1] == 0))
		--m_NumTrucks;
}


// --------------------------------------------------------------------------
// Load / save

bool UnitOrders::Save(bool missionSave)
{
	if(missionSave)
		return true;
	bool ret = true;
	ret = ret && Write(&f_first + 1, (int)(&f_last - &f_first - 1));
	ret = ret && Write(&h_first + 1, (int)(&h_last - &h_first - 1));
	ret = ret && Write(&i_first + 1, (int)(&i_last - &i_first - 1));
	return ret;
}

bool UnitOrders::Load(bool missionSave)
{
	if(missionSave)
		return true;
	bool ret = true;
	ret = ret && Read(&f_first + 1, (int)(&f_last - &f_first - 1));
	ret = ret && Read(&h_first + 1, (int)(&h_last - &h_first - 1));
	ret = ret && Read(&i_first + 1, (int)(&i_last - &i_first - 1));
	return ret;
}

bool UnitOrders::PostLoad(bool missionSave)
{
	if(missionSave)
		return true;
	ConvertHandles(&h_first + 1, (int)(&h_last - &h_first - 1));
	return true;
}
