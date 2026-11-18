#ifndef VRV_NEW_USER_DEFAULTS_H
#define VRV_NEW_USER_DEFAULTS_H

#include <ScriptUtils.h>
#include <filesystem>
#include <fstream>
#include <string>
#include "ProfilePath.h"
#include "ShellPages.h"

// A new player's profile starts with the settings the package was built with.
// tools/Import-CurrentAsDefaults.ps1 writes vrv_defaults.list and the files it
// names into the Workshop item's root; this copies them on the profile's first
// start. A new profile has no VRV settings of its own yet, but the game has
// already written UserPrefs and LocalPrefs.ini by the time a mission DLL runs:
// those files are replaced too. An existing profile is only filled in where a
// listed file is absent. A marker makes this a first-start step only. VRV's own
// profile is the only target.
namespace vrv { namespace defaults {

inline bool ReadResource(const char *Name, std::string &Data, bool Text = false)
{
    if(!DoesFileExist(Name)) return false;
    size_t length = 0;
    LoadFile(Name, NULL, length);
    if(!length || (length > (64U * 1024U * 1024U))) return false;
    Data.assign(length, '\0');
    if(!LoadFile(Name, &Data[0], length)) return false;
    if(Text) while(!Data.empty() && (Data.back() == '\0')) Data.pop_back();
    return true;
}

inline bool SafeTarget(const std::string &Target)
{
    if(Target.empty() || (Target[0] == '/') || (Target[0] == '\\') || (Target.find(':') != std::string::npos)) return false;
    size_t start = 0;
    while(start <= Target.size())
    {
        const size_t end = Target.find_first_of("/\\", start);
        const std::string part = Target.substr(start, (end == std::string::npos ? Target.size() : end) - start);
        if(part == "..") return false;
        if(end == std::string::npos) break;
        start = end + 1;
    }
    return true;
}

// True when the profile already had the defaults (or they were copied now);
// false when the package has no list or a listed file could not be read.
inline bool Apply()
{
    const std::wstring root = vrv::profile::Folder();
    if(root.empty()) return false;
    const std::filesystem::path profile(root);
    std::error_code error;
    const std::filesystem::path marker = profile / L"vrv-defaults-applied.txt";
    if(std::filesystem::exists(marker, error)) return true;
    // The first start of a new profile runs after the game has made its own
    // UserPrefs and LocalPrefs.ini. Those must not win over the imported
    // settings, so a profile with no VRV settings yet is replaced wholesale.
    // vrv_menu_values.cfg is not a sign of an old profile: the startup mission
    // writes it too (WorkshopBootstrap WriteShellOptions), before the first
    // gameplay mission reads the marker.
    const bool fresh = !std::filesystem::exists(profile / L"VRV-prefs.txt", error) &&
        !std::filesystem::exists(profile / L"VRV-hud.txt", error);

    std::string list;
    if(!ReadResource("vrv_defaults.list", list, true)) return false;
    bool all = true;
    int copied = 0;
    size_t start = 0;
    while(start < list.size())
    {
        const size_t end = list.find('\n', start);
        std::string line = list.substr(start, (end == std::string::npos ? list.size() : end) - start);
        start = (end == std::string::npos) ? list.size() : end + 1;
        if(!line.empty() && (line.back() == '\r')) line.pop_back();
        if(line.empty() || (line[0] == '#')) continue;
        const size_t bar = line.find('|');
        if(bar == std::string::npos) { all = false; continue; }
        const std::string source = line.substr(0, bar), target = line.substr(bar + 1);
        if(source.empty() || !SafeTarget(target)) { all = false; continue; }
        // The game would run these as its own shell pages, from addon, in
        // every config: VRV writes its Options page itself (T-848).
        if(vrv::shellpages::GamePageInAddon(target)) continue;
        const std::filesystem::path destination = profile / std::filesystem::path(target);
        if(!fresh && std::filesystem::exists(destination, error)) continue;
        std::string bytes;
        if(!ReadResource(source.c_str(), bytes)) { all = false; continue; }
        std::error_code made;
        if(!destination.parent_path().empty()) std::filesystem::create_directories(destination.parent_path(), made);
        if(made) { all = false; continue; }
        std::ofstream out(destination, std::ios::binary | std::ios::trunc);
        if(!out) { all = false; continue; }
        out.write(bytes.data(), static_cast<std::streamsize>(bytes.size()));
        if(!out) { all = false; continue; }
        ++copied;
    }
    if(!all) return false;
    std::ofstream out(marker, std::ios::binary | std::ios::trunc);
    if(out) out << "VRV's first-start defaults were applied; later changes are the player's own.\r\n";
    return static_cast<bool>(out);
}

} }
#endif
