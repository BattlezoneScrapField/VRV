#pragma once
// Which weapons a computer-driven craft fires at its target (T-648). The owner,
// 04.11.2026: every unit, allied and enemy, picks per situation the weapons
// that deliver the most damage. A fast, agile target far away gets the guns,
// whose fast rounds still hit it, not a slow cannon. Damage counts against the
// target's armour or shield class, a weak target is finished with what it
// takes, a pack of enemies draws the blast weapons, and the ammo lasts instead
// of going in a few shots. Hardpoints that rate alike fire together (linked).
// The AI throws a mortar flat, some 40 m ahead whatever the target: the DLL
// lobs it itself at a target that as good as stands, by the ballistic angle, and
// points each round as it leaves so that it comes down on the target (T-668).
//
// Pure scoring, shared by WeaponChoiceHost.cpp and the tests. Every fact comes
// from the ODFs and the synchronized craft state of this turn, and nothing is
// kept between decisions, so a loaded game or a joining player decides the
// same and the lockstep worlds stay equal.
//
// The AI fires the hardpoints in the craft's weapon mask (SetWeaponMask; ODF
// weaponMask, "54321" right to left) only with [CraftClass] UseSelectWeapon =
// false, which VRV's AI profile sets (tools/New-AiOverrides.ps1). With the
// default (true) the engine's own SelectWeapon resets the mask every turn: an
// ivtank then fires its cannon alone, whatever the DLL set (measured in 2.0.185).
// A kind the game made before VRV's files were mounted keeps that default: the
// objects of a save or of the .bzn, and their ODF ancestors (the blank map's
// "player" derives from ivtank). The mask holds for a turn there, the lob works.

#include <math.h>

namespace vrv { namespace weaponchoice {

constexpr int kSLOTS = 5;
// damageValue(N), (L), (H): no shield, armour None/Light/Heavy;
// damageValue(S), (D), (A): shield Stasis/Deflection/Absorption.
enum DamageClass { kN, kL, kH, kS, kD, kA, kCLASSES };

enum Kind {
    kUnrated,  // dispensers, mines, shields, tools: left to the engine
    kDirect,   // cannons and guns: a round that flies straight
    kInstant,  // beams (lasers, blast): there at once
    kArcing,   // mortars and grenades: a long, high flight
    kHoming,   // missiles and torpedoes: they follow the target
};

struct Weapon {
    bool present = false;       // a weapon sits on this hardpoint
    Kind kind = kUnrated;
    float range = 0.f;          // aiRange, or lifeSpan * shotSpeed when longer
    float shotSpeed = 0.f;      // m/s
    float shotDelay = 0.5f;     // s between shots
    float spread = 0.f;         // m off the line per m flown
    float ammoCost = 0.f;       // per shot
    float direct[kCLASSES] = {};  // damage of a hit
    float splash[kCLASSES] = {};  // damage of its explosion
    float splashRadius = 0.f;   // m
    int group = 0;             // matching native hardpoint family and assault mode
    float mineSpacing = 0.f;    // dispenser mine coverage; zero for other tools
};

struct Target {
    float distance = 0.f;  // m
    float speed = 0.f;     // m/s
    float lateral = 0.f;   // m/s across the line of fire
    float radius = 3.f;    // m it can be hit within
    float health = 1000.f; // hit points left
    int damageClass = kN;  // its shield class when it has one, else its armour class
    int clustered = 0;     // other enemies of the shooter within reach of a blast on it
    bool still = false;    // a building, or a craft that stands
};

struct Shooter {
    float ammo = 0.f, maxAmmo = 0.f; // GetCurAmmo, GetMaxAmmo
    float ammoRegen = 0.f;           // ODF addAmmo, per second
    int threats = 0;                 // enemy combat craft near it (kTHREAT_RANGE)
};

constexpr float kTHREAT_RANGE = 200.f;
// A weapon that rates at least this share of the best one fires with it. In
// the weapon lab cannon and guns together beat either alone on every target
// that was not heavily armoured, whatever it did: hardpoints fire on their own.
constexpr float kLINK_SHARE = 0.25f;
// How far a round lands off a moving target (fitted to the lab's stock ivtank on
// a scout swinging at 12 and 25 m/s, 50 and 91 m): m/s it gets away per m/s it
// moves, and the seconds the AI's aim lags behind it.
constexpr float kDODGE_LATERAL = 0.35f, kDODGE_SPEED = 0.15f, kAIM_LAG = 0.2f;
// Ammo kept back for what comes next: a quarter, more with more enemies about.
constexpr float kRESERVE = 0.25f, kRESERVE_PER_THREAT = 0.05f, kRESERVE_MOST = 0.45f;
// Continuous fire of the chosen weapons should last this long on the ammo
// above the reserve.
constexpr float kDRAIN_SECONDS = 20.f;
// Faster rounds than this are there at once.
constexpr float kINSTANT_SPEED = 900.f;

inline float Clamp(float v, float lo, float hi) { return v < lo ? lo : (v > hi ? hi : v); }
inline float Less(float a, float b) { return a < b ? a : b; }
inline float More(float a, float b) { return a > b ? a : b; }

inline float ShotsPerSecond(const Weapon &w) { return 1.f / More(w.shotDelay, 0.05f); }

// Seconds a round flies to the target.
inline float FlightTime(const Weapon &w, float distance) {
    if (w.kind == kInstant || w.shotSpeed >= kINSTANT_SPEED) return 0.f;
    // A mortar round goes up and comes down: about half again as long.
    const float speed = More(w.shotSpeed, 1.f);
    return (w.kind == kArcing ? 1.5f : 1.f) * distance / speed;
}

// The share of rounds that land within `reach` of the target. The engine's
// gunners lead a target that holds its course, so a miss comes from it
// changing course while the round flies, from the aim lagging behind it across
// the line of fire, and at any target from the weapon's own scatter.
inline float HitChance(const Weapon &w, const Target &t, float reach) {
    const float r = More(reach, 0.5f);
    const float scatter = w.spread * t.distance;
    if (t.still || t.speed < 0.5f) return (r * r) / (r * r + scatter * scatter);
    if (w.kind == kHoming) return 0.8f;
    const float dodge = kDODGE_LATERAL * t.lateral + kDODGE_SPEED * t.speed;
    const float drift = dodge * FlightTime(w, t.distance);
    const float lag = kAIM_LAG * t.lateral;
    return (r * r) / (r * r + drift * drift + scatter * scatter + lag * lag);
}

// Damage a shot delivers: a hit, its blast when it misses close, the blast on
// the target's neighbours, and never more on the target than it has left.
inline float ShotDamage(const Weapon &w, const Target &t) {
    const int c = (t.damageClass >= 0 && t.damageClass < kCLASSES) ? t.damageClass : kN;
    const float hit = HitChance(w, t, t.radius);
    float damage = Less(w.direct[c] + w.splash[c], t.health) * hit;
    if (w.splashRadius > 0.f && w.splash[c] > 0.f) {
        const float nearMiss = HitChance(w, t, t.radius + 0.5f * w.splashRadius) - hit;
        damage += Less(0.6f * w.splash[c], t.health) * More(nearMiss, 0.f);
        // Neighbours stand anywhere in the radius: half the blast on each.
        damage += 0.5f * w.splash[c] * (float)(t.clustered > 4 ? 4 : t.clustered);
    }
    return damage;
}

inline float Reserve(const Shooter &s) {
    return Less(kRESERVE + kRESERVE_PER_THREAT * (float)(s.threats < 0 ? 0 : s.threats), kRESERVE_MOST);
}

// The share of a weapon's damage its ammo use allows. A shot or two that
// finishes the target is always worth it; below the reserve only free
// weapons fire freely; otherwise a weapon that would drain the ammo above the
// reserve in less than kDRAIN_SECONDS fires as often as that allows.
inline float AmmoFactor(const Weapon &w, const Target &t, const Shooter &s) {
    if (w.ammoCost <= 0.f || s.maxAmmo <= 0.f) return 1.f;
    if (s.ammo < w.ammoCost) return 0.f;
    const int c = (t.damageClass >= 0 && t.damageClass < kCLASSES) ? t.damageClass : kN;
    if (t.health <= 2.f * (w.direct[c] + w.splash[c])) return 1.f;
    const float spare = s.ammo - Reserve(s) * s.maxAmmo;
    if (spare <= 0.f) return 0.1f;
    const float net = w.ammoCost * ShotsPerSecond(w) - s.ammoRegen;
    if (net <= 0.f) return 1.f;
    return Clamp(spare / net / kDRAIN_SECONDS, 0.1f, 1.f);
}

inline bool InRange(const Weapon &w, float distance) { return w.range > 0.f && distance <= w.range * 1.05f; }

// Damage per second this weapon delivers on the target, ammo use counted;
// 0 when it is not rated, not there or out of range.
inline float Score(const Weapon &w, const Target &t, const Shooter &s) {
    if (!w.present || w.kind == kUnrated || !InRange(w, t.distance)) return 0.f;
    return ShotDamage(w, t) * ShotsPerSecond(w) * AmmoFactor(w, t, s);
}

// `allowed` without the mortars, which the AI would throw flat; a craft that
// has nothing else keeps them.
inline int WithoutMortars(const Weapon (&w)[kSLOTS], int allowed) {
    int rest = allowed;
    for (int i = 0; i < kSLOTS; ++i)
        if (w[i].present && w[i].kind == kArcing) rest &= ~(1 << i);
    return rest ? rest : allowed;
}

// Two hardpoints the rules cannot tell apart are a pair: the game groups them
// (ODF weaponGroup: same hardpoint type and assault setting) and they fire
// together. Nothing here fires half of one (T-688).
inline bool SameWeapon(const Weapon &a, const Weapon &b) {
    if (a.kind != b.kind || a.range != b.range || a.shotSpeed != b.shotSpeed || a.shotDelay != b.shotDelay ||
        a.spread != b.spread || a.ammoCost != b.ammoCost || a.splashRadius != b.splashRadius) return false;
    for (int c = 0; c < kCLASSES; ++c)
        if (a.direct[c] != b.direct[c] || a.splash[c] != b.splash[c]) return false;
    return true;
}

inline bool Linked(const Weapon &a,const Weapon &b) {
    return (a.group>0 && a.group==b.group) || SameWeapon(a,b);
}

// The hardpoints a computer craft may fire. Every weapon that rates: a stock
// weaponMask is 00001 on most craft, and the game's own SelectWeapon ignored it,
// but with UseSelectWeapon off it holds, so a Scion turret fired one of its two
// guns and a Scion tank its plasma alone (T-688, lab: 40 hits in 8 s with the mask,
// 79 with both). Unrated weapons (flares, mines, shields, jets) still only by the
// mask. A mask of 00000 means the craft never fires.
inline int AllowedSlots(const Weapon (&w)[kSLOTS], int odfMask) {
    if (!odfMask) return 0;
    int allowed = 0;
    for (int i = 0; i < kSLOTS; ++i)
        if (w[i].present && (w[i].kind != kUnrated || (odfMask & (1 << i)))) allowed |= 1 << i;
    return allowed;
}

// The weapon mask for the craft: among `allowed` (AllowedSlots), the best weapon
// and those that rate at least kLINK_SHARE of it. Linked ammo weapons that
// together would drain the spare ammo in less than kDRAIN_SECONDS lose the
// weakest one first, a pair as one, while another stays. Nothing rated in range:
// `allowed` without the mortars, the engine's own choice. Unrated weapons in
// `allowed` (dispensers, shields) stay with the engine. Mortars are not in the
// mask: see WantLob.
inline int Choose(const Weapon (&w)[kSLOTS], int allowed, const Target &t, const Shooter &s) {
    float score[kSLOTS] = {};
    float best = 0.f;
    int unrated = 0;
    for (int i = 0; i < kSLOTS; ++i) {
        if (!(allowed & (1 << i))) continue;
        if (!w[i].present || w[i].kind == kUnrated) { unrated |= 1 << i; continue; }
        if (w[i].kind == kArcing) continue;
        score[i] = Score(w[i], t, s);
        if (score[i] > best) best = score[i];
    }
    if (best <= 0.f) return WithoutMortars(w, allowed);
    int mask = 0;
    for (int i = 0; i < kSLOTS; ++i)
        if(score[i]>0.f && score[i]>=kLINK_SHARE*best) mask|=1<<i;
    // A native pair can carry two different upgrades. Once either is chosen,
    // keep its usable partner; out-of-range or unaffordable barrels stay off.
    const int chosen=mask;
    for(int i=0;i<kSLOTS;++i) if(score[i]>0.f && w[i].group>0)
        for(int j=0;j<kSLOTS;++j) if((chosen&(1<<j)) && w[i].group==w[j].group) mask|=1<<i;
    const float spare = s.ammo - Reserve(s) * s.maxAmmo;
    for (int guard = 0; guard < kSLOTS && s.maxAmmo > 0.f; ++guard) {
        float drain = -s.ammoRegen, weakest = 0.f;
        int group = 0, ammoWeapons = 0;
        for (int i = 0; i < kSLOTS; ++i) {
            if (!(mask & (1 << i)) || w[i].ammoCost <= 0.f) continue;
            drain += w[i].ammoCost * ShotsPerSecond(w[i]);
            ammoWeapons |= 1 << i;
            // A pair counts as what the two deliver together.
            float together = 0.f;
            int same = 0;
            for (int j = 0; j < kSLOTS; ++j)
                if ((mask & (1 << j)) && w[j].ammoCost > 0.f && Linked(w[i], w[j])) { together += score[j]; same |= 1 << j; }
            if (!group || together < weakest) { weakest = together; group = same; }
        }
        if (group == ammoWeapons || drain <= 0.f || spare / drain >= kDRAIN_SECONDS) break;
        mask &= ~group;
    }
    return mask | unrated;
}

// Lobbing. A round leaves at the craft's nose angle plus an aim that follows the
// pitch control at once, without the nose having to rise: measured on an ivtank
// (pitchPitch 0.25 rad), control 1 aims 28.3 degrees above the nose, a mortar
// round left at 42.8 with the nose at 14.5, -17.1 at control -0.4. It falls at the
// world's gravity, 12.5 unless the map says otherwise: its own velocity loses 0.625
// a turn, its place follows the exact parabola (T-668, its fields read each turn).
// T-648 took 11.4 from where one round landed, and rounds came down 4 m short at
// 130 m, 8 m at 160 m.
constexpr float kGRAVITY = 12.5f;
constexpr float kLOB_AIM_PER_CONTROL = 0.494f;
// Lobs no steeper than this: 189 m with a 50 m/s round. The control aims 28.3
// degrees above the nose, the rest the round gets as it leaves (LobShot).
constexpr float kLOB_STEEPEST = 0.62f;
// A craft slower than this as good as stands for a mortar: a target under fire
// drifts at 2 m/s from the hits (lab), and in the round's 2 s of flight at this
// speed it gets 12 m away, well inside the 50 m blast.
constexpr float kLOB_TARGET_SPEED = 6.f;
// Nearer than this the cannon and guns do better, and the blast is close.
constexpr float kLOB_NEAREST = 60.f;
// A craft faster than this does not lob. A round does not take the craft's speed
// (lab: 50.0 m/s from a tank at 26 m/s) and lands true from one that drives: 2
// direct hits and 5 blasts in 8 s at 16 to 26 m/s.
constexpr float kLOB_SHOOTER_SPEED = 30.f;
// How far a lobbed round lands off its aim, per m to the target. Pointed as it
// leaves it comes down on a target that stands: every round a direct hit from 70
// to 180 m on a scout, 0.0 m across (T-668, the lab). A target that moves changes
// its mind in the flight: at 2 to 5 m/s on a swing 3 direct hits in 24 rounds from
// 100 to 180 m, the rest within the blast.
constexpr float kLOB_MISS = 0.01f, kLOB_MISS_MOVING = 0.04f;
// What a lob has to deliver per unit of ammo, or the ammo stays for the cannon: a
// blast of 5 on heavy armour does not pay for 50 ammo.
constexpr float kLOB_WORTH = 1.f;
// How far off the target the nose may point, cosine of 3 degrees.
constexpr float kLOB_COS_YAW = 0.9986f;
// A lob every this many seconds, all craft together: while another weapon also
// reaches the target, and when only the mortar does.
constexpr int kLOB_CYCLE = 4, kLOB_CYCLE_FAR = 2;
// Turns of a lob: the control first, the round from the next turn on, so that
// the nose has no time to rise and the other weapons stay on the target.
constexpr int kLOB_TURNS = 3;
// No lob with one of its own this close to where it lands.
constexpr float kLOB_FRIEND_RANGE = 30.f;
// The mortar's muzzle above the craft's position.
constexpr float kLOB_MUZZLE = 1.2f;

// The launch angle above the horizon (the low arc) that lands a round `x` m away
// and `rise` m higher; false when it cannot reach.
inline bool LobAngle(float x, float rise, float speed, float &angle, float gravity = kGRAVITY) {
    if (x <= 0.f || speed <= 0.f || gravity <= 0.f) return false;
    const float v2 = speed * speed;
    const float root = v2 * v2 - gravity * (gravity * x * x + 2.f * rise * v2);
    if (root < 0.f) return false;
    angle = atanf((v2 - sqrtf(root)) / (gravity * x));
    return true;
}

// What a lobbed round is worth on the target: a direct hit and its blast, or the
// blast alone a little off.
inline float LobDamage(const Weapon &w, const Target &t) {
    const int c = (t.damageClass >= 0 && t.damageClass < kCLASSES) ? t.damageClass : kN;
    const float r = More(t.radius, 0.5f), miss = (t.still ? kLOB_MISS : kLOB_MISS_MOVING) * t.distance;
    const float hit = (r * r) / (r * r + miss * miss);
    const float blast = w.splashRadius > 0.f ? Clamp(1.f - (miss * miss) / (w.splashRadius * w.splashRadius), 0.f, 1.f) : 0.f;
    return hit * (w.direct[c] + w.splash[c]) + (1.f - hit) * blast * w.splash[c];
}

// Should the craft lob this mortar at the target, and at what angle? Only at a
// target that as good as stands, with ammo above the reserve, within the
// weapon's range, and when the round pays for its ammo.
inline bool WantLob(const Weapon &w, const Target &t, const Shooter &s, float rise, float &angle, float gravity = kGRAVITY) {
    if (!w.present || w.kind != kArcing || (!t.still && t.speed > kLOB_TARGET_SPEED)) return false;
    if (t.distance < kLOB_NEAREST || !InRange(w, t.distance)) return false;
    if (s.ammo < w.ammoCost || s.ammo - w.ammoCost < Reserve(s) * s.maxAmmo) return false;
    if (LobDamage(w, t) < kLOB_WORTH * w.ammoCost) return false;
    return LobAngle(t.distance, rise, w.shotSpeed, angle, gravity) && angle <= kLOB_STEEPEST;
}

// The pitch control that aims at `want` from a nose at `now` (radians, both).
inline float LobControl(float want, float now) {
    return Clamp((want - now) / kLOB_AIM_PER_CONTROL, -1.f, 1.f);
}

// The round itself (T-668). The owner, 05.11.2026: a tank's mortar from afar has
// to hit the object, its blast does next to nothing. The nose cannot do that: it
// is let through at up to 3 degrees off the target, 8 m at 160 m, the control runs
// out when the nose points down, and the craft may have turned since. So the round
// is pointed as it leaves, at its own place and at its own speed, from nothing but
// the state of the turn.
struct Point {
    float x = 0.f, y = 0.f, z = 0.f;
    Point() = default;
    Point(float a, float b, float c) : x(a), y(b), z(c) {}
};

// A round is left as it is when it would have to turn further than this, cosine
// of 25 degrees: it is not the lob of a craft that looks at its target.
constexpr float kLOB_COS_TURN = 0.906f;
// How far apart the path of a round is checked against the ground, m.
constexpr float kLOB_PATH_STEP = 4.f;

// The velocity at `speed` that lands a round from `from` on `at`, which moves at
// `move`: the low arc to where it will be by then. False when it cannot reach.
inline bool LobShot(const Point &from, const Point &at, const Point &move, float speed, Point &velocity, float gravity = kGRAVITY) {
    Point aim = at;
    float angle = 0.f, x = 0.f, dx = 0.f, dz = 0.f;
    for (int i = 0; i < 4; ++i) {
        dx = aim.x - from.x;
        dz = aim.z - from.z;
        x = sqrtf(dx * dx + dz * dz);
        if (!LobAngle(x, aim.y - from.y, speed, angle, gravity)) return false;
        const float flight = x / (speed * cosf(angle));
        aim = Point(at.x + move.x * flight, at.y + move.y * flight, at.z + move.z * flight);
    }
    const float along = speed * cosf(angle) / x;
    velocity = Point(dx * along, speed * sinf(angle), dz * along);
    return true;
}

// Does a round with this velocity stay above the ground for `stop` m along it?
// `floor(x, z)` is the ground's height.
template <class Floor>
inline bool LobPathClear(const Point &from, const Point &velocity, float stop, Floor floor, float gravity = kGRAVITY) {
    const float along = sqrtf(velocity.x * velocity.x + velocity.z * velocity.z);
    if (along <= 0.f) return false;
    for (float d = kLOB_PATH_STEP; d < stop; d += kLOB_PATH_STEP) {
        const float t = d / along;
        const float y = from.y + velocity.y * t - 0.5f * gravity * t * t;
        if (y < floor(from.x + velocity.x * t, from.z + velocity.z * t)) return false;
    }
    return true;
}

// May a round leaving at `launched` be turned to `wanted`? Both of the same speed.
inline bool LobTurnAllowed(const Point &launched, const Point &wanted) {
    const float a = launched.x * launched.x + launched.y * launched.y + launched.z * launched.z;
    const float b = wanted.x * wanted.x + wanted.y * wanted.y + wanted.z * wanted.z;
    if (a <= 0.f || b <= 0.f) return false;
    return launched.x * wanted.x + launched.y * wanted.y + launched.z * wanted.z >= kLOB_COS_TURN * sqrtf(a * b);
}

// ODF class labels, lower case, at the base of their inheritance.
inline bool Same(const char *a, const char *b) {
    for (;; ++a, ++b) {
        char x = *a, y = *b;
        if (x >= 'A' && x <= 'Z') x = (char)(x - 'A' + 'a');
        if (y >= 'A' && y <= 'Z') y = (char)(y - 'A' + 'a');
        if (x != y) return false;
        if (!x) return true;
    }
}
inline bool EndsWith(const char *text, const char *end) {
    size_t n = 0, m = 0;
    while (text[n]) ++n;
    while (end[m]) ++m;
    return n >= m && Same(text + n - m, end);
}

// A weapon by its [WeaponClass] and its ordnance's [OrdnanceClass] labels.
inline Kind KindOf(const char *weaponClass, const char *ordnanceClass) {
    if (Same(weaponClass, "mortar") || Same(ordnanceClass, "grenade")) return kArcing;
    if (Same(weaponClass, "cannon") || Same(weaponClass, "machinegun") || Same(weaponClass, "chargegun") ||
        Same(weaponClass, "sniperrifle") || EndsWith(weaponClass, "launcher")) {
        if (Same(weaponClass, "minelauncher")) return kUnrated;
        if (Same(ordnanceClass, "beam")) return kInstant;
        if (EndsWith(ordnanceClass, "missile") || Same(ordnanceClass, "torpedo") || Same(ordnanceClass, "seeker"))
            return kHoming;
        return kDirect;
    }
    return kUnrated;
}

// The damage class a craft is hit in: its shield (S, D, A) when it has one,
// else its armour (N, L, H).
inline int DamageClassOf(char armour, char shield) {
    switch (shield) {
    case 'S': case 's': return kS;
    case 'D': case 'd': return kD;
    case 'A': case 'a': return kA;
    default: break;
    }
    switch (armour) {
    case 'L': case 'l': return kL;
    case 'H': case 'h': return kH;
    default: return kN;
    }
}

// ODF weaponMask "54321": a '1' at position from the right is hardpoint i.
inline int MaskOf(const char *text) {
    size_t n = 0;
    while (text[n]) ++n;
    if (n == 0) return (1 << kSLOTS) - 1;
    int mask = 0;
    for (int i = 0; i < kSLOTS && (size_t)i < n; ++i)
        if (text[n - 1 - (size_t)i] == '1') mask |= 1 << i;
    return mask;
}

} } // namespace vrv::weaponchoice
