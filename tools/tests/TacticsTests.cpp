// World fixture for src/shared/CpuTactics.cpp (tools/Test-Tactics.ps1).
#include "WorldObjectIndex.h"
#include <vector>
#include <string>
#include <map>
#include <algorithm>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <cmath>
#define private public
#include "CpuTactics.h"
#undef private

enum { CMD_NONE, CMD_SELECT, CMD_STOP, CMD_GO, CMD_ATTACK, CMD_FOLLOW, CMD_FORMATION, CMD_PICKUP, CMD_DROPOFF,
	CMD_UNDEPLOY, CMD_DEPLOY, CMD_NO_DEPLOY, CMD_GET_REPAIR, CMD_GET_RELOAD, CMD_HUNT, CMD_BUILD, CMD_DEFEND, CMD_DONE,
	CMD_LOOK_AT };
enum { Get_GOClass = 1, Get_CFG = 2 };
enum { DLL_TEAM_SLOT_RECYCLER, DLL_TEAM_SLOT_FACTORY, DLL_TEAM_SLOT_ARMORY, DLL_TEAM_SLOT_SERVICE };

struct Obj
{
	bool alive = true, idle = true, player = false, deployed = false;
	int team = 0, cmd = CMD_NONE, priority = 0;
	const char *cls = "";
	std::string cfg;
	Vector pos, where;
	Handle who = 0;
	float health = 1.0f, speed = 40.0f, shot = 0.0f, ammo = 1.0f, maxAmmo = 0.0f;
	long maxHealth = 1;
};
static std::vector<Obj> world(1);
static std::map<std::string, Vector> paths;
static std::vector<std::string> orders; // every order, for determinism
static Handle recycler[MAX_TEAMS], bay[MAX_TEAMS];
static int scrap[MAX_TEAMS], storage[MAX_TEAMS];
static float now = 100.0f;
static std::vector<Handle> notFree;
static int allied[MAX_TEAMS][MAX_TEAMS];
static bool reversedScan;

static Handle Add(int team, const char *cls, const char *cfg, float x, float z)
{
	Obj o;
	o.team = team;
	o.cls = cls;
	o.cfg = cfg;
	o.pos = Vector(x, 0.0f, z);
	world.push_back(o);
	return (Handle)world.size() - 1;
}
static void Log(const char *what, Handle h, int a, float x, float z)
{
	char line[128];
	sprintf_s(line, "%s %d %d %.1f %.1f", what, h, a, x, z);
	orders.push_back(line);
}

// --- engine -------------------------------------------------------------
static bool IsAround(Handle h) { return (h > 0) && (h < (Handle)world.size()) && world[h].alive; }
static bool IsAlive2(Handle h) { return IsAround(h); }
static bool IsPlayer(Handle h) { return IsAround(h) && world[h].player; }
static int GetTeamNum(Handle h) { return IsAround(h) ? world[h].team : 0; }
static void GetPosition(Handle h, Vector &v) { v = world[h].pos; }
static float GetHealth(Handle h) { return world[h].health; }
static float GetAmmo(Handle h) { return world[h].ammo; }
static float GetMaxAmmo(Handle h) { return world[h].maxAmmo; }
// T-911, T-1030: a pocket charge restores hull and ammo as a service pod does.
static long GetMaxHealth(Handle h) { return (h > 0 && h < (Handle)world.size() && world[h].maxHealth > 1) ? world[h].maxHealth : 1; }
static long GetCurHealth(Handle h) { const long m = GetMaxHealth(h); return (m > 1) ? (long)(world[h].health * (float)m + 0.5f) : (long)world[h].health; }
static long GetCurAmmo(Handle h) { return (long)world[h].ammo; }
static void SetCurHealth(Handle h, long value) { const long m = GetMaxHealth(h); world[h].health = (m > 1) ? ((float)value / (float)m) : (float)value; }
static void SetCurAmmo(Handle h, long value) { world[h].ammo = (float)value; }
static bool IsBusy(Handle h) { return IsAround(h) && !world[h].idle; }
static bool IsTeamAllied(int a, int b) { return (a == b) || allied[a][b]; }
static float TerrainFindFloor(float, float) { return 0.0f; }
static float GetTerrainMinX(void) { return -2000.0f; }
static float GetTerrainMaxX(void) { return 3000.0f; }
static float GetTerrainMinZ(void) { return -2000.0f; }
static float GetTerrainMaxZ(void) { return 2000.0f; }
static bool GetPathPoints(const char *name, size_t &count, float *out)
{
	auto p = paths.find(name);
	if(p == paths.end()) { count = 0; return false; }
	count = 1;
	if(out) { out[0] = p->second.x; out[1] = p->second.z; }
	return true;
}
static bool SetPathPoint(const char *name, int, float x, float z) { paths[name] = Vector(x, 0.0f, z); return true; }
// As the SDK has it: points go on an existing path only, -1 otherwise. A
// fixture that created paths on demand hid a build order the game dropped.
static int AddPathPoint(const char *name, float x, float z)
{
	if(!paths.count(name)) return -1;
	paths[name] = Vector(x, 0.0f, z); return 1;
}
static bool GetAllGameObjectHandles(size_t &count, Handle *out)
{
	count = 0;
	for(size_t i = 1; i < world.size(); ++i)
		if(world[i].alive) { if(out) out[count] = (Handle)i; ++count; }
	if(out&&reversedScan) std::reverse(out,out+count);
	return true;
}
static bool GetObjInfo(Handle h, int what, char *out)
{
	strcpy_s(out, 64, (what == Get_GOClass) ? world[h].cls : world[h].cfg.c_str());
	return true;
}
static bool IsBuilding(Handle h) { return !strcmp(world[h].cls, "CLASS_BUILDING") || !strcmp(world[h].cls, "CLASS_TURRET") ||
	!strcmp(world[h].cls, "CLASS_POWERPLANT"); }
static Handle GetObjectByTeamSlot(int team, int slot)
{
	if(slot == DLL_TEAM_SLOT_RECYCLER) return IsAround(recycler[team]) ? recycler[team] : 0;
	if(slot == DLL_TEAM_SLOT_SERVICE) return IsAround(bay[team]) ? bay[team] : 0;
	return 0;
}
static float GetLastEnemyShot(Handle h) { return world[h].shot; }
static Handle GetWhoShotMe(Handle) { return 0; }
static float GetTime(void) { return now; }
static int GetCurrentCommand(Handle h) { return world[h].cmd; }
static Vector GetCurrentCommandWhere(Handle h) { return world[h].where; }
static Handle GetCurrentWho(Handle h) { return world[h].who; }
static bool IsIdle(Handle h) { return world[h].idle && (world[h].cmd == CMD_NONE); }
static float rngState = 0.0f;
static float GetRandomFloat(float range) { rngState += 0.37f; if(rngState > 1.0f) rngState -= 1.0f; return rngState * range; }
static void VrvLog(const char *format, ...) { (void)format; }
static void Goto(Handle h, const Vector &v, int priority)
{
	world[h].cmd = CMD_GO; world[h].where = v; world[h].priority = priority; world[h].idle = false; world[h].who = 0;
	Log("goto", h, priority, v.x, v.z);
}
static void Attack(Handle h, Handle who, int priority)
{
	world[h].cmd = CMD_ATTACK; world[h].who = who; world[h].priority = priority; world[h].idle = false;
	Log("attack", h, who, (float)priority, 0.0f);
}
// As the engine does: Stop(h, 1) leaves GetCurrentCommand at 0, not CMD_STOP
// (T-741 probe patrolspin run 2, a scout stopped every second read 0 on every
// turn).
static void Stop(Handle h, int priority)
{
	world[h].cmd = CMD_NONE; world[h].priority = priority; world[h].idle = (priority == 0); world[h].who = 0;
	Log("stop", h, priority, 0.0f, 0.0f);
}
static void SetCommand(Handle h, int cmd, int priority)
{
	world[h].cmd = cmd; world[h].priority = priority; world[h].idle = false;
	Log("command", h, cmd, (float)priority, 0.0f);
}
static std::string lastBuild;
static void Build(Handle h, const char *odf, int priority)
{
	world[h].cmd = CMD_BUILD; world[h].priority = priority; world[h].idle = false; lastBuild = odf;
	Log("build", h, priority, 0.0f, 0.0f);
}
static std::string lastDropPath;
static void Dropoff(Handle h, const char *path, int priority)
{
	world[h].cmd = CMD_DEPLOY; world[h].priority = priority; world[h].where = paths[path]; lastDropPath = path;
	Log("dropoff", h, priority, world[h].where.x, world[h].where.z);
}
// The position form (ScriptUtils.h): the destination is the site itself, so
// no AI path has to exist. The path-name form resolves a name the caller
// invented and never created, which the game refuses.
static void Dropoff(Handle h, const Vector &where, int priority)
{
	world[h].cmd = CMD_DEPLOY; world[h].priority = priority; world[h].where = where; lastDropPath.clear();
	Log("dropoff", h, priority, where.x, where.z);
}
static int GetScrap(int team) { return scrap[team]; }
static int GetMaxScrap(int team) { return storage[team]; }
static int SetScrap(int team, int value) { scrap[team] = std::min(value, storage[team]); return scrap[team]; }
static bool IsDeployed(Handle h) { return world[h].deployed; }

// --- VRV helpers (MapUtils.h, BaseLayout.h) ------------------------------
static float DistanceXZ(const Vector &a, const Vector &b) { return sqrtf((a.x - b.x) * (a.x - b.x) + (a.z - b.z) * (a.z - b.z)); }
static bool rejectAllGround=false, rejectFarGround=false;
static int groundCalls=0;
static Vector SafeGroundNear(float x, float z, float) {
	if(++groundCalls>64 && (rejectAllGround || rejectFarGround)) {
		fprintf(stderr,"FAIL: patrol keeps retrying rejected ground instead of finishing\n");
		exit(1);
	}
	if(rejectAllGround || (rejectFarGround && x>1000.0f)) return Vector(1000000,0,1000000);
	return Vector(x, 0.0f, z);
}
static bool IsFlatGround(float, float) { return true; }
static float BuildingFootprintDelta(float, float, float) { return 0.0f; }
static float CraftSpeed(Handle h) { return world[h].speed; }
static bool IsHeavyCraft(const char *cls, float speed) { return !strcmp(cls, "CLASS_ASSAULTTANK") || (speed < 24.0f); }
struct CachedODFInfo
{
	char name[48];
	char baseClassLabel[48];
	int scrapCost, numReqs, numProvides;
	char reqs[12][48];
	char provides[16][48];
	char buildItems[11][48];
	bool exists, isBuilding;
	char powerName[48];
};
static std::vector<CachedODFInfo> odfs;
static void AddOdf(const char *name, const char *label, int cost, bool building, const char *req = NULL,
	std::vector<const char *> items = {}, const char *power = "")
{
	CachedODFInfo i;
	memset(&i, 0, sizeof(i));
	strcpy_s(i.name, name);
	strcpy_s(i.baseClassLabel, label);
	i.scrapCost = cost;
	i.isBuilding = building;
	i.exists = true;
	if(req) { strcpy_s(i.reqs[0], req); i.numReqs = 1; }
	// [FactoryClass]/[ConstructionRigClass] are read as buildItem1..9.
	for(size_t k = 0; k < items.size(); ++k) strcpy_s(i.buildItems[k + 1], items[k]);
	strcpy_s(i.powerName, power);
	odfs.push_back(i);
}
static const CachedODFInfo *GetCachedODFInfo(const char *name)
{
	static CachedODFInfo missing;
	for(const auto &i : odfs)
		if(!_stricmp(i.name, name)) return &i;
	memset(&missing, 0, sizeof(missing));
	return &missing;
}
static std::map<std::string, std::map<std::string, std::string>> odfKeys; // [GameObjectClass] values set in an ODF
static bool GetODFStringInherited(const char *odf, const char *, const char *key, char *out, size_t size)
{
	auto file = odfKeys.find(odf);
	if(file != odfKeys.end())
	{
		auto value = file->second.find(key);
		if(value != file->second.end()) { strcpy_s(out, size, value->second.c_str()); return true; }
	}
	const CachedODFInfo *i = GetCachedODFInfo(odf);
	if(strcmp(key, "powerName") || !i->exists || !i->powerName[0]) return false;
	strcpy_s(out, size, i->powerName);
	return true;
}
namespace vrv { namespace layout {
enum Role { DEFENSE, FACTORY, ARMORY, TECH, POWER, SERVICE, OTHER };
inline Role BuildingRole(const char *c)
{
	if(!strcmp(c, "turret")) return DEFENSE;
	if(!strcmp(c, "powerplant") || !strcmp(c, "powerlung")) return POWER;
	return OTHER;
}
} }

// --- save stream ----------------------------------------------------------
static std::vector<unsigned char> stream;
static size_t cursor;
template<class T> static bool Write(T *data, int count)
{
	const unsigned char *b = (const unsigned char *)data;
	stream.insert(stream.end(), b, b + sizeof(T) * count);
	return true;
}
template<class T> static bool Read(T *data, int count)
{
	const size_t size = sizeof(T) * count;
	if(cursor + size > stream.size()) return false;
	memcpy(data, stream.data() + cursor, size);
	cursor += size;
	return true;
}
static void ConvertHandles(Handle *h, int count) { for(int i = 0; i < count; ++i) if(h[i]) h[i] += 1000; }

#include "TacticsGoto.h"
#include "ServiceTrip.h"
#include "PocketService.h"
#include "CombatEvents.h"
#include "RetreatBoost.h"
#include "tactics_impl.inc"

// --- tests ----------------------------------------------------------------
static int checks, failures;
static void Check(bool good, const char *label)
{
	++checks;
	if(!good) { ++failures; fprintf(stderr, "FAIL: %s\n", label); }
}

static bool FreeCheck(const void *, Handle h)
{
	return std::find(notFree.begin(), notFree.end(), h) == notFree.end();
}

static const int CPU = 6, HUMAN = 1;
static Handle extractorA, extractorB, rig;
static std::vector<Handle> craft;

static void Reset(int units = 8)
{
	reversedScan=false;
	// T-911: a handle's pocket charges and hit witness belong to one world.
	vrv::pocket::Reset();
	vrv::combat::Reset();
	rejectAllGround=rejectFarGround=false;groundCalls=0;
	world.assign(1, Obj());
	paths.clear();
	orders.clear();
	odfs.clear();
	notFree.clear();
	craft.clear();
	memset(recycler, 0, sizeof(recycler));
	memset(bay, 0, sizeof(bay));
	memset(scrap, 0, sizeof(scrap));
	for(int t = 0; t < MAX_TEAMS; ++t) storage[t] = 400;
	memset(allied, 0, sizeof(allied));
	rngState = 0.0f;
	now = 100.0f;
	rig = 0;
	AddOdf("ibpod", "servicepod", 40, false);
	AddOdf("ivrecy", "recycler", 0, true, NULL, { "ibpod" });
	AddOdf("ibpgen", "powerplant", 30, true);
	AddOdf("ibcbun", "commbunker", 50, true);
	AddOdf("ibgtow", "turret", 50, true, "ibcbun");
	AddOdf("ivcons", "constructionrig", 60, false, NULL, { "ibpgen", "ibcbun", "ibgtow" });
	AddOdf("fbspir", "turret", 75, true, NULL, {}, "fblung");
	AddOdf("fvcons", "constructionrig", 60, false, NULL, { "fbspir" });
	// The stock spire stands on any flat ground and taps its own power.
	odfKeys.clear();
	odfKeys["fbspir"] = { { "buildRequire", "F" }, { "buildSupport", "A" }, { "powerCost", "0" } };
	recycler[CPU] = Add(CPU, "CLASS_RECYCLER", "ivrecy", 0.0f, 0.0f);
	recycler[HUMAN] = Add(HUMAN, "CLASS_RECYCLER", "ivrecy", 1500.0f, 0.0f);
	extractorA = Add(HUMAN, "CLASS_EXTRACTOR", "ibscup", 1000.0f, 500.0f);
	extractorB = Add(HUMAN, "CLASS_EXTRACTOR", "ibscup", 1000.0f, -500.0f);
	for(int i = 0; i < 3; ++i)
		Add(HUMAN, "CLASS_HOVER", "ivscout", 1000.0f + 10.0f * i, -450.0f);
	for(int i = 0; i < units; ++i)
		craft.push_back(Add(CPU, "CLASS_HOVER", "ivscout", 50.0f + 10.0f * i, 30.0f));
	scrap[CPU] = 40;
}

static void Teleport(void)
{
	for(size_t i = 1; i < world.size(); ++i)
		if(world[i].alive && (world[i].cmd == CMD_GO))
			world[i].pos = world[i].where;
}

static void Tick(CpuTactics &t, int &turn, int seconds = 1)
{
	for(int s = 0; s < seconds; ++s)
	{
		turn += 10;
		now += 1.0f;
		t.Execute(turn, 10);
	}
}

static CpuTactics::Op *FirstOp(CpuTactics &t, int type)
{
	for(int i = 0; i < CpuTactics::MAX_OPS; ++i)
		if(t.m_Ops[i].type == type) return &t.m_Ops[i];
	return NULL;
}

static void Prepare(CpuTactics &t, int brain, int turn)
{
	t.Init();
	t.SetFreeCheck(FreeCheck, NULL);
	t.Configure(brain, CpuTactics::SCRAP_NORMAL);
	t.AddTeam(CPU);
	t.m_Turn = turn;
	t.m_TPS = 10;
	t.Scan();
	t.BuildView(CPU, t.m_View[CPU]);
}

static float LineOffset(const Vector &a, const Vector &b, const Vector &p)
{
	const float dx = b.x - a.x, dz = b.z - a.z, d = sqrtf(dx * dx + dz * dz);
	return fabsf((p.x - a.x) * (-dz / d) + (p.z - a.z) * (dx / d));
}

int main()
{
	for(bool reversed:{false,true}) {
		Reset(2);reversedScan=reversed;
		world[craft[0]].pos=Vector(-100,0,0);world[craft[1]].pos=Vector(100,0,0);
		CpuTactics t;Prepare(t,CpuTactics::HARD,2000);Handle chosen=0;
		Check(t.Candidates(CPU,t.m_View[CPU],CpuTactics::OP_RAID,&chosen,1)==1&&chosen==craft[0],
			"equal-score CPU raid selection is independent of peer object enumeration");
	}
	Reset(2);world[craft[1]].health=0;
	{
		CpuTactics t;Prepare(t,CpuTactics::HARD,2000);
		Check(t.m_View[CPU].ownCombat==1,"a zero-hull craft awaiting removal does not inflate CPU combat strength");
	}
	// T-1079: NearestHostile ranks combat > service craft > buildings, and
	// CombatOnly keeps combat (and gun towers) only.
	Reset();
	{
		const Handle service = Add(HUMAN, "CLASS_SERVICE", "ibscup", 100.0f, 0.0f);
		const Handle building = Add(HUMAN, "CLASS_BUILDING", "ibpgen", 60.0f, 0.0f);
		const Handle combat = Add(HUMAN, "CLASS_HOVER", "ivscout", 300.0f, 0.0f);
		CpuTactics t;Prepare(t,CpuTactics::HARD,2000);
		const Vector at(0.0f, 0.0f, 0.0f);
		Check(t.NearestHostile(CPU, at, 500.0f, false) == combat,
			"NearestHostile takes combat over a closer service craft and building");
		world[combat].alive = false; t.Scan();
		Check(t.NearestHostile(CPU, at, 500.0f, false) == service,
			"NearestHostile takes service craft over a closer building");
		Check(t.NearestHostile(CPU, at, 500.0f, true) == 0,
			"NearestHostile CombatOnly ignores service craft and buildings");
		world[service].alive = false; t.Scan();
		Check(t.NearestHostile(CPU, at, 500.0f, false) == building,
			"NearestHostile falls through to the building");
	}
	// A rejected pool must not monopolize patrol selection. This repeats the
	// live hang stack: StartPatrol -> GroundFor -> SafeGroundNear indefinitely.
	Reset();
	{
		Add(CPU,"CLASS_EXTRACTOR","ibscup",1050,300);
		Add(CPU,"CLASS_EXTRACTOR","ibscup",100,300);
		CpuTactics t;Prepare(t,CpuTactics::HARD,2000);
		rejectAllGround=true;
		Check(!t.StartPatrol(CPU,t.m_View[CPU]),"no usable ground declines a patrol without hanging");
		Check(!FirstOp(t,CpuTactics::OP_PATROL) && orders.empty(),"failed patrol creates no operation or orders");
	}
	for(bool attacked:{false,true}) {
		Reset();
		const Handle bad=Add(CPU,"CLASS_EXTRACTOR","ibscup",1050,300);
		Add(CPU,"CLASS_EXTRACTOR","ibscup",100,300);
		if(attacked) world[bad].shot=now;
		CpuTactics t;Prepare(t,CpuTactics::HARD,2000);
		rejectFarGround=true;
		Check(t.StartPatrol(CPU,t.m_View[CPU]),"rejected nearest/attacked pool still allows a safe patrol");
		const auto* op=FirstOp(t,CpuTactics::OP_PATROL);
		Check(op && op->numPoints>=2,"patrol uses safe pool and fallback points after a rejection");
		for(int p=0;op && p<op->numPoints;++p)
			Check(op->points[2*p]<=1000.0f,"rejected ground never becomes a patrol waypoint");
	}
	Reset();
	// Computer Scrap: a minute of turns adds the level's amount, no state.
	for(int level = CpuTactics::SCRAP_NONE; level < CpuTactics::NUM_SCRAP_LEVELS; ++level)
	{
		int total = 0;
		for(int turn = 1; turn <= 600; ++turn) total += CpuTactics::ScrapForTurn(level, turn, 10);
		Check(total == CpuTactics::ScrapPerMinute(level), "Computer Scrap adds exactly its amount per minute");
		int late = 0;
		for(int turn = 6001; turn <= 6600; ++turn) late += CpuTactics::ScrapForTurn(level, turn, 10);
		Check(late == CpuTactics::ScrapPerMinute(level), "the income is steady at any point of the game");
	}
	Check(CpuTactics::ScrapPerMinute(CpuTactics::SCRAP_NORMAL) < CpuTactics::ScrapPerMinute(CpuTactics::SCRAP_HIGH) &&
		CpuTactics::ScrapPerMinute(CpuTactics::SCRAP_NONE) == 0, "levels rise from None to Max");

	// Profiles: Easy plays one small late raid and nothing else; Hard plays it all.
	{
		const CpuTactics::Profile &e = CpuTactics::ProfileOf(CpuTactics::EASY), &m = CpuTactics::ProfileOf(CpuTactics::MEDIUM),
			&h = CpuTactics::ProfileOf(CpuTactics::HARD);
		Check(e.ambushMax == 0 && !e.flank && !e.lure && e.raidSize <= 2 && e.patrolMax == 1 && e.towerMax == 1 && !e.forwardTowers,
			"Easy: small direct raids, one patrol and one tower at a pool, no ambushes or flanks");
		Check(e.towerMax < m.towerMax && m.towerMax < h.towerMax && e.raidMax <= m.raidMax && m.raidMax < h.raidMax,
			"each brain does more than the one below it");
		Check(m.flank && m.patrolMax > 0 && m.ambushMax > 0 && m.towerMax > 0 && !m.forwardTowers, "Medium: flanks, patrols, ambushes, pool towers");
		Check(h.lure && h.forwardTowers && h.posture && h.startSeconds < m.startSeconds && m.startSeconds < e.startSeconds,
			"Hard: lures, forward towers, posture and the earliest start");
	}

	// Hard raid: the undefended extractor, round a flank, together.
	Reset();
	{
		CpuTactics t;
		int turn = 2000;
		Prepare(t, CpuTactics::HARD, turn);
		Check(t.StartRaid(CPU, t.m_View[CPU]), "a raid starts with enough idle craft");
		CpuTactics::Op *o = FirstOp(t, CpuTactics::OP_RAID);
		Check(o && o->target == extractorA, "the raid goes for the undefended extractor, not the guarded one");
		Check(o && o->numUnits == 5 && o->stage == CpuTactics::ST_GATHER, "five craft gather first");
		const Vector rally(o ? o->rally[0] : 0.0f, 0.0f, o ? o->rally[1] : 0.0f);
		const Vector flank(o ? o->flank[0] : 0.0f, 0.0f, o ? o->flank[1] : 0.0f);
		Check(DistanceXZ(rally, world[recycler[CPU]].pos) < 250.0f, "the rally is beside the home base");
		Check(LineOffset(world[recycler[CPU]].pos, world[extractorA].pos, flank) > 150.0f &&
			DistanceXZ(flank, world[extractorA].pos) < 400.0f, "the flank point is off the straight line, close to the target");
		Tick(t, turn);
		bool priority = true;
		for(int k = 0; o && k < o->numUnits; ++k) priority = priority && world[o->units[k]].priority == 1 && world[o->units[k]].cmd == CMD_GO;
		Check(priority, "raid orders are priority 1 Go To orders");
		Check(t.Owns(o ? o->units[0] : 0) && !t.Owns(craft[7]), "the raid owns its craft only");
		Teleport(); Tick(t, turn);
		Check(o && o->stage == CpuTactics::ST_MOVE, "gathered, the raid moves to its flank");
		Tick(t, turn);
		Check(o && LineOffset(world[recycler[CPU]].pos, world[extractorA].pos, world[o->units[0]].where) > 150.0f,
			"the way in goes round the flank");
		Teleport(); Tick(t, turn);
		bool focus = o && o->stage == CpuTactics::ST_STRIKE;
		for(int k = 0; o && k < o->numUnits; ++k) focus = focus && world[o->units[k]].cmd == CMD_ATTACK && world[o->units[k]].who == extractorA;
		Check(focus, "on the flank every craft strikes the same target");
		world[extractorA].alive = false;
		Tick(t, turn);
		Check(o && o->stage == CpuTactics::ST_RETREAT, "target down and nothing near: the raid pulls back");
		Tick(t, turn); Teleport(); Tick(t, turn);
		Check(FirstOp(t, CpuTactics::OP_RAID) == NULL, "home again, the raid ends");
		bool released = true;
		for(int k = 0; k < 5; ++k) released = released && IsIdle(craft[k]);
		Check(released && !t.Owns(craft[0]), "its craft are given back idle");
	}

	// Hurt or recalled raids pull back.
	Reset();
	{
		CpuTactics t;
		int turn = 2000;
		Prepare(t, CpuTactics::HARD, turn);
		t.StartRaid(CPU, t.m_View[CPU]);
		CpuTactics::Op *o = FirstOp(t, CpuTactics::OP_RAID);
		Tick(t, turn); Teleport(); Tick(t, turn); Tick(t, turn); Teleport(); Tick(t, turn);
		Check(o && o->stage == CpuTactics::ST_STRIKE, "the raid reaches its strike");
		std::vector<Handle> wounded;
		for(int k = 0; o && k < o->numUnits; ++k) { wounded.push_back(o->units[k]); world[o->units[k]].health = 0.2f; }
		// T-911: hit in the last 15 s, so no pocket charge is spent in place.
		for(Handle h : wounded) vrv::combat::NoteHit(HUMAN, h, 10.0f, now);
		Tick(t, turn);
		bool home = !wounded.empty() && FirstOp(t, CpuTactics::OP_RAID) == nullptr;
		for(Handle h : wounded) home = home && !t.Owns(h) && world[h].cmd == CMD_GO && DistanceXZ(world[h].where, t.m_View[CPU].home) < 150.0f;
		Check(home, "a badly hurt raid under fire disbands and every craft drives home for service");
	}
	Reset();
	{
		CpuTactics t;
		int turn = 2000;
		Prepare(t, CpuTactics::HARD, turn);
		t.StartRaid(CPU, t.m_View[CPU]);
		CpuTactics::Op *o = FirstOp(t, CpuTactics::OP_RAID);
		Tick(t, turn); Teleport(); Tick(t, turn); Tick(t, turn); Teleport(); Tick(t, turn);
		Check(o && o->stage == CpuTactics::ST_STRIKE, "the raid reaches its strike");
		std::vector<Handle> wounded;
		for(int k = 0; o && k < o->numUnits; ++k) { wounded.push_back(o->units[k]); world[o->units[k]].health = 0.2f; }
		Tick(t, turn);
		bool staying = !wounded.empty() && FirstOp(t, CpuTactics::OP_RAID) != nullptr;
		for(Handle h : wounded) staying = staying && (world[h].health >= 1.0f) && (vrv::pocket::Of(h).charges == 1);
		Check(staying, "a badly hurt raid not under fire spends a charge and stays in the strike");
		// The same craft, hit again once the block passed, still drives home
		// when its charges are gone.
		for(Handle h : wounded) { world[h].health = 0.2f; vrv::pocket::Of(h).charges = 0; vrv::combat::NoteHit(HUMAN, h, 10.0f, now); }
		Tick(t, turn);
		bool after = !wounded.empty() && FirstOp(t, CpuTactics::OP_RAID) == nullptr;
		for(Handle h : wounded) after = after && !t.Owns(h) && world[h].cmd == CMD_GO;
		Check(after, "with no charges left a hurt raid under fire still drives home");
	}
	Reset();
	{
		CpuTactics t;
		int turn = 2000;
		Prepare(t, CpuTactics::HARD, turn);
		t.StartRaid(CPU, t.m_View[CPU]);
		CpuTactics::Op *o = FirstOp(t, CpuTactics::OP_RAID);
		Tick(t, turn);
		for(int k = 0; o && k < o->numUnits; ++k) { world[o->units[k]].health = 0.2f; vrv::combat::NoteHit(HUMAN, o->units[k], 10.0f, now); }
		Tick(t, turn);
		Check(FirstOp(t, CpuTactics::OP_RAID) == nullptr, "a raid badly hurt on the way in releases its craft for service");
	}
	Reset();
	{
		CpuTactics t;
		int turn = 2000;
		Prepare(t, CpuTactics::HARD, turn);
		t.StartRaid(CPU, t.m_View[CPU]);
		CpuTactics::Op *o = FirstOp(t, CpuTactics::OP_RAID);
		Tick(t, turn);
		for(int k = 0; o && k < o->numUnits; ++k) world[o->units[k]].health = 0.9f;
		for(int i = 0; i < 3; ++i) Add(HUMAN, "CLASS_ASSAULTTANK", "ivtank", 120.0f + 10.0f * i, -80.0f);
		t.Scan(); t.BuildView(CPU, t.m_View[CPU]);
		Check(t.m_View[CPU].threatened, "three enemy craft at the base: threatened");
		t.Think(CPU, t.m_View[CPU]);
		Check(o && o->stage == CpuTactics::ST_RETREAT, "a threatened base calls its raid home");
	}

	// Easy: late, small, straight in; a patrol, but no ambushes.
	Reset();
	{
		CpuTactics t;
		int turn = 0;
		Prepare(t, CpuTactics::EASY, turn);
		for(int s = 0; s < 340; ++s) Tick(t, turn);
		Check(t.CountOps(CPU, CpuTactics::OP_RAID) + t.CountOps(CPU, CpuTactics::OP_PATROL) == 0,
			"Easy waits six minutes before it does anything");
		t.m_Turn = 6000;
		Check(!t.StartAmbush(CPU, t.m_View[CPU]), "Easy never lays an ambush");
		Check(t.StartRaid(CPU, t.m_View[CPU]), "Easy does raid");
		CpuTactics::Op *o = FirstOp(t, CpuTactics::OP_RAID);
		Check(o && o->numUnits == 2 && o->stage == CpuTactics::ST_MOVE, "two craft, no gathering");
		Tick(t, turn);
		Check(o && DistanceXZ(world[o->units[0]].where, world[o->target].pos) < 30.0f, "straight at the target");
		Check(t.StartPatrol(CPU, t.m_View[CPU]), "Easy patrols with a pair");
		Check(!t.StartPatrol(CPU, t.m_View[CPU]), "but only one pair");
	}

	// T-741: the engine ends a reached Go To with command 0 (probe gotowhere,
	// T-742). A patrol craft at its spot while its partner was still on the
	// way got the same Go To again every second and turned round the point
	// (probe patrolspin): it is left alone there now, and sent again only when
	// it is pushed off its spot. Not held with a Stop either: Stop(h, 1) leaves
	// the command at 0, and a Stop every second turned it as much (run 2).
	Reset();
	{
		CpuTactics t;
		int turn = 6000;
		Prepare(t, CpuTactics::EASY, turn);
		Check(t.StartPatrol(CPU, t.m_View[CPU]), "a patrol pair sets out");
		CpuTactics::Op *o = FirstOp(t, CpuTactics::OP_PATROL);
		Tick(t, turn);
		const Handle there = o ? o->units[0] : 0, behind = o ? o->units[1] : 0;
		Check(there && behind && (world[there].cmd == CMD_GO) && (world[behind].cmd == CMD_GO), "both craft go to their spots");
		const Vector spot = world[there].where;
		world[there].pos = Vector(spot.x + 2.0f, 0.0f, spot.z + 1.0f);
		world[there].cmd = CMD_NONE; world[there].idle = true; world[there].priority = 0;
		const auto ordersTo = [](Handle h, const char *what) {
			char head[48]; sprintf_s(head, "%s %d ", what, h);
			int n = 0;
			for(const auto &line : orders) n += (line.compare(0, strlen(head), head) == 0) ? 1 : 0;
			return n;
		};
		orders.clear();
		Tick(t, turn);
		Check(o && (o->stage == CpuTactics::ST_MOVE) && (ordersTo(there, "goto") + ordersTo(there, "stop") == 0) &&
			(world[there].cmd == CMD_NONE) && t.Owns(there), "at its spot with no order, the craft is given none, not sent again");
		orders.clear();
		for(int s = 0; s < 5; ++s)
		{
			// As the engine does: a Go To to where the craft stands ends at once.
			if((world[there].cmd == CMD_GO) && (DistanceXZ(world[there].pos, world[there].where) < 3.0f))
			{
				world[there].cmd = CMD_NONE; world[there].idle = true; world[there].priority = 0;
			}
			Tick(t, turn);
		}
		Check((ordersTo(there, "goto") + ordersTo(there, "stop") == 0) && (FirstOp(t, CpuTactics::OP_PATROL) == o) && t.Owns(there),
			"it is left alone and stays in the patrol while its partner is on the way");
		Check(world[behind].cmd == CMD_GO, "its partner keeps going");
		world[there].pos = Vector(spot.x + 40.0f, 0.0f, spot.z);
		Tick(t, turn);
		Check((world[there].cmd == CMD_GO) && (DistanceXZ(world[there].where, spot) < 1.0f), "pushed 40 m off its spot, it is sent back");
		world[there].pos = spot;
		world[behind].pos = world[behind].where;
		Tick(t, turn);
		Check(o && (o->step == 1), "both there: the patrol moves on to its next point");
	}

	// Raids take what is free: two craft are enough, never more than raidSize,
	// and the AIP keeps its share of the army.
	Reset(5);
	{
		CpuTactics t;
		notFree.push_back(craft[0]); notFree.push_back(craft[1]);
		Prepare(t, CpuTactics::HARD, 2000);
		Check(t.StartRaid(CPU, t.m_View[CPU]), "Hard raids with three free craft (one stays home)");
		CpuTactics::Op *o = FirstOp(t, CpuTactics::OP_RAID);
		Check(o && o->numUnits == 2, "a raid of two");
		Reset(4);
		notFree.push_back(craft[0]); notFree.push_back(craft[1]);
		CpuTactics u;
		Prepare(u, CpuTactics::HARD, 2000);
		Check(!u.StartRaid(CPU, u.m_View[CPU]), "two free craft: one stays home, one is too few");
		Reset(12);
		CpuTactics w;
		Prepare(w, CpuTactics::HARD, 2000);
		w.StartRaid(CPU, w.m_View[CPU]);
		w.m_NextRaid[CPU] = 0;
		w.StartRaid(CPU, w.m_View[CPU]);
		w.StartPatrol(CPU, w.m_View[CPU]);
		w.StartAmbush(CPU, w.m_View[CPU]);
		Check(w.Held(CPU) == 8, "operations hold at most 70 % of a Hard team's craft");
	}
	// The engine plan parks a mortar bike on a look-at for good (T-943).
	// IsIdle() is false under any command, so such a craft looked busy to the
	// tactics and belonged to neither layer; VRV.log showed ivmbike_vsr
	// standing on command 28 under fire. A look is no duty to respect.
	Reset(5);
	{
		CpuTactics t;
		Prepare(t, CpuTactics::MEDIUM, 2000);
		const Handle looker = craft[0], traveller = craft[1], fighter = craft[2];
		world[looker].cmd = CMD_LOOK_AT;
		world[traveller].cmd = CMD_GO;
		world[fighter].cmd = CMD_ATTACK;
		t.Scan();
		const CpuTactics::Thing *look = NULL, *roll = NULL, *fight = NULL;
		for(int i = 0; i < t.m_NumThings; ++i)
		{
			if(t.m_Things[i].h == looker) look = &t.m_Things[i];
			else if(t.m_Things[i].h == traveller) roll = &t.m_Things[i];
			else if(t.m_Things[i].h == fighter) fight = &t.m_Things[i];
		}
		Check((look != NULL) && t.FreeUnit(*look, CPU), "a craft parked on a look-at is free for the tactics");
		Check((roll != NULL) && !t.FreeUnit(*roll, CPU), "a craft driving somewhere is not free");
		Check((fight != NULL) && !t.FreeUnit(*fight, CPU), "a craft under an attack is not free");
		t.BuildView(CPU, t.m_View[CPU]);
		Check(t.StartRaid(CPU, t.m_View[CPU]), "a parked looker does not keep the raid from starting");
	}
	// Raids leave a target alone that is guarded too well, or where a raid died.
	Reset();
	{
		for(int i = 0; i < 3; ++i) Add(HUMAN, "CLASS_TURRETTANK", "ivturr", 1000.0f + 20.0f * i, 520.0f);
		CpuTactics t;
		Prepare(t, CpuTactics::HARD, 2000);
		Check(t.PickRaidTarget(CPU, t.m_View[CPU], world[recycler[CPU]].pos, 3000.0f, false) == extractorB,
			"two dug-in turrets at one extractor: the raid takes the other, guarded by three scouts only");
		Add(HUMAN, "CLASS_HOVER", "ivscout", 1000.0f, -470.0f);
		Add(HUMAN, "CLASS_HOVER", "ivscout", 1020.0f, -470.0f);
		t.Scan(); t.BuildView(CPU, t.m_View[CPU]);
		Check(t.PickRaidTarget(CPU, t.m_View[CPU], world[recycler[CPU]].pos, 3000.0f, false) == 0,
			"five guards at both: nothing a raid of five can take on");
		Reset();
		CpuTactics u;
		Prepare(u, CpuTactics::HARD, 2000);
		u.StartRaid(CPU, u.m_View[CPU]);
		CpuTactics::Op *o = FirstOp(u, CpuTactics::OP_RAID);
		const Handle target = o ? o->target : 0;
		int turn = 2000;
		Tick(u, turn); Teleport(); Tick(u, turn); Tick(u, turn); Teleport(); Tick(u, turn);
		for(int k = 0; o && k < o->numUnits; ++k) world[o->units[k]].alive = false;
		Tick(u, turn);
		Check(target != 0 && u.SiteFailed(CPU, world[target].pos), "a raid wiped out at its target marks it");
		Check(u.PickRaidTarget(CPU, u.m_View[CPU], world[recycler[CPU]].pos, 3000.0f, false) != target,
			"the next raid goes elsewhere");
	}

	// Hard ambush: waits beside the way in, springs on the first enemy.
	Reset();
	{
		CpuTactics t;
		int turn = 3000;
		Prepare(t, CpuTactics::HARD, turn);
		Check(t.StartAmbush(CPU, t.m_View[CPU]), "an ambush starts once its time has come");
		CpuTactics::Op *o = FirstOp(t, CpuTactics::OP_AMBUSH);
		const Vector site(o ? o->site[0] : 0.0f, 0.0f, o ? o->site[1] : 0.0f);
		Check(site.x > 300.0f && site.x < 900.0f && fabsf(site.z) > 40.0f, "beside the way in, on our half of the map");
		Tick(t, turn); Teleport(); Tick(t, turn);
		bool hold = o && o->stage == CpuTactics::ST_HOLD;
		for(int k = 0; o && k < o->numUnits; ++k) hold = hold && (world[o->units[k]].cmd == CMD_NONE) && (world[o->units[k]].priority == 1);
		Check(hold, "there, the group holds still");
		const Handle prey = Add(HUMAN, "CLASS_HOVER", "ivscout", site.x + 120.0f, site.z);
		Tick(t, turn);
		bool sprung = o && o->stage == CpuTactics::ST_STRIKE;
		for(int k = 0; o && k < o->numUnits; ++k) sprung = sprung && world[o->units[k]].cmd == CMD_ATTACK && world[o->units[k]].who == prey;
		Check(sprung, "the ambush springs on the first enemy, all on it");
	}

	// The rear and the flanks right beside the recycler taken: the plant goes
	// further out behind it, never round to the front (seen in play: plants
	// built out in front of the base).
	Reset();
	{
		CpuTactics t;
		int turn = 3000;
		rig = Add(CPU, "CLASS_CONSTRUCTIONRIG", "ivcons", 30.0f, -30.0f);
		Add(CPU, "CLASS_EXTRACTOR", "ibscup", 400.0f, 300.0f);
		for(int k = 0; k < 7; ++k)
		{
			const float a = 3.14159265f * (0.5f + (float)k / 6.0f);
			Add(CPU, "CLASS_BUILDING", "ibcbun", 30.0f * cosf(a), 30.0f * sinf(a));
		}
		scrap[CPU] = 300;
		Prepare(t, CpuTactics::HARD, turn);
		Check(t.StartTower(CPU, t.m_View[CPU]), "a crowded base still starts its tower op");
		const CpuTactics::Op *o = FirstOp(t, CpuTactics::OP_TOWER);
		const Vector plantSite(o ? o->site[0] : 0.0f, 0.0f, o ? o->site[1] : 0.0f);
		Check(o && !strcmp(o->queue[0], "ibpgen") && plantSite.x < -1.0f && DistanceXZ(plantSite, world[recycler[CPU]].pos) > 45.0f,
			"with the near rear taken the plant goes further back, not to the front");
	}

	// Towers, ISDF: a gun tower needs a relay bunker to stand beside and power
	// from the team's supply: the plant goes up at home beside a base
	// building, the bunker by the pool, the tower beside the bunker.
	Reset();
	{
		CpuTactics t;
		int turn = 3000;
		rig = Add(CPU, "CLASS_CONSTRUCTIONRIG", "ivcons", 30.0f, -30.0f);
		const Handle mine = Add(CPU, "CLASS_EXTRACTOR", "ibscup", 400.0f, 300.0f);
		scrap[CPU] = 300;
		Prepare(t, CpuTactics::HARD, turn);
		Check(t.StartTower(CPU, t.m_View[CPU]), "a pool without a tower: a tower op starts");
		CpuTactics::Op *o = FirstOp(t, CpuTactics::OP_TOWER);
		Check(o && (o->numQueue == 3) && !strcmp(o->queue[0], "ibpgen") && !strcmp(o->queue[1], "ibcbun") &&
			!strcmp(o->queue[2], "ibgtow"), "power, then the relay bunker, then the tower");
		const Vector plantSite(o ? o->site[0] : 0.0f, 0.0f, o ? o->site[1] : 0.0f);
		const float fromRecycler = DistanceXZ(plantSite, world[recycler[CPU]].pos);
		Check(fromRecycler >= 29.0f && fromRecycler <= 51.0f && plantSite.x < 0.0f,
			"the plant goes beside the recycler, on the side away from the enemy");
		Tick(t, turn);
		Check(o && o->stage == CpuTactics::ST_MOVE && world[rig].cmd == CMD_GO && world[rig].priority == 1 &&
			DistanceXZ(world[rig].where, plantSite) < 40.0f, "the constructor drives to the site first");
		Check(o && o->bank == 30 && scrap[CPU] == 270, "the plant's price is put aside, out of the AIP's reach");
		Teleport(); Tick(t, turn);
		Check(o && o->stage == CpuTactics::ST_BUILD, "there, with the scrap saved, it builds");
		Tick(t, turn);
		Check(world[rig].cmd == CMD_BUILD && lastBuild == "ibpgen" && world[rig].priority == 1 && o && o->bank == 0 &&
			scrap[CPU] == 300, "the savings go back to the team and the constructor is told to build the plant");
		Tick(t, turn);
		Check(world[rig].cmd == CMD_DEPLOY && DistanceXZ(world[rig].where, plantSite) < 1.0f, "and to put it down on the site's path");
		Add(CPU, "CLASS_POWERPLANT", "ibpgen", plantSite.x, plantSite.z);
		Tick(t, turn);
		const Vector bunkerSite(o ? o->site[0] : 0.0f, 0.0f, o ? o->site[1] : 0.0f);
		Check(o && (o->pos == 1) && o->stage == CpuTactics::ST_MOVE && DistanceXZ(bunkerSite, world[mine].pos) < 100.0f,
			"the plant up, the bunker goes by the pool");
		Check(DistanceXZ(bunkerSite, world[recycler[HUMAN]].pos) > DistanceXZ(world[mine].pos, world[recycler[HUMAN]].pos),
			"the bunker stands on the pool's side away from the enemy, behind the tower it serves");
		Tick(t, turn);
		Check(world[rig].cmd == CMD_DEPLOY, "a constructor still building is left to finish");
		world[rig].cmd = CMD_NONE; world[rig].idle = true; // the plant done
		Tick(t, turn); Teleport(); Tick(t, turn); Tick(t, turn); Tick(t, turn);
		Check(lastBuild == "ibcbun" && world[rig].cmd == CMD_DEPLOY && DistanceXZ(world[rig].where, bunkerSite) < 1.0f,
			"the constructor builds the bunker");
		const Handle bunker = Add(CPU, "CLASS_BUILDING", "ibcbun", bunkerSite.x, bunkerSite.z);
		Tick(t, turn);
		const Vector towerSite(o ? o->site[0] : 0.0f, 0.0f, o ? o->site[1] : 0.0f);
		const float fromBunker = DistanceXZ(towerSite, bunkerSite);
		Check(o && (o->pos == 2) && fromBunker >= 17.0f && fromBunker <= 33.0f, "the tower goes right beside the bunker");
		world[rig].cmd = CMD_NONE; world[rig].idle = true;
		Tick(t, turn); Teleport(); Tick(t, turn); Tick(t, turn); Tick(t, turn);
		Check(lastBuild == "ibgtow" && world[rig].cmd == CMD_DEPLOY && DistanceXZ(world[rig].where, towerSite) < 1.0f,
			"the tower is built at its own site");
		const Handle tower = Add(CPU, "CLASS_TURRET", "ibgtow", towerSite.x, towerSite.z);
		Tick(t, turn);
		Check(FirstOp(t, CpuTactics::OP_TOWER) == NULL && t.m_TowersBuilt[CPU] == 1 && world[rig].cmd == CMD_DEPLOY,
			"built: the op ends and leaves the constructor to finish the building");
		Check(t.Owns(rig) == false, "the constructor is free again");
		Check(t.TowersStanding(CPU) == 1, "the team counts the tower it built");
		Check(t.PowerCredit(CPU) == 1, "the plant's power covers the bunker and the tower, one to spare");
		// The next tower at another pool: power to spare, so no second plant.
		const Handle second = Add(CPU, "CLASS_EXTRACTOR", "ibscup", 300.0f, -400.0f);
		world[rig].cmd = CMD_NONE; world[rig].idle = true;
		t.Scan(); t.BuildView(CPU, t.m_View[CPU]); t.m_NextTower[CPU] = 0;
		Check(t.StartTower(CPU, t.m_View[CPU]), "a second pool gets its own op");
		CpuTactics::Op *p = FirstOp(t, CpuTactics::OP_TOWER);
		Check(p && (p->numQueue == 3) && !strcmp(p->queue[0], "ibpgen") &&
			DistanceXZ(Vector(p->anchor[0], 0, p->anchor[1]), world[second].pos) < 1.0f,
			"a bunker and a tower use two, one is spare: a plant comes first again");
		if(p) t.Release(*p, "test");
		world[tower].alive = false;
		Check(t.TowersStanding(CPU) == 0, "a fallen tower no longer counts, so it is built again");
		(void)bunker;
	}
	// Towers of a VSR computer: its deployed scavengers are its pools.
	Reset();
	{
		CpuTactics t;
		rig = Add(CPU, "CLASS_CONSTRUCTIONRIG", "fvcons", 30.0f, -30.0f);
		const Handle scav = Add(CPU, "CLASS_SCAVENGER", "fvscav_vsr", 400.0f, 300.0f);
		scrap[CPU] = 300;
		Prepare(t, CpuTactics::MEDIUM, 3000);
		Check(!t.StartTower(CPU, t.m_View[CPU]), "a scavenger on the move is no pool");
		world[scav].deployed = true;
		t.Scan(); t.BuildView(CPU, t.m_View[CPU]); t.m_NextTower[CPU] = 0;
		Check(t.StartTower(CPU, t.m_View[CPU]), "a deployed one is");
		CpuTactics::Op *o = FirstOp(t, CpuTactics::OP_TOWER);
		Check(o && DistanceXZ(Vector(o->site[0], 0, o->site[1]), world[scav].pos) < 100.0f, "the spire goes beside it");
	}
	// A Scion spire taps its own power: no plant.
	Reset();
	{
		CpuTactics t;
		int turn = 3000;
		rig = Add(CPU, "CLASS_CONSTRUCTIONRIG", "fvcons", 30.0f, -30.0f);
		Add(CPU, "CLASS_EXTRACTOR", "fbscup", 400.0f, 300.0f);
		scrap[CPU] = 300;
		Prepare(t, CpuTactics::MEDIUM, turn);
		Check(t.StartTower(CPU, t.m_View[CPU]), "a Scion computer builds a spire");
		CpuTactics::Op *o = FirstOp(t, CpuTactics::OP_TOWER);
		Check(o && (o->numQueue == 1) && !strcmp(o->queue[0], "fbspir"), "straight away, without a power plant or bunker");
	}
	// Hadean (FE:R, VSR): the big tower may only stand beside another of its
	// kind, so a Hard computer falls back to the spike, which stands beside
	// a power generator: the generator goes up by the pool first.
	Reset();
	{
		AddOdf("ebpgen", "powerplant", 30, true);
		AddOdf("ebcbun", "commbunker", 60, true, "ebpgen");
		AddOdf("ebgt2g", "turret", 50, true);
		AddOdf("ebgt4g", "turret", 70, true, "ebcbun");
		AddOdf("evcons", "constructionrig", 60, false, NULL, { "ebpgen", "ebcbun", "ebgt2g", "ebgt4g" });
		odfKeys["ebpgen"] = { { "buildRequire", "F" }, { "buildSupport", "B" } };
		odfKeys["ebcbun"] = { { "buildRequire", "B" }, { "buildSupport", "B" } };
		odfKeys["ebgt2g"] = { { "buildRequire", "B" }, { "buildSupport", "B" }, { "powerCost", "0" } };
		odfKeys["ebgt4g"] = { { "buildRequire", "A" }, { "buildSupport", "A" }, { "powerCost", "2" } };
		CpuTactics t;
		int turn = 3000;
		rig = Add(CPU, "CLASS_CONSTRUCTIONRIG", "evcons", 30.0f, -30.0f);
		Add(CPU, "CLASS_POWERPLANT", "ebpgen", -40.0f, 0.0f);
		const Handle mine = Add(CPU, "CLASS_EXTRACTOR", "ebscup", 400.0f, 300.0f);
		scrap[CPU] = 300;
		Prepare(t, CpuTactics::HARD, turn);
		Check(t.StartTower(CPU, t.m_View[CPU]), "a Hadean computer fortifies its pool");
		CpuTactics::Op *o = FirstOp(t, CpuTactics::OP_TOWER);
		Check(o && (o->numQueue == 2) && !strcmp(o->queue[0], "ebpgen") && !strcmp(o->queue[1], "ebgt2g"),
			"a power generator by the pool, then a spike beside it");
		Check(o && DistanceXZ(Vector(o->site[0], 0, o->site[1]), world[mine].pos) < 100.0f, "the generator goes by the pool");
	}

	// Saving up: the op starts before the scrap is there, the team's income
	// goes aside until the price is met, and comes back if it never is.
	Reset();
	{
		CpuTactics t;
		int turn = 3000;
		rig = Add(CPU, "CLASS_CONSTRUCTIONRIG", "fvcons", 30.0f, -30.0f);
		Add(CPU, "CLASS_EXTRACTOR", "fbscup", 400.0f, 300.0f);
		scrap[CPU] = 0;
		Prepare(t, CpuTactics::MEDIUM, turn);
		Check(t.StartTower(CPU, t.m_View[CPU]), "a spire is started with no scrap at all");
		CpuTactics::Op *o = FirstOp(t, CpuTactics::OP_TOWER);
		Tick(t, turn);
		scrap[CPU] = 40; Tick(t, turn);
		Check(o && o->bank == 40 && scrap[CPU] == 0 && o->stage == CpuTactics::ST_MOVE, "income goes aside for the spire");
		scrap[CPU] = 50; Teleport(); Tick(t, turn);
		Check(o && o->bank == 75 && scrap[CPU] == 15, "no more than its price");
		Tick(t, turn);
		Check(scrap[CPU] == 90 && lastBuild == "fbspir", "saved up: the team pays for it and the constructor builds");
	}
	Reset();
	{
		CpuTactics t;
		int turn = 3000;
		rig = Add(CPU, "CLASS_CONSTRUCTIONRIG", "fvcons", 30.0f, -30.0f);
		Add(CPU, "CLASS_EXTRACTOR", "fbscup", 400.0f, 300.0f);
		scrap[CPU] = 30;
		Prepare(t, CpuTactics::MEDIUM, turn);
		t.StartTower(CPU, t.m_View[CPU]);
		t.m_NextTower[CPU] = 1 << 30; // no second try in this check
		for(int s = 0; s < 200; ++s) Tick(t, turn);
		Check(FirstOp(t, CpuTactics::OP_TOWER) == NULL && scrap[CPU] == 30, "never saved up in time: the op ends, the scrap comes back");
		// A computer's scrap goes past its storage (seen in play: 80 of 60), so
		// a dearer tower is still chosen; should the engine cap a refund, what
		// does not fit stays saved.
		storage[CPU] = 40;
		CpuTactics u;
		Prepare(u, CpuTactics::MEDIUM, turn);
		Check(u.StartTower(CPU, u.m_View[CPU]), "a spire dearer than the team's storage is started all the same");
		CpuTactics::Op *q = FirstOp(u, CpuTactics::OP_TOWER);
		if(q) { q->bank = 75; scrap[CPU] = 0; u.Refund(*q, q->bank); }
		Check(q && (scrap[CPU] == 40) && (q->bank == 35), "savings a capped scrap cannot take stay saved");
	}

	// A constructor spreads the towers out from home: the pool nearest its base
	// first, never one on the enemy's half or with enemy craft by it (seen in
	// play: one sent alone to the middle of the map, killed at once). Escorts
	// ride with it; enemies on its way send it home and the site waits.
	Reset();
	{
		CpuTactics t;
		int turn = 3000;
		rig = Add(CPU, "CLASS_CONSTRUCTIONRIG", "fvcons", 30.0f, -30.0f);
		const Handle nearPool = Add(CPU, "CLASS_EXTRACTOR", "fbscup", 300.0f, 200.0f);
		Add(CPU, "CLASS_EXTRACTOR", "fbscup", 900.0f, 0.0f); // nearer the enemy's base (1500, 0)
		Add(CPU, "CLASS_EXTRACTOR", "fbscup", -500.0f, 300.0f); // own half, further from home
		scrap[CPU] = 300;
		Prepare(t, CpuTactics::MEDIUM, turn);
		Check(t.StartTower(CPU, t.m_View[CPU]), "a constructor with safe pools starts a tower op");
		CpuTactics::Op *o = FirstOp(t, CpuTactics::OP_TOWER);
		Check(o && DistanceXZ(Vector(o->anchor[0], 0.0f, o->anchor[1]), world[nearPool].pos) < 1.0f, "the pool nearest home comes first");
		Check(o && (o->numUnits == 2), "two free craft ride with a Medium constructor");
		Tick(t, turn);
		bool escorted = (o != NULL) && (o->numUnits == 2);
		for(int k = 0; escorted && (k < o->numUnits); ++k)
			escorted = (world[o->units[k]].cmd == CMD_GO) && (DistanceXZ(world[o->units[k]].where, world[rig].pos) < 50.0f);
		Check(escorted, "the escorts keep by the constructor");
		const Vector site(o ? o->site[0] : 0.0f, 0.0f, o ? o->site[1] : 0.0f);
		for(int i = 0; i < 3; ++i)
			Add(HUMAN, "CLASS_HOVER", "ivscout", world[rig].pos.x + 40.0f, world[rig].pos.z + 10.0f * i);
		Tick(t, turn);
		Check(FirstOp(t, CpuTactics::OP_TOWER) == NULL && (world[rig].cmd == CMD_GO) && (DistanceXZ(world[rig].where, Vector(0.0f, 0.0f, 0.0f)) < 120.0f),
			"three enemies against two escorts: the constructor turns home");
		Check(t.SiteFailed(CPU, site), "and that site waits a while");
	}
	Reset();
	{
		CpuTactics t;
		rig = Add(CPU, "CLASS_CONSTRUCTIONRIG", "fvcons", 30.0f, -30.0f);
		Add(CPU, "CLASS_EXTRACTOR", "fbscup", 900.0f, 0.0f);
		const Handle shot = Add(CPU, "CLASS_EXTRACTOR", "fbscup", -500.0f, 300.0f);
		Add(HUMAN, "CLASS_HOVER", "ivscout", -480.0f, 330.0f);
		(void)shot;
		scrap[CPU] = 300;
		Prepare(t, CpuTactics::MEDIUM, 3000);
		Check(!t.StartTower(CPU, t.m_View[CPU]), "no pool is safe: the constructor stays home");
	}

	// Only free craft are taken.
	Reset(3);
	{
		CpuTactics t;
		int turn = 2000;
		notFree.push_back(craft[0]);
		Prepare(t, CpuTactics::MEDIUM, turn);
		Check(!t.StartRaid(CPU, t.m_View[CPU]), "with the home guard kept, two free craft are too few for a raid");
		notFree.clear();
		Reset(6);
		notFree.push_back(craft[2]);
		Prepare(t, CpuTactics::MEDIUM, turn);
		Check(t.StartRaid(CPU, t.m_View[CPU]), "five free craft are enough");
		CpuTactics::Op *o = FirstOp(t, CpuTactics::OP_RAID);
		Check(o && o->numUnits == 3, "a Medium raid takes three of them");
		Check(!t.Owns(craft[2]), "a craft the dispatcher runs is never taken");
	}

	// Low hull or empty ammo: out of the operation and away to a pod, not
	// into the next fight.
	Reset(4);
	{
		const Handle pod = Add(CPU, "CLASS_POWERUP_SERVICE", "ibpod", 70.0f, 30.0f);
		CpuTactics t;
		int turn = 2000;
		scrap[CPU] = 100;
		Prepare(t, CpuTactics::HARD, turn);
		Check(t.StartRaid(CPU, t.m_View[CPU]), "a raid starts while the craft are whole");
		CpuTactics::Op *o = FirstOp(t, CpuTactics::OP_RAID);
		const Handle low = o ? o->units[0] : 0;
		// No pocket charge left: the service-trip pipeline is what this checks.
		if(low) { world[low].maxAmmo = 1.0f; world[low].ammo = 0.0f; vrv::pocket::Of(low).charges = 0; }
		Tick(t, turn);
		Check((low != 0) && (world[low].cmd == CMD_GO) && DistanceXZ(world[low].where, world[pod].pos) < 1.0f,
			"an empty craft drives to the service pod instead of waiting for who-0 reload");
		Check((low != 0) && !t.Owns(low), "and the raid no longer counts it");
	}
	Reset(4);
	{
		const Handle pod = Add(CPU, "CLASS_POWERUP_SERVICE", "ibpod", 70.0f, 30.0f);
		CpuTactics t;
		int turn = 2000;
		scrap[CPU] = 100;
		Prepare(t, CpuTactics::HARD, turn);
		Check(t.StartRaid(CPU, t.m_View[CPU]), "a raid starts while the craft are whole");
		CpuTactics::Op *o = FirstOp(t, CpuTactics::OP_RAID);
		const Handle hurt = o ? o->units[0] : 0;
		if(hurt) { world[hurt].health = 0.20f; vrv::pocket::Of(hurt).charges = 0; }
		Tick(t, turn);
		Check((hurt != 0) && (world[hurt].cmd == CMD_GO) && DistanceXZ(world[hurt].where, world[pod].pos) < 1.0f,
			"a badly hurt craft drives to the service pod instead of waiting for who-0 repair");
		Check((hurt != 0) && !t.Owns(hurt), "and is not ordered back in");
	}

	// Service destinations must satisfy the need and belong to a friendly or
	// neutral side, independent of the engine's object enumeration order.
	for(bool reverse : {false, true})
	{
		Reset(4);
		const Handle reload = Add(CPU, "CLASS_POWERUP_RELOAD", "ibpod", 20.0f, 0.0f);
		const Handle repair = Add(CPU, "CLASS_POWERUP_REPAIR", "ibpod", 30.0f, 0.0f);
		const Handle neutral = Add(0, "CLASS_POWERUP_SERVICE", "ibpod", 50.0f, 0.0f);
		Add(HUMAN, "CLASS_POWERUP_SERVICE", "ibpod", 1.0f, 0.0f);
		Add(CPU, "CLASS_POWERUP_SERVICE", "ibpod", 2100.0f, 0.0f);
		const Handle ally = Add(7, "CLASS_POWERUP_SERVICE", "ibpod", 60.0f, 0.0f);
		allied[CPU][7] = 1;
		reversedScan = reverse;
		CpuTactics t;
		Prepare(t, CpuTactics::HARD, 2000);
		Check(t.ServicePod(CPU, Vector(), false, nullptr, 0) == reload, "ammo selects a friendly reload pod, never the closer hostile service pod");
		Check(t.ServicePod(CPU, Vector(), true, nullptr, 0) == repair, "repair skips the closer ammo-only pod");
		Handle taken[] = {reload, repair, neutral};
		Check(t.ServicePod(CPU, Vector(), false, taken, 2) == neutral, "neutral pods are available when nearer pods are already assigned");
		Check(t.ServicePod(CPU, Vector(), true, taken, 3) == ally, "allied pods are available without assigning the same pod twice");
		world[reload].alive = world[repair].alive = world[neutral].alive = world[ally].alive = false;
		Check(t.ServicePod(CPU, Vector(), false, nullptr, 0) == 0, "dead, hostile and out-of-range pods cannot be destinations");
	}
	Reset(4);
	{
		CpuTactics t;
		Prepare(t, CpuTactics::HARD, 2000);
		const Handle h = craft[0];
		world[h].pos = Vector(700.0f, 0.0f, 0.0f);
		world[h].ammo = 0.0f; world[h].maxAmmo = 1.0f;
		// No pocket charge left, so the trip logic itself is exercised.
		vrv::pocket::Of(h).charges = 0;
		Handle taken[CpuTactics::MAX_OP_UNITS]; int count = 0;
		Check(t.SendForService(CPU, h, taken, count) && world[h].cmd == CMD_GO &&
			DistanceXZ(world[h].where, t.m_View[CPU].home) < 150.0f,
			"without a suitable pod an empty craft drives home instead of waiting in the field");
		world[h].pos = t.m_View[CPU].home; world[h].cmd = CMD_NONE;
		Check(!t.SendForService(CPU, h, taken, count) && world[h].cmd == CMD_NONE,
			"without a pod a craft already home gets no impossible service command");
		CpuTactics::Op op{}; op.team = CPU; op.numUnits = 1; op.units[0] = h;
		Check(t.ServiceUnits(op) == 0 && world[h].cmd == CMD_NONE,
			"a dry craft already home is released instead of sent back into its operation");
	}
	Reset(4);
	{
		const Handle pod = Add(CPU, "CLASS_POWERUP_REPAIR", "ibpod", 70.0f, 30.0f);
		CpuTactics t; Prepare(t, CpuTactics::HARD, 2000);
		CpuTactics::Op op{}; op.team = CPU; op.numUnits = 1; op.units[0] = craft[0];
		world[craft[0]].health = 0.4f;
		t.Release(op, "test completed operation");
		Check(world[craft[0]].cmd == CMD_GO && DistanceXZ(world[craft[0]].where, world[pod].pos) < 1.0f,
			"ending an operation preserves repair trips for craft below half hull");
	}

	// The base builds its own service pod when none stands by it, as a
	// player's recycler does (Build, then CMD_DONE at the next second).
	Reset();
	{
		CpuTactics t;
		int turn = 2000;
		scrap[CPU] = 100;
		Prepare(t, CpuTactics::MEDIUM, turn);
		lastBuild.clear();
		t.HomePods(CPU);
		Check(lastBuild == "ibpod", "an idle recycler with the scrap builds a service pod");
		Check(t.m_PodDoneTurn[CPU] == turn + 1, "the start waits for the next second");
		world[recycler[CPU]].idle = true;
		t.m_Turn = turn + 1;
		t.HomePods(CPU);
		Check(world[recycler[CPU]].cmd == CMD_DONE, "and the recycler gets its CMD_DONE");
	}
	// Two pods by the base, as the engine names their class: no third (T-839:
	// a count by CLASS_SERVICEPOD saw none and built one a minute forever).
	Reset();
	{
		Add(CPU, "CLASS_POWERUP_SERVICE", "ibpod", 70.0f, 30.0f);
		Add(CPU, "CLASS_POWERUP_REPAIR", "ibpod", 60.0f, 40.0f);
		CpuTactics t;
		int turn = 2000;
		scrap[CPU] = 100;
		Prepare(t, CpuTactics::MEDIUM, turn);
		lastBuild.clear();
		t.HomePods(CPU);
		Check(lastBuild.empty(), "two pods by the base: the recycler builds no third");
	}

	// T-972b: an idle rig heals itself; building is the priority and is never
	// broken off just because the rig is hurt.
	Reset();
	{
		CpuTactics t;
		int turn = 3000;
		rig = Add(CPU, "CLASS_CONSTRUCTIONRIG", "ivcons", 30.0f, -30.0f);
		Add(CPU, "CLASS_EXTRACTOR", "ibscup", 400.0f, 300.0f);
		const Handle pod = Add(CPU, "CLASS_POWERUP_REPAIR", "ibpod", 70.0f, 30.0f);
		scrap[CPU] = 300;
		Prepare(t, CpuTactics::HARD, turn);
		world[rig].idle = true;
		world[rig].health = 0.2f;
		Tick(t, turn);
		Check(world[rig].cmd == CMD_GO && DistanceXZ(world[rig].where, world[pod].pos) < 1.0f,
			"a hurt idle rig drives itself to the repair pod");
	}
	Reset();
	{
		CpuTactics t;
		int turn = 3000;
		rig = Add(CPU, "CLASS_CONSTRUCTIONRIG", "ivcons", 30.0f, -30.0f);
		const Handle mine = Add(CPU, "CLASS_EXTRACTOR", "ibscup", 400.0f, 300.0f);
		const Handle pod = Add(CPU, "CLASS_POWERUP_REPAIR", "ibpod", 70.0f, 30.0f);
		scrap[CPU] = 300;
		Prepare(t, CpuTactics::HARD, turn);
		Check(t.StartTower(CPU, t.m_View[CPU]), "a tower op starts with a repair pod nearby");
		CpuTactics::Op *o = FirstOp(t, CpuTactics::OP_TOWER);
		Tick(t, turn);
		Check(o && o->stage == CpuTactics::ST_MOVE, "the rig is on its way to the site");
		const int savedStage = o->stage;
		const int savedBank = o->bank;
		world[rig].health = 0.2f;
		Tick(t, turn);
		Check(o && o->stage == savedStage && o->bank == savedBank &&
			DistanceXZ(world[rig].where, world[pod].pos) > 5.0f,
			"a rig with a build keeps building at low hull, it does not go to the pod");
		(void)mine;
	}

	// T-1030 (SRC-903): AI craft driving back to base/pod for repair or rearm
	// keep activating Portable Service Pod across the entire trip while charges
	// remain (stopping the trip early once restored), and skip immediately when
	// 0 charges remain.
	Reset(4);
	{
		const Handle pod = Add(CPU, "CLASS_POWERUP_SERVICE", "ibpod", 70.0f, 30.0f);
		CpuTactics t;
		int turn = 2000;
		scrap[CPU] = 100;
		now = 200.0f;
		vrv::pocket::Reset();
		vrv::combat::LastHits().clear();
		Prepare(t, CpuTactics::HARD, turn);
		Check(t.StartRaid(CPU, t.m_View[CPU]), "T-1030: raid starts");
		CpuTactics::Op *o = FirstOp(t, CpuTactics::OP_RAID);
		const Handle heavy = o ? o->units[0] : 0;
		Check(heavy != 0, "T-1030: raid has a craft");
		world[heavy].maxHealth = 4000;
		world[heavy].health = 0.15f; // 600 / 4000 HP
		vrv::combat::LastHits()[heavy].at = now - 2.0; // hit 2 s ago -> blocked initially
		Tick(t, turn);
		Check(!t.Owns(heavy) && world[heavy].cmd == CMD_GO && DistanceXZ(world[heavy].where, world[pod].pos) < 1.0f,
			"T-1030: recently hit hurt craft leaves raid to drive for service");
		Check(vrv::pocket::Of(heavy).charges == 2 && world[heavy].health < 0.20f,
			"T-1030: hit-blocked craft spends no charge while driving under fire");
		// 16 s later along the trip: hit block cleared -> Charge 1 fires (+1500 -> 2100/4000 = 52.5%).
		now += 16.0f;
		Tick(t, turn);
		Check(vrv::pocket::Of(heavy).charges == 1 && world[heavy].health > 0.50f && world[heavy].health < 0.55f,
			"T-1030: Charge 1 activates along the trip back to base once hit block ends");
		Check(world[heavy].cmd == CMD_GO, "T-1030: partially repaired heavy craft keeps driving toward base");
		// Still in cooldown 30 s later: no second use yet.
		vrv::pocket::Tick(vrv::pocket::Of(heavy), 30.0);
		now += 30.0f;
		Tick(t, turn);
		Check(vrv::pocket::Of(heavy).charges == 1 && world[heavy].cmd == CMD_GO,
			"T-1030: craft waits for 60 s cooldown before spending Charge 2");
		// 30 s more (60 s total cooldown): Charge 2 fires (+1500 -> 3600/4000 = 90%) -> restored -> trip stops!
		vrv::pocket::Tick(vrv::pocket::Of(heavy), 30.0);
		now += 30.0f;
		Tick(t, turn);
		Check(vrv::pocket::Of(heavy).charges == 0 && world[heavy].health >= 0.89f,
			"T-1030: Charge 2 activates later on the same trip back to base");
		Check(world[heavy].cmd == CMD_NONE, "T-1030: restored craft cancels its base-return trip early");

		// Native CMD_GET_REPAIR craft (unowned by any op, e.g. AIP unit) with
		// charges fires on its trip and cancels once restored.
		const Handle nat = Add(CPU, "CLASS_HOVER", "fvscout", 500.0f, 50.0f);
		notFree.push_back(nat);
		world[nat].maxHealth = 2000;
		world[nat].health = 0.25f; // 500/2000 -> +1500 = 2000/2000 = 100%
		world[nat].cmd = CMD_GET_REPAIR;
		world[nat].idle = false;
		vrv::pocket::Of(nat).charges = 1;
		vrv::pocket::Of(nat).cooldown = 0.0;
		now += 20.0f;
		Tick(t, turn);
		Check(vrv::pocket::Of(nat).charges == 0 && world[nat].health >= 0.99f && world[nat].cmd == CMD_NONE,
			"T-1030: native CMD_GET_REPAIR craft uses pocket charge on its way to base and cancels once restored");

		// Zero-charge craft on repair trip is skipped immediately without attempting.
		const Handle dry = Add(CPU, "CLASS_HOVER", "fvscout", 550.0f, 50.0f);
		notFree.push_back(dry);
		world[dry].maxHealth = 2000;
		world[dry].health = 0.20f;
		world[dry].cmd = CMD_GET_REPAIR;
		world[dry].idle = false;
		vrv::pocket::Of(dry).charges = 0;
		vrv::pocket::Of(dry).cooldown = 0.0;
		now += 20.0f;
		Tick(t, turn);
		Check(vrv::pocket::Of(dry).charges == 0 && vrv::pocket::Of(dry).cooldown == 0.0 &&
			world[dry].health < 0.25f && world[dry].cmd == CMD_GET_REPAIR,
			"T-1030: zero-charge craft on repair trip skips pocket service immediately");
		notFree.clear();
	}

	Reset();
	{
		CpuTactics t;
		Add(CPU, "CLASS_POWERUP_SERVICE", "ibpod", 70.0f, 30.0f);
		const Handle scout = craft.front();
		world[scout].maxAmmo = 3500.0f;
		world[scout].ammo = 0.99f;
		auto &pocket = vrv::pocket::Of(scout);
		pocket.charges = 0;
		pocket.cooldown = 15.0;
		Prepare(t, CpuTactics::HARD, 2000);
		t.PocketStock();
		Check(pocket.charges == 0, "an almost full ammo pool cannot restock portable pods");
		world[scout].ammo = 1.0f;
		t.PocketStock();
		Check(pocket.charges == 2 && pocket.cooldown == 15.0,
			"a Scout with full hull and 3500/3500 ammo restocks two charges without resetting cooldown");
	}

	// Save / load: the operations come back whole.
	Reset();
	{
		CpuTactics t;
		int turn = 2000;
		Prepare(t, CpuTactics::HARD, turn);
		t.StartRaid(CPU, t.m_View[CPU]);
		Tick(t, turn);
		stream.clear(); cursor = 0;
		Check(t.Save(), "the tactics block is written");
		CpuTactics u;
		Check(u.Load() && cursor == stream.size(), "and read back to the byte");
		Check(u.GetBrain() == CpuTactics::HARD && u.GetScrapLevel() == CpuTactics::SCRAP_NORMAL && u.IsConfigured(),
			"the brain and Computer Scrap travel with the game");
		Check(!memcmp(t.m_Ops, u.m_Ops, sizeof(t.m_Ops)), "every operation is restored");
		u.PostLoad();
		CpuTactics::Op *o = FirstOp(u, CpuTactics::OP_RAID);
		Check(o && o->units[0] == FirstOp(t, CpuTactics::OP_RAID)->units[0] + 1000, "unit handles are converted after loading");
		stream[0] ^= 0xFF; cursor = 0;
		CpuTactics bad;
		Check(!bad.Load(), "a damaged block is refused");
	}

	// A whole Hard game: patrols, an ambush and raids, and the same orders
	// on every run (lockstep).
	std::vector<std::string> first;
	for(int run = 0; run < 2; ++run)
	{
		Reset(14);
		// The second run enumerates the same world backwards: no gameplay
		// order may depend on the peer's object scan (T-945).
		reversedScan = (run == 1);
		CpuTactics t;
		t.Init();
		t.SetFreeCheck(FreeCheck, NULL);
		t.Configure(CpuTactics::HARD, CpuTactics::SCRAP_NORMAL);
		t.AddTeam(CPU);
		int turn = 0;
		int raids = 0, patrols = 0, ambushes = 0;
		for(int s = 0; s < 600; ++s)
		{
			Tick(t, turn);
			if((s % 3) == 0) Teleport();
			raids = std::max(raids, t.CountOps(CPU, CpuTactics::OP_RAID));
			patrols = std::max(patrols, t.CountOps(CPU, CpuTactics::OP_PATROL));
			ambushes = std::max(ambushes, t.CountOps(CPU, CpuTactics::OP_AMBUSH));
		}
		Check(patrols >= 1 && ambushes >= 1 && raids >= 1, "a Hard computer patrols, lays an ambush and raids");
		if(run == 0) first = orders;
		else Check(first == orders && !orders.empty(), "the same game gives the same orders with either scan order");
	}

	// Veteran retreat boost publication: CPU service trips (even with 0 pocket
	// charges) and ST_RETREAT operations publish their units to RetreatBoost.
	{
		Reset(6);
		CpuTactics t;
		int turn = 2000;
		Prepare(t, CpuTactics::HARD, turn);
		const Handle scout = craft[0];
		world[scout].pos = Vector(900.0f, 0.0f, 900.0f);
		world[scout].health = 0.25f;
		// Drain pocket charges to 0 to prove retreat boost does not require pocket charges.
		vrv::pocket::Of(scout).charges = 0;
		Tick(t, turn);
		Check(vrv::retreatboost::IsManagedRetreat(scout),
			"wounded CPU craft sent for service is published for veteran retreat boost even with 0 pocket charges");
		float gx = 0.0f, gz = 0.0f; bool hasGoal = false;
		Check(vrv::retreatboost::LookupManagedTrip(scout, gx, gz, hasGoal) && hasGoal,
			"CPU service retreat publishes a destination coordinate");
		// Once repaired above threshold, it drops out of the retreat boost set.
		world[scout].health = 1.0f;
		Tick(t, turn);
		Check(!vrv::retreatboost::IsManagedRetreat(scout),
			"repaired CPU craft leaves veteran retreat boost automatically");
		// Raid in ST_RETREAT publishes its units for veteran retreat boost.
		t.StartRaid(CPU, t.m_View[CPU]);
		CpuTactics::Op *raid = FirstOp(t, CpuTactics::OP_RAID);
		Check(raid != NULL && raid->numUnits > 0, "raid created for ST_RETREAT boost test");
		if(raid && raid->numUnits > 0)
		{
			const Handle raider = raid->units[0];
			raid->stage = CpuTactics::ST_RETREAT;
			world[raider].pos = Vector(1200.0f, 0.0f, 1200.0f);
			Tick(t, turn);
			Check(vrv::retreatboost::IsManagedRetreat(raider),
				"CPU raid unit in ST_RETREAT is published for veteran retreat boost");
		}
		// Critical-HP enemy craft attacking near base/no pods still retreats away and stays protected by IsRetreating
		{
			Reset(4);
			CpuTactics rt;
			int rturn = 2000;
			Prepare(rt, CpuTactics::HARD, rturn);
			const Handle woundedScout = craft[0];
			const Handle foe = Add(HUMAN, "CLASS_WINGMAN", "ivscout", 110.0f, 0.0f);
			world[woundedScout].pos = Vector(40.0f, 0.0f, 0.0f); // near CPU home (0,0) with no pods or bay
			world[woundedScout].health = 0.15f;
			world[woundedScout].cmd = CMD_ATTACK;
			world[woundedScout].who = foe;
			vrv::pocket::Of(woundedScout).charges = 0;
			Tick(rt, rturn);
			Check(world[woundedScout].cmd == CMD_GO && rt.IsRetreating(woundedScout) &&
				DistanceXZ(world[woundedScout].where, world[foe].pos) > DistanceXZ(world[woundedScout].pos, world[foe].pos) + 80.0f,
				"critical-HP enemy craft disengages away from attacker even near home with no pods or bay");
			// Simulated AIP/engine override back to CMD_ATTACK while still wounded is immediately pulled back into retreat
			world[woundedScout].cmd = CMD_ATTACK;
			world[woundedScout].who = foe;
			Tick(rt, rturn);
			Check(world[woundedScout].cmd == CMD_GO && rt.IsRetreating(woundedScout),
				"critical-HP retreating enemy craft resists AIP re-attack until healed above 55%");
			world[woundedScout].health = 0.70f;
			Tick(rt, rturn);
			Check(!rt.IsRetreating(woundedScout), "enemy craft exits IsRetreating once healed above 55%");
		}

		vrv::retreatboost::ClearManagedTrips();
	}

	// Scion Gun Spire mushroom expansion doctrine:
	// Enemy Scion prioritizes Gun Spires across the map (own pools with up to 2
	// spires, neutral pools, forward/flank lanes, and leapfrogging outward from
	// existing spires), runs up to 2 parallel builders, starts early before
	// Factory completion, trains a 2nd Builder when idle, and keeps spires as
	// first priority over constant raids.
	{
		Reset(6);
		AddOdf("fbrecy", "recycler", 0, true, NULL, { "ibpod", "fvcons" });
		world[recycler[CPU]].cfg = "fbrecy";
		const Handle rig1 = Add(CPU, "CLASS_CONSTRUCTIONRIG", "fvcons", 40.0f, 20.0f);
		const Handle rig2 = Add(CPU, "CLASS_CONSTRUCTIONRIG", "fvcons", 40.0f, -20.0f);
		Add(CPU, "CLASS_EXTRACTOR", "fbscup", 300.0f, 120.0f);
		Add(0, "CLASS_DEPOSIT", "nepgen", 620.0f, -150.0f); // neutral pool to lock down with a spire
		scrap[CPU] = 300;
		CpuTactics st;
		int sturn = 500; // 50s (< Hard startSeconds 75s, >= 37s early Scion spire start)
		Prepare(st, CpuTactics::HARD, sturn);
		Check(st.IsScionSpireTeam(CPU) && st.TowerLimit(CPU) == 24,
			"Scion CPU is recognized for expanded Gun Spire doctrine (Hard cap 24)");
		// Early Execute before startSeconds (and with no Factory!) still starts a Scion Gun Spire op!
		st.Execute(sturn, 10);
		Check(st.CountOps(CPU, CpuTactics::OP_TOWER) == 1 && st.CountOps(CPU, CpuTactics::OP_RAID) == 0,
			"Scion starts planting Gun Spires early before Factory and before raids unlock");
		// On Think() with 2 idle Builders, Scion launches 2 parallel spire ops to distinct sites!
		st.m_NextTower[CPU] = 0;
		st.m_NextThink[CPU] = 0;
		st.m_View[CPU].posture = 1; // even when ahead on Hard, Spires beat Raids!
		st.Think(CPU, st.m_View[CPU]);
		Check(st.CountOps(CPU, CpuTactics::OP_TOWER) == 2 && st.CountOps(CPU, CpuTactics::OP_RAID) == 0,
			"Scion prioritizes 2 parallel Gun Spire builders over raids even when ahead");
		CpuTactics::Op *opA = NULL, *opB = NULL;
		for(int i = 0; i < CpuTactics::MAX_OPS; ++i)
			if(st.m_Ops[i].type == CpuTactics::OP_TOWER)
				(opA ? opB : opA) = &st.m_Ops[i];
		Check(opA && opB && opA->rig != opB->rig &&
			DistanceXZ(Vector(opA->anchor[0], 0.0f, opA->anchor[1]), Vector(opB->anchor[0], 0.0f, opB->anchor[1])) >= 100.0f,
			"two parallel Scion spire ops use distinct builders and non-overlapping anchors");
		(void)rig1; (void)rig2;

		// Mushroom leapfrog & map-wide expansion even with zero pools: Scion still plants spires
		// forward from existing field spires across lanes instead of sitting idle.
		Reset(6);
		AddOdf("fbrecy", "recycler", 0, true, NULL, { "ibpod", "fvcons" });
		world[recycler[CPU]].cfg = "fbrecy";
		Add(CPU, "CLASS_CONSTRUCTIONRIG", "fvcons", 40.0f, 20.0f);
		const Handle existingSpire = Add(CPU, "CLASS_TURRET", "fbspir", 420.0f, 0.0f);
		scrap[CPU] = 200;
		CpuTactics mf;
		Prepare(mf, CpuTactics::MEDIUM, 3000);
		Check(mf.TowerLimit(CPU) == 12 && mf.StartTower(CPU, mf.m_View[CPU]),
			"Medium Scion expands Gun Spires forward across the map even without unguarded pools");
		CpuTactics::Op *leap = FirstOp(mf, CpuTactics::OP_TOWER);
		Check(leap && !strcmp(leap->queue[0], "fbspir") &&
			DistanceXZ(Vector(leap->anchor[0], 0.0f, leap->anchor[1]), world[existingSpire].pos) >= 110.0f &&
			DistanceXZ(Vector(leap->anchor[0], 0.0f, leap->anchor[1]), world[existingSpire].pos) <= 220.0f,
			"Scion leapfrogs its next Gun Spire outward inside overlapping cover of its field spire");

		// Idle Scion Matriarch trains a 2nd Builder when only 1 exists on Medium/Hard.
		Reset(4);
		AddOdf("fbrecy", "recycler", 0, true, NULL, { "ibpod", "fvcons" });
		world[recycler[CPU]].cfg = "fbrecy";
		Add(CPU, "CLASS_CONSTRUCTIONRIG", "fvcons", 40.0f, 20.0f);
		scrap[CPU] = 100;
		lastBuild.clear();
		CpuTactics mb;
		Prepare(mb, CpuTactics::MEDIUM, 1200);
		mb.HomePods(CPU);
		Check(lastBuild == "fvcons",
			"idle Scion Matriarch trains a 2nd Builder to sustain Gun Spire expansion");

		// Determinism check under reversed scan order for Scion spire selection.
		std::vector<std::string> scionFirst;
		for(int run = 0; run < 2; ++run)
		{
			Reset(6);
			reversedScan = (run == 1);
			AddOdf("fbrecy", "recycler", 0, true, NULL, { "ibpod", "fvcons" });
			world[recycler[CPU]].cfg = "fbrecy";
			Add(CPU, "CLASS_CONSTRUCTIONRIG", "fvcons", 40.0f, 20.0f);
			Add(CPU, "CLASS_TURRET", "fbspir", 420.0f, 0.0f);
			Add(0, "CLASS_DEPOSIT", "nepgen", 500.0f, 180.0f);
			Add(0, "CLASS_DEPOSIT", "nepgen", 500.0f, -180.0f);
			scrap[CPU] = 300;
			orders.clear();
			CpuTactics det;
			Prepare(det, CpuTactics::HARD, 3000);
			det.StartTower(CPU, det.m_View[CPU]);
			int dt = 3000;
			Tick(det, dt, 2);
			if(run == 0) scionFirst = orders;
			else Check(scionFirst == orders && !orders.empty(),
				"Scion Gun Spire expansion is bit-deterministic regardless of handle scan order");
		}
		reversedScan = false;
	}

	printf("%s: %d tactics checks, %d failures.\n", failures ? "FAIL" : "PASS", checks, failures);
	return failures ? 1 : 0;
}
