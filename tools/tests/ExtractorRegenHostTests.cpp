// T-972 / SRC-852: ExtractorRegenHost against a fake engine. A damaged
// extractor stays hurt for 90 s, then gains 1% of maximum every 30 s; a new
// hit restarts the wait; repair, harmless and shield-only hits do not. A
// save/load in the middle of the cadence keeps the timer.
// T-980: an upgraded extractor heals itself 2% every 30 s from the first
// turn, and every allied object within the aura regains hull and ammo by
// distance: 2% to 100 m, linear falloff to nothing at 500 m.
#include <map>
#include <stdarg.h>
#include <stdio.h>
#include <string>
#include <string.h>
#include <vector>

typedef int Handle;
struct Vector { float x, y, z; Vector():x(0),y(0),z(0){} };

static int g_LogLines = 0;
void VrvLog(const char *format, ...) { (void)format; ++g_LogLines; }

struct Fake { Handle h; long health, max; bool around, alive; };
static std::map<Handle, Fake> g_World;
static Fake *Find(Handle h) { auto it = g_World.find(h); return it == g_World.end() ? nullptr : &it->second; }
bool IsAround(Handle h) { const Fake *f = Find(h); return f && f->around; }
bool IsAlive2(Handle h) { const Fake *f = Find(h); return f && f->alive && f->health > 0; }
long GetMaxHealth(Handle h) { const Fake *f = Find(h); return f ? f->max : 0; }
long GetCurHealth(Handle h) { const Fake *f = Find(h); return f ? f->health : 0; }
float GetHealth(Handle h) { const Fake *f = Find(h); return f && f->max > 0 ? (float)f->health / f->max : 0.f; }
static int g_AddCalls = 0;
void AddHealth(Handle h, long amount) { if (Fake *f = Find(h)) { f->health += amount; ++g_AddCalls; } }

// T-980 fake extras: position, team, ammo and the world handle list.
struct Team { int team; float x, y, z; long ammo, ammoMax; };
static std::map<Handle, Team> g_Teams;
static Team *TeamOf(Handle h) { auto it = g_Teams.find(h); return it == g_Teams.end() ? nullptr : &it->second; }
int GetTeamNum(Handle h) { const Team *t = TeamOf(h); return t ? t->team : 0; }
bool IsTeamAllied(int a, int b) { return (a == b) || (a == 1 && b == 2) || (a == 2 && b == 1); }
void GetPosition(Handle h, Vector &pos) { const Team *t = TeamOf(h); if (t) { pos.x = t->x; pos.y = t->y; pos.z = t->z; } }
long GetMaxAmmo(Handle h) { const Team *t = TeamOf(h); return t ? t->ammoMax : 0; }
long GetCurAmmo(Handle h) { const Team *t = TeamOf(h); return t ? t->ammo : 0; }
void AddAmmo(Handle h, long amount) { if (Team *t = TeamOf(h)) t->ammo += amount; }
static std::vector<Handle> g_All;
bool GetAllGameObjectHandles(size_t &count, Handle *data) {
    if (data == NULL) { count = g_All.size(); return true; }
    if (count > g_All.size()) return false;
    memcpy(data, &g_All[0], count * sizeof(Handle));
    return true;
}

// ODF: a table of names; an ODF provides virtual_class_extractor_upgraded
// when its table says so.
static std::map<std::string, bool> g_Upgraded;
bool GetODFStringInherited(const char *odf, const char *block, const char *key, char *out, size_t bytes, const char *base = "GameObjectClass") {
    (void)block; (void)base;
    out[0] = '\0';
    if (g_Upgraded.count(odf) == 0) return false;
    if (strcmp(key, "provideCount") == 0) { strcpy_s(out, bytes, "1"); return true; }
    if (strcmp(key, "provideName1") == 0 && g_Upgraded[odf]) { strcpy_s(out, bytes, "virtual_class_extractor_upgraded"); return true; }
    return false;
}

// Save/load backing store: the Write/Read overloads used by the host.
static char g_Blob[64 * 1024];
static int g_BlobLen = 0, g_BlobAt = 0;
static bool WriteBytes(void *ptr, int bytes) { if (g_BlobLen + bytes > (int)sizeof(g_Blob)) return false; memcpy(g_Blob + g_BlobLen, ptr, bytes); g_BlobLen += bytes; return true; }
bool Write(void *ptr, int bytes) { return WriteBytes(ptr, bytes); }
bool Write(int *array, int count) { return WriteBytes(array, count * (int)sizeof(int)); }
bool Write(bool *array, int count) { return WriteBytes(array, count * (int)sizeof(bool)); }
static bool ReadBytes(void *ptr, int bytes) { if (g_BlobAt + bytes > g_BlobLen) return false; memcpy(ptr, g_Blob + g_BlobAt, bytes); g_BlobAt += bytes; return true; }
bool Read(void *ptr, int bytes) { return ReadBytes(ptr, bytes); }
bool Read(int *array, int count) { return ReadBytes(array, count * (int)sizeof(int)); }
bool Read(bool *array, int count) { return ReadBytes(array, count * (int)sizeof(bool)); }
void ConvertHandles(Handle *array, int count) { (void)array; (void)count; }

#include "extractor_regen_impl.inc"

static int g_Checks = 0;
static void Check(bool ok, const char *what) {
    ++g_Checks;
    if (!ok) { printf("FAIL: %s\n", what); exit(1); }
    printf("PASS: %s\n", what);
}

static void Run(int TPS) {
    g_World.clear(); g_BlobLen = g_BlobAt = 0; g_AddCalls = 0; g_LogLines = 0;
    g_Teams.clear(); g_All.clear(); g_Upgraded.clear();
    Fake ex = { 7, 5000, 10000, true, true }; // 50% hull, max 10000 -> 1% = 100
    g_World[ex.h] = ex;
    g_Upgraded["ibscav"] = false;
    ExtractorRegenHost host;
    host.Init();
    host.AddObject(7, "ibscav");
    host.ObserveDamage(7, TPS);

    for (int s = 1; s <= 89; ++s) for (int t = 0; t < TPS; ++t) host.Execute(TPS);
    Check(Find(7)->health == 5000, "no health change in the first 89 seconds");
    for (int t = 0; t < TPS; ++t) host.Execute(TPS);
    Check(Find(7)->health == 5100, "1% restored at the 90-second mark");
    for (int s = 0; s < 30; ++s) for (int t = 0; t < TPS; ++t) host.Execute(TPS);
    Check(Find(7)->health == 5200, "1% again after another 30 seconds");

    // A new hit restarts the 90-second silence; no instant step is due.
    host.ObserveDamage(7, TPS);
    for (int s = 0; s < 89; ++s) for (int t = 0; t < TPS; ++t) host.Execute(TPS);
    Check(Find(7)->health == 5200, "a new attack restarts the wait");
    for (int s = 0; s < 30; ++s) for (int t = 0; t < TPS; ++t) host.Execute(TPS);
    Check(Find(7)->health == 5300, "regeneration resumes 90 seconds after the last hit");

    // Save/load mid-cadence: a fresh hit, then a save just before the next step.
    host.ObserveDamage(7, TPS);
    for (int s = 0; s < 89; ++s) for (int t = 0; t < TPS; ++t) host.Execute(TPS);
    for (int t = 0; t < TPS; ++t) host.Execute(TPS);
    Check(Find(7)->health == 5400, "the next step lands at 90 seconds");
    Check(host.Save(), "save writes the regen block");
    host.Init();
    Check(host.Load(), "load reads the regen block");
    Check(!host.More(), "a REX2 block says nothing follows it");
    host.PostLoad();
    for (int s = 0; s < 29; ++s) for (int t = 0; t < TPS; ++t) host.Execute(TPS);
    Check(Find(7)->health == 5400, "the loaded timer still waits the rest of the 30 seconds");
    for (int t = 0; t < TPS; ++t) host.Execute(TPS);
    Check(Find(7)->health == 5500, "the loaded timer fires on time");

    // Capped at full and a dead object drops out of the table.
    Find(7)->health = 9990;
    for (int s = 0; s < 31; ++s) for (int t = 0; t < TPS; ++t) host.Execute(TPS);
    Check(Find(7)->health == 10000, "health is capped at maximum");
    Find(7)->health = 0;
    for (int t = 0; t < TPS; ++t) host.Execute(TPS);
    int before = g_AddCalls;
    host.ObserveDamage(7, TPS);
    for (int s = 0; s < 121; ++s) for (int t = 0; t < TPS; ++t) host.Execute(TPS);
    Check(g_AddCalls == before, "a dead extractor is no longer regenerated");
}

// T-980: the upgraded extractor's aura. One upgraded tower at the origin of
// team 1; allied craft and a building at chosen distances; an enemy to prove
// it is left out; a plain extractor keeps the old timer.
static void RunAura(int TPS) {
    g_World.clear(); g_BlobLen = g_BlobAt = 0; g_AddCalls = 0; g_LogLines = 0;
    g_Teams.clear(); g_All.clear(); g_Upgraded.clear();

    g_Upgraded["ibscup"] = true;
    g_Upgraded["ibscav"] = false;

    // The upgraded tower itself, hurt to 50%.
    Fake up = { 30, 5000, 10000, true, true };
    g_World[up.h] = up;
    g_Teams[30] = Team{ 1, 0, 0, 0, 0, 0 };
    g_All.push_back(30);

    // An allied craft at 50 m (full rate) with a hurt hull and empty ammo.
    Fake near = { 31, 1000, 4000, true, true };
    g_World[near.h] = near;
    g_Teams[31] = Team{ 1, 50, 0, 0, 0, 100 };
    g_All.push_back(31);

    // An allied building at 300 m: the rate is half.
    Fake mid = { 32, 100, 2000, true, true };
    g_World[mid.h] = mid;
    g_Teams[32] = Team{ 1, 300, 0, 0, 0, 0 };
    g_All.push_back(32);

    // An allied craft beyond the horizon: nothing reaches it.
    Fake far = { 33, 800, 4000, true, true };
    g_World[far.h] = far;
    g_Teams[33] = Team{ 2, 600, 0, 0, 0, 0 };
    g_All.push_back(33);

    // An enemy craft close by: the aura is for allies only.
    Fake foe = { 34, 1000, 4000, true, true };
    g_World[foe.h] = foe;
    g_Teams[34] = Team{ 3, 60, 0, 0, 0, 0 };
    g_All.push_back(34);

    // A plain extractor: it must keep the T-972 damage wait, not the aura.
    Fake plain = { 35, 5000, 10000, true, true };
    g_World[plain.h] = plain;
    g_Teams[35] = Team{ 1, 10, 0, 0, 0, 0 };
    g_All.push_back(35);

    ExtractorRegenHost host;
    host.Init();
    host.AddObject(30, "ibscup");
    host.AddObject(35, "ibscav");

    // 29 s in: the tower's own step has not landed yet, but the allies
    // already feel a steady trickle: 2% over the 30-second window, dripped
    // second by second (full window for the near ally is 80 hp).
    for (int s = 1; s <= 29; ++s) for (int t = 0; t < TPS; ++t) { host.Execute(TPS); }
    Check(Find(30)->health == 5000, "the aura waits out its 30-second cadence");
    Check(Find(31)->health == 1078, "allies gain hull gradually, second by second");

    // The 30-second step: the tower heals 2% of itself; the near ally
    // 2% hull and 2% ammo; the 300 m building half of that; the far ally,
    // the enemy and the plain extractor nothing.
    for (int t = 0; t < TPS; ++t) { host.Execute(TPS); }
    Check(Find(30)->health == 5200, "an upgraded extractor restores 2% of its own hull");
    Check(Find(31)->health == 1080, "a full-rate ally regains 2% hull within 100 m");
    Check(g_Teams[31].ammo == 2, "the same ally regains 2% ammunition");
    Check(Find(32)->health == 120, "a 300 m building heals at the half rate");
    Check(Find(33)->health == 800, "nothing reaches 600 m");
    Check(Find(34)->health == 1000, "an enemy gains nothing from the aura");
    Check(Find(35)->health == 5200, "a plain extractor inside the aura heals by distance, not its own timer");

    // Under fire the aura does not stop: a hit on the tower, and the next
    // step still restores it and its allies.
    host.ObserveDamage(30, TPS);
    for (int s = 0; s < 30; ++s) for (int t = 0; t < TPS; ++t) { host.Execute(TPS); }
    Check(Find(30)->health == 5400, "the aura keeps healing while the tower is under attack");

    // Save/load keeps the aura flag.
    Check(host.Save(), "the aura save writes the regen block");
    host.Init();
    Check(host.Load(), "the aura loads the regen block");
    host.PostLoad();
    for (int s = 0; s < 30; ++s) for (int t = 0; t < TPS; ++t) { host.Execute(TPS); }
    Check(Find(30)->health == 5600, "the loaded aura still heals its tower");
    Check(Find(31)->health == 1240, "the loaded aura still heals its allies");

    // The tower's death drops the aura; its allies stop gaining.
    Find(30)->health = 0;
    Find(30)->alive = false;
    const long nearHealth = Find(31)->health;
    for (int s = 0; s < 61; ++s) for (int t = 0; t < TPS; ++t) { host.Execute(TPS); }
    Check(Find(31)->health == nearHealth, "a dead aura heals nobody");
}

// T-1105: "REX3" is the same block with another (the explored map radar)
// after it; REX2 saves still load and end there.
static void RunMore() {
    g_World.clear(); g_BlobLen = g_BlobAt = 0; g_AddCalls = 0; g_LogLines = 0;
    ExtractorRegenHost more;
    Check(more.Save(true), "save writes the REX3 block");
    int trailing = 0x31474f46;
    Check(Write(&trailing, 1), "another block follows it");
    more.Init();
    Check(!more.More(), "Init says nothing follows");
    Check(more.Load() && more.More(), "load reads REX3 and says another block follows");
    int next = 0;
    Check(Read(&next, 1) && next == 0x31474f46, "the block after it is read in place");
    g_BlobLen = g_BlobAt = 0;
    int other = 0x34584552; // "REX4": no build wrote it
    Check(Write(&other, 1) && !more.Load() && !more.More(), "an unknown tag is not read");
}

int main() {
    RunMore();
    Run(10);
    Run(20);
    RunAura(10);
    RunAura(20);
    printf("PASS: %d extractor regen checks.\n", g_Checks);
    return 0;
}
