#pragma once
// Veteran diagonal strafe-jump nose-down retreat boost for AI hovercraft.
//
// In BZCC 2.0.185 HoverCraft::Simulate (RVA 0x15db65), forward thrust
// (throttle * velocForward) and lateral strafe (strafe * velocStrafe) are not
// vector-clamped together, and holding Jump (+0x720) adds
// (accelJump * groundEffect) * craft.up after thrust/drag. Pitching nose-down
// (-1 on +0x714) tilts craft.up forward into thrust while staying inside strong
// ground effect, producing ~135-150% cruising speed ("W + A + E + nose down"
// angled ~30-45 deg right, or "W + D + E + nose down" angled ~30-45 deg left).
//
// Pure deterministic math + lockstep-safe managed retreat trip registry.
// Zero Windows or SDK dependencies so tests and fixtures can include directly.

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <vector>

namespace vrv { namespace retreatboost {

struct CraftState {
    float posX = 0.0f, posY = 0.0f, posZ = 0.0f;
    float rightX = 1.0f, rightY = 0.0f, rightZ = 0.0f;
    float upX = 0.0f, upY = 1.0f, upZ = 0.0f;
    float frontX = 0.0f, frontY = 0.0f, frontZ = 1.0f;
    float velX = 0.0f, velY = 0.0f, velZ = 0.0f;
    float omegaX = 0.0f, omegaY = 0.0f, omegaZ = 0.0f;

    // HoverCraft instance movement parameters (object + 0x850..0x898).
    float setAltitude = 2.0f;
    float velocForward = 35.0f;
    float velocStrafe = 20.0f;
    float accelThrust = 20.0f;
    float accelJump = 15.0f;
    float alphaTrack = 20.0f;
    float pitchPitch = 0.25f;
    float omegaTurn = 2.5f;

    // Terrain floor under craft and signed slopes along travel direction.
    float groundY = 0.0f;
    float aheadSlope = 0.0f; // (floor(pos + 22*dir) - groundY) / 22
    float farSlope = 0.0f;   // (floor(pos + 45*dir) - groundY) / 45

    // Pathfinder / retreat intent in XZ plane.
    float goalDirX = 0.0f, goalDirZ = 0.0f;
    float distToGoal = 0.0f;
    bool avoidingObstacle = false;

    // Deterministic tie-breaker (-1 or +1) when facing directly along goalDir.
    int sideHint = -1;
};

struct Output {
    bool active = false;
    float steer = 0.0f;    // BZCC HoverCraft: +1 LEFT, -1 RIGHT
    float pitch = 0.0f;    // BZCC HoverCraft: -1 NOSE DOWN, +1 NOSE UP
    float strafe = 0.0f;   // BZCC HoverCraft: -1 LEFT (A), +1 RIGHT (D)
    float throttle = 0.0f; // BZCC HoverCraft: +1 FORWARD (W), -1 REVERSE (S)
    bool jump = false;     // BZCC HoverCraft: 1 = Jump thruster ON (E/Space)
    signed char side = 0;  // -1 = W+A+E (nose right ~2 o'clock), +1 = W+D+E (nose left ~10 o'clock)
};

// Distance to destination within which native AI brakes cleanly onto the bay/pod.
inline constexpr float kStopDistance = 35.0f;

inline bool Finite3(float x, float y, float z) {
    return std::isfinite(x) && std::isfinite(y) && std::isfinite(z);
}

inline bool EligiblePhysics(const CraftState& s) {
    if(!std::isfinite(s.setAltitude) || !std::isfinite(s.velocForward) ||
       !std::isfinite(s.velocStrafe) || !std::isfinite(s.accelThrust) ||
       !std::isfinite(s.accelJump) || !std::isfinite(s.alphaTrack) ||
       !std::isfinite(s.pitchPitch) || !std::isfinite(s.omegaTurn))
        return false;
    return s.velocForward >= 18.0f &&
           s.velocStrafe >= 8.0f &&
           s.accelJump >= 5.0f &&
           s.setAltitude >= 0.15f && s.setAltitude <= 6.0f &&
           s.pitchPitch >= 0.05f &&
           s.alphaTrack >= 1.0f &&
           s.omegaTurn >= 0.5f &&
           s.accelThrust >= 2.0f;
}

inline Output Compute(const CraftState& s, signed char& sideMemory) {
    Output out;
    if(!EligiblePhysics(s)) return out;
    if(!Finite3(s.posX, s.posY, s.posZ) || !Finite3(s.upX, s.upY, s.upZ) ||
       !Finite3(s.frontX, s.frontY, s.frontZ) || !Finite3(s.velX, s.velY, s.velZ) ||
       !Finite3(s.omegaX, s.omegaY, s.omegaZ) ||
       !std::isfinite(s.groundY) || !std::isfinite(s.aheadSlope) || !std::isfinite(s.farSlope) ||
       !std::isfinite(s.goalDirX) || !std::isfinite(s.goalDirZ) || !std::isfinite(s.distToGoal))
        return out;

    if(!(s.distToGoal > kStopDistance)) return out;
    if(s.avoidingObstacle) return out;
    if(s.upY < 0.45f) return out;
    if(s.aheadSlope > 0.45f || s.farSlope > 0.55f) return out;

    const float gLen = std::hypot(s.goalDirX, s.goalDirZ);
    if(!(gLen > 0.001f)) return out;
    const float gx = s.goalDirX / gLen;
    const float gz = s.goalDirZ / gLen;

    const float fLen = std::hypot(s.frontX, s.frontZ);
    if(!(fLen > 0.05f)) return out;
    const float fx = s.frontX / fLen;
    const float fz = s.frontZ / fLen;

    // BZCC right-handed XZ frame: for forward (gx, gz), right is (gz, -gx).
    const float goalRightX = gz;
    const float goalRightZ = -gx;
    const float noseRightOfGoal = fx * goalRightX + fz * goalRightZ;

    const float noseAlongGoal = fx * gx + fz * gz;

    // Choose crab side deterministically with hysteresis:
    //   side = -1 -> strafe LEFT (A), nose angled RIGHT (~2 o'clock)
    //   side = +1 -> strafe RIGHT (D), nose angled LEFT (~10 o'clock)
    // Never flip side mid whip-turn while facing away from the goal.
    signed char side = sideMemory;
    if(side != -1 && side != 1) {
        if(noseAlongGoal > 0.35f && noseRightOfGoal > 0.12f) side = -1;
        else if(noseAlongGoal > 0.35f && noseRightOfGoal < -0.12f) side = 1;
        else side = (s.sideHint > 0) ? 1 : -1;
    } else if(noseAlongGoal > 0.35f) {
        if(side == -1 && noseRightOfGoal < -0.55f) side = 1;
        else if(side == 1 && noseRightOfGoal > 0.55f) side = -1;
    }
    sideMemory = side;

    // Dynamic equilibrium crab angle + closed-loop cross-track velocity trim so
    // net ground track stays straight along goalDir without sideways drift.
    const float pitchGain = (std::min)(s.pitchPitch + 0.15f, 0.55f);
    const float estVf = s.velocForward +
        (s.accelJump * pitchGain * s.velocForward / (std::max)(s.accelThrust, 10.0f)) * 0.85f;
    const float baseAlpha = (std::clamp)(std::atan2(s.velocStrafe, (std::max)(estVf, 1.0f)), 0.22f, 0.82f);
    const float vLat = s.velX * goalRightX + s.velZ * goalRightZ;
    const float vFwdGoal = s.velX * gx + s.velZ * gz;
    const float trim = (std::clamp)((vLat / (std::max)(vFwdGoal, 18.0f)) * 1.65f, -0.45f, 0.45f);
    const float offset = (std::clamp)(-static_cast<float>(side) * baseAlpha - trim, -0.95f, 0.95f);

    const float cosO = std::cos(offset);
    const float sinO = std::sin(offset);
    const float dx = gx * cosO + goalRightX * sinO;
    const float dz = gz * cosO + goalRightZ * sinO;

    // Signed yaw error: positive means desired nose lies to the RIGHT of current front.
    // BZCC HoverCraft::Simulate uses negative steer to turn right and positive to turn left.
    const float dot = fx * dx + fz * dz;
    const float lat = fz * dx - fx * dz;
    const float err = std::atan2(lat, dot);

    out.active = true;
    out.side = side;
    out.steer = (std::clamp)(-2.8f * err - 0.28f * s.omegaY, -1.0f, 1.0f);

    // Phase A: Craft is still facing away from the retreat path (e.g. just broke
    // off combat). Whip the nose around while immediately translating toward goal.
    if(std::fabs(err) > 1.05f) {
        const float fwdGoal = gx * fx + gz * fz;
        const float latGoal = gx * fz - gz * fx;
        out.throttle = (std::clamp)(fwdGoal * 1.4f, -1.0f, 1.0f);
        out.strafe = (std::clamp)(latGoal * 1.4f, -1.0f, 1.0f);
        out.pitch = 0.0f;
        out.jump = false;
        return out;
    }

    // Phase B: Veteran diagonal strafe-jump nose-down turbo.
    // Ramp strafe to full as yaw aligns with the crab heading so the initial
    // turn-in from straight flight does not push the craft sideways off-track.
    const float strafeScale = (std::clamp)(1.0f - (std::fabs(err) - 0.20f) * 1.5f, 0.25f, 1.0f);
    out.throttle = 1.0f;
    out.strafe = static_cast<float>(side) * strafeScale;

    // Closed-loop nose-down pitch target adapted to terrain slope ahead.
    // BZCC front.y < 0 pitches nose down; omega.x < 0 pitches nose further down.
    const float targetFrontY = (std::clamp)(s.aheadSlope - 0.54f, -0.62f, -0.18f);
    out.pitch = (std::clamp)((targetFrontY - s.frontY) * 4.5f - 0.14f * s.omegaX, -1.0f, 0.35f);

    // Low-skimming jump gate: stays inside strong ground effect so craft does not
    // float sky-high and lose thrust, yielding the signature low hopping turbo.
    const float height = s.posY - s.groundY;
    const float maxHop = (std::max)(s.setAltitude * 2.2f + 1.4f, 3.2f);
    const bool aligned = std::fabs(err) <= 0.65f;
    const bool lowEnough = (height < maxHop) && (s.velY < 4.8f || height < s.setAltitude * 1.5f);
    out.jump = aligned && lowEnough;
    return out;
}

// ---------------------------------------------------------------------------
// Lockstep-safe cross-world managed retreat trip registry.
//
// Populated from world-0 simulation controllers (UnitOrders and CpuTactics) and
// queried across worlds 0, 1, and 2 by handle sequence ID (handle & 0xfffff),
// matching vrv::hover::jetProtected so MPI prediction worlds stay identical.
struct TripGoal {
    std::uint32_t seq = 0;
    float goalX = 0.0f;
    float goalZ = 0.0f;
    bool hasGoal = false;
};

class ManagedTrips {
    std::vector<TripGoal> orders_;
    std::vector<TripGoal> tactics_;

    static void Normalize(std::vector<TripGoal>& list) {
        std::sort(list.begin(), list.end(), [](const TripGoal& a, const TripGoal& b) {
            if(a.seq != b.seq) return a.seq < b.seq;
            return a.hasGoal && !b.hasGoal;
        });
        auto out = list.begin();
        for(auto it = list.begin(); it != list.end(); ++it) {
            if(it->seq == 0) continue;
            if(out != list.begin() && (out - 1)->seq == it->seq) continue;
            *out++ = *it;
        }
        list.erase(out, list.end());
    }

    static const TripGoal* FindIn(const std::vector<TripGoal>& list, std::uint32_t seq) {
        if(list.empty() || seq == 0) return nullptr;
        const auto it = std::lower_bound(list.begin(), list.end(), seq,
            [](const TripGoal& t, std::uint32_t s) { return t.seq < s; });
        return (it != list.end() && it->seq == seq) ? &(*it) : nullptr;
    }

public:
    void SetOrders(std::vector<TripGoal> trips) {
        Normalize(trips);
        orders_.swap(trips);
    }
    void SetTactics(std::vector<TripGoal> trips) {
        Normalize(trips);
        tactics_.swap(trips);
    }
    void ClearOrders() { orders_.clear(); }
    void ClearTactics() { tactics_.clear(); }
    void ClearAll() { orders_.clear(); tactics_.clear(); }

    bool Empty() const { return orders_.empty() && tactics_.empty(); }

    bool Has(int handle) const {
        if(Empty() || handle == 0) return false;
        const std::uint32_t seq = static_cast<std::uint32_t>(handle) & 0xfffffu;
        return FindIn(orders_, seq) != nullptr || FindIn(tactics_, seq) != nullptr;
    }

    bool Lookup(int handle, float& outGoalX, float& outGoalZ, bool& outHasGoal) const {
        if(Empty() || handle == 0) return false;
        const std::uint32_t seq = static_cast<std::uint32_t>(handle) & 0xfffffu;
        const TripGoal* a = FindIn(orders_, seq);
        const TripGoal* b = FindIn(tactics_, seq);
        if(!a && !b) return false;
        const TripGoal* chosen = (a && a->hasGoal) ? a : ((b && b->hasGoal) ? b : (a ? a : b));
        outGoalX = chosen->goalX;
        outGoalZ = chosen->goalZ;
        outHasGoal = chosen->hasGoal;
        return true;
    }
};

inline ManagedTrips managedTrips;

inline void SetOrdersTrips(std::vector<TripGoal> trips) { managedTrips.SetOrders(std::move(trips)); }
inline void SetTacticsTrips(std::vector<TripGoal> trips) { managedTrips.SetTactics(std::move(trips)); }
inline void ClearOrdersTrips() { managedTrips.ClearOrders(); }
inline void ClearTacticsTrips() { managedTrips.ClearTactics(); }
inline void ClearManagedTrips() { managedTrips.ClearAll(); }
inline bool IsManagedRetreat(int handle) { return managedTrips.Has(handle); }
inline bool LookupManagedTrip(int handle, float& outGoalX, float& outGoalZ, bool& outHasGoal) {
    return managedTrips.Lookup(handle, outGoalX, outGoalZ, outHasGoal);
}

} }
