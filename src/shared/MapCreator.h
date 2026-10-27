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
struct World { const char *label; const char *source; };
// datapak's world seeds, the Playground's desert and a Mars strategy map.
static const World kWORLDS[] = {
	{ "Desert", "isdf.trn" }, { "Mire", "mire.trn" }, { "Ice", "bane.trn" }, { "Lava", "base_rend.trn" },
	{ "Dark", "dark.trn" }, { "Moon", "moon.trn" }, { "Pluto", "pluto.trn" }, { "Mars", "rjx-mars.trn" } };
struct Craft { const char *label; const char *odf; const char *ride; };
// "player" is the blank's own craft (ISDF tank, player.odf). The .bzn holds
// that craft's saved fields, a wingman's, so only another wingman takes its
// place there: a Scion scout (a morph tank) broke the map's load ("SAVEGAME
// CORRUPT AT OFFSET 313", "(morphtank.odf)", game log 2026-10-27). Such a
// craft is a ride: the map starts in an ISDF scout and the editor's host puts
// the player into the ride in its first turn (MapPreparation.cpp), named in
// the map's .inf (Inf, Ride).
static const Craft kCRAFTS[] = {
	{ "ISDF tank", "player", "" }, { "ISDF scout", "ivscout", "" }, { "Scion scout", "ivscout", "fvscout" },
	{ "Hadean scout", "evscout", "" }, { "Cerberi scout", "cvscout", "" } };
template<class T, size_t N> constexpr int Count(const T (&)[N]) { return static_cast<int>(N); }

static const char kTEMPLATE[] = "vrv_new_blank";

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
// It keeps the blank's mission DLL (VrvPrepare.dll): the game runs it as the
// editor's host, cheats on and what to press on screen.
inline std::string Bzn(const std::string &blank, const Choice &choice)
{
	if(blank.compare(0, 7, "version") != 0) throw std::runtime_error("not a BZN");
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
	bool inSize = false, found = false;
	for(const auto &line : lines)
	{
		const auto trimmed = Trim(line);
		if(!trimmed.empty() && trimmed[0] == '[') inSize = Lower(trimmed.substr(0, 6)) == "[size]";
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
	char head[320];
	std::snprintf(head, sizeof(head), "// VRV Map Creator: %d m, ground at %d m\r\n[Size]\r\nMetersPerGrid = 8.0\r\nHeightGranularity = 0.1\r\n"
		"MinX = %d.0\r\nMinZ = %d.0\r\nWidth = %d.0\r\nDepth = %d.0\r\nHeight = %d.0\r\nTile = %s\r\nColor = %s\r\n\r\n",
		size, height, -size / 2, -size / 2, size, size, height, tile.c_str(), color.c_str());
	return head + out;
}

// The description: its name in the game's lists and on the loading screen
// the world's picture is not (a map without one showed a campaign planet).
inline std::string Inf(const Choice &choice)
{
	const int size = kSIZES[Clamp(choice.size, Count(kSIZES))];
	const char *ride = kCRAFTS[Clamp(choice.craft, Count(kCRAFTS))].ride;
	return "[DESCRIPTION]\r\nmissionName = \"" + choice.name + "\"\r\nmapLoadTga = \"intro.dds\"\r\n// VRV Map Creator: " +
		kWORLDS[Clamp(choice.world, Count(kWORLDS))].label + ", " + std::to_string(size) + " m\r\n" +
		(*ride ? std::string("\r\n[VRV]\r\nride = \"") + ride + "\"\r\n" : std::string());
}
// The ride an .inf names ([VRV] ride, Inf above): an ODF name of letters,
// digits and _, or nothing.
inline std::string Ride(const std::string &inf)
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
		if(!section || line.compare(0, 5, "ride=") != 0) continue;
		const std::string odf = line.substr(5);
		if(odf.empty() || odf.size() > 31 || odf.find_first_not_of("abcdefghijklmnopqrstuvwxyz0123456789_") != std::string::npos) return std::string();
		return odf;
	}
	return std::string();
}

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

struct Files { std::string bzn, trn, inf, ter, sky; };
inline Files Make(const std::string &blank, const std::string &blankTer, const std::string &blankSky, const std::string &world, Choice choice)
{
	choice.name = SafeName(choice.name);
	if(blankSky.compare(0, 4, "_YKS") != 0) throw std::runtime_error("blank sky is not a .sky");
	return { Bzn(blank, choice), Trn(world, choice), Inf(choice), Ter(blankTer, choice), blankSky };
}

} }
#endif
