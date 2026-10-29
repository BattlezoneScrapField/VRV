#pragma once
// The settings pages of Ctrl+. after the HUD layout's own (T-494, HudTuner.h
// kPAGES): the HUD's colours, team colours and the view's range, and the
// settings the game reads as it starts (GamePrefs.ini, docs/iface/GAMEPREFS.md
// by tools/Get-GamePrefs.py lists all 248 of 2.0.185).
//
// HUD colours. The game copies a colour group (DefineColorGroup, in its
// bzgame_init.cfg) into a control as the control is made, and makes the HUD
// as a mission starts, before the mission DLL (seen in play, T-494: a group
// defined again changed only controls made after it, and the HUD's own
// files run again broke VRV's bars). So VRV writes the game's bzgame_init.cfg
// with the player's groups after the game's (ColourBlock) into the profile's
// Runtime\Colours, and the next mission reads it there through VRV's stream
// over the game's (kCOLOUR_STREAM), made in the main menu (the Options
// screen VRV projects, RuntimeData.h ProjectShellOptions) and at a mission's
// end (a restart does not pass the menu). The page's preview shows the
// colours now and after (Swatches) in groups of its own, made again with the
// panel.
//
// Team colours (game.teamcolors) and the view's range (gameprefs.*) change at
// once; VRV sets the player's again at each mission's start. The start-up
// settings go into the profile's addon\LocalPrefs.ini after VRV's colour
// limit (VrvPreferences.h kSTART_MARK), which the game reads as it starts.
//
// The panel's file (PanelCfg, vrv_game_prefs.cfg in the mission's runtime
// files) is made from these tables, so its buttons are where Buttons() finds
// them (tools/tests/GamePrefsTests.cpp checks both).
#include <cctype>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <map>
#include <string>
#include <vector>
#include "HudTuner.h"

namespace vrv { namespace gameprefs {

using hudtune::kPAGES;
using hudtune::kTAB_BASE;
using hudtune::Box;

// Where a line's value goes: the HUD's colours (VRV's file, kLOOK), the
// game's team colours (game.teamcolors), a gameprefs variable (at once) or
// LocalPrefs.ini (the next start).
enum Kind { kNUMBER, kCHOICE, kSWITCH };
enum Target { kLOOK, kTEAMS, kLIVE, kSTART };

// A line's buttons: a number line's steps (added), a choice line's or a
// switch's values (set).
struct Set { int count; const char *labels[14]; float values[14]; };
enum SetId { SET_HUE, SET_PERCENT, SET_RANGE, SET_MULT, SET_PRESET, SET_MODE, SET_SWITCH, SET_TEAMS, SET_TEAMCOLOUR, SET_COUNT };
static const Set kSETS[SET_COUNT] = {
	{ 6, { "-90", "-10", "-1", "+1", "+10", "+90" }, { -90, -10, -1, 1, 10, 90 } },
	{ 6, { "-50", "-10", "-1", "+1", "+10", "+50" }, { -50, -10, -1, 1, 10, 50 } },
	{ 6, { "-1000", "-100", "-10", "+10", "+100", "+1000" }, { -1000, -100, -10, 10, 100, 1000 } },
	{ 4, { "-0.1", "-0.01", "+0.01", "+0.1" }, { -0.1f, -0.01f, 0.01f, 0.1f } },
	{ 14, { "Std", "Dark", "Black", "Light", "Grey", "Gold", "Yellow", "Green", "Red", "Cyan", "Orange", "Purple", "Ice", "Invert" },
		{ 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13 } },
	{ 2, { "Shift", "One hue" }, { 0, 1 } },
	{ 2, { "Off", "On" }, { 0, 1 } },
	{ 4, { "Game's", "Off", "Players", "Teams" }, { -1, 0, 1, 2 } },
	{ 8, { "Red", "Blue", "Green", "Yellow", "Cyan", "Purple", "White", "Orange" }, { 0, 1, 2, 3, 4, 5, 6, 7 } },
};

// A line: its name, its key (VRV-prefs.txt, and the game's name for kLIVE
// and kSTART), page, column (0 left, 1 right) and row there, its buttons,
// range and the game's own value.
struct Line { const char *label, *key; Kind kind; Target target; int page, column, row; SetId set; float low, high, game; };
static const Line kLINES[] = {
	{ "Preset", "colour.preset", kCHOICE, kLOOK, 1, 0, 0, SET_PRESET, 0, 13, 0 },
	{ "Mode", "colour.mode", kCHOICE, kLOOK, 1, 0, 1, SET_MODE, 0, 1, 0 },
	{ "Hue", "colour.hue", kNUMBER, kLOOK, 1, 0, 2, SET_HUE, -180, 179, 0 },
	{ "Saturation %", "colour.saturation", kNUMBER, kLOOK, 1, 0, 3, SET_PERCENT, 0, 200, 100 },
	{ "Brightness %", "colour.brightness", kNUMBER, kLOOK, 1, 0, 4, SET_PERCENT, 0, 200, 100 },
	{ "Red %", "colour.red", kNUMBER, kLOOK, 1, 0, 5, SET_PERCENT, 0, 200, 100 },
	{ "Green %", "colour.green", kNUMBER, kLOOK, 1, 0, 6, SET_PERCENT, 0, 200, 100 },
	{ "Blue %", "colour.blue", kNUMBER, kLOOK, 1, 0, 7, SET_PERCENT, 0, 200, 100 },
	{ "Command panel", "colour.command", kSWITCH, kLOOK, 1, 0, 8, SET_SWITCH, 0, 1, 1 },
	{ "Unit groups", "colour.groups", kSWITCH, kLOOK, 1, 0, 9, SET_SWITCH, 0, 1, 1 },
	{ "Gauges", "colour.gauges", kSWITCH, kLOOK, 1, 0, 10, SET_SWITCH, 0, 1, 0 },
	{ "Chat, scores", "colour.chat", kSWITCH, kLOOK, 1, 0, 11, SET_SWITCH, 0, 1, 1 },
	{ "Menus", "colour.menus", kSWITCH, kLOOK, 1, 0, 12, SET_SWITCH, 0, 1, 1 },
	{ "Team colours", "teams.colours", kCHOICE, kTEAMS, 2, 0, 0, SET_TEAMS, -1, 2, -1 },
	{ "View range x", "gameprefs.VisibilityMult", kNUMBER, kLIVE, 2, 0, 2, SET_MULT, 0.1f, 1, 1 },
	{ "Visibility m", "gameprefs.MaxVisibility", kNUMBER, kLIVE, 2, 0, 3, SET_RANGE, 50, 99999, 99999 },
	{ "Fog from m", "gameprefs.MinFogRange", kNUMBER, kLIVE, 2, 0, 4, SET_RANGE, 50, 99999, 99999 },
	{ "Fog to m", "gameprefs.MaxFogRange", kNUMBER, kLIVE, 2, 0, 5, SET_RANGE, 50, 99999, 99999 },
	{ "Team A colour", "TeamColorTeamA", kCHOICE, kSTART, 2, 0, 7, SET_TEAMCOLOUR, 0, 7, 0 },
	{ "Team B colour", "TeamColorTeamB", kCHOICE, kSTART, 2, 0, 8, SET_TEAMCOLOUR, 0, 7, 1 },
	{ "Mixed colours", "ScrambleTeamplayColors", kSWITCH, kSTART, 2, 0, 9, SET_SWITCH, 0, 1, 1 },
	{ "Show FPS", "ShowFPS", kSWITCH, kSTART, 3, 0, 0, SET_SWITCH, 0, 1, 0 },
	{ "Show version", "ShowVersion", kSWITCH, kSTART, 3, 0, 1, SET_SWITCH, 0, 1, 1 },
	{ "Alt+Tab pauses", "PauseSPOnAlttab", kSWITCH, kSTART, 3, 0, 2, SET_SWITCH, 0, 1, 1 },
	{ "Alt+Tab sound", "AudioWhenAltTabbed", kSWITCH, kSTART, 3, 0, 3, SET_SWITCH, 0, 1, 0 },
	{ "3D sound", "Enable3DAudio", kSWITCH, kSTART, 3, 0, 4, SET_SWITCH, 0, 1, 1 },
	{ "Chat times", "TimestampOnscreenChat", kSWITCH, kSTART, 3, 0, 5, SET_SWITCH, 0, 1, 0 },
	{ "AI kill lines", "ShowAIonAIKillMessages", kSWITCH, kSTART, 3, 0, 6, SET_SWITCH, 0, 1, 0 },
	{ "Histogram", "ShowHistogram", kSWITCH, kSTART, 3, 0, 7, SET_SWITCH, 0, 1, 0 },
	{ "Scores shown", "ScoresVisible", kSWITCH, kSTART, 3, 0, 8, SET_SWITCH, 0, 1, 0 },
	{ "Clear chat", "ClearChatBetweenGames", kSWITCH, kSTART, 3, 0, 9, SET_SWITCH, 0, 1, 1 },
	{ "Restart notes", "ShowWarningOnOptionsRequireRestart", kSWITCH, kSTART, 3, 0, 10, SET_SWITCH, 0, 1, 1 },
	// Sound: GamePrefs.ini allows 0 to 2. DopplerScaler is not offered: the
	// file says the game takes it only in private testing builds.
	{ "Unit voices", "AudioMultiplier_UNIT_DLG", kNUMBER, kSTART, 3, 1, 0, SET_MULT, 0, 2, 1 },
	{ "Mission voices", "AudioMultiplier_MISSION_DLG", kNUMBER, kSTART, 3, 1, 1, SET_MULT, 0, 2, 1 },
	{ "Interface", "AudioMultiplier_INTERFACE", kNUMBER, kSTART, 3, 1, 2, SET_MULT, 0, 2, 1 },
	{ "Weapons", "AudioMultiplier_WEAPON", kNUMBER, kSTART, 3, 1, 3, SET_MULT, 0, 2, 1 },
	{ "Shots", "AudioMultiplier_ORDNANCE", kNUMBER, kSTART, 3, 1, 4, SET_MULT, 0, 2, 1 },
	{ "Explosions", "AudioMultiplier_EXPLOSION", kNUMBER, kSTART, 3, 1, 5, SET_MULT, 0, 2, 1 },
	{ "Engines", "AudioMultiplier_ENGINE", kNUMBER, kSTART, 3, 1, 6, SET_MULT, 0, 2, 1 },
	{ "Ambient", "AudioMultiplier_AMBIENT", kNUMBER, kSTART, 3, 1, 7, SET_MULT, 0, 2, 1.1f },
};
static const int kLINE_COUNT = static_cast<int>(sizeof(kLINES) / sizeof(kLINES[0]));
static inline int LineOf(const char *key)
{
	for(int i = 0; i < kLINE_COUNT; ++i)
		if(!strcmp(kLINES[i].key, key)) return i;
	return -1;
}
// The team colour choices' colours as GamePrefs.ini writes them.
static const char *const kTEAM_RGBA[8] = { "255 31 31 255", "31 31 255 255", "31 255 31 255", "255 255 31 255",
	"31 255 255 255", "255 31 255 255", "255 255 255 255", "255 140 0 255" };

// The panel's variables (made by its file: reading one before that ends the
// game) and window.
static const char *const kPRESS_VAR = "vrv.prefs.press";
static const char *const kCELL_VAR = "vrv.prefs.cell";
static const char *const kSTATUS_VAR = "vrv.prefs.status";
static const char *const kVALUE_VAR = "vrv.prefs.v"; // + the line
static const char *const kWINDOW = "|VrvGamePrefs";
static const char *const kPANEL_FILE = "vrv_game_prefs.cfg";

// A line's button's code (a press or a click): line * 16 + button + 1; the
// page's Reset kRESET_BASE (the page shown); a tab HudTuner.h's; Close -1.
static const int kBUTTONS_MAX = 16, kRESET_BASE = 50000, kCLOSE_CODE = hudtune::kCLOSE_CODE;
static inline int Code(int line, int button) { return line * kBUTTONS_MAX + button + 1; }
static inline bool Decode(int code, int &line, int &button)
{
	if(code < 1 || code > kLINE_COUNT * kBUTTONS_MAX) return false;
	line = (code - 1) / kBUTTONS_MAX;
	button = (code - 1) % kBUTTONS_MAX;
	return button < kSETS[kLINES[line].set].count;
}

// The layout in HUD units from the inside of the window, the HUD layout's
// size and place (HudTuner.h), so a page's tabs and Close stand where the
// Layout's do. A line: its name, its value, its buttons.
static const int kCOLUMN_X = hudtune::kCOLUMN_X, kTOP = hudtune::kTOP, kLINE = hudtune::kLINE, kBUTTON_H = hudtune::kBUTTON_H, kBORDER = hudtune::kBORDER;
static const int kLABEL_W = 80, kVALUE_W = 44, kBUTTON_X = 128;
// "+1000" does not fit a number's button (the game cut it to "100").
static inline int Pitch(const Line &l) { return l.kind == kCHOICE ? 45 : l.set == SET_RANGE ? 33 : 27; }
static inline int ButtonW(const Line &l) { return Pitch(l) - 2; }
static inline int LineX(const Line &l) { return l.column ? kCOLUMN_X : 0; }
static inline int LineY(const Line &l) { return kTOP + l.row * kLINE; }
static const int kPAGE_RESET_X = 0, kPAGE_RESET_W = 70;
// A page's window: down to the bottom line (its notes stand under the
// shared status line).
static const int kPAGE_H = hudtune::kSLOT_Y - 2;

static inline std::vector<Box> Buttons(int page)
{
	std::vector<Box> out;
	for(int i = 0; i < kLINE_COUNT; ++i)
	{
		const Line &l = kLINES[i];
		if(l.page != page) continue;
		for(int b = 0; b < kSETS[l.set].count; ++b)
			out.push_back({ LineX(l) + kBUTTON_X + Pitch(l) * b, LineY(l), ButtonW(l), kBUTTON_H, Code(i, b) });
	}
	out.push_back({ kPAGE_RESET_X, hudtune::kSLOT_Y, kPAGE_RESET_W, kBUTTON_H, kRESET_BASE });
	for(int p = 0; p < kPAGES; ++p) out.push_back({ hudtune::TabX(p), hudtune::kSLOT_Y, hudtune::kTAB_W, kBUTTON_H, kTAB_BASE + p });
	out.push_back({ hudtune::kCLOSE_X, hudtune::kCLOSE_Y, hudtune::kCLOSE_W, kBUTTON_H, kCLOSE_CODE });
	return out;
}
static inline int HitCode(int page, float x, float y)
{
	for(const Box &b : Buttons(page))
		if(x >= b.x - 0.5f && x < b.x + b.w + 0.5f && y >= b.y - 1 && y < b.y + b.h + 1) return b.code;
	return 0;
}

// A value after a press: a step added (the hue goes round), a choice set;
// kept to the line's range, to the hundredth.
static inline float Pressed(const Line &l, float value, int button)
{
	const float v = kSETS[l.set].values[button];
	if(l.kind != kNUMBER) return v;
	double out = static_cast<double>(value) + v;
	out = std::floor(out * 100.0 + 0.5) / 100.0;
	if(l.set == SET_HUE)
	{
		while(out > l.high) out -= 360.0;
		while(out < l.low) out += 360.0;
	}
	if(out < l.low) out = l.low;
	if(out > l.high) out = l.high;
	return static_cast<float>(out);
}
// A value on the panel.
static inline std::string Shown(const Line &l, float value)
{
	char text[32];
	const Set &s = kSETS[l.set];
	if(l.kind != kNUMBER)
	{
		for(int b = 0; b < s.count; ++b)
			if(s.values[b] == value) return l.kind == kSWITCH ? (value ? "on" : "off") : s.labels[b];
		return "?";
	}
	if(l.set == SET_MULT) snprintf(text, sizeof(text), "%.2f", value);
	else snprintf(text, sizeof(text), "%d", static_cast<int>(std::floor(value + 0.5f)));
	return text;
}

// ---- The HUD's colours ----------------------------------------------------

// The player's look: the hue shifted (or one hue for all), the saturation,
// the backgrounds' brightness (text keeps its own), a tint a channel, and
// which parts of the HUD take it.
static const int kPARTS = 5;
struct Look { int mode, hue, saturation, brightness, red, green, blue; bool parts[kPARTS]; };
static const char *const kPART_KEYS[kPARTS] = { "colour.command", "colour.groups", "colour.gauges", "colour.chat", "colour.menus" };
static const char *const kPART_NAMES[kPARTS] = { "Command panel", "Unit groups", "Gauges", "Chat, scores", "Menus" };
// The game's groups each part has (bzgame_init.cfg; WHITE stays white).
static const char *const kPART_GROUPS[kPARTS][4] = {
	{ "COMMANDTEXT", "COMMANDICON", nullptr, nullptr },
	{ "GROUPBACK", "GROUPICON", nullptr, nullptr },
	{ "HULLGAUGE", "AMMOGAUGE", nullptr, nullptr },
	{ "MAGENTA", "BRIGHTMAGENTA", "BLACKBLUE", "LANCOLOR" },
	{ "DEFAULT", "LISTBOX", "BACKGROUND", "DARKBACKGROUND" },
};
// The presets (SET_PRESET's order): mode, hue, saturation, brightness, red,
// green, blue.
struct Preset { const char *name; int mode, hue, saturation, brightness, red, green, blue; };
static const Preset kPRESETS[14] = {
	{ "Standard", 0, 0, 100, 100, 100, 100, 100 },
	{ "Dark", 0, 0, 100, 55, 100, 100, 100 },
	{ "Black", 0, 0, 0, 20, 100, 100, 100 },
	{ "Light", 0, 0, 60, 150, 100, 100, 100 },
	{ "Grey", 0, 0, 0, 100, 100, 100, 100 },
	{ "Gold", 1, 42, 90, 70, 100, 92, 60 },
	{ "Yellow", 1, 55, 100, 100, 100, 100, 70 },
	{ "Green", 1, 120, 100, 90, 100, 100, 100 },
	{ "Red", 1, 0, 100, 90, 100, 100, 100 },
	{ "Cyan", 1, 185, 100, 100, 100, 100, 100 },
	{ "Orange", 1, 28, 100, 100, 100, 100, 100 },
	{ "Purple", 1, 280, 90, 100, 100, 100, 100 },
	{ "Ice", 1, 200, 40, 120, 100, 100, 100 },
	{ "Invert", 0, -180, 100, 100, 100, 100, 100 },
};
static inline int Wrapped(int hue) { return ((hue + 180) % 360 + 360) % 360 - 180; }
static inline bool SameLook(const Look &a, const Look &b)
{
	return a.mode == b.mode && Wrapped(a.hue) == Wrapped(b.hue) && a.saturation == b.saturation && a.brightness == b.brightness &&
		a.red == b.red && a.green == b.green && a.blue == b.blue;
}
static inline Look PresetLook(int preset, const Look &parts)
{
	const Preset &p = kPRESETS[preset];
	Look out = parts;
	out.mode = p.mode; out.hue = Wrapped(p.hue); out.saturation = p.saturation; out.brightness = p.brightness;
	out.red = p.red; out.green = p.green; out.blue = p.blue;
	return out;
}
// The preset a look is (its parts aside), -1 for the player's own.
static inline int PresetOf(const Look &l)
{
	for(int i = 0; i < 14; ++i)
		if(SameLook(PresetLook(i, l), l)) return i;
	return -1;
}
// No change to any colour: the game's file as it is.
static inline bool Plain(const Look &l)
{
	bool any = false;
	for(bool p : l.parts) any = any || p;
	return !any || PresetOf(l) == 0;
}

struct Rgba { int r, g, b, a; };
static inline int Clamp255(double v) { return v <= 0.0 ? 0 : v >= 255.0 ? 255 : static_cast<int>(std::floor(v + 0.5)); }
// A colour after the look: a background's brightness too.
static inline Rgba Apply(const Look &l, Rgba c, bool background)
{
	double r = c.r / 255.0, g = c.g / 255.0, b = c.b / 255.0;
	const double high = r > g ? (r > b ? r : b) : (g > b ? g : b), low = r < g ? (r < b ? r : b) : (g < b ? g : b);
	double v = high, s = high > 0.0 ? (high - low) / high : 0.0, h = 0.0;
	if(high > low)
	{
		const double d = high - low;
		h = high == r ? std::fmod((g - b) / d, 6.0) : high == g ? (b - r) / d + 2.0 : (r - g) / d + 4.0;
		h *= 60.0;
		if(h < 0.0) h += 360.0;
	}
	h = l.mode ? ((l.hue % 360) + 360) % 360 : h + l.hue;
	h = std::fmod(std::fmod(h, 360.0) + 360.0, 360.0);
	s *= l.saturation / 100.0;
	if(s > 1.0) s = 1.0;
	if(background) v *= l.brightness / 100.0;
	if(v > 1.0) v = 1.0;
	const double cc = v * s, x = cc * (1.0 - std::fabs(std::fmod(h / 60.0, 2.0) - 1.0)), m = v - cc;
	const int sector = static_cast<int>(h / 60.0) % 6;
	const double rs[6] = { cc, x, 0, 0, x, cc }, gs[6] = { x, cc, cc, x, 0, 0 }, bs[6] = { 0, 0, x, cc, cc, x };
	r = rs[sector] + m; g = gs[sector] + m; b = bs[sector] + m;
	return { Clamp255(r * 255.0 * l.red / 100.0), Clamp255(g * 255.0 * l.green / 100.0), Clamp255(b * 255.0 * l.blue / 100.0), c.a };
}

// The game's colour groups: a group's colours by kind (0 Foreground, 1
// Background, 2 Gradient) and state, in the order the file gives them; a
// later definition replaces an earlier one's colour.
struct Colour { int kind, state; Rgba c; };
typedef std::map<std::string, std::vector<Colour>> Groups;
static const char *const kKINDS[3] = { "Foreground", "Background", "Gradient" };
// The text from VRV's block on is VRV's own: the game's file is what stands before it.
static const char kCOLOUR_MARK[] = "// VRV: the HUD's colours (Ctrl+. > HUD colours, GamePrefs.h)";
static inline std::string GameText(const std::string &text)
{
	const size_t at = text.find(kCOLOUR_MARK);
	return at == std::string::npos ? text : text.substr(0, at);
}
static inline void ParseGroups(const std::string &text, Groups &groups)
{
	const std::string game = GameText(text);
	size_t at = 0;
	while((at = game.find("DefineColorGroup(\"", at)) != std::string::npos)
	{
		const size_t name = at + 18, quote = game.find('"', name);
		if(quote == std::string::npos) return;
		const std::string group = game.substr(name, quote - name);
		const size_t open = game.find('{', quote), close = open == std::string::npos ? open : game.find('}', open);
		if(close == std::string::npos) return;
		std::vector<Colour> &list = groups[group];
		for(int k = 0; k < 3; ++k)
		{
			const std::string word = std::string(kKINDS[k]) + "(";
			for(size_t p = game.find(word, open); p != std::string::npos && p < close; p = game.find(word, p + 1))
			{
				// Only a whole word: not the end of another.
				if(p > 0 && (isalnum(static_cast<unsigned char>(game[p - 1])) || game[p - 1] == '_')) continue;
				int s = 0, r = 0, g = 0, b = 0, a = 0;
				if(sscanf_s(game.c_str() + p + word.size(), " %d , %d , %d , %d , %d", &s, &r, &g, &b, &a) != 5) continue;
				bool found = false;
				for(Colour &c : list)
					if(c.kind == k && c.state == s) { c.c = { r, g, b, a }; found = true; }
				if(!found) list.push_back({ k, s, { r, g, b, a } });
			}
		}
		at = close;
	}
}
// The files bzgame_init.cfg runs that define its colours (BZ1 User
// Interface keeps them in bzgame_init_color.cfg).
static inline std::vector<std::string> InitFiles(const std::string &text)
{
	std::vector<std::string> out;
	const std::string game = GameText(text);
	for(size_t at = game.find("Exec(\"bzgame_init"); at != std::string::npos; at = game.find("Exec(\"bzgame_init", at + 1))
	{
		const size_t name = at + 6, quote = game.find('"', name);
		if(quote == std::string::npos) break;
		// A line commented out stays out.
		const size_t line = game.rfind('\n', at);
		if(game.find("//", line == std::string::npos ? 0 : line) < at) continue;
		out.push_back(game.substr(name, quote - name));
	}
	return out;
}
// VRV's block after the game's file: the player's look in each group of the
// parts that take it; empty for a plain look.
static inline std::string ColourBlock(const Groups &groups, const Look &l)
{
	if(Plain(l)) return std::string();
	std::string out = std::string(kCOLOUR_MARK) + "\r\nConfigureInterface()\r\n{\r\n";
	char line[96];
	int defined = 0;
	for(int p = 0; p < kPARTS; ++p)
	{
		if(!l.parts[p]) continue;
		for(const char *name : kPART_GROUPS[p])
		{
			if(!name) continue;
			const auto found = groups.find(name);
			if(found == groups.end() || found->second.empty()) continue;
			out += std::string("\tDefineColorGroup(\"") + name + "\")\r\n\t{\r\n";
			for(const Colour &c : found->second)
			{
				const Rgba n = Apply(l, c.c, c.kind != 0);
				snprintf(line, sizeof(line), "\t\t%s(%d, %d, %d, %d, %d);\r\n", kKINDS[c.kind], c.state, n.r, n.g, n.b, n.a);
				out += line;
			}
			out += "\t}\r\n";
			++defined;
		}
	}
	return defined ? out + "}\r\n" : std::string();
}
// The stream the next mission reads the HUD's colours through: the
// profile's Runtime\Colours over the game's files. Made again each time
// (the menu after each mission, a mission's end); deleting one there is not
// is harmless (vrv_runtime_source.cfg does the same at each mission's start).
static const wchar_t *const kCOLOUR_FOLDER = L"Colours"; // under <profile>\Runtime
static const char kCOLOUR_STREAM[] = "ConfigureFileSystem() { SetActiveStream(\"base\"); DeleteStream(\"vrv_colours\"); "
	"ConfigureStream(\"vrv_colours\") { AddDirRecurse(\"@mydocsdir\\Runtime\\Colours\"); AddStream(\"base\"); } SetActiveStream(\"vrv_colours\"); }";

// The preview (page 1, the right column): a part a line, its colours now
// and after. A swatch is a group of its own (kSWATCH_GROUP + N or A + the
// part): the text in one group's foreground on another's background, as
// the HUD has them (the unit groups' bars on their selected background).
struct Swatch { const char *text, *fore; int foreState; const char *back; int backState; };
static const Swatch kSWATCHES[kPARTS] = {
	{ "1 Follow Me", "COMMANDTEXT", 0, "COMMANDTEXT", 0 },
	{ "F1 Tanks", "GROUPICON", 0, "GROUPBACK", 1 },
	{ "Hull 100", "HULLGAUGE", 0, "GROUPBACK", 1 },
	{ "Chat line", "MAGENTA", 0, "MAGENTA", 0 },
	{ "Options", "DEFAULT", 0, "DEFAULT", 0 },
};
static const char *const kSWATCH_GROUP = "VRVPREFS";
static const int kSWATCH_LABEL_X = 400, kSWATCH_NOW_X = 506, kSWATCH_AFTER_X = 636, kSWATCH_W = 120, kSWATCH_H = 18, kSWATCH_TOP = 30, kSWATCH_PITCH = 22;
static inline Rgba Find(const Groups &groups, const char *name, int kind, int state)
{
	const auto found = groups.find(name);
	if(found != groups.end())
		for(const Colour &c : found->second)
			if(c.kind == kind && c.state == state) return c.c;
	return { 255, 255, 255, 255 };
}
static inline bool PartOf(const char *group, int part)
{
	for(const char *name : kPART_GROUPS[part])
		if(name && !strcmp(name, group)) return true;
	return false;
}
// The swatches' groups: now (the look this mission started with) and after
// (the panel's); drawn opaque, so the panel's own colours under them do not
// change them.
static inline std::string SwatchGroups(const Groups &groups, const Look &now, const Look &after)
{
	std::string out = "ConfigureInterface()\r\n{\r\n";
	char text[256];
	for(int which = 0; which < 2; ++which)
	{
		const Look &l = which ? after : now;
		const bool plain = Plain(l);
		for(int p = 0; p < kPARTS; ++p)
		{
			const Swatch &s = kSWATCHES[p];
			Rgba fore = Find(groups, s.fore, 0, s.foreState), back = Find(groups, s.back, 1, s.backState);
			if(!plain && l.parts[p] && PartOf(s.fore, p)) fore = Apply(l, fore, false);
			if(!plain && l.parts[p] && PartOf(s.back, p)) back = Apply(l, back, true);
			// The unit groups' parts share the background: the gauges' swatch
			// takes the groups' look on it.
			if(!plain && p == 2 && l.parts[1]) back = Apply(l, back, true);
			snprintf(text, sizeof(text), "\tDefineColorGroup(\"%s%c%d\") { Foreground(0, %d, %d, %d, 255); Background(0, %d, %d, %d, 255); Gradient(0, %d, %d, %d, 255); }\r\n",
				kSWATCH_GROUP, which ? 'A' : 'N', p, fore.r, fore.g, fore.b, back.r, back.g, back.b, back.r, back.g, back.b);
			out += text;
		}
	}
	return out + "}\r\n";
}

// ---- The player's values (VRV-prefs.txt) ----------------------------------

typedef std::map<std::string, float> Values;
static const char *const kFILE_HEAD = "VRV-prefs 1";
static inline float ValueOf(const Values &v, int line)
{
	const auto found = v.find(kLINES[line].key);
	return found != v.end() ? found->second : kLINES[line].game;
}
static inline Look LookOf(const Values &v)
{
	Look l = {};
	l.mode = static_cast<int>(ValueOf(v, LineOf("colour.mode")));
	l.hue = static_cast<int>(std::floor(ValueOf(v, LineOf("colour.hue")) + 0.5f));
	l.saturation = static_cast<int>(ValueOf(v, LineOf("colour.saturation")));
	l.brightness = static_cast<int>(ValueOf(v, LineOf("colour.brightness")));
	l.red = static_cast<int>(ValueOf(v, LineOf("colour.red")));
	l.green = static_cast<int>(ValueOf(v, LineOf("colour.green")));
	l.blue = static_cast<int>(ValueOf(v, LineOf("colour.blue")));
	for(int p = 0; p < kPARTS; ++p) l.parts[p] = ValueOf(v, LineOf(kPART_KEYS[p])) != 0.0f;
	return l;
}
// A preset's values (its parts aside) into the player's: those that are the
// game's own are not kept.
static inline void PutLook(Values &v, const Look &l)
{
	const struct { const char *key; int value; } put[] = { { "colour.mode", l.mode }, { "colour.hue", Wrapped(l.hue) }, { "colour.saturation", l.saturation },
		{ "colour.brightness", l.brightness }, { "colour.red", l.red }, { "colour.green", l.green }, { "colour.blue", l.blue } };
	for(const auto &p : put)
	{
		if(static_cast<float>(p.value) == kLINES[LineOf(p.key)].game) v.erase(p.key);
		else v[p.key] = static_cast<float>(p.value);
	}
}
static inline std::string Text(const Values &values)
{
	std::string out = std::string(kFILE_HEAD) + "\n";
	char line[160];
	for(const auto &v : values)
	{
		if(LineOf(v.first.c_str()) < 0) continue;
		snprintf(line, sizeof(line), "%s %.2f\n", v.first.c_str(), v.second);
		out += line;
	}
	return out;
}
// Unknown keys and values outside their lines' ranges are left out.
static inline bool Parse(const std::string &text, Values &values)
{
	values.clear();
	size_t end = text.find('\n');
	std::string first = text.substr(0, end);
	if(!first.empty() && first.back() == '\r') first.pop_back();
	if(first != kFILE_HEAD) return false;
	while(end != std::string::npos)
	{
		const size_t at = end + 1;
		end = text.find('\n', at);
		std::string line = text.substr(at, end == std::string::npos ? std::string::npos : end - at);
		if(!line.empty() && line.back() == '\r') line.pop_back();
		char name[96] = "";
		float value = 0.0f;
		if(sscanf_s(line.c_str(), "%95s %f", name, static_cast<unsigned>(sizeof(name)), &value) != 2) continue;
		const int l = LineOf(name);
		if(l < 0 || l == LineOf("colour.preset") || !(value >= kLINES[l].low && value <= kLINES[l].high)) continue;
		values[name] = value;
	}
	return true;
}

// The start-up settings' lines of LocalPrefs.ini (after VrvPreferences.h
// kSTART_MARK): the player's changes only.
static inline std::string StartupLines(const Values &v)
{
	std::string out;
	char line[160];
	for(int i = 0; i < kLINE_COUNT; ++i)
	{
		const Line &l = kLINES[i];
		const auto found = v.find(l.key);
		if(l.target != kSTART || found == v.end()) continue;
		if(l.set == SET_TEAMCOLOUR) snprintf(line, sizeof(line), "%s = \"%s\"\n", l.key, kTEAM_RGBA[static_cast<int>(found->second) & 7]);
		else if(l.kind == kSWITCH) snprintf(line, sizeof(line), "%s = %s\n", l.key, found->second ? "true" : "false");
		else snprintf(line, sizeof(line), "%s = %.2f\n", l.key, found->second);
		out += line;
	}
	return out;
}

// ---- The panel's file -------------------------------------------------------

static const char *const kPAGE_NOTES[kPAGES][3] = {
	{ "", "", "" },
	{ "Colours change from the next mission (a restart too): the game makes its HUD as a mission starts, before VRV. Now: this mission's;",
		"After: the panel's. Brightness is the backgrounds' (text keeps its own); Mode One hue gives every colour the Hue (0-359).",
		"Click a button or pick one with the arrows and press Enter; Backspace sets the line back. Page Up/Down: the pages." },
	{ "Team colours and the view change at once and stay (VRV-prefs.txt); the view only pulls in, never past the map's own.",
		"Team A, Team B and Mixed colours are read as the game starts: from the next start (the profile's addon\\LocalPrefs.ini).",
		"Click a button or pick one with the arrows and press Enter; Backspace sets the line back. Page Up/Down: the pages." },
	{ "These the game reads as it starts: from the next start (the profile's addon\\LocalPrefs.ini, after VRV's colour limit).",
		"Sound: a share of each kind's loudness, 0 to 2 (1.00 the game's); above 1 counts only with the volume slider under full.",
		"Click a button or pick one with the arrows and press Enter; Backspace sets the line back. Page Up/Down: the pages." },
};

static inline std::string Quoted(const char *text) { return std::string("\"") + text + "\""; }
// A button: the frame the game draws is x, y, w, kBUTTON_H (its border
// outside its Size, HudTuner.h); with a variable, a radio button of it
// lit at Value.
static inline std::string ButtonCfg(const std::string &name, int x, int y, int w, const char *text, const std::string &command, int value = 0, const char *var = nullptr)
{
	char out[768];
	const std::string style = var ? std::string("Style(\"ROLLOVER\", \"RADIO\", \"OUTLINE\"); UseVar(") + Quoted(var) + "); Value(" + std::to_string(value) + ");"
		: "Style(\"ROLLOVER\", \"OUTLINE\");";
	snprintf(out, sizeof(out), "\t\tCreateControl(\"%s\", \"BUTTON\") { Position(%d, %d); Size(%d, %d); BorderSize(%d); BevelSize(2); Font(\"TINY\"); Text(\"%s\"); %s Cursor(\"Highlight\"); NotifyParent(\"Button::Press\", \"%s\"); }\r\n"
		"\t\tOnEvent(\"%s\") { %s }\r\n",
		name.c_str(), x + kBORDER, y + kBORDER, w - 2 * kBORDER, kBUTTON_H - 2 * kBORDER, kBORDER, text, style.c_str(), name.c_str(), name.c_str(), command.c_str());
	return out;
}
static inline std::string StaticCfg(const std::string &name, int x, int y, int w, int h, const char *text, const char *var, const char *justify, const char *extra = "Style(\"TRANSPARENT\");")
{
	char out[640];
	snprintf(out, sizeof(out), "\t\tCreateControl(\"%s\", \"STATIC\") { Position(%d, %d); Size(%d, %d); Font(\"TINY\"); Text(\"%s\");%s%s%s JustifyText(\"%s\"); %s }\r\n",
		name.c_str(), x, y, w, h, text, var ? " UseVar(\"" : "", var ? var : "", var ? "\");" : "", justify, extra);
	return out;
}
static inline std::string PressCmd(int code) { return "Cmd(\"" + std::string(kPRESS_VAR) + " " + std::to_string(code) + "\");"; }

// The window: a child window a page (Page1..3, the DLL shows one), the
// status line and the bottom line (the page's Reset, the tabs, Close).
static inline std::string PanelCfg()
{
	std::string out = "// VRV: the settings pages of Ctrl+. (T-494), made by the mission DLL from src\\shared\\GamePrefs.h.\r\nConfigureVarSys()\r\n{\r\n";
	out += std::string("\tCreateInteger(\"") + kPRESS_VAR + "\", 0);\r\n\tCreateInteger(\"" + kCELL_VAR + "\", 0);\r\n\tCreateInteger(\"" + hudtune::kPAGE_VAR + "\", 0);\r\n";
	out += std::string("\tCreateString(\"") + kSTATUS_VAR + "\", \"\");\r\n";
	for(int i = 0; i < kLINE_COUNT; ++i) out += std::string("\tCreateString(\"") + kVALUE_VAR + std::to_string(i) + "\", \"\");\r\n";
	out += "}\r\n" + PressCmd(0) + "\r\n";
	char head[512];
	snprintf(head, sizeof(head), "CreateControl(\"%s\", \"WINDOW\")\r\n{\r\n\tGeometry(\"HCENTRE\", \"VCENTRE\");\r\n\tPosition(0, 0);\r\n\tSize(%d, %d);\r\n\tBorderSize(10);\r\n\tBevelSize(5);\r\n"
		"\tStyle(\"OUTLINE\");\r\n\tTitle(\"VRV settings\");\r\n\tTitleFont(\"MEDIUM\");\r\n", kWINDOW + 1, hudtune::kPANEL_W, hudtune::kPANEL_H);
	out += head;
	for(int page = 1; page < kPAGES; ++page)
	{
		char open[256];
		snprintf(open, sizeof(open), "\tCreateControl(\"Page%d\", \"WINDOW\")\r\n\t{\r\n\t\tPosition(0, 0);\r\n\t\tSize(%d, %d);\r\n\t\tStyle(\"TRANSPARENT\", \"INERT\");\r\n",
			page, hudtune::kPANEL_W, kPAGE_H);
		out += open;
		for(int i = 0; i < kLINE_COUNT; ++i)
		{
			const Line &l = kLINES[i];
			if(l.page != page) continue;
			const std::string tag = "L" + std::to_string(i);
			const std::string var = kVALUE_VAR + std::to_string(i);
			out += StaticCfg(tag + "Label", LineX(l), LineY(l), kLABEL_W, kLINE - 2, l.label, nullptr, "LEFT");
			out += StaticCfg(tag + "Value", LineX(l) + kLABEL_W, LineY(l), kVALUE_W, kLINE - 2, "%s", var.c_str(), "RIGHT");
			const Set &s = kSETS[l.set];
			for(int b = 0; b < s.count; ++b)
				out += ButtonCfg(tag + "B" + std::to_string(b), LineX(l) + kBUTTON_X + Pitch(l) * b, LineY(l), ButtonW(l), s.labels[b], PressCmd(Code(i, b)), Code(i, b), kCELL_VAR);
		}
		if(page == 1)
		{
			// The preview: now and after, a part a line.
			out += StaticCfg("NowTitle", kSWATCH_NOW_X, kSWATCH_TOP - 12, kSWATCH_W, kLINE - 2, "Now", nullptr, "CENTER");
			out += StaticCfg("AfterTitle", kSWATCH_AFTER_X, kSWATCH_TOP - 12, kSWATCH_W, kLINE - 2, "After", nullptr, "CENTER");
			for(int p = 0; p < kPARTS; ++p)
			{
				const int y = kSWATCH_TOP + kSWATCH_PITCH * p;
				out += StaticCfg("Part" + std::to_string(p), kSWATCH_LABEL_X, y + 4, 100, kLINE - 2, kPART_NAMES[p], nullptr, "LEFT");
				for(int which = 0; which < 2; ++which)
				{
					const std::string group = std::string("ColorGroup(\"") + kSWATCH_GROUP + (which ? "A" : "N") + std::to_string(p) + "\");";
					out += StaticCfg((which ? "After" : "Now") + std::to_string(p), which ? kSWATCH_AFTER_X : kSWATCH_NOW_X, y, kSWATCH_W, kSWATCH_H,
						kSWATCHES[p].text, nullptr, "CENTER", group.c_str());
				}
			}
		}
		for(int n = 0; n < 3; ++n)
			out += StaticCfg("Note" + std::to_string(n), 0, hudtune::kNOTE_Y + n * kLINE, hudtune::kNOTE_W, kLINE - 2, kPAGE_NOTES[page][n], nullptr, "LEFT");
		out += "\t}\r\n";
	}
	out += StaticCfg("Status", 0, hudtune::kSTATUS_Y, hudtune::kPANEL_W, kLINE - 2, "%s", kSTATUS_VAR, "LEFT");
	out += ButtonCfg("PageReset", kPAGE_RESET_X, hudtune::kSLOT_Y, kPAGE_RESET_W, "Reset page", PressCmd(kRESET_BASE));
	for(int p = 0; p < kPAGES; ++p)
		out += ButtonCfg("T" + std::to_string(p), hudtune::TabX(p), hudtune::kSLOT_Y, hudtune::kTAB_W, hudtune::kPAGE_LABELS[p], PressCmd(kTAB_BASE + p), p, hudtune::kPAGE_VAR);
	out += ButtonCfg("Close", hudtune::kCLOSE_X, hudtune::kCLOSE_Y, hudtune::kCLOSE_W, "Close", std::string("Deactivate(\"") + kWINDOW + "\");");
	return out + "}\r\n";
}

} }
