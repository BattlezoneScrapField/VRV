#include "WorldObjectIndex.h"
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <vector>
#include <set>
#include "ScriptUtils.h"
#define private public
#include "AiDispatch.h"
#undef private
#include "NativeHover.h"
#include "TerrainEscape.h"

struct Object
{
	bool alive;
	int team;
	Vector pos;
};

static Object objects[64];
static bool player, deployed, deploying, undeploying, idle, selected;
static int fixtureWorld=0;
static int GetCurWorld() {return fixtureWorld;}
static Handle GetHandle(int sequence) {return sequence|(fixtureWorld<<20);}
static int ObjectIndex(Handle h) {return (h&0xfffff)+((h>>20)?32:0);}
static int GetLastEnemyShot(Handle) {return 0;}
static Vector velocity[64];
static Vector frontOf[64];
static Vector omegaOf[64];
static int velocityWrites;
static AiCommand command;
static Vector commandWhere;
static Handle commandWho;
static Handle nearestEnemy;
static float ammo;
static int stopCalls, deployCalls, undeployCalls;
static std::vector<Handle> gotoHandles;
static std::vector<Vector> gotoWhere;
// Multi-craft flights: each craft keeps its own command and deploy state.
static bool perCraft;
static AiCommand cmdOf[64];
static Vector whereOf[64];
static Handle whoOf[64];
static bool deployedOf[64];
static Vector dropAt[64];

static bool IsAround(Handle h) { const int i=ObjectIndex(h);return (i > 0) && (i < 64) && objects[i].alive; }
static int GetTeamNum(Handle h) { return objects[ObjectIndex(h)].team; }
static bool IsIdle(Handle) { return idle; }
static bool IsPlayer(Handle) { return player; }
static bool IsSelected(Handle) { return selected; }
static bool IsDeployed(Handle h) { return perCraft ? deployedOf[ObjectIndex(h)] : deployed; }
static bool IsDeploying(Handle) { return deploying; }
static bool IsUnDeploying(Handle) { return undeploying; }
static void GetPosition(Handle h, Vector &v) { v = objects[ObjectIndex(h)].pos; }
// A ledge 30 m up east of ledgeX (none unless a scenario sets one).
static float ledgeX = 1.0e9f;
static bool recoverySlope=false;
static float TerrainFindFloor(float x, float) { return recoverySlope?std::max(0.0f,std::min(100.0f,(x-80)*1.5f)):((x > ledgeX) ? 30.0f : 0.0f); }
static Vector GetVelocity(Handle h) { return velocity[ObjectIndex(h)]; }
static void SetVelocity(Handle h, const Vector &v) { velocity[ObjectIndex(h)] = v; ++velocityWrites; }
static void GetFront(Handle h, Vector &v) { v = frontOf[ObjectIndex(h)]; }
static Vector GetOmega(Handle h) { return omegaOf[ObjectIndex(h)]; }
static void SetOmega(Handle h, const Vector &w) { omegaOf[ObjectIndex(h)] = w; }
static AiCommand GetCurrentCommand(Handle h) { return perCraft ? cmdOf[ObjectIndex(h)] : command; }
static Vector GetCurrentCommandWhere(Handle h) { return perCraft ? whereOf[h] : commandWhere; }
static Handle GetCurrentWho(Handle h) { return perCraft ? whoOf[h] : commandWho; }
static void Stop(Handle h, int) { ++stopCalls; if(perCraft) cmdOf[h] = CMD_NONE; }
static void Goto(Handle h, const Vector &w, int)
{
	gotoHandles.push_back(h);
	gotoWhere.push_back(w);
	if(perCraft) { cmdOf[h] = CMD_GO; whereOf[h] = w; }
}
static void Deploy(Handle h);
// Air Raid: what the enemy has, what the raiding team sees of it.
static bool buildingOf[64], visibleOf[64], allied, networkOn;
static const char *classOf[64];
static float speedOf[64];
static int reloadCalls, repairCalls;
static void Attack(Handle h, Handle who, int)
{
	Deploy(h);
	if(perCraft) { cmdOf[h] = CMD_ATTACK; whoOf[h] = who; }
}
static void SetCommand(Handle h, int cmd, int)
{
	if(cmd == CMD_UNDEPLOY) ++undeployCalls;
	if(cmd == CMD_GET_RELOAD) ++reloadCalls;
	if(cmd == CMD_GET_REPAIR) ++repairCalls;
	if(cmd == CMD_DEPLOY) { Deploy(h); return; }
	if(perCraft) cmdOf[h] = (AiCommand)cmd;
}
static bool GetAllGameObjectHandles(size_t &count, Handle *out)
{
	count = 63;
	if(out) for(int i = 0; i < 63; ++i) out[i] = (Handle)(i + 1);
	return true;
}
static bool IsBuilding(Handle h) { return buildingOf[h]; }
static bool IsCraftButNotPerson(Handle h) { return !buildingOf[h] && (classOf[h] != NULL); }
static bool IsVisibleTo(Handle h, int) { return visibleOf[h]; }
static bool IsNetworkOn(void) { return networkOn; }
static bool IsTeamAllied(int, int) { return allied; }
static bool GetObjInfo(Handle h, int, char *out) { strcpy(out, classOf[h] ? classOf[h] : ""); return true; }
static float CraftSpeed(Handle h) { return speedOf[h]; }
static bool IsHeavyCraft(const char *c, float speed)
{
	return !strcmp(c, "CLASS_ASSAULTTANK") || !strcmp(c, "CLASS_WALKER") || ((speed > 0.0f) && (speed < 24.0f));
}
static float GetAmmo(Handle) { return ammo; }
// Escorts: health, the team's service bay and home, the guard order.
static float healthOf[64];
static Handle serviceBay, homeBay;
static float GetHealth(Handle h) { return healthOf[h]; }
static Handle GetObjectByTeamSlot(int, int slot)
{
	if(slot == DLL_TEAM_SLOT_SERVICE) return serviceBay;
	if(slot == DLL_TEAM_SLOT_RECYCLER) return homeBay;
	return 0;
}
static int defendCalls;
static void Defend2(Handle h, Handle who, int) { ++defendCalls; cmdOf[h] = CMD_DEFEND; whoOf[h] = who; }
// The playable map: terrain -2000..2000, no edge_path.
static float GetTerrainMinX(void) { return -2000.0f; }
static float GetTerrainMaxX(void) { return 2000.0f; }
static float GetTerrainMinZ(void) { return -2000.0f; }
static float GetTerrainMaxZ(void) { return 2000.0f; }
static bool GetPathPoints(const char *, size_t &count, float *) { count = 0; return false; }
static bool IsAlive2(Handle h) { return IsAround(h); }
static Handle GetNearestEnemy(Handle, bool, bool, float) { return nearestEnemy; }
// An escort's low-health fallback asks for the last shooter and a spot near
// the base; this fixture has neither, so the fallback declines.
static Handle GetWhoShotMe(Handle) { return 0; }
static Vector GroundNear(const Vector &w, float, float) { return w; }
static void VrvLog(const char *, ...) {}
static std::vector<unsigned char> apcStream;
static size_t apcRead;
template<class T> static bool Write(T *data, int count)
{
	const unsigned char *bytes = (const unsigned char *)data;
	apcStream.insert(apcStream.end(), bytes, bytes + sizeof(T) * count);
	return true;
}
template<class T> static bool Read(T *data, int count)
{
	const size_t size = sizeof(T) * count;
	if(apcRead + size > apcStream.size()) return false;
	memcpy(data, apcStream.data() + apcRead, size);
	apcRead += size;
	return true;
}
static void ConvertHandles(Handle *, int) {}
static float DistanceXZ(const Vector &a, const Vector &b)
{
	return sqrtf((a.x - b.x) * (a.x - b.x) + (a.z - b.z) * (a.z - b.z));
}

static void Deploy(Handle h)
{
	++deployCalls;
	if(perCraft) { deployedOf[h] = true; dropAt[h] = objects[h].pos; cmdOf[h] = CMD_NONE; }
}

// Unstick: ground east of steepX is a cliff wall; flat ground lies west.
static float steepX = 1.0e9f;
static bool IsFlatGround(float x, float, float = -1.0e9f, float = 0.55f, float = 12.0f) { return x < steepX; }
static Vector SafeGroundNear(const Vector &w, float, float) { return Vector(w.x - 30.0f, 0.0f, w.z); }
static int orderCalls;
void AiDispatch::OrderUnit(int) { ++orderCalls; }

AiDispatch::AiDispatch(void) { memset(this, 0, sizeof(*this)); m_ApcWaitSeconds = APC_WAIT_DEFAULT; }
AiDispatch::~AiDispatch(void) {vrv::hover::ForgetPrediction(this);}

#include "apc_orbit.inc"

static int checks, failures;
static void Check(bool good, const char *label)
{
	++checks;
	if(!good)
	{
		++failures;
		fprintf(stderr, "FAIL: %s\n", label);
	}
}

static void Reset(void)
{
	memset(objects, 0, sizeof(objects));
	memset(velocity, 0, sizeof(velocity));
	memset(omegaOf, 0, sizeof(omegaOf));
	for(int i = 0; i < 64; ++i) frontOf[i] = Vector(0.0f, 0.0f, 1.0f);
	for(int i = 0; i < 64; ++i) objects[i].alive = true;
	player = deployed = deploying = undeploying = selected = false;
	idle = true;
	velocityWrites = 0;
	command = CMD_NONE;
	commandWhere = Vector(0.0f, 0.0f, 0.0f);
	commandWho = 0;
	nearestEnemy = 0;
	ammo = 1.0f;
	stopCalls = deployCalls = undeployCalls = 0;
	gotoHandles.clear();
	gotoWhere.clear();
	perCraft = false;
	for(int i = 0; i < 64; ++i)
	{
		cmdOf[i] = CMD_NONE;
		whereOf[i] = Vector();
		whoOf[i] = 0;
		deployedOf[i] = false;
		dropAt[i] = Vector();
		buildingOf[i] = visibleOf[i] = false;
		classOf[i] = NULL;
		speedOf[i] = 0.0f;
	}
	allied = networkOn = false;
	reloadCalls = 0;
	for(int i = 0; i < 64; ++i) healthOf[i] = 1.0f;
	serviceBay = 0;
	homeBay = 0;
	defendCalls = 0;
}

static void AddApc(AiDispatch &d, int u, Handle h, float x, float z, float y);

// A human team's APC (team 1, no plan): Hunt is its Air Raid.
static void AddRaider(AiDispatch &d, int u, Handle h, float x, float z)
{
	AddApc(d, u, h, x, z, 75.0f);
	d.m_UnitTeam[u] = 1;
	d.m_TeamHasPlan[1] = false;
	objects[h].team = 1;
	cmdOf[h] = CMD_HUNT;
}

// An object of the enemy team 2.
static void AddEnemy(Handle h, float x, float z, const char *objClass, bool building, bool visible, float speed = 30.0f)
{
	objects[h].team = 2;
	objects[h].pos = Vector(x, 0.0f, z);
	objects[h].alive = true;
	classOf[h] = objClass;
	buildingOf[h] = building;
	visibleOf[h] = visible;
	speedOf[h] = speed;
}

// Squads that raid this target, and the craft on it.
static int SquadsOn(const AiDispatch &d, Handle target, int *craft)
{
	int squads[64], n = 0;
	*craft = 0;
	for(int u = 0; u < d.m_NumUnits; ++u)
	{
		if((d.m_ApcRaid[u] != AiDispatch::APC_RAID_ON) || (d.m_ApcTarget[u] != target))
			continue;
		++*craft;
		bool seen = false;
		for(int k = 0; k < n; ++k) seen = seen || (squads[k] == d.m_ApcSquad[u]);
		if(!seen) squads[n++] = d.m_ApcSquad[u];
	}
	return n;
}

static void AddApc(AiDispatch &d, int u, Handle h, float x, float z, float y)
{
	d.m_Unit[u] = h;
	d.m_UnitTeam[u] = 5;
	d.m_UnitRole[u] = AiDispatch::ROLE_APC;
	d.m_TeamHasPlan[5] = true;
	d.m_ApcSeen[u] = 0;
	d.m_ApcMode[u] = AiDispatch::APC_NATIVE;
	d.m_ApcTarget[u] = 0;
	if(u >= d.m_NumUnits) d.m_NumUnits = u + 1;
	objects[h].team = 5;
	objects[h].pos = Vector(x, y, z);
	objects[h].alive = true;
}

static float Distance2D(const Vector &a, const Vector &b)
{
	return sqrtf((a.x - b.x) * (a.x - b.x) + (a.z - b.z) * (a.z - b.z));
}

static float Speed2D(const Vector &v)
{
	return sqrtf(v.x * v.x + v.z * v.z);
}

// One simulation step at 10 TPS: controller then motion.
// The game's convention: a positive omega.y turns the nose from +z towards -x.
static void Turn(Handle h, float dt)
{
	const float a = omegaOf[h].y * dt, c = cosf(a), s = sinf(a);
	const Vector f = frontOf[h];
	frontOf[h] = Vector(f.x * c - f.z * s, 0.0f, f.z * c + f.x * s);
}

static void Step(AiDispatch &d, Handle h)
{
	d.MoveApcs(10);
	objects[h].pos.x += velocity[h].x / 10.0f;
	objects[h].pos.z += velocity[h].z / 10.0f;
	objects[h].pos.y = 75.0f;
	Turn(h, 0.1f);
}

static void StepPair(AiDispatch &d, int turns)
{
	for(int turn = 0; turn < turns; ++turn)
	{
		d.MoveApcs(10);
		for(Handle h = 1; h <= 2; ++h)
		{
			objects[h].pos.x += velocity[h].x / 10.0f;
			objects[h].pos.z += velocity[h].z / 10.0f;
			objects[h].pos.y = 75.0f;
		}
	}
}

// Velocity sequence of one APC in a fixed scenario, for the lockstep check.
static void OrbitRun(int turns, std::vector<float> &vx, std::vector<float> &vz)
{
	Reset();
	AiDispatch d;
	AddApc(d, 0, 1, 120.0f, 130.0f, 75.0f);
	for(int turn = 0; turn < turns; ++turn)
	{
		d.m_TurnCounter = turn;
		d.MoveApcs(10);
		vx.push_back(velocity[1].x);
		vz.push_back(velocity[1].z);
		objects[1].pos.x += velocity[1].x / 10.0f;
		objects[1].pos.z += velocity[1].z / 10.0f;
		objects[1].pos.y = 75.0f;
	}
}

int main()
{
	// One idle flying APC circles its anchor, keeping altitude.
	Reset();
	{
		AiDispatch d;
		AddApc(d, 0, 1, 100.0f, 100.0f, 75.0f);
		velocity[1] = Vector(0.0f, 1.5f, 0.0f);
		d.MoveApcs(10);
		Check(velocityWrites == 1, "one idle flying APC is given a velocity");
		Check(Speed2D(velocity[1]) > 5.0f && Speed2D(velocity[1]) <= kAPC_ORBIT_MAX_SPEED + 0.01f,
			"the first move heads for the circle at a legal speed");
		Check(velocity[1].y == 1.5f, "vertical velocity stays native");
		Check(fabsf(d.m_ApcAnchor[0] - 100.0f) < 0.01f && fabsf(d.m_ApcAnchor[1] - 100.0f) < 0.01f,
			"a lone APC anchors where it stopped");
		Check(d.m_ApcRadius[0] == kAPC_ORBIT_RADIUS, "the first slot gets the base radius");

		// Settle on the circle, then watch about one lap.
		for(int turn = 0; turn < 40; ++turn) Step(d, 1);
		float worst = 0.0f;
		float travelled = 0.0f;
		const Vector start = objects[1].pos;
		Vector last = start;
		const int lap = (int)(10.0f * 6.28318530718f * kAPC_ORBIT_RADIUS / kAPC_ORBIT_SPEED);
		for(int turn = 0; turn < lap - 10; ++turn)
		{
			Step(d, 1);
			const float off = fabsf(Distance2D(objects[1].pos, Vector(d.m_ApcAnchor[0], 0.0f, d.m_ApcAnchor[1]))
				- d.m_ApcRadius[0]);
			if(off > worst) worst = off;
			travelled += Distance2D(objects[1].pos, last);
			last = objects[1].pos;
		}
		Check(worst < 3.0f, "the steady APC stays on its circle");
		Check(Speed2D(velocity[1]) > 9.0f && Speed2D(velocity[1]) <= kAPC_ORBIT_SPEED + 0.01f,
			"the settled orbit runs at the configured cruise speed");
		Check(travelled > 80.0f, "the APC covers the circle at cruise speed");
		Check(travelled > 3.0f * Distance2D(objects[1].pos, start),
			"the path is a circle, not a straight run to a point");
		Check(objects[1].pos.y == 75.0f, "circling never changes altitude");
		// It flies nose first round the circle, never sideways or backwards.
		float worstHeading = 0.0f;
		for(int turn = 0; turn < 60; ++turn)
		{
			Step(d, 1);
			const float flying = atan2f(velocity[1].x, velocity[1].z), facing = atan2f(frontOf[1].x, frontOf[1].z);
			const float off = fabsf(ApcWrap(flying - facing));
			if(off > worstHeading) worstHeading = off;
		}
		Check(worstHeading < 0.35f, "a circling APC faces the way it flies");
		Check(fabsf(omegaOf[1].y - kAPC_ORBIT_SPEED / kAPC_ORBIT_RADIUS) < 0.3f,
			"its yaw rate is the circle's own turn, to the left");
		Check(omegaOf[1].x == 0.0f && omegaOf[1].z == 0.0f, "pitch and roll stay native");
	}

	// Two APCs idle in one spot get circles that do not cross.
	Reset();
	{
		AiDispatch d;
		AddApc(d, 0, 1, 300.0f, 300.0f, 75.0f);
		AddApc(d, 1, 2, 300.0f, 300.0f, 75.0f);
		d.MoveApcs(10);
		d.MoveApcs(10);
		const float centres = Distance2D(Vector(d.m_ApcAnchor[0], 0.0f, d.m_ApcAnchor[1]),
			Vector(d.m_ApcAnchor[2], 0.0f, d.m_ApcAnchor[3]));
		Check(centres < 0.01f, "two APCs stopped at one point wheel over that same point");
		Check(fabsf(d.m_ApcRadius[0] - d.m_ApcRadius[1]) >= kAPC_ORBIT_RADIUS_STEP - 0.01f,
			"they fly concentric rings far enough apart never to meet");

		StepPair(d, 60);
		float closest = 1e9f;
		float fastest = 0.0f;
		for(int turn = 0; turn < 100; ++turn)
		{
			d.MoveApcs(10);
			for(Handle h = 1; h <= 2; ++h)
			{
				objects[h].pos.x += velocity[h].x / 10.0f;
				objects[h].pos.z += velocity[h].z / 10.0f;
				objects[h].pos.y = 75.0f;
				if(Speed2D(velocity[h]) > fastest) fastest = Speed2D(velocity[h]);
			}
			const float apart = Distance2D(objects[1].pos, objects[2].pos);
			if(apart < closest) closest = apart;
		}
		Check(closest > kAPC_COLLISION, "two circling APCs stay clear of each other");
		// The outer ring climbs above the inner one; the inner keeps its height.
		for(int turn = 0; turn < 150; ++turn)
		{
			d.MoveApcs(10);
			for(Handle h = 1; h <= 2; ++h)
			{
				objects[h].pos.x += velocity[h].x / 10.0f;
				objects[h].pos.z += velocity[h].z / 10.0f;
				objects[h].pos.y += velocity[h].y / 10.0f;
				velocity[h].y = 0.0f; // the native process holds whatever height it is left at
			}
		}
		const Handle inner = (d.m_ApcRing[0] == 0) ? 1 : 2, outer = (inner == 1) ? 2 : 1;
		Check(fabsf(objects[inner].pos.y - 75.0f) < 0.01f, "the inner ring keeps the native altitude");
		Check(fabsf(objects[outer].pos.y - objects[inner].pos.y - kAPC_RING_LIFT) < 1.0f,
			"the outer ring flies one step higher, apart in height as well");
		Check(fastest <= kAPC_ORBIT_MAX_SPEED + 0.01f, "the separation push stays within the speed cap");
	}

	// Player-flown, deployed, transitioning, grounded, ordered and foreign
	// craft keep their own process and no orbit state.
	Reset();
	{
		AiDispatch d;
		AddApc(d, 0, 1, 100.0f, 100.0f, 75.0f);
		player = true;
		d.MoveApcs(10);
		Check(velocityWrites == 0, "an APC a human flies is never moved");
		player = false;
		deployed = true;
		d.MoveApcs(10);
		Check(velocityWrites == 0, "a deployed APC is never moved");
		deployed = false;
		deploying = true;
		d.MoveApcs(10);
		Check(velocityWrites == 0, "an APC mid-deploy is never moved");
		deploying = false;
		undeploying = true;
		d.MoveApcs(10);
		Check(velocityWrites == 0, "an APC taking off is never moved");
		undeploying = false;
		idle = false;
		d.MoveApcs(10);
		Check(velocityWrites == 0, "an APC busy with a command is never given orbit velocity");
		idle = true;
		objects[1].pos.y = 5.0f;
		d.MoveApcs(10);
		Check(velocityWrites == 0, "an APC on the ground is never moved");
		Check(d.m_ApcSeen[0] == 0, "no orbit state is kept for a craft the controller leaves alone");
		objects[1].pos.y = 75.0f;
		d.m_UnitRole[0] = AiDispatch::ROLE_PATROL;
		d.MoveApcs(10);
		Check(velocityWrites == 0, "a non-APC role is never moved");
		d.m_UnitRole[0] = AiDispatch::ROLE_APC;
		objects[1].alive = false;
		d.MoveApcs(10);
		Check(velocityWrites == 0, "a dead APC is never moved");
		objects[1].alive = true;
		objects[1].team = 6;
		d.MoveApcs(10);
		Check(velocityWrites == 0, "a slot whose craft changed team is never moved");
	}

	// Get Ammo must release a previous idle orbit's horizontal motion.
	Reset();
	{
		AiDispatch d;
		AddApc(d, 0, 1, 100.0f, 100.0f, 75.0f);
		d.MoveApcs(10);
		Check(velocityWrites == 1 && fabsf(velocity[1].x) + fabsf(velocity[1].z) > 1.0f,
			"the idle APC has orbit momentum before Get Ammo");
		const float lift = velocity[1].y;
		command = CMD_GET_RELOAD;
		idle = false;
		d.MoveApcs(10);
		Check(velocityWrites == 2 && velocity[1].x == 0.0f && velocity[1].z == 0.0f && velocity[1].y == lift,
			"Get Ammo clears the old orbit without changing lift");
		Check(omegaOf[1].y == 0.0f && command == CMD_GET_RELOAD,
			"Get Ammo keeps the native order and clears orbit yaw");
		d.MoveApcs(10);
		Check(velocityWrites == 2, "orbit motion is released only once for Get Ammo");
	}
	// Losing the work (an attack, a Go To) drops the old anchor.
	Reset();
	{
		AiDispatch d;
		AddApc(d, 0, 1, 100.0f, 100.0f, 75.0f);
		d.MoveApcs(10);
		Check(d.m_ApcSeen[0] == 1, "the orbit is live");
		objects[1].pos = Vector(400.0f, 75.0f, 400.0f);
		idle = false;
		d.MoveApcs(10);
		Check(d.m_ApcSeen[0] == 0, "an ordered APC loses its orbit");
		idle = true;
		d.MoveApcs(10);
		Check(d.m_ApcSeen[0] == 1 && d.m_ApcAnchor[0] > 399.0f,
			"after losing the craft the anchor is recaptured where it is now");
	}

	// One that starts facing backwards turns round within seconds.
	Reset();
	{
		AiDispatch d;
		AddApc(d, 0, 1, 100.0f, 100.0f, 75.0f);
		for(int turn = 0; turn < 40; ++turn) Step(d, 1);
		frontOf[1] = Vector(-velocity[1].x, 0.0f, -velocity[1].z);
		const float len = sqrtf(frontOf[1].x * frontOf[1].x + frontOf[1].z * frontOf[1].z);
		frontOf[1].x /= len; frontOf[1].z /= len;
		for(int turn = 0; turn < 40; ++turn) Step(d, 1);
		const float off = fabsf(ApcWrap(atan2f(velocity[1].x, velocity[1].z) - atan2f(frontOf[1].x, frontOf[1].z)));
		Check(off < 0.35f, "an APC facing backwards turns nose first within four seconds");
	}

	// The controller's own orders are known as its own (the radio stays quiet),
	// a player's are not.
	Reset();
	{
		AiDispatch d;
		AddApc(d, 0, 1, 100.0f, 100.0f, 75.0f);
		d.MoveApcs(10);
		Check(d.OwnsApcOrder(1, CMD_NONE, 0), "the idle circle is the controller's");
		Check(!d.OwnsApcOrder(1, CMD_ATTACK, 9), "a player's attack is not");
		objects[9].team = 6;
		objects[9].pos = Vector(600.0f, 0.0f, 600.0f);
		command = CMD_ATTACK;
		commandWho = 9;
		d.MoveApcs(10);
		commandWhere = gotoWhere.empty() ? Vector() : gotoWhere.back();
		Check(d.OwnsApcOrder(1, CMD_GO, 0), "an assault leg is the controller's");
		commandWhere = Vector(-50.0f, 0.0f, 900.0f);
		Check(!d.OwnsApcOrder(1, CMD_GO, 0), "a Go To somewhere else is the player's");
		Check(!d.OwnsApcOrder(2, CMD_NONE, 0), "a craft the controller does not fly is never claimed");
	}

	// Same input, same output: the orbit is lockstep deterministic.
	{
		std::vector<float> ax, az, bx, bz;
		OrbitRun(40, ax, az);
		OrbitRun(40, bx, bz);
		Check(ax == bx && az == bz, "two identical runs produce the same orbit velocities");
	}

	// A Go To far from its point is left to the native flight: no forced stop
	// and no injected velocity, so the craft still travels.
	Reset();
	{
		AiDispatch d;
		AddApc(d, 0, 1, 0.0f, 0.0f, 75.0f);
		command = CMD_GO;
		commandWhere = Vector(600.0f, 0.0f, 600.0f);
		d.MoveApcs(10);
		Check(stopCalls == 0, "a Go To far from its point is not interrupted");
		Check(velocityWrites == 0, "the native flight owns a travelling APC");
		Check(d.m_ApcMode[0] == AiDispatch::APC_HOLD, "the ordered point is remembered on the way");
	}

	// Near its ordered point the Go To is stopped before the engine lands the
	// craft, and the ordered point, not the stopping spot, becomes the anchor.
	Reset();
	{
		AiDispatch d;
		AddApc(d, 0, 1, 100.0f, 100.0f, 75.0f);
		command = CMD_GO;
		commandWhere = Vector(140.0f, 0.0f, 100.0f);
		d.MoveApcs(10);
		Check(stopCalls == 1, "a Go To is stopped short of the ordered point instead of landing");
		Check(velocityWrites == 0, "the stop is a command, not a velocity override");
		Check(objects[1].pos.y == 75.0f, "the craft is still in the air when the Go To ends");

		command = CMD_STOP; // the engine's acknowledgement of that stop
		d.MoveApcs(10);
		Check(stopCalls == 1, "the hold does not spam Stop while the engine catches up");

		command = CMD_NONE;
		idle = true;
		d.MoveApcs(10);
		Check(fabsf(d.m_ApcAnchor[0] - 140.0f) < 0.01f && fabsf(d.m_ApcAnchor[1] - 100.0f) < 0.01f,
			"the APC hovers over the point it was ordered to, not where it stopped");

		// It keeps circling that point and never settles on the ground.
		float nearest = 1e9f;
		for(int turn = 0; turn < 120; ++turn)
		{
			Step(d, 1);
			const float d2 = Distance2D(objects[1].pos, Vector(140.0f, 0.0f, 100.0f));
			if(d2 < nearest) nearest = d2;
		}
		Check(nearest > 5.0f, "the hold point stays a circle, not a landing pad");
		Check(objects[1].pos.y == 75.0f, "a held APC never loses altitude");
		Check(deployCalls == 0, "a Go To never unloads the APC");
	}

	// Go To Nav: the engine names the nav, and the command's place moves
	// along with the craft. The nav is the destination: the craft flies there
	// natively and is held over it, not stopped where it was (seen in play:
	// APCs sent to a nav circled on the spot).
	Reset();
	{
		AiDispatch d;
		AddApc(d, 0, 1, 0.0f, 0.0f, 75.0f);
		objects[7].pos = Vector(500.0f, 0.0f, -300.0f); // the nav
		objects[7].team = 5;
		command = CMD_GO;
		commandWho = 7;
		commandWhere = objects[1].pos; // follows the craft
		for(int turn = 0; turn < 20; ++turn)
		{
			objects[1].pos.x += 2.5f;
			commandWhere = objects[1].pos;
			d.MoveApcs(10);
		}
		Check(stopCalls == 0, "a Go To Nav is not stopped where the craft is");
		Check(velocityWrites == 0, "the native flight takes the craft to the nav");
		Check(d.m_ApcMode[0] == AiDispatch::APC_HOLD && fabsf(d.m_ApcStation[0] - 500.0f) < 0.01f &&
			fabsf(d.m_ApcStation[1] + 300.0f) < 0.01f, "the nav, not the command's moving place, is the hold point");
		objects[1].pos = Vector(470.0f, 75.0f, -300.0f);
		commandWhere = objects[1].pos;
		d.MoveApcs(10);
		Check(stopCalls == 1, "near the nav the Go To is held in the air");
		command = CMD_NONE;
		commandWho = 0;
		d.MoveApcs(10);
		Check(fabsf(d.m_ApcAnchor[0] - 500.0f) < 0.01f && fabsf(d.m_ApcAnchor[1] + 300.0f) < 0.01f,
			"the craft circles over the nav it was sent to");
	}
	// Go To on a base building the same way: the building is the destination.
	Reset();
	{
		AiDispatch d;
		AddApc(d, 0, 1, 0.0f, 0.0f, 75.0f);
		objects[8].pos = Vector(-400.0f, 0.0f, 0.0f);
		objects[8].team = 5;
		buildingOf[8] = true;
		command = CMD_GO;
		commandWho = 8;
		commandWhere = objects[1].pos;
		d.MoveApcs(10);
		Check(stopCalls == 0 && fabsf(d.m_ApcStation[0] + 400.0f) < 0.01f, "a Go To on a building flies to the building");
	}
	// A Go To to a point while the engine still names an old target: the point.
	Reset();
	{
		AiDispatch d;
		AddApc(d, 0, 1, 0.0f, 0.0f, 75.0f);
		objects[8].pos = Vector(-400.0f, 0.0f, 0.0f);
		command = CMD_GO;
		commandWho = 8;
		commandWhere = Vector(300.0f, 0.0f, 300.0f);
		d.MoveApcs(10);
		Check(stopCalls == 0 && fabsf(d.m_ApcStation[0] - 300.0f) < 0.01f && fabsf(d.m_ApcStation[1] - 300.0f) < 0.01f,
			"a Go To to a fixed point keeps that point whatever Who the engine still shows");
	}

	// The ground wait after a drop is the player's setting: the craft calls its
	// soldiers back after that many seconds of fighting, not sooner or later.
	for(int wait = 10; wait <= 120; wait += 110)
	{
		Reset();
		AiDispatch d;
		d.SetApcWaitSeconds(wait);
		Check(d.ApcWaitSeconds() == wait, "the ground wait takes a value in range");
		AddApc(d, 0, 1, 0.0f, 0.0f, 2.0f);
		d.m_ApcDropped[0] = 1;
		d.m_ApcPhase[0] = 0.0f;
		d.m_ApcTarget[0] = 9;
		objects[9].team = 6;
		objects[9].pos = Vector(30.0f, 0.0f, 0.0f);
		deployed = true;
		ammo = 0.0f; // every soldier is out
		for(int turn = 0; turn < 10 * wait - 5; ++turn) d.MoveApcs(10);
		Check(undeployCalls == 0, "the craft waits on the ground while its soldiers fight");
		for(int turn = 0; turn < 10; ++turn) d.MoveApcs(10);
		Check(undeployCalls == 1, "after the ground wait it calls its soldiers back");
	}
	{
		AiDispatch d;
		d.SetApcWaitSeconds(45);
		d.SetApcWaitSeconds(5);
		d.SetApcWaitSeconds(121);
		Check(d.ApcWaitSeconds() == 45, "a ground wait outside 10..120 s is ignored");
		AiDispatch e;
		Check(e.ApcWaitSeconds() == 30, "the ground wait is 30 s by default");
	}

	// Escorts: a hurt one goes for repair where the team has a bay or a truck,
	// retreats to its home base when it has neither (0.4.9 critical-HP
	// disengagement), is not ordered again on its way, and guards on otherwise.
	Reset();
	{
		perCraft = true;
		AiDispatch d;
		AddApc(d, 0, 1, 0.0f, 0.0f, 0.0f);
		d.m_UnitRole[0] = AiDispatch::ROLE_ESCORT;
		objects[3].team = 5; // the constructor it guards
		d.m_TeamConstructor[5] = 3;
		healthOf[1] = 0.2f;
		d.Escort(0);
		Check((defendCalls == 0) && (cmdOf[1] == CMD_NONE), "a hurt escort with no bay or truck does not guard on");
		objects[7].team = 5;
		objects[7].pos = Vector(0.0f, 0.0f, 300.0f);
		homeBay = 7;
		d.Escort(0);
		Check((cmdOf[1] == CMD_GO) && (gotoHandles.size() == 1), "a hurt escort with no service retreats to its home base");
		homeBay = 0;
		cmdOf[1] = CMD_NONE;
		const int guards = defendCalls;
		d.Escort(0);
		Check(defendCalls == guards, "an escort that declined to fall back is not ordered again");
		serviceBay = 9;
		d.Escort(0);
		Check(cmdOf[1] == CMD_GET_REPAIR, "a hurt escort goes for repair where the team has a service bay");
		cmdOf[1] = CMD_GET_REPAIR;
		const int before = defendCalls, repairs = repairCalls;
		d.Escort(0);
		Check((cmdOf[1] == CMD_GET_REPAIR) && (defendCalls == before) && (repairCalls == repairs), "an escort on its repair trip is left on it");
		serviceBay = 0;
		AddApc(d, 1, 2, 50.0f, 0.0f, 0.0f);
		d.m_UnitRole[1] = AiDispatch::ROLE_SERVICER;
		cmdOf[1] = CMD_NONE;
		d.Escort(0);
		Check(cmdOf[1] == CMD_GET_REPAIR, "a service truck of the team is a repair source too");
		healthOf[1] = 1.0f;
		ammo = 0.0f;
		cmdOf[1] = CMD_NONE;
		d.m_UnitRole[1] = AiDispatch::ROLE_NONE;
		d.Escort(0);
		Check((cmdOf[1] == CMD_DEFEND), "an empty escort with nothing to reload at guards on");
	}

	// An attack puts the APC on a station of its own around the target.
	Reset();
	{
		AiDispatch d;
		AddApc(d, 0, 1, 200.0f, 200.0f, 75.0f);
		AddApc(d, 1, 2, 240.0f, 200.0f, 75.0f);
		objects[9].team = 6;
		objects[9].pos = Vector(500.0f, 0.0f, 500.0f);
		command = CMD_ATTACK;
		commandWho = 9;
		d.MoveApcs(10);
		Check((int)gotoWhere.size() == 2, "each attacking APC is given its approach");
		if(gotoWhere.size() == 2)
		{
			Check(fabsf(DistanceXZ(gotoWhere[0], objects[9].pos) - kAPC_DROP_RADIUS) < 1.0f,
				"the first APC turns straight in to the station on its own side");
			Check(fabsf(DistanceXZ(gotoWhere[1], objects[9].pos) - kAPC_FLANK_RADIUS) < 1.0f,
				"the second flies round on the outer ring instead of following it in");
		}
		Check(fabsf(fabsf(ApcWrap(d.m_ApcBearing[0] - d.m_ApcBearing[1])) - 3.14159265f) < 0.01f,
			"the second APC takes the far side of the target");
		Check(deployCalls == 0, "an APC away from its station has not unloaded yet");
	}

	// The approach ends in the drop, and only at this APC's own station.
	Reset();
	{
		AiDispatch d;
		AddApc(d, 0, 1, 200.0f, 200.0f, 75.0f);
		objects[9].team = 6;
		objects[9].pos = Vector(500.0f, 0.0f, 500.0f);
		command = CMD_ATTACK;
		commandWho = 9;
		d.MoveApcs(10);
		Check(gotoWhere.size() == 1, "the attack approach is a Go To to the station");
		const Vector station = gotoWhere.empty() ? Vector() : gotoWhere[0];

		// The engine flies the craft to the station. Anywhere else it must
		// keep flying; on the station it unloads.
		objects[1].pos = Vector(station.x + 40.0f, 75.0f, station.z);
		command = CMD_GO;
		commandWhere = station;
		d.MoveApcs(10);
		Check(deployCalls == 0, "an APC short of its station does not unload");

		objects[1].pos = Vector(station.x + 3.0f, 75.0f, station.z + 2.0f);
		d.MoveApcs(10);
		Check(deployCalls == 1, "an APC on its own station unloads");
	}

	// An APC that starts on its station unloads at once.
	Reset();
	{
		AiDispatch d;
		AddApc(d, 0, 1, 555.0f, 500.0f, 75.0f);
		objects[9].team = 6;
		objects[9].pos = Vector(500.0f, 0.0f, 500.0f);
		command = CMD_ATTACK;
		commandWho = 9;
		d.MoveApcs(10);
		Check(deployCalls == 1, "an APC already on station unloads immediately");
	}

	// An empty APC has nothing to put down and starts no attack.
	Reset();
	{
		AiDispatch d;
		AddApc(d, 0, 1, 200.0f, 200.0f, 75.0f);
		objects[9].team = 6;
		objects[9].pos = Vector(350.0f, 0.0f, 200.0f);
		nearestEnemy = 9;
		ammo = 0.0f;
		d.MoveApc(0);
		Check(gotoWhere.empty(), "an empty APC is not sent to attack");
		ammo = 1.0f;
		d.MoveApc(0);
		Check(gotoWhere.size() == 1, "an APC with soldiers attacks an enemy in range through a station");
	}

	// A hand-issued attack on a dead target ends without a drop.
	Reset();
	{
		AiDispatch d;
		AddApc(d, 0, 1, 200.0f, 200.0f, 75.0f);
		command = CMD_ATTACK;
		commandWho = 12; // never marked alive in this scenario
		objects[12].alive = false;
		d.MoveApcs(10);
		Check(stopCalls == 1 && deployCalls == 0 && gotoWhere.empty(),
			"an attack on a dead target is dropped");
	}

	// An APC whose Go To ended on its station without unloading still drops
	// its soldiers there instead of sitting on the ground.
	Reset();
	{
		AiDispatch d;
		AddApc(d, 0, 1, 200.0f, 200.0f, 75.0f);
		objects[9].team = 6;
		objects[9].pos = Vector(500.0f, 0.0f, 500.0f);
		command = CMD_ATTACK;
		commandWho = 9;
		d.MoveApcs(10);
		const Vector station = gotoWhere.empty() ? Vector() : gotoWhere[0];
		objects[1].pos = Vector(station.x, 5.0f, station.z);
		command = CMD_NONE; // the engine finished the Go To and landed
		d.MoveApcs(10);
		Check(deployCalls == 1, "a finished approach on station unloads instead of idling on the ground");
	}

	// An APC that dropped its soldiers for our attack takes off again: the
	// ground is only a drop stop. Its own load is what it goes back for.
	Reset();
	{
		AiDispatch d;
		AddApc(d, 0, 1, 200.0f, 200.0f, 75.0f);
		objects[9].team = 6;
		objects[9].pos = Vector(500.0f, 0.0f, 500.0f);
		command = CMD_ATTACK;
		commandWho = 9;
		d.MoveApcs(10);
		const Vector station = gotoWhere.empty() ? Vector() : gotoWhere[0];

		// It reaches its station and puts the soldiers down.
		objects[1].pos = Vector(station.x, 75.0f, station.z);
		d.MoveApcs(10);
		Check(deployCalls == 1, "the APC unloads on its station");

		// Troops out: the craft waits while they fight the target, and goes
		// back up once it has fallen instead of staying down.
		deployCalls = 0;
		deployed = true;
		objects[1].pos = Vector(station.x, 5.0f, station.z);
		ammo = 0.0f;
		d.MoveApcs(10);
		Check(undeployCalls == 0, "an empty APC waits on the ground while its soldiers fight the target");
		objects[9].alive = false;
		nearestEnemy = 9;
		d.MoveApcs(10);
		Check(undeployCalls == 0, "with the target down it still waits while an enemy is near");
		nearestEnemy = 0;
		d.MoveApcs(10);
		Check(undeployCalls == 1, "an empty APC that dropped for our attack takes off again once the target falls");
		Check(velocityWrites == 0, "the take-off is native, not a velocity override");

		// A deploy the player ordered with a full load is left alone.
		Reset();
		AddApc(d, 0, 1, 200.0f, 200.0f, 5.0f);
		deployed = true;
		ammo = 1.0f;
		d.MoveApcs(10);
		Check(undeployCalls == 0, "a player-ordered deploy with soldiers aboard is not sent off");
	}

	// The engine lands a craft whose Go To finishes, so an APC can be down
	// before the DLL issues its Deploy. That landing still counts as the
	// attack's drop, and the craft goes back up once its soldiers are out.
	Reset();
	{
		AiDispatch d;
		AddApc(d, 0, 1, 200.0f, 200.0f, 75.0f);
		objects[9].team = 6;
		objects[9].pos = Vector(500.0f, 0.0f, 500.0f);
		command = CMD_ATTACK;
		commandWho = 9;
		d.MoveApcs(10);
		Check(d.m_ApcMode[0] == AiDispatch::APC_ATTACK, "an attack leaves the APC approaching its station");
		Check(gotoWhere.size() == 1, "an attack orders the APC to its own station");

		// Native landing before our Deploy: soldiers still aboard.
		deployed = true;
		ammo = 1.0f;
		d.MoveApcs(10);
		Check(d.m_ApcDropped[0] == 1, "a landing during the attack counts as our drop");
		Check(undeployCalls == 0, "a landed APC with soldiers aboard stays down");

		// Soldiers out: the craft takes off and circles again, at the latest
		// after the ground wait of fighting.
		ammo = 0.0f;
		for(int turn = 0; turn < 10 * d.m_ApcWaitSeconds + 5; ++turn) d.MoveApcs(10);
		Check(undeployCalls == 1, "an APC landed by the engine during its attack takes off when empty after the longest fight");
		// Still on its native drop attack when the fight is over: it goes up all the same.
		Reset();
		{
			AiDispatch e;
			AddApc(e, 0, 1, 0.0f, 0.0f, 2.0f);
			e.m_ApcDropped[0] = 1;
			e.m_ApcTarget[0] = 9;
			objects[9].team = 6;
			objects[9].alive = false;
			deployed = true;
			idle = false;
			command = CMD_ATTACK;
			commandWho = 9;
			ammo = 0.0f;
			e.MoveApcs(10);
			Check(undeployCalls == 1, "a craft still on its drop attack takes its soldiers back once the target is down");
		}
	}

	// A stale hold station is not adopted by a craft that stopped elsewhere.
	Reset();
	{
		AiDispatch d;
		AddApc(d, 0, 1, 100.0f, 100.0f, 75.0f);
		command = CMD_GO;
		commandWhere = Vector(140.0f, 0.0f, 100.0f);
		d.MoveApcs(10);
		command = CMD_STOP;
		d.MoveApcs(10);
		// The player flies the craft far away and stops it there.
		objects[1].pos = Vector(-800.0f, 75.0f, -800.0f);
		idle = false;
		command = CMD_STOP;
		d.MoveApcs(10);
		idle = true;
		command = CMD_NONE;
		d.MoveApcs(10);
		Check(fabsf(d.m_ApcAnchor[0] + 800.0f) < 0.01f && fabsf(d.m_ApcAnchor[1] + 800.0f) < 0.01f,
			"a stale ordered point is not adopted after the craft was flown elsewhere");
	}

	// Four APCs coming from one side: each takes its own side of the target,
	// bends round it on the outer ring and lands on its own station, so the
	// soldiers come down all around instead of in one heap.
	Reset();
	{
		perCraft = true;
		AiDispatch d;
		for(int i = 0; i < 4; ++i)
		{
			AddApc(d, i, (Handle)(1 + i), -420.0f - 15.0f * i, -25.0f * i, 75.0f);
			cmdOf[1 + i] = CMD_ATTACK;
			whoOf[1 + i] = 9;
		}
		objects[9].team = 6;
		objects[9].pos = Vector(0.0f, 0.0f, 0.0f);
		float closestFlank = 1e9f;
		int turns = 0;
		for(; (turns < 4000) && (deployCalls < 4); ++turns)
		{
			d.m_TurnCounter = turns;
			d.MoveApcs(10);
			for(Handle h = 1; h <= 4; ++h)
			{
				if(deployedOf[h] || (cmdOf[h] != CMD_GO))
					continue;
				// The engine flies the Go To at 25 m/s and ends it on arrival.
				const float dx = whereOf[h].x - objects[h].pos.x, dz = whereOf[h].z - objects[h].pos.z;
				const float left = sqrtf(dx * dx + dz * dz);
				if(left <= 2.5f)
				{
					objects[h].pos.x = whereOf[h].x;
					objects[h].pos.z = whereOf[h].z;
					cmdOf[h] = CMD_NONE;
				}
				else
				{
					objects[h].pos.x += dx / left * 2.5f;
					objects[h].pos.z += dz / left * 2.5f;
				}
				if(d.m_ApcMode[h - 1] == AiDispatch::APC_FLANK)
				{
					const float out = DistanceXZ(objects[h].pos, objects[9].pos);
					if(out < closestFlank) closestFlank = out;
				}
			}
		}
		Check(deployCalls == 4, "every APC of the assault lands and unloads");
		float sides[4];
		for(int i = 0; i < 4; ++i)
		{
			const Vector &drop = dropAt[1 + i];
			Check(fabsf(DistanceXZ(drop, objects[9].pos) - kAPC_DROP_RADIUS) <= kAPC_DROP_ARRIVE + 0.5f,
				"each APC unloads on its own station of the drop ring");
			sides[i] = atan2f(drop.z, drop.x);
		}
		float tightest = 10.0f;
		for(int i = 0; i < 4; ++i)
			for(int j = i + 1; j < 4; ++j)
			{
				const float apart = fabsf(ApcWrap(sides[i] - sides[j]));
				if(apart < tightest) tightest = apart;
			}
		Check(tightest > 1.2f, "four APCs come down on four different sides of the target");
		Check(closestFlank > kAPC_FLANK_RADIUS * 0.8f, "the flank legs bend round the target instead of crossing it");
		Check(turns < 4000, "the assault ends in a bounded time");
	}

	// Air Raid: six raiders and four seen buildings make three pairs, each on a
	// building of its own; the extractor is raided first.
	Reset();
	{
		perCraft = true;
		AiDispatch d;
		for(int i = 0; i < 6; ++i)
			AddRaider(d, i, (Handle)(1 + i), 10.0f * i, 0.0f);
		AddEnemy(20, 1000.0f, 0.0f, "CLASS_FACTORY", true, true);
		AddEnemy(21, 0.0f, 1000.0f, "CLASS_ARMORY", true, true);
		AddEnemy(22, -1000.0f, 0.0f, "CLASS_RECYCLER", true, true);
		AddEnemy(23, 0.0f, -1300.0f, "CLASS_EXTRACTOR", true, true);
		d.m_TurnCounter = 5;
		d.MoveApcs(10);
		int raiding = 0, ordered = 0;
		for(int i = 0; i < 6; ++i)
		{
			raiding += d.m_ApcRaid[i] == AiDispatch::APC_RAID_ON;
			ordered += cmdOf[1 + i] == CMD_GO;
		}
		Check(raiding == 6 && ordered == 6, "every APC given Hunt joins the raid and flies off at once");
		int covered = 0, crowded = 0, craft = 0;
		for(Handle t = 20; t <= 23; ++t)
		{
			const int squads = SquadsOn(d, t, &craft);
			covered += squads > 0;
			crowded += squads > 1;
			if(squads == 1) Check(craft == 2, "a squad of a six-craft raid is a pair");
		}
		Check(covered == 3 && crowded == 0, "three pairs take three different buildings, never one together");
		Check(SquadsOn(d, 23, &craft) == 1, "the extractor is a raid target before buildings nearer");
		Check(d.m_ApcSquad[0] == d.m_ApcSquad[1] && d.m_ApcTarget[0] == d.m_ApcTarget[1] &&
			fabsf(ApcWrap(d.m_ApcBearing[0] - d.m_ApcBearing[1])) > 1.0f,
			"squad mates go for one target from different sides");
	}

	// Five raiders, one building: a squad of three takes it, the other two
	// go for the heavy unit before the light one, not for the same building.
	Reset();
	{
		perCraft = true;
		AiDispatch d;
		for(int i = 0; i < 5; ++i)
			AddRaider(d, i, (Handle)(1 + i), 10.0f * i, 0.0f);
		AddEnemy(20, 800.0f, 0.0f, "CLASS_FACTORY", true, true);
		AddEnemy(21, 0.0f, 900.0f, "CLASS_ASSAULTTANK", false, true, 18.0f);
		AddEnemy(22, 0.0f, 200.0f, "CLASS_HOVER", false, true, 40.0f);
		d.MoveApcs(10);
		int craft = 0;
		Check(SquadsOn(d, 20, &craft) == 1 && craft == 3, "with one building the raid makes threes and one takes it");
		Check(SquadsOn(d, 21, &craft) == 1 && craft == 2, "the next squad goes for the heavy unit");
		Check(SquadsOn(d, 22, &craft) == 0, "the light unit waits while heavier prey is there");
	}

	// No building in sight: heavy units first, then any unit; one out of
	// sight is still raided when nothing else is left, a hidden unit never.
	Reset();
	{
		perCraft = true;
		AiDispatch d;
		AddRaider(d, 0, 1, 0.0f, 0.0f);
		AddRaider(d, 1, 2, 10.0f, 0.0f);
		AddEnemy(20, 300.0f, 0.0f, "CLASS_FACTORY", true, false);
		AddEnemy(21, 900.0f, 0.0f, "CLASS_WALKER", false, true, 12.0f);
		AddEnemy(22, 100.0f, 0.0f, "CLASS_WINGMAN", false, true, 40.0f);
		d.MoveApcs(10);
		Check(d.m_ApcTarget[0] == 21 && d.m_ApcTarget[1] == 21, "with no building seen the raid goes for the heavy unit");
		Check(d.m_ApcSquad[0] == d.m_ApcSquad[1], "two raiders are one squad");
	}
	Reset();
	{
		perCraft = true;
		AiDispatch d;
		AddRaider(d, 0, 1, 0.0f, 0.0f);
		AddEnemy(20, 900.0f, 0.0f, "CLASS_FACTORY", true, false);
		AddEnemy(21, 100.0f, 0.0f, "CLASS_WINGMAN", false, false, 40.0f);
		d.MoveApcs(10);
		Check(d.m_ApcTarget[0] == 20, "a building out of sight is raided when nothing is seen, a hidden unit never");
	}

	// In a network game every machine raids alike: sight is not asked.
	Reset();
	{
		perCraft = true;
		networkOn = true;
		AiDispatch d;
		AddRaider(d, 0, 1, 0.0f, 0.0f);
		AddEnemy(20, 900.0f, 0.0f, "CLASS_FACTORY", true, false);
		AddEnemy(21, 100.0f, 0.0f, "CLASS_WALKER", false, true, 12.0f);
		d.MoveApcs(10);
		Check(d.m_ApcTarget[0] == 20, "a network game raids the buildings that are there, seen or not");
	}

	// A building past the playable edge is never raided.
	Reset();
	{
		perCraft = true;
		AiDispatch d;
		AddRaider(d, 0, 1, 1900.0f, 0.0f);
		AddEnemy(20, 1990.0f, 0.0f, "CLASS_FACTORY", true, true);
		AddEnemy(21, 1000.0f, 0.0f, "CLASS_ARMORY", true, true);
		d.MoveApcs(10);
		Check(d.m_ApcTarget[0] == 21, "a raid skips the building at the map's edge for one inside");
	}

	// A computer team's Hunt stays its plan's own.
	Reset();
	{
		perCraft = true;
		AiDispatch d;
		AddApc(d, 0, 1, 0.0f, 0.0f, 75.0f);
		cmdOf[1] = CMD_HUNT;
		AddEnemy(20, 500.0f, 0.0f, "CLASS_FACTORY", true, true);
		d.MoveApcs(10);
		Check(d.m_ApcRaid[0] == AiDispatch::APC_RAID_NONE && gotoWhere.empty(), "a computer's Hunt is not an Air Raid");
	}

	// The squad's target falls: the raiders fly on to the next one at once;
	// the engine still showing Hunt does not start a new raid; a Go To of the
	// player's ends it.
	Reset();
	{
		perCraft = true;
		AiDispatch d;
		AddRaider(d, 0, 1, 0.0f, 0.0f);
		AddRaider(d, 1, 2, 10.0f, 0.0f);
		AddEnemy(20, 500.0f, 0.0f, "CLASS_FACTORY", true, true);
		AddEnemy(21, -900.0f, 0.0f, "CLASS_ARMORY", true, true);
		d.MoveApcs(10);
		Check(d.m_ApcTarget[0] == 20 && d.m_ApcTarget[1] == 20, "the pair raids the nearer building");
		const int squad = d.m_ApcSquad[0];
		cmdOf[1] = CMD_HUNT; // the engine has not shown our Go To yet
		d.MoveApcs(10);
		Check(d.m_ApcSquad[0] == squad && d.m_ApcRaid[0] == AiDispatch::APC_RAID_ON,
			"a raider still showing Hunt keeps its squad instead of starting over");
		cmdOf[1] = CMD_GO;
		whereOf[1] = gotoWhere.empty() ? Vector() : gotoWhere.front();
		d.m_ApcWaypoint[0] = whereOf[1].x; d.m_ApcWaypoint[1] = whereOf[1].z;
		d.m_ApcStation[0] = whereOf[1].x; d.m_ApcStation[1] = whereOf[1].z;
		objects[20].alive = false;
		const int stops = stopCalls;
		d.MoveApcs(10);
		Check(d.m_ApcTarget[0] == 21 && d.m_ApcTarget[1] == 21 && stopCalls == stops,
			"with its target gone the squad flies on to the next one without stopping");
		cmdOf[1] = CMD_GO;
		whereOf[1] = Vector(4000.0f, 0.0f, 4000.0f);
		d.MoveApcs(10);
		Check(d.m_ApcRaid[0] == AiDispatch::APC_RAID_NONE && d.m_ApcRaid[1] == AiDispatch::APC_RAID_ON,
			"the player's Go To ends that craft's raid only");
	}

	// Nothing to raid: the craft circles and looks again; a target that turns
	// up is taken.
	Reset();
	{
		perCraft = true;
		AiDispatch d;
		AddRaider(d, 0, 1, 0.0f, 0.0f);
		d.MoveApcs(10);
		Check(stopCalls == 1 && d.m_ApcRaid[0] == AiDispatch::APC_RAID_ON && gotoWhere.empty(),
			"with no enemy left the raider stops in the air and stays raiding");
		d.MoveApcs(10);
		Check(d.m_ApcSeen[0] == 1, "meanwhile it circles");
		AddEnemy(20, 600.0f, 0.0f, "CLASS_FACTORY", true, true);
		d.m_TurnCounter = 10;
		d.MoveApcs(10);
		Check(d.m_ApcTarget[0] == 20 && !gotoWhere.empty(), "a target that turns up is raided");
	}

	// An empty raider goes to refill its soldiers and rejoins full.
	Reset();
	{
		perCraft = true;
		AiDispatch d;
		AddRaider(d, 0, 1, 0.0f, 0.0f);
		cmdOf[1] = CMD_NONE;
		d.m_ApcRaid[0] = AiDispatch::APC_RAID_ON;
		d.m_ApcSquad[0] = 7;
		AddEnemy(20, 600.0f, 0.0f, "CLASS_FACTORY", true, true);
		ammo = 0.0f;
		d.MoveApcs(10);
		Check(reloadCalls == 1 && d.m_ApcRaid[0] == AiDispatch::APC_RAID_RELOAD && gotoWhere.empty(),
			"an empty raider goes to refill instead of raiding");
		Check(d.OwnsApcOrder(1, CMD_GET_RELOAD, 0), "the refill order is the raid's own");
		d.MoveApcs(10);
		Check(d.m_ApcRaid[0] == AiDispatch::APC_RAID_RELOAD, "the refill order keeps the raid");
		deployedOf[1] = true;
		cmdOf[1] = CMD_NONE;
		ammo = 1.0f;
		d.MoveApcs(10);
		Check(undeployCalls == 1 && d.m_ApcRaid[0] == AiDispatch::APC_RAID_ON, "refilled, it takes off back into the raid");
		deployedOf[1] = false;
		cmdOf[1] = CMD_NONE;
		d.MoveApcs(10);
		Check(d.m_ApcTarget[0] == 20 && !gotoWhere.empty(), "back in the air it raids again");
	}

	// A raider standing on the ground when the raid starts lifts off on our
	// Go To; standing there deployed is not taken for its drop.
	Reset();
	{
		perCraft = true;
		AiDispatch d;
		AddRaider(d, 0, 1, 0.0f, 0.0f);
		objects[1].pos.y = 2.0f;
		deployedOf[1] = true;
		AddEnemy(20, 600.0f, 0.0f, "CLASS_FACTORY", true, true);
		d.MoveApcs(10);
		Check(cmdOf[1] == CMD_GO && d.m_ApcRaid[0] == AiDispatch::APC_RAID_ON, "a landed raider is sent off");
		d.MoveApcs(10);
		Check((d.m_ApcMode[0] == AiDispatch::APC_FLANK || d.m_ApcMode[0] == AiDispatch::APC_ATTACK) && d.m_ApcDropped[0] == 0,
			"still deployed on its way up, it keeps its assault and has dropped nothing");
		deployedOf[1] = false;
		objects[1].pos.y = 75.0f;
		d.MoveApcs(10);
		Check(d.m_ApcRaid[0] == AiDispatch::APC_RAID_ON && (d.m_ApcMode[0] == AiDispatch::APC_FLANK || d.m_ApcMode[0] == AiDispatch::APC_ATTACK),
			"in the air it flies the assault, still raiding");
	}

	// A craft down for its drop that never empties (nobody aboard to put down)
	// still goes up after kAPC_GROUND_SECONDS instead of sitting there.
	Reset();
	{
		AiDispatch d;
		AddApc(d, 0, 1, 0.0f, 0.0f, 2.0f);
		d.m_ApcDropped[0] = 1;
		d.m_ApcPhase[0] = 0.0f;
		deployed = true;
		ammo = 1.0f;
		for(int turn = 0; turn < 10 * (int)kAPC_GROUND_SECONDS - 5; ++turn) d.MoveApcs(10);
		Check(undeployCalls == 0, "a full craft on its drop stays down a while for its soldiers");
		for(int turn = 0; turn < 10; ++turn) d.MoveApcs(10);
		Check(undeployCalls == 0 && gotoWhere.size() == 1 && d.m_ApcDropped[0] == 0,
			"and is lifted by a Go To after the longest ground stay, Undeploy being ignored by a craft with nobody aboard");
	}

	// The station keeps to the target's ground: never on a ledge above it.
	Reset();
	{
		AiDispatch d;
		AddApc(d, 0, 1, 0.0f, 0.0f, 75.0f);
		d.m_ApcBearing[0] = 0.0f;
		ledgeX = 50.0f;
		const Vector s = d.ApcStation(0, Vector(0.0f, 0.0f, 0.0f));
		ledgeX = 1.0e9f;
		Check(fabsf(s.x - 45.0f) < 0.01f && s.y == 0.0f, "a drop station on a ledge above the target moves in to its ground");
	}

	// Soldiers who cannot get back aboard are left; the craft takes off.
	Reset();
	{
		AiDispatch d;
		AddApc(d, 0, 1, 0.0f, 0.0f, 2.0f);
		d.m_ApcDropped[0] = AiDispatch::APC_BOARDING;
		d.m_ApcPhase[0] = 0.0f;
		deployed = true;
		ammo = 0.0f;
		for(int turn = 0; turn < 10 * (int)kAPC_BOARD_SECONDS - 5; ++turn) d.MoveApcs(10);
		Check(gotoWhere.empty(), "the craft waits a while for its soldiers to board");
		for(int turn = 0; turn < 10; ++turn) d.MoveApcs(10);
		Check(gotoWhere.size() == 1 && d.m_ApcDropped[0] == 0, "then takes off without the ones that could not reach it");
	}

	// The raid survives a save; a block from before Air Raid loads with none.
	{
		AiDispatch a;
		a.m_ApcRaid[2] = AiDispatch::APC_RAID_RELOAD;
		a.m_TeamEnhanceWeapons[2]=true;
		a.m_ApcSquad[2] = 641;
		apcStream.clear();
		apcRead = 0;
		Check(a.SaveApcs(), "the APC block with the raid is written");
		AiDispatch b;
		Check(b.LoadApcs() && b.m_ApcRaid[2] == AiDispatch::APC_RAID_RELOAD && b.m_ApcSquad[2] == 641 &&
			apcRead == apcStream.size() && b.m_TeamEnhanceWeapons[2], "a loaded game or a joiner keeps the raid, its squads and explicit weapon-upgrade policy");
		// T-739: the player's Enhance AI weapons switch. Off: a plan without
		// the key starts the team on stock weapons; on, or the plan's own key,
		// gives the old random upgrades. The switch survives a save or a join
		// (block TF) and keeps a later plan of the loaded game on it.
		{
			AiDispatch w;
			w.ApplyWeaponPolicy(3, false);
			Check(!w.EnhanceWeaponsOption() && !w.m_TeamEnhanceWeapons[3], "Enhance AI weapons off: a plan without the key keeps stock weapons");
			w.ApplyWeaponPolicy(3, true);
			Check(w.m_TeamEnhanceWeapons[3], "an AIP's own EnhanceAIWeapons key still turns the upgrades on");
			w.ApplyWeaponPolicy(3, false);
			Check(!w.m_TeamEnhanceWeapons[3], "the next plan without the key turns them off again");
			w.SetEnhanceWeaponsOption(true);
			w.ApplyWeaponPolicy(3, false);
			w.ApplyWeaponPolicy(0, false);
			w.ApplyWeaponPolicy(MAX_TEAMS, false);
			Check(w.EnhanceWeaponsOption() && w.m_TeamEnhanceWeapons[3] && !w.m_TeamEnhanceWeapons[0], "the player's switch gives every computer plan the upgrades");
			apcStream.clear();
			apcRead = 0;
			Check(w.SaveApcs(), "the APC block with the switch is written");
			AiDispatch v;
			Check(v.LoadApcs() && apcRead == apcStream.size() && v.EnhanceWeaponsOption() && v.m_TeamEnhanceWeapons[3],
				"a loaded game or a joiner keeps the player's Enhance AI weapons switch");
			v.ApplyWeaponPolicy(4, false);
			Check(v.m_TeamEnhanceWeapons[4], "a plan that starts after the load still follows the switch");
			// A TE block (0.4.2, before the switch): the teams' policy loads, the switch is off.
			apcStream.clear();
			apcRead = 0;
			Check(w.SaveApcs(), "the APC block is written again");
			int head = 0;
			memcpy(&head, apcStream.data(), sizeof(head));
			Check(head == AiDispatch::MAX_UNITS + kAPC_BLOCK_MINES, "the block is tagged TG: the idle mine planner's block follows it (T-335)");
			{
				const size_t end = apcStream.size();
				apcRead = 0;
				AiDispatch g;
				Check(g.LoadApcs() && apcRead == end && g.MinesFollow() && g.TacticsFollow() && g.EnhanceWeaponsOption(),
					"a TG block: the planner and then the tactics follow it, the switch is kept");
				// A TF block (0.4.2 with the switch, before T-335): the same content, no planner block after it.
				head = AiDispatch::MAX_UNITS + kAPC_BLOCK_OPTION;
				memcpy(apcStream.data(), &head, sizeof(head));
				apcRead = 0;
				AiDispatch f;
				Check(f.LoadApcs() && apcRead == end && !f.MinesFollow() && f.TacticsFollow() && f.EnhanceWeaponsOption(),
					"a TF save loads with its switch, the tactics follow and no planner block is read");
				apcRead = 0;
			}
			head = AiDispatch::MAX_UNITS + kAPC_BLOCK_WEAPONS;
			memcpy(apcStream.data(), &head, sizeof(head));
			apcStream.resize(apcStream.size() - sizeof(bool));
			AiDispatch u;
			u.m_EnhanceWeaponsOption = true;
			Check(u.LoadApcs() && apcRead == apcStream.size() && !u.EnhanceWeaponsOption() && u.m_TeamEnhanceWeapons[3],
				"a 0.4.2 save loads its teams' policy with the switch off");
			Check(!u.MinesFollow(), "and reads no planner block");
		}
		apcStream.clear();
		apcRead = 0;
		int count = AiDispatch::MAX_UNITS;
		Write(&count, 1);
		a.TransferApcs(false);
		AiDispatch c;
		c.m_ApcRaid[2] = AiDispatch::APC_RAID_ON;
		Check(c.LoadApcs() && c.m_ApcRaid[2] == AiDispatch::APC_RAID_NONE && apcRead == apcStream.size(),
			"an older save's APC block loads, with no raid");

		// A block with the raid but before the ground wait: the default wait.
		apcStream.clear();
		apcRead = 0;
		count = AiDispatch::MAX_UNITS + kAPC_BLOCK_RAID;
		Write(&count, 1);
		a.TransferApcs(false);
		Write(a.m_ApcRaid, AiDispatch::MAX_UNITS);
		Write(a.m_ApcSquad, AiDispatch::MAX_UNITS);
		AiDispatch f;
		f.m_ApcWaitSeconds = 77;
		Check(f.LoadApcs() && f.m_ApcWaitSeconds == 30 && f.m_ApcRaid[2] == AiDispatch::APC_RAID_RELOAD &&
			apcRead == apcStream.size(), "a 0.3.10 APC block loads with the default ground wait");

		// The ground wait travels with the game (save, network join).
		apcStream.clear();
		apcRead = 0;
		a.SetApcWaitSeconds(95);
		Check(a.SaveApcs(), "the APC block with the ground wait is written");
		AiDispatch g;
		Check(g.LoadApcs() && g.ApcWaitSeconds() == 95 && apcRead == apcStream.size(),
			"a loaded game or a joiner keeps the ground wait");
		apcStream.clear();
		apcRead = 0;
		a.m_ApcWaitSeconds = 500;
		a.SaveApcs();
		AiDispatch k;
		Check(!k.LoadApcs(), "a ground wait out of range is a damaged block");
		a.m_ApcWaitSeconds = 30;

		// Leader anchors and turret goals travel with the game as well.
		apcStream.clear();
		apcRead = 0;
		a.m_LeaderHandle[4] = 12;
		a.m_LeaderAnchor[8] = 310.0f;
		a.m_LeaderAnchor[9] = -45.0f;
		a.m_LeaderAnchorTurn[4] = 777;
		a.m_TurretGoal[10] = 120.0f;
		a.m_TurretGoal[11] = 64.0f;
		a.m_TurretGoalSet[5] = 1;
		Check(a.SaveApcs(), "the APC block with leaders and turret goals is written");
		AiDispatch m;
		Check(m.LoadApcs() && m.m_LeaderHandle[4] == 12 && m.m_LeaderAnchor[8] == 310.0f && m.m_LeaderAnchor[9] == -45.0f &&
			m.m_LeaderAnchorTurn[4] == 777 && m.m_TurretGoal[10] == 120.0f && m.m_TurretGoal[11] == 64.0f &&
			m.m_TurretGoalSet[5] == 1 && apcRead == apcStream.size(),
			"a loaded game or a joiner keeps the leaders' anchors and the turrets' checked goals");

		// A block from before them: fresh anchors, goals checked again.
		apcStream.clear();
		apcRead = 0;
		count = AiDispatch::MAX_UNITS + kAPC_BLOCK_WAIT;
		Write(&count, 1);
		a.TransferApcs(false);
		Write(a.m_ApcRaid, AiDispatch::MAX_UNITS);
		Write(a.m_ApcSquad, AiDispatch::MAX_UNITS);
		Write(&a.m_ApcWaitSeconds, 1);
		AiDispatch n;
		n.m_LeaderHandle[4] = 99;
		n.m_TurretGoalSet[5] = 1;
		Check(n.LoadApcs() && n.m_LeaderHandle[4] == 0 && n.m_TurretGoalSet[5] == 0 && apcRead == apcStream.size(),
			"a block without leaders or goals loads with none");
	}

	// The assault state survives a save: the block written is read back whole.
	{
		AiDispatch a;
		a.m_ApcMode[3] = AiDispatch::APC_FLANK;
		a.m_ApcBearing[3] = 1.25f;
		a.m_ApcWaypoint[6] = 40.0f;
		a.m_ApcRing[4] = 2;
		a.m_ApcTarget[3] = 9;
		a.m_ApcSeen[4] = 1;
		apcStream.clear();
		apcRead = 0;
		Check(a.SaveApcs(), "the APC block is written");
		AiDispatch b;
		Check(b.LoadApcs(), "the APC block is read back");
		Check(b.m_ApcMode[3] == AiDispatch::APC_FLANK && b.m_ApcBearing[3] == 1.25f && b.m_ApcWaypoint[6] == 40.0f &&
			b.m_ApcRing[4] == 2 && b.m_ApcTarget[3] == 9 && b.m_ApcSeen[4] == 1,
			"a loaded game or a network join resumes the same circles and assaults");
		Check(apcRead == apcStream.size(), "the reader takes exactly the bytes the writer wrote");
		apcStream.clear();
		apcRead = 0;
		a.m_ApcMode[0] = 99;
		a.m_ApcPhase[7] = NAN;
		a.m_ApcAnchor[20] = 3.0e30f;
		a.SaveApcs();
		AiDispatch c;
		Check(c.LoadApcs() && apcRead == apcStream.size(), "values out of range never make the save unreadable");
		Check(c.m_ApcMode[0] == AiDispatch::APC_NATIVE && c.m_ApcPhase[7] == 0.0f && c.m_ApcAnchor[20] == 0.0f &&
			c.m_ApcMode[3] == AiDispatch::APC_FLANK, "only the slots holding them are cleared");
	}

	// A computer craft stuck on a cliff wall under a moving order hops toward
	// flat ground; a hunter also takes a new order. Seen in play on Wireless:
	// two tanks sliding down a canyon wall and driving up it again.
	{
		Reset();
		AiDispatch d;
		const Handle h = 7;
		const int tps = 10;
		objects[h].team = 6;
		objects[h].pos = Vector(100.0f, 33.0f, 50.0f);recoverySlope=true;
		classOf[h] = "CLASS_WINGMAN";
		d.m_NumUnits = 1;
		d.m_Unit[0] = h;
		d.m_UnitTeam[0] = 6;
		d.m_UnitRole[0] = AiDispatch::ROLE_HUNT;
		command = CMD_GO;
		steepX = 0.0f;
		orderCalls = 0;
		d.m_TurnCounter = 0;
		d.Unstick(0, tps);
		Check(d.m_LeaderHandle[0] == h && velocityWrites == 0, "the first look only marks where the craft is");
		d.m_TurnCounter = 7 * tps;
		d.Unstick(0, tps);
		Check(velocityWrites == 0, "seven seconds without progress are not yet stuck");
		d.m_TurnCounter = 8 * tps;
		d.Unstick(0, tps);
		Check(velocityWrites == 0 && !gotoWhere.empty() && gotoWhere.back().x<100 && orderCalls == 0,
			"stuck on a slope: a checked ground detour replaces the old free vertical impulse");
		d.m_TurnCounter = 12 * tps;
		d.Unstick(0, tps);
		Check(velocityWrites == 0 && gotoWhere.size()==1, "recovery waits before issuing another detour");
		objects[h].pos = Vector(130.0f, 0.0f, 50.0f);
		d.m_TurnCounter = 17 * tps;
		d.Unstick(0, tps);
		Check(velocityWrites == 0 && d.m_LeaderAnchorTurn[0] == 17 * tps, "progress moves the mark on");
		steepX = 1.0e9f;
		d.m_TurnCounter = 30 * tps;
		d.Unstick(0, tps);
		Check(velocityWrites == 0, "standing still on flat ground is no trouble");
		steepX = 0.0f;
		command = CMD_NONE;
		d.m_TurnCounter = 45 * tps;
		d.Unstick(0, tps);
		Check(velocityWrites == 0, "a craft without a moving order is left alone");
		command = CMD_ATTACK;
		d.m_UnitRole[0] = AiDispatch::ROLE_NONE;
		d.m_TurnCounter = 60 * tps;
		d.Unstick(0, tps);
		Check(velocityWrites == 0 && orderCalls == 0, "the native AIP craft receives no free jet impulse");
		d.m_UnitRole[0] = AiDispatch::ROLE_TURRET;
		d.m_TurnCounter = 80 * tps;
		d.Unstick(0, tps);
		Check(velocityWrites == 0, "turrets are never hopped");
		steepX = 1.0e9f;recoverySlope=false;
	}

	// A fight that stalled on flat ground (Scion game 10.11.2026): Warriors under
	// the plan's Attack stood 15-18 s with the target 380-1200 m away, one pair
	// 62-80 m from the player's scavenger. AiDispatch::RestartStalledFight.
	{
		Reset();
		AiDispatch d;
		const Handle h = 7, target = 9, scav = 11;
		const int tps = 10;
		objects[h].team = 6;objects[target].team = 1;objects[scav].team = 1;
		objects[target].pos = Vector(400.0f, 0.0f, 0.0f);objects[scav].pos = Vector(70.0f, 0.0f, 0.0f);
		classOf[h] = "CLASS_HOVER";
		d.m_NumUnits = 1;d.m_Unit[0] = h;d.m_UnitTeam[0] = 6;d.m_UnitRole[0] = AiDispatch::ROLE_NONE;
		perCraft = true;cmdOf[h] = CMD_ATTACK;whoOf[h] = target;
		d.m_TurnCounter = 0;d.Unstick(0, tps);
		d.m_TurnCounter = 8 * tps;d.Unstick(0, tps);
		Check(whoOf[h] == target && deployCalls == 0 && d.m_LeaderAnchorTurn[0] == 0,
			"a stalled fight without an enemy in reach is only timed at eight seconds (the plan's group may still form)");
		d.m_TurnCounter = 15 * tps;d.Unstick(0, tps);
		Check(whoOf[h] == target && cmdOf[h] == CMD_ATTACK && deployCalls == 1 && d.m_LeaderAnchorTurn[0] == 15 * tps,
			"after fifteen seconds the plan's Attack is given again and the clock starts over");
		nearestEnemy = scav;
		d.m_TurnCounter = 23 * tps;d.Unstick(0, tps);
		Check(whoOf[h] == target && deployCalls == 1, "an unseen enemy in reach is not taken");
		visibleOf[scav] = true;
		d.m_TurnCounter = 31 * tps;d.Unstick(0, tps);
		Check(whoOf[h] == scav && deployCalls == 2, "a visible enemy in reach is taken after eight seconds");
		whoOf[h] = target;objects[target].pos = Vector(120.0f, 0.0f, 0.0f);
		d.m_TurnCounter = 50 * tps;d.Unstick(0, tps);
		Check(whoOf[h] == target && deployCalls == 2 && d.m_LeaderAnchorTurn[0] == 50 * tps,
			"a craft standing within reach of its target is fighting, not stalled");
		objects[target].pos = Vector(400.0f, 0.0f, 0.0f);velocity[h] = Vector(4.0f, 0.0f, 0.0f);
		d.m_TurnCounter = 70 * tps;d.Unstick(0, tps);
		Check(whoOf[h] == target && deployCalls == 2, "a craft still moving is not stalled");
		velocity[h] = Vector();cmdOf[h] = CMD_GO;
		d.m_TurnCounter = 90 * tps;d.Unstick(0, tps);
		Check(deployCalls == 2 && gotoHandles.empty(), "travel orders on flat ground are left alone");
	}

	// The engine plan parks an idle mortar bike on a look-at (T-943). The
	// command never moves the craft and never ends, and the engine's IsIdle
	// is false under any command, so the bike belonged to no AI layer and
	// stood for good: VRV.log showed an ivmbike_vsr on command 28 killed
	// under fire at 113 m, hits 0, aims 0. AiDispatch::Unstick.
	{
		Reset();
		AiDispatch d;
		const Handle h = 7, base = 9, raider = 11;
		const int tps = 10;
		objects[h].team = 6;objects[base].team = 1;objects[raider].team = 1;
		objects[base].pos = Vector(600.0f, 0.0f, 0.0f);
		objects[raider].pos = Vector(70.0f, 0.0f, 0.0f);
		classOf[h] = "CLASS_WINGMAN";
		d.m_NumUnits = 1;d.m_Unit[0] = h;d.m_UnitTeam[0] = 6;d.m_UnitRole[0] = AiDispatch::ROLE_NONE;
		perCraft = true;cmdOf[h] = CMD_LOOK_AT;whoOf[h] = base;
		steepX = 1.0e9f;
		d.m_TurnCounter = 0;d.Unstick(0, tps);
		d.m_TurnCounter = 8 * tps;d.Unstick(0, tps);
		Check(cmdOf[h] == CMD_LOOK_AT && deployCalls == 0 && stopCalls == 0,
			"a look at a far target with no enemy in reach is left alone at eight seconds");
		d.m_TurnCounter = 15 * tps;d.Unstick(0, tps);
		Check(stopCalls == 1 && cmdOf[h] == CMD_NONE,
			"a look at a far target with no enemy in reach is released after fifteen seconds");
		stopCalls = 0;cmdOf[h] = CMD_LOOK_AT;whoOf[h] = base;
		nearestEnemy = raider;
		d.m_TurnCounter = 23 * tps;d.Unstick(0, tps);
		Check(cmdOf[h] == CMD_ATTACK && whoOf[h] == raider && deployCalls == 1,
			"a parked mortar bike answers an unseen enemy in reach after eight seconds");
	}
	{
		Reset();
		AiDispatch d;
		const Handle h = 7;
		const int tps = 10;
		objects[h].team = 6;classOf[h] = "CLASS_WINGMAN";
		d.m_NumUnits = 1;d.m_Unit[0] = h;d.m_UnitTeam[0] = 6;d.m_UnitRole[0] = AiDispatch::ROLE_NONE;
		perCraft = true;cmdOf[h] = CMD_HUNT;whoOf[h] = 0;steepX = 1.0e9f;
		d.m_TurnCounter = 0;d.Unstick(0, tps);
		d.m_TurnCounter = 15 * tps;d.Unstick(0, tps);
		Check(stopCalls == 1 && cmdOf[h] == CMD_NONE,
			"a stalled computer hunter with no enemy in reach is released after fifteen seconds");
	}
	{
		Reset();
		AiDispatch d;
		const Handle h = 7, gone = 9;
		const int tps = 10;
		objects[h].team = 6;objects[gone].team = 1;objects[gone].alive = false;
		classOf[h] = "CLASS_WINGMAN";
		d.m_NumUnits = 1;d.m_Unit[0] = h;d.m_UnitTeam[0] = 6;d.m_UnitRole[0] = AiDispatch::ROLE_NONE;
		perCraft = true;cmdOf[h] = CMD_LOOK_AT;whoOf[h] = gone;
		steepX = 1.0e9f;
		d.m_TurnCounter = 0;d.Unstick(0, tps);
		d.m_TurnCounter = 8 * tps;d.Unstick(0, tps);
		Check(stopCalls == 1 && cmdOf[h] == CMD_NONE,
			"a look at a target that is gone is let go after eight seconds standing");
		d.m_TurnCounter = 16 * tps;d.Unstick(0, tps);
		Check(stopCalls == 1, "the let go is given once, not every second");
	}
	{
		Reset();
		AiDispatch d;
		const Handle h = 7, base = 9;
		const int tps = 10;
		objects[h].team = 6;objects[h].pos = Vector(100.0f, 33.0f, 50.0f);
		objects[base].team = 1;objects[base].pos = Vector(600.0f, 0.0f, 0.0f);
		classOf[h] = "CLASS_WINGMAN";
		d.m_NumUnits = 1;d.m_Unit[0] = h;d.m_UnitTeam[0] = 6;d.m_UnitRole[0] = AiDispatch::ROLE_NONE;
		perCraft = true;cmdOf[h] = CMD_LOOK_AT;whoOf[h] = base;
		steepX = 0.0f;recoverySlope = true;
		d.m_TurnCounter = 0;d.Unstick(0, tps);
		d.m_TurnCounter = 8 * tps;d.Unstick(0, tps);
		Check(gotoHandles.empty() && velocityWrites == 0,
			"a craft looking from a slope is not sent on a terrain detour it does not need");
		steepX = 1.0e9f;recoverySlope = false;
	}

	// T-846 (owner's Scion game 12.11.2026): craft under a who-0 service order
	// stood and turned for minutes. After eight seconds standing it is let go,
	// unless it waits by its team's service bay.
	for(int at = 0; at < 3; ++at)
	{
		Reset();
		AiDispatch d;
		const Handle h = 7, bay = 9;
		const int tps = 10;
		objects[h].team = 6;objects[h].pos = Vector(0.0f, 0.0f, 0.0f);
		objects[bay].team = 6;objects[bay].pos = (at == 2) ? Vector(40.0f, 0.0f, 0.0f) : Vector(500.0f, 0.0f, 0.0f);
		serviceBay = (at == 0) ? 0 : bay;
		classOf[h] = "CLASS_HOVER";
		d.m_NumUnits = 1;d.m_Unit[0] = h;d.m_UnitTeam[0] = 6;d.m_UnitRole[0] = AiDispatch::ROLE_NONE;
		perCraft = true;cmdOf[h] = CMD_GET_RELOAD;whoOf[h] = 0;
		d.m_TurnCounter = 0;d.Unstick(0, tps);
		d.m_TurnCounter = 7 * tps;d.Unstick(0, tps);
		Check(stopCalls == 0 && cmdOf[h] == CMD_GET_RELOAD, "a service order seven seconds old is not touched");
		d.m_TurnCounter = 8 * tps;d.Unstick(0, tps);
		if(at < 2)
			Check(stopCalls == 1 && cmdOf[h] == CMD_NONE, at == 0 ? "a who-0 reload with no bay is let go after eight seconds standing" :
				"a who-0 reload 500 m from the bay is let go after eight seconds standing");
		else
			Check(stopCalls == 0 && cmdOf[h] == CMD_GET_RELOAD, "a craft waiting 40 m from its bay is being served");
		serviceBay = 0;
	}
	{
		Reset();
		AiDispatch d;
		const Handle h = 7, pod = 9;
		const int tps = 10;
		objects[h].team = 6;classOf[h] = "CLASS_HOVER";
		d.m_NumUnits = 1;d.m_Unit[0] = h;d.m_UnitTeam[0] = 6;d.m_UnitRole[0] = AiDispatch::ROLE_NONE;
		perCraft = true;cmdOf[h] = CMD_GET_REPAIR;whoOf[h] = pod;
		d.m_TurnCounter = 0;d.Unstick(0, tps);
		d.m_TurnCounter = 8 * tps;d.Unstick(0, tps);
		Check(stopCalls == 0 && cmdOf[h] == CMD_GET_REPAIR, "a service order with its own target is left to the engine");
	}

	{
		Reset();AiDispatch direct;networkOn=true;perCraft=true;fixtureWorld=0;
		AddRaider(direct,0,1,0,0);classOf[1]="CLASS_APC";cmdOf[1]=CMD_GO;
		AddEnemy(20,200,0,"CLASS_FACTORY",true,true);
		Check(direct.RequestAirRaid(1,{1})==1 && direct.m_ApcRaid[0]==AiDispatch::APC_RAID_ON &&
			direct.m_ApcTarget[0]==20 && !gotoHandles.empty(),"explicit MPI Air Raid reaches the real raid controller without native Hunt persistence");
		const auto orders=gotoHandles.size();const int squad=direct.m_ApcSquad[0];
		fixtureWorld=1;
		Check(direct.RequestAirRaid(1,{1})==0 && gotoHandles.size()==orders && direct.m_ApcSquad[0]==squad,
			"prediction-world Air Raid cannot mutate jobs or issue native orders");
		fixtureWorld=0;
		Check(direct.RequestAirRaid(2,{1})==0 && direct.RequestAirRaid(1,{1,1})==0 && gotoHandles.size()==orders,
			"wrong owner and duplicate selections fail before any raid mutation");
		objects[2].team=1;classOf[2]="CLASS_SERVICE";
		Check(direct.RequestAirRaid(1,{1,2})==0 && gotoHandles.size()==orders,"mixed class selection cannot partially redirect a valid APC");
		classOf[2]="CLASS_APC";objects[2].pos=Vector(0,75,30);
		Check(direct.RequestAirRaid(1,{2})==1 && direct.FindUnit(2)>=0,"a valid untracked APC is registered before dispatch");
		player=true;Check(direct.RequestAirRaid(1,{1})==0,"a player-controlled APC cannot receive an autonomous raid");player=false;
		AiDispatch full;full.m_NumUnits=AiDispatch::MAX_UNITS;
		for(int i=0;i<AiDispatch::MAX_UNITS;++i) full.m_Unit[i]=1;
		const auto beforeFull=gotoHandles.size();
		Check(full.RequestAirRaid(1,{2})==0 && full.m_NumUnits==AiDispatch::MAX_UNITS && gotoHandles.size()==beforeFull,
			"full dispatcher rejects new APCs before issuing any order");
	}
	// Native worlds retain the trajectory captured with their own snapshot.
	for(int tps : {10,20,30}) {
		Reset();fixtureWorld=0;networkOn=true;perCraft=true;
		AiDispatch orbit;AddApc(orbit,0,1,100,100,75);
		orbit.MoveApcs(tps);
		objects[33]=objects[1];frontOf[33]=frontOf[1];velocity[33]=velocity[1];
		vrv::hover::CopyPrediction(1,1);
		const float sourcePhase=orbit.m_ApcPhase[0];
		fixtureWorld=1;velocity[33]=Vector();omegaOf[33]=Vector();
		vrv::hover::PredictWorld(1,100);
		Check(Speed2D(velocity[33])>5 && fabsf(omegaOf[33].y)>0,
			"predicted APC receives the captured orbit velocity and yaw");
		Check(orbit.m_ApcPhase[0]==sourcePhase,"prediction never advances authoritative orbit state");
		const int writes=velocityWrites;vrv::hover::PredictWorld(1,100);
		Check(velocityWrites==writes,"one predicted turn applies the orbit once");
		// A later world-zero job must not replace this world's old snapshot.
		fixtureWorld=0;cmdOf[1]=CMD_GET_RELOAD;orbit.MoveApcs(tps);
		fixtureWorld=1;velocity[33]=Vector();vrv::hover::PredictWorld(1,101);
		Check(Speed2D(velocity[33])>5,"later source orders cannot leak into an older prediction snapshot");
		cmdOf[33]=CMD_GET_RELOAD;vrv::hover::PredictWorld(1,102);
		Check(Speed2D(velocity[33])==0 && omegaOf[33].y==0,
			"predicted native reload releases orbit velocity and yaw");
		const int released=velocityWrites;vrv::hover::PredictWorld(1,103);
		Check(velocityWrites==released,"native predicted orders are left alone after handoff");
		// Re-copy the inactive source; no orbit is resurrected in catch-up.
		fixtureWorld=0;vrv::hover::CopyPrediction(1,1);
		fixtureWorld=1;cmdOf[33]=CMD_NONE;vrv::hover::PredictWorld(1,104);
		Check(velocityWrites==released,"snapshot after handoff does not resurrect an old orbit");
		fixtureWorld=0;cmdOf[1]=CMD_NONE;orbit.MoveApcs(tps);
		vrv::hover::CopyPrediction(1,2);fixtureWorld=2;player=true;
		const int pilot=velocityWrites;vrv::hover::PredictWorld(2,200);
		Check(velocityWrites==pilot,"a predicted human pilot retains all movement ownership");
		fixtureWorld=0;player=false;vrv::hover::ClearPrediction();
	}
	for(int tps : {10,20,30}) {
		Reset();fixtureWorld=0;networkOn=true;perCraft=true;
		AiDispatch orbit;AddApc(orbit,0,1,100,100,75);
		orbit.MoveApcs(tps);objects[33]=objects[1];frontOf[33]=frontOf[1];
		velocity[33]=velocity[1];omegaOf[33]=omegaOf[1];
		vrv::hover::CopyPrediction(1,1);
		for(int turn=1;turn<=tps*10;++turn) {
			fixtureWorld=0;orbit.MoveApcs(tps);
			fixtureWorld=1;vrv::hover::PredictWorld(1,turn);
			Check(Distance2D(velocity[1],velocity[33])<0.001f && fabsf(omegaOf[1].y-omegaOf[33].y)<0.001f,
				"source and prediction fly the same orbit through ten seconds of native steps");
			for(int h : {1,33}) {
				objects[h].pos.x+=velocity[h].x/tps;objects[h].pos.z+=velocity[h].z/tps;
				const float angle=atan2f(frontOf[h].x,frontOf[h].z)-omegaOf[h].y/tps;
				frontOf[h]=Vector(sinf(angle),0,cosf(angle));
			}
			if(turn%tps==0) {fixtureWorld=0;vrv::hover::CopyPrediction(1,1);}
		}
		fixtureWorld=0;vrv::hover::ClearPrediction();
	}
	{
		Reset();fixtureWorld=0;networkOn=true;int otherCalls=0;
		vrv::hover::RegisterPrediction(&otherCalls,[](void* owner,int,int) {++*static_cast<int*>(owner);},nullptr);
		{AiDispatch orbit;AddApc(orbit,0,1,100,100,75);orbit.MoveApcs(10);
		 vrv::hover::PredictWorld(0,300);Check(otherCalls==1,"APC registration retains the ace world callback");}
		vrv::hover::PredictWorld(0,301);
		Check(otherCalls==2,"APC teardown retains the other controller and removes its own callback");
		vrv::hover::ClearPrediction();
	}
	printf("%s: %d APC patrol checks, %d failures.\n", failures ? "FAIL" : "PASS", checks, failures);
	return failures ? 1 : 0;
}
