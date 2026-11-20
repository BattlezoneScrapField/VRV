// T-945: a bounce bomb's ownership comes from synchronized world state
// (MdmDetonator.h Add/Remove). The header includes the engine image reader,
// so this fixture declares the callbacks it uses with a small object table.
// A human-piloted craft of the bomb's team within 7 m makes it a player's
// bomb on every peer; the peer's own player handle is never consulted, and
// the engine's enumeration order cannot change the answer.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <string>
#include <vector>
#include <cmath>
#include "ScriptUtils.h"

struct Object
{
	std::string cfg;
	std::string cls;
	Vector pos;
	int team = 0;
	bool alive = true;
	bool player = false;
};

static std::map<Handle, Object> objects;
static int world = 0;
static int checks = 0;
static bool reversed = false;

static int GetCurWorld() { return world; }
static bool IsAround(Handle h) { return objects.count(h) && objects.at(h).alive; }
static bool IsPlayer(Handle h) { return objects.count(h) && objects.at(h).player; }
static bool IsCraftButNotPerson(Handle h) { return IsAround(h); }
static bool IsPerson(Handle) { return false; }
static int GetTeamNum(Handle h) { return objects.at(h).team; }
static void GetPosition(Handle h, Vector &p) { p = objects.at(h).pos; }
static bool GetObjInfo(Handle h, int what, char *out)
{
	std::strcpy(out, (what == Get_GOClass) ? objects.at(h).cls.c_str() : objects.at(h).cfg.c_str());
	return true;
}
static bool GetAllGameObjectHandles(size_t &count, Handle *out)
{
	std::vector<Handle> live;
	for(const auto &entry : objects)
		if(entry.second.alive)
			live.push_back(entry.first);
	count = live.size();
	if(out)
		for(size_t i = 0; i < live.size(); ++i)
			out[i] = reversed ? live[live.size() - 1 - i] : live[i];
	return true;
}
static float GetDistance(Handle a, Handle b)
{
	const Vector &pa = objects.at(a).pos, &pb = objects.at(b).pos;
	const float dx = pa.x - pb.x, dy = pa.y - pb.y, dz = pa.z - pb.z;
	return std::sqrt(dx * dx + dy * dy + dz * dz);
}
// Update's body is compiled but never called here.
static void Damage(Handle, int) {}
static Handle GetNearestEnemy(Handle, bool, bool, float) { return 0; }
static Handle GetNearestBuilding(Handle) { return 0; }
enum { TEAMRELATIONSHIP_ENEMYTEAM = 1, TEAMRELATIONSHIP_ALLIEDTEAM };
static int GetTeamRelationship(Handle, Handle) { return TEAMRELATIONSHIP_ENEMYTEAM; }

#include "MdmDetonator.h"

static void Check(bool Pass, const char *Text)
{
	++checks;
	if(!Pass)
	{
		std::fprintf(stderr, "FAIL: %s\n", Text);
		std::exit(1);
	}
}

static void AddObject(Handle h, const char *Cfg, const char *Cls, int Team, float X, float Z, bool Human)
{
	Object object;
	object.cfg = Cfg;
	object.cls = Cls;
	object.team = Team;
	object.pos = Vector(X, 0.0f, Z);
	object.player = Human;
	objects[h] = object;
}

static const char *kBombCfg = "mdmgun01.odf";
static const char *kBombCls = "CLASS_BOUNCEBOMB";

int main()
{
	// AddObject arrives in every world: only world 0 may fill the list.
	AddObject(10, kBombCfg, kBombCls, 2, 0.0f, 0.0f, false);
	world = 1;
	vrv::mdm::Add(10);
	Check(vrv::mdm::ActiveBombs().empty(), "a presentation world adds no bomb");
	world = 0;
	vrv::mdm::Add(10);
	Check(vrv::mdm::ActiveBombs().size() == 1 && vrv::mdm::ActiveBombs()[0].isAi,
		"the authoritative world adds an unclaimed bomb as a computer's");

	// A human craft of the bomb's team at the launcher makes it the player's.
	for(bool order : {false, true})
	{
		objects.clear();
		vrv::mdm::Reset();
		reversed = order;
		AddObject(10, kBombCfg, kBombCls, 2, 0.0f, 0.0f, false);
		AddObject(20, "ivscout.odf", "CLASS_HOVER", 2, 5.0f, 0.0f, true);
		vrv::mdm::Add(10);
		Check(vrv::mdm::ActiveBombs().size() == 1 && !vrv::mdm::ActiveBombs()[0].isAi,
			"a human craft of the bomb's team within 7 m marks it player-launched, either scan order");
	}

	// Someone else's player craft or a computer craft does not claim it.
	objects.clear();
	vrv::mdm::Reset();
	reversed = false;
	AddObject(10, kBombCfg, kBombCls, 2, 0.0f, 0.0f, false);
	AddObject(21, "ivscout.odf", "CLASS_HOVER", 3, 5.0f, 0.0f, true);
	AddObject(22, "ivscout.odf", "CLASS_HOVER", 2, 6.0f, 0.0f, false);
	vrv::mdm::Add(10);
	Check(vrv::mdm::ActiveBombs().size() == 1 && vrv::mdm::ActiveBombs()[0].isAi,
		"another team's player and a computer craft leave the bomb a computer's");

	// Out of reach at launch stays the computer's.
	objects.clear();
	vrv::mdm::Reset();
	AddObject(10, kBombCfg, kBombCls, 2, 0.0f, 0.0f, false);
	AddObject(20, "ivscout.odf", "CLASS_HOVER", 2, 7.5f, 0.0f, true);
	vrv::mdm::Add(10);
	Check(vrv::mdm::ActiveBombs().size() == 1 && vrv::mdm::ActiveBombs()[0].isAi,
		"a human craft outside 7 m does not claim the bomb");

	// DeleteObject arrives in every world too; world 1 must not empty the list.
	world = 1;
	vrv::mdm::Remove(10);
	Check(vrv::mdm::ActiveBombs().size() == 1, "a presentation world removes no tracked bomb");
	world = 0;
	vrv::mdm::Remove(10);
	Check(vrv::mdm::ActiveBombs().empty(), "the authoritative world removes it");

	// Only launcher bombs are tracked at all.
	objects.clear();
	AddObject(30, "ibscout.odf", "CLASS_HOVER", 2, 0.0f, 0.0f, false);
	vrv::mdm::Add(30);
	Check(vrv::mdm::ActiveBombs().empty(), "another weapon's object is not tracked");

	std::printf("PASS: %d MDM detonator checks (world guard, human launch, 7 m reach, scan order), 0 failures.\n", checks);
	return 0;
}
