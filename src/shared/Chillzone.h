#pragma once
// Chillzone (T-493): vacuum34's training and showcase ground, the first map
// (The old map itself, a 2.0.206 conversion, was removed from VRV in
// November 2026: the owner is making a new training ground for these hooks.
// The [VRV] chill section and the spawner/weapon recipe stay the entry point,
// so a new map only has to name the kinds it wants.)
// of Instant Action and a friendly free-for-all in MPI. The map plays as it
// did in the owner's addon: its own units (the "_vsr_n" kinds) leave no scrap,
// no scorch and no wreck, its spawners make piloted units, and its units fire
// the owner's brighter weapons. This header has no game calls: the startup
// (MapPreparation.cpp) makes the kinds, InstantMission and Strategy02 play
// the map, tools/tests/ChillzoneTests.cpp checks it all.
//
// The kinds are made from the installed VSR files they name, with the
// owner's lines added (data/Chillzone/vrv_chillzone.txt), so no VSR file
// travels with VRV. The weapons and the spawner are the owner's own files
// under VRV names (chillzone/SOURCES.md), and only these kinds carry them:
// the game's weapons stay as they are on every other map.
#include "RuntimeAi.h"
#include <cmath>
#include <functional>
#include <map>
#include <set>
#include <string>
#include <vector>

namespace vrv { namespace chillzone {

using vrv::runtime::Lower;
using vrv::runtime::Trim;

// The kinds' recipe, shipped beside the map's weapons.
constexpr char kRECIPE[] = "vrv_chillzone.txt";
// The kinds MPI offers (svar4 of the map's .inf).
constexpr char kVEHICLES[] = "vrvcz_vehicles.odf";

// A value of the .inf's [VRV] section, as written (spaces kept inside).
inline std::string InfValue(const std::string &inf, const std::string &key)
{
	bool section = false;
	for(const auto &raw : vrv::runtime::Lines(inf))
	{
		const auto line = Trim(raw);
		if(!line.empty() && line[0] == '[') { section = Lower(line) == "[vrv]"; continue; }
		const auto at = line.find('=');
		if(!section || at == std::string::npos || Lower(Trim(line.substr(0, at))) != key) continue;
		auto value = Trim(line.substr(at + 1));
		const auto comment = value.find("//");
		if(comment != std::string::npos) value = Trim(value.substr(0, comment));
		return vrv::runtime::Unquote(value);
	}
	return std::string();
}

// The map's .inf says it is Chillzone ([VRV] chill = 1).
inline bool Chill(const std::string &inf) { return InfValue(inf, "chill") == "1"; }

// A number of the [VRV] section, or the fallback.
inline float Number(const std::string &inf, const std::string &key, float fallback)
{
	const auto text = InfValue(inf, key);
	if(text.empty() || text.size() > 16 || text.find_first_not_of("-+.0123456789") != std::string::npos) return fallback;
	const float value = static_cast<float>(atof(text.c_str()));
	return std::isfinite(value) ? value : fallback;
}

// The teams of the map's own opponents ([VRV] hostile = 5 13 14): every other
// team of 1..15 is on the players' side.
inline std::set<int> Hostile(const std::string &inf)
{
	std::set<int> teams;
	std::string text = InfValue(inf, "hostile");
	for(char &c : text) if(c == ',' || c == '_') c = ' ';
	size_t at = 0;
	while(at < text.size())
	{
		const auto end = text.find(' ', at);
		const auto part = text.substr(at, end == std::string::npos ? std::string::npos : end - at);
		if(!part.empty() && part.size() <= 2 && part.find_first_not_of("0123456789") == std::string::npos)
		{
			const int team = atoi(part.c_str());
			if(team >= 1 && team <= 15) teams.insert(team);
		}
		if(end == std::string::npos) break;
		at = end + 1;
	}
	return teams;
}

// The craft a race rides on the map: the scouts of the owner's kinds.
struct Ride { int race; const char *odf; const char *label; };
static const Ride kRIDES[] = {
	{ 'i', "ivscout_vsr_n", "ISDF Scout" },
	{ 'f', "fvscout_vsr_n", "Scion Drone" },
	{ 'e', "evscout_vsr_n", "Hadean Xypos" },
};
inline const Ride &RideOf(int race)
{
	for(const auto &ride : kRIDES) if(ride.race == race) return ride;
	return kRIDES[0];
}

// Where team t starts and comes back in MPI: on a ring of 30 m about the
// map's start ([VRV] spawnx, spawnz), one place a team; the same on every
// machine.
inline void Spot(int team, float anchorX, float anchorZ, float &x, float &z)
{
	const float angle = static_cast<float>(((team % 12) + 12) % 12) * 0.5235988f;
	x = anchorX + 30.0f * cosf(angle);
	z = anchorZ + 30.0f * sinf(angle);
}

// The recipe: "odf <kind> <parent> <flags>" makes <kind>.odf from the
// installed <parent>.odf; flags g: no scrap and no scorch ([GameObjectClass]),
// c: a craft that does not eject its pilot, leaves no scorch and no wreck,
// and carries the map's weapons; "-" none. "weapon <game's> <map's>" names a
// weapon the kinds carry in its place.
struct Recipe
{
	struct Kind { std::string name, parent, flags; };
	std::vector<Kind> kinds;
	std::map<std::string, std::string> weapons;
};
inline Recipe ParseRecipe(const std::string &text)
{
	Recipe recipe;
	auto word = [](const std::string &name) {
		return !name.empty() && name.size() <= 60 && name.find_first_not_of("abcdefghijklmnopqrstuvwxyz0123456789_-") == std::string::npos;
	};
	for(const auto &raw : vrv::runtime::Lines(text))
	{
		const auto line = Lower(Trim(raw.substr(0, raw.find("//"))));
		if(line.empty()) continue;
		std::vector<std::string> parts;
		for(size_t at = 0; at < line.size();)
		{
			const auto start = line.find_first_not_of(" \t", at);
			if(start == std::string::npos) break;
			const auto end = line.find_first_of(" \t", start);
			parts.push_back(line.substr(start, end == std::string::npos ? std::string::npos : end - start));
			at = end == std::string::npos ? line.size() : end;
		}
		if(parts.size() == 4 && parts[0] == "odf" && word(parts[1]) && word(parts[2]) &&
			parts[3].find_first_not_of("gc-") == std::string::npos && parts[1] != parts[2])
			recipe.kinds.push_back({ parts[1], parts[2], parts[3] });
		else if(parts.size() == 3 && parts[0] == "weapon" && word(parts[1]) && word(parts[2]))
			recipe.weapons[parts[1]] = parts[2];
		else
			throw std::runtime_error("Chillzone recipe line not understood: " + line);
	}
	if(recipe.kinds.empty() || recipe.kinds.size() > 512) throw std::runtime_error("Chillzone recipe has no kinds");
	return recipe;
}

// A key of an installed kind or the kinds it inherits ([GameObjectClass]
// classLabel), through read (an .odf's text, empty when absent).
inline std::string Inherited(const std::function<std::string(const std::string&)> &read, std::string name,
	const std::string &section, const std::string &key)
{
	std::set<std::string> seen;
	for(int depth = 0; depth < 8 && seen.insert(name).second; ++depth)
	{
		const auto text = read(name + ".odf");
		if(text.empty()) return std::string();
		const auto ini = vrv::runtime::ParseIni(text);
		const auto value = vrv::runtime::IniValue(ini, section, key);
		if(!value.empty()) return value;
		name = Lower(vrv::runtime::Unquote(vrv::runtime::IniValue(ini, "gameobjectclass", "classlabel")));
		if(name.empty()) return std::string();
	}
	return std::string();
}

// The map's weapon in place of a game's one ("gminigun_c" or "gminigun_c.odf",
// any case), or nothing.
inline std::string Mapped(const Recipe &recipe, std::string weapon)
{
	weapon = Lower(Trim(weapon));
	if(weapon.size() > 4 && weapon.compare(weapon.size() - 4, 4, ".odf") == 0) weapon.resize(weapon.size() - 4);
	const auto it = recipe.weapons.find(weapon);
	return it == recipe.weapons.end() ? std::string() : it->second;
}

// The kinds' files, by the recipe. A kind whose parent is not installed is
// left out and named in missing.
inline std::map<std::string, std::string> Project(const Recipe &recipe,
	const std::function<std::string(const std::string&)> &read, std::vector<std::string> *missing = nullptr)
{
	using vrv::runtime::Set;
	std::map<std::string, std::string> out;
	for(const auto &kind : recipe.kinds)
	{
		const auto parent = read(kind.parent + ".odf");
		if(parent.empty()) { if(missing) missing->push_back(kind.name); continue; }
		auto lines = vrv::runtime::Lines(parent);
		lines.insert(lines.begin(), "// VRV: " + kind.name + ", Chillzone's " + kind.parent + " (vacuum34's lines below, T-493).");
		if(kind.flags.find('g') != std::string::npos)
		{
			Set(lines, "gameobjectclass", "candropscrap", "false");
			Set(lines, "gameobjectclass", "leaveexplodescorch", "false");
		}
		if(kind.flags.find('c') != std::string::npos)
		{
			Set(lines, "craftclass", "canaieject", "false");
			Set(lines, "craftclass", "ejectratio", "0.0");
			Set(lines, "craftclass", "leaveexplodescorch", "false");
			// No VRV wreck either (ClassicWrecks.cpp): the craft dies as the
			// owner's map had it.
			Set(lines, "vrvwreck", "odf", "\"none\"");
			for(int slot = 1; slot <= 5; ++slot)
			{
				const auto key = "weaponname" + std::to_string(slot);
				const auto weapon = Lower(vrv::runtime::Unquote(Inherited(read, kind.parent, "gameobjectclass", key)));
				const auto mapped = recipe.weapons.find(weapon);
				if(mapped != recipe.weapons.end()) Set(lines, "gameobjectclass", key, "\"" + mapped->second + "\"");
			}
		}
		out[kind.name + ".odf"] = vrv::runtime::Join(lines);
	}
	return out;
}

} }
