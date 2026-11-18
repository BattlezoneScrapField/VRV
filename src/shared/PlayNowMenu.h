#pragma once
// The menu side of PLAY NOW, MPI NOW and the presets, shared by the mission
// DLLs (WorkshopBootstrap.cpp, at every mission start) and VRV's short menu
// trip (MapPreparation.cpp, vrv_trip.bzn): the presets the player set go to
// the profile, and the next PLAY NOW game is drawn from the slot PLAY NOW
// uses (PlayRoll.h).
//
// The shell makes its preset variables again at every return to the menu,
// which empties every string variable (the names and seeds the player typed);
// the values file puts them back. Only the menu makes these variables:
// running their file here would empty the strings too, so the DLL runs
// vrv_menu_guard.cfg, which leaves an existing integer alone.
#include <ScriptUtils.h>
#include "PlayRoll.h"
#include "ProfilePath.h"
#include "VrvLog.h"
#include <Windows.h>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <functional>
#include <map>
#include <stdexcept>
#include <string>
#include <vector>

namespace vrv { namespace playnow {

inline std::string Resource(const char *name)
{
	size_t count = 0;
	LoadFile(name, nullptr, count);
	if(!count || count > 4u * 1024u * 1024u) throw std::runtime_error(std::string("missing or oversized ") + name);
	std::string bytes(count, '\0');
	if(!LoadFile(name, bytes.data(), count)) throw std::runtime_error(std::string("cannot read ") + name);
	bytes.resize(count);
	return bytes;
}
// addon\VRV Menu in the VRV profile (VrvPreferences::MenuFolder).
inline std::filesystem::path MenuFolder()
{
	const auto profile = vrv::profile::Folder();
	if(profile.empty()) throw std::runtime_error("profile path unavailable");
	const auto addon = std::filesystem::path(profile) / L"addon";
	const auto menu = addon / L"VRV Menu";
	CreateDirectoryW(addon.c_str(), nullptr);
	CreateDirectoryW(menu.c_str(), nullptr);
	return menu;
}
// Writes through a temporary copy, so the shell never reads half a file.
inline void ReplaceFile(const std::filesystem::path &path, const std::string &text)
{
	{
		std::ifstream old(path, std::ios::binary);
		if(old && std::string((std::istreambuf_iterator<char>(old)), std::istreambuf_iterator<char>()) == text) return;
	}
	const auto temporary = std::filesystem::path(path.wstring() + L".tmp");
	{
		std::ofstream out(temporary, std::ios::binary | std::ios::trunc);
		out << text;
		if(!out) throw std::runtime_error("cannot write " + path.filename().u8string());
	}
	if(!MoveFileExW(temporary.c_str(), path.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH))
	{
		std::error_code ignored; std::filesystem::remove(temporary, ignored);
		throw std::runtime_error("cannot replace " + path.filename().u8string());
	}
}
// Every mount of this process's MapRuntime sessions stays in the engine's
// file index, and a name in several of them opens the copy mounted FIRST: the
// startup's bzshell_init.cfg, the first trip's vrv_autostart.cfg and pool
// list. A trip's new session alone then changed nothing (pool editor and
// PLAY NOW came back to the main screen). So the copies already mounted are
// rewritten too: only names already there, never a new file. The engine
// reads a file's current content when it opens it.
// FilesFor gives a session's own files (the Font Tool's lines only where that
// session holds their font files, FontTool.h).
inline void RefreshSessions(const std::function<std::map<std::string, std::string>(const std::filesystem::path &)> &filesFor)
{
	const auto folder = profile::Folder();
	if(folder.empty()) return;
	const auto cache = std::filesystem::path(folder) / L"MapRuntime";
	std::error_code error;
	if(!std::filesystem::is_directory(cache, error)) return;
	const std::wstring prefix = L"Session-" + std::to_wstring(GetCurrentProcessId()) + L"-";
	for(const auto &entry : std::filesystem::directory_iterator(cache, error))
	{
		if(!entry.is_directory(error) || entry.path().filename().wstring().compare(0, prefix.size(), prefix)) continue;
		for(const auto &file : filesFor(entry.path()))
		{
			const auto path = entry.path() / file.first;
			if(!std::filesystem::is_regular_file(path, error)) continue;
			try { ReplaceFile(path, file.second); }
			catch(const std::exception &failure) { VrvLog("Menu file %s in %s not refreshed: %s", file.first.c_str(), entry.path().filename().u8string().c_str(), failure.what()); }
		}
	}
}
inline void RefreshSessions(const std::map<std::string, std::string> &files)
{
	RefreshSessions([&files](const std::filesystem::path &) { return files; });
}
inline std::string VarString(const std::string &name, size_t limit)
{
	char value[256] = "";
	IFace_GetString(name.c_str(), value, sizeof(value));
	return playroll::SafeText(value, limit);
}
// The player's text in a values file VRV wrote before: var -> value.
inline std::map<std::string, std::string> SavedStrings(const std::filesystem::path &path)
{
	std::map<std::string, std::string> saved;
	std::ifstream in(path, std::ios::binary);
	std::string line;
	while(std::getline(in, line) && saved.size() < 512)
	{
		const auto open = line.find("Cmd(\""), quote = line.find(" '"), close = line.rfind("'\");");
		if(open != 0 || quote == std::string::npos || close == std::string::npos || close <= quote + 1) continue;
		saved[line.substr(5, quote - 5)] = line.substr(quote + 2, close - quote - 2);
	}
	return saved;
}
// True when the menu made the preset variables (vrv.play.shell is 1).
inline bool MenuReady()
{
	if(!DoesFileExist("vrv_menu_guard.cfg")) return false;
	IFace_Exec("vrv_menu_guard.cfg");
	return IFace_GetInteger("vrv.play.shell") == 1;
}

struct Page
{
	const char *prefix;
	std::vector<std::pair<const char *, int>> keys;	// integer settings and their number of choices
	std::vector<const char *> strings;		// page-wide strings besides the slots' names and seeds
	const wchar_t *file;
	std::vector<std::string> view;		// the settings a slot's rows follow (PlayRoll.h ViewLines)
};
inline Page PlayPage()
{
	Page p{ "vrv.play", {}, { "lastmap", "lastseed" }, L"vrv_play_values.cfg", { "map" } };
	for(int k = 0; k < playroll::KEY_COUNT; ++k) p.keys.push_back({ playroll::KeyName(k), playroll::Choices(k) });
	return p;
}
inline Page MpiPage()
{
	return Page{ "vrv.mpi", { { "map", 5 }, { "players", 6 }, { "myrace", 6 }, { "cpurace", 6 }, { "difficulty", 4 }, { "bases", 5 }, { "force", 4 },
		{ "units", 5 }, { "aces", 6 }, { "sniper", 4 }, { "friendly", 3 }, { "session", 2 }, { "visible", 2 },
		{ "doublehp", 11 }, { "doubleammo", 11 }, { "concurrentextractor", 2 }, { "enhanceaiweapons", 2 } }, { "ownname", "password" }, L"vrv_mpi_values.cfg",
		{ "session", "visible" } };
}

// The ten slots of a page as its values file. Until that file is in the
// game's file list (the game start after it was first written) the shell
// cannot put the strings back, so <prefix>.restored stays 0 and the strings
// typed before come from the file on disk.
inline std::string Values(const Page &page, const std::map<std::string, std::string> &saved)
{
	const std::string prefix = page.prefix;
	const bool restored = IFace_GetInteger((prefix + ".restored").c_str()) == 1;
	const auto typed = [&](const std::string &var, size_t limit) {
		const auto it = saved.find(var);
		return (!restored && it != saved.end()) ? playroll::SafeText(it->second, limit) : VarString(var, limit);
	};
	std::string out = "// VRV writes this file: the presets of this profile (tools/New-MainMenu.ps1 pages).\r\n";
	char line[200];
	const int def = IFace_GetInteger((prefix + ".default").c_str());
	sprintf_s(line, "Cmd(\"%s.default %d\");\r\n", page.prefix, (def >= 1 && def <= 10) ? def : 1); out += line;
	for(const char *s : page.strings)
	{
		const std::string var = prefix + "." + s;
		// The roll sets the last map and seed for the game it starts.
		const std::string value = (std::string(s) == "lastmap" || std::string(s) == "lastseed") ? VarString(var, 63) : typed(var, 40);
		sprintf_s(line, "Cmd(\"%s '%s'\");\r\n", var.c_str(), value.c_str()); out += line;
	}
	std::vector<std::vector<int>> view(10, std::vector<int>(page.view.size(), 0));
	for(int slot = 1; slot <= 10; ++slot)
	{
		const std::string base = prefix + "." + std::to_string(slot) + ".";
		sprintf_s(line, "Cmd(\"%sname '%s'\");\r\n", base.c_str(), typed(base + "name", 31).c_str()); out += line;
		sprintf_s(line, "Cmd(\"%sseed '%s'\");\r\n", base.c_str(), typed(base + "seed", 15).c_str()); out += line;
		for(const auto &key : page.keys)
		{
			int v = IFace_GetInteger((base + key.first).c_str());
			// The stat multipliers hold tens of percent (PlayRoll.h), the
			// others the index of their choice.
			if(playroll::IsStatKey(playroll::KeyFromName(key.first))) v = playroll::StatClamp(v);
			else if(v < 0 || v >= key.second) v = 0;
			sprintf_s(line, "Cmd(\"%s%s %d\");\r\n", base.c_str(), key.first, v); out += line;
			for(size_t k = 0; k < page.view.size(); ++k) if(page.view[k] == key.first) view[slot - 1][k] = v;
		}
	}
	if(prefix == "vrv.play") out += std::string(playroll::kLAYOUT_LINE) + "\r\n";
	// The page shown again as these values want it, on the slot it was left on.
	out += playroll::ViewLines("vrv_" + prefix.substr(4), page.view, view, IFace_GetInteger((prefix + ".slot").c_str()));
	sprintf_s(line, "Cmd(\"%s.restored 1\");\r\n", page.prefix); out += line;
	return out;
}

// A Play Presets values file from before the current preset order, moved to
// it (PlayRoll.h MigratePresets). Empty when the file needs nothing.
inline std::string MigratedPlayValues(const std::filesystem::path &path)
{
	std::ifstream in(path, std::ios::binary);
	if(!in) return std::string();
	const std::string text((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
	in.close();
	const std::string moved = playroll::MigratePresets(text, Resource("vrv_play_vars.cfg"));
	return moved == text ? std::string() : moved;
}
// At game start, before the menu reads the file (VRV's map preparation).
inline void MigrateStoredPresets()
{
	try {
		const auto path = MenuFolder() / PlayPage().file;
		const auto moved = MigratedPlayValues(path);
		if(moved.empty()) return;
		ReplaceFile(path, moved);
		VrvLog("Play Presets: the profile's slots moved to the current order (Vacuum Map Pack on 2, Classic Duel on 3)");
	} catch(const std::exception &error) {
		VrvLog("Play Presets: the profile's slots not moved: %s", error.what());
	}
}

struct Saved { std::string play, mpi; };
// Stores both pages in the profile and returns their text. A values file in
// the old order wins over the menu's variables, which still show that order.
inline Saved Persist()
{
	const auto menu = MenuFolder();
	Saved saved;
	const auto play = PlayPage();
	saved.play = MigratedPlayValues(menu / play.file);
	if(!saved.play.empty()) VrvLog("Play Presets: the profile's slots moved to the current order");
	else saved.play = Values(play, SavedStrings(menu / play.file));
	ReplaceFile(menu / play.file, saved.play);
	if(IFace_GetInteger("vrv.mpi.shell") == 1)
	{
		const auto mpi = MpiPage();
		saved.mpi = Values(mpi, SavedStrings(menu / mpi.file));
		ReplaceFile(menu / mpi.file, saved.mpi);
	}
	return saved;
}

// The map pools of the Play Presets slots (PlayRoll.h Pools). Until the
// player stores one, the starter pools hold.
inline std::filesystem::path PoolsPath() { return MenuFolder() / L"vrv_play_pools.txt"; }
inline playroll::Pools LoadPools(const std::vector<playroll::MapEntry> &maps)
{
	playroll::Pools pools;
	{
		std::ifstream in(PoolsPath(), std::ios::binary);
		if(in) pools = playroll::ParsePools(std::string((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>()));
	}
	if(!pools.stored) pools = playroll::DefaultPools(maps);
	// Reset to default on a Play Presets slot marks its pool (the menu cannot
	// write this file): the slot takes its starter pool back here.
	const auto defaults = playroll::DefaultPools(maps);
	bool reset = false;
	for(int s = 1; s <= 10; ++s)
	{
		const std::string mark = "vrv.play." + std::to_string(s) + ".poolreset";
		if(IFace_GetInteger(mark.c_str()) != 1) continue;
		IFace_SetInteger(mark.c_str(), 0);
		pools.slot[s] = defaults.slot[s];
		reset = true;
		VrvLog("Map pool of slot %d: back to its default (%d maps)", s, static_cast<int>(pools.slot[s].size()));
	}
	if(reset && pools.stored) ReplaceFile(PoolsPath(), playroll::FormatPools(pools));
	return pools;
}
// The pool editor's trips (vrv.play.trip 5..10, MapPreparation.cpp) for the
// slot open on the Play Presets page: 5 opens the editor, 6 adds and 7
// removes the map selected in its list, 8 empties the pool (every map), 9
// takes vacuum34's maps, 10 adds or removes the map double-clicked. The list
// shows only maps that suit the slot's Map setting (Random FFA: FFA maps),
// and only those join. Returns the editor's lists (vrv_pool_list.cfg);
// Selected is the map to select again on the way back.
inline std::string PoolTrip(int mode, std::string *Selected = nullptr)
{
	using namespace playroll;
	int slot = IFace_GetInteger("vrv.play.slot");
	if(slot < 1 || slot > 10) slot = 1;
	int mapChoice = IFace_GetInteger(("vrv.play." + std::to_string(slot) + ".map").c_str());
	if(mapChoice < 0 || mapChoice >= Choices(Map)) mapChoice = 0;
	const std::string kind = FitName(mapChoice), aKind = (mapChoice == 2 ? "an " : "a ") + kind;
	const auto maps = ParseMaps(Resource("vrv_playnow_maps.txt"));
	auto pools = LoadPools(maps);
	auto &pool = pools.slot[slot];
	std::string note;
	// The shell's selection does not reach the trip: the selected map's .inf
	// left its number (MapId) in options.instant.float30, taken once here.
	// shell.instant.name serves when it is there (read as it is: VarString
	// drops backslashes; FindMap takes a file, a path or a shown name).
	const float number = IFace_GetFloat("options.instant.float30");
	IFace_SetFloat("options.instant.float30", 0.0f);
	char selected[256] = "";
	IFace_GetString("shell.instant.name", selected, sizeof(selected));
	std::string pick;
	for(const char *c = selected; *c && pick.size() < 120; ++c) if(*c >= 32 && *c < 127) pick += *c;
	const MapEntry *picked = FindMapId(maps, static_cast<int>(number + 0.5f));
	if(picked) pick = picked->file;
	else picked = FindMap(maps, pick);
	bool changed = false;
	if(mode == 10 && picked)
	{
		bool in = false;
		for(const auto &f : pool) in = in || Folded(f) == Folded(picked->file);
		mode = in ? 7 : 6;
	}
	else if(mode == 10) note = "Double-click a map in the list on the left.";
	if(mode == 6 && picked && !Fits(*picked, mapChoice))
		note = "Not added: " + ShownName(maps, picked->file) + " is not " + aKind + " map (this slot's Map setting).";
	else if(mode == 6 || mode == 7)
	{
		changed = SetInPool(pool, maps, pick, mode == 6);
		if(!picked) note = "Pick a map in the list on the left first.";
		else if(!changed) note = ShownName(maps, picked->file) + (mode == 6 ? " is in the pool already." : " is not in the pool.");
	}
	else if(mode == 8) { changed = !pool.empty(); pool.clear(); }
	else if(mode == 9)
	{
		std::vector<std::string> own;
		for(const auto &f : DefaultPools(maps).slot[2]) if(const MapEntry *m = FindMap(maps, f)) if(Fits(*m, mapChoice)) own.push_back(f);
		if(own.empty()) note = "None of vacuum34's maps is " + aKind + " map: the pool stays as it was.";
		else { changed = own != pool; pool = own; }
	}
	if(changed || !pools.stored)
	{
		pools.stored = true;
		ReplaceFile(PoolsPath(), FormatPools(pools));
	}
	static const char *const what[] = { "opened", "added", "removed", "emptied (every map)", "set to vacuum34's maps", "not changed" };
	VrvLog("Map pool of slot %d (Map %d): %s%s, %d maps%s%s", slot, mapChoice, what[(mode >= 5 && mode <= 10) ? mode - 5 : 0],
		(mode == 6 || mode == 7) ? (" " + std::string(changed ? picked->file : "nothing") + " (selected '" + pick + "'" + (picked ? "" : ", not in the map list") + ")").c_str() : "",
		static_cast<int>(pool.size()), note.empty() ? "" : ": ", note.c_str());
	if(Selected) *Selected = picked ? picked->file : std::string();
	return PoolListFile(slot, VarString("vrv.play." + std::to_string(slot) + ".name", 31), pool, maps, mapChoice, note) +
		PoolMapsFile(slot, pool, maps, mapChoice);
}

// The Play Presets row with the last PLAY NOW map (vrv_last_map.cfg).
inline std::string LastMapText()
{
	return playroll::LastMapFile(playroll::ParseMaps(Resource("vrv_playnow_maps.txt")), VarString("vrv.play.lastmap", 63));
}

// T-699: a new player's first PLAY NOW is the introductory map, Imposter,
// with deliberately gentle settings; the marker is written when that game
// starts, so the first draw stays available until it is actually played.
inline std::filesystem::path IntroMarker() { return MenuFolder() / L"vrv_play_intro.txt"; }
inline bool IntroPlayed()
{
	std::error_code error;
	return std::filesystem::exists(IntroMarker(), error);
}

// The game PLAY NOW starts next, drawn from the slot it uses now, or from
// the given one (Play Presets' own PLAY NOW plays the slot on screen).
inline playroll::Roll DrawNext(const std::string &playValues, int shown = 0)
{
	using namespace playroll;
	int slot = shown ? shown : IFace_GetInteger("vrv.play.default");
	if(slot < 1 || slot > 10) slot = 1;
	Preset preset;
	for(int k = 0; k < KEY_COUNT; ++k)
	{
		const int v = IFace_GetInteger(("vrv.play." + std::to_string(slot) + "." + KeyName(k)).c_str());
		preset.value[k] = (v >= 0 && v < Choices(k)) ? v : 0;
	}
	// The values just stored hold the seed the player typed (Values()).
	const std::string seedVar = "vrv.play." + std::to_string(slot) + ".seed";
	std::string seedText;
	{
		const std::string key = "Cmd(\"" + seedVar + " '";
		const auto at = playValues.find(key);
		if(at != std::string::npos)
		{
			const auto end = playValues.find("'\");", at + key.size());
			if(end != std::string::npos) seedText = playValues.substr(at + key.size(), end - at - key.size());
		}
	}
	uint32_t seed = 0;
	if(!ParseSeed(seedText, seed))
	{
		LARGE_INTEGER now{}; QueryPerformanceCounter(&now);
		seed = static_cast<uint32_t>(now.QuadPart ^ (now.QuadPart >> 32) ^ (GetTickCount64() * 2654435761ull) ^ (GetCurrentProcessId() << 16));
	}
	const auto all = ParseMaps(Resource("vrv_playnow_maps.txt"));
	if(all.empty()) throw std::runtime_error("the map list is empty");
	// T-699: while the introductory game is unplayed and the slot's Map is
	// Random, draw Imposter with settings a first game can teach from. A slot
	// with a chosen map is the player's own decision and is left alone.
	const playroll::MapEntry *intro = nullptr;
	if(!IntroPlayed() && preset.value[Map] == 0)
		for(const auto &m : all) if(m.file == "imposter.bzn") { intro = &m; break; }
	if(intro)
	{
		preset.value[Map] = 0;         // Random, with Imposter the only map below
		preset.value[MyRace] = 4;      // ISDF
		preset.value[CpuRace] = 3;     // Scion
		preset.value[Difficulty] = 1;  // Easy
		preset.value[CpuForce] = 1;    // Small
		preset.value[MyForce] = 3;     // Huge
		preset.value[CpuScrap] = 1;    // None
		preset.value[Bases] = 1;
		preset.value[Aip] = 2;         // Boxhead Easy
		preset.value[Aces] = 1;        // Off
		preset.value[Sniper] = 1;      // Off
		preset.value[Respawn] = 1;     // Off
		preset.value[Bonus] = 1;       // None
		preset.value[Commander] = 2;   // On
		VrvLog("PLAY NOW first game: Imposter, ISDF vs Scion, easy (T-699)");
	}
	// The slot's map pool, only maps that suit its Map setting (all such maps
	// when the pool has none). Same as last plays the last map, in the pool or not.
	auto maps = SlotMaps(all, LoadPools(all).slot[slot], preset.value[Map]);
	if(intro) maps.assign(1, *intro);
	const auto lastMap = VarString("vrv.play.lastmap", 63);
	if(preset.value[Map] == 4)
		if(const MapEntry *last = FindMap(all, lastMap)) if(!FindMap(maps, last->file)) maps.push_back(*last);
	auto roll = Draw(preset, seed, maps, lastMap);
	VrvLog("PLAY NOW next game (slot %d, %d of %d maps): %s", slot, static_cast<int>(maps.size()), static_cast<int>(all.size()), roll.summary.c_str());
	return roll;
}

// The game a PLAY NOW roll started: its seed in VRV.log and on screen.
inline void NoteStartedGame()
{
	if(IFace_GetInteger("vrv.play.pending") != 1) return;
	IFace_SetInteger("vrv.play.pending", 0);
	// T-699: the introductory draw is done once that game starts, not when
	// the menu merely redraws it.
	if(!IntroPlayed() && VarString("vrv.play.lastmap", 63) == "imposter.bzn")
	{
		std::ofstream out(IntroMarker(), std::ios::binary | std::ios::trunc);
		if(out) out << "VRV's introductory PLAY NOW game was played; later draws are the preset's own.\r\n";
		VrvLog("PLAY NOW: the introductory Imposter game started; the next draw is the preset's own");
	}
	// Console Cmd cannot write the engine's CONST race variables. Apply the
	// roll's writable handoff before the mission reads its starting settings.
	const int mine = IFace_GetInteger("vrv.play.startmyrace"), theirs = IFace_GetInteger("vrv.play.starthisrace");
	const char races[] = { 'i', 'f', 'e', 'c' };
	int myIndex = -1, hisIndex = -1;
	for(int i = 0; i < 4; ++i) { if(mine == races[i]) myIndex = i; if(theirs == races[i]) hisIndex = i; }
	if(myIndex >= 0 && hisIndex >= 0)
	{
		IFace_SetInteger("options.instant.awarev13", 1);
		IFace_SetInteger("options.instant.myraceidx", myIndex);
		IFace_SetInteger("options.instant.hisraceidx", hisIndex);
		IFace_SetInteger("options.instant.myrace", mine);
		IFace_SetInteger("options.instant.hisrace", theirs);
		VrvLog("PLAY NOW races: %c vs %c (SDK handoff)", mine, theirs);
	}
	IFace_SetInteger("vrv.play.startmyrace", 0);
	IFace_SetInteger("vrv.play.starthisrace", 0);
	const auto seed = VarString("vrv.play.lastseed", 15);
	VrvLog("PLAY NOW: this game is seed %s", seed.c_str());
	char text[128];
	sprintf_s(text, "PLAY NOW seed %s (type it into Play Presets > Seed to play this game again)", seed.c_str());
	AddToMessagesBox(text);
}

} }
