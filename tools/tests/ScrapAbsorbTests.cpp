// T-927 / SRC-808 and T-933 / SRC-814: a Q absorb eats one loose scrap piece
// (ScrapRestoreHost.h NearestLoose + ConsumeLoose). The header needs the
// engine, so this fixture declares the callbacks it uses with a small object
// table: the nearest live scrap within 15 m is the piece offered, it is
// removed only when consumed, everything farther or of another class stays,
// and the presentation world does nothing.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <string>
#include <vector>
#include "ScriptUtils.h"

struct Object
{
	std::string kind;
	Vector pos;
	bool alive = true;
	bool player = false; // a human piloted craft
};

struct Pools
{
	long health = 100, maxHealth = 100, ammo = 100, maxAmmo = 100;
};

static std::map<Handle, Object> objects;
static std::map<Handle, Pools> pools;
static int world = 0;
static int checks = 0;
static Handle removed = 0;
static Handle localPlayer = 1;

static int GetCurWorld() { return world; }
static bool IsAround(Handle h) { return objects.count(h) && objects.at(h).alive; }
static bool IsAlive2(Handle h) { return IsAround(h); }
static void RemoveObject(Handle h) { removed = h; objects.at(h).alive = false; }
static void GetPosition(Handle h, Vector &p) { p = objects.at(h).pos; }
static void GetPosition2(Handle h, Vector &p) { p = objects.at(h).pos; }
static bool GetObjInfo(Handle h, int, char *out) { std::strcpy(out, objects.at(h).kind.c_str()); return true; }
static bool GetAllGameObjectHandles(size_t &count, Handle *out)
{
	std::vector<Handle> live;
	for(const auto &entry : objects)
		if(entry.second.alive)
			live.push_back(entry.first);
	count = live.size();
	if(out)
		for(size_t i = 0; i < live.size(); ++i)
			out[i] = live[i];
	return true;
}
// Only used by the HUD and the single-player pocket path; the ground bonus
// must not read it (T-945).
static Handle GetPlayerHandle() { return localPlayer; }
static bool IsPlayer(Handle h) { return objects.count(h) && objects.at(h).player; }
static bool IsCraftButNotPerson(Handle) { return true; }
static bool IsPerson(Handle) { return false; }
static bool IsCraftOrPerson(Handle) { return true; }
static long GetCurHealth(Handle h) { return pools[h].health; }
static long GetMaxHealth(Handle h) { return pools[h].maxHealth; }
static long GetCurAmmo(Handle h) { return pools[h].ammo; }
static long GetMaxAmmo(Handle h) { return pools[h].maxAmmo; }
static void SetCurHealth(Handle h, long v) { pools[h].health = v; }
static void SetCurAmmo(Handle h, long v) { pools[h].ammo = v; }
static double GetTime() { return 0.0; }
void VrvLog(const char *, ...) {}

#include "ScrapRestoreHost.h"

static void Check(bool Pass, const char *Text)
{
	++checks;
	if(!Pass)
	{
		std::fprintf(stderr, "FAIL: %s\n", Text);
		std::exit(1);
	}
}

static void Add(Handle h, const char *Kind, float X)
{
	Object object;
	object.kind = Kind;
	object.pos = Vector(X, 0.0f, 0.0f);
	objects[h] = object;
}

int main()
{
	// Nearest first: the further scrap and the other object must survive.
	Add(1, "CLASS_ID_CRAFT", 0.0f);
	Add(10, "CLASS_ID_SCRAP", 10.0f);
	Add(11, "CLASS_ID_SCRAP", 2.0f);
	Add(12, "CLASS_ID_BUILDING", 1.0f);
	Check(vrv::scrap::NearestLoose(1) == 11, "the nearest live scrap in reach is the piece offered");
	Check(removed == 0 && IsAround(11), "finding the piece removes nothing yet");
	Check(IsAround(10) && IsAround(1) && IsAround(12), "another scrap and every other object stay");
	Check(vrv::scrap::ConsumeLoose(11) && removed == 11 && !IsAround(11), "the consumed scrap leaves the world");
	Check(vrv::scrap::NearestLoose(1) == 10, "the next absorb offers the next nearest piece");
	Check(vrv::scrap::ConsumeLoose(10) && !IsAround(10), "the second consumed scrap leaves the world too");

	objects.clear();
	Add(1, "CLASS_ID_CRAFT", 0.0f);
	removed = 0;
	Check(vrv::scrap::NearestLoose(1) == 0 && removed == 0, "no loose scrap: no absorb and nothing is removed");

	// T-933 (SRC-814): out of reach means no absorb at all; the boundary is
	// the owner's 15 m, and 14.9 m still counts.
	Add(30, "CLASS_SCRAP", 15.1f);
	Check(vrv::scrap::NearestLoose(1) == 0, "a scrap farther than 15 m is out of reach");
	Add(31, "CLASS_SCRAP", 14.9f);
	Check(vrv::scrap::NearestLoose(1) == 31, "a scrap just inside 15 m is in reach");
	Check(IsAround(30) && IsAround(31), "looking for the piece removes neither");

	Add(20, "CLASS_SCRAP", 3.0f);
	world = 1;
	Check(vrv::scrap::NearestLoose(1) == 0 && IsAround(20), "the presentation world offers no scrap");
	world = 0;
	Check(vrv::scrap::NearestLoose(99) == 0, "a craft out of the world finds nothing");
	Check(!vrv::scrap::ConsumeLoose(0), "consuming no piece is refused");

	// T-945: the ground bonus belongs to the synchronized taker, not to
	// whichever player this peer happens to control.
	objects.clear();
	pools.clear();
	vrv::scrap::Reset();
	removed = 0;
	Add(40, "CLASS_ID_SCRAP", 3.0f);
	Add(41, "CLASS_ID_CRAFT", 0.0f);
	Add(42, "CLASS_ID_CRAFT", 0.0f);
	objects[41].player = objects[42].player = true;
	pools[41].health = pools[42].health = 50;
	vrv::pocket::Of(41).charges = vrv::pocket::Of(42).charges = 0; // spent pocket
	localPlayer = 42; // this peer is player 42
	Check(vrv::scrap::ObservePickup(0, 40, 41), "the bonus follows the engine's taker, not the local player");
	Check(pools[41].health == 55 && pools[42].health == 50, "and repairs the taker's craft only");
	Check(!vrv::scrap::ObservePickup(0, 40, 41), "the same craft cannot take a second bonus during its cooldown");

	// No killer named: the nearest human craft in shared-sequence order.
	Add(43, "CLASS_ID_SCRAP", 5.0f);
	pools[41].health = pools[42].health = 50;
	objects[41].pos = objects[42].pos = Vector(5.0f, 0.0f, 0.0f);
	vrv::scrap::Reset();
	localPlayer = 0;
	Check(vrv::scrap::ObservePickup(0, 43, 0) && pools[41].health == 55 && pools[42].health == 50,
		"without a named taker the shared-sequence first human craft takes it");

	// A computer's collection stays the computer's.
	objects.clear();
	pools.clear();
	vrv::scrap::Reset();
	Add(44, "CLASS_ID_SCRAP", 1.0f);
	Add(45, "CLASS_ID_CRAFT", 0.0f);
	pools[45].health = 50;
	Check(!vrv::scrap::ObservePickup(0, 44, 45), "an AI craft's collection gives no player bonus");
	Check(pools[45].health == 50, "and changes no hull");

	std::printf("PASS: %d scrap checks (nearest piece, 15 m reach, consumption, synchronized taker), 0 failures.\n", checks);
	return 0;
}
