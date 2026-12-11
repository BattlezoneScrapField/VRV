#include "CpuTactics.h"
#include "MapUtils.h"
#include "BaseLayout.h"
#include "VrvLog.h"
#include "TacticsGoto.h"
#include "ServiceTrip.h"
#include "PocketService.h"
#include "CombatEvents.h"
#include "RetreatBoost.h"
#include "WorldObjectIndex.h"

#include <AiCmds.h>

#include <stdio.h>
#include <string.h>
#include <math.h>
#include <ctype.h>
#include <stdlib.h>
#include <initializer_list>
#include <vector>
#include <algorithm>
#include <cmath>

// Order priority of every tactics order: the team's AI leaves the unit to us
// until we give it back.
static const int kTACTICS_PRIORITY = 1;
// Base threatened: this many enemy combat craft this close to the base.
static const float kTHREAT_RANGE = 400.0f;
static const int kTHREAT_COUNT = 3;
// Raid targets this close to an enemy base belong to the base assault, not
// a raid (unless the enemy army is out, Hard).
static const float kBASE_KEEPOUT = 260.0f;
// Enemy combat craft this close to their own base mean the army is home.
static const float kARMY_HOME_RANGE = 450.0f;
// A gun tower within this range of a pool already guards it.
static const float kTOWER_GUARD = 120.0f;
// Enemy craft this close to a pool keep the constructor away; on its way it
// turns home when they outnumber its escorts this close to it.
static const float kTOWER_DANGER = 250.0f;
static const float kRIG_DANGER = 200.0f;
// A building that is not a tower goes on the side away from the enemy: at
// most this many 30-degree steps round from straight back (square to it).
static const int kREAR_SWING = 3;
// Free combat craft that ride with a constructor on its way: Easy one.
static const int kRIG_ESCORTS = 2;
// A unit is "ours" while its Go To is within this of the group's goal.
static const float kGOAL_SLACK = 40.0f;
// A craft under this hull or this much ammo leaves its operation for a
// service/ammo pod (else home), then comes back to the AIP idle.
// An idle construction rig below this hull drives itself to a repair pod.
// A rig with a build order is never interrupted, however hurt it is.
static const float kRIG_REPAIR_HEALTH = 0.50f;
static const float kSERVICE_HEALTH = 0.38f;
static const float kSERVICE_AMMO = 0.10f;
static const float kSERVICE_RANGE = 2000.0f;
// With no pod or bay to go to, a craft further than this from its base goes home.
static const float kSERVICE_HOME = 75.0f;
// Service and ammo pods this close to the base count as its own; the
// recycler keeps at most this many standing by it.
static const float kPOD_NEAR_BASE = 400.0f;
static const int kMAX_BASE_PODS = 2;

static const CpuTactics::Profile kProfiles[CpuTactics::NUM_BRAINS] = {
	// Easy: a small, late raid straight at the nearest economy target, one
	// patrol pair and one tower at a pool; no flanks, ambushes or retreats.
	{ 30, 360, 1, 2, 2, 300, 1, 2, 0, 0, 0, 0, 1, 240, 2, 0.00f, false, false, false, false, false, false, false },
	// Medium: flank raids, a patrol, an ambush, towers at its pools.
	{ 12, 180, 1, 2, 3, 150, 1, 2, 1, 2, 3, 300, 3, 180, 1, 0.30f, true, true, true, true, false, false, false },
	// Hard: earlier and more of everything, lures, forward towers, posture.
	{ 6, 75, 3, 2, 5, 60, 2, 2, 2, 2, 3, 120, 8, 150, 1, 0.40f, true, true, true, true, true, true, true },
};

// The share of a team's combat craft its operations may hold at once, by
// brain: the rest stay with the AIP for its own assaults.
static const float kHELD_SHARE[CpuTactics::NUM_BRAINS] = { 0.5f, 0.5f, 0.7f };

// Why a team builds no tower now (logged once each time it changes).
enum { WAIT_NONE = 0, WAIT_RIG, WAIT_ITEM, WAIT_SITE, NUM_WAITS };
static const char *const kWAIT_NAME[NUM_WAITS] = { "", "no idle constructor", "nothing it can build there yet (requirements)",
	"no free flat site at its pools" };

static const int kSCRAP_PER_MINUTE[CpuTactics::NUM_SCRAP_LEVELS] = { 0, 45, 90, 180, 360 };

static const char *const kOP_NAME[CpuTactics::NUM_OP_TYPES] = { "none", "raid", "patrol", "ambush", "tower" };

static bool IsClass(const char *ObjClass, const char *Name)
{
	return _stricmp(ObjClass, Name) == 0;
}

static Vector Pos(Handle h)
{
	Vector p(0.0f, 0.0f, 0.0f);
	GetPosition(h, p);
	return p;
}

static Vector Ground(float x, float z)
{
	return Vector(x, TerrainFindFloor(x, z), z);
}

const CpuTactics::Profile &CpuTactics::ProfileOf(int Brain)
{
	if(Brain < EASY)
		Brain = EASY;
	if(Brain > HARD)
		Brain = HARD;
	return kProfiles[Brain];
}

int CpuTactics::ScrapPerMinute(int Level)
{
	return ((Level >= 0) && (Level < NUM_SCRAP_LEVELS)) ? kSCRAP_PER_MINUTE[Level] : 0;
}

int CpuTactics::ScrapForTurn(int Level, int Turn, int TPS)
{
	if((TPS <= 0) || (Turn <= 0))
		return 0;
	const long long perMinute = ScrapPerMinute(Level);
	const long long turnsPerMinute = 60LL * TPS;
	return (int)((perMinute * Turn) / turnsPerMinute - (perMinute * (Turn - 1)) / turnsPerMinute);
}

CpuTactics::CpuTactics(void) : m_FreeCheck(NULL), m_FreeOwner(NULL), m_Things(NULL), m_NumThings(0), m_MaxThings(0)
{
	Init();
}

CpuTactics::~CpuTactics(void)
{
	delete[] m_Things;
}

void CpuTactics::Init(void)
{
	m_Turn = 0;
	m_TPS = 10;
	m_Configured = 0;
	m_Brain = MEDIUM;
	m_ScrapLevel = SCRAP_LEGACY;
	memset(m_TeamOn, 0, sizeof(m_TeamOn));
	memset(m_NextThink, 0, sizeof(m_NextThink));
	memset(m_NextRaid, 0, sizeof(m_NextRaid));
	memset(m_TowersBuilt, 0, sizeof(m_TowersBuilt));
	memset(m_NextTower, 0, sizeof(m_NextTower));
	memset(m_NextPod, 0, sizeof(m_NextPod));
	memset(m_PodDoneTurn, 0, sizeof(m_PodDoneTurn));
	memset(m_Round, 0, sizeof(m_Round));
	memset(m_Started, 0, sizeof(m_Started));
	memset(m_FailedSite, 0, sizeof(m_FailedSite));
	memset(m_FailedUntil, 0, sizeof(m_FailedUntil));
	memset(m_Built, 0, sizeof(m_Built));
	memset(m_Ops, 0, sizeof(m_Ops));
	memset(m_Waiting, 0, sizeof(m_Waiting));
	m_NumThings = 0;
	m_ScanTurn = -1;
	m_MinX = m_MinZ = -1.0e6f;
	m_MaxX = m_MaxZ = 1.0e6f;
	memset(m_View, 0, sizeof(m_View));
	m_ServiceTrips.clear();
	m_RetreatTrips.clear();
	vrv::retreatboost::ClearTacticsTrips();
}

void CpuTactics::Configure(int Brain, int ScrapLevel)
{
	m_Brain = (Brain < EASY) ? EASY : ((Brain > HARD) ? HARD : Brain);
	m_ScrapLevel = ((ScrapLevel >= SCRAP_NONE) && (ScrapLevel < NUM_SCRAP_LEVELS)) ? ScrapLevel : SCRAP_LEGACY;
	m_Configured = 1;
	static const char *const kBrainName[] = { "Easy", "Medium", "Hard" };
	VrvLog("Tactics: computer brain %s, computer scrap %d/min%s", kBrainName[m_Brain],
		ScrapPerMinute(m_ScrapLevel), (m_ScrapLevel == SCRAP_LEGACY) ? " (force-based)" : "");
}

void CpuTactics::AddTeam(int Team)
{
	if((Team > 0) && (Team < MAX_TEAMS))
		m_TeamOn[Team] = 1;
}

bool CpuTactics::Owns(Handle h) const
{
	if(h == 0)
		return false;
	for(int i = 0; i < MAX_OPS; ++i)
	{
		const Op &O = m_Ops[i];
		if(O.type == OP_NONE)
			continue;
		if(O.rig == h)
			return true;
		for(int k = 0; k < O.numUnits; ++k)
			if(O.units[k] == h)
				return true;
	}
	return false;
}

bool CpuTactics::IsRetreating(Handle h) const
{
	if((h == 0) || !IsAround(h) || !IsAlive2(h))
		return false;
	if(std::find(m_RetreatTrips.begin(), m_RetreatTrips.end(), h) == m_RetreatTrips.end())
		return false;
	return GetHealth(h) < 0.55f;
}

// Craft of Team in its operations now.
int CpuTactics::Held(int Team) const
{
	int n = 0;
	for(int i = 0; i < MAX_OPS; ++i)
		if((m_Ops[i].type != OP_NONE) && (m_Ops[i].team == Team))
			n += m_Ops[i].numUnits;
	return n;
}

int CpuTactics::CountOps(int Team, int Type) const
{
	int n = 0;
	for(int i = 0; i < MAX_OPS; ++i)
		if((m_Ops[i].type == Type) && (m_Ops[i].team == Team))
			++n;
	return n;
}

bool CpuTactics::Hostile(int Team, int Other) const
{
	return (Other > 0) && (Other != Team) && !IsTeamAllied(Team, Other);
}

// --------------------------------------------------------------------------
// Looking at the world

void CpuTactics::Scan(void)
{
	m_ScanTurn = m_Turn;
	// The playable area: the terrain, narrowed to edge_path when the map has one.
	float minX = GetTerrainMinX(), maxX = GetTerrainMaxX(), minZ = GetTerrainMinZ(), maxZ = GetTerrainMaxZ();
	size_t points = 0;
	GetPathPoints("edge_path", points, NULL);
	if((points >= 2) && (points <= 1024))
	{
		std::vector<float> xz(2 * points);
		if(GetPathPoints("edge_path", points, xz.data()))
		{
			float left = xz[0], right = xz[0], bottom = xz[1], top = xz[1];
			for(size_t i = 1; i < points; ++i)
			{
				if(xz[2 * i] < left) left = xz[2 * i];
				if(xz[2 * i] > right) right = xz[2 * i];
				if(xz[2 * i + 1] < bottom) bottom = xz[2 * i + 1];
				if(xz[2 * i + 1] > top) top = xz[2 * i + 1];
			}
			if((right > left) && (top > bottom))
			{
				if(left > minX) minX = left;
				if(right < maxX) maxX = right;
				if(bottom > minZ) minZ = bottom;
				if(top < maxZ) maxZ = top;
			}
		}
	}
	m_MinX = minX + 50.0f;
	m_MaxX = maxX - 50.0f;
	m_MinZ = minZ + 50.0f;
	m_MaxZ = maxZ - 50.0f;

	static std::vector<Handle> handles;
	m_NumThings = 0;
	if(!vrv::worldindex::CopyHandles(handles, [](size_t &c, Handle *p) { return GetAllGameObjectHandles(c, p); }))
		return;
	const size_t count = handles.size();
	if((int)count > m_MaxThings)
	{
		delete[] m_Things;
		m_MaxThings = (int)count + 64;
		m_Things = new Thing[m_MaxThings];
	}
	for(size_t i = 0; i < count; ++i)
	{
		const Handle h = handles[i];
		if((h == 0) || !IsAround(h))
			continue;
		char cls[64] = "";
		GetObjInfo(h, Get_GOClass, cls);
		Thing T;
		memset(&T, 0, sizeof(T));
		T.h = h;
		T.team = GetTeamNum(h);
		T.pos = Pos(h);
		T.health = GetHealth(h);
		if(!std::isfinite(T.pos.x)||!std::isfinite(T.pos.y)||!std::isfinite(T.pos.z)||!std::isfinite(T.health)) continue;
		char cfg[64] = "";
		const CachedODFInfo *info = (GetObjInfo(h, Get_CFG, cfg) && cfg[0]) ? GetCachedODFInfo(cfg) : NULL;
		T.odf = (info && info->exists) ? info->name : NULL;
		bool podAmmo = false, podRepair = false;
		if(IsClass(cls, "CLASS_DEPOSIT"))
			T.kind = K_POOL;
		// A neutral pod on the map serves anyone (T-846).
		else if((T.team <= 0) && !vrv::servicetrip::Serves(cls, podAmmo, podRepair))
			continue;
		else if(IsClass(cls, "CLASS_EXTRACTOR"))
		{
			T.kind = K_ECON;
			T.value = 10;
		}
		else if(IsClass(cls, "CLASS_SCAVENGER") || IsClass(cls, "CLASS_SCAVENGERH"))
		{
			// VSR scavengers deploy on a pool and stay scavengers: a deployed
			// one is the team's pool, as an extractor is.
			T.kind = K_ECON;
			T.value = 8;
			T.mobile = !IsDeployed(h);
		}
		else if(IsClass(cls, "CLASS_CONSTRUCTIONRIG") || IsClass(cls, "CLASS_CONSTRUCTIONRIGT"))
		{
			T.kind = K_ECON;
			T.value = 9;
			T.mobile = true;
			T.constructor = true;
		}
		else if(IsClass(cls, "CLASS_SERVICE") || IsClass(cls, "CLASS_SERVICEH"))
		{
			T.kind = K_ECON;
			T.value = 6;
			T.mobile = true;
		}
		// The engine's pod classes (ScriptUtils.h). The old names matched
		// nothing: HomePods saw 0 pods by the base and the recycler built one
		// a minute without end (T-839, gram 12.11.2026: 8 builds, all at 0).
		else if(IsClass(cls, "CLASS_POWERUP_SERVICE") || IsClass(cls, "CLASS_POWERUP_REPAIR") || IsClass(cls, "CLASS_POWERUP_RELOAD"))
			T.kind = K_POD;
		else if(IsClass(cls, "CLASS_TURRET"))
			T.kind = K_TOWER;
		else if(IsClass(cls, "CLASS_RECYCLER") || IsClass(cls, "CLASS_FACTORY") || IsClass(cls, "CLASS_RECYCLERVEHICLE"))
			T.kind = K_BASE;
		else if(IsClass(cls, "CLASS_WINGMAN") || IsClass(cls, "CLASS_HOVER") || IsClass(cls, "CLASS_ASSAULTTANK") ||
			IsClass(cls, "CLASS_ASSAULTHOVER") || IsClass(cls, "CLASS_WALKER") || IsClass(cls, "CLASS_MORPHTANK") ||
			IsClass(cls, "CLASS_ARTILLERY") || IsClass(cls, "CLASS_TURRETTANK"))
		{
			T.kind = K_COMBAT;
			const bool turret = IsClass(cls, "CLASS_TURRETTANK");
			const float speed = CraftSpeed(h);
			T.heavy = IsHeavyCraft(cls, speed);
			T.mobile = !turret;
			T.turret = turret;
			T.fast = !T.heavy && (speed >= 30.0f);
			T.raider = T.mobile && !IsClass(cls, "CLASS_ARTILLERY");
		}
		else if(IsBuilding(h))
		{
			T.kind = K_BUILDING;
			if(info && info->exists && (vrv::layout::BuildingRole(info->baseClassLabel) == vrv::layout::POWER))
			{
				T.kind = K_POWER;
				T.value = 7;
			}
		}
		else
			continue;
		if(T.kind!=K_POOL && T.health<=0.0f) continue;
		m_Things[m_NumThings++] = T;
	}
	// GetAllGameObjectHandles order is local to a peer/world. Snapshot order
	// breaks equal-score choices throughout raids, patrols and construction,
	// so normalize the captured world data once, without ranking by handles.
	std::sort(m_Things,m_Things+m_NumThings,[](const Thing& a,const Thing& b) {
		if(a.team!=b.team) return a.team<b.team;
		if(a.kind!=b.kind) return a.kind<b.kind;
		if(a.pos.x!=b.pos.x) return a.pos.x<b.pos.x;
		if(a.pos.z!=b.pos.z) return a.pos.z<b.pos.z;
		if(a.pos.y!=b.pos.y) return a.pos.y<b.pos.y;
		const int odf=strcmp(a.odf?a.odf:"",b.odf?b.odf:"");
		if(odf) return odf<0;
		if(a.health!=b.health) return a.health<b.health;
		if(a.value!=b.value) return a.value<b.value;
		if(a.mobile!=b.mobile) return a.mobile<b.mobile;
		if(a.fast!=b.fast) return a.fast<b.fast;
		if(a.heavy!=b.heavy) return a.heavy<b.heavy;
		if(a.constructor!=b.constructor) return a.constructor<b.constructor;
		if(a.raider!=b.raider) return a.raider<b.raider;
		if(a.turret!=b.turret) return a.turret<b.turret;
		// Every field above can tie: two identical craft at one place. The
		// shared object sequence then decides, so equal-score picks match on
		// every peer (T-945).
		if(a.h!=b.h) {
			const unsigned sa=static_cast<unsigned>(a.h)&0xfffffu, sb=static_cast<unsigned>(b.h)&0xfffffu;
			if(sa!=sb) return sa<sb;
			return a.h<b.h;
		}
		return false;
	});
}

void CpuTactics::BuildView(int Team, TeamView &V) const
{
	memset(&V, 0, sizeof(V));
	V.active = true;
	Handle home = GetObjectByTeamSlot(Team, DLL_TEAM_SLOT_RECYCLER);
	if((home == 0) || !IsAround(home))
		home = GetObjectByTeamSlot(Team, DLL_TEAM_SLOT_FACTORY);
	if((home != 0) && IsAround(home))
	{
		V.hasHome = true;
		V.home = Pos(home);
	}
	// The nearest hostile base: its recycler or factory, else any base object.
	float nearest = 1.0e30f;
	for(int t = 1; t < MAX_TEAMS; ++t)
	{
		if(!Hostile(Team, t))
			continue;
		for(int slot : { DLL_TEAM_SLOT_RECYCLER, DLL_TEAM_SLOT_FACTORY })
		{
			const Handle b = GetObjectByTeamSlot(t, slot);
			if((b == 0) || !IsAround(b) || !IsAlive2(b))
				continue;
			const Vector p = Pos(b);
			const float d = V.hasHome ? DistanceXZ(V.home, p) : 0.0f;
			if(d < nearest)
			{
				nearest = d;
				V.enemyHome = p;
				V.hasEnemy = true;
			}
		}
	}
	for(int i = 0; i < m_NumThings; ++i)
	{
		const Thing &T = m_Things[i];
		if(T.kind != K_COMBAT)
			continue;
		if(T.team == Team)
			++V.ownCombat;
		else if(Hostile(Team, T.team))
		{
			++V.enemyCombat;
			if(V.hasHome && (DistanceXZ(T.pos, V.home) < kTHREAT_RANGE))
				++V.enemyCombatAtHome; // reused below as "at our home"
		}
	}
	V.threatened = V.hasHome && (V.enemyCombatAtHome >= kTHREAT_COUNT);
	// Now: the enemy craft at the enemy's own base.
	V.enemyCombatAtHome = 0;
	if(V.hasEnemy)
		for(int i = 0; i < m_NumThings; ++i)
		{
			const Thing &T = m_Things[i];
			if((T.kind == K_COMBAT) && Hostile(Team, T.team) && (DistanceXZ(T.pos, V.enemyHome) < kARMY_HOME_RANGE))
				++V.enemyCombatAtHome;
		}
	if(V.hasHome && V.hasEnemy)
	{
		const float dx = V.enemyHome.x - V.home.x, dz = V.enemyHome.z - V.home.z;
		V.enemyDistance = sqrtf(dx * dx + dz * dz);
		V.dir = (V.enemyDistance > 1.0f) ? Vector(dx / V.enemyDistance, 0.0f, dz / V.enemyDistance) : Vector(0.0f, 0.0f, 1.0f);
	}
	else
		V.dir = Vector(0.0f, 0.0f, 1.0f);
	V.side = Vector(-V.dir.z, 0.0f, V.dir.x);
	V.posture = 0;
	if(ProfileOf(m_Brain).posture)
	{
		const float ratio = (float)V.ownCombat / (float)((V.enemyCombat > 0) ? V.enemyCombat : 1);
		V.posture = (ratio < 0.6f) ? -1 : ((ratio > 1.5f) ? 1 : 0);
	}
}

void CpuTactics::Look(int Team, int &Posture, bool &Threatened)
{
	Posture = 0;
	Threatened = false;
	if((Team <= 0) || (Team >= MAX_TEAMS))
		return;
	Scan();
	TeamView V;
	BuildView(Team, V);
	Posture = V.posture;
	Threatened = V.threatened;
}

int CpuTactics::HostileCombatNear(int Team, const Vector &Where, float Range) const
{
	int n = 0;
	for(int i = 0; i < m_NumThings; ++i)
	{
		const Thing &T = m_Things[i];
		if((T.kind == K_COMBAT) && Hostile(Team, T.team) && (DistanceXZ(T.pos, Where) < Range))
			++n;
	}
	return n;
}

int CpuTactics::DefenceAt(int Team, const Vector &Where, float Range) const
{
	int n = 0;
	for(int i = 0; i < m_NumThings; ++i)
	{
		const Thing &T = m_Things[i];
		if(!Hostile(Team, T.team) || (DistanceXZ(T.pos, Where) >= Range))
			continue;
		// A turret dug in by its target is worth two craft, a gun tower three.
		if(T.kind == K_COMBAT)
			n += T.turret ? 2 : 1;
		else if(T.kind == K_TOWER)
			n += 3;
	}
	return n;
}

Handle CpuTactics::NearestHostile(int Team, const Vector &Where, float Range, bool CombatOnly) const
{
	// Ranked like the engine's target hook: combat units and gun towers first,
	// then mobile support (scavengers, constructors, service trucks), then
	// static economy and buildings. Distance only breaks a tie inside a tier.
	Handle best = 0;
	float bestDistance = Range;
	int bestTier = 3;
	for(int i = 0; i < m_NumThings; ++i)
	{
		const Thing &T = m_Things[i];
		if(!Hostile(Team, T.team) || !IsAround(T.h))
			continue;
		int tier;
		if((T.kind == K_COMBAT) || (T.kind == K_TOWER))
			tier = 0;
		else if(CombatOnly)
			continue;
		else if((T.kind == K_ECON) && T.mobile)
			tier = 1;
		else if((T.kind == K_ECON) || (T.kind == K_BUILDING) || (T.kind == K_POWER) || (T.kind == K_BASE))
			tier = 2;
		else
			continue;
		const float d = DistanceXZ(T.pos, Where);
		if(d >= Range)
			continue;
		if((tier < bestTier) || ((tier == bestTier) && (d < bestDistance)))
		{
			bestDistance = d;
			bestTier = tier;
			best = T.h;
		}
	}
	return best;
}

bool CpuTactics::Harassed(Handle h) const
{
	const float shot = GetLastEnemyShot(h);
	return (shot > 0.0f) && ((GetTime() - shot) < 30.0f);
}

bool CpuTactics::GroundFor(const Vector &Want, Vector &Out, float Margin) const
{
	float x = Want.x, z = Want.z;
	if(x < m_MinX + Margin) x = m_MinX + Margin;
	if(x > m_MaxX - Margin) x = m_MaxX - Margin;
	if(z < m_MinZ + Margin) z = m_MinZ + Margin;
	if(z > m_MaxZ - Margin) z = m_MaxZ - Margin;
	Out = SafeGroundNear(x, z, 45.0f);
	if((Out.x < m_MinX) || (Out.x > m_MaxX) || (Out.z < m_MinZ) || (Out.z > m_MaxZ))
		return false;
	Out.y = TerrainFindFloor(Out.x, Out.z);
	return IsFlatGround(Out.x, Out.z);
}

bool CpuTactics::FreeUnit(const Thing &T, int Team) const
{
	if((T.team != Team) || (T.kind != K_COMBAT) || !T.mobile || (T.health < 0.6f))
		return false;
	if((GetMaxAmmo(T.h) > 0.0f) && (GetAmmo(T.h) <= kSERVICE_AMMO))
		return false;
	if(!IsAround(T.h) || !IsAlive2(T.h) || IsPlayer(T.h) || Owns(T.h))
		return false;
	if((m_FreeCheck != NULL) && !m_FreeCheck(m_FreeOwner, T.h))
		return false;
	const int command = GetCurrentCommand(T.h);
	// The engine plan can park a craft on a look-at for good (T-943):
	// IsIdle() is false under any command, so such a craft would belong to
	// neither layer. A look is no duty the tactics must not break.
	return IsIdle(T.h) || (command == CMD_NONE) || (command == CMD_LOOK_AT);
}

// Free craft of Team for an operation of Type, best first: fast light craft
// for raids and patrols, heavy ones for ambushes, the nearest to the base.
int CpuTactics::Candidates(int Team, const TeamView &V, int Type, Handle *Out, int Max) const
{
	struct Pick { Handle h; float score; };
	std::vector<Pick> picks;
	const bool picky = m_Brain > EASY;
	for(int i = 0; i < m_NumThings; ++i)
	{
		const Thing &T = m_Things[i];
		if(!FreeUnit(T, Team))
			continue;
		if((Type == OP_RAID) && !T.raider)
			continue;
		float score = V.hasHome ? DistanceXZ(T.pos, V.home) : 0.0f;
		if(picky && (Type == OP_RAID) && T.fast)
			score -= 1000.0f;
		if(picky && (Type == OP_RAID) && T.heavy)
			score += 1000.0f;
		if(picky && (Type == OP_AMBUSH) && T.heavy)
			score -= 1000.0f;
		Pick p = { T.h, score };
		picks.push_back(p);
	}
	// Stable insertion sort: equal scores keep the canonical snapshot order.
	for(size_t i = 1; i < picks.size(); ++i)
	{
		Pick p = picks[i];
		size_t j = i;
		while((j > 0) && (picks[j - 1].score > p.score))
		{
			picks[j] = picks[j - 1];
			--j;
		}
		picks[j] = p;
	}
	int n = 0;
	for(size_t i = 0; (i < picks.size()) && (n < Max); ++i)
		Out[n++] = picks[i].h;
	return n;
}

// --------------------------------------------------------------------------
// Choosing operations

CpuTactics::Op *CpuTactics::NewOp(int Type, int Team)
{
	for(int i = 0; i < MAX_OPS; ++i)
		if(m_Ops[i].type == OP_NONE)
		{
			Op &O = m_Ops[i];
			memset(&O, 0, sizeof(O));
			O.type = Type;
			O.team = Team;
			O.startTurn = m_Turn;
			O.stageTurn = m_Turn;
			O.lastContact = m_Turn;
			return &O;
		}
	return NULL;
}

Handle CpuTactics::PickRaidTarget(int Team, const TeamView &V, const Vector &From, float MaxRange, bool Near) const
{
	const Profile &P = ProfileOf(m_Brain);
	// Hard: with the enemy army out of its base, the base economy is fair game.
	const bool baseOpen = P.posture && V.hasEnemy && (V.enemyCombatAtHome <= 1);
	Handle best = 0;
	float bestScore = -1.0e30f;
	for(int i = 0; i < m_NumThings; ++i)
	{
		const Thing &T = m_Things[i];
		if(!Hostile(Team, T.team) || !((T.kind == K_ECON) || (T.kind == K_POWER)) || !IsAround(T.h) || !IsAlive2(T.h))
			continue;
		if((T.pos.x < m_MinX) || (T.pos.x > m_MaxX) || (T.pos.z < m_MinZ) || (T.pos.z > m_MaxZ))
			continue;
		const float distance = DistanceXZ(From, T.pos);
		if(distance > MaxRange)
			continue;
		// A raid was wiped out there lately: left alone for a while.
		if(SiteFailed(Team, T.pos))
			continue;
		if(!baseOpen)
		{
			bool atBase = false;
			for(int k = 0; (k < m_NumThings) && !atBase; ++k)
				atBase = (m_Things[k].kind == K_BASE) && (m_Things[k].team == T.team) && (DistanceXZ(m_Things[k].pos, T.pos) < kBASE_KEEPOUT);
			if(atBase)
				continue;
		}
		float score;
		if(!P.smartTargets)
			score = -distance;
		else
		{
			const int defence = DefenceAt(Team, T.pos, 220.0f);
			// Hard may still take a single guard on the back foot; lower brains
			// only go where nobody stands.
			if((V.posture < 0) && (defence > (P.lure ? 1 : 0)))
				continue;
			if(defence >= P.raidSize)
				continue; // more guards than a raid can take on: the AIP's assault
			int claims = 0;
			for(int o = 0; o < MAX_OPS; ++o)
				if((m_Ops[o].type == OP_RAID) && (m_Ops[o].team == Team) && (m_Ops[o].target == T.h))
					++claims;
			const float travel = Near ? distance : (V.hasHome ? DistanceXZ(V.home, T.pos) : distance);
			// Hard presses the advantage: a guarded target is worth the trip
			// when the team is ahead, and claims still steer the second raid.
			const float defenceWeight = P.lure ? ((V.posture > 0) ? 80.0f : 120.0f) : 120.0f;
			score = (float)T.value * 100.0f - travel * 0.08f - (float)defence * defenceWeight - (float)claims * 300.0f;
		}
		if(score > bestScore)
		{
			bestScore = score;
			best = T.h;
		}
	}
	return best;
}

// The team's base stands once it has a factory; five minutes after the
// brain's start it counts as standing anyway (a team that lost its factory
// early, or a race whose AIP builds none). Once true it stays true.
bool CpuTactics::BaseStands(int Team)
{
	if(m_Started[Team])
		return true;
	const Handle factory = GetObjectByTeamSlot(Team, DLL_TEAM_SLOT_FACTORY);
	const bool built = (factory != 0) && IsAround(factory) && IsAlive2(factory);
	if(!built && (m_Turn < (ProfileOf(m_Brain).startSeconds + 300) * m_TPS))
		return false;
	m_Started[Team] = 1;
	const int seconds = m_Turn / m_TPS;
	VrvLog("Tactics: team %d %s at %d:%02d, its own operations begin", Team, built ? "has its factory" : "waited long enough for a factory",
		seconds / 60, seconds % 60);
	return true;
}

void CpuTactics::Think(int Team, const TeamView &V)
{
	const Profile &P = ProfileOf(m_Brain);
	if(!V.hasHome)
		return;
	// The base is attacked: groups out in the field come home.
	if(V.threatened)
	{
		if(P.recall)
			for(int i = 0; i < MAX_OPS; ++i)
			{
				Op &O = m_Ops[i];
				if((O.team != Team) || (O.type == OP_NONE) || (O.type == OP_TOWER))
					continue;
				if(O.type == OP_RAID)
				{
					if(O.stage != ST_RETREAT)
					{
						VrvLog("Tactics: team %d raid called home, the base is attacked", Team);
						O.step = 2; // no lure on the way home
						SetStage(O, ST_RETREAT);
					}
					continue;
				}
				// Patrols and ambushes fall on the attackers and are given back.
				const Handle threat = NearestHostile(Team, V.home, kTHREAT_RANGE + 100.0f, true);
				for(int k = 0; k < O.numUnits; ++k)
					if((threat != 0) && IsAround(O.units[k]) && !IsPlayer(O.units[k]))
						Attack(O.units[k], threat, 0);
				O.numUnits = 0; // released with the attack order standing
				VrvLog("Tactics: team %d %s joins the base defence", Team, kOP_NAME[O.type]);
				memset(&O, 0, sizeof(O));
			}
		return;
	}
	const bool scion = IsScionSpireTeam(Team);
	if(scion)
	{
		bool startedAny = false;
		const int maxOps = (m_Brain >= MEDIUM) ? 2 : 1;
		for(int k = 0; k < maxOps; ++k)
		{
			if(!StartTower(Team, V))
				break;
			startedAny = true;
		}
		if(startedAny)
			return;
	}
	else if(StartTower(Team, V))
		return;
	if((V.posture < 0) && StartAmbush(Team, V))
		return;
	// Ahead on Hard: keep the pressure on. A raid that can start comes first,
	// else the usual turn between raids, patrols and ambushes.
	if(!scion && P.lure && (V.posture > 0) && StartRaid(Team, V))
		return;
	// Raid, patrol and ambush take turns at being considered first, so the
	// few free craft early on do not always end up in the same job.
	const int first = m_Round[Team];
	m_Round[Team] = (first + 1) % 3;
	for(int k = 0; k < 3; ++k)
	{
		const int which = (first + k) % 3;
		if((which == 0) && StartRaid(Team, V))
			return;
		if((which == 1) && StartPatrol(Team, V))
			return;
		if((which == 2) && StartAmbush(Team, V))
			return;
	}
}

bool CpuTactics::StartRaid(int Team, const TeamView &V)
{
	const Profile &P = ProfileOf(m_Brain);
	const bool scion = IsScionSpireTeam(Team);
	int raidMax = P.raidMax + ((V.posture > 0) ? 1 : 0);
	int homeKeep = P.homeKeep;
	if(scion && ((CountOps(Team, OP_TOWER) > 0) || (FieldTowersStanding(Team, V) * 2 < TowerLimit(Team))))
	{
		// Scion prioritizes creeping Gun Spires first, keeping escorts ready
		// instead of draining all craft into constant raids.
		if(raidMax > 1)
			--raidMax;
		++homeKeep;
	}
	if((raidMax <= 0) || (m_Turn < m_NextRaid[Team]) || (CountOps(Team, OP_RAID) >= raidMax))
		return false;
	const Handle target = PickRaidTarget(Team, V, V.home, 3000.0f, false);
	if(target == 0)
		return false;
	// As many craft as are free, raidMin..raidSize, with the home guard kept.
	Handle units[2 * MAX_OP_UNITS];
	const int found = Candidates(Team, V, OP_RAID, units, MAX_OP_UNITS + homeKeep);
	int size = found - homeKeep;
	if(size > P.raidSize)
		size = P.raidSize;
	if(size > MAX_OP_UNITS)
		size = MAX_OP_UNITS;
	const int share = (int)(kHELD_SHARE[m_Brain] * (float)V.ownCombat) - Held(Team);
	if(size > share)
		size = share;
	if(size < P.raidMin)
		return false;
	Op *O = NewOp(OP_RAID, Team);
	if(O == NULL)
		return false;
	const Vector at = Pos(target);
	float dx = at.x - V.home.x, dz = at.z - V.home.z;
	const float d = sqrtf(dx * dx + dz * dz);
	dx = (d > 1.0f) ? dx / d : V.dir.x;
	dz = (d > 1.0f) ? dz / d : V.dir.z;
	const Vector side(-dz, 0.0f, dx);
	// The two flank approaches. Hard sends the raid in as two prongs, one on
	// each side, so the target is hit from two directions instead of one line.
	const Vector left(at.x - dx * 200.0f + side.x * 240.0f, 0.0f, at.z - dz * 200.0f + side.z * 240.0f);
	const Vector right(at.x - dx * 200.0f - side.x * 240.0f, 0.0f, at.z - dz * 200.0f - side.z * 240.0f);
	// The flank with fewer enemies; a tie by the synced random draw.
	int s = 1;
	if(P.flank)
	{
		const int na = HostileCombatNear(Team, left, 260.0f), nb = HostileCombatNear(Team, right, 260.0f);
		s = (na < nb) ? 1 : ((nb < na) ? -1 : ((GetRandomFloat(1.0f) < 0.5f) ? 1 : -1));
	}
	Vector flank(at.x - dx * 140.0f, at.y, at.z - dz * 140.0f);
	bool haveFlank = false;
	for(int attempt = 0; (attempt < 2) && P.flank && !haveFlank; ++attempt)
	{
		const float k = (attempt == 0) ? (float)s : (float)-s;
		haveFlank = GroundFor(Vector(at.x - dx * 190.0f + side.x * 230.0f * k, 0.0f, at.z - dz * 190.0f + side.z * 230.0f * k), flank, 30.0f);
		if(haveFlank)
			s = (int)k;
	}
	if(!haveFlank)
		GroundFor(Vector(at.x - dx * 140.0f, 0.0f, at.z - dz * 140.0f), flank, 30.0f);
	Vector rally(V.home);
	if(!GroundFor(Vector(V.home.x + dx * 90.0f + side.x * 130.0f * s, 0.0f, V.home.z + dz * 90.0f + side.z * 130.0f * s), rally, 30.0f))
		rally = Ground(V.home.x + dx * 60.0f, V.home.z + dz * 60.0f);
	O->target = target;
	O->side = s;
	O->size = size;
	O->flank[0] = flank.x;
	O->flank[1] = flank.z;
	O->rally[0] = rally.x;
	O->rally[1] = rally.z;
	// Hard: two prongs on opposite flanks, three craft or more. The patrol
	// waypoint array carries them (numPoints is otherwise unused by raids).
	if(P.lure && (size >= 3))
	{
		Vector a, b;
		if(GroundFor(left, a, 30.0f) && GroundFor(right, b, 30.0f) && (DistanceXZ(a, b) > 120.0f))
		{
			O->numPoints = 2;
			O->points[0] = a.x;
			O->points[1] = a.z;
			O->points[2] = b.x;
			O->points[3] = b.z;
		}
	}
	for(int k = 0; k < size; ++k)
		O->units[O->numUnits++] = units[k];
	SetStage(*O, P.flank ? ST_GATHER : ST_MOVE);
	int cooldown = P.raidCooldown;
	if(V.posture > 0)
		cooldown /= 2;
	else if(V.posture < 0)
		cooldown *= 2;
	m_NextRaid[Team] = m_Turn + cooldown * m_TPS;
	char odf[64] = "";
	GetObjInfo(target, Get_CFG, odf);
	VrvLog("Tactics: team %d raid, %d craft on %s %d at (%.0f, %.0f) %s%s", Team, size, odf, target, at.x, at.z,
		P.flank ? ((s > 0) ? "round the left flank" : "round the right flank") : "straight in",
		(O->numPoints == 2) ? " in two prongs" : "");
	return true;
}

bool CpuTactics::StartPatrol(int Team, const TeamView &V)
{
	const Profile &P = ProfileOf(m_Brain);
	if((P.patrolMax <= 0) || (CountOps(Team, OP_PATROL) >= P.patrolMax))
		return false;
	Handle units[2 * MAX_OP_UNITS];
	const int size = (P.patrolSize < MAX_OP_UNITS) ? P.patrolSize : MAX_OP_UNITS;
	if(Candidates(Team, V, OP_PATROL, units, size + P.homeKeep) < size + P.homeKeep)
		return false;
	// Leave the trap its craft: once an ambush is due, a patrol stops short of
	// the share so the ambush can still start when its time comes.
	const int trap = ((P.ambushMax > 0) && (m_Turn >= P.ambushStart * m_TPS) && V.hasEnemy &&
		(CountOps(Team, OP_AMBUSH) < P.ambushMax)) ? P.ambushMin : 0;
	if(Held(Team) + size + trap > (int)(kHELD_SHARE[m_Brain] * (float)V.ownCombat))
		return false;
	// Waypoints: an attacked pool first, then the pools nearest the enemy,
	// then a point in front of the base.
	float points[2 * MAX_POINTS];
	int numPoints = 0;
	// A failed ground probe still consumes its candidate. Tying this to the
	// accepted waypoint count retries the same rejected pool forever.
	std::vector<bool> considered(m_NumThings, false);
	for(int pass = 0; (pass < 2) && (numPoints < MAX_POINTS - 1); ++pass)
	{
		while(numPoints < MAX_POINTS - 1)
		{
			Handle best = 0;
			int bestIndex = -1;
			float bestScore = 1.0e30f;
			for(int i = 0; i < m_NumThings; ++i)
			{
				const Thing &T = m_Things[i];
				if((T.team != Team) || (T.kind != K_ECON) || T.mobile)
					continue;
				if((pass == 0) && !Harassed(T.h))
					continue;
				if(considered[i])
					continue;
				const float score = V.hasEnemy ? DistanceXZ(T.pos, V.enemyHome) : DistanceXZ(T.pos, V.home);
				if(score < bestScore)
				{
					bestScore = score;
					best = T.h;
					bestIndex = i;
				}
			}
			if(best == 0)
				break;
			considered[bestIndex] = true;
			const Vector p = Pos(best);
			Vector g;
			if(GroundFor(Vector(p.x + V.dir.x * 40.0f, 0.0f, p.z + V.dir.z * 40.0f), g, 30.0f))
			{
				points[2 * numPoints + 0] = g.x;
				points[2 * numPoints + 1] = g.z;
				++numPoints;
			}
			if(pass == 0)
				break; // one attacked pool leads
		}
	}
	if(V.hasEnemy && (numPoints < MAX_POINTS))
	{
		const float reach = (0.35f * V.enemyDistance < 450.0f) ? 0.35f * V.enemyDistance : 450.0f;
		Vector g;
		if(GroundFor(Vector(V.home.x + V.dir.x * reach, 0.0f, V.home.z + V.dir.z * reach), g, 30.0f))
		{
			points[2 * numPoints + 0] = g.x;
			points[2 * numPoints + 1] = g.z;
			++numPoints;
		}
	}
	for(int s = -1; (s <= 1) && (numPoints < 2); s += 2)
	{
		Vector g;
		if(GroundFor(Vector(V.home.x + V.side.x * 160.0f * s, 0.0f, V.home.z + V.side.z * 160.0f * s), g, 30.0f))
		{
			points[2 * numPoints + 0] = g.x;
			points[2 * numPoints + 1] = g.z;
			++numPoints;
		}
	}
	if(numPoints < 2)
		return false;
	Op *O = NewOp(OP_PATROL, Team);
	if(O == NULL)
		return false;
	O->numPoints = numPoints;
	memcpy(O->points, points, sizeof(float) * 2 * numPoints);
	O->size = size;
	for(int k = 0; k < size; ++k)
		O->units[O->numUnits++] = units[k];
	SetStage(*O, ST_MOVE);
	VrvLog("Tactics: team %d patrol, %d craft over %d points, first (%.0f, %.0f)", Team, size, numPoints, points[0], points[1]);
	return true;
}

bool CpuTactics::StartAmbush(int Team, const TeamView &V)
{
	const Profile &P = ProfileOf(m_Brain);
	const int existing = CountOps(Team, OP_AMBUSH);
	if((P.ambushMax <= 0) || (existing >= P.ambushMax) || (m_Turn < P.ambushStart * m_TPS) || !V.hasEnemy)
		return false;
	Vector site(0.0f, 0.0f, 0.0f);
	bool haveSite = false;
	// Hard sets wider traps, so the group catches the column, not one scout.
	const float lateral = ((existing % 2) ? -1.0f : 1.0f) * (P.lure ? 130.0f : 75.0f);
	// On the enemy's way in, still on our half of the map.
	{
		const float fraction = (existing == 0) ? 0.42f : 0.30f;
		const float along = fraction * V.enemyDistance;
		haveSite = GroundFor(Vector(V.home.x + V.dir.x * along + V.side.x * lateral, 0.0f,
			V.home.z + V.dir.z * along + V.side.z * lateral), site, 40.0f);
	}
	// Hard, second ambush: beside the pool nearest the enemy.
	if(P.forwardTowers && (existing > 0))
	{
		Handle front = 0;
		float best = 1.0e30f;
		for(int i = 0; i < m_NumThings; ++i)
		{
			const Thing &T = m_Things[i];
			if((T.team == Team) && (T.kind == K_ECON) && !T.mobile && (DistanceXZ(T.pos, V.enemyHome) < best))
			{
				best = DistanceXZ(T.pos, V.enemyHome);
				front = T.h;
			}
		}
		if(front != 0)
		{
			const Vector p = Pos(front);
			Vector g;
			if(GroundFor(Vector(p.x + V.side.x * lateral, 0.0f, p.z + V.side.z * lateral), g, 40.0f))
			{
				site = g;
				haveSite = true;
			}
		}
	}
	if(!haveSite || (DistanceXZ(site, V.enemyHome) < 380.0f) || (HostileCombatNear(Team, site, 200.0f) > 0))
		return false;
	for(int i = 0; i < MAX_OPS; ++i)
		if((m_Ops[i].type == OP_AMBUSH) && (m_Ops[i].team == Team) &&
			(DistanceXZ(site, Vector(m_Ops[i].site[0], 0.0f, m_Ops[i].site[1])) < 150.0f))
			return false;
	Handle units[2 * MAX_OP_UNITS];
	int size = Candidates(Team, V, OP_AMBUSH, units, MAX_OP_UNITS + P.homeKeep) - P.homeKeep;
	if(size > P.ambushSize)
		size = P.ambushSize;
	if(size > MAX_OP_UNITS)
		size = MAX_OP_UNITS;
	const int share = (int)(kHELD_SHARE[m_Brain] * (float)V.ownCombat) - Held(Team);
	if(size > share)
		size = share;
	if(size < P.ambushMin)
		return false;
	Op *O = NewOp(OP_AMBUSH, Team);
	if(O == NULL)
		return false;
	O->site[0] = site.x;
	O->site[1] = site.z;
	O->size = size;
	for(int k = 0; k < size; ++k)
		O->units[O->numUnits++] = units[k];
	SetStage(*O, ST_MOVE);
	VrvLog("Tactics: team %d ambush, %d craft wait at (%.0f, %.0f)", Team, size, site.x, site.z);
	return true;
}

bool CpuTactics::TeamProvides(int Team, const char *Name) const
{
	if((Name == NULL) || (Name[0] == '\0'))
		return true;
	const size_t length = strlen(Name);
	for(int i = 0; i < m_NumThings; ++i)
	{
		const Thing &T = m_Things[i];
		if((T.team != Team) || (T.odf == NULL))
			continue;
		if(_strnicmp(T.odf, Name, length) == 0)
			return true;
		const CachedODFInfo *info = GetCachedODFInfo(T.odf);
		if(info == NULL)
			continue;
		for(int p = 0; p < info->numProvides; ++p)
			if(_stricmp(info->provides[p], Name) == 0)
				return true;
	}
	return false;
}

static const CachedODFInfo *RigInfo(Handle Rig)
{
	char cfg[64] = "";
	if(!GetObjInfo(Rig, Get_CFG, cfg) || !cfg[0])
		return NULL;
	const CachedODFInfo *rig = GetCachedODFInfo(cfg);
	return (rig && rig->exists) ? rig : NULL;
}

static bool Provides(const CachedODFInfo *Item, const char *Name)
{
	if(_strnicmp(Item->name, Name, strlen(Name)) == 0)
		return true;
	for(int p = 0; p < Item->numProvides; ++p)
		if(_stricmp(Item->provides[p], Name) == 0)
			return true;
	return false;
}

static bool IsLabel(const char *Label, std::initializer_list<const char *> Names)
{
	for(const char *n : Names)
		if(_stricmp(Label, n) == 0)
			return true;
	return false;
}

// Buildings derived from PoweredBuilding (docs ODF.md, class trees).
static bool PoweredClass(const char *Label)
{
	return IsLabel(Label, { "powered", "armory", "barracks", "bomberbay", "commbunker", "commtower", "factory", "jammer",
		"sensor", "shieldtower", "supplydepot", "techcenter", "teleportal" });
}

// A building's buildRequire, or with Support its buildSupport: 'N' anywhere,
// 'F' flat ground, 'A' beside a building that supports 'A' (an ISDF gun
// tower beside a relay bunker or another tower), 'B' beside a base building
// (an ISDF power plant). From its ODF, else the engine's default for its
// class (docs ODF.md, buildRequire / buildSupport).
static char PlaceRule(const char *ODF, bool Support)
{
	char value[16] = "";
	if(GetODFStringInherited(ODF, "GameObjectClass", Support ? "buildSupport" : "buildRequire", value, sizeof(value)) && value[0])
		return (char)toupper((unsigned char)value[0]);
	const CachedODFInfo *info = GetCachedODFInfo(ODF);
	const char *c = (info && info->exists) ? info->baseClassLabel : "";
	if(IsLabel(c, { "turret", "teleportal" }))
		return 'A';
	if(Support)
		return IsLabel(c, { "commbunker", "sensor" }) ? 'A' :
			((IsLabel(c, { "commtower", "powerplant", "recycler" }) || PoweredClass(c)) ? 'B' : 'N');
	if(IsLabel(c, { "building", "commbunker", "sensor", "recycler" }))
		return 'F';
	if(IsLabel(c, { "powerlung" }))
		return 'N';
	return (IsLabel(c, { "commtower", "powerplant", "silo" }) || PoweredClass(c)) ? 'B' : 'F';
}

// The power a building uses from its team's supply (a plant adds to it:
// negative). From its ODF, else the engine's default for its class.
static int PowerCost(const char *ODF)
{
	char value[16] = "";
	if(GetODFStringInherited(ODF, "GameObjectClass", "powerCost", value, sizeof(value)) && value[0])
		return atoi(value);
	const CachedODFInfo *info = GetCachedODFInfo(ODF);
	const char *c = (info && info->exists) ? info->baseClassLabel : "";
	if(IsLabel(c, { "powerplant" }))
		return -3;
	if(IsLabel(c, { "powerlung" }))
		return -1;
	return (IsLabel(c, { "turret" }) || PoweredClass(c)) ? 1 : 0;
}

// The constructor's own build item for Role: the cheapest, or on Strong the
// dearest. With Met, only one whose requirements the team meets. The team
// saves up for it, and the scrap of a computer team goes past its storage
// (seen in play: 80 scrap at a storage of 60), so storage limits nothing.
bool CpuTactics::PickBuild(int Team, Handle Rig, int Role, bool Strong, char *Out, size_t OutSize, bool Met) const
{
	const CachedODFInfo *rig = RigInfo(Rig);
	if(rig == NULL)
		return false;
	int bestCost = -1;
	for(int b = 0; b < 10; ++b)
	{
		if(!rig->buildItems[b][0])
			continue;
		const CachedODFInfo *item = GetCachedODFInfo(rig->buildItems[b]);
		if((item == NULL) || !item->exists || !item->isBuilding || (item->scrapCost <= 0))
			continue;
		if((int)vrv::layout::BuildingRole(item->baseClassLabel) != Role)
			continue;
		if((Role == vrv::layout::DEFENSE) && (_stricmp(item->baseClassLabel, "turret") != 0))
			continue;
		bool met = true;
		for(int r = 0; Met && (r < item->numReqs) && met; ++r)
			met = TeamProvides(Team, item->reqs[r]);
		if(!met)
			continue;
		const bool better = (bestCost < 0) || (Strong ? (item->scrapCost > bestCost) : (item->scrapCost < bestCost));
		if(better)
		{
			bestCost = item->scrapCost;
			strcpy_s(Out, OutSize, item->name);
		}
	}
	return bestCost > 0;
}

// The constructor's build item that gives the team Name, a requirement it
// lacks; when that item lacks one of its own, the item for that instead
// (two levels down): the relay bunker an ISDF gun tower needs, or the power
// plant the bunker needs.
bool CpuTactics::PickProvider(int Team, Handle Rig, const char *Name, int Depth, char *Out, size_t OutSize) const
{
	const CachedODFInfo *rig = RigInfo(Rig);
	if((rig == NULL) || (Depth > 2))
		return false;
	for(int c = 0; c < 10; ++c)
	{
		const CachedODFInfo *give = rig->buildItems[c][0] ? GetCachedODFInfo(rig->buildItems[c]) : NULL;
		if((give == NULL) || !give->exists || !give->isBuilding || (give->scrapCost <= 0) ||
			!Provides(give, Name))
			continue;
		for(int q = 0; q < give->numReqs; ++q)
			if(!TeamProvides(Team, give->reqs[q]))
				return PickProvider(Team, Rig, give->reqs[q], Depth + 1, Out, OutSize);
		strcpy_s(Out, OutSize, give->name);
		return true;
	}
	return false;
}

// The cheapest building of the constructor that a tower of Rule may stand
// beside, and that goes on flat ground itself: a relay bunker for an ISDF
// gun tower ('A'), a power generator for a Hadean spike ('B').
bool CpuTactics::PickSupport(int Team, Handle Rig, char Rule, char *Out, size_t OutSize) const
{
	const CachedODFInfo *rig = RigInfo(Rig);
	if(rig == NULL)
		return false;
	int bestCost = -1;
	for(int b = 0; b < 10; ++b)
	{
		const CachedODFInfo *item = rig->buildItems[b][0] ? GetCachedODFInfo(rig->buildItems[b]) : NULL;
		if((item == NULL) || !item->exists || !item->isBuilding || (item->scrapCost <= 0) ||
			!_stricmp(item->baseClassLabel, "turret"))
			continue;
		const char rule = PlaceRule(item->name, false);
		if((PlaceRule(item->name, true) != Rule) || ((rule != 'F') && (rule != 'N')))
			continue;
		bool met = true;
		for(int r = 0; (r < item->numReqs) && met; ++r)
			met = TeamProvides(Team, item->reqs[r]);
		if(met && ((bestCost < 0) || (item->scrapCost < bestCost)))
		{
			bestCost = item->scrapCost;
			strcpy_s(Out, OutSize, item->name);
		}
	}
	return bestCost > 0;
}

// The constructor's towers, the dearest first
// on Strong, else the cheapest first.
int CpuTactics::TowerChoices(int Team, Handle Rig, bool Strong, char Out[][32], int Max) const
{
	const CachedODFInfo *rig = RigInfo(Rig);
	if(rig == NULL)
		return 0;
	int costs[10];
	int n = 0;
	for(int b = 0; (b < 10) && (n < Max); ++b)
	{
		const CachedODFInfo *item = rig->buildItems[b][0] ? GetCachedODFInfo(rig->buildItems[b]) : NULL;
		if((item == NULL) || !item->exists || !item->isBuilding || (item->scrapCost <= 0) ||
			_stricmp(item->baseClassLabel, "turret"))
			continue;
		// Insertion by cost; equal costs keep the constructor's order.
		int k = n;
		while((k > 0) && (Strong ? (costs[k - 1] < item->scrapCost) : (costs[k - 1] > item->scrapCost)))
		{
			costs[k] = costs[k - 1];
			strcpy_s(Out[k], 32, Out[k - 1]);
			--k;
		}
		costs[k] = item->scrapCost;
		strcpy_s(Out[k], 32, item->name);
		++n;
	}
	return n;
}

bool CpuTactics::SiteFailed(int Team, const Vector &Where) const
{
	for(int f = 0; f < MAX_FAILED_SITES; ++f)
		if((m_FailedUntil[Team][f] > m_Turn) &&
			(DistanceXZ(Where, Vector(m_FailedSite[Team][2 * f], 0.0f, m_FailedSite[Team][2 * f + 1])) < 20.0f))
			return true;
	return false;
}

void CpuTactics::FailSite(int Team, const Vector &Where)
{
	int slot = 0;
	for(int f = 1; f < MAX_FAILED_SITES; ++f)
		if(m_FailedUntil[Team][f] < m_FailedUntil[Team][slot])
			slot = f;
	m_FailedSite[Team][2 * slot] = Where.x;
	m_FailedSite[Team][2 * slot + 1] = Where.z;
	m_FailedUntil[Team][slot] = m_Turn + 240 * m_TPS;
}

// A spot on a ring round Center, the side toward Toward first: inside the
// map, flat, not a spot that failed lately, and at least Clear from every
// object but the one at Center. MaxSwing (30-degree steps, 6 the whole ring)
// keeps it within that many steps of Toward; a narrower swing tries each
// direction at every radius before the next direction, so the building goes
// further out rather than round to the other side.
bool CpuTactics::RingSite(int Team, const Vector &Center, const Vector &Toward, const float *Radii, int NumRadii, float Clear,
	Vector &Out, int MaxSwing) const
{
	const float heading = atan2f(Toward.z, Toward.x);
	const bool sideFirst = MaxSwing < 6;
	const int directions = sideFirst ? 1 + 2 * MaxSwing : 12;
	for(int outer = 0; outer < (sideFirst ? directions : NumRadii); ++outer)
		for(int inner = 0; inner < (sideFirst ? NumRadii : directions); ++inner)
		{
			const int k = sideFirst ? outer : inner, r = sideFirst ? inner : outer;
			const float step = (float)((k + 1) / 2) * 0.5235988f * ((k % 2) ? 1.0f : -1.0f);
			const float a = heading + step;
			const Vector p = Ground(Center.x + cosf(a) * Radii[r], Center.z + sinf(a) * Radii[r]);
			if((p.x < m_MinX) || (p.x > m_MaxX) || (p.z < m_MinZ) || (p.z > m_MaxZ))
				continue;
			if(!IsFlatGround(p.x, p.z) || (BuildingFootprintDelta(p.x, p.z, 16.0f) > 1.25f) || SiteFailed(Team, p))
				continue;
			bool clear = true;
			for(int i = 0; (i < m_NumThings) && clear; ++i)
				clear = (DistanceXZ(m_Things[i].pos, Center) < 1.0f) || (DistanceXZ(m_Things[i].pos, p) >= Clear);
			if(!clear)
				continue;
			Out = p;
			return true;
		}
	return false;
}

// A foundation on flat ground near Anchor, toward Toward first.
bool CpuTactics::BuildingSite(int Team, const Vector &Anchor, const Vector &Toward, Vector &Out, int MaxSwing) const
{
	static const float radii[] = { 40.0f, 55.0f, 70.0f, 90.0f };
	return RingSite(Team, Anchor, Toward, radii, 4, 30.0f, Out, MaxSwing);
}

// The team's building or tower nearest Where, within Range, that lets Rule
// buildings ('A' or 'B') stand beside it.
bool CpuTactics::SupportNear(int Team, const Vector &Where, char Rule, float Range, Vector &Out) const
{
	float best = Range;
	bool found = false;
	for(int i = 0; i < m_NumThings; ++i)
	{
		const Thing &T = m_Things[i];
		if((T.team != Team) || (T.odf == NULL) || T.mobile ||
			!((T.kind == K_TOWER) || (T.kind == K_BUILDING) || (T.kind == K_POWER) || (T.kind == K_BASE)))
			continue;
		const float d = DistanceXZ(T.pos, Where);
		if((d >= best) || (PlaceRule(T.odf, true) != Rule))
			continue;
		best = d;
		Out = T.pos;
		found = true;
	}
	return found;
}

// Where a building of a tower op goes, by the building's own rule: beside a
// building that supports it ('A' or 'B'), near the anchor or, for one built
// at home, near the base; else on flat ground by the anchor or at home.
bool CpuTactics::PlaceFor(int Team, const TeamView &V, const char *ODF, const Vector &Anchor, bool Home, Vector &Out) const
{
	const Vector toward = V.hasEnemy ? Vector(V.enemyHome.x - Anchor.x, 0.0f, V.enemyHome.z - Anchor.z) : V.dir;
	const Vector back(-V.dir.x, 0.0f, -V.dir.z);
	// A tower faces the enemy. Everything else (a plant, a relay bunker, a
	// generator) keeps to the side away from it, at most square to it, behind
	// the tower it serves (seen in play: plants out in front of the base).
	const CachedODFInfo *info = GetCachedODFInfo(ODF);
	const bool tower = (info != NULL) && info->exists && IsLabel(info->baseClassLabel, { "turret" });
	const Vector side = tower ? toward : Vector(-toward.x, 0.0f, -toward.z);
	const int swing = tower ? 6 : kREAR_SWING;
	const char rule = PlaceRule(ODF, false);
	if((rule == 'A') || (rule == 'B'))
	{
		// Outside the support building's concrete pad (ibcbun ~30 m wide, collisionRadius 11 +
		// ibgtow 11 => 26+ m) while staying inside BZCC's adjacent build-support radius.
		static const float field[] = { 28.0f, 32.0f, 38.0f, 44.0f };
		static const float base[] = { 30.0f, 36.0f, 42.0f, 50.0f };
		Vector support;
		if(Home)
			return V.hasHome && SupportNear(Team, V.home, rule, 250.0f, support) &&
				RingSite(Team, support, back, base, 4, 18.0f, Out, kREAR_SWING);
		return SupportNear(Team, Anchor, rule, 120.0f, support) && RingSite(Team, support, side, field, 4, 20.0f, Out, swing);
	}
	if(!Home && tower && (rule == 'F'))
	{
		// Self-standing turrets (e.g. Scion Gun Spires) can plant tightly on
		// open forward spots and pool edges without needing a relay bunker.
		static const float spireRadii[] = { 16.0f, 32.0f, 48.0f, 68.0f, 90.0f };
		return RingSite(Team, Anchor, side, spireRadii, 5, 24.0f, Out, swing);
	}
	return Home ? (V.hasHome && BuildingSite(Team, V.home, back, Out, kREAR_SWING)) : BuildingSite(Team, Anchor, side, Out, swing);
}

// Scion computer teams ('f' race prefix: fbrecy/fvrecy/fbkiln/fbforg) make
// self-powered Gun Spires (fbspir*) their first priority across the map.
bool CpuTactics::IsScionSpireTeam(int Team) const
{
	if((Team <= 0) || (Team >= MAX_TEAMS))
		return false;
	const auto isScionBaseHandle = [](Handle h) -> bool {
		if((h == 0) || !IsAround(h) || !IsAlive2(h))
			return false;
		char cfg[64] = "";
		return GetObjInfo(h, Get_CFG, cfg) && ((cfg[0] == 'f') || (cfg[0] == 'F'));
	};
	if(isScionBaseHandle(GetObjectByTeamSlot(Team, DLL_TEAM_SLOT_RECYCLER)) ||
		isScionBaseHandle(GetObjectByTeamSlot(Team, DLL_TEAM_SLOT_FACTORY)))
		return true;
	for(int i = 0; i < m_NumThings; ++i)
	{
		const Thing &T = m_Things[i];
		if((T.team == Team) && (T.kind == K_BASE) && (T.odf != NULL) && ((T.odf[0] == 'f') || (T.odf[0] == 'F')))
			return true;
	}
	return false;
}

int CpuTactics::TowerLimit(int Team) const
{
	if(IsScionSpireTeam(Team))
	{
		static const int kScionMax[NUM_BRAINS] = { 4, 12, 24 };
		const int b = (m_Brain < EASY) ? EASY : ((m_Brain > HARD) ? HARD : m_Brain);
		return kScionMax[b];
	}
	return ProfileOf(m_Brain).towerMax;
}

int CpuTactics::FieldTowersStanding(int Team, const TeamView &V) const
{
	if(!IsScionSpireTeam(Team))
		return TowersStanding(Team);
	int n = 0;
	for(int i = 0; i < m_NumThings; ++i)
	{
		const Thing &T = m_Things[i];
		if((T.team != Team) || (T.kind != K_TOWER))
			continue;
		if(V.hasHome && (DistanceXZ(T.pos, V.home) < 120.0f))
			continue;
		++n;
	}
	return n;
}

// The towers the team built that still stand.
int CpuTactics::TowersStanding(int Team) const
{
	int n = 0;
	for(int k = 0; k < MAX_BUILT_KEPT; ++k)
	{
		const Handle h = m_Built[Team][k];
		char cls[64] = "";
		if((h != 0) && IsAround(h) && IsAlive2(h) && (GetTeamNum(h) == Team) && GetObjInfo(h, Get_GOClass, cls) &&
			IsClass(cls, "CLASS_TURRET"))
			++n;
	}
	return n;
}

// The power the team's own tactics buildings give, less what they use: the
// towers and bunkers never take power from the AIP's base.
int CpuTactics::PowerCredit(int Team) const
{
	int credit = 0;
	for(int k = 0; k < MAX_BUILT_KEPT; ++k)
	{
		const Handle h = m_Built[Team][k];
		char cfg[64] = "";
		if((h != 0) && IsAround(h) && IsAlive2(h) && (GetTeamNum(h) == Team) && GetObjInfo(h, Get_CFG, cfg) && cfg[0])
			credit -= PowerCost(cfg);
	}
	return credit;
}

// Remembers a building the team's tactics put up, in the slot of one that
// fell (or the first), so a lost tower is built again.
void CpuTactics::KeepBuilt(int Team, Handle h)
{
	int slot = 0;
	for(int k = 0; k < MAX_BUILT_KEPT; ++k)
	{
		const Handle old = m_Built[Team][k];
		if((old == 0) || !IsAround(old) || !IsAlive2(old) || (GetTeamNum(old) != Team))
		{
			slot = k;
			break;
		}
	}
	m_Built[Team][slot] = h;
}

// The team puts its scrap aside for the building, up to Cost: whatever it
// has now, so the AIP cannot spend it first. It is the team's own income.
void CpuTactics::SaveUp(Op &O, int Cost)
{
	const int want = Cost - O.bank;
	const int have = GetScrap(O.team);
	const int take = (want < have) ? want : have;
	if(take <= 0)
		return;
	SetScrap(O.team, have - take);
	O.bank += take;
}

// Hands Amount of the savings back to the team. Whatever the team's scrap
// does not take (should the engine cap it at its storage) stays saved.
void CpuTactics::Refund(Op &O, int Amount)
{
	if(Amount > O.bank)
		Amount = O.bank;
	if(Amount <= 0)
		return;
	const int have = GetScrap(O.team);
	SetScrap(O.team, have + Amount);
	const int taken = GetScrap(O.team) - have;
	O.bank -= (taken < 0) ? 0 : ((taken > Amount) ? Amount : taken);
}

void CpuTactics::Waiting(int Team, int Why)
{
	if(m_Waiting[Team] == Why)
		return;
	m_Waiting[Team] = Why;
	if(Why != WAIT_NONE)
		VrvLog("Tactics: team %d builds no tower yet: %s", Team, kWAIT_NAME[Why]);
}

bool CpuTactics::StartTower(int Team, const TeamView &V)
{
	const Profile &P = ProfileOf(m_Brain);
	const bool scion = IsScionSpireTeam(Team);
	const int towerMax = TowerLimit(Team);
	const int maxTowerOps = (scion && (m_Brain >= MEDIUM)) ? 2 : 1;
	const int activeTowerOps = CountOps(Team, OP_TOWER);
	const int standing = FieldTowersStanding(Team, V);
	if((towerMax <= 0) || (!scion && (m_Turn < m_NextTower[Team])) || (scion && (activeTowerOps == 0) && (m_Turn < m_NextTower[Team])) ||
		(activeTowerOps >= maxTowerOps) || (standing + activeTowerOps >= towerMax))
		return false;
	// An idle constructor of the team.
	const float minRigHealth = scion ? 0.40f : 0.50f;
	Handle rig = 0;
	for(int i = 0; (i < m_NumThings) && (rig == 0); ++i)
	{
		const Thing &T = m_Things[i];
		if((T.team == Team) && T.constructor && (T.health >= minRigHealth) && IsAround(T.h) && !IsPlayer(T.h) && !Owns(T.h) &&
			(IsIdle(T.h) || (GetCurrentCommand(T.h) == CMD_NONE)))
			rig = T.h;
	}
	if(rig == 0)
	{
		Waiting(Team, WAIT_RIG);
		return false;
	}
	m_NextTower[Team] = m_Turn + (scion ? 8 : 30) * m_TPS;
	const auto hasActiveTowerOpNear = [&](const Vector &Where, float Range) -> bool {
		for(int k = 0; k < MAX_OPS; ++k)
		{
			const Op &O = m_Ops[k];
			if((O.type != OP_TOWER) || (O.team != Team))
				continue;
			if((DistanceXZ(Vector(O.anchor[0], 0.0f, O.anchor[1]), Where) < Range) ||
				(DistanceXZ(Vector(O.site[0], 0.0f, O.site[1]), Where) < Range))
				return true;
		}
		return false;
	};
	const auto countTowersOrOpsNear = [&](const Vector &Where, float Range) -> int {
		int count = 0;
		for(int k = 0; k < m_NumThings; ++k)
			if((m_Things[k].team == Team) && (m_Things[k].kind == K_TOWER) && (DistanceXZ(m_Things[k].pos, Where) < Range))
				++count;
		for(int k = 0; k < MAX_OPS; ++k)
		{
			const Op &O = m_Ops[k];
			if((O.type != OP_TOWER) || (O.team != Team))
				continue;
			if((DistanceXZ(Vector(O.anchor[0], 0.0f, O.anchor[1]), Where) < Range) ||
				(DistanceXZ(Vector(O.site[0], 0.0f, O.site[1]), Where) < Range))
				++count;
		}
		return count;
	};
	// Anchors: pools of the team without a tower, the nearest to its base
	// first, so its towers spread out from home; on Hard then a point further
	// forward, still on its own half. For Scion, aggressively expand Gun Spires
	// like mushrooms across own pools (up to 2 spires), neutral pools, forward
	// lanes/flanks, and leapfrogging outward from existing field spires.
	static const int kMAX_ANCHORS = 24;
	Vector anchors[kMAX_ANCHORS];
	int numAnchors = 0;
	const auto addAnchorUnique = [&](const Vector &Spot, float MinGap, int InsertAt) -> bool {
		if(numAnchors >= kMAX_ANCHORS)
			return false;
		for(int a = 0; a < numAnchors; ++a)
			if(DistanceXZ(Spot, anchors[a]) < MinGap)
				return false;
		if((InsertAt < 0) || (InsertAt > numAnchors))
			InsertAt = numAnchors;
		for(int m = numAnchors; m > InsertAt; --m)
			anchors[m] = anchors[m - 1];
		anchors[InsertAt] = Spot;
		++numAnchors;
		return true;
	};
	{
		Handle used[12] = {};
		int usedCount = 0;
		const int maxPoolAnchors = scion ? 8 : 6;
		const int maxSpirePasses = (scion && (m_Brain >= MEDIUM)) ? 2 : 1;
		for(int pass = 0; (pass < maxSpirePasses) && (numAnchors < maxPoolAnchors); ++pass)
		{
			while(numAnchors < maxPoolAnchors)
			{
				Handle best = 0;
				float bestScore = 1.0e30f;
				for(int i = 0; i < m_NumThings; ++i)
				{
					const Thing &T = m_Things[i];
					if((T.team != Team) || (T.kind != K_ECON) || T.mobile)
						continue;
					bool taken = false;
					for(int k = 0; k < usedCount; ++k)
						taken = taken || (used[k] == T.h);
					if(taken)
						continue;
					if(hasActiveTowerOpNear(T.pos, kTOWER_GUARD))
						continue;
					const int nearby = countTowersOrOpsNear(T.pos, kTOWER_GUARD);
					if(nearby > pass)
						continue;
					const bool tooCloseEnemy = V.hasEnemy && (scion && (m_Brain == HARD)
						? (DistanceXZ(T.pos, V.enemyHome) < 340.0f)
						: (DistanceXZ(T.pos, V.enemyHome) < DistanceXZ(T.pos, V.home)));
					if(tooCloseEnemy || Harassed(T.h) || (HostileCombatNear(Team, T.pos, kTOWER_DANGER) > 0))
						continue;
					const float score = DistanceXZ(T.pos, V.home);
					if(score < bestScore)
					{
						bestScore = score;
						best = T.h;
					}
				}
				if(best == 0)
					break;
				if(usedCount < 12)
					used[usedCount++] = best;
				addAnchorUnique(Pos(best), (pass == 0) ? 40.0f : 1.0f, -1);
			}
		}
	}
	// Finish any already-built field relay bunker ('commbunker' outside home base)
	// that still has no gun tower beside it, before starting new forward bunkers.
	for(int i = 0; (i < m_NumThings) && (numAnchors < kMAX_ANCHORS); ++i)
	{
		const Thing &T = m_Things[i];
		if((T.team != Team) || (T.odf == NULL) || T.mobile || (T.kind != K_BUILDING))
			continue;
		const CachedODFInfo *bInfo = GetCachedODFInfo(T.odf);
		if((bInfo == NULL) || !bInfo->exists || !IsLabel(bInfo->baseClassLabel, { "commbunker" }))
			continue;
		if(V.hasHome && (DistanceXZ(T.pos, V.home) < 120.0f))
			continue;
		if(Harassed(T.h) || (HostileCombatNear(Team, T.pos, kTOWER_DANGER) > 0))
			continue;
		if(countTowersOrOpsNear(T.pos, 100.0f) > 0)
			continue;
		// Put orphaned field bunkers at the front of the list so they get towers first.
		addAnchorUnique(T.pos, 120.0f, 0);
	}
	if(scion && V.hasEnemy)
	{
		// Scion mushroom doctrine: claim neutral/unoccupied scrap pools, leapfrog
		// outward from existing field spires with overlapping 210 m fire coverage,
		// and blanket forward + flank lanes across the map.
		const float minEnemyGap = (m_Brain == HARD) ? 310.0f : 360.0f;
		const float spireGap = 115.0f;
		int insertFront = (numAnchors > 0) ? 1 : 0;

		// 1. Neutral/unclaimed scrap pools (K_POOL) to lock down map economy early.
		{
			Handle usedPools[6] = {};
			int usedCount = 0;
			const int maxNeutral = (m_Brain == EASY) ? 1 : ((m_Brain == MEDIUM) ? 3 : 5);
			const int maxPerPool = (m_Brain == HARD) ? 2 : 1;
			while((usedCount < maxNeutral) && (numAnchors < kMAX_ANCHORS))
			{
				Handle best = 0;
				float bestScore = 1.0e30f;
				for(int i = 0; i < m_NumThings; ++i)
				{
					const Thing &T = m_Things[i];
					if(T.kind != K_POOL)
						continue;
					bool taken = false;
					for(int k = 0; k < usedCount; ++k)
						taken = taken || (usedPools[k] == T.h);
					if(taken)
						continue;
					const float dHome = DistanceXZ(T.pos, V.home);
					const float dEnemy = DistanceXZ(T.pos, V.enemyHome);
					if((dEnemy <= minEnemyGap) || ((m_Brain < HARD) && (dEnemy + 160.0f < dHome)))
						continue;
					if(HostileCombatNear(Team, T.pos, kTOWER_DANGER) > 0)
						continue;
					if(countTowersOrOpsNear(T.pos, kTOWER_GUARD) >= maxPerPool)
						continue;
					if(dHome < bestScore)
					{
						bestScore = dHome;
						best = T.h;
					}
				}
				if(best == 0)
					break;
				usedPools[usedCount++] = best;
				if(addAnchorUnique(Pos(best), spireGap, insertFront))
					++insertFront;
			}
		}

		// 2. Mushroom leapfrog outward from existing field spires so new spires
		//    grow inside the 210 m cover of older spires and creep across the map.
		if(m_Brain >= MEDIUM)
		{
			Vector hops[16];
			float hopDist[16];
			int numHops = 0;
			const float step = 150.0f;
			static const float kAngles[3] = { 0.0f, 0.733038f, -0.733038f }; // 0, +42, -42 deg
			for(int i = 0; i < m_NumThings; ++i)
			{
				const Thing &T = m_Things[i];
				if((T.team != Team) || (T.kind != K_TOWER) || (DistanceXZ(T.pos, V.home) < 130.0f))
					continue;
				float dx = V.enemyHome.x - T.pos.x, dz = V.enemyHome.z - T.pos.z;
				const float d = sqrtf(dx * dx + dz * dz);
				if(d <= minEnemyGap + 80.0f)
					continue;
				dx /= d; dz /= d;
				for(int a = 0; a < 3; ++a)
				{
					const float ca = cosf(kAngles[a]), sa = sinf(kAngles[a]);
					const float rx = dx * ca - dz * sa, rz = dx * sa + dz * ca;
					const Vector want(T.pos.x + rx * step, 0.0f, T.pos.z + rz * step);
					Vector g;
					if(!GroundFor(want, g, 50.0f))
						continue;
					if((DistanceXZ(g, V.enemyHome) <= minEnemyGap) || (HostileCombatNear(Team, g, kTOWER_DANGER) > 0))
						continue;
					if(countTowersOrOpsNear(g, spireGap) > 0)
						continue;
					bool dup = false;
					for(int h = 0; (h < numHops) && !dup; ++h)
						dup = (DistanceXZ(g, hops[h]) < spireGap);
					if(dup)
						continue;
					const float dh = DistanceXZ(g, V.home);
					int pos = numHops;
					if(numHops < 16)
						++numHops;
					else if(dh >= hopDist[15])
						continue;
					else
						pos = 15;
					while((pos > 0) && (dh < hopDist[pos - 1]))
					{
						hops[pos] = hops[pos - 1];
						hopDist[pos] = hopDist[pos - 1];
						--pos;
					}
					hops[pos] = g;
					hopDist[pos] = dh;
				}
			}
			for(int h = 0; (h < numHops) && (numAnchors < kMAX_ANCHORS); ++h)
				if(addAnchorUnique(hops[h], spireGap, insertFront))
					++insertFront;
		}

		// 3. Map-wide forward + dual-flank grid spreading across the battlefield.
		static const float kDepths[4] = { 0.25f, 0.40f, 0.55f, 0.68f };
		static const float kMaxReach[4] = { 340.0f, 540.0f, 760.0f, 960.0f };
		static const float kLaterals[5] = { 0.0f, 210.0f, -210.0f, 400.0f, -400.0f };
		const int numDepths = (m_Brain == EASY) ? 2 : ((m_Brain == MEDIUM) ? 3 : 4);
		const int numLaterals = (m_Brain == EASY) ? 3 : 5;
		for(int di = 0; (di < numDepths) && (numAnchors < kMAX_ANCHORS); ++di)
		{
			const float reach = (kDepths[di] * V.enemyDistance < kMaxReach[di]) ? (kDepths[di] * V.enemyDistance) : kMaxReach[di];
			if(reach < 150.0f)
				continue;
			for(int li = 0; (li < numLaterals) && (numAnchors < kMAX_ANCHORS); ++li)
			{
				const float lat = kLaterals[li];
				const Vector want(V.home.x + V.dir.x * reach + V.side.x * lat, 0.0f,
					V.home.z + V.dir.z * reach + V.side.z * lat);
				Vector spot;
				if(!GroundFor(want, spot, 60.0f))
					continue;
				if((DistanceXZ(spot, V.enemyHome) <= minEnemyGap) || (HostileCombatNear(Team, spot, kTOWER_DANGER) > 0))
					continue;
				if(countTowersOrOpsNear(spot, spireGap) > 0)
					continue;
				addAnchorUnique(spot, spireGap, -1);
			}
		}

		// 4. Outer base perimeter ring fallback so Scion keeps growing spires even under pressure.
		static const float kRingLat[3] = { 0.0f, 170.0f, -170.0f };
		for(int ri = 0; (ri < 3) && (numAnchors < kMAX_ANCHORS); ++ri)
		{
			const Vector want(V.home.x + V.dir.x * 185.0f + V.side.x * kRingLat[ri], 0.0f,
				V.home.z + V.dir.z * 185.0f + V.side.z * kRingLat[ri]);
			Vector spot;
			if(!GroundFor(want, spot, 50.0f))
				continue;
			if((DistanceXZ(spot, V.enemyHome) <= minEnemyGap) || (HostileCombatNear(Team, spot, kTOWER_DANGER) > 0))
				continue;
			if(countTowersOrOpsNear(spot, 105.0f) > 0)
				continue;
			addAnchorUnique(spot, 105.0f, -1);
		}
	}
	else if(P.forwardTowers && V.hasEnemy)
	{
		// Pools first, then the front: on Hard further out and to one flank,
		// so the towers press the attack instead of ringing the base.
		Vector forward[3];
		int numForward = 0;
		const float reach45 = (0.45f * V.enemyDistance < 520.0f) ? 0.45f * V.enemyDistance : 520.0f;
		const float reach65 = (0.65f * V.enemyDistance < 700.0f) ? 0.65f * V.enemyDistance : 700.0f;
		const float reach40 = (0.40f * V.enemyDistance < 460.0f) ? 0.40f * V.enemyDistance : 460.0f;
		Vector f;
		if(GroundFor(Vector(V.home.x + V.dir.x * reach45, 0.0f, V.home.z + V.dir.z * reach45), f, 60.0f))
			forward[numForward++] = f;
		if(P.lure && GroundFor(Vector(V.home.x + V.dir.x * reach65, 0.0f, V.home.z + V.dir.z * reach65), f, 60.0f))
			forward[numForward++] = f;
		if(P.lure)
		{
			const Vector a(V.home.x + V.dir.x * reach40 + V.side.x * 260.0f, 0.0f,
				V.home.z + V.dir.z * reach40 + V.side.z * 260.0f);
			const Vector b(V.home.x + V.dir.x * reach40 - V.side.x * 260.0f, 0.0f,
				V.home.z + V.dir.z * reach40 - V.side.z * 260.0f);
			const int na = HostileCombatNear(Team, a, 240.0f), nb = HostileCombatNear(Team, b, 240.0f);
			const int s = (na < nb) ? 1 : ((nb < na) ? -1 : ((GetRandomFloat(1.0f) < 0.5f) ? 1 : -1));
			if(GroundFor((s > 0) ? a : b, f, 60.0f))
				forward[numForward++] = f;
		}
		// Insert after the first pool: the front grows before the rear pools,
		// while the pool nearest home keeps its first place.
		int insert = (numAnchors > 0) ? 1 : 0;
		for(int k = 0; (k < numForward) && (numAnchors < 10); ++k)
		{
			const Vector spot = forward[k];
			if((DistanceXZ(spot, V.enemyHome) <= 400.0f) || (DefenceAt(Team, spot, 260.0f) != 0))
				continue;
			if(countTowersOrOpsNear(spot, 160.0f) > 0)
				continue;
			if(addAnchorUnique(spot, 180.0f, insert))
				++insert;
		}
	}
	// The towers the constructor can build, the dearest first on Hard, else
	// the cheapest; when one cannot go up (no support it may stand beside,
	// a requirement nothing provides) the next is tried.
	char towers[4][32] = {};
	const int numTowers = TowerChoices(Team, rig, P.forwardTowers || scion, towers, 4);
	bool anyTower = false;
	char why[160] = ""; // for the log: what each tower lacks
	for(int c = 0; c < numTowers; ++c)
	{
		const char *tower = towers[c];
		const CachedODFInfo *towerInfo = GetCachedODFInfo(tower);
		// A requirement the team lacks (an ISDF tower's relay bunker) is built on the way.
		char needed[32] = "";
		bool provided = true;
		for(int r = 0; (towerInfo != NULL) && (r < towerInfo->numReqs) && provided && !needed[0]; ++r)
			if(!TeamProvides(Team, towerInfo->reqs[r]))
			{
				provided = PickProvider(Team, rig, towerInfo->reqs[r], 0, needed, sizeof(needed));
				if(!provided && (strlen(why) + strlen(tower) + strlen(towerInfo->reqs[r]) + 12 < sizeof(why)))
				{
					strcat_s(why, " ");
					strcat_s(why, tower);
					strcat_s(why, " needs ");
					strcat_s(why, towerInfo->reqs[r]);
				}
			}
		if(!provided)
			continue;
		anyTower = true;
		// A tower that must stand beside a support ('A': an ISDF relay bunker;
		// 'B': a Hadean power generator) gets one by the pool first.
		const char rule = PlaceRule(tower, false);
		const bool beside = (rule == 'A') || (rule == 'B');
		char support[32] = "";
		if(beside)
			PickSupport(Team, rig, rule, support, sizeof(support));
		for(int a = 0; a < numAnchors; ++a)
		{
			// The buildings, in turn: power (when the tactics' own supply runs
			// short), the requirement, the support to stand beside, the tower.
			char queue[MAX_QUEUE][32] = {};
			bool home[MAX_QUEUE] = {};
			int n = 0;
			Vector at;
			if(beside && !SupportNear(Team, anchors[a], rule, 120.0f, at))
			{
				if(!support[0])
					continue;
				strcpy_s(queue[n++], support);
			}
			if(needed[0] && !((n > 0) && !_stricmp(queue[0], needed)))
			{
				for(int k = n; k > 0; --k)
				{
					strcpy_s(queue[k], queue[k - 1]);
					home[k] = home[k - 1];
				}
				strcpy_s(queue[0], needed);
				home[0] = true;
				++n;
			}
			int use = PowerCost(tower);
			for(int k = 0; k < n; ++k)
				use += PowerCost(queue[k]);
			if((use > 0) && (PowerCredit(Team) < use))
			{
				char plant[32] = "";
				if(!PickBuild(Team, rig, vrv::layout::POWER, false, plant, sizeof(plant), true))
					continue;
				for(int k = n; k > 0; --k)
				{
					strcpy_s(queue[k], queue[k - 1]);
					home[k] = home[k - 1];
				}
				strcpy_s(queue[0], plant);
				home[0] = true;
				++n;
			}
			strcpy_s(queue[n++], tower);
			Vector site(0.0f, 0.0f, 0.0f);
			if(!PlaceFor(Team, V, queue[0], anchors[a], home[0], site))
				continue;
			Op *O = NewOp(OP_TOWER, Team);
			if(O == NULL)
				return false;
			O->rig = rig;
			O->site[0] = site.x;
			O->site[1] = site.z;
			O->anchor[0] = anchors[a].x;
			O->anchor[1] = anchors[a].z;
			O->numQueue = n;
			for(int k = 0; k < n; ++k)
			{
				strcpy_s(O->queue[k], sizeof(O->queue[k]), queue[k]);
				O->homeMask |= home[k] ? (1 << k) : 0;
			}
			// Escorts from the free craft the team can spare (UpdateTower).
			{
				Handle escorts[2 * MAX_OP_UNITS];
				int want = (m_Brain == EASY) ? 1 : ((scion && (m_Brain == HARD)) ? 3 : kRIG_ESCORTS);
				const int share = (int)(kHELD_SHARE[m_Brain] * (float)V.ownCombat) - Held(Team);
				if(want > share)
					want = share;
				const int spare = (want > 0) ? Candidates(Team, V, OP_TOWER, escorts, want + P.homeKeep) - P.homeKeep : 0;
				for(int k = 0; (k < spare) && (k < want); ++k)
					O->units[O->numUnits++] = escorts[k];
				O->size = O->numUnits;
			}
			SetStage(*O, ST_MOVE);
			Waiting(Team, WAIT_NONE);
			char plan[160] = "";
			for(int k = 0; k < n; ++k)
			{
				if(k > 0)
					strcat_s(plan, " then ");
				strcat_s(plan, queue[k]);
			}
			VrvLog("Tactics: team %d fortifies (%.0f, %.0f) with constructor %d and %d escort(s): %s; first at (%.0f, %.0f) (%d scrap, %d of %d towers stand)",
				Team, anchors[a].x, anchors[a].z, rig, O->numUnits, plan, site.x, site.z, GetScrap(Team), standing, towerMax);
			return true;
		}
	}
	if(!anyTower && (m_Waiting[Team] != WAIT_ITEM))
	{
		char cfg[64] = "";
		GetObjInfo(rig, Get_CFG, cfg);
		VrvLog("Tactics: team %d constructor %s, %d tower(s) it can build:%s (storage %d)", Team, cfg, numTowers,
			why[0] ? why : " none", GetMaxScrap(Team));
	}
	Waiting(Team, anyTower ? WAIT_SITE : WAIT_ITEM);
	return false;
}

// --------------------------------------------------------------------------
// Running operations

void CpuTactics::SetStage(Op &O, int Stage)
{
	O.stage = Stage;
	O.stageTurn = m_Turn;
}

bool CpuTactics::Ours(const Op &O, Handle h) const
{
	// The engine can show the previous order for a moment.
	if(m_Turn - O.stageTurn < m_TPS)
		return true;
	const int command = GetCurrentCommand(h);
	switch(command)
	{
	case CMD_NONE:
	case CMD_STOP:
		return true;
	case CMD_GO:
	{
		const Vector where = GetCurrentCommandWhere(h);
		if(DistanceXZ(where, Vector(O.goal[0], 0.0f, O.goal[1])) < kGOAL_SLACK)
			return true;
		// A Hard raid's second prong drives to its own point, not O.goal.
		if((O.type == OP_RAID) && (O.numPoints == 2))
			for(int k = 0; k < 2; ++k)
				if(DistanceXZ(where, Vector(O.points[2 * k], 0.0f, O.points[2 * k + 1])) < kGOAL_SLACK)
					return true;
		return false;
	}
	case CMD_ATTACK:
	{
		const Handle who = GetCurrentWho(h);
		return (who == O.target) || ((who != 0) && IsAround(who) && Hostile(O.team, GetTeamNum(who)));
	}
	default:
		return false;
	}
}

bool CpuTactics::KeepUnits(Op &O)
{
	int kept = 0;
	for(int k = 0; k < O.numUnits; ++k)
	{
		const Handle h = O.units[k];
		if((h == 0) || !IsAround(h) || !IsAlive2(h) || (GetTeamNum(h) != O.team) || IsPlayer(h) || !Ours(O, h))
			continue;
		O.units[kept++] = h;
	}
	for(int k = kept; k < O.numUnits; ++k)
		O.units[k] = 0;
	O.numUnits = kept;
	return kept > 0;
}

Vector CpuTactics::Centroid(const Op &O, float *Health) const
{
	Vector c(0.0f, 0.0f, 0.0f);
	float health = 0.0f;
	for(int k = 0; k < O.numUnits; ++k)
	{
		const Vector p = Pos(O.units[k]);
		c.x += p.x;
		c.z += p.z;
		health += GetHealth(O.units[k]);
	}
	if(O.numUnits > 0)
	{
		c.x /= (float)O.numUnits;
		c.z /= (float)O.numUnits;
		health /= (float)O.numUnits;
	}
	if(Health)
		*Health = health;
	return c;
}

void CpuTactics::GoAll(Op &O, const Vector &Where)
{
	O.goal[0] = Where.x;
	O.goal[1] = Where.z;
	for(int k = 0; k < O.numUnits; ++k)
	{
		const Handle h = O.units[k];
		// A little apart, so the group does not pile up on one spot.
		const float off = (float)((k % 3) - 1) * 12.0f;
		const Vector spot = Ground(Where.x + off, Where.z + (float)((k / 3) % 2) * 12.0f);
		// At its spot it is left alone, not sent there again (T-741,
		// TacticsGoto.h): every new Go To made a craft turn round the point.
		const int command = GetCurrentCommand(h);
		const vrv::tactics::GoStep step = vrv::tactics::NextGo(command == CMD_GO,
			(command == CMD_GO) ? DistanceXZ(GetCurrentCommandWhere(h), spot) : 0.0f, command == CMD_NONE, command == CMD_STOP,
			DistanceXZ(Pos(h), spot));
		if(step == vrv::tactics::GO_SEND)
			Goto(h, spot, kTACTICS_PRIORITY);
	}
}

void CpuTactics::GoHalves(Op &O, const Vector &A, const Vector &B)
{
	// O.goal keeps the first prong for anything that still looks at it; the
	// two real goals are O.points[0..1] and O.points[2..3].
	O.goal[0] = A.x;
	O.goal[1] = A.z;
	for(int k = 0; k < O.numUnits; ++k)
	{
		const Vector &Where = ((k % 2) == 0) ? A : B;
		const int j = k / 2;
		const float off = (float)((j % 3) - 1) * 12.0f;
		const Vector spot = Ground(Where.x + off, Where.z + (float)((j / 3) % 2) * 12.0f);
		const Handle h = O.units[k];
		const int command = GetCurrentCommand(h);
		const vrv::tactics::GoStep step = vrv::tactics::NextGo(command == CMD_GO,
			(command == CMD_GO) ? DistanceXZ(GetCurrentCommandWhere(h), spot) : 0.0f, command == CMD_NONE, command == CMD_STOP,
			DistanceXZ(Pos(h), spot));
		if(step == vrv::tactics::GO_SEND)
			Goto(h, spot, kTACTICS_PRIORITY);
	}
}

void CpuTactics::AttackAll(Op &O, Handle Target)
{
	O.target = Target;
	O.lastContact = m_Turn;
	for(int k = 0; k < O.numUnits; ++k)
	{
		const Handle h = O.units[k];
		if((GetCurrentCommand(h) == CMD_ATTACK) && (GetCurrentWho(h) == Target))
			continue;
		Attack(h, Target, kTACTICS_PRIORITY);
	}
}

void CpuTactics::HoldAll(Op &O)
{
	for(int k = 0; k < O.numUnits; ++k)
		Stop(O.units[k], kTACTICS_PRIORITY);
}

void CpuTactics::Release(Op &O, const char *Why)
{
	// Savings for a building that never came go back to the team.
	if(O.bank > 0)
	{
		const int saved = O.bank;
		Refund(O, O.bank);
		VrvLog("Tactics: team %d gets back %d scrap it had put aside", O.team, saved - O.bank);
	}
	Handle taken[MAX_OP_UNITS];
	int numTaken = 0;
	for(int k = 0; k < O.numUnits; ++k)
	{
		const Handle h = O.units[k];
		if((h == 0) || !IsAround(h) || (GetTeamNum(h) != O.team) || IsPlayer(h))
			continue;
		if((!NeedsService(h) && (GetHealth(h) >= 0.5f)) || !SendForService(O.team, h, taken, numTaken))
			Stop(h, 0);
	}
	if((O.rig != 0) && IsAround(O.rig) && (GetTeamNum(O.rig) == O.team) && !IsPlayer(O.rig))
	{
		const int command = GetCurrentCommand(O.rig);
		if((command != CMD_BUILD) && (command != CMD_DEPLOY))
			Stop(O.rig, 0);
	}
	VrvLog("Tactics: team %d %s over (%s)", O.team, kOP_NAME[(O.type >= 0) && (O.type < NUM_OP_TYPES) ? O.type : 0], Why);
	memset(&O, 0, sizeof(O));
}

// A craft that is hurt or dry of ammo must not be ordered into the next
// fight: it leaves the operation for a pod, else for home.
bool CpuTactics::NeedsService(Handle h) const
{
	if((h == 0) || !IsAround(h))
		return false;
	if(GetHealth(h) < kSERVICE_HEALTH)
		return true;
	return (GetMaxAmmo(h) > 0.0f) && (GetAmmo(h) <= kSERVICE_AMMO);
}

// The team's (an ally's, a neutral) pod that serves the craft's need, nearest
// first and a pod Taken by another craft of this round last; 0: none.
Handle CpuTactics::ServicePod(int Team, const Vector &Where, bool Hurt, const Handle *Taken, int NumTaken) const
{
	std::vector<vrv::servicetrip::Pod> pods;
	for(int i = 0; i < m_NumThings; ++i)
	{
		const Thing &T = m_Things[i];
		if((T.kind != K_POD) || !IsAround(T.h))
			continue;
		if((T.team > 0) && (T.team != Team) && !IsTeamAllied(Team, T.team))
			continue;
		char cls[64] = "";
		GetObjInfo(T.h, Get_GOClass, cls);
		vrv::servicetrip::Pod p;
		p.h = T.h;
		p.x = T.pos.x;
		p.z = T.pos.z;
		if(vrv::servicetrip::Serves(cls, p.ammo, p.repair))
			pods.push_back(p);
	}
	const int k = vrv::servicetrip::Choose(pods.data(), (int)pods.size(), Where.x, Where.z, Hurt, kSERVICE_RANGE, Taken, NumTaken);
	return (k >= 0) ? (Handle)pods[k].h : 0;
}

// T-846: the craft drives to a pod that serves it (a Go To the pod, as the
// player's Defend trips that came back whole), else a friendly Service Bay,
// else home base, else a mobile Service Truck, else tactical disengagement
// 220 m away from attackers when already near home or when home is gone.
bool CpuTactics::SendForService(int Team, Handle h, Handle *Taken, int &NumTaken)
{
	const bool hurt = GetHealth(h) < 0.5f;
	const float ammo = (GetMaxAmmo(h) > 0.0f) ? GetAmmo(h) : 1.0f;
	const Vector at = Pos(h);
	const Handle pod = ServicePod(Team, at, hurt, Taken, NumTaken);
	if(pod != 0)
	{
		const Vector to = Pos(pod);
		Goto(h, to, kTACTICS_PRIORITY);
		if(NumTaken < MAX_OP_UNITS)
			Taken[NumTaken++] = pod;
		TrackServiceTrip(h);
		TrackRetreatTrip(h);
		VrvLog("Tactics: team %d unit %d leaves for %s at pod %d, %.0f m off (hp %.0f%%, ammo %.0f%%)", Team, h,
			hurt ? "repair" : "ammo", pod, DistanceXZ(at, to), 100.0f * GetHealth(h), 100.0f * ammo);
		return true;
	}
	const Handle svcBay = GetObjectByTeamSlot(Team, DLL_TEAM_SLOT_SERVICE);
	if(hurt && (svcBay != 0) && IsAround(svcBay) && IsAlive2(svcBay))
	{
		const Vector bayPos = Pos(svcBay);
		if(DistanceXZ(at, bayPos) <= 55.0f)
			SetCommand(h, CMD_GET_REPAIR, kTACTICS_PRIORITY);
		else
			Goto(h, SafeGroundNear(bayPos.x, bayPos.z, 35.0f), kTACTICS_PRIORITY);
		TrackServiceTrip(h);
		TrackRetreatTrip(h);
		VrvLog("Tactics: team %d unit %d retreats to service bay %d, %.0f m off (hp %.0f%%)", Team, h,
			svcBay, DistanceXZ(at, bayPos), 100.0f * GetHealth(h));
		return true;
	}
	const TeamView &V = m_View[Team];
	if(V.hasHome && (DistanceXZ(at, V.home) > kSERVICE_HOME))
	{
		Vector target = V.home;
		const Handle threat = NearestHostile(Team, at, 360.0f, false);
		if((threat != 0) && IsAround(threat))
		{
			const Vector tp = Pos(threat);
			const float dx = V.home.x - tp.x, dz = V.home.z - tp.z;
			const float len = sqrtf(dx * dx + dz * dz);
			if(len > 1.0f)
			{
				target.x += (dx / len) * 35.0f;
				target.z += (dz / len) * 35.0f;
			}
		}
		const Vector home = SafeGroundNear(target.x, target.z, 45.0f);
		Goto(h, home, kTACTICS_PRIORITY);
		TrackServiceTrip(h);
		TrackRetreatTrip(h);
		VrvLog("Tactics: team %d unit %d goes home for %s, no pod serves it (hp %.0f%%, ammo %.0f%%)", Team, h,
			hurt ? "repair" : "ammo", 100.0f * GetHealth(h), 100.0f * ammo);
		return true;
	}
	if(hurt)
	{
		// Already near home or home is gone: look for a friendly service truck,
		// else pull 220 m directly away from the attacker/nearest hostile.
		Handle bestTruck = 0;
		float bestTruckDist = 450.0f;
		for(int i = 0; i < m_NumThings; ++i)
		{
			const Thing &T = m_Things[i];
			if((T.team != Team) || (T.kind != K_ECON) || !T.mobile || T.constructor || (T.health < 0.3f) || !IsAround(T.h))
				continue;
			char tcls[64] = "";
			if(!GetObjInfo(T.h, Get_GOClass, tcls) || (!IsClass(tcls, "CLASS_SERVICE") && !IsClass(tcls, "CLASS_SERVICEH")))
				continue;
			const float d = DistanceXZ(at, T.pos);
			if((d > 30.0f) && (d < bestTruckDist))
			{
				bestTruckDist = d;
				bestTruck = T.h;
			}
		}
		if(bestTruck != 0)
		{
			Goto(h, Pos(bestTruck), kTACTICS_PRIORITY);
			TrackServiceTrip(h);
			TrackRetreatTrip(h);
			VrvLog("Tactics: team %d unit %d retreats to service truck %d, %.0f m off (hp %.0f%%)", Team, h,
				bestTruck, bestTruckDist, 100.0f * GetHealth(h));
			return true;
		}
		Handle threat = NearestHostile(Team, at, 320.0f, false);
		if(threat == 0)
		{
			const Handle shooter = GetWhoShotMe(h);
			if((shooter != 0) && IsAround(shooter) && IsAlive2(shooter) && Hostile(Team, GetTeamNum(shooter)))
				threat = shooter;
		}
		if((threat != 0) && IsAround(threat))
		{
			const Vector tp = Pos(threat);
			const float dx = at.x - tp.x, dz = at.z - tp.z;
			const float len = sqrtf(dx * dx + dz * dz);
			const float ux = (len > 1.0f) ? (dx / len) : -V.dir.x;
			const float uz = (len > 1.0f) ? (dz / len) : -V.dir.z;
			const Vector want(at.x + ux * 220.0f, at.y, at.z + uz * 220.0f);
			Vector away;
			if(!GroundFor(want, away, 25.0f))
				away = SafeGroundNear(want.x, want.z, 55.0f);
			if(DistanceXZ(at, away) > 35.0f)
			{
				Goto(h, away, kTACTICS_PRIORITY);
				TrackServiceTrip(h);
				TrackRetreatTrip(h);
				VrvLog("Tactics: team %d unit %d disengages %.0f m away from %d (hp %.0f%%)", Team, h,
					DistanceXZ(at, away), threat, 100.0f * GetHealth(h));
				return true;
			}
		}
	}
	return false;
}

// T-972b: a construction rig with nothing to do heals itself. Building is
// the priority: a rig under any command (build, deploy, go to a site) stays
// on the job even at low hull. Only an idle, unowned rig is sent to a pod.
void CpuTactics::RepairIdleRigs(void)
{
	for(int i = 0; i < m_NumThings; ++i)
	{
		const Thing &T = m_Things[i];
		if(!T.constructor || (T.team <= 0) || (T.team >= MAX_TEAMS) || !m_TeamOn[T.team])
			continue;
		const Handle h = T.h;
		if(!IsAround(h) || !IsAlive2(h) || IsPlayer(h) || Owns(h))
			continue;
		const int command = GetCurrentCommand(h);
		if((command != CMD_NONE) && (command != CMD_LOOK_AT) && !IsIdle(h))
			continue;
		if(GetHealth(h) >= kRIG_REPAIR_HEALTH)
			continue;
		Handle taken[MAX_OP_UNITS];
		int numTaken = 0;
		const Handle pod = ServicePod(T.team, T.pos, true, taken, numTaken);
		if(pod == 0)
			continue;
		Goto(h, Pos(pod), kTACTICS_PRIORITY);
		TrackServiceTrip(h);
		TrackRetreatTrip(h);
		VrvLog("Tactics: team %d idle rig %d at %.0f%% drives to repair pod %d", T.team, h, 100.0f * GetHealth(h), pod);
	}
}

// Low-HP retreat for free/AIP-controlled enemy combat craft: when hull drops
// below 38% anywhere on the battlefield, try pocket service or pull back to a
// repair pod / service bay / home base / away from attackers, and keep the
// retreat locked against AIP/AiDispatch re-attack until hull recovers >= 55%.
void CpuTactics::RetreatWoundedUnits(void)
{
	constexpr float kRetreatHealth = 0.38f;
	constexpr float kRecoverHealth = 0.55f;
	std::vector<int> indices;
	for(int i = 0; i < m_NumThings; ++i)
	{
		const Thing &T = m_Things[i];
		if((T.kind != K_COMBAT) || !T.mobile || T.turret || T.constructor ||
			(T.team <= 0) || (T.team >= MAX_TEAMS) || !m_TeamOn[T.team])
			continue;
		const Handle h = T.h;
		if(!IsAround(h) || !IsAlive2(h) || IsPlayer(h) || Owns(h))
			continue;
		const float hp = GetHealth(h);
		const bool tracked = std::find(m_RetreatTrips.begin(), m_RetreatTrips.end(), h) != m_RetreatTrips.end();
		if((hp >= kRetreatHealth) && !(tracked && (hp < kRecoverHealth)))
			continue;
		const int cmd = GetCurrentCommand(h);
		if((cmd == CMD_GET_REPAIR) || (cmd == CMD_GET_RELOAD))
		{
			TrackRetreatTrip(h);
			continue;
		}
		const TeamView &V = m_View[T.team];
		const bool inDanger = Harassed(h) || (NearestHostile(T.team, T.pos, 280.0f, false) != 0);
		if((cmd == CMD_GO) && tracked)
		{
			// Already fleeing smoothly: don't restart its route (keeps RetreatBoost
			// continuous), unless it reached its destination while still under fire.
			const Vector dest = GetCurrentCommandWhere(h);
			if(DistanceXZ(T.pos, dest) > 30.0f || !inDanger)
				continue;
		}
		const bool safeAtHome = !inDanger && V.hasHome && (DistanceXZ(T.pos, V.home) <= kSERVICE_HOME);
		if(safeAtHome)
			continue;
		indices.push_back(i);
	}
	if(indices.empty())
		return;
	std::sort(indices.begin(), indices.end(), [this](int a, int b) {
		const unsigned sa = static_cast<unsigned>(m_Things[a].h) & 0xfffffu;
		const unsigned sb = static_cast<unsigned>(m_Things[b].h) & 0xfffffu;
		return (sa != sb) ? (sa < sb) : (m_Things[a].h < m_Things[b].h);
	});
	Handle taken[MAX_OP_UNITS];
	int numTaken = 0;
	for(int idx : indices)
	{
		const Thing &T = m_Things[idx];
		const Handle h = T.h;
		if(AiPocketService(T.team, h, false) && (GetHealth(h) >= kRetreatHealth))
			continue;
		if(SendForService(T.team, h, taken, numTaken))
		{
			if(vrv::pocket::HasCharges(h) &&
				std::find(m_ServiceTrips.begin(), m_ServiceTrips.end(), h) == m_ServiceTrips.end())
				m_ServiceTrips.push_back(h);
		}
	}
}

void CpuTactics::TrackServiceTrip(Handle h)
{
	if((h == 0) || !vrv::pocket::HasCharges(h))
		return;
	if(std::find(m_ServiceTrips.begin(), m_ServiceTrips.end(), h) == m_ServiceTrips.end())
		m_ServiceTrips.push_back(h);
}

void CpuTactics::TrackRetreatTrip(Handle h)
{
	if(h == 0)
		return;
	if(std::find(m_RetreatTrips.begin(), m_RetreatTrips.end(), h) == m_RetreatTrips.end())
		m_RetreatTrips.push_back(h);
}

void CpuTactics::PublishRetreatTrips(void)
{
	std::vector<Handle> kept;
	kept.reserve(m_RetreatTrips.size());
	std::vector<vrv::retreatboost::TripGoal> published;
	published.reserve(m_RetreatTrips.size() + MAX_OP_UNITS * 2);

	for(Handle h : m_RetreatTrips)
	{
		if((h == 0) || !IsAround(h) || !IsAlive2(h) || IsPlayer(h))
			continue;
		const int team = GetTeamNum(h);
		if((team <= 0) || (team >= MAX_TEAMS) || !m_TeamOn[team])
			continue;
		const int cmd = GetCurrentCommand(h);
		const float hp = GetHealth(h);
		const float maxAmmo = GetMaxAmmo(h), ammo = (maxAmmo > 0.0f) ? GetAmmo(h) : 1.0f;
		const bool activelyMoving = (cmd == CMD_GO) || (cmd == CMD_GET_REPAIR) || (cmd == CMD_GET_RELOAD);
		const bool stillWounded = hp < 0.55f;
		const bool needs = (hp < 0.92f) || ((maxAmmo > 0.0f) && (ammo < 0.80f));
		if(!stillWounded && (!activelyMoving || !needs))
			continue;
		kept.push_back(h);
		if(!activelyMoving)
			continue;
		vrv::retreatboost::TripGoal tg;
		tg.seq = static_cast<std::uint32_t>(h) & 0xfffffu;
		const Handle who = GetCurrentWho(h);
		if(who && IsAround(who))
		{
			const Vector wp = Pos(who);
			tg.goalX = wp.x; tg.goalZ = wp.z; tg.hasGoal = true;
		}
		else if(cmd == CMD_GO)
		{
			const Vector w = GetCurrentCommandWhere(h);
			if(std::isfinite(w.x) && std::isfinite(w.z))
			{
				tg.goalX = w.x; tg.goalZ = w.z; tg.hasGoal = true;
			}
		}
		else if(m_View[team].hasHome)
		{
			tg.goalX = m_View[team].home.x; tg.goalZ = m_View[team].home.z; tg.hasGoal = true;
		}
		published.push_back(tg);
	}
	m_RetreatTrips.swap(kept);

	for(int i = 0; i < MAX_OPS; ++i)
	{
		const Op &O = m_Ops[i];
		if((O.type == OP_NONE) || (O.stage != ST_RETREAT) || (O.team <= 0) || (O.team >= MAX_TEAMS))
			continue;
		const TeamView &V = m_View[O.team];
		float gx = 0.0f, gz = 0.0f;
		bool hasGoal = false;
		if(O.step == 1)
		{
			gx = O.flank[0]; gz = O.flank[1]; hasGoal = true;
		}
		else if(V.hasHome)
		{
			gx = V.home.x + V.dir.x * 70.0f;
			gz = V.home.z + V.dir.z * 70.0f;
			hasGoal = true;
		}
		for(int u = 0; u < O.numUnits; ++u)
		{
			const Handle uh = O.units[u];
			if(!uh || !IsAround(uh) || !IsAlive2(uh) || IsPlayer(uh))
				continue;
			vrv::retreatboost::TripGoal tg;
			tg.seq = static_cast<std::uint32_t>(uh) & 0xfffffu;
			tg.goalX = gx; tg.goalZ = gz; tg.hasGoal = hasGoal;
			published.push_back(tg);
		}
	}
	vrv::retreatboost::SetTacticsTrips(std::move(published));
}

// T-911 (PocketService.h, owner SRC-794), T-1030 (SRC-903): on its own repair
// or rearm trip a craft spends pocket service charges whenever it has charges
// and was not hit in the last 15 s (skipping immediately if 0 charges remain).
bool CpuTactics::AiPocketService(int Team, Handle h, bool OnTrip)
{
	if((h == 0) || !IsAround(h) || !IsAlive2(h) || !vrv::pocket::HasCharges(h))
		return false;
	const float health = GetHealth(h), maxAmmo = GetMaxAmmo(h), ammo = (maxAmmo > 0.0f) ? GetAmmo(h) : 1.0f;
	const bool needs = OnTrip
		? vrv::pocket::NeedsTripService(health, ammo, maxAmmo)
		: vrv::pocket::NeedsService(health, ammo, maxAmmo);
	if(!needs)
		return false;
	const auto &hits = vrv::combat::LastHits();
	const auto hit = hits.find(h);
	const double lastHit = (hit != hits.end()) ? hit->second.at : 0.0;
	auto &state = vrv::pocket::Of(h);
	if(!vrv::pocket::Use(state, GetTime(), lastHit))
		return false;
	// T-1013: the same stock service pod's 1500/1500 the player's charge
	// gives, clamped to the pools, not a whole hull.
	const long maxHealth = GetMaxHealth(h);
	long newHealth = GetCurHealth(h) + vrv::pocket::kSERVICE_HEAL;
	if((maxHealth > 0) && (newHealth > maxHealth))
		newHealth = maxHealth;
	if(newHealth > GetCurHealth(h))
		SetCurHealth(h, newHealth);
	const long maxAmmoPts = (long)maxAmmo;
	if(maxAmmoPts > 0)
	{
		long newAmmo = GetCurAmmo(h) + vrv::pocket::kSERVICE_HEAL;
		if(newAmmo > maxAmmoPts)
			newAmmo = maxAmmoPts;
		if(newAmmo > GetCurAmmo(h))
			SetCurAmmo(h, newAmmo);
	}
	VrvLog("Tactics: team %d unit %d spends a pocket service charge %s (%d left)", Team, h,
		OnTrip ? "on its service trip" : "in the field", state.charges);
	return true;
}

// T-1030 (SRC-903): while an AI craft is driving back to base or a pod for
// repair/rearm (tracked service trips or native CMD_GET_REPAIR/CMD_GET_RELOAD),
// keep activating Portable Service Pod across the entire trip while charges > 0,
// and end the trip early once restored. Craft with 0 charges are skipped at once.
void CpuTactics::AiPocketTrips(void)
{
	std::vector<Handle> candidates;
	std::vector<Handle> kept;
	kept.reserve(m_ServiceTrips.size());
	for(Handle h : m_ServiceTrips)
	{
		if((h == 0) || !IsAround(h) || !IsAlive2(h) || IsPlayer(h) || Owns(h) || !vrv::pocket::HasCharges(h))
			continue;
		const int team = GetTeamNum(h);
		if((team <= 0) || (team >= MAX_TEAMS) || !m_TeamOn[team])
			continue;
		const int cmd = GetCurrentCommand(h);
		if((cmd != CMD_GO) && (cmd != CMD_GET_REPAIR) && (cmd != CMD_GET_RELOAD) && (cmd != CMD_NONE))
			continue;
		const float maxAmmo = GetMaxAmmo(h), ammo = (maxAmmo > 0.0f) ? GetAmmo(h) : 1.0f;
		if(!vrv::pocket::NeedsTripService(GetHealth(h), ammo, maxAmmo))
			continue;
		kept.push_back(h);
		candidates.push_back(h);
	}
	m_ServiceTrips.swap(kept);
	for(int i = 0; i < m_NumThings; ++i)
	{
		const Thing &T = m_Things[i];
		if(!T.mobile || ((T.kind != K_COMBAT) && !T.constructor) || (T.team <= 0) || (T.team >= MAX_TEAMS) ||
			!m_TeamOn[T.team] || !IsAround(T.h) || !IsAlive2(T.h) || IsPlayer(T.h))
			continue;
		if(!vrv::pocket::HasCharges(T.h))
			continue;
		const int cmd = GetCurrentCommand(T.h);
		if((cmd != CMD_GET_REPAIR) && (cmd != CMD_GET_RELOAD))
			continue;
		const float maxAmmo = GetMaxAmmo(T.h), ammo = (maxAmmo > 0.0f) ? GetAmmo(T.h) : 1.0f;
		if(!vrv::pocket::NeedsTripService(GetHealth(T.h), ammo, maxAmmo))
			continue;
		if(std::find(candidates.begin(), candidates.end(), T.h) == candidates.end())
			candidates.push_back(T.h);
	}
	if(candidates.empty())
		return;
	// Shared object sequence order preserves MPI lockstep determinism (T-945).
	std::sort(candidates.begin(), candidates.end(), [](Handle a, Handle b) {
		const unsigned sa = static_cast<unsigned>(a) & 0xfffffu, sb = static_cast<unsigned>(b) & 0xfffffu;
		return (sa != sb) ? (sa < sb) : (a < b);
	});
	for(Handle h : candidates)
	{
		if(!vrv::pocket::HasCharges(h))
			continue;
		const int team = GetTeamNum(h);
		if(!AiPocketService(team, h, true))
			continue;
		const float maxAmmo = GetMaxAmmo(h), ammo = (maxAmmo > 0.0f) ? GetAmmo(h) : 1.0f;
		const bool restored = !vrv::pocket::NeedsTripService(GetHealth(h), ammo, maxAmmo);
		if(restored || !vrv::pocket::HasCharges(h))
			m_ServiceTrips.erase(std::remove(m_ServiceTrips.begin(), m_ServiceTrips.end(), h), m_ServiceTrips.end());
		if(restored)
		{
			const int cmd = GetCurrentCommand(h);
			if((cmd == CMD_GO) || (cmd == CMD_GET_REPAIR) || (cmd == CMD_GET_RELOAD))
				Stop(h, 0);
		}
	}
}

// T-911: an AI craft serviced at a bay with hull and ammo whole stocks both
// charges back; the once-a-second Execute pass runs this with the snapshot.
void CpuTactics::PocketStock(void)
{
	for(int i = 0; i < m_NumThings; ++i)
	{
		const Thing &T = m_Things[i];
		if((T.kind != K_COMBAT) || !T.mobile || (T.team <= 0) || !IsAround(T.h) || IsPlayer(T.h))
			continue;
		auto &state = vrv::pocket::Of(T.h);
		if(state.charges >= vrv::pocket::kMAX_CHARGES)
			continue;
		const bool hullFull = GetHealth(T.h) >= 1.0f;
		const float maxAmmo = GetMaxAmmo(T.h);
		const bool ammoFull = (maxAmmo <= 0.0f) || (GetAmmo(T.h) >= 1.0f);
		if(!hullFull || !ammoFull)
			continue;
		bool atBay = false;
		for(int k = 0; (k < m_NumThings) && !atBay; ++k)
		{
			const Thing &P = m_Things[k];
			if((P.kind != K_POD) || !IsAround(P.h))
				continue;
			const int team = GetTeamNum(P.h);
			if((team > 0) && (team != T.team) && !IsTeamAllied(T.team, team))
				continue;
			char cls[64] = "";
			GetObjInfo(P.h, Get_GOClass, cls);
			bool ammo = false, repair = false;
			if(!vrv::servicetrip::Serves(cls, ammo, repair))
				continue;
			atBay = DistanceXZ(P.pos, T.pos) <= vrv::pocket::kBAY_RANGE;
		}
		if(atBay && vrv::pocket::Refill(state, true, hullFull, ammoFull))
			VrvLog("Tactics: team %d unit %d stocks two pocket charges at a bay", T.team, T.h);
	}
}

int CpuTactics::ServiceUnits(Op &O)
{
	int kept = 0;
	Handle taken[MAX_OP_UNITS];
	int numTaken = 0;
	for(int k = 0; k < O.numUnits; ++k)
	{
		const Handle h = O.units[k];
		if(NeedsService(h))
		{
			// T-911: a pocket charge brings it back in place, so it stays in
			// the operation; a craft hit in the last 15 s still drives off.
			if(AiPocketService(O.team, h))
				O.units[kept++] = h;
			else if(!SendForService(O.team, h, taken, numTaken))
				Stop(h, 0);
			continue;
		}
		O.units[kept++] = h;
	}
	for(int k = kept; k < O.numUnits; ++k)
		O.units[k] = 0;
	O.numUnits = kept;
	return kept;
}

// The team's recycler, when it is deployed and idle, builds the Service Pod
// of its own build list if fewer than kMAX_BASE_PODS stand by the base: the
// same Build() + CMD_DONE one look later the player's Auto Pods use.
void CpuTactics::HomePods(int Team)
{
	if((Team <= 0) || (Team >= MAX_TEAMS))
		return;
	const Handle recy = GetObjectByTeamSlot(Team, DLL_TEAM_SLOT_RECYCLER);
	if(m_PodDoneTurn[Team] != 0)
	{
		if(m_Turn < m_PodDoneTurn[Team])
			return;
		m_PodDoneTurn[Team] = 0;
		if((recy != 0) && IsAround(recy) && !IsBusy(recy))
			SetCommand(recy, CMD_DONE, kTACTICS_PRIORITY);
	}
	if(m_Turn < m_NextPod[Team])
		return;
	m_NextPod[Team] = m_Turn + 60 * m_TPS;
	// An opening base belongs to the AIP's own plan first.
	if((m_Turn < 90 * m_TPS) || (recy == 0) || !IsAround(recy) || IsBusy(recy) || (GetCurrentCommand(recy) != CMD_NONE))
		return;
	char cls[64] = "";
	GetObjInfo(recy, Get_GOClass, cls);
	if(!IsClass(cls, "CLASS_RECYCLER"))
		return;
	const Vector at = Pos(recy);
	int pods = 0;
	for(int i = 0; i < m_NumThings; ++i)
	{
		const Thing &T = m_Things[i];
		if((T.kind == K_POD) && (T.team > 0) && IsTeamAllied(Team, T.team) && (DistanceXZ(T.pos, at) < kPOD_NEAR_BASE))
			++pods;
	}
	char cfg[64] = "";
	if(!GetObjInfo(recy, Get_CFG, cfg))
		return;
	const CachedODFInfo *info = GetCachedODFInfo(cfg);
	if((info == NULL) || !info->exists)
		return;
	const char *odf = NULL;
	const bool scionTeam = IsScionSpireTeam(Team);
	int scionRigs = 0;
	if(scionTeam)
	{
		for(int i = 0; i < m_NumThings; ++i)
			if((m_Things[i].team == Team) && m_Things[i].constructor)
				++scionRigs;
	}
	const int wantScionRigs = (m_Brain >= MEDIUM) ? 2 : 1;
	// Scion teams keep 2 Builders alive on Medium/Hard so Gun Spire expansion
	// never stalls while the AIP's primary Builder constructs base structures.
	if(scionTeam && (scionRigs < wantScionRigs))
	{
		for(int item = 1; item <= 9; ++item)
		{
			const char *cand = info->buildItems[item];
			if((cand == NULL) || (cand[0] == '\0'))
				continue;
			const CachedODFInfo *rigInfo = GetCachedODFInfo(cand);
			if((rigInfo != NULL) && rigInfo->exists && IsClass(rigInfo->baseClassLabel, "constructionrig"))
			{
				const int rigCost = rigInfo->scrapCost;
				if((rigCost <= 0) || (GetScrap(Team) >= rigCost))
				{
					Build(recy, cand, kTACTICS_PRIORITY);
					m_PodDoneTurn[Team] = m_Turn + 1;
					VrvLog("Tactics: team %d Matriarch trains extra Scion Builder %s (%d scrap; %d/%d active)",
						Team, cand, rigCost, scionRigs, wantScionRigs);
					return;
				}
				break;
			}
		}
	}
	if(pods >= kMAX_BASE_PODS)
		return;
	for(int item = 1; item <= 9; ++item)
	{
		const char *cand = info->buildItems[item];
		if((cand == NULL) || (cand[0] == '\0'))
			continue;
		const CachedODFInfo *pod = GetCachedODFInfo(cand);
		if((pod != NULL) && pod->exists && IsClass(pod->baseClassLabel, "servicepod"))
		{
			odf = cand;
			break;
		}
	}
	if(odf == NULL)
		return;
	const CachedODFInfo *pod = GetCachedODFInfo(odf);
	const int cost = (pod != NULL) ? pod->scrapCost : 0;
	if((cost > 0) && (GetScrap(Team) < cost))
		return;
	Build(recy, odf, kTACTICS_PRIORITY);
	m_PodDoneTurn[Team] = m_Turn + 1;
	VrvLog("Tactics: team %d recycler builds %s (%d scrap; %d pod(s) by the base)", Team, odf, cost, pods);
}

bool CpuTactics::Retreating(const Op &O, const TeamView &V, const Vector &Center, float Health) const
{
	const Profile &P = ProfileOf(m_Brain);
	(void)V;
	if((P.retreatHealth > 0.0f) && (Health < P.retreatHealth))
		return true;
	if((P.retreatHealth > 0.0f) && (O.numUnits * 2 < O.size))
		return true;
	if(P.outnumbered && (HostileCombatNear(O.team, Center, 220.0f) >= O.numUnits + 2))
		return true;
	return false;
}

void CpuTactics::UpdateRaid(Op &O, const TeamView &V)
{
	const Profile &P = ProfileOf(m_Brain);
	float health = 1.0f;
	const Vector center = Centroid(O, &health);
	const bool targetLive = (O.target != 0) && IsAround(O.target) && IsAlive2(O.target) && Hostile(O.team, GetTeamNum(O.target));
	const int inStage = m_Turn - O.stageTurn;
	// Hurt or outnumbered on the way in: no point going on.
	if(((O.stage == ST_GATHER) || (O.stage == ST_MOVE)) && Retreating(O, V, center, health))
	{
		O.step = 2;
		SetStage(O, ST_RETREAT);
		return;
	}
	switch(O.stage)
	{
	case ST_GATHER:
	{
		const Vector rally(O.rally[0], 0.0f, O.rally[1]);
		GoAll(O, rally);
		int there = 0;
		for(int k = 0; k < O.numUnits; ++k)
			if(DistanceXZ(Pos(O.units[k]), rally) < 70.0f)
				++there;
		if((there * 4 >= O.numUnits * 3) || (inStage > 60 * m_TPS))
			SetStage(O, ST_MOVE);
		return;
	}
	case ST_MOVE:
	{
		if(!targetLive)
		{
			O.target = PickRaidTarget(O.team, V, center, 500.0f, true);
			if(O.target == 0)
			{
				SetStage(O, ST_RETREAT);
				return;
			}
			// The old prongs belonged to the old target: go straight at the new one.
			O.numPoints = 0;
			O.flank[0] = 0.0f;
			O.flank[1] = 0.0f;
		}
		// Met on the way: answer the attackers (Medium and Hard).
		const Handle intercept = P.outnumbered ? NearestHostile(O.team, center, 120.0f, true) : 0;
		if(intercept != 0)
		{
			AttackAll(O, intercept);
			SetStage(O, ST_STRIKE);
			return;
		}
		const bool twoProngs = P.lure && (O.numPoints == 2);
		const bool haveFlank = P.flank && ((O.flank[0] != 0.0f) || (O.flank[1] != 0.0f));
		const Vector goal = haveFlank ? Vector(O.flank[0], 0.0f, O.flank[1]) : Pos(O.target);
		bool arrived = false;
		if(twoProngs)
		{
			// Two prongs on opposite flanks, each half of the raid to its own.
			const Vector a(O.points[0], 0.0f, O.points[1]);
			const Vector b(O.points[2], 0.0f, O.points[3]);
			GoHalves(O, Ground(a.x, a.z), Ground(b.x, b.z));
			int there = 0;
			for(int k = 0; k < O.numUnits; ++k)
			{
				const Vector &prong = ((k % 2) == 0) ? a : b;
				if(DistanceXZ(Pos(O.units[k]), prong) < 90.0f)
					++there;
			}
			arrived = (there * 4 >= O.numUnits * 3);
		}
		else
		{
			GoAll(O, haveFlank ? Ground(goal.x, goal.z) : goal);
			arrived = haveFlank ? (DistanceXZ(center, goal) < 90.0f) : (DistanceXZ(center, goal) < 200.0f);
		}
		if(arrived || (inStage > 120 * m_TPS))
		{
			AttackAll(O, O.target);
			SetStage(O, ST_STRIKE);
		}
		return;
	}
	case ST_STRIKE:
	{
		if(Retreating(O, V, center, health) || (inStage > 150 * m_TPS))
		{
			SetStage(O, ST_RETREAT);
			return;
		}
		if(!targetLive)
		{
			++O.kills;
			const Handle next = (O.kills < 4) ? PickRaidTarget(O.team, V, center, 260.0f, true) : 0;
			const Handle threat = NearestHostile(O.team, center, 150.0f, true);
			if((next == 0) && (threat == 0))
			{
				VrvLog("Tactics: team %d raid done, %d target(s) down", O.team, O.kills);
				SetStage(O, ST_RETREAT);
				return;
			}
			O.target = (threat != 0) ? threat : next;
		}
		AttackAll(O, O.target);
		return;
	}
	case ST_RETREAT:
	default:
	{
		// Hard: through an ambush of our own, so the chasers run into it.
		if(P.lure && (O.step == 0))
		{
			float best = 900.0f;
			for(int i = 0; i < MAX_OPS; ++i)
			{
				const Op &A = m_Ops[i];
				if((A.type != OP_AMBUSH) || (A.team != O.team) || (A.stage != ST_HOLD))
					continue;
				const Vector site(A.site[0], 0.0f, A.site[1]);
				const float d = DistanceXZ(center, site);
				if((d < best) && (d < DistanceXZ(center, V.home)))
				{
					best = d;
					O.flank[0] = site.x;
					O.flank[1] = site.z;
					O.step = 1;
				}
			}
			if(O.step == 1)
				VrvLog("Tactics: team %d raid falls back through its ambush at (%.0f, %.0f)", O.team, O.flank[0], O.flank[1]);
			else
				O.step = 2;
		}
		if(O.step == 1)
		{
			const Vector lure(O.flank[0], 0.0f, O.flank[1]);
			GoAll(O, Ground(lure.x, lure.z));
			if(DistanceXZ(center, lure) < 60.0f)
				O.step = 2;
			return;
		}
		const Vector home = Ground(V.home.x + V.dir.x * 70.0f, V.home.z + V.dir.z * 70.0f);
		GoAll(O, home);
		if((DistanceXZ(center, home) < 130.0f) || (inStage > 120 * m_TPS))
			Release(O, "home");
		return;
	}
	}
}

void CpuTactics::UpdatePatrol(Op &O, const TeamView &V)
{
	float health = 1.0f;
	const Vector center = Centroid(O, &health);
	if((O.numUnits * 2 < O.size) || (m_Turn - O.startTurn > 480 * m_TPS) || (O.numPoints <= 0))
	{
		Release(O, (O.numUnits * 2 < O.size) ? "losses" : "relieved");
		return;
	}
	const int inStage = m_Turn - O.stageTurn;
	if(O.stage == ST_STRIKE)
	{
		if(Retreating(O, V, center, health))
		{
			Release(O, "beaten back");
			return;
		}
		const bool live = (O.target != 0) && IsAround(O.target) && IsAlive2(O.target) &&
			Hostile(O.team, GetTeamNum(O.target)) && (DistanceXZ(Pos(O.target), center) < 300.0f);
		if(!live)
		{
			O.target = NearestHostile(O.team, center, 220.0f, false);
			if(O.target == 0)
			{
				SetStage(O, ST_MOVE);
				return;
			}
		}
		AttackAll(O, O.target);
		return;
	}
	const Handle threat = NearestHostile(O.team, center, 200.0f, false);
	if(threat != 0)
	{
		AttackAll(O, threat);
		SetStage(O, ST_STRIKE);
		return;
	}
	const int step = ((O.step >= 0) && (O.step < O.numPoints)) ? O.step : 0;
	const Vector goal = Ground(O.points[2 * step], O.points[2 * step + 1]);
	GoAll(O, goal);
	if((DistanceXZ(center, goal) < 50.0f) || (inStage > 100 * m_TPS))
	{
		O.step = (step + 1) % O.numPoints;
		SetStage(O, ST_MOVE);
	}
}

void CpuTactics::UpdateAmbush(Op &O, const TeamView &V)
{
	float health = 1.0f;
	const Vector center = Centroid(O, &health);
	const Vector site(O.site[0], 0.0f, O.site[1]);
	const int inStage = m_Turn - O.stageTurn;
	switch(O.stage)
	{
	case ST_MOVE:
		GoAll(O, Ground(site.x, site.z));
		if((DistanceXZ(center, site) < 45.0f) || (inStage > 120 * m_TPS))
		{
			HoldAll(O);
			SetStage(O, ST_HOLD);
		}
		return;
	case ST_HOLD:
	{
		// Hard springs the trap wider: a column is caught at 240 m, not one scout.
		const float spring = ProfileOf(m_Brain).lure ? 240.0f : 190.0f;
		const Handle prey = NearestHostile(O.team, site, spring, false);
		if(prey != 0)
		{
			VrvLog("Tactics: team %d ambush at (%.0f, %.0f) springs on %d", O.team, site.x, site.z, prey);
			AttackAll(O, prey);
			SetStage(O, ST_STRIKE);
			return;
		}
		if(inStage > 300 * m_TPS)
			Release(O, "nobody came");
		return;
	}
	case ST_STRIKE:
	default:
	{
		if(Retreating(O, V, center, health))
		{
			Release(O, "beaten back");
			return;
		}
		const bool live = (O.target != 0) && IsAround(O.target) && IsAlive2(O.target) &&
			Hostile(O.team, GetTeamNum(O.target)) && (DistanceXZ(Pos(O.target), site) < 260.0f);
		if(!live)
		{
			O.target = NearestHostile(O.team, site, 230.0f, false);
			if(O.target == 0)
			{
				// Back into hiding for the next ones.
				SetStage(O, ST_MOVE);
				return;
			}
		}
		AttackAll(O, O.target);
		return;
	}
	}
}

void CpuTactics::UpdateTower(Op &O, int Index, const TeamView &V)
{
	const Handle rig = O.rig;
	if((rig == 0) || !IsAround(rig) || !IsAlive2(rig) || (GetTeamNum(rig) != O.team) || IsPlayer(rig))
	{
		// Killed out there: that place waits a while.
		if((rig != 0) && !IsAlive2(rig))
			FailSite(O.team, Vector(O.site[0], 0.0f, O.site[1]));
		O.rig = 0;
		Release(O, "constructor lost");
		return;
	}
	if((O.pos < 0) || (O.pos >= O.numQueue))
	{
		Release(O, "nothing left to build");
		return;
	}
	const char *odf = O.queue[O.pos];
	const int inStage = m_Turn - O.stageTurn;
	const int command = GetCurrentCommand(rig);
	// Building is the rig's priority: a hurt rig never leaves its job here.
	// An idle, unoccupied rig is sent for repair by Execute() instead.
	const CachedODFInfo *info = GetCachedODFInfo(odf);
	const int cost = info ? info->scrapCost : 0;
	const Vector rigAt = Pos(rig);
	// On its way, more enemy craft about it than escorts, or hit with enemies
	// close: it turns home and the site waits a while.
	if(O.stage == ST_MOVE)
	{
		KeepUnits(O);
		const int enemies = HostileCombatNear(O.team, rigAt, kRIG_DANGER);
		int spireCover = 0;
		if(IsScionSpireTeam(O.team))
			for(int k = 0; k < m_NumThings; ++k)
				if((m_Things[k].team == O.team) && (m_Things[k].kind == K_TOWER) && (DistanceXZ(m_Things[k].pos, rigAt) < 200.0f))
					++spireCover;
		if((enemies > O.numUnits + spireCover) || ((enemies > 0) && (GetHealth(rig) < (spireCover > 0 ? 0.45f : 0.6f))))
		{
			FailSite(O.team, Vector(O.site[0], 0.0f, O.site[1]));
			const Vector home = V.hasHome ? Ground(V.home.x + V.dir.x * 60.0f, V.home.z + V.dir.z * 60.0f) : rigAt;
			Release(O, "enemies on the constructor's way");
			Goto(rig, home, 0);
			return;
		}
	}
	// The escorts keep 30 m behind the constructor, off the building's ground,
	// and take on enemies that come at it.
	if(O.numUnits > 0)
	{
		KeepUnits(O);
		const Handle threat = NearestHostile(O.team, rigAt, 160.0f, true);
		if(threat != 0)
			AttackAll(O, threat);
		else if(O.numUnits > 0)
		{
			float bx = rigAt.x - O.site[0], bz = rigAt.z - O.site[1];
			float length = sqrtf(bx * bx + bz * bz);
			if(length < 1.0f)
			{
				bx = -V.dir.x;
				bz = -V.dir.z;
				length = 1.0f;
			}
			GoAll(O, Ground(rigAt.x + bx / length * 30.0f, rigAt.z + bz / length * 30.0f));
		}
	}
	switch(O.stage)
	{
	case ST_MOVE:
	{
		// To a spot beside the site while the team saves up for the building;
		// a constructor still putting up the last one finishes it first.
		const Vector site(O.site[0], 0.0f, O.site[1]);
		const Vector at = Pos(rig);
		const bool finishing = (command == CMD_BUILD) || (command == CMD_DEPLOY);
		if((inStage > m_TPS) && !finishing && (command != CMD_GO) && (command != CMD_NONE) && (command != CMD_STOP))
		{
			Release(O, "the constructor was given another job");
			return;
		}
		if(finishing)
		{
			SaveUp(O, cost);
			if(inStage > ProfileOf(m_Brain).towerSave * m_TPS)
				Release(O, "the constructor did not finish the last building");
			return;
		}
		const float d = DistanceXZ(at, site);
		const Vector spot = (d > 30.0f) ? Ground(site.x + (at.x - site.x) * 25.0f / d, site.z + (at.z - site.z) * 25.0f / d) : at;
		if((d > 45.0f) && !((command == CMD_GO) && (DistanceXZ(GetCurrentCommandWhere(rig), spot) < 15.0f)))
			Goto(rig, spot, kTACTICS_PRIORITY);
		SaveUp(O, cost);
		if((O.bank >= cost) && ((d <= 60.0f) || (inStage > 90 * m_TPS)))
		{
			SetStage(O, ST_BUILD);
			return;
		}
		if(inStage > ProfileOf(m_Brain).towerSave * m_TPS)
		{
			Release(O, (O.bank < cost) ? "could not save up the scrap in time" : "the constructor did not get there");
			return;
		}
		if((inStage % (20 * m_TPS)) == 0)
			VrvLog("Tactics: team %d saves up for %s, %d of %d scrap, constructor %.0f m away", O.team, odf, O.bank, cost, d);
		return;
	}
	case ST_BUILD:
	{
		// The savings go back to the team right before the order, so the
		// building is paid from them.
		Refund(O, O.bank);
		if(GetScrap(O.team) < cost)
		{
			if(inStage > 30 * m_TPS)
				Release(O, "no scrap");
			return;
		}
		Build(rig, odf, kTACTICS_PRIORITY);
		SetStage(O, ST_PLACE);
		return;
	}
	case ST_PLACE:
	{
		// The destination goes straight to the rig: a path name made up here
		// was never created, so AddPathPoint refused it and Dropoff dropped
		// the whole build order (in play: every tower op timed out with the
		// constructor standing idle and the scrap put aside again).
		Dropoff(rig, Ground(O.site[0], O.site[1]), kTACTICS_PRIORITY);
		SetStage(O, ST_WAIT);
		return;
	}
	case ST_WAIT:
	default:
	{
		const Vector site(O.site[0], 0.0f, O.site[1]);
		Handle built = 0;
		for(int i = 0; (i < m_NumThings) && (built == 0); ++i)
		{
			const Thing &T = m_Things[i];
			if((T.team == O.team) && (T.odf != NULL) && (_stricmp(T.odf, odf) == 0) && (DistanceXZ(T.pos, site) < 45.0f))
				built = T.h;
		}
		if(built != 0)
		{
			KeepBuilt(O.team, built);
			O.step = 0;
			if(O.pos + 1 < O.numQueue)
			{
				// Up: the next building of the op, placed by its own rule.
				++O.pos;
				Vector next;
				const Vector anchor(O.anchor[0], 0.0f, O.anchor[1]);
				if(!PlaceFor(O.team, V, O.queue[O.pos], anchor, (O.homeMask & (1 << O.pos)) != 0, next))
				{
					Release(O, "no place for its next building");
					return;
				}
				VrvLog("Tactics: team %d %s up, %s goes to (%.0f, %.0f)", O.team, odf, O.queue[O.pos], next.x, next.z);
				O.site[0] = next.x;
				O.site[1] = next.z;
				SetStage(O, ST_MOVE);
				return;
			}
			++m_TowersBuilt[O.team];
			if(IsScionSpireTeam(O.team))
			{
				m_NextTower[O.team] = m_Turn + 4 * m_TPS;
				if(m_NextThink[O.team] > m_Turn + 4 * m_TPS)
					m_NextThink[O.team] = m_Turn + 4 * m_TPS;
			}
			VrvLog("Tactics: team %d %s stands at (%.0f, %.0f), %d of %d towers", O.team, odf, site.x, site.z, FieldTowersStanding(O.team, V),
				TowerLimit(O.team));
			Release(O, "built");
			return;
		}
		const bool working = (command == CMD_BUILD) || (command == CMD_DEPLOY) || (command == CMD_GO) || (command == CMD_DROPOFF);
		if(inStage > 150 * m_TPS || (!working && (inStage > 15 * m_TPS)))
		{
			FailSite(O.team, site);
			// If a placement spot beside the bunker was rejected by terrain/clearance,
			// try another spot around the same support before giving up the op.
			if(!working && (O.step < 3))
			{
				Vector retry;
				const Vector anchor(O.anchor[0], 0.0f, O.anchor[1]);
				if(PlaceFor(O.team, V, odf, anchor, (O.homeMask & (1 << O.pos)) != 0, retry))
				{
					++O.step;
					O.site[0] = retry.x;
					O.site[1] = retry.z;
					VrvLog("Tactics: team %d retries %s at (%.0f, %.0f) (attempt %d)", O.team, odf, retry.x, retry.z, O.step + 1);
					SetStage(O, ST_MOVE);
					return;
				}
			}
			Release(O, working ? "took too long" : "the constructor stopped");
		}
		return;
	}
	}
}

void CpuTactics::Update(Op &O, int Index, const TeamView &V)
{
	if(O.type == OP_TOWER)
	{
		UpdateTower(O, Index, V);
		return;
	}
	if(!KeepUnits(O))
	{
		// A raid wiped out on its way in or at the target: that target is
		// guarded better than it looked, so raids leave it alone a while.
		if((O.type == OP_RAID) && ((O.stage == ST_MOVE) || (O.stage == ST_STRIKE)) && (O.target != 0) && IsAround(O.target))
		{
			FailSite(O.team, Pos(O.target));
			VrvLog("Tactics: team %d lost a raid at %d, leaves that target alone for 4 minutes", O.team, O.target);
		}
		Release(O, "no craft left");
		return;
	}
	if(ServiceUnits(O) == 0)
	{
		Release(O, "away for service");
		return;
	}
	switch(O.type)
	{
	case OP_RAID:
		UpdateRaid(O, V);
		break;
	case OP_PATROL:
		UpdatePatrol(O, V);
		break;
	case OP_AMBUSH:
		UpdateAmbush(O, V);
		break;
	default:
		memset(&O, 0, sizeof(O));
		break;
	}
}

void CpuTactics::Execute(int Turn, int TPS)
{
	m_Turn = Turn;
	m_TPS = (TPS > 0) ? TPS : 10;
	if(!m_Configured || ((Turn % m_TPS) != 0))
		return;
	bool any = false;
	for(int t = 1; t < MAX_TEAMS; ++t)
		any = any || (m_TeamOn[t] != 0);
	if(!any)
		return;
	Scan();
	PocketStock();
	AiPocketTrips();
	for(int t = 1; t < MAX_TEAMS; ++t)
		if(m_TeamOn[t])
		{
			BuildView(t, m_View[t]);
			HomePods(t);
		}
	// Idle rigs heal themselves; one with a build order keeps building.
	RepairIdleRigs();
	// Free/AIP combat craft at low HP retreat to a repair pod or base when possible.
	RetreatWoundedUnits();
	for(int i = 0; i < MAX_OPS; ++i)
		if((m_Ops[i].type != OP_NONE) && (m_Ops[i].team > 0) && (m_Ops[i].team < MAX_TEAMS))
			Update(m_Ops[i], i, m_View[m_Ops[i].team]);
	PublishRetreatTrips();
	const Profile &P = ProfileOf(m_Brain);
	for(int t = 1; t < MAX_TEAMS; ++t)
	{
		if(!m_TeamOn[t] || (m_Turn < m_NextThink[t]))
			continue;
		const bool scion = IsScionSpireTeam(t);
		if(m_Turn < P.startSeconds * m_TPS)
		{
			if(!scion || (m_Turn < (P.startSeconds / 2) * m_TPS) || !m_View[t].hasHome || m_View[t].threatened)
				continue;
			m_NextThink[t] = m_Turn + P.thinkSeconds * m_TPS + (t % 3) * m_TPS;
			StartTower(t, m_View[t]);
			continue;
		}
		if(!BaseStands(t))
		{
			if(scion && m_View[t].hasHome && !m_View[t].threatened)
			{
				m_NextThink[t] = m_Turn + P.thinkSeconds * m_TPS + (t % 3) * m_TPS;
				StartTower(t, m_View[t]);
			}
			continue;
		}
		// Spread the teams over the think period.
		m_NextThink[t] = m_Turn + P.thinkSeconds * m_TPS + (t % 3) * m_TPS;
		Think(t, m_View[t]);
	}
	// What each team is up to, every two minutes (VRV.log only).
	if((m_Turn % (120 * m_TPS)) == 0)
		for(int t = 1; t < MAX_TEAMS; ++t)
		{
			if(!m_TeamOn[t] || !m_View[t].hasHome)
				continue;
			int free = 0;
			char busy[96] = "";
			for(int i = 0; i < m_NumThings; ++i)
			{
				const Thing &T = m_Things[i];
				free += FreeUnit(T, t) ? 1 : 0;
				// What the others do: command (owner) of each busy craft.
				if((T.team == t) && (T.kind == K_COMBAT) && T.mobile && !FreeUnit(T, t) && (strlen(busy) < sizeof(busy) - 12))
				{
					char one[16];
					sprintf_s(one, " %d%s", (int)GetCurrentCommand(T.h), Owns(T.h) ? "t" :
						(((m_FreeCheck != NULL) && !m_FreeCheck(m_FreeOwner, T.h)) ? "d" : ""));
					strcat_s(busy, one);
				}
			}
			static const char *const kPosture[] = { "behind", "even", "ahead" };
			VrvLog("Tactics: %d:00 team %d, %d free craft, %d/%d combat craft against it (%s): raids %d, patrols %d, ambushes %d, "
				"towers %d of %d standing%s%s%s, scrap %d of %d; busy craft commands:%s", m_Turn / (60 * m_TPS), t, free, m_View[t].ownCombat,
				m_View[t].enemyCombat, kPosture[m_View[t].posture + 1], CountOps(t, OP_RAID), CountOps(t, OP_PATROL), CountOps(t, OP_AMBUSH),
				FieldTowersStanding(t, m_View[t]), TowerLimit(t), CountOps(t, OP_TOWER) ? " (under way)" : "",
				(m_Waiting[t] != WAIT_NONE) ? " - waiting: " : "", (m_Waiting[t] != WAIT_NONE) ? kWAIT_NAME[m_Waiting[t]] : "",
				GetScrap(t), GetMaxScrap(t), busy);
		}
}

// --------------------------------------------------------------------------
// Save / load

// "CTC2". The first layout ("CTC1") was never in a release, but the builds
// before 0.3.11 that the owner played wrote it (test_1.sav, 20 October
// 2026). Its records are read and dropped and the tactics start afresh
// (CpuDirector::LoadTail): the game fails the whole load on a record left
// unread as on one read at another size. Its records, from that save: the
// header, five ints a team, the failed sites (floats) and their turns, and
// 24 operations of 52 ints.
static const int kTACTICS_MAGIC = 0x33435443;
static const int kTACTICS_MAGIC_2 = 0x32435443;
static const int kTACTICS_MAGIC_1 = 0x31435443;
static const int kTACTICS_1_TEAM_ARRAYS = 5;
static const int kTACTICS_1_OP_INTS = 24 * 52;

static void SkipFirstLayout(void)
{
	int perTeam[MAX_TEAMS];
	for(int k = 0; k < kTACTICS_1_TEAM_ARRAYS; ++k)
		if(!Read(perTeam, MAX_TEAMS))
			return;
	std::vector<float> sites(MAX_TEAMS * 2 * CpuTactics::MAX_FAILED_SITES);
	std::vector<int> ints(MAX_TEAMS * CpuTactics::MAX_FAILED_SITES);
	if(!Read(sites.data(), (int)sites.size()) || !Read(ints.data(), (int)ints.size()))
		return;
	ints.resize(kTACTICS_1_OP_INTS);
	Read(ints.data(), (int)ints.size());
}

bool CpuTactics::Save(void)
{
	int header[4] = { kTACTICS_MAGIC, m_Configured, m_Brain, m_ScrapLevel };
	bool ret = Write(header, 4);
	ret = ret && Write(m_TeamOn, MAX_TEAMS);
	ret = ret && Write(m_NextThink, MAX_TEAMS);
	ret = ret && Write(m_NextRaid, MAX_TEAMS);
	ret = ret && Write(m_TowersBuilt, MAX_TEAMS);
	ret = ret && Write(m_NextTower, MAX_TEAMS);
	ret = ret && Write(m_Round, MAX_TEAMS);
	ret = ret && Write(m_Started, MAX_TEAMS);
	ret = ret && Write(&m_FailedSite[0][0], MAX_TEAMS * 2 * MAX_FAILED_SITES);
	ret = ret && Write(&m_FailedUntil[0][0], MAX_TEAMS * MAX_FAILED_SITES);
	ret = ret && Write(&m_Built[0][0], MAX_TEAMS * MAX_BUILT_KEPT);
	ret = ret && Write(reinterpret_cast<int *>(m_Ops), (int)(sizeof(m_Ops) / sizeof(int)));
	ret = ret && Write(m_NextPod, MAX_TEAMS);
	ret = ret && Write(m_PodDoneTurn, MAX_TEAMS);
	return ret;
}

bool CpuTactics::Load(void)
{
	int header[4] = {};
	if(!Read(header, 4))
		return false;
	if(header[0] == kTACTICS_MAGIC_1)
	{
		SkipFirstLayout();
		return false;
	}
	if(header[0] == kTACTICS_MAGIC_2)
	{
		// The layout before the base pods: read it whole, then start the
		// tactics afresh so the stream stays where the next block begins.
		bool old = Read(m_TeamOn, MAX_TEAMS);
		old = old && Read(m_NextThink, MAX_TEAMS);
		old = old && Read(m_NextRaid, MAX_TEAMS);
		old = old && Read(m_TowersBuilt, MAX_TEAMS);
		old = old && Read(m_NextTower, MAX_TEAMS);
		old = old && Read(m_Round, MAX_TEAMS);
		old = old && Read(m_Started, MAX_TEAMS);
		old = old && Read(&m_FailedSite[0][0], MAX_TEAMS * 2 * MAX_FAILED_SITES);
		old = old && Read(&m_FailedUntil[0][0], MAX_TEAMS * MAX_FAILED_SITES);
		old = old && Read(&m_Built[0][0], MAX_TEAMS * MAX_BUILT_KEPT);
		old = old && Read(reinterpret_cast<int *>(m_Ops), (int)(sizeof(m_Ops) / sizeof(int)));
		(void)old;
		return false;
	}
	if(header[0] != kTACTICS_MAGIC)
		return false;
	bool ret = Read(m_TeamOn, MAX_TEAMS);
	ret = ret && Read(m_NextThink, MAX_TEAMS);
	ret = ret && Read(m_NextRaid, MAX_TEAMS);
	ret = ret && Read(m_TowersBuilt, MAX_TEAMS);
	ret = ret && Read(m_NextTower, MAX_TEAMS);
	ret = ret && Read(m_Round, MAX_TEAMS);
	ret = ret && Read(m_Started, MAX_TEAMS);
	ret = ret && Read(&m_FailedSite[0][0], MAX_TEAMS * 2 * MAX_FAILED_SITES);
	ret = ret && Read(&m_FailedUntil[0][0], MAX_TEAMS * MAX_FAILED_SITES);
	ret = ret && Read(&m_Built[0][0], MAX_TEAMS * MAX_BUILT_KEPT);
	ret = ret && Read(reinterpret_cast<int *>(m_Ops), (int)(sizeof(m_Ops) / sizeof(int)));
	ret = ret && Read(m_NextPod, MAX_TEAMS);
	ret = ret && Read(m_PodDoneTurn, MAX_TEAMS);
	if(!ret)
		return false;
	m_Configured = header[1] ? 1 : 0;
	m_Brain = header[2];
	m_ScrapLevel = header[3];
	if((m_Brain < EASY) || (m_Brain > HARD) || (m_ScrapLevel < SCRAP_LEGACY) || (m_ScrapLevel >= NUM_SCRAP_LEVELS))
		return false;
	m_ServiceTrips.clear();
	for(int t = 0; t < MAX_TEAMS; ++t)
		if((m_Round[t] < 0) || (m_Round[t] > 2))
			m_Round[t] = 0;
	memset(m_Waiting, 0, sizeof(m_Waiting));
	for(int i = 0; i < MAX_OPS; ++i)
	{
		Op &O = m_Ops[i];
		if((O.type < OP_NONE) || (O.type >= NUM_OP_TYPES) || (O.stage < 0) || (O.stage >= NUM_STAGES) ||
			(O.numUnits < 0) || (O.numUnits > MAX_OP_UNITS) || (O.numPoints < 0) || (O.numPoints > MAX_POINTS) ||
			(O.bank < 0) || ((O.type != OP_NONE) && ((O.team <= 0) || (O.team >= MAX_TEAMS))))
			return false;
		const float values[] = { O.goal[0], O.goal[1], O.flank[0], O.flank[1], O.rally[0], O.rally[1], O.site[0], O.site[1],
			O.anchor[0], O.anchor[1] };
		for(float v : values)
			if(!(fabsf(v) < 1.0e7f))
				return false;
		if((O.numQueue < 0) || (O.numQueue > MAX_QUEUE) || (O.pos < 0) || (O.pos > MAX_QUEUE))
			return false;
		for(int k = 0; k < MAX_QUEUE; ++k)
			O.queue[k][sizeof(O.queue[k]) - 1] = '\0';
	}
	int ops = 0;
	for(int i = 0; i < MAX_OPS; ++i)
		ops += (m_Ops[i].type != OP_NONE) ? 1 : 0;
	static const char *const kBrainName[] = { "Easy", "Medium", "Hard" };
	VrvLog("Tactics: loaded, computer brain %s, computer scrap %d/min%s, %d operation(s) running", kBrainName[m_Brain],
		ScrapPerMinute(m_ScrapLevel), (m_ScrapLevel == SCRAP_LEGACY) ? " (force-based)" : "", ops);
	return true;
}

void CpuTactics::PostLoad(void)
{
	ConvertHandles(&m_Built[0][0], MAX_TEAMS * MAX_BUILT_KEPT);
	for(int i = 0; i < MAX_OPS; ++i)
	{
		Op &O = m_Ops[i];
		if(O.type == OP_NONE)
			continue;
		ConvertHandles(&O.target, 1);
		ConvertHandles(&O.rig, 1);
		ConvertHandles(O.units, MAX_OP_UNITS);
	}
}
