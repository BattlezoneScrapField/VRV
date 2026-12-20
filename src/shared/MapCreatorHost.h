#pragma once
// The mission side of a Map Creator map (MapCreator.h makes its files). The
// blank and new maps name Instant.dll, which plays them as a sandbox
// (InstantMission.cpp): VRV's core (jet, shields, HUD, orders) without
// computers, a base or an end (T-452). Maps made before name VrvPrepare.dll
// (MapPreparation.cpp), which only hosts the editor. Both read the map's
// .inf [VRV] section here.
#include <ScriptUtils.h>
#include "MapCreator.h"
#include "ProfilePath.h"
#include "VrvLog.h"
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <string>
#include <system_error>

namespace vrv { namespace mapcreator {

// The newest file of this name under <profile>\addon, or nothing: a map the
// editor saved in this game is not in the game's file list until the next
// start (LoadFile does not find it), and the folder its Save opens is addon.
inline std::filesystem::path NewestInAddon(const std::string &file)
{
	namespace fs = std::filesystem;
	const std::wstring profile = vrv::profile::Folder();
	if(profile.empty() || file.empty()) return fs::path();
	const fs::path wanted(file);
	fs::path newest;
	fs::file_time_type when{};
	std::error_code error;
	for(fs::recursive_directory_iterator it(fs::path(profile) / L"addon", fs::directory_options::skip_permission_denied, error), end; !error && it != end; it.increment(error))
	{
		if(!it->is_regular_file(error) || _wcsicmp(it->path().filename().c_str(), wanted.c_str())) continue;
		const fs::file_time_type at = it->last_write_time(error);
		if(error) { error.clear(); continue; }
		if(newest.empty() || at > when) { newest = it->path(); when = at; }
	}
	return newest;
}

// A file beside the loaded map: the game's indexed files first, then the
// newest copy under the profile's addon (one saved this session).
inline std::string MapSidecar(const std::string &file)
{
	size_t count = 0;
	LoadFile(file.c_str(), nullptr, count);
	if(count > 64U * 1024U) return std::string();
	if(count)
	{
		std::string bytes(count, '\0');
		if(!LoadFile(file.c_str(), &bytes[0], count)) return std::string();
		bytes.resize(count);
		return bytes;
	}
	const std::filesystem::path saved = NewestInAddon(file);
	if(saved.empty()) return std::string();
	std::ifstream in(saved, std::ios::binary);
	if(!in) return std::string();
	std::string bytes((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
	return bytes.size() > 64U * 1024U ? std::string() : bytes;
}

// The loaded map's .inf with its separately stored [VRV] metadata appended
// ([VRV] section, Inf), or nothing.
inline std::string MissionInf()
{
	const char *mission = GetMissionFilename();
	const std::string name = mission ? mission : "";
	if(name.size() < 5 || _stricmp(name.c_str() + name.size() - 4, ".bzn")) return std::string();
	const std::string base = name.substr(0, name.size() - 4);
	std::string bytes = MapSidecar(base + ".inf");
	const std::string meta = MapSidecar(base + ".vrvmeta");
	if(!meta.empty() && VrvSection(bytes).empty())
	{
		while(!bytes.empty() && (bytes.back() == '\n' || bytes.back() == '\r')) bytes.pop_back();
		if(!bytes.empty()) bytes += "\r\n\r\n";
		bytes += meta;
	}
	return bytes;
}

// A map played as a sandbox: Map Creator's blank (no .inf; "New blank map"
// opens it) and every map made from it ([VRV] sandbox = 1).
inline bool SandboxMap(const std::string &inf)
{
	const char *mission = GetMissionFilename();
	return Sandbox(inf) || (mission && !_stricmp(mission, (std::string(kTEMPLATE) + ".bzn").c_str()));
}

// The chosen craft (kCRAFTS ride; without one, as the blank, the craft the
// player sits in), as its VSR variant when the game has one: VRV's crafts
// drive with VSR's physics, never stock (T-455, T-456). The player changes
// into it once; a map saved from the editor already holds it.
inline void RideChosenCraft(const std::string &inf)
{
	const Handle old = GetPlayerHandle();
	char craft[64] = "";
	if(!old || !GetObjInfo(old, Get_CFG, craft)) return;
	std::string chosen = Ride(inf);
	// player.odf is the stock ISDF tank.
	if(chosen.empty()) chosen = _stricmp(craft, "player") ? craft : "ivtank";
	const std::string variant = chosen + "_vsr";
	const std::string ride = DoesODFExist(variant.c_str()) ? variant : chosen;
	if(!_stricmp(craft, ride.c_str())) return;
	if(!DoesODFExist(ride.c_str())) { VrvLog("Map Creator: no %s here, the player stays in %s", ride.c_str(), craft); return; }
	const int team = GetTeamNum(old);
	Matrix where;
	GetPosition(old, where);
	const Handle ship = BuildObject(ride.c_str(), team, where);
	if(!ship) { VrvLog("Map Creator: %s could not be built, the player stays in %s", ride.c_str(), craft); return; }
	SetAsUser(ship, team);
	RemoveObject(old);
	VrvLog("Map Creator: the player changes from %s into %s", craft, ride.c_str());
}

} }
