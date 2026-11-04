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
//   wave  explosion sound waves (ExplosionWave.h): an enemy craft at a time,
//         built round the player and killed 3 s later, one every 8 s: 150 m
//         on the left, 450 m on the right, 128 m behind on the left, a scout
//         from 330 m ahead driving at the player, and a tank 260 m ahead with
//         the player pushed at it at 40 m/s. VRV.log has each "TEST wave"
//         kill (with the wall clock, for a recording of the speakers) and the
//         "Wave:" line when its front arrives; done.txt in VRV_SIGNAL_DIR
//         when all are heard.
//   kill  each craft of VRV_KILL_ODF (default fvscav ivscav fvtank ivtank)
//         35 m ahead, the player's target, its hull to 60 % at 2 s and dead
//         at 4 s, one every 9 s: the target's bars and each wreck's fire.
//   doppler  a neutral craft carries a steady test tone past the camera at
//         80 m/s, once as an engine sound and once as ordnance audio. Then
//         a rocket craft attacks a temporary target to exercise real shots.
//   humiliation  the Announcer's Humiliation: the player's craft destroyed
//         by ownerless damage (speaks), its pilot the same way 2 s later (same
//         incident, silent), then a new tank lost to enemy AI fire (silent).
//   deploy  eight recycler vehicles round the map middle, turned away from
//         it; six get AutoDeploy, two the plain Deploy. VRV.log ends with a
//         PASS or FAIL for each AutoDeploy building facing the middle.

#include <ScriptUtils.h>

#ifdef VRV_TEST_HOOKS
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdio.h>
#include <sys/timeb.h>
#include <vector>
#include <AiCmds.h>
#include "VrvLog.h"
#include "ClassicWrecks.h"
#include "ExplosionWave.h"
#include "RecyclerDeploy.h"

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

// skyprobe: do the 2.0.185 sky commands the editor's Sun and Sky Colors
// windows send change the world (T-460)? Every 6 s one step, logged, for
// screenshots taken between them.
static inline void VrvTestSkyProbe(int Turn, int TPS)
{
	static const char *const kSTEPS[][3] = {
		{"sky.fogRange 30 80", "sky.fogColor 0 255 0", nullptr},
		{"sky.fogColor 255 0 255", "sky.color 255 0 0", nullptr},
		{"sky.fogRange 600 1000", "sky.ambientColor 255 0 0", nullptr},
		{"sky.ambientColor 0 0 255", "sun.color 255 255 0", nullptr},
		{"sun.angle 5", "sun.ambientcolor 0 255 0", nullptr},
		{"sun.angle 85", "sun.size 400", "sun.period 0"},
		{"sun.textureName coresun.tga", "sun.size 900", nullptr},
	};
	static int s_Step = 0;
	const int count = static_cast<int>(sizeof(kSTEPS) / sizeof(kSTEPS[0]));
	if(s_Step >= count || Turn < (s_Step + 1) * 6 * TPS)
		return;
	for(const char *command : kSTEPS[s_Step]) if(command)
	{
		IFace_ConsoleCmd(command);
		VrvLog("TEST skyprobe: step %d at turn %d: %s", s_Step + 1, Turn, command);
	}
	++s_Step;
}

// skysave: where does 2.0.185's sky.save write, and does sky.load bring the
// saved look back (T-460)? Magenta fog and a low sun are saved, then grey
// fog, then the saved file is loaded again; the integer variables the
// Sun window would bind are logged.
static inline void VrvTestSkySave(int Turn, int TPS)
{
	static const char *const kSTEPS[][3] = {
		{"sky.fogColor 255 0 255", "sky.fogRange 40 200", "sun.angle 10"},
		{"sky.save vrv_skyprobe", nullptr, nullptr},
		{"sky.fogColor 128 128 128", "sky.fogRange 600 1000", "sun.angle 80"},
		{"sky.load vrv_skyprobe", nullptr, nullptr},
	};
	static int s_Step = 0;
	const int count = static_cast<int>(sizeof(kSTEPS) / sizeof(kSTEPS[0]));
	if(s_Step >= count || Turn < (s_Step + 1) * 6 * TPS)
		return;
	if(!s_Step)
		VrvLog("TEST skysave: sun.distance %d, sky.height %d, sky.flags %d, stars.modulate %d", IFace_GetInteger("sun.distance"),
			IFace_GetInteger("sky.height"), IFace_GetInteger("sky.flags"), IFace_GetInteger("stars.modulate"));
	for(const char *command : kSTEPS[s_Step]) if(command)
	{
		IFace_ConsoleCmd(command);
		VrvLog("TEST skysave: step %d at turn %d: %s", s_Step + 1, Turn, command);
	}
	++s_Step;
}

// sunangle: what unit 2.0.185's sun.angle takes (T-460, T-466: a fast sun
// made the editor's slider many turns). A tall building 50 m ahead of the
// player, black ambient light so its shadow is plain, then one command every
// 6 s: a day of 24 hours round its hours, then a day of 4 hours at its noon
// and its sunrise (2 and 1 if the angle is the hour of the period's day; 2
// and 1 of a 24 h day would be night).
static inline void VrvTestSunAngle(int Turn, int TPS)
{
	static const char *const kANGLES[] = { "sun.period 24", "sun.angle 0", "sun.angle 6", "sun.angle 9", "sun.angle 12",
		"sun.angle 15", "sun.angle 18", "sun.angle 21", "sun.period 4", "sun.angle 2", "sun.angle 1" };
	static int s_Step = -1;
	const int count = static_cast<int>(sizeof(kANGLES) / sizeof(kANGLES[0]));
	if(s_Step >= count || Turn < (s_Step + 2) * 6 * TPS)
		return;
	if(s_Step < 0)
	{
		Vector p(0.0f, 0.0f, 0.0f), front(0.0f, 0.0f, 1.0f);
		GetPosition(GetPlayerHandle(), p);
		GetFront(GetPlayerHandle(), front);
		const float x = p.x + front.x * 50.0f, z = p.z + front.z * 50.0f;
		BuildObject("ibgtow", 0, Vector(x, TerrainFindFloor(x, z), z));
		for(const char *c : { "sky.ambientColor 40 40 40", "sun.color 255 255 255", "sky.fogRange 800 1000", "sky.visibilityRange 1000" }) IFace_ConsoleCmd(c);
		VrvLog("TEST sunangle: tower at (%.0f, %.0f), ambient black", x, z);
		++s_Step;
		return;
	}
	IFace_ConsoleCmd(kANGLES[s_Step]);
	VrvLog("TEST sunangle: step %d at turn %d: %s", s_Step + 1, Turn, kANGLES[s_Step]);
	++s_Step;
}

// editorui: VRV's Sun, Light & Fog and Weather windows in the real editor
// (T-460, T-453). Opens the editor (Ctrl+E's action; the editor cheat switched
// first if that did not open it), shows each window as its tab would and moves
// its variables as a slider would, every 4 s, for screenshots; the UI timer's
// bridge logs each command it sends ("Editor: ...").
static inline void VrvTestEditorUi(int Turn, int TPS)
{
	static int s_Step = 0;
	if(s_Step > 9 || Turn < (s_Step + 2) * 4 * TPS)
		return;
	const bool open = IFace_IsActive("EditMenu"), tabs = IFace_IsActive("VrvEditorTabs");
	VrvLog("TEST editorui: step %d at turn %d, editor %d, tabs %d, sun %d, air %d, weather %d", s_Step + 1, Turn, open, tabs,
		IFace_IsActive("VrvEditorSun"), IFace_IsActive("VrvEditorAir"), IFace_IsActive("VrvEditorWeather"));
	switch(s_Step++)
	{
	case 0: IFace_ConsoleCmd("mission.edit"); break;
	case 1: if(!open) { IFace_ConsoleCmd("game.cheat bzeditor"); IFace_ConsoleCmd("mission.edit"); } break;
	case 2:
		if(!tabs) break;
		IFace_SetInteger("editor.page", 11);
		for(const char *w : {"|EditHeight", "|EditColor", "|EditTexture", "|EditSky", "|EditFog"}) IFace_Deactivate(w);
		IFace_Activate("|VrvEditorSun");
		break;
	case 3:
		if(!tabs) break;
		IFace_SetInteger("vrv.editor.sun.angle", 8);
		IFace_SetInteger("vrv.editor.sun.green", 120);
		IFace_SetInteger("vrv.editor.sun.blue", 60);
		break;
	case 4:
		if(!tabs) break;
		IFace_SetInteger("editor.page", 12);
		IFace_Activate("|VrvEditorAir");
		break;
	case 5:
		if(!tabs) break;
		IFace_SetInteger("vrv.editor.fog.red", 255);
		IFace_SetInteger("vrv.editor.fog.green", 0);
		IFace_SetInteger("vrv.editor.fog.start", 50);
		IFace_SetInteger("vrv.editor.fog.end", 300);
		break;
	case 6:
		if(!tabs) break;
		IFace_SetInteger("editor.page", 15);
		IFace_Activate("|VrvEditorWeather");
		break;
	case 7:
		if(!tabs) break;
		IFace_SetInteger("vrv.editor.rain.cut", 900);
		IFace_SetInteger("vrv.editor.rain.min", 20);
		IFace_SetInteger("vrv.editor.rain.red", 120);
		IFace_SetInteger("vrv.editor.rain.green", 160);
		IFace_SetInteger("vrv.editor.rain.blue", 200);
		break;
	case 8:
		if(!tabs) break;
		IFace_SetInteger("vrv.editor.sprites.azim", 270);
		IFace_SetInteger("vrv.editor.sprites.elev", 45);
		IFace_SetInteger("vrv.editor.stars.distance", 1500);
		IFace_SetInteger("vrv.editor.sky.tilesize", 2);
		break;
	case 9: if(tabs) IFace_SetInteger("editor.page", 0); break;
	default: break;
	}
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

// kill: see the list at the top.
static inline void VrvTestKill(int Turn, int TPS)
{
	static int s_First = -1, s_Kind = 0, s_Kinds = 0;
	static Handle s_Unit = 0;
	static char s_List[8][32];
	if(s_First < 0)
	{
		s_First = Turn;
		char list[256] = "fvscav ivscav fvtank ivtank";
		size_t got = 0;
		if((getenv_s(&got, list, sizeof(list), "VRV_KILL_ODF") != 0) || !list[0]) strcpy_s(list, "fvscav ivscav fvtank ivtank");
		char *next = NULL;
		for(char *word = strtok_s(list, " ", &next); word && (s_Kinds < 8); word = strtok_s(NULL, " ", &next))
			strcpy_s(s_List[s_Kinds++], word);
	}
	const int since = Turn - s_First - 4 * TPS, round = since / (9 * TPS), at = since % (9 * TPS);
	if((since < 0) || (round >= s_Kinds))
		return;
	const Handle me = GetPlayerHandle(GetLocalPlayerTeamNumber());
	if(at == 0)
	{
		s_Kind = round;
		Matrix pm;
		GetPosition(me, pm);
		const float length = sqrtf(pm.front.x * pm.front.x + pm.front.z * pm.front.z);
		const Vector f = (length > 0.01f) ? Vector(pm.front.x / length, 0.0f, pm.front.z / length) : Vector(0.0f, 0.0f, 1.0f);
		const Vector r(f.z, 0.0f, -f.x), up(0.0f, 1.0f, 0.0f);
		const float x = pm.posit.x + f.x * 35.0f, z = pm.posit.z + f.z * 35.0f;
		const char *odf = s_List[s_Kind];
		s_Unit = DoesODFExist(odf) ? BuildObject(odf, 2, Matrix(r, up, f, Vector(x, TerrainFindFloor(x, z) + 2.0f, z))) : 0;
		if(s_Unit)
		{
			SetIndependence(s_Unit, 0);
			Stop(s_Unit, 1);
			SetUserTarget(s_Unit);
		}
		VrvLog("TEST kill: %s %d", odf, s_Unit);
	}
	if(!s_Unit || !IsAround(s_Unit))
		return;
	// Its hull down to 60 % at 2 s (the target's bars change), dead at 4 s:
	// its wreck burns for the next four.
	if((at == 2 * TPS) || (at == 4 * TPS))
	{
		const long hull = GetMaxHealth(s_Unit);
		Damage(s_Unit, me, (at == 2 * TPS) ? (long)(0.4f * (float)hull) : 10 * hull + 1);
		VrvLog("TEST kill: %s hit at %d s", s_List[s_Kind], at / TPS);
	}
}

// wave: see the list at the top.
static inline void VrvTestWave(int Turn, int TPS, bool Classic = false)
{
	static int s_First = -1;
	static Handle s_Unit = 0;
	if(s_First < 0)
	{
		s_First = Turn;
		if(Classic) {
			// Private reference evidence only: use the installed resource,
			// never redistribute the original game sound in the repository.
			for(const char *name : {"ordin_a.wav", "vrv_classic_pass.wav"}) {
				size_t length = 0;
				LoadFile(name, nullptr, length);
				if(!length || length > 4 * 1024 * 1024) continue;
				std::vector<char> bytes(length);
				if(!LoadFile(name, bytes.data(), length)) continue;
				char path[512] = ""; size_t size = 0; FILE *file = nullptr;
				if(getenv_s(&size, path, sizeof(path), "VRV_SIGNAL_DIR") == 0 && path[0] &&
					strcat_s(path, "\\") == 0 && strcat_s(path, name) == 0 && fopen_s(&file, path, "wb") == 0 && file) {
					fwrite(bytes.data(), 1, length, file); fclose(file);
					VrvLog("TEST classic blast: installed %s bytes %u", name, static_cast<unsigned>(length));
				}
			}
		}
	}
	const int kROUNDS = 5;
	const int since = Turn - s_First - 4 * TPS, round = since / (8 * TPS), at = since % (8 * TPS);
	if(since < 0)
		return;
	if(round >= kROUNDS)
	{
		if(since == kROUNDS * 8 * TPS + 2 * TPS)
		{
			VrvLog("TEST wave: done");
			char dir[512] = "";
			size_t size = 0;
			FILE *file = nullptr;
			if((getenv_s(&size, dir, sizeof(dir), "VRV_SIGNAL_DIR") == 0) && dir[0] && (strcat_s(dir, "\\done.txt") == 0) && (fopen_s(&file, dir, "w") == 0) && file)
				fclose(file);
		}
		return;
	}
	const Handle me = GetPlayerHandle(GetLocalPlayerTeamNumber());
	Matrix pm;
	GetPosition(me, pm);
	const float length = sqrtf(pm.front.x * pm.front.x + pm.front.z * pm.front.z);
	const Vector f = (length > 0.01f) ? Vector(pm.front.x / length, 0.0f, pm.front.z / length) : Vector(0.0f, 0.0f, 1.0f);
	const Vector r(f.z, 0.0f, -f.x), up(0.0f, 1.0f, 0.0f);
	// Ahead and right of the player, in metres.
	const float place[kROUNDS][2] = { { 0.0f, Classic ? -30.0f : -150.0f }, { 0.0f, 450.0f }, { -100.0f, -80.0f }, { 330.0f, 0.0f }, { 260.0f, 0.0f } };
	static Vector s_Push(0.0f, 0.0f, 0.0f);
	if(at == 0)
	{
		const float x = pm.posit.x + f.x * place[round][0] + r.x * place[round][1];
		const float z = pm.posit.z + f.z * place[round][0] + r.z * place[round][1];
		const char *odf = (round == 3) ? (DoesODFExist("fvscout") ? "fvscout" : "ivscout") : (DoesODFExist("fvtank") ? "fvtank" : "ivtank");
		const Vector back(-f.x, 0.0f, -f.z);
		s_Unit = BuildObject(odf, 2, Matrix(Vector(-r.x, 0.0f, -r.z), up, back, Vector(x, TerrainFindFloor(x, z) + 3.0f, z)));
		if(s_Unit)
		{
			SetIndependence(s_Unit, 0);
			// The scout drives at the player; the rest stay where they are.
			if(round == 3)
				Goto(s_Unit, me, 1);
			else
				Stop(s_Unit, 1);
		}
		s_Push = Vector(f.x * 40.0f, 0.0f, f.z * 40.0f);
		VrvLog("TEST wave: %s %d at %.0f m ahead, %.0f m right", odf, s_Unit, place[round][0], place[round][1]);
	}
	// The last round pushes the player at 40 m/s at the explosion, from half
	// a second before it until its front has passed.
	if((round == 4) && (at >= 5 * TPS / 2) && (at < 5 * TPS))
		SetVelocity(me, s_Push);
	if(!s_Unit || !IsAround(s_Unit))
		return;
	if(at == 3 * TPS)
	{
		Vector p(0.0f, 0.0f, 0.0f), camera(0.0f, 0.0f, 0.0f), dir(0.0f, 0.0f, 1.0f);
		GetPosition(s_Unit, p);
		GetCameraPosition(camera, dir);
		const Vector v = GetVelocity(s_Unit);
		const float dx = p.x - camera.x, dy = p.y - camera.y, dz = p.z - camera.z, d = sqrtf(dx * dx + dy * dy + dz * dz);
		// Wall clock (ms since 1970) to find the kill in a recording of the
		// speakers.
		__timeb64 clock;
		_ftime64_s(&clock);
		VrvLog("TEST wave: kill %d at t %.2f, wall %lld.%03u, %.0f m from the camera, its front due %.2f s later, craft %.1f m/s, player %.1f m/s",
			round, (float)GetTime(), (long long)clock.time, (unsigned)clock.millitm, d, d / 343.0f,
			sqrtf(v.x * v.x + v.y * v.y + v.z * v.z), sqrtf(GetVelocity(me).x * GetVelocity(me).x + GetVelocity(me).z * GetVelocity(me).z));
		Damage(s_Unit, me, 10 * GetMaxHealth(s_Unit) + 1);
	}
}

// Isolated native-weapon experiment. Only build.cmd test contains this code;
// it never changes weapon/mine definitions or consumes player craft ammo.
static inline void VrvTestMineFire(int Turn,int TPS)
{
	static Handle units[2]={};static int start=-1,lastSample=-1,attempts=0;
	if(GetCurWorld()!=0 || TPS<=0 || Turn<2*TPS) return;
	if(start<0)
	{
		start=Turn;Vector base(0,0,0);GetPosition(GetPlayerHandle(GetLocalPlayerTeamNumber()),base);
		for(int i=0;i<2;++i)
		{
			const float x=base.x+80.0f,z=base.z+80.0f+40.0f*i;
			units[i]=BuildObject(DoesODFExist("ivscout_vsr")?"ivscout_vsr":"ivscout",GetLocalPlayerTeamNumber(),Vector(x,TerrainFindFloor(x,z)+2,z));
			if(!units[i]) continue;
			GiveWeapon(units[i],3,i?"gmitsmin":"gproxmin");
			SetCurAmmo(units[i],GetMaxAmmo(units[i]));
			const float maximum=GetMaxLocalAmmo(units[i],3);
			if(maximum>0) SetCurLocalAmmo(units[i],maximum,3);
			SetGroup(units[i],0);Stop(units[i],0);
		}
	}
	const int elapsed=Turn-start;
	for(Handle h:units) if(h&&IsAround(h)) Stop(h,0);
	const bool fire=attempts<3&&elapsed>=(6+6*attempts)*TPS;
	if(fire) ++attempts;
	if(elapsed/TPS==lastSample&&!fire) return;
	lastSample=elapsed/TPS;
	for(int i=0;i<2;++i)
	{
		const Handle h=units[i];if(!h||!IsAround(h)) continue;
		const long mask=GetWeaponMask(h),ammo=GetCurAmmo(h);const float local=GetCurLocalAmmo(h,3);
		if(fire) {SetWeaponMask(h,1<<3);FireAt(h,0,false);SetWeaponMask(h,mask);}
		int mines=0;size_t count=0;GetAllGameObjectHandles(count,NULL);std::vector<Handle> objects(count);
		if(count&&GetAllGameObjectHandles(count,objects.data())) for(Handle object:objects) {
			char cfg[64]="";GetObjInfo(object,Get_CFG,cfg);
			if(!_stricmp(cfg,i?"mitsmin1":"proxmine")) ++mines;
		}
		char weapon[64]="";GetObjInfo(h,Get_Weapon3Config,weapon);
		char line[420];sprintf_s(line,"TEST minefire t=%d unit=%d fire=%d cfg=%s global=%ld/%ld->%ld local=%.3f/%.3f->%.3f mask=%ld->%ld cmd=%d mines=%d",
			lastSample,i,fire?1:0,weapon,ammo,GetMaxAmmo(h),GetCurAmmo(h),local,GetMaxLocalAmmo(h,3),GetCurLocalAmmo(h,3),mask,GetWeaponMask(h),GetCurrentCommand(h),mines);
		VrvLog("%s",line);
		char path[1100]="";size_t length=0;
		if(getenv_s(&length,path,sizeof(path),"VRV_MINE_PROBE_LOG")==0&&path[0]) {
			FILE* file=nullptr;if(fopen_s(&file,path,"a")==0&&file) {fprintf(file,"%s\n",line);fclose(file);}
		}
	}
}

// deploy: eight recycler vehicles (teams 5-12; 6 and 7 Scion) on a ring
// round the map middle, each turned off the middle by 100, -70, 160 or 35
// degrees. At 5 s 0 and 4 get the plain native Deploy, the others VRV's
// AutoDeploy (RecyclerDeploy.h). Each second every vehicle (the same handle
// once it is a building) is logged with its heading (0 = +z, 90 = +x) and
// height over the ground; at 45 s each AutoDeploy building facing the
// quarter turn toward the middle is a PASS.
// VRV_DEPLOY_ROTATE=1 (T-485): no AutoDeploy, every vehicle the plain
// Deploy, 1 to 3 get the team's Rotate Buildings 1-3 times before it (each
// adds a quarter turn). Rotation alone draws no artifacts; the giant flat
// triangles came only with the removed probe that copied the engine object.
static inline float VrvTestHeading(const Vector &Front) { return atan2f(Front.x, Front.z) * 57.29578f; }
static inline void VrvTestDeploy(int Turn, int TPS)
{
	enum { N = 8, TEAM0 = 5 };
	static Handle s_Vehicle[N];
	static int s_Quarter[N];
	static int s_Start = -1;
	if(GetCurWorld() != 0)
		return;
#if defined(VRV_PUBLIC_185)
	const Vector middle = vrv::recycler::MapMiddle();
	if(s_Start < 0)
	{
		if(Turn < 8 * TPS)
			return;
		s_Start = Turn;
		const float sizeX = GetTerrainMaxX() - GetTerrainMinX(), sizeZ = GetTerrainMaxZ() - GetTerrainMinZ();
		float radius = 0.225f * ((sizeX < sizeZ) ? sizeX : sizeZ);
		radius = (radius < 100.0f) ? 100.0f : ((radius > 400.0f) ? 400.0f : radius);
		const char *isdf = DoesODFExist("ivrecy_vsr") ? "ivrecy_vsr" : "ivrecy";
		const char *scion = DoesODFExist("fvrecy_vsr") ? "fvrecy_vsr" : "fvrecy";
		static const float kOff[N] = { 100.0f, -70.0f, 160.0f, 35.0f, 100.0f, -70.0f, 160.0f, 35.0f };
		for(int i = 0; i < N; ++i)
		{
			const float at = (20.0f + 45.0f * i) / 57.29578f, heading = (20.0f + 45.0f * i + 180.0f + kOff[i]) / 57.29578f;
			const float x = middle.x + radius * sinf(at), z = middle.z + radius * cosf(at);
			Matrix m;
			m.front = Vector(sinf(heading), 0.0f, cosf(heading));
			m.up = Vector(0.0f, 1.0f, 0.0f);
			m.right = Vector(cosf(heading), 0.0f, -sinf(heading));
			m.posit = Vector(x, TerrainFindFloor(x, z) + 1.0f, z);
			s_Vehicle[i] = BuildObject((i >= 6) ? scion : isdf, TEAM0 + i, m);
			s_Quarter[i] = -1;
		}
		VrvLog("TEST deploy: %s and %s, middle (%.0f, %.0f), bounds x %.0f..%.0f z %.0f..%.0f, ring %.0f m", isdf, scion, middle.x, middle.z,
			GetTerrainMinX(), GetTerrainMaxX(), GetTerrainMinZ(), GetTerrainMaxZ(), radius);
	}
	const int t = Turn - s_Start;
	char rotateMode[8] = "";
	size_t rotateSize = 0;
	const bool rotate = (getenv_s(&rotateSize, rotateMode, sizeof(rotateMode), "VRV_DEPLOY_ROTATE") == 0) && (rotateMode[0] == '1');
	if(rotate && !(t % TPS) && (t >= TPS) && (t <= 3 * TPS))
	{
		const int s = t / TPS;
		for(int i = 1; i <= 3; ++i)
		{
			const Handle h = s_Vehicle[i];
			if(!h || !IsAround(h) || (s < 4 - i))
				continue;
			Vector p(0.0f, 0.0f, 0.0f);
			GetPosition(h, p);
			SetCommand(h, CMD_BUILD_ROTATE, 0, 0, p);
			VrvLog("TEST deploy %d s=%d: rotate", i, s);
		}
	}
	if(t == 5 * TPS)
		for(int i = 0; i < N; ++i)
		{
			const Handle h = s_Vehicle[i];
			if(!h || !IsAround(h))
				continue;
			const bool plain = rotate || ((i % 4) == 0);
			s_Quarter[i] = vrv::recycler::MiddleQuarter(h);
			const int accepted = plain ? (SetCommand(h, CMD_DEPLOY, 0), 1) : vrv::recycler::Request(TEAM0 + i, std::vector<Handle>(1, h));
			VrvLog("TEST deploy %d order %s: accepted %d heading %.1f, middle quarter %d", i, plain ? "plain" : "vrv", accepted,
				VrvTestHeading(GetFront(h)), s_Quarter[i]);
		}
	if((t % TPS) || (t > 45 * TPS))
		return;
	int passed = 0, failed = 0;
	for(int i = 0; i < N; ++i)
	{
		const Handle h = s_Vehicle[i];
		if(!h || !IsAround(h))
			continue;
		Vector p(0.0f, 0.0f, 0.0f);
		GetPosition(h, p);
		const float heading = VrvTestHeading(GetFront(h));
		VrvLog("TEST deploy %d %s t=%d: cmd %d hdg %.1f agl %.2f", i, (rotate || !(i % 4)) ? "plain" : "vrv", t / TPS, (int)GetCurrentCommand(h), heading,
			p.y - TerrainFindFloor(p.x, p.z));
		if((t == 45 * TPS) && (i % 4) && !rotate)
		{
			float off = fmodf(heading - 90.0f * s_Quarter[i] + 540.0f, 360.0f) - 180.0f;
			const bool ok = (s_Quarter[i] >= 0) && (fabsf(off) < 1.0f);
			ok ? ++passed : ++failed;
			VrvLog("TEST deploy %d %s: faces %.1f, middle quarter %d", i, ok ? "PASS" : "FAIL", heading, s_Quarter[i]);
		}
	}
	if(t == 45 * TPS)
	{
		VrvLog("TEST deploy: %d PASS, %d FAIL", passed, failed);
		char dir[512] = "";
		size_t size = 0;
		FILE *file = nullptr;
		if((getenv_s(&size, dir, sizeof(dir), "VRV_SIGNAL_DIR") == 0) && dir[0] && (strcat_s(dir, "\\done.txt") == 0) && (fopen_s(&file, dir, "w") == 0) && file)
			fclose(file);
	}
#endif
}

static inline void VrvTestDoppler(int Turn, int TPS)
{
	static int first = -1, phase = -1;
	static Handle probe = 0, shooter = 0, target = 0;
	static DLLAudioHandle tone = 0;
	static Vector origin;
	static bool done = false;
	if(done || Turn < 4 * TPS) return;
	const Handle player = GetPlayerHandle(GetLocalPlayerTeamNumber());
	if(!player) return;
	if(first < 0) {
		first = Turn;
		GetPosition(player, origin);
		probe = BuildObject("ivscout", 0, Vector(origin.x - 240, origin.y + 25, origin.z + 35));
		VrvLog("TEST doppler: native channels %d, probe %d, 1500 Hz tone at 80 m/s", IFace_GetInteger("options.audio.channels3D"), probe);
	}
	const float elapsed = (Turn - first) / static_cast<float>(TPS);
	const int next = elapsed < 6 ? 0 : elapsed < 12 ? -1 : elapsed < 18 ? 1 : 2;
	if(next != phase) {
		if(tone) { StopAudio(tone); tone = 0; }
		phase = next;
		if((phase == 0 || phase == 1) && IsAround(probe)) {
			// Return within hearing range before starting the second sound:
			// the native API rejects a source that has already flown too far.
			Matrix pose;
			GetPosition(probe, pose);
			pose.posit = Vector(origin.x, origin.y + 25, origin.z + 35);
			SetPosition(probe, pose);
			tone = StartAudio3D("vrv_doppler_probe.wav", probe, phase == 0 ? AUDIO_CAT_ENGINE : AUDIO_CAT_ORDNANCE, true, false);
		}
		if(phase == 2) {
			const int team = GetLocalPlayerTeamNumber();
			const int enemy = VrvTestEnemy(team);
			shooter = BuildObject("ivrckt", team, Vector(origin.x - 100, origin.y + 3, origin.z));
			target = BuildObject("ibpgen", enemy, Vector(origin.x + 150, origin.y, origin.z));
			if(shooter && target) Attack(shooter, target, 1);
			VrvLog("TEST doppler: actual projectile stage, shooter %d target %d", shooter, target);
		}
	}
	if((phase == 0 || phase == 1) && IsAround(probe)) {
		const float x = -240 + 80 * (elapsed - (phase == 1 ? 12 : 0));
		const Vector at(origin.x + x, origin.y + 25, origin.z + 35);
		Matrix pose;
		GetPosition(probe, pose);
		pose.posit = at;
		SetPosition(probe, pose);
		SetVelocity(probe, Vector(80, 0, 0));
		if((Turn - first) % (TPS / 5 ? TPS / 5 : 1) == 0)
			VrvLog("TEST doppler: phase %d t %.2f x %.1f tone %d", phase, elapsed, x, tone);
	}
	if(elapsed >= 36) {
		if(tone) StopAudio(tone);
		for(Handle unit : {probe, shooter, target}) if(unit && IsAround(unit)) RemoveObject(unit);
		done = true;
		VrvLog("TEST doppler: done");
		char dir[512] = ""; size_t size = 0; FILE *file = nullptr;
		if((getenv_s(&size, dir, sizeof(dir), "VRV_SIGNAL_DIR") == 0) && dir[0] &&
			(strcat_s(dir, "\\done.txt") == 0) && (fopen_s(&file, dir, "w") == 0) && file) fclose(file);
	}
}

// T-552: the scavenger pickup sound and its side. A scrap piece under a
// scavenger 45 m to the camera's left and one under a scavenger 45 m to its
// right; every piece a scavenger takes is replaced where it stands, so the
// engine's own soundPickup (suck.wav) plays from a known side again and
// again. VRV.log has each pickup with its side, the scavenger's hold and the
// pan its position asks for (ExplosionWave.h), for a recording of the
// speakers made at the same time.
static inline void VrvTestSuck(int Turn, int TPS)
{
	static int first = -1, started[2] = {0, 0}, taken[2] = {0, 0}, held[2] = {0, 0};
	static Handle scav[2] = {0, 0}, scrap[2] = {0, 0};
	static Vector camera, dir, home[2];
	static bool done = false;
	if(done || (Turn < 4 * TPS)) return;
	const int team = GetLocalPlayerTeamNumber();
	if(first < 0)
	{
		first = Turn;
		GetCameraPosition(camera, dir);
		const float length = vrv::wave::Distance(dir.x, 0.0f, dir.z);
		const float rx = (length > 0.001f) ? (dir.z / length) : 1.0f;
		const float rz = (length > 0.001f) ? (-dir.x / length) : 0.0f;
		for(int i = 0; i < 2; ++i)
		{
			const float side = (i == 0) ? -45.0f : 45.0f;
			const float x = camera.x + rx * side, z = camera.z + rz * side;
			home[i] = Vector(x, TerrainFindFloor(x, z) + 1.0f, z);
			scav[i] = BuildObject("ivscav", team, home[i]);
			if(scav[i]) { Stop(scav[i], 1); scrap[i] = BuildObject("npscr1", 0, home[i]); started[i] = 1; }
			VrvLog("TEST suck: %s scavenger %d at (%.0f, %.0f), camera (%.0f, %.0f, facing %.2f %.2f)",
				(i == 0) ? "left" : "right", scav[i], home[i].x, home[i].z, camera.x, camera.z, dir.x, dir.z);
		}
	}
	for(int i = 0; i < 2; ++i)
	{
		if(!scav[i] || !IsAround(scav[i])) continue;
		// Keep it on its side: the scavenger AI would drive off to scrap of its own.
		Vector at;
		GetPosition(scav[i], at);
		const float off = vrv::wave::Distance(at.x - home[i].x, at.y - home[i].y, at.z - home[i].z);
		if(off > 6.0f)
		{
			Matrix pose;
			GetPosition(scav[i], pose);
			pose.posit = home[i];
			SetPosition(scav[i], pose);
			at = home[i];
			Stop(scav[i], 1);
		}
		held[i] = GetScavengerCurScrap(scav[i]);
		if(scrap[i] && IsAround(scrap[i])) continue;
		scrap[i] = 0;
		if(started[i])
		{
			++taken[i];
			const float pan = vrv::wave::Pan(dir.x, dir.z, at.x - camera.x, at.z - camera.z);
			VrvLog("TEST suck: %s pickup %d, hold %d, at (%.0f, %.0f), pan %.2f",
				(i == 0) ? "left" : "right", taken[i], held[i], at.x, at.z, pan);
		}
		started[i] = 1;
		scrap[i] = BuildObject("npscr1", 0, at);
	}
	if((Turn - first) >= 60 * TPS || (taken[0] >= 10 && taken[1] >= 10))
	{
		done = true;
		for(int i = 0; i < 2; ++i) for(Handle unit : {scav[i], scrap[i]}) if(unit && IsAround(unit)) RemoveObject(unit);
		VrvLog("TEST suck: done, %d left and %d right pickups, holds %d %d", taken[0], taken[1], held[0], held[1]);
		char signal[512] = ""; size_t size = 0; FILE *file = nullptr;
		if((getenv_s(&size, signal, sizeof(signal), "VRV_SIGNAL_DIR") == 0) && signal[0] &&
			(strcat_s(signal, "\\done.txt") == 0) && (fopen_s(&file, signal, "w") == 0) && file) fclose(file);
	}
}

// The Satellite overlay draws its routes from the engine's exported
// FindAiPath. This probe proves the returned AiPath layout (count at +0x8,
// XZ pairs at +0xc) against the real game before a player relies on it.
static inline void VrvTestPathProbe(int Turn)
{
	static bool ran = false;
	if(ran) return;
	ran = true;
	Vector camera(0, 0, 0), dir(0, 0, 0);
	GetCameraPosition(camera, dir);
	Vector start(camera.x, camera.y, camera.z);
	Vector goal(camera.x + 220.0f, 0.0f, camera.z + 140.0f);
	goal.y = TerrainFindFloor(goal.x, goal.z) + 1.0f;
	struct AiPathView { void *vtable; const char *name; int count; const float *points; int type; int stamp; };
	AiPath *path = FindAiPath(start, goal);
	const auto *view = reinterpret_cast<const AiPathView *>(path);
	VrvLog("TEST pathprobe: turn %d from (%.0f,%.0f) to (%.0f,%.0f), path %p, count %d, type %d",
		Turn, start.x, start.z, goal.x, goal.z, path, view ? view->count : -1, view ? view->type : -1);
	if(view && view->count >= 0 && view->count <= 4096 && view->points)
	{
		for(int i = 0; i < view->count && i < 12; ++i)
			VrvLog("TEST pathprobe: p%d (%.1f, %.1f)", i, view->points[i * 2], view->points[i * 2 + 1]);
	}
	if(path) FreeAiPath(path);
	VrvLog("TEST pathprobe: done");
	char signal[512] = ""; size_t size = 0; FILE *file = nullptr;
	if((getenv_s(&size, signal, sizeof(signal), "VRV_SIGNAL_DIR") == 0) && signal[0] &&
		(strcat_s(signal, "\\done.txt") == 0) && (fopen_s(&file, signal, "w") == 0) && file) fclose(file);
}

// Announcer Humiliation (T-641) in the real engine: at 4 s the player's craft
// dies to damage with no damager (the environment: lava, map damage), which
// must speak Humiliation; at 6 s its ejected pilot dies the same way, the same
// incident, which must not speak again. At 16 s the player is put into a new
// tank at low health and an enemy AI scout attacks it with its own weapons:
// that loss must not speak. VRV.log carries the Announcer trace when the
// profile's Announcer settings have trace=1.
static inline void VrvTestHumiliation(int Turn, int TPS)
{
	static int s_First = -1, s_Dead = -1;
	static Handle s_Ai = 0, s_Tank = 0;
	if(s_First < 0) s_First = Turn;
	const int at = Turn - s_First;
	const int team = GetLocalPlayerTeamNumber();
	const Handle me = GetPlayerHandle(team);
	if(at == 4 * TPS && me)
	{
		char cls[64] = "";
		GetObjInfo(me, Get_GOClass, cls);
		VrvLog("TEST humiliation: environment kill of player %d '%s' (person %d, craft %d, health %ld)", me, cls, IsPerson(me) ? 1 : 0, IsCraftButNotPerson(me) ? 1 : 0, GetCurHealth(me));
		Damage(me, 0, 10 * GetMaxHealth(me) + 1);
	}
	if(at == 6 * TPS && me && IsPerson(me))
	{
		VrvLog("TEST humiliation: environment kill of its pilot %d on foot", me);
		Damage(me, 0, 10 * GetMaxHealth(me) + 1);
	}
	if(at == 16 * TPS)
	{
		Matrix pm;
		GetPosition(me, pm);
		const float x = pm.posit.x + 25.0f, z = pm.posit.z;
		s_Tank = BuildObject(DoesODFExist("ivtank") ? "ivtank" : "fvtank", team, Vector(x, TerrainFindFloor(x, z) + 2.0f, z));
		if(s_Tank) { SetAsUser(s_Tank, team); SetCurHealth(s_Tank, GetMaxHealth(s_Tank) / 12 + 1); }
		const float ax = x - 45.0f;
		s_Ai = BuildObject(DoesODFExist("ivscout") ? "ivscout" : "fvscout", team == 2 ? 1 : 2, Vector(ax, TerrainFindFloor(ax, z) + 2.0f, z));
		if(s_Ai && s_Tank) { SetIndependence(s_Ai, 1); Attack(s_Ai, s_Tank, 1); }
		VrvLog("TEST humiliation: player now %d (tank %d, IsPlayer %d, health %ld), enemy AI %d attacks", GetPlayerHandle(team), s_Tank, s_Tank ? (IsPlayer(s_Tank) ? 1 : 0) : -1, s_Tank ? GetCurHealth(s_Tank) : -1, s_Ai);
	}
	if(at > 16 * TPS && s_Dead < 0 && s_Tank && (!IsAround(s_Tank) || GetCurHealth(s_Tank) <= 0))
	{
		s_Dead = at;
		VrvLog("TEST humiliation: tank %d lost to enemy AI fire at %d s", s_Tank, at / TPS);
	}
	if((s_Dead >= 0 && at == s_Dead + 4 * TPS) || (s_Dead < 0 && at == 80 * TPS))
	{
		VrvLog("TEST humiliation: done (AI kill %s)", s_Dead >= 0 ? "seen" : "not seen");
		char signal[512] = ""; size_t size = 0; FILE *file = nullptr;
		if((getenv_s(&size, signal, sizeof(signal), "VRV_SIGNAL_DIR") == 0) && signal[0] &&
			(strcat_s(signal, "\\done.txt") == 0) && (fopen_s(&file, signal, "w") == 0) && file) fclose(file);
	}
}

// Auto Target's pick (T-650) in the real engine. At 3 s an idle enemy tank
// 50 m ahead (A) and an idle enemy scavenger 25 m ahead (S): Auto Target must
// lock A (combat before support). At 5 s an enemy tank 140 m to the right (B)
// is ordered to attack a new wingman beside it (W). At 12 s the player's
// target is cleared: B, fighting, must win over A, nearer and ahead. At 18 s A
// and B die: S, support craft, is the one left. VRV.log: "TEST autotarget"
// lines with the handles and "Auto Target:" lines with each pick.
static inline void VrvTestAutoTarget(int Turn, int TPS)
{
	static int s_First = -1;
	static Handle s_A = 0, s_S = 0, s_B = 0, s_W = 0;
	if(s_First < 0) s_First = Turn;
	const int at = Turn - s_First;
	const int team = GetLocalPlayerTeamNumber();
	const int enemy = (team == 2) ? 1 : 2;
	const Handle me = GetPlayerHandle(team);
	if(!me) return;
	Matrix pm;
	GetPosition(me, pm);
	const float length = sqrtf(pm.front.x * pm.front.x + pm.front.z * pm.front.z);
	const Vector f = (length > 0.01f) ? Vector(pm.front.x / length, 0.0f, pm.front.z / length) : Vector(0.0f, 0.0f, 1.0f);
	const Vector r(f.z, 0.0f, -f.x);
	const char *tank = DoesODFExist("ivtank") ? "ivtank" : "fvtank";
	const char *scav = DoesODFExist("ivscav") ? "ivscav" : "fvscav";
	auto Place = [&](const char *odf, int t, float ahead, float right) {
		const float x = pm.posit.x + f.x * ahead + r.x * right, z = pm.posit.z + f.z * ahead + r.z * right;
		return BuildObject(odf, t, Vector(x, TerrainFindFloor(x, z) + 2.0f, z));
	};
	if(at == 3 * TPS)
	{
		s_A = Place(tank, enemy, 50.0f, 0.0f);
		s_S = Place(scav, enemy, 25.0f, -10.0f);
		// Idle for real: independence 0 alone still lets a tank shoot back.
		if(s_A) { SetIndependence(s_A, 0); Stop(s_A, 1); SetCurAmmo(s_A, 0); }
		if(s_S) { SetIndependence(s_S, 0); Stop(s_S, 1); }
		VrvLog("TEST autotarget: idle enemy tank A %d 50 m ahead, idle enemy scavenger S %d 25 m ahead", s_A, s_S);
	}
	if(at == 5 * TPS)
	{
		s_B = Place(tank, enemy, 0.0f, 140.0f);
		s_W = Place(tank, team, 15.0f, 140.0f);
		if(s_B && s_W) { SetIndependence(s_B, 1); Attack(s_B, s_W, 1); }
		VrvLog("TEST autotarget: enemy tank B %d 140 m right attacks wingman W %d", s_B, s_W);
	}
	if((at >= 3 * TPS) && (at <= 18 * TPS) && (at % TPS == 0))
	{
		// Who fights whom, as Auto Target sees it, once a second.
		const Handle list[5] = { me, s_A, s_S, s_B, s_W };
		const char *name[5] = { "player", "A", "S", "B", "W" };
		for(int i = 0; i < 5; ++i)
		{
			const Handle h = list[i];
			if(!h || !IsAround(h)) continue;
			const float shot = GetLastEnemyShot(h);
			VrvLog("TEST autotarget: %d s %s %d shot by %d %.1f s ago, aims at %d, ammo %ld", at / TPS, name[i], h, GetWhoShotMe(h),
				shot > 0.0f ? GetTime() - shot : -1.0f, GetTarget(h), GetCurAmmo(h));
		}
	}
	if(at == 12 * TPS)
	{
		VrvLog("TEST autotarget: target %d cleared (W hit by %d, %.1f s ago); B must be picked", GetUserTarget(team), s_W ? GetWhoShotMe(s_W) : 0,
			s_W ? GetTime() - GetLastEnemyShot(s_W) : -1.0f);
		SetUserTarget(team, 0);
	}
	if(at == 18 * TPS)
	{
		VrvLog("TEST autotarget: target %d; A and B die, S must be picked", GetUserTarget(team));
		if(s_A) Damage(s_A, 10 * GetMaxHealth(s_A) + 1);
		if(s_B) Damage(s_B, 10 * GetMaxHealth(s_B) + 1);
	}
	if(at == 24 * TPS)
	{
		VrvLog("TEST autotarget: done, target %d (A %d, S %d, B %d, W %d)", GetUserTarget(team), s_A, s_S, s_B, s_W);
		char signal[512] = ""; size_t size = 0; FILE *file = nullptr;
		if((getenv_s(&size, signal, sizeof(signal), "VRV_SIGNAL_DIR") == 0) && signal[0] &&
			(strcat_s(signal, "\\done.txt") == 0) && (fopen_s(&file, signal, "w") == 0) && file) fclose(file);
	}
}

static inline void VrvTestScenario(int Turn, int TPS)
{
	{
		char which[32] = "";
		size_t size = 0;
		if((getenv_s(&size, which, sizeof(which), "VRV_SCENARIO") == 0) && !strcmp(which, "autotarget") && !IsNetworkOn() && TPS > 0) {
			VrvTestAutoTarget(Turn, TPS);
			return;
		}
		if((getenv_s(&size, which, sizeof(which), "VRV_SCENARIO") == 0) && !strcmp(which, "humiliation") && !IsNetworkOn() && TPS > 0) {
			VrvTestHumiliation(Turn, TPS);
			return;
		}
		if((getenv_s(&size, which, sizeof(which), "VRV_SCENARIO") == 0) && !strcmp(which, "blast") && !IsNetworkOn() && TPS > 0) {
			VrvTestWave(Turn, TPS, true);
			return;
		}
		if((getenv_s(&size, which, sizeof(which), "VRV_SCENARIO") == 0) && !strcmp(which, "doppler") && !IsNetworkOn() && (TPS > 0)) {
			VrvTestDoppler(Turn, TPS);
			return;
		}
		if((getenv_s(&size, which, sizeof(which), "VRV_SCENARIO") == 0) && !strcmp(which, "suck") && !IsNetworkOn() && (TPS > 0)) {
			VrvTestSuck(Turn, TPS);
			return;
		}
		if((getenv_s(&size, which, sizeof(which), "VRV_SCENARIO") == 0) && !strcmp(which, "deploy") && !IsNetworkOn() && (TPS > 0))
		{
			VrvTestDeploy(Turn, TPS);
			return;
		}
		if((getenv_s(&size, which, sizeof(which), "VRV_SCENARIO") == 0) && !strcmp(which, "pathprobe") && !IsNetworkOn() && (TPS > 0))
		{
			VrvTestPathProbe(Turn);
			return;
		}
#if defined(VRV_PUBLIC_185)
		if((getenv_s(&size,which,sizeof(which),"VRV_SCENARIO")==0)&&!strcmp(which,"public185")&&!IsNetworkOn()&&TPS>0) {
			static bool ran=false;
			if(!ran && Turn>=0) {ran=true;Vrv185RunApiProbe();}
			return;
		}
#endif
		if((getenv_s(&size,which,sizeof(which),"VRV_SCENARIO")==0)&&!strcmp(which,"minefire")&&!IsNetworkOn()&&TPS>0)
		{
			VrvTestMineFire(Turn,TPS);
			return;
		}
		if((getenv_s(&size, which, sizeof(which), "VRV_SCENARIO") == 0) && !strcmp(which, "kill") && !IsNetworkOn() && (TPS > 0))
		{
			VrvTestKill(Turn, TPS);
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
		if((getenv_s(&size, which, sizeof(which), "VRV_SCENARIO") == 0) && !strcmp(which, "wave") && !IsNetworkOn() && (TPS > 0))
		{
			VrvTestWave(Turn, TPS);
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
		if((getenv_s(&size, which, sizeof(which), "VRV_SCENARIO") == 0) && !strcmp(which, "skyprobe") && !IsNetworkOn() && (TPS > 0))
		{
			VrvTestSkyProbe(Turn, TPS);
			return;
		}
		if((getenv_s(&size, which, sizeof(which), "VRV_SCENARIO") == 0) && !strcmp(which, "skysave") && !IsNetworkOn() && (TPS > 0))
		{
			VrvTestSkySave(Turn, TPS);
			return;
		}
		if((getenv_s(&size, which, sizeof(which), "VRV_SCENARIO") == 0) && !strcmp(which, "editorui") && !IsNetworkOn() && (TPS > 0))
		{
			VrvTestEditorUi(Turn, TPS);
			return;
		}
		if((getenv_s(&size, which, sizeof(which), "VRV_SCENARIO") == 0) && !strcmp(which, "sunangle") && !IsNetworkOn() && (TPS > 0))
		{
			VrvTestSunAngle(Turn, TPS);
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
