// T-648: the weapon choice of computer-driven craft (WeaponChoice.h), with
// the stock ivtank's weapons as the engine's ODFs give them.
#include "WeaponChoice.h"

#include <math.h>
#include <stdio.h>

using namespace vrv::weaponchoice;

static int g_Failures = 0;
static void Check(bool ok, const char *what) {
    printf("%s: %s\n", ok ? "PASS" : "FAIL", what);
    if (!ok) ++g_Failures;
}

static void Damage(float (&out)[kCLASSES], float n, float l, float h, float s, float d, float a) {
    out[kN] = n; out[kL] = l; out[kH] = h; out[kS] = s; out[kD] = d; out[kA] = a;
}

// gatstab_c / atstab_c: cannon, aiRange 100, 0.5 s, 100 m/s, 11 ammo.
static Weapon Stabber() {
    Weapon w; w.present = true; w.kind = kDirect; w.range = 100.f; w.shotSpeed = 100.f; w.shotDelay = 0.5f; w.ammoCost = 11.f;
    Damage(w.direct, 130, 120, 100, 120, 100, 130);
    return w;
}
// gminigun_c / minigun_c: machinegun, aiRange 105, 0.1 s, 300 m/s, 1.25 ammo, shotVariance 0.01.
static Weapon Minigun() {
    Weapon w; w.present = true; w.kind = kDirect; w.range = 105.f; w.shotSpeed = 300.f; w.shotDelay = 0.1f; w.ammoCost = 1.25f; w.spread = 0.02f;
    Damage(w.direct, 11, 8, 5, 8, 5, 10);
    return w;
}
// gmortar / mortar_c + xmortgnd: mortar, aiRange 200, 2 s, 50 m/s, 50 ammo, 50 m blast.
static Weapon Mortar() {
    Weapon w; w.present = true; w.kind = kArcing; w.range = 200.f; w.shotSpeed = 50.f; w.shotDelay = 2.f; w.ammoCost = 50.f;
    Damage(w.direct, 400, 350, 300, 350, 300, 400);
    Damage(w.splash, 100, 50, 5, 50, 100, 5);
    w.splashRadius = 50.f;
    return w;
}

static void Tank(Weapon (&w)[kSLOTS]) {
    w[0] = Stabber(); w[1] = Minigun(); w[2] = Minigun(); w[3] = Mortar(); w[4] = Weapon();
}

// ivtank: maxAmmo 2200, addAmmo 5.
static Shooter Full() { Shooter s; s.ammo = 2200.f; s.maxAmmo = 2200.f; s.ammoRegen = 5.f; return s; }

static Target Scout(float distance) {
    Target t; t.distance = distance; t.speed = 30.f; t.lateral = 20.f; t.health = 1200.f; t.damageClass = kN;
    return t;
}
static Target Still(float distance) {
    Target t; t.distance = distance; t.still = true; t.health = 3500.f; t.damageClass = kL;
    return t;
}

static int Ammo(const Weapon (&w)[kSLOTS], int mask) {
    int n = 0;
    for (int i = 0; i < kSLOTS; ++i) if ((mask & (1 << i)) && w[i].ammoCost > 0.f) ++n;
    return n;
}

int main() {
    Weapon w[kSLOTS];
    Tank(w);
    const int all = 0x0f; // ivtank: weaponMask 11111, hardpoints 1-4 armed

    // The owner's example: a fast, agile scout far off gets the guns. In the
    // weapon lab the cannon fired with them still added to what they delivered.
    const int scout = Choose(w, all, Scout(100.f), Full());
    printf("  ivtank on a fvscout at 100 m, 30 m/s: mask %d\n", scout);
    Check(scout == 0x07, "a fast scout at 100 m: miniguns linked with the cannon, no mortar");
    Check(Score(w[1], Scout(100.f), Full()) > Score(w[0], Scout(100.f), Full()),
        "the minigun's fast rounds outscore the slow cannon on a dodging target");
    // The lab's hit rates, within reach of the model: ivtank at 91 m, a scout of
    // armour N swinging at 12 m/s peak (mean 7.6): cannon 0.37, gun 0.59.
    Target swing = Scout(91.f); swing.speed = 7.6f; swing.lateral = 7.6f;
    const float cannonHit = HitChance(w[0], swing, 3.f), gunHit = HitChance(w[1], swing, 3.f);
    printf("  swing 12 m/s at 91 m: cannon %.2f, gun %.2f\n", cannonHit, gunHit);
    Check(fabsf(cannonHit - 0.37f) < 0.1f && fabsf(gunHit - 0.59f) < 0.1f, "the hit model fits the lab at 12 m/s");
    Target standing = Still(91.f);
    Check(fabsf(HitChance(w[1], standing, 3.f) - 0.73f) < 0.03f && HitChance(w[0], standing, 3.f) == 1.f,
        "a target that stands: the cannon always, the guns' scatter 0.73 at 91 m (lab: 115 of 158)");

    // A target that stands: the hard hitters. The guns link on an unarmoured
    // one (lab: mask 7 delivers 3459 in 8 s, mask 1 about 2000, mask 6 1384), on
    // armour at this range they cost more ammo than they add.
    Target bare = Still(91.f); bare.damageClass = kN;
    Check(Choose(w, all, bare, Full()) == 0x07, "no armour at 91 m: cannon and guns");
    const int still = Choose(w, all, Still(90.f), Full());
    printf("  ivtank on a still light target at 90 m: mask %d\n", still);
    Check(still == 0x01, "light armour at 90 m: the cannon");
    Check(Choose(w, all, Still(40.f), Full()) == 0x07, "light armour at 40 m: the guns' scatter is gone, they link");

    // Mortars never go in the mask: the AI throws them flat, 40 m ahead.
    Check(Choose(w, all, Still(150.f), Full()) == 0x07, "150 m: no mortar in the mask, the engine's own choice");
    Check(Choose(w, all, Scout(300.f), Full()) == 0x07, "out of every range: the same");
    Weapon bike[kSLOTS];
    bike[0] = Mortar();
    Check(Choose(bike, 0x01, Still(90.f), Full()) == 0x01, "a mortar bike has nothing else: it keeps its mortar");
    Check(WithoutMortars(w, 0x0f) == 0x07 && WithoutMortars(bike, 0x01) == 0x01, "WithoutMortars");

    // Lobbing: 50 m/s, 11.4 m/s2.
    float angle = 0.f;
    Check(LobAngle(100.f, 0.f, 50.f, angle) && fabsf(angle - 0.2349f) < 0.002f, "100 m on the level: 0.2349 rad");
    float higher = 0.f;
    Check(LobAngle(100.f, 10.f, 50.f, higher) && higher > angle, "a target higher up: a steeper lob");
    Check(!LobAngle(400.f, 0.f, 50.f, angle), "400 m: out of the round's reach");
    Check(WantLob(w[3], Still(100.f), Full(), 0.f, angle) && fabsf(angle - 0.2349f) < 0.002f, "a target that stands at 100 m: lob");
    // The lab: at 12.7 degrees from 91 m a round hit. In the model's terms that is the right arc.
    Check(LobAngle(91.f, 0.f, 50.f, angle) && fabsf(angle * 57.2958f - 12.7f) < 1.f, "91 m: the measured 12.7 degrees");
    Check(WantLob(w[3], Still(180.f), Full(), 0.f, angle), "180 m: lob, far past the cannon");
    Check(!WantLob(w[3], Still(240.f), Full(), 0.f, angle), "240 m: past aiRange 200");
    Check(!WantLob(w[3], Still(50.f), Full(), 0.f, angle), "50 m: the cannon does better");
    Check(!WantLob(w[3], Scout(100.f), Full(), 0.f, angle), "a moving target: no lob");
    // A craft that stands drifts at 2 m/s from the hits it takes (lab).
    Target drifting = Scout(100.f); drifting.speed = 2.f; drifting.lateral = 1.f;
    Check(WantLob(w[3], drifting, Full(), 0.f, angle), "a craft drifting under fire: lob");
    drifting.speed = 8.f; drifting.lateral = 8.f;
    Check(!WantLob(w[3], drifting, Full(), 0.f, angle), "8 m/s: it moves, no lob");
    Check(!WantLob(w[0], Still(100.f), Full(), 0.f, angle), "a cannon does not lob");
    // Heavy armour takes 5 from the blast: only a direct hit pays for the round.
    Target armoured = Still(170.f); armoured.damageClass = kH;
    Check(!WantLob(w[3], armoured, Full(), 0.f, angle), "heavy armour, small, at 170 m: the blast does not pay");
    armoured.distance = 90.f;
    Check(WantLob(w[3], armoured, Full(), 0.f, angle), "heavy armour at 90 m: a direct hit is likely enough");
    armoured.distance = 170.f; armoured.radius = 15.f;
    Check(WantLob(w[3], armoured, Full(), 0.f, angle), "a heavy building at 170 m: too big to miss");
    Shooter dry = Full(); dry.ammo = 590.f;
    Check(!WantLob(w[3], Still(100.f), dry, 0.f, angle), "ammo at the reserve: no lob");
    // The sweep of the lab: the round's angle is the nose plus the control's aim.
    Check(fabsf(LobControl(12.7f / 57.2958f, 4.3f / 57.2958f) - 0.297f) < 0.01f, "control 0.30 at nose 4.3 gave 12.7 degrees");
    Check(fabsf(LobControl(42.8f / 57.2958f, 14.5f / 57.2958f) - 1.f) < 0.01f, "control 1 at nose 14.5 gave 42.8");
    Check(LobControl(1.f, 0.f) == 1.f && LobControl(-1.f, 0.f) == -1.f, "the control stays within its range");

    // Ammo: low ammo links fewer ammo weapons than full ammo.
    Shooter low = Full(); low.ammo = 600.f;
    const int lean = Choose(w, all, Still(90.f), low);
    printf("  600/2200 ammo on a still target: mask %d\n", lean);
    Check(Ammo(w, lean) == 1, "low ammo: one ammo weapon, not the whole rack");
    Check(AmmoFactor(w[3], Still(90.f), low) < 0.2f, "low ammo: the mortar fires seldom");
    Shooter mid = Full(); mid.ammo = 1200.f;
    float drain = -mid.ammoRegen;
    const int midMask = Choose(w, all, Still(90.f), mid);
    for (int i = 0; i < kSLOTS; ++i) if (midMask & (1 << i)) drain += w[i].ammoCost * ShotsPerSecond(w[i]);
    Check(drain <= 0.f || (mid.ammo - Reserve(mid) * mid.maxAmmo) / drain >= kDRAIN_SECONDS,
        "half ammo: the linked weapons last kDRAIN_SECONDS above the reserve");
    Shooter empty = Full(); empty.ammo = 10.f;
    Check(Score(w[0], Still(90.f), empty) == 0.f, "no ammo for a shot: the cannon does not rate");

    // A weak target is finished with what it takes, even on low ammo.
    Target weak = Still(90.f); weak.health = 100.f;
    Check(AmmoFactor(w[0], weak, low) == 1.f, "a finishing shot is worth its ammo");
    Check(Choose(w, all, weak, low) == 0x01, "100 hp left at 90 m: the cannon finishes it");
    Check(ShotDamage(w[0], weak) <= 100.f, "no more damage counted than the target has");

    // Armour and shield classes pick the damage column.
    Target heavy = Still(90.f); heavy.damageClass = kH;
    Target absorb = Still(90.f); absorb.damageClass = kA;
    Check(fabsf(ShotDamage(w[1], absorb) - 2.f * ShotDamage(w[1], heavy)) < 0.001f, "damage by armour and shield class");
    Check(Choose(w, all, heavy, Full()) == 0x01, "heavy armour: the guns (5) stay off");

    // A blast on the target's neighbours counts for a round that explodes.
    Weapon rocket = Stabber();
    rocket.splashRadius = 20.f; Damage(rocket.splash, 50, 50, 50, 50, 50, 50);
    Target alone = Still(50.f), pack = Still(50.f); pack.clustered = 3;
    Check(ShotDamage(rocket, pack) > ShotDamage(rocket, alone), "neighbours add to a blast");

    // Threats: more enemies near keep more ammo back.
    Shooter crowd = Full(); crowd.threats = 6;
    Check(Reserve(Full()) == kRESERVE && Reserve(crowd) == kRESERVE_MOST, "the reserve grows with the threats near");

    // Weapons the choice does not rate stay with the engine.
    Weapon withFlare[kSLOTS];
    Tank(withFlare);
    withFlare[4].present = true; withFlare[4].kind = kUnrated;
    Check(Choose(withFlare, 0x1f, Scout(100.f), Full()) == (0x07 | 0x10), "an unrated dispenser keeps its bit");
    Check(Choose(w, 0x01, Scout(100.f), Full()) == 0x01, "only within the allowed hardpoints");

    // ODF facts.
    Check(KindOf("cannon", "bullet") == kDirect && KindOf("machinegun", "bullet") == kDirect, "cannons and guns: direct");
    Check(KindOf("cannon", "beam") == kInstant, "a beam: instant");
    Check(KindOf("mortar", "grenade") == kArcing && KindOf("mortar", "bouncebomb") == kArcing, "mortars: arcing");
    Check(KindOf("thermallauncher", "thermalmissile") == kHoming && KindOf("torpedolauncher", "torpedo") == kHoming,
        "missiles and torpedoes: homing");
    Check(KindOf("dispenser", "") == kUnrated && KindOf("minelauncher", "bullet") == kUnrated &&
        KindOf("shieldup", "") == kUnrated, "dispensers, mines and shields: unrated");
    Check(DamageClassOf('L', 0) == kL && DamageClassOf('H', 'D') == kD && DamageClassOf('N', 'N') == kN,
        "armour, else the shield class");
    Check(MaskOf("11111") == 0x1f && MaskOf("00001") == 0x01 && MaskOf("10") == 0x02 && MaskOf("") == 0x1f,
        "ODF weaponMask reads right to left");

    // Lockstep: the same facts give the same mask.
    Check(Choose(w, all, Scout(100.f), Full()) == scout, "the same inputs, the same mask");

    printf("%d failure(s)\n", g_Failures);
    return g_Failures ? 1 : 0;
}
