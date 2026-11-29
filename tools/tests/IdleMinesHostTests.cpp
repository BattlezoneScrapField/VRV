// T-335: IdleMinesHost.cpp against a fake engine. A computer team's craft with
// a proximity mine dispenser stands idle near its recycler while an enemy
// scout drives an east-west road 230 m away; once the road is clear it lays
// a batch across the road and drives back. Around it: the player's ship, a
// busy craft, a craft whose difficulty cap has no mines and one without mines
// (none of them moves). Then: the same game with the objects listed backwards
// and with other handle values (a joined machine), a save and load in the
// middle of the batch, and a batch broken off by another order or an enemy.
// Test-IdleMines.ps1 builds idle_host_impl.inc from WeaponChoiceHost.h/.cpp
// and IdleMinesHost.h/.cpp without their includes, and maputils_odf.inc from
// MapUtils.h's CleanODFName and GetODFStringInherited.
#include <algorithm>
#include <map>
#include <math.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <string>
#include <unordered_map>
#include <vector>

typedef int Handle;
typedef int TeamNum;
struct Vector {
    float x, y, z;
    Vector() : x(0), y(0), z(0) {}
    Vector(float a, float b, float c) : x(a), y(b), z(c) {}
};
enum ObjectInfoType { Get_CFG, Get_Weapon0Config, Get_Weapon1Config, Get_Weapon2Config, Get_Weapon3Config, Get_Weapon4Config,
    Get_GOClass = 30 };
const int DLL_TEAM_SLOT_RECYCLER = 1;
const int DLL_TEAM_SLOT_FACTORY = 2;

// ---- fake ODFs: file -> section -> key -> value
typedef std::map<std::string, std::string> Keys;
static std::map<std::string, std::map<std::string, Keys>> g_Odf;
static std::string Low(const char *s) { std::string t(s ? s : ""); for (char &c : t) if (c >= 'A' && c <= 'Z') c = (char)(c - 'A' + 'a'); return t; }
static void Odf(const char *name, const char *section, const char *key, const char *value) { g_Odf[Low(name)][Low(section)][Low(key)] = value; }
static std::string Stem(const char *file) { std::string t = Low(file); if (t.size() > 4 && t.compare(t.size() - 4, 4, ".odf") == 0) t.resize(t.size() - 4); return t; }
bool DoesODFExist(const char *odf) { return g_Odf.count(Stem(odf)) != 0; }
bool OpenODF(const char *name) { return DoesODFExist(name); }
bool CloseODF(const char *) { return true; }
int GetODFString(const char *file, const char *block, const char *name, size_t len, char *value, const char *def) {
    const auto f = g_Odf.find(Stem(file));
    const char *found = nullptr;
    if (f != g_Odf.end()) {
        const auto s = f->second.find(Low(block));
        if (s != f->second.end()) { const auto k = s->second.find(Low(name)); if (k != s->second.end()) found = k->second.c_str(); }
    }
    if (value && len) strncpy_s(value, len, found ? found : (def ? def : ""), _TRUNCATE);
    return found ? 1 : 0;
}

#include "maputils_odf.inc"

// ---- fake objects
enum AiCommand { CMD_NONE, CMD_ATTACK, CMD_LAY_MINES, CMD_GO };
struct Fake {
    Handle h = 0;
    int team = 0;
    std::string cfg;
    std::string weapon[5];
    Vector pos, velocity;
    bool craft = true, building = false, player = false, unfolded = false, hidden = false;
    int teamSlot = 0;
    Handle target = 0;
    long health = 1000, ammo = 3000, maxAmmo = 3000, mask = 15;
    Vector front = Vector(1, 0, 0);
    AiCommand cmd = CMD_NONE;
    Vector where;
    Handle ordered = 0;
    int gotos = 0, fires = 0;
};
static std::vector<Fake> g_World;
static std::vector<std::string> g_Log;
static Handle g_NextMine = 3000;
static Fake *Find(Handle h) { for (Fake &f : g_World) if (f.h == h) return &f; return nullptr; }

bool GetAllGameObjectHandles(size_t &count, Handle *out) {
    if (!out) { count = g_World.size(); return true; }
    if (count < g_World.size()) return false;
    for (size_t i = 0; i < g_World.size(); ++i) out[i] = g_World[i].h;
    count = g_World.size();
    return true;
}
bool IsAround(Handle h) { return Find(h) != nullptr; }
bool IsCraftButNotPerson(Handle h) { const Fake *f = Find(h); return f && f->craft; }
bool IsCraftOrPerson(Handle h) { return IsCraftButNotPerson(h); }
bool IsBuilding(Handle h) { const Fake *f = Find(h); return f && f->building; }
bool IsAlive2(Handle h) { const Fake *f = Find(h); return f && f->craft && f->health > 0; }
TeamNum GetTeamNum(Handle h) { const Fake *f = Find(h); return f ? f->team : 0; }
void GetPosition(Handle h, Vector &pos) { const Fake *f = Find(h); pos = f ? f->pos : Vector(); }
Vector GetVelocity(Handle h) { const Fake *f = Find(h); return f ? f->velocity : Vector(); }
bool IsPlayer(Handle h) { const Fake *f = Find(h); return f && f->player; }
bool IsVisibleTo(Handle h, int) { const Fake *f = Find(h); return f && !f->hidden; }
Handle GetTarget(Handle h) { const Fake *f = Find(h); return f ? f->target : 0; }
AiCommand GetCurrentCommand(Handle h) { const Fake *f = Find(h); return f ? f->cmd : CMD_NONE; }
Handle GetCurrentWho(Handle h) { const Fake *f = Find(h); return f ? f->ordered : 0; }
Vector GetCurrentCommandWhere(Handle h) { const Fake *f = Find(h); return f ? f->where : Vector(); }
void Goto(Handle h, const Vector &pos, int) { if (Fake *f = Find(h)) { f->cmd = CMD_GO; f->where = pos; ++f->gotos; } }
long GetCurHealth(Handle h) { const Fake *f = Find(h); return f ? f->health : 0; }
long GetCurAmmo(Handle h) { const Fake *f = Find(h); return f ? f->ammo : 0; }
long GetMaxAmmo(Handle h) { const Fake *f = Find(h); return f ? f->maxAmmo : 0; }
long GetWeaponMask(Handle h) { const Fake *f = Find(h); return f ? f->mask : 0; }
void SetWeaponMask(Handle h, long mask) { if (Fake *f = Find(h)) f->mask = mask; }
Vector GetFront(Handle h) { const Fake *f = Find(h); return f ? f->front : Vector(); }
void Vrv185SetPitch(Handle, float) {}
typedef bool (*BulletAimCallback)(Handle, const Vector &, const Vector &, const char *, Vector &);
void Vrv185SetBulletAimCallback(BulletAimCallback) {}
float TerrainFindFloor(float, float) { return 0.f; }
bool IsDeployed(Handle h) { const Fake *f = Find(h); return f && f->unfolded; }
int GetCurWorld() { return 0; }
float Vrv185GetGravity() { return 12.5f; }
// A dispenser drops its mine where the craft stands when its hardpoint (and
// only its) is armed and the ammo is there, as the T-335 probe saw in game.
void FireAt(Handle h, Handle, bool) {
    Fake *f = Find(h);
    if (!f) return;
    ++f->fires;
    if (f->mask != 16 || f->weapon[4] != "testminegun" || f->ammo < 200) return;
    f->ammo -= 200;
    Fake mine;
    mine.h = g_NextMine++; mine.team = f->team; mine.cfg = "testprox"; mine.pos = f->pos;
    mine.craft = false; mine.ammo = mine.maxAmmo = 0; mine.mask = 0;
    g_World.push_back(mine);
}
// Teams 2 and 3 are allies.
bool IsTeamAllied(TeamNum a, TeamNum b) { return a == b || (a > 1 && b > 1); }
bool GetObjInfo(Handle h, ObjectInfoType type, char out[64]) {
    out[0] = '\0';
    const Fake *f = Find(h);
    if (!f) return false;
    const std::string &text = (type == Get_CFG) ? f->cfg : f->weapon[type - Get_Weapon0Config];
    strcpy_s(out, 64, text.c_str());
    return true;
}
Handle GetObjectByTeamSlot(int team, int slot) {
    for (const Fake &f : g_World) if (f.team == team && f.teamSlot == slot) return f.h;
    return 0;
}
void VrvLog(const char *format, ...) {
    char line[512];
    va_list args;
    va_start(args, format);
    vsprintf_s(line, format, args);
    va_end(args);
    g_Log.push_back(line);
    printf("  VRV.log: %s\n", line);
}

// ---- the save file
static std::vector<int> g_Save;
static size_t g_ReadAt = 0;
static int g_Remap = 0; // ConvertHandles adds this (the handles of a loaded game differ)
bool Write(int *v, int count) { g_Save.insert(g_Save.end(), v, v + count); return true; }
bool Read(int *v, int count) {
    if (g_ReadAt + (size_t)count > g_Save.size()) return false;
    memcpy(v, &g_Save[g_ReadAt], sizeof(int) * (size_t)count);
    g_ReadAt += (size_t)count;
    return true;
}
void ConvertHandles(Handle *h, int count) { for (int i = 0; i < count; ++i) if (h[i]) h[i] += g_Remap; }

#include "WeaponChoice.h"
#include "IdleMines.h"
#include "idle_host_impl.inc"

static int g_Failures = 0;
static void Check(bool ok, const char *what) {
    printf("%s: %s\n", ok ? "PASS" : "FAIL", what);
    if (!ok) ++g_Failures;
}

static void Odfs() {
    Odf("testminegun", "WeaponClass", "classLabel", "dispenser");
    Odf("testminegun", "DispenserClass", "objectClass", "testprox");
    Odf("testprox", "GameObjectClass", "classLabel", "proximity");
    Odf("testprox", "GameObjectClass", "maxAmmo", "200");
    Odf("testprox", "ProximityMineClass", "suppressRadius", "40");
    Odf("gminigun_c", "WeaponClass", "classLabel", "machinegun");
}

static int g_Offset = 0; // added to every handle: another machine's numbering
static bool g_LayerBusy = false, g_LayerCapped = false;
static Handle H(int h) { return h + g_Offset; }

static Fake Layer(int h, float x, float z) {
    Fake f;
    f.h = H(h); f.team = 2; f.cfg = "testlayer"; f.pos = Vector(x, 0, z);
    f.weapon[0] = "gminigun_c"; f.weapon[4] = "testminegun";
    return f;
}

// The base layout; `backwards` lists the objects in the other order.
static void Build(bool backwards) {
    g_LayerBusy = g_LayerCapped = false;
    g_World.clear();
    g_Log.clear();
    g_NextMine = 3000 + g_Offset;
    Fake home; home.h = H(50); home.team = 2; home.cfg = "ibrecy"; home.craft = false; home.building = true; home.teamSlot = DLL_TEAM_SLOT_RECYCLER;
    g_World.push_back(home);
    Fake theirs = home; theirs.h = H(60); theirs.team = 1; theirs.pos = Vector(0, 0, 1200);
    g_World.push_back(theirs);
    g_World.push_back(Layer(10, 20, 100));
    Fake player = Layer(11, -200, 100); player.player = true;
    g_World.push_back(player);
    g_World.push_back(Layer(12, -100, 100));   // busy
    g_World.push_back(Layer(13, -150, 50));    // capped
    Fake plain = Layer(14, 60, 60); plain.weapon[4] = "";
    g_World.push_back(plain);
    Fake scout; scout.h = H(20); scout.team = 1; scout.cfg = "fvscout"; scout.pos = Vector(140, 0, 300); scout.velocity = Vector(12, 0, 0);
    g_World.push_back(scout);
    if (backwards) std::reverse(g_World.begin(), g_World.end());
}

static int Cap(void *, Handle h) { return h == H(13) || (g_LayerCapped && h == H(10)) ? 15 : 31; }
static bool Busy(const void *, Handle h) { return h == H(12) || (g_LayerBusy && h == H(10)); }

// One turn of the craft: a Go To drives 15 m/s and ends 1 m from its point.
static void Move() {
    for (Fake &f : g_World) {
        if (!f.craft || f.cmd != CMD_GO) continue;
        const float dx = f.where.x - f.pos.x, dz = f.where.z - f.pos.z, d = sqrtf(dx * dx + dz * dz);
        if (d <= 1.f) { f.cmd = CMD_NONE; f.velocity = Vector(); continue; }
        const float step = d < 0.75f ? d : 0.75f;
        f.pos.x += dx / d * step; f.pos.z += dz / d * step;
        f.velocity = Vector(dx / d * 15.f, 0, dz / d * 15.f);
    }
}

static IdleMinesHost g_Host, g_Other;

static void Turn(IdleMinesHost &host, int turn) {
    host.Execute(turn, 20, &Cap, nullptr);
    Move();
    // The scout leaves the road after 30 s, for its base.
    if (turn == 600) if (Fake *s = Find(H(20))) { s->pos = Vector(0, 0, 1150); s->velocity = Vector(); }
}

struct Laid { float x, z; };
static std::vector<Laid> Mines() {
    std::vector<Laid> out;
    for (const Fake &f : g_World) if (f.cfg == "testprox") out.push_back(Laid{ f.pos.x, f.pos.z });
    std::sort(out.begin(), out.end(), [](const Laid &a, const Laid &b) { return a.z < b.z || (a.z == b.z && a.x < b.x); });
    return out;
}
static bool Same(const std::vector<Laid> &a, const std::vector<Laid> &b) {
    if (a.size() != b.size()) return false;
    for (size_t i = 0; i < a.size(); ++i) if (fabsf(a[i].x - b[i].x) > 1e-3f || fabsf(a[i].z - b[i].z) > 1e-3f) return false;
    return true;
}
static int Planned() {
    for (const std::string &line : g_Log) {
        const size_t at = line.find(" lays ");
        if (at != std::string::npos) return atoi(line.c_str() + at + 6);
    }
    return 0;
}
static bool Logged(const char *text) {
    for (const std::string &line : g_Log) if (line.find(text) != std::string::npos) return true;
    return false;
}
static std::vector<int> Saved(IdleMinesHost &host) { g_Save.clear(); host.Save(); return g_Save; }

int main() {
    Odfs();
    g_Host.SetBusy(&Busy, nullptr);
    g_Other.SetBusy(&Busy, nullptr);

    // ---- the batch
    Build(false);
    g_Host.Init();
    int turn = 0;
    bool owned = false, ownedOther = false;
    int firstOwned = -1;
    for (; turn < 6000; ++turn) {
        Turn(g_Host, turn);
        if (g_Host.OwnsOrder(H(10), CMD_GO)) {
            if (!owned) firstOwned = turn;
            owned = true;
            ownedOther = ownedOther || g_Host.OwnsOrder(H(10), CMD_ATTACK) || g_Host.OwnsOrder(H(14), CMD_GO);
        }
    }
    const std::vector<Laid> laid = Mines();
    const int planned = Planned();
    printf("  %d planned, %d laid:", planned, (int)laid.size());
    for (const Laid &m : laid) printf(" (%.1f, %.1f)", m.x, m.z);
    printf("\n");
    Check(Logged("Idle mines: testlayer 10 team 2 lays") && planned >= 2 && planned <= 5, "the idle layer plans a batch of 2 to 5 on the scout's road");
    Check((int)laid.size() == planned, "every planned mine is laid, and no second batch on the mined road");
    bool across = !laid.empty();
    for (size_t i = 0; i < laid.size(); ++i) {
        // The road's cell centres on (140, 300); the line runs north-south.
        const float z = 300.f + 40.f * ((float)i - 0.5f * (float)(laid.size() - 1));
        across = across && sqrtf((laid[i].x - 140.f) * (laid[i].x - 140.f) + (laid[i].z - z) * (laid[i].z - z)) <= 4.5f;
    }
    Check(across, "across the east-west road at x 140, a mine's spacing (40 m) apart, each within 4.5 m of its point");
    const Fake *layer = Find(H(10));
    Check(layer->ammo == 3000 - 200 * planned && layer->ammo >= 900, "200 ammo a mine, never into the 30 % reserve");
    Check(sqrtf((layer->pos.x - 20.f) * (layer->pos.x - 20.f) + (layer->pos.z - 100.f) * (layer->pos.z - 100.f)) <= 25.f &&
          layer->cmd == CMD_NONE, "back where it stood, idle");
    Check(layer->mask == 15, "its weapon mask is its own again");
    Check(owned && !ownedOther, "the Go To is the planner's own while out (the radio stays quiet), no other order or craft");
    Check(Logged("done, laid") && Logged("(no base)") == false, "VRV.log says when the batch is through");
    bool still = true;
    for (int h : { 11, 12, 13, 14 }) { const Fake *f = Find(H(h)); still = still && f->gotos == 0 && f->fires == 0 && f->ammo == 3000; }
    Check(still, "the player's ship, a busy craft, a craft capped off its mines and one without mines never move or fire");
    printf("  out at turn %d\n", firstOwned);
    Check(firstOwned > 600, "it waited for the scout to leave the road (a fight near the site is no place to mine)");
    const std::vector<int> end = Saved(g_Host);

    // ---- the same game, the objects listed backwards
    Build(true);
    g_Other.Init();
    for (int t = 0; t < 6000; ++t) Turn(g_Other, t);
    Check(Same(Mines(), laid), "listed backwards: the same mines");
    Check(Saved(g_Other) == end, "listed backwards: the same saved state");

    // ---- other handle values (a machine that joined)
    g_Offset = 500;
    Build(true);
    g_Other.Init();
    for (int t = 0; t < 6000; ++t) Turn(g_Other, t);
    Check(Same(Mines(), laid), "other handle values: the same mines");
    g_Offset = 0;

    // ---- save and load in the middle of the batch
    Build(false);
    g_Host.Init();
    turn = 0;
    for (; turn < 6000 && Mines().size() < 1; ++turn) Turn(g_Host, turn);
    for (int k = 0; k < 17; ++k) Turn(g_Host, turn++); // the next step sent it on, the one after not yet
    Check(Mines().size() == 1 && g_Host.OwnsOrder(H(10), CMD_GO) && Find(H(10))->cmd == CMD_GO, "the first mine is out, the craft on its way to the next");
    const std::vector<int> middle = Saved(g_Host);
    g_ReadAt = 0;
    g_Remap = 0;
    Check(g_Other.Load(), "the block loads");
    g_Other.PostLoad();
    Check(Saved(g_Other) == middle, "loaded, it saves the same");
    const std::vector<Fake> world = g_World;
    for (int t = turn; t < 6000; ++t) Turn(g_Host, t);
    const std::vector<Laid> straight = Mines();
    g_World = world;
    for (int t = turn; t < 6000; ++t) Turn(g_Other, t);
    Check(Same(Mines(), straight) && Same(straight, laid), "the loaded game lays the rest of the batch the same");

    // Handles of a loaded game are converted.
    g_Save = middle; g_ReadAt = 0; g_Remap = 1000;
    g_Other.Load(); g_Other.PostLoad();
    g_Remap = 0;
    Check(g_Other.OwnsOrder(H(10) + 1000, CMD_GO) && !g_Other.OwnsOrder(H(10), CMD_GO), "PostLoad converts the craft's handle");
    // A broken job costs that job only; a wrong tag costs the block.
    std::vector<int> broken = middle;
    const size_t phases = 1 + (size_t)(vrv::idlemines::kTEAMS * vrv::idlemines::kCELLS * 6) + (size_t)vrv::idlemines::kJOBS;
    for (size_t n = 0; n < (size_t)vrv::idlemines::kJOBS; ++n) if (broken[1 + vrv::idlemines::kTEAMS * vrv::idlemines::kCELLS * 6 + n] == H(10)) broken[phases + n] = 99;
    g_Save = broken; g_ReadAt = 0;
    Check(g_Other.Load() && !g_Other.OwnsOrder(H(10), CMD_GO), "a job with a phase out of range is dropped, the rest loads");
    g_Save = middle; g_Save[0] = 0; g_ReadAt = 0;
    Check(!g_Other.Load() && Saved(g_Other) != middle, "another block's tag: nothing is taken from it");
    g_Save = middle; g_Save.resize(100); g_ReadAt = 0;
    Check(!g_Other.Load(), "a short block fails");

    // ---- broken off: another order
    Build(false);
    g_Host.Init();
    turn = 0;
    for (; turn < 6000 && !g_Host.OwnsOrder(H(10), CMD_GO); ++turn) Turn(g_Host, turn);
    Find(H(10))->cmd = CMD_ATTACK; Find(H(10))->ordered = H(20);
    const int gotos = Find(H(10))->gotos;
    for (int k = 0; k < 400; ++k) Turn(g_Host, turn++);
    Check(Find(H(10))->cmd == CMD_ATTACK && Find(H(10))->gotos == gotos && Mines().empty(), "another order on the way: the craft obeys it, no Go To over it, no mine");
    Check(Logged("laid 0 of") && Logged("(another order)"), "VRV.log names the order");

    // ---- broken off: an enemy
    Build(false);
    g_Host.Init();
    turn = 0;
    for (; turn < 6000 && !g_Host.OwnsOrder(H(10), CMD_GO); ++turn) Turn(g_Host, turn);
    { Fake *layerNow = Find(H(10)); Fake *scoutNow = Find(H(20)); scoutNow->pos = Vector(layerNow->pos.x + 80.f, 0, layerNow->pos.z); }
    const int before = Find(H(10))->gotos;
    for (int k = 0; k < 400; ++k) Turn(g_Host, turn++);
    Check(Find(H(10))->gotos == before && Mines().empty() && Logged("(enemy near)"), "an enemy near on the way: the batch ends, the craft's own AI fights");
    // A craft lifted off the ground must not drop a mine in mid-air.
    Build(false);
    g_Host.Init();
    turn = 0;
    for (; turn < 6000 && !g_Host.OwnsOrder(H(10), CMD_GO); ++turn) Turn(g_Host, turn);
    Find(H(10))->pos.y = 40.f; // well above the floor the fake engine reports
    const int airGotos = Find(H(10))->gotos;
    for (int k = 0; k < 400; ++k) Turn(g_Host, turn++);
    Check(Find(H(10))->gotos == airGotos && Mines().empty() && Logged("(airborne)"),
          "a layer lifted into the air drops no mine and logs airborne");
    // An enemy the team cannot see is no reason.
    Build(false);
    g_Host.Init();
    turn = 0;
    for (; turn < 6000 && !g_Host.OwnsOrder(H(10), CMD_GO); ++turn) Turn(g_Host, turn);
    { Fake *layerNow = Find(H(10)); Fake *scoutNow = Find(H(20)); scoutNow->pos = Vector(layerNow->pos.x + 80.f, 0, layerNow->pos.z); scoutNow->hidden = true; }
    for (int k = 0; k < 2000; ++k) Turn(g_Host, turn++);
    Check(!Mines().empty() && !Logged("(enemy near)"), "an enemy the team does not see does not stop it");

    // ---- no traffic seen: nothing laid
    Build(false);
    Find(H(20))->hidden = true;
    g_Host.Init();
    for (int t = 0; t < 6000; ++t) Turn(g_Host, t);
    Check(Mines().empty() && Find(H(10))->gotos == 0, "a road the team never saw used is never mined");

    // Ownership can change while an idle craft is being watched, without a
    // new native command (for example a controller waiting at a Defend post).
    Build(false);
    g_Host.Init();
    for (int t = 0; t < 1100; ++t) Turn(g_Host, t);
    g_LayerBusy = true;
    for (int t = 1100; t < 2400; ++t) Turn(g_Host, t);
    Check(Mines().empty() && Find(H(10))->gotos == 0,
          "a controller claims the watched craft: no mining over its idle order");

    // Also yield a live batch if another controller claims it, or a live
    // difficulty change removes the mine hardpoint from its allowed weapons.
    for (bool cap : { false, true }) {
        Build(false);
        g_Host.Init();
        turn = 0;
        for (; turn < 6000 && !g_Host.OwnsOrder(H(10), CMD_GO); ++turn) Turn(g_Host, turn);
        const int orders = Find(H(10))->gotos;
        g_LayerBusy = !cap; g_LayerCapped = cap;
        for (int k = 0; k < 2000; ++k) Turn(g_Host, turn++);
        Check(Mines().empty() && Find(H(10))->gotos == orders && !g_Host.OwnsOrder(H(10), CMD_GO),
              cap ? "a live cap removes mines: no further drop or Go To" :
                    "another controller claims an active layer: no further drop or Go To");
    }

    // ---- the lost craft
    Build(false);
    g_Host.Init();
    turn = 0;
    for (; turn < 6000 && !g_Host.OwnsOrder(H(10), CMD_GO); ++turn) Turn(g_Host, turn);
    Find(H(10))->health = 0;
    for (int k = 0; k < 40; ++k) Turn(g_Host, turn++);
    Check(!g_Host.OwnsOrder(H(10), CMD_GO) && Logged("(lost)"), "a destroyed layer frees its slot");

    printf("%d failure(s)\n", g_Failures);
    return g_Failures ? 1 : 0;
}
