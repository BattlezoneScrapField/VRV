#pragma once
// Which enemy Auto Target locks (T-650). The owner, 04.11.2026: lock the one
// fighting most right now, combat units first. Pure scoring, shared by
// UnitOrders::UpdateAutoTarget and the tests. The facts come from the engine's
// own memory of shots (GetWhoShotMe, GetLastEnemyShot, GetTarget), so nothing
// is kept between turns and a loaded game or a joining player sees the same.
//
// Order: a combat unit that is fighting, then any combat unit, then support
// craft (scavengers, service trucks, constructors, a moving recycler and other
// craft). Inside each, the most fighting first, then the one ahead and near.

namespace vrv { namespace autotarget {

// A shot older than this is no longer "right now".
constexpr float kFIGHT_SECONDS = 4.0f;

struct Candidate {
    bool hitByPlayer = false; // the object the player's latest confirmed shot hit
    float playerShot = 0.f;
    float distance = 0.f; // m over the ground from the player's craft
    float facing = 0.f;   // cos of the angle between the player's look and the way to it
    bool combat = false;  // fighter, artillery, turret tank or turret
    int hitsDealt = 0;    // the team's and allies' objects (not the player) it hit last, within kFIGHT_SECONDS
    bool hitPlayer = false; // it hit the player's craft last, within kFIGHT_SECONDS
    bool underFire = false; // an enemy of its hit it within kFIGHT_SECONDS
    bool aimsAtUs = false;  // its own target is the team's or an ally's
};

// How much it fights now: hitting the player counts most, then each other hit
// of ours (four at most), then aiming at us and being under fire.
inline int Activity(const Candidate &c) {
    // No std::min/max: windows.h may define them as macros in the same TU.
    const int hits = (c.hitsDealt < 0) ? 0 : ((c.hitsDealt > 4) ? 4 : c.hitsDealt);
    return (c.hitPlayer ? 6 : 0) + 2 * hits + (c.aimsAtUs ? 1 : 0) + (c.underFire ? 1 : 0);
}

// 0: combat unit fighting now, 1: combat unit, 2: support craft.
inline int Tier(const Candidate &c) {
    if (!c.combat) return 2;
    return Activity(c) > 0 ? 0 : 1;
}

// Lower is better inside a tier: one point of activity outweighs 60 m, so
// one more hit of ours (120 m) wins over most of Auto Target's 180 m reach.
inline float Score(const Candidate &c) {
    float score = c.distance - 60.0f * (float)Activity(c);
    if (c.facing > 0.5f) score -= 45.0f * c.facing;
    return score;
}

// Whether a is a better pick than b; equal ones keep the first seen.
inline bool Better(const Candidate &a, const Candidate &b) {
    if (a.hitByPlayer != b.hitByPlayer) return a.hitByPlayer;
    if (a.hitByPlayer && a.playerShot != b.playerShot) return a.playerShot > b.playerShot;
    const int ta = Tier(a), tb = Tier(b);
    if (ta != tb) return ta < tb;
    return Score(a) < Score(b);
}

// A shot at time `shot` (GetLastEnemyShot: 0 = never) is recent at time `now`.
inline bool Recent(float shot, float now) {
    return shot > 0.0f && now >= shot && now - shot <= kFIGHT_SECONDS;
}

}} // namespace vrv::autotarget
