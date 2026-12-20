#include "Carriers.h"
#include "ObjectScan.h"
#include "VrvLog.h"

#include <AiCmds.h>

#include <algorithm>
#include <math.h>
#include <stdio.h>
#include <string.h>

// A drone with RandomTargetRange picks another enemy near the wave's
// target with this chance.
static const float kRANDOM_TARGET_CHANCE = 0.5f;

// Shared object sequence first, local handle bits last: RNG draws and ties
// must not depend on a peer's object registration order.
static bool HandleBefore(Handle a, Handle b)
{
	if(a == b) return false;
	const unsigned sa = static_cast<unsigned>(a) & 0xfffffu, sb = static_cast<unsigned>(b) & 0xfffffu;
	return (sa != sb) ? (sa < sb) : (a < b);
}

static float Distance(Handle a, Handle b)
{
	Vector pa, pb;
	GetPosition(a, pa);
	GetPosition(b, pb);
	return sqrtf(DistanceSquared3(pa, pb));
}

// Carrier waves follow the same ranking as the rest of the AI: combat first,
// then service craft, then buildings, never a pilot while anything else lives.
static Handle PriorityEnemyOf(Handle h, float Range)
{
	Vector pos(0, 0, 0);
	GetPosition(h, pos);
	return PriorityEnemyNear(GetTeamNum(h), pos, Range, h);
}

// How far from a carrier a drone may be to join it.
static float Reach(float ControlRange, float DefendRange)
{
	return (ControlRange > 0.0f) ? ControlRange : DefendRange;
}


Carriers::Carriers(void)
{
	Init();
}

void Carriers::Init(void)
{
	memset(&f_first, 0, (&f_last - &f_first) * sizeof(float));
	memset(&h_first, 0, (&h_last - &h_first) * sizeof(Handle));
	memset(&i_first, 0, (&i_last - &i_first) * sizeof(int));
}

void Carriers::AddObject(Handle h, const char *ODFName, const char *Label)
{
	if((Label == NULL) || (Label[0] == '\0'))
		return;

	char file[96];
	sprintf_s(file, "%s.odf", ODFName);

	if(_stricmp(Label, "carrier") == 0)
	{
		int c = 0;
		while((c < m_NumCarriers) && (m_Carrier[c] != 0))
			++c;
		if(c >= MAX_CARRIERS)
			return;
		if(c == m_NumCarriers)
			++m_NumCarriers;

		m_Carrier[c] = h;
		m_ControlRange[c] = 0.0f;
		m_DefendRange[c] = 300.0f;
		m_RecallRange[c] = 50.0f;
		m_IdleTime[c] = 120.0f;
		m_RepairRange[c] = 0.0f;
		m_MaxDrones[c] = 0;
		m_MinAttackForce[c] = 8;
		m_HealthRepair[c] = 0;
		m_AmmoRepair[c] = 0;
		if(OpenODF(file))
		{
			GetODFFloat(file, "CarrierClass", "controlRange", &m_ControlRange[c], 0.0f);
			GetODFFloat(file, "CarrierClass", "defendRange", &m_DefendRange[c], 300.0f);
			GetODFFloat(file, "CarrierClass", "recallRange", &m_RecallRange[c], 50.0f);
			GetODFFloat(file, "CarrierClass", "droneIdleTime", &m_IdleTime[c], 120.0f);
			GetODFInt(file, "CarrierClass", "maxDrones", &m_MaxDrones[c], 0);
			GetODFInt(file, "CarrierClass", "minAttackForce", &m_MinAttackForce[c], 8);
			GetODFFloat(file, "CarrierClass", "repairRange", &m_RepairRange[c], 0.0f);
			GetODFInt(file, "CarrierClass", "HealthRepairAmount", &m_HealthRepair[c], 0);
			GetODFInt(file, "CarrierClass", "AmmoRepairAmount", &m_AmmoRepair[c], 0);
			CloseODF(file);
		}
		if(m_MinAttackForce[c] < 1)
			m_MinAttackForce[c] = 1;
		return;
	}

	if(_stricmp(Label, "drone") == 0)
	{
		int d = 0;
		while((d < m_NumDrones) && (m_Drone[d] != 0))
			++d;
		if(d >= MAX_DRONES)
			return;
		if(d == m_NumDrones)
			++m_NumDrones;

		bool canSwitch = true;
		m_RandomTargetRange[d] = 100.0f;
		if(OpenODF(file))
		{
			GetODFFloat(file, "DroneClass", "RandomTargetRange", &m_RandomTargetRange[d], 100.0f);
			GetODFBool(file, "DroneClass", "canSwitchCarrier", &canSwitch, true);
			CloseODF(file);
		}
		m_Drone[d] = h;
		m_DroneTarget[d] = 0;
		m_DroneCanSwitch[d] = canSwitch ? 1 : 0;
		m_DroneIdleSeconds[d] = 0;
		// A new drone was just launched: its carrier is the nearest one.
		m_DroneCarrier[d] = NearestCarrier(h, GetTeamNum(h), false);
		m_DroneState[d] = (m_DroneCarrier[d] >= 0) ? DRONE_IDLE : DRONE_DORMANT;
	}
}

// The nearest carrier of Team (WithinReach: only one whose reach the drone
// is in) that has room for another drone. -1 when none.
int Carriers::NearestCarrier(Handle Drone, int Team, bool WithinReach) const
{
	int best = -1;
	float bestDist = 1.0e30f;
	for(int c = 0; c < m_NumCarriers; ++c)
	{
		const Handle carrier = m_Carrier[c];
		if((carrier == 0) || !IsAlive2(carrier) || (GetTeamNum(carrier) != Team))
			continue;
		const float d = Distance(Drone, carrier);
		if((d > bestDist) || (WithinReach && (d > Reach(m_ControlRange[c], m_DefendRange[c]))))
			continue;
		if(d == bestDist && best >= 0 && !HandleBefore(carrier, m_Carrier[best]))
			continue;
		if(m_MaxDrones[c] > 0)
		{
			int active = 0;
			for(int k = 0; k < m_NumDrones; ++k)
				if((m_Drone[k] != 0) && (m_DroneCarrier[k] == c) && (m_DroneState[k] != DRONE_DORMANT))
					++active;
			if(active >= m_MaxDrones[c])
				continue;
		}
		bestDist = d;
		best = c;
	}
	return best;
}

void Carriers::SetDormant(int d)
{
	if(m_DroneState[d] == DRONE_DORMANT)
		return;
	m_DroneState[d] = DRONE_DORMANT;
	m_DroneTarget[d] = 0;
	Stop(m_Drone[d], 1);
}

void Carriers::LaunchWave(int c, Handle Target)
{
	Vector targetPos;
	GetPosition(Target, targetPos);
	int launched = 0;
	int order[MAX_DRONES];
	int n = 0;
	for(int d = 0; d < m_NumDrones; ++d)
		if((m_Drone[d] != 0) && (m_DroneCarrier[d] == c) && (m_DroneState[d] == DRONE_IDLE))
			order[n++] = d;
	std::sort(order, order + n, [this](int a, int b) { return HandleBefore(m_Drone[a], m_Drone[b]); });
	for(int k = 0; k < n; ++k)
	{
		const int d = order[k];
		Handle target = Target;
		if((m_RandomTargetRange[d] > 0.0f) && (GetRandomFloat(1.0f) < kRANDOM_TARGET_CHANCE))
		{
			const Handle other = EnemyNear(GetTeamNum(m_Drone[d]), targetPos, m_RandomTargetRange[d], 0, true);
			if(other != 0)
				target = other;
		}
		m_DroneState[d] = DRONE_ATTACK;
		m_DroneTarget[d] = target;
		m_DroneIdleSeconds[d] = 0;
		Attack(m_Drone[d], target, 1);
		++launched;
	}
	VrvLog("Carrier team %d: wave of %d drone(s)", GetTeamNum(m_Carrier[c]), launched);
}

void Carriers::UpdateCarrier(int c)
{
	const Handle carrier = m_Carrier[c];

	// controlRange: no enemy within it, every drone goes home.
	if((m_ControlRange[c] > 0.0f) && (GetNearestEnemy(carrier, true, false, m_ControlRange[c]) == 0))
	{
		for(int d = 0; d < m_NumDrones; ++d)
			if((m_Drone[d] != 0) && (m_DroneCarrier[d] == c) && (m_DroneState[d] != DRONE_DORMANT))
				m_DroneState[d] = DRONE_RECALL;
		return;
	}

	int idle = 0;
	for(int d = 0; d < m_NumDrones; ++d)
		if((m_Drone[d] != 0) && (m_DroneCarrier[d] == c) && (m_DroneState[d] == DRONE_IDLE))
			++idle;
	if(idle < m_MinAttackForce[c])
		return;

	Handle target = GetTarget(carrier);
	if((target == 0) || !IsAlive2(target) || (GetTeamNum(target) == 0) || IsTeamAllied(GetTeamNum(target), GetTeamNum(carrier)))
		target = PriorityEnemyOf(carrier, m_DefendRange[c]);
	else if(IsPerson(target))
	{
		const Handle nonPilot = PriorityEnemyOf(carrier, m_DefendRange[c]);
		if(nonPilot != 0)
			target = nonPilot;
	}
	if(target != 0)
		LaunchWave(c, target);
}

void Carriers::UpdateDrone(int d)
{
	const Handle drone = m_Drone[d];
	const int team = GetTeamNum(drone);
	int c = m_DroneCarrier[d];

	if(m_DroneState[d] == DRONE_DORMANT)
	{
		// Woken up by a carrier of its team that comes near.
		if((c < 0) && !m_DroneCanSwitch[d])
			return;
		const int near = NearestCarrier(drone, team, true);
		if((near < 0) || ((c >= 0) && (near != c) && !m_DroneCanSwitch[d]))
			return;
		m_DroneCarrier[d] = c = near;
		m_DroneState[d] = DRONE_IDLE;
		m_DroneIdleSeconds[d] = 0;
	}

	const Handle carrier = m_Carrier[c];
	const float dist = Distance(drone, carrier);

	if((m_ControlRange[c] > 0.0f) && (dist > m_ControlRange[c]) && (m_DroneState[d] != DRONE_RECALL))
	{
		SetDormant(d);
		return;
	}

	if((m_RepairRange[c] > 0.0f) && (dist <= m_RepairRange[c]))
	{
		if(m_HealthRepair[c] > 0)
			AddHealth(drone, m_HealthRepair[c]);
		if(m_AmmoRepair[c] > 0)
			AddAmmo(drone, m_AmmoRepair[c]);
	}

	switch(m_DroneState[d])
	{
	case DRONE_ATTACK:
	{
		Handle target = m_DroneTarget[d];
		if((target != 0) && IsAlive2(target))
		{
			if((GetCurrentCommand(drone) != CMD_ATTACK) || (GetCurrentWho(drone) != target))
				Attack(drone, target, 1);
			return;
		}
		// Target gone: the next enemy near the drone, else back home.
		target = PriorityEnemyOf(drone, m_DefendRange[c]);
		if(target != 0)
		{
			m_DroneTarget[d] = target;
			Attack(drone, target, 1);
			return;
		}
		m_DroneState[d] = DRONE_IDLE;
		m_DroneTarget[d] = 0;
		m_DroneIdleSeconds[d] = 0;
		Follow(drone, carrier, 1);
		return;
	}
	case DRONE_RECALL:
		if(dist <= m_RecallRange[c])
		{
			// Into the carrier; its ammo goes back with it.
			AddAmmo(carrier, GetCurAmmo(drone));
			RemoveObject(drone);
			m_Drone[d] = 0;
			return;
		}
		if((GetCurrentCommand(drone) != CMD_FOLLOW) || (GetCurrentWho(drone) != carrier))
			Follow(drone, carrier, 1);
		return;
	case DRONE_IDLE:
	default:
		if((GetCurrentCommand(drone) != CMD_FOLLOW) || (GetCurrentWho(drone) != carrier))
			Follow(drone, carrier, 1);
		if((m_IdleTime[c] > 0.0f) && (++m_DroneIdleSeconds[d] >= (int)m_IdleTime[c]))
			m_DroneState[d] = DRONE_RECALL;
		return;
	}
}

void Carriers::Execute(int TPS)
{
	if(TPS <= 0)
		TPS = 10;
	if((++m_TurnCounter % TPS) != 0)
		return;
	if((m_NumCarriers == 0) && (m_NumDrones == 0))
		return;

	// Carriers that died leave their drones without one.
	for(int c = 0; c < m_NumCarriers; ++c)
	{
		if((m_Carrier[c] == 0) || IsAlive2(m_Carrier[c]))
			continue;
		m_Carrier[c] = 0;
		for(int d = 0; d < m_NumDrones; ++d)
		{
			if((m_Drone[d] != 0) && (m_DroneCarrier[d] == c))
			{
				m_DroneCarrier[d] = -1;
				SetDormant(d);
			}
		}
	}
	while((m_NumCarriers > 0) && (m_Carrier[m_NumCarriers - 1] == 0))
		--m_NumCarriers;

	int droneOrder[MAX_DRONES];
	int droneCount = 0;
	for(int d = 0; d < m_NumDrones; ++d)
		if(m_Drone[d] != 0) droneOrder[droneCount++] = d;
	std::sort(droneOrder, droneOrder + droneCount, [this](int a, int b) { return HandleBefore(m_Drone[a], m_Drone[b]); });

	// maxDrones: the drones beyond it rest.
	for(int c = 0; c < m_NumCarriers; ++c)
	{
		if((m_Carrier[c] == 0) || (m_MaxDrones[c] <= 0))
			continue;
		int active = 0;
		for(int k = 0; k < droneCount; ++k)
		{
			const int d = droneOrder[k];
			if((m_DroneCarrier[d] != c) || (m_DroneState[d] == DRONE_DORMANT))
				continue;
			if(++active > m_MaxDrones[c])
				SetDormant(d);
		}
	}

	int carrierOrder[MAX_CARRIERS];
	int carrierCount = 0;
	for(int c = 0; c < m_NumCarriers; ++c)
		if(m_Carrier[c] != 0) carrierOrder[carrierCount++] = c;
	std::sort(carrierOrder, carrierOrder + carrierCount, [this](int a, int b) { return HandleBefore(m_Carrier[a], m_Carrier[b]); });
	for(int k = 0; k < carrierCount; ++k)
		UpdateCarrier(carrierOrder[k]);

	for(int k = 0; k < droneCount; ++k)
	{
		const int d = droneOrder[k];
		if(m_Drone[d] == 0)
			continue;
		if(!IsAlive2(m_Drone[d]))
		{
			m_Drone[d] = 0;
			continue;
		}
		UpdateDrone(d);
	}
	while((m_NumDrones > 0) && (m_Drone[m_NumDrones - 1] == 0))
		--m_NumDrones;
}


// --------------------------------------------------------------------------
// Load / save

bool Carriers::Save(bool missionSave)
{
	if(missionSave)
		return true;
	bool ret = true;
	ret = ret && Write(&f_first + 1, (int)(&f_last - &f_first - 1));
	ret = ret && Write(&h_first + 1, (int)(&h_last - &h_first - 1));
	ret = ret && Write(&i_first + 1, (int)(&i_last - &i_first - 1));
	return ret;
}

bool Carriers::Load(bool missionSave)
{
	if(missionSave)
		return true;
	bool ret = true;
	ret = ret && Read(&f_first + 1, (int)(&f_last - &f_first - 1));
	ret = ret && Read(&h_first + 1, (int)(&h_last - &h_first - 1));
	ret = ret && Read(&i_first + 1, (int)(&i_last - &i_first - 1));
	return ret;
}

bool Carriers::PostLoad(bool missionSave)
{
	if(missionSave)
		return true;
	ConvertHandles(&h_first + 1, (int)(&h_last - &h_first - 1));
	return true;
}
