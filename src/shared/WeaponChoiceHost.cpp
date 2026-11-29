// Engine side of the weapon choice (T-648, WeaponChoice.h). The ODF facts of
// weapons and craft are read once and kept by name; the decision itself uses
// only the synchronized state of this turn, so it keeps no state to save.
#include "WeaponChoiceHost.h"
#include "WeaponChoice.h"
#include "MapUtils.h"
#include "VrvLog.h"
#include "EngineApi.h"

#include <AiCmds.h>
#include <unordered_map>
#include <string>
#include <vector>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

namespace vrv { namespace weaponchoice {
namespace {

// Hit radius by what the target is.
constexpr float kCRAFT_RADIUS = 3.f, kWALKER_RADIUS = 5.f, kBUILDING_RADIUS = 8.f;
// A lobbed round aims this far above a building's position (AimPoint).
constexpr float kBUILDING_AIM = 2.f;
// The ground under a lobbed round is not checked this near a building: the floor
// reads its collision mesh, which the round is meant to meet.
constexpr float kBUILDING_CLEAR = 30.f;
// Log this many mask changes per session (VRV.log "Weapon choice").
constexpr int kLOG_CHANGES = 60;

struct Body {
    int damageClass = kN;
    float radius = kCRAFT_RADIUS;
    float ammoRegen = 0.f;
    float pitchUp = 0.f;    // radians its nose can rise
    int odfMask = (1 << kSLOTS) - 1;
    int groups[kSLOTS] = {};
};

struct Seen {
    Handle h = 0;
    int team = 0;
    Vector pos = Vector(0.f, 0.f, 0.f);
    bool craft = false;     // a craft, not a person or a building
    float mineSpacing = 0.f;
};

std::unordered_map<std::string, Weapon> s_Weapons;
std::unordered_map<std::string, Body> s_Bodies;
std::unordered_map<std::string, bool> s_Arcing;
std::unordered_map<std::string, float> s_MineSpacing;
int s_Logged = 0, s_LoggedLobs = 0, s_LoggedAims = 0, s_LoggedBlocked = 0;

void Lower(char *text) { for (; *text; ++text) if (*text >= 'A' && *text <= 'Z') *text = (char)(*text - 'A' + 'a'); }

float OdfFloat(const char *odf, const char *block, const char *key, float fallback, const char *classBlock) {
    char value[64] = "";
    if (!odf[0] || !GetODFStringInherited(odf, block, key, value, sizeof(value), classBlock) || !value[0]) return fallback;
    const float v = (float)atof(value);
    return (v == v && v > -1e9f && v < 1e9f) ? v : fallback;
}

// The engine class at the base of an ODF's classLabel chain: "machinegun"
// for vrvcz_gminigun_c -> gminigun_c -> machinegun, the first label that is
// no ODF of its own.
void BaseLabel(const char *odf, const char *block, char *out, size_t size) {
    out[0] = '\0';
    char name[64];
    strcpy_s(name, odf);
    CleanODFName(name);
    for (int depth = 0; depth < 8 && name[0]; ++depth) {
        char file[96];
        sprintf_s(file, "%s.odf", name);
        if (!OpenODF(file)) return;
        char label[64] = "";
        GetODFString(file, block, "classLabel", sizeof(label), label, "");
        CloseODF(file);
        CleanODFName(label);
        if (!label[0]) return;
        strcpy_s(out, size, label);
        if (_stricmp(label, name) == 0 || !DoesODFExist(label)) return;
        strcpy_s(name, label);
    }
}

void ReadDamage(const char *odf, const char *block, float (&out)[kCLASSES]) {
    static const char *keys[kCLASSES] = { "damageValue(N)", "damageValue(L)", "damageValue(H)",
                                          "damageValue(S)", "damageValue(D)", "damageValue(A)" };
    for (int c = 0; c < kCLASSES; ++c) out[c] = More(OdfFloat(odf, block, keys[c], 0.f, block), 0.f);
}

float MineSpacing(const char* config) {
    char name[64];strcpy_s(name,config);CleanODFName(name);Lower(name);
    const auto known=s_MineSpacing.find(name);
    if(known!=s_MineSpacing.end()) return known->second;
    char label[64]="";BaseLabel(name,"GameObjectClass",label,sizeof(label));
    const char* block=Same(label,"proximity")?"ProximityMineClass":
        Same(label,"tripmine")?"TripMineClass":Same(label,"magnet")?"MagnetMineClass":nullptr;
    float spacing=0.f;
    if(block) spacing=Clamp(OdfFloat(name,block,"suppressRadius",
        2.f*OdfFloat(name,block,"triggerRadius",10.f,"GameObjectClass"),"GameObjectClass"),20.f,80.f);
    if(s_MineSpacing.size()<4096) s_MineSpacing.emplace(name,spacing);
    return spacing;
}

const Weapon &WeaponOf(const char *config) {
    char name[64];
    strcpy_s(name, config);
    CleanODFName(name);
    Lower(name);
    const auto known = s_Weapons.find(name);
    if (known != s_Weapons.end()) return known->second;
    Weapon w;
    w.present = name[0] != '\0';
    char weaponClass[64] = "", ordnance[64] = "", ordnanceClass[64] = "";
    if (w.present) {
        BaseLabel(name, "WeaponClass", weaponClass, sizeof(weaponClass));
        GetODFStringInherited(name, "WeaponClass", "ordName", ordnance, sizeof(ordnance), "WeaponClass");
        CleanODFName(ordnance);
        if (ordnance[0]) BaseLabel(ordnance, "OrdnanceClass", ordnanceClass, sizeof(ordnanceClass));
        w.kind = ordnance[0] ? KindOf(weaponClass, ordnanceClass) : kUnrated;
        if(Same(weaponClass,"dispenser")) {
            char object[64]="";
            GetODFStringInherited(name,"DispenserClass","objectClass",object,sizeof(object),"WeaponClass");
            w.mineSpacing=MineSpacing(object);
            if(w.mineSpacing>0) w.ammoCost=More(OdfFloat(object,"GameObjectClass","maxAmmo",0.f,"GameObjectClass"),0.f);
        }
    }
    if (w.kind != kUnrated) {
        static const char *delays[] = { "CannonClass", "LauncherClass", "ChargeGunClass" };
        for (const char *block : delays) {
            const float delay = OdfFloat(name, block, "shotDelay", -1.f, "WeaponClass");
            if (delay > 0.f) { w.shotDelay = delay; w.spread = 2.f * More(OdfFloat(name, block, "shotVariance", 0.f, "WeaponClass"), 0.f); break; }
        }
        w.shotSpeed = OdfFloat(ordnance, "OrdnanceClass", "shotSpeed", 0.f, "OrdnanceClass");
        w.ammoCost = More(OdfFloat(ordnance, "OrdnanceClass", "ammoCost", 0.f, "OrdnanceClass"), 0.f);
        ReadDamage(ordnance, "OrdnanceClass", w.direct);
        // As UnitDefense's reach: aiRange, or the round's flight when longer.
        w.range = OdfFloat(name, "WeaponClass", "aiRange", 0.f, "WeaponClass");
        const float flight = OdfFloat(ordnance, "OrdnanceClass", "lifeSpan", 0.f, "OrdnanceClass") * w.shotSpeed;
        if (flight > w.range && flight < 100000.f) w.range = flight;
        // A miss lands on the ground: its blast is the splash.
        char blast[64] = "";
        GetODFStringInherited(ordnance, "OrdnanceClass", "xplGround", blast, sizeof(blast), "OrdnanceClass");
        CleanODFName(blast);
        if (blast[0]) {
            w.splashRadius = More(OdfFloat(blast, "ExplosionClass", "damageRadius", 0.f, "ExplosionClass"), 0.f);
            if (w.splashRadius > 0.f) ReadDamage(blast, "ExplosionClass", w.splash);
        }
    }
    if (s_Weapons.size() < 4096) return s_Weapons.emplace(name, w).first->second;
    static Weapon spare;
    spare = w;
    return spare;
}

const Body &BodyOf(Handle h) {
    char cfg[64] = "";
    GetObjInfo(h, Get_CFG, cfg);
    CleanODFName(cfg);
    Lower(cfg);
    const auto known = s_Bodies.find(cfg);
    if (known != s_Bodies.end()) return known->second;
    Body b;
    if (cfg[0]) {
        char armour[16] = "", shield[16] = "", mask[16] = "", base[64] = "";
        GetODFStringInherited(cfg, "GameObjectClass", "armorClass", armour, sizeof(armour));
        GetODFStringInherited(cfg, "GameObjectClass", "shieldClass", shield, sizeof(shield));
        b.damageClass = DamageClassOf(armour[0], shield[0]);
        b.ammoRegen = More(OdfFloat(cfg, "GameObjectClass", "addAmmo", 0.f, "GameObjectClass"), 0.f);
        b.pitchUp = More(OdfFloat(cfg, "HoverCraftClass", "pitchPitch", 0.f, "GameObjectClass"), 0.f);
        if (GetODFStringInherited(cfg, "GameObjectClass", "weaponMask", mask, sizeof(mask))) b.odfMask = MaskOf(mask);
        // The AI loadout can replace just one barrel (e.g. Chain Gun plus
        // Minigun). Native matching gun/cannon hardpoints still form a pair.
        char hard[kSLOTS][64]={};int assault[kSLOTS]={};
        for(int slot=0;slot<kSLOTS;++slot) {
            char key[32];sprintf_s(key,"weaponHard%d",slot+1);
            GetODFStringInherited(cfg,"GameObjectClass",key,hard[slot],sizeof(hard[slot]));Lower(hard[slot]);
            size_t n=strlen(hard[slot]);while(n && (hard[slot][n-1]=='_' || (hard[slot][n-1]>='0' && hard[slot][n-1]<='9'))) hard[slot][--n]=0;
            sprintf_s(key,"weaponAssault%d",slot+1);assault[slot]=(int)OdfFloat(cfg,"GameObjectClass",key,0.f,"GameObjectClass");
            if(Same(hard[slot],"hp_gun") || Same(hard[slot],"hp_cannon")) {
                b.groups[slot]=slot+1;
                for(int before=0;before<slot;++before) if(Same(hard[slot],hard[before]) && assault[slot]==assault[before]) {
                    b.groups[slot]=b.groups[before];break;
                }
            }
        }
        BaseLabel(cfg, "GameObjectClass", base, sizeof(base));
        if (IsBuilding(h)) b.radius = kBUILDING_RADIUS;
        else if (Same(base, "walker")) b.radius = kWALKER_RADIUS;
    }
    if (s_Bodies.size() < 2048) return s_Bodies.emplace(cfg, b).first->second;
    static Body spare;
    spare = b;
    return spare;
}

float Ground(const Vector &a, const Vector &b) {
    const float dx = a.x - b.x, dz = a.z - b.z;
    return sqrtf(dx * dx + dz * dz);
}

bool Enemies(int a, int b) { return a != b && !IsTeamAllied(a, b); }

void WeaponConfig(Handle h, int slot, char (&out)[64]) {
    out[0] = '\0';
    switch (slot) {
    case 0: GetObjInfo(h, Get_Weapon0Config, out); break;
    case 1: GetObjInfo(h, Get_Weapon1Config, out); break;
    case 2: GetObjInfo(h, Get_Weapon2Config, out); break;
    case 3: GetObjInfo(h, Get_Weapon3Config, out); break;
    default: GetObjInfo(h, Get_Weapon4Config, out); break;
    }
}

// Every craft and building that is there this turn; false when none.
bool Collect(std::vector<Seen> &seen) {
    static std::vector<Handle> handles;
    size_t count = 0;
    GetAllGameObjectHandles(count, NULL);
    if (count == 0) return false;
    handles.resize(count);
    if (!GetAllGameObjectHandles(count, &handles[0])) return false;
    seen.clear();
    for (size_t i = 0; i < count; ++i) {
        const Handle h = handles[i];
        if (!IsAround(h)) continue;
        const bool craft = IsCraftButNotPerson(h);
        float spacing=0.f;
        if(!craft && !IsCraftOrPerson(h) && !IsBuilding(h)) {
            char config[64]="";GetObjInfo(h,Get_CFG,config);spacing=MineSpacing(config);
            if(spacing<=0) continue;
        }
        if (!spacing && !IsBuilding(h) && !IsAlive2(h)) continue;
        Seen s;
        s.h = h;
        s.team = GetTeamNum(h);
        GetPosition(h, s.pos);
        s.craft = craft;
        s.mineSpacing=spacing;
        seen.push_back(s);
    }
    return !seen.empty();
}

// The craft's weapons and the hardpoints it may fire.
int ReadWeapons(Handle craft, Weapon (&weapon)[kSLOTS]) {
    int installed = 0;
    for (int slot = 0; slot < kSLOTS; ++slot) {
        char config[64];
        WeaponConfig(craft, slot, config);
        if (!config[0]) continue;
        weapon[slot] = WeaponOf(config);
        installed |= 1 << slot;
    }
    return installed;
}

int AllowedWeapons(Handle craft, const Body &body, const Weapon (&weapon)[kSLOTS], CapFn Cap, void *Context) {
    const int allowed = AllowedSlots(weapon, body.odfMask);
    return Cap ? allowed & Cap(Context, craft) : allowed;
}

int Armed(const Seen &me, const Body &body, Weapon (&weapon)[kSLOTS], CapFn Cap, void *Context) {
    const int installed = ReadWeapons(me.h, weapon);
    for (int slot = 0; slot < kSLOTS; ++slot)
        if (installed & (1 << slot)) weapon[slot].group = body.groups[slot];
    return AllowedWeapons(me.h, body, weapon, Cap, Context);
}

// What the craft fights: its target, or what it was ordered to attack while
// that is not in its sights yet (a building far off).
Handle AimOf(Handle h) {
    const Handle target = GetTarget(h);
    if (target) return target;
    return GetCurrentCommand(h) == CMD_ATTACK ? GetCurrentWho(h) : 0;
}

bool EnemyTarget(const Seen &me, Handle target) {
    return target && target != me.h && IsAround(target) && Enemies(me.team, GetTeamNum(target)) && GetCurHealth(target) > 0;
}

// Existing mines are synchronized world objects, so saves/joins need no
// local cooldown. Reserve one placement among nearby allied craft before
// their simultaneous native fire, ranked by synchronized place and sequence.
bool UsefulMineSite(const Seen& me,const std::vector<Seen>& seen) {
    const Vector velocity=GetVelocity(me.h);
    const float speed2=velocity.x*velocity.x+velocity.z*velocity.z;
    // Mines cover a pursuit lane during a moving retreat. Being in an
    // Attack command or holding Fire is never itself a reason to spend one.
    if(speed2<25.f || fabsf(me.pos.y-TerrainFindFloor(me.pos.x,me.pos.z))>6.f) return false;
    if(GetCurrentCommand(me.h)==CMD_LAY_MINES) return true; // an explicit checked mine-belt route
    for(const Seen& enemy:seen) {
        if(!enemy.craft || !Enemies(me.team,enemy.team) || !IsVisibleTo(enemy.h,me.team)) continue;
        const float dx=enemy.pos.x-me.pos.x,dz=enemy.pos.z-me.pos.z,distance2=dx*dx+dz*dz;
        if(distance2<25.f || distance2>14400.f || fabsf(enemy.pos.y-me.pos.y)>15.f) continue;
        const float along=dx*velocity.x+dz*velocity.z;
        if(along<0 && along*along>0.36f*speed2*distance2) return true;
    }
    return false;
}

int SpaceMines(const Seen& me,const std::vector<Seen>& seen,const Weapon (&weapons)[kSLOTS],int mask,CapFn cap,void* context) {
    int chosen=-1;
    for(int slot=0;slot<kSLOTS;++slot) {
        const auto& weapon=weapons[slot];
        if(!(mask&(1<<slot)) || weapon.mineSpacing<=0) continue;
        bool clear=chosen<0 && UsefulMineSite(me,seen);
        const float maximum=static_cast<float>(GetMaxAmmo(me.h));
        if(maximum>0 && GetCurAmmo(me.h)-weapon.ammoCost<kRESERVE*maximum) clear=false;
        if(!clear) {mask&=~(1<<slot);continue;}
        for(const Seen& other:seen) {
            if(other.h==me.h || fabsf(other.pos.y-me.pos.y)>12.f) continue;
            if(other.mineSpacing>0 && Ground(other.pos,me.pos)<More(weapon.mineSpacing,other.mineSpacing)) {clear=false;break;}
            if(!other.craft || other.team==0 || Enemies(me.team,other.team) || IsPlayer(other.h) ||
                Ground(other.pos,me.pos)>=weapon.mineSpacing || !UsefulMineSite(other,seen)) continue;
            const bool before=other.pos.x<me.pos.x || (other.pos.x==me.pos.x &&
                (other.pos.z<me.pos.z || (other.pos.z==me.pos.z &&
                (other.pos.y<me.pos.y || (other.pos.y==me.pos.y &&
                (static_cast<unsigned>(other.h)&0xfffff)<(static_cast<unsigned>(me.h)&0xfffff))))));
            if(!before) continue;
            Weapon theirs[kSLOTS];const int allowed=Armed(other,BodyOf(other.h),theirs,cap,context);
            for(int n=0;n<kSLOTS;++n) if((allowed&(1<<n)) && theirs[n].mineSpacing>0 &&
                (GetMaxAmmo(other.h)<=0 || GetCurAmmo(other.h)-theirs[n].ammoCost>=kRESERVE*GetMaxAmmo(other.h))) clear=false;
        }
        if(clear) chosen=slot;else mask&=~(1<<slot);
    }
    return mask;
}

// Is this ordnance a round that falls? Bullets of every kind come by here, the
// guns' many times a turn: the answer is kept by name.
bool ArcingRound(const char *odf) {
    char name[64];
    strcpy_s(name, odf);
    CleanODFName(name);
    Lower(name);
    const auto known = s_Arcing.find(name);
    if (known != s_Arcing.end()) return known->second;
    char label[64] = "";
    BaseLabel(name, "OrdnanceClass", label, sizeof(label));
    const bool arcing = Same(label, "grenade");
    if (s_Arcing.size() < 4096) s_Arcing.emplace(name, arcing);
    return arcing;
}

// A Scion extractor is its own engine class (CLASS_EXTRACTOR): IsBuilding()
// does not see it, so without this a lob aimed at its base lands in the ground
// beside it (SRC-855).
bool StaticAimTarget(Handle target) {
    if (IsBuilding(target)) return true;
    char cls[64] = "";
    return GetObjInfo(target, Get_GOClass, cls) && _stricmp(cls, "CLASS_EXTRACTOR") == 0;
}

// Where a round has to come down: the middle of a craft, just above a building's
// position, so that it meets the building on the way down whatever its shape. Not by
// the floor: TerrainFindFloor and TerrainGetHeightAndNormal read its collision mesh,
// 9 m up on a Scion extractor, and rounds aimed there flew 36 m past it from 80 m
// and did 3 (lab).
Vector AimPoint(Handle target, const Vector &where) {
    return StaticAimTarget(target) ? Vector(where.x, where.y + kBUILDING_AIM, where.z) : where;
}
Point MotionOf(Handle target) {
    if (StaticAimTarget(target)) return Point();
    const Vector v = GetVelocity(target);
    return Point(v.x, v.y, v.z);
}

// What the craft knows of its target and of itself this turn.
void Facts(const Seen &me, const Body &body, Handle target, const Vector &where, float blast, const std::vector<Seen> &seen, Target &t, Shooter &s) {
    const Body &aim = BodyOf(target);
    t.distance = Ground(me.pos, where);
    t.radius = aim.radius;
    t.health = (float)GetCurHealth(target);
    t.damageClass = aim.damageClass;
    if (IsBuilding(target)) t.still = true;
    else {
        const Vector v = GetVelocity(target);
        t.speed = sqrtf(v.x * v.x + v.z * v.z);
        const float dx = where.x - me.pos.x, dz = where.z - me.pos.z, d = More(t.distance, 0.01f);
        // Across the line of fire: the velocity's part normal to it.
        t.lateral = fabsf((v.x * dz - v.z * dx) / d);
        t.still = t.speed < 0.5f;
    }
    s.ammo = (float)GetCurAmmo(me.h);
    s.maxAmmo = (float)GetMaxAmmo(me.h);
    s.ammoRegen = body.ammoRegen;
    for (const Seen &other : seen) {
        if (other.h == me.h || other.h == target || !Enemies(me.team, other.team) || other.team == 0) continue;
        if (other.craft && Ground(other.pos, me.pos) <= kTHREAT_RANGE) ++s.threats;
        if (blast > 0.f && Ground(other.pos, where) <= blast) ++t.clustered;
    }
}

#ifdef VRV_TEST_HOOKS
// The weapon lab (VrvTestHooks.h) forces the masks and leaves the mortars out.
bool LabHolds() {
    char off[8] = "";
    size_t length = 0;
    return getenv_s(&length, off, sizeof(off), "VRV_WEAPON_CHOICE_OFF") == 0 && off[0];
}
// The lab's rows measure the rounds as the craft throws them.
bool LabLeavesRounds() {
    char off[8] = "";
    size_t length = 0;
    return getenv_s(&length, off, sizeof(off), "VRV_LOB_AIM_OFF") == 0 && off[0];
}
// The lab's row can hold the control itself, in hundredths, to measure it.
bool LabControl(float &control) {
    char value[16] = "";
    size_t length = 0;
    if (getenv_s(&length, value, sizeof(value), "VRV_LOB_CONTROL") != 0 || !value[0]) return false;
    control = (float)atof(value) / 100.f;
    return true;
}
#endif

} // namespace

void Update(CapFn Cap, void *Context) {
#ifdef VRV_TEST_HOOKS
    if (LabHolds()) return;
#endif
    static std::vector<Seen> seen;
    if (!Collect(seen)) return;
    for (const Seen &me : seen) {
        if (!me.craft || me.team == 0 || IsPlayer(me.h)) continue;
        const Body &body = BodyOf(me.h);
        Weapon weapon[kSLOTS];
        const int allowed = Armed(me, body, weapon, Cap, Context);
        if (allowed == 0) continue;
        int mask = WithoutMortars(weapon, allowed);
        const Handle target = AimOf(me.h);
        if (EnemyTarget(me, target)) {
            Vector where(0.f, 0.f, 0.f);
            GetPosition(target, where);
            float blast = 0.f;
            for (int slot = 0; slot < kSLOTS; ++slot)
                if ((allowed & (1 << slot)) && weapon[slot].kind != kUnrated) blast = More(blast, weapon[slot].splashRadius);
            Target t;
            Shooter s;
            Facts(me, body, target, where, blast, seen, t, s);
            mask = Choose(weapon, allowed, t, s);
            if (mask != (int)GetWeaponMask(me.h) && s_Logged < kLOG_CHANGES) {
                ++s_Logged;
                char mine[64] = "", theirs[64] = "";
                GetObjInfo(me.h, Get_CFG, mine);
                GetObjInfo(target, Get_CFG, theirs);
                VrvLog("Weapon choice: %s %d (team %d, ammo %.0f/%.0f, %d near) on %s %d at %.0f m, %.0f m/s (%.0f across)%s: mask %d -> %d",
                    mine, me.h, me.team, s.ammo, s.maxAmmo, s.threats, theirs, target, t.distance, t.speed, t.lateral,
                    t.still ? " still" : "", (int)GetWeaponMask(me.h), mask);
            }
        }
        mask=SpaceMines(me,seen,weapon,mask,Cap,Context);
        if (mask != (int)GetWeaponMask(me.h)) SetWeaponMask(me.h, mask);
    }
}

// Mine control runs every simulation turn, independent of the slower weapon
// scoring pass. A newly placed mine closes that area before the next shot.
void GateMines(CapFn Cap,void* Context) {
    static std::vector<Seen> seen;
    if(!Collect(seen)) return;
    for(const Seen& me:seen) {
        if(!me.craft || me.team==0 || IsPlayer(me.h)) continue;
        Weapon weapons[kSLOTS];
        ReadWeapons(me.h,weapons);
        int mineMask=0;
        for(int slot=0;slot<kSLOTS;++slot) if(weapons[slot].mineSpacing>0) mineMask|=1<<slot;
        if(!mineMask) continue;
        const int allowed=AllowedWeapons(me.h,BodyOf(me.h),weapons,Cap,Context);
        const int current=static_cast<int>(GetWeaponMask(me.h));
        const int policy=SpaceMines(me,seen,weapons,allowed&mineMask,Cap,Context);
        const int mask=(current&~mineMask)|(policy&mineMask);
        if(mask!=current) SetWeaponMask(me.h,mask);
    }
}

void Lob(int Turn, int TPS, CapFn Cap, void *Context) {
    Vrv185SetBulletAimCallback(&AimRound);
    if (TPS <= 0) return;
    // The far cycle's start holds the near one's too.
    const int near = Turn % (kLOB_CYCLE * TPS), far = Turn % (kLOB_CYCLE_FAR * TPS);
    if (far >= kLOB_TURNS) return;
#ifdef VRV_TEST_HOOKS
    if (LabHolds()) return;
#endif
    static std::vector<Seen> seen;
    if (!Collect(seen)) return;
    for (const Seen &me : seen) {
        if (!me.craft || me.team == 0 || IsPlayer(me.h)) continue;
        const Body &body = BodyOf(me.h);
        if (body.pitchUp <= 0.f) continue;
        Weapon weapon[kSLOTS];
        const int allowed = Armed(me, body, weapon, Cap, Context);
        int slot = -1;
        for (int i = 0; i < kSLOTS && slot < 0; ++i)
            if ((allowed & (1 << i)) && weapon[i].kind == kArcing) slot = i;
        if (slot < 0) continue;
        const Handle target = AimOf(me.h);
        if (!EnemyTarget(me, target)) continue;
        const Vector moving = GetVelocity(me.h);
        if (moving.x * moving.x + moving.z * moving.z > kLOB_SHOOTER_SPEED * kLOB_SHOOTER_SPEED) continue;
        Vector where(0.f, 0.f, 0.f);
        GetPosition(target, where);
        Target t;
        Shooter s;
        Facts(me, body, target, where, 0.f, seen, t, s);
        const Vector aimAt = AimPoint(target, where);
        const float rise = aimAt.y - me.pos.y - kLOB_MUZZLE;
        float angle = 0.f;
        const float gravity = Vrv185GetGravity();
        if (!WantLob(weapon[slot], t, s, rise, angle, gravity)) continue;
        // Another weapon that reaches the target: the slower cycle.
        bool reached = false;
        for (int i = 0; i < kSLOTS; ++i)
            if ((allowed & (1 << i)) && weapon[i].kind != kArcing && weapon[i].kind != kUnrated && InRange(weapon[i], t.distance)) reached = true;
        const int phase = reached ? near : far;
        if (phase >= kLOB_TURNS) continue;
        const Vector front = GetFront(me.h);
        const float flat = sqrtf(front.x * front.x + front.z * front.z);
        const float dx = where.x - me.pos.x, dz = where.z - me.pos.z;
        if (flat <= 0.f || (front.x * dx + front.z * dz) / (flat * More(t.distance, 0.01f)) < kLOB_COS_YAW) continue;
        bool friendNear = false;
        for (const Seen &other : seen)
            if (other.craft && other.h != me.h && other.team != 0 && !Enemies(me.team, other.team) && Ground(other.pos, where) <= kLOB_FRIEND_RANGE) { friendNear = true; break; }
        if (friendNear) continue;
        // Not into a dune on the way: the round would land there (T-668).
        const Point from(me.pos.x, me.pos.y + kLOB_MUZZLE, me.pos.z);
        Point path;
        if (!LobShot(from, Point(aimAt.x, aimAt.y, aimAt.z), MotionOf(target), weapon[slot].shotSpeed, path, gravity) ||
            !LobPathClear(from, path, t.distance - (IsBuilding(target) ? kBUILDING_CLEAR : t.radius), [](float x, float z) { return TerrainFindFloor(x, z); }, gravity)) {
            if (phase == 1 && s_LoggedBlocked < kLOG_CHANGES) {
                ++s_LoggedBlocked;
                char mine[64] = "", theirs[64] = "";
                GetObjInfo(me.h, Get_CFG, mine);
                GetObjInfo(target, Get_CFG, theirs);
                VrvLog("Weapon lob: %s %d on %s %d at %.0f m: ground in the way", mine, me.h, theirs, target, t.distance);
            }
            continue;
        }
        const float nose = asinf(Clamp(front.y, -1.f, 1.f));
        float control = LobControl(angle, nose);
#ifdef VRV_TEST_HOOKS
        LabControl(control);
#endif
        Vrv185SetPitch(me.h, control);
        if (phase == 0) continue;
        const long keep = GetWeaponMask(me.h);
        SetWeaponMask(me.h, 1L << slot);
        FireAt(me.h, target, false);
        SetWeaponMask(me.h, keep);
        if (s_LoggedLobs < kLOG_CHANGES) {
            ++s_LoggedLobs;
            char mine[64] = "", theirs[64] = "";
            GetObjInfo(me.h, Get_CFG, mine);
            GetObjInfo(target, Get_CFG, theirs);
            VrvLog("Weapon lob: %s %d on %s %d at %.0f m, %.1f m higher: angle %.1f, control %.2f, nose %.1f deg, ammo %.0f",
                mine, me.h, theirs, target, t.distance, rise, angle * 57.2958f, control, nose * 57.2958f, s.ammo);
        }
    }
}

bool AimRound(Handle Shooter, const Vector &From, const Vector &Velocity, const char *Odf, Vector &Aimed) {
    if (!Shooter || !Odf || !Odf[0] || !ArcingRound(Odf)) return false;
#ifdef VRV_TEST_HOOKS
    if (LabLeavesRounds()) return false;
#endif
    if (!IsAround(Shooter) || !IsCraftButNotPerson(Shooter) || IsPlayer(Shooter)) return false;
    // A deployed artillery piece aims with its own turret: its shells stay the engine's.
    if (IsDeployed(Shooter)) return false;
    Seen me;
    me.h = Shooter;
    me.team = GetTeamNum(Shooter);
    if (me.team == 0 || BodyOf(Shooter).pitchUp <= 0.f) return false;
    const Handle target = AimOf(Shooter);
    if (!EnemyTarget(me, target)) return false;
    Vector where(0.f, 0.f, 0.f);
    GetPosition(target, where);
    const Vector aimAt = AimPoint(target, where);
    const Point launched(Velocity.x, Velocity.y, Velocity.z);
    const float speed = sqrtf(launched.x * launched.x + launched.y * launched.y + launched.z * launched.z);
    Point wanted;
    if (!LobShot(Point(From.x, From.y, From.z), Point(aimAt.x, aimAt.y, aimAt.z), MotionOf(target), speed, wanted, Vrv185GetGravity())) return false;
    if (!LobTurnAllowed(launched, wanted)) return false;
    Aimed = Vector(wanted.x, wanted.y, wanted.z);
    if (s_LoggedAims < kLOG_CHANGES) {
        ++s_LoggedAims;
        char mine[64] = "", theirs[64] = "";
        GetObjInfo(Shooter, Get_CFG, mine);
        GetObjInfo(target, Get_CFG, theirs);
        const float dot = launched.x * wanted.x + launched.y * wanted.y + launched.z * wanted.z;
        VrvLog("Weapon aim: %s %d on %s %d, world %d: %.0f m, up %.1f -> %.1f deg, turned %.1f deg", mine, Shooter, theirs, target, GetCurWorld(),
            Ground(From, where), asinf(Clamp(launched.y / More(speed, 0.01f), -1.f, 1.f)) * 57.2958f, asinf(Clamp(wanted.y / More(speed, 0.01f), -1.f, 1.f)) * 57.2958f,
            acosf(Clamp(dot / More(speed * speed, 0.01f), -1.f, 1.f)) * 57.2958f);
    }
    return true;
}

// T-335 (IdleMinesHost): the first hardpoint in `allowed` that lays combat
// mines. The ODF weaponMask is not asked: stock craft keep their mines out
// of it (fvtank, fvsent and ivmisl all say 00001 or 00011), the idle
// planner fires the slot itself.
bool MineSlot(Handle h, int allowed, int &slot, float &spacing, float &cost) {
    for (int s = 0; s < kSLOTS; ++s) {
        if (!(allowed & (1 << s))) continue;
        char config[64];
        WeaponConfig(h, s, config);
        if (!config[0]) continue;
        const Weapon &w = WeaponOf(config);
        if (w.mineSpacing <= 0.f) continue;
        slot = s;
        spacing = w.mineSpacing;
        cost = w.ammoCost;
        return true;
    }
    return false;
}

// The mine an object is (proximity, tripwire, magnet): its spacing, else 0.
float MineSpacingOf(Handle h) {
    char config[64] = "";
    GetObjInfo(h, Get_CFG, config);
    return config[0] ? MineSpacing(config) : 0.f;
}

} } // namespace vrv::weaponchoice
