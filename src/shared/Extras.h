#pragma once
// The extras (T-497): vacuum34's small Workshop mods as switches, on the Esc
// menu's VRV Extras page (opened from VRV Screen). Each mod puts files of the
// game's under its own copies, which the game reads as it starts: VRV's
// files carry the copies under names of their own (tools/New-Extras.ps1 from
// extras\<mod>, extras\SOURCES.md), with a list of them, vrv_extras.txt; a
// switch puts its choice's copies under the game's names into the profile's
// addon\VRV Extras for the next start, as the crosshair packs do
// (Crosshair.h). The game's own takes them away again. Less Sound's silent
// sounds are not carried: VRV writes the silence itself. BZ1 User Interface
// (T-496) is the owner's whole look of the menus and the HUD, made for the
// game's 2.0.206 and carried as fixed for 2.0.185 (tools/Import-BZui.py,
// extras\SOURCES.md); Mirrored UI (T-504, tools/Import-Mirrored.py) is the
// game's HUD on the other side, the same switch's third choice: the two
// replace the same files.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <set>
#include <string>
#include <vector>

namespace vrv { namespace extras {

// A switch: its name (the profile's, the list's, its variable's), its title
// on the page and its choices' buttons, the first the game's own.
struct Switch { const char *name, *title, *choices[4]; };
static const Switch kSWITCHES[] = {
	{ "bzui", "BZ1 User Interface or Mirrored UI: the owner's look for the HUD", { "Off", "On", "Mirrored" } },
	{ "lesssound", "Less Sound: many of the game's sounds silent, some replaced", { "Off", "On" } },
	{ "blackout", "Blackout Background: the menus' backgrounds black", { "Off", "On" } },
	{ "cursor", "Basic Cursor: a plain arrow, no animation", { "Off", "On" } },
	{ "icons", "Group icons (F1-F10)", { "Game's own", "Grey", "Old", "Old Grey" } },
	{ "gauge", "Horizontal Gauge: hull and ammo in a bar at the bottom", { "Off", "On" } },
	{ "classicfx", "BZ2 Effects: Battlezone II's own weapon look, from the player's own BZ2", { "Off", "On" } },
};
static const int kSWITCH_COUNT = static_cast<int>(sizeof(kSWITCHES) / sizeof(kSWITCHES[0]));
static inline int SwitchOf(const char *name)
{
	for(int i = 0; i < kSWITCH_COUNT; ++i)
		if(!strcmp(kSWITCHES[i].name, name)) return i;
	return -1;
}
static inline int Choices(int s)
{
	int n = 0;
	while(n < 4 && kSWITCHES[s].choices[n]) ++n;
	return n;
}
// The page's radio buttons (vrv_escape_extras.cfg): vrv.extras.<name>, the
// choice's place (VRV's variables, vrv_heal_vars.cfg).
static inline std::string Var(int s) { return std::string("vrv.extras.") + kSWITCHES[s].name; }
static inline int Clamp(int s, int value) { return value >= 0 && value < Choices(s) ? value : 0; }

// The page shows each of vacuum34's mods VRV carries as a card with the
// mod's own Workshop picture (T-495, tools/New-ModPreviews.ps1): the
// switches' choices here, the radar styles (HudTuner.h), the objective box
// and scoreboard (HudBoxes.h), the crosshair packs' page and the map pack.
// The cards stand on pages of eight, the tab's page shown (Page<N> of the
// page's file, ExtrasHost.cpp ShowPage).
static const char *const kPAGE_VAR = "vrv.extras.page";
static const int kPAGE_COUNT = 2;

// VRV's copies: the folder under the profile's addon.
static const wchar_t *const kFOLDER = L"VRV Extras";

// The player's choices in the profile (VRV-extras.txt): a first line, then a
// line a switch, its name and its choice. A switch missing, unknown or out
// of range is the game's own; a file not VRV's, every switch.
static const char *const kFILE_HEAD = "VRV-extras 1";
static inline std::string Text(const int choice[kSWITCH_COUNT])
{
	std::string text = std::string(kFILE_HEAD) + "\n";
	for(int s = 0; s < kSWITCH_COUNT; ++s) text += std::string(kSWITCHES[s].name) + " " + std::to_string(Clamp(s, choice[s])) + "\n";
	return text;
}
static inline bool Parse(const std::string &text, int choice[kSWITCH_COUNT])
{
	for(int s = 0; s < kSWITCH_COUNT; ++s) choice[s] = 0;
	size_t at = 0;
	bool first = true;
	while(at < text.size())
	{
		size_t end = text.find('\n', at);
		if(end == std::string::npos) end = text.size();
		std::string line = text.substr(at, end - at);
		at = end + 1;
		if(!line.empty() && line.back() == '\r') line.pop_back();
		if(first)
		{
			if(line != kFILE_HEAD) return false;
			first = false;
			continue;
		}
		const size_t space = line.find(' ');
		if(space == std::string::npos) continue;
		const int s = SwitchOf(line.substr(0, space).c_str());
		if(s < 0) continue;
		char *rest = nullptr;
		const long value = strtol(line.c_str() + space + 1, &rest, 10);
		if(rest != line.c_str() + space + 1 && !*rest) choice[s] = Clamp(s, static_cast<int>(value));
	}
	return !first;
}

// VRV's list of its copies (vrv_extras.txt, tools/New-Extras.ps1): a first
// line, then a file a line: the switch, the choice, the game's name and the
// copy's name in VRV's files, or "silent" and the sound's channels, rate,
// bits and length in bytes, for VRV to write.
static const char *const kLIST = "vrv_extras.txt";
static const char *const kLIST_HEAD = "VRV-extras-files 1";
struct File
{
	int sw = -1, choice = 0;
	std::string game, item; // item "": a silent sound
	int channels = 0, rate = 0, bits = 0;
	unsigned long bytes = 0;
};
static inline bool ParseList(const std::string &text, std::vector<File> &files)
{
	files.clear();
	size_t at = 0;
	bool first = true;
	while(at < text.size())
	{
		size_t end = text.find('\n', at);
		if(end == std::string::npos) end = text.size();
		std::string line = text.substr(at, end - at);
		at = end + 1;
		if(!line.empty() && line.back() == '\r') line.pop_back();
		if(first)
		{
			if(line != kLIST_HEAD) return false;
			first = false;
			continue;
		}
		if(line.empty()) continue;
		char sw[32] = "", game[128] = "", item[128] = "";
		File f;
		if(sscanf_s(line.c_str(), "%31s %d %127s %127s", sw, static_cast<unsigned>(sizeof(sw)), &f.choice, game, static_cast<unsigned>(sizeof(game)), item, static_cast<unsigned>(sizeof(item))) != 4) return false;
		f.sw = SwitchOf(sw);
		if(f.sw < 0 || f.choice < 1 || f.choice >= Choices(f.sw)) return false;
		f.game = game;
		if(!strcmp(item, "silent"))
		{
			const char *rest = strstr(line.c_str(), " silent ") + 8;
			if(sscanf_s(rest, "%d %d %d %lu", &f.channels, &f.rate, &f.bits, &f.bytes) != 4) return false;
			if(f.channels < 1 || f.channels > 2 || f.rate < 1 || (f.bits != 8 && f.bits != 16 && f.bits != 32) || f.bytes % (f.channels * f.bits / 8)) return false;
		}
		else f.item = item;
		files.push_back(f);
	}
	return !first;
}

// A silent sound: PCM of its shape, all its samples zero (8 bits: 128, the
// middle; Less Sound's own hold 0, the bottom, a full offset rather than
// silence).
static inline std::string Silence(const File &f)
{
	const unsigned long align = static_cast<unsigned long>(f.channels * f.bits / 8);
	std::string wav;
	auto put32 = [&wav](unsigned long v) { for(int i = 0; i < 4; ++i) wav += static_cast<char>((v >> (8 * i)) & 0xff); };
	auto put16 = [&wav](unsigned v) { wav += static_cast<char>(v & 0xff); wav += static_cast<char>((v >> 8) & 0xff); };
	wav += "RIFF"; put32(36 + f.bytes); wav += "WAVE";
	wav += "fmt "; put32(16); put16(1); put16(static_cast<unsigned>(f.channels)); put32(static_cast<unsigned long>(f.rate));
	put32(static_cast<unsigned long>(f.rate) * align); put16(align); put16(static_cast<unsigned>(f.bits));
	wav += "data"; put32(f.bytes);
	wav.append(f.bytes, f.bits == 8 ? static_cast<char>(0x80) : '\0');
	return wav;
}

// The copies the choices want, by the game's name (lower case: the game's
// names know no case): a file of each switch at its choice. A name twice
// goes to the list's later file: BZ1 User Interface's come first, so a small
// switch's choice (its cursor, its icons) takes the place of BZui's file;
// Mirrored UI's come last, so its weapon panel stays with Horizontal
// Gauge on (the gauge's is the one at the right, under Mirrored UI's radar).
static inline std::string Lower(std::string name)
{
	for(char &c : name) if(c >= 'A' && c <= 'Z') c = static_cast<char>(c - 'A' + 'a');
	return name;
}
static inline std::map<std::string, const File *> Wanted(const std::vector<File> &files, const int choice[kSWITCH_COUNT])
{
	std::map<std::string, const File *> wanted;
	for(const File &f : files)
		if(f.choice == choice[f.sw]) wanted[Lower(f.game)] = &f;
	return wanted;
}
// A name another folder of addon holds (VRV's other pages, the player's own
// files) stays that folder's: the game finds the name twice in addon, warns
// of the clash ("Duplicate files") and takes one of the two (T-496). The
// copies left out, by the game's name.
static inline std::vector<std::string> LeaveTaken(std::map<std::string, const File *> &wanted, const std::set<std::string> &taken)
{
	std::vector<std::string> left;
	for(auto w = wanted.begin(); w != wanted.end();)
		if(taken.count(w->first)) { left.push_back(w->first); w = wanted.erase(w); }
		else ++w;
	return left;
}

// Per-race visual Extras overrides (T-998, Races profile): -1 keeps the
// player's global VRV-extras.txt choice; >= 0 overrides that switch while the
// race profile is active.
struct RaceOverrides
{
	bool active = false;
	int bzui = -1, icons = -1, gauge = -1, cursor = -1, blackout = -1;
	bool operator==(const RaceOverrides &o) const
	{
		return active == o.active && bzui == o.bzui && icons == o.icons &&
			gauge == o.gauge && cursor == o.cursor && blackout == o.blackout;
	}
	bool operator!=(const RaceOverrides &o) const { return !(*this == o); }
};
inline RaceOverrides gRaceOverrides;
inline void SetRaceOverrides(const RaceOverrides &o) { gRaceOverrides = o; }
static inline void ApplyRaceOverrides(int choice[kSWITCH_COUNT], const RaceOverrides &o = gRaceOverrides)
{
	if(!o.active) return;
	const struct { const char *name; int value; } map[] = {
		{ "bzui", o.bzui }, { "icons", o.icons }, { "gauge", o.gauge },
		{ "cursor", o.cursor }, { "blackout", o.blackout },
	};
	for(const auto &e : map)
	{
		if(e.value < 0) continue;
		const int sw = SwitchOf(e.name);
		if(sw >= 0) choice[sw] = Clamp(sw, e.value);
	}
}

} }
