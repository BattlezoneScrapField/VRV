#pragma once
#include "CombatVisuals.h"
#include "GamePrefs.h"
#include "ProfilePath.h"
#include <filesystem>
#include <fstream>
#include <iterator>
namespace vrv { namespace combatvisuals {
inline void ReadProfile() {
    const auto folder=profile::Folder();if(folder.empty()){SetValues({});return;}
    std::ifstream in(std::filesystem::path(folder)/L"VRV-prefs.txt",std::ios::binary);
    gameprefs::Values values;
    gameprefs::Parse(in?std::string(std::istreambuf_iterator<char>(in),{}):std::string(),values);SetValues(values);
}
} }
