#pragma once
#include "EngineChunkBounce.h"
#include "GamePrefs.h"
#include "ProfilePath.h"
#include <filesystem>
#include <fstream>
#include <iterator>
namespace vrv { namespace physics {
// The player's debris bounce (Ctrl+. > Bulletholes > Debris bounce %, Debris
// bounces), from the profile's VRV-prefs.txt as the panel wrote it: chunk.bounce
// is a percentage of the speed into the ground the chunk leaves with,
// chunk.bounces 0 keeps the speed rule and 1..8 caps the bounces. A file
// without them, or none, keeps the defaults (EngineChunkBounce.h Settings).
inline Settings ReadProfile() {
    Settings settings;
    const auto folder=profile::Folder();
    if(folder.empty()) return settings;
    std::ifstream in(std::filesystem::path(folder)/L"VRV-prefs.txt",std::ios::binary);
    if(!in) return settings;
    gameprefs::Values values;
    gameprefs::Parse(std::string(std::istreambuf_iterator<char>(in),{}),values);
    const int percent=gameprefs::LineOf("chunk.bounce"), cap=gameprefs::LineOf("chunk.bounces");
    if(percent>=0) settings.restitution=gameprefs::ValueOf(values,percent)/100.0f;
    if(cap>=0) settings.bounces=static_cast<int>(gameprefs::ValueOf(values,cap)+0.5f);
    return Clamped(settings);
}
} }
