#include "WorldObjectIndex.h"
#include <cstdio>
#include <cstring>
#include <cmath>
#include <cstddef>
#include <vector>
#include <algorithm>
#include "ScriptUtils.h"
#define private public
#include "HealAll.h"
#undef private

enum { CMD_NONE, CMD_GO, CMD_ATTACK, CMD_DEFEND, CMD_FOLLOW, CMD_HUNT, CMD_STOP, CMD_SERVICE, CMD_DEPLOY, CMD_UNDEPLOY,
	CMD_GET_REPAIR, CMD_GET_RELOAD };
enum { DLL_TEAM_SLOT_RECYCLER, DLL_TEAM_SLOT_FACTORY, DLL_TEAM_SLOT_ARMORY, DLL_TEAM_SLOT_SERVICE };
enum { Get_GOClass, Get_CFG };

struct Object
{
	int team;
	bool alive, craft, person, building;
	float health;
	float ammo;
	int maxAmmo;
	int cmd, who;
	Vector pos, where;
	const char *cls, *cfg;
};

static Object objects[512];
static Handle bases[MAX_TEAMS][8];
static int checks, failures;
static bool reversedScan;
static bool alliedCommanders;
static bool defending[512];

static bool IsAround(Handle h) { return (h > 0) && (h < 512) && (objects[h].team != 0); }
static bool IsAlive2(Handle h) { return IsAround(h) && objects[h].alive; }
static int GetTeamNum(Handle h) { return objects[h].team; }
static bool IsTeamAllied(int a, int b) { return a == b || (alliedCommanders && ((a==1&&b==3)||(a==3&&b==1))); }
static bool IsPlayer(Handle) { return false; }
static bool IsCraftButNotPerson(Handle h) { return objects[h].craft; }
static bool IsCraftOrPerson(Handle h) { return objects[h].craft || objects[h].person; }
static bool IsBuilding(Handle h) { return objects[h].building; }
static float GetHealth(Handle h) { return objects[h].health; }
static float GetAmmo(Handle h) { return objects[h].ammo; }
static int GetMaxAmmo(Handle h) { return objects[h].maxAmmo; }
static void GetPosition(Handle h, Vector &v) { v = objects[h].pos; }
static Handle GetObjectByTeamSlot(int t, int s)
{
	return ((t >= 0) && (t < MAX_TEAMS) && (s >= 0) && (s < 8)) ? bases[t][s] : 0;
}
static int GetCurrentCommand(Handle h) { return objects[h].cmd; }
static Handle GetCurrentWho(Handle h) { return objects[h].who; }
static Vector GetCurrentCommandWhere(Handle h) { return objects[h].where; }
static float TerrainFindFloor(float, float) { return 0.0f; }
static void GetObjInfo(Handle h, int field, char *out)
{
	out[0] = '\0';
	if(field == Get_GOClass) strcpy_s(out, 64, objects[h].cls ? objects[h].cls : "CLASS_WINGMAN");
	else if(field == Get_CFG) strcpy_s(out, 64, objects[h].cfg ? objects[h].cfg : "wingman");
}
static bool GetAllGameObjectHandles(size_t &count, Handle *out)
{
	count = 0;
	for(Handle h = 1; h < 512; ++h)
		if(IsAround(h))
		{
			if(out) out[count] = h;
			++count;
		}
	if(out && reversedScan) for(size_t i=0;i<count/2;++i) {const Handle h=out[i];out[i]=out[count-1-i];out[count-1-i]=h;}
	return true;
}
static float CraftSpeed(Handle) { return 24.0f; }
static bool IsHeavyCraft(const char *c, float) { return !strcmp(c,"CLASS_ASSAULTTANK") || !strcmp(c,"CLASS_WALKER") || !strcmp(c,"CLASS_ARTILLERY"); }
static Vector GroundNear(const Vector &v, float, float) { return v; }
static float DistanceSquared3(const Vector &a, const Vector &b)
{
	return (a.x-b.x)*(a.x-b.x) + (a.y-b.y)*(a.y-b.y) + (a.z-b.z)*(a.z-b.z);
}
static float DistanceXZ(const Vector &a, const Vector &b)
{
	return sqrtf((a.x-b.x)*(a.x-b.x) + (a.z-b.z)*(a.z-b.z));
}
static void Goto(Handle h, const Vector &v, int) { objects[h].cmd = CMD_GO; objects[h].where = v; objects[h].who = 0; }
static void Stop(Handle h, int) { objects[h].cmd = CMD_NONE; objects[h].who = 0; }
static void Service(Handle h, Handle who, int) { objects[h].cmd = CMD_SERVICE; objects[h].who = who; }
static void Follow(Handle h, Handle who, int) { objects[h].cmd = CMD_FOLLOW; objects[h].who = who; }
static void VrvLog(const char *, ...) {}
// The save stream: bytes, ints as four each (the SDK's Read/Write overloads).
static std::vector<unsigned char> saved;
static size_t cursor;
static bool Read(void *p, int n) { if((n < 0) || (cursor + n > saved.size())) return false; if(n) memcpy(p, saved.data() + cursor, n); cursor += n; return true; }
static bool Read(int *p, int n) { return Read((void *)p, n * 4); }
static bool Write(const void *p, int n) { if(n < 0) return false; const unsigned char *b = (const unsigned char *)p; saved.insert(saved.end(), b, b + n); return true; }
static bool Write(int *p, int n) { return Write((const void *)p, n * 4); }
static void ConvertHandles(Handle *, int) {}

class UnitDefense
{
public:
	bool HasJob(Handle) const;
};
bool UnitDefense::HasJob(Handle h) const { return h>0&&h<512&&defending[h]; }

#include "heal_impl.inc"

static void Check(bool good, const char *label)
{
	++checks;
	if(!good)
	{
		++failures;
		fprintf(stderr, "FAIL: %s\n", label);
	}
}

static void Reset(HealAll &h)
{
	memset(objects, 0, sizeof(objects));
	memset(bases, 0, sizeof(bases));
	reversedScan=false;alliedCommanders=false;
	memset(defending,0,sizeof(defending));
	for(int i = 0; i < 512; ++i)
	{
		objects[i].alive = true;
		objects[i].health = 1.0f;
		objects[i].ammo = 1.0f;
		objects[i].maxAmmo = 100;
	}
	objects[1].team = 1; objects[1].craft = true;
	objects[1].cls = "CLASS_SERVICE"; objects[1].cfg = "service";
	objects[2].team = 1; objects[2].building = true;
	objects[2].cls = "CLASS_RECYCLER"; objects[2].cfg = "recycler";
	bases[1][DLL_TEAM_SLOT_RECYCLER] = 2;
	h = HealAll();
	h.m_NumTrucks = 1;
	h.m_Truck[0].h = 1;
	h.m_Turn = 100;
	h.m_TPS = 10;
}

static UnitDefense defense;

int main()
{
	HealAll h;
	Check(h.GetSettings().Mode==HealAll::MODE_BASE,"Heal All defaults to repairing the base");
	// Commander and Thug may own separate squads on one allied side.
	for(int medicTeam:{1,3}) for(bool reversed:{false,true}) {
		Reset(h);alliedCommanders=true;reversedScan=reversed;
		const int patientTeam=medicTeam==1?3:1;
		objects[1].team=medicTeam;objects[1].pos=Vector(600,0,0);
		objects[450].team=patientTeam;objects[450].craft=true;objects[450].cls="CLASS_WALKER";
		objects[450].pos=Vector(650,0,0);objects[450].health=.4f;
		h.m_Settings.Mode=HealAll::MODE_MEDICS;h.m_Truck[0].job=1;
		h.Plan(medicTeam,10,defense);
		Check(h.m_Truck[0].role==HealAll::ROLE_MEDIC&&h.m_Truck[0].patient==450,
			"commander and Thug medics both accept an allied heavy as their assigned patient");
		h.LookMedic(0);
		Check(objects[1].cmd==CMD_SERVICE&&objects[1].who==450,"allied patient assignment issues native Service in both directions");
		Check(h.FieldMedic(450)==1,"allied assigned medics provide field supply coverage");
		objects[450].team=2;h.m_Turn+=10;h.LookMedic(0);
		Check(h.m_Truck[0].patient==0,"an allied patient captured by the enemy immediately loses medic coverage");
		Reset(h);alliedCommanders=true;reversedScan=reversed;objects[1].team=medicTeam;
		objects[2].team=patientTeam;bases[1][0]=0;bases[patientTeam][0]=2;objects[2].health=.5f;
		Handle call=0;
		Check(h.BaseCalls(medicTeam,&call,1)==1&&call==2,"allied recycler uses its emergency threshold for commander and Thug trucks");
		objects[2].health=.8f;h.m_Truck[0].job=1;h.m_Truck[0].role=HealAll::ROLE_BASE;h.m_Truck[0].call=2;
		Check(h.BaseCalls(medicTeam,&call,1)==1&&call==2,"allied emergency repairs continue above their start threshold until healed");
		objects[2].health=1;objects[1].pos=Vector(600,0,0);h.m_Truck[0].role=HealAll::ROLE_NONE;
		h.LookBase(0,10);
		Check(objects[1].cmd==CMD_GO&&objects[1].where.x==0,"an idle baseless medic returns to its ally's recycler");
		h.m_Turn+=10;
		Check(!h.PlayerOrder(0,CMD_GO),"returning to an allied recycler preserves Heal All after the handoff window");
		for(int mode:{HealAll::MODE_MEDICS,HealAll::MODE_DEFEND}) {
			Reset(h);alliedCommanders=true;reversedScan=reversed;objects[1].team=medicTeam;
			h.m_Settings.Mode=mode;h.m_Truck[0].job=1;
			objects[451].team=patientTeam;objects[451].craft=true;objects[451].cls="CLASS_WINGMAN";
			objects[451].pos=Vector(600,0,0);objects[451].health=.4f;defending[451]=true;
			h.Plan(medicTeam,10,defense);
			Check(h.m_Truck[0].patient==451,"Medics and Defend medics assign allied light craft in either ownership direction");
			if(mode==HealAll::MODE_DEFEND) {
				defending[451]=false;h.Plan(medicTeam,10,defense);
				Check(h.m_Truck[0].patient==0,"Defend medics retain their order filter for allied patients");
			}
		}
		Reset(h);alliedCommanders=true;objects[1].team=medicTeam;
		objects[452]=objects[1];objects[452].team=patientTeam;objects[452].health=.5f;
		Check(h.HealTarget(1)==452,"commander and Thug service trucks repair one another in Base mode");
	}
	for(bool reversed:{false,true}) {
		Reset(h);reversedScan=reversed;h.m_Truck[0].job=1;
		h.m_Settings.Mode=HealAll::MODE_MEDICS;
		objects[1].pos=Vector(600,0,0);
		for(int p=3;p<=4;++p) {
			objects[p].team=1;objects[p].craft=true;objects[p].cls="CLASS_WINGMAN";
			objects[p].pos=Vector(p==3?500.0f:700.0f,0,0);objects[p].health=.5f;
		}
		h.Plan(1,10,defense);
		Check(h.m_Truck[0].patient==3,"equal-distance patient assignment is identical under reversed peer object enumeration");
	}
	for(bool reversed:{false,true}) {
		Reset(h);h.m_Settings.Mode=HealAll::MODE_MEDICS;
		objects[1].pos=Vector(600,0,-60);objects[5]=objects[1];objects[5].pos.z=60;
		h.m_NumTrucks=2;h.m_Truck[0].h=reversed?5:1;h.m_Truck[1].h=reversed?1:5;
		h.m_Truck[0].job=h.m_Truck[1].job=1;
		for(int p=3;p<=4;++p) {objects[p].team=1;objects[p].craft=true;objects[p].pos=Vector(p==3?500.0f:700.0f,0,0);}
		h.Plan(1,10,defense);
		const int first=h.m_Truck[0].h==1?0:1;
		Check(h.m_Truck[first].patient==3,"equal-distance medic pairing ignores peer-local truck registration order");
	}
	for(bool reversed:{false,true}) {
		Reset(h);reversedScan=reversed;h.m_Settings.Mode=HealAll::MODE_MEDICS;
		for(int p=3;p<203;++p) {objects[p].team=1;objects[p].craft=true;objects[p].pos=Vector(1000.0f+10*(p-3),0,0);}
		Check(h.FindPatients(1,defense)==HealAll::MAX_PATIENTS&&h.m_Patient[0].h==3&&
			h.m_Patient[HealAll::MAX_PATIENTS-1].h==3+HealAll::MAX_PATIENTS-1,
			"patient capacity takes the same canonical subset on peers with reversed enumeration");
		Reset(h);reversedScan=reversed;
		for(int p=3;p<=4;++p) {objects[p].team=1;objects[p].craft=true;objects[p].pos=Vector(500,0,0);}
		Check(h.FindPatients(1,defense)==0,"indistinguishable overlapping patients defer assignment instead of using local handles");
		Reset(h);reversedScan=reversed;
		for(int p=3;p<=4;++p) {objects[p].team=1;objects[p].building=true;objects[p].health=.2f;objects[p].pos=Vector(p==3?500.0f:700.0f,0,0);}
		Handle call=0;
		Check(h.BaseCalls(1,&call,1)==1&&call==3,"equal-urgency base repair calls use canonical position before the capacity limit");
	}

	// A Go To that ends beside the recycler is Heal All's own home leg; any
	// other Go To is the player's and ends the job.
	Reset(h);
	h.m_Truck[0].job = 1;
	h.m_Truck[0].order = CMD_GO;
	objects[1].cmd = CMD_GO;
	objects[1].where = Vector(15, 0, 0);
	Check(!h.PlayerOrder(0, CMD_GO), "a Go To beside the recycler is Heal All's own home leg");
	objects[1].where = Vector(300, 0, 0);
	Check(h.PlayerOrder(0, CMD_GO), "a player's Go To away from the recycler ends the job");
	bases[1][DLL_TEAM_SLOT_RECYCLER] = 0;
	Check(h.PlayerOrder(0, CMD_GO), "without a recycler no Go To can be mistaken for the home leg");

	// The engine can report the previous order for a few turns after ours.
	Reset(h);
	h.m_Truck[0].job = 1;
	h.m_Truck[0].order = CMD_SERVICE;
	h.m_Truck[0].orderWho = 5;
	h.m_OrderTurn[0] = 100;
	h.m_Turn = 100;
	objects[1].cmd = CMD_GO;
	Check(!h.PlayerOrder(0, CMD_GO), "a stale command inside the handoff window is not the player's");
	h.m_Turn = 105;
	Check(h.PlayerOrder(0, CMD_GO), "the handoff window expires and later commands count");

	// Same order and target are ours; another target is not.
	Reset(h);
	h.m_Truck[0].job = 1;
	h.m_Truck[0].order = CMD_SERVICE;
	h.m_Truck[0].orderWho = 5;
	objects[1].cmd = CMD_SERVICE;
	objects[1].who = 5;
	Check(!h.PlayerOrder(0, CMD_SERVICE), "our own Service on our patient is not a player order");
	objects[1].who = 6;
	Check(h.PlayerOrder(0, CMD_SERVICE), "Service on another object is the player's order");

	// Execute: Hunt starts the job, a stale order does not end it, a later
	// player order does.
	Reset(h);
	h.m_Truck[0].job = 0;
	objects[1].cmd = CMD_HUNT;
	h.Execute(100, 10, defense);
	Check(h.m_Truck[0].job == 1, "Hunt starts Heal All");
	h.m_Truck[0].job = 1;
	h.m_Truck[0].order = CMD_HUNT;
	h.m_Turn = 100;
	h.m_OrderTurn[0] = 100;
	objects[1].cmd = CMD_GO;
	objects[1].where = Vector(600, 0, 0);
	h.Execute(100, 10, defense);
	Check(h.m_Truck[0].job == 1, "a queued Go To does not end Heal All during the handoff");
	h.Execute(200, 10, defense);
	Check(h.m_Truck[0].job == 0, "a real player Go To later ends the job");

	// A destroyed building that still answers its team slot is not a target.
	Reset(h);
	h.m_Truck[0].job = 1;
	h.m_Truck[0].role = 0;
	objects[1].pos = Vector(500, 0, 0);
	objects[2].alive = false;
	objects[2].health = 0.4f;
	objects[1].cmd = CMD_NONE;
	h.LookBase(0, 10);
	Check(objects[1].cmd != CMD_GO, "a destroyed recycler never sends a truck home");
	Check(h.HealTarget(1) == 0, "a destroyed building slot is not a repair target");

	// A team slot pointing at another team's building is ignored.
	Reset(h);
	bases[1][DLL_TEAM_SLOT_RECYCLER] = 4;
	objects[4].team = 2;
	objects[4].building = true;
	objects[4].health = 0.4f;
	objects[4].cls = "CLASS_RECYCLER";
	Check(h.HealTarget(1) == 0, "another team's building in our slot is not a repair target");
	h.m_Settings.RecyclerPercent = 95;
	Check(h.BaseCalls(1, NULL, 0) == 0, "a foreign building in our slot never raises a base call");

	// Base mode leaves a damaged unit alone while an enemy is near it, and
	// repairs it once the enemy is gone.
	Reset(h);
	h.m_Truck[0].job = 1;
	h.m_Truck[0].role = 0;
	h.m_Settings.Mode = HealAll::MODE_BASE;
	objects[5].team = 1; objects[5].craft = true; objects[5].health = 0.5f;
	objects[5].pos = Vector(100, 0, 0); objects[5].cls = "CLASS_WINGMAN";
	objects[6].team = 2; objects[6].craft = true; objects[6].pos = Vector(120, 0, 0);
	Check(h.HealTarget(1) == 0, "Base mode leaves a unit with an enemy near it");
	objects[6].pos = Vector(600, 0, 0);
	Check(h.HealTarget(1) == 5, "Base mode repairs the unit once no enemy is near");

	// The base for field/base tiers is a live recycler only.
	Reset(h);
	h.m_Settings.Mode = HealAll::MODE_MEDICS;
	objects[5].team = 1; objects[5].craft = true; objects[5].health = 1.0f;
	objects[5].pos = Vector(100, 0, 0); objects[5].cls = "CLASS_WINGMAN";
	objects[5].cmd = CMD_NONE;
	Check(h.FindPatients(1, defense) == 1, "a combat craft is a patient");
	Check(h.m_Patient[0].tier == HealAll::TIER_BASE, "a craft at a live base is a base patient");
	objects[2].alive = false;
	Check(h.FindPatients(1, defense) == 1, "the patient is still found");
	Check(h.m_Patient[0].tier == HealAll::TIER_FIELD, "without a live recycler the craft counts as field");

	// A good medic dies last (the owner): alone with the enemy it falls back
	// toward home and holds; it follows a patient that fights from behind,
	// away from the enemy; it repairs nobody an enemy is next to.
	Reset(h);
	h.m_Truck[0].job = 1;
	h.m_Truck[0].role = HealAll::ROLE_MEDIC;
	h.m_Truck[0].patient = 3;
	objects[1].pos = Vector(400, 0, 0);
	objects[2].pos = Vector(0, 0, 0);
	objects[3].team = 1; objects[3].craft = true; objects[3].pos = Vector(600, 0, 0); objects[3].health = 0.5f;
	objects[4].team = 2; objects[4].craft = true; objects[4].pos = Vector(480, 0, 0);
	h.LookMedic(0);
	Check(objects[1].cmd == CMD_GO && objects[1].where.x < 100.0f, "alone with an enemy, a medic falls back toward home");
	Check(h.m_Truck[0].retreatUntil > h.m_Turn && !h.PlayerOrder(0, CMD_GO), "it holds there, and that Go To is its own");
	objects[1].cmd = CMD_NONE;
	h.LookMedic(0);
	Check(objects[1].cmd == CMD_NONE, "falling back, it does not turn round at the next look");
	// Fighters of its side further back: it falls back past them, not home.
	h.m_Truck[0].retreatUntil = 0;
	objects[5].team = 1; objects[5].craft = true; objects[5].pos = Vector(200, 0, 0);
	h.LookMedic(0);
	Check(objects[1].cmd == CMD_GO && objects[1].where.x > 130.0f && objects[1].where.x < 150.0f, "it falls back behind its side's front");
	Reset(h);
	h.m_Truck[0].job = 1;
	h.m_Truck[0].role = HealAll::ROLE_MEDIC;
	h.m_Truck[0].patient = 3;
	objects[1].pos = Vector(300, 0, 0);
	objects[3].team = 1; objects[3].craft = true; objects[3].pos = Vector(420, 0, 0);
	objects[4].team = 2; objects[4].craft = true; objects[4].pos = Vector(560, 0, 0);
	h.LookMedic(0);
	Check(objects[1].cmd == CMD_GO && objects[1].where.x > 350.0f && objects[1].where.x < 370.0f,
		"its patient in a fight, a medic stays 60 m behind it, away from the enemy");
	objects[3].health = 0.5f;
	objects[4].pos = Vector(470, 0, 0);
	objects[1].pos = Vector(360, 0, 0);
	h.LookMedic(0);
	Check(!(objects[1].cmd == CMD_SERVICE), "a patient with an enemy next to it is not repaired there");
	objects[4].team = 0;
	h.LookMedic(0);
	Check(objects[1].cmd == CMD_SERVICE && objects[1].who == 3, "out of the fight, the patient is repaired");

	// VRV 0.3.8 to 0.3.13 saved the trucks without the medics' fall back,
	// 36 bytes each; 0.3.14 grew the saved array under the same tag, and such
	// a save lost Heal All and everything of VRV after it.
	{
		HealAll source;
		source.m_NumTrucks = 2;
		source.m_Truck[1].h = 77; source.m_Truck[1].role = 2; source.m_Truck[1].nextLook = 99; source.m_Truck[1].goX = 5.0f;
		source.m_PlanTurn[3] = 42;
		saved.clear(); Check(source.SaveTail(false), "the trucks save");
		const std::vector<unsigned char> current = saved;
		const size_t trucks = sizeof(HealAll::Settings) + 4;
		std::vector<unsigned char> old(current.begin(), current.begin() + trucks);
		for(int t = 0; t < HealAll::MAX_TRUCKS; ++t)
			old.insert(old.end(), current.begin() + trucks + t * sizeof(HealAll::Truck), current.begin() + trucks + t * sizeof(HealAll::Truck) + 36);
		old.insert(old.end(), current.begin() + trucks + sizeof(source.m_Truck), current.end());
		saved = old; cursor = 0;
		HealAll loaded;
		Check(loaded.LoadTail(false, true) && (cursor == saved.size()) && (loaded.m_NumTrucks == 2) && (loaded.m_Truck[1].h == 77) &&
			(loaded.m_Truck[1].role == 2) && (loaded.m_Truck[1].nextLook == 99) && (loaded.m_Truck[1].goX == 0.0f) && (loaded.m_PlanTurn[3] == 42),
			"a Heal All block of 0.3.13 reads its 36-byte trucks and what follows them");
		saved = current; cursor = 0;
		HealAll now;
		Check(now.LoadTail(false) && (cursor == saved.size()) && (now.m_Truck[1].goX == 5.0f), "the current layout reads as it is");
	}
	for(bool reversed:{false,true}) {
		Reset(h);reversedScan=reversed;
		for(int p=3;p<=4;++p) {objects[p].team=1;objects[p].craft=true;objects[p].health=.2f;objects[p].pos=Vector(p==3?-20.0f:20.0f,0,0);}
		Check(h.HealNear(0)==3&&h.HealTarget(1)==3,"opportunistic heal targets use canonical ties across reversed peer scans");
		objects[4].pos=objects[3].pos;
		Check(h.HealNear(0)==0&&h.HealTarget(1)==0,"new indistinguishable overlapping repair targets are deferred");
		h.m_Truck[0].patient=3;
		Check(h.HealNear(0)==3,"a valid existing patient remains preferred while overlapping another unit");
	}
	Reset(h);h.m_Truck[0].role=HealAll::ROLE_MEDIC;h.m_Truck[0].patient=3;h.m_Truck[0].job=1;
	objects[3].team=2;objects[3].craft=true;objects[3].health=.2f;objects[3].pos=Vector(600,0,0);
	Check(h.HealNear(0)==0,"a captured patient cannot be serviced as an ally before the next planning interval");
	h.LookMedic(0);
	Check(h.m_Truck[0].patient==0&&!(objects[1].cmd==CMD_FOLLOW&&objects[1].who==3)&&!(objects[1].cmd==CMD_SERVICE&&objects[1].who==3),
		"a medic stops escorting a patient that changed to an enemy team");
	Reset(h);h.m_Truck[0].patient=3;objects[3].team=1;objects[3].craft=true;objects[3].health=.2f;objects[3].alive=false;
	Check(h.HealNear(0)==0,"a dead but still registered patient cannot remain a repair target");
	// Full-health heavy craft still need their medic when ammunition is low.
	Reset(h);h.m_Settings.Mode=HealAll::MODE_MEDICS;h.m_Truck[0].job=1;h.m_Truck[0].role=HealAll::ROLE_MEDIC;h.m_Truck[0].patient=3;
	objects[1].pos=Vector(600,0,0);
	objects[3].team=1;objects[3].craft=true;objects[3].cls="CLASS_WALKER";
	objects[3].pos=Vector(650,0,0);objects[3].ammo=0;
	Check(h.HealNear(0)==3,"a full-health walker with empty ammo is a service patient");
	h.LookMedic(0);
	Check(objects[1].cmd==CMD_SERVICE&&objects[1].who==3,"Medics actively rearms its walker through native Service");
	Check(h.FieldMedic(3)==1,"a nearby assigned service truck supplies Hunt field coverage");
	objects[5].team=2;objects[5].craft=true;objects[5].cls="CLASS_WINGMAN";objects[5].pos=Vector(700,0,0);
	h.LookMedic(0);
	Check(objects[1].cmd==CMD_SERVICE&&objects[1].who==3&&h.FieldMedic(3)==1,
		"a medic covered by its walker keeps supplying the heavy during close combat");
	objects[5].team=0;
	objects[3].ammo=.9f;
	Check(h.HealNear(0)==3,"an ongoing ammunition refill continues beyond the start threshold");
	objects[3].ammo=.96f;
	Check(h.HealNear(0)==0,"a nearly full ammunition load releases Service");
	objects[3].maxAmmo=0;objects[3].ammo=0;
	Check(h.HealNear(0)==0,"a weapon without an ammo pool never requests rearming");
	objects[3].maxAmmo=100;
	h.m_Settings.Mode=HealAll::MODE_BASE;
	Check(h.FieldMedic(3)==0,"Base mode does not promise field support");
	h.m_Settings.Mode=HealAll::MODE_MEDICS;h.m_Truck[0].retreatUntil=h.m_Turn+1;
	Check(h.FieldMedic(3)==0,"a retreating medic cannot keep an empty hunter waiting");
	h.m_Truck[0].retreatUntil=0;objects[1].pos=Vector(0,0,0);
	Check(h.FieldMedic(3)==0,"a distant medic does not suppress the normal service route");
	objects[1].pos=Vector(600,0,0);objects[1].cmd=CMD_GO;objects[1].where=Vector(900,0,0);h.m_Turn+=10;
	Check(h.FieldMedic(3)==0,"a manual order after the native handoff removes the truck from field coverage");
	objects[1].cmd=CMD_SERVICE;objects[1].who=3;h.m_Truck[0].role=HealAll::ROLE_BASE;
	Check(h.FieldMedic(3)==0,"a base-call truck is not counted as an available medic");
	h.m_Truck[0].role=HealAll::ROLE_MEDIC;objects[1].alive=false;
	Check(h.FieldMedic(3)==0,"a destroyed medic cannot suppress resupply");
	objects[1].alive=true;h.m_Truck[0].patient=4;
	objects[4].team=1;objects[4].craft=true;objects[4].cls="CLASS_WINGMAN";
	objects[4].pos=Vector(620,0,0);objects[4].health=.2f;
	Check(h.HealNear(0)==3,"an empty nearby heavy takes priority over a wounded light patient");
	Reset(h);h.m_Settings.Mode=HealAll::MODE_MEDICS;h.m_Truck[0].job=1;objects[1].pos=Vector(600,0,0);objects[2].health=.2f;
	objects[450].team=1;objects[450].craft=true;objects[450].cls="CLASS_WALKER";objects[450].pos=Vector(650,0,0);
	h.Plan(1,10,defense);
	Check(h.m_Truck[0].role==HealAll::ROLE_MEDIC&&h.m_Truck[0].patient==450,
		"Medics mode preserves the field heavy's only truck before answering base calls");
	// T-1002: per-truck mode overrides (6 Medics, 7 Defend medics, 8 Base medics, T-1091)
	// allow mixed medic roles on one team simultaneously.
	{
		Reset(h);
		h.m_Settings.Mode=HealAll::MODE_BASE;
		objects[1].pos=Vector(100,0,0);
		objects[10].team=1;objects[10].craft=true;objects[10].cls="CLASS_SERVICE";objects[10].cfg="service";objects[10].pos=Vector(110,0,0);
		objects[11].team=1;objects[11].craft=true;objects[11].cls="CLASS_SERVICE";objects[11].cfg="service";objects[11].pos=Vector(120,0,0);
		objects[20].team=1;objects[20].craft=true;objects[20].cls="CLASS_WINGMAN";objects[20].pos=Vector(500,0,0); // field non-defending
		objects[21].team=1;objects[21].craft=true;objects[21].cls="CLASS_WINGMAN";objects[21].pos=Vector(520,0,0); defending[21]=true; // defending
		h.SetTruckMode(1,HealAll::MODE_MEDICS);
		h.SetTruckMode(10,HealAll::MODE_DEFEND);
		h.SetTruckMode(11,HealAll::MODE_BASE);
		Check(h.TruckMode(1)==HealAll::MODE_MEDICS && h.TruckMode(10)==HealAll::MODE_DEFEND && h.TruckMode(11)==HealAll::MODE_BASE,
			"SetTruckMode stores independent per-truck Heal All modes");
		h.Plan(1,10,defense);
		int t1=-1,t10=-1,t11=-1;
		for(int i=0;i<h.m_NumTrucks;++i) {
			if(h.m_Truck[i].h==1) t1=i;
			if(h.m_Truck[i].h==10) t10=i;
			if(h.m_Truck[i].h==11) t11=i;
		}
		Check(t1>=0 && t10>=0 && t11>=0 &&
			h.m_Truck[t1].role==HealAll::ROLE_MEDIC && (h.m_Truck[t1].patient==20 || h.m_Truck[t1].patient==21) &&
			h.m_Truck[t10].role==HealAll::ROLE_MEDIC && h.m_Truck[t10].patient==21 &&
			h.m_Truck[t11].role==HealAll::ROLE_NONE && h.m_Truck[t11].patient==0,
			"mixed-mode trucks run Medics, Defend medics and Base medics simultaneously");
		// Base call prefers MODE_BASE truck before pulling field medics.
		objects[2].health=0.2f;
		h.Plan(1,10,defense);
		Check(h.m_Truck[t11].role==HealAll::ROLE_BASE && h.m_Truck[t11].call==2,
			"Base medics truck answers base calls first");
		// Switching truck 1 to Base medics immediately drops its field patient.
		objects[2].health=1.0f;
		h.SetTruckMode(1,HealAll::MODE_BASE);
		Check(h.m_PlanTurn[1]==0,"changing a truck mode triggers immediate replanning");
		h.Plan(1,10,defense);
		Check(h.m_Truck[t1].role==HealAll::ROLE_NONE && h.m_Truck[t1].patient==0,
			"switching a medic to Base medics releases its combat patient");
		// Save/load TransferTruckModes round-trip and invalid value rejection.
		saved.clear(); cursor=0;
		Check(h.TransferTruckModes(false),"TransferTruckModes writes per-truck modes");
		HealAll loaded;
		Check(loaded.TransferTruckModes(true) && loaded.m_TruckMode[t1]==HealAll::MODE_BASE &&
			loaded.m_TruckMode[t10]==HealAll::MODE_DEFEND && loaded.m_TruckMode[t11]==HealAll::MODE_BASE,
			"TransferTruckModes restores exact per-truck modes");
		int bad=99; memcpy(saved.data(),&bad,sizeof(bad)); cursor=0;
		Check(!loaded.TransferTruckModes(true),"out-of-range truck mode is rejected on load");
		// Manual player order clears per-truck mode override.
		objects[10].cmd=CMD_GO; objects[10].where=Vector(900,0,0);
		h.Execute(200,10,defense);
		Check(h.TruckMode(10)==-1,"manual order clears per-truck Heal All mode");
		// Stale pre-order command during the handoff window must not cancel SetTruckMode (T-1002).
		objects[10].cmd=CMD_GO; objects[10].where=Vector(900,0,0);
		h.SetTruckMode(10,HealAll::MODE_DEFEND);
		h.Execute(201,10,defense);
		Check(h.TruckMode(10)==HealAll::MODE_DEFEND && h.m_Truck[t10].job==1,
			"SetTruckMode survives stale pre-order command during handoff window");
	}
	printf("%s: %d Heal All checks, %d failures.\n", failures ? "FAIL" : "PASS", checks, failures);
	return failures ? 1 : 0;
}
