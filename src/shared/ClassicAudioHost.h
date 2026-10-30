#pragma once
#include <ScriptUtils.h>
#include <filesystem>
#include <fstream>
#include <iterator>
#include "ClassicAudio.h"
#include "GamePrefs.h"
#include "ProfilePath.h"
#include "VrvLog.h"

namespace vrv { namespace classic_audio {

// Run in preparation, before playable objects make their engine sounds,
// and at the ordinary mission factory for routes without preparation.
// Native VarSys notification updates the allocator and the pilot option;
// no buffer hooks, duplicate sounds or simulation changes are needed.
inline void RestoreClassicDoppler()
{
    const int current = IFace_GetInteger(kCHANNELS);
    const int mix = IFace_GetInteger(kMIX);
    if(current < 0 || (current > 0 && mix != 0)) return;
    gameprefs::Values prefs;
    const auto profileFolder = profile::Folder();
    if(!profileFolder.empty()) {
        std::ifstream file(std::filesystem::path(profileFolder) / L"VRV-prefs.txt", std::ios::binary);
        if(file) {
            const std::string text((std::istreambuf_iterator<char>(file)), {});
            if(!gameprefs::Parse(text, prefs)) {
                VrvLog("Classic audio: unreadable VRV preferences; native channels kept");
                return;
            }
        }
    }
    const bool enabled = gameprefs::ValueOf(prefs, gameprefs::LineOf("Enable3DAudio")) != 0;
    const int restored = Restore(enabled,
        [](const char *key) { return IFace_GetInteger(key); },
        [](const char *key, int value) { IFace_SetInteger(key, value); });
    if(enabled) VrvLog("Classic audio: native 3D channels %d -> %d, mix %d -> %d (moving-source Doppler)", current, restored, mix, IFace_GetInteger(kMIX));
}

} }
