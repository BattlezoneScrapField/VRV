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

    // Lobbing: 50 m/s, 12.5 m/s2 (measured: velocity -0.625 a turn, T-668).
    float angle = 0.f;
    Check(kGRAVITY == 12.5f, "the engine's default gravity");
    Check(LobAngle(100.f, 0.f, 50.f, angle) && fabsf(angle - 0.2618f) < 0.002f, "100 m on the level: 15 degrees");
    Check(LobAngle(100.f, 0.f, 50.f, angle, 6.25f) && fabsf(angle - 0.1262f) < 0.002f, "half the gravity: 7.2 degrees");
    Check(!LobAngle(100.f, 0.f, 50.f, angle, 0.f), "no gravity: no arc");
    float higher = 0.f;
    Check(LobAngle(100.f, 10.f, 50.f, higher) && higher > angle, "a target higher up: a steeper lob");
    Check(!LobAngle(400.f, 0.f, 50.f, angle), "400 m: out of the round's reach");
    Check(WantLob(w[3], Still(100.f), Full(), 0.f, angle) && fabsf(angle - 0.2618f) < 0.002f, "a target that stands at 100 m: lob");
    Check(WantLob(w[3], Still(100.f), Full(), 0.f, angle, 6.25f) && fabsf(angle - 0.1262f) < 0.002f, "by the map's gravity");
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
    Check(WantLob(w[3], armoured, Full(), 0.f, angle), "heavy armour, small, standing, at 170 m: the round comes down on it");
    Target drifter = armoured; drifter.distance = 180.f; drifter.still = false; drifter.speed = 2.f;
    Check(!WantLob(w[3], drifter, Full(), 0.f, angle), "drifting at 180 m: a direct hit is unlikely, the blast does not pay");
    drifter.distance = 60.f;
    Check(WantLob(w[3], drifter, Full(), 0.f, angle), "drifting, near: a direct hit is likely enough");
    armoured.radius = 15.f;
    Check(WantLob(w[3], armoured, Full(), 0.f, angle), "a heavy building at 170 m: too big to miss");
    Shooter dry = Full(); dry.ammo = 590.f;
    Check(!WantLob(w[3], Still(100.f), dry, 0.f, angle), "ammo at the reserve: no lob");
    // The sweep of the lab: the round's angle is the nose plus the control's aim.
    Check(fabsf(LobControl(12.7f / 57.2958f, 4.3f / 57.2958f) - 0.297f) < 0.01f, "control 0.30 at nose 4.3 gave 12.7 degrees");
    Check(fabsf(LobControl(42.8f / 57.2958f, 14.5f / 57.2958f) - 1.f) < 0.01f, "control 1 at nose 14.5 gave 42.8");
    Check(LobControl(1.f, 0.f) == 1.f && LobControl(-1.f, 0.f) == -1.f, "the control stays within its range");

    // T-668: the round itself. It comes down where it was sent, whatever the nose.
    {
        const auto Lands = [](const Point &from, const Point &v, float y) {
            // Where the arc passes the height `y` going down, on the ground plane.
            const float root = sqrtf(v.y * v.y + 2.f * kGRAVITY * (from.y - y));
            const float t = (v.y + root) / kGRAVITY;
            return Point(from.x + v.x * t, y, from.z + v.z * t);
        };
        const auto Off = [](const Point &a, const Point &b) { return sqrtf((a.x - b.x) * (a.x - b.x) + (a.z - b.z) * (a.z - b.z)); };
        Point v;
        const Point from(10.f, 5.f, -20.f), rest;
        const float reaches[] = { 60.f, 100.f, 140.f, 180.f };
        for (float d : reaches) {
            const Point at(10.f + d * 0.6f, 5.f, -20.f + d * 0.8f);
            Check(LobShot(from, at, rest, 50.f, v), "a round reaches a target in range");
            Check(fabsf(sqrtf(v.x * v.x + v.y * v.y + v.z * v.z) - 50.f) < 0.01f, "at the round's own speed");
            Check(Off(Lands(from, v, 5.f), at) < 0.05f, "it comes down on the target, level");
        }
        Point up(70.f, 25.f, 60.f), down(70.f, -15.f, 60.f);
        Check(LobShot(from, up, rest, 50.f, v) && Off(Lands(from, v, 25.f), up) < 0.05f, "and on one 20 m higher");
        Check(LobShot(from, down, rest, 50.f, v) && Off(Lands(from, v, -15.f), down) < 0.05f, "and on one 20 m lower");
        Check(!LobShot(from, Point(400.f, 5.f, 0.f), rest, 50.f, v), "out of the round's reach: false");
        Check(!LobShot(from, from, rest, 50.f, v), "on its own place: false");
        // A target that moves is met where it will be.
        const Point target(100.f, 5.f, -20.f), move(0.f, 0.f, 5.f);
        Check(LobShot(from, target, move, 50.f, v), "a moving target");
        const float t = 90.f / v.x;
        const Point met(target.x + move.x * t, target.y, target.z + move.z * t);
        Check(fabsf(from.z + v.z * t - met.z) < 0.2f, "the round meets it where it will be");
        Point fixed;
        Check(LobShot(from, target, rest, 50.f, fixed) && fabsf(v.z) > fabsf(fixed.z) + 1.f, "not where it is");
        // The ground on the way.
        const auto Flat = [](float, float) { return 0.f; };
        const auto Dune = [](float x, float) { return (x > 50.f && x < 60.f) ? 12.f : 0.f; };
        const auto FarDune = [](float x, float) { return x > 96.f ? 30.f : 0.f; };
        Point shot;
        const Point muzzle(0.f, 3.f, 0.f);
        Check(LobShot(muzzle, Point(100.f, 3.f, 0.f), rest, 50.f, shot), "the round over open ground");
        Check(LobPathClear(muzzle, shot, 97.f, Flat), "open ground: clear");
        Check(!LobPathClear(muzzle, shot, 97.f, Dune), "a dune on the way: blocked");
        Check(LobPathClear(muzzle, shot, 92.f, FarDune), "ground past where it stops: no matter");
        Check(!LobPathClear(muzzle, Point(0.f, 50.f, 0.f), 97.f, Flat), "straight up: nothing to follow");
        // The turn a round may take.
        Check(LobTurnAllowed(Point(50.f, 0.f, 0.f), Point(48.f, 14.f, 0.f)), "16 degrees: turned");
        Check(!LobTurnAllowed(Point(50.f, 0.f, 0.f), Point(42.f, 27.f, 0.f)), "33 degrees: left alone");
        Check(!LobTurnAllowed(Point(50.f, 0.f, 0.f), Point(-50.f, 0.f, 0.f)), "the other way: left alone");
        Check(!LobTurnAllowed(Point(), Point(50.f, 0.f, 0.f)), "no velocity: left alone");
    }

    // T-688: a stock mask of 00001 does not hold a craft to one gun.
    {
        Weapon turret[kSLOTS];
        turret[0] = Minigun(); turret[1] = Minigun();
        Check(AllowedSlots(turret, 0x01) == 0x03, "a turret with mask 00001 may fire both its guns");
        Weapon tank[kSLOTS];
        Weapon flare; flare.present = true;
        tank[0] = Stabber(); tank[1] = Minigun(); tank[2] = Minigun(); tank[3] = flare;
        Check(AllowedSlots(tank, 0x01) == 0x07, "a tank with mask 00001 may fire all that rates, not its mine layer");
        Check(AllowedSlots(tank, 0x09) == 0x0f, "an unrated weapon in the mask stays");
        Check(AllowedSlots(tank, 0x00) == 0, "a mask of 00000 never fires");
        Weapon empty[kSLOTS];
        Check(AllowedSlots(empty, 0x1f) == 0, "nothing on the hardpoints, nothing to fire");
        Check(SameWeapon(tank[1], tank[2]) && !SameWeapon(tank[0], tank[1]), "two miniguns are a pair, a cannon and a minigun are not");

        // At no ammo and range does a pair fire half, and a lone pair never stops.
        Target at[] = { Scout(30.f), Scout(100.f), Still(30.f), Still(90.f) };
        int halves = 0, silent = 0;
        for (const Target &t : at)
            for (float ammo = 0.f; ammo <= 2200.f; ammo += 25.f) {
                Shooter s = Full(); s.ammo = ammo;
                const int both = Choose(tank, 0x07, t, s);
                if (((both >> 1) & 1) != ((both >> 2) & 1)) ++halves;
                const int pair = Choose(turret, 0x03, t, s);
                if (pair != 0x03) ++silent;
            }
        Check(halves == 0, "a tank never fires half its pair of guns, at any ammo");
        Check(silent == 0, "a turret's pair stays together, at any ammo");
        Shooter thin = Full(); thin.ammo = 900.f;
        const int thinMask = Choose(tank, 0x07, Scout(30.f), thin);
        printf("  tank at 900 ammo on a scout at 30 m: mask %d\n", thinMask);
        Check(thinMask == 0x01 || thinMask == 0x06 || thinMask == 0x07, "low ammo drops a whole weapon, not half a pair");
        Shooter few = Full(); few.ammo = 800.f;
        Check(Choose(tank, 0x07, Scout(100.f), few) == 0x06, "low ammo on a far, fast scout: the guns stay together, the cannon goes");
    }

    // Ammo: low ammo links fewer ammo weapons than full ammo.
    Shooter low = Full(); low.ammo = 600.f;
    const int lean = Choose(w, all, Still(90.f), low);
    printf("  600/2200 ammo on a still target: mask %d\n", lean);
    Check(lean == 0x01 || lean == 0x06, "low ammo: one ammo weapon (a pair is one), not the whole rack");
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
