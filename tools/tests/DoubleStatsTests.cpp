#include <cstdio>
#include <cstdlib>
#include <cassert>
#include <vector>
#include <unordered_map>
#include <unordered_set>

typedef int Handle;

struct MockObject {
	bool around = true;
	long maxHp = 1000;
	long curHp = 1000;
	long maxAmmo = 500;
	long curAmmo = 500;
	int team = 1;
};

static std::unordered_map<Handle, MockObject> s_WorldObjects;

static int s_World = 0;
int GetCurWorld() { return s_World; }
bool IsAround(Handle h) {
	auto it = s_WorldObjects.find(h);
	return it != s_WorldObjects.end() && it->second.around;
}
long GetMaxHealth(Handle h) {
	auto it = s_WorldObjects.find(h);
	return it != s_WorldObjects.end() ? it->second.maxHp : -1234;
}
long GetCurHealth(Handle h) {
	auto it = s_WorldObjects.find(h);
	return it != s_WorldObjects.end() ? it->second.curHp : -1234;
}
void SetMaxHealth(Handle h, long val) {
	auto it = s_WorldObjects.find(h);
	if (it != s_WorldObjects.end()) it->second.maxHp = val;
}
void SetCurHealth(Handle h, long val) {
	auto it = s_WorldObjects.find(h);
	if (it != s_WorldObjects.end()) it->second.curHp = val;
}
long GetMaxAmmo(Handle h) {
	auto it = s_WorldObjects.find(h);
	return it != s_WorldObjects.end() ? it->second.maxAmmo : -1234;
}
long GetCurAmmo(Handle h) {
	auto it = s_WorldObjects.find(h);
	return it != s_WorldObjects.end() ? it->second.curAmmo : -1234;
}
void SetMaxAmmo(Handle h, long val) {
	auto it = s_WorldObjects.find(h);
	if (it != s_WorldObjects.end()) it->second.maxAmmo = val;
}
void SetCurAmmo(Handle h, long val) {
	auto it = s_WorldObjects.find(h);
	if (it != s_WorldObjects.end()) it->second.curAmmo = val;
}
bool GetAllGameObjectHandles(size_t &count, Handle *out) {
	count = s_WorldObjects.size();
	if (out) {
		size_t i = 0;
		for (const auto &pair : s_WorldObjects) {
			out[i++] = pair.first;
		}
	}
	return true;
}

// Now include DoubleStats implementation
#include "DoubleStats.h"

static int checks = 0;
static void Check(bool ok, int line, const char *expr) {
	++checks;
	if (!ok) {
		std::fprintf(stderr, "FAIL line %d: %s\n", line, expr);
		std::exit(1);
	}
}
#define CHECK(x) Check(bool(x), __LINE__, #x)

int main()
{
	using namespace vrv::doublestats;

	// 1. Initial state: off
	Reset();
	s_WorldObjects.clear();
	s_WorldObjects[101] = MockObject{true, 1000, 500, 400, 200, 1}; // team 1 damaged 50%
	s_WorldObjects[102] = MockObject{true, 2000, 2000, 0, 0, 2};    // team 2 no ammo, full hp
	s_WorldObjects[103] = MockObject{true, 500, 125, 600, 150, 6};  // team 6 damaged 25% hp & ammo

	Init(10, 10);
	CHECK(!HpActive());
	CHECK(!AmmoActive());
	CHECK(s_WorldObjects[101].maxHp == 1000 && s_WorldObjects[101].curHp == 500);
	CHECK(s_WorldObjects[101].maxAmmo == 400 && s_WorldObjects[101].curAmmo == 200);

	// 2. Both Double HP & Double Ammo active
	Reset();
	Init(20, 20);
	CHECK(HpActive());
	CHECK(AmmoActive());

	// Check team 1 damaged unit: ratio preserved at 50%
	CHECK(s_WorldObjects[101].maxHp == 2000);
	CHECK(s_WorldObjects[101].curHp == 1000);
	CHECK(s_WorldObjects[101].maxAmmo == 800);
	CHECK(s_WorldObjects[101].curAmmo == 400);

	// Check team 2 unit: HP doubled, ammo untouched because maxAmmo == 0
	CHECK(s_WorldObjects[102].maxHp == 4000);
	CHECK(s_WorldObjects[102].curHp == 4000);
	CHECK(s_WorldObjects[102].maxAmmo == 0);
	CHECK(s_WorldObjects[102].curAmmo == 0);

	// Check team 6 enemy unit: both sides doubled, ratio preserved at 25%
	CHECK(s_WorldObjects[103].maxHp == 1000);
	CHECK(s_WorldObjects[103].curHp == 250);
	CHECK(s_WorldObjects[103].maxAmmo == 1200);
	CHECK(s_WorldObjects[103].curAmmo == 300);

	// 3. Multiplier cannot reapply to already processed objects
	Apply(101);
	CHECK(s_WorldObjects[101].maxHp == 2000);
	CHECK(s_WorldObjects[101].curHp == 1000);

	// 4. Newly spawned object gets doubled
	s_WorldObjects[201] = MockObject{true, 1200, 1200, 300, 300, 3};
	Apply(201);
	CHECK(s_WorldObjects[201].maxHp == 2400);
	CHECK(s_WorldObjects[201].curHp == 2400);
	CHECK(s_WorldObjects[201].maxAmmo == 600);
	CHECK(s_WorldObjects[201].curAmmo == 600);

	// 5. DeleteObject removes tracking
	Remove(201);
	s_WorldObjects.erase(201);

	// 6. Savegame load simulation: NotePostLoad ensures no re-doubling
	// Suppose game is saved with objects 101, 102, 103 (already doubled).
	// On reload:
	NotePostLoad(20, 20);
	CHECK(HpActive());
	CHECK(AmmoActive());

	// If Apply is called on existing loaded handles, values must not change
	Apply(101);
	CHECK(s_WorldObjects[101].maxHp == 2000);
	CHECK(s_WorldObjects[101].curHp == 1000);
	CHECK(s_WorldObjects[101].maxAmmo == 800);
	CHECK(s_WorldObjects[101].curAmmo == 400);

	Apply(102);
	CHECK(s_WorldObjects[102].maxHp == 4000);
	CHECK(s_WorldObjects[102].curHp == 4000);

	// But a fresh unit created AFTER post-load DOES get doubled
	s_WorldObjects[301] = MockObject{true, 800, 800, 200, 200, 1};
	Apply(301);
	CHECK(s_WorldObjects[301].maxHp == 1600);
	CHECK(s_WorldObjects[301].curHp == 1600);
	CHECK(s_WorldObjects[301].maxAmmo == 400);
	CHECK(s_WorldObjects[301].curAmmo == 400);

	// 7. Individual options: Double HP only
	Reset();
	s_WorldObjects.clear();
	s_WorldObjects[401] = MockObject{true, 1000, 600, 500, 300, 1};
	Init(20, 10);
	CHECK(HpActive());
	CHECK(!AmmoActive());
	CHECK(s_WorldObjects[401].maxHp == 2000 && s_WorldObjects[401].curHp == 1200); // HP doubled
	CHECK(s_WorldObjects[401].maxAmmo == 500 && s_WorldObjects[401].curAmmo == 300); // Ammo untouched

	// 8. Individual options: Double Ammo only
	Reset();
	s_WorldObjects.clear();
	s_WorldObjects[501] = MockObject{true, 1000, 600, 500, 300, 1};
	Init(10, 20);
	CHECK(!HpActive());
	CHECK(AmmoActive());
	CHECK(s_WorldObjects[501].maxHp == 1000 && s_WorldObjects[501].curHp == 600); // HP untouched
	CHECK(s_WorldObjects[501].maxAmmo == 1000 && s_WorldObjects[501].curAmmo == 600); // Ammo doubled

	// 9. Percentages (T-791): the menu's sliders store tens of percent, an old
	// save or roll its Off/On 0 and 1, and anything else is read as a percent.
	CHECK(Percent(10) == 100 && Percent(13) == 130 && Percent(20) == 200);
	CHECK(Percent(0) == 100 && Percent(1) == 200);	// the Off/On days
	CHECK(Percent(4) == 100 && Percent(25) == 100 && Percent(137) == 140 && Percent(300) == 200);
	Reset();
	s_WorldObjects.clear();
	s_WorldObjects[601] = MockObject{true, 1000, 600, 500, 300, 1};
	Init(13, 15);	// 130% health, 150% ammo
	CHECK(HpPercent() == 130 && AmmoPercent() == 150);
	CHECK(s_WorldObjects[601].maxHp == 1300 && s_WorldObjects[601].curHp == 780);
	CHECK(s_WorldObjects[601].maxAmmo == 750 && s_WorldObjects[601].curAmmo == 450);

	// An old save: the tail holds 1 for "on", and it must come back as 200%.
	Reset();
	s_WorldObjects.clear();
	s_WorldObjects[602] = MockObject{true, 1000, 1000, 0, 0, 1};
	NotePostLoad(1, 0);
	CHECK(HpPercent() == 200 && AmmoPercent() == 100);
	CHECK(s_WorldObjects[602].maxHp == 1000);	// loaded objects are not redoubled
	Apply(602);
	CHECK(s_WorldObjects[602].maxHp == 1000);

	// Prediction callbacks must not replace the authoritative world's rules
	// or clear its processed handles, even during a prediction save restore.
	s_World = 0;
	s_WorldObjects.clear();
	Init(10, 20);	// ammo only, the rules the callback below must not change
	s_WorldObjects[501] = MockObject{true, 1000, 600, 500, 300, 1};
	Apply(501);
	s_World = 1;
	Init(20, 10);
	NotePostLoad(20, 10);
	Remove(501);
	CHECK(!HpActive() && AmmoActive());
	s_World = 0;
	Apply(501);
	CHECK(s_WorldObjects[501].maxAmmo == 1000);
	CHECK(s_WorldObjects[501].maxHp == 1000);

	// Every combination survives repeated reloads without changing damaged,
	// empty-ammo, neutral, allied or enemy objects. New and reused handles
	// still get exactly one multiplier after each reload.
	for (int hp : {10, 13, 20}) for (int ammo : {10, 13, 20}) {
		Reset();
		s_WorldObjects.clear();
		for (int team = 0; team < 16; ++team)
			s_WorldObjects[600 + team] = MockObject{true, 1200, 300, team ? 400L : 0L, team ? 100L : 0L, team};
		Init(hp, ammo);
		for (int load = 0; load < 3; ++load) {
			Reset(); // DLL Load suspends old rules while saved objects arrive.
			Apply(600);
			NotePostLoad(hp, ammo);
			CHECK(HpActive() == (hp != 10) && AmmoActive() == (ammo != 10));
			for (int team = 0; team < 16; ++team) {
				Apply(600 + team);
				const auto &obj = s_WorldObjects[600 + team];
				CHECK(obj.maxHp == 1200 * hp / 10 && obj.curHp == 300 * hp / 10);
				CHECK(obj.maxAmmo == (team ? 400 * ammo / 10 : 0) && obj.curAmmo == (team ? 100 * ammo / 10 : 0));
			}
		}
		for (int reuse = 0; reuse < 2; ++reuse) {
			s_WorldObjects[700] = MockObject{true, 800, 400, 200, 0, 2};
			Apply(700);
			CHECK(s_WorldObjects[700].maxHp == 800 * hp / 10 && s_WorldObjects[700].curHp == 400 * hp / 10);
			CHECK(s_WorldObjects[700].maxAmmo == 200 * ammo / 10 && s_WorldObjects[700].curAmmo == 0);
			Remove(700);
			s_WorldObjects.erase(700);
		}
	}

	Reset();
	std::printf("PASS: %d executed DoubleStats rules, damaged-ratio, team-wide, and save/load checks.\n", checks);
	return 0;
}
