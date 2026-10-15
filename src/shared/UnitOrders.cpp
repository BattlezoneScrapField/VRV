#include "UnitOrders.h"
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

static bool IsClass(const char *ObjClass, const char *Name)
{
	return _stricmp(ObjClass, Name) == 0;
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

void UnitOrders::Execute(int TPS)
{
	if(TPS <= 0)
		TPS = 10;
	if((++m_TurnCounter % kCHECK_TURNS) != 0)
		return;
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
}


// --------------------------------------------------------------------------
// Load / save

bool UnitOrders::Save(bool missionSave)
{
	if(missionSave)
		return true;
	bool ret = true;
	ret = ret && Write(&h_first + 1, (int)(&h_last - &h_first - 1));
	ret = ret && Write(&i_first + 1, (int)(&i_last - &i_first - 1));
	return ret;
}

bool UnitOrders::Load(bool missionSave)
{
	if(missionSave)
		return true;
	bool ret = true;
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
