#pragma once
// Which weapons a computer-driven craft fires at its target (T-648). The owner,
// 04.11.2026: every unit, allied and enemy, picks per situation the weapons
// that deliver the most damage. A fast, agile target far away gets the guns,
// whose fast rounds still hit it, not a slow cannon. Damage counts against the
// target's armour or shield class, a weak target is finished with what it
// takes, a pack of enemies draws the blast weapons, and the ammo lasts instead
// of going in a few shots. Hardpoints that rate alike fire together (linked).
// The AI throws a mortar flat, some 40 m ahead whatever the target: the DLL
// lobs it itself at a target that as good as stands, by the ballistic angle.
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

// The weapon mask for the craft: among `allowed` (the ODF weaponMask of the
// hardpoints that have a weapon), the best weapon and those that rate at
// least kLINK_SHARE of it. Linked ammo weapons that together would drain the
// spare ammo in less than kDRAIN_SECONDS lose the weakest one first, while
// another stays. Nothing rated in range: `allowed` without the mortars, the
// engine's own choice. Unrated weapons in `allowed` (dispensers, shields) stay
// with the engine. Mortars are not in the mask: see WantLob.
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
        if (score[i] > 0.f && score[i] >= kLINK_SHARE * best) mask |= 1 << i;
    const float spare = s.ammo - Reserve(s) * s.maxAmmo;
    for (int guard = 0; guard < kSLOTS && s.maxAmmo > 0.f; ++guard) {
        float drain = -s.ammoRegen;
        int ammoWeapons = 0, weakest = -1;
        for (int i = 0; i < kSLOTS; ++i) {
            if (!(mask & (1 << i)) || w[i].ammoCost <= 0.f) continue;
            drain += w[i].ammoCost * ShotsPerSecond(w[i]);
            ++ammoWeapons;
            if (weakest < 0 || score[i] < score[weakest]) weakest = i;
        }
        if (ammoWeapons < 2 || drain <= 0.f || spare / drain >= kDRAIN_SECONDS) break;
        // Two of the same weapon rate the same: the later slot goes first.
        for (int i = kSLOTS - 1; i >= 0; --i)
            if ((mask & (1 << i)) && w[i].ammoCost > 0.f && score[i] == score[weakest]) { weakest = i; break; }
        mask &= ~(1 << weakest);
    }
    return mask | unrated;
}

// Lobbing. A round leaves at the craft's nose angle plus an aim that follows the
// pitch control at once, without the nose having to rise: measured on an ivtank
// (pitchPitch 0.25 rad), control 1 aims 28.3 degrees above the nose, a mortar
// round left at 42.8 with the nose at 14.5, -17.1 at control -0.4. It falls at
// kGRAVITY: thrown flat from 3.3 m it lands 38 m on, at 12.7 degrees from 91 m
// it hits (400) and bursts (100).
constexpr float kGRAVITY = 11.4f;
constexpr float kLOB_AIM_PER_CONTROL = 0.494f;
// Lobs no steeper than the control can aim: some 180 m with a 50 m/s round.
constexpr float kLOB_STEEPEST = 0.49f;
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
// How far a lobbed round lands off its aim, per m to the target. On a target of
// 3 m radius the lab saw 3 direct hits in 10 rounds at 70 to 91 m and none in 12
// past 110 m; on a recycler 2 in 3 at 81 m.
constexpr float kLOB_MISS = 0.05f;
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
inline bool LobAngle(float x, float rise, float speed, float &angle) {
    if (x <= 0.f || speed <= 0.f) return false;
    const float v2 = speed * speed;
    const float root = v2 * v2 - kGRAVITY * (kGRAVITY * x * x + 2.f * rise * v2);
    if (root < 0.f) return false;
    angle = atanf((v2 - sqrtf(root)) / (kGRAVITY * x));
    return true;
}

// What a lobbed round is worth on the target: a direct hit and its blast, or the
// blast alone a little off.
inline float LobDamage(const Weapon &w, const Target &t) {
    const int c = (t.damageClass >= 0 && t.damageClass < kCLASSES) ? t.damageClass : kN;
    const float r = More(t.radius, 0.5f), miss = kLOB_MISS * t.distance;
    const float hit = (r * r) / (r * r + miss * miss);
    const float blast = w.splashRadius > 0.f ? Clamp(1.f - (miss * miss) / (w.splashRadius * w.splashRadius), 0.f, 1.f) : 0.f;
    return hit * (w.direct[c] + w.splash[c]) + (1.f - hit) * blast * w.splash[c];
}

// Should the craft lob this mortar at the target, and at what angle? Only at a
// target that as good as stands, with ammo above the reserve, within the
// weapon's range, and when the round pays for its ammo.
inline bool WantLob(const Weapon &w, const Target &t, const Shooter &s, float rise, float &angle) {
    if (!w.present || w.kind != kArcing || (!t.still && t.speed > kLOB_TARGET_SPEED)) return false;
    if (t.distance < kLOB_NEAREST || !InRange(w, t.distance)) return false;
    if (s.ammo < w.ammoCost || s.ammo - w.ammoCost < Reserve(s) * s.maxAmmo) return false;
    if (LobDamage(w, t) < kLOB_WORTH * w.ammoCost) return false;
    return LobAngle(t.distance, rise, w.shotSpeed, angle) && angle <= kLOB_STEEPEST;
}

// The pitch control that aims at `want` from a nose at `now` (radians, both).
inline float LobControl(float want, float now) {
    return Clamp((want - now) / kLOB_AIM_PER_CONTROL, -1.f, 1.f);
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
