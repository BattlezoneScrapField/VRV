// The profile's copy of the game's own Options page (T-848). VRV's Options
// page runs VRV's files (vrv_shell_options.cfg). Until T-848 it lay in the
// profile's addon\VRV Menu, and every configuration mounts the profile's addon
// folder: the stock one too. "Deactivate" in the Mods screen restarts the game
// in the same process ([Main] Entering run code [RESTART]) with the stock
// bzone.cfg, @mydocsdir still the VRV profile, so the stock shell ran VRV's
// page without VRV's files: "Unable to execute a required file
// 'vrv_shell_options.cfg'", abort(), Internal Exception (owner, 12.11.2026).
// Now the page lives in the profile's VRV Shell folder, which only VRV's
// Workshop config mounts (workshop/item/Mod.native.cfg, ahead of addon).
//
// The game opens a file by the path its index took at the start (CLAUDE.md,
// T-691), so the old copy may go only once this start's index holds the new
// one: deleting the copy the index holds ends the game at the next visit to
// Options. The marker is written after the page; when the game indexed the
// marker, it indexed the page from VRV Shell too, which is mounted first.
#pragma once
#include <string>

namespace vrv { namespace shellpages {

// Under the profile's folder (vrv::profile::Folder()), not under addon.
constexpr wchar_t kFOLDER[] = L"VRV Shell";
constexpr wchar_t kPAGE[] = L"bzshell_option.cfg";
constexpr wchar_t kREADY_FILE[] = L"vrv_shell_ready.txt";
constexpr char kREADY[] = "vrv_shell_ready.txt";
// The page's place before T-848, under the profile's folder.
constexpr wchar_t kOLD_FOLDER[] = L"addon\\VRV Menu";

// The old copy may go: it is there, and this start's index holds the marker
// (the page from VRV Shell came first) while the new page is on disk.
inline bool MayDropOld(bool oldThere, bool readyIndexed, bool newThere)
{
	return oldThere && readyIndexed && newThere;
}

// A file of the first-start defaults (NewUserDefaults.h) that the game would
// run as its own shell page from addon: the old Options page, and the copies
// of the game's pages the cfg keyboard (T-658) left in addon\VRV Menu. VRV
// writes its Options page itself at the first mission; the others are the
// game's own pages, which a profile does not need.
inline bool GamePageInAddon(std::string target)
{
	for(char &c : target)
	{
		if(c == '/') c = '\\';
		if(c >= 'A' && c <= 'Z') c = static_cast<char>(c - 'A' + 'a');
	}
	static const std::string folder = "addon\\vrv menu\\";
	if(target.compare(0, folder.size(), folder) != 0) return false;
	const std::string name = target.substr(folder.size());
	return name.find('\\') == std::string::npos && name.compare(0, 8, "bzshell_") == 0 &&
		name.size() > 12 && name.compare(name.size() - 4, 4, ".cfg") == 0;
}

} }
