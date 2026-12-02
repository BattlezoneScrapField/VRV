#pragma once
// Public BZCC 2.0.185 native hooks for AI veteran retreat boost.
//
// Two verified ASLR-free instruction boundaries (zero overlap with ApiSites):
//   1. AiTask::ApplyMoveControls (RVA 0xe5671, 10 bytes):
//      Observes each craft's obstacle-avoided desiredDir ([esi+0x40..0x48]),
//      waypoint deltaPos ([esi+0x4c..0x54]), and AvoidObstacles repulsion vector
//      ([esi+0x88..0x90]) into a lockstep-safe per-world fixed-size cache.
//   2. HoverCraft::Simulate (RVA 0x15dbef, 7 bytes):
//      Runs right after the frozen-control check and before HoverCraft::Simulate
//      reads steer/pitch/strafe/throttle/jump ([esi+0x710..0x720]). Injects
//      RetreatBoost::Compute controls for retreating AI hovercraft only.
//
// Preserves full x86 integer, flag, x87, XMM, and MXCSR state via EventHook.

#include "EngineEvents.h"
#include "RetreatBoost.h"
#include <cmath>
#include <cstdint>
#include <cstring>

namespace vrv { namespace retreatboost {

// Public 2.0.185 AiTask::ApplyMoveControls:
//   00EC5671: 8B 7E 14              mov edi, dword ptr [esi+14h]
//   00EC5674: 83 BF EC 02 00 00 02  cmp dword ptr [edi+2ECh], 2
constexpr DWORD MoveRva = 0xe5671;
constexpr unsigned char MoveBytes[] = {0x8b, 0x7e, 0x14, 0x83, 0xbf, 0xec, 0x02, 0x00, 0x00, 0x02};

// Public 2.0.185 HoverCraft::Simulate:
//   00F3DBEF: 83 8E FC 00 00 00 05  or dword ptr [esi+0FCh], 5
constexpr DWORD SimRva = 0x15dbef;
constexpr unsigned char SimBytes[] = {0x83, 0x8e, 0xfc, 0x00, 0x00, 0x00, 0x05};

constexpr DWORD ClockPtrRva = 0x4c8e18;

// Unit-vector AvoidObstacles repulsion squared threshold above which native
// obstacle avoidance retains control (engine's own boolean threshold is 0.01f).
constexpr float kStrongAvoidSq = 0.36f;

struct QueryResult {
    bool retreating = false;
    bool hasGoal = false;
    float goalX = 0.0f;
    float goalZ = 0.0f;
    float groundY = 0.0f;
    float aheadSlope = 0.0f;
    float farSlope = 0.0f;
    bool terrainReady = false;
};

using WorldCallback = int (*)();
using QueryCallback = bool (*)(int handle, int deployState, float posX, float posZ,
    bool hasHintDir, float hintDirX, float hintDirZ, QueryResult& out);
using LogCallback = void (*)(int handle, signed char side, float distToGoal);

class Adapter {
    static constexpr size_t kCacheSize = 1024;
    static constexpr size_t kCacheMask = kCacheSize - 1;
    static constexpr size_t kProbeLen = 8;
    static constexpr size_t kMaxLogged = 64;

    struct MoveSlot {
        std::uint32_t seq = 0;
        int turn = -1;
        float dirX = 0.0f, dirZ = 0.0f;
        float deltaX = 0.0f, deltaZ = 0.0f;
        bool avoiding = false;
        signed char sideMemory = 0;
    };

    struct WorldCache {
        int lastTurn = -1;
        MoveSlot slots[kCacheSize]{};
        void Reset() {
            lastTurn = -1;
            std::memset(slots, 0, sizeof(slots));
            for(auto& s : slots) s.turn = -1;
        }
    };

    engine185::EventHook moveHook_;
    engine185::EventHook simHook_;
    unsigned char* image_ = nullptr;
    WorldCallback worldFn_ = nullptr;
    QueryCallback queryFn_ = nullptr;
    LogCallback logFn_ = nullptr;
    bool liveExe_ = false;
    bool requireMoveHint_ = true;
    mutable const unsigned char* verifiedClock_ = nullptr;
    WorldCache caches_[4]{};
    std::uint32_t loggedSeqs_[kMaxLogged]{};
    size_t loggedCount_ = 0;
    inline static Adapter* owner_ = nullptr;

    void ResetRuntime() {
        for(auto& c : caches_) c.Reset();
        std::memset(loggedSeqs_, 0, sizeof(loggedSeqs_));
        loggedCount_ = 0;
    }

    int Turn() const {
        if(!image_) return -1;
        if(liveExe_) {
            const auto* clock = *reinterpret_cast<const unsigned char* const*>(image_ + ClockPtrRva);
            if(!clock) return -1;
            if(clock == verifiedClock_) return *reinterpret_cast<const int*>(clock + 0x60);
            if(!messages::Readable(clock, 0x64)) return -1;
            verifiedClock_ = clock;
            return *reinterpret_cast<const int*>(clock + 0x60);
        }
        if(!messages::Readable(image_ + ClockPtrRva, 4)) return -1;
        const auto* clock = *reinterpret_cast<const unsigned char* const*>(image_ + ClockPtrRva);
        return (clock && messages::Readable(clock, 0x64)) ? *reinterpret_cast<const int*>(clock + 0x60) : -1;
    }

    void AdvanceWorldTurn(int bucket, int turn) {
        auto& cache = caches_[bucket];
        if(turn >= 0 && cache.lastTurn >= 0 && turn < cache.lastTurn)
            cache.Reset();
        if(turn >= 0) cache.lastTurn = turn;
    }

    MoveSlot* FindSlot(int bucket, std::uint32_t seq) {
        if(seq == 0) return nullptr;
        auto& slots = caches_[bucket].slots;
        const size_t base = seq & kCacheMask;
        for(size_t i = 0; i < kProbeLen; ++i) {
            auto& s = slots[(base + i) & kCacheMask];
            if(s.seq == seq) return &s;
        }
        return nullptr;
    }

    MoveSlot* FindOrAllocSlot(int bucket, std::uint32_t seq, int turn) {
        if(seq == 0) return nullptr;
        auto& slots = caches_[bucket].slots;
        const size_t base = seq & kCacheMask;
        MoveSlot* victim = &slots[base];
        for(size_t i = 0; i < kProbeLen; ++i) {
            auto& s = slots[(base + i) & kCacheMask];
            if(s.seq == seq) return &s;
            if(s.seq == 0) {
                s = MoveSlot{};
                s.seq = seq;
                s.turn = turn;
                return &s;
            }
            if(s.turn < victim->turn) victim = &s;
        }
        *victim = MoveSlot{};
        victim->seq = seq;
        victim->turn = turn;
        return victim;
    }

    void NoteActivation(int world, int handle, signed char side, float distToGoal) {
        if(!logFn_ || world != 0 || loggedCount_ >= kMaxLogged) return;
        const std::uint32_t seq = static_cast<std::uint32_t>(handle) & 0xfffffu;
        for(size_t i = 0; i < loggedCount_; ++i)
            if(loggedSeqs_[i] == seq) return;
        loggedSeqs_[loggedCount_++] = seq;
        logFn_(handle, side, distToGoal);
    }

    static bool IsFresh(const MoveSlot* slot, int turn) {
        if(!slot || slot->seq == 0) return false;
        if(turn < 0 || slot->turn < 0) return true;
        const int age = turn - slot->turn;
        return age >= 0 && age <= 3;
    }

    static void __cdecl OnMove(const engine185::Registers* r) {
        auto* self = owner_;
        if(!self || !self->image_ || !r) return;
        const auto* task = reinterpret_cast<const unsigned char*>(r->esi);
        if(!task || (self->liveExe_ ? (reinterpret_cast<std::uintptr_t>(task) < 0x10000u)
                                    : !messages::Readable(task, 0x94)))
            return;
        const auto* craft = *reinterpret_cast<const unsigned char* const*>(task + 0x14);
        if(!craft || (self->liveExe_ ? (reinterpret_cast<std::uintptr_t>(craft) < 0x10000u)
                                     : !messages::Readable(craft, 0x2f0)))
            return;
        // ClassId 2 is Person (pilot); only record non-person Craft hints.
        if(*reinterpret_cast<const std::uint32_t*>(craft + 0x2ec) == 2u) return;
        const std::uint32_t flags = *reinterpret_cast<const std::uint32_t*>(craft + 0x2e8);
        if(flags & 0xc0u) return; // human player craft

        const int handle = *reinterpret_cast<const int*>(craft + 0x2e0);
        const std::uint32_t seq = static_cast<std::uint32_t>(handle) & 0xfffffu;
        if(seq == 0) return;

        const float dirX = *reinterpret_cast<const float*>(task + 0x40);
        const float dirZ = *reinterpret_cast<const float*>(task + 0x48);
        const float deltaX = *reinterpret_cast<const float*>(task + 0x4c);
        const float deltaZ = *reinterpret_cast<const float*>(task + 0x54);
        const float avoidX = *reinterpret_cast<const float*>(task + 0x88);
        const float avoidZ = *reinterpret_cast<const float*>(task + 0x90);
        if(!std::isfinite(dirX) || !std::isfinite(dirZ) ||
           !std::isfinite(deltaX) || !std::isfinite(deltaZ) ||
           !std::isfinite(avoidX) || !std::isfinite(avoidZ))
            return;

        const int world = self->worldFn_ ? self->worldFn_() : 0;
        const int bucket = world & 3;
        const int turn = self->Turn();
        self->AdvanceWorldTurn(bucket, turn);

        MoveSlot* slot = self->FindOrAllocSlot(bucket, seq, turn);
        if(!slot) return;
        // Reset side memory after an extended idle gap so a new retreat picks cleanly.
        if(turn >= 0 && slot->turn >= 0 && (turn - slot->turn) > 20)
            slot->sideMemory = 0;

        const float forwardDot = deltaX * dirX + deltaZ * dirZ;
        const float avoidSq = avoidX * avoidX + avoidZ * avoidZ;
        slot->turn = turn;
        slot->dirX = dirX;
        slot->dirZ = dirZ;
        slot->deltaX = deltaX;
        slot->deltaZ = deltaZ;
        slot->avoiding = (avoidSq > kStrongAvoidSq) || (forwardDot <= 0.0f);
    }

    static void __cdecl OnSim(const engine185::Registers* r) {
        auto* self = owner_;
        if(!self || !self->image_ || !self->queryFn_ || !r) return;

        auto* craft = reinterpret_cast<unsigned char*>(r->esi);
        const auto* cls = reinterpret_cast<const unsigned char*>(r->edi);
        if(!craft || !cls) return;
        if(self->liveExe_) {
            if(reinterpret_cast<std::uintptr_t>(craft) < 0x10000u ||
               reinterpret_cast<std::uintptr_t>(cls) < 0x10000u)
                return;
        } else {
            if(!messages::Readable(craft, 0x898) || !messages::Readable(cls, 0x38b4))
                return;
        }

        // Verify SimTime active flag ([ebp+8] -> SimTime*, byte +0x22 != 0).
        const auto* frame = reinterpret_cast<const unsigned char*>(r->ebp);
        if(!frame || (!self->liveExe_ && !messages::Readable(frame + 8, 4))) return;
        const auto* simTime = *reinterpret_cast<const unsigned char* const*>(frame + 8);
        if(!simTime || (self->liveExe_ ? (reinterpret_cast<std::uintptr_t>(simTime) < 0x10000u)
                                       : !messages::Readable(simTime, 0x24)))
            return;
        if(simTime[0x22] == 0) return;

        // Sanity: edi must match craft->classPtr (+0x478).
        if(*reinterpret_cast<const unsigned char* const*>(craft + 0x478) != cls) return;

        // Fast native eligibility gates (zero SDK calls for non-candidates):
        //   +0x2e8 & 0xc0  : player craft
        //   +0x2e8 & 0x400 : dead / dying
        //   +0x47c == 0    : unpiloted / empty
        //   +0x46c & 2     : frozen controls
        //   cls+0x38ad     : flying bomber mode
        //   cls+0x18 == 2  : steer-swap non-strafing craft
        const std::uint32_t flags = *reinterpret_cast<const std::uint32_t*>(craft + 0x2e8);
        if((flags & 0xc0u) != 0u || (flags & 0x400u) != 0u) return;
        if(*reinterpret_cast<const void* const*>(craft + 0x47c) == nullptr) return;
        if((*reinterpret_cast<const std::uint32_t*>(craft + 0x46c) & 2u) != 0u) return;
        if(cls[0x38ad] != 0) return;
        if(*reinterpret_cast<const int*>(cls + 0x18) == 2) return;

        const int deployState = *reinterpret_cast<const int*>(craft + 0x590);
        if(deployState != 0 && deployState != 2) return;

        // Populate physics parameters first so ineligible craft exit in nanoseconds.
        CraftState state;
        state.setAltitude  = *reinterpret_cast<const float*>(craft + 0x850);
        state.alphaTrack   = *reinterpret_cast<const float*>(craft + 0x858);
        state.pitchPitch   = *reinterpret_cast<const float*>(craft + 0x860);
        state.velocForward = *reinterpret_cast<const float*>(craft + 0x874);
        state.velocStrafe  = *reinterpret_cast<const float*>(craft + 0x87c);
        state.accelThrust  = *reinterpret_cast<const float*>(craft + 0x880);
        state.omegaTurn    = *reinterpret_cast<const float*>(craft + 0x88c);
        state.accelJump    = *reinterpret_cast<const float*>(craft + 0x894);
        if(!EligiblePhysics(state)) return;

        const int handle = *reinterpret_cast<const int*>(craft + 0x2e0);
        const std::uint32_t seq = static_cast<std::uint32_t>(handle) & 0xfffffu;
        if(handle == 0 || seq == 0) return;

        const int world = self->worldFn_ ? self->worldFn_() : 0;
        const int bucket = world & 3;
        const int turn = self->Turn();
        self->AdvanceWorldTurn(bucket, turn);

        MoveSlot* slot = self->FindSlot(bucket, seq);
        bool freshHint = IsFresh(slot, turn);
        const MoveSlot* dirSource = freshHint ? slot : nullptr;
        if(!dirSource && world != 0) {
            // Prediction worlds 1/2 can fall back to world 0's pathfinder hint
            // for the same craft sequence before their first local AI move tick.
            const MoveSlot* w0 = self->FindSlot(0, seq);
            if(IsFresh(w0, self->caches_[0].lastTurn)) dirSource = w0;
        }
        if(self->requireMoveHint_ && !dirSource) return;

        const auto* mat = reinterpret_cast<const float*>(craft + 0x50);
        state.rightX = mat[0];  state.rightY = mat[1];  state.rightZ = mat[2];
        state.upX    = mat[4];  state.upY    = mat[5];  state.upZ    = mat[6];
        state.frontX = mat[8];  state.frontY = mat[9];  state.frontZ = mat[10];
        state.posX   = mat[12]; state.posY   = mat[13]; state.posZ   = mat[14];

        const bool hasHintDir = dirSource != nullptr &&
            (dirSource->dirX * dirSource->dirX + dirSource->dirZ * dirSource->dirZ) > 1e-6f;
        QueryResult qr{};
        if(!self->queryFn_(handle, deployState, state.posX, state.posZ, hasHintDir,
                hasHintDir ? dirSource->dirX : 0.0f, hasHintDir ? dirSource->dirZ : 0.0f, qr))
            return;
        if(!qr.retreating || !qr.terrainReady) return;

        state.velX   = *reinterpret_cast<const float*>(craft + 0x320);
        state.velY   = *reinterpret_cast<const float*>(craft + 0x324);
        state.velZ   = *reinterpret_cast<const float*>(craft + 0x328);
        state.omegaX = *reinterpret_cast<const float*>(craft + 0x32c);
        state.omegaY = *reinterpret_cast<const float*>(craft + 0x330);
        state.omegaZ = *reinterpret_cast<const float*>(craft + 0x334);

        state.groundY = qr.groundY;
        state.aheadSlope = qr.aheadSlope;
        state.farSlope = qr.farSlope;
        state.avoidingObstacle = dirSource ? dirSource->avoiding : false;
        state.sideHint = (seq & 1u) ? 1 : -1;

        if(hasHintDir) {
            state.goalDirX = dirSource->dirX;
            state.goalDirZ = dirSource->dirZ;
        } else if(qr.hasGoal) {
            state.goalDirX = qr.goalX - state.posX;
            state.goalDirZ = qr.goalZ - state.posZ;
        } else {
            return;
        }

        if(qr.hasGoal) {
            state.distToGoal = std::hypot(qr.goalX - state.posX, qr.goalZ - state.posZ);
        } else if(dirSource) {
            state.distToGoal = std::hypot(dirSource->deltaX, dirSource->deltaZ);
        } else {
            return;
        }

        if(!slot) slot = self->FindOrAllocSlot(bucket, seq, turn);
        signed char localSide = slot ? slot->sideMemory : 0;
        const Output out = Compute(state, localSide);
        if(slot) slot->sideMemory = localSide;
        if(!out.active) return;

        *reinterpret_cast<float*>(craft + 0x710) = out.steer;
        *reinterpret_cast<float*>(craft + 0x714) = out.pitch;
        *reinterpret_cast<float*>(craft + 0x718) = out.strafe;
        *reinterpret_cast<float*>(craft + 0x71c) = out.throttle;
        craft[0x720] = out.jump ? 1u : 0u;

        self->NoteActivation(world, handle, out.side, state.distToGoal);
    }

public:
    bool Install(HMODULE module, WorldCallback worldFn, QueryCallback queryFn,
        LogCallback logFn = nullptr, bool requireMoveHint = true) {
        if(owner_ == this && module && liveExe_ &&
           image_ == reinterpret_cast<unsigned char*>(module) &&
           worldFn_ == worldFn && queryFn_ == queryFn && logFn_ == logFn)
            return true;
        auto* image = messages::VerifiedImage(module);
        if(!image || !queryFn || (owner_ && owner_ != this) || (image_ && image_ != image))
            return false;
        if(!messages::Readable(image + MoveRva, sizeof(MoveBytes)) ||
           std::memcmp(image + MoveRva, MoveBytes, sizeof(MoveBytes)) ||
           !messages::Readable(image + SimRva, sizeof(SimBytes)) ||
           std::memcmp(image + SimRva, SimBytes, sizeof(SimBytes)))
            return false;
        if(!moveHook_.Install(module, MoveRva, MoveBytes, sizeof(MoveBytes), OnMove))
            return false;
        if(!simHook_.Install(module, SimRva, SimBytes, sizeof(SimBytes), OnSim)) {
            moveHook_.Remove();
            return false;
        }
        image_ = image;
        worldFn_ = worldFn;
        queryFn_ = queryFn;
        logFn_ = logFn;
        requireMoveHint_ = requireMoveHint;
        owner_ = this;
        verifiedClock_ = nullptr;
        liveExe_ = (module == GetModuleHandleW(nullptr) && messages::Readable(image + ClockPtrRva, 4));
        ResetRuntime();
        return true;
    }

    bool Remove() {
        const bool mOk = moveHook_.Remove();
        const bool sOk = simHook_.Remove();
        ResetRuntime();
        liveExe_ = false;
        verifiedClock_ = nullptr;
        if(!mOk || !sOk) return false;
        image_ = nullptr;
        worldFn_ = nullptr;
        queryFn_ = nullptr;
        logFn_ = nullptr;
        if(owner_ == this) owner_ = nullptr;
        return true;
    }

    bool Active() const { return owner_ == this && image_ != nullptr; }
};

inline Adapter adapter;

} }
