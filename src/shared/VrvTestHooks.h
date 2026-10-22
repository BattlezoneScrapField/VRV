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
//   wreck classic wrecks dropped and thrown in front of the player, and a
//         spinning probe that shows which axes GetOmega uses.
//   hitflash  the VRV Screen effects: hits at several strengths and
//         colours, a repair pod and an ammo pod, every 6 s.
//   split three ISDF scouts held 30 m in front of the player, the left
//         across the view, the middle facing the player, the right facing
//         away: a look at a scout's mesh from three sides (the split wrecks'
//         mesh probe, docs/WRECK_SPLIT.md). 45 m apart (a blast throws a
//         neighbour 14 m away, which read as a second whole wreck). Four
//         waves, 8 s apart; each wave's scouts die 1, 3 and 5 s after it by
//         the player's hand (0.4, 1 and 2 hulls), so their wrecks split.
//   deathcam  one scout at a time 40 m ahead, seen by the scripted camera
//         from 18 m to its side; killed 2 s after it appears, by a light
//         blow (mostly a whole wreck) and a whole hull (mostly pieces) in
//         turn, a new one every 6 s, eight times: what a death leaves,
//         without a player flying the view.
//   pieces  every cut mesh's seven wreck pieces (vrv_piecelist.odf, RuntimeFx.h
//         ProjectWreckPieces) in a row 30 m in front of the player (b25 f75
//         b50 f50 b75 f25 m50 from the left), one mesh every 2 s, each set removed when the next is built: the game loads
//         every piece mesh once (a broken one crashes it).

#include <ScriptUtils.h>

#ifdef VRV_TEST_HOOKS
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <AiCmds.h>
#include "VrvLog.h"
#include "ClassicWrecks.h"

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

// wreck: classic wreck boxes (ClassicWrecks.cpp) in front of the player,
// a new set every 8 s. The first set has a probe turned a quarter about Y
// (its front is world +X) and spun about world X: its logged axes show
// whether GetOmega/SetOmega hold world axes (front stays put) or the model's
// own (right stays put). The others fall flat, fall tilted and are thrown
// sideways with a tumble, for a look at how the boxes meet the ground.
static inline void VrvTestWreck(int Turn, int TPS)
{
	static int s_First = -1, s_Sets = 0, s_Next = 0, s_ProbeTurn = 0;
	static Handle s_Probe = 0;
	if(s_First < 0)
		s_Next = (s_First = Turn) + 4 * TPS;
	if(s_Probe && (Turn - s_ProbeTurn <= 6) && IsAround(s_Probe))
	{
		Matrix m;
		GetPosition(s_Probe, m);
		const Vector w = GetOmega(s_Probe);
		VrvLog("TEST wreck probe tick %d: right (%.3f %.3f %.3f) up (%.3f %.3f %.3f) front (%.3f %.3f %.3f) omega (%.3f %.3f %.3f)",
			Turn - s_ProbeTurn, m.right.x, m.right.y, m.right.z, m.up.x, m.up.y, m.up.z, m.front.x, m.front.y, m.front.z, w.x, w.y, w.z);
	}
	if((Turn < s_Next) || (s_Sets >= 5))
		return;
	s_Next = Turn + 8 * TPS;
	++s_Sets;
	const char *const names[] = { "vrv_wreck_ivtank_vsr", "vrv_wreck_ivscout_vsr", "vrv_wreck_ivtank", "vrv_wreck_ivscout" };
	const char *odf = NULL;
	for(const char *name : names)
	{
		char file[64] = "";
		sprintf_s(file, "%s.odf", name);
		if(DoesFileExist(file)) { odf = name; break; }
	}
	if(!odf)
	{
		VrvLog("TEST wreck: no wreck ODF");
		s_Sets = 5;
		return;
	}
	Matrix pm;
	GetPosition(GetPlayerHandle(GetLocalPlayerTeamNumber()), pm);
	const float length = sqrtf(pm.front.x * pm.front.x + pm.front.z * pm.front.z);
	const Vector f = (length > 0.01f) ? Vector(pm.front.x / length, 0.0f, pm.front.z / length) : Vector(0.0f, 0.0f, 1.0f);
	const Vector r(f.z, 0.0f, -f.x), up(0.0f, 1.0f, 0.0f);
	auto at = [&](float Ahead, float Side, float Height) {
		const float x = pm.posit.x + f.x * Ahead + r.x * Side, z = pm.posit.z + f.z * Ahead + r.z * Side;
		return Vector(x, TerrainFindFloor(x, z) + Height, z);
	};
	auto build = [&](Matrix m, const Vector &Vel, const Vector &Omega) {
		const Handle h = BuildObject(odf, 0, m);
		SetPosition(h, m);
		SetVelocity(h, Vel);
		SetOmega(h, Omega);
		return h;
	};
	const float c = cosf(0.7f), s = sinf(0.7f);
	const Handle flat = build(Matrix(r, up, f, at(35.0f, 0.0f, 8.0f)), Vector(0.0f, 0.0f, 0.0f), Vector(0.0f, 0.0f, 0.0f));
	const Handle tilted = build(Matrix(Vector(r.x * c, s, r.z * c), Vector(-r.x * s, c, -r.z * s), f, at(35.0f, 14.0f, 6.0f)),
		Vector(0.0f, 0.0f, 0.0f), Vector(0.0f, 0.0f, 0.0f));
	const Handle thrown = build(Matrix(r, up, f, at(40.0f, -30.0f, 3.0f)), Vector(r.x * 14.0f, 3.0f, r.z * 14.0f), Vector(2.0f, 1.0f, 3.0f));
	if(s_Sets == 1)
	{
		// Far enough for its end to be heard as a distant rumble.
		build(Matrix(r, up, f, at(400.0f, 0.0f, 6.0f)), Vector(0.0f, 0.0f, 0.0f), Vector(0.0f, 0.0f, 0.0f));
		s_ProbeTurn = Turn;
		s_Probe = build(Matrix(Vector(0.0f, 0.0f, -1.0f), up, Vector(1.0f, 0.0f, 0.0f), at(45.0f, -15.0f, 30.0f)),
			Vector(0.0f, 0.0f, 0.0f), Vector(1.5f, 0.0f, 0.0f));
	}
	VrvLog("TEST wreck set %d: %s flat %d tilted %d thrown %d probe %d", s_Sets, odf, flat, tilted, thrown, s_Probe);
}

// hitflash: every 6 s a VRV Screen effect (UnitOrders::ScreenEffects) through
// its menu variables, for a look or a colour sample of the screen.
static inline void VrvTestHitFlash(int Turn, int TPS)
{
	static int s_First = -1;
	if(s_First < 0)
		s_First = Turn;
	const int t = Turn - s_First, cycle = t / (6 * TPS), phase = t % (6 * TPS);
	if(cycle >= 6)
		return;
	// Through UnitOrders::ScreenEffects and the VRV Screen variables: a hit
	// at 100 % red (the game's own), at 0 %, at 50 % in green; a service pod
	// (a big repair), an ammo pod (a big rearm); a hit at 100 % in blue.
	const Handle me = GetPlayerHandle();
	if(phase == 2 * TPS)
	{
		IFace_SetInteger("vrv.view.hitflash", (cycle == 1) ? 0 : (cycle == 2) ? 50 : 100);
		IFace_SetInteger("vrv.view.hitred", (cycle == 2 || cycle == 5) ? 0 : 255);
		IFace_SetInteger("vrv.view.hitgreen", (cycle == 2) ? 255 : 0);
		IFace_SetInteger("vrv.view.hitblue", (cycle == 5) ? 255 : 0);
		if(cycle == 3) SetCurHealth(me, GetMaxHealth(me) / 4);
		if(cycle == 4) SetCurAmmo(me, 0);
	}
	if(phase == 4 * TPS)
	{
		if((cycle <= 2) || (cycle == 5)) Damage(me, 300);
		if(cycle == 3) AddHealth(me, GetMaxHealth(me) / 2);
		if(cycle == 4) AddAmmo(me, GetMaxAmmo(me));
		VrvLog("TEST hitflash %d: %s, hit flash %d %%", cycle, (cycle == 3) ? "repair pod" : (cycle == 4) ? "ammo pod" : "hit",
			IFace_GetInteger("vrv.view.hitflash"));
	}
}

// names: whether a craft's name over it (SetObjectiveName) can carry a meter,
// a look for a shield's state: three enemy scouts held 40 m in front of the
// player, named with a bar meter, a percentage and a meter that runs down
// once a second.
static inline void VrvTestNames(int Turn, int TPS)
{
	static int s_First = -1, s_Left = 8;
	static Handle s_Unit[3];
	if(s_First < 0)
		s_First = Turn;
	if(Turn == s_First + 4 * TPS)
	{
		const char *odf = NULL;
		for(const char *name : { "fvscout_vsr", "fvscout", "ivscout_vsr", "ivscout" })
			if(DoesODFExist(name)) { odf = name; break; }
		Matrix pm;
		GetPosition(GetPlayerHandle(GetLocalPlayerTeamNumber()), pm);
		const float length = sqrtf(pm.front.x * pm.front.x + pm.front.z * pm.front.z);
		const Vector f = (length > 0.01f) ? Vector(pm.front.x / length, 0.0f, pm.front.z / length) : Vector(0.0f, 0.0f, 1.0f);
		const Vector r(f.z, 0.0f, -f.x);
		for(int i = 0; odf && (i < 3); ++i)
		{
			const float x = pm.posit.x + f.x * 40.0f + r.x * (i - 1) * 18.0f, z = pm.posit.z + f.z * 40.0f + r.z * (i - 1) * 18.0f;
			s_Unit[i] = BuildObject(odf, 2, Vector(x, TerrainFindFloor(x, z) + 3.0f, z));
			SetIndependence(s_Unit[i], 0);
			Stop(s_Unit[i], 1);
		}
		if(odf)
		{
			SetObjectiveName(s_Unit[0], "Scout [||||||||]");
			SetObjectiveName(s_Unit[2], "Scout 35%");
		}
		VrvLog("TEST names: %s %d %d %d", odf ? odf : "none", s_Unit[0], s_Unit[1], s_Unit[2]);
	}
	if((Turn > s_First + 4 * TPS) && ((Turn - s_First) % TPS == 0) && IsAround(s_Unit[1]))
	{
		char name[64] = "Scout [";
		for(int i = 0; i < 8; ++i) strcat_s(name, (i < s_Left) ? "|" : ".");
		strcat_s(name, "]");
		SetObjectiveName(s_Unit[1], name);
		VrvLog("TEST names: middle '%s', reads back '%s'", name, GetObjectiveName(s_Unit[1]));
		s_Left = (s_Left > 0) ? s_Left - 1 : 8;
	}
}

// shield: the shield's look (UnitOrders::ShieldShimmer). Two enemy craft
// held 35 m in front of the player, the left one turned across. Once a
// second: glints (vrv_shieldglint) on 14 points of the left one's hull box,
// and on the right one the test cloud vrv_shieldtest (30 glints, long along
// z), built on its handle on odd seconds and at its matrix on even ones, to
// see whether an explosion's particle spread turns with the craft.
static inline void VrvTestShield(int Turn, int TPS)
{
	static int s_First = -1, s_Next = 0, s_Step = 0;
	static Handle s_Unit[2];
	if(s_First < 0)
		s_Next = (s_First = Turn) + 4 * TPS;
	if((Turn < s_Next) || (s_Step > 40))
		return;
	s_Next = Turn + TPS;
	if(s_Step++ == 0)
	{
		const char *odf = NULL;
		for(const char *name : { "fvtank_vsr", "fvtank", "ivtank_vsr", "ivtank" })
			if(DoesODFExist(name)) { odf = name; break; }
		Matrix pm;
		GetPosition(GetPlayerHandle(GetLocalPlayerTeamNumber()), pm);
		const float length = sqrtf(pm.front.x * pm.front.x + pm.front.z * pm.front.z);
		const Vector f = (length > 0.01f) ? Vector(pm.front.x / length, 0.0f, pm.front.z / length) : Vector(0.0f, 0.0f, 1.0f);
		const Vector r(f.z, 0.0f, -f.x), up(0.0f, 1.0f, 0.0f);
		for(int i = 0; odf && (i < 2); ++i)
		{
			const float x = pm.posit.x + f.x * 35.0f + r.x * (i ? 12.0f : -12.0f), z = pm.posit.z + f.z * 35.0f + r.z * (i ? 12.0f : -12.0f);
			const Vector at(x, TerrainFindFloor(x, z) + 2.0f, z);
			// The left one across the view (its front along the player's right), the right one facing it.
			s_Unit[i] = BuildObject(odf, 2, i ? Matrix(r, up, f, at) : Matrix(Vector(-f.x, 0.0f, -f.z), up, r, at));
			SetIndependence(s_Unit[i], 0);
			Stop(s_Unit[i], 1);
		}
		VrvLog("TEST shield: %s %d %d", odf ? odf : "none", s_Unit[0], s_Unit[1]);
		return;
	}
	if(!IsAround(s_Unit[0]) || !IsAround(s_Unit[1]))
		return;
	char cfg[64] = "";
	GetObjInfo(s_Unit[0], Get_CFG, cfg);
	const vrv::wreck::Box &box = ClassicWreckBox(cfg);
	Matrix pose;
	GetPosition(s_Unit[0], pose);
	static const int kPOINTS[14] = { 0, 2, 6, 8, 18, 20, 24, 26, 4, 10, 12, 14, 16, 22 };
	for(const int index : kPOINTS)
	{
		const float sx = (float)(index % 3 - 1), sy = (float)((index / 3) % 3 - 1), sz = (float)(index / 9 - 1);
		const Vector local = vrv::wreck::Add(box.frame.posit, vrv::wreck::Rotate(box.frame, Vector(sx * box.half.x, sy * box.half.y, sz * box.half.z)));
		BuildExplosion("vrv_shieldglint", vrv::wreck::Add(pose.posit, vrv::wreck::Rotate(pose, local)));
	}
	if(s_Step & 1)
		BuildExplosion("vrv_shieldtest", s_Unit[1]);
	else
	{
		Matrix other;
		GetPosition(s_Unit[1], other);
		BuildExplosion("vrv_shieldtest", other);
	}
	VrvLog("TEST shield %d: box %.1f %.1f %.1f, test cloud %s", s_Step, box.half.x, box.half.y, box.half.z, (s_Step & 1) ? "on the handle" : "at the matrix");
}

// split: see the list at the top.
static inline void VrvTestSplit(int Turn, int TPS)
{
	static int s_First = -1;
	static Handle s_Units[3] = { 0, 0, 0 };
	if(s_First < 0)
	{
		s_First = Turn;
		// The kinds the map brought (their classes were read before VRV's
		// runtime files were mounted).
		size_t all = 0;
		GetAllGameObjectHandles(all, NULL);
		Handle *handles = new Handle[all + 1];
		char kinds[1024] = "";
		if(all && GetAllGameObjectHandles(all, handles))
			for(size_t k = 0; k < all; ++k)
			{
				char cfg[64] = "";
				if(!GetObjInfo(handles[k], Get_CFG, cfg) || strstr(kinds, cfg)) continue;
				if(strlen(kinds) + strlen(cfg) + 3 < sizeof(kinds)) { strcat_s(kinds, cfg); strcat_s(kinds, " "); }
			}
		delete[] handles;
		VrvLog("TEST split: kinds at the start: %s", kinds);
	}
	const int since = Turn - s_First - 4 * TPS, wave = since / (8 * TPS), at = since % (8 * TPS);
	if((since < 0) || (wave >= 4))
		return;
	const Handle me = GetPlayerHandle(GetLocalPlayerTeamNumber());
	for(int i = 0; i < 3; ++i)
		if((at == TPS + i * 2 * TPS) && IsAround(s_Units[i]))
		{
			// 0.4, 1 and 2 hulls: the first left with 0.3 of its hull first.
			static const float kBlows[3] = { 0.4f, 1.0f, 2.0f };
			const long hull = GetMaxHealth(s_Units[i]);
			if(i == 0) SetCurHealth(s_Units[i], (long)(0.3f * (float)hull));
			Damage(s_Units[i], me, (long)(kBlows[i] * (float)hull));
			VrvLog("TEST split: wave %d scout %d hit with %.1f hulls", wave, i, kBlows[i]);
		}
	if(at != 0)
		return;
	// VRV_SPLIT_ODF: the craft (ivscout by default).
	char pick[32] = "ivscout";
	size_t picked = 0;
	if((getenv_s(&picked, pick, sizeof(pick), "VRV_SPLIT_ODF") != 0) || !pick[0]) strcpy_s(pick, "ivscout");
	const char *odf = DoesODFExist(pick) ? pick : NULL;
	Matrix pm;
	GetPosition(GetPlayerHandle(GetLocalPlayerTeamNumber()), pm);
	const float length = sqrtf(pm.front.x * pm.front.x + pm.front.z * pm.front.z);
	const Vector f = (length > 0.01f) ? Vector(pm.front.x / length, 0.0f, pm.front.z / length) : Vector(0.0f, 0.0f, 1.0f);
	const Vector r(f.z, 0.0f, -f.x), up(0.0f, 1.0f, 0.0f), back(-f.x, 0.0f, -f.z), left(-r.x, 0.0f, -r.z);
	Handle units[3] = { 0, 0, 0 };
	for(int i = 0; odf && (i < 3); ++i)
	{
		const float x = pm.posit.x + f.x * 30.0f + r.x * (float)(i - 1) * 45.0f, z = pm.posit.z + f.z * 30.0f + r.z * (float)(i - 1) * 45.0f;
		const Vector at(x, TerrainFindFloor(x, z) + 3.0f, z);
		// Across (nose to the player's right), facing the player, facing away.
		const Matrix pose = (i == 0) ? Matrix(back, up, r, at) : (i == 1) ? Matrix(left, up, back, at) : Matrix(r, up, f, at);
		units[i] = BuildObject(odf, 2, pose);
		SetIndependence(units[i], 0);
		Stop(units[i], 1);
		s_Units[i] = units[i];
	}
	VrvLog("TEST split: wave %d %s %d %d %d", wave, odf ? odf : "none", units[0], units[1], units[2]);
}

// deathcam: see the list at the top.
static inline void VrvTestDeathCam(int Turn, int TPS)
{
	static int s_First = -1;
	static Handle s_Scout = 0, s_Eye = 0, s_Spot = 0;
	static Vector s_At(0.0f, 0.0f, 0.0f), s_F(0.0f, 0.0f, 1.0f), s_R(1.0f, 0.0f, 0.0f);
	static bool s_Camera = false;
	if(s_First < 0)
		s_First = Turn;
	const int since = Turn - s_First - 4 * TPS, round = since / (6 * TPS), at = since % (6 * TPS);
	if(since < 0)
		return;
	if(round >= 8)
	{
		if(s_Camera) { CameraFinish(); s_Camera = false; VrvLog("TEST deathcam: done"); }
		return;
	}
	if(at == 0)
	{
		// A scout 40 m ahead of where the player stood first, the camera's
		// eye 18 m to its side, 3 m up; both marks are nav beacons.
		if(!s_Eye)
		{
			Matrix pm;
			GetPosition(GetPlayerHandle(GetLocalPlayerTeamNumber()), pm);
			const float length = sqrtf(pm.front.x * pm.front.x + pm.front.z * pm.front.z);
			const Vector f = (length > 0.01f) ? Vector(pm.front.x / length, 0.0f, pm.front.z / length) : Vector(0.0f, 0.0f, 1.0f);
			const Vector r(f.z, 0.0f, -f.x);
			s_F = f;
			s_R = r;
			const float x = pm.posit.x + f.x * 40.0f, z = pm.posit.z + f.z * 40.0f;
			s_At = Vector(x, TerrainFindFloor(x, z) + 3.0f, z);
			const char *nav = DoesODFExist("ibnav") ? "ibnav" : "apcamr";
			s_Spot = BuildObject(nav, 0, s_At);
			const float ex = x - r.x * 18.0f, ez = z - r.z * 18.0f;
			s_Eye = BuildObject(nav, 0, Vector(ex, TerrainFindFloor(ex, ez) + 1.0f, ez));
			s_Camera = CameraReady();
			VrvLog("TEST deathcam: marks %s %d %d, camera %d", nav, s_Eye, s_Spot, s_Camera ? 1 : 0);
		}
		// Side on to the camera: its nose along the player's first heading.
		s_Scout = BuildObject("ivscout", 2, Matrix(s_R, Vector(0.0f, 1.0f, 0.0f), s_F, s_At));
		SetIndependence(s_Scout, 0);
		Stop(s_Scout, 1);
	}
	if(s_Camera && s_Eye && s_Spot)
		CameraObject(s_Eye, 0.0f, 300.0f, 0.0f, s_Spot);
	if((at == 2 * TPS) && IsAround(s_Scout))
	{
		// Even rounds a light blow (mostly a whole wreck), odd ones a hull.
		const float blow = (round & 1) ? 1.0f : 0.05f;
		const long hull = GetMaxHealth(s_Scout);
		SetCurHealth(s_Scout, (long)(0.02f * (float)hull));
		Damage(s_Scout, GetPlayerHandle(GetLocalPlayerTeamNumber()), (long)(blow * (float)hull) + 1);
		VrvLog("TEST deathcam: round %d, %.2f hulls", round, blow);
	}
}

// pieces: see the list at the top.
static inline void VrvTestPieces(int Turn, int TPS)
{
	static int s_First = -1, s_Next = 0, s_Count = -1;
	static Handle s_Built[7] = { 0, 0, 0, 0, 0, 0, 0 };
	if(s_First < 0)
		s_First = Turn;
	// VRV_PIECES=<wreck>: that wreck whole, then its pieces in the order
	// b50 f50 b25 m50 f25 b75 f75, side on, 8 m apart, held 8 s.
	char only[64] = "";
	size_t length = 0;
	if((getenv_s(&length, only, sizeof(only), "VRV_PIECES") == 0) && only[0])
	{
		if(Turn != s_First + 4 * TPS)
			return;
		Matrix pm;
		GetPosition(GetPlayerHandle(GetLocalPlayerTeamNumber()), pm);
		static const char *const kOrder[8] = { "", "_b50", "_f50", "_b25", "_m50", "_f25", "_b75", "_f75" };
		const Vector r(pm.front.z, 0.0f, -pm.front.x), up(0.0f, 1.0f, 0.0f), back(-pm.front.x, 0.0f, -pm.front.z);
		for(int k = 0; k < 8; ++k)
		{
			char odf[96];
			sprintf_s(odf, "%s%s", only, kOrder[k]);
			const float x = pm.posit.x + pm.front.x * 22.0f + r.x * (float)(k - 3.5f) * 6.0f, z = pm.posit.z + pm.front.z * 22.0f + r.z * (float)(k - 3.5f) * 6.0f;
			// Side on: the nose to the player's right.
			const Handle h = BuildObject(odf, 0, Matrix(back, up, r, Vector(x, TerrainFindFloor(x, z) + 1.5f, z)));
			VrvLog("TEST pieces: %s %s", odf, h ? "built" : "missing");
		}
		return;
	}
	if(s_Count < 0)
	{
		s_Count = 0;
		if(OpenODF("vrv_piecelist.odf"))
		{
			GetODFInt("vrv_piecelist.odf", "Pieces", "count", &s_Count, 0);
			CloseODF("vrv_piecelist.odf");
		}
		VrvLog("TEST pieces: %d cut meshes", s_Count);
	}
	if((Turn < s_First + 4 * TPS) || ((Turn - s_First) % (2 * TPS)) || (s_Next > s_Count))
		return;
	for(Handle &h : s_Built)
	{
		if(h && IsAround(h)) RemoveObject(h);
		h = 0;
	}
	if(s_Next == s_Count)
	{
		VrvLog("TEST pieces: every piece of %d meshes built", s_Count);
		++s_Next;
		return;
	}
	char key[16], stem[64] = "";
	sprintf_s(key, "stem%d", ++s_Next);
	if(OpenODF("vrv_piecelist.odf"))
	{
		GetODFString("vrv_piecelist.odf", "Pieces", key, sizeof(stem), stem, "");
		CloseODF("vrv_piecelist.odf");
	}
	Matrix pm;
	GetPosition(GetPlayerHandle(GetLocalPlayerTeamNumber()), pm);
	static const char *const kCodes[7] = { "b25", "f75", "b50", "f50", "b75", "f25", "m50" };
	int built = 0;
	for(int k = 0; stem[0] && (k < 7); ++k)
	{
		char odf[96];
		sprintf_s(odf, "%s%s", stem, kCodes[k]);
		const float x = pm.posit.x + pm.front.x * 30.0f + pm.right.x * (float)(k - 3) * 7.0f, z = pm.posit.z + pm.front.z * 30.0f + pm.right.z * (float)(k - 3) * 7.0f;
		s_Built[k] = BuildObject(odf, 0, Vector(x, TerrainFindFloor(x, z) + 2.0f, z));
		if(s_Built[k]) ++built;
	}
	VrvLog("TEST pieces: %d/%d %s: %d of 7 built", s_Next, s_Count, stem, built);
}

static inline void VrvTestScenario(int Turn, int TPS)
{
	{
		char which[32] = "";
		size_t size = 0;
		if((getenv_s(&size, which, sizeof(which), "VRV_SCENARIO") == 0) && !strcmp(which, "deathcam") && !IsNetworkOn() && (TPS > 0))
		{
			VrvTestDeathCam(Turn, TPS);
			return;
		}
		if((getenv_s(&size, which, sizeof(which), "VRV_SCENARIO") == 0) && !strcmp(which, "pieces") && !IsNetworkOn() && (TPS > 0))
		{
			VrvTestPieces(Turn, TPS);
			return;
		}
		if((getenv_s(&size, which, sizeof(which), "VRV_SCENARIO") == 0) && !strcmp(which, "split") && !IsNetworkOn() && (TPS > 0))
		{
			VrvTestSplit(Turn, TPS);
			return;
		}
		if((getenv_s(&size, which, sizeof(which), "VRV_SCENARIO") == 0) && !strcmp(which, "shield") && !IsNetworkOn() && (TPS > 0))
		{
			VrvTestShield(Turn, TPS);
			return;
		}
		if((getenv_s(&size, which, sizeof(which), "VRV_SCENARIO") == 0) && !strcmp(which, "names") && !IsNetworkOn() && (TPS > 0))
		{
			VrvTestNames(Turn, TPS);
			return;
		}
		if((getenv_s(&size, which, sizeof(which), "VRV_SCENARIO") == 0) && !strcmp(which, "hitflash") && !IsNetworkOn() && (TPS > 0))
		{
			VrvTestHitFlash(Turn, TPS);
			return;
		}
		if((getenv_s(&size, which, sizeof(which), "VRV_SCENARIO") == 0) && !strcmp(which, "wreck") && !IsNetworkOn() && (TPS > 0))
		{
			VrvTestWreck(Turn, TPS);
			return;
		}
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
