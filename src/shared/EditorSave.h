#ifndef VRV_EDITOR_SAVE_H
#define VRV_EDITOR_SAVE_H

// The editor's Save dialog: the player's name, description and author, and
// the map's own numbers (Pools, Loose, Map size, Base to Base) read from the
// running map. Text only, no engine or OS API, so the rules are testable
// without the game.
//
// The description file (.des) is the one the game's own maps carry:
//   Pools: 7
//   Loose: 220
//   Map size: Medium
//   Base to Base: 900 Meters
//
//   <free description>
//
//   Created by: <author>
// The name lives in the map's .inf (missionName), the way Instant Action
// reads it. A save puts both beside the map, so the next save and a later
// load find them again (EditorSaveHost.cpp).
#include <cctype>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>
#include "MapCreator.h"

namespace vrv { namespace editorsave {

inline std::string Trim(const std::string &s)
{
	size_t a = 0, b = s.size();
	while(a < b && (s[a] == ' ' || s[a] == '\t' || s[a] == '\r' || s[a] == '\n')) ++a;
	while(b > a && (s[b - 1] == ' ' || s[b - 1] == '\t' || s[b - 1] == '\r' || s[b - 1] == '\n')) --b;
	return s.substr(a, b - a);
}
inline std::string Lower(std::string s)
{
	for(char &c : s) if(c >= 'A' && c <= 'Z') c = static_cast<char>(c - 'A' + 'a');
	return s;
}
inline bool Starts(const std::string &s, const char *what)
{
	const size_t n = std::strlen(what);
	return s.size() >= n && !_strnicmp(s.c_str(), what, n);
}
// The number at the front of a .des value ("7", "7 (2 in both bases)",
// "170 / Size: Small").
inline int LeadingNumber(const std::string &s, int fallback = 0)
{
	const char *p = s.c_str();
	while(*p == ' ' || *p == '\t') ++p;
	if(*p < '0' || *p > '9') return fallback;
	return std::atoi(p);
}

struct Info
{
	std::string name, description, author;
	int pools = 0, loose = 0, baseToBase = 0;
	std::string size = "Medium";
};

// The fields a .des carries; any = the file had at least one of them.
struct Des { bool any = false; int pools = 0, loose = 0, baseToBase = 0; std::string size, description, author; };

inline Des ReadDes(const std::string &text)
{
	Des d;
	std::vector<std::string> lines;
	for(size_t start = 0; start <= text.size();)
	{
		size_t end = text.find('\n', start);
		if(end == std::string::npos) end = text.size();
		lines.push_back(text.substr(start, end - start));
		start = end + 1;
	}
	size_t at = 0;
	for(; at < lines.size(); ++at)
	{
		const std::string line = Trim(lines[at]);
		if(line.empty()) { if(d.any) break; else continue; }
		const std::string lower = Lower(line);
		if(Starts(lower, "pools:")) { d.pools = LeadingNumber(line.substr(6)); d.any = true; }
		else if(Starts(lower, "loose:"))
		{
			const std::string value = line.substr(6);
			d.loose = LeadingNumber(value);				const std::string lowered = Lower(value);
				const size_t sizeAt = lowered.find("size:"); // not "small": an RPC macro
				if(sizeAt != std::string::npos)
				{
					std::string word = Trim(value.substr(sizeAt + 5));
					const size_t spaceAt = word.find_first_of(" \t/");
					if(spaceAt != std::string::npos) word.resize(spaceAt);
				if(!word.empty())
				{
					word[0] = static_cast<char>(std::toupper(static_cast<unsigned char>(word[0])));
					for(size_t i = 1; i < word.size(); ++i) word[i] = static_cast<char>(std::tolower(static_cast<unsigned char>(word[i])));
					if(word == "Small" || word == "Medium" || word == "Large") d.size = word;
				}
			}
			d.any = true;
		}
		else if(Starts(lower, "map size:"))
		{
			std::string word = Trim(line.substr(9));
			const size_t space = word.find_first_of(" \t");
			if(space != std::string::npos) word.resize(space);
			d.size = word;
			d.any = true;
		}
		else if(Starts(lower, "base to base:")) { d.baseToBase = LeadingNumber(line.substr(13)); d.any = true; }
		else break; // the description starts here
	}
	// Everything before "Created by:" is the description.
	std::string body;
	bool author = false;
	for(; at < lines.size(); ++at)
	{
		const std::string line = lines[at];
		const std::string trimmed = Trim(line);
		if(!author && Starts(Lower(trimmed), "created by:")) { d.author = Trim(trimmed.substr(11)); author = true; continue; }
		// The stock maps say "Created for VSR by vacuum34."; take it as the author too.
		if(!author && Starts(Lower(trimmed), "created for ") && Lower(trimmed).find(" by ") != std::string::npos)
		{
			const size_t by = Lower(trimmed).find(" by ");
			std::string who = Trim(trimmed.substr(by + 4));
			if(!who.empty() && who.back() == '.') who.pop_back();
			d.author = who;
			author = true;
			continue;
		}
		if(author && trimmed.empty()) continue;
		body += line;
		body += '\n';
	}
	d.description = Trim(body);
	if(!d.any && d.description.empty() && d.author.empty()) return Des();
	return d;
}

inline std::string WriteDes(const Info &info)
{
	std::string out;
	char line[64];
	std::snprintf(line, sizeof(line), "Pools: %d\r\n", info.pools);
	out += line;
	std::snprintf(line, sizeof(line), "Loose: %d\r\n", info.loose);
	out += line;
	out += "Map size: " + (info.size.empty() ? std::string("Medium") : info.size) + "\r\n";
	if(info.baseToBase > 0)
	{
		std::snprintf(line, sizeof(line), "Base to Base: %d Meters\r\n", info.baseToBase);
		out += line;
	}
	out += "\r\n";
	if(!info.description.empty()) { out += info.description; out += "\r\n"; }
	out += "\r\n";
	if(!info.author.empty()) out += "Created by: " + info.author + "\r\n";
	return out;
}

// missionName from a map's .inf.
inline std::string InfName(const std::string &inf)
{
	const size_t key = Lower(inf).find("missionname");
	if(key == std::string::npos) return std::string();
	const size_t eq = inf.find('=', key);
	if(eq == std::string::npos) return std::string();
	size_t a = inf.find('"', eq + 1);
	if(a == std::string::npos) return Trim(inf.substr(eq + 1, inf.find_first_of("\r\n", eq + 1) - eq - 1));
	const size_t b = inf.find('"', a + 1);
	if(b == std::string::npos) return std::string();
	return Trim(inf.substr(a + 1, b - a - 1));
}

// A safe one-line value for a quoted .inf/.des line.
inline std::string Quoted(std::string s)
{
	for(char &c : s) if(c == '"' || c == '\r' || c == '\n') c = '\'';
	return s;
}

// The map's .inf under the player's name, with the preview pictures and the
// description beside it. The old file's other lines stay; by default the
// output is a stock-clean .inf with no [VRV] sandbox section (VRV metadata
// lives in the separate .vrvmeta sidecar; sandbox = true is the legacy path).
inline std::string InfText(const std::string &old, const std::string &name, const std::string &desFile, const std::string &stem, bool sandbox = false)
{
	const std::string shown = Quoted(name);
	const std::string description = Quoted(desFile);
	const std::string picture = Quoted(stem + ".dds");
	const std::string loading = Quoted(stem + "_load.dds");
	const bool empty = Trim(old).empty();
	std::string out;
	bool descriptionSeen = false, mission = false, mapTga = false, mapLoad = false, mapDesc = false;
	for(size_t start = 0; start < old.size();)
	{
		size_t end = old.find('\n', start);
		if(end == std::string::npos) end = old.size();
		std::string line = old.substr(start, end - start);
		start = end + 1;
		const std::string lower = Lower(line);
		if(!descriptionSeen && Starts(Trim(lower), "[description]")) descriptionSeen = true;
		if(Starts(Trim(lower), "missionname"))
		{
			line = "missionName = \"" + shown + "\"";
			mission = true;
		}
		else if(Starts(Trim(lower), "maptga"))
		{
			line = "mapTga = \"" + picture + "\"";
			mapTga = true;
		}
		else if(Starts(Trim(lower), "maploadtga"))
		{
			line = "mapLoadTga = \"" + loading + "\"";
			mapLoad = true;
		}
		else if(Starts(Trim(lower), "mapdesc"))
		{
			line = "mapDesc = \"" + description + "\"";
			mapDesc = true;
		}
		out += line;
		out += "\r\n";
	}
	if(empty)
	{
		out = "[DESCRIPTION]\r\n";
		descriptionSeen = true;
	}
	if(!descriptionSeen)
	{
		out = "[DESCRIPTION]\r\n" + out;
		descriptionSeen = true;
	}
	// Add the lines the old file lacked, after [DESCRIPTION].
	std::string added;
	if(!mission) added += "missionName = \"" + shown + "\"\r\n";
	if(!mapTga) added += "mapTga = \"" + picture + "\"\r\n";
	if(!mapLoad) added += "mapLoadTga = \"" + loading + "\"\r\n";
	if(!mapDesc) added += "mapDesc = \"" + description + "\"\r\n";
	if(!added.empty())
	{
		const size_t head = Lower(out).find("[description]");
		const size_t line = head == std::string::npos ? 0 : out.find('\n', head);
		if(line == std::string::npos) out += added;
		else out.insert(line + 1, added);
	}
	if(sandbox)
	{
		if(Lower(out).find("[vrv]") == std::string::npos) out += "\r\n[VRV]\r\nsandbox = 1\r\n";
		else if(Lower(out).find("sandbox") == std::string::npos)
		{
			const size_t section = Lower(out).find("[vrv]");
			const size_t line = out.find('\n', section);
			if(line == std::string::npos) out += "sandbox = 1\r\n";
			else out.insert(line + 1, "sandbox = 1\r\n");
		}
	}
	return out;
}

// The map's size class from its playable ground (the engine's own bounds).
inline std::string SizeName(float metres)
{
	if(metres <= 0.0f) return "Medium";
	if(metres < 1600.0f) return "Small";
	if(metres < 2600.0f) return "Medium";
	return "Large";
}

// The two lines the Save dialog shows: the numbers and the file it makes.
inline void StatsLine(const Info &info, char *out, size_t size)
{
	if(info.baseToBase > 0)
		std::snprintf(out, size, "Pools %d   Loose %d   Map size %s   Base to Base %d m", info.pools, info.loose, info.size.c_str(), info.baseToBase);
	else
		std::snprintf(out, size, "Pools %d   Loose %d   Map size %s", info.pools, info.loose, info.size.c_str());
}

// "My Map" -> "my_map", under the same rules Map Creator uses.
inline std::string Stem(const std::string &name) { return mapcreator::SafeName(name); }

// ---------------------------------------------------------------------------
// T-837: the satellite picture. The editor's own camera looks straight down
// over the map's middle with a narrow field of view, high enough that the
// map's square just fills the frame's height; the picture is that centred
// square, the way the stock previews (braveliltoaster.dds) were made.
//
// The engine keeps the field of view as whole horizontal degrees (the
// player's options byte) and turns it into a vertical one by the screen's
// shape: tan(v/2) = tan(h/2) * height / width.
const double kPICTURE_PI = 3.14159265358979323846;
const float kPICTURE_VERTICAL_DEGREES = 30.0f;

struct PictureView
{
	int fovByte = 0;       // whole horizontal degrees for the options byte
	float tanHalf = 0.0f;  // tan of half the vertical angle that byte gives
	float height = 0.0f;   // metres above the ground's middle height
	float nearPlane = 0.0f, farPlane = 0.0f; // not near/far: Windows macros
};

inline PictureView PictureFor(float side, int screenWidth, int screenHeight)
{
	if(screenWidth < 16 || screenHeight < 16 || screenWidth > 16384 || screenHeight > 16384) { screenWidth = 1920; screenHeight = 1080; }
	if(!(side > 1.0f) || side > 100000.0f) side = 2048.0f;
	const double aspect = static_cast<double>(screenWidth) / screenHeight;
	const double wanted = std::tan(kPICTURE_VERTICAL_DEGREES * 0.5 * kPICTURE_PI / 180.0);
	int degrees = static_cast<int>(std::floor(2.0 * std::atan(wanted * aspect) * 180.0 / kPICTURE_PI + 0.5));
	if(degrees < 10) degrees = 10;
	if(degrees > 150) degrees = 150;
	PictureView view;
	view.fovByte = degrees;
	view.tanHalf = static_cast<float>(std::tan(degrees * 0.5 * kPICTURE_PI / 180.0) / aspect);
	view.height = side * 0.5f / view.tanHalf;
	view.nearPlane = view.height * 0.4f;
	if(view.nearPlane < 1.0f) view.nearPlane = 1.0f;
	view.farPlane = view.height * 1.6f + 1000.0f;
	return view;
}

// The centred square of a frame: its full height on a wide screen.
struct Crop { int x = 0, y = 0, width = 0, height = 0; };
inline Crop SquareOf(int width, int height)
{
	Crop c;
	const int side = width < height ? width : height;
	if(side <= 0) return c;
	c.x = (width - side) / 2;
	c.y = (height - side) / 2;
	c.width = c.height = side;
	return c;
}
// The loading screen: the middle 16:9 band of that square (the map's own
// picture, the stock _load files are the same view, cut wide).
inline Crop WideOf(const Crop &square)
{
	Crop c = square;
	if(square.width <= 0) return c;
	c.height = square.width * 9 / 16;
	if(c.height < 1) c.height = 1;
	c.y = square.y + (square.height - c.height) / 2;
	return c;
}
// <stem>.dds and <stem>_load.dds beside the .bzn; earlier builds wrote
// "<stem>._load.dds" (replace_extension on ".bzn"), which the game never
// reads, so a save removes that one.
inline std::string PictureName(const std::string &stem) { return stem + ".dds"; }
inline std::string LoadName(const std::string &stem) { return stem + "_load.dds"; }
inline std::string OldLoadName(const std::string &stem) { return stem + "._load.dds"; }

} }

#endif
