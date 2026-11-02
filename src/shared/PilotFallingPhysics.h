#pragma once
#include "EngineMessages.h"

namespace vrv { namespace physics {

// Public BZCC 2.0.185 Person::Sim (e:\bigboat\bz2\source\fun3d\person.cpp)
// RVA 0x16b910: Airborne aerodynamic descent drag site.
//
// Root Cause (T-538 / SRC-470:R003):
// When falling (vel.y < 0), the stock engine couples horizontal WASD input magnitude squared
// (xmm7) directly into the vertical downward drag coefficient:
//   drag_coeff = xmm7 * 2.5f + 0.5f
// When idle (no WASD): drag_coeff = 0.5f (terminal fall speed ~39.2 m/s).
// When holding any WASD direction: drag_coeff = 3.0f (terminal fall speed ~6.53 m/s).
// This causes an unintended 600% vertical drag inflation that makes pilots glide down artificially.
//
// Solution:
// Patch the 11-byte site at RVA 0x16b910 to replace `movaps xmm1, xmm7; mulss xmm1, [0x41D448]`
// with `xorps xmm1, xmm1; nop * 8`. The subsequent stock instruction `addss xmm1, [0x41D1D4]`
// adds the constant 0.5f baseline, ensuring drag_coeff is strictly 0.5f at all times regardless
// of directional input, while horizontal air steering (lines 0x16b830..0x16b8fc) remains 100% intact.

constexpr DWORD kRvaPilotDragSite = 0x16b910;
constexpr DWORD kRvaDragCoeff25   = 0x41d448;
constexpr DWORD kRvaDragCoeff05   = 0x41d1d4;
constexpr size_t kPilotDragPatchSize = 11;

class PilotFallingHook {
private:
    unsigned char* entry_ = nullptr;
    unsigned char saved_[kPilotDragPatchSize] = {};
    unsigned char patch_[kPilotDragPatchSize] = {};

public:
    PilotFallingHook() {
        patch_[0] = 0x0f; patch_[1] = 0x57; patch_[2] = 0xc9; // xorps xmm1, xmm1
        for (size_t i = 3; i < kPilotDragPatchSize; ++i) {
            patch_[i] = 0x90; // nop
        }
    }

    bool Active() const { return entry_ != nullptr; }

    bool Install(HMODULE module) {
        using vrv::messages::Readable;
        static_assert(sizeof(void*) == 4, "Pilot falling physics patch requires x86");
        if (entry_) return Readable(entry_, kPilotDragPatchSize) && !std::memcmp(entry_, patch_, kPilotDragPatchSize);

        auto* image = vrv::messages::VerifiedImage(module);
        if (!image) return false;

        auto* site = image + kRvaPilotDragSite;
        if (!Readable(site, kPilotDragPatchSize + 4)) return false;

        // Verify stock instruction signature:
        // 0f 28 cf: movaps xmm1, xmm7
        // f3 0f 59 0d [addr]: mulss xmm1, dword ptr ds:[image + 0x41d448]
        if (site[0] != 0x0f || site[1] != 0x28 || site[2] != 0xcf ||
            site[3] != 0xf3 || site[4] != 0x0f || site[5] != 0x59 || site[6] != 0x0d) {
            return false;
        }

        const auto targetAddr = *reinterpret_cast<const std::uint32_t*>(site + 7);
        const auto expectedAddr = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(image + kRvaDragCoeff25));
        if (targetAddr != expectedAddr) return false;

        // Verify subsequent addss instruction: f3 0f 58 0d [image + 0x41d1d4]
        if (site[11] != 0xf3 || site[12] != 0x0f || site[13] != 0x58 || site[14] != 0x0d) {
            return false;
        }

        MEMORY_BASIC_INFORMATION region = {};
        if (!VirtualQuery(site, &region, sizeof(region)) ||
            !(region.Protect & (PAGE_EXECUTE_READ | PAGE_EXECUTE_READWRITE | PAGE_EXECUTE_WRITECOPY))) {
            return false;
        }

        DWORD oldProt = 0;
        if (!VirtualProtect(site, kPilotDragPatchSize, PAGE_EXECUTE_READWRITE, &oldProt)) {
            return false;
        }

        std::memcpy(saved_, site, kPilotDragPatchSize);
        std::memcpy(site, patch_, kPilotDragPatchSize);

        DWORD ignored = 0;
        const bool flushed = FlushInstructionCache(GetCurrentProcess(), site, kPilotDragPatchSize) != FALSE;
        const bool restored = VirtualProtect(site, kPilotDragPatchSize, oldProt, &ignored) != FALSE;

        if (!flushed || !restored) {
            Remove();
            return false;
        }

        entry_ = site;
        return true;
    }

    bool Remove() {
        if (!entry_) return true;
        using vrv::messages::Readable;
        if (!Readable(entry_, kPilotDragPatchSize) || std::memcmp(entry_, patch_, kPilotDragPatchSize)) {
            entry_ = nullptr;
            return false;
        }

        DWORD oldProt = 0;
        if (!VirtualProtect(entry_, kPilotDragPatchSize, PAGE_EXECUTE_READWRITE, &oldProt)) {
            entry_ = nullptr;
            return false;
        }

        std::memcpy(entry_, saved_, kPilotDragPatchSize);
        DWORD ignored = 0;
        const bool flushed = FlushInstructionCache(GetCurrentProcess(), entry_, kPilotDragPatchSize) != FALSE;
        const bool restored = VirtualProtect(entry_, kPilotDragPatchSize, oldProt, &ignored) != FALSE;

        entry_ = nullptr;
        return flushed && restored;
    }
};

inline PilotFallingHook pilotFalling;

// ---------------------------------------------------------------------------
// Pure numerical simulation model for regression testing & validation oracle
// ---------------------------------------------------------------------------
inline float ComputeFallDragCoeff(float strafeInput, float forwardInput, bool patchActive) {
    if (patchActive) {
        return 0.5f; // Uncoupled constant baseline drag
    }
    float magSq = strafeInput * strafeInput + forwardInput * forwardInput;
    if (magSq > 1.0f) magSq = 1.0f;
    return magSq * 2.5f + 0.5f; // Stock engine regression: 0.5f .. 3.0f
}

struct SimulationResult {
    float finalHeight = 0.0f;
    float finalVelY   = 0.0f;
    float timeToGround = 0.0f;
    int   stepCount    = 0;
};

inline SimulationResult SimulateFall(
    float initialHeight,
    float gravity,
    float tps,
    int maxSteps,
    float strafeInput,
    float forwardInput,
    bool patchActive)
{
    SimulationResult res = {};
    const float dt = 1.0f / tps;
    float height = initialHeight;
    float velY = 0.0f; // Start falling from rest
    float dragCoeff = ComputeFallDragCoeff(strafeInput, forwardInput, patchActive);

    for (int step = 0; step < maxSteps; ++step) {
        res.stepCount++;
        res.timeToGround += dt;

        // When velY < 0, upward aerodynamic drag opposes gravity
        float accelY = -gravity; // Gravity points down (-19.6 m/s^2)
        if (velY < 0.0f) {
            accelY -= dragCoeff * velY; // velY is negative, so this adds upward acceleration
        }

        velY += accelY * dt;
        height += velY * dt;

        if (height <= 0.0f) {
            height = 0.0f;
            break;
        }
    }

    res.finalHeight = height;
    res.finalVelY = velY;
    return res;
}

} } // namespace vrv::physics
