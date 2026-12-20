// In-game side of portable map export (PortableMapHost.h). All filesystem
// work is PortableMap.h; this file finds the installed roots, runs the
// export and fills the editor and My maps variables.
#include <ScriptUtils.h>
#include <Windows.h>
#include <algorithm>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <set>
#include <string>
#include <system_error>
#include <vector>
#include "IFaceText.h"
#include "MapCreatorHost.h"
#include "PortableMap.h"
#include "PortableMapHost.h"
#include "ProfilePath.h"
#include "VrvLog.h"

namespace vrv { namespace portable {

namespace {

namespace fs = std::filesystem;

const char kModuleAnchor = 0;
std::wstring LowerW(std::wstring text);

std::wstring FindWorkshopRoot(const fs::path &start)
{
	fs::path probe = start;
	for(int i = 0; i < 32 && !probe.empty(); ++i)
	{
		const std::wstring name = LowerW(probe.filename().wstring());
		if(name == L"624970" && LowerW(probe.parent_path().filename().wstring()) == L"content" &&
			LowerW(probe.parent_path().parent_path().filename().wstring()) == L"workshop") return probe.wstring();
		if(name == L"steamapps") return (probe / L"workshop" / L"content" / L"624970").wstring();
		const fs::path parent = probe.parent_path();
		if(parent == probe) break;
		probe = parent;
	}
	return std::wstring();
}
std::wstring LowerW(std::wstring text)
{
	for(wchar_t &c : text) if(c >= L'A' && c <= L'Z') c = static_cast<wchar_t>(c - L'A' + L'a');
	return text;
}
std::wstring ModuleFileName(HMODULE module)
{
	wchar_t buffer[32768];
	const DWORD count = GetModuleFileNameW(module, buffer, static_cast<DWORD>(sizeof(buffer) / sizeof(buffer[0])));
	return count && count < sizeof(buffer) / sizeof(buffer[0]) ? std::wstring(buffer, count) : std::wstring();
}
HMODULE OwnModule()
{
	HMODULE module = nullptr;
	if(!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
		reinterpret_cast<LPCWSTR>(&kModuleAnchor), &module)) return nullptr;
	return module;
}
bool LooksLikeVrvData(const fs::path &path)
{
	std::error_code error;
	return fs::is_directory(path / L"Missions", error) && fs::is_directory(path / L"Config", error);
}
// The repo holding mod\Data and dist\workshop\VRV\VRV, when this is a
// development run (the game runs a copied test DLL from inside the repo, or
// the DLL is the dist package itself).
std::wstring RepoFor(const fs::path &vrvData, const fs::path &dllDir)
{
	if(!vrvData.empty())
	{
		fs::path path = vrvData;
		for(int i = 0; i < 4; ++i) { const fs::path parent = path.parent_path(); if(parent == path) { path.clear(); break; } path = parent; }
		std::error_code error;
		if(!path.empty() && fs::is_directory(path / L"mod" / L"Data", error) && fs::is_directory(path / L"dist" / L"workshop" / L"VRV" / L"VRV", error))
			return path.wstring();
	}
	fs::path probe = dllDir;
	for(int i = 0; i < 16 && !probe.empty(); ++i)
	{
		std::error_code error;
		if(fs::is_directory(probe / L"mod" / L"Data", error) && fs::is_directory(probe / L"dist" / L"workshop" / L"VRV" / L"VRV", error))
			return probe.wstring();
		const fs::path parent = probe.parent_path();
		if(parent == probe) break;
		probe = parent;
	}
	return std::wstring();
}
struct VrvInstall { std::wstring vrvData, repo; };
VrvInstall FindVrvInstall(const fs::path &exeDir)
{
	VrvInstall out;
	const std::wstring dll = ModuleFileName(OwnModule());
	fs::path dllDir = dll.empty() ? fs::path() : fs::path(dll).parent_path();
	std::error_code error;
	// 1. The ordinary install: the DLL sits in <VRV data>\\Missions.
	if(!dllDir.empty())
	{
		fs::path dir = dllDir;
		if(LowerW(dir.filename().wstring()) == L"missions") dir = dir.parent_path();
		if(LooksLikeVrvData(dir)) { out.vrvData = dir.wstring(); out.repo = RepoFor(dir, dllDir); return out; }
	}
	// 2. A development run with the DLL copied into a test overlay inside the
	// repository: the repository's packaged VRV data is the mounted one.
	const std::wstring repo = RepoFor(fs::path(), dllDir);
	if(!repo.empty())
	{
		const fs::path dist = fs::path(repo) / L"dist" / L"workshop" / L"VRV" / L"VRV";
		if(LooksLikeVrvData(dist)) { out.vrvData = dist.wstring(); out.repo = repo; return out; }
		out.repo = repo;
	}
	// 3. A local VRV install next to the game, or the Workshop item.
	const fs::path local = exeDir / L"VRV" / L"Core";
	if(LooksLikeVrvData(local)) { out.vrvData = local.wstring(); out.repo = RepoFor(local, dllDir); return out; }
	const std::wstring workshop = FindWorkshopRoot(exeDir);
	if(!workshop.empty())
	{
		const fs::path item = fs::path(workshop) / L"3820486276" / L"VRV";
		if(LooksLikeVrvData(item)) { out.vrvData = item.wstring(); out.repo = RepoFor(item, dllDir); return out; }
	}
	// 4. A data root found by walking the module's ancestors even without Config.
	if(!dllDir.empty())
	{
		fs::path probe = dllDir;
		for(int i = 0; i < 4 && !probe.empty(); ++i)
		{
			if(LooksLikeVrvData(probe)) { out.vrvData = probe.wstring(); if(out.repo.empty()) out.repo = RepoFor(probe, dllDir); return out; }
			const fs::path parent = probe.parent_path();
			if(parent == probe) break;
			probe = parent;
		}
	}
	return out;
}

const std::vector<Root> &ProcessRoots()
{
	static std::vector<Root> roots;
	static bool once = false;
	if(once) return roots;
	while(!roots.empty()) roots.pop_back();
	RootPaths paths;
	const std::wstring exe = ModuleFileName(nullptr);
	if(!exe.empty())
	{
		const fs::path exePath = fs::path(exe);
		paths.game_dir = exePath.parent_path().u8string();
		const std::wstring workshop = FindWorkshopRoot(exePath.parent_path());
		if(!workshop.empty())
		{
			std::error_code error;
			if(fs::is_directory(fs::path(workshop), error)) paths.workshop_dir = fs::path(workshop).u8string();
		}
	}
	const VrvInstall install = FindVrvInstall(exe.empty() ? fs::path() : fs::path(exe).parent_path());
	if(!install.vrvData.empty()) paths.vrv_data_dir = fs::path(install.vrvData).u8string();
	if(!install.repo.empty()) paths.repo_root = fs::path(install.repo).u8string();
	try { roots = DiscoverRoots(paths, {}); }
	catch(...) { throw; }
	once = true;
	VrvLog("Portable export: %u asset roots (game=%s, workshop=%s, vrv=%s, repo=%s)", static_cast<unsigned>(roots.size()),
		paths.game_dir.c_str(), paths.workshop_dir.c_str(), paths.vrv_data_dir.c_str(), paths.repo_root.c_str());
	return roots;
}

std::string BaseStem(const char *file)
{
	if(!file) return std::string();
	std::string s(file);
	const size_t slash = s.find_last_of("\\/");
	if(slash != std::string::npos) s.erase(0, slash + 1);
	const size_t dot = s.find_last_of('.');
	if(dot != std::string::npos) s.erase(dot);
	return s;
}

fs::path ExportBase()
{
	const std::wstring profile = vrv::profile::Folder();
	if(!profile.empty()) return fs::path(profile) / L"Portable Exports";
	return fs::temp_directory_path() / L"VRV Portable Exports";
}
fs::path UniqueOutput(const fs::path &bzn)
{
	const fs::path base = ExportBase();
	const std::wstring stem = bzn.stem().wstring();
	fs::path candidate = base / stem;
	std::error_code error;
	for(int n = 2; fs::exists(candidate, error) && n < 10000; ++n)
		candidate = base / (stem + L"-" + std::to_wstring(n));
	return candidate;
}
std::string DisplayPath(const fs::path &path)
{
	const std::wstring profile = vrv::profile::Folder();
	fs::path shown = path;
	if(!profile.empty())
	{
		std::error_code error;
		const fs::path rel = fs::relative(path, fs::path(profile), error);
		if(!error && !rel.empty() && rel.wstring().compare(0, 2, L"..") != 0) shown = rel;
	}
	const std::wstring wide = shown.generic_wstring();
	std::string out;
	for(const wchar_t c : wide) out.push_back(c >= 32 && c < 127 ? static_cast<char>(c) : '?');
	return out;
}

std::vector<std::string> MissingLines(const ExportOutcome &outcome)
{
	std::vector<std::string> lines;
	std::set<std::string> seen;
	for(const std::string &name : outcome.missing)
		if(seen.insert("f:" + name).second) lines.push_back("Missing: " + name);
	for(const std::string &name : outcome.missing_mods)
		if(seen.insert("m:" + name).second) lines.push_back("Needs mod: " + name);
	return lines;
}
std::string JoinReasons(const std::vector<std::string> &reasons, const char *separator)
{
	std::string out;
	for(size_t i = 0; i < reasons.size(); ++i) { if(i) out += separator; out += reasons[i]; }
	return out;
}

MenuExportResult RunOnMap(const std::wstring &bznPath, bool dryRun)
{
	MenuExportResult result;
	try
	{
		if(bznPath.empty()) throw PortableError("No saved map file found.");
		const fs::path bzn(bznPath);
		std::error_code error;
		if(!fs::is_regular_file(bzn, error)) throw PortableError("The saved map file is not on disk.");
		const fs::path output = UniqueOutput(bzn);
		const ExportOutcome outcome = ExportMap(bzn, output, ProcessRoots(), std::string(), {}, dryRun);
		result.ok = true;
		result.status = outcome.status;
		result.output = DisplayPath(output);
		result.missing = MissingLines(outcome);
		if(dryRun) result.summary = JoinReasons(outcome.reasons, "; ");
		else
		{
			char line[160];
			std::snprintf(line, sizeof(line), "%d files, %d included, %d conflicts", outcome.files, outcome.included_assets, outcome.conflicts);
			result.summary = line;
		}
		VrvLog("Portable export: %s %s (%s) -> %s; %u missing, %u mod deps", dryRun ? "check" : "export", result.status.c_str(),
			result.summary.c_str(), output.u8string().c_str(), static_cast<unsigned>(outcome.missing.size()), static_cast<unsigned>(outcome.missing_mods.size()));
	}
	catch(const std::exception &error)
	{
		result.ok = false;
		result.status = "FAILED";
		result.summary = error.what();
		VrvLog("Portable export: FAILED: %s", error.what());
	}
	return result;
}

std::wstring FindCurrentMapBzn()
{
	{
		const char *mission = GetMissionFilename();
		if(mission && *mission)
		{
			const std::string stem = BaseStem(mission);
			if(!stem.empty())
			{
				const fs::path saved = vrv::mapcreator::NewestInAddon(stem + ".bzn");
				if(!saved.empty()) return saved.wstring();
			}
		}
	}
	{
		const char *trn = GetMapTRNFilename();
		if(trn && *trn)
		{
			const std::string stem = BaseStem(trn);
			if(!stem.empty())
			{
				const fs::path saved = vrv::mapcreator::NewestInAddon(stem + ".bzn");
				if(!saved.empty()) return saved.wstring();
			}
		}
	}
	return std::wstring();
}
std::string MapKey(const std::wstring &bzn)
{
	if(bzn.empty()) return std::string();
	std::error_code error;
	const fs::file_time_type when = fs::last_write_time(fs::path(bzn), error);
	return fs::path(bzn).u8string() + "|" + (error ? std::string("?") : std::to_string(static_cast<long long>(when.time_since_epoch().count())));
}

void SetVar(const char *name, const std::string &text)
{
	IFace_SetString(name, vrv::iface::Fit(text).c_str());
}
void ShowEditorResult(const MenuExportResult &result, bool dryRun)
{
	SetVar(kSTATUS, result.ok ? result.status : std::string("FAILED"));
	SetVar(kDETAIL, result.ok ? (dryRun ? ("Not exported: " + result.summary) : result.summary) : result.summary);
	if(!result.ok) SetVar(kOUTPUT, "Save the map first, or see VRV.log for the error.");
	else SetVar(kOUTPUT, (dryRun ? "Will write: " : "Saved: ") + result.output);
	for(int i = 0; i < kDEP_LINES; ++i)
	{
		char name[64];
		std::snprintf(name, sizeof(name), "%s%d", kDEP_PREFIX, i + 1);
		std::string line;
		if(static_cast<size_t>(i) + 1 < result.missing.size())
		{
			if(i == kDEP_LINES - 1)
			{
				line = "+" + std::to_string(result.missing.size() - static_cast<size_t>(i)) + " more; see compatibility-report.json";
			}
			else line = result.missing[static_cast<size_t>(i)];
		}
		else if(static_cast<size_t>(i) < result.missing.size())
		{
			line = result.missing[static_cast<size_t>(i)];
		}
		else if(i == 0 && result.missing.empty() && result.ok)
		{
			line = "No missing dependencies.";
		}
		SetVar(name, line);
	}
}
void ShowNoMap()
{
	SetVar(kSTATUS, "NO SAVED MAP");
	SetVar(kDETAIL, "Save the map first: export reads the saved .bzn on disk.");
	SetVar(kOUTPUT, std::string());
	for(int i = 0; i < kDEP_LINES; ++i)
	{
		char name[64];
		std::snprintf(name, sizeof(name), "%s%d", kDEP_PREFIX, i + 1);
		SetVar(name, std::string());
	}
}

struct EditorState
{
	bool loaded = false;
	int ticks = 0;
	std::string key;
	std::wstring bzn;
};

} // namespace

MenuExportResult AnalyzeForMenu(const std::wstring &bznPath) { return RunOnMap(bznPath, true); }
MenuExportResult ExportForMenu(const std::wstring &bznPath) { return RunOnMap(bznPath, false); }

void Update(bool editorOpen)
{
	static EditorState state;
	if(!editorOpen)
	{
		state = EditorState();
		return;
	}
	if(!IFace_IsActive(kPORTABLE_WINDOW))
	{
		state.loaded = false;
		return;
	}
	// Like the other VRV editor windows, hide when a native editor tool page
	// is chosen instead of our tab.
	if(IFace_IsActive("VrvEditorTabs") && IFace_GetInteger("editor.page") != kPORTABLE_PAGE && IFace_IsActive(kPORTABLE_WINDOW))
	{
		IFace_Deactivate("|VrvEditorPortable");
		state.loaded = false;
		return;
	}
	if(!state.loaded || ++state.ticks >= 30)
	{
		state.ticks = 0;
		const std::wstring bzn = FindCurrentMapBzn();
		const std::string key = MapKey(bzn);
		if(!state.loaded || key != state.key)
		{
			state.loaded = true;
			state.key = key;
			state.bzn = bzn;
			if(bzn.empty()) ShowNoMap();
			else ShowEditorResult(AnalyzeForMenu(bzn), true);
		}
	}
	if(IFace_GetInteger(kPRESS) != 0)
	{
		IFace_SetInteger(kPRESS, 0);
		const std::wstring bzn = state.bzn.empty() ? FindCurrentMapBzn() : state.bzn;
		if(bzn.empty()) ShowNoMap();
		else
		{
			SetVar(kSTATUS, "EXPORTING");
			ShowEditorResult(ExportForMenu(bzn), false);
		}
	}
}

} }
