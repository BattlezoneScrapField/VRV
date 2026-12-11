#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <limits>
#include <map>
#include <vector>
#include <ScriptUtils.h>

struct Object { int id, team; Vector pos; const char *cls; bool alive = true, craft = true;
    bool person = false, building = false; };
static std::map<Handle, Object> objects;
static std::vector<Handle> enumeration;
static float randomFraction;
static int randomDraws, checks, failures;
enum { Get_GOClass };
static bool GetAllGameObjectHandles(size_t &count, Handle *out) {
    count = enumeration.size();
    if(out) std::copy(enumeration.begin(), enumeration.end(), out);
    return true;
}
static bool IsCraftOrPerson(Handle h) { return objects.at(h).craft || objects.at(h).person; }
static bool IsCraftButNotPerson(Handle h) { return objects.at(h).craft && !objects.at(h).person; }
static bool IsPerson(Handle h) { return objects.at(h).person; }
static bool IsBuilding(Handle h) { return objects.at(h).building; }
static bool HasPilot(Handle h) { return objects.at(h).craft && !objects.at(h).person; }
static bool IsAround(Handle h) { return objects.find(h) != objects.end(); }
static bool IsAlive2(Handle h) { return objects.at(h).alive; }
static int GetTeamNum(Handle h) { return objects.at(h).team; }
static bool IsTeamAllied(int a, int b) { return a == b || (a == 1 && b == 3) || (a == 3 && b == 1); }
static void GetPosition(Handle h, Vector &out) { out = objects.at(h).pos; }
void GetObjInfo(Handle h, int, char *out) { strcpy_s(out, 64, objects.at(h).cls); }
static float GetRandomFloat(float limit) { ++randomDraws; return randomFraction * limit; }
#include "ObjectScan.h"
#ifndef VRV_OBJECT_SCAN_PRESENCE
// Historical subjects lack the separate presence query. Compile the same
// behavioral oracle against them rather than failing at a missing symbol.
static bool EnemyPresentNear(int team, const Vector &where, float range) {
    return EnemyNear(team, where, range, 0, false) != 0;
}
#endif

static void Check(bool pass, const char *what) {
    ++checks;
    if(!pass) { ++failures; std::fprintf(stderr, "FAIL: %s\n", what); }
}
static int Id(Handle h) { return h ? objects.at(h).id : 0; }
static void Peer(bool remapped) {
    objects.clear(); enumeration.clear(); randomDraws = 0;
    const Object scene[] = {
        {1, 2, Vector(30, 0, 0), "CLASS_WINGMAN"},
        {2, 2, Vector(-30, 0, 0), "CLASS_WINGMAN"},
        {3, 2, Vector(0, 0, 40), "CLASS_SERVICE"},
        {4, 1, Vector(1, 0, 0), "CLASS_WINGMAN"},
        {5, 3, Vector(2, 0, 0), "CLASS_WINGMAN"},
        {6, 0, Vector(3, 0, 0), "CLASS_WINGMAN"},
        {7, 2, Vector(4, 0, 0), "CLASS_WINGMAN", false},
        {8, 2, Vector(5, 0, 0), "CLASS_POWERUP", true, false},
        {9, 2, Vector(300, 0, 0), "CLASS_WINGMAN"}
    };
    for(const auto &o : scene) {
        const Handle h = remapped ? 70000 - o.id * 71 : o.id;
        objects.emplace(h, o); enumeration.push_back(h);
    }
}
int main() {
    for(int pick = 0; pick < 3; ++pick) {
        int expected = 0;
        for(bool remapped : {false, true}) {
            Peer(remapped); randomFraction = (pick + 0.25f) / 3.0f;
            for(int permutation = 0; permutation < 18; ++permutation) {
                std::rotate(enumeration.begin(), enumeration.begin() + 1, enumeration.end());
                if(permutation & 1) std::reverse(enumeration.begin(), enumeration.end());
                const int actual = Id(EnemyNear(1, Vector(), 100, 0, true));
                if(!expected) expected = actual;
                Check(actual == expected, "same random draw selects the same enemy across enumeration and handle remapping");
                Check(Id(EnemyNear(1, Vector(), 100, 0, false)) == 2,
                    "equidistant nearest targets use synchronized place instead of enumeration");
            }
            Check(randomDraws == 18, "each nonempty random search consumes exactly one synchronized draw");
        }
    }
    Peer(false); randomFraction = 0;
    Check(Id(EnemyNear(1, Vector(), 100, 2, false)) == 1, "explicit exclusion retains the next nearest enemy");
    objects[2].pos = objects[1].pos;
    Check(EnemyNear(1, Vector(), 35, 0, false) == 0,
        "indistinguishable nearest twins defer retargeting instead of choosing a local identity");
    const int before = randomDraws;
    Check(EnemyNear(1, Vector(), 35, 0, true) == 0 && randomDraws == before + 1,
        "an ambiguous random target retains one draw and produces no peer-local target");
    Check(EnemyPresentNear(1, Vector(), 35), "ambiguous twins still make a pool dangerous");
    objects[2].pos.x += 1;
    Check(Id(EnemyNear(1, Vector(), 35, 0, false)) == 1, "retargeting resumes as soon as twins separate");
    for(auto &entry : objects) entry.second.alive = false;
    const int emptyDraws = randomDraws;
    Check(!EnemyPresentNear(1, Vector(), 100) && !EnemyNear(1, Vector(), 100, 0, true) && randomDraws == emptyDraws,
        "empty searches consume no random input");
    objects[1].alive = true; objects[1].pos.x = std::numeric_limits<float>::quiet_NaN();
    Check(!EnemyNear(1, Vector(), 100, 0, true) && !EnemyPresentNear(1, Vector(), 100),
        "nonfinite positions cannot enter a target ordering");

    // PriorityEnemyNear: combat unit > service craft > building > pilot.
    {
        objects.clear(); enumeration.clear();
        const auto place = [&](Handle h, int id, float x, const char *cls, bool craft, bool person, bool building) {
            Object o{};
            o.id = id; o.team = 2; o.pos = Vector(x, 0, 0); o.cls = cls;
            o.craft = craft; o.person = person; o.building = building;
            objects.emplace(h, o); enumeration.push_back(h);
        };
        place(10, 10, 60.0f, "CLASS_WINGMAN",    true,  false, false);
        place(11, 11, 30.0f, "CLASS_SCAVENGER",  true,  false, false);
        place(12, 12, 5.0f,  "CLASS_FACTORY",    false, false, true);
        place(13, 13, 2.0f,  "CLASS_PERSON",     false, true,  false);
        Check(Id(PriorityEnemyNear(1, Vector(), 100, 0)) == 10,
            "priority pick takes the combat unit behind a closer service craft, building and pilot");
        objects.erase(10);
        Check(Id(PriorityEnemyNear(1, Vector(), 100, 0)) == 11,
            "priority pick takes the service craft when no combat unit is in reach");
        Check(Id(PriorityEnemyNear(1, Vector(), 100, 0, true, true)) == 11,
            "priority pick keeps the service craft over a closer building and pilot");
        objects.erase(11);
        Check(Id(PriorityEnemyNear(1, Vector(), 100, 0, true, true)) == 12,
            "priority pick takes the building over a closer pilot");
        objects.erase(12);
        Check(Id(PriorityEnemyNear(1, Vector(), 100, 0, true, true)) == 13,
            "priority pick takes the pilot only when nothing else is in reach");
        Check(PriorityEnemyNear(1, Vector(), 100, 0) == 0,
            "priority pick leaves a lone pilot alone unless pilots are allowed");
    }

    std::printf("%s: %d executed object-scan checks.\n", failures ? "FAIL" : "PASS", checks);
    return failures ? 1 : 0;
}
