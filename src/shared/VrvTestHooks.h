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
//   weaponfx  two lines of craft fighting 60 m ahead, none dying: the weapon
//         effects (T-661); VRV_WEAPONFX_PAIRS makes it a big fight.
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

#include "Crosshair.h"
#include "DamageDirectionHost.h"
#include <ScriptUtils.h>

#ifdef VRV_TEST_HOOKS
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdio.h>
#include <sys/timeb.h>
#include <time.h>
#include <string>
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
// VRV_SCENARIO=campodlab (T-571): what moves the camera to another craft and back,
// without touching the player's craft. A tank drives past a power generator. 12 s
// each: nothing; SetCameraPosition every turn; the same after CameraReady; the
// same after CameraFinish. The harness takes pictures; the log has the camera.
static inline void VrvTestCamPodLab(int Turn, int TPS)
{
	static int first = -1, last = -1;
	static Handle tank = 0;
	static bool done = false;
	if(done || (Turn < 4 * TPS)) return;
	const Handle me = GetPlayerHandle();
	if(!me) return;
	if(first < 0)
	{
		first = Turn;
		Matrix pose;
		GetPosition(me, pose);
		const auto ahead = [&pose](float forward, float side) {
			Vector v(pose.posit.x + pose.front.x * forward + pose.right.x * side, 0.0f, pose.posit.z + pose.front.z * forward + pose.right.z * side);
			v.y = TerrainFindFloor(v.x, v.z);
			return v;
		};
		Vector at = ahead(60.0f, 30.0f);
		at.y += 1.0f;
		tank = BuildObject("ivtank", GetLocalPlayerTeamNumber(), at);
		Vector far = ahead(600.0f, 30.0f);
		if(tank) Goto(tank, far, 1);
		BuildObject("ibpgen", GetLocalPlayerTeamNumber(), ahead(160.0f, 45.0f));
	}
	const int step = (Turn - first) / (12 * TPS);
	if(step >= 5)
	{
		done = true;
		VrvLog("TEST campodlab: done");
		char signal[512] = ""; size_t size = 0; FILE *file = nullptr;
		if((getenv_s(&size, signal, sizeof(signal), "VRV_SIGNAL_DIR") == 0) && signal[0] &&
			(strcat_s(signal, "\\done.txt") == 0) && (fopen_s(&file, signal, "w") == 0) && file) fclose(file);
		return;
	}
	if(step != last)
	{
		last = step;
		bool result = true;
		if(step == 2) result = CameraReady();
		if(step == 3) result = CameraFinish();
		VrvLog("TEST campodlab: step %d, result %d", step, result ? 1 : 0);
	}
	if((step == 1 || step == 2) && tank && IsAround(tank))
	{
		Matrix pose;
		GetPosition(tank, pose);
		SetCameraPosition(Vector(pose.posit.x + pose.front.x * 1.5f, pose.posit.y + 2.0f + pose.front.y * 1.5f, pose.posit.z + pose.front.z * 1.5f), pose.front);
	}
	if((Turn - first) % (2 * TPS) == 0)
	{
		Vector camera, dir, t(0.0f, 0.0f, 0.0f), mine;
		GetCameraPosition(camera, dir);
		if(tank) GetPosition(tank, t);
		GetPosition(me, mine);
		VrvLog("TEST campodlab: step %d camera (%.1f %.1f %.1f) dir (%.2f %.2f %.2f) tank (%.1f %.1f %.1f) me (%.1f %.1f %.1f)", step,
			camera.x, camera.y, camera.z, dir.x, dir.y, dir.z, t.x, t.y, t.z, mine.x, mine.y, mine.z);
	}
}

// VRV_SCENARIO=campodwatch (T-571): the player in a camera pod, craft of several kinds
// driving past a power generator. Real presses of P and Shift+P through the driver
// (Run-T647.ps1, key-*.txt), one every 7 s; the craft nearest the camera is killed
// while watched; then the pilot gets out while watching. VRV_CAMPOD_END=deploy deploys
// the pod instead; VRV_CAMPOD_END=restart holds Space, taps Space, then restarts the
// mission while watching, and plays the whole scenario once more in the new mission.
static inline void VrvTestCamPodWatch(int Turn, int TPS)
{
	static int first = -1, sent = 0;
	static Handle pod = 0, tanks[6] = {0, 0, 0, 0, 0, 0};
	static bool done = false;
	if(done || (Turn < 4 * TPS)) return;
	const auto signal = [](const char *name) {
		char path[512] = ""; size_t size = 0; FILE *file = nullptr;
		if((getenv_s(&size, path, sizeof(path), "VRV_SIGNAL_DIR") == 0) && path[0] &&
			(strcat_s(path, "\\") == 0) && (strcat_s(path, name) == 0) && (strcat_s(path, ".txt") == 0) && (fopen_s(&file, path, "w") == 0) && file) fclose(file);
	};
	const int team = GetLocalPlayerTeamNumber();
	if(first < 0)
	{
		first = Turn;
		Matrix pose;
		GetPosition(GetPlayerHandle(), pose);
		const auto ahead = [&pose](float forward, float side) {
			Vector v(pose.posit.x + pose.front.x * forward + pose.right.x * side, 0.0f, pose.posit.z + pose.front.z * forward + pose.right.z * side);
			v.y = TerrainFindFloor(v.x, v.z) + 1.0f;
			return v;
		};
		const char *const kinds[6] = { "ivtank", "fvtank", "ivscout", "ivwalk", "ivrckt", "fvsent" };
		for(int i = 0; i < 6; ++i)
		{
			if(!DoesODFExist(kinds[i])) { VrvLog("TEST campodwatch: no %s", kinds[i]); continue; }
			tanks[i] = BuildObject(kinds[i], team, ahead(40.0f + 20.0f * i, -50.0f + 20.0f * i));
			if(tanks[i]) Goto(tanks[i], ahead(500.0f, -250.0f + 100.0f * i), 1);
		}
		BuildObject("ibpgen", team, ahead(160.0f, 45.0f));
		pod = BuildObject("ivcamr_vsr", team, ahead(0.0f, 12.0f));
		if(pod) SetAsUser(pod, team);
		char cls[64] = "";
		if(pod) GetObjInfo(pod, Get_GOClass, cls);
		VrvLog("TEST campodwatch: pod %d class %s, tanks %d %d %d", pod, cls, tanks[0], tanks[1], tanks[2]);
	}
	const int elapsed = (Turn - first) / TPS;
	const int step = elapsed / 7;
	if(step == sent || step == 0) return;
	sent = step;
	Vector camera, dir;
	GetCameraPosition(camera, dir);
	VrvLog("TEST campodwatch: step %d, player %d, camera (%.0f %.0f %.0f), turn %d, game %.1f s, clock %.1f s", step, GetPlayerHandle(), camera.x, camera.y, camera.z, Turn, GetTime(), static_cast<double>(clock()) / CLOCKS_PER_SEC);
	char end[16] = ""; size_t endSize = 0;
	if(getenv_s(&endSize, end, sizeof(end), "VRV_CAMPOD_END") != 0) end[0] = 0;
	switch(step)
	{
	case 1: signal("key-80-1"); break;
	case 2: signal("key-80-2"); break;
	case 3: signal("keys-16-80"); break;        // back to the first
	case 4: signal("key-80-3"); break;
	case 5: signal("key-80-4"); break;
	case 6: signal("key-80-5"); break;
	case 7: signal("key-80-6"); break;
	case 8: signal("key-80-7"); break;
	case 9:                                     // whatever is being watched dies; the view steps on by itself
	{
		Handle nearest = 0;
		float best = 1e9f;
		for(const Handle tank : tanks)
		{
			if(!tank || !IsAround(tank)) continue;
			const Vector at = GetPosition(tank);
			const float gap = (at.x - camera.x) * (at.x - camera.x) + (at.z - camera.z) * (at.z - camera.z);
			if(gap < best) { best = gap; nearest = tank; }
		}
		if(nearest) { Damage(nearest, 100000); VrvLog("TEST campodwatch: killed %d at %.0f m", nearest, sqrtf(best)); }
		break;
	}
	case 10:
		if(!strcmp(end, "restart")) { signal("key-32-1"); VrvLog("TEST campodwatch: space"); }
		break;
	case 11:
		if(!strcmp(end, "restart")) { signal("keytap-32-2"); VrvLog("TEST campodwatch: tap space"); }
		else if(!strcmp(end, "deploy")) { if(pod) Deploy(pod); VrvLog("TEST campodwatch: deploy"); }
		else { if(GetPlayerHandle()) EjectPilot(GetPlayerHandle()); VrvLog("TEST campodwatch: eject"); }
		break;
	case 13:
		if(!strcmp(end, "restart"))
		{
			VrvLog("TEST campodwatch: restart while watching");
			_putenv_s("VRV_CAMPOD_END", "");
			IFace_ConsoleCmd("mission.restart");
			signal("key-13-1");                 // the game asks first
			first = -1; sent = 0;               // in case the DLL stays loaded
			pod = 0;
			return;
		}
		signal("key-80-8");                     // no pod any more: nothing should happen
		break;
	case 15: done = true; VrvLog("TEST campodwatch: done"); signal("done"); break;
	default: break;
	}
}

// VRV_SCENARIO=damagecues (T-656): measured hits on the incoming damage cues through the
// production entry point, 12 s each, every half second, shares of the hull from the left
// and from the right: 1 % and 25 %, 1 % and 1 %, 5 % and 5 %, 25 % and 1 %. Then a real
// enemy tank on the left shoots at the player. The harness takes pictures.
static inline void VrvTestDamageCues(int Turn, int TPS)
{
	static int first = -1, sent = -1;
	static Handle left = 0, right = 0;
	static bool done = false;
	if(done || (Turn < 4 * TPS)) return;
	const Handle me = GetPlayerHandle();
	const int team = GetLocalPlayerTeamNumber();
	if(first < 0)
	{
		first = Turn;
		Matrix pose;
		GetPosition(me, pose);
		Vector a(pose.posit.x - pose.right.x * 90.0f, 0.0f, pose.posit.z - pose.right.z * 90.0f);
		Vector b(pose.posit.x + pose.right.x * 90.0f, 0.0f, pose.posit.z + pose.right.z * 90.0f);
		a.y = TerrainFindFloor(a.x, a.z) + 1.0f;
		b.y = TerrainFindFloor(b.x, b.z) + 1.0f;
		left = BuildObject("ivtank", team, a);
		right = BuildObject("ivtank", team, b);
		VrvLog("TEST damagecues: hull %ld, left %d, right %d", GetMaxHealth(me), left, right);
	}
	static const float shares[4][2] = { { .01f, .25f }, { .01f, .01f }, { .05f, .05f }, { .25f, .01f } };
	const int phase = ((Turn - first) / TPS) / 12;
	if(phase != sent)
	{
		sent = phase;
		VrvLog("TEST damagecues: phase %d, clock %.1f s, hull %ld", phase, static_cast<double>(clock()) / CLOCKS_PER_SEC, GetCurHealth(me));
		if(phase == 4 && left)
		{
			SetTeamNum(left, team == 5 ? 6 : 5);
			Attack(left, me, 1);
		}
		if(phase == 6)
		{
			done = true;
			VrvLog("TEST damagecues: done");
			char path[512] = ""; size_t length = 0; FILE *file = nullptr;
			if((getenv_s(&length, path, sizeof(path), "VRV_SIGNAL_DIR") == 0) && path[0] &&
				(strcat_s(path, "\\done.txt") == 0) && (fopen_s(&file, path, "w") == 0) && file) fclose(file);
		}
	}
	if(phase < 4 && TPS > 1 && ((Turn - first) % (TPS / 2)) == 0)
	{
		const float hull = static_cast<float>(GetMaxHealth(me));
		vrv::damagedirection::ObserveDamage(0, me, left, 0, shares[phase][0] * hull);
		vrv::damagedirection::ObserveDamage(0, me, right, 0, shares[phase][1] * hull);
	}
}

// VRV_SCENARIO=autobuildopen (T-660): a recycler of the player's team on the map, with
// the scrap at 40 of 40 and AutoBuild at Cap on the recycler's scout, as the owner had
// it. The first builds should be two scavengers, and the scout after that once the
// scrap is full again. VRV_AUTOBUILD_OFF=1 turns Cap off: no build at all.
static inline void VrvTestAutoBuildOpen(int Turn, int TPS)
{
	static int first = -1, sent = 0;
	static bool done = false;
	if(done || (Turn < 4 * TPS)) return;
	const int team = GetLocalPlayerTeamNumber();
	char off[8] = ""; size_t size = 0;
	const bool capOff = (getenv_s(&size, off, sizeof(off), "VRV_AUTOBUILD_OFF") == 0) && off[0];
	if(first < 0)
	{
		first = Turn;
		Matrix pose;
		GetPosition(GetPlayerHandle(), pose);
		Vector at(pose.posit.x + pose.front.x * 70.0f, 0.0f, pose.posit.z + pose.front.z * 70.0f);
		at.y = TerrainFindFloor(at.x, at.z);
		const char *const odf = DoesODFExist("ibrecy_vsr") ? "ibrecy_vsr" : "ibrecy";
		const Handle recycler = BuildObject(odf, team, at);
		IFace_ConsoleCmd("game.cheat bzfree");  // the sandbox map builds for free: builds cost scrap here
		SetMaxScrap(static_cast<TeamNum>(team), 40);
		SetScrap(static_cast<TeamNum>(team), 40);
		IFace_SetInteger("vrv.orders.buildpriority", capOff ? 0 : 1);
		IFace_SetInteger("vrv.orders.buildrecycleritem", 2);
		VrvLog("TEST autobuildopen: recycler %d %s, cap %s", recycler, odf, capOff ? "off" : "on");
	}
	const int step = (Turn - first) / (5 * TPS);
	if(step == sent) return;
	sent = step;
	int scavengers = 0, others = 0;
	size_t count = 0;
	GetAllGameObjectHandles(count, nullptr);
	std::vector<Handle> all(count);
	if(count && GetAllGameObjectHandles(count, all.data()))
		for(const Handle h : all)
		{
			if(!IsAround(h) || GetTeamNum(h) != team || !IsCraftButNotPerson(h) || h == GetPlayerHandle()) continue;
			char cls[64] = "";
			GetObjInfo(h, Get_GOClass, cls);
			if(!_stricmp(cls, "CLASS_SCAVENGER") || !_stricmp(cls, "CLASS_SCAVENGERH")) ++scavengers;
			else if(_stricmp(cls, "CLASS_RECYCLERVEHICLE")) ++others;
		}
	VrvLog("TEST autobuildopen: %d s, scrap %d/%d, scavengers %d, other craft %d", (Turn - first) / TPS, GetScrap(team), GetMaxScrap(team), scavengers, others);
	if((step % 4) == 0) SetScrap(static_cast<TeamNum>(team), 40);  // full again: the capped unit's turn
	if(step == 24)
	{
		done = true;
		VrvLog("TEST autobuildopen: done");
		char path[512] = ""; size_t length = 0; FILE *file = nullptr;
		if((getenv_s(&length, path, sizeof(path), "VRV_SIGNAL_DIR") == 0) && path[0] &&
			(strcat_s(path, "\\done.txt") == 0) && (fopen_s(&file, path, "w") == 0) && file) fclose(file);
	}
}

// VRV_SCENARIO=radarline (T-570): the player's craft on the ground, then held 40 m
// up, then 400 m up (further than the radar reaches), then let down again, 14 s
// each. The harness takes pictures of the cockpit radar along the way.
static inline void VrvTestRadarLine(int Turn, int TPS)
{
	static int first = -1, last = -1;
	static bool done = false;
	if(done || (Turn < 4 * TPS)) return;
	const Handle me = GetPlayerHandle();
	if(!me) return;
	if(first < 0) first = Turn;
	const int step = (Turn - first) / (14 * TPS);
	static const float kHEIGHT[] = {0.0f, 40.0f, 400.0f, 0.0f};
	if(step >= 4)
	{
		done = true;
		VrvLog("TEST radarline: done");
		char signal[512] = ""; size_t size = 0; FILE *file = nullptr;
		if((getenv_s(&size, signal, sizeof(signal), "VRV_SIGNAL_DIR") == 0) && signal[0] &&
			(strcat_s(signal, "\\done.txt") == 0) && (fopen_s(&file, signal, "w") == 0) && file) fclose(file);
		return;
	}
	const float height = kHEIGHT[step];
	if(height > 0.0f)
	{
		Matrix pose;
		GetPosition(me, pose);
		pose.posit.y = TerrainFindFloor(pose.posit.x, pose.posit.z) + height;
		SetPosition(me, pose);
		SetVelocity(me, Vector(0.0f, 0.0f, 0.0f));
	}
	if(step != last)
	{
		last = step;
		Vector at;
		GetPosition(me, at);
		VrvLog("TEST radarline: step %d, asked %.0f m, at y %.1f, floor %.1f", step, height, at.y, TerrainFindFloor(at.x, at.z));
	}
}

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
		char only[16] = ""; size_t onlySize = 0;
		getenv_s(&onlySize, only, sizeof(only), "VRV_SUCK_SIDE");
		for(int i = 0; i < 2; ++i)
		{
			if((!strcmp(only, "left") && i == 1) || (!strcmp(only, "right") && i == 0)) continue;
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
		if(held[i] >= 15) SetScavengerCurScrap(scav[i], 0);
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

// VRV_SCENARIO=weapons (T-648), on the flat, empty vrv_new_blank.bzn: an enemy
// tank T 150 m to the right attacks a jinking scout S of the player's team 100 m
// ahead of it; at 15 s the scout stands, at 23 s the tank is low on ammo. Each
// second VRV.log has T's weapon mask, its ammo and the scout's speed: cannon and
// guns linked on the scout, and fewer ammo weapons when ammo runs low. The tank
// is ivtank_vsr: that map's "player" kind derives from ivtank, which the game
// makes before VRV's files are mounted (WeaponChoice.h).
static inline void VrvTestWeapons(int Turn, int TPS)
{
	static int s_First = -1;
	static Handle s_T = 0, s_S = 0;
	static Vector s_Base(0.0f, 0.0f, 0.0f), s_Side(1.0f, 0.0f, 0.0f);
	if(s_First < 0) s_First = Turn;
	const int at = Turn - s_First;
	const int team = GetLocalPlayerTeamNumber();
	const int enemy = (team == 2) ? 1 : 2;
	const Handle me = GetPlayerHandle(team);
	if(!me) return;
	if(at == 3 * TPS)
	{
		Matrix pm;
		GetPosition(me, pm);
		const float length = sqrtf(pm.front.x * pm.front.x + pm.front.z * pm.front.z);
		const Vector f = (length > 0.01f) ? Vector(pm.front.x / length, 0.0f, pm.front.z / length) : Vector(0.0f, 0.0f, 1.0f);
		const Vector r(f.z, 0.0f, -f.x);
		auto Place = [&](const char *odf, int t, float ahead, float right) {
			const float x = pm.posit.x + f.x * ahead + r.x * right, z = pm.posit.z + f.z * ahead + r.z * right;
			return BuildObject(odf, t, Vector(x, TerrainFindFloor(x, z) + 2.0f, z));
		};
		s_T = Place("ivtank_vsr", enemy, 0.0f, 150.0f);
		s_S = Place("fvscout", team, 100.0f, 150.0f);
		s_Side = r;
		s_Base = Vector(pm.posit.x + f.x * 100.0f + r.x * 150.0f, 0.0f, pm.posit.z + f.z * 100.0f + r.z * 150.0f);
		if(s_S) { SetMaxHealth(s_S, 60000); SetCurHealth(s_S, 60000); SetIndependence(s_S, 0); }
		if(s_T) { SetMaxHealth(s_T, 60000); SetCurHealth(s_T, 60000); SetIndependence(s_T, 0); Attack(s_T, s_S, 1); }
		char w[5][64];
		GetObjInfo(s_T, Get_Weapon0Config, w[0]); GetObjInfo(s_T, Get_Weapon1Config, w[1]); GetObjInfo(s_T, Get_Weapon2Config, w[2]);
		GetObjInfo(s_T, Get_Weapon3Config, w[3]); GetObjInfo(s_T, Get_Weapon4Config, w[4]);
		VrvLog("TEST weapons: enemy ivtank_vsr T %d (%s|%s|%s|%s|%s, mask %ld) attacks scout S %d of team %d, 100 m",
			s_T, w[0], w[1], w[2], w[3], w[4], s_T ? GetWeaponMask(s_T) : -1L, s_S, team);
	}
	if(!s_T || !s_S || !IsAround(s_T) || !IsAround(s_S)) return;
	if(at > 3 * TPS && at < 15 * TPS && (at % (3 * TPS)) == TPS)
	{
		// Across the tank's line of fire, 50 m each way.
		const float side = ((at / (3 * TPS)) % 2) ? 50.0f : -50.0f;
		const float x = s_Base.x + s_Side.x * side, z = s_Base.z + s_Side.z * side;
		Goto(s_S, Vector(x, TerrainFindFloor(x, z), z), 1);
	}
	if(at == 15 * TPS) { Stop(s_S, 1); SetCurAmmo(s_T, GetMaxAmmo(s_T)); VrvLog("TEST weapons: the scout stands, T's ammo full"); }
	if(at == 23 * TPS) { SetCurAmmo(s_T, GetMaxAmmo(s_T) * 27 / 100); VrvLog("TEST weapons: T low on ammo (%ld)", GetCurAmmo(s_T)); }
	if(at > 3 * TPS && at <= 31 * TPS && (at % TPS) == 0)
	{
		Vector t, s;
		GetPosition(s_T, t);
		GetPosition(s_S, s);
		const Vector v = GetVelocity(s_S);
		const float dx = s.x - t.x, dz = s.z - t.z;
		VrvLog("TEST weapons: %d s T mask %ld ammo %ld/%ld target %d, S %.0f m %.1f m/s mask %ld", at / TPS, GetWeaponMask(s_T),
			GetCurAmmo(s_T), GetMaxAmmo(s_T), GetTarget(s_T), sqrtf(dx * dx + dz * dz), sqrtf(v.x * v.x + v.z * v.z), GetWeaponMask(s_S));
	}
	if(at == 32 * TPS)
	{
		VrvLog("TEST weapons: done");
		char signal[512] = ""; size_t size = 0; FILE *file = nullptr;
		if((getenv_s(&size, signal, sizeof(signal), "VRV_SIGNAL_DIR") == 0) && signal[0] &&
			(strcat_s(signal, "\\done.txt") == 0) && (fopen_s(&file, signal, "w") == 0) && file) fclose(file);
	}
}

// VRV_SCENARIO=weaponfx (T-661), on the flat, empty vrv_new_blank.bzn: weapon
// effects to look at. A line of the player's craft (ISDF) and a line of enemy
// craft (Scion) 30 m ahead and on, 28 m apart across the view, each attacking the
// one facing it; none dies (their hulls and ammo are kept full) and none moves
// (held where it was built, as the player is), so flashes, trails and hits go on
// for 30 s in the same place each run. VRV_WEAPONFX_PAIRS (default 5, at most 40) makes it a
// big fight for the frame rate: the engine's frame rate shows (vid.framerate)
// from 4 s. VRV_WEAPON_FX_OFF set: the game's own effects, for the "before".
// done.txt in VRV_SIGNAL_DIR at 34 s.
static inline void VrvTestWeaponFx(int Turn, int TPS)
{
	static const char *const kOurs[] = { "ivtank", "ivmisl", "ivrckt", "ivscout", "ivatank" };
	static const char *const kTheirs[] = { "fvtank", "fvsent", "fvarch", "fvscout", "fvatank" };
	static int s_First = -1, s_Pairs = 5;
	static Handle s_Ours[40] = {}, s_Theirs[40] = {};
	static Vector s_At[80];
	static Matrix s_Me;
	if(s_First < 0)
	{
		s_First = Turn;
		char text[16] = ""; size_t size = 0;
		if((getenv_s(&size, text, sizeof(text), "VRV_WEAPONFX_PAIRS") == 0) && text[0]) s_Pairs = atoi(text);
		if(s_Pairs < 1) s_Pairs = 1;
		if(s_Pairs > 40) s_Pairs = 40;
	}
	const int at = Turn - s_First;
	const int team = GetLocalPlayerTeamNumber();
	const int enemy = (team == 2) ? 1 : 2;
	const Handle me = GetPlayerHandle(team);
	if(!me) return;
	if(at == 3 * TPS)
	{
		Matrix pm;
		GetPosition(me, pm);
		const float length = sqrtf(pm.front.x * pm.front.x + pm.front.z * pm.front.z);
		const Vector f = (length > 0.01f) ? Vector(pm.front.x / length, 0.0f, pm.front.z / length) : Vector(0.0f, 0.0f, 1.0f);
		const Vector r(f.z, 0.0f, -f.x);
		auto Place = [&](const char *odf, int t, float ahead, float right) {
			const float x = pm.posit.x + f.x * ahead + r.x * right, z = pm.posit.z + f.z * ahead + r.z * right;
			return BuildObject(odf, t, Vector(x, TerrainFindFloor(x, z) + 2.0f, z));
		};
		// Pairs 7 m apart going away, each five 40 m further on.
		// VRV_WEAPONFX_OURS / VRV_WEAPONFX_THEIRS: one kind for the whole side
		// (T-663: ivscout, the minigun's shots).
		char ours[32] = "", theirs[32] = ""; size_t kindSize = 0;
		if(getenv_s(&kindSize, ours, sizeof(ours), "VRV_WEAPONFX_OURS") != 0) ours[0] = 0;
		if(getenv_s(&kindSize, theirs, sizeof(theirs), "VRV_WEAPONFX_THEIRS") != 0) theirs[0] = 0;
		s_Me = pm;
		for(int i = 0; i < s_Pairs; ++i)
		{
			const float ahead = 30.0f + 7.0f * (i % 5) + 40.0f * (i / 5);
			s_Ours[i] = Place(ours[0] ? ours : kOurs[i % 5], team, ahead, -14.0f);
			s_Theirs[i] = Place(theirs[0] ? theirs : kTheirs[i % 5], enemy, ahead, 14.0f);
			if(s_Ours[i]) GetPosition(s_Ours[i], s_At[2 * i]);
			if(s_Theirs[i]) GetPosition(s_Theirs[i], s_At[2 * i + 1]);
		}
		for(int i = 0; i < s_Pairs; ++i)
		{
			for(Handle h : { s_Ours[i], s_Theirs[i] })
				if(h) { SetMaxHealth(h, 60000); SetCurHealth(h, 60000); SetIndependence(h, 0); }
			if(s_Ours[i] && s_Theirs[i]) { Attack(s_Ours[i], s_Theirs[i], 1); Attack(s_Theirs[i], s_Ours[i], 1); }
		}
		char off[8] = ""; size_t offSize = 0;
		const bool fxOff = (getenv_s(&offSize, off, sizeof(off), "VRV_WEAPON_FX_OFF") == 0) && offSize > 1;
		VrvLog("TEST weaponfx: %d pairs, weapon effects %s", s_Pairs, fxOff ? "off (the game's own)" : "on");
	}
	if(at == 4 * TPS) IFace_ConsoleCmd("vid.framerate");
	if(at > 3 * TPS && at < 34 * TPS)
	{
		// Only the player is held. VRV_WEAPONFX_HOLD set: the craft too, each turns to aim but
		// stays where it was built. Not for looks at the shooting (T-674, measured): nailed down,
		// a craft whose AI wants to move sits at full throttle and hardly fires (ISDF scouts 0-2
		// of 30 s), the same craft flying free fire most of the time. The owner saw this twice.
		SetPosition(me, s_Me); SetVelocity(me, Vector(0.0f, 0.0f, 0.0f));
		static int s_Hold = -1;
		if(s_Hold < 0) { char hold[8] = ""; size_t holdSize = 0; s_Hold = (getenv_s(&holdSize, hold, sizeof(hold), "VRV_WEAPONFX_HOLD") == 0 && holdSize > 1) ? 1 : 0; }
		for(int i = 0; i < 2 * s_Pairs && s_Hold; ++i)
		{
			const Handle h = (i % 2) ? s_Theirs[i / 2] : s_Ours[i / 2];
			if(!h || !IsAround(h)) continue;
			Matrix m;
			GetPosition(h, m);
			m.posit = s_At[i];
			SetPosition(h, m); SetVelocity(h, Vector(0.0f, 0.0f, 0.0f));
		}
	}
	if(at == 6 * TPS)
	{
		// fight.txt: the runner takes its pictures from here.
		char signal[512] = ""; size_t size = 0; FILE *file = nullptr;
		if((getenv_s(&size, signal, sizeof(signal), "VRV_SIGNAL_DIR") == 0) && signal[0] &&
			(strcat_s(signal, "\\fight.txt") == 0) && (fopen_s(&file, signal, "w") == 0) && file) fclose(file);
	}
	if(at > 3 * TPS && at < 34 * TPS && (at % TPS) == 0)
	{
		// T-674: who fired in the last second (ammo spent, read before the refill), what
		// its stick asks for (throttle back or ahead, turning), and its order and target.
		int fired = 0, firing = 0, ahead = 0, back = 0, turning = 0, counted = 0;
		static int s_Fired[80] = {};
		static char s_Story[80][2][40] = {};
		const int second = (at - 3 * TPS) / TPS;
		for(int i = 0; i < 2 * s_Pairs; ++i)
		{
			const Handle h = (i % 2) ? s_Theirs[i / 2] : s_Ours[i / 2], him = (i % 2) ? s_Ours[i / 2] : s_Theirs[i / 2];
			if(!h || !IsAround(h)) continue;
			const long spent = GetMaxAmmo(h) - GetCurAmmo(h);
			const auto stick = GetControls(h);
			++counted;
			if(spent > 0) { ++fired; ++s_Fired[i]; }
			if(second >= 1 && second < 39)
			{
				s_Story[i][0][second - 1] = spent > 0 ? 'F' : '.';
				s_Story[i][1][second - 1] = stick.braccel > 0.5f ? '+' : (stick.braccel < -0.5f ? '-' : '0');
			}
			if(at == 33 * TPS)
			{
				char kind[64] = "", weapons[5][64] = {};
				GetObjInfo(h, Get_CFG, kind);
				for(int slot = 0; slot < 5; ++slot) GetObjInfo(h, (ObjectInfoType)(Get_Weapon0Config + slot), weapons[slot]);
				VrvLog("TEST story %2d %s %s mask %d max ammo %ld [%s %s %s %s %s]: %s  %s",
					i, (i % 2) ? "theirs" : "ours", kind, (int)GetWeaponMask(h), (long)GetMaxAmmo(h), weapons[0], weapons[1], weapons[2], weapons[3], weapons[4], s_Story[i][0], s_Story[i][1]);
			}
			if(stick.fire) ++firing;
			if(stick.braccel > 0.1f) ++ahead;
			if(stick.braccel < -0.1f) ++back;
			if(fabsf(stick.steer) > 0.5f) ++turning;
			// One line a craft every five seconds: the whole story of each.
			if((at - 3 * TPS) / TPS % 5 == 1)
			{
				Vector there(0.0f, 0.0f, 0.0f);
				if(him && IsAround(him)) GetPosition(him, there);
				Matrix m;
				GetPosition(h, m);
				const float dx = there.x - m.posit.x, dz = there.z - m.posit.z;
				const float d = sqrtf(dx * dx + dz * dz), flat = sqrtf(m.front.x * m.front.x + m.front.z * m.front.z);
				const float cosine = (d > 0.01f && flat > 0.01f) ? (m.front.x * dx + m.front.z * dz) / (d * flat) : 1.0f;
				VrvLog("TEST craft %2d %s: spent %ld, fired in %d s so far, throttle %+.2f steer %+.2f strafe %+.2f fire %d, command %d who %s target %s, cos %+.2f, %.0f m",
					i, (i % 2) ? "theirs" : "ours", spent, s_Fired[i], stick.braccel, stick.steer, stick.strafe, stick.fire ? 1 : 0,
					(int)GetCurrentCommand(h), GetCurrentWho(h) == him ? "partner" : (GetCurrentWho(h) ? "other" : "none"),
					GetTarget(h) == him ? "partner" : (GetTarget(h) ? "other" : "none"), cosine, d);
			}
		}
		VrvLog("TEST firing %d s: %d of %d craft spent ammo, %d with the trigger held, throttle %d ahead %d back, %d turning hard",
			(at - 3 * TPS) / TPS, fired, counted, firing, ahead, back, turning);
		for(int i = 0; i < s_Pairs; ++i)
			for(Handle h : { s_Ours[i], s_Theirs[i] })
				if(h && IsAround(h)) { SetCurHealth(h, GetMaxHealth(h)); SetCurAmmo(h, GetMaxAmmo(h)); }
		// T-674: who looks at its enemy and who has turned away, every second.
		int on = 0, away = 0, craft = 0;
		float apart = 0.0f;
		for(int i = 0; i < 2 * s_Pairs; ++i)
		{
			const Handle h = (i % 2) ? s_Theirs[i / 2] : s_Ours[i / 2], him = (i % 2) ? s_Ours[i / 2] : s_Theirs[i / 2];
			if(!h || !him || !IsAround(h) || !IsAround(him)) continue;
			Matrix m;
			Vector there;
			GetPosition(h, m);
			GetPosition(him, there);
			const float dx = there.x - m.posit.x, dz = there.z - m.posit.z;
			const float d = sqrtf(dx * dx + dz * dz), flat = sqrtf(m.front.x * m.front.x + m.front.z * m.front.z);
			const float cosine = (d > 0.01f && flat > 0.01f) ? (m.front.x * dx + m.front.z * dz) / (d * flat) : 1.0f;
			++craft;
			apart += d;
			if(cosine > 0.866f) ++on;
			if(cosine < 0.0f) ++away;
		}
		VrvLog("TEST facing %d s: %d of %d craft on their enemy, %d turned away, %.0f m apart", (at - 3 * TPS) / TPS, on, craft, away, craft ? apart / craft : 0.0f);
	}
	if(at == 34 * TPS)
	{
		VrvLog("TEST weaponfx: done");
		char signal[512] = ""; size_t size = 0; FILE *file = nullptr;
		if((getenv_s(&size, signal, sizeof(signal), "VRV_SIGNAL_DIR") == 0) && signal[0] &&
			(strcat_s(signal, "\\done.txt") == 0) && (fopen_s(&file, signal, "w") == 0) && file) fclose(file);
	}
}

// VRV_SCENARIO=killfeedicons (T-647), on the flat, empty vrv_new_blank.bzn: each
// kind named in the file VRV_KF_KINDS is built ahead of the player and killed by
// them, two a second. The Killfeed's trace in VRV.log names the icon of each kill.
static inline void VrvTestKillfeedIcons(int Turn, int TPS)
{
	static int s_First = -1;
	static std::vector<std::string> s_Kinds;
	static size_t s_Next = 0;
	static Handle s_H = 0;
	if(s_First < 0)
	{
		s_First = Turn;
		char path[512] = ""; size_t size = 0; FILE *file = nullptr;
		if((getenv_s(&size, path, sizeof(path), "VRV_KF_KINDS") == 0) && path[0] && (fopen_s(&file, path, "r") == 0) && file)
		{
			char line[128];
			while(fgets(line, sizeof(line), file))
			{
				std::string kind(line);
				while(!kind.empty() && (kind.back() == '\n' || kind.back() == '\r' || kind.back() == ' ')) kind.pop_back();
				if(!kind.empty()) s_Kinds.push_back(kind);
			}
			fclose(file);
		}
		VrvLog("TEST killfeedicons: %d kinds", (int)s_Kinds.size());
	}
	const Handle me = GetPlayerHandle(GetLocalPlayerTeamNumber());
	const int at = Turn - s_First, step = TPS >= 4 ? TPS / 4 : 1;
	if(!me || at < 5 * TPS || at % step) return;
	if(s_H)
	{
		if(IsAround(s_H)) Damage(s_H, me, 100000000L);
		s_H = 0;
		return;
	}
	if(s_Next >= s_Kinds.size())
	{
		// Then killed by real fire: a tank of the player's team and a few weak targets.
		static Handle s_Tank = 0, s_Target = 0;
		static const char *const kTARGETS[] = { "ibpgen", "ebfact", "cbarmo", "fbover", "ibgtow", "cvtank", "evtank", "fvtank", "ibrecy", "cbrecy" };
		static int s_Shot = 0, s_Wait = 0;
		Matrix mine;
		GetPosition(me, mine);
		if(!s_Tank)
		{
			s_Tank = BuildObject("ivtank_vsr", GetLocalPlayerTeamNumber(), Vector(mine.posit.x + 30.0f, TerrainFindFloor(mine.posit.x + 30.0f, mine.posit.z) + 1.0f, mine.posit.z));
			if(s_Tank) { SetMaxHealth(s_Tank, 60000); SetCurHealth(s_Tank, 60000); SetIndependence(s_Tank, 0); }
			return;
		}
		if(s_Target && IsAround(s_Target) && ++s_Wait < 200) { Attack(s_Tank, s_Target, 1); return; }
		if(s_Target) { VrvLog("TEST killfeedicons: real fire on %s: %s", kTARGETS[s_Shot - 1], IsAround(s_Target) ? "still standing" : "dead"); if(IsAround(s_Target)) RemoveObject(s_Target); s_Target = 0; }
		if(s_Shot < (int)(sizeof(kTARGETS) / sizeof(kTARGETS[0])))
		{
			const float tx = mine.posit.x + 90.0f, tz = mine.posit.z + 60.0f;
			s_Target = BuildObject(kTARGETS[s_Shot++], GetLocalPlayerTeamNumber() == 2 ? 1 : 2, Vector(tx, TerrainFindFloor(tx, tz) + 1.0f, tz));
			if(s_Target) { SetCurHealth(s_Target, 400); SetIndependence(s_Target, 0); Attack(s_Tank, s_Target, 1); s_Wait = 0; }
			return;
		}
		if(s_Next++ != s_Kinds.size() + 24) return;
		VrvLog("TEST killfeedicons: done");
		char signal[512] = ""; size_t size = 0; FILE *file = nullptr;
		if((getenv_s(&size, signal, sizeof(signal), "VRV_SIGNAL_DIR") == 0) && signal[0] &&
			(strcat_s(signal, "\\done.txt") == 0) && (fopen_s(&file, signal, "w") == 0) && file) fclose(file);
		return;
	}
	Matrix pm;
	GetPosition(me, pm);
	const float length = sqrtf(pm.front.x * pm.front.x + pm.front.z * pm.front.z);
	const Vector f = (length > 0.01f) ? Vector(pm.front.x / length, 0.0f, pm.front.z / length) : Vector(0.0f, 0.0f, 1.0f);
	const float x = pm.posit.x + f.x * 200.0f, z = pm.posit.z + f.z * 200.0f;
	const int enemy = GetLocalPlayerTeamNumber() == 2 ? 1 : 2;
	const std::string kind = s_Kinds[s_Next++];
	s_H = BuildObject(kind.c_str(), enemy, Vector(x, TerrainFindFloor(x, z) + 1.0f, z));
	if(!s_H) VrvLog("TEST killfeedicons: %s was not built", kind.c_str());
	else SetIndependence(s_H, 0);
}

// VRV_SCENARIO=killfeedpacks (T-607), on the flat, empty vrv_new_blank.bzn: under each
// of a few crosshair packs, switched as the Crosshairs page switches them, a tank
// kills a building. Rows live 20 s: the older ones should take the new pack's art too.
static inline void VrvTestKillfeedPacks(int Turn, int TPS)
{
	static const int kPACK_INDEX[] = { 0, 1, 2, -1 };
	static int s_First = -1, s_Step = 0, s_Wait = 0, s_Rest = 0;
	static Handle s_Tank = 0, s_Target = 0;
	if(s_First < 0) s_First = Turn;
	const Handle me = GetPlayerHandle(GetLocalPlayerTeamNumber());
	if(!me || Turn - s_First < 5 * TPS || s_Step >= 1000) return;
	if(s_Rest > 0) { --s_Rest; return; }
	if(s_Target && IsAround(s_Target) && ++s_Wait < 30 * TPS) { Attack(s_Tank, s_Target, 1); return; }
	if(s_Target)
	{
		VrvLog("TEST killfeedpacks: target %s after %.1f s", IsAround(s_Target) ? "still standing" : "dead", (float)s_Wait / TPS);
		if(IsAround(s_Target)) RemoveObject(s_Target);
		s_Target = 0;
		s_Rest = 7 * TPS;
		return;
	}
	if(s_Step >= (int)(sizeof(kPACK_INDEX) / sizeof(kPACK_INDEX[0])))
	{
		IFace_SetInteger("vrv.crosshair.pack", 0);
		VrvLog("TEST killfeedpacks: done");
		char signal[512] = ""; size_t size = 0; FILE *file = nullptr;
		if((getenv_s(&size, signal, sizeof(signal), "VRV_SIGNAL_DIR") == 0) && signal[0] &&
			(strcat_s(signal, "\\done.txt") == 0) && (fopen_s(&file, signal, "w") == 0) && file) fclose(file);
		s_Step = 1000;
		return;
	}
	Matrix mine;
	GetPosition(me, mine);
	const int own = GetLocalPlayerTeamNumber(), enemy = own == 2 ? 1 : 2;
	if(!s_Tank)
	{
		s_Tank = BuildObject("ivtank_vsr", own, Vector(mine.posit.x + 30.0f, TerrainFindFloor(mine.posit.x + 30.0f, mine.posit.z) + 1.0f, mine.posit.z));
		if(s_Tank) { SetMaxHealth(s_Tank, 60000); SetCurHealth(s_Tank, 60000); SetIndependence(s_Tank, 0); }
		return;
	}
	if(s_Wait >= 0)
	{
		// The pack first, then a rest: rows already on screen change to it.
		const int index = kPACK_INDEX[s_Step] >= 0 ? kPACK_INDEX[s_Step] : vrv::crosshair::kPACK_COUNT - 1;
		IFace_SetInteger("vrv.crosshair.pack", index);
		VrvLog("TEST killfeedpacks: pack %s", vrv::crosshair::kPACKS[index].name);
		s_Wait = -1;
		s_Rest = 4 * TPS;
		return;
	}
	++s_Step;
	const float tx = mine.posit.x + 90.0f, tz = mine.posit.z + 60.0f;
	s_Target = BuildObject("ibpgen", enemy, Vector(tx, TerrainFindFloor(tx, tz) + 1.0f, tz));
	if(s_Target) { SetCurHealth(s_Target, 400); SetIndependence(s_Target, 0); Attack(s_Tank, s_Target, 1); }
	s_Wait = 0;
}

// Raw damage of each hit on the weapon lab's target, from PreDamage: the
// shooter's hits by value, and how many came from anyone else.
static Handle g_VrvTestDamageVictim = 0, g_VrvTestDamageOwner = 0;
static float g_VrvTestDamage = 0.0f;
static int g_VrvTestDamageHits = 0, g_VrvTestDamageOther = 0, g_VrvTestDamageKinds = 0;
static float g_VrvTestDamageValue[8] = {};
static int g_VrvTestDamageCount[8] = {};
// VRV_SCENARIO=killfeedteams (T-612, T-614), on the flat, empty vrv_new_blank.bzn:
// Gun Spires, stock and VSR, kill a target of the player's team; bombers of each
// side bomb a building and a tank (T-610, T-613); then, under each game.teamcolors, a
// tank of each side kills one of the other. The Killfeed's and the Announcer's traces
// name killer, icon, method and what was counted; the harness photographs the rows.
static inline void VrvTestKillfeedTeams(int Turn, int TPS)
{
	struct Step { const char *shooter; bool enemy; int colours; const char *target; };
	static const Step kSTEPS[] = {
		{ "fbspir", true, -1, "ivscout" }, { "fbspir_vsr", true, -1, "ivscout" },
		{ "ivbomb", false, -1, "fbover" }, { "ivbomb", false, -1, "fvtank" }, { "ivbomb", true, -1, "ibpgen" }, { "ivbomb", true, -1, "ivtank" },
		{ "ivtank_vsr", false, 0, "fvscout" }, { "ivtank_vsr", true, 0, "ivscout" },
		{ "ivtank_vsr", false, 1, "fvscout" }, { "ivtank_vsr", true, 1, "ivscout" },
		{ "ivtank_vsr", false, 2, "fvscout" }, { "ivtank_vsr", true, 2, "ivscout" },
	};
	static int s_First = -1, s_Step = 0, s_Wait = 0, s_Rest = 0;
	static Handle s_Shooter = 0, s_Target = 0, s_Bay = 0;
	if(s_First < 0) s_First = Turn;
	const Handle me = GetPlayerHandle(GetLocalPlayerTeamNumber());
	if(!me || Turn - s_First < 5 * TPS) return;
	// A bomber gets its order once in a while: it has a run to fly.
	if(s_Target && IsAround(s_Target) && ++s_Wait < 40 * TPS) { if(s_Bay ? (s_Wait % (10 * TPS)) == 0 : IsAround(s_Shooter)) Attack(s_Shooter, s_Target, 1); return; }
	if(s_Target)
	{
		VrvLog("TEST killfeedteams: %s on the target: %s after %.1f s, %d hits of %.0f from it, %d from others", kSTEPS[s_Step - 1].shooter, IsAround(s_Target) ? "still standing" : "dead", (float)s_Wait / TPS, g_VrvTestDamageHits, g_VrvTestDamage, g_VrvTestDamageOther);
		if(IsAround(s_Target)) RemoveObject(s_Target);
		s_Target = 0;
		s_Rest = 6 * TPS;
	}
	if(s_Rest > 0) { --s_Rest; return; }
	// Only now: a killer gone before its victim's callback is no killer to the engine.
	if(s_Shooter && IsAround(s_Shooter)) RemoveObject(s_Shooter);
	if(s_Bay && IsAround(s_Bay)) RemoveObject(s_Bay);
	s_Shooter = s_Bay = 0;
	if(s_Step >= 1000) return;
	if(s_Step >= (int)(sizeof(kSTEPS) / sizeof(kSTEPS[0])))
	{
		VrvLog("TEST killfeedteams: done");
		char signal[512] = ""; size_t size = 0; FILE *file = nullptr;
		if((getenv_s(&size, signal, sizeof(signal), "VRV_SIGNAL_DIR") == 0) && signal[0] &&
			(strcat_s(signal, "\\done.txt") == 0) && (fopen_s(&file, signal, "w") == 0) && file) fclose(file);
		s_Step = 1000;
		return;
	}
	const Step &step = kSTEPS[s_Step++];
	if(step.colours >= 0 && (s_Step < 2 || kSTEPS[s_Step - 2].colours != step.colours))
	{
		char command[48];
		sprintf_s(command, "game.teamcolors %d", step.colours);
		IFace_ConsoleCmd(command);
		VrvLog("TEST killfeedteams: %s", command);
	}
	Matrix pm;
	GetPosition(me, pm);
	const float length = sqrtf(pm.front.x * pm.front.x + pm.front.z * pm.front.z);
	const Vector f = (length > 0.01f) ? Vector(pm.front.x / length, 0.0f, pm.front.z / length) : Vector(0.0f, 0.0f, 1.0f);
	const int own = GetLocalPlayerTeamNumber(), enemy = own == 2 ? 1 : 2;
	const float x = pm.posit.x + f.x * 300.0f, z = pm.posit.z + f.z * 300.0f, x2 = x + f.z * 40.0f, z2 = z - f.x * 40.0f;
	s_Shooter = BuildObject(step.shooter, step.enemy ? enemy : own, Vector(x, TerrainFindFloor(x, z) + 1.0f, z));
	s_Target = BuildObject(step.target, step.enemy ? own : enemy, Vector(x2, TerrainFindFloor(x2, z2) + 1.0f, z2));
	if(!s_Shooter || !s_Target) { VrvLog("TEST killfeedteams: %s or its target was not built", step.shooter); s_Target = 0; return; }
	if(!strcmp(step.shooter, "ivbomb")) s_Bay = BuildObject("ibbomb", step.enemy ? enemy : own, Vector(x - f.z * 60.0f, TerrainFindFloor(x - f.z * 60.0f, z + f.x * 60.0f) + 1.0f, z + f.x * 60.0f));
	SetMaxHealth(s_Shooter, 60000); SetCurHealth(s_Shooter, 60000);
	SetCurHealth(s_Target, 300);
	SetIndependence(s_Target, 0);
	Attack(s_Shooter, s_Target, 1);
	s_Wait = 0;
	g_VrvTestDamageVictim = s_Target; g_VrvTestDamageOwner = s_Shooter; g_VrvTestDamage = 0.0f; g_VrvTestDamageHits = g_VrvTestDamageOther = g_VrvTestDamageKinds = 0;
}

static inline void VrvTestNoteDamage(Handle victim, Handle owner, float value)
{
	if(!victim || (victim != g_VrvTestDamageVictim)) return;
	if(owner != g_VrvTestDamageOwner) { ++g_VrvTestDamageOther; return; }
	g_VrvTestDamage += value;
	++g_VrvTestDamageHits;
	for(int i = 0; i < g_VrvTestDamageKinds; ++i)
		if(fabsf(g_VrvTestDamageValue[i] - value) < 0.5f) { ++g_VrvTestDamageCount[i]; return; }
	if(g_VrvTestDamageKinds < 8) { g_VrvTestDamageValue[g_VrvTestDamageKinds] = value; g_VrvTestDamageCount[g_VrvTestDamageKinds] = 1; ++g_VrvTestDamageKinds; }
}

// The flight of those rounds (T-668): their own fields, read every turn until
// they stop changing or turn into another round.
struct VrvTestRound { const Matrix *m; const Vector *v; Vector from, last, lastV; int id, turns; };
static VrvTestRound g_VrvTestRound[16] = {};
static int g_VrvTestRoundCount = 0, g_VrvTestRoundNext = 0;

static inline void VrvTestTrackRounds(Handle victim)
{
	Vector s(0.0f, 0.0f, 0.0f);
	if(victim && IsAround(victim)) GetPosition(victim, s);
	for(int i = 0; i < g_VrvTestRoundCount; )
	{
		VrvTestRound &r = g_VrvTestRound[i];
		const Vector at = r.m->posit, velocity = *r.v;
		const float mx = at.x - r.last.x, my = at.y - r.last.y, mz = at.z - r.last.z;
		const float moved = sqrtf(mx * mx + my * my + mz * mz);
		if((moved > 0.01f) && (moved < 30.0f))
		{
			if(r.id < 3) VrvLog("TEST round %d turn %d at %.3f %.3f %.3f velocity %.3f %.3f %.3f", r.id, r.turns, at.x, at.y, at.z, velocity.x, velocity.y, velocity.z);
			r.last = at; r.lastV = velocity; ++r.turns;
			++i;
			continue;
		}
		// Gone: how far from the target, along the line of fire and across it.
		const float lx = s.x - r.from.x, lz = s.z - r.from.z, line = sqrtf(lx * lx + lz * lz);
		const float ex = r.last.x - s.x, ez = r.last.z - s.z;
		const float along = (line > 0.01f) ? (ex * lx + ez * lz) / line : 0.0f, across = (line > 0.01f) ? (ex * lz - ez * lx) / line : 0.0f;
		VrvLog("TEST round %d gone after %d turns, %.0f m from its start: %.1f m along, %.1f m across the target, %.1f m over its middle, %.1f m over the floor, last velocity %.1f %.1f %.1f",
			r.id, r.turns, line, along, across, r.last.y - s.y, r.last.y - TerrainFindFloor(r.last.x, r.last.z), r.lastV.x, r.lastV.y, r.lastV.z);
		g_VrvTestRound[i] = g_VrvTestRound[--g_VrvTestRoundCount];
	}
}

// The mortar rounds of the weapon lab's shooter, as they leave it.
static inline void VrvTestNoteBullet(Handle shooter, const Matrix &m, const Vector &v, const char *odf)
{
	if(!shooter || (shooter != g_VrvTestDamageOwner) || !odf || !strstr(odf, "mortar")) return;
	if(g_VrvTestRoundCount < 16) { VrvTestRound r = { &m, &v, m.posit, m.posit, v, g_VrvTestRoundNext++, 0 }; g_VrvTestRound[g_VrvTestRoundCount++] = r; }
	const float along = sqrtf(v.x * v.x + v.z * v.z), speed = sqrtf(along * along + v.y * v.y);
	const Vector front = GetFront(shooter), moving = GetVelocity(shooter);
	VrvLog("TEST weaponlab: round %s speed %.1f, up %.1f deg, from %.1f m over the ground, shooter's nose %.1f deg, moving %.1f m/s", odf, speed,
		atan2f(v.y, along) * 57.2958f, m.posit.y - TerrainFindFloor(m.posit.x, m.posit.z), asinf(front.y) * 57.2958f, sqrtf(moving.x * moving.x + moving.z * moving.z));
}

// VRV_SCENARIO=weaponlab (T-648 probe), on the flat, empty vrv_new_blank.bzn:
// what an AI craft delivers with each weapon mask. An enemy tank T attacks a
// scout S of the player's team in front of the player. That map's "player" kind
// derives from ivtank, which the game makes before VRV's files are mounted, so
// the tank there is VRV_WEAPON_LAB_SHOOTER=ivtank_vsr, VRV_WEAPON_LAB_SLOT=-1
// (slot -1: it keeps the mortar it has). Rows of 8 s from
// VRV_WEAPON_LAB, "mask,distance,speed;...": T is held at the distance (it still
// turns and aims; a negative distance: it starts there and drives as it likes,
// as a held one wants to and cannot, past its weapons' reach), S swings across
// T's line of fire at that peak speed with a period of
// 10 s, or stands at speed 0; a negative speed is S flying itself between points
// that far off the line, every 5 s the other one. VRV_WEAPON_LAB_TARGET names
// another target than fvscout. With VRV_WEAPON_CHOICE_OFF set the lab forces the
// row's mask every turn; without it the DLL's own choice runs (mask 0 in a row
// reads the same). VRV.log has per row the masks seen, the ammo spent, T's hits
// on S by raw damage and how long T's nose was on S.
static inline void VrvTestWeaponLab(int Turn, int TPS)
{
	struct Row { int mask; float distance, speed; int control; };
	static Row s_Rows[32];
	static int s_Count = 0;
	const int length = 8 * TPS;
	static int s_First = -1;
	static Handle s_T = 0, s_S = 0;
	static Vector s_Site(0.0f, 0.0f, 0.0f), s_Along(0.0f, 0.0f, 1.0f);
	static long s_Ammo = 0, s_Spent = 0;
	static int s_Drops = 0, s_Masks = 0, s_Aimed = 0, s_Turns = 0;
	static float s_Fastest = 0.0f, s_NoseLow = 0.0f, s_NoseHigh = 0.0f;
	if(s_First < 0) s_First = Turn;
	const int at = Turn - s_First;
	const int team = GetLocalPlayerTeamNumber();
	const int enemy = (team == 2) ? 1 : 2;
	const Handle me = GetPlayerHandle(team);
	if(!me) return;
	char off[8] = "";
	size_t size = 0;
	const bool forced = (getenv_s(&size, off, sizeof(off), "VRV_WEAPON_CHOICE_OFF") == 0) && off[0];
	if(at >= 3 * TPS)
	{
		// A clean lab: the map's own computers and hover aces shoot at both.
		static std::vector<Handle> s_All;
		size_t all = 0;
		GetAllGameObjectHandles(all, NULL);
		if(all)
		{
			s_All.resize(all);
			if(GetAllGameObjectHandles(all, &s_All[0]))
				for(size_t i = 0; i < all; ++i)
				{
					const Handle h = s_All[i];
					if((h == me) || (h == s_T) || (h == s_S) || !IsAround(h) || !IsCraftButNotPerson(h)) continue;
					char cfg[64] = "";
					GetObjInfo(h, Get_CFG, cfg);
					if(strstr(cfg, "recy") || strstr(cfg, "fact") || strstr(cfg, "cons") || strstr(cfg, "bay")) continue;
					RemoveObject(h);
				}
		}
	}
	const auto Put = [](Handle h, const Vector &where, const Vector &velocity) {
		Matrix m;
		GetPosition(h, m);
		m.posit = Vector(where.x, TerrainFindFloor(where.x, where.z) + 2.0f, where.z);
		SetPosition(h, m);
		SetVelocity(h, velocity);
	};
	if(at == 3 * TPS)
	{
		char rows[512] = "";
		if((getenv_s(&size, rows, sizeof(rows), "VRV_WEAPON_LAB") != 0) || !rows[0])
			strcpy_s(rows, "1,91,0;6,91,0;7,91,0;9,91,0;1,91,25;6,91,25;7,91,25");
		for(const char *part = rows; part && *part && (s_Count < 32);)
		{
			Row r = {};
			r.control = -1000;
			if(sscanf_s(part, "%d,%f,%f,%d", &r.mask, &r.distance, &r.speed, &r.control) >= 3) s_Rows[s_Count++] = r;
			part = strchr(part, ';');
			if(part) ++part;
		}
		char pull[16] = "";
		if((getenv_s(&size, pull, sizeof(pull), "VRV_WEAPON_LAB_GRAVITY") == 0) && pull[0]) { SetGravity((float)atof(pull)); VrvLog("TEST weaponlab: gravity %.2f", Vrv185GetGravity()); }
		// In view: S 110 m ahead of the player, T's line of fire across the view.
		Matrix pm;
		GetPosition(me, pm);
		const float flat = sqrtf(pm.front.x * pm.front.x + pm.front.z * pm.front.z);
		const Vector ahead = (flat > 0.01f) ? Vector(pm.front.x / flat, 0.0f, pm.front.z / flat) : Vector(0.0f, 0.0f, 1.0f);
		s_Along = Vector(ahead.z, 0.0f, -ahead.x);
		s_Site = Vector(pm.posit.x + ahead.x * 110.0f, 0.0f, pm.posit.z + ahead.z * 110.0f);
		char gun[64] = "";
		if((getenv_s(&size, gun, sizeof(gun), "VRV_WEAPON_LAB_SHOOTER") != 0) || !gun[0]) strcpy_s(gun, "ivtank");
		const float startX = s_Site.x - s_Along.x * 120.0f, startZ = s_Site.z - s_Along.z * 120.0f;
		s_T = BuildObject(gun, enemy, Vector(startX, TerrainFindFloor(startX, startZ) + 2.0f, startZ));
		// A craft without a mortar of its own gets one in the first free slot it has.
		if(strcmp(gun, "ivtank") && s_T)
		{
			char slot[8] = "";
			const int at0 = ((getenv_s(&size, slot, sizeof(slot), "VRV_WEAPON_LAB_SLOT") == 0) && slot[0]) ? atoi(slot) : 0;
			if(at0 >= 0) GiveWeapon(s_T, at0, "gmortar");
		}
		char aim[64] = "";
		if((getenv_s(&size, aim, sizeof(aim), "VRV_WEAPON_LAB_TARGET") != 0) || !aim[0]) strcpy_s(aim, "fvscout");
		s_S = BuildObject(aim, team, Vector(s_Site.x, TerrainFindFloor(s_Site.x, s_Site.z) + (DoesODFExist(aim) ? 2.0f : 0.0f), s_Site.z));
		if(s_S) { SetMaxHealth(s_S, 60000); SetCurHealth(s_S, 60000); SetIndependence(s_S, 0); Stop(s_S, 1); }
		if(s_T) { SetMaxHealth(s_T, 60000); SetCurHealth(s_T, 60000); SetIndependence(s_T, 0); Attack(s_T, s_S, 1); }
		g_VrvTestDamageVictim = s_S;
		g_VrvTestDamageOwner = s_T;
		VrvLog("TEST weaponlab: site %.0f %.0f, T %d, S %d %s, %s, TPS %d, %d rows", s_Site.x, s_Site.z, s_T, s_S, aim, forced ? "forced masks" : "the DLL's choice", TPS, s_Count);
	}
	VrvTestTrackRounds(s_S);
	if((at <= 3 * TPS) || !s_T || !s_S || !IsAround(s_T) || !IsAround(s_S)) return;
	const int stage = (at - 3 * TPS - 1) / length, in = (at - 3 * TPS - 1) % length;
	if(stage >= s_Count)
	{
		VrvLog("TEST weaponlab: done");
		char signal[512] = ""; FILE *file = nullptr;
		if((getenv_s(&size, signal, sizeof(signal), "VRV_SIGNAL_DIR") == 0) && signal[0] &&
			(strcat_s(signal, "\\done.txt") == 0) && (fopen_s(&file, signal, "w") == 0) && file) fclose(file);
		s_T = 0;
		return;
	}
	const Row &row = s_Rows[stage];
	const Vector across(s_Along.z, 0.0f, -s_Along.x);
	if(in == 0)
	{
		SetCurAmmo(s_T, GetMaxAmmo(s_T));
		SetCurHealth(s_S, GetMaxHealth(s_S));
		s_Ammo = GetCurAmmo(s_T);
		s_Spent = 0; s_Drops = 0; s_Masks = 0; s_Aimed = 0; s_Turns = 0;
		g_VrvTestDamage = 0.0f; g_VrvTestDamageHits = 0; g_VrvTestDamageOther = 0; g_VrvTestDamageKinds = 0;
		char control[16] = "";
		if(row.control != -1000) sprintf_s(control, "%d", row.control);
		_putenv_s("VRV_LOB_CONTROL", control);
	}
	// A held tank wants to drive to a far building and looks away: its nose stays on it.
	// Turns T's nose flat onto S, a building's place being off the line.
	const auto FaceS = [&]() {
		Matrix facing;
		Vector at;
		GetPosition(s_T, facing);
		GetPosition(s_S, at);
		const float fx = at.x - facing.posit.x, fz = at.z - facing.posit.z, fl = sqrtf(fx * fx + fz * fz);
		if(fl < 0.01f) return;
		facing.front = Vector(fx / fl, 0.0f, fz / fl);
		facing.up = Vector(0.0f, 1.0f, 0.0f);
		facing.right = Vector(fz / fl, 0.0f, -fx / fl);
		SetPosition(s_T, facing);
	};
	// S swings on a line across T's fire, T stays where the row puts it. The
	// first second of a row settles the aim and is not counted.
	const float w = 2.0f * 3.14159265f / 10.0f, time = (float)in / (float)TPS;
	const float swing = (row.speed / w) * sinf(w * time), swift = row.speed * cosf(w * time);
	if(row.speed >= 0.0f)
	{
		if(!IsBuilding(s_S)) Put(s_S, Vector(s_Site.x + across.x * swing, 0.0f, s_Site.z + across.z * swing), Vector(across.x * swift, 0.0f, across.z * swift));
	}
	else if((in % (5 * TPS)) == 0)
	{
		const float side = ((in / (5 * TPS)) % 2) ? row.speed : -row.speed;
		const float x = s_Site.x + across.x * side, z = s_Site.z + across.z * side;
		Goto(s_S, Vector(x, TerrainFindFloor(x, z), z), 1);
	}
	// A negative distance: T starts there, its nose on S, and drives as it likes.
	if((row.distance > 0.0f) || (in == 0))
	{
		const float back = fabsf(row.distance);
		Put(s_T, Vector(s_Site.x - s_Along.x * back, 0.0f, s_Site.z - s_Along.z * back), Vector(0.0f, 0.0f, 0.0f));
		if(((row.distance < 0.0f) && (in == 0)) || ((row.distance > 0.0f) && IsBuilding(s_S))) FaceS();
	}
	if(forced && row.mask) SetWeaponMask(s_T, row.mask);
	const long ammo = GetCurAmmo(s_T);
	if(ammo < s_Ammo) { s_Spent += s_Ammo - ammo; ++s_Drops; }
	s_Ammo = ammo;
	const long mask = GetWeaponMask(s_T);
	if((mask >= 0) && (mask < 32)) s_Masks |= 1 << mask;
	Vector t, s;
	GetPosition(s_T, t);
	GetPosition(s_S, s);
	const float dx = s.x - t.x, dz = s.z - t.z, distance = sqrtf(dx * dx + dz * dz);
	const Vector front = GetFront(s_T);
	const float dot = (distance > 0.01f) ? (front.x * dx + front.z * dz) / distance : 1.0f;
	if(dot > cosf(10.0f * 3.14159265f / 180.0f)) ++s_Aimed;
	++s_Turns;
	{
		const Vector v = GetVelocity(s_S);
		s_Fastest = (in == 0) ? 0.0f : s_Fastest;
		s_Fastest += sqrtf(v.x * v.x + v.z * v.z);
		const float nose = asinf(front.y) * 57.2958f;
		if(in == 0) { s_NoseLow = nose; s_NoseHigh = nose; }
		if(nose < s_NoseLow) s_NoseLow = nose;
		if(nose > s_NoseHigh) s_NoseHigh = nose;
	}
	if(in == length - 1)
	{
		char seen[64] = "";
		for(int m = 0; m < 32; ++m)
			if(s_Masks & (1 << m)) { char one[8]; sprintf_s(one, "%d ", m); strcat_s(seen, one); }
		char kinds[96] = "";
		for(int k = 0; k < g_VrvTestDamageKinds; ++k) { char one[24]; sprintf_s(one, "%dx%.0f ", g_VrvTestDamageCount[k], g_VrvTestDamageValue[k]); strcat_s(kinds, one); }
		VrvLog("TEST weaponlab: row %d mask %d at %.0f m, S %.0f (mean %.1f m/s): masks %sspent %ld ammo in %d drops, %d hits %.0f damage (%s) others %d, %.0f m, nose on S %d%%, pitch %.1f..%.1f deg, target %d",
			stage, row.mask, row.distance, row.speed, s_Fastest / (float)(s_Turns > 0 ? s_Turns : 1), seen, s_Spent, s_Drops, g_VrvTestDamageHits, g_VrvTestDamage, kinds, g_VrvTestDamageOther,
			distance, 100 * s_Aimed / (s_Turns > 0 ? s_Turns : 1), s_NoseLow, s_NoseHigh, GetTarget(s_T));
	}
}

static inline void VrvTestScenario(int Turn, int TPS)
{
	{
		char which[32] = "";
		size_t size = 0;
		if((getenv_s(&size, which, sizeof(which), "VRV_SCENARIO") == 0) && !strcmp(which, "killfeedicons") && !IsNetworkOn() && TPS > 0) {
			VrvTestKillfeedIcons(Turn, TPS);
			return;
		}
		if((getenv_s(&size, which, sizeof(which), "VRV_SCENARIO") == 0) && !strcmp(which, "killfeedpacks") && !IsNetworkOn() && TPS > 0) {
			VrvTestKillfeedPacks(Turn, TPS);
			return;
		}
		if((getenv_s(&size, which, sizeof(which), "VRV_SCENARIO") == 0) && !strcmp(which, "killfeedteams") && !IsNetworkOn() && TPS > 0) {
			VrvTestKillfeedTeams(Turn, TPS);
			return;
		}
		if((getenv_s(&size, which, sizeof(which), "VRV_SCENARIO") == 0) && !strcmp(which, "weaponlab") && !IsNetworkOn() && TPS > 0) {
			VrvTestWeaponLab(Turn, TPS);
			return;
		}
		if((getenv_s(&size, which, sizeof(which), "VRV_SCENARIO") == 0) && !strcmp(which, "weapons") && !IsNetworkOn() && TPS > 0) {
			VrvTestWeapons(Turn, TPS);
			return;
		}
		if((getenv_s(&size, which, sizeof(which), "VRV_SCENARIO") == 0) && !strcmp(which, "weaponfx") && !IsNetworkOn() && TPS > 0) {
			VrvTestWeaponFx(Turn, TPS);
			return;
		}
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
		if((getenv_s(&size, which, sizeof(which), "VRV_SCENARIO") == 0) && !strcmp(which, "campodwatch") && !IsNetworkOn() && (TPS > 0)) {
			VrvTestCamPodWatch(Turn, TPS);
			return;
		}
		if((getenv_s(&size, which, sizeof(which), "VRV_SCENARIO") == 0) && !strcmp(which, "campodlab") && !IsNetworkOn() && (TPS > 0)) {
			VrvTestCamPodLab(Turn, TPS);
			return;
		}
		if((getenv_s(&size, which, sizeof(which), "VRV_SCENARIO") == 0) && !strcmp(which, "damagecues") && !IsNetworkOn() && (TPS > 0)) {
			VrvTestDamageCues(Turn, TPS);
			return;
		}
		if((getenv_s(&size, which, sizeof(which), "VRV_SCENARIO") == 0) && !strcmp(which, "autobuildopen") && !IsNetworkOn() && (TPS > 0)) {
			VrvTestAutoBuildOpen(Turn, TPS);
			return;
		}
		if((getenv_s(&size, which, sizeof(which), "VRV_SCENARIO") == 0) && !strcmp(which, "radarline") && !IsNetworkOn() && (TPS > 0)) {
			VrvTestRadarLine(Turn, TPS);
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
