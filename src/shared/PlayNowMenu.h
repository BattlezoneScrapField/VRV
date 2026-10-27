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
};
inline Page PlayPage()
{
	Page p{ "vrv.play", {}, { "lastmap", "lastseed" }, L"vrv_play_values.cfg" };
	for(int k = 0; k < playroll::KEY_COUNT; ++k) p.keys.push_back({ playroll::KeyName(k), playroll::Choices(k) });
	return p;
}
inline Page MpiPage()
{
	return Page{ "vrv.mpi", { { "map", 5 }, { "players", 6 }, { "myrace", 6 }, { "cpurace", 6 }, { "difficulty", 4 }, { "bases", 5 }, { "force", 4 },
		{ "units", 5 }, { "aces", 6 }, { "sniper", 4 }, { "friendly", 3 }, { "session", 2 }, { "visible", 2 } }, { "ownname", "password" }, L"vrv_mpi_values.cfg" };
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
	for(int slot = 1; slot <= 10; ++slot)
	{
		const std::string base = prefix + "." + std::to_string(slot) + ".";
		sprintf_s(line, "Cmd(\"%sname '%s'\");\r\n", base.c_str(), typed(base + "name", 31).c_str()); out += line;
		sprintf_s(line, "Cmd(\"%sseed '%s'\");\r\n", base.c_str(), typed(base + "seed", 15).c_str()); out += line;
		for(const auto &key : page.keys)
		{
			const int v = IFace_GetInteger((base + key.first).c_str());
			sprintf_s(line, "Cmd(\"%s%s %d\");\r\n", base.c_str(), key.first, (v >= 0 && v < key.second) ? v : 0); out += line;
		}
	}
	if(prefix == "vrv.play") out += std::string(playroll::kLAYOUT_LINE) + "\r\n";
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
	std::ifstream in(PoolsPath(), std::ios::binary);
	if(in)
	{
		const auto pools = playroll::ParsePools(std::string((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>()));
		if(pools.stored) return pools;
	}
	return playroll::DefaultPools(maps);
}
// The pool editor's trips (vrv.play.trip 5..9, MapPreparation.cpp) for the
// slot open on the Play Presets page: 5 opens the editor, 6 adds and 7
// removes the map selected in the Instant Action list, 8 empties the pool
// (every map), 9 takes vacuum34's maps. Returns the editor's list file.
inline std::string PoolTrip(int mode)
{
	using namespace playroll;
	int slot = IFace_GetInteger("vrv.play.slot");
	if(slot < 1 || slot > 10) slot = 1;
	const auto maps = ParseMaps(Resource("vrv_playnow_maps.txt"));
	auto pools = LoadPools(maps);
	auto &pool = pools.slot[slot];
	const std::string pick = VarString("shell.instant.name", 63);
	bool changed = false;
	if(mode == 6 || mode == 7) changed = SetInPool(pool, maps, pick, mode == 6);
	else if(mode == 8) { changed = !pool.empty(); pool.clear(); }
	else if(mode == 9) { pool = DefaultPools(maps).slot[2]; changed = true; }
	if(changed || !pools.stored)
	{
		pools.stored = true;
		ReplaceFile(PoolsPath(), FormatPools(pools));
	}
	static const char *const what[] = { "opened", "added", "removed", "emptied (every map)", "set to vacuum34's maps" };
	VrvLog("Map pool of slot %d: %s%s%s, %d maps", slot, what[(mode >= 5 && mode <= 9) ? mode - 5 : 0],
		(mode == 6 || mode == 7) ? " " : "", (mode == 6 || mode == 7) ? (changed ? pick.c_str() : "nothing") : "", static_cast<int>(pool.size()));
	return PoolListFile(slot, VarString("vrv.play." + std::to_string(slot) + ".name", 31), pool);
}

// The game PLAY NOW starts next, drawn from the slot it uses now.
inline playroll::Roll DrawNext(const std::string &playValues)
{
	using namespace playroll;
	int slot = IFace_GetInteger("vrv.play.default");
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
	// The slot's own map pool (every map when it has none).
	const auto maps = PoolMaps(all, LoadPools(all).slot[slot]);
	auto roll = Draw(preset, seed, maps, VarString("vrv.play.lastmap", 63));
	VrvLog("PLAY NOW next game (slot %d, %d of %d maps): %s", slot, static_cast<int>(maps.size()), static_cast<int>(all.size()), roll.summary.c_str());
	return roll;
}

// The game a PLAY NOW roll started: its seed in VRV.log and on screen.
inline void NoteStartedGame()
{
	if(IFace_GetInteger("vrv.play.pending") != 1) return;
	IFace_SetInteger("vrv.play.pending", 0);
	const auto seed = VarString("vrv.play.lastseed", 15);
	VrvLog("PLAY NOW: this game is seed %s", seed.c_str());
	char text[128];
	sprintf_s(text, "PLAY NOW seed %s (type it into Play Presets > Seed to play this game again)", seed.c_str());
	AddToMessagesBox(text);
}

} }
