#pragma once
#include "EngineApiProfile.h"
#include "EngineEvents.h"
#include <cmath>

namespace vrv { namespace stabilizedarmament {

// Retain the stock turret's yaw and elevation relative to the chassis heading.
// Express that same orientation in the actual frame of the pitching and
// rolling chassis before the engine propagates the hardpoints and fires.
inline void Stabilize(const Matrix& hull, Matrix& barrel) {
    const float horizontal = std::hypot(hull.front.x, hull.front.z);
    if(!(horizontal > 0.1f) || !std::isfinite(horizontal)) return;
    const float x = hull.front.x / horizontal, z = hull.front.z / horizontal;
    const auto compensate = [&](const Vector& axis) {
        const Vector world{z * axis.x + x * axis.z, axis.y, z * axis.z - x * axis.x};
        const auto project = [&](const Vector& onto) {
            return world.x * onto.x + world.y * onto.y + world.z * onto.z;
        };
        return Vector{project(hull.right), project(hull.up), project(hull.front)};
    };
    barrel.right = compensate(barrel.right);
    barrel.up = compensate(barrel.up);
    barrel.front = compensate(barrel.front);
}

inline engine185::EventHook barrelUpdated;

inline void __cdecl AfterUpdate(const engine185::Registers* registers) {
    // ESI is the AssaultTank and EDI points to the just-updated turret slot.
    // The native call already updated the turret's stored input and marked
    // its node dirty. Only the node transform consumed by the firing and
    // render paths needs the inverse chassis tilt.
    if(IsNetworkOn()) return;
    const auto* hull = reinterpret_cast<const unsigned char*>(registers->esi);
    if(GetPlayerHandle() != *reinterpret_cast<const Handle*>(hull + 0x2e0)) return;
    const auto* controller = *reinterpret_cast<const unsigned char* const*>(registers->edi);
    if(!controller) return;
    auto* node = *reinterpret_cast<unsigned char* const*>(controller + 0x10);
    if(!node) return;
    Stabilize(*reinterpret_cast<const Matrix*>(hull + 0x50), *reinterpret_cast<Matrix*>(node + 0x50));
}

inline bool Install(HMODULE module) {
    // AssaultTank::Simulate updates each tracked turret through 0x2248ef.
    // Rocket Tank and Assault Tank both use this class.
    constexpr DWORD site = 0x12e1fc;
    constexpr unsigned char bytes[]{0xf3, 0x0f, 0x10, 0x4c, 0x24, 0x0c};
    auto* image = engine185::VerifiedApiImage(module);
    if(!image || !messages::Readable(image + site - 5, 5) ||
       std::memcmp(image + site - 5, "\xe8\xf3\x66\x0f\x00", 5)) return false;
    for(const auto& api : engine185::ApiSites)
        if(site < api.rva + api.size && api.rva < site + sizeof(bytes)) return false;
    return barrelUpdated.Install(module, site, bytes, sizeof(bytes), &AfterUpdate);
}

} }
