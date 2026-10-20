#ifndef VRV_TEST_HOOKS_H__
#define VRV_TEST_HOOKS_H__

// In-game test scenarios for development builds only. They exist only when
// the DLLs are built with VRV_TEST_HOOKS defined (build.cmd test); release
// and Workshop builds compile this to nothing. A scenario runs in a local
// game when the environment variable VRV_SCENARIO names it, sets up its
// units through the engine's own calls and writes what happens to VRV.log,
// so a change can be watched in the real engine without a player.
//
//   apc   four APCs of the player's team attack one enemy building from the
//         same side (the air assault must come down all around it) and three
//         more are sent to one point (they must wheel over it, not land).

#include <ScriptUtils.h>

#ifdef VRV_TEST_HOOKS
#include <stdlib.h>
#include <string.h>
#include "VrvLog.h"

static inline void VrvTestScenario(int Turn, int TPS)
{
	static Handle s_Apc[8];
	static int s_NumApcs = 0;
	static Handle s_Target = 0;
	static int s_Start = -1;
	char scenario[32] = "";
	size_t length = 0;
	if((getenv_s(&length, scenario, sizeof(scenario), "VRV_SCENARIO") != 0) || strcmp(scenario, "apc") || IsNetworkOn() || (TPS <= 0))
		return;
	if((s_Start < 0) && (Turn >= 15 * TPS))
	{
		s_Start = Turn;
		const int team = GetLocalPlayerTeamNumber();
		const Handle player = GetPlayerHandle(team);
		Vector p(0.0f, 0.0f, 0.0f);
		GetPosition(player, p);
		// The first hostile team that owns anything at all: a computer's
		// recycler may still be a vehicle, outside its team slot.
		int enemy = 0;
		size_t count = 0;
		GetAllGameObjectHandles(count, NULL);
		Handle *all = new Handle[count + 1];
		if(count && GetAllGameObjectHandles(count, all))
			for(size_t i = 0; (i < count) && !enemy; ++i)
			{
				const int t = GetTeamNum(all[i]);
				if((t > 0) && (t != team) && !IsTeamAllied(team, t) && IsAlive2(all[i]))
					enemy = t;
			}
		delete[] all;
		const Vector at(p.x + 380.0f, TerrainFindFloor(p.x + 380.0f, p.z), p.z);
		s_Target = BuildObject("ibpgen", enemy, at);
		for(int i = 0; i < 4; ++i)
		{
			const float x = p.x - 60.0f - 25.0f * i, z = p.z + 30.0f * (i - 1.5f);
			s_Apc[i] = BuildObject("ivapc", team, Vector(x, TerrainFindFloor(x, z) + 20.0f, z));
			Attack(s_Apc[i], s_Target, 0);
		}
		for(int i = 4; i < 7; ++i)
		{
			const float x = p.x - 60.0f - 25.0f * (i - 4), z = p.z - 80.0f;
			s_Apc[i] = BuildObject("ivapc", team, Vector(x, TerrainFindFloor(x, z) + 20.0f, z));
			Goto(s_Apc[i], Vector(p.x, TerrainFindFloor(p.x, p.z - 300.0f), p.z - 300.0f), 0);
		}
		s_NumApcs = 7;
		VrvLog("TEST apc: team %d, enemy %d, target %d at (%.0f, %.0f); hold point (%.0f, %.0f)",
			team, enemy, s_Target, at.x, at.z, p.x, p.z - 300.0f);
	}
	if((s_Start >= 0) && (Turn <= s_Start + 150 * TPS) && ((Turn - s_Start) % TPS == 0))
		for(int i = 0; i < s_NumApcs; ++i)
		{
			if(!IsAround(s_Apc[i]))
				continue;
			Vector q(0.0f, 0.0f, 0.0f);
			GetPosition(s_Apc[i], q);
			VrvLog("TEST apc %d t=%d: (%.0f, %.0f) agl %.0f cmd %d deployed %d ammo %.2f", i, (Turn - s_Start) / TPS,
				q.x, q.z, q.y - TerrainFindFloor(q.x, q.z), (int)GetCurrentCommand(s_Apc[i]), IsDeployed(s_Apc[i]) ? 1 : 0,
				GetAmmo(s_Apc[i]));
		}
}
#else
static inline void VrvTestScenario(int, int) {}
#endif

#endif // VRV_TEST_HOOKS_H__
