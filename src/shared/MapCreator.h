#ifndef VRV_MAP_CREATOR_H
#define VRV_MAP_CREATOR_H

// Map Creator's new map (the menu's Start a map page, MapPreparation.cpp
// Trip): the player's choices made into a map's files. Text and bytes only,
// no engine or OS API.
//
// The map is vacuum34's blank (vrv_new_blank.bzn, tools/New-MapTemplates.ps1:
// the player's craft, every path a strategy map needs) under the player's
// name, with terrain files of its own: flat ground of the chosen size and
// height (.ter, Ter below) and the blank's sky settings (.sky). A map without
// a .ter does not start: the game makes the ground from the .trn's [Size],
// then gives up ("Unable to load", game log 2026-10-27). The world (textures,
// light, music) is a stock world's .trn, the game's own file read where the
// game has it.
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <stdexcept>
#include <string>
#include <vector>

namespace vrv { namespace mapcreator {

// The page's rows (tools/New-MainMenu.ps1 $newSettings has the same choices).
static const int kSIZES[] = { 1024, 2048, 3072, 4096 };
static const int kHEIGHTS[] = { 0, 50, 100, 200 };
struct World { const char *label; const char *source; const char *fill; };
// datapak's world seeds, the Playground's desert and a Mars strategy map.
// fill: the game's world textures (baked\Worlds) of the same look, picked by
// eye, for the tile slots the world leaves empty: the editor's Texture tool
// has 16 (0 to 15) and showed the empty ones white (T-451). Trn gives them to
// the empty slots in order and keeps the world's own.
static const World kWORLDS[] = {
	{ "Desert", "isdf.trn", "dark4 street_4 wasteland3 wasteland1 wasteland4 titan3 mars7" },
	{ "Mire", "mire.trn", "grass toxic_2 toxic_8 toxic_9 toxic_3 toxic_4 toxic_5 titan4" },
	{ "Ice", "bane.trn", "plutoice pluto3 pluto8 pluto9 pluto5 pluto4 wasteland5 wasteland6 dark9" },
	{ "Lava", "base_rend.trn", "mars5 rend7 rend8 rend9 rend10 rendlava mars6 titan titan2 wasteland2" },
	{ "Dark", "dark.trn", "core_3 metal5 wasteland2 wasteland6 core_1 metal" },
	{ "Moon", "moon.trn", "wasteland7 wasteland8 mars4 mars3 dark6 dark3 dark2" },
	{ "Pluto", "pluto.trn", "plutoice pluto4 pluto5 pluto8 bane4 bane3 wasteland5 wasteland6" },
	{ "Mars", "rjx-mars.trn", "wasteland1 wasteland3 rend2 rend3 rend7 titan titan3 toxic_1 wasteland4" } };
static const int kTILE_SLOTS = 16;
struct Craft { const char *label; const char *odf; const char *ride; };
// "player" is the blank's own craft (ISDF tank, player.odf). The .bzn holds
// that craft's saved fields, a wingman's, so only another wingman takes its
// place there: a Scion scout (a morph tank) broke the map's load ("SAVEGAME
// CORRUPT AT OFFSET 313", "(morphtank.odf)", game log 2026-10-27). Such a
// craft is a ride: the map starts in an ISDF scout and the host puts the
// player into the ride in its first turn (MapCreatorHost.h), named in the
// map's .inf (Inf, Ride). Every craft rides: the host takes its VSR variant
// (<ride>_vsr, VSR's hover physics, as Instant Action's starting craft) when
// the game has one (T-455).
static const Craft kCRAFTS[] = {
	{ "ISDF tank", "player", "ivtank" }, { "ISDF scout", "ivscout", "ivscout" }, { "Scion scout", "ivscout", "fvscout" },
	{ "Hadean scout", "evscout", "evscout" }, { "Cerberi scout", "cvscout", "cvscout" } };
template<class T, size_t N> constexpr int Count(const T (&)[N]) { return static_cast<int>(N); }

static const char kTEMPLATE[] = "vrv_new_blank";
inline std::string TrimText(const std::string &s)
{
	size_t a = 0, b = s.size();
	while(a < b && (s[a] == ' ' || s[a] == '\t' || s[a] == '\r' || s[a] == '\n')) ++a;
	while(b > a && (s[b - 1] == ' ' || s[b - 1] == '\t' || s[b - 1] == '\r' || s[b - 1] == '\n')) --b;
	return s.substr(a, b - a);
}

struct Choice { int size = 1, height = 0, world = 0, craft = 0; std::string name; };
// A choice out of range (a value from an older menu) is the row's first.
inline int Clamp(int value, int count) { return (value < 0 || value >= count) ? 0 : value; }

// The map's name: letters, digits and _ (a file name the game and its lists
// take), lower case, a letter first, at most 24; none left gives "mymap".
inline std::string SafeName(const std::string &wanted)
{
	std::string name;
	for(char c : wanted)
	{
		if(c >= 'A' && c <= 'Z') c = static_cast<char>(c - 'A' + 'a');
		if((c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '_') name += c;
		else if(c == ' ' || c == '-' || c == '.') name += '_';
		if(name.size() >= 24) break;
	}
	if(name.empty() || !(name[0] >= 'a' && name[0] <= 'z')) name = "map_" + name;
	if(name.size() > 24) name.resize(24);
	if(name == "map_") name = "mymap";
	// VRV's own names (vrv_prepare, vrv_trip, the blank) stay VRV's.
	if(name.compare(0, 4, "vrv_") == 0) name = "my_" + name.substr(4);
	return name;
}

// A BZN string: the records 02 01 00 <length> and 02 <length> 00 <bytes>.
inline std::string StringRecord(const std::string &value)
{
	if(value.empty() || value.size() > 255) throw std::runtime_error("BZN string length out of range");
	const char length = static_cast<char>(value.size());
	return std::string("\x02\x01\x00", 3) + length + std::string("\x02", 1) + length + std::string("\x00", 1) + value;
}
inline size_t FindOnce(const std::string &data, const std::string &pattern, const char *what)
{
	const size_t at = data.find(pattern);
	if(at == std::string::npos || data.find(pattern, at + 1) != std::string::npos)
		throw std::runtime_error(std::string("BZN ") + what + " not found once");
	return at;
}
// Replaces the one string record holding from: a binary BZN has no offsets,
// so the string may change length.
inline std::string SetString(std::string data, const std::string &from, const std::string &to)
{
	const std::string was = StringRecord(from);
	data.replace(FindOnce(data, was, "string"), was.size(), StringRecord(to));
	return data;
}
// The terrain name: one fixed 100-byte record (02 64 00), zero padded.
inline std::string SetTerrain(std::string data, const std::string &from, const std::string &to)
{
	if(to.empty() || to.size() >= 100) throw std::runtime_error("terrain name length out of range");
	const size_t at = FindOnce(data, std::string("\x02\x64\x00", 3) + from + std::string("\x00", 1), "terrain");
	for(size_t i = 0; i < 100; ++i) data[at + 3 + i] = i < to.size() ? to[i] : '\0';
	return data;
}

// The map: the blank under its own name and terrain, with the chosen craft.
// The blank and the map name Instant.dll, which plays them as a sandbox with
// VRV's jet, shields and HUD (MapCreatorHost.h, T-452). Maps made before
// named VrvPrepare.dll, which only hosts the editor.
static const char kHOST_DLL[] = "Instant.dll";
inline std::string Bzn(const std::string &blank, const Choice &choice)
{
	if(blank.compare(0, 7, "version") != 0) throw std::runtime_error("not a BZN");
	FindOnce(blank, StringRecord(kHOST_DLL), "host DLL");
	auto data = SetString(blank, std::string(kTEMPLATE) + ".bzn", choice.name + ".bzn");
	data = SetTerrain(data, kTEMPLATE, choice.name);
	const char *odf = kCRAFTS[Clamp(choice.craft, Count(kCRAFTS))].odf;
	if(std::string(odf) != "player") data = SetString(data, "player", odf);
	return data;
}

// The terrain settings: the world's .trn with its [Size] replaced. The map
// is square, centred on 0,0, eight metres a grid; the tile and colour stay
// the world's (its first texture), the height is the chosen one.
inline std::string Trn(const std::string &world, const Choice &choice)
{
	const int size = kSIZES[Clamp(choice.size, Count(kSIZES))], height = kHEIGHTS[Clamp(choice.height, Count(kHEIGHTS))];
	std::vector<std::string> lines;
	for(size_t start = 0; start < world.size();)
	{
		size_t end = world.find('\n', start);
		if(end == std::string::npos) end = world.size();
		std::string line = world.substr(start, end - start);
		if(!line.empty() && line.back() == '\r') line.pop_back();
		lines.push_back(line);
		start = end + 1;
	}
	auto Trim = [](const std::string &s) { const size_t a = s.find_first_not_of(" \t"); return a == std::string::npos ? std::string() : s.substr(a, s.find_last_not_of(" \t") - a + 1); };
	auto Lower = [](std::string s) { for(auto &c : s) if(c >= 'A' && c <= 'Z') c = static_cast<char>(c - 'A' + 'a'); return s; };
	std::string tile = "1", color = "\"255 255 255 255\"", out;
	bool inSize = false, found = false, inTexture = false;
	// The world's own tile slots and textures, and where its [Texture] ends.
	bool used[kTILE_SLOTS] = {};
	std::vector<std::string> names;
	size_t textureEnd = std::string::npos;
	for(const auto &line : lines)
	{
		const auto trimmed = Trim(line);
		if(!trimmed.empty() && trimmed[0] == '[')
		{
			if(inTexture) textureEnd = out.size();
			inSize = Lower(trimmed.substr(0, 6)) == "[size]";
			inTexture = Lower(trimmed.substr(0, 9)) == "[texture]";
		}
		if(inTexture)
		{
			const size_t eq = trimmed.find('=');
			const auto key = eq == std::string::npos ? std::string() : Lower(Trim(trimmed.substr(0, eq)));
			if(key.compare(0, 11, "tiletexture") == 0 && key.size() > 11 && key.size() <= 13 &&
				key.find_first_not_of("0123456789", 11) == std::string::npos)
			{
				const int slot = std::stoi(key.substr(11));
				if(slot < kTILE_SLOTS) used[slot] = true;
				const auto value = trimmed.substr(eq + 1);
				const size_t open = value.find('"'), close = open == std::string::npos ? open : value.find('"', open + 1);
				if(close != std::string::npos) names.push_back(Lower(value.substr(open + 1, close - open - 1)));
			}
		}
		if(inSize)
		{
			found = true;
			const size_t eq = trimmed.find('=');
			if(eq != std::string::npos)
			{
				const auto key = Lower(Trim(trimmed.substr(0, eq)));
				auto value = Trim(trimmed.substr(eq + 1));
				const size_t comment = value.find("//");
				if(comment != std::string::npos && value.find('"') == std::string::npos) value = Trim(value.substr(0, comment));
				if(key == "tile" && !value.empty()) tile = value;
				if(key == "color" && !value.empty()) color = value;
			}
			continue;
		}
		out += line + "\r\n";
	}
	if(!found) throw std::runtime_error("world without [Size]");
	if(inTexture) textureEnd = out.size();
	// The empty slots, from the world's fill, never a texture it already has.
	std::string fills;
	int slot = 0;
	const std::string fill = kWORLDS[Clamp(choice.world, Count(kWORLDS))].fill;
	for(size_t start = 0; start < fill.size();)
	{
		size_t end = fill.find(' ', start);
		if(end == std::string::npos) end = fill.size();
		const std::string name = fill.substr(start, end - start) + ".tga";
		start = end + 1;
		bool known = false;
		for(const auto &have : names) known = known || have == name;
		if(known) continue;
		while(slot < kTILE_SLOTS && used[slot]) ++slot;
		if(slot >= kTILE_SLOTS) break;
		used[slot] = true;
		names.push_back(name);
		fills += "TileTexture" + std::to_string(slot) + " = \"" + name + "\"\r\n";
	}
	if(textureEnd == std::string::npos) out += "\r\n[Texture]\r\n" + fills;
	else out.insert(textureEnd, fills);
	char head[320];
	std::snprintf(head, sizeof(head), "// VRV Map Creator: %d m, ground at %d m\r\n[Size]\r\nMetersPerGrid = 8.0\r\nHeightGranularity = 0.1\r\n"
		"MinX = %d.0\r\nMinZ = %d.0\r\nWidth = %d.0\r\nDepth = %d.0\r\nHeight = %d.0\r\nTile = %s\r\nColor = %s\r\n\r\n",
		size, height, -size / 2, -size / 2, size, size, height, tile.c_str(), color.c_str());
	return head + out;
}

// The description: its name in the game's lists and on the loading screen
// the world's picture is not (a map without one showed a campaign planet).
// The .inf stays a stock BZCC description file; VRV's own sandbox and ride
// metadata lives beside it in the .vrvmeta sidecar (Meta below).
inline std::string Inf(const Choice &choice)
{
	const int size = kSIZES[Clamp(choice.size, Count(kSIZES))];
	return "[DESCRIPTION]\r\nmissionName = \"" + choice.name + "\"\r\nmapLoadTga = \"intro.dds\"\r\n// VRV Map Creator: " +
		kWORLDS[Clamp(choice.world, Count(kWORLDS))].label + ", " + std::to_string(size) + " m\r\n";
}
// VRV editor metadata stored separately from the stock .inf.
inline std::string Meta(const Choice &choice)
{
	const char *ride = kCRAFTS[Clamp(choice.craft, Count(kCRAFTS))].ride;
	return std::string("[VRV]\r\nsandbox = 1\r\n") + (*ride ? std::string("ride = \"") + ride + "\"\r\n" : std::string());
}
// The [VRV] section of an .inf or .vrvmeta (empty if none): its lines from
// [VRV] up to the next section, keeping the original line endings.
inline std::string VrvSection(const std::string &text)
{
	std::string out;
	bool in = false;
	for(size_t start = 0; start < text.size();)
	{
		size_t end = text.find('\n', start);
		end = end == std::string::npos ? text.size() : end + 1;
		const std::string line = text.substr(start, end - start);
		std::string trimmed;
		for(char c : line) if(c != ' ' && c != '\t' && c != '\r' && c != '\n') trimmed += c;
		if(!trimmed.empty() && trimmed[0] == '[') in = !_stricmp(trimmed.c_str(), "[VRV]");
		if(in) out += line;
		start = end;
	}
	return out;
}

// The same text without its [VRV] section: the stock-clean .inf.
inline std::string WithoutVrvSection(const std::string &text)
{
	std::string out;
	bool in = false;
	for(size_t start = 0; start < text.size();)
	{
		size_t end = text.find('\n', start);
		end = end == std::string::npos ? text.size() : end + 1;
		const std::string line = text.substr(start, end - start);
		std::string trimmed;
		for(char c : line) if(c != ' ' && c != '\t' && c != '\r' && c != '\n') trimmed += c;
		if(!trimmed.empty() && trimmed[0] == '[') in = !_stricmp(trimmed.c_str(), "[VRV]");
		if(!in) out += line;
		start = end;
	}
	return out;
}

// A raw value of a key (case-insensitive, spaces and quotes trimmed) in text.
inline std::string TextValue(const std::string &text, const std::string &key)
{
	std::string lower = text;
	for(char &c : lower) if(c >= 'A' && c <= 'Z') c = static_cast<char>(c - 'A' + 'a');
	std::string k = key;
	for(char &c : k) if(c >= 'A' && c <= 'Z') c = static_cast<char>(c - 'A' + 'a');
	for(size_t start = 0; start < text.size();)
	{
		size_t end = text.find('\n', start);
		end = end == std::string::npos ? text.size() : end + 1;
		std::string line = text.substr(start, end - start);
		size_t k0 = 0;
		while(k0 < line.size() && (line[k0] == ' ' || line[k0] == '\t')) ++k0;
		if(lower.compare(start + k0, k.size(), k) == 0)
		{
			size_t eq = lower.find('=', start + k0 + k.size());
			if(eq != std::string::npos && eq < end)
			{
				std::string value = text.substr(eq + 1, end - eq - 1);
				const size_t slash = value.find("//");
				const size_t quote = value.find('"');
				if(slash != std::string::npos && (quote == std::string::npos || slash < quote)) value.resize(slash);
				size_t a = 0, b = value.size();
				while(a < b && (value[a] == ' ' || value[a] == '\t' || value[a] == '\r' || value[a] == '\n' || value[a] == '"')) ++a;
				while(b > a && (value[b - 1] == ' ' || value[b - 1] == '\t' || value[b - 1] == '\r' || value[b - 1] == '\n' || value[b - 1] == '"')) --b;
				return value.substr(a, b - a);
			}
		}
		start = end;
	}
	return std::string();
}

// The .inf of a sandbox map saved from the editor under a new name (mission,
// "name.bzn"): a stock-clean description with the new missionName.
inline std::string SavedInf(const std::string &old, const std::string &mission)
{
	const std::string name = mission.size() > 4 ? mission.substr(0, mission.size() - 4) : mission;
	if(old.empty()) return "[DESCRIPTION]\r\nmissionName = \"" + name + "\"\r\n";
	const std::string clean = WithoutVrvSection(old);
	std::string out;
	for(size_t start = 0; start < clean.size();)
	{
		size_t end = clean.find('\n', start);
		end = end == std::string::npos ? clean.size() : end + 1;
		std::string line = clean.substr(start, end - start);
		size_t k = 0;
		while(k < line.size() && (line[k] == ' ' || line[k] == '\t')) ++k;
		if(!_strnicmp(line.c_str() + k, "missionName", 11)) line = "missionName = \"" + name + "\"" + (line.find('\r') != std::string::npos ? "\r\n" : "\n");
		out += line;
		start = end;
	}
	return out;
}

// The VRV metadata to keep beside a saved map: the old [VRV] section, or the
// bare sandbox marker for a blank map.
inline std::string SavedMeta(const std::string &old)
{
	const std::string vrv = VrvSection(old);
	return vrv.empty() ? std::string("[VRV]\r\nsandbox = 1\r\n") : vrv;
}

// T-440: A map saved from the blank keeps dllName VrvPrepare.dll (or Instant.dll with
// the blank's strategy paths) and has no .inf. Project it with Strategy02.dll and
// a generated stock strategy .inf so it shows in Instant Action. Unknown native
// lines and sections already in old are preserved; [VRV] moves to the sidecar.
inline std::string StrategyInf(const std::string &name, const std::string &old = std::string())
{
	const std::string defaults =
	       "Aware_v13 = true\r\n"
	       "RaceHuman = 105\r\n"
	       "RaceCPU = 102\r\n"
	       "options_instant_bool1 = 1\r\n"
	       "options_instant_bool2 = 0\r\n"
	       "options_instant_float0 = 1.0\r\n";
	const std::string netvars =
	       "[NetVars]\r\n"
	       "ivar0 = 0\r\n"
	       "ivar1 = 0\r\n"
	       "ivar2 = 2\r\n"
	       "ivar3 = 1\r\n"
	       "ivar5 = 2\r\n"
	       "ivar7 = 0\r\n"
	       "ivar8 = 1\r\n"
	       "ivar12 = 1\r\n"
	       "ivar13 = 102\r\n"
	       "ivar16 = 0\r\n";
	if(old.empty())
		return std::string("// VRV Map Creator strategy map (generated)\r\n") +
		       "[DESCRIPTION]\r\n"
		       "missionName = \"" + name + "\"\r\n"
		       "mapTga = \"intro.dds\"\r\n"
		       "mapDesc = \"\"\r\n"
		       "mapLoadTga = \"intro.dds\"\r\n" + defaults + "\r\n" + netvars;
	const std::string clean = WithoutVrvSection(old);
	// Update missionName and drop the VRV-only ExtraOptions value; the rest of
	// the player's/native map .inf is kept byte for byte.
	std::string out;
	bool hadName = false, hadAware = false, hadHuman = false, hadCpu = false, hadB1 = false, hadB2 = false, hadF0 = false,
	     hadNetVars = false;
	for(size_t start = 0; start < clean.size();)
	{
		size_t end = clean.find('\n', start);
		end = end == std::string::npos ? clean.size() : end + 1;
		std::string line = clean.substr(start, end - start);
		size_t k = 0;
		while(k < line.size() && (line[k] == ' ' || line[k] == '\t')) ++k;
		const char *at = line.c_str() + k;
		std::string body = TrimText(line);
		if(!body.empty() && body[0] == '[') hadNetVars = hadNetVars || !_stricmp(body.c_str(), "[NetVars]");
		if(!_strnicmp(at, "missionName", 11)) { line = "missionName = \"" + name + "\"\r\n"; hadName = true; }
		else if(!_strnicmp(at, "Aware_v13", 9)) hadAware = true;
		else if(!_strnicmp(at, "RaceHuman", 9)) hadHuman = true;
		else if(!_strnicmp(at, "RaceCPU", 7)) hadCpu = true;
		else if(!_strnicmp(at, "options_instant_bool1", 21)) hadB1 = true;
		else if(!_strnicmp(at, "options_instant_bool2", 21)) hadB2 = true;
		else if(!_strnicmp(at, "options_instant_float0", 22)) hadF0 = true;
		else if(!_strnicmp(at, "ExtraOptions", 12) && !_stricmp(TextValue(line, "ExtraOptions").c_str(), "VRV")) { start = end; continue; }
		out += line;
		start = end;
	}
	std::string add;
	if(!hadName) add += "missionName = \"" + name + "\"\r\n";
	if(!hadAware) add += "Aware_v13 = true\r\n";
	if(!hadHuman) add += "RaceHuman = 105\r\n";
	if(!hadCpu) add += "RaceCPU = 102\r\n";
	if(!hadB1) add += "options_instant_bool1 = 1\r\n";
	if(!hadB2) add += "options_instant_bool2 = 0\r\n";
	if(!hadF0) add += "options_instant_float0 = 1.0\r\n";
	if(!add.empty())
	{
		std::string lower = out;
		for(char &c : lower) if(c >= 'A' && c <= 'Z') c = static_cast<char>(c - 'A' + 'a');
		const size_t head = lower.find("[description]");
		const size_t line = head == std::string::npos ? std::string::npos : out.find('\n', head);
		if(line == std::string::npos) out = "[DESCRIPTION]\r\n" + add + out;
		else out.insert(line + 1, add);
	}
	if(!hadNetVars) out += (out.empty() || out.back() == '\n' ? std::string() : std::string("\r\n")) + netvars;
	return out;
}

// Merge a stock .inf with its separate .vrvmeta sidecar for a VRV runtime
// load only: adds the [VRV] section and restores ExtraOptions = "VRV" if the
// metadata asks for it. The file on disk stays stock-clean.
inline std::string VrvInf(const std::string &inf, const std::string &meta)
{
	if(meta.empty()) return inf;
	std::string out = WithoutVrvSection(inf);
	const std::string extra = TextValue(meta, "extraOptions");
	if(!extra.empty())
	{
		std::string lower = out;
		for(char &c : lower) if(c >= 'A' && c <= 'Z') c = static_cast<char>(c - 'A' + 'a');
		if(lower.find("extraoptions") == std::string::npos)
		{
			const size_t head = lower.find("[description]");
			const size_t nl = head == std::string::npos ? std::string::npos : out.find('\n', head);
			const std::string line = "ExtraOptions = \"" + extra + "\"\r\n";
			if(nl == std::string::npos) out += line;
			else out.insert(nl + 1, line);
		}
	}
	std::string section = VrvSection(meta);
	if(section.empty() && (TextValue(meta, "sandbox") == "1" || !TextValue(meta, "ride").empty()))
		section = "[VRV]\r\n" + meta;
	if(!section.empty())
	{
		while(!out.empty() && (out.back() == '\n' || out.back() == '\r')) out.pop_back();
		if(!out.empty()) out += "\r\n\r\n";
		out += section;
	}
	return out;
}

// Checks if a BZN without an .inf was saved from the blank or names VrvPrepare.dll,
// and finds which DLL string it holds.
inline bool NeedsStrategyProjection(const std::string &bzn, std::string &dllFrom)
{
	auto HasString = [&](const std::string &s) {
		if(s.empty() || s.size() > 255) return false;
		const char len = static_cast<char>(s.size());
		const std::string rec = std::string("\x02\x01\x00", 3) + len + std::string("\x02", 1) + len + std::string("\x00", 1) + s;
		return bzn.find(rec) != std::string::npos;
	};
	if(HasString("VrvPrepare.dll")) { dllFrom = "VrvPrepare.dll"; return true; }
	if(HasString("vrvprepare.dll")) { dllFrom = "vrvprepare.dll"; return true; }
	if(HasString("Instant.dll") && (bzn.find("Enemy_11") != std::string::npos || bzn.find("11Patrol1") != std::string::npos)) {
		dllFrom = "Instant.dll"; return true;
	}
	const size_t dllPos = bzn.find("dllName");
	if(dllPos != std::string::npos) {
		const size_t lineEnd = bzn.find_first_of("\r\n", dllPos);
		const std::string line = bzn.substr(dllPos, lineEnd == std::string::npos ? std::string::npos : lineEnd - dllPos);
		if(line.find("VrvPrepare.dll") != std::string::npos || line.find("vrvprepare.dll") != std::string::npos) {
			dllFrom = "VrvPrepare.dll"; return true;
		}
		if(line.find("Instant.dll") != std::string::npos && (bzn.find("Enemy_11") != std::string::npos || bzn.find("11Patrol1") != std::string::npos)) {
			dllFrom = "Instant.dll"; return true;
		}
	}
	return false;
}

// The editor's Save: a map made from the blank still names its sandbox DLL.
// It becomes a normal VRV strategy map, as if it had been projected on the
// next start (T-440), but immediately, so the saved file itself is right.
inline std::string EditorStrategyBzn(std::string bzn, bool &changed)
{
	changed = false;
	for(const char *name : { "Instant.dll", "VrvPrepare.dll", "vrvprepare.dll" })
	{
		if(bzn.find(StringRecord(name)) == std::string::npos) continue;
		bzn = SetString(bzn, name, "Strategy02.dll");
		changed = true;
		break;
	}
	return bzn;
}

// T-718: the editing copy of a map: back to the sandbox DLL the blank names,
// so a map saved as Editing loads and can be edited again without the
// strategy mission (no spawned units). changed is false when it already
// names it, or when the BZN holds no Strategy02.dll record (left as it is).
inline std::string EditingBzn(std::string bzn, bool &changed)
{
	changed = false;
	if(bzn.find(StringRecord(kHOST_DLL)) != std::string::npos) return bzn;
	if(bzn.find(StringRecord("Strategy02.dll")) == std::string::npos) return bzn;
	try
	{
		bzn = SetString(bzn, "Strategy02.dll", kHOST_DLL);
		changed = true;
	}
	catch(...)
	{
	}
	return bzn;
}

// A map saved while riding a VSR craft variant stores the variant ODF name
// in its BZN; stock BZCC has no such ODF. Replace those craft names with the
// stock craft (the ride hint keeps the VRV metadata for runtime selection).
inline std::string ReplaceStringAll(std::string data, const std::string &from, const std::string &to)
{
	const std::string was = StringRecord(from), now = StringRecord(to);
	for(size_t at = data.find(was); at != std::string::npos; at = data.find(was, at + now.size()))
		data.replace(at, was.size(), now);
	return data;
}
inline std::string StockCraftBzn(std::string bzn, bool &changed, std::string *rideHint = nullptr)
{
	changed = false;
	struct Pair { const char *variant, *stock; };
	static const Pair pairs[] = {
		{ "ivtank_vsr", "ivtank" }, { "ivscout_vsr", "ivscout" }, { "fvscout_vsr", "fvscout" }, { "ivrecy_vsr", "ivrecy" },
	};
	for(const auto &pair : pairs)
	{
		if(bzn.find(StringRecord(pair.variant)) == std::string::npos) continue;
		if(rideHint && rideHint->empty() && (!strcmp(pair.stock, "ivtank") || !strcmp(pair.stock, "ivscout") || !strcmp(pair.stock, "fvscout"))) *rideHint = pair.stock;
		bzn = ReplaceStringAll(bzn, pair.variant, pair.stock);
		changed = true;
	}
	return bzn;
}

// The .inf of a map saved as Editing: a Map Creator sandbox with its name
// and no strategy races or [NetVars] the map does not have yet (T-718). The
// sandbox marker itself lives in the .vrvmeta sidecar, not the stock .inf.
inline std::string SandboxInf(const std::string &name)
{
	return "// VRV Map Creator sandbox map (editing)\r\n[DESCRIPTION]\r\nmissionName = \"" + name + "\"\r\n";
}
inline std::string SandboxMeta() { return "[VRV]\r\nsandbox = 1\r\n"; }

// Replaces the DLL name in the BZN with Strategy02.dll.
inline std::string ProjectStrategyBzn(std::string bzn, const std::string &dllFrom)
{
	auto HasString = [&](const std::string &s) {
		if(s.empty() || s.size() > 255) return false;
		const char len = static_cast<char>(s.size());
		const std::string rec = std::string("\x02\x01\x00", 3) + len + std::string("\x02", 1) + len + std::string("\x00", 1) + s;
		return bzn.find(rec) != std::string::npos;
	};
	if(HasString(dllFrom)) return SetString(bzn, dllFrom, "Strategy02.dll");
	const size_t dllPos = bzn.find("dllName");
	if(dllPos != std::string::npos) {
		const size_t lineEnd = bzn.find_first_of("\r\n", dllPos);
		const std::string line = bzn.substr(dllPos, lineEnd == std::string::npos ? std::string::npos : lineEnd - dllPos);
		const size_t at = line.find(dllFrom);
		if(at != std::string::npos) {
			bzn.replace(dllPos + at, dllFrom.size(), "Strategy02.dll");
		}
	}
	return bzn;
}

// A value of an .inf's [VRV] section (Inf above): letters, digits and _, or
// nothing.
inline std::string VrvValue(const std::string &inf, const std::string &key)
{
	bool section = false;
	for(size_t start = 0; start < inf.size();)
	{
		size_t end = inf.find('\n', start);
		if(end == std::string::npos) end = inf.size();
		std::string line;
		for(size_t i = start; i < end; ++i) if(inf[i] != ' ' && inf[i] != '\t' && inf[i] != '\r' && inf[i] != '"') line += inf[i];
		start = end + 1;
		if(!line.empty() && line[0] == '[') { section = line == "[VRV]"; continue; }
		if(!section || line.compare(0, key.size() + 1, key + "=") != 0) continue;
		const std::string value = line.substr(key.size() + 1);
		if(value.empty() || value.size() > 31 || value.find_first_not_of("abcdefghijklmnopqrstuvwxyz0123456789_") != std::string::npos) return std::string();
		return value;
	}
	return std::string();
}
// The ride an .inf names: an ODF name, or nothing.
inline std::string Ride(const std::string &inf) { return VrvValue(inf, "ride"); }
// A Map Creator map, played as a sandbox.
inline bool Sandbox(const std::string &inf) { return VrvValue(inf, "sandbox") == "1"; }

// The ground: flat at the chosen height. A .ter (version 5) is "TERR", 5,
// MinX, MinZ, MaxX, MaxZ (int16, in two-metre cells) and one record per
// 16 x 16 cells; a flat record is 16 bytes with its height the float at byte
// 1. The blank's .ter, written by the game's editor, is nothing but such
// records, and one of them is copied. The bounds, not the .trn's [Size], are
// the world's size (braveliltoaster: [Size] 4096 m, .ter and game 2048 m).
inline std::string Ter(const std::string &blank, const Choice &choice)
{
	if(blank.size() < 32 || blank.compare(0, 8, std::string("TERR\x05\x00\x00\x00", 8)) != 0) throw std::runtime_error("blank terrain is not a version 5 .ter");
	auto Int16 = [&](size_t at) { return static_cast<int>(static_cast<int16_t>(static_cast<uint8_t>(blank[at]) | static_cast<uint8_t>(blank[at + 1]) << 8)); };
	const int width = Int16(12) - Int16(8), depth = Int16(14) - Int16(10);
	if(width <= 0 || depth <= 0 || width % 16 || depth % 16) throw std::runtime_error("blank terrain bounds out of range");
	const std::string zone = blank.substr(16, 16);
	bool flat = zone[0] == 0 && blank.size() == 16 + static_cast<size_t>(width / 16) * static_cast<size_t>(depth / 16) * 16;
	for(size_t at = 32; flat && at < blank.size(); at += 16) flat = blank.compare(at, 16, zone) == 0;
	if(!flat) throw std::runtime_error("blank terrain is not flat");
	const int size = kSIZES[Clamp(choice.size, Count(kSIZES))];
	const float height = static_cast<float>(kHEIGHTS[Clamp(choice.height, Count(kHEIGHTS))]);
	std::string out = blank.substr(0, 8);
	const int16_t half = static_cast<int16_t>(size / 4);
	for(const int16_t bound : { static_cast<int16_t>(-half), static_cast<int16_t>(-half), half, half })
	{
		out += static_cast<char>(bound & 0xff);
		out += static_cast<char>((bound >> 8) & 0xff);
	}
	std::string record = zone;
	std::memcpy(&record[1], &height, sizeof(height));
	const size_t records = static_cast<size_t>(size / 32) * static_cast<size_t>(size / 32);
	out.reserve(out.size() + records * record.size());
	for(size_t i = 0; i < records; ++i) out += record;
	return out;
}

struct Files { std::string bzn, trn, inf, ter, sky, meta; };
inline Files Make(const std::string &blank, const std::string &blankTer, const std::string &blankSky, const std::string &world, Choice choice)
{
	choice.name = SafeName(choice.name);
	if(blankSky.compare(0, 4, "_YKS") != 0) throw std::runtime_error("blank sky is not a .sky");
	return { Bzn(blank, choice), Trn(world, choice), Inf(choice), Ter(blankTer, choice), blankSky, Meta(choice) };
}

} }
#endif
