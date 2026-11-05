// T-648: WeaponChoiceHost.cpp against a fake engine: stock ODFs (ivtank,
// fvscout, a recycler), craft with targets, a player, a capped computer
// craft and an ally. Test-WeaponChoice.ps1 builds weapon_host_impl.inc from
// WeaponChoiceHost.h/.cpp without their includes, and maputils_odf.inc from
// MapUtils.h's CleanODFName and GetODFStringInherited.
#include <algorithm>
#include <map>
#include <math.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <string>
#include <vector>

typedef int Handle;
typedef int TeamNum;
struct Vector {
    float x, y, z;
    Vector() : x(0), y(0), z(0) {}
    Vector(float a, float b, float c) : x(a), y(b), z(c) {}
};
enum ObjectInfoType { Get_CFG, Get_Weapon0Config, Get_Weapon1Config, Get_Weapon2Config, Get_Weapon3Config, Get_Weapon4Config };

// ---- fake ODFs: file -> section -> key -> value
typedef std::map<std::string, std::string> Keys;
static std::map<std::string, std::map<std::string, Keys>> g_Odf;
static int g_OpenOdfs = 0;
static std::string Low(const char *s) { std::string t(s ? s : ""); for (char &c : t) if (c >= 'A' && c <= 'Z') c = (char)(c - 'A' + 'a'); return t; }
static void Odf(const char *name, const char *section, const char *key, const char *value) { g_Odf[Low(name)][Low(section)][Low(key)] = value; }
static std::string Stem(const char *file) { std::string t = Low(file); if (t.size() > 4 && t.compare(t.size() - 4, 4, ".odf") == 0) t.resize(t.size() - 4); return t; }
bool DoesODFExist(const char *odf) { return g_Odf.count(Stem(odf)) != 0; }
bool OpenODF(const char *name) { if (!DoesODFExist(name)) return false; ++g_OpenOdfs; return true; }
bool CloseODF(const char *) { --g_OpenOdfs; return true; }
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
struct Fake {
    Handle h = 0;
    int team = 0;
    std::string cfg;
    std::string weapon[5];
    Vector pos, velocity;
    bool craft = true, building = false, player = false;
    Handle target = 0;
    long health = 1000, ammo = 2200, maxAmmo = 2200, mask = 15;
    Vector front = Vector(1, 0, 0);
    float pitch = 0.f;
    bool pitched = false;
    long firedMask = -1;
    Handle firedAt = 0;
    Handle ordered = 0;  // the Attack order's target
};
static std::vector<Fake> g_World;
static int g_SetMasks = 0;
static std::vector<std::string> g_Log;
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
Handle GetTarget(Handle h) { const Fake *f = Find(h); return f ? f->target : 0; }
enum AiCommand { CMD_NONE, CMD_ATTACK };
AiCommand GetCurrentCommand(Handle h) { const Fake *f = Find(h); return f && f->ordered ? CMD_ATTACK : CMD_NONE; }
Handle GetCurrentWho(Handle h) { const Fake *f = Find(h); return f ? f->ordered : 0; }
long GetCurHealth(Handle h) { const Fake *f = Find(h); return f ? f->health : 0; }
long GetCurAmmo(Handle h) { const Fake *f = Find(h); return f ? f->ammo : 0; }
long GetMaxAmmo(Handle h) { const Fake *f = Find(h); return f ? f->maxAmmo : 0; }
long GetWeaponMask(Handle h) { const Fake *f = Find(h); return f ? f->mask : 0; }
void SetWeaponMask(Handle h, long mask) { if (Fake *f = Find(h)) { f->mask = mask; ++g_SetMasks; } }
Vector GetFront(Handle h) { const Fake *f = Find(h); return f ? f->front : Vector(); }
void Vrv185SetPitch(Handle h, float pitch) { if (Fake *f = Find(h)) { f->pitch = pitch; f->pitched = true; } }
void FireAt(Handle h, Handle him, bool) { if (Fake *f = Find(h)) { f->firedMask = f->mask; f->firedAt = him; } }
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
void VrvLog(const char *format, ...) {
    char line[512];
    va_list args;
    va_start(args, format);
    vsprintf_s(line, format, args);
    va_end(args);
    g_Log.push_back(line);
    printf("  VRV.log: %s\n", line);
}

#include "WeaponChoice.h"
#include "weapon_host_impl.inc"

using namespace vrv::weaponchoice;

static int g_Failures = 0;
static void Check(bool ok, const char *what) {
    printf("%s: %s\n", ok ? "PASS" : "FAIL", what);
    if (!ok) ++g_Failures;
}

static void Damage(const char *odf, const char *section, const char *n, const char *l, const char *h, const char *s, const char *d, const char *a) {
    Odf(odf, section, "damageValue(N)", n); Odf(odf, section, "damageValue(L)", l); Odf(odf, section, "damageValue(H)", h);
    Odf(odf, section, "damageValue(S)", s); Odf(odf, section, "damageValue(D)", d); Odf(odf, section, "damageValue(A)", a);
}

// Stock bz2r_res values (baked/ISDF, weapons/isdf/mortars).
static void StockOdfs() {
    Odf("ivtank", "GameObjectClass", "classLabel", "wingman");
    Odf("ivtank", "GameObjectClass", "armorClass", "L");
    Odf("ivtank", "GameObjectClass", "weaponMask", "11111");
    Odf("ivtank", "GameObjectClass", "addAmmo", "5");
    Odf("ivtank", "HoverCraftClass", "pitchPitch", "0.25");
    Odf("fvscout", "GameObjectClass", "classLabel", "wingman");
    Odf("fvscout", "GameObjectClass", "armorClass", "N");
    Odf("fvscout", "GameObjectClass", "weaponMask", "00001");
    Odf("ibrecy", "GameObjectClass", "classLabel", "recycler");
    Odf("ibrecy", "GameObjectClass", "armorClass", "H");

    Odf("gatstab_c", "WeaponClass", "classLabel", "cannon");
    Odf("gatstab_c", "WeaponClass", "ordName", "atstab_c");
    Odf("gatstab_c", "WeaponClass", "aiRange", "100");
    Odf("gatstab_c", "CannonClass", "shotDelay", "0.5");
    // A mod's copy that only names its parent (ODF inheritance).
    Odf("vrvcz_gatstab_c", "WeaponClass", "classLabel", "gatstab_c");
    Odf("atstab_c", "OrdnanceClass", "classLabel", "bullet");
    Odf("atstab_c", "OrdnanceClass", "xplGround", "xstabgnd_c");
    Odf("atstab_c", "OrdnanceClass", "ammoCost", "11");
    Odf("atstab_c", "OrdnanceClass", "lifeSpan", "1.0");
    Odf("atstab_c", "OrdnanceClass", "shotSpeed", "100.0");
    Damage("atstab_c", "OrdnanceClass", "130", "120", "100", "120", "100", "130");
    Odf("xstabgnd_c", "ExplosionClass", "classLabel", "explosion");
    Odf("xstabgnd_c", "ExplosionClass", "damageRadius", "0.0");

    Odf("gminigun_c", "WeaponClass", "classLabel", "machinegun");
    Odf("gminigun_c", "WeaponClass", "ordName", "minigun_c");
    Odf("gminigun_c", "WeaponClass", "aiRange", "105");
    Odf("gminigun_c", "CannonClass", "shotDelay", "0.1");
    Odf("gminigun_c", "CannonClass", "shotVariance", "0.01");
    Odf("minigun_c", "OrdnanceClass", "classLabel", "bullet");
    Odf("minigun_c", "OrdnanceClass", "xplGround", "xbulgnd");
    Odf("minigun_c", "OrdnanceClass", "ammoCost", "1.25");
    Odf("minigun_c", "OrdnanceClass", "lifeSpan", ".35");
    Odf("minigun_c", "OrdnanceClass", "shotSpeed", "300.0");
    Damage("minigun_c", "OrdnanceClass", "11", "8", "5", "8", "5", "10");
    Odf("xbulgnd", "ExplosionClass", "classLabel", "explosion");
    Odf("xbulgnd", "ExplosionClass", "damageRadius", "0.0");

    Odf("gmortar", "WeaponClass", "classLabel", "mortar");
    Odf("gmortar", "WeaponClass", "ordName", "mortar_c");
    Odf("gmortar", "WeaponClass", "aiRange", "200.0");
    Odf("gmortar", "CannonClass", "shotDelay", "2.0");
    Odf("mortar_c", "OrdnanceClass", "classLabel", "grenade");
    Odf("mortar_c", "OrdnanceClass", "xplGround", "xmortgnd");
    Odf("mortar_c", "OrdnanceClass", "ammoCost", "50");
    Odf("mortar_c", "OrdnanceClass", "lifeSpan", "1e30");
    Odf("mortar_c", "OrdnanceClass", "shotSpeed", "50.0");
    Damage("mortar_c", "OrdnanceClass", "400", "350", "300", "350", "300", "400");
    Odf("xmortgnd", "ExplosionClass", "classLabel", "explosion");
    Odf("xmortgnd", "ExplosionClass", "damageRadius", "50.0");
    Damage("xmortgnd", "ExplosionClass", "100", "50", "5", "50", "100", "5");

    Odf("gsplasma_c", "WeaponClass", "classLabel", "cannon");
    Odf("gflare_s", "WeaponClass", "classLabel", "dispenser");
}

static Fake Tank(Handle h, int team, float x, float z, Handle target, long mask) {
    Fake f;
    f.h = h; f.team = team; f.cfg = "ivtank"; f.pos = Vector(x, 0, z); f.target = target; f.mask = mask;
    f.weapon[0] = "vrvcz_gatstab_c"; f.weapon[1] = "gminigun_c"; f.weapon[2] = "gminigun_c"; f.weapon[3] = "gmortar";
    f.health = 3500;
    return f;
}

static int Cap(void *, Handle h) { return h == 7 ? 7 : 31; } // 7: an Easy ivtank (cannon and guns)

static long Mask(Handle h) { return Find(h)->mask; }

int main() {
    StockOdfs();
    // 1 computer tank on a fast scout 100 m off; 3 the player's tank; 4 on a
    // recycler 90 m off; 6 with no target; 7 Easy on the recycler; 8 aims at
    // an ally of its team.
    g_World.push_back(Tank(1, 2, 0, 0, 2, 15));
    Fake scout; scout.h = 2; scout.team = 1; scout.cfg = "fvscout:1"; scout.pos = Vector(100, 0, 0); scout.velocity = Vector(0, 0, 30);
    scout.weapon[0] = "gsplasma_c"; scout.weapon[1] = "gflare_s"; scout.health = 1200; scout.mask = 1; scout.target = 1;
    g_World.push_back(scout);
    Fake player = Tank(3, 1, 300, 0, 1, 15); player.player = true;
    g_World.push_back(player);
    g_World.push_back(Tank(4, 2, 500, 0, 5, 15));
    Fake recycler; recycler.h = 5; recycler.team = 1; recycler.cfg = "ibrecy.odf"; recycler.pos = Vector(590, 0, 0);
    recycler.craft = false; recycler.building = true; recycler.health = 8000; recycler.mask = 0;
    g_World.push_back(recycler);
    g_World.push_back(Tank(6, 2, 0, 2000, 0, 1));
    g_World.push_back(Tank(7, 2, 500, 40, 5, 15));
    g_World.push_back(Tank(8, 2, 3000, 0, 9, 2));
    g_World.push_back(Tank(9, 3, 3050, 0, 0, 15));

    Update(&Cap, nullptr);
    printf("  masks: 1 %ld, 2 %ld, 3 %ld, 4 %ld, 6 %ld, 7 %ld, 8 %ld\n", Mask(1), Mask(2), Mask(3), Mask(4), Mask(6), Mask(7), Mask(8));
    Check(Mask(1) == 0x07, "computer ivtank on a fast fvscout at 100 m: miniguns and cannon, no mortar (mask 7)");
    Check(Mask(3) == 15, "the player's own craft is left alone");
    Check(Mask(4) == 0x01, "computer ivtank on a heavy recycler at 90 m: the cannon, not the weak guns (mask 1)");
    Check(Mask(6) == 0x07, "no target: the ODF mask of the armed hardpoints, no mortar");
    Check(Mask(7) == 0x01, "an Easy tank keeps to its cap (7): the cannon alone on the recycler");
    Check(Mask(8) == 0x07, "an allied target is no target");
    Check(Mask(2) == 1, "the scout keeps its ODF mask 00001: the flare stays off");
    Check(g_OpenOdfs == 0, "every ODF opened is closed");

    const Weapon &stab = WeaponOf("vrvcz_gatstab_c");
    Check(stab.kind == kDirect && stab.range == 100.f && stab.shotSpeed == 100.f && stab.shotDelay == 0.5f &&
        stab.ammoCost == 11.f && stab.direct[kL] == 120.f && stab.splashRadius == 0.f && stab.spread == 0.f,
        "an inherited weapon ODF reads its parent's cannon and ordnance");
    const Weapon &mortar = WeaponOf("gmortar");
    Check(mortar.kind == kArcing && mortar.range == 200.f && mortar.splashRadius == 50.f && mortar.splash[kN] == 100.f &&
        mortar.direct[kH] == 300.f && mortar.shotDelay == 2.f, "the mortar: arcing, aiRange (lifeSpan 1e30 ignored), its ground blast");
    const Weapon &gun = WeaponOf("gminigun_c");
    Check(gun.kind == kDirect && fabsf(gun.range - 105.f) < 0.01f && gun.shotDelay == 0.1f && fabsf(gun.spread - 0.02f) < 0.0001f,
        "the minigun: 105 m, 10 shots a second, its scatter");
    Check(BodyOf(1).pitchUp == 0.25f, "the tank's nose rises 0.25 rad");
    Check(BodyOf(5).pitchUp == 0.f, "a building's does not");
    Check(WeaponOf("gflare_s").kind == kUnrated, "a dispenser is not rated");
    Check(BodyOf(5).damageClass == kH && BodyOf(5).radius == 8.f, "the recycler: heavy armour, a building's size");
    Check(BodyOf(2).damageClass == kN && BodyOf(2).odfMask == 0x01, "the scout: no armour, weaponMask 00001");

    bool logged = false;
    for (const std::string &line : g_Log) if (line.find("Weapon choice: ivtank 1 (team 2") != std::string::npos && line.find("mask 15 -> 7") != std::string::npos) logged = true;
    Check(logged, "VRV.log names the change");

    // Stateless: the same world again changes nothing, in any handle order.
    const int sets = g_SetMasks;
    std::reverse(g_World.begin(), g_World.end());
    Update(&Cap, nullptr);
    Check(g_SetMasks == sets, "the same world again: no mask changes, in reverse handle order");

    // The scout stops: the hard hitters.
    Find(2)->velocity = Vector(0, 0, 0);
    Update(&Cap, nullptr);
    Check(Mask(1) == 0x07, "the scout stands: no armour, cannon and guns (mask 7)");

    // Low ammo on the recycler: one ammo weapon.
    Find(4)->ammo = 600;
    Update(&Cap, nullptr);
    const long lean = Mask(4);
    Check(lean == 0x01 || lean == 0x02 || lean == 0x04, "600/2200 ammo: one ammo weapon, not two");

    // Ordered to attack a building it has not in its sights: the choice still sees it.
    Fake tower = Tank(30, 2, 500, 0, 0, 7);
    tower.ordered = 5;
    g_World.push_back(tower);
    Update(&Cap, nullptr);
    Check(Mask(30) == 0x01, "an Attack order on a building with no target yet: the choice for that building");
    g_World.pop_back();

    // The lob. Tank 1's scout stands 100 m off, on its nose; 4 is low on ammo, 7 is capped.
    Find(1)->front = Vector(1, 0, 0);
    const int cycle = kLOB_CYCLE * 20;
    Lob(cycle + 3, 20, &Cap, nullptr);
    Check(!Find(1)->pitched, "out of the lob's turns: no control touched");
    Lob(cycle, 20, &Cap, nullptr);
    Check(Find(1)->pitched && Find(1)->pitch > 0.3f && Find(1)->pitch < 0.5f, "the lob's first turn: the aim goes up for 100 m");
    Check(Find(1)->firedAt == 0, "no round yet");
    Check(!Find(3)->pitched, "the player's tank is left alone");
    Check(!Find(4)->pitched, "600/2200 ammo: no lob");
    Check(!Find(7)->pitched, "the cap keeps an Easy tank's mortar off");
    const long before = Find(1)->mask;
    Lob(cycle + 1, 20, &Cap, nullptr);
    Check(Find(1)->firedAt == 2 && Find(1)->firedMask == 0x08, "the next turn: the mortar alone fires at the target");
    Check(Find(1)->mask == before, "and the craft's mask is back");
    // Within the cannon's reach only every kLOB_CYCLE; past it every kLOB_CYCLE_FAR.
    Find(1)->pitched = false;
    Lob(cycle + kLOB_CYCLE_FAR * 20, 20, &Cap, nullptr);
    Check(!Find(1)->pitched, "the cannon reaches 100 m: no lob at the far cycle");
    Find(2)->pos = Vector(180, 0, 0);
    Lob(cycle + kLOB_CYCLE_FAR * 20, 20, &Cap, nullptr);
    Check(Find(1)->pitched, "180 m, only the mortar reaches: the far cycle");
    Find(2)->pos = Vector(100, 0, 0);
    // The nose off the target: no lob.
    Find(1)->front = Vector(0, 0, 1);
    Find(1)->pitched = false;
    Lob(cycle, 20, &Cap, nullptr);
    Check(!Find(1)->pitched, "the nose away from the target: no lob");
    Find(1)->front = Vector(1, 0, 0);
    // One of its own near where it would land: no lob. An ally 20 m off the scout.
    Fake mate = Tank(20, 3, 100, 20, 0, 7);
    g_World.push_back(mate);
    Lob(cycle, 20, &Cap, nullptr);
    Check(!Find(1)->pitched, "an ally 20 m from the target: no lob");
    g_World.pop_back();
    // The scout moves again: no lob.
    Find(2)->velocity = Vector(0, 0, 10);
    Lob(cycle, 20, &Cap, nullptr);
    Check(!Find(1)->pitched, "a target on the move: no lob");

    printf("%d failure(s)\n", g_Failures);
    return g_Failures ? 1 : 0;
}
