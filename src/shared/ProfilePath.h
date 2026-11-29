#ifndef VRV_PROFILE_PATH_H
#define VRV_PROFILE_PATH_H
#include <filesystem>
#include <string>
#include <system_error>
#include <wchar.h>

// VRV's profile folder, the one the game's file system calls @mydocsdir:
// every VRV configuration (VRV.cfg, Mod.cfg, the Workshop item's) appends
// "VRV" to My Games\Battlezone Combat Commander. GetOutputPath gives that
// folder until the game restarts itself (a HUD scale or other video change in
// the Options, 2026-10-22): from then on it gives My Games\Battlezone Combat
// Commander, while the game's log still mounts @mydocsdir\addon from
// ...\VRV\addon. VRV then wrote its log, preferences, main menu Options and
// splash screen into the player's main profile, and the runtime projection
// (its loader mounts @mydocsdir\Runtime) failed: no jet, shield or target HUD.
// Only the game's own folder gets "VRV" appended: a profile of another name
// (VRVNewUser, a test profile) is the folder itself, even with a VRV folder
// inside. The editor's load marker made <profile>\VRV, and from then on VRV
// wrote its log, Runtime and MapRuntime there while the game mounted the
// profile: menu trips ended as a lost campaign mission and the next game had
// no VRV runtime (T-815/T-816, game log 2026-11-10 21:43).
// GetOutputPath must be declared before this file (ScriptUtils.h).
namespace vrv { namespace profile {
static const wchar_t *const kFOLDER = L"VRV";
static const wchar_t *const kGAME_FOLDER = L"Battlezone Combat Commander";

// The profile folder, ending in a separator, from GetOutputPath's folder
// (Output) and whether Output\VRV is a folder (HasVrv); empty for none.
inline std::wstring FromOutput(std::wstring Output, bool HasVrv)
{
	while(!Output.empty() && ((Output.back() == L'\\') || (Output.back() == L'/'))) Output.pop_back();
	if(Output.empty()) return std::wstring();
	const size_t slash = Output.find_last_of(L"\\/");
	const std::wstring leaf = (slash == std::wstring::npos) ? Output : Output.substr(slash + 1);
	if(HasVrv && (_wcsicmp(leaf.c_str(), kGAME_FOLDER) == 0)) (Output += L'\\') += kFOLDER;
	return Output + L'\\';
}

// GetOutputPath's folder as the game gives it, ending in a separator; empty
// for none.
inline std::wstring Output(void)
{
	size_t length = 0;
	GetOutputPath(length, NULL);
	if((length == 0) || (length > 32768)) return std::wstring();
	std::wstring path(length, L'\0');
	if(!GetOutputPath(length, &path[0])) return std::wstring();
	path.resize(wcslen(path.c_str()));
	return path;
}

// This game's VRV profile folder, ending in a separator; empty for none.
// Cached per-thread keyed on GetOutputPath()'s string so repeated VrvLog()
// writes do not hit NTFS is_directory() on every line while still adapting
// immediately if the engine changes GetOutputPath() after a restart (T-1028).
inline std::wstring Folder(void)
{
	const std::wstring output = Output();
	if(output.empty()) return output;
	thread_local std::wstring cachedOutput, cachedFolder;
	if(output == cachedOutput && !cachedFolder.empty()) return cachedFolder;
	std::error_code error;
	cachedFolder = FromOutput(output, std::filesystem::is_directory(std::filesystem::path(output) / kFOLDER, error));
	cachedOutput = output;
	return cachedFolder;
}
} }
#endif
