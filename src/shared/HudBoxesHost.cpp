// The objective box and the scoreboard in the game (HudBoxes.h): the
// switches' variables, the profile's VRV-boxes.txt and VRV's copies of the
// game's two files in addon\VRV Boxes for the next start.
#include <ScriptUtils.h>
#include <windows.h>
#include <chrono>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <string>
#include "HudBoxesHost.h"
#include "ProfilePath.h"
#include "VrvLog.h"

namespace vrv { namespace hudboxes {

namespace {

namespace fs = std::filesystem;

struct State
{
	bool loaded = false;
	Preferences mine;
};
State &Current() { static State state; return state; }

fs::path File()
{
	const std::wstring profile = vrv::profile::Folder();
	return profile.empty() ? fs::path() : fs::path(profile) / L"VRV-boxes.txt";
}
std::string ReadAll(const fs::path &path)
{
	std::ifstream in(path, std::ios::binary);
	return in ? std::string((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>()) : std::string();
}
bool WriteAll(const fs::path &path, const std::string &text)
{
	fs::path temporary = path;
	temporary += L".tmp";
	{
		std::ofstream out(temporary, std::ios::binary | std::ios::trunc);
		if(!out.write(text.data(), static_cast<std::streamsize>(text.size()))) return false;
	}
	std::error_code error;
	fs::rename(temporary, path, error);
	return !error;
}
void Load(Preferences &p)
{
	p = Preferences();
	const fs::path path = File();
	if(path.empty() || !fs::exists(path)) return;
	if(!Parse(ReadAll(path), p)) VrvLog("HUD boxes: %ls is not a VRV-boxes file, both boxes shown", path.c_str());
}
void Store(const Preferences &p)
{
	const fs::path path = File();
	if(!path.empty() && !WriteAll(path, Text(p))) VrvLog("HUD boxes: could not write %ls", path.c_str());
}

// One of VRV's copies: written when it has text, removed when it has none;
// a file there without VRV's first line is the player's and stays.
void Put(const fs::path &folder, const char *name, const std::string &text)
{
	const fs::path path = folder / name;
	std::error_code error;
	const bool there = fs::exists(path, error);
	const std::string old = there ? ReadAll(path) : std::string();
	if(there && old.compare(0, strlen(kMARK), kMARK) != 0) { VrvLog("HUD boxes: %ls is not VRV's, left as it is", path.c_str()); return; }
	if(text.empty())
	{
		if(there && !fs::remove(path, error)) VrvLog("HUD boxes: could not remove %ls", path.c_str());
		return;
	}
	if(old == text) return;
	fs::create_directories(folder, error);
	if(!WriteAll(path, text)) VrvLog("HUD boxes: could not write %ls", path.c_str());
}

// The game's own bzgame_stats.cfg, next to its exe.
std::string StockStats()
{
	wchar_t exe[MAX_PATH] = L"";
	const DWORD length = GetModuleFileNameW(nullptr, exe, MAX_PATH);
	if(!length || length >= MAX_PATH) return std::string();
	return ReadAll(fs::path(exe).parent_path() / L"bz2r_res" / L"config" / L"game" / kSTATS_FILE);
}

// VRV's copies for the next start (HudBoxes.h): written for what is off,
// removed for what is on.
void Project(const Preferences &p)
{
	const std::wstring profile = vrv::profile::Folder();
	if(profile.empty()) return;
	const fs::path folder = fs::path(profile) / L"addon" / kFOLDER;
	Put(folder, kINFO_FILE, InfoFile(p));
	std::string stats;
	if(!StatsFile(p.objective && p.stats ? std::string() : StockStats(), p, stats))
		VrvLog("HUD boxes: the game's %s is not the one VRV knows; the chat box and the scoreboard stay", kSTATS_FILE);
	Put(folder, kSTATS_FILE, stats);
	std::error_code error;
	if(fs::is_empty(folder, error)) fs::remove(folder, error);
}

} // namespace

void Begin()
{
	Current().loaded = false;
}

void Update()
{
	State &s = Current();
	if(!s.loaded)
	{
		Load(s.mine);
		IFace_SetInteger(kOBJECTIVE_VAR, s.mine.objective);
		IFace_SetInteger(kSTATS_VAR, s.mine.stats);
		Project(s.mine);
		s.loaded = true;
		VrvLog("HUD boxes: objective box %s, scoreboard %s (VRV-boxes.txt)", s.mine.objective ? "on" : "off", s.mine.stats ? "on" : "off");
	}
	Preferences now;
	now.objective = Switch(IFace_GetInteger(kOBJECTIVE_VAR));
	now.stats = Switch(IFace_GetInteger(kSTATS_VAR));
	if(now == s.mine) return;
	s.mine = now;
	Store(now);
	Project(now);
	VrvLog("HUD boxes: objective box %s, scoreboard %s from the next start of the game", now.objective ? "on" : "off", now.stats ? "on" : "off");
}

#ifdef VRV_TEST_HOOKS
// Test builds only: the boxes scenario (VRV_SCENARIO=boxes, local and network
// games, from EditorTerrainTest.cpp's VrvTestUiTick). An objective added (the
// game shows its box at an objective) and the scoreboard's parts shown, then
// both switches set as the pages'
// radios set them, to VRV_BOXES_SET (off or on); VRV.log has the boxes, the
// profile's file and VRV's copies; a file in VRV_SIGNAL_DIR (a, done) asks
// the driver for a screenshot. The next start shows what the switches did.
namespace {

void Signal(const char *name)
{
	char dir[512] = "";
	size_t size = 0;
	if(getenv_s(&size, dir, sizeof(dir), "VRV_SIGNAL_DIR") != 0 || !dir[0]) return;
	std::ofstream(std::string(dir) + "\\" + name + ".txt") << name;
}

std::string FirstLine(const fs::path &path)
{
	std::string text = ReadAll(path);
	text = text.substr(0, text.find_first_of("\r\n"));
	return fs::exists(path) ? "'" + text + "'" : "none";
}

void LogBoxes(const char *phase)
{
	const fs::path folder = fs::path(vrv::profile::Folder()) / L"addon" / kFOLDER;
	std::string file = ReadAll(File());
	for(char &c : file) if(c == '\r' || c == '\n') c = '/';
	VrvLog("TEST boxes %s: switches %d %d, network %d; objective %d, info %d, chat %d, scores %d %d; VRV-boxes.txt '%s'; %s %s; %s %s", phase,
		IFace_GetInteger(kOBJECTIVE_VAR), IFace_GetInteger(kSTATS_VAR), IsNetworkOn() ? 1 : 0, IFace_IsActive("ObjectiveDisplay") ? 1 : 0,
		IFace_IsActive("InfoDisplay") ? 1 : 0, IFace_IsActive("StatsPanel.Messages") ? 1 : 0, IFace_IsActive("StatsPanel.TimeMessage") ? 1 : 0,
		IFace_IsActive("StatsPanel.ScoreColumn0") ? 1 : 0, file.c_str(), kINFO_FILE, FirstLine(folder / kINFO_FILE).c_str(), kSTATS_FILE,
		FirstLine(folder / kSTATS_FILE).c_str());
}

} // namespace

void TestTick()
{
	using clock = std::chrono::steady_clock;
	static clock::time_point s_Start;
	static int s_Step = -1;
	if(s_Step < 0) { s_Start = clock::now(); s_Step = 0; }
	const long long since = std::chrono::duration_cast<std::chrono::milliseconds>(clock::now() - s_Start).count();
	struct Step { long long at; void (*run)(); };
	static const Step kSTEPS[] = {
		{ 10000, [] {
			LogBoxes("start");
			AddObjective("VRV test: an objective", 0xFF40FF40, 30.0f);
			// A local game has no scoreboard: its parts shown as a network
			// game shows them, where the layout puts them.
			for(const char *name : kSCORE_PARTS) IFace_Activate((std::string("|StatsPanel.") + name).c_str());
		} },
		{ 12000, [] { LogBoxes("objective"); Signal("a"); } },
		{ 14000, [] {
			char set[8] = "";
			size_t size = 0;
			const int value = getenv_s(&size, set, sizeof(set), "VRV_BOXES_SET") == 0 && !strcmp(set, "off") ? 0 : 1;
			IFace_SetInteger(kOBJECTIVE_VAR, value);
			IFace_SetInteger(kSTATS_VAR, value);
		} },
		{ 16000, [] { LogBoxes("set"); Signal("done"); } },
	};
	if(s_Step < static_cast<int>(sizeof(kSTEPS) / sizeof(kSTEPS[0])) && since >= kSTEPS[s_Step].at) kSTEPS[s_Step++].run();
}
#endif

} }
