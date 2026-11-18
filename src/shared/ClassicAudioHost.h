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

// VRV's 3D sound switch (Enable3DAudio in VRV-prefs.txt): 1 on, 0 off,
// -1 unreadable preferences. A missing file is the line's default.
inline int ReadEnabled()
{
    gameprefs::Values prefs;
    const auto profileFolder = profile::Folder();
    if(!profileFolder.empty()) {
        std::ifstream file(std::filesystem::path(profileFolder) / L"VRV-prefs.txt", std::ios::binary);
        if(file) {
            const std::string text((std::istreambuf_iterator<char>(file)), {});
            if(!gameprefs::Parse(text, prefs)) return -1;
        }
    }
    return gameprefs::ValueOf(prefs, gameprefs::LineOf("Enable3DAudio")) != 0 ? 1 : 0;
}

// The switch as last read at a preparation or mission start (-2: not read).
inline int &EnabledSeen() { static int value = -2; return value; }

// T-854: the mixer's own byte back to its gain when a pilot load zeroed it.
inline void RepairMutedMixer(const char *when)
{
    unsigned char *gain = MixerGain(reinterpret_cast<unsigned char *>(GetModuleHandleW(nullptr)));
    if(!gain || *gain) return;
    if(EnabledSeen() == -2) EnabledSeen() = ReadEnabled();
    const int variable = IFace_GetInteger(kMIX);
    if(RepairMixer(gain, EnabledSeen(),
        [](const char *key) { return IFace_GetInteger(key); },
        [](const char *key, int value) { IFace_SetInteger(key, value); }))
        VrvLog("Classic audio: the 3D mixer's gain was 0 under %d voices (variable %d) at %s; now %d", IFace_GetInteger(kCHANNELS), variable, when, *gain);
}

// Run in preparation, before playable objects make their engine sounds,
// and at the ordinary mission factory for routes without preparation.
// Native VarSys notification updates the allocator and the pilot option;
// no buffer hooks, duplicate sounds or simulation changes are needed.
inline void RestoreClassicDoppler()
{
    const int current = IFace_GetInteger(kCHANNELS);
    const int mix = IFace_GetInteger(kMIX);
    if(current < 0) return;
    const int enabled = ReadEnabled();
    EnabledSeen() = enabled;
    if(enabled < 0) {
        VrvLog("Classic audio: unreadable VRV preferences; native channels kept");
        return;
    }
    if(current == 0 || mix == 0) {
        const int restored = Restore(enabled == 1,
            [](const char *key) { return IFace_GetInteger(key); },
            [](const char *key, int value) { IFace_SetInteger(key, value); });
        if(enabled == 1) VrvLog("Classic audio: native 3D channels %d -> %d, mix %d -> %d (moving-source Doppler)", current, restored, mix, IFace_GetInteger(kMIX));
    }
    RepairMutedMixer("mission start");
}

// Every gameplay update, checked once a second: Esc > options and a pilot
// reload can zero the byte again during a game.
inline void KeepSpatialGain()
{
    static ULONGLONG next = 0;
    const ULONGLONG now = GetTickCount64();
    if(now < next) return;
    next = now + 1000;
    RepairMutedMixer("play");
}

} }
