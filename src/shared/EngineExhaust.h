#pragma once
#include "EngineEvents.h"
#include "EngineApiProfile.h"

namespace vrv { namespace exhaust {

inline engine185::EventHook render;

inline void __cdecl Shorten(const engine185::Registers* registers) {
    // ESI is the nozzle's world matrix. Feed EngineFlame a copy with a
    // shorter forward axis. The nozzle, hull motion and lateral width stay
    // in place. Native sprite placement uses the same local axis.
    const auto* nozzle = reinterpret_cast<const float*>(registers->esi);
    alignas(16) thread_local float pose[16];
    std::memcpy(pose, nozzle, sizeof(pose));
    constexpr float length = 0.45f;
    pose[8] *= length;
    pose[9] *= length;
    pose[10] *= length;
    // EventHook restores the saved ESI before replaying the matrix store.
    const_cast<engine185::Registers*>(registers)->esi = reinterpret_cast<std::uintptr_t>(pose);
}

inline bool Install(HMODULE module) {
    constexpr DWORD site = 0x2263e5;
    constexpr unsigned char bytes[] = {
        0x89, 0x74, 0x24, 0x54,                         // mov [esp+0x54],esi
        0xf3, 0x0f, 0x10, 0x88, 0xb4, 0x00, 0x00, 0x00  // movss xmm1,[eax+0xb4]
    };
    if(!engine185::VerifiedApiImage(module)) return false;
    for(const auto& api : engine185::ApiSites)
        if(site < api.rva + api.size && api.rva < site + sizeof(bytes)) return false;
    return render.Install(module, site, bytes, sizeof(bytes), &Shorten);
}

} }
