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
};

static std::map<Handle, Object> objects;
static int world = 0;
static int checks = 0;
static Handle removed = 0;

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
static Handle GetPlayerHandle() { return 1; }
static bool IsCraftButNotPerson(Handle) { return true; }
static bool IsPerson(Handle) { return false; }
static bool IsCraftOrPerson(Handle) { return true; }
static long GetCurHealth(Handle) { return 100; }
static long GetMaxHealth(Handle) { return 100; }
static long GetCurAmmo(Handle) { return 100; }
static long GetMaxAmmo(Handle) { return 100; }
static void SetCurHealth(Handle, long) {}
static void SetCurAmmo(Handle, long) {}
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

	std::printf("PASS: %d scrap absorb checks (nearest piece, 15 m reach, consumption), 0 failures.\n", checks);
	return 0;
}
