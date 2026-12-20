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
//   adaptivedefend  16 Defend craft at a new base with an enemy base 1300 m
//         away (VRV_ADEF_ENEMY, T-743): every 5 s how far each stands toward the enemy; an
//         enemy at the base at 60 s, gone by 100 s; done.txt at 150 s.
//         VRV_ADEF_CRAFT="odf,odf" names our craft (default ivtank,ivscout),
//         VRV_ADEF_HOLD=1 holds the raiders where they appear, VRV_ADEF_RAIDER
//         names them (default fvtank), VRV_ADEF_RUSH=1 sends them at the base,
//         VRV_ADEF_RAID_AT="ahead,side" places them (default 0,200);
//         VRV_ADEF_YANK=1 sends the craft attacking at 63 s 200 m behind the base;
//         every order change of our craft is logged (T-742).
//   gotowhere  What GetCurrentCommandWhere says of a Go To to a point (T-742):
//         a tank and a scout of the player's team sent behind a wall of
//         neutral recyclers, then onto a recycler's roof; every 0.5 s each
//         one's command, where and position; at 50-58 s the scout's Go To
//         is cut by an Attack whose target dies; done.txt at 70 s.
//   patrolspin  Four groups of three team 2 scouts (T-741): three sent to
//         CpuTactics::GoAll's spots 120 m ahead on lanes 400-800 m from the
//         player (GoAll's old rule every second, the rule of TacticsGoto.h,
//         one Go To), one left idle 54-78 m from the player; per second and
//         craft the degrees turned, metres moved, Go Tos; done.txt at 75 s.
//   pilotswarm  24 AI ships 170 m out eject at once among 8 held enemies
//         (T-820); per simulated second the wall time, the pilot controller's
//         calls and scans, landed.txt at 25 s and done.txt at 75 s.
//   scionjet  the weaponfx fight with each side's craft visible to the other
//         team every turn (T-814); per second the enemy craft's morph state
//         and orders; the launches are VRV.log "AI Jet:" lines.
//         VRV_PILOT_EVERY_CALL=1 restores the old per-call scan for an A/B.
//   aijetloop  (T-863) three stacked Scion scouts attack one player tank with
//         two player scouts held on the firing line; per second each scout's
//         position, command and the tank's health. The fixed rule (only
//         structures screen a shot) must produce no tactic 4 launches here;
//         done.txt at 25 s. VRV_AIJET_SEE_ALL=1 makes the lab craft see.
//   holeshade  54 bullet holes on the ground 10-35 m ahead of the player
//         (T-827), screenshots at 6 and 8 s, done.txt at 10 s: how a mark
//         takes the terrain's colour at the profile's holes.adapt.
//   sndpoints  (T-838) at 2 s builds five vrv_sndpoint objects around the
//         player (a loop in range, an interval sound, one past its range, an
//         unknown file, a label that is not a point's), logs each label read
//         back; runs the Sounds list's search; at 6 s logs what sounds; with
//         VRV_SNDPOINTS_SAVE=1 quicksaves at 7 s; done when the search ends
//         (at most 40 s). VRV_SNDPOINTS_LOAD=1 (a saved game) builds nothing
//         and logs the points and labels it finds at 4 s, done at 8 s.
//   holetargets  scouts beside the player fire at ibpgen, morock01, ibcrat01
//         and mobush01 40 m ahead (T-828); at 15 s logs the marks on each
//         and Draw's parent filter; screenshots at 12 and 15 s, done at 17 s.
//   holeedges  (T-831) 3..11 s: scouts pitched down shoot a neutral ibrecy's
//         ground pad; 11..21 s: others shoot an enemy ivscout and ivtank held
//         40 m ahead, an enemy scout behind shoots the player (cockpit view);
//         at 11 and 22 s logs holes per target (pad holes by height) and the
//         T-831 counters; screenshots at 10, 18 and 21 s, done at 24 s.
//   holeheal  scouts shoot four enemy tanks 40 m ahead for 8 s (T-830); then
//         a service truck, a service pod and AddHealth repair three of them,
//         the fourth stays hurt; logs hull and holes per tank every second,
//         screenshots at 12 s and 2 s after the truck's tank is whole.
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
#include <algorithm>
#include <map>
#include <set>
#include <utility>
#include <chrono>
#include <type_traits>
#include <AiCmds.h>
#include "VrvLog.h"
#include "ClassicWrecks.h"
#include "ExplosionWave.h"
#include "RecyclerDeploy.h"
#include "CombatVisuals.h"
#include "CombatBatch.h"
#include "PortableMapHost.h"
#include "PilotRetreat.h"
#include "DrivableCraft.h"
#include "EngineRowState.h"
#pragma push_macro("near")
#pragma push_macro("far")
#include "EngineApiProfile.h"
#include "EngineReticle.h"
#include "EngineThirdPerson.h"
#include "EngineMeshBuildGuard.h"
#pragma pop_macro("far")
#pragma pop_macro("near")
#include "TrackedTurretAim.h"
#include "CombatEvents.h"
#include "TacticsGoto.h"
#include "SoundPoints.h"
#include "SoundPointsHost.h"
#include "ArmoryMineProbe.h"
#include "AvionicsHost.h" // The MWS/CMS scenario drives the host's own test controls.
#include "EngineMapFog.h" // T-1105 fogsave/fogload read the fog's counts.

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
	getenv_s(&rotateSize, rotateMode, sizeof(rotateMode), "VRV_DEPLOY_ROTATE");
	const bool rotate = rotateMode[0] == '1' || !strcmp(rotateMode,"auto");
	const bool plainAfterRotate = rotateMode[0] == '1';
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
			const bool plain = plainAfterRotate || ((i % 4) == 0);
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
		VrvLog("TEST deploy %d %s t=%d: cmd %d hdg %.1f agl %.2f", i, (plainAfterRotate || !(i % 4)) ? "plain" : "vrv", t / TPS, (int)GetCurrentCommand(h), heading,
			p.y - TerrainFindFloor(p.x, p.z));
		if((t == 45 * TPS) && (i % 4) && !plainAfterRotate)
		{
			char name[64] = "";
			GetObjInfo(h,Get_CFG,name);
			const float exit = heading + ((!_strnicmp(name,"ibrecy",6) || !_strnicmp(name,"fbrecy",6)) ? 180.0f : 0.0f);
			float off = fmodf(exit - 90.0f * s_Quarter[i] + 540.0f, 360.0f) - 180.0f;
			char kind[64] = "";
			GetObjInfo(h,Get_GOClass,kind);
			const bool ok = !_stricmp(kind,"CLASS_RECYCLER") && (s_Quarter[i] >= 0) && (fabsf(off) < 1.0f);
			ok ? ++passed : ++failed;
			VrvLog("TEST deploy %d %s: %s faces %.1f, exit %.1f, middle quarter %d", i, ok ? "PASS" : "FAIL", name, heading, exit, s_Quarter[i]);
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

// Real native ejection and shots, in the isolated local weapon-effects scene.
// Keep the ejected pilot's native orders untouched and record its movement.
static inline void VrvTestCombatVisuals(int Turn,int TPS)
{
    static int first=-1;static Handle home=0,ship=0,pilot=0,patient=0,medic=0,hostile=0,pilotFoe=0;
    static Vector spawn;static std::vector<Handle> earlier;
    if(first<0)first=Turn;
    const int at=Turn-first,team=GetLocalPlayerTeamNumber(),enemyTeam=(team==2)?1:2;
    const Handle me=GetPlayerHandle(team);if(!me)return;
    VrvTestWeaponFx(Turn,TPS);
    if(at==4*TPS) {
        Matrix pose;GetPosition(me,pose);
        const auto place=[&](const char* odf,float front,float right) {
            const float x=pose.posit.x+pose.front.x*front+pose.right.x*right;
            const float z=pose.posit.z+pose.front.z*front+pose.right.z*right;
            return BuildObject(odf,team,Vector(x,TerrainFindFloor(x,z)+2,z));
        };
        // Ejection launches the pilot 100 m up and it glides home, so a ship
        // beside the recycler lands there. Put the ship far enough away that
        // the pilot lands with a real walk home ahead of it.
        home=GetObjectByTeamSlot(team,DLL_TEAM_SLOT_RECYCLER);
        if(!home)home=place("ibrecy",-120,0);
        const auto basePos=home?GetPosition(home):Vector(pose.posit.x-200,pose.posit.y,pose.posit.z);
        float ax=pose.posit.x-basePos.x,az=pose.posit.z-basePos.z;
        const float alen=std::hypot(ax,az);ax=alen>.01f?ax/alen:0;az=alen>.01f?az/alen:1;
        const auto far=[&](const char* odf,float front,float right) {
            const float x=pose.posit.x+ax*front+pose.right.x*right;
            const float z=pose.posit.z+az*front+pose.right.z*right;
            return BuildObject(odf,team,Vector(x,TerrainFindFloor(x,z)+2,z));
        };
        ship=far("ivscout",180,0);patient=place("ivscav",25,8);medic=place("ivserv",30,10);
        if(patient){SetMaxHealth(patient,60000);SetCurHealth(patient,60000);}
        // A real hostile course: its own damage is what a floating number can
        // honestly measure, and a service pod is what restores hull.
        const float hx=pose.posit.x+pose.front.x*35+pose.right.x*(-25);
        const float hz=pose.posit.z+pose.front.z*35+pose.right.z*(-25);
        hostile=BuildObject("fvscout",enemyTeam,Vector(hx,TerrainFindFloor(hx,hz)+2,hz));
        if(hostile){SetMaxHealth(hostile,60000);SetCurHealth(hostile,60000);SetIndependence(hostile,0);}
        // An enemy where the ejected pilot comes down, so its own retreat can
        // show whether it defends itself on the way home.
        pilotFoe=far("fvscout",195,25);
        if(pilotFoe){SetMaxHealth(pilotFoe,60000);SetCurHealth(pilotFoe,60000);SetIndependence(pilotFoe,0);}
        // Objects a mission builds itself start without the engine's per-team
        // visibility bits; a native enemy in play has them.
        for(Handle h:{patient,medic,hostile,pilotFoe,pilot})if(h)Vrv185SetVisibleTo(h,team,true);
        if(ship) {
            spawn=GetPosition(ship);size_t count=0;GetAllGameObjectHandles(count,nullptr);
            earlier.resize(count);if(count)GetAllGameObjectHandles(count,earlier.data());
            EjectPilot(ship);
        }
        VrvLog("TEST combat visuals: eject ship %d, recycler %d slot %d, patient %d medic %d",ship,home,GetObjectByTeamSlot(team,DLL_TEAM_SLOT_RECYCLER),patient,medic);
    }
    if(at>4*TPS && at<70*TPS && at%TPS==0) {
        if(!pilot) {
            size_t count=0;GetAllGameObjectHandles(count,nullptr);std::vector<Handle> handles(count);
            if(count && GetAllGameObjectHandles(count,handles.data()))for(Handle h:handles) {
                if(!h || IsPlayer(h) || !IsPerson(h) || GetTeamNum(h)!=team || std::find(earlier.begin(),earlier.end(),h)!=earlier.end())continue;
                const auto p=GetPosition(h);if(std::hypot(p.x-spawn.x,p.z-spawn.z)>35)continue;
                pilot=h;break;
            }
        }
        if(pilot && IsAround(pilot) && home && IsAround(home)) {
            const auto p=GetPosition(pilot),base=GetPosition(home);const auto stick=GetControls(pilot);
            char cfg[64]="",weapon[64]="";GetObjInfo(pilot,Get_CFG,cfg);GetObjInfo(pilot,Get_Weapon0Config,weapon);
            const Handle near=GetNearestEnemy(pilot,false,false,300.0f);
            const float reach=std::hypot(p.x-base.x,p.z-base.z)+0.0f;
            const auto velocity=GetVelocity(pilot);
            char type[64]="",aiRange[64]="",ordName[64]="",altName[64]="";
            GetObjInfo(pilot,Get_Weapon0GOClass,type);
            GetODFStringInherited(weapon,"WeaponClass","aiRange",aiRange,sizeof(aiRange));
            GetODFStringInherited(weapon,"WeaponClass","ordName",ordName,sizeof(ordName));
            GetODFStringInherited(weapon,"WeaponClass","altName",altName,sizeof(altName));
            VrvLog("TEST ejected pilot %d %s: command %d who %d target %d, base %.1fm (start %.1f), y %.1f floor %.1f home y %.1f vy %.1f, near %d at %.0fm, ammo %ld mask %ld %s, walk %+.2f/%+.2f fire %d, reason %d",
                pilot,cfg,static_cast<int>(GetCurrentCommand(pilot)),GetCurrentWho(pilot),GetTarget(pilot),reach,
                std::hypot(p.x-spawn.x,p.z-spawn.z),p.y,TerrainFindFloor(p.x,p.z),base.y,velocity.y,near,
                near?std::hypot(GetPosition(near).x-p.x,GetPosition(near).z-p.z):-1.0f,
                GetCurAmmo(pilot),GetWeaponMask(pilot),weapon,stick.braccel,stick.strafe,stick.fire?1:0,static_cast<int>(vrv::pilotretreat::reason));
            VrvLog("TEST pilot weapon: %s type %s aiRange '%s' ordName '%s' altName '%s'",
                weapon,type,aiRange,ordName,altName);
            {
                size_t n=0;GetAllGameObjectHandles(n,nullptr);std::vector<Handle> all(n);
                int foes=0,seen=0;float closest=0;Handle whom=0;
                if(n && GetAllGameObjectHandles(n,all.data()))for(Handle h:all) {
                    if(!h || h==pilot || !IsAround(h) || !IsAlive2(h))continue;
                    const int otherTeam=GetTeamNum(h);
                    if(otherTeam<=0 || otherTeam==GetTeamNum(pilot) || IsTeamAllied(GetTeamNum(pilot),otherTeam))continue;
                    ++foes;const auto at=GetPosition(h);const float gap=std::hypot(at.x-p.x,at.z-p.z);
                    if(IsVisibleTo(h,GetTeamNum(pilot)))++seen;
                    if(!whom || gap<closest){whom=h;closest=gap;}
                }
                VrvLog("TEST pilot field: pilot team %d, %zu objects, %d foes nearest %d at %.0fm, %d visible to pilot; near %d team %d visible %d",
                    GetTeamNum(pilot),n,foes,whom,closest,seen,near,near?GetTeamNum(near):0,
                    near?GetTeamNum(near)==GetTeamNum(pilot)?-1:(IsVisibleTo(near,GetTeamNum(pilot))?1:0):-1);
            }
        }
        // The engine refreshes per-team visibility every turn; a mission-built
        // object needs the bit again, while a native enemy already has it.
        for(Handle h:{patient,hostile,pilot,pilotFoe})if(h && IsAround(h))Vrv185SetVisibleTo(h,team,true);
        if(patient && IsAround(patient)) {
            const auto settings=vrv::combatvisuals::Current();
            size_t healing=0;for(const auto& n:vrv::combatvisuals::state.numbers.Visible())if(n.healing)++healing;
            VrvLog("TEST combat visuals: patient hull %ld/%ld visible %d, numbers on %d scope %d pending %zu visible %zu healing %zu",
                GetCurHealth(patient),GetMaxHealth(patient),IsVisibleTo(patient,team)?1:0,settings.numbers?1:0,settings.scope,
                vrv::combatvisuals::state.numbers.PendingCount(),vrv::combatvisuals::state.numbers.Visible().size(),healing);
            VrvLog("TEST combat visuals: measured %u damage events, %u pre-damage calls, %d pre-damage hits of %.0f, observer %d, hostile visible %d",vrv::combatvisuals::measured,
                vrv::combat::measureCalls,g_VrvTestDamageHits,g_VrvTestDamage,vrv::combat::healthObservers.damage?1:0,hostile && IsVisibleTo(hostile,team)?1:0);
            if(medic && IsAround(medic) && at>=26*TPS) {
                const auto m=GetPosition(medic),p=GetPosition(patient);char odf[64]="";GetObjInfo(medic,Get_CFG,odf);
                VrvLog("TEST combat visuals: medic %s command %d who %d, %.1fm from patient, ammo %ld/%ld, patient command %d",
                    odf,static_cast<int>(GetCurrentCommand(medic)),GetCurrentWho(medic),std::hypot(m.x-p.x,m.z-p.z),
                    GetCurAmmo(medic),GetMaxAmmo(medic),static_cast<int>(GetCurrentCommand(patient)));
            }
        }
        if(at% (5*TPS)==0)VrvLog("TEST combat visuals: impacts %u, mark submissions %u, number submissions %u, visible numbers %zu, rejected %u",
            vrv::combatvisuals::captured,vrv::combatvisuals::drawn,vrv::combatvisuals::drawnNumbers,
            vrv::combatvisuals::state.numbers.Visible().size(),vrv::combatvisuals::failedBatches);
    }
    // Real weapon damage: the hostile shoots the patient, so the engine's own
    // ordnance boundary runs the mission PreDamage the numbers listen to.
    if(at==8*TPS && patient && hostile && IsAround(patient) && IsAround(hostile)) {
        Attack(hostile,patient,1);
        g_VrvTestDamageVictim=patient;g_VrvTestDamageOwner=hostile;g_VrvTestDamageHits=0;g_VrvTestDamage=0.0f;g_VrvTestDamageOther=0;
        VrvLog("TEST combat visuals: hostile attacks patient at %.0fm",std::hypot(GetPosition(hostile).x-GetPosition(patient).x,GetPosition(hostile).z-GetPosition(patient).z));
    }
    // A real repair: the service truck's own Service order restores the hull.
    // Shields absorb the hostile's shots, so open a hull deficit first and
    // record whether the medic's repair reaches PreDamage (negative value).
    if(at==25*TPS && patient && IsAround(patient)){
        SetIndependence(patient,0);Stop(patient,1);SetCurHealth(patient,40000);
        // The truck wanders off with the fight; start it beside the patient.
        if(medic && IsAround(medic)){const auto p=GetPosition(patient);const float x=p.x+8,z=p.z+8;Matrix there;GetPosition(medic,there);there.posit=Vector(x,TerrainFindFloor(x,z)+2,z);SetPosition(medic,there);}
    }
    if(at==26*TPS && patient && medic && IsAround(patient) && IsAround(medic)) {
        Service(medic,patient,1);
        g_VrvTestDamageVictim=patient;g_VrvTestDamageOwner=medic;g_VrvTestDamageHits=0;g_VrvTestDamage=0.0f;g_VrvTestDamageOther=0;
        VrvLog("TEST combat visuals: service order given, hull %ld",GetCurHealth(patient));
    }
    if(at==7*TPS || at==8*TPS || at==11*TPS || at==14*TPS || at==22*TPS || at==29*TPS || at==31*TPS)IFace_ConsoleCmd("iface.screenshot");
}

// T-827: a fixed grid of bullet holes on the ground ahead of the player, for
// screenshots of the colour a mark takes from the surface (the probe profile
// sets holes.adapt). The marks go straight into the store Draw renders: the
// drawing is under test here, not the impact capture.
static inline void VrvTestHoleShade(int Turn,int TPS)
{
    static int first=-1;if(first<0)first=Turn;
    const int at=Turn-first;
    const Handle me=GetPlayerHandle(GetLocalPlayerTeamNumber());if(!me)return;
    if(at==3*TPS) {
        Matrix pose;GetPosition(me,pose);
        const float length=sqrtf(pose.front.x*pose.front.x+pose.front.z*pose.front.z);
        const float fx=length>.01f?pose.front.x/length:0.f,fz=length>.01f?pose.front.z/length:1.f;
        namespace cv=vrv::combatvisuals;
        int placed=0;const double now=GetTime();
        std::lock_guard<std::mutex> lock(cv::stateMutex);
        for(int row=0;row<6;++row)for(int column=-4;column<=4;++column) {
            const float ahead=10+row*5.f,side=column*2.5f;
            const float x=pose.posit.x+fx*ahead+fz*side,z=pose.posit.z+fz*ahead-fx*side;
            float height=0;Vector normal(0,1,0);
            if(!TerrainGetHeightAndNormal(Vector(x,0,z),height,normal,false))continue;
            cv::Mark mark;mark.normal={normal.x,normal.y,normal.z};
            mark.point={x+normal.x*.025f,height+normal.y*.025f,z+normal.z*.025f};
            mark.born=now;mark.seed=static_cast<unsigned>(row*9+column+5);mark.radius=.18f+static_cast<float>(mark.seed%11)*.007f;
            placed+=cv::state.marks.Push(mark,cv::state.settings.holeLimit)?1:0;
        }
        const auto& s=cv::state.settings;
        VrvLog("TEST hole shade: %d marks 10-35 m ahead; holes %d, adapt %.2f, alpha %.2f, size %.2f",placed,s.holes?1:0,s.holeAdapt,s.holeAlpha,s.holeSize);
    }
    if(at==6*TPS || at==8*TPS)IFace_ConsoleCmd("iface.screenshot");
    if(at==10*TPS) {
        VrvLog("TEST hole shade: done");
        char dir[512]="";size_t size=0;FILE* file=nullptr;
        if(getenv_s(&size,dir,sizeof(dir),"VRV_SIGNAL_DIR")==0 && dir[0] && strcat_s(dir,"\\done.txt")==0 && fopen_s(&file,dir,"w")==0 && file)fclose(file);
    }
}

// T-838: sound points without a player at the keys (see the list above).
static inline void VrvTestSndPoints(int Turn,int TPS)
{
    static int first=-1;if(first<0)first=Turn;
    const int at=Turn-first;
    char flag[8]="";size_t size=0;
    const bool load=getenv_s(&size,flag,sizeof(flag),"VRV_SNDPOINTS_LOAD")==0 && flag[0]=='1';
    flag[0]=0;
    const bool save=getenv_s(&size,flag,sizeof(flag),"VRV_SNDPOINTS_SAVE")==0 && flag[0]=='1';
    const Handle me=GetPlayerHandle(GetLocalPlayerTeamNumber());if(!me)return;
    static bool finished=false;if(finished)return;
    auto listPoints=[](const char* when) {
        size_t count=0;GetAllGameObjectHandles(count,nullptr);
        std::vector<Handle> all(count);if(count && !GetAllGameObjectHandles(count,all.data()))count=0;all.resize(count);
        int found=0;
        for(Handle h:all) {
            char odf[64]="";if(!GetObjInfo(h,Get_ODF,odf))continue;
            if(_strnicmp(odf,"vrv_sndpoint",12))continue;
            ++found;const char* label=GetLabel(h);Vector where(0,0,0);GetPosition(h,where);
            VrvLog("TEST sndpoints %s: point %d odf %s label '%s' at (%.0f, %.0f, %.0f)",when,static_cast<int>(h),odf,label?label:"(null)",where.x,where.y,where.z);
        }
        VrvLog("TEST sndpoints %s: %d points",when,found);
    };
    auto report=[](const char* when,bool step) {
        const auto c=vrv::soundpoints::Report(step);
        VrvLog("TEST sndpoints %s: player %d points, %d sounding, %d unreadable, paused %d; list %d names, search %s",when,c.points,c.sounding,c.unreadable,c.paused?1:0,c.names,c.searched?"done":"running");
        return c;
    };
    auto done=[&]() {
        finished=true;VrvLog("TEST sndpoints: done");
        char dir[512]="";size_t n=0;FILE* file=nullptr;
        if(getenv_s(&n,dir,sizeof(dir),"VRV_SIGNAL_DIR")==0 && dir[0] && strcat_s(dir,"\\done.txt")==0 && fopen_s(&file,dir,"w")==0 && file)fclose(file);
    };
    if(load) {
        if(at==4*TPS) {listPoints("loaded");report("loaded",false);}
        if(at==8*TPS) {report("loaded+4s",false);done();}
        return;
    }
    if(at==2*TPS) {
        Matrix pose;GetPosition(me,pose);
        const float length=sqrtf(pose.front.x*pose.front.x+pose.front.z*pose.front.z);
        const float fx=length>.01f?pose.front.x/length:0.f,fz=length>.01f?pose.front.z/length:1.f;
        struct Put {float ahead,side;const char* label;};
        const Put puts[]={
            {15,0,"vrvsnd:amb_wind.wav:80:300:0:0:100:20"},
            {0,30,"vrvsnd:rain.wav:60:150:3:50:150:10"},
            {600,0,"vrvsnd:water01.wav:80:200:0:0:100:20"},
            {0,-20,"vrvsnd:vrv_no_such_sound.wav:80:300:0:0:100:20"},
            {-25,0,"recycler"},
        };
        for(const Put& put:puts) {
            const float x=pose.posit.x+fx*put.ahead+fz*put.side,z=pose.posit.z+fz*put.ahead-fx*put.side;
            const Vector where(x,TerrainFindFloor(x,z)+2.f,z);
            const Handle h=BuildObject(vrv::soundpoints::kODF,0,where);
            if(!h) {VrvLog("TEST sndpoints: BuildObject(%s) failed",vrv::soundpoints::kODF);continue;}
            SetLabel(h,put.label);
            const char* back=GetLabel(h);
            VrvLog("TEST sndpoints built: point %d label '%s' read back '%s' (%s), around %d",static_cast<int>(h),put.label,back?back:"(null)",(back && !strcmp(back,put.label))?"same":"DIFFERENT",IsAround(h)?1:0);
        }
    }
    if(at>=TPS && at<40*TPS) {
        const auto c=vrv::soundpoints::Report(true);
        if(at==6*TPS) {listPoints("6s");report("6s",false);}
        if(save && at==7*TPS) {IFace_ConsoleCmd("game.quicksave");VrvLog("TEST sndpoints: game.quicksave sent");}
        if(at>=10*TPS && c.searched) {report("search ended",false);done();}
    }
    if(at==40*TPS) {report("40s",false);done();}
}

// T-828: real fire at a building, two props and a plant 40 m ahead of the
// player; scouts beside the player shoot them, so the holes land on the faces
// the camera sees. Logs, per target, the marks captured on it (parented to
// the object, or loose in the world on its surface) and what Draw's parent
// filter (Visible, IsAlive) says about it.
static inline void VrvTestHoleTargets(int Turn,int TPS)
{
    static int first=-1;if(first<0)first=Turn;
    const int at=Turn-first,team=GetLocalPlayerTeamNumber(),enemyTeam=(team==2)?1:2;
    const Handle me=GetPlayerHandle(team);if(!me)return;
    struct Target {const char* odf;int team;float side;Handle h,shooter;};
    static Target targets[]={{"ibpgen",0,-22,0,0},{"morock01",0,-6,0,0},{"ibcrat01",0,12,0,0},{"mobush01",0,24,0,0}};
    // T-839: VRV_HOLE_TARGET swaps the building (owner: "Power" got none),
    // VRV_HOLE_TARGET_OWN=1 gives it to the player's team and leaves its sight
    // bit to the engine, as in a real match.
    static char building[64]="ibpgen";static bool own=false;
    if(at==0) {
        size_t size=0;char value[64]="";
        if(getenv_s(&size,value,sizeof(value),"VRV_HOLE_TARGET")==0 && value[0])strcpy_s(building,value);
        own=getenv_s(&size,value,sizeof(value),"VRV_HOLE_TARGET_OWN")==0 && value[0]=='1';
    }
    targets[0].odf=building;
    targets[0].team=own?team:enemyTeam;
    static Matrix pose;
    // The player's ship is the camera: hold it where it started.
    if(at>3*TPS && at<17*TPS)SetPosition(me,pose);
    if(at==3*TPS) {
        GetPosition(me,pose);
        const float length=sqrtf(pose.front.x*pose.front.x+pose.front.z*pose.front.z);
        const float fx=length>.01f?pose.front.x/length:0.f,fz=length>.01f?pose.front.z/length:1.f;
        const auto ground=[&](float ahead,float side) {
            const float x=pose.posit.x+fx*ahead+fz*side,z=pose.posit.z+fz*ahead-fx*side;
            return Vector(x,TerrainFindFloor(x,z),z);
        };
        for(auto& t:targets) {
            t.h=BuildObject(t.odf,t.team,ground(40,t.side));
            if(t.h){SetMaxHealth(t.h,1000000);SetCurHealth(t.h,1000000);if(t.team!=team)Vrv185SetVisibleTo(t.h,team,true);}
            // Facing the target, so a straight shot (no aim) hits it: the AI
            // does not aim at a neutral object.
            Vector s=ground(4,t.side*.6f+(t.side<0?-4.f:4.f));s.y+=2;
            const Vector aim=ground(40,t.side);float dx=aim.x-s.x,dz=aim.z-s.z;const float d=sqrtf(dx*dx+dz*dz);
            dx=d>.01f?dx/d:fx;dz=d>.01f?dz/d:fz;
            Matrix facing=pose;facing.front=Vector(dx,0,dz);facing.up=Vector(0,1,0);facing.right=Vector(dz,0,-dx);facing.posit=s;
            t.shooter=BuildObject("ivscout",team,facing);
            if(t.shooter){SetIndependence(t.shooter,0);SetMaxHealth(t.shooter,1000000);SetCurHealth(t.shooter,1000000);}
            VrvLog("TEST hole targets: built %s %d (team %d) for shooter %d",t.odf,t.h,t.team,t.shooter);
        }
    }
    if(at>4*TPS && at<14*TPS)for(auto& t:targets)if(t.h && t.shooter && IsAround(t.h) && IsAround(t.shooter))FireAt(t.shooter,0,false);
    if(at==15*TPS) {
        namespace cv=vrv::combatvisuals;
        std::lock_guard<std::mutex> lock(cv::stateMutex);
        for(auto& t:targets) {
            if(!t.h || !IsAround(t.h)){VrvLog("TEST hole targets: %s gone",t.odf);continue;}
            const unsigned id=static_cast<unsigned>(t.h)&0xfffff;const Vector c=GetPosition(t.h);
            int parented=0,raised=0,flat=0;
            const Vector mine=GetPosition(me);const cv::Point me3{mine.x,mine.y,mine.z};
            cv::state.marks.Nearby(me3,400,[&](int,const cv::Mark& m) {
                if(m.parent){if(m.parent==id)++parented;return true;}
                if(std::hypot(m.point.x-c.x,m.point.z-c.z)>12)return true;
                ++(m.point.y-TerrainFindFloor(m.point.x,m.point.z)>.4f?raised:flat);return true;
            });
            char kind[64]="";GetObjInfo(t.h,Get_GOClass,kind);Handle copy=t.h;
            VrvLog("TEST hole targets: %s %s team %d: %d marks on the object, %d loose above ground, %d on the ground near it; Visible %d IsAlive %d IsAlive2 %d",
                t.odf,kind,GetTeamNum(t.h),parented,raised,flat,(IsAround(t.h) && IsVisibleTo(t.h,team))?1:0,IsAlive(copy)?1:0,IsAlive2(t.h)?1:0);
        }
        VrvLog("TEST hole targets: %d marks stored, %d on objects",cv::state.marks.Count(),cv::state.marks.Attached());
    }
    if(at==12*TPS || at==15*TPS)IFace_ConsoleCmd("iface.screenshot");
    if(at==17*TPS) {
        VrvLog("TEST hole targets: done");
        char dir[512]="";size_t size=0;FILE* file=nullptr;
        if(getenv_s(&size,dir,sizeof(dir),"VRV_SIGNAL_DIR")==0 && dir[0] && strcat_s(dir,"\\done.txt")==0 && fopen_s(&file,dir,"w")==0 && file)fclose(file);
    }
}

// Sample the tracked camera and gun across pose changes in the real game.
static inline void VrvTestTrackedCamera(int at,int tps,int team)
{
    static Handle tank=0;
    static Matrix pose;
    static Vector initialAim;
    static const bool cockpit=GetEnvironmentVariableA("VRV_TEST_TRACKED_COCKPIT",nullptr,0)!=0;
    const char* models[]{"ivatank","ivrckt","fvatank"};
    const int variant=(at-10*tps)/(6*tps),sample=(at-10*tps)%(6*tps);
    const char* odf=models[variant];
    int world=-1,mode=-1;
    auto* image=vrv::engine185::VerifiedApiImage(GetModuleHandleW(nullptr));
    if(!vrv::engine185::ReadReticleView(image,world,mode))return;
    if(sample==0) {
        reinterpret_cast<int*>(image+0xa87b730)[world]=0;
        GetPosition(GetPlayerHandle(team),pose);
        pose.posit.x+=20;
        pose.posit.y=TerrainFindFloor(pose.posit.x,pose.posit.z)+5;
        pose=Matrix(Vector(1,0,0),Vector(0,1,0),Vector(0,0,1),pose.posit);
        tank=BuildObject(odf,team,pose);
        if(tank) {
            SetAsUser(tank,team);
            SetCurAmmo(tank,GetMaxAmmo(tank));
        }
    }
    if(sample==tps && tank)
        reinterpret_cast<int*>(image+0xa87b730)[world]=cockpit?0:(variant==1?1:2);
    if(sample==2*tps && tank) {
        const auto& state=vrv::trackedturret::aim[world];
        initialAim=Vector(state.direction[0],state.direction[1],state.direction[2]);
    }
    if(sample>=3*tps && sample<=4*tps && tank) {
        const float yaw=1.13f,pitch=.23f,roll=.17f;
        const Vector front(sinf(yaw)*cosf(pitch),sinf(pitch),cosf(yaw)*cosf(pitch));
        const Vector side(cosf(yaw),0,-sinf(yaw));
        const Vector up(-sinf(yaw)*sinf(pitch),cosf(pitch),-cosf(yaw)*sinf(pitch));
        const auto combine=[](const Vector& a,float x,const Vector& b,float y) {
            return Vector(a.x*x+b.x*y,a.y*x+b.y*y,a.z*x+b.z*y);
        };
        Matrix tilted(combine(side,cosf(roll),up,sinf(roll)),combine(up,cosf(roll),side,-sinf(roll)),front,pose.posit);
        tilted.posit.z+=static_cast<float>(sample-3*tps)*.2f;
        SetPosition(tank,tilted);
    }
    if(sample>4*tps && sample<5*tps && tank)FireAt(tank,0,false);
    if((sample==2*tps || sample==4*tps) && tank) {
        const auto& state=vrv::trackedturret::aim[world];
        Vector eye,look;
        GetCameraPosition(eye,look);
        if(cockpit && mode==0) {
            auto& camera=vrv::thirdperson::cockpit[world];
            VrvLog("TEST tracked camera: %s cockpit lateral drift native %.5f stable %.5f active %d",
                odf,camera.nativeDrift,camera.stableDrift,camera.craft!=nullptr);
            camera.nativeDrift=camera.stableDrift=0;
        }
        const Vector aim(state.direction[0],state.direction[1],state.direction[2]);
        const int rays=mode==0?0:*reinterpret_cast<const int*>(image+0xa87cbd8);
        const auto* weapon=reinterpret_cast<const float*>(image+0x828160)+8;
        const float weaponLength=sqrtf(weapon[0]*weapon[0]+weapon[1]*weapon[1]+weapon[2]*weapon[2]);
        const float weaponDot=rays>0 && weaponLength>.01f?(weapon[0]*aim.x+weapon[1]*aim.y+weapon[2]*aim.z)/weaponLength:0;
        VrvLog("TEST tracked camera: %s second %d mode %d initial dot %.5f camera dot %.5f weapon dot %.5f rays %d active %d origin %.3f %.3f input %.4f %.4f",
            odf,sample/tps,mode,initialAim.x*aim.x+initialAim.y*aim.y+initialAim.z*aim.z,
            look.x*aim.x+look.y*aim.y+look.z*aim.z,weaponDot,rays,state.hasDirection,state.x,state.z,state.inputX,state.inputY);
    }
}

// Exercise the native base HUD and a retreating pilot in the same local map.
static inline void VrvTestBaseBoarding(int turn, int tps)
{
    static int start=turn;
    static Handle pilot=0, craft=0, terminal=0;
    static bool ordered=false, boarded=false;
    const int at=turn-start, team=GetLocalPlayerTeamNumber();
    const Handle me=GetPlayerHandle(team);
    if(!me)return;
    if(at==5*tps) {
        Matrix view;
        GetPosition(me,view);
        const auto spot=[&](float forward,float right) {
            const float x=view.posit.x+view.front.x*forward+view.right.x*right;
            const float z=view.posit.z+view.front.z*forward+view.right.z*right;
            return Vector(x,TerrainFindFloor(x,z)+1,z);
        };
        const Handle home=BuildObject("ibrecy",team,spot(130,-80));
        BuildObject("ibfact",team,spot(155,-68));
        BuildObject("ibarmo",team,spot(155,-40));
        BuildObject("ibpgen",team,spot(135,-100));
        BuildObject("ibpgen",team,spot(150,-100));
        terminal=BuildObject("ibcbun",team,spot(130,-110));
        SetPower(team,20);
        pilot=BuildObject("ispilo",team,spot(35,4));
        craft=BuildEmptyCraftNear(me,"ivscout",team,14,20);
        if(craft) {
            Matrix pose;
            GetPosition(craft,pose);
            pose.posit=spot(42,12);
            SetPosition(craft,pose);
        }
        if(pilot && home)Goto(pilot,home,1);
        const Handle enemy=BuildObject("fvscout",team==1?2:1,spot(80,-10));
        if(enemy){SetIndependence(enemy,0);SetMaxHealth(enemy,100000);SetCurHealth(enemy,100000);}
        VrvLog("TEST base boarding: pilot %d empty craft %d native pilot %d terminal %d enemy %d home %d",pilot,craft,
            craft?HasPilot(craft):0,terminal,enemy,home);
    }
    if(pilot && IsAround(pilot) && !ordered && GetCurrentCommand(pilot)==CMD_GET_IN && GetCurrentWho(pilot)==craft) {
        ordered=true;
        VrvLog("TEST base boarding: native boarding order accepted");
    }
    if(craft && IsAround(craft) && !boarded && HasPilot(craft)) {
        boarded=true;
        VrvLog("TEST base boarding: pilot entered empty craft");
    }
    if(at==9*tps) {
        VrvLog("TEST base boarding: terminal powered %d top icon visible %d old row visible %d",terminal && IsPowered(terminal),
            IFace_IsVisible("|VrvSatellite"),IFace_IsVisible("|VrvCommand4Satellite"));
        IFace_ConsoleCmd("iface.screenshot");
    }
    if(at>=10*tps && at<28*tps)VrvTestTrackedCamera(at,tps,team);
    if(at==29*tps) {
        char dir[512]{};size_t size=0;FILE* file=nullptr;
        if(!getenv_s(&size,dir,sizeof(dir),"VRV_SIGNAL_DIR") && dir[0] &&
           !strcat_s(dir,"\\done.txt") && !fopen_s(&file,dir,"w") && file)fclose(file);
    }
}

static inline void VrvTestDeathRagdoll(int turn, int tps)
{
    static int start = turn;
    static Handle pilot = 0, walker = 0, scout = 0;
    static Handle family[5] = {};
    static const char* walkerFamily = std::getenv("VRV_WALKER_FAMILY");
    static Vector cameraEye, cameraDirection;
    static bool filming = false;
    const int elapsed = turn - start;
    // Additional factions may compile shaders on their first visible frame.
    const int spawnAt = (walkerFamily ? 10 : 2) * tps;
    const bool extended = walkerFamily && std::strcmp(walkerFamily, "extra") == 0;
    const int deathAt = spawnAt + (extended ? 7 : walkerFamily ? 4 : 2) * tps;
    const auto player = GetPlayerHandle();
    if(!player) return;
    if(elapsed == spawnAt) {
        Matrix pose;
        GetPosition(player, pose);
        const float heading = std::atan2(pose.front.x, pose.front.z);
        const Vector forward(std::sin(heading), 0, std::cos(heading));
        const Vector right(forward.z, 0, -forward.x);
        const auto target = [&](float ahead, float side) {
            const float x = pose.posit.x + forward.x * ahead + right.x * side;
            const float z = pose.posit.z + forward.z * ahead + right.z * side;
            return Vector(x, TerrainFindFloor(x, z) + 1, z);
        };
        const auto eye = target(walkerFamily ? 0.0f : 3.0f, 0);
        const auto focus = target(walkerFamily ? 60.0f : 23.0f, 0);
        cameraEye = Vector(eye.x, eye.y + (walkerFamily ? 7.0f : 2.2f), eye.z);
        cameraDirection = Vector(focus.x-cameraEye.x, focus.y+2.5f-cameraEye.y, focus.z-cameraEye.z);
        const float length=std::sqrt(cameraDirection.x*cameraDirection.x+cameraDirection.y*cameraDirection.y+
            cameraDirection.z*cameraDirection.z);
        cameraDirection.x/=length; cameraDirection.y/=length; cameraDirection.z/=length;
        filming = CameraReady();
        const int team = GetLocalPlayerTeamNumber();
        if(walkerFamily) {
            const char* stock[] = {"ivwalk", "fvwalk", "ivcons", "fvcons"};
            const char* extra[] = {"cvwalk", "cvcons", "evwalk", "evcons", "evlegs_vsr"};
            const int count = extended ? 5 : 4;
            const auto* kinds = extended ? extra : stock;
            const float spacing = extended ? 13.0f : 15.0f;
            for(int i = 0; i < count; ++i) {
                family[i] = BuildObject(kinds[i], team, target(60, spacing * (i - 0.5f * (count - 1))));
                char config[64]{};
                char kind[64]{};
                GetObjInfo(family[i], Get_CFG, config);
                GetObjInfo(family[i], Get_GOClass, kind);
                const auto carrier = std::string("vrv_body_") + kinds[i] + ".odf";
                VrvLog("TEST ragdoll: walker family %s %d cfg=%s class=%s carrier=%d",
                    kinds[i], family[i], config, kind, DoesFileExist(carrier.c_str()));
            }
        } else {
            pilot = BuildObject("ispilo", team, target(17, -5));
            walker = BuildObject("ivwalk", team, target(24, 0));
            scout = BuildObject("ivscout", team, target(18, 6));
            VrvLog("TEST ragdoll: pilot %d, walker %d, scout %d", pilot, walker, scout);
        }
    }
    if(filming) SetCameraPosition(cameraEye, cameraDirection);
    if(elapsed == deathAt) {
        for(Handle unit : family) if(unit) Damage(unit, player, 1000000);
        if(pilot) Damage(pilot, player, 1000000);
        if(walker) Damage(walker, player, 1000000);
        if(scout) {
            SetVelocity(scout, Vector(5, 1, 1));
            Vrv185TestSnipe(scout, player);
        }
    }
    // The fall, sampled from the first frame to the resting pose.
    const int afterDeath = elapsed - deathAt;
    if(afterDeath == 1 || afterDeath == 4 || afterDeath == 9 || afterDeath == 18 ||
       afterDeath == 36 || afterDeath == 2 * tps || afterDeath == 3 * tps - 4 ||
       afterDeath == 3 * tps || afterDeath == 4 * tps || afterDeath == 5 * tps)
        IFace_ConsoleCmd("iface.screenshot");
    if(afterDeath == 11 * tps / 2) {
        if(filming) { CameraFinish(); filming = false; }
        char dir[512] = "";
        size_t size = 0;
        FILE* file = nullptr;
        if(!getenv_s(&size, dir, sizeof(dir), "VRV_SIGNAL_DIR") && dir[0] &&
           !strcat_s(dir, "\\done.txt") && !fopen_s(&file, dir, "w") && file) fclose(file);
    }
}

// T-955: the player's craft takes a stock mortar in slot 2 and the
// first-person ladder is shown; screenshots at 5 s and 7 s hold the rungs and
// VRV.log records the weapon, its selected mask and the camera it projected.
static inline void VrvTestMortarLadder(int turn, int tps)
{
    static int start = turn;
    static bool armed = false;
    const auto player = GetPlayerHandle();
    if(!player) return;
    if(!armed) {
        armed = true;
        GiveWeapon(player, 1, "gmortar");
        SetWeaponMask(player, 2);
        char cfg[64] = "", weapon[64] = "";
        GetObjInfo(player, Get_CFG, cfg);
        GetObjInfo(player, Get_Weapon1Config, weapon);
        VrvLog("TEST mortar ladder: %s slot 2 = %s, mask %ld", cfg, weapon, GetWeaponMask(player));
    }
    const int elapsed = turn - start;
    // T-964: a craft can hold the mortar behind another selected bit. From
    // four seconds both slot 1 (a gun) and slot 2 (the mortar) are selected,
    // so a first-set-bit-only test hides the ladder for every later capture.
    if(elapsed == 4 * tps) {
        // A real non-mortar (Thumper, wpnCategory SPEC) in slot 1 so the
        // first set bit is not a mortar; the mortar stays in slot 2.
        GiveWeapon(player, 0, "gthumper");
        SetWeaponMask(player, 3);
        VrvLog("TEST mortar ladder: thumper in slot 1, mortar in slot 2, mask %ld", GetWeaponMask(player));
    }
    if(elapsed > 5 * tps && elapsed < 7 * tps) Vrv185SetPitch(player, 0.35f);
    if(elapsed == 5 * tps || elapsed == 7 * tps) {
        Vector eye, look;
        GetCameraPosition(eye, look);
        VrvLog("TEST mortar ladder: capture at %d s, camera elevation %.2f degrees",
            elapsed / tps, std::atan2(look.y, std::hypot(look.x, look.z)) * 57.29578f);
        IFace_ConsoleCmd("iface.screenshot");
    }
    if(elapsed == 8 * tps) {
        GiveWeapon(player, 1, "gmdmgun");
        SetWeaponMask(player, 2);
    }
    if(elapsed == 9 * tps) {
        IFace_ConsoleCmd("iface.screenshot");
    }
    if(elapsed == 9 * tps + 4) {
        GiveWeapon(player, 1, "gpopgun");
        SetWeaponMask(player, 2);
    }
    if(elapsed == 10 * tps) {
        IFace_ConsoleCmd("iface.screenshot");
    }
    if(elapsed == 10 * tps + 4) {
        SetWeaponMask(player, 1);
    }
    if(elapsed == 11 * tps) {
        IFace_ConsoleCmd("iface.screenshot");
    }
    if(elapsed == 12 * tps) {
        char dir[512] = "";
        size_t size = 0;
        FILE* file = nullptr;
        if(!getenv_s(&size, dir, sizeof(dir), "VRV_SIGNAL_DIR") && dir[0] &&
           !strcat_s(dir, "\\done.txt") && !fopen_s(&file, dir, "w") && file) fclose(file);
    }
}

static inline void VrvTestSkinHoles(int Turn,int TPS,bool signal=true)
{
    static int first=-1;if(first<0)first=Turn;
    const int at=Turn-first,team=GetLocalPlayerTeamNumber();
    const Handle me=GetPlayerHandle(team);if(!me)return;
    namespace cv=vrv::combatvisuals;
    struct Target {const char* odf;float side;Handle h,shooter;};
    static Target targets[]={{"fvtank",-14,0,0},{"ivcons",0,0,0},{"fvscout",14,0,0},{"ivscout",28,0,0}};
    static Matrix pose;
    if(at>3*TPS && at<19*TPS)SetPosition(me,pose);
    if(at==3*TPS) {
        GetPosition(me,pose);
        const float length=sqrtf(pose.front.x*pose.front.x+pose.front.z*pose.front.z);
        const float fx=length>.01f?pose.front.x/length:0.f,fz=length>.01f?pose.front.z/length:1.f;
        const auto ground=[&](float ahead,float side) {
            const float x=pose.posit.x+fx*ahead+fz*side,z=pose.posit.z+fz*ahead-fx*side;
            return Vector(x,TerrainFindFloor(x,z),z);
        };
        for(auto& t:targets) {
            t.h=BuildObject(t.odf,team,ground(30,t.side));
            if(t.h){SetMaxHealth(t.h,1000000);SetCurHealth(t.h,1000000);}
            Vector s=ground(4,t.side*.6f+(t.side<0?-3.f:t.side>0?3.f:0.f));s.y+=2;
            const Vector aim=ground(30,t.side);float dx=aim.x-s.x,dz=aim.z-s.z;const float d=sqrtf(dx*dx+dz*dz);
            dx=d>.01f?dx/d:fx;dz=d>.01f?dz/d:fz;
            Matrix facing=pose;facing.front=Vector(dx,0,dz);facing.up=Vector(0,1,0);facing.right=Vector(dz,0,-dx);facing.posit=s;
            t.shooter=BuildObject("ivscout",team,facing);
            if(t.shooter){SetIndependence(t.shooter,0);SetMaxHealth(t.shooter,1000000);SetCurHealth(t.shooter,1000000);}
            VrvLog("TEST skin holes: built %s %d for shooter %d",t.odf,t.h,t.shooter);
            if(!signal)VrvMovingHoleTargets().push_back(t.h);
        }
    }
    if(at>4*TPS && at<11*TPS)for(auto& t:targets)if(t.h && t.shooter && IsAround(t.h) && IsAround(t.shooter))FireAt(t.shooter,0,false);
    const auto report=[&](const char* when) {
        std::lock_guard<std::mutex> lock(cv::stateMutex);
        for(auto& t:targets) {
            if(!t.h || !IsAround(t.h)){VrvLog("TEST skin holes: %s: %s gone",when,t.odf);continue;}
            const unsigned id=static_cast<unsigned>(t.h)&0xfffff;const Vector c=GetPosition(t.h);
            int marks=0,skin=0,live=0;float farthest=0,nearest=1e9f;
            const Vector mine=GetPosition(me);const cv::Point me3{mine.x,mine.y,mine.z};
            cv::state.marks.Nearby(me3,400,[&](int,const cv::Mark& m) {
                if(m.parent!=id)return true;
                ++marks;if(m.skinTriangle<0)return true;
                ++skin;cv::Point p{};
                if(cv::skinMarkPoint && cv::skinMarkPoint(m,t.h,p)){++live;const float d=std::sqrt((p.x-c.x)*(p.x-c.x)+(p.y-c.y)*(p.y-c.y)+(p.z-c.z)*(p.z-c.z));
                    farthest=(std::max)(farthest,d);nearest=(std::min)(nearest,d);}
                return true;
            });
            VrvLog("TEST skin holes: %s: %s: %d marks, %d on its skin, %d with a live point %.2f..%.2f m from its centre; deployed %d",
                when,t.odf,marks,skin,live,live?nearest:0.f,farthest,IsDeployed(t.h)?1:0);
        }
        VrvLog("TEST skin holes: %s: %u skin holes, %u draws without a pose, %u craft holes, %u refused over an edge or moving, %d marks stored",
            when,cv::skinHoles,cv::skinUnposed,cv::craftHoles,cv::edgeMisses,cv::state.marks.Count());
    };
    // Pictures: the player steps up to 12 m from the Constructor (the shot
    // side faces the player), then back to 20 m to see all three moved.
    const auto step=[&](float ahead) {
        const float length=sqrtf(pose.front.x*pose.front.x+pose.front.z*pose.front.z);
        if(length<.01f)return;
        pose.posit.x+=pose.front.x/length*ahead;pose.posit.z+=pose.front.z/length*ahead;
        pose.posit.y=TerrainFindFloor(pose.posit.x,pose.posit.z)+2;
    };
    if(at==11*TPS){report("shot");step(18);}
    if(at==12*TPS && signal)IFace_ConsoleCmd("iface.screenshot");
    if(at==14*TPS)step(-8);
    if(at==13*TPS) {
        if(targets[0].h && IsAround(targets[0].h))SetCommand(targets[0].h,CMD_MORPH_SETDEPLOYED,1);
        if(targets[1].h && IsAround(targets[1].h)){Vector p=GetPosition(targets[1].h);p.x+=pose.right.x*10;p.z+=pose.right.z*10;Goto(targets[1].h,p,1);}
    }
    if(at==17*TPS){report("moved");if(signal)IFace_ConsoleCmd("iface.screenshot");}
    if(at==19*TPS && signal) {
        VrvLog("TEST skin holes: done");
        char dir[512]="";size_t size=0;FILE* file=nullptr;
        if(getenv_s(&size,dir,sizeof(dir),"VRV_SIGNAL_DIR")==0 && dir[0] && strcat_s(dir,"\\done.txt")==0 && fopen_s(&file,dir,"w")==0 && file)fclose(file);
    }
}

// T-860/T-812 M1: the avionics track alert. Enemy A attacks the player (the
// only valid track); enemy B drives elsewhere and enemy C attacks a friendly
// scout (neither may track). Visibility is the engine's own: no
// SetVisibleTo. The player turns 90 degrees at 11 s (the clock bearing must
// follow the view), A is removed at 14 s (THREAT CLEARED at once).
static inline void VrvTestAvionics(int Turn,int TPS)
{
    static int first=-1;if(first<0)first=Turn;
    const int at=Turn-first,team=GetLocalPlayerTeamNumber(),enemyTeam=(team==2)?1:2;
    const Handle me=GetPlayerHandle(team);if(!me)return;
    static Handle a=0,b=0,c=0,friendly=0;
    static Matrix pose;
    const auto ground=[&](float ahead,float side) {
        const float length=sqrtf(pose.front.x*pose.front.x+pose.front.z*pose.front.z);
        const float fx=length>.01f?pose.front.x/length:0.f,fz=length>.01f?pose.front.z/length:1.f;
        const float x=pose.posit.x+fx*ahead+fz*side,z=pose.posit.z+fz*ahead-fx*side;
        return Vector(x,TerrainFindFloor(x,z),z);
    };
    if(at>3*TPS && at<18*TPS){SetPosition(me,pose);SetCurHealth(me,GetMaxHealth(me));}
    if(at==3*TPS) {
        GetPosition(me,pose);
        a=BuildObject("fvscout",enemyTeam,ground(110,60));
        b=BuildObject("fvscout",enemyTeam,ground(90,-70));
        friendly=BuildObject("ivscout",team,ground(60,-140));
        c=BuildObject("fvscout",enemyTeam,ground(80,-170));
        for(Handle h:{a,b,c,friendly})if(h){SetMaxHealth(h,1000000);SetCurHealth(h,1000000);}
        if(friendly)SetIndependence(friendly,0);
        if(a)Attack(a,me,1);
        if(b)Goto(b,ground(400,-300),1);
        if(c&&friendly)Attack(c,friendly,1);
        VrvLog("TEST avionics: built attacker %d, wanderer %d, ally-attacker %d at friendly %d (team %d vs %d)",a,b,c,friendly,team,enemyTeam);
    }
    if(at>3*TPS && at%TPS==0 && at<=18*TPS) {
        const auto line=[&](const char* name,Handle h) {
            if(!h||!IsAround(h)){VrvLog("TEST avionics: %ds %s gone",at/TPS,name);return;}
            const Vector p=GetPosition(h),m=GetPosition(me);
            VrvLog("TEST avionics: %ds %s target=%s visible=%d %.0f m",at/TPS,name,GetTarget(h)==me?"player":GetTarget(h)?"other":"none",
                IsVisibleTo(h,team)?1:0,sqrtf((p.x-m.x)*(p.x-m.x)+(p.y-m.y)*(p.y-m.y)+(p.z-m.z)*(p.z-m.z)));
        };
        line("A",a);line("B",b);line("C",c);
    }
    if(at==9*TPS)IFace_ConsoleCmd("iface.screenshot");
    if(at==11*TPS){const Vector f=pose.front;pose.front=Vector(-f.z,f.y,f.x);
        pose.right=Vector(pose.front.z,0,-pose.front.x);VrvLog("TEST avionics: player turned 90 degrees left");}
    if(at==13*TPS)IFace_ConsoleCmd("iface.screenshot");
    if(at==14*TPS && a && IsAround(a)){RemoveObject(a);VrvLog("TEST avionics: attacker removed");}
    if(at==14*TPS+TPS/2)IFace_ConsoleCmd("iface.screenshot");
    if(at==18*TPS) {
        VrvLog("TEST avionics: done");
        char dir[512]="";size_t size=0;FILE* file=nullptr;
        if(getenv_s(&size,dir,sizeof(dir),"VRV_SIGNAL_DIR")==0 && dir[0] && strcat_s(dir,"\\done.txt")==0 && fopen_s(&file,dir,"w")==0 && file)fclose(file);
    }
}

// T-834: the missile warning and the CMS. Two hostile guided projectiles on
// the flat test map: one homing on the player, one on a friendly recycler (the
// decoy: its engine target is another unit, so it may never warn). The CMS
// press at 10 s clears the confirmed target; a second projectile built at 14 s
// is removed at 18 s (SIGNAL_LOST, then the clear). A TVL failure is injected
// at 15 s: FAILED for 6 s, then the one bounded restart.
static inline void VrvTestMissiles(int Turn,int TPS)
{
    static int first=-1;if(first<0)first=Turn;
    const int at=Turn-first,team=GetLocalPlayerTeamNumber(),enemyTeam=(team==2)?1:2;
    const Handle me=GetPlayerHandle(team);if(!me)return;
    static Handle homing=0,decoy=0,second=0,friendly=0;
    static Matrix pose;
    const auto ground=[&](float ahead,float side) {
        const float length=sqrtf(pose.front.x*pose.front.x+pose.front.z*pose.front.z);
        const float fx=length>.01f?pose.front.x/length:0.f,fz=length>.01f?pose.front.z/length:1.f;
        const float x=pose.posit.x+fx*ahead+fz*side,z=pose.posit.z+fz*ahead-fx*side;
        return Vector(x,TerrainFindFloor(x,z),z);
    };
    if(at>3*TPS && at<24*TPS){SetPosition(me,pose);SetCurHealth(me,GetMaxHealth(me));}
    if(at==3*TPS) {
        GetPosition(me,pose);
        friendly=BuildObject("ivrecy",team,ground(70,-120));
        if(friendly){SetIndependence(friendly,0);SetMaxHealth(friendly,1000000);SetCurHealth(friendly,1000000);}
        homing=BuildObject("cpcruise",enemyTeam,ground(420,40));
        decoy=BuildObject("cpcruise",enemyTeam,ground(260,-160));
        if(homing)SetTarget(homing,me);
        if(decoy&&friendly)SetTarget(decoy,friendly);
        // Built projectiles start at rest on the flat map: give the homing one
        // the speed its ODF would launch with, aimed at the player, so the
        // closing test has real motion to measure.
        if(homing) {
            const float length=sqrtf(pose.front.x*pose.front.x+pose.front.z*pose.front.z);
            const float fx=length>.01f?pose.front.x/length:0.f,fz=length>.01f?pose.front.z/length:1.f;
            SetVelocity(homing,Vector(-fx*30,0,-fz*30));
        }
        VrvLog("TEST missiles: built homing %d (target %s), decoy %d (target %s), friendly %d",
            homing,GetTarget(homing)==me?"player":GetTarget(homing)?"other":"none",
            decoy,GetTarget(decoy)==friendly?"friendly":GetTarget(decoy)?"other":"none",friendly);
    }
    // BuildObject may leave a projectile untargeted for a tick: retry a few
    // times, and log the engine's answer instead of assuming it.
    if(at>=4*TPS&&at<=6*TPS) {
        if(homing&&IsAround(homing)&&GetTarget(homing)!=me)SetTarget(homing,me);
        if(decoy&&friendly&&IsAround(decoy)&&GetTarget(decoy)!=friendly)SetTarget(decoy,friendly);
    }
    if(at>3*TPS && at%TPS==0 && at<=22*TPS) {
        const auto line=[&](const char* name,Handle h) {
            if(!h||!IsAround(h)){VrvLog("TEST missiles: %ds %s gone",at/TPS,name);return;}
            const Vector p=GetPosition(h),m=GetPosition(me);
            VrvLog("TEST missiles: %ds %s target=%s %.0f m",at/TPS,name,
                GetTarget(h)==me?"player":GetTarget(h)?"other":"none",
                sqrtf((p.x-m.x)*(p.x-m.x)+(p.y-m.y)*(p.y-m.y)+(p.z-m.z)*(p.z-m.z)));
        };
        line("homing",homing);line("decoy",decoy);line("second",second);
    }
    if(at==8*TPS)IFace_ConsoleCmd("iface.screenshot");
    if(at==10*TPS) {
        vrv::avionics::TestCountermeasure();
        VrvLog("TEST missiles: CMS pressed; homing target now %s",
            GetTarget(homing)==me?"player":GetTarget(homing)?"other":"none");
    }
    if(at==12*TPS)IFace_ConsoleCmd("iface.screenshot");
    if(at==14*TPS) {
        second=BuildObject("cpcruise",enemyTeam,ground(300,-60));
        if(second)SetTarget(second,me);
        VrvLog("TEST missiles: second missile %d (target %s)",second,
            GetTarget(second)==me?"player":GetTarget(second)?"other":"none");
    }
    if(at==15*TPS)vrv::avionics::TestInjectFailure(0); // TVL: local diagnostics only
    if(at==17*TPS)IFace_ConsoleCmd("iface.screenshot");
    if(at==18*TPS) {
        if(second&&IsAround(second)){RemoveObject(second);VrvLog("TEST missiles: second missile removed");}
        IFace_ConsoleCmd("iface.screenshot");
    }
    if(at==19*TPS)IFace_ConsoleCmd("iface.screenshot");
    if(at==24*TPS) {
        VrvLog("TEST missiles: done");
        char dir[512]="";size_t size=0;FILE* file=nullptr;
        if(getenv_s(&size,dir,sizeof(dir),"VRV_SIGNAL_DIR")==0 && dir[0] && strcat_s(dir,"\\done.txt")==0 && fopen_s(&file,dir,"w")==0 && file)fclose(file);
    }
}
// a scout's moving struts and the hull's edges do not; the player's own hull
// in the cockpit is not drawn. Shooters beside the player, pitched down onto
// the pad (round angle = nose + pitch x 28.3 deg, T-648) or straight at the
// craft; an enemy scout behind the player shoots it.
static inline void VrvTestHoleEdges(int Turn,int TPS)
{
    static int first=-1;if(first<0)first=Turn;
    const int at=Turn-first,team=GetLocalPlayerTeamNumber(),enemyTeam=(team==2)?1:2;
    const Handle me=GetPlayerHandle(team);if(!me)return;
    namespace cv=vrv::combatvisuals;
    // Phase 1 (3..11 s): a neutral ibrecy alone, scouts on its near side
    // pitched down onto its pad, no enemy to turn them (run 2: scouts chasing
    // enemies shot each other). Phase 2 (11..21 s): enemy craft.
    struct Target {const char* odf;int phase;float ahead,side;Handle h;};
    static Target targets[]={{"ibrecy",1,52,-38,0},{"ivscout",2,40,4,0},{"ivtank",2,40,22,0}};
    struct Shooter {int target;float side,pitch;Handle h;};
    // Pitch -0.22 put rounds 13 m out (run 1): the pad starts 20 m out.
    static Shooter shooters[]={{0,-30,-.08f,0},{0,-38,-.11f,0},{0,-46,-.14f,0},{1,4,0,0},{2,22,0,0}};
    static Handle behind=0;
    static Matrix pose;
    const auto ground=[&](float ahead,float side) {
        const float length=sqrtf(pose.front.x*pose.front.x+pose.front.z*pose.front.z);
        const float fx=length>.01f?pose.front.x/length:0.f,fz=length>.01f?pose.front.z/length:1.f;
        const float x=pose.posit.x+fx*ahead+fz*side,z=pose.posit.z+fz*ahead-fx*side;
        return Vector(x,TerrainFindFloor(x,z),z);
    };
    const auto facing=[&](Vector from,Vector to) {
        float dx=to.x-from.x,dz=to.z-from.z;const float d=sqrtf(dx*dx+dz*dz);dx=d>.01f?dx/d:0.f;dz=d>.01f?dz/d:1.f;
        Matrix m=pose;m.front=Vector(dx,0,dz);m.up=Vector(0,1,0);m.right=Vector(dz,0,-dx);m.posit=from;return m;
    };
    const auto build=[&](int phase) {
        for(auto& t:targets) {
            if(t.phase!=phase)continue;
            // ibrecy00's drawn pad lies behind it (model z -32..0, run 4):
            // its back faces the shooters.
            t.h=BuildObject(t.odf,phase==1?0:enemyTeam,facing(ground(t.ahead,t.side),ground(phase==1?t.ahead+50:0,t.side)));
            if(t.h){SetIndependence(t.h,0);SetMaxHealth(t.h,1000000);SetCurHealth(t.h,1000000);Vrv185SetVisibleTo(t.h,team,true);}
            VrvLog("TEST hole edges: built %s %d",t.odf,t.h);
        }
        for(auto& s:shooters) {
            const Target& t=targets[s.target];if(t.phase!=phase)continue;
            Vector from=ground(4,s.side);from.y+=2;
            s.h=BuildObject("ivscout",team,facing(from,ground(t.ahead,s.target==0?s.side:t.side)));
            if(s.h){SetIndependence(s.h,0);SetMaxHealth(s.h,1000000);SetCurHealth(s.h,1000000);}
        }
    };
    const auto marks=[&](Handle h,int& on,int& low,int& loose) {
        on=low=loose=0;if(!h || !IsAround(h))return;
        const unsigned id=static_cast<unsigned>(h)&0xfffff;const Vector c=GetPosition(h),mine=GetPosition(me);
        cv::state.marks.Nearby(cv::Point{mine.x,mine.y,mine.z},400,[&](int,const cv::Mark& m) {
            if(m.parent){if(m.parent==id){++on;if(m.localPoint.y<.6f)++low;}return true;}
            if(std::hypot(m.point.x-c.x,m.point.z-c.z)<=34 && m.point.y-TerrainFindFloor(m.point.x,m.point.z)>.4f)++loose;
            return true;
        });
    };
    const auto report=[&](const char* when) {
        std::lock_guard<std::mutex> lock(cv::stateMutex);
        for(auto& t:targets) {
            if(!t.h)continue;int on=0,low=0,loose=0;marks(t.h,on,low,loose);
            VrvLog("TEST hole edges: %s %s: %d holes on it (%d less than 0.6 m above its base: its pad), %d loose holes above the ground near it",when,t.odf,on,low,loose);
        }
        int on=0,low=0,loose=0;marks(me,on,low,loose);
        VrvLog("TEST hole edges: %s player's ship %d: %d holes on it",when,me,on);
        VrvLog("TEST hole edges: %s counters: %u craft, %u wall, %u pad holes; refused %u at edges or moving parts, %u without a still surface, %u wall misses, %u unread; "
            "%u eye cuts; %d marks stored",when,cv::craftHoles,cv::wallHoles,cv::padHoles,cv::edgeMisses,cv::surfaceMisses,cv::wallMisses,cv::unreadHoles,cv::eyeCuts,cv::state.marks.Count());
    };
    const auto drop=[&](int phase) {
        for(auto& s:shooters)if(s.h && targets[s.target].phase==phase && IsAround(s.h)) {
            const Vector p=GetPosition(s.h),start=ground(4,s.side);
            VrvLog("TEST hole edges: shooter %d moved %.1f m from its start",s.h,std::hypot(p.x-start.x,p.z-start.z));
            RemoveObject(s.h);s.h=0;
        }
    };
    if(at>3*TPS && at<24*TPS){SetPosition(me,pose);SetCurHealth(me,GetMaxHealth(me));}
    if(at==3*TPS){GetPosition(me,pose);SetMaxHealth(me,1000000);SetCurHealth(me,1000000);build(1);}
    for(auto& t:targets)if(at>3*TPS && at%TPS==0 && t.h && IsAround(t.h)){Vrv185SetVisibleTo(t.h,team,true);if(t.phase==2)Stop(t.h,1);}
    for(auto& s:shooters)if(at%TPS==0 && s.h && IsAround(s.h))Stop(s.h,1);
    const auto fire=[&](int phase){for(auto& s:shooters)if(s.h && targets[s.target].phase==phase && IsAround(s.h)){if(s.pitch!=0)Vrv185SetPitch(s.h,s.pitch);FireAt(s.h,0,false);}};
    if(at>4*TPS && at<10*TPS)fire(1);
    if(at==10*TPS)IFace_ConsoleCmd("iface.screenshot");
    if(at==11*TPS) {
        drop(1);report("pad");
        build(2);
        Vector from=ground(-30,0);from.y+=2;
        behind=BuildObject("ivscout",enemyTeam,facing(from,ground(0,0)));
        if(behind){SetIndependence(behind,0);SetMaxHealth(behind,1000000);SetCurHealth(behind,1000000);}
        VrvLog("TEST hole edges: craft shooters %d %d, enemy behind %d",shooters[3].h,shooters[4].h,behind);
    }
    if(at>12*TPS && at<20*TPS) {
        fire(2);
        if(behind && IsAround(behind))FireAt(behind,me,false);
    }
    if(at==18*TPS || at==21*TPS)IFace_ConsoleCmd("iface.screenshot");
    if(at==20*TPS){drop(2);if(behind && IsAround(behind)){RemoveObject(behind);behind=0;}}
    if(at==22*TPS)report("end");
    if(at==24*TPS) {
        VrvLog("TEST hole edges: done");
        char dir[512]="";size_t size=0;FILE* file=nullptr;
        if(getenv_s(&size,dir,sizeof(dir),"VRV_SIGNAL_DIR")==0 && dir[0] && strcat_s(dir,"\\done.txt")==0 && fopen_s(&file,dir,"w")==0 && file)fclose(file);
    }
}

// T-830: holes on a craft go once its hull is whole again. Scouts beside the
// player shoot four enemy tanks 40 m ahead for 8 s; then one is repaired by a
// service truck's own Service order, one by a service pod built on it, one by
// AddHealth (any other repair), and the last stays hurt as the control. Once
// a second: hull, the marks parented to each tank and the repaired-object
// counters of Combat visuals.
static inline void VrvTestHoleHeal(int Turn,int TPS)
{
    static int first=-1,healedAt=-1;if(first<0)first=Turn;
    const int at=Turn-first,team=GetLocalPlayerTeamNumber(),enemyTeam=(team==2)?1:2;
    const Handle me=GetPlayerHandle(team);if(!me)return;
    struct Target {const char* role;float side;Handle h,shooter,medic;};
    static Target targets[]={{"truck",-21,0,0,0},{"pod",-7,0,0,0},{"instant",7,0,0,0},{"control",21,0,0,0}};
    static Matrix pose;
    namespace cv=vrv::combatvisuals;
    const auto marksOn=[&](Handle h) {
        int parented=0;const unsigned id=static_cast<unsigned>(h)&0xfffff;
        const Vector mine=GetPosition(me);
        cv::state.marks.Nearby(cv::Point{mine.x,mine.y,mine.z},400,[&](int,const cv::Mark& m){if(m.parent==id)++parented;return true;});
        return parented;
    };
    const auto ground=[&](float ahead,float side) {
        const float length=sqrtf(pose.front.x*pose.front.x+pose.front.z*pose.front.z);
        const float fx=length>.01f?pose.front.x/length:0.f,fz=length>.01f?pose.front.z/length:1.f;
        const float x=pose.posit.x+fx*ahead+fz*side,z=pose.posit.z+fz*ahead-fx*side;
        return Vector(x,TerrainFindFloor(x,z),z);
    };
    if(at>3*TPS && at<70*TPS)SetPosition(me,pose);
    if(at==3*TPS) {
        GetPosition(me,pose);
        for(auto& t:targets) {
            const Vector spot=ground(40,t.side);Vector s=ground(4,t.side*.6f+(t.side<0?-4.f:4.f));s.y+=2;
            float dx=spot.x-s.x,dz=spot.z-s.z;const float d=sqrtf(dx*dx+dz*dz);dx/=d;dz/=d;
            Matrix facing=pose;facing.up=Vector(0,1,0);
            facing.front=Vector(-dx,0,-dz);facing.right=Vector(-dz,0,dx);facing.posit=spot;
            t.h=BuildObject("ivtank",enemyTeam,facing);
            if(t.h){SetIndependence(t.h,0);SetMaxHealth(t.h,6000);SetCurHealth(t.h,6000);Vrv185SetVisibleTo(t.h,team,true);}
            facing.front=Vector(dx,0,dz);facing.right=Vector(dz,0,-dx);facing.posit=s;
            t.shooter=BuildObject("ivscout",team,facing);
            if(t.shooter){SetIndependence(t.shooter,0);SetMaxHealth(t.shooter,1000000);SetCurHealth(t.shooter,1000000);}
            VrvLog("TEST hole heal: built %s tank %d, shooter %d",t.role,t.h,t.shooter);
        }
    }
    for(auto& t:targets)if(at>3*TPS && at%TPS==0 && t.h && IsAround(t.h)){Vrv185SetVisibleTo(t.h,team,true);Stop(t.h,1);}
    if(at>4*TPS && at<12*TPS)for(auto& t:targets)if(t.h && t.shooter && IsAround(t.h) && IsAround(t.shooter))FireAt(t.shooter,0,false);
    // The scouts' own AI keeps shooting an enemy in sight: take them away.
    if(at==12*TPS+TPS/2)for(auto& t:targets)if(t.shooter && IsAround(t.shooter)){RemoveObject(t.shooter);t.shooter=0;}
    if(at==12*TPS)IFace_ConsoleCmd("iface.screenshot");
    if(at==13*TPS) {
        std::lock_guard<std::mutex> lock(cv::stateMutex);
        for(auto& t:targets) {
            if(!t.h || !IsAround(t.h)){VrvLog("TEST hole heal: %s gone",t.role);continue;}
            const long hull=GetCurHealth(t.h),maximum=GetMaxHealth(t.h);
            VrvLog("TEST hole heal: %s after fire: hull %ld/%ld, %d marks on it",t.role,hull,maximum,marksOn(t.h));
            // Shields can soak the scouts' rounds: open a hull deficit then.
            if(hull>=maximum){SetCurHealth(t.h,maximum*6/10);VrvLog("TEST hole heal: %s hull unhurt by fire, set to %ld",t.role,maximum*6/10);}
        }
    }
    if(at==14*TPS) {
        for(auto& t:targets) {
            if(!t.h || !IsAround(t.h))continue;
            const Vector p=GetPosition(t.h);
            if(!strcmp(t.role,"truck")) {
                // The truck wanders off with a fight when built far away (T-818).
                Matrix there=pose;there.posit=ground(40,t.side+8);there.posit.y+=2;
                t.medic=BuildObject("ivserv",enemyTeam,there);
                if(t.medic)Service(t.medic,t.h,1);
                VrvLog("TEST hole heal: truck %d services the tank, hull %ld",t.medic,GetCurHealth(t.h));
            } else if(!strcmp(t.role,"pod")) {
                const Handle pod=BuildObject("apserv",0,Vector(p.x,p.y+1,p.z));
                VrvLog("TEST hole heal: pod %d on the tank, hull %ld",pod,GetCurHealth(t.h));
            } else if(!strcmp(t.role,"instant")) {
                AddHealth(t.h,GetMaxHealth(t.h));
                VrvLog("TEST hole heal: instant repair, hull %ld",GetCurHealth(t.h));
            }
        }
    }
    if(at>14*TPS && at%(2*TPS)==0)for(auto& t:targets)
        if(t.medic && IsAround(t.medic) && t.h && IsAround(t.h) && GetCurrentCommand(t.medic)!=CMD_SERVICE && GetCurHealth(t.h)<GetMaxHealth(t.h))Service(t.medic,t.h,1);
    if(at>=13*TPS && at%TPS==0) {
        std::lock_guard<std::mutex> lock(cv::stateMutex);
        char line[512]="";int used=0;
        for(auto& t:targets) {
            if(!t.h || !IsAround(t.h))continue;
            used+=sprintf_s(line+used,sizeof(line)-used,"%s %ld/%ld %d marks seen %d; ",t.role,GetCurHealth(t.h),GetMaxHealth(t.h),marksOn(t.h),IsVisibleTo(t.h,team)?1:0);
        }
        VrvLog("TEST hole heal: %ds %scleared %u holes on %u objects",at/TPS,line,cv::healedMarks,cv::healedObjects);
        const Target& truck=targets[0];
        if(healedAt<0 && at>14*TPS && truck.h && IsAround(truck.h) && GetCurHealth(truck.h)>=GetMaxHealth(truck.h))healedAt=at;
    }
    // Close-ups from 9 m before a tank's nose, where the scouts' rounds meet
    // it: the control at 12 s, then the truck's tank once whole and the
    // control again.
    {
        static bool filming=false;Handle subject=0;
        if(at>=11*TPS+TPS/2 && at<12*TPS+TPS/2)subject=targets[3].h;
        if(healedAt>0 && at>=healedAt+TPS+TPS/2 && at<healedAt+2*TPS+TPS/2)subject=targets[0].h;
        if(healedAt>0 && at>=healedAt+2*TPS+TPS/2 && at<healedAt+3*TPS+TPS/2)subject=targets[3].h;
        if(subject && IsAround(subject)) {
            if(!filming){CameraReady();filming=true;}
            Matrix m;GetPosition(subject,m);
            const Vector eye(m.posit.x+m.front.x*9+m.right.x*3,m.posit.y+2.5f,m.posit.z+m.front.z*9+m.right.z*3);
            Vector dir(m.posit.x-eye.x,m.posit.y-eye.y,m.posit.z-eye.z);const float n=sqrtf(dir.x*dir.x+dir.y*dir.y+dir.z*dir.z);
            if(n>.01f){dir.x/=n;dir.y/=n;dir.z/=n;}
            SetCameraPosition(eye,dir);
        } else if(filming){CameraFinish();filming=false;}
    }
    if(healedAt>0 && (at==healedAt+2*TPS || at==healedAt+3*TPS))IFace_ConsoleCmd("iface.screenshot");
    if((healedAt>0 && at==healedAt+4*TPS) || at==70*TPS) {
        VrvLog("TEST hole heal: done (truck repaired %s)",healedAt>0?"yes":"no");
        char dir[512]="";size_t size=0;FILE* file=nullptr;
        if(getenv_s(&size,dir,sizeof(dir),"VRV_SIGNAL_DIR")==0 && dir[0] && strcat_s(dir,"\\done.txt")==0 && fopen_s(&file,dir,"w")==0 && file)fclose(file);
        healedAt=-2;
    }
}

// T-820: a swarm of real ejected AI pilots walks home past live enemies. Per
// simulated second it logs the wall time that second took, the pilot
// controller's calls and scans and how many pilots hold a target; landed.txt
// in VRV_SIGNAL_DIR tells the runner to sample stacks while they walk.
static inline void VrvTestPilotSwarm(int Turn,int TPS,bool nearFoes=false)
{
    static int first=-1,lastTurn=0;static Handle home=0;static std::vector<Handle> earlier,pilots;
    static std::vector<Handle> triggerFoes;
    static const bool triggerProbe=[] {char v[8]="";size_t n=0;return getenv_s(&n,v,sizeof(v),"VRV_PILOT_TRIGGER_PROBE")==0 && v[0]=='1';}();
    static std::chrono::steady_clock::time_point last;static unsigned lastCalls=0,lastScans=0;
    static double slowest=0,total=0;static int seconds=0;
    if(first<0)first=Turn;
    const int at=Turn-first,team=GetLocalPlayerTeamNumber(),enemyTeam=(team==2)?1:2;
    const Handle me=GetPlayerHandle(team);if(!me)return;
    const auto signal=[](const char* name) {
        char dir[260]="";size_t size=0;FILE* file=nullptr;
        if(getenv_s(&size,dir,sizeof(dir),"VRV_SIGNAL_DIR")==0 && dir[0] && strcat_s(dir,"\\")==0 && strcat_s(dir,name)==0 &&
            fopen_s(&file,dir,"w")==0 && file)fclose(file);
    };
    if(at==4*TPS) {
        Matrix pose;GetPosition(me,pose);
        home=GetObjectByTeamSlot(team,DLL_TEAM_SLOT_RECYCLER);
        if(!home){const float x=pose.posit.x-pose.front.x*120,z=pose.posit.z-pose.front.z*120;home=BuildObject("ibrecy",team,Vector(x,TerrainFindFloor(x,z)+2,z));}
        const auto base=home?GetPosition(home):Vector(pose.posit.x-200,pose.posit.y,pose.posit.z);
        float ax=pose.posit.x-base.x,az=pose.posit.z-base.z;
        const float alen=std::hypot(ax,az);ax=alen>.01f?ax/alen:0;az=alen>.01f?az/alen:1;
        const auto spot=[&](float ahead,float side) {
            const float x=pose.posit.x+ax*ahead-az*side,z=pose.posit.z+az*ahead+ax*side;
            return Vector(x,TerrainFindFloor(x,z)+2,z);
        };
        std::vector<Handle> ships;
        for(int i=0;i<24;++i)if(const Handle h=BuildObject("ivscout",team,spot(170.f+(i/6)*12.f,((i%6)-2.5f)*12.f)))ships.push_back(h);
        int foes=0;
        for(int i=0;i<8;++i) {
            const Handle h=BuildObject("fvscout",enemyTeam,spot((nearFoes?85.f:205.f)+(i%2)*25.f,((i/2)-1.5f)*40.f));
            if(!h)continue;++foes;triggerFoes.push_back(h);
            SetMaxHealth(h,60000);SetCurHealth(h,60000);SetIndependence(h,0);Vrv185SetVisibleTo(h,team,true);
        }
        size_t count=0;GetAllGameObjectHandles(count,nullptr);earlier.resize(count);if(count)GetAllGameObjectHandles(count,earlier.data());
        for(const Handle h:ships)EjectPilot(h);
        last=std::chrono::steady_clock::now();lastTurn=Turn;lastCalls=vrv::pilotretreat::calls;lastScans=vrv::pilotretreat::scans;
        char every[8]="";size_t length=0;
        if(getenv_s(&length,every,sizeof(every),"VRV_PILOT_EVERY_CALL")!=0 || !length)strcpy_s(every,"0");
        VrvLog("TEST pilot swarm: %zu ships ejected %.0f m from recycler %d, %d enemies, every call %s",ships.size(),alen,home,foes,every);
    }
    if(triggerProbe && at==42*TPS) {
        for(Handle foe:triggerFoes)if(IsAround(foe))RemoveObject(foe);
        VrvLog("TEST pilot aim: removed all probe enemies at 42 s; native trigger must release");
    }
    if(at>4*TPS && at<=75*TPS && at%TPS==0) {
        {
            size_t count=0;GetAllGameObjectHandles(count,nullptr);std::vector<Handle> all(count);
            if(count && GetAllGameObjectHandles(count,all.data()))for(const Handle h:all) {
                if(!h || IsPlayer(h) || !IsPerson(h) || GetTeamNum(h)!=team)continue;
                if(std::find(earlier.begin(),earlier.end(),h)!=earlier.end() || std::find(pilots.begin(),pilots.end(),h)!=pilots.end())continue;
                pilots.push_back(h);
            }
        }
        int alive=0,armed=0,targeted=0,grounded=0,firing=0;float range=0;bool loggedPilot=false;
        long foeHull=0;for(Handle foe:triggerFoes)if(IsAround(foe))foeHull+=GetCurHealth(foe);
        const auto base=home && IsAround(home)?GetPosition(home):Vector();
        for(const Handle p:pilots) {
            if(!IsAround(p) || !IsAlive2(p))continue;
            ++alive;if(GetTarget(p))++targeted;if(GetWeaponMask(p))++armed;if(GetControls(p).fire)++firing;
            const auto at2=GetPosition(p);if(std::fabs(GetVelocity(p).y)<=3)++grounded;
            range+=std::hypot(at2.x-base.x,at2.z-base.z);
            if(at>=10*TPS && at<=55*TPS && !loggedPilot) {
                loggedPilot=true;
                Matrix pose;GetPosition(p,pose);const auto stick=GetControls(p);
                const Handle foe=GetTarget(p);const auto enemy=foe?GetPosition(foe):at2;
                const float dx=enemy.x-at2.x,dz=enemy.z-at2.z,n=std::hypot(dx,dz);
                const float facing=n>.001f?(dx*pose.front.x+dz*pose.front.z)/n:0;
                const auto velocity=GetVelocity(p);const float hx=base.x-at2.x,hz=base.z-at2.z,h=std::hypot(hx,hz);
                VrvLog("TEST pilot aim: t %d pilot %d target %d home %.1f m facing %.3f throttle %+.2f strafe %+.2f fire %d home speed %+.2f",
                    at/TPS,p,foe,h,facing,stick.braccel,stick.strafe,stick.fire?1:0,h>.001f?(hx*velocity.x+hz*velocity.z)/h:0);
            }
        }
        const auto now=std::chrono::steady_clock::now();
        const double wall=std::chrono::duration<double,std::milli>(now-last).count();
        const int turns=Turn-lastTurn;
        const unsigned calls=vrv::pilotretreat::calls-lastCalls,scans=vrv::pilotretreat::scans-lastScans;
        if(at>=25*TPS){slowest=(std::max)(slowest,wall);total+=wall;++seconds;}
        VrvLog("TEST pilot swarm: t %d s, %d turns took %.0f ms wall, pilots %zu alive %d grounded %d armed %d targeted %d firing %d foeHull %ld, mean %.0f m home, controller calls %u scans %u, last reason %d",
            at/TPS,turns,wall,pilots.size(),alive,grounded,armed,targeted,firing,foeHull,alive?range/alive:0.f,calls,scans,static_cast<int>(vrv::pilotretreat::reason));
        last=now;lastTurn=Turn;lastCalls=vrv::pilotretreat::calls;lastScans=vrv::pilotretreat::scans;
        if(at==25*TPS)signal("landed.txt");
        if(at==75*TPS) {
            VrvLog("TEST pilot swarm: done, walking phase %d s, mean %.0f ms per simulated second, slowest %.0f ms",seconds,seconds?total/seconds:0.0,slowest);
            signal("done.txt");
        }
    }
}

// T-814: the weaponfx fight (VRV_WEAPONFX_THEIRS a Scion morph tank) where the
// computer side can see. Objects a mission builds lack the engine's per-team
// visibility bits, and a team that sees no enemy never considers Jet (the
// AI Jet audit's "no visible enemy"): every turn each side's craft are made
// visible to the other team. Per second: the enemy craft, how many are
// morphed (IsDeployed) and how many attack.
static inline void VrvTestScionJet(int Turn,int TPS)
{
    static int first=-1;if(first<0)first=Turn;
    const int at=Turn-first;
    VrvTestWeaponFx(Turn,TPS);
    if(at<=3*TPS || at>=34*TPS)return;
    size_t n=0;GetAllGameObjectHandles(n,nullptr);std::vector<Handle> all(n);
    if(!n || !GetAllGameObjectHandles(n,all.data()))return;
    const int team=GetLocalPlayerTeamNumber(),enemy=(team==2)?1:2;
    // VRV_SCIONJET_MORPH=1: the enemy morph tanks take their assault form at
    // 5 s and attack again at 9 s, as MorphTankAttack fights (T-814).
    static int morph=-1;
    if(morph<0) {char v[8]="";size_t size=0;morph=getenv_s(&size,v,sizeof(v),"VRV_SCIONJET_MORPH")==0 && v[0]=='1' ? 1 : 0;}
    // Does each craft's team see its target in Execute, before the bits below?
    if(at%(5*TPS)==0)for(Handle h:all) {
        if(!h || !IsAround(h) || !IsCraftButNotPerson(h) || IsPlayer(h))continue;
        const int side=GetTeamNum(h);if(side!=team && side!=enemy)continue;
        Handle target=GetTarget(h);if(!target)target=GetCurrentWho(h);
        VrvLog("TEST scion jet sight: unit %d team %d command %d target %d visible %d",h,side,static_cast<int>(GetCurrentCommand(h)),
            target,target?(Vrv185IsVisibleTo(target,side)?1:0):-1);
    }
    int theirs=0,morphed=0,attacking=0;
    for(Handle h:all) {
        if(!h || !IsAround(h) || !IsCraftButNotPerson(h))continue;
        const int side=GetTeamNum(h);
        if(side==team)Vrv185SetVisibleTo(h,enemy,true);
        else if(side==enemy) {
            Vrv185SetVisibleTo(h,team,true);++theirs;
            if(morph && at==5*TPS)SetCommand(h,CMD_MORPH_SETDEPLOYED,1);
            if(morph && at==9*TPS) {const Handle foe=GetNearestEnemy(h,true,false,300.0f);if(foe)Attack(h,foe,1);}
            if(IsDeployed(h))++morphed;
            if(GetCurrentCommand(h)==CMD_ATTACK)++attacking;
        }
    }
    if(at%TPS==0)VrvLog("TEST scion jet: %d s, enemy craft %d, morphed %d, attacking %d",at/TPS,theirs,morphed,attacking);
}

// aijetloop (T-863): three stacked Scion scouts attack one player tank while
// two player scouts are held directly in the firing line. A craft is a flight
// hull, never a firing-line screen (only structures are), so the fixed AI Jet
// must not launch a clear-shot hop (tactic 4) here; before T-863 stacked
// scouts hopped out and back from the same spot in this situation. Per second:
// each scout's position, command, target and the target's health; done.txt at
// 25 s. Run with VRV_AIJET_SEE_ALL=1 so lab-built craft see their enemies.
static inline void VrvTestAiJetLoop(int Turn,int TPS)
{
    static int first=-1;
    static Handle target=0, screen[2]={0,0}, scout[3]={0,0,0};
    if(first<0)first=Turn;
    const int at=Turn-first,team=GetLocalPlayerTeamNumber(),enemy=(team==2)?1:2;
    IFace_SetInteger("vrv.jet.ai",1);
    if(at==2*TPS) {
        const Handle me=GetPlayerHandle(team);if(!me)return;
        Matrix pm;GetPosition(me,pm);
        const float len=std::hypot(pm.front.x,pm.front.z);
        const float fx=len>.01f?pm.front.x/len:0,fz=len>.01f?pm.front.z/len:1;
        const float rx=fz,rz=-fx;
        const auto spot=[&](float ahead,float side) {
            const float x=pm.posit.x+fx*ahead+rx*side,z=pm.posit.z+fz*ahead+rz*side;
            return Vector(x,TerrainFindFloor(x,z)+2.5f,z);
        };
        target=BuildObject(DoesODFExist("ivtank_vsr")?"ivtank_vsr":"ivtank",team,spot(90,0));
        for(int i=0;i<2;++i) {
            screen[i]=BuildObject(DoesODFExist("ivscout_vsr")?"ivscout_vsr":"ivscout",team,spot(55+i*5,(i?1:-1)*6));
            if(screen[i]){SetIndependence(screen[i],0);Stop(screen[i],1);}
        }
        for(int i=0;i<3;++i) {
            scout[i]=BuildObject(DoesODFExist("fvscout_vsr")?"fvscout_vsr":"fvscout",enemy,spot(40,(i-1)*4.0f));
            if(scout[i])SetIndependence(scout[i],0);
        }
        for(int i=0;i<3;++i) if(scout[i]&&target)Attack(scout[i],target,1);
        VrvLog("TEST aijetloop: target %d screens %d/%d scouts %d/%d/%d",target,screen[0],screen[1],scout[0],scout[1],scout[2]);
    }
    if(at>2*TPS && at<=24*TPS && at%TPS==0) {
        for(int i=0;i<3;++i) if(scout[i]&&IsAround(scout[i])) {
            const Vector p=GetPosition(scout[i]);
            VrvLog("TEST aijetloop: %d s scout %d at (%.0f,%.0f,%.0f) cmd %d target %d health %ld",
                at/TPS,scout[i],p.x,p.y,p.z,GetCurrentCommand(scout[i]),GetTarget(scout[i]),
                target&&IsAround(target)?static_cast<long>(GetCurHealth(target)):-1L);
        }
    }
    if(at==25*TPS) {
        char dir[512]="";size_t size=0;FILE* file=nullptr;
        if(!getenv_s(&size,dir,sizeof(dir),"VRV_SIGNAL_DIR")&&dir[0]&&
           !strcat_s(dir,"\\done.txt")&&!fopen_s(&file,dir,"w")&&file)fclose(file);
    }
}

// T-787: a Hunt - Destroy of 36 craft (native CMD_HUNT, adopted with the
// profile's Hunt mode) against a defended Scion base, fought to its end. Per
// simulated second: the wall time that second took, the slowest second so far,
// both sides' living craft and buildings and the world's object count.
// slow.txt in VRV_SIGNAL_DIR (first second over 1.5 s of wall time, or the
// enemy's last craft gone) tells the runner to sample stacks; done.txt ends it.
static inline void VrvTestHuntEnd(int Turn,int TPS)
{
    static int first=-1,lastTurn=0,endAt=-1;static bool slowSent=false;static double slowest=0;
    static std::vector<Handle> ours,theirs;static std::chrono::steady_clock::time_point last;
    if(first<0)first=Turn;
    const int at=Turn-first,team=GetLocalPlayerTeamNumber(),enemy=(team==2)?1:2;
    const Handle me=GetPlayerHandle(team);if(!me)return;
    const auto signal=[](const char* name) {
        char dir[260]="";size_t size=0;FILE* file=nullptr;
        if(getenv_s(&size,dir,sizeof(dir),"VRV_SIGNAL_DIR")==0 && dir[0] && strcat_s(dir,"\\")==0 && strcat_s(dir,name)==0 &&
            fopen_s(&file,dir,"w")==0 && file)fclose(file);
    };
    if(at==3*TPS) {
        Matrix pose;GetPosition(me,pose);
        float fx=pose.front.x,fz=pose.front.z;const float flen=std::hypot(fx,fz);fx=flen>.01f?fx/flen:0;fz=flen>.01f?fz/flen:1;
        const auto spot=[&](float ahead,float side) {
            const float x=pose.posit.x+fx*ahead-fz*side,z=pose.posit.z+fz*ahead+fx*side;
            return Vector(x,TerrainFindFloor(x,z)+2,z);
        };
        // VRV_HUNTEND_OURS / VRV_HUNTEND_THEIRS: craft per side (36 / 16).
        const auto count=[](const char* name,int fallback){
            char v[8]="";size_t size=0;const int n=getenv_s(&size,v,sizeof(v),name)==0 && v[0]?atoi(v):fallback;return (std::clamp)(n,1,120);
        };
        const int ourCount=count("VRV_HUNTEND_OURS",36),theirCount=count("VRV_HUNTEND_THEIRS",16);
        static const char* const kOurs[]={"ivtank","ivtank","ivscout","ivmisl"};
        for(int i=0;i<ourCount;++i)if(const Handle h=BuildObject(kOurs[i%4],team,spot(40.f+(i/9)*14.f,((i%9)-4.f)*14.f)))ours.push_back(h);
        static const char* const kBase[]={"fbrecy","fbforg","fbkiln","fbstro","fbantm","fbspir","fbspir","fbspir","fbspir","fbspir","fbspir"};
        for(int i=0;i<static_cast<int>(_countof(kBase));++i) {
            const float side=((i%4)-1.5f)*45.f,ahead=420.f+(i/4)*45.f;
            if(const Handle h=BuildObject(kBase[i],enemy,spot(ahead,side)))theirs.push_back(h);
        }
        static const char* const kTheirs[]={"fvtank","fvsent","fvscout","fvtank"};
        for(int i=0;i<theirCount;++i)if(const Handle h=BuildObject(kTheirs[i%4],enemy,spot(360.f+(i/4)*20.f,((i%4)-1.5f)*30.f)))theirs.push_back(h);
        last=std::chrono::steady_clock::now();lastTurn=Turn;
        VrvLog("TEST huntend: %zu craft of team %d, %zu enemy objects of team %d",ours.size(),team,theirs.size(),enemy);
    }
    if(at==6*TPS)for(const Handle h:ours)if(IsAround(h))SetCommand(h,CMD_HUNT,0);
    if(at>3*TPS && at%TPS==0) {
        const auto now=std::chrono::steady_clock::now();
        const double wall=std::chrono::duration<double,std::milli>(now-last).count();
        const int turns=Turn-lastTurn;last=now;lastTurn=Turn;
        if(at>6*TPS)slowest=(std::max)(slowest,wall);
        int mine=0,hunting=0,craft=0,buildings=0;
        for(const Handle h:ours)if(IsAround(h) && IsAlive2(h)){++mine;if(GetCurrentCommand(h)==CMD_HUNT)++hunting;}
        for(const Handle h:theirs)if(IsAround(h) && IsAlive2(h)){if(IsBuilding(h))++buildings;else ++craft;}
        size_t objects=0;GetAllGameObjectHandles(objects,nullptr);
        // Combat visuals' drawing in that second: frames, ms, holes stored.
        static unsigned framesBefore=0;static double drawBefore=0;
        const unsigned frames=vrv::combatvisuals::drawFrames-framesBefore;const double drawing=vrv::combatvisuals::drawMs-drawBefore;
        framesBefore=vrv::combatvisuals::drawFrames;drawBefore=vrv::combatvisuals::drawMs;
        int holes=0;{std::lock_guard<std::mutex> lock(vrv::combatvisuals::stateMutex);holes=vrv::combatvisuals::state.marks.Count();}
        VrvLog("TEST huntend: t %d s, %d turns took %.0f ms wall (slowest %.0f), ours %d hunting %d, enemy craft %d buildings %d, objects %zu, "
            "frames %u, hole drawing %.1f ms, holes %d",at/TPS,turns,wall,slowest,mine,hunting,craft,buildings,objects,frames,drawing,holes);
        // T-1101: lazy mesh builds so far (guard on): all, on the render helper
        // thread, and draws that had to wait for another thread's build.
        if(vrv::meshbuild::guard.Active()) {
            const auto& m=vrv::meshbuild::Guard::Counters();
            VrvLog("TEST huntend: mesh builds %ld groups %ld edges, helper %ld, waited %ld, bad %ld, lost bits %ld",
                m.groupBuilds,m.edgeBuilds,m.helperBuilds,m.waited,m.badGroups,m.lostBits);
        }
        if(!slowSent && at>8*TPS && (wall>1500 || (craft==0 && buildings==0))){slowSent=true;signal("slow.txt");VrvLog("TEST huntend: slow.txt at %d s",at/TPS);}
        if(endAt<0 && craft==0 && buildings==0)endAt=at;
        if((endAt>=0 && at>=endAt+60*TPS) || at>=300*TPS) {
            VrvLog("TEST huntend: done at %d s, enemy gone at %d s, slowest second %.0f ms",at/TPS,endAt>=0?endAt/TPS:-1,slowest);
            signal("done.txt");
        }
    }
}

// SAIHANDOFF XVII Wave I: the native portable exporter run inside the game
// process against the installed roots (module-derived VRV data, workshop VSR
// and asset packs, stock resources). VRV_PORTABLE_TEST_BZN is the saved map's
// path; VRV_SIGNAL_DIR/done.txt ends the run. The result lines are compared
// with the Python oracle and the standalone C++ CLI.
static inline void VrvTestPortableExport(int Turn)
{
    if(Turn < 1) return;
    static bool ran=false;
    if(ran) return;
    ran=true;
    const char* env=getenv("VRV_PORTABLE_TEST_BZN");
    std::string path=env?env:"";
    std::wstring wide;
    if(!path.empty()) {
        const int need=MultiByteToWideChar(CP_UTF8,0,path.c_str(),-1,nullptr,0);
        if(need>1) { wide.resize(static_cast<size_t>(need-1)); MultiByteToWideChar(CP_UTF8,0,path.c_str(),-1,&wide[0],need); }
    }
    vrv::portable::MenuExportResult result=vrv::portable::ExportForMenu(wide);
    VrvLog("TEST portableexport: ok %d status '%s' summary '%s' output '%s' missing %zu",
        result.ok?1:0,result.status.c_str(),result.summary.c_str(),result.output.c_str(),result.missing.size());
    for(const std::string& item:result.missing) VrvLog("TEST portableexport missing: %s",item.c_str());
    char dir[512]="";size_t size=0;FILE* file=nullptr;
    if(getenv_s(&size,dir,sizeof(dir),"VRV_SIGNAL_DIR")==0 && dir[0] && strcat_s(dir,"\\done.txt")==0 &&
        fopen_s(&file,dir,"w")==0 && file) fclose(file);
}

// SAIHANDOFF XVI Wave I: reproducible sustained workload fixture. A flat
// vrv_new_blank map, a fixed anchor from the player's first pose, and
// exactly VRV_SUSTAIN_OURS/VRV_SUSTAIN_THEIRS living craft kept alive by
// test-only population maintenance: every dead slot is rebuilt at the same
// deterministic position and sent to Hunt. A warm-up phase, a recorded phase
// and per-second observations (wall time, turns, active craft, objects, hole
// decal count, combat-visual frames/draw ms) let a sustained run be compared
// with the natural huntend battle. VRV_SIGNAL_DIR/done.txt ends the run.
static inline void VrvTestSustained(int Turn,int TPS)
{
    static int first=-1,lastTurn=0;static double slowest=0;
    static std::chrono::steady_clock::time_point last;
    static int warmup=10,total=45,ourCount=60,theirCount=60;
    static std::vector<Handle> ours,theirs;
    static std::vector<Vector> anchors;
    static bool anchored=false;
    static Vector anchor;
    static int spawns=0;
    if(first<0)first=Turn;
    const int at=Turn-first,team=GetLocalPlayerTeamNumber(),enemy=(team==2)?1:2;
    const Handle me=GetPlayerHandle(team);if(!me)return;
    const auto signal=[](const char* name) {
        char dir[260]="";size_t size=0;FILE* file=nullptr;
        if(getenv_s(&size,dir,sizeof(dir),"VRV_SIGNAL_DIR")==0 && dir[0] && strcat_s(dir,"\\")==0 && strcat_s(dir,name)==0 &&
            fopen_s(&file,dir,"w")==0 && file)fclose(file);
    };
    const auto envInt=[](const char* name,int fallback,int lo,int hi){
        char v[16]="";size_t size=0;const int n=getenv_s(&size,v,sizeof(v),name)==0 && v[0]?atoi(v):fallback;return (std::clamp)(n,lo,hi);
    };
    const auto spot=[&](float ahead,float side) {
        return Vector(anchor.x+side, TerrainFindFloor(anchor.x+side,anchor.z+ahead)+2.0f, anchor.z+ahead);
    };
    if(at==2*TPS && !anchored) {
        ourCount=envInt("VRV_SUSTAIN_OURS",60,1,120);
        theirCount=envInt("VRV_SUSTAIN_THEIRS",60,1,120);
        warmup=envInt("VRV_SUSTAIN_WARMUP",10,1,60);
        total=envInt("VRV_SUSTAIN_TOTAL",45,warmup+5,3600);
        // Fixed camera/state: the player is placed at a fixed map coordinate
        // facing the fixed battle anchor, independent of startup physics.
        const float py=TerrainFindFloor(0.0f,-300.0f)+4.0f;
        SetPosition(me,Matrix(Vector(1,0,0),Vector(0,1,0),Vector(0,0,1),Vector(0,py,-300.0f)));
        anchor=Vector(0.0f,TerrainFindFloor(0.0f,0.0f)+2.0f,0.0f);
        static const char* const kOurs[]={"ivtank","ivtank","ivscout","ivmisl"};
        static const char* const kTheirs[]={"fvtank","fvsent","fvscout","fvtank"};
        const float dx=14.0f,dz=16.0f;
        for(int i=0;i<ourCount;++i) {
            const float side=((i%12)-5.5f)*dx, ahead=-((i/12)*dz);
            const Vector pos=spot(ahead,side);
            if(const Handle h=BuildObject(kOurs[i%4],team,pos)) { SetCommand(h,CMD_HUNT,0); ours.push_back(h); ++spawns; }
            else ours.push_back(0);
        }
        for(int i=0;i<theirCount;++i) {
            const float side=((i%12)-5.5f)*dx, ahead=90.0f+((i/12)%10)*1.0f+((i/12)*dz);
            const Vector pos=spot(ahead,side);
            if(const Handle h=BuildObject(kTheirs[i%4],enemy,pos)) { SetCommand(h,CMD_HUNT,0); theirs.push_back(h); ++spawns; }
            else theirs.push_back(0);
        }
        anchored=true;
        last=std::chrono::steady_clock::now();lastTurn=Turn;
        VrvLog("TEST sustained: setup ours %d theirs %d warmup %d s total %d s anchor %.1f %.1f, holes limit %d draw %d life %.0f, batchpool budget %zu",
            ourCount,theirCount,warmup,total,anchor.x,anchor.z,vrv::combatvisuals::state.settings.holeLimit,
            vrv::combatvisuals::state.settings.holeDraw,vrv::combatvisuals::state.settings.decalLife,vrv::combatvisuals::Pool().RetentionBudgetBytes());
    }
    if(!anchored)return;
    // Test-only maintenance: rebuild only dead slots at their deterministic
    // slot position, maintaining the requested living population.
    if(at%TPS==0 && at>=2*TPS) {
        static const char* const kOurs[]={"ivtank","ivtank","ivscout","ivmisl"};
        static const char* const kTheirs[]={"fvtank","fvsent","fvscout","fvtank"};
        const float dx=14.0f,dz=16.0f;
        for(int i=0;i<ourCount;++i) {
            if(ours[i] && IsAround(ours[i]) && IsAlive2(ours[i])) continue;
            const float side=((i%12)-5.5f)*dx, ahead=-((i/12)*dz);
            if(const Handle h=BuildObject(kOurs[i%4],team,spot(ahead,side))) { SetCommand(h,CMD_HUNT,0); ours[i]=h; ++spawns; }
        }
        for(int i=0;i<theirCount;++i) {
            if(theirs[i] && IsAround(theirs[i]) && IsAlive2(theirs[i])) continue;
            const float side=((i%12)-5.5f)*dx, ahead=90.0f+((i/12)%10)*1.0f+((i/12)*dz);
            if(const Handle h=BuildObject(kTheirs[i%4],enemy,spot(ahead,side))) { SetCommand(h,CMD_HUNT,0); theirs[i]=h; ++spawns; }
        }
        for(Handle h:ours) if(h && IsAround(h) && IsAlive2(h) && GetCurrentCommand(h)!=CMD_HUNT) SetCommand(h,CMD_HUNT,0);
        for(Handle h:theirs) if(h && IsAround(h) && IsAlive2(h) && GetCurrentCommand(h)!=CMD_HUNT) SetCommand(h,CMD_HUNT,0);
    }
    if(at>=2*TPS && at%TPS==0) {
        const auto now=std::chrono::steady_clock::now();
        const double wall=std::chrono::duration<double,std::milli>(now-last).count();
        const int turns=Turn-lastTurn;last=now;lastTurn=Turn;
        const bool recording=at>=warmup*TPS;
        if(at>warmup*TPS) slowest=(std::max)(slowest,wall);
        int mine=0,theirsAlive=0;
        for(const Handle h:ours) if(h && IsAround(h) && IsAlive2(h)) ++mine;
        for(const Handle h:theirs) if(h && IsAround(h) && IsAlive2(h)) ++theirsAlive;
        size_t objects=0;GetAllGameObjectHandles(objects,nullptr);
        std::vector<Handle> allObjects;
        if(objects) {
            allObjects.resize(objects);
            if(!GetAllGameObjectHandles(objects,allObjects.data())) allObjects.clear();
            else allObjects.resize(objects);
        }
        static unsigned framesBefore=0;static double drawBefore=0;
        const unsigned frames=vrv::combatvisuals::drawFrames-framesBefore;const double drawing=vrv::combatvisuals::drawMs-drawBefore;
        framesBefore=vrv::combatvisuals::drawFrames;drawBefore=vrv::combatvisuals::drawMs;
        int holes=0,attached=0;size_t allocated=0,regions=0,parentGroups=0;
        {std::lock_guard<std::mutex> lock(vrv::combatvisuals::stateMutex);holes=vrv::combatvisuals::state.marks.Count();
         attached=vrv::combatvisuals::state.marks.Attached();allocated=vrv::combatvisuals::state.marks.Allocated();
         regions=vrv::combatvisuals::state.marks.RegionCount();parentGroups=vrv::combatvisuals::state.marks.ParentGroupCount();}
        const char* phase=recording?"record":"warmup";
        VrvLog("TEST sustained: t %d s phase %s, %d turns took %.0f ms wall (slowest %.0f), ours %d/%d enemy %d/%d, objects %zu, "
            "frames %u, hole drawing %.1f ms, holes %d, spawns %d",
            at/TPS,phase,turns,wall,slowest,mine,ourCount,theirsAlive,theirCount,objects,frames,drawing,holes,spawns);
        if(const char* telemetry=getenv("VRV_SUSTAIN_TELEMETRY");telemetry && telemetry[0]=='1') {
            std::map<std::string,int> kinds;
            for(const Handle h:allObjects) {
                char cfg[64]="";if(!h || !IsAround(h) || !GetObjInfo(h,Get_CFG,cfg) || !cfg[0]) {
                    if(h && IsAround(h) && GetObjInfo(h,Get_ODF,cfg) && cfg[0]) {} else std::snprintf(cfg,sizeof(cfg),"(gone)");
                }
                for(char& c:cfg) if(c>='A'&&c<='Z') c=static_cast<char>(c-'A'+'a');
                std::string key(cfg);
                const size_t dot=key.find_last_of('.');if(dot!=std::string::npos) key.resize(dot);
                ++kinds[key];
            }
            std::vector<std::pair<int,std::string>> order;
            for(const auto& kv:kinds) order.emplace_back(kv.second,kv.first);
            std::sort(order.begin(),order.end(),[](const auto& a,const auto& b){return a.first>b.first;});
            std::string list;
            for(size_t i=0;i<order.size() && i<16;++i) { if(i) list+="; "; list+=order[i].second+"="+std::to_string(order[i].first); }
            VrvLog("TEST sustained objects: t %d s marks total %d attached %d ground %d allocated %zu regions %zu parentGroups %zu; objects %zu kinds %zu: %s",
                at/TPS,holes,attached,holes-attached,allocated,regions,parentGroups,objects,kinds.size(),list.c_str());
        }
        static bool ended=false;
        if(!ended && at>=total*TPS) {
            ended=true;
            VrvLog("TEST sustained: done at %d s (recorded from %d s), slowest recorded second %.0f ms, total spawns %d",at/TPS,warmup,slowest,spawns);
            signal("done.txt");
        }
    }
}

// T-785: how a Scion Empty Scout (fvscoutm_vsr, VSR's recycler buildEmptyItem)
// becomes a piloted scout and which F-group it lands in. At 14 s (after
// UnitOrders' start-up sweep): 3 piloted fvscout_vsr (the control: VRV stacks
// them), 2 empty fvscoutm_vsr from BuildEmptyCraftNear and a Scion recycler
// asked to Build one more fvscoutm_vsr. At 30 s one pilot of the team stands
// beside each craft still empty (pilots board nearby empty craft by
// themselves); at 34 s any pilot still on foot is ordered GetIn. Every turn,
// each fvscout*/fvscoutm* of any team is logged when its team, pilot, group
// or command changes. done.txt in VRV_SIGNAL_DIR at 70 s.
static inline void VrvTestEmptyScout(int Turn,int TPS)
{
    static int first=-1;static Handle recycler=0;static std::vector<std::pair<Handle,Handle>> boarding;
    static std::map<Handle,std::string> seen;
    if(first<0)first=Turn;
    const int at=Turn-first,team=GetLocalPlayerTeamNumber();
    const Handle me=GetPlayerHandle(team);if(!me)return;
    Matrix pose;GetPosition(me,pose);
    float fx=pose.front.x,fz=pose.front.z;const float flen=std::hypot(fx,fz);fx=flen>.01f?fx/flen:0;fz=flen>.01f?fz/flen:1;
    const auto spot=[&](float ahead,float side) {
        const float x=pose.posit.x+fx*ahead-fz*side,z=pose.posit.z+fz*ahead+fx*side;
        return Vector(x,TerrainFindFloor(x,z)+1,z);
    };
    if(at==14*TPS) {
        for(int i=0;i<3;++i)BuildObject("fvscout_vsr",team,spot(40.f,(i-1)*14.f));
        int empties=0;for(int i=0;i<2;++i)if(BuildEmptyCraftNear(me,"fvscoutm_vsr",team,30.f,45.f))++empties;
        recycler=BuildObject("fbrecy_vsr",team,spot(-90.f,0.f));
        SetScrap(team,100);
        if(recycler)Build(recycler,"fvscoutm_vsr",1);
        VrvLog("TEST emptyscout: team %d, %d empty craft, recycler %d",team,empties,recycler);
    }
    if(at==15*TPS && recycler && IsAround(recycler))SetCommand(recycler,CMD_DONE,1);
    if(at<14*TPS || at>70*TPS)return;
    size_t count=0;GetAllGameObjectHandles(count,nullptr);std::vector<Handle> all(count+1);
    if(!count || !GetAllGameObjectHandles(count,all.data()))return;
    for(size_t i=0;i<count;++i) {
        const Handle h=all[i];char cfg[64]="";GetObjInfo(h,Get_CFG,cfg);
        if(_strnicmp(cfg,"fvscout",7))continue;
        char state[160];sprintf_s(state,"%s team %d pilot %d group %d command %d",cfg,GetTeamNum(h),HasPilot(h)?1:0,GetGroup(h),GetCurrentCommand(h));
        auto& last=seen[h];
        if(last!=state){VrvLog("TEST emptyscout: turn %d (%.2f s), %d %s",at,static_cast<float>(at)/TPS,h,state);last=state;}
        if(at==30*TPS && !HasPilot(h)) {
            Vector p;GetPosition(h,p);p.x+=6;p.y=TerrainFindFloor(p.x,p.z)+1;
            const Handle pilot=BuildObject("fspilo",team,p);if(pilot)boarding.push_back({pilot,h});
            VrvLog("TEST emptyscout: pilot %d beside empty %d",pilot,h);
        }
    }
    if(at==34*TPS)for(const auto& b:boarding)if(IsAround(b.first) && IsAround(b.second) && !HasPilot(b.second)) {
        GetIn(b.first,b.second,1);VrvLog("TEST emptyscout: pilot %d ordered GetIn %d",b.first,b.second);
    }
    if(at==70*TPS) {
        char dir[260]="";size_t size=0;FILE* file=nullptr;
        if(getenv_s(&size,dir,sizeof(dir),"VRV_SIGNAL_DIR")==0 && dir[0] && strcat_s(dir,"\\done.txt")==0 && fopen_s(&file,dir,"w")==0 && file)fclose(file);
        VrvLog("TEST emptyscout: done");
    }
}

// T-784: which file the running game's file system gives for each name in
// VRV_PROBE_WAVS (comma separated, e.g. reject.wav). At 3 s each one is read
// with LoadFile, as the mission's stream sees it, and written to
// VRV_SIGNAL_DIR as vfs-<name>; the probe compares the bytes with the item's
// and the stock files. done.txt follows at once.
static inline void VrvTestWavFiles(int Turn,int TPS)
{
    static int first=-1;if(first<0)first=Turn;
    if(Turn-first!=3*TPS)return;
    char names[512]="",dir[260]="";size_t size=0;
    if(getenv_s(&size,names,sizeof(names),"VRV_PROBE_WAVS")!=0 || getenv_s(&size,dir,sizeof(dir),"VRV_SIGNAL_DIR")!=0 || !dir[0])return;
    char* next=nullptr;
    for(char* name=strtok_s(names,",",&next);name;name=strtok_s(nullptr,",",&next)) {
        size_t length=0;LoadFile(name,nullptr,length); // the size query answers false (CLAUDE.md)
        if(!length || length>16*1024*1024){VrvLog("TEST wavfiles: %s not found",name);continue;}
        std::vector<char> bytes(length);
        if(!LoadFile(name,bytes.data(),length)){VrvLog("TEST wavfiles: %s unreadable",name);continue;}
        char path[512]="";FILE* file=nullptr;
        if(sprintf_s(path,"%s\\vfs-%s",dir,name)>0 && fopen_s(&file,path,"wb")==0 && file){fwrite(bytes.data(),1,length,file);fclose(file);}
        VrvLog("TEST wavfiles: %s %u bytes",name,static_cast<unsigned>(length));
    }
    char done[300]="";FILE* file=nullptr;
    if(sprintf_s(done,"%s\\done.txt",dir)>0 && fopen_s(&file,done,"w")==0 && file)fclose(file);
    VrvLog("TEST wavfiles: done");
}

// T-743: Defend adapting to a base that is protected enough. At 3 s a
// recycler of the player's team 450 m west of the map middle and an enemy
// recycler VRV_ADEF_ENEMY m (1300) east of it, both put in their team slots;
// at 5 s 16 combat craft of the player's team by the base (new units take
// Defend). Every 5 s: each one's distance from the base, bearing off the
// enemy axis and order (VRV.log "TEST adaptivedefend"), next to Defend's own
// "Defend: team N base line ..." lines. At 60 s three enemy tanks 200 m to
// the side of the base (the forward line must come back), killed at 100 s if
// still alive (it must go out again). done.txt in VRV_SIGNAL_DIR at 150 s.
static inline void VrvTestAdaptiveDefend(int Turn,int TPS)
{
    static int first=-1;static Handle base=0,enemyBase=0;static std::vector<Handle> ours,raiders;
    if(first<0)first=Turn;
    const int at=Turn-first,team=GetLocalPlayerTeamNumber(),enemy=(team==2)?1:2;
    const Handle me=GetPlayerHandle(team);if(!me)return;
    // Both bases on one line through the map middle, 1300 m apart, ours
    // 450 m west of the middle: every picket lane stays inside the map.
    const float ox=0.5f*(GetTerrainMinX()+GetTerrainMaxX())-450.f,oz=0.5f*(GetTerrainMinZ()+GetTerrainMaxZ());
    const auto spot=[&](float ahead,float side) {return Vector(ox+ahead,TerrainFindFloor(ox+ahead,oz+side),oz+side);};
    if(at==3*TPS) {
        base=BuildObject("ibrecy",team,spot(0.f,0.f));
        char v[8]="";size_t n=0;const float gap=getenv_s(&n,v,sizeof(v),"VRV_ADEF_ENEMY")==0 && v[0]?(std::clamp)(static_cast<float>(atof(v)),400.f,2400.f):1300.f;
        enemyBase=BuildObject("ibrecy",enemy,spot(gap,0.f));
        // A recycler built by a script holds no team slot until it is given one.
        if(base)ResetTeamSlot(base);
        if(enemyBase)ResetTeamSlot(enemyBase);
        VrvLog("TEST adaptivedefend: team %d base %d (slot %d), enemy %d base %d (slot %d)",team,base,
            GetObjectByTeamSlot(team,DLL_TEAM_SLOT_RECYCLER),enemy,enemyBase,GetObjectByTeamSlot(enemy,DLL_TEAM_SLOT_RECYCLER));
    }
    // How far each race's recycler reaches out of its centre in the floor
    // (TerrainFindFloor reads collision meshes): neutral copies 700 m north,
    // measured at 4 s and removed. Picket lanes start kPICKET_LEG_START out.
    static const char* const kRecyclers[]={"ibrecy","fbrecy","ebrecy","cbrecy","ibrecycpu_vsr","fbrecycpu_vsr","ebrecycpu_vsr","cbrecycpu_vsr","cbrecy_vsr"};
    static Handle sample[9]={};
    if(at==3*TPS)for(int i=0;i<9;++i)sample[i]=BuildObject(kRecyclers[i],0,spot(-400.f+i*200.f,700.f));
    if(at==4*TPS)for(int i=0;i<9;++i) {
        if(!sample[i] || !IsAround(sample[i])){VrvLog("TEST adaptivedefend: footprint %s not built",kRecyclers[i]);continue;}
        Vector c(0,0,0);GetPosition(sample[i],c);float widest=0;char line[512]="";
        for(int deg=0;deg<360;deg+=15) {
            const float dx=std::cos(deg*0.017453293f),dz=std::sin(deg*0.017453293f);
            const float ground=TerrainFindFloor(c.x+dx*120.f,c.z+dz*120.f);float reach=0;
            for(float d=0;d<=90.f;d+=2.f)if(std::fabs(TerrainFindFloor(c.x+dx*d,c.z+dz*d)-ground)>0.5f)reach=d;
            if(reach>widest)widest=reach;
            char one[16];sprintf_s(one," %.0f",reach);strcat_s(line,one);
        }
        VrvLog("TEST adaptivedefend: footprint %s reaches %.0f m (centre %.1f over the ground); every 15 deg from +x:%s",
            kRecyclers[i],widest,TerrainFindFloor(c.x,c.z)-TerrainFindFloor(c.x+120.f,c.z),line);
        RemoveObject(sample[i]);sample[i]=0;
    }
    if(at==4*TPS && base) {
        // The floor along each bearing from the recycler's centre, walked in
        // DefenseTravelGround's 8 m steps: where the first step over its
        // 5.7 m limit is, and its heights (the recycler's own collision mesh).
        Vector b(0,0,0);GetPosition(base,b);char line[1024]="";
        for(int deg=0;deg<360;deg+=15) {
            const float c=std::cos(deg*0.017453293f),s=std::sin(deg*0.017453293f);
            float last=TerrainFindFloor(b.x,b.z);int jump=-1;float from=0,to=0;
            for(int d=8;d<=160;d+=8) {
                const float y=TerrainFindFloor(b.x+c*d,b.z+s*d);
                if(jump<0 && std::fabs(y-last)>8*0.65f+0.5f){jump=d;from=last;to=y;}
                last=y;
            }
            char one[48];sprintf_s(one," %d:%d(%.0f>%.0f)",deg,jump,from,to);strcat_s(line,one);
        }
        VrvLog("TEST adaptivedefend: floor from the recycler centre %.1f, ground %.1f; bearing:first jump m(from>to)%s",
            TerrainFindFloor(b.x,b.z),TerrainFindFloor(b.x+200,b.z),line);
    }
    // T-742: VRV_ADEF_CRAFT="odf,odf" picks our craft (default ivtank,ivscout);
    // VRV_ADEF_HOLD=1 keeps the raiders where they appear (Stop, independence 0);
    // VRV_ADEF_RAIDER="odf" picks them (default fvtank), VRV_ADEF_RUSH=1 sends
    // them at the base recycler, as Hunt units on their way do.
    // VRV_ADEF_RAID_AT="ahead,side" moves where they appear (default 0,200 m
    // from our base along the enemy axis).
    static char craftList[96]="",raider[40]="";static bool hold=false,rush=false;static float raidAhead=0,raidSide=200;
    if(at==5*TPS) {
        size_t n=0;if(getenv_s(&n,craftList,sizeof(craftList),"VRV_ADEF_CRAFT")!=0 || !craftList[0])strcpy_s(craftList,"ivtank,ivscout");
        char v[8]="";hold=getenv_s(&n,v,sizeof(v),"VRV_ADEF_HOLD")==0 && v[0]=='1';
        rush=getenv_s(&n,v,sizeof(v),"VRV_ADEF_RUSH")==0 && v[0]=='1';
        char at2[32]="";if(getenv_s(&n,at2,sizeof(at2),"VRV_ADEF_RAID_AT")==0 && at2[0]) {
            raidAhead=static_cast<float>(atof(at2));if(const char* c=strchr(at2,','))raidSide=static_cast<float>(atof(c+1));
        }
        if(getenv_s(&n,raider,sizeof(raider),"VRV_ADEF_RAIDER")!=0 || !raider[0] || !DoesODFExist(raider))strcpy_s(raider,"fvtank");
        std::vector<std::string> kinds;
        for(const char* c=craftList;*c;) {const char* e=strchr(c,',');kinds.emplace_back(c,e?e-c:strlen(c));c=e?e+1:c+strlen(c);}
        for(int i=0;i<16;++i) {
            Vector p=spot(50.f+(i/8)*16.f,((i%8)-3.5f)*16.f);p.y+=2;
            const std::string& odf=kinds[i%kinds.size()];
            if(const Handle h=BuildObject(DoesODFExist(odf.c_str())?odf.c_str():"ivscout",team,p))ours.push_back(h);
        }
        VrvLog("TEST adaptivedefend: %zu craft of team %d (%s), raiders %s %s at %.0f ahead, %.0f to the side",ours.size(),team,craftList,raider,
            hold?"held":rush?"rushing":"free",raidAhead,raidSide);
    }
    if(at==60*TPS)for(int i=0;i<3;++i) {
        Vector p=spot(raidAhead+i*20.f,raidSide);p.y+=2;
        if(const Handle h=BuildObject(raider,enemy,p)){raiders.push_back(h);if(hold){SetIndependence(h,0);Stop(h,1);}else if(rush && base)Attack(h,base,1);}
        VrvLog("TEST adaptivedefend: enemy tank at the base, %zu",raiders.size());
    }
    // T-742: every change of a craft's order, with its target and point: an
    // engine attack step is CMD_GO with no target a few tens of metres off.
    static std::map<Handle,std::pair<int,Handle>> lastOrder;
    if(at>5*TPS)for(const Handle h:ours) {
        if(!IsAround(h) || !IsAlive2(h))continue;
        const int cmd=GetCurrentCommand(h);const Handle who=GetCurrentWho(h);
        auto it=lastOrder.find(h);
        if(it!=lastOrder.end() && it->second.first==cmd && it->second.second==who)continue;
        const int was=it==lastOrder.end()?-1:it->second.first;lastOrder[h]={cmd,who};
        Vector p(0,0,0);GetPosition(h,p);const Vector w=GetCurrentCommandWhere(h);
        VrvLog("TEST adaptivedefend: order t %.1f unit %d cmd %d -> %d who %d to (%.0f, %.0f) %.0f m off, at (%.0f, %.0f)",
            static_cast<float>(at)/TPS,h,was,cmd,who,w.x,w.z,std::hypot(w.x-p.x,w.z-p.z),p.x,p.z);
    }
    // T-742: VRV_ADEF_YANK=1 sends every craft attacking at 63 s 200 m behind
    // the base with a target-less Go To (as the owner's Defend scout was sent
    // into the pit behind the base), and follows them: does Defend take them back?
    static std::vector<Handle> yanked;
    if(at==63*TPS) {
        char v[8]="";size_t n=0;
        if(getenv_s(&n,v,sizeof(v),"VRV_ADEF_YANK")==0 && v[0]=='1')for(const Handle h:ours) {
            if(!IsAround(h) || !IsAlive2(h) || GetCurrentCommand(h)!=CMD_ATTACK)continue;
            Vector p=spot(-200.f,static_cast<float>(yanked.size())*25.f);
            Goto(h,p,1);yanked.push_back(h);
            VrvLog("TEST adaptivedefend: yank unit %d (attacking %d) to (%.0f, %.0f)",h,GetCurrentWho(h),p.x,p.z);
        }
    }
    if(!yanked.empty() && at>63*TPS && at%(2*TPS)==0 && at<=101*TPS) {
        char line[1024]="";
        for(const Handle h:yanked) {
            if(!IsAround(h) || !IsAlive2(h)){strcat_s(line," dead");continue;}
            Vector p(0,0,0);GetPosition(h,p);Vector b(0,0,0);if(base)GetPosition(base,b);
            char one[64];sprintf_s(one," %d:cmd %d who %d %.0f m from base",h,GetCurrentCommand(h),GetCurrentWho(h),std::hypot(p.x-b.x,p.z-b.z));
            strcat_s(line,one);
        }
        VrvLog("TEST adaptivedefend: yanked t %d s%s",at/TPS,line);
    }
    if(at==100*TPS)for(const Handle h:raiders)if(IsAround(h) && IsAlive2(h)){Damage(h,100000);VrvLog("TEST adaptivedefend: raider %d removed",h);}
    if(at>5*TPS && at%(5*TPS)==0 && base && IsAround(base)) {
        Vector b(0,0,0),e(0,0,0);GetPosition(base,b);
        if(enemyBase && IsAround(enemyBase))GetPosition(enemyBase,e);else e=spot(1000.f,0.f);
        float ax=e.x-b.x,az=e.z-b.z;const float al=std::hypot(ax,az);ax=al>1?ax/al:1;az=al>1?az/al:0;
        int bands[5]={};int alive=0;char line[1024]="";
        for(const Handle h:ours) {
            if(!IsAround(h) || !IsAlive2(h))continue;
            ++alive;Vector p(0,0,0);GetPosition(h,p);
            const float ahead=(p.x-b.x)*ax+(p.z-b.z)*az,side=(p.z-b.z)*ax-(p.x-b.x)*az;
            const float r=std::hypot(p.x-b.x,p.z-b.z);
            ++bands[r<150?0:r<240?1:r<380?2:r<520?3:4];
            // Distance from the base, bearing off the enemy axis, and where the
            // current order points (its distance from the base).
            const Vector w=GetCurrentCommandWhere(h);
            char one[40];sprintf_s(one," %.0f@%.0f>%d:%.0f",r,std::atan2(side,ahead)*57.29578f,GetCurrentCommand(h),std::hypot(w.x-b.x,w.z-b.z));
            strcat_s(line,one);
        }
        int raidersAlive=0;for(const Handle h:raiders)if(IsAround(h) && IsAlive2(h))++raidersAlive;
        VrvLog("TEST adaptivedefend: t %d s, %d alive, raiders %d, from the base <150 %d, 150-240 %d, 240-380 %d, 380-520 %d, >520 %d; m@deg>cmd:goal%s",
            at/TPS,alive,raidersAlive,bands[0],bands[1],bands[2],bands[3],bands[4],line);
    }
    if(at==150*TPS) {
        char dir[260]="";size_t size=0;FILE* file=nullptr;
        if(getenv_s(&size,dir,sizeof(dir),"VRV_SIGNAL_DIR")==0 && dir[0] && strcat_s(dir,"\\done.txt")==0 && fopen_s(&file,dir,"w")==0 && file)fclose(file);
        VrvLog("TEST adaptivedefend: done");
    }
}

// T-742: Defend turned jobs off when the craft's Go To no longer pointed
// within 10 m of the place Defend sent it to. Does the engine keep a Go To
// to a point as given? At 3 s a wall of five neutral recyclers 80 m east of
// the map middle, at 4 s a tank and a scout of the player's team at the
// middle; at 5 s both go to a point 200 m east (behind the wall), at 40 s
// the tank to the middle recycler's centre (its roof) and the scout 1500 m
// west on open ground. Every 0.5 s: command, where (and its distance from
// the point given) and position.
static inline void VrvTestGotoWhere(int Turn,int TPS)
{
    static int first=-1;static Handle craft[2]={};static Vector given[2];static Handle wall[5]={};
    if(first<0)first=Turn;
    const int at=Turn-first,team=GetLocalPlayerTeamNumber();
    const float ox=0.5f*(GetTerrainMinX()+GetTerrainMaxX()),oz=0.5f*(GetTerrainMinZ()+GetTerrainMaxZ());
    const auto spot=[&](float ahead,float side) {return Vector(ox+ahead,TerrainFindFloor(ox+ahead,oz+side),oz+side);};
    if(at==3*TPS)for(int i=0;i<5;++i)wall[i]=BuildObject("ibrecy",0,spot(80.f,(i-2)*45.f));
    if(at==4*TPS) {
        static const char* const kOdf[2]={"ivtank","ivscout"};
        for(int i=0;i<2;++i){Vector p=spot(0.f,i*20.f-10.f);p.y+=2;craft[i]=BuildObject(kOdf[i],team,p);}
        VrvLog("TEST gotowhere: wall %d %d %d %d %d, tank %d, scout %d",wall[0],wall[1],wall[2],wall[3],wall[4],craft[0],craft[1]);
    }
    if(at==5*TPS)for(int i=0;i<2;++i)if(craft[i]){given[i]=spot(200.f,i*20.f-10.f);Goto(craft[i],given[i],1);}
    if(at==40*TPS) {
        if(craft[0] && wall[2]){GetPosition(wall[2],given[0]);Goto(craft[0],given[0],1);}
        if(craft[1]){given[1]=spot(-1500.f,0.f);Goto(craft[1],given[1],1);}
        VrvLog("TEST gotowhere: new orders, tank to the roof (%.0f, %.1f, %.0f), scout to (%.0f, %.0f)",given[0].x,given[0].y,given[0].z,given[1].x,given[1].z);
    }
    // 50 s: does an Attack that ends bring an earlier Go To back? The scout
    // goes 1500 m west, at 52 s attacks an enemy tank 80 m off, at 58 s the
    // tank is killed; its command is logged to the end.
    static Handle foe=0;
    if(at==50*TPS && craft[1]) {
        Vector p(0,0,0);GetPosition(craft[1],p);Vector q=Vector(p.x,TerrainFindFloor(p.x,p.z+80.f)+2.f,p.z+80.f);
        foe=BuildObject("ivtank",team==2?3:2,q);SetIndependence(foe,0);Stop(foe,1);
        given[1]=spot(-1500.f,0.f);Goto(craft[1],given[1],1);
        VrvLog("TEST gotowhere: scout Go To (%.0f, %.0f), enemy tank %d at (%.0f, %.0f)",given[1].x,given[1].z,foe,q.x,q.z);
    }
    if(at==52*TPS && craft[1] && foe){Attack(craft[1],foe,1);VrvLog("TEST gotowhere: scout attacks %d",foe);}
    if(at==58*TPS && foe && IsAround(foe)){Damage(foe,1000000);VrvLog("TEST gotowhere: enemy tank killed");}
    if(at>=5*TPS && at%(TPS/2>0?TPS/2:1)==0)for(int i=0;i<2;++i) {
        if(!craft[i] || !IsAround(craft[i]))continue;
        Vector p(0,0,0);GetPosition(craft[i],p);const Vector w=GetCurrentCommandWhere(craft[i]);
        VrvLog("TEST gotowhere: t %.1f %s cmd %d where (%.0f, %.0f) %.1f m off the point given, at (%.0f, %.0f), %.0f m to go",
            static_cast<float>(at)/TPS,i?"scout":"tank",GetCurrentCommand(craft[i]),w.x,w.z,std::hypot(w.x-given[i].x,w.z-given[i].z),
            p.x,p.z,std::hypot(p.x-given[i].x,p.z-given[i].z));
    }
    if(at==70*TPS) {
        char dir[260]="";size_t size=0;FILE* file=nullptr;
        if(getenv_s(&size,dir,sizeof(dir),"VRV_SIGNAL_DIR")==0 && dir[0] && strcat_s(dir,"\\done.txt")==0 && fopen_s(&file,dir,"w")==0 && file)fclose(file);
        VrvLog("TEST gotowhere: done");
    }
}

// T-741: an enemy scout "just turns in place". CpuTactics::GoAll ran once a
// second and gave each craft of a raid, patrol, ambush or escort a new Go To
// unless its command was a Go To within 15 m of its spot - also once it had
// arrived (the engine ends a reached Go To with command 0) while its group had
// not moved on. Four groups of three team 2 scouts. Groups 0-2 run 120 m
// along lanes 400, 600 and 800 m from the player (vrv_new_blank: the player,
// team 1, stands at the centre) to GoAll's spots (12 m apart): group 0 keeps
// the old rule every second, group 1 the rule of TacticsGoto.h (left alone at
// its spot), group 2 gets one Go To (control). Group 3 gets one Go To to spots
// 54-78 m from the player and is left idle there (runs 2 and 3: craft idle
// near the player turned in place with command 0). Every second per craft:
// commands seen, Go Tos given, degrees turned (summed per turn), metres moved,
// distance to its spot; for group 3 also its target, the order's who, its
// ammunition and the player's distance. Every change of command is logged;
// per group the totals of degrees turned and orders given from 25 s on.
static inline void VrvTestPatrolSpin(int Turn,int TPS)
{
    static const int kCRAFT=12;
    static const char* const kRule[4]={"old rule","new rule","one Go To","idle by the player"};
    static int first=-1;static Handle craft[kCRAFT]={};static Vector spotAt[kCRAFT];
    static float lastHeading[kCRAFT]={},swept[kCRAFT]={},late[4]={};static int gotos[kCRAFT]={},cmdMask[kCRAFT]={},lastCmd[kCRAFT]={},lateOrders[4]={};
    static Vector secondStart[kCRAFT];
    if(first<0){first=Turn;for(int i=0;i<kCRAFT;++i)lastCmd[i]=-1;}
    const int at=Turn-first;
    const float ox=0.5f*(GetTerrainMinX()+GetTerrainMaxX()),oz=0.5f*(GetTerrainMinZ()+GetTerrainMaxZ());
    const auto ground=[](float x,float z){return Vector(x,TerrainFindFloor(x,z),z);};
    const Handle player=GetPlayerHandle();
    Vector playerAt(0,0,0);if(player)GetPosition(player,playerAt);
    if(at==4*TPS) {
        char odf[64]="ivscout_vsr";if(!DoesODFExist(odf))strcpy_s(odf,"ivscout");
        for(int i=0;i<kCRAFT;++i) {
            const int g=i/3,k=i%3;
            Vector p,s;
            if(g<3){const float z=oz+400.f+static_cast<float>(g)*200.f;p=ground(ox-60.f,z+static_cast<float>(k-1)*10.f);s=ground(ox+60.f+static_cast<float>(k-1)*12.f,z);}
            else{p=ground(playerAt.x+180.f,playerAt.z+static_cast<float>(k-1)*10.f);s=ground(playerAt.x+66.f+static_cast<float>(k-1)*12.f,playerAt.z);}
            p.y+=2.f;craft[i]=BuildObject(odf,2,p);spotAt[i]=s;
            if(craft[i]){const Vector f=GetFront(craft[i]);lastHeading[i]=std::atan2(f.x,f.z)*57.29578f;GetPosition(craft[i],secondStart[i]);}
        }
        VrvLog("TEST patrolspin: %s, player %d team %d at (%.0f, %.0f), lanes z %.0f %.0f %.0f, spots x %.0f..%.0f; group 3 spots x %.0f..%.0f z %.0f, ally %d",odf,player,
            player?GetTeamNum(player):-1,playerAt.x,playerAt.z,spotAt[0].z,spotAt[3].z,spotAt[6].z,spotAt[0].x,spotAt[2].x,spotAt[9].x,spotAt[11].x,spotAt[9].z,
            (player && craft[9])?static_cast<int>(IsAlly(craft[9],player)):-1);
    }
    if(at<=4*TPS)return;
    for(int i=0;i<kCRAFT;++i) {
        const Handle h=craft[i];
        if(!h || !IsAround(h))continue;
        const Vector f=GetFront(h);const float heading=std::atan2(f.x,f.z)*57.29578f;
        float turn=heading-lastHeading[i];while(turn>180.f)turn-=360.f;while(turn<-180.f)turn+=360.f;
        swept[i]+=std::fabs(turn);lastHeading[i]=heading;
        if(at>25*TPS)late[i/3]+=std::fabs(turn);
        const int cmd=GetCurrentCommand(h);cmdMask[i]|=1<<(cmd&31);
        if(cmd!=lastCmd[i]) {
            Vector p(0,0,0);GetPosition(h,p);
            VrvLog("TEST patrolspin: t %.2f craft %d (%s) cmd %d -> %d at (%.1f, %.1f), %.1f m from its spot",static_cast<float>(at)/TPS,i,kRule[i/3],lastCmd[i],cmd,p.x,p.z,
                std::hypot(p.x-spotAt[i].x,p.z-spotAt[i].z));
            lastCmd[i]=cmd;
        }
    }
    if(at==5*TPS)for(int i=0;i<kCRAFT;++i)if(craft[i]){Goto(craft[i],spotAt[i],1);++gotos[i];}
    if(at>5*TPS && at%TPS==0)for(int i=0;i<kCRAFT;++i) {
        const Handle h=craft[i];
        if(!h || !IsAround(h))continue;
        Vector p(0,0,0);GetPosition(h,p);
        const float atOff=std::hypot(p.x-spotAt[i].x,p.z-spotAt[i].z);
        char extra[160]="";
        if(i/3==3)sprintf_s(extra,", target %d, who %d, ammo %ld, player %.0f m, omega %.0f deg/s",GetTarget(h),GetCurrentWho(h),GetCurAmmo(h),
            std::hypot(p.x-playerAt.x,p.z-playerAt.z),GetOmega(h).y*57.29578f);
        VrvLog("TEST patrolspin: t %d s craft %d (%s) cmds 0x%x, %d Go To, turned %.0f deg, moved %.1f m, %.1f m from its spot, speed %.1f%s",at/TPS,i,
            kRule[i/3],cmdMask[i],gotos[i],swept[i],std::hypot(p.x-secondStart[i].x,p.z-secondStart[i].z),atOff,
            std::hypot(GetVelocity(h).x,GetVelocity(h).z),extra);
        swept[i]=0.f;gotos[i]=0;cmdMask[i]=0;secondStart[i]=p;
        if(i/3>=2)continue;
        // GoAll, as CpuTactics.cpp has it, with the old rule or the new one.
        const int cmd=GetCurrentCommand(h);const Vector w=GetCurrentCommandWhere(h);
        const vrv::tactics::GoStep step=vrv::tactics::NextGo(cmd==CMD_GO,(cmd==CMD_GO)?std::hypot(w.x-spotAt[i].x,w.z-spotAt[i].z):0.f,cmd==CMD_NONE,
            cmd==CMD_STOP,atOff,i/3==0);
        if(step==vrv::tactics::GO_SEND){Goto(h,spotAt[i],1);++gotos[i];if(at>25*TPS)++lateOrders[i/3];}
    }
    if(at==75*TPS) {
        for(int g=0;g<4;++g)VrvLog("TEST patrolspin: group %d (%s) from 25 s to 75 s: turned %.0f deg in all, %d orders given",g,kRule[g],late[g],lateOrders[g]);
        char dir[260]="";size_t size=0;FILE* file=nullptr;
        if(getenv_s(&size,dir,sizeof(dir),"VRV_SIGNAL_DIR")==0 && dir[0] && strcat_s(dir,"\\done.txt")==0 && fopen_s(&file,dir,"w")==0 && file)fclose(file);
        VrvLog("TEST patrolspin: done");
    }
}

extern "C" __declspec(dllimport) short __stdcall GetAsyncKeyState(int vKey);
template<class F> struct VrvSecondArg;
template<class R,class A,class B,class C> struct VrvSecondArg<R (DLLAPI *)(A,B,C)> {using type=B;};
// T-1081 probe v2: the drivable craft through VRV's own code. One craft per
// slot, built 60 m ahead when its slot starts, so no other craft answers the
// pilot first (in v1 the Archer came by itself and took the player). A Bomber
// Bay stands 90 m behind from 6 s: a bomber without one dies at once (v1).
//  slot 0 constructor (70 s): VRV Pick Me Up (drivable::StartPickup, driven by
//    UnitOrders::UpdateDrivable); a DLL board at 30 s if it never boarded;
//    31 s Deploy pressed (SetControls); 35 s scrap 300 and drivable::Start of
//    the power plant slot; the job, the deploy state and the building are
//    logged each second to 66 s; 66 s hop out, 67 s Go To, 71 s self drive.
//  slot 1 service truck (40 s): VRV Pick Me Up, hop out at 30 s, self drive.
//  slots 2..4 APC, bomber, Archer (40 s): native CMD_RESCUE; the bomber's bay
//    is destroyed at 25 s with the player inside; hop out at 30 s and the
//    height above the ground logged to 38 s (an empty craft must come down).
//  slot 5 repair (60 s): a Gun Tower 45 m ahead at half health, an AI
//    constructor 70 m to its side ordered to repair it (scrap 100: 25 paid);
//    at 32 s the player sits in it, the tower at a quarter, a second repair
//    from the seat. Health, scrap and the jobs each second. Any key held on
//    the keyboard is logged each second (a key pressed into the probe's
//    window moved the driven craft in v2). done.txt at the end.
static inline void VrvTestDrivable(int Turn,int TPS)
{
    static int first=-1;static Handle craft[5]={};static char odf[5][40]={};static Vector startAt[5];
    static char pilotOdf[40]="";static bool boarded[5]={};static Handle bay=0;
    if(first<0)first=Turn;
    const int at=Turn-first,team=GetLocalPlayerTeamNumber();
    const Handle me=GetPlayerHandle(team);if(!me)return;
    const auto stateOf=[&](Handle h,char* out,size_t size) {
        Vector p;GetPosition(h,p);Vector q;GetPosition(me,q);
        const char* pc=GetPilotClass(h);
        sprintf_s(out,size,"cmd %d who %d dist %.1f pilot %d(%s) alive2 %d deploying %d deployed %d user %d meperson %d agl %.1f",GetCurrentCommand(h),GetCurrentWho(h),
            std::hypot(p.x-q.x,p.z-q.z),HasPilot(h)?1:0,pc?pc:"-",IsAlive2(h)?1:0,IsDeploying(h)?1:0,IsDeployed(h)?1:0,me==h?1:0,IsPerson(me)?1:0,
            p.y-TerrainFindFloor(p.x,p.z));
    };
    const auto ahead=[&](float d,float side) {
        Matrix pose;GetPosition(me,pose);
        const float x=pose.posit.x+pose.front.x*d+pose.front.z*side,z=pose.posit.z+pose.front.z*d-pose.front.x*side;
        return Vector(x,TerrainFindFloor(x,z)+1.0f,z);
    };
    if(at==6*TPS) {
        SetMaxScrap(team,500);SetScrap(team,0);
        for(const char* name:{"ibbomb_vsr","ibbomb"}) if(!bay && DoesODFExist(name)) bay=BuildObject(name,team,ahead(-90.0f,0.0f));
        VrvLog("TEST drivable: bomber bay %d, max scrap 500",bay);
    }
    if(at==9*TPS) {HopOut(me);VrvLog("TEST drivable: player %d hops out",me);}
    if(at%TPS==0) {
        char keys[200]="";
        for(int vk=0x08;vk<0xFF;++vk) if(GetAsyncKeyState(vk)&0x8000) {char k[8];sprintf_s(k," %02x",vk);strcat_s(keys,k);}
        if(keys[0]) VrvLog("TEST drivable: keys held at %d s:%s",at/TPS,keys);
    }
    if(at<12*TPS)return;
    int slot=0,t=at-12*TPS;
    for(const int length:{70,40,40,40,40,60}) {if(t<length*TPS)break;t-=length*TPS;++slot;}
    if(slot==5) {
        static Handle tower=0,rig=0;
        const auto status=[&](const char* when) {
            const Vector a=tower?GetPosition(tower):Vector(0,0,0),b=rig?GetPosition(rig):Vector(0,0,0);
            const vrv::drivable::Repair* job=rig?vrv::drivable::FindRepair(rig):nullptr;
            VrvLog("TEST drivable: repair %s: tower %ld/%ld rig dist %.1f cmd %d user %d scrap %d job %d started %d healed %d/%d cost %d cons %.1f shown %d engine %d/%d %.1f",when,
                tower?GetCurHealth(tower):-1L,tower?GetMaxHealth(tower):-1L,std::hypot(a.x-b.x,a.z-b.z),rig?(int)GetCurrentCommand(rig):-1,
                GetPlayerHandle(team)==rig?1:0,GetScrap(team),job?1:0,job?job->started:0,job?job->healed:0,job?job->total:0,job?job->cost:0,
                rig&&IsAround(rig)?GetAnimationFrame(rig,"cons"):-1.0f,job?job->shown:0,
                vrv::rigbuild::Query(rig).active?1:0,vrv::rigbuild::Query(rig).paid?1:0,vrv::rigbuild::Query(rig).elapsed);
        };
        if(t==0) {
            if(!IsPerson(me)) HopOut(me);
            for(const char* name:{"ibgtow_vsr","ibgtow"}) if(!tower && DoesODFExist(name)) tower=BuildObject(name,team,ahead(45.0f,0.0f));
            for(const char* name:{"ivcons_vsr","ivcons"}) if(!rig && DoesODFExist(name)) rig=BuildObject(name,team,ahead(45.0f,70.0f));
            int missing=0;
            VrvLog("TEST drivable: repair slot: tower %d rig %d, price at full %d",tower,rig,tower?vrv::drivable::RepairCost(tower,&missing):-1);
        }
        if(!tower || !rig) return;
        if(t==TPS) {
            SetCurHealth(tower,GetMaxHealth(tower)/2);SetScrap(team,100);
            int missing=0,seconds=0;const int price=vrv::drivable::RepairCost(tower,&missing,&seconds);
            const int r=static_cast<int>(vrv::drivable::OrderRepair(team,rig,tower,Turn,TPS));
            VrvLog("TEST drivable: repair AI order: result %d price %d missing %d seconds %d",r,price,missing,seconds);
        }
        if(t%TPS==0) {char when[16];sprintf_s(when,"t %d",t/TPS);status(when);}
        if(t==31*TPS) {HopOut(rig);VrvLog("TEST drivable: repair rig crew steps out");}
        if(t==32*TPS) {
            if(IsPerson(me)) {Matrix m;GetPosition(rig,m);m.posit.x+=m.right.x*6.0f;m.posit.z+=m.right.z*6.0f;m.posit.y=TerrainFindFloor(m.posit.x,m.posit.z)+1.0f;SetPosition(me,m);}
            {
                const Handle p=GetPlayerHandle(team);
                VrvLog("TEST drivable: seat check: player %d me %d person %d alive2 %d; rig intact %d team %d isplayer %d pilot %d alive2 %d",
                    p,me,p&&IsPerson(p)?1:0,p&&IsAlive2(p)?1:0,vrv::drivable::Intact(rig)?1:0,GetTeamNum(rig),IsPlayer(rig)?1:0,HasPilot(rig)?1:0,IsAlive2(rig)?1:0);
            }
            const bool sat=vrv::drivable::Board(team,rig);
            SetCurHealth(tower,GetMaxHealth(tower)/4);SetScrap(team,100);
            const int price=vrv::drivable::RepairCost(tower);
            const int r=static_cast<int>(vrv::drivable::OrderRepair(team,rig,tower,Turn,TPS));
            VrvLog("TEST drivable: repair from the seat: boarded %d result %d price %d",sat?1:0,r,price);
        }
        if(t==58*TPS && GetPlayerHandle(team)==rig) HopOut(rig);
        return;
    }
    if(slot>=6) {
        if(t==TPS) {
            char dir[260]="";size_t size=0;FILE* file=nullptr;
            if(getenv_s(&size,dir,sizeof(dir),"VRV_SIGNAL_DIR")==0 && dir[0] && strcat_s(dir,"\\done.txt")==0 && fopen_s(&file,dir,"w")==0 && file)fclose(file);
            VrvLog("TEST drivable: done");
        }
        return;
    }
    const bool vrvPickup=slot<2;
    const int hopAt=slot==0?66:30;
    if(t==0) {
        const char* sets[5][2]={{"ivcons_vsr","ivcons"},{"ivserv_vsr","ivserv"},{"ivapc_vsr","ivapc"},{"ivbomb_vsr","ivbomb"},{"fvartl_vsr","fvartl"}};
        if(!IsPerson(me)) {HopOut(me);VrvLog("TEST drivable: slot %d: player %d was in a craft, hops out",slot,me);}
        for(int k=0;k<2 && !odf[slot][0];++k) if(DoesODFExist(sets[slot][k])) strcpy_s(odf[slot],sets[slot][k]);
        if(!odf[slot][0]) {VrvLog("TEST drivable: no ODF for slot %d",slot);return;}
        craft[slot]=BuildObject(odf[slot],team,ahead(60.0f,0.0f));
        GetObjInfo(me,Get_CFG,pilotOdf);
        char s[220];stateOf(craft[slot],s,sizeof(s));
        VrvLog("TEST drivable: slot %d built %s %d: %s",slot,odf[slot],craft[slot],s);
    }
    const Handle h=craft[slot];
    if(!h || !IsAround(h)) {if(t%TPS==0 && t<=hopAt*TPS)VrvLog("TEST drivable: slot %d %s gone at %d s",slot,odf[slot],t/TPS);return;}
    if(t==TPS) {
        GetPosition(h,startAt[slot]);
        if(vrvPickup) {
            const bool ok=vrv::drivable::StartPickup(team,h,Turn,TPS);
            VrvLog("TEST drivable: %s VRV Pick Me Up %s",odf[slot],ok?"started":"refused");
        } else {
            SetCommand(h,CMD_RESCUE,1,me);
            VrvLog("TEST drivable: %s native Pick Me Up (CMD_RESCUE) on pilot %d",odf[slot],me);
        }
    }
    if(t%TPS==0 && t<=(hopAt+(slot>=2?8:0))*TPS) {
        char s[220];stateOf(h,s,sizeof(s));Vector p;GetPosition(h,p);
        const vrv::rigbuild::State eng=vrv::rigbuild::Query(h);const vrv::drivable::RigJob* job=vrv::drivable::FindJob(h);
        const vrv::drivable::Pickup* pick=vrv::drivable::FindPickup(h);
        VrvLog("TEST drivable: %s t %d: %s moved %.1f engine %d/%d/%d %.1f of %.1f job %d native %d cons %.1f pickup %d crewOut %d landed %d range %d",odf[slot],t/TPS,s,
            std::hypot(p.x-startAt[slot].x,p.z-startAt[slot].z),eng.rig?1:0,eng.active?1:0,eng.paid?1:0,eng.elapsed,eng.duration,
            job?1:0,job?job->native:-1,GetAnimationFrame(h,"cons"),pick?1:0,pick?pick->crewOut:0,pick?pick->landed:0,
            IsPerson(GetPlayerHandle(team))&&vrv::drivable::InBoardRange(h,GetPlayerHandle(team))?1:0);
        if(me==h && !boarded[slot]){boarded[slot]=true;VrvLog("TEST drivable: %s BOARDED at %d s",odf[slot],t/TPS);}
    }
    if(slot==0 && t==30*TPS && me!=h && IsPerson(me)) {
        const bool ok=vrv::drivable::Board(team,h);
        VrvLog("TEST drivable: %s DLL board fallback %s, player now %d",odf[slot],ok?"done":"failed",GetPlayerHandle(team));
    }
    if(slot==0 && t==31*TPS) {
        const auto press=[](auto set,Handle c) {
            using Sdk=std::remove_cv_t<std::remove_reference_t<typename VrvSecondArg<decltype(set)>::type>>;
            Sdk v{};v.deploy=1;set(c,v,CTRL_DEPLOY);
        };
        press(&SetControls,h);
        VrvLog("TEST drivable: user rig Deploy pressed: deploying %d deployed %d",IsDeploying(h)?1:0,IsDeployed(h)?1:0);
    }
    if(slot==0 && t==35*TPS) {
        SetScrap(team,300);
        vrv::drivable::Offer offers[vrv::drivable::kITEMS];
        const int listed=vrv::drivable::Offers(h,team,offers);
        int item=0;
        for(int i=0;i<vrv::drivable::kITEMS;++i) {
            if(!offers[i].listed) continue;
            VrvLog("TEST drivable: rig offer %d: %s \"%s\" cost %d time %.1f unlocked %d",i+1,offers[i].odf,offers[i].name,offers[i].cost,offers[i].seconds,offers[i].unlocked?1:0);
            if(!item && offers[i].unlocked && offers[i].cost<=300) item=i+1;
        }
        const int result=item?static_cast<int>(vrv::drivable::Start(team,h,item,Turn,TPS)):-1;
        VrvLog("TEST drivable: rig build start: %d offers, item %d, result %d, scrap now %d, user %d",listed,item,result,GetScrap(team),GetPlayerHandle(team)==h?1:0);
    }
    if(slot==3 && t==25*TPS && bay && IsAround(bay)) {
        Damage(bay,100000);
        char s[220];stateOf(h,s,sizeof(s));
        VrvLog("TEST drivable: bomber bay destroyed with the bomber at: %s",s);
    }
    if(t==hopAt*TPS && me==h) {HopOut(h);VrvLog("TEST drivable: %s player hops out",odf[slot]);}
    if(t==(hopAt+1)*TPS) {
        char s[220];stateOf(h,s,sizeof(s));
        VrvLog("TEST drivable: %s after hop out: %s",odf[slot],s);
        GetPosition(h,startAt[slot]);
        Vector q=startAt[slot];q.x+=40.0f;q.y=TerrainFindFloor(q.x,q.z);
        Goto(h,q,1);
    }
    if(t==(hopAt+5)*TPS) {
        char s[220];stateOf(h,s,sizeof(s));Vector p;GetPosition(h,p);
        VrvLog("TEST drivable: %s self drive check: %s moved %.1f",odf[slot],s,std::hypot(p.x-startAt[slot].x,p.z-startAt[slot].z));
    }
}

// T-1082: Z upgrade and X demolish from the driven constructor, through
// VRV's own orders (DrivableCraft.h OrderUpgrade, OrderDemolish). At 6 s an
// ISDF constructor 12 m ahead, a Scion kiln 32 m ahead (upgradeName names the
// forge) and a Gun Tower 30 m ahead 22 m aside; the player sits in the rig at
// 8 s and deploys it at 9 s. 14 s: Z on the kiln with 600 scrap; every second
// the job, the engine's rig state, the kiln's ODF and health, the scrap. Once
// the upgrade is over (or at 100 s): X on the tower; every second the
// demolition, the tower and the scrap, to its end. done.txt at the end.
static inline void VrvTestRigStructure(int Turn,int TPS)
{
    static int first=-1,upgradeEnd=0,demolishAt=0,doneAt=0;static Handle rig=0,kiln=0,tower=0;
    if(first<0)first=Turn;
    const int at=Turn-first,team=GetLocalPlayerTeamNumber();
    const Handle me=GetPlayerHandle(team);if(!me)return;
    const auto ahead=[&](float d,float side) {
        Matrix pose;GetPosition(me,pose);
        const float x=pose.posit.x+pose.front.x*d+pose.front.z*side,z=pose.posit.z+pose.front.z*d-pose.front.x*side;
        return Vector(x,TerrainFindFloor(x,z)+1.0f,z);
    };
    const auto cfgOf=[](Handle h,char (&out)[64]) {out[0]='\0';if(h && IsAround(h))GetObjInfo(h,Get_CFG,out);};
    if(at==6*TPS) {
        if(!IsPerson(me)) HopOut(me);
        SetMaxScrap(team,1000);SetScrap(team,0);
        for(const char* name:{"ivcons_vsr","ivcons"}) if(!rig && DoesODFExist(name)) rig=BuildObject(name,team,ahead(12.0f,0.0f));
        for(const char* name:{"fbkiln_vsr","fbkiln"}) if(!kiln && DoesODFExist(name)) kiln=BuildObject(name,team,ahead(32.0f,0.0f));
        // T-1083 run 1: the tower 22 m beside the kiln was gone before X (the forge's larger footprint replaced the kiln next to it); it now stands behind the player.
        for(const char* name:{"ibgtow_vsr","ibgtow"}) if(!tower && DoesODFExist(name)) tower=BuildObject(name,team,ahead(-20.0f,0.0f));
        char up[48]="";const bool has=kiln && vrv::rigbuild::UpgradeName(static_cast<int>(kiln),up);
        char kc[64];cfgOf(kiln,kc);
        VrvLog("TEST rigstructure: rig %d kiln %d (%s, engine upgrade %d %s) tower %d, native rig %d",rig,kiln,kc,has?1:0,up,tower,
            vrv::rigbuild::Available(static_cast<int>(rig))?1:0);
    }
    if(!rig) return;
    // Probe 1: Board failed (result 0) with the rig's own pilot aboard
    // (needPilot): its crew steps out first, as in VrvTestDrivable slot 5.
    if(at==7*TPS) {HopOut(rig);VrvLog("TEST rigstructure: rig crew steps out");}
    if(at==8*TPS) {
        if(IsPerson(me)) {Matrix m;GetPosition(rig,m);m.posit.x+=m.right.x*6.0f;m.posit.z+=m.right.z*6.0f;m.posit.y=TerrainFindFloor(m.posit.x,m.posit.z)+1.0f;SetPosition(me,m);}
        const bool ok=vrv::drivable::Board(team,rig);VrvLog("TEST rigstructure: board %d, player %d",ok?1:0,GetPlayerHandle(team));
    }
    if(at==9*TPS) {
        const auto press=[](auto set,Handle c) {
            using Sdk=std::remove_cv_t<std::remove_reference_t<typename VrvSecondArg<decltype(set)>::type>>;
            Sdk v{};v.deploy=1;set(c,v,CTRL_DEPLOY);
        };
        press(&SetControls,rig);
        VrvLog("TEST rigstructure: Deploy pressed");
    }
    if(at==14*TPS) {
        SetScrap(team,600);
        char up[48]="";int cost=0;const bool has=vrv::drivable::UpgradeOf(kiln,up,&cost);
        const int r=static_cast<int>(vrv::drivable::OrderUpgrade(team,rig,kiln,Turn,TPS));
        VrvLog("TEST rigstructure: Z upgrade order: result %d, upgrade %d %s cost %d, scrap now %d, deployed %d, dist %.1f, user %d",r,has?1:0,up,cost,
            GetScrap(team),IsDeployed(rig)?1:0,vrv::drivable::FlatDistance(rig,kiln),GetPlayerHandle(team)==rig?1:0);
        if(r!=0) upgradeEnd=at;
    }
    if(at>14*TPS && at%TPS==0 && !demolishAt) {
        const vrv::rigbuild::State eng=vrv::rigbuild::Query(static_cast<int>(rig));const vrv::drivable::RigJob* job=vrv::drivable::FindJob(rig);
        char kc[64];cfgOf(kiln,kc);
        VrvLog("TEST rigstructure: upgrade t %d: job %d item %d engine %d/%d/%d %.1f of %.1f kiln %d alive %d cfg %s health %ld/%ld scrap %d",at/TPS,job?1:0,job?job->item:0,
            eng.pending?1:0,eng.active?1:0,eng.paid?1:0,eng.elapsed,eng.duration,kiln,kiln&&IsAround(kiln)?1:0,kc,kiln&&IsAround(kiln)?GetCurHealth(kiln):-1L,
            kiln&&IsAround(kiln)?GetMaxHealth(kiln):-1L,GetScrap(team));
        if(!job && !upgradeEnd) upgradeEnd=at;
        if(at%(5*TPS)==0) VrvLog("TEST rigstructure: tower %d around %d health %ld",tower,tower&&IsAround(tower)?1:0,tower&&IsAround(tower)?GetCurHealth(tower):-1L);
    }
    if(!demolishAt && ((upgradeEnd && at>=upgradeEnd+2*TPS) || at>=100*TPS)) {
        demolishAt=at;
        SetScrap(team,100);
        int value=0;float seconds=0.0f;vrv::drivable::DemolishTerms(tower,value,seconds);
        const int r=static_cast<int>(vrv::drivable::OrderDemolish(team,rig,tower,Turn,TPS));
        const vrv::drivable::Demolition* job=vrv::drivable::FindDemolition(rig);
        VrvLog("TEST rigstructure: X demolish order: result %d value %d seconds %.1f can %d shown %d scrap %d dist %.1f",r,value,seconds,
            tower?(vrv::drivable::CanDemolish(tower)?1:0):-1,job?job->shown:-1,GetScrap(team),tower?vrv::drivable::FlatDistance(rig,tower):-1.0f);
        if(r!=0) doneAt=at+2*TPS;
    }
    if(demolishAt && at>demolishAt && at%TPS==0 && !doneAt) {
        const vrv::drivable::Demolition* job=vrv::drivable::FindDemolition(rig);
        const vrv::rigbuild::State eng=vrv::rigbuild::Query(static_cast<int>(rig));
        VrvLog("TEST rigstructure: demolish t %d: job %d engine %d/%d/%d %.1f of %.1f tower around %d scrap %d",at/TPS,job?1:0,eng.pending?1:0,eng.active?1:0,
            eng.paid?1:0,eng.elapsed,eng.duration,tower&&IsAround(tower)?1:0,GetScrap(team));
        if(!job) doneAt=at+2*TPS;
    }
    if(doneAt && at==doneAt) {
        VrvLog("TEST rigstructure: end: tower around %d, scrap %d",tower&&IsAround(tower)?1:0,GetScrap(team));
        char dir[260]="";size_t size=0;FILE* file=nullptr;
        if(getenv_s(&size,dir,sizeof(dir),"VRV_SIGNAL_DIR")==0 && dir[0] && strcat_s(dir,"\\done.txt")==0 && fopen_s(&file,dir,"w")==0 && file)fclose(file);
        VrvLog("TEST rigstructure: done");
    }
}

// T-1085: the build list follows Deploy and a finished building packs the
// driven rig up. 6 s an ISDF constructor, 8 s the player in, 9 s Deploy; once
// it stands, key 1 (DrivableCraft.h Start, 600 scrap); the building finished,
// the rig must pack up untouched; 4 s later Deploy and a second building, which
// must take another square and pack the rig up again; then Deploy, a third, and
// Deploy while it is half built: the job drops, the price comes back. No two
// buildings may share a square and the rig stands outside them (T-1086). Twice
// a second: the deploy state, the job, the number of buildings. The list's own
// lines ("Rig build: list shown/hidden") come from UnitOrders. VRV_RIG: another
// constructor, VRV_RIG_ITEM: another key than 1,
// VRV_RIG_SCRAP=1: loose scrap and a tank ahead, VRV_RIG_LOOK=1: pictures while
// the first one goes up, then done. done.txt 6 s after the last packing up, or at 90 s.
static inline void VrvTestRigPack(int Turn,int TPS)
{
    static int first=-1,ordered=0,packed=0,again=0,packed2=0,third=0,own=0,over=0,before=0;static Handle rig=0;static float siteX=0,siteZ=0;
    if(first<0)first=Turn;
    const int at=Turn-first,team=GetLocalPlayerTeamNumber();
    const Handle me=GetPlayerHandle(team);if(!me)return;
    const auto press=[](auto set,Handle c) {
        using Sdk=std::remove_cv_t<std::remove_reference_t<typename VrvSecondArg<decltype(set)>::type>>;
        Sdk v{};v.deploy=1;set(c,v,CTRL_DEPLOY);
    };
    if(at==6*TPS) {
        if(!IsPerson(me)) HopOut(me);
        Matrix pose;GetPosition(me,pose);
        const float x=pose.posit.x+pose.front.x*12.0f,z=pose.posit.z+pose.front.z*12.0f;
        SetMaxScrap(team,1000);SetScrap(team,600);
        char asked[64]="";size_t askedSize=0;getenv_s(&askedSize,asked,sizeof(asked),"VRV_RIG"); // another race's rig
        for(const char* name:{static_cast<const char*>(asked),"ivcons_vsr","ivcons"}) if(!rig && name[0] && DoesODFExist(name)) rig=BuildObject(name,team,Vector(x,TerrainFindFloor(x,z)+1.0f,z));
        char lay[8]="";size_t laySize=0;getenv_s(&laySize,lay,sizeof(lay),"VRV_RIG_SCRAP");
        if(lay[0]=='1') {
            for(int n=0;n<9;++n) {const float sx=x+(n%3-1)*26.0f,sz=z+34.0f+(n/3)*22.0f;BuildObject("npscr1",0,Vector(sx,TerrainFindFloor(sx,sz)+1.0f,sz));}
            for(const char* name:{"ivtank_vsr","ivtank"}) if(DoesODFExist(name)) {const float sz=z+50.0f;const Handle t=BuildObject(name,team,Vector(x,TerrainFindFloor(x,sz)+1.0f,sz));VrvLog("TEST rigpack: scrap and tank %d laid ahead",t);break;}
        }
        char cfg[64]="";if(rig) GetObjInfo(rig,Get_CFG,cfg);VrvLog("TEST rigpack: rig %d %s native %d",rig,cfg,vrv::rigbuild::Available(static_cast<int>(rig))?1:0);
    }
    if(!rig) return;
    if(at==7*TPS) HopOut(rig);
    if(at==8*TPS) {
        if(IsPerson(me)) {Matrix m;GetPosition(rig,m);m.posit.x+=m.right.x*6.0f;m.posit.z+=m.right.z*6.0f;m.posit.y=TerrainFindFloor(m.posit.x,m.posit.z)+1.0f;SetPosition(me,m);}
        const bool ok=vrv::drivable::Board(team,rig);VrvLog("TEST rigpack: board %d",ok?1:0);
    }
    if(at<9*TPS) return;
    if(at==9*TPS) {press(&SetControls,rig);VrvLog("TEST rigpack: t %.1f Deploy pressed",(float)at/(float)TPS);}
    // T-1086: the squares the engine registered for what stands here (GameObject+0x160, read only).
    using vrv::buildsite::Squares;
    struct Standing {Handle h;Squares s;char cfg[64];};
    const float metres=vrv::rigbuild::SquareSize()/vrv::buildsite::kSTEP;
    const auto standing=[&]() {
        std::vector<Standing> list;auto* image=vrv::rigbuild::Image();
        size_t n=0;GetAllGameObjectHandles(n,nullptr);std::vector<Handle> all(n?n:1);
        if(image && n && GetAllGameObjectHandles(n,all.data())) for(size_t i=0;i<n;++i) {
            if(!all[i] || !IsBuilding(all[i])) continue;
            const auto* object=vrv::rigbuild::Object(image,static_cast<int>(all[i]));const Squares* kept=nullptr;
            if(!object || !vrv::buildprogress::Read(object,0x160,kept) || !kept) continue;
            Standing one{all[i],*kept,""};GetObjInfo(all[i],Get_CFG,one.cfg);list.push_back(one);
        }
        return list;
    };
    const auto pairs=[&](const char* when) {
        const auto list=standing();int bad=0;Matrix m;GetPosition(rig,m);
        for(size_t i=0;i<list.size();++i) {
            const float gap=vrv::buildsite::Gap(list[i].s,metres*vrv::buildsite::kSTEP,m.posit.x,m.posit.z);
            VrvLog("TEST rigpack: %s: %s squares x %.0f..%.0f z %.0f..%.0f, rig %.1f m off",when,list[i].cfg,list[i].s.x0*metres,list[i].s.x1*metres,list[i].s.z0*metres,list[i].s.z1*metres,gap);
            // A Kiln brings its own lung, a Forge likewise: that one stands on its squares.
            for(size_t j=i+1;j<list.size();++j) if(vrv::buildsite::Overlap(list[i].s,list[j].s) && !strstr(list[i].cfg,"lung") && !strstr(list[j].cfg,"lung")) {++bad;VrvLog("TEST rigpack: OVERLAP %s and %s",list[i].cfg,list[j].cfg);}
            if(gap<=0.0f) {++bad;VrvLog("TEST rigpack: OVERLAP rig inside %s",list[i].cfg);}
        }
        VrvLog("TEST rigpack: %s: %d buildings with squares, overlaps %d",when,static_cast<int>(list.size()),bad);
    };
    // What the engine keeps on the squares around: units and loose scrap must not be there,
    // or a parked tank would turn a site down (VRV_RIG_SCRAP lays scrap and a tank ahead).
    const auto kept=[&]() {
        auto* image=vrv::rigbuild::Image();if(!image)return;
        struct List {const unsigned char* const* begin;const unsigned char* const* end;};
        const auto square=reinterpret_cast<const List* (__fastcall*)(int,int)>(image+0xe09d);
        const Vector at=GetPosition(rig);const int step=vrv::buildsite::kSTEP,cx=static_cast<int>(std::floor(at.x/(metres*step))),cz=static_cast<int>(std::floor(at.z/(metres*step)));
        for(int z=cz-1;z<=cz+3;++z) for(int x=cx-3;x<=cx+3;++x) {
            const List* list=square(x*step,z*step);char names[200]="";
            if(!vrv::messages::Readable(list,sizeof(List)) || list->begin==list->end) continue;
            for(const auto* o=list->begin;o!=list->end && strlen(names)<130;++o) {
                const unsigned char* cls=nullptr;char name[48]="?";
                if(vrv::messages::Readable(o,4) && vrv::buildprogress::Read(*o,0x478,cls) && cls) {char n[48]{};if(vrv::buildprogress::Read(cls,0x28,n)){n[47]=0;strcpy_s(name,n);}}
                strcat_s(names," ");strcat_s(names,name);
            }
            VrvLog("TEST rigpack: square (%.0f, %.0f) keeps%s",x*step*metres,z*step*metres,names);
        }
    };
    // Every item the rig offers: where it would go now and what that would cover.
    const auto sweep=[&]() {
        vrv::drivable::Offer offers[vrv::drivable::kITEMS];vrv::drivable::Offers(rig,team,offers);const auto list=standing();
        for(int i=0;i<vrv::drivable::kITEMS;++i) {
            if(!offers[i].listed) continue;
            Vector site,front;Squares s;float got[3]={0,0,0};int bad=0;
            if(!vrv::drivable::FindSite(rig,offers[i].odf,site,front)) {VrvLog("TEST rigpack: sweep %s: no room",offers[i].odf);continue;}
            const float ask[3]={site.x,site.y,site.z},facing[3]={front.x,0.0f,front.z};
            const bool ok=vrv::rigbuild::Preview(static_cast<int>(rig),offers[i].odf,ask,facing,got,&s);
            for(const auto& one:list) if(vrv::buildsite::Overlap(one.s,s)) ++bad;
            VrvLog("TEST rigpack: sweep %s: preview %d at (%.0f, %.0f) squares x %.0f..%.0f z %.0f..%.0f, rig %.1f m off, overlaps %d",offers[i].odf,ok?1:0,got[0],got[2],
                s.x0*metres,s.x1*metres,s.z0*metres,s.z1*metres,vrv::buildsite::Gap(s,metres*vrv::buildsite::kSTEP,GetPosition(rig).x,GetPosition(rig).z),bad);
        }
    };
    // A refused order: what stands near.
    const auto why=[&]() {
        Matrix m;GetPosition(rig,m);VrvLog("TEST rigpack: no room: rig at (%.1f, %.1f) front (%.2f, %.2f)",m.posit.x,m.posit.z,m.front.x,m.front.z);
        size_t n=0;GetAllGameObjectHandles(n,nullptr);std::vector<Handle> all(n?n:1);
        if(n && GetAllGameObjectHandles(n,all.data())) for(size_t i=0;i<n;++i) if(all[i] && vrv::drivable::FlatDistance(all[i],rig)<100.0f) {
            char cfg[64]="",cls[64]="";GetObjInfo(all[i],Get_CFG,cfg);GetObjInfo(all[i],Get_GOClass,cls);const Vector p=GetPosition(all[i]);
            VrvLog("TEST rigpack: near %s %s at %.1f m (%.0f, %.0f) team %d craft %d building %d",cfg,cls,vrv::drivable::FlatDistance(all[i],rig),p.x,p.z,GetTeamNum(all[i]),
                IsCraftButNotPerson(all[i])?1:0,IsBuilding(all[i])?1:0);
        }
    };
    static int key=0;
    if(!key) {char asked[16]="";size_t n=0;getenv_s(&n,asked,sizeof(asked),"VRV_RIG_ITEM");key=asked[0]?atoi(asked):1;if(key<1||key>vrv::drivable::kITEMS)key=1;}
    const bool down=IsDeployed(rig);
    // T-1087, VRV_RIG_LIST=1: only the list on screen: what each slot is and which
    // colours its row has (flags & 0xf: 0 usual, 4 disabled), pictures, done.
    static int look=0;static char list[8]="?";
    if(list[0]=='?') {size_t n=0;list[0]=0;getenv_s(&n,list,sizeof(list),"VRV_RIG_LIST");}
    if(list[0]=='1') {
        if(down && !look) look=at;
        const auto signal=[](const char* name) {
            char dir[260]="";size_t size=0;FILE* file=nullptr;
            if(getenv_s(&size,dir,sizeof(dir),"VRV_SIGNAL_DIR")==0 && dir[0] && strcat_s(dir,name)==0 && fopen_s(&file,dir,"w")==0 && file)fclose(file);
        };
        if(look && at==look+2*TPS) {
            vrv::drivable::Offer offers[vrv::drivable::kITEMS];vrv::drivable::Offers(rig,team,offers);auto* image=vrv::rowstate::Image();
            const auto state=[&](const char* row) {
                char text[96]="";
                for(const char* part:vrv::rowstate::Parts) {const auto* flags=image?vrv::rowstate::FlagsOf(image,row,part):nullptr;char one[16];sprintf_s(one," %d",flags?static_cast<int>(*flags&0xf):-1);strcat_s(text,one);}
                VrvLog("TEST rigpack: list row %s colours%s",row,text);
            };
            for(int i=0;i<vrv::drivable::kITEMS;++i) {
                char row[40];sprintf_s(row,"VrvRigBuild.Item%d",(i+1)%10);
                VrvLog("TEST rigpack: list slot %d %s listed %d unlocked %d shown %d",i+1,offers[i].odf,offers[i].listed?1:0,offers[i].unlocked?1:0,IFace_IsActive(row)?1:0);state(row);
            }
            for(const char* row:{"VrvRigBuild.Repair","VrvRigBuild.Upgrade","VrvRigBuild.Demolish"}) state(row);
            signal("\\shot.txt");
        }
        if((look && at==look+20*TPS) || at==60*TPS) {signal("\\done.txt");VrvLog("TEST rigpack: done");}
        return;
    }
    if(down && !ordered) {
        ordered=at;vrv::drivable::RigJob job;
        const int r=static_cast<int>(vrv::drivable::Start(team,rig,key,Turn,TPS,&job));
        VrvLog("TEST rigpack: t %.1f deployed; key result %d %s paid %d %.1f s, scrap %d",(float)at/(float)TPS,r,job.odf,job.cost,job.seconds,GetScrap(team));
        const auto& ask=vrv::rigbuild::LastAttempt();
        siteX=job.siteX;siteZ=job.siteZ;
        VrvLog("TEST rigpack: asked (%.2f, %.2f, %.2f) got (%.2f, %.2f, %.2f) class kept %d",ask.asked[0],ask.asked[1],ask.asked[2],ask.got[0],ask.got[1],ask.got[2],ask.kept);
        if(r!=0) why();
    }
    // T-1082, VRV_RIG_LOOK=1: pictures of the building while it goes up (the beam, the rising frame), then done.
    static char during[8]="?";
    if(during[0]=='?') {size_t n=0;during[0]=0;getenv_s(&n,during,sizeof(during),"VRV_RIG_LOOK");}
    if(during[0]=='1' && ordered && (at==ordered+TPS || at==ordered+9*TPS)) {
        char dir[260]="";size_t size=0;FILE* file=nullptr;const bool start=at==ordered+TPS;
        VrvLog("TEST rigpack: t %.1f look %s, job %d",(float)at/(float)TPS,start?"starts":"ends",vrv::drivable::FindJob(rig)?1:0);
        if(getenv_s(&size,dir,sizeof(dir),"VRV_SIGNAL_DIR")==0 && dir[0] && strcat_s(dir,start?"\\shot.txt":"\\done.txt")==0 && fopen_s(&file,dir,"w")==0 && file)fclose(file);
    }
    const bool folded=!down && !IsDeploying(rig) && !IsUnDeploying(rig);
    if(ordered && at>ordered+TPS && folded && !packed) {packed=at;VrvLog("TEST rigpack: t %.1f packed up by itself",(float)at/(float)TPS);pairs("first");kept();}
    if(packed && at==packed+4*TPS) {press(&SetControls,rig);VrvLog("TEST rigpack: t %.1f Deploy pressed again",(float)at/(float)TPS);}
    if(packed && down && !again) again=at;
    // A second building beside the first: another square, then it packs up again.
    const auto order=[&](const char* what) {
        vrv::drivable::RigJob job;const int r=static_cast<int>(vrv::drivable::Start(team,rig,key,Turn,TPS,&job));
        VrvLog("TEST rigpack: t %.1f %s building result %d at (%.0f, %.0f), %.1f m from the first, paid %d, scrap %d",(float)at/(float)TPS,what,r,job.siteX,job.siteZ,
            std::hypot(job.siteX-siteX,job.siteZ-siteZ),job.cost,GetScrap(team));
        if(r!=0) why();
    };
    if(again && at==again+TPS) order("second");
    if(again && at>again+2*TPS && folded && !packed2) {packed2=at;VrvLog("TEST rigpack: t %.1f packed up by itself after the second",(float)at/(float)TPS);pairs("second");sweep();}
    if(packed2 && at==packed2+4*TPS) press(&SetControls,rig);
    if(packed2 && down && !third) third=at;
    // The third is dropped half built: the player packs up, the price comes back.
    if(third && at==third+TPS) {before=GetScrap(team);order("third");}
    if(third && at==third+3*TPS) {own=at;press(&SetControls,rig);VrvLog("TEST rigpack: t %.1f Deploy pressed while it builds, job %d",(float)at/(float)TPS,vrv::drivable::FindJob(rig)?1:0);}
    if(own && folded && !over) VrvLog("TEST rigpack: t %.1f folded, job %d, scrap %d of %d",(float)at/(float)TPS,vrv::drivable::FindJob(rig)?1:0,GetScrap(team),before);
    if(own && folded && !over) over=at;
    if(at%(TPS/2>0?TPS/2:1)==0) {
        size_t n=0;GetAllGameObjectHandles(n,nullptr);std::vector<Handle> all(n?n:1);int buildings=0;
        if(n && GetAllGameObjectHandles(n,all.data())) for(size_t i=0;i<n;++i) if(all[i] && IsBuilding(all[i]) && GetTeamNum(all[i])==team) ++buildings;
        VrvLog("TEST rigpack: t %.1f user %d state %s job %d buildings %d scrap %d",(float)at/(float)TPS,GetPlayerHandle(team)==rig?1:0,
            down?"deployed":IsDeploying(rig)?"deploying":IsUnDeploying(rig)?"undeploying":"folded",vrv::drivable::FindJob(rig)?1:0,buildings,GetScrap(team));
    }
    // A look at the buildings from 80 m behind them.
    if(over && at==over+TPS) {
        Matrix m;GetPosition(rig,m);m.posit.x-=m.front.x*80.0f;m.posit.z-=m.front.z*80.0f;m.posit.y=TerrainFindFloor(m.posit.x,m.posit.z)+2.0f;SetPosition(rig,m);
    }
    if(over && at==over+3*TPS) {
        char dir[260]="";size_t size=0;FILE* file=nullptr;
        if(getenv_s(&size,dir,sizeof(dir),"VRV_SIGNAL_DIR")==0 && dir[0] && strcat_s(dir,"\\shot.txt")==0 && fopen_s(&file,dir,"w")==0 && file)fclose(file);
    }
    if((over && at==over+6*TPS) || at==90*TPS) {
        char dir[260]="";size_t size=0;FILE* file=nullptr;
        if(getenv_s(&size,dir,sizeof(dir),"VRV_SIGNAL_DIR")==0 && dir[0] && strcat_s(dir,"\\done.txt")==0 && fopen_s(&file,dir,"w")==0 && file)fclose(file);
        VrvLog("TEST rigpack: done");
    }
}

// T-1083: what a driven service truck and a driven APC do for their player.
// 6 s: an ISDF service truck 14 m ahead, a Gun Tower 12 m beside it at 40 %,
// a tank 10 m beside it at 40 % hull and no ammunition. 7 s the truck's crew
// steps out, 8 s the player sits in it. To 28 s every second: the tower's and
// the tank's health and the tank's ammunition (does the truck service them
// with its player aboard?). 29-31 s fire held. 33 s the player steps out; an
// APC 16 m ahead, its crew out at 35 s, the player in at 36 s; 38-40 s fire
// held, 46-47 s deploy held; every second the persons around by kind
// (soldiers, pilots) and the APC's ammunition (InternalSoldiersAreAmmo).
static inline void VrvTestDriveDuty(int Turn,int TPS)
{
    static int first=-1;static Handle truck=0,tower=0,tank=0,apc=0;
    if(first<0)first=Turn;
    const int at=Turn-first,team=GetLocalPlayerTeamNumber();
    const Handle me=GetPlayerHandle(team);if(!me)return;
    const auto ahead=[&](float d,float side) {
        Matrix pose;GetPosition(me,pose);
        const float x=pose.posit.x+pose.front.x*d+pose.front.z*side,z=pose.posit.z+pose.front.z*d-pose.front.x*side;
        return Vector(x,TerrainFindFloor(x,z)+1.0f,z);
    };
    const auto press=[](Handle c,bool fire,bool deploy) {
        using Sdk=std::remove_cv_t<std::remove_reference_t<typename VrvSecondArg<decltype(&SetControls)>::type>>;
        Sdk v{};v.fire=fire?1:0;v.deploy=deploy?1:0;SetControls(c,v,(fire?CTRL_FIRE:0)|(deploy?CTRL_DEPLOY:0));
    };
    const auto seat=[&](Handle craft,const char* what) {
        if(IsPerson(me)) {Matrix m;GetPosition(craft,m);m.posit.x+=m.right.x*7.0f;m.posit.z+=m.right.z*7.0f;m.posit.y=TerrainFindFloor(m.posit.x,m.posit.z)+1.0f;SetPosition(me,m);}
        const bool ok=vrv::drivable::Board(team,craft);
        VrvLog("TEST driveduty: board %s %d: %d, player %d",what,craft,ok?1:0,GetPlayerHandle(team));
    };
    if(at==6*TPS) {
        if(!IsPerson(me)) HopOut(me);
        SetMaxScrap(team,1000);SetScrap(team,200);
        for(const char* name:{"ivserv_vsr","ivserv"}) if(!truck && DoesODFExist(name)) truck=BuildObject(name,team,ahead(14.0f,0.0f));
        // T-1083 run 1: a crewed tank drove to the truck on its own repair trip and spent a pocket charge,
        // and the tower stood 21-25 m off (supplyRange 20); now both stand within 9 m and the tank is empty.
        for(const char* name:{"ibgtow_vsr","ibgtow"}) if(!tower && DoesODFExist(name)) tower=BuildObject(name,team,ahead(14.0f,-9.0f));
        for(const char* name:{"ivtank_vsr","ivtank"}) if(!tank && DoesODFExist(name)) tank=BuildObject(name,team,ahead(20.0f,6.0f));
        if(tower) SetCurHealth(tower,GetMaxHealth(tower)*2/5);
        // Run 3 (VRV servicing): the tank fills within the window, then the truck turns to the tower.
        if(tank) {SetCurHealth(tank,GetMaxHealth(tank)*4/5);SetCurAmmo(tank,GetMaxAmmo(tank)>400?GetMaxAmmo(tank)-400:0);}
        char cfg[64]="";if(truck)GetObjInfo(truck,Get_CFG,cfg);
        char range[32]="",rate[32]="";
        GetODFStringInherited(cfg,"ServiceTruck","supplyRange",range,sizeof(range));GetODFStringInherited(cfg,"ServiceTruck","supplyRate",rate,sizeof(rate));
        VrvLog("TEST driveduty: truck %d (%s supplyRange %s supplyRate %s) tower %d tank %d",truck,cfg,range[0]?range:"-",rate[0]?rate:"-",tower,tank);
    }
    if(!truck) return;
    if(at==7*TPS) {HopOut(truck);if(tank)HopOut(tank);VrvLog("TEST driveduty: truck and tank crews step out");}
    // Run 3: a crew got back into the truck before 8 s (board 0, the AI truck serviced the tower);
    // the crews that stepped out are taken away.
    if(at==7*TPS+TPS/2) {
        size_t n=0;GetAllGameObjectHandles(n,nullptr);std::vector<Handle> all(n?n:1);int gone=0;
        if(n && GetAllGameObjectHandles(n,all.data()))
            for(size_t i=0;i<n;++i) if(all[i] && all[i]!=me && IsPerson(all[i]) && GetTeamNum(all[i])==team && vrv::drivable::FlatDistance(all[i],truck)<60.0f) {RemoveObject(all[i]);++gone;}
        VrvLog("TEST driveduty: %d crew taken away, truck pilot %d tank pilot %d",gone,HasPilot(truck)?1:0,tank&&HasPilot(tank)?1:0);
    }
    if(at==8*TPS) seat(truck,"truck");
    if(at>8*TPS && at<=33*TPS && at%TPS==0) {
        VrvLog("TEST driveduty: truck t %d: patient %d user %d tower %ld/%ld (%.1f m) tank %ld/%ld ammo %ld/%ld (%.1f m) tank cmd %d",at/TPS,vrv::drivable::DrivenPatient(team),GetPlayerHandle(team)==truck?1:0,
            tower&&IsAround(tower)?GetCurHealth(tower):-1L,tower&&IsAround(tower)?GetMaxHealth(tower):-1L,tower?vrv::drivable::FlatDistance(truck,tower):-1.0f,
            tank&&IsAround(tank)?GetCurHealth(tank):-1L,tank&&IsAround(tank)?GetMaxHealth(tank):-1L,tank&&IsAround(tank)?GetCurAmmo(tank):-1L,
            tank&&IsAround(tank)?GetMaxAmmo(tank):-1L,tank?vrv::drivable::FlatDistance(truck,tank):-1.0f,tank&&IsAround(tank)?(int)GetCurrentCommand(tank):-1);
    }
    if(at>=29*TPS && at<32*TPS && GetPlayerHandle(team)==truck) press(truck,true,false);
    if(at==33*TPS && GetPlayerHandle(team)==truck) {HopOut(truck);VrvLog("TEST driveduty: player leaves the truck");}
    if(at==34*TPS) {
        for(const char* name:{"ivapc_vsr","ivapc"}) if(!apc && DoesODFExist(name)) apc=BuildObject(name,team,ahead(16.0f,0.0f));
        char cfg[64]="",kind[32]="",count[16]="";if(apc)GetObjInfo(apc,Get_CFG,cfg);
        GetODFStringInherited(cfg,"APCClass","soldierType",kind,sizeof(kind));GetODFStringInherited(cfg,"APCClass","soldierCount",count,sizeof(count));
        VrvLog("TEST driveduty: apc %d (%s soldierType %s soldierCount %s) ammo %ld/%ld",apc,cfg,kind[0]?kind:"-",count[0]?count:"-",apc?GetCurAmmo(apc):-1L,apc?GetMaxAmmo(apc):-1L);
    }
    if(!apc) {if(at>=40*TPS){/* no APC: end */}else return;}
    if(apc && at==35*TPS) {HopOut(apc);VrvLog("TEST driveduty: apc crew steps out");}
    if(apc && at==36*TPS) seat(apc,"apc");
    if(apc && at>=38*TPS && at<41*TPS && GetPlayerHandle(team)==apc) press(apc,true,false);
    if(apc && at>=46*TPS && at<48*TPS && GetPlayerHandle(team)==apc) press(apc,false,true);
    if(apc && at>36*TPS && at<=56*TPS && at%TPS==0) {
        size_t n=0;GetAllGameObjectHandles(n,nullptr);std::vector<Handle> all(n?n:1);
        int soldiers=0,pilots=0;
        if(n && GetAllGameObjectHandles(n,all.data()))
            for(size_t i=0;i<n;++i) {
                const Handle h=all[i];
                if(!h || h==GetPlayerHandle(team) || !IsPerson(h) || GetTeamNum(h)!=team || vrv::drivable::FlatDistance(h,apc)>200.0f) continue;
                char c[64]="";GetObjInfo(h,Get_CFG,c);
                if(strstr(c,"sold")) ++soldiers; else ++pilots;
            }
        VrvLog("TEST driveduty: apc t %d: user %d ammo %ld/%ld soldiers %d pilots %d deployed %d deploying %d agl %.1f",at/TPS,GetPlayerHandle(team)==apc?1:0,
            GetCurAmmo(apc),GetMaxAmmo(apc),soldiers,pilots,IsDeployed(apc)?1:0,IsDeploying(apc)?1:0,vrv::drivable::HeightOf(apc));
    }
    if(at==57*TPS) {
        char dir[260]="";size_t size=0;FILE* file=nullptr;
        if(getenv_s(&size,dir,sizeof(dir),"VRV_SIGNAL_DIR")==0 && dir[0] && strcat_s(dir,"\\done.txt")==0 && fopen_s(&file,dir,"w")==0 && file)fclose(file);
        VrvLog("TEST driveduty: done");
    }
}

// T-1083: fire in the seat of an APC and of a bomber (owner: the pilots did
// not get back in, the deploys spat out more of them; the bomber drops its
// bomb on a click; the APC's soldiers go out and come back on a click).
//  6 s an APC 16 m ahead; 7 s its crew steps out (taken away at 7.5 s);
//  8 s the player sits in it. 10 s fire: the squad goes out (VRV). 12 s the
//  soldiers are sent 45 m off. 20 s fire: called back, they walk in.
//  32 s deploy (lift off), 37 s deploy (land): the engine's releases stay
//  aboard (no soldier from Deploy). 44 s fire: out; 48 s fire: called back
//  from 13 m, aboard by 54 s. 54 s the player steps
//  out; 55 s a Bomb Bay and a bomber; 56 s its crew out, 57 s the player
//  in (it hovers); 70 s fire: the bomb; 74 s fire: not loaded;
//  76 s the bomber is put 20 m from the bay, 78 s deploy (land); to 98 s the
//  load comes back. A press is 3 turns, as a short click can be. Every
//  second: soldiers around the APC by kind, the squad, the bomber's height
//  and ammunition, the bomb.
static inline void VrvTestSeatFire(int Turn,int TPS)
{
    static int first=-1;static Handle apc=0,bomber=0,bay=0,bomb=0;static int bombSeen=0;
    if(first<0)first=Turn;
    const int at=Turn-first,team=GetLocalPlayerTeamNumber();
    const Handle me=GetPlayerHandle(team);if(!me)return;
    const auto ahead=[&](float d,float side) {
        Matrix pose;GetPosition(me,pose);
        const float x=pose.posit.x+pose.front.x*d+pose.front.z*side,z=pose.posit.z+pose.front.z*d-pose.front.x*side;
        return Vector(x,TerrainFindFloor(x,z)+1.0f,z);
    };
    // The press is sampled at once: the engine's own input refills the
    // player's controls before the next turn's sample.
    const auto press=[](Handle c,bool fire,bool deploy) {
        using Sdk=std::remove_cv_t<std::remove_reference_t<typename VrvSecondArg<decltype(&SetControls)>::type>>;
        Sdk v{};v.fire=fire?1:0;v.deploy=deploy?1:0;SetControls(c,v,(fire?CTRL_FIRE:0)|(deploy?CTRL_DEPLOY:0));
        vrv::drivable::SampleTriggers();
    };
    const auto crewAway=[&](Handle craft) {
        size_t n=0;GetAllGameObjectHandles(n,nullptr);std::vector<Handle> all(n?n:1);int gone=0;
        if(n && GetAllGameObjectHandles(n,all.data()))
            for(size_t i=0;i<n;++i) if(all[i] && all[i]!=me && IsPerson(all[i]) && GetTeamNum(all[i])==team && vrv::drivable::FlatDistance(all[i],craft)<60.0f) {RemoveObject(all[i]);++gone;}
        VrvLog("TEST seatfire: %d crew taken away, pilot aboard %d",gone,HasPilot(craft)?1:0);
    };
    const auto seat=[&](Handle craft,const char* what) {
        if(IsPerson(me)) {Matrix m;GetPosition(craft,m);m.posit.x+=m.right.x*7.0f;m.posit.z+=m.right.z*7.0f;m.posit.y=TerrainFindFloor(m.posit.x,m.posit.z)+1.0f;SetPosition(me,m);}
        const bool ok=vrv::drivable::Board(team,craft);
        VrvLog("TEST seatfire: board %s %d: %d, player %d",what,craft,ok?1:0,GetPlayerHandle(team));
    };
    if(at==6*TPS) {
        if(!IsPerson(me)) HopOut(me);
        SetMaxScrap(team,1000);SetScrap(team,500);
        for(const char* name:{"ivapc_vsr","ivapc"}) if(!apc && DoesODFExist(name)) apc=BuildObject(name,team,ahead(16.0f,0.0f));
        char cfg[64]="",kind[32]="",count[16]="";if(apc)GetObjInfo(apc,Get_CFG,cfg);
        GetODFStringInherited(cfg,"APCClass","soldierType",kind,sizeof(kind));GetODFStringInherited(cfg,"APCClass","soldierCount",count,sizeof(count));
        VrvLog("TEST seatfire: apc %d (%s soldierType %s soldierCount %s)",apc,cfg,kind[0]?kind:"-",count[0]?count:"-");
    }
    if(!apc) {if(at==7*TPS)VrvLog("TEST seatfire: no APC");}
    if(apc && at==7*TPS) HopOut(apc);
    if(apc && at==7*TPS+TPS/2) crewAway(apc);
    if(apc && at==8*TPS) seat(apc,"apc");
    const bool inApc=apc && GetPlayerHandle(team)==apc;
    if(inApc && at>=10*TPS && at<10*TPS+3) press(apc,true,false);
    if(apc && at==12*TPS) {
        const vrv::drivable::Squad* s=vrv::drivable::SquadOf(apc);
        const Vector off=ahead(45.0f,0.0f);
        for(int k=0;s && k<s->out;++k) Goto(s->soldier[k],off,1);
        VrvLog("TEST seatfire: %d soldiers sent 45 m off",s?s->out:-1);
    }
    if(inApc && at>=20*TPS && at<20*TPS+3) press(apc,true,false);
    if(inApc && ((at>=32*TPS && at<32*TPS+3) || (at>=37*TPS && at<37*TPS+3))) press(apc,false,true);
    if(inApc && ((at>=44*TPS && at<44*TPS+3) || (at>=48*TPS && at<48*TPS+3))) press(apc,true,false);
    // The squad out in the field goes through the save tail and back (HNU7, as
    // a save or a late joiner reads it); the recall at 48 s must still work. A
    // landing, a held trigger and a newborn soldier go along, taken out again.
    if(apc && at==46*TPS) {
        std::vector<int> a,b;size_t cur=0;
        const auto wasTrigger=vrv::drivable::Triggers()[team];const auto wasBorn=vrv::drivable::Newborns();const auto wasLanding=vrv::drivable::Landings();
        vrv::drivable::Landings().push_back({apc,Turn+30*TPS,Turn+5,12.5f,1});
        vrv::drivable::Newborns().push_back(apc);
        auto& held=vrv::drivable::Triggers()[team];held.craft=apc;held.held=1;held.pressed=1;held.last=46.25;held.deployAt=44.5;
        const auto wasPack=vrv::drivable::PackUps()[team];vrv::drivable::PackUps()[team]={apc,Turn+3*TPS};
        const bool saved=vrv::drivable::TransferState(false,[&a](int* p,int n){a.insert(a.end(),p,p+n);return true;});
        const bool loaded=vrv::drivable::TransferState(true,[&a,&cur](int* p,int n){if(n<0||cur+(size_t)n>a.size())return false;for(int k=0;k<n;++k)p[k]=a[cur+k];cur+=(size_t)n;return true;});
        const bool resaved=vrv::drivable::TransferState(false,[&b](int* p,int n){b.insert(b.end(),p,p+n);return true;});
        const vrv::drivable::Squad* s=vrv::drivable::SquadOf(apc);
        const auto& back=vrv::drivable::Triggers()[team];const auto& down=vrv::drivable::Landings();
        const auto& pack=vrv::drivable::PackUps()[team];
        const bool seats=pack.rig==apc && pack.until==Turn+3*TPS && down.size()==wasLanding.size()+1 && down.back().craft==apc && down.back().until==Turn+30*TPS && down.back().check==Turn+5 && down.back().was==12.5f && down.back().step==1 &&
            vrv::drivable::Newborns().size()==wasBorn.size()+1 && vrv::drivable::Newborns().back()==apc &&
            back.craft==apc && back.held==1 && back.pressed==1 && back.last==46.25 && back.deployAt==44.5;
        VrvLog("TEST seatfire: state round trip saved %d loaded %d (%u of %u ints) resaved %d same %d seats %d squad aboard %d out %d",
            saved?1:0,loaded?1:0,(unsigned)cur,(unsigned)a.size(),resaved?1:0,(a==b)?1:0,seats?1:0,s?s->aboard:-1,s?s->out:-1);
        vrv::drivable::Triggers()[team]=wasTrigger;vrv::drivable::Newborns()=wasBorn;vrv::drivable::Landings()=wasLanding;vrv::drivable::PackUps()[team]=wasPack;
    }
    if(apc && at>8*TPS && at<=54*TPS && at%TPS==0) {
        size_t n=0;GetAllGameObjectHandles(n,nullptr);std::vector<Handle> all(n?n:1);
        int soldiers=0,pilots=0;float nearest=-1.0f;
        if(n && GetAllGameObjectHandles(n,all.data()))
            for(size_t i=0;i<n;++i) {
                const Handle h=all[i];
                if(!h || h==GetPlayerHandle(team) || !IsPerson(h) || GetTeamNum(h)!=team || vrv::drivable::FlatDistance(h,apc)>200.0f) continue;
                char c[64]="";GetObjInfo(h,Get_CFG,c);
                if(strstr(c,"sold")) {++soldiers;const float d=vrv::drivable::FlatDistance(h,apc);if(nearest<0.0f||d<nearest)nearest=d;} else ++pilots;
            }
        const vrv::drivable::Squad* s=vrv::drivable::SquadOf(apc);
        VrvLog("TEST seatfire: apc t %d: user %d soldiers %d (nearest %.1f m) pilots %d squad aboard %d out %d recall %d deployed %d deploying %d agl %.1f fire %d ammo %ld/%ld",
            at/TPS,inApc?1:0,soldiers,nearest,pilots,s?s->aboard:-1,s?s->out:-1,s?s->recall:-1,IsDeployed(apc)?1:0,IsDeploying(apc)?1:0,
            vrv::drivable::HeightOf(apc),inApc?(int)GetControls(apc).fire:-1,GetCurAmmo(apc),GetMaxAmmo(apc));
    }
    if(apc && at==54*TPS && GetPlayerHandle(team)==apc) {HopOut(apc);VrvLog("TEST seatfire: player leaves the APC");}
    if(at==55*TPS) {
        for(const char* name:{"ibbomb_vsr","ibbomb"}) if(!bay && DoesODFExist(name)) bay=BuildObject(name,team,ahead(24.0f,-60.0f));
        for(const char* name:{"ivbomb_vsr","ivbomb"}) if(!bomber && DoesODFExist(name)) bomber=BuildObject(name,team,ahead(24.0f,0.0f));
        char cfg[64]="",bombName[48]="",reload[16]="";if(bomber)GetObjInfo(bomber,Get_CFG,cfg);
        GetODFStringInherited(cfg,"BomberClass","bombName",bombName,sizeof(bombName));GetODFStringInherited(cfg,"BomberClass","reloadTime",reload,sizeof(reload));
        VrvLog("TEST seatfire: bomber %d (%s bombName %s reloadTime %s) bay %d slot %d ammo %ld/%ld",bomber,cfg,bombName[0]?bombName:"-",reload[0]?reload:"-",
            bay,GetObjectByTeamSlot(team,DLL_TEAM_SLOT_BOMBERBAY),bomber?GetCurAmmo(bomber):-1L,bomber?GetMaxAmmo(bomber):-1L);
    }
    if(bomber && at==56*TPS) HopOut(bomber);
    if(bomber && at==56*TPS+TPS/2) crewAway(bomber);
    if(bomber && at==57*TPS) seat(bomber,"bomber");
    const bool inBomber=bomber && GetPlayerHandle(team)==bomber;
    // The empty bomber hovers at its flight altitude (probe seatfire-2), so
    // Deploy is needed only to land it.
    if(inBomber && ((at>=70*TPS && at<70*TPS+3) || (at>=74*TPS && at<74*TPS+3))) press(bomber,true,false);
    if(inBomber && bay && at==76*TPS) {
        Matrix m;GetPosition(bomber,m);const Vector b=GetPosition(bay);const float agl=(std::max)(30.0f,vrv::drivable::HeightOf(bomber));
        m.posit.x=b.x+20.0f;m.posit.z=b.z;m.posit.y=TerrainFindFloor(m.posit.x,m.posit.z)+agl;SetPosition(bomber,m);
        VrvLog("TEST seatfire: bomber put by the bay (%.1f m), agl %.1f",vrv::drivable::FlatDistance(bomber,bay),vrv::drivable::HeightOf(bomber));
    }
    if(inBomber && at>=78*TPS && at<78*TPS+3) press(bomber,false,true);
    // Reloaded, it lifts off beside its bay and bombs again.
    if(inBomber && at>=99*TPS && at<99*TPS+3) press(bomber,false,true);
    if(inBomber && at>=108*TPS && at<108*TPS+3) press(bomber,true,false);
    if(!bomb && bomber && at>70*TPS) {
        size_t n=0;GetAllGameObjectHandles(n,nullptr);std::vector<Handle> all(n?n:1);
        if(n && GetAllGameObjectHandles(n,all.data()))
            for(size_t i=0;i<n;++i) {char c[64]="";if(all[i] && GetObjInfo(all[i],Get_CFG,c) && strstr(c,"wrck") && !strstr(c,"vrv_wreck")) {bomb=all[i];VrvLog("TEST seatfire: bomb %d (%s) agl %.1f",bomb,c,vrv::drivable::HeightOf(bomb));break;}}
    }
    if(bomb && !IsAround(bomb) && !bombSeen) {bombSeen=1;VrvLog("TEST seatfire: bomb %d gone at %d s",bomb,at/TPS);}
    if(bomb && IsAround(bomb) && at%(TPS/2>0?TPS/2:1)==0) VrvLog("TEST seatfire: bomb %d agl %.1f",bomb,vrv::drivable::HeightOf(bomb));
    if(bomber && at>57*TPS && at<=111*TPS && at%TPS==0)
        VrvLog("TEST seatfire: bomber t %d: user %d agl %.1f ammo %ld/%ld deployed %d deploying %d bay %.1f m fire %d",at/TPS,inBomber?1:0,
            vrv::drivable::HeightOf(bomber),GetCurAmmo(bomber),GetMaxAmmo(bomber),IsDeployed(bomber)?1:0,IsDeploying(bomber)?1:0,
            bay?vrv::drivable::FlatDistance(bomber,bay):-1.0f,inBomber?(int)GetControls(bomber).fire:-1);
    if(at==112*TPS) {
        char dir[260]="";size_t size=0;FILE* file=nullptr;
        if(getenv_s(&size,dir,sizeof(dir),"VRV_SIGNAL_DIR")==0 && dir[0] && strcat_s(dir,"\\done.txt")==0 && fopen_s(&file,dir,"w")==0 && file)fclose(file);
        VrvLog("TEST seatfire: done");
    }
}

// T-1083: the Bomb Bay dies under a bomber the player drives (the engine
// destroys a bomber that has no bay: FACTS T-1082). 6 s a Bomb Bay and a
// bomber; 7 s its crew out, 8 s the player in (it hovers); 11 s the bay is
// brought to 20 % (VRV warns the pilot once); 14 s it is destroyed. Every
// half second to 30 s: the bomber, the player's craft, its kind and health,
// the bay slot.
static inline void VrvTestBayDeath(int Turn,int TPS)
{
    static int first=-1;static Handle bomber=0,bay=0,pilot=0;
    if(first<0)first=Turn;
    const int at=Turn-first,team=GetLocalPlayerTeamNumber();
    const Handle me=GetPlayerHandle(team);
    const auto ahead=[&](float d,float side) {
        Matrix pose;GetPosition(me,pose);
        const float x=pose.posit.x+pose.front.x*d+pose.front.z*side,z=pose.posit.z+pose.front.z*d-pose.front.x*side;
        return Vector(x,TerrainFindFloor(x,z)+1.0f,z);
    };
    if(at==6*TPS && me) {
        if(!IsPerson(me)) HopOut(me);
        for(const char* name:{"ibbomb_vsr","ibbomb"}) if(!bay && DoesODFExist(name)) bay=BuildObject(name,team,ahead(24.0f,-26.0f));
        for(const char* name:{"ivbomb_vsr","ivbomb"}) if(!bomber && DoesODFExist(name)) bomber=BuildObject(name,team,ahead(24.0f,0.0f));
        VrvLog("TEST baydeath: bomber %d bay %d slot %d",bomber,bay,GetObjectByTeamSlot(team,DLL_TEAM_SLOT_BOMBERBAY));
    }
    if(!bomber) return;
    if(at==7*TPS) HopOut(bomber);
    if(at==7*TPS+TPS/2) {
        size_t n=0;GetAllGameObjectHandles(n,nullptr);std::vector<Handle> all(n?n:1);int gone=0;
        if(n && GetAllGameObjectHandles(n,all.data()))
            for(size_t i=0;i<n;++i) if(all[i] && all[i]!=me && IsPerson(all[i]) && GetTeamNum(all[i])==team && vrv::drivable::FlatDistance(all[i],bomber)<60.0f) {RemoveObject(all[i]);++gone;}
        VrvLog("TEST baydeath: %d crew taken away",gone);
    }
    if(at==8*TPS && me) {
        pilot=me;
        if(IsPerson(me)) {Matrix m;GetPosition(bomber,m);m.posit.x+=m.right.x*7.0f;m.posit.z+=m.right.z*7.0f;m.posit.y=TerrainFindFloor(m.posit.x,m.posit.z)+1.0f;SetPosition(me,m);}
        const bool ok=vrv::drivable::Board(team,bomber);
        VrvLog("TEST baydeath: board bomber %d: %d, player %d",bomber,ok?1:0,GetPlayerHandle(team));
    }
    if(at==11*TPS && bay && IsAround(bay)) {
        SetCurHealth(bay,GetMaxHealth(bay)/5);
        VrvLog("TEST baydeath: bay %d at %ld/%ld",bay,GetCurHealth(bay),GetMaxHealth(bay));
    }
    if(at==14*TPS && bay && IsAround(bay)) {
        VrvLog("TEST baydeath: bay %d destroyed (health %ld)",bay,GetCurHealth(bay));
        Damage(bay,10*GetMaxHealth(bay)+1);
    }
    if(at>8*TPS && at<=30*TPS && at%(TPS/2>0?TPS/2:1)==0) {
        char cfg[64]="";if(me)GetObjInfo(me,Get_CFG,cfg);
        VrvLog("TEST baydeath: t %.1f: bomber %d around %d health %ld agl %.1f player %d (%s person %d health %ld) bay around %d slot %d",
            (float)at/(float)TPS,bomber,IsAround(bomber)?1:0,IsAround(bomber)?GetCurHealth(bomber):-1L,IsAround(bomber)?vrv::drivable::HeightOf(bomber):-1.0f,
            me,cfg[0]?cfg:"-",me&&IsPerson(me)?1:0,me?GetCurHealth(me):-1L,bay&&IsAround(bay)?1:0,GetObjectByTeamSlot(team,DLL_TEAM_SLOT_BOMBERBAY));
    }
    if(at==31*TPS) {
        char dir[260]="";size_t size=0;FILE* file=nullptr;
        if(getenv_s(&size,dir,sizeof(dir),"VRV_SIGNAL_DIR")==0 && dir[0] && strcat_s(dir,"\\done.txt")==0 && fopen_s(&file,dir,"w")==0 && file)fclose(file);
        VrvLog("TEST baydeath: done");
    }
}

// T-1105: the explored map radar in a real .sav. fogsave: from 3 s the
// player's craft hops to four points 400 m around where it stood at 2 s (one
// every 2 s), so the map radar fog clears new ground; the fog's seen count
// every second; at 12 s game.quicksave, 6 s more and done. fogload (started on
// that file): the seen count every second to 30 s (the first map picture
// came 9 s in on fogsave), then done; GamePrefsHost
// logs the explored map coming back from the save.
static inline void VrvTestFogSave(int Turn,int TPS,bool loading)
{
    static int first=-1;static Vector home;
    if(first<0)first=Turn;
    const int at=Turn-first,team=GetLocalPlayerTeamNumber();
    const Handle me=GetPlayerHandle(team);if(!me)return;
    const char* what=loading?"fogload":"fogsave";
    if(at%TPS==0 && at<=(loading?30:18)*TPS)
        VrvLog("TEST %s: t %d: fog seen %u px, %u repaints, installed %d, map shown %d",what,at/TPS,
            vrv::mapfog::fog.Seen(),vrv::mapfog::fog.Repaints(),vrv::mapfog::fog.Installed()?1:0,vrv::mapfog::fog.MapShown());
    if(!loading) {
        static const float ring[4][2]={{400.0f,0.0f},{0.0f,400.0f},{-400.0f,0.0f},{0.0f,-400.0f}};
        if(at==2*TPS) home=GetPosition(me);
        for(int k=0;k<4;++k) if(at==(3+2*k)*TPS) {
            Matrix m;GetPosition(me,m);
            m.posit.x=home.x+ring[k][0];m.posit.z=home.z+ring[k][1];m.posit.y=TerrainFindFloor(m.posit.x,m.posit.z)+2.0f;
            SetPosition(me,m);VrvLog("TEST fogsave: hop %d to %.0f %.0f",k+1,m.posit.x,m.posit.z);
        }
        if(at==12*TPS) {VrvLog("TEST fogsave: game.quicksave sent, fog seen %u px",vrv::mapfog::fog.Seen());IFace_ConsoleCmd("game.quicksave");}
    }
    if(at==(loading?31:18)*TPS) {
        char dir[260]="";size_t size=0;FILE* file=nullptr;
        if(getenv_s(&size,dir,sizeof(dir),"VRV_SIGNAL_DIR")==0 && dir[0] && strcat_s(dir,"\\done.txt")==0 && fopen_s(&file,dir,"w")==0 && file)fclose(file);
        VrvLog("TEST %s: done",what);
    }
}

// T-1083: a real .sav with an APC squad in the field. squadsave: 6 s an APC
// 16 m ahead, 7 s its crew out, 8 s the player in; 2 s after the player sits
// in it fire (the squad out), 4 s later game.quicksave, 6 s more and done. The
// machine's own keyboard and mouse are kept out of the craft every turn (the
// hidden game hears them: run 1 saved before a stray click let the squad out). squadload (started on that file): 3 s the
// player's craft and its squad as loaded, 5 s fire (called back), every
// second to 15 s the squad and the soldiers' distances.
static inline void VrvTestSquadSave(int Turn,int TPS,bool loading)
{
    static int first=-1,sat=-1,ended=-1;static Handle apc=0;
    if(first<0)first=Turn;
    const int at=Turn-first,team=GetLocalPlayerTeamNumber();
    const Handle me=GetPlayerHandle(team);if(!me)return;
    if(apc && me==apc) {
        using Sdk=std::remove_cv_t<std::remove_reference_t<typename VrvSecondArg<decltype(&SetControls)>::type>>;
        Sdk quiet{};SetControls(apc,quiet,static_cast<unsigned long>(-1));
        // This runs after UnitOrders: a trigger held since last turn never counts as a click.
        vrv::drivable::Triggers()[team].held=1;
        if(sat<0)sat=at;
    }
    const auto press=[team](Handle c) {
        using Sdk=std::remove_cv_t<std::remove_reference_t<typename VrvSecondArg<decltype(&SetControls)>::type>>;
        Sdk v{};v.fire=1;SetControls(c,v,CTRL_FIRE);
        vrv::drivable::Triggers()[team].held=0;
        vrv::drivable::SampleTriggers();
    };
    const auto report=[&](const char* what) {
        const vrv::drivable::Squad* s=apc?vrv::drivable::SquadOf(apc):nullptr;
        char line[512]="";int used=sprintf_s(line,"TEST %s: t %d: player %d apc %d user %d squad aboard %d out %d recall %d soldiers",
            what,at/TPS,me,apc,apc&&me==apc?1:0,s?s->aboard:-1,s?s->out:-1,s?s->recall:-1);
        for(int k=0;s && k<s->out && k<8 && used>0 && used<(int)sizeof(line)-40;++k) {
            const Handle h=s->soldier[k];
            used+=sprintf_s(line+used,sizeof(line)-used," %d:%s%.1f",h,IsAround(h)?"":"gone/",IsAround(h)?vrv::drivable::FlatDistance(h,apc):-1.0f);
        }
        VrvLog("%s",line);
    };
    if(!loading) {
        const auto ahead=[&](float d) {
            Matrix pose;GetPosition(me,pose);
            const float x=pose.posit.x+pose.front.x*d,z=pose.posit.z+pose.front.z*d;
            return Vector(x,TerrainFindFloor(x,z)+1.0f,z);
        };
        if(at==6*TPS) {
            if(!IsPerson(me)) HopOut(me);
            for(const char* name:{"ivapc_vsr","ivapc"}) if(!apc && DoesODFExist(name)) apc=BuildObject(name,team,ahead(16.0f));
            VrvLog("TEST squadsave: apc %d",apc);
        }
        if(!apc) return;
        if(at==7*TPS) HopOut(apc);
        if(at==7*TPS+TPS/2) {
            size_t n=0;GetAllGameObjectHandles(n,nullptr);std::vector<Handle> all(n?n:1);int gone=0;
            if(n && GetAllGameObjectHandles(n,all.data()))
                for(size_t i=0;i<n;++i) if(all[i] && all[i]!=me && IsPerson(all[i]) && GetTeamNum(all[i])==team && vrv::drivable::FlatDistance(all[i],apc)<60.0f) {RemoveObject(all[i]);++gone;}
            VrvLog("TEST squadsave: %d crew taken away",gone);
        }
        if(at==8*TPS && GetPlayerHandle(team)!=apc) {
            if(IsPerson(me)) {Matrix m;GetPosition(apc,m);m.posit.x+=m.right.x*7.0f;m.posit.z+=m.right.z*7.0f;m.posit.y=TerrainFindFloor(m.posit.x,m.posit.z)+1.0f;SetPosition(me,m);}
            VrvLog("TEST squadsave: board apc %d: %d",apc,vrv::drivable::Board(team,apc)?1:0);
        }
        if(me==apc && sat>=0 && at==sat+2*TPS) press(apc);
        if(at>8*TPS && at%TPS==0) report("squadsave");
        if(sat>=0 && at==sat+6*TPS) {report("squadsave before the save");IFace_ConsoleCmd("game.quicksave");VrvLog("TEST squadsave: game.quicksave sent");ended=at+6*TPS;}
        if(at==60*TPS && ended<0) {VrvLog("TEST squadsave: the player never sat in the APC");ended=at;}
    } else {
        if(at==3*TPS) {
            apc=vrv::drivable::KindOf(me)==vrv::drivable::APC?me:0;
            char cfg[64]="";GetObjInfo(me,Get_CFG,cfg);
            VrvLog("TEST squadload: loaded, player %d (%s) apc %d",me,cfg,apc);
        }
        if(apc && me==apc && at==5*TPS) press(apc);
        if(at>=3*TPS && at<=15*TPS && at%TPS==0) report("squadload");
    }
    if(at==(loading?16*TPS:ended)) {
        char dir[260]="";size_t size=0;FILE* file=nullptr;
        if(getenv_s(&size,dir,sizeof(dir),"VRV_SIGNAL_DIR")==0 && dir[0] && strcat_s(dir,"\\done.txt")==0 && fopen_s(&file,dir,"w")==0 && file)fclose(file);
        VrvLog("TEST %s: done",loading?"squadload":"squadsave");
    }
}

// T-1081: the Archer from the seat. 6 s an Archer 30 m ahead and an empty enemy
// tank 130 m ahead, 7 s the Archer's crew out, 8 s the player in (it
// is deploying by then: VSR gives it 12 s; run 1 pressed Deploy too early and
// lifted it off); 2 s after it stands deployed 12 s of fire, 16 s after it
// Deploy (lift off), 5 s later 3 s of throttle forward (the owner: forward
// drove it back). Every second: height, deploy state, speed along the hull and
// along the view, the view's up and front against the hull's, ammunition, the
// target's health. "done" 12 s after the lift off, or at 70 s.
static inline void VrvTestArcherDuty(int Turn,int TPS)
{
    static int first=-1,stood=0,lifted=0;static Handle archer=0,target=0;
    if(first<0)first=Turn;
    const int at=Turn-first,team=GetLocalPlayerTeamNumber();
    const Handle me=GetPlayerHandle(team);
    const auto control=[](Handle c,float throttle,bool fire,bool deploy,float pitch=0.0f) {
        using Sdk=std::remove_cv_t<std::remove_reference_t<typename VrvSecondArg<decltype(&SetControls)>::type>>;
        Sdk v{};v.braccel=throttle;v.fire=fire?1:0;v.deploy=deploy?1:0;v.pitch=pitch;
        SetControls(c,v,static_cast<unsigned long>(-1));
    };
    if(at==6*TPS && me) {
        if(!IsPerson(me)) HopOut(me);
        Matrix pose;GetPosition(me,pose);
        const auto ahead=[&](float d) {
            const float x=pose.posit.x+pose.front.x*d,z=pose.posit.z+pose.front.z*d;
            return Vector(x,TerrainFindFloor(x,z)+1.0f,z);
        };
        for(const char* name:{"fvartl_vsr","fvartl"}) if(!archer && DoesODFExist(name)) archer=BuildObject(name,team,ahead(30.0f));
        for(const char* name:{"ivtank_vsr","ivtank"}) if(!target && DoesODFExist(name)) target=BuildObject(name,team==6?7:6,ahead(130.0f));
        if(target) RemovePilotAI(target);
        VrvLog("TEST archerduty: archer %d target %d",archer,target);
    }
    if(!archer) return;
    if(at==7*TPS) HopOut(archer);
    if(at==7*TPS+TPS/2) {
        size_t n=0;GetAllGameObjectHandles(n,nullptr);std::vector<Handle> all(n?n:1);int gone=0;
        if(n && GetAllGameObjectHandles(n,all.data()))
            for(size_t i=0;i<n;++i) if(all[i] && all[i]!=me && IsPerson(all[i]) && GetTeamNum(all[i])==team && vrv::drivable::FlatDistance(all[i],archer)<60.0f) {RemoveObject(all[i]);++gone;}
        VrvLog("TEST archerduty: %d crew taken away",gone);
    }
    if(at==8*TPS && me!=archer) {
        if(me && IsPerson(me)) {Matrix m;GetPosition(archer,m);m.posit.x+=m.right.x*7.0f;m.posit.z+=m.right.z*7.0f;m.posit.y=TerrainFindFloor(m.posit.x,m.posit.z)+1.0f;SetPosition(me,m);}
        const bool ok=vrv::drivable::Board(team,archer);
        VrvLog("TEST archerduty: board %d, player %d",ok?1:0,GetPlayerHandle(team));
    }
    if(me==archer) {
        const bool down=IsDeployed(archer);
        if(down && !stood) {stood=at;VrvLog("TEST archerduty: deployed at %.1f s",(float)at/(float)TPS);}
        if(!down && !stood && at>=12*TPS && at<12*TPS+3 && !IsDeploying(archer)) control(archer,0.0f,false,true);
        else if(stood && at>=stood+2*TPS && at<stood+14*TPS) control(archer,0.0f,true,false);
        else if(stood && at>=stood+16*TPS && at<stood+16*TPS+3) {control(archer,0.0f,false,true);lifted=at;}
        else if(lifted && at>=lifted+5*TPS && at<lifted+8*TPS) control(archer,1.0f,false,false);
        else if(lifted && at>=lifted+8*TPS && at<lifted+10*TPS) control(archer,0.0f,false,false,0.5f);
        else control(archer,0.0f,false,false);
    }
    // The view while the turret folds and unfolds, ten times a second: its pitch
    // and heading against the hull, degrees.
    const bool folding=(at>=8*TPS && at<12*TPS) || (stood && at>=stood-TPS && at<stood+TPS) || (lifted && (at<lifted+5*TPS || (at>=lifted+8*TPS && at<lifted+12*TPS)));
    if(me==archer && folding && at%(TPS/10>0?TPS/10:1)==0) {
        Matrix hull;GetPosition(archer,hull);
        if(const unsigned char* camera=vrv::thirdperson::ViewCamera()) {
            float up[3],front[3];memcpy(up,camera+0x60,sizeof(up));memcpy(front,camera+0x70,sizeof(front));
            const auto dot=[](const float* a,const Vector& b) {return a[0]*b.x+a[1]*b.y+a[2]*b.z;};
            VrvLog("TEST archerview: t %.1f state %d pitch %.0f heading %.0f up.hull %.2f",(float)at/(float)TPS,
                IsDeployed(archer)?2:IsDeploying(archer)?1:0,asinf((std::max)(-1.0f,(std::min)(1.0f,dot(front,hull.up))))*57.2958f,
                atan2f(dot(front,hull.right),dot(front,hull.front))*57.2958f,dot(up,hull.up));
        }
    }
    if(at>8*TPS && at%TPS==0 && IsAround(archer)) {
        Matrix hull;GetPosition(archer,hull);
        const Vector v=GetVelocity(archer);
        const auto along=[&v](float x,float y,float z) {return v.x*x+v.y*y+v.z*z;};
        float up[3]={},front[3]={};
        const unsigned char* camera=vrv::thirdperson::ViewCamera();
        if(camera) {memcpy(up,camera+0x60,sizeof(up));memcpy(front,camera+0x70,sizeof(front));}
        VrvLog("TEST archerduty: t %d: user %d agl %.1f deploying %d deployed %d speed hull %.1f view %.1f eye up.hull %.2f front.hull %.2f up.y %.2f ammo %ld/%ld mask %ld target %ld/%ld dist %.0f",
            at/TPS,me==archer?1:0,vrv::drivable::HeightOf(archer),IsDeploying(archer)?1:0,IsDeployed(archer)?1:0,
            along(hull.front.x,hull.front.y,hull.front.z),along(front[0],front[1],front[2]),
            up[0]*hull.up.x+up[1]*hull.up.y+up[2]*hull.up.z,front[0]*hull.front.x+front[1]*hull.front.y+front[2]*hull.front.z,up[1],
            GetCurAmmo(archer),GetMaxAmmo(archer),static_cast<long>(GetWeaponMask(archer)),
            target&&IsAround(target)?GetCurHealth(target):-1L,target&&IsAround(target)?GetMaxHealth(target):-1L,
            target&&IsAround(target)?vrv::drivable::FlatDistance(target,archer):-1.0f);
    }
    if(at==(lifted?lifted+12*TPS:70*TPS)) {
        char dir[260]="";size_t size=0;FILE* file=nullptr;
        if(getenv_s(&size,dir,sizeof(dir),"VRV_SIGNAL_DIR")==0 && dir[0] && strcat_s(dir,"\\done.txt")==0 && fopen_s(&file,dir,"w")==0 && file)fclose(file);
        VrvLog("TEST archerduty: done");
    }
}

// T-1102: the owner saw AI craft fire at something lying on the ground. A
// team-5 tank and a team-4 scout meet 300 m ahead of the player; after the
// first of them dies, once a second for 25 s: the survivor's current target
// and attack target, and whether either is the dead craft's wreck
// (vrv_wreck_*), with the wreck's team. done.txt then, or at 150 s.
static inline void VrvTestWreckTarget(int Turn,int TPS)
{
    static int first=-1,diedAt=-1,onWreck=0,samples=0,finished=0;static Handle tank=0,scout=0,survivor=0,wreck=0;
    if(first<0)first=Turn;
    if(finished)return;
    const int at=Turn-first,team=GetLocalPlayerTeamNumber();
    const Handle me=GetPlayerHandle(team);if(!me)return;
    const auto finish=[&]() {
        char dir[260]="";size_t size=0;FILE* file=nullptr;
        if(getenv_s(&size,dir,sizeof(dir),"VRV_SIGNAL_DIR")==0 && dir[0] && strcat_s(dir,"\\done.txt")==0 && fopen_s(&file,dir,"w")==0 && file)fclose(file);
        finished=1;VrvLog("TEST wrecktarget: done");
    };
    if(at==6*TPS) {
        Matrix pose;GetPosition(me,pose);
        const float x=pose.posit.x+pose.front.x*300.0f,z=pose.posit.z+pose.front.z*300.0f;
        for(const char* name:{"ivtank_vsr","ivtank"}) if(!tank && DoesODFExist(name)) tank=BuildObject(name,5,Vector(x,TerrainFindFloor(x,z)+1.0f,z));
        for(const char* name:{"ivscout_vsr","ivscout"}) if(!scout && DoesODFExist(name)) scout=BuildObject(name,4,Vector(x+70.0f,TerrainFindFloor(x+70.0f,z)+1.0f,z));
        VrvLog("TEST wrecktarget: tank %d scout %d, teams 5 and 4 allied %d, player team %d",tank,scout,IsTeamAllied(5,4)?1:0,team);
    }
    if(at<=6*TPS)return;
    if(!tank || !scout){finish();return;}
    if(diedAt<0) {
        const bool tankGone=!IsAround(tank) || !IsAlive2(tank),scoutGone=!IsAround(scout) || !IsAlive2(scout);
        if(tankGone || scoutGone) {
            diedAt=at;survivor=tankGone?scout:tank;
            VrvLog("TEST wrecktarget: t %d: the %s died",at/TPS,tankGone?"tank":"scout");
        } else if(at>=150*TPS) {VrvLog("TEST wrecktarget: nobody died");finish();}
        return;
    }
    if((at-diedAt)%TPS!=0)return;
    if(!wreck || !IsAround(wreck)) {
        wreck=0;size_t n=0;GetAllGameObjectHandles(n,nullptr);std::vector<Handle> all(n?n:1);
        if(n && GetAllGameObjectHandles(n,all.data())) for(size_t i=0;i<n && !wreck;++i) {
            char cfg[64]="";if(all[i])GetObjInfo(all[i],Get_CFG,cfg);
            if(!_strnicmp(cfg,"vrv_wreck_",10))wreck=all[i];
        }
    }
    if(!survivor || !IsAround(survivor) || !IsAlive2(survivor)){VrvLog("TEST wrecktarget: the survivor died too");finish();return;}
    const Handle who=GetCurrentWho(survivor),target=GetTarget(survivor);
    const bool aimed=wreck && (who==wreck || target==wreck);
    ++samples;if(aimed)++onWreck;
    char cfg[64]="";if(wreck)GetObjInfo(wreck,Get_CFG,cfg);
    // What the survivor aims at: its ODF, team and class (T-1102: a target
    // appeared after the wreck was gone).
    char aimCfg[64]="-",aimClass[64]="-";const Handle aim=target?target:who;
    if(aim && IsAround(aim)){GetObjInfo(aim,Get_CFG,aimCfg);GetObjInfo(aim,Get_EntityType,aimClass);}
    VrvLog("TEST wrecktarget: t %d: wreck %d %s team %d perceived %d; survivor command %d who %d target %d (%s %s team %d alive %d)%s",
        (at-diedAt)/TPS,wreck,cfg,wreck?GetTeamNum(wreck):-1,wreck?GetPerceivedTeam(wreck):-1,(int)GetCurrentCommand(survivor),who,target,
        aimCfg,aimClass,aim && IsAround(aim)?GetTeamNum(aim):-1,aim && IsAround(aim) && IsAlive2(aim)?1:0,aimed?" ON THE WRECK":"");
    if(at-diedAt>=25*TPS) {
        VrvLog("TEST wrecktarget: result: the survivor aimed at the wreck in %d of %d seconds",onWreck,samples);
        finish();
    }
}

// T-1104: which craft aim at loose scrap (the owner saw it on VSRPhazon:
// npscr1, scrapValue 5, team 0). scraptrace runs beside the mission: every
// second each craft's GetTarget and GetCurrentWho; a CLASS_SCRAP target, or
// another team-0 object that is no craft, person or building, is logged once
// per unit/target pair with both ODFs, teams, the command and the distance.
// T-1104: every turn, a craft whose order points at a piece of scrap (the CPU
// hunters' Goto(scrap)): when it gets there and every shot it fires on the way,
// with its engine target and the nearest enemy, to see what it shoots at.
static inline void VrvTestScrapFire(int Turn,int TPS)
{
    static std::map<Handle,long> ammo;static std::set<Handle> near;static int shots=0;
    size_t n=0;GetAllGameObjectHandles(n,nullptr);if(!n) return;
    std::vector<Handle> all(n);if(!GetAllGameObjectHandles(n,all.data())) return;
    for(size_t i=0;i<n;++i) {
        Handle h=all[i];
        if(!h || !IsCraftButNotPerson(h)) continue;
        Handle who=GetCurrentWho(h);
        char cls[64]="";
        const bool hunting=(GetCurrentCommand(h)==CMD_HUNT);
        const bool toScrap=who && IsAround(who) && GetObjInfo(who,Get_GOClass,cls) && !_stricmp(cls,"CLASS_SCRAP");
        if(!toScrap && !hunting) {ammo.erase(h);continue;}
        const long now=GetCurAmmo(h);
        const float d=toScrap?GetDistance(h,who):0.0f;
        char odf[64]="",aim[64]="none";GetObjInfo(h,Get_CFG,odf);if(who && IsAround(who)) GetObjInfo(who,Get_CFG,aim);
        if(hunting && who && IsAround(who)) {
            static std::set<std::pair<Handle,Handle>> seen;
            if(seen.insert(std::make_pair(h,who)).second) {
                char wcls[64]="";GetObjInfo(who,Get_GOClass,wcls);
                VrvLog("TEST scrapfire: t %.1f: hunter %s team %d (%d) who %s %s team %d at %.0f m",Turn/(float)TPS,odf,GetTeamNum(h),(int)h,aim,wcls,GetTeamNum(who),(float)GetDistance(h,who));
            }
        }
        if(toScrap && d<30.0f && near.insert(h).second)
            VrvLog("TEST scrapfire: t %.1f: %s team %d (%d) cmd %d reached %s (%d) at %.0f m",Turn/(float)TPS,odf,GetTeamNum(h),(int)h,(int)GetCurrentCommand(h),aim,(int)who,d);
        auto it=ammo.find(h);
        if(it!=ammo.end() && now<it->second) {
            Handle t=GetTarget(h);Handle e=GetNearestEnemy(h,true,false,450.0f);
            char tcls[64]="",todf[64]="",eodf[64]="";
            if(t) {GetObjInfo(t,Get_GOClass,tcls);GetObjInfo(t,Get_CFG,todf);}
            if(e) GetObjInfo(e,Get_CFG,eodf);
            if(++shots<=200)
                VrvLog("TEST scrapfire: t %.1f: %s team %d (%d) cmd %d fires (ammo %ld -> %ld), going to %s at %.0f m; target %s %s team %d at %.0f m; nearest enemy %s at %.0f m",
                    Turn/(float)TPS,odf,GetTeamNum(h),(int)h,(int)GetCurrentCommand(h),it->second,now,aim,d,
                    t?todf:"none",tcls,t?GetTeamNum(t):-1,t?(float)GetDistance(h,t):0.0f,e?eodf:"none",e?(float)GetDistance(h,e):0.0f);
        }
        ammo[h]=now;
    }
    if(Turn%(30*TPS)==0) VrvLog("TEST scrapfire: t %d: %d shot(s) by craft going to scrap so far",Turn/TPS,shots);
}

static inline void VrvTestScrapTrace(int Turn,int TPS)
{
    // T-1104: three human-side craft on the engine's Hunt (unit command 6).
    if(Turn==15*TPS) {
        const Handle me=GetPlayerHandle();
        const int team=me?GetTeamNum(me):1;
        const char *odf=DoesODFExist("ivtank_vsr.odf")?"ivtank_vsr":"ivscout_vsr";
        VrvLog("TEST scrapfire: player %d team %d, hunters %s",(int)me,team,odf);
        if(me) for(int k=0;k<3;++k) {
            Vector p=GetPosition(me);p.x+=40.0f+15.0f*k;p.z+=40.0f;p.y=TerrainFindFloor(p.x,p.z);
            const Handle h=BuildObject(odf,team,p);
            if(h) SetCommand(h,CMD_HUNT,0);
            VrvLog("TEST scrapfire: hunter %d built as %s for team %d (cmd %d)",(int)h,odf,team,h?(int)GetCurrentCommand(h):-1);
        }
    }
    VrvTestScrapFire(Turn,TPS);
    if(Turn%TPS) return;
    static std::set<std::pair<Handle,Handle>> pairs;static int hits=0,samples=0;
    size_t n=0;GetAllGameObjectHandles(n,nullptr);if(!n) return;
    std::vector<Handle> all(n);if(!GetAllGameObjectHandles(n,all.data())) return;
    ++samples;
    for(size_t i=0;i<n;++i) {
        Handle h=all[i];
        if(!h || !IsCraftButNotPerson(h)) continue;
        for(int k=0;k<2;++k) {
            Handle t=k?GetCurrentWho(h):GetTarget(h);
            if(!t || t==h || !IsAround(t)) continue;
            char cls[64]="";GetObjInfo(t,Get_GOClass,cls);
            const bool scrap=!_stricmp(cls,"CLASS_SCRAP");
            if(!scrap && !(GetTeamNum(t)==0 && !IsCraftOrPerson(t) && !IsBuilding(t))) continue;
            if(!pairs.insert(std::make_pair(h,t)).second) continue;
            ++hits;
            char odf[64]="",aim[64]="";GetObjInfo(h,Get_CFG,odf);GetObjInfo(t,Get_CFG,aim);
            VrvLog("TEST scraptrace: t %d: %s team %d (%d) cmd %d %s -> %s %s team %d (%d) at %.0f m",Turn/TPS,odf,GetTeamNum(h),(int)h,
                (int)GetCurrentCommand(h),k?"who":"target",aim,cls,GetTeamNum(t),(int)t,(float)GetDistance(h,t));
        }
    }
    // T-1104 fix check: a computer craft (not a scavenger) that ends a Goto to
    // a point, with how far the nearest scrap is: a hunter stops beside it.
    {
        static std::map<Handle,int> going;static std::map<Handle,int> stops;
        std::vector<Vector> scrap;
        for(size_t i=0;i<n;++i) {char c[64]="";if(all[i] && GetObjInfo(all[i],Get_GOClass,c) && !_stricmp(c,"CLASS_SCRAP")) scrap.push_back(GetPosition(all[i]));}
        for(size_t i=0;i<n;++i) {
            Handle h=all[i];
            if(!h || !IsCraftButNotPerson(h) || GetTeamNum(h)<2) continue;
            char odf[64]="";GetObjInfo(h,Get_CFG,odf);
            if(strstr(odf,"scav")) continue;
            const bool toPoint=(GetCurrentCommand(h)==CMD_GO) && !GetCurrentWho(h);
            if(toPoint) {going[h]=Turn;continue;}
            if(!going.count(h)) continue;
            going.erase(h);
            if(++stops[h]>3) continue;
            const Vector p=GetPosition(h);float best=1e9f;
            for(const Vector &q:scrap) {const float dx=q.x-p.x,dz=q.z-p.z;const float d=sqrtf(dx*dx+dz*dz);if(d<best) best=d;}
            VrvLog("TEST scraptrace: t %d: %s team %d (%d) ends a point Goto (now cmd %d), nearest scrap %.0f m",Turn/TPS,odf,GetTeamNum(h),(int)h,(int)GetCurrentCommand(h),best);
        }
    }
    if(samples%30==0) VrvLog("TEST scraptrace: t %d: %d unit/neutral pairs so far",Turn/TPS,hits);
}

static inline void VrvTestScenario(int Turn, int TPS)
{
	{
		char trace[32] = "";
		size_t traceSize = 0;
		if((getenv_s(&traceSize, trace, sizeof(trace), "VRV_SCENARIO") == 0) && !strcmp(trace, "scraptrace") && TPS>0) {
			VrvTestScrapTrace(Turn,TPS);return;
		}
	}
	{
		char which[32] = "";
		size_t size = 0;
		if((getenv_s(&size, which, sizeof(which), "VRV_SCENARIO") == 0) && !strcmp(which, "baydeath") && !IsNetworkOn() && TPS>0) {
			VrvTestBayDeath(Turn,TPS);return;
		}
		if((getenv_s(&size, which, sizeof(which), "VRV_SCENARIO") == 0) && (!strcmp(which, "fogsave") || !strcmp(which, "fogload")) && !IsNetworkOn() && TPS>0) {
			VrvTestFogSave(Turn,TPS,!strcmp(which, "fogload"));return;
		}
		if((getenv_s(&size, which, sizeof(which), "VRV_SCENARIO") == 0) && (!strcmp(which, "squadsave") || !strcmp(which, "squadload")) && !IsNetworkOn() && TPS>0) {
			VrvTestSquadSave(Turn,TPS,!strcmp(which, "squadload"));return;
		}
		if((getenv_s(&size, which, sizeof(which), "VRV_SCENARIO") == 0) && !strcmp(which, "archerduty") && !IsNetworkOn() && TPS>0) {
			VrvTestArcherDuty(Turn,TPS);return;
		}
		if((getenv_s(&size, which, sizeof(which), "VRV_SCENARIO") == 0) && !strcmp(which, "drivable") && !IsNetworkOn() && TPS>0) {
			VrvTestDrivable(Turn,TPS);return;
		}
		if((getenv_s(&size, which, sizeof(which), "VRV_SCENARIO") == 0) && !strcmp(which, "seatfire") && !IsNetworkOn() && TPS>0) {
			VrvTestSeatFire(Turn,TPS);return;
		}
		if((getenv_s(&size, which, sizeof(which), "VRV_SCENARIO") == 0) && !strcmp(which, "driveduty") && !IsNetworkOn() && TPS>0) {
			VrvTestDriveDuty(Turn,TPS);return;
		}
		if((getenv_s(&size, which, sizeof(which), "VRV_SCENARIO") == 0) && !strcmp(which, "wrecktarget") && !IsNetworkOn() && TPS>0) {
			VrvTestWreckTarget(Turn,TPS);return;
		}
		if((getenv_s(&size, which, sizeof(which), "VRV_SCENARIO") == 0) && !strcmp(which, "rigpack") && !IsNetworkOn() && TPS>0) {
			VrvTestRigPack(Turn,TPS);return;
		}
		if((getenv_s(&size, which, sizeof(which), "VRV_SCENARIO") == 0) && !strcmp(which, "rigstructure") && !IsNetworkOn() && TPS>0) {
			VrvTestRigStructure(Turn,TPS);return;
		}
		if((getenv_s(&size, which, sizeof(which), "VRV_SCENARIO") == 0) && !strcmp(which, "armorymines") && !IsNetworkOn() && TPS>0) {
			VrvTestArmoryMines(Turn,TPS);return;
		}
		if((getenv_s(&size, which, sizeof(which), "VRV_SCENARIO") == 0) && !strcmp(which, "patrolspin") && !IsNetworkOn() && TPS>0) {
			VrvTestPatrolSpin(Turn,TPS);return;
		}
		if((getenv_s(&size, which, sizeof(which), "VRV_SCENARIO") == 0) && !strcmp(which, "gotowhere") && !IsNetworkOn() && TPS>0) {
			VrvTestGotoWhere(Turn,TPS);return;
		}
		if((getenv_s(&size, which, sizeof(which), "VRV_SCENARIO") == 0) && !strcmp(which, "adaptivedefend") && !IsNetworkOn() && TPS>0) {
			VrvTestAdaptiveDefend(Turn,TPS);return;
		}
		if((getenv_s(&size, which, sizeof(which), "VRV_SCENARIO") == 0) && !strcmp(which, "emptyscout") && !IsNetworkOn() && TPS>0) {
			VrvTestEmptyScout(Turn,TPS);return;
		}
		if((getenv_s(&size, which, sizeof(which), "VRV_SCENARIO") == 0) && !strcmp(which, "wavfiles") && TPS>0) {
			VrvTestWavFiles(Turn,TPS);return;
		}
	}
	{
		char which[32] = "";
		size_t size = 0;
		if((getenv_s(&size, which, sizeof(which), "VRV_SCENARIO") == 0) && !strcmp(which, "scionjet") && !IsNetworkOn() && TPS>0) {
			VrvTestScionJet(Turn,TPS);return;
		}
		if((getenv_s(&size, which, sizeof(which), "VRV_SCENARIO") == 0) && !strcmp(which, "aijetloop") && !IsNetworkOn() && TPS>0) {
			VrvTestAiJetLoop(Turn,TPS);return;
		}
		if((getenv_s(&size, which, sizeof(which), "VRV_SCENARIO") == 0) && !strcmp(which, "huntend") && !IsNetworkOn() && TPS>0) {
			VrvTestHuntEnd(Turn,TPS);return;
		}
		if((getenv_s(&size, which, sizeof(which), "VRV_SCENARIO") == 0) && !strcmp(which, "portableexport") && !IsNetworkOn() && TPS>0) {
			VrvTestPortableExport(Turn);return;
		}
		if((getenv_s(&size, which, sizeof(which), "VRV_SCENARIO") == 0) && !strcmp(which, "sustained") && !IsNetworkOn() && TPS>0) {
			VrvTestSustained(Turn,TPS);return;
		}
		if((getenv_s(&size, which, sizeof(which), "VRV_SCENARIO") == 0) && (!strcmp(which, "pilotswarm") || !strcmp(which,"pilotaim")) && !IsNetworkOn() && TPS>0) {
			VrvTestPilotSwarm(Turn,TPS,!strcmp(which,"pilotaim"));return;
		}
		if((getenv_s(&size, which, sizeof(which), "VRV_SCENARIO") == 0) && !strcmp(which, "holeshade") && !IsNetworkOn() && TPS>0) {
			VrvTestHoleShade(Turn,TPS);return;
		}
		if((getenv_s(&size, which, sizeof(which), "VRV_SCENARIO") == 0) && !strcmp(which, "sndpoints") && !IsNetworkOn() && TPS>0) {
			VrvTestSndPoints(Turn,TPS);return;
		}
		if((getenv_s(&size, which, sizeof(which), "VRV_SCENARIO") == 0) && !strcmp(which, "holetargets") && !IsNetworkOn() && TPS>0) {
			VrvTestHoleTargets(Turn,TPS);return;
		}
		if((getenv_s(&size, which, sizeof(which), "VRV_SCENARIO") == 0) && !strcmp(which, "skinholes") && !IsNetworkOn() && TPS>0) {
			VrvTestSkinHoles(Turn,TPS);return;
		}
		if((getenv_s(&size, which, sizeof(which), "VRV_SCENARIO") == 0) && !strcmp(which, "deathragdoll") && !IsNetworkOn() && TPS>0) {
			VrvTestDeathRagdoll(Turn,TPS);return;
		}
		if((getenv_s(&size, which, sizeof(which), "VRV_SCENARIO") == 0) && !strcmp(which, "baseboarding") && !IsNetworkOn() && TPS>0) {
			VrvTestBaseBoarding(Turn,TPS);return;
		}
		if((getenv_s(&size, which, sizeof(which), "VRV_SCENARIO") == 0) && !strcmp(which, "mortarladder") && !IsNetworkOn() && TPS>0) {
			VrvTestMortarLadder(Turn,TPS);return;
		}
		if((getenv_s(&size, which, sizeof(which), "VRV_SCENARIO") == 0) && !strcmp(which, "avionics") && !IsNetworkOn() && TPS>0) {
			VrvTestAvionics(Turn,TPS);return;
		}
		if((getenv_s(&size, which, sizeof(which), "VRV_SCENARIO") == 0) && !strcmp(which, "avionicsmws") && !IsNetworkOn() && TPS>0) {
			VrvTestMissiles(Turn,TPS);return;
		}
		if((getenv_s(&size, which, sizeof(which), "VRV_SCENARIO") == 0) && !strcmp(which, "holeedges") && !IsNetworkOn() && TPS>0) {
			VrvTestHoleEdges(Turn,TPS);return;
		}
		if((getenv_s(&size, which, sizeof(which), "VRV_SCENARIO") == 0) && !strcmp(which, "holeheal") && !IsNetworkOn() && TPS>0) {
			VrvTestHoleHeal(Turn,TPS);return;
		}
		if((getenv_s(&size, which, sizeof(which), "VRV_SCENARIO") == 0) && !strcmp(which, "combatvisuals") && !IsNetworkOn() && TPS>0) {
			VrvTestCombatVisuals(Turn,TPS);return;
		}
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
