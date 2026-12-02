// Unit, closed-loop BZCC 2.0.185 HoverCraft::Simulate physics, and real x86
// native hook ABI tests for RetreatBoost.h and EngineRetreatBoost.h.
#include "EngineRetreatBoost.h"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <vector>

static int checks = 0;
static void Check(bool ok, const char* label) {
    ++checks;
    if(!ok) {
        std::fprintf(stderr, "FAIL: %s\n", label);
        std::exit(1);
    }
}

namespace {

// Exact BZCC 2.0.185 HoverCraft::Simulate + Physics::Integrate model verified
// against public-2.0.185-live.exe (HoverCraft::Simulate 0x15db65,
// Physics::Integrate 0xf886e, BuildMatrixFromEuler 0x21e55e).
struct CraftProfile {
    const char* name;
    float setAltitude;
    float accelDragStop;
    float alphaTrack;
    float alphaDamp;
    float pitchPitch;
    float pitchThrust;
    float rollStrafe;
    float rollSteer;
    float velocForward;
    float velocReverse;
    float velocStrafe;
    float accelThrust;
    float omegaSpin;
    float omegaTurn;
    float alphaSteer;
    float accelJump;
    float minSpeedRatio;
};

struct Vec3 { float x, y, z; };

static Vec3 Cross(Vec3 a, Vec3 b) {
    return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x};
}
static float Dot(Vec3 a, Vec3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
static Vec3 Normalize(Vec3 v) {
    const float n = std::sqrt(Dot(v, v));
    return n > 1e-6f ? Vec3{v.x / n, v.y / n, v.z / n} : Vec3{0, 1, 0};
}

struct SimCraft {
    Vec3 right{1, 0, 0}, up{0, 1, 0}, front{0, 0, 1};
    Vec3 pos{0, 2, 0}, vel{0, 0, 0}, omega{0, 0, 0};

    void Step(const CraftProfile& p, float steer, float pitch, float strafe, float throttle, bool jump,
        float groundY, float dt) {
        const float h = (std::max)(0.0f, pos.y - groundY);
        const float ratio = h / p.setAltitude;
        const float ge = (ratio <= 1.0f) ? 1.0f : (1.0f / (1.0f + 0.25f * (ratio - 1.0f) * (ratio - 1.0f)));

        // Exact BZCC 2.0.185 1.3 suspension spring + damper (HoverCraft::Simulate).
        const float g = 12.5f;
        const float susp = g - (ratio - 1.0f) * 50.0f - vel.y * 8.0f;
        Vec3 acc{0.0f, -g + (susp > 0.0f ? susp : 0.0f), 0.0f};

        // Separate, unclamped forward and strafe targets (0x15db65).
        const float vFwd = Dot(vel, front);
        const float vLat = Dot(vel, right);
        const float targetFwd = (throttle >= 0.0f) ? (throttle * p.velocForward) : (throttle * p.velocReverse);
        const float targetLat = strafe * p.velocStrafe;
        const float dvf = targetFwd - vFwd;
        const float dvr = targetLat - vLat;

        const float kThr = (p.accelThrust / p.velocForward) * (0.25f + 0.75f * ge);
        const float kDrag = (5.0f * ge) / std::sqrt(dvf * dvf + dvr * dvr + 1e-4f);
        const float ctrlMag = (std::max)(std::fabs(throttle), std::fabs(strafe));
        const float kEff = (std::min)(kDrag + (kThr - kDrag) * ctrlMag, 1.0f / dt);
        const float aFwd = kEff * dvf;
        const float aLat = kEff * dvr;

        float tx = front.x * aFwd + right.x * aLat;
        float ty = front.y * aFwd + right.y * aLat;
        float tz = front.z * aFwd + right.z * aLat;
        if(ty < 0.0f) ty -= ty * ge * 0.5f;
        acc.x += tx; acc.y += ty; acc.z += tz;

        // Uncapped jump thruster along craft.up scaled by groundEffect.
        if(jump) {
            const float aj = p.accelJump * ge;
            acc.x += up.x * aj;
            acc.y += up.y * aj;
            acc.z += up.z * aj;
        }

        // Exact HoverCraft::Simulate rotational torques.
        const float alphaX = -p.alphaDamp * omega.x - front.y * p.alphaTrack * ge
            + (p.pitchPitch * p.alphaTrack) * pitch
            - (p.pitchThrust * p.alphaTrack * ge) * throttle;
        const float alphaY = p.alphaSteer * (std::clamp)(steer - omega.y / p.omegaTurn, -1.0f, 1.0f);
        const float alphaZ = -p.alphaDamp * omega.z + right.y * p.alphaTrack * ge
            + (p.rollStrafe * p.alphaTrack * ge) * strafe
            - (p.rollSteer * p.alphaTrack * ge) * steer;

        vel.x += acc.x * dt; vel.y += acc.y * dt; vel.z += acc.z * dt;
        pos.x += vel.x * dt; pos.y += vel.y * dt; pos.z += vel.z * dt;
        omega.x += alphaX * dt; omega.y += alphaY * dt; omega.z += alphaZ * dt;
        if(pos.y < groundY + 0.2f) {
            pos.y = groundY + 0.2f;
            if(vel.y < 0.0f) vel.y = 0.0f;
        }

        // Exact BuildMatrixFromEuler(-omega*dt) rigid-body update.
        const float yawStep = -omega.y * dt;
        const float pitchStep = omega.x * dt;
        const float rollStep = -omega.z * dt;
        Vec3 newFront = Normalize({
            front.x + right.x * yawStep + up.x * pitchStep,
            front.y + right.y * yawStep + up.y * pitchStep,
            front.z + right.z * yawStep + up.z * pitchStep
        });
        Vec3 newRight = Normalize({
            right.x - front.x * yawStep + up.x * rollStep,
            right.y - front.y * yawStep + up.y * rollStep,
            right.z - front.z * yawStep + up.z * rollStep
        });
        Vec3 newUp = Normalize(Cross(newFront, newRight));
        newRight = Normalize(Cross(newUp, newFront));
        front = newFront; right = newRight; up = newUp;
    }
};

struct SimSummary {
    float avgSpeed = 0.0f;
    float peakSpeed = 0.0f;
    float maxHeight = 0.0f;
    float maxCrossDrift = 0.0f;
    float progress = 0.0f;
};

template<class FloorFn>
static SimSummary RunBoostSim(const CraftProfile& p, float initYawRad, int sideHint, FloorFn floorFn, int steadyStart = 60) {
    SimCraft c;
    c.front = {std::sin(initYawRad), 0.0f, std::cos(initYawRad)};
    c.right = {std::cos(initYawRad), 0.0f, -std::sin(initYawRad)};
    c.up = {0.0f, 1.0f, 0.0f};
    c.pos = {0.0f, floorFn(0.0f, 0.0f) + p.setAltitude, 0.0f};

    signed char sideMem = 0;
    const float dt = 0.05f;
    const float goalX = 0.0f, goalZ = 1000.0f;
    SimSummary out;
    double speedSum = 0.0;
    int speedSamples = 0;

    for(int step = 0; step < 180; ++step) {
        const float gy = floorFn(c.pos.x, c.pos.z);
        const float dx = goalX - c.pos.x;
        const float dz = goalZ - c.pos.z;
        const float dist = std::hypot(dx, dz);
        const float gx = dx / dist, gz = dz / dist;

        vrv::retreatboost::CraftState st;
        st.posX = c.pos.x; st.posY = c.pos.y; st.posZ = c.pos.z;
        st.rightX = c.right.x; st.rightY = c.right.y; st.rightZ = c.right.z;
        st.upX = c.up.x; st.upY = c.up.y; st.upZ = c.up.z;
        st.frontX = c.front.x; st.frontY = c.front.y; st.frontZ = c.front.z;
        st.velX = c.vel.x; st.velY = c.vel.y; st.velZ = c.vel.z;
        st.omegaX = c.omega.x; st.omegaY = c.omega.y; st.omegaZ = c.omega.z;
        st.setAltitude = p.setAltitude;
        st.velocForward = p.velocForward;
        st.velocStrafe = p.velocStrafe;
        st.accelThrust = p.accelThrust;
        st.accelJump = p.accelJump;
        st.alphaTrack = p.alphaTrack;
        st.pitchPitch = p.pitchPitch;
        st.omegaTurn = p.omegaTurn;
        st.groundY = gy;
        st.aheadSlope = (floorFn(c.pos.x + gx * 22.0f, c.pos.z + gz * 22.0f) - gy) / 22.0f;
        st.farSlope = (floorFn(c.pos.x + gx * 45.0f, c.pos.z + gz * 45.0f) - gy) / 45.0f;
        st.goalDirX = gx; st.goalDirZ = gz;
        st.distToGoal = dist;
        st.avoidingObstacle = false;
        st.sideHint = sideHint;

        const auto ctrl = vrv::retreatboost::Compute(st, sideMem);
        Check(ctrl.active, "retreat boost remains active throughout open-ground run");
        c.Step(p, ctrl.steer, ctrl.pitch, ctrl.strafe, ctrl.throttle, ctrl.jump, gy, dt);

        const float h = c.pos.y - floorFn(c.pos.x, c.pos.z);
        if(h > out.maxHeight) out.maxHeight = h;
        const float drift = std::fabs(c.pos.x);
        if(drift > out.maxCrossDrift) out.maxCrossDrift = drift;
        const float spd = std::hypot(c.vel.x, c.vel.z);
        if(spd > out.peakSpeed) out.peakSpeed = spd;
        if(step >= steadyStart) { // steady state after acceleration / whip-turn
            speedSum += spd;
            ++speedSamples;
        }
    }
    out.avgSpeed = static_cast<float>(speedSum / speedSamples);
    out.progress = c.pos.z;
    return out;
}

// --- Native x86 hook ABI test harness ---
static int gWorld = 0;
static bool gQueryRetreating = true;
static bool gAllowMorphed = false;
static bool gHasGoal = true;
static float gGoalX = 0.0f, gGoalZ = 400.0f;
static int gLogCalls = 0;
static signed char gLoggedSide = 0;

static int FixtureWorld() { return gWorld; }
static void FixtureLog(int, signed char side, float) { ++gLogCalls; gLoggedSide = side; }
static bool FixtureQuery(int handle, int deployState, float, float, bool, float, float,
    vrv::retreatboost::QueryResult& out) {
    if(!gQueryRetreating) return false;
    if(deployState == 2 && !gAllowMorphed) return false;
    float gx = gGoalX, gz = gGoalZ;
    bool has = gHasGoal;
    if(vrv::retreatboost::LookupManagedTrip(handle, gx, gz, has)) {
        out.hasGoal = has;
        out.goalX = gx;
        out.goalZ = gz;
    } else {
        out.hasGoal = gHasGoal;
        out.goalX = gGoalX;
        out.goalZ = gGoalZ;
    }
    out.retreating = true;
    out.groundY = 0.0f;
    out.aheadSlope = 0.0f;
    out.farSlope = 0.0f;
    out.terrainReady = true;
    return true;
}

// Invokes the synthetic patched MoveRva (0xe5671) with esi = task, verifying
// callee-saved registers and XMM0 survive EventHook intact.
static std::uint32_t RunMoveStub(unsigned char* entry, void* task) {
    std::uint32_t ediOut = 0;
    float xmmBefore = 123.5f, xmmAfter = 0.0f;
    __asm {
        push ebx
        push esi
        push edi
        movss xmm0, xmmBefore
        mov esi, task
        mov eax, entry
        call eax
        mov ediOut, edi
        movss xmmAfter, xmm0
        pop edi
        pop esi
        pop ebx
    }
    Check(xmmAfter == xmmBefore, "MoveHook preserves XMM0 across native EventHook");
    return ediOut;
}

// Invokes the synthetic patched SimRva (0x15dbef) with esi = craft, edi = cls,
// [ebp+8] = simTime, verifying original `or [esi+0xfc], 5` and XMM0 survive.
static void __cdecl RunSimStub(void* simTime, unsigned char* entry, void* craft, void* cls) {
    (void)simTime; // accessed at [ebp+8] by OnSim!
    float xmmBefore = -77.25f, xmmAfter = 0.0f;
    __asm {
        push ebx
        push esi
        push edi
        movss xmm0, xmmBefore
        mov esi, craft
        mov edi, cls
        mov eax, entry
        call eax
        movss xmmAfter, xmm0
        pop edi
        pop esi
        pop ebx
    }
    Check(xmmAfter == xmmBefore, "SimHook preserves XMM0 across native EventHook");
}

static bool VerifyLiveExeBytes(const char* exePath) {
    std::ifstream in(exePath, std::ios::binary);
    if(!in) return false;
    std::vector<unsigned char> data((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
    if(data.size() < 0x1000) return false;
    const auto* dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(data.data());
    const auto* nt = reinterpret_cast<const IMAGE_NT_HEADERS32*>(data.data() + dos->e_lfanew);
    const auto* sec = IMAGE_FIRST_SECTION(nt);
    const auto rvaToOff = [&](DWORD rva) -> size_t {
        for(WORD i = 0; i < nt->FileHeader.NumberOfSections; ++i) {
            const DWORD va = sec[i].VirtualAddress;
            const DWORD sz = (std::max)(sec[i].Misc.VirtualSize, sec[i].SizeOfRawData);
            if(rva >= va && rva < va + sz)
                return static_cast<size_t>(sec[i].PointerToRawData + (rva - va));
        }
        return 0;
    };
    const size_t moveOff = rvaToOff(vrv::retreatboost::MoveRva);
    const size_t simOff = rvaToOff(vrv::retreatboost::SimRva);
    if(!moveOff || !simOff) return false;
    Check(std::memcmp(data.data() + moveOff, vrv::retreatboost::MoveBytes, sizeof(vrv::retreatboost::MoveBytes)) == 0,
        "MoveBytes match public-2.0.185-live.exe byte-for-byte at RVA 0xe5671");
    Check(std::memcmp(data.data() + simOff, vrv::retreatboost::SimBytes, sizeof(vrv::retreatboost::SimBytes)) == 0,
        "SimBytes match public-2.0.185-live.exe byte-for-byte at RVA 0x15dbef");
    return true;
}

} // namespace

int main(int argc, char** argv) {
    // -----------------------------------------------------------------------
    // Part A: Pure math & safety gate verification
    // -----------------------------------------------------------------------
    {
        vrv::retreatboost::CraftState s;
        s.posY = 2.0f; s.groundY = 0.0f;
        s.goalDirX = 0.0f; s.goalDirZ = 1.0f;
        s.distToGoal = 200.0f;
        signed char mem = 0;

        Check(vrv::retreatboost::EligiblePhysics(s), "standard scout physics is eligible");

        auto bad = s; bad.velocForward = 12.0f;
        Check(!vrv::retreatboost::EligiblePhysics(bad), "slow craft (<18 m/s) rejected");
        bad = s; bad.velocStrafe = 4.0f;
        Check(!vrv::retreatboost::EligiblePhysics(bad), "weak strafe craft (<8 m/s) rejected");
        bad = s; bad.accelJump = 0.0f;
        Check(!vrv::retreatboost::EligiblePhysics(bad), "no-jump craft rejected");
        bad = s; bad.setAltitude = 12.0f;
        Check(!vrv::retreatboost::EligiblePhysics(bad), "high-altitude Hover Ace (>6 m) waits until descended");
        bad = s; bad.velocForward = NAN;
        Check(!vrv::retreatboost::EligiblePhysics(bad), "non-finite physics rejected");

        auto nearGoal = s; nearGoal.distToGoal = 35.0f;
        Check(!vrv::retreatboost::Compute(nearGoal, mem).active, "stops boosting within 35 m of bay/pod");
        nearGoal.distToGoal = 35.1f;
        Check(vrv::retreatboost::Compute(nearGoal, mem).active, "engages beyond 35 m");

        auto obs = s; obs.avoidingObstacle = true;
        Check(!vrv::retreatboost::Compute(obs, mem).active, "yields to native obstacle avoidance");
        auto flipped = s; flipped.upY = 0.3f;
        Check(!vrv::retreatboost::Compute(flipped, mem).active, "yields when craft is flipped/tumbling");
        auto cliff = s; cliff.aheadSlope = 0.50f;
        Check(!vrv::retreatboost::Compute(cliff, mem).active, "yields on steep cliff ahead");
        auto farCliff = s; farCliff.farSlope = 0.60f;
        Check(!vrv::retreatboost::Compute(farCliff, mem).active, "yields on steep far cliff");

        // Side selection + hysteresis: nose angled right chooses W+A+E (side -1).
        mem = 0;
        auto rightAngled = s;
        rightAngled.frontX = 0.5f; rightAngled.frontZ = 0.866f;
        auto o1 = vrv::retreatboost::Compute(rightAngled, mem);
        Check(o1.active && o1.side == -1 && o1.strafe == -1.0f && o1.throttle == 1.0f && o1.pitch < 0.0f && o1.jump,
            "nose angled right selects W+A+E (2 o'clock) with nose-down pitch and jump");
        // Small jitter left does not wag side memory.
        auto slightLeft = s; slightLeft.frontX = -0.25f; slightLeft.frontZ = 0.968f;
        auto o2 = vrv::retreatboost::Compute(slightLeft, mem);
        Check(o2.active && o2.side == -1, "hysteresis prevents side wagging across small yaw jitter");
        // Large swing left flips cleanly to W+D+E (side +1).
        auto farLeft = s; farLeft.frontX = -0.7f; farLeft.frontZ = 0.714f;
        auto o3 = vrv::retreatboost::Compute(farLeft, mem);
        Check(o3.active && o3.side == 1 && o3.strafe > 0.5f, "large left yaw cleanly switches to W+D+E (10 o'clock)");

        // Rapid whip-turn when facing 180 deg away from goal: reverses immediately, no jump/pitch.
        mem = 0;
        auto facingAway = s; facingAway.frontX = 0.0f; facingAway.frontZ = -1.0f;
        auto oWhip = vrv::retreatboost::Compute(facingAway, mem);
        Check(oWhip.active && oWhip.throttle < -0.5f && oWhip.pitch == 0.0f && !oWhip.jump && std::fabs(oWhip.steer) > 0.9f,
            "facing away executes whip-turn while reversing toward retreat goal with no jump");

        // Jump gating when high above maxHop or climbing fast.
        mem = -1;
        auto highHop = s; highHop.frontX = 0.5f; highHop.frontZ = 0.866f; highHop.posY = 8.0f;
        Check(!vrv::retreatboost::Compute(highHop, mem).jump, "jump pulses off above maxHop to stay in ground effect");
        auto fastClimb = s; fastClimb.frontX = 0.5f; fastClimb.frontZ = 0.866f; fastClimb.posY = 4.0f; fastClimb.velY = 6.0f;
        Check(!vrv::retreatboost::Compute(fastClimb, mem).jump, "jump pulses off when rising fast above 1.5x setAltitude");

        // Cross-track trim: drifting right pushes steer left (more positive).
        mem = -1;
        auto driftZero = s; driftZero.frontX = 0.45f; driftZero.frontZ = 0.893f;
        auto driftRight = driftZero; driftRight.velX = 12.0f;
        Check(vrv::retreatboost::Compute(driftRight, mem).steer > vrv::retreatboost::Compute(driftZero, mem).steer,
            "rightward drift trims nose left to keep ground track straight");
    }

    // ManagedTrips independence & cross-world sequence matching.
    {
        vrv::retreatboost::ClearManagedTrips();
        vrv::retreatboost::SetOrdersTrips({{0x42u, 100.0f, 200.0f, true}});
        vrv::retreatboost::SetTacticsTrips({{0x77u, -50.0f, 300.0f, true}});
        Check(vrv::retreatboost::IsManagedRetreat(0x00100042), "Orders trip matches prediction-world handle by sequence");
        Check(vrv::retreatboost::IsManagedRetreat(0x00200077), "Tactics trip matches prediction-world handle by sequence");
        vrv::retreatboost::SetOrdersTrips({});
        Check(!vrv::retreatboost::IsManagedRetreat(0x42) && vrv::retreatboost::IsManagedRetreat(0x77),
            "clearing Orders trips preserves Tactics trips");
        float gx = 0.0f, gz = 0.0f; bool has = false;
        Check(vrv::retreatboost::LookupManagedTrip(0x77, gx, gz, has) && has && gx == -50.0f && gz == 300.0f,
            "LookupManagedTrip returns stored goal coordinates");
        vrv::retreatboost::ClearManagedTrips();
        Check(!vrv::retreatboost::IsManagedRetreat(0x77), "ClearManagedTrips empties both registries");
    }

    // -----------------------------------------------------------------------
    // Part B: Closed-loop HoverCraft::Simulate physics verification
    // -----------------------------------------------------------------------
    {
        const CraftProfile profiles[] = {
            {"ivscout", 1.0f, 15.0f, 21.0f, 8.0f, 0.25f, 0.05f, 0.10f, 0.10f, 40.0f, 20.0f, 20.0f, 25.0f, 3.5f, 3.5f, 5.5f, 18.0f, 1.30f},
            {"ivtank",  1.0f, 10.0f, 20.0f, 7.0f, 0.25f, 0.10f, 0.10f, 0.10f, 28.5f, 18.0f, 16.0f, 24.0f, 2.5f, 2.5f, 4.5f, 15.0f, 1.30f},
            {"ivmbike", 1.0f, 12.0f, 25.0f, 8.0f, 0.25f, 0.20f, 0.15f, 0.15f, 35.0f, 18.0f, 25.0f, 50.0f, 4.0f, 4.0f, 6.0f, 25.0f, 1.35f},
            {"fvsent",  1.0f, 15.0f, 20.0f, 7.0f, 0.20f, 0.10f, 0.10f, 0.10f, 35.0f, 20.0f, 25.0f, 25.0f, 3.5f, 3.5f, 5.0f, 15.0f, 1.33f},
            {"vsr_sct", 1.5f, 15.0f, 22.0f, 8.0f, 0.35f, 0.10f, 0.15f, 0.12f, 40.0f, 25.0f, 28.0f, 30.0f, 3.5f, 3.5f, 5.5f, 25.0f, 1.42f},
        };
        const auto flat = [](float, float) { return 0.0f; };
        const auto hills = [](float, float z) { return 4.0f * std::sin(z * 0.025f); };

        for(const auto& p : profiles) {
            const auto runA = RunBoostSim(p, 0.0f, -1, flat); // W+A+E (2 o'clock)
            const auto runD = RunBoostSim(p, 0.0f, +1, flat); // W+D+E (10 o'clock)
            const float ratioA = runA.avgSpeed / p.velocForward;
            const float ratioD = runD.avgSpeed / p.velocForward;
            std::printf("  %-8s W+A+E: %.1f m/s (%.0f%%, peak %.1f, maxH %.2fm, drift %.2fm) | W+D+E: %.1f m/s (%.0f%%, drift %.2fm)\n",
                p.name, runA.avgSpeed, ratioA * 100.0f, runA.peakSpeed, runA.maxHeight, runA.maxCrossDrift,
                runD.avgSpeed, ratioD * 100.0f, runD.maxCrossDrift);
            Check(ratioA >= p.minSpeedRatio && ratioD >= p.minSpeedRatio,
                "W+A+E and W+D+E both exceed veteran turbo speed target over straight W");
            Check(runA.maxHeight < p.setAltitude * 3.0f + 3.0f,
                "craft stays in low-skimming ground effect rather than floating sky-high");
            Check(runA.maxCrossDrift < 16.0f && runD.maxCrossDrift < 16.0f,
                "closed-loop cross-track trim keeps ground track tightly aligned");

            // 180-degree whip-turn from facing enemy -> retreat turbo.
            const auto whip = RunBoostSim(p, 3.14159f, -1, flat, 100);
            std::printf("           whip: %.1f m/s (%.0f%%, peak %.1f, progress %.0fm)\n",
                whip.avgSpeed, 100.0f * whip.avgSpeed / p.velocForward, whip.peakSpeed, whip.progress);
            Check(whip.avgSpeed / p.velocForward >= p.minSpeedRatio - 0.02f && whip.progress > 200.0f,
                "180-deg whip-turn reaches full veteran retreat turbo speed");

            // Rolling hills adaptation.
            const auto hill = RunBoostSim(p, 0.0f, -1, hills);
            std::printf("           hill: %.1f m/s (%.0f%%, maxH %.2fm, drift %.2fm)\n",
                hill.avgSpeed, 100.0f * hill.avgSpeed / p.velocForward, hill.maxHeight, hill.maxCrossDrift);
            Check(hill.avgSpeed / p.velocForward >= 1.25f && hill.maxCrossDrift < 20.0f,
                "slope-aware pitch maintains strong veteran boost across rolling hills");
        }
    }

    // -----------------------------------------------------------------------
    // Part C: Real x86 native hook ABI verification on synthetic 2.0.185 image
    // -----------------------------------------------------------------------
    {
        auto* image = static_cast<unsigned char*>(VirtualAlloc(nullptr, 0x500000, MEM_RESERVE, PAGE_NOACCESS));
        Check(image != nullptr, "reserve synthetic 2.0.185 PE image");
        for(DWORD page : {0U, 0xe5000U, 0x15d000U, 0x4c8000U})
            Check(VirtualAlloc(image + page, 4096, MEM_COMMIT, PAGE_EXECUTE_READWRITE) != nullptr,
                "commit synthetic PE pages");

        auto* dos = reinterpret_cast<IMAGE_DOS_HEADER*>(image);
        dos->e_magic = IMAGE_DOS_SIGNATURE;
        dos->e_lfanew = 0x100;
        auto* nt = reinterpret_cast<IMAGE_NT_HEADERS32*>(image + 0x100);
        nt->Signature = IMAGE_NT_SIGNATURE;
        nt->FileHeader.Machine = IMAGE_FILE_MACHINE_I386;
        nt->FileHeader.TimeDateStamp = vrv::messages::EngineTimestamp;
        nt->OptionalHeader.Magic = IMAGE_NT_OPTIONAL_HDR32_MAGIC;
        nt->OptionalHeader.SizeOfImage = vrv::messages::EngineImageSize;

        // Place exact MoveBytes + ret at 0xe5671 and SimBytes + ret at 0x15dbef.
        std::memcpy(image + vrv::retreatboost::MoveRva, vrv::retreatboost::MoveBytes, sizeof(vrv::retreatboost::MoveBytes));
        image[vrv::retreatboost::MoveRva + sizeof(vrv::retreatboost::MoveBytes)] = 0xc3; // ret
        std::memcpy(image + vrv::retreatboost::SimRva, vrv::retreatboost::SimBytes, sizeof(vrv::retreatboost::SimBytes));
        image[vrv::retreatboost::SimRva + sizeof(vrv::retreatboost::SimBytes)] = 0xc3; // ret

        // Synthetic clock object at ClockPtrRva.
        alignas(16) unsigned char clockObj[0x80]{};
        *reinterpret_cast<unsigned char**>(image + vrv::retreatboost::ClockPtrRva) = clockObj;
        auto& clockTurn = *reinterpret_cast<int*>(clockObj + 0x60);
        clockTurn = 100;

        auto* module = reinterpret_cast<HMODULE>(image);
        Check(vrv::retreatboost::adapter.Install(module, FixtureWorld, FixtureQuery, FixtureLog, true),
            "install EngineRetreatBoost dual hook on synthetic 2.0.185 image");
        Check(vrv::retreatboost::adapter.Active(), "adapter reports Active()");

        // Build synthetic HoverCraft, HoverCraftClass, AiTask, SimTime.
        alignas(16) unsigned char craft[0x900]{};
        alignas(16) unsigned char cls[0x3900]{};
        alignas(16) unsigned char task[0x100]{};
        alignas(16) unsigned char simTime[0x40]{};
        int dummyPilot = 1;

        const auto initCraft = [&]() {
            std::memset(craft, 0, sizeof(craft));
            std::memset(cls, 0, sizeof(cls));
            std::memset(task, 0, sizeof(task));
            std::memset(simTime, 0, sizeof(simTime));
            simTime[0x22] = 1;

            auto* mat = reinterpret_cast<float*>(craft + 0x50);
            mat[0] = 0.866f; mat[1] = 0.0f; mat[2] = -0.5f;  // right
            mat[4] = 0.0f;   mat[5] = 1.0f; mat[6] = 0.0f;   // up
            mat[8] = 0.5f;   mat[9] = 0.0f; mat[10] = 0.866f; // front (angled right ~30 deg)
            mat[12] = 0.0f;  mat[13] = 2.0f; mat[14] = 0.0f; // posit

            *reinterpret_cast<int*>(craft + 0x2e0) = 0x00000055; // handle
            *reinterpret_cast<std::uint32_t*>(craft + 0x2e8) = 0x00000002u; // AI team 2, alive
            *reinterpret_cast<std::uint32_t*>(craft + 0x2ec) = 1u; // Craft (not Person=2)
            *reinterpret_cast<unsigned char**>(craft + 0x478) = cls;
            *reinterpret_cast<void**>(craft + 0x47c) = &dummyPilot;
            *reinterpret_cast<int*>(craft + 0x590) = 0; // undeployed

            *reinterpret_cast<float*>(craft + 0x850) = 2.0f;  // setAltitude
            *reinterpret_cast<float*>(craft + 0x858) = 20.0f; // alphaTrack
            *reinterpret_cast<float*>(craft + 0x860) = 0.25f; // pitchPitch
            *reinterpret_cast<float*>(craft + 0x874) = 35.0f; // velocForward
            *reinterpret_cast<float*>(craft + 0x87c) = 20.0f; // velocStrafe
            *reinterpret_cast<float*>(craft + 0x880) = 25.0f; // accelThrust
            *reinterpret_cast<float*>(craft + 0x88c) = 2.0f;  // omegaTurn
            *reinterpret_cast<float*>(craft + 0x894) = 15.0f; // accelJump

            // Native AI baseline controls (straight W).
            *reinterpret_cast<float*>(craft + 0x710) = 0.0f;
            *reinterpret_cast<float*>(craft + 0x714) = 0.0f;
            *reinterpret_cast<float*>(craft + 0x718) = 0.0f;
            *reinterpret_cast<float*>(craft + 0x71c) = 0.5f;
            craft[0x720] = 0;

            *reinterpret_cast<unsigned char**>(task + 0x14) = craft;
            *reinterpret_cast<float*>(task + 0x40) = 0.0f;   // desiredDir.x
            *reinterpret_cast<float*>(task + 0x48) = 1.0f;   // desiredDir.z
            *reinterpret_cast<float*>(task + 0x4c) = 0.0f;   // deltaPos.x
            *reinterpret_cast<float*>(task + 0x54) = 300.0f; // deltaPos.z
        };

        // 1. Retreating AI hovercraft receives veteran W+A+E + nose-down controls.
        initCraft();
        gWorld = 0; gQueryRetreating = true; gAllowMorphed = false; gHasGoal = true; gLogCalls = 0;
        const std::uint32_t ediVal = RunMoveStub(image + vrv::retreatboost::MoveRva, task);
        Check(ediVal == reinterpret_cast<std::uintptr_t>(craft), "original MoveBytes `mov edi, [esi+14h]` executed");
        RunSimStub(simTime, image + vrv::retreatboost::SimRva, craft, cls);
        Check((*reinterpret_cast<std::uint32_t*>(craft + 0xfc) & 5u) == 5u,
            "original SimBytes `or [esi+0xfc], 5` executed");
        Check(*reinterpret_cast<float*>(craft + 0x71c) == 1.0f &&
              *reinterpret_cast<float*>(craft + 0x718) == -1.0f &&
              *reinterpret_cast<float*>(craft + 0x714) < -0.5f &&
              craft[0x720] == 1u,
            "SimHook injects W+A+E+nose-down controls onto retreating AI hovercraft");
        Check(gLogCalls == 1 && gLoggedSide == -1, "first activation logs once in world 0");

        // Second call for same unit does not spam log.
        RunSimStub(simTime, image + vrv::retreatboost::SimRva, craft, cls);
        Check(gLogCalls == 1, "subsequent ticks do not spam activation log");

        // 2. Prediction world 1 inherits world 0's pathfinder hint seamlessly.
        *reinterpret_cast<float*>(craft + 0x71c) = 0.2f;
        craft[0x720] = 0;
        gWorld = 1;
        *reinterpret_cast<int*>(craft + 0x2e0) = 0x00100055; // world-1 handle, same seq 0x55
        RunSimStub(simTime, image + vrv::retreatboost::SimRva, craft, cls);
        Check(*reinterpret_cast<float*>(craft + 0x71c) == 1.0f && craft[0x720] == 1u,
            "MPI prediction world 1 inherits world 0 pathfinder hint by craft sequence");
        gWorld = 0;

        // 3. Strong AvoidObstacles repulsion pauses boost and preserves native controls.
        initCraft();
        *reinterpret_cast<float*>(task + 0x88) = 0.8f; // avoidSq = 0.64 > 0.36
        RunMoveStub(image + vrv::retreatboost::MoveRva, task);
        RunSimStub(simTime, image + vrv::retreatboost::SimRva, craft, cls);
        Check(*reinterpret_cast<float*>(craft + 0x71c) == 0.5f && craft[0x720] == 0u,
            "strong AvoidObstacles repulsion preserves native AI controls");

        // 4. Reverse/braking deltaPos opposite desiredDir pauses boost.
        initCraft();
        *reinterpret_cast<float*>(task + 0x54) = -50.0f;
        RunMoveStub(image + vrv::retreatboost::MoveRva, task);
        RunSimStub(simTime, image + vrv::retreatboost::SimRva, craft, cls);
        Check(*reinterpret_cast<float*>(craft + 0x71c) == 0.5f && craft[0x720] == 0u,
            "braking/reversing AI move preserves native AI controls");

        // 5. Player craft, dead craft, unpiloted, frozen, bomber, steer-swap, inactive simTime all untouched.
        const auto checkUntouched = [&](const char* why, auto mutate) {
            initCraft();
            mutate();
            RunMoveStub(image + vrv::retreatboost::MoveRva, task);
            RunSimStub(simTime, image + vrv::retreatboost::SimRva, craft, cls);
            Check(*reinterpret_cast<float*>(craft + 0x71c) == 0.5f && craft[0x720] == 0u, why);
        };
        checkUntouched("player craft untouched", [&]() { *reinterpret_cast<std::uint32_t*>(craft + 0x2e8) |= 0x40u; });
        checkUntouched("dead craft untouched", [&]() { *reinterpret_cast<std::uint32_t*>(craft + 0x2e8) |= 0x400u; });
        checkUntouched("unpiloted craft untouched", [&]() { *reinterpret_cast<void**>(craft + 0x47c) = nullptr; });
        checkUntouched("frozen controls untouched", [&]() { *reinterpret_cast<std::uint32_t*>(craft + 0x46c) |= 2u; });
        checkUntouched("flying bomber untouched", [&]() { cls[0x38ad] = 1; });
        checkUntouched("steer-swap non-strafing craft untouched", [&]() { *reinterpret_cast<int*>(cls + 0x18) = 2; });
        checkUntouched("inactive SimTime untouched", [&]() { simTime[0x22] = 0; });
        checkUntouched("deployed turret (deployState 2 rejected) untouched", [&]() {
            gAllowMorphed = false;
            *reinterpret_cast<int*>(craft + 0x590) = 2;
        });

        // 6. Morphed Scion CLASS_MORPHTANK (deployState 2 accepted) DOES get boost!
        initCraft();
        gAllowMorphed = true;
        *reinterpret_cast<int*>(craft + 0x590) = 2;
        RunMoveStub(image + vrv::retreatboost::MoveRva, task);
        RunSimStub(simTime, image + vrv::retreatboost::SimRva, craft, cls);
        Check(*reinterpret_cast<float*>(craft + 0x71c) == 1.0f && craft[0x720] == 1u,
            "morphed CLASS_MORPHTANK receives veteran retreat boost");

        // 7. Turn rewind clears stale move hints so stale directions cannot survive reload/rewind.
        clockTurn = 50; // rewind < 100
        *reinterpret_cast<float*>(craft + 0x71c) = 0.5f;
        craft[0x720] = 0;
        RunSimStub(simTime, image + vrv::retreatboost::SimRva, craft, cls);
        Check(*reinterpret_cast<float*>(craft + 0x71c) == 0.5f && craft[0x720] == 0u,
            "turn rewind clears stale pathfinder hints");

        // 8. Remove restores exact original bytes at both hook sites.
        Check(vrv::retreatboost::adapter.Remove(), "adapter.Remove() succeeds");
        Check(!vrv::retreatboost::adapter.Active(), "adapter reports inactive after Remove()");
        Check(std::memcmp(image + vrv::retreatboost::MoveRva, vrv::retreatboost::MoveBytes,
                  sizeof(vrv::retreatboost::MoveBytes)) == 0,
            "MoveRva bytes restored cleanly");
        Check(std::memcmp(image + vrv::retreatboost::SimRva, vrv::retreatboost::SimBytes,
                  sizeof(vrv::retreatboost::SimBytes)) == 0,
            "SimRva bytes restored cleanly");

        VirtualFree(image, 0, MEM_RELEASE);
    }

    // -----------------------------------------------------------------------
    // Part D: Optional byte-exact verification against public-2.0.185-live.exe
    // -----------------------------------------------------------------------
    if(argc > 1 && argv[1] && argv[1][0]) {
        Check(VerifyLiveExeBytes(argv[1]), "verified MoveRva and SimRva bytes against public-2.0.185-live.exe");
    }

    std::printf("PASS: %d AI veteran retreat boost math, physics, and x86 native hook checks.\n", checks);
    return 0;
}
