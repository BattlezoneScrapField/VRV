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
//   raid  six APCs of the player's team are selected (VRV.log then shows the
//         command panel's rows, Air Raid on 6 among them) and given Hunt, the
//         Air Raid, against three new enemy buildings; two more circle a
//         point in front of the player for a look at their doors. Every
//         second each craft's deploy state is logged.
//   nav   three APCs of the player's team get Go To on a new nav 500 m away
//         (they must fly to it and circle it, not circle where they are).

#include <ScriptUtils.h>

#ifdef VRV_TEST_HOOKS
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <AiCmds.h>
#include "VrvLog.h"

// VRV_BRAIN=easy|medium|hard: the computers' brain (CpuTactics) whatever
// Difficulty the profile holds, for a map started from the command line.
// Brain is CpuDirector::Settings::Brain (1 + the brain).
static inline void VrvTestBrain(int &Brain)
{
	char which[16] = "";
	size_t size = 0;
	if(getenv_s(&size, which, sizeof(which), "VRV_BRAIN") != 0)
		return;
	const int wanted = !_stricmp(which, "easy") ? 1 : (!_stricmp(which, "medium") ? 2 : (!_stricmp(which, "hard") ? 3 : 0));
	if(wanted == 0)
		return;
	Brain = wanted;
	VrvLog("TEST brain: %s from VRV_BRAIN", which);
}

// VRV_AIP=<base>: the AIP set (options.instant.string0) for a map started
// from the command line, which has no shell to choose one ("vsr_").
static inline void VrvTestAip(char *Base, int Size)
{
	char which[32] = "";
	size_t size = 0;
	if((getenv_s(&size, which, sizeof(which), "VRV_AIP") != 0) || !which[0])
		return;
	strcpy_s(Base, Size, which);
	VrvLog("TEST aip: '%s' from VRV_AIP", which);
}

// The first hostile team that owns anything at all: a computer's recycler
// may still be a vehicle, outside its team slot.
static inline int VrvTestEnemy(int Team)
{
	int enemy = 0;
	size_t count = 0;
	GetAllGameObjectHandles(count, NULL);
	Handle *all = new Handle[count + 1];
	if(count && GetAllGameObjectHandles(count, all))
		for(size_t i = 0; (i < count) && !enemy; ++i)
		{
			const int t = GetTeamNum(all[i]);
			if((t > 0) && (t != Team) && !IsTeamAllied(Team, t) && IsAlive2(all[i]))
				enemy = t;
		}
	delete[] all;
	return enemy;
}

static inline void VrvTestRaid(int Turn, int TPS)
{
	static Handle s_Apc[8];
	static int s_Start = -1;
	if((s_Start < 0) && (Turn >= 15 * TPS))
	{
		s_Start = Turn;
		const int team = GetLocalPlayerTeamNumber();
		Vector p(0.0f, 0.0f, 0.0f), front(0.0f, 0.0f, 1.0f);
		GetPosition(GetPlayerHandle(team), p);
		GetFront(GetPlayerHandle(team), front);
		const int enemy = VrvTestEnemy(team);
		const float spots[3][2] = { { 450.0f, 0.0f }, { -450.0f, 120.0f }, { 60.0f, 500.0f } };
		for(int b = 0; b < 3; ++b)
		{
			const float x = p.x + spots[b][0], z = p.z + spots[b][1];
			const Handle h = BuildObject("ibpgen", enemy, Vector(x, TerrainFindFloor(x, z), z));
			// Weak, so a squad's soldiers bring it down within the run.
			SetCurHealth(h, GetMaxHealth(h) / 20);
			VrvLog("TEST raid: enemy building %d at (%.0f, %.0f)", h, x, z);
		}
		for(int i = 0; i < 8; ++i)
		{
			const float x = p.x - 60.0f - 25.0f * (i % 4), z = p.z + ((i < 4) ? 40.0f : -40.0f) + 10.0f * (i / 4);
			s_Apc[i] = BuildObject("ivapc", team, Vector(x, TerrainFindFloor(x, z) + 20.0f, z));
		}
		// The two watched craft circle a point 140 m in front of the player.
		const Vector watch(p.x + front.x * 140.0f, 0.0f, p.z + front.z * 140.0f);
		for(int i = 6; i < 8; ++i)
			Goto(s_Apc[i], Vector(watch.x, TerrainFindFloor(watch.x, watch.z), watch.z), 0);
		VrvLog("TEST raid: team %d, enemy %d, watch point (%.0f, %.0f)", team, enemy, watch.x, watch.z);
	}
	if(s_Start < 0)
		return;
	const int t = Turn - s_Start;
	if(t == 3 * TPS)
		for(int i = 0; i < 6; ++i)
			SetSelected(s_Apc[i], true);
	if(t == 5 * TPS)
	{
		for(int n = 0; n <= 10; ++n)
		{
			char name[48], row[64] = "";
			sprintf_s(name, "control.command.item%d.text", n);
			IFace_GetString(name, row, sizeof(row));
			VrvLog("TEST raid: panel row %d \"%s\"", n, row);
		}
	}
	if(t == 6 * TPS)
		for(int i = 0; i < 6; ++i)
		{
			SetSelected(s_Apc[i], false);
			SetCommand(s_Apc[i], CMD_HUNT, 0);
		}
	if((t <= 180 * TPS) && (t % TPS == 0))
		for(int i = 0; i < 8; ++i)
		{
			if(!IsAround(s_Apc[i]))
				continue;
			Vector q(0.0f, 0.0f, 0.0f);
			GetPosition(s_Apc[i], q);
			// Soldiers of the APC's team on the ground near it.
			int soldiers = 0;
			size_t count = 0;
			GetAllGameObjectHandles(count, NULL);
			Handle *all = new Handle[count + 1];
			if(count && GetAllGameObjectHandles(count, all))
				for(size_t k = 0; k < count; ++k)
				{
					char cls[64] = "";
					GetObjInfo(all[k], Get_GOClass, cls);
					Vector s(0.0f, 0.0f, 0.0f);
					GetPosition(all[k], s);
					if((GetTeamNum(all[k]) == GetTeamNum(s_Apc[i])) && !_stricmp(cls, "CLASS_PERSON") &&
						((s.x - q.x) * (s.x - q.x) + (s.z - q.z) * (s.z - q.z) < 100.0f * 100.0f))
						++soldiers;
				}
			delete[] all;
			char odf[64] = "";
			GetObjInfo(s_Apc[i], Get_CFG, odf);
			VrvLog("TEST raid %d t=%d: %s (%.0f, %.0f) agl %.0f cmd %d who %d dep %d deploying %d undeploying %d ammo %.2f soldiers %d", i,
				t / TPS, odf, q.x, q.z, q.y - TerrainFindFloor(q.x, q.z), (int)GetCurrentCommand(s_Apc[i]),
				GetCurrentWho(s_Apc[i]), IsDeployed(s_Apc[i]) ? 1 : 0, IsDeploying(s_Apc[i]) ? 1 : 0,
				IsUnDeploying(s_Apc[i]) ? 1 : 0, GetAmmo(s_Apc[i]), soldiers);
		}
}

// nav: a nav beacon 500 m from the player and three APCs given the engine's
// Go To on it. Every two seconds each craft's distance to its goal and the
// order's Who and place are logged; they must reach the nav and circle it.
// (A player's Go To Nav also names the nav as Who, but its place then rides
// with the craft; tools/tests/ApcPatrolTests.cpp covers that case.)
static inline void VrvTestNav(int Turn, int TPS)
{
	static Handle s_Apc[3];
	static Handle s_Nav = 0;
	static int s_Start = -1;
	if((s_Start < 0) && (Turn >= 15 * TPS))
	{
		s_Start = Turn;
		const int team = GetLocalPlayerTeamNumber();
		Vector p(0.0f, 0.0f, 0.0f);
		GetPosition(GetPlayerHandle(team), p);
		const float nx = p.x - 350.0f, nz = p.z + 350.0f;
		s_Nav = BuildObject("ibnav", team, Vector(nx, TerrainFindFloor(nx, nz), nz));
		for(int i = 0; i < 3; ++i)
		{
			const float x = p.x + 40.0f + 25.0f * i, z = p.z - 40.0f;
			s_Apc[i] = BuildObject("ivapc", team, Vector(x, TerrainFindFloor(x, z) + 20.0f, z));
		}
		VrvLog("TEST nav: team %d, nav %d at (%.0f, %.0f)", team, s_Nav, nx, nz);
	}
	if(s_Start < 0)
		return;
	const int t = Turn - s_Start;
	if(t == 3 * TPS)
		for(int i = 0; i < 3; ++i)
			Goto(s_Apc[i], s_Nav, 0);
	if((t <= 120 * TPS) && (t % (2 * TPS) == 0))
	{
		Vector n(0.0f, 0.0f, 0.0f);
		GetPosition(s_Nav, n);
		for(int i = 0; i < 3; ++i)
		{
			if(!IsAround(s_Apc[i]))
				continue;
			Vector q(0.0f, 0.0f, 0.0f);
			GetPosition(s_Apc[i], q);
			const Vector w = GetCurrentCommandWhere(s_Apc[i]);
			VrvLog("TEST nav %d t=%d: (%.0f, %.0f) agl %.0f to nav %.0f cmd %d who %d where (%.0f, %.0f) dep %d", i, t / TPS,
				q.x, q.z, q.y - TerrainFindFloor(q.x, q.z), sqrtf((q.x - n.x) * (q.x - n.x) + (q.z - n.z) * (q.z - n.z)),
				(int)GetCurrentCommand(s_Apc[i]), GetCurrentWho(s_Apc[i]), w.x, w.z, IsDeployed(s_Apc[i]) ? 1 : 0);
		}
	}
}

// varprobe: does a cfg's CreateInteger reset an interface variable that
// already exists? Sets vrv.orders.podseconds (made by vrv_heal_vars.cfg, 10
// by default) to 13, runs that cfg again and logs the value.
static inline void VrvTestVarProbe(int Turn, int TPS)
{
	static bool s_Done = false;
	if(s_Done || (Turn < 5 * TPS))
		return;
	s_Done = true;
	IFace_SetInteger("vrv.orders.podseconds", 13);
	const int before = IFace_GetInteger("vrv.orders.podseconds");
	IFace_Exec("vrv_heal_vars.cfg");
	VrvLog("TEST varprobe: before %d, after re-create %d", before, IFace_GetInteger("vrv.orders.podseconds"));
}

static inline void VrvTestScenario(int Turn, int TPS)
{
	{
		char which[32] = "";
		size_t size = 0;
		if((getenv_s(&size, which, sizeof(which), "VRV_SCENARIO") == 0) && !strcmp(which, "varprobe") && (TPS > 0))
		{
			VrvTestVarProbe(Turn, TPS);
			return;
		}
		if((getenv_s(&size, which, sizeof(which), "VRV_SCENARIO") == 0) && !strcmp(which, "raid") && !IsNetworkOn() && (TPS > 0))
		{
			VrvTestRaid(Turn, TPS);
			return;
		}
		if((getenv_s(&size, which, sizeof(which), "VRV_SCENARIO") == 0) && !strcmp(which, "nav") && !IsNetworkOn() && (TPS > 0))
		{
			VrvTestNav(Turn, TPS);
			return;
		}
	}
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
static inline void VrvTestBrain(int &) {}
static inline void VrvTestAip(char *, int) {}
#endif

#endif // VRV_TEST_HOOKS_H__
