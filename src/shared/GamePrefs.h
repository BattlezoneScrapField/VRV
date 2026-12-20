#pragma once
#include "HotkeyHelp.h"
// The settings pages of Ctrl+. after the HUD layout's own (T-494, HudTuner.h
// kPAGES): the HUD's colours, team colours and the view's range, and the
// settings the game reads as it starts (GamePrefs.ini, docs/iface/GAMEPREFS.md
// by tools/Get-GamePrefs.py lists all 248 of 2.0.185).
//
// HUD colours. The game copies a colour group (DefineColorGroup, in its
// bzgame_init.cfg) into a control as the control is made, and makes the HUD
// as a mission starts, before the mission DLL (seen in play, T-494: a group
// defined again changed only controls made after it, and the HUD's own
// files run again broke VRV's bars). So VRV projects the defining resources
// (bzgame_init.cfg, bzgame_scrap.cfg and vrv_shell_colors.cfg), with the
// player's groups before their controls, into the profile's Runtime\Colours
// and startup/trip overlays. The next mission reads them through VRV's stream
// over the game's (kCOLOUR_STREAM), made in the main menu (the Options
// screen VRV projects, RuntimeData.h ProjectShellOptions) and at a mission's
// end (a restart does not pass the menu). Startup and editor trips keep the
// same palette in both mounts. The page's preview shows the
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
#include <cstdarg>
#include <cstdio>
#include <cstring>
#include <map>
#include <stdexcept>
#include <string>
#include <sstream>
#include <vector>
#include "Hitmarker.h"
#include "HudTuner.h"
#include "RadarDensity.h"
#include "NativeUiText.h"
#include "SatelliteViewSettings.h"
#include "Crosshair.h"
#include "CrosshairColour.h"
#include "Extras.h"
#include "FontTool.h"
#include "PictureGroup.h"
#include "UiStyle.h"
#include "ThirdPersonView.h"
#include "CombatVisuals.h"
#include "VideoEditingUi.h"

namespace vrv { namespace gameprefs {

using hudtune::kPAGES;
using hudtune::kTAB_BASE;
using hudtune::Box;

// Where a line's value goes: the HUD's colours (VRV's file, kLOOK), the
// game's team colours (game.teamcolors), a gameprefs variable (at once) or
// LocalPrefs.ini (the next start).
enum Kind { kNUMBER, kCHOICE, kSWITCH };
// kHIT: VRV's own hitmarker settings (Hitmarker.h), the same page's preview
// a button of its own.
enum Target { kLOOK, kTEAMS, kLIVE, kSTART, kHIT, kDAMAGE, kSCREEN, kRADAR, kRADAR_GRID };

// A line's buttons: a number line's steps (added), a choice line's or a
// switch's values (set).
struct Set { int count; const char *labels[14]; float values[14]; };
enum SetId { SET_HUE, SET_PERCENT, SET_RANGE, SET_MULT, SET_DECIMAL, SET_PRESET, SET_MODE, SET_SWITCH, SET_TEAMS, SET_TEAMCOLOUR, SET_SAT_PROF, SET_SAT_GRID, SET_SAT_EDGE, SET_SAT_DRAG, SET_SAT_REC, SET_HITCOLOUR, SET_HITSTROKE, SET_HITPREVIEW, SET_SAT_VIEW, SET_RADAR_STYLE, SET_RADAR_MODE, SET_RADAR_DENSITY, SET_NUMBER_SCOPE, SET_NUMBER_MOTION, SET_NUMBER_PALETTE, SET_METAL_BLEND, SET_DECAL_STEP, SET_AVX_BANNER, SET_RACE, SET_BLOOD_ON, SET_BLOOD_TARGET, SET_BLOOD_WHEN, SET_BLOOD_COLOUR, SET_BLOOD_DIR, SET_THIRD_AIM, SET_TINT_MODE, SET_RACE_BZUI, SET_RACE_ICONS, SET_RACE_TRISTATE, SET_AVX_TAD, SET_AVX_RLD, SET_AVX_BSTYLE, SET_AVX_BFILTER, SET_FORMATION_SHAPE, SET_FORMATION_FACING, SET_PATH_SHOW, SET_PATH_RULE, SET_PATH_COLOUR, SET_PATH_STYLE, SET_PATH_END, SET_GOTO_MODE, SET_RROUTE_SHOW, SET_RROUTE_MARK, SET_G3D_SCOPE, SET_G3D_ANIM, SET_G3D_RING, SET_G3D_BEAM, SET_G3D_CROSS, SET_G3D_CROSSCOL, SET_G3D_ARROW, SET_G3D_ICON, SET_G3D_TINT, SET_RING_STYLE, SET_FORM_SHAPE, SET_TG_END, SET_COUNT };
static const Set kSETS[SET_COUNT] = {
	{ 6, { "-90", "-10", "-1", "+1", "+10", "+90" }, { -90, -10, -1, 1, 10, 90 } },
	{ 6, { "-50", "-10", "-1", "+1", "+10", "+50" }, { -50, -10, -1, 1, 10, 50 } },
	{ 6, { "-1000", "-100", "-10", "+10", "+100", "+1000" }, { -1000, -100, -10, 10, 100, 1000 } },
	{ 4, { "-0.1", "-0.01", "+0.01", "+0.1" }, { -0.1f, -0.01f, 0.01f, 0.1f } },
	{ 4, { "-1.0", "-0.1", "+0.1", "+1.0" }, { -1.0f, -0.1f, 0.1f, 1.0f } },
	{ 14, { "Std", "Dark", "Black", "Light", "Grey", "Gold", "Yellow", "Green", "Red", "Cyan", "Orange", "Purple", "Ice", "Invert" },
		{ 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13 } },
	{ 2, { "Shift", "One hue" }, { 0, 1 } },
	{ 2, { "Off", "On" }, { 0, 1 } },
	{ 4, { "Game's", "Off", "Players", "Teams" }, { -1, 0, 1, 2 } },
	{ 8, { "Red", "Blue", "Green", "Yellow", "Cyan", "Purple", "White", "Orange" }, { 0, 1, 2, 3, 4, 5, 6, 7 } },
	{ 3, { "Classic", "WASD", "Edge" }, { 0, 1, 2 } },
	{ 3, { "Auto", "QEFXZG", "Stock" }, { 0, 1, 2 } },
	{ 3, { "Auto", "Off", "On" }, { 0, 1, 2 } },
	{ 4, { "Off", "RMB", "MMB", "Both" }, { 0, 1, 2, 3 } },
	{ 3, { "DblTap", "Space", "Off" }, { 0, 1, 2 } },
	{ 8, { "Wht", "Amb", "Red", "Cyan", "Grn", "Purp", "Pink", "Yel" }, { 0, 1, 2, 3, 4, 5, 6, 7 } },
	{ 8, { "1", "2", "3", "4", "5", "6", "7", "8" }, { 1, 2, 3, 4, 5, 6, 7, 8 } },
	{ 4, { "Off", "Normal", "Heavy", "Kill" }, { 0, 1, 2, 3 } },
	{ 4, { "Game", "Top", "45deg", "Own" }, { 0, 1, 2, 3 } },
	{ 7, { "Std", "Grey", "BZ1", "Gold", "Red", "Cyan", "Ice" }, { 0, 1, 2, 3, 4, 5, 6 } },
	{ 3, { "Off", "Hue", "Colorize" }, { 0, 1, 2 } },
	{ 2, { "-", "+" }, { -1, 1 } },
	{ 3, { "Mine", "Team", "Visible" }, { 0, 1, 2 } },
	{ 4, { "Rise", "Arc", "Scatter", "Pop" }, { 0, 1, 2, 3 } },
	{ 5, { "Classic", "Warm", "Ice", "Gold", "Own" }, { 0, 1, 2, 3, 4 } },
	{ 5, { "Mult", "Alpha", "Add", "Screen", "Overlay" }, { 0, 1, 2, 3, 4 } },
	// T-842: a picker that goes round (Weapon, Decal, Its blend).
	{ 2, { "<", ">" }, { -1, 1 } },
	// T-864: the avionics warning line: bearing as clock text or as an arrow.
	{ 3, { "Off", "Clock", "Arrow" }, { 0, 1, 2 } },
	// The four races, in the game's order (PlayRoll.h's letters i f e c).
	{ 4, { "ISDF", "Scion", "Hadean", "Cerberi" }, { 0, 1, 2, 3 } },
	// T-946: hit-blood spray surfaces, targets, triggers and colour modes (the Blood page).
	{ 3, { "Both", "Ground", "Pads" }, { 0, 1, 2 } },
	{ 4, { "Mobile", "Pilots", "Craft", "All" }, { 0, 1, 2, 3 } },
	{ 4, { "All", "Direct", "Hits", "Kills" }, { 0, 1, 2, 3 } },
	{ 3, { "Race", "Custom", "Team" }, { 2, 0, 1 } },
	{ 4, { "Impact", "Back", "Reflect", "Thru" }, { 0, 1, 2, 3 } },
	{ 3, { "Off", "Cockpit", "Ring" }, { 0, 1, 2 } },
	{ 4, { "Off", "Hue", "Color", "Theme" }, { 0, 1, 2, 3 } },
	{ 4, { "Base", "Stock", "BZ1", "Mirr" }, { -1, 0, 1, 2 } },
	{ 5, { "Base", "Std", "Grey", "Old", "OldG" }, { -1, 0, 1, 2, 3 } },
	{ 3, { "Base", "Off", "On" }, { -1, 0, 1 } },
	{ 3, { "Compact", "Full", "Off" }, { 0, 1, 2 } },
	{ 3, { "DEM", "TSM", "THR" }, { 0, 1, 2 } },
	{ 4, { "Corners", "Box", "Diam", "Cross" }, { 0, 1, 2, 3 } },
	{ 4, { "Pri", "Threat", "Foes", "All" }, { 0, 1, 2, 3 } },
	{ 5, { "Grid", "Stag", "Line", "Column", "Wedge" }, { 0, 1, 2, 3, 4 } },
	{ 2, { "Travel", "Map" }, { 0, 1 } },
	// The Paths page: when the ground paths show and to whom.
	{ 3, { "Off", "Picked", "Always" }, { 0, 1, 2 } },
	{ 3, { "Off", "On", "Always" }, { 0, 1, 2 } },
	{ 8, { "Def", "Wht", "Grn", "Cyn", "Yel", "Red", "Org", "Pur" }, { 0, 1, 2, 3, 4, 5, 6, 7 } },
	{ 4, { "Solid", "Dash", "Dot", "DshDot" }, { 0, 1, 2, 3 } },
	{ 7, { "Off", "Dia", "Cir", "Sqr", "Pls", "X", "Rng" }, { 0, 1, 2, 3, 4, 5, 6 } },
	// Default Go To / Go To Nav engagement mode: Forced, Reactive when hit, or Attack Move.
	{ 3, { "Forced", "React", "Attack" }, { 0, 1, 2 } },
	// Radar routes visibility and destination marker shapes (Routes page 19).
	{ 4, { "Off", "Paths", "Picked", "Always" }, { 0, 1, 2, 3 } },
	{ 8, { "Pls", "X", "Dia", "Sqr", "Rng", "Tri", "Dot", "Str" }, { 0, 1, 2, 3, 4, 5, 6, 7 } },
	// 3D Go To holographic marker styles (3DMark page 20).
	{ 3, { "Move", "Waypt", "All" }, { 0, 1, 2 } },
	{ 5, { "Off", "Pulse", "Spin", "Both", "Wave" }, { 0, 1, 2, 3, 4 } },
	{ 8, { "Off", "Sg8", "Sg4", "Sld", "Dbl", "Hex", "Sqr", "Tri" }, { 0, 1, 2, 3, 4, 5, 6, 7 } },
	{ 5, { "Off", "Thin", "Med", "Wide", "Cone" }, { 0, 1, 2, 3, 4 } },
	{ 7, { "Off", "Pls", "X", "Dia", "Dot", "Rng", "Str" }, { 0, 1, 2, 3, 4, 5, 6 } },
	{ 8, { "Sam", "Wht", "Grn", "Cyn", "Yel", "Red", "Org", "Pur" }, { 0, 1, 2, 3, 4, 5, 6, 7 } },
	{ 7, { "Off", "Arr", "Chv", "Pin", "Spk", "Orb", "Hlo" }, { 0, 1, 2, 3, 4, 5, 6 } },
	{ 5, { "Off", "Sprt", "Diam", "Hex", "Star" }, { 0, 1, 2, 3, 4 } },
	{ 4, { "Holo", "True", "Mtch", "Neon" }, { 0, 1, 2, 3 } },
	// Target ring shapes (Paths page 18), Formation slot shapes (Form page 17), and Target-end shapes.
	{ 8, { "Sft", "Sld", "Sg8", "Sg4", "Dbl", "Hex", "Sqr", "Dia" }, { 0, 1, 2, 3, 4, 5, 6, 7 } },
	{ 7, { "Sqr", "Dia", "Cir", "Rng", "Hex", "Pls", "X" }, { 0, 1, 2, 3, 4, 5, 6 } },
	{ 8, { "Sam", "Off", "Dia", "Cir", "Sqr", "Pls", "X", "Rng" }, { 0, 1, 2, 3, 4, 5, 6, 7 } },
};

// ---- Per-race HUD colours (the Races page) ---------------------------------
//
// The game makes its HUD once, as a mission starts, before the DLL runs, so a
// race's palette has to be in the profile's Runtime\Colours before that
// mission loads: VRV writes the palette of the player's race (race.last, set at
// each mission's start) and the panel's edits go to the race picked there.
static const int kRACE_COUNT = 4;
static const char *const kRACE_NAMES[kRACE_COUNT] = { "ISDF", "Scion", "Hadean", "Cerberi" };
static const char kRACE_LETTERS[kRACE_COUNT] = { 'i', 'f', 'e', 'c' };
static inline int RaceOfLetter(int letter) {
	const char lower = static_cast<char>(letter >= 'A' && letter <= 'Z' ? letter - 'A' + 'a' : letter);
	for(int r = 0; r < kRACE_COUNT; ++r) if(kRACE_LETTERS[r] == lower) return r;
	return -1;
}
// The palette of one race a field at a time (LookOf reads them through them).
static const char *const kRACE_FIELDS[7] = { "mode", "hue", "saturation", "brightness", "red", "green", "blue" };
static const char *const kCOLOUR_FIELD_KEYS[7] = { "colour.mode", "colour.hue", "colour.saturation", "colour.brightness", "colour.red", "colour.green", "colour.blue" };
static const char *const kRACE_PART_FIELDS[5] = { "command", "groups", "gauges", "chat", "menus" };
static const char *const kRACE_RADAR_KEYS[14] = {
	"radar.lines.style", "radar.lines.mode", "radar.lines.hue", "radar.lines.sat", "radar.lines.light",
	"radar.sprite.style", "radar.sprite.mode", "radar.sprite.hue", "radar.sprite.sat", "radar.sprite.light",
	"radar.grid.density", "radar.air.line", "radar.map.stick", "radar.map.reach"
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
	{ "Gauges", "colour.gauges", kSWITCH, kLOOK, 1, 0, 10, SET_SWITCH, 0, 1, 1 },
	{ "Chat, scores", "colour.chat", kSWITCH, kLOOK, 1, 0, 11, SET_SWITCH, 0, 1, 1 },
	{ "Menus", "colour.menus", kSWITCH, kLOOK, 1, 0, 12, SET_SWITCH, 0, 1, 1 },
	{ "Team colours", "teams.colours", kCHOICE, kTEAMS, 2, 0, 0, SET_TEAMS, -1, 2, -1 },
	{ "View range x", "gameprefs.VisibilityMult", kNUMBER, kLIVE, 2, 0, 1, SET_MULT, 0.1f, 1, 1 },
	{ "Visibility m", "gameprefs.MaxVisibility", kNUMBER, kLIVE, 2, 0, 2, SET_RANGE, 50, 99999, 99999 },
	{ "Fog from m", "gameprefs.MinFogRange", kNUMBER, kLIVE, 2, 0, 3, SET_RANGE, 50, 99999, 99999 },
	{ "Fog to m", "gameprefs.MaxFogRange", kNUMBER, kLIVE, 2, 0, 4, SET_RANGE, 50, 99999, 99999 },
	{ "Scene gamma", "view.gamma", kNUMBER, kLIVE, 2, 0, 5, SET_MULT, 0.5f, 2.0f, 1.0f },
	{ "Scene contr %", "view.contrast", kNUMBER, kLIVE, 2, 0, 6, SET_PERCENT, 50, 150, 100 },
	{ "Scene bright %", "view.brightness", kNUMBER, kLIVE, 2, 0, 7, SET_PERCENT, 50, 150, 100 },
	{ "Team A colour", "TeamColorTeamA", kCHOICE, kTEAMS, 2, 0, 8, SET_TEAMCOLOUR, 0, 7, 1 },
	{ "Team B colour", "TeamColorTeamB", kCHOICE, kTEAMS, 2, 0, 9, SET_TEAMCOLOUR, 0, 7, 0 },
	{ "Mixed colours", "ScrambleTeamplayColors", kSWITCH, kTEAMS, 2, 0, 10, SET_SWITCH, 0, 1, 0 },
	{ "Doppler vol %", "wave.volume", kNUMBER, kLIVE, 2, 1, 0, SET_PERCENT, 0, 200, 75 },
	{ "Doppler pitch %", "wave.pitch", kNUMBER, kLIVE, 2, 1, 1, SET_PERCENT, 50, 200, 65 },
	{ "Doppler shift %", "wave.shift", kNUMBER, kLIVE, 2, 1, 2, SET_PERCENT, 0, 200, 200 },
	{ "Doppler wah %", "wave.wah", kNUMBER, kLIVE, 2, 1, 3, SET_PERCENT, 0, 200, 50 },
	{ "Terrain echo %", "wave.echo", kNUMBER, kLIVE, 2, 1, 4, SET_PERCENT, 0, 200, 200 },
	{ "Doppler speed %", "wave.speed", kNUMBER, kLIVE, 2, 1, 5, SET_PERCENT, 25, 300, 25 },
	{ "Scene satur %", "view.saturation", kNUMBER, kLIVE, 2, 1, 6, SET_PERCENT, 0, 200, 100 },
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
	// Page 4: Modern RTS Satellite View (T-536, live in VRV-prefs.txt).
	{ "Cam profile", "sat.profile", kCHOICE, kLIVE, 4, 0, 0, SET_SAT_PROF, 0, 2, 1 },
	{ "Action grid", "sat.grid", kCHOICE, kLIVE, 4, 0, 1, SET_SAT_GRID, 0, 2, 0 },
	{ "Edge scroll", "sat.edge", kCHOICE, kLIVE, 4, 0, 2, SET_SAT_EDGE, 0, 2, 0 },
	{ "Drag button", "sat.drag", kCHOICE, kLIVE, 4, 0, 3, SET_SAT_DRAG, 0, 3, 3 },
	{ "Inverse drag", "sat.invdrag", kSWITCH, kLIVE, 4, 0, 4, SET_SWITCH, 0, 1, 0 },
	{ "Recenter key", "sat.recenter", kCHOICE, kLIVE, 4, 0, 5, SET_SAT_REC, 0, 2, 0 },
	{ "Queue paths", "sat.qpath", kSWITCH, kLIVE, 4, 0, 6, SET_SWITCH, 0, 1, 1 },
	{ "Sat. map frame", "sat.mapframe", kSWITCH, kLIVE, 4, 0, 7, SET_SWITCH, 0, 1, 1 },
	{ "Keep cmd menu", "command.keepopen", kSWITCH, kLIVE, 4, 0, 8, SET_SWITCH, 0, 1, 0 },
	{ "Go To mode", "command.gotomode", kCHOICE, kLIVE, 4, 0, 9, SET_GOTO_MODE, 0, 2, 2 },
	{ "Pan speed %", "sat.panspd", kNUMBER, kLIVE, 4, 1, 0, SET_PERCENT, 25, 300, 100 },
	{ "Pan accel %", "sat.accel", kNUMBER, kLIVE, 4, 1, 1, SET_PERCENT, 0, 200, 100 },
	{ "Edge width px", "sat.edgepx", kNUMBER, kLIVE, 4, 1, 2, SET_PERCENT, 2, 96, 24 },
	{ "Drag sens %", "sat.dragsens", kNUMBER, kLIVE, 4, 1, 3, SET_PERCENT, 25, 300, 100 },
	{ "Drag start px", "sat.dragpx", kNUMBER, kLIVE, 4, 1, 4, SET_PERCENT, 2, 32, 6 },
	{ "Zoom speed %", "sat.zoomspd", kNUMBER, kLIVE, 4, 1, 5, SET_PERCENT, 25, 300, 100 },
	{ "Sat. fog", "sat.fog", kSWITCH, kLIVE, 4, 1, 6, SET_SWITCH, 0, 1, 0 },
	{ "Sat. range m", "sat.dist", kNUMBER, kLIVE, 4, 1, 7, SET_RANGE, 700, 2000, 1000 },
	{ "Move smooth %", "sat.smooth", kNUMBER, kLIVE, 6, 1, 1, SET_PERCENT, 0, 200, 80 },
	{ "View preset", "sat.view", kCHOICE, kLIVE, 6, 0, 0, SET_SAT_VIEW, 0, 3, 2 },
	{ "Pitch deg", "sat.pitch", kNUMBER, kLIVE, 6, 0, 1, SET_PERCENT, 0, 90, 45 },
	{ "Heading deg", "sat.yaw", kNUMBER, kLIVE, 6, 0, 2, SET_PERCENT, -180, 180, 45 },
	{ "Height m", "sat.height", kNUMBER, kLIVE, 6, 0, 3, SET_RANGE, 50, 4096, 400 },
	{ "Base FOV deg", "sat.fov", kNUMBER, kLIVE, 6, 0, 4, SET_PERCENT, 20, 120, 60 },
	{ "Zoom %", "sat.zoom", kNUMBER, kLIVE, 6, 0, 5, SET_PERCENT, 25, 400, 100 },
	{ "Orbit speed %", "sat.orbitspd", kNUMBER, kLIVE, 6, 0, 6, SET_PERCENT, 25, 300, 100 },
	{ "Smoothing", "sat.smoothon", kSWITCH, kLIVE, 6, 1, 0, SET_SWITCH, 0, 1, 0 },
	{ "Angle smooth %", "sat.anglesmooth", kNUMBER, kLIVE, 6, 1, 2, SET_PERCENT, 0, 200, 80 },
	{ "Min height m", "sat.minheight", kNUMBER, kLIVE, 6, 1, 3, SET_RANGE, 50, 4096, 50 },
	{ "Max height m", "sat.maxheight", kNUMBER, kLIVE, 6, 1, 4, SET_RANGE, 50, 4096, 800 },
	{ "Min zoom %", "sat.minzoom", kNUMBER, kLIVE, 6, 1, 5, SET_PERCENT, 25, 400, 50 },
	{ "Max zoom %", "sat.maxzoom", kNUMBER, kLIVE, 6, 1, 6, SET_PERCENT, 25, 400, 400 },
	{ "Cockpit bobble", "third.f1.bobble", kSWITCH, kLIVE, 6, 1, 7, SET_SWITCH, 0, 1, 0 },
	{ "View bobble", "third.f2.bobble", kSWITCH, kLIVE, 9, 0, 0, SET_SWITCH, 0, 1, 0 },
	{ "Aim reticle", "third.f2.aim", kCHOICE, kLIVE, 9, 0, 1, SET_THIRD_AIM, 0, 2, 1 },
	{ "Laser beam", "third.f2.laser", kSWITCH, kLIVE, 9, 0, 2, SET_SWITCH, 0, 1, 0 },
	{ "One reticle", "third.f2.single", kSWITCH, kLIVE, 9, 0, 3, SET_SWITCH, 0, 1, 1 },
	{ "Aim dist m", "third.f2.distance", kNUMBER, kLIVE, 9, 0, 4, SET_RANGE, 10, 1000, 150 },
	{ "Laser hue", "third.f2.hue", kNUMBER, kLIVE, 9, 0, 5, SET_HUE, 0, 359, 120 },
	{ "Ring size %", "third.f2.size", kNUMBER, kLIVE, 9, 0, 6, SET_PERCENT, 25, 400, 100 },
	{ "Y aim unlock", "third.f2.yunlock", kSWITCH, kLIVE, 9, 0, 7, SET_SWITCH, 0, 1, 0 },
	{ "Rigid camera", "third.f2.rigid", kSWITCH, kLIVE, 9, 0, 8, SET_SWITCH, 0, 1, 0 },
	{ "Rigid pitch %", "third.f2.pitch", kNUMBER, kLIVE, 9, 0, 9, SET_PERCENT, 0, 100, 30 },
	{ "Rigid roll %", "third.f2.roll", kNUMBER, kLIVE, 9, 0, 10, SET_PERCENT, 0, 100, 0 },
	{ "Smoothing %", "third.f2.smooth", kNUMBER, kLIVE, 9, 0, 11, SET_PERCENT, 0, 95, 0 },
	{ "Lift m", "third.f2.lift", kNUMBER, kLIVE, 9, 0, 12, SET_PERCENT, 0, 20, 0 },
	{ "View bobble", "third.f3.bobble", kSWITCH, kLIVE, 9, 1, 0, SET_SWITCH, 0, 1, 0 },
	{ "Aim reticle", "third.f3.aim", kCHOICE, kLIVE, 9, 1, 1, SET_THIRD_AIM, 0, 2, 1 },
	{ "Laser beam", "third.f3.laser", kSWITCH, kLIVE, 9, 1, 2, SET_SWITCH, 0, 1, 0 },
	{ "One reticle", "third.f3.single", kSWITCH, kLIVE, 9, 1, 3, SET_SWITCH, 0, 1, 1 },
	{ "Aim dist m", "third.f3.distance", kNUMBER, kLIVE, 9, 1, 4, SET_RANGE, 10, 1000, 150 },
	{ "Laser hue", "third.f3.hue", kNUMBER, kLIVE, 9, 1, 5, SET_HUE, 0, 359, 120 },
	{ "Ring size %", "third.f3.size", kNUMBER, kLIVE, 9, 1, 6, SET_PERCENT, 25, 400, 100 },
	{ "Y aim unlock", "third.f3.yunlock", kSWITCH, kLIVE, 9, 1, 7, SET_SWITCH, 0, 1, 0 },
	{ "Rigid camera", "third.f3.rigid", kSWITCH, kLIVE, 9, 1, 8, SET_SWITCH, 0, 1, 0 },
	{ "Rigid pitch %", "third.f3.pitch", kNUMBER, kLIVE, 9, 1, 9, SET_PERCENT, 0, 100, 30 },
	{ "Rigid roll %", "third.f3.roll", kNUMBER, kLIVE, 9, 1, 10, SET_PERCENT, 0, 100, 0 },
	{ "Smoothing %", "third.f3.smooth", kNUMBER, kLIVE, 9, 1, 11, SET_PERCENT, 0, 95, 0 },
	{ "Lift m", "third.f3.lift", kNUMBER, kLIVE, 9, 1, 12, SET_PERCENT, 0, 20, 0 },
	// Page 5: the hitmarker (Hitmarker.h, T-551). Off by default; the marks
	// are presentation only and stay off in a network game.
	{ "Hitmarkers", vrv::hitmarker::kKEY_ENABLED, kSWITCH, kHIT, 5, 0, 0, SET_SWITCH, 0, 1, 0 },
	{ "Size %", vrv::hitmarker::kKEY_SIZE, kNUMBER, kHIT, 5, 0, 1, SET_PERCENT, 25, 300, 100 },
	{ "Gap px", vrv::hitmarker::kKEY_GAP, kNUMBER, kHIT, 5, 0, 2, SET_PERCENT, 0, 128, 4 },
	{ "Thickness", vrv::hitmarker::kKEY_STROKE, kCHOICE, kHIT, 5, 0, 3, SET_HITSTROKE, 1, 8, 1 },
	{ "Normal", vrv::hitmarker::kKEY_NORMAL, kCHOICE, kHIT, 5, 0, 4, SET_HITCOLOUR, 0, 7, 0 },
	{ "Heavy", vrv::hitmarker::kKEY_HEAVY, kCHOICE, kHIT, 5, 0, 5, SET_HITCOLOUR, 0, 7, 1 },
	{ "Kill", vrv::hitmarker::kKEY_KILL, kCHOICE, kHIT, 5, 0, 6, SET_HITCOLOUR, 0, 7, 2 },
	{ "Animation", vrv::hitmarker::kKEY_ANIMATE, kSWITCH, kHIT, 5, 0, 7, SET_SWITCH, 0, 1, 1 },
	{ "Sounds", vrv::hitmarker::kKEY_SOUNDS, kSWITCH, kHIT, 5, 1, 0, SET_SWITCH, 0, 1, 0 },
	{ "Volume %", vrv::hitmarker::kKEY_VOLUME, kNUMBER, kHIT, 5, 1, 1, SET_PERCENT, 0, 100, 70 },
	{ "Preview", vrv::hitmarker::kKEY_PREVIEW, kCHOICE, kHIT, 5, 1, 2, SET_HITPREVIEW, 0, 3, 0 },
	{ "Combat units", vrv::hitmarker::kTARGET_KEYS[vrv::hitmarker::kCOMBAT], kSWITCH, kHIT, 5, 1, 3, SET_SWITCH, 0, 1, 1 },
	{ "Service units", vrv::hitmarker::kTARGET_KEYS[vrv::hitmarker::kSERVICE], kSWITCH, kHIT, 5, 1, 4, SET_SWITCH, 0, 1, 1 },
	{ "Pilots", vrv::hitmarker::kTARGET_KEYS[vrv::hitmarker::kPILOT], kSWITCH, kHIT, 5, 1, 5, SET_SWITCH, 0, 1, 1 },
	{ "Buildings", vrv::hitmarker::kTARGET_KEYS[vrv::hitmarker::kBUILDING], kSWITCH, kHIT, 5, 1, 6, SET_SWITCH, 0, 1, 1 },
	{ "Extractors", vrv::hitmarker::kTARGET_KEYS[vrv::hitmarker::kEXTRACTOR], kSWITCH, kHIT, 5, 1, 7, SET_SWITCH, 0, 1, 1 },
	{ "Other targets", vrv::hitmarker::kTARGET_KEYS[vrv::hitmarker::kOTHER], kSWITCH, kHIT, 5, 1, 8, SET_SWITCH, 0, 1, 1 },
	// Page 16 ("Tac"): VRV Tactical Radar — full local avionics & 3D brackets config (IA only).
	{ "Tactical Radar", "avionics.on", kSWITCH, kLIVE, 16, 0, 0, SET_SWITCH, 0, 1, 0 },
	{ "APD status", "avionics.apd", kSWITCH, kLIVE, 16, 0, 1, SET_SWITCH, 0, 1, 1 },
	{ "IFF affiliate", "avionics.iff", kSWITCH, kLIVE, 16, 0, 2, SET_SWITCH, 0, 1, 1 },
	{ "RWR tracking", "avionics.rwr", kSWITCH, kLIVE, 16, 0, 3, SET_SWITCH, 0, 1, 1 },
	{ "Missile warn", "avionics.mws", kSWITCH, kLIVE, 16, 0, 4, SET_SWITCH, 0, 1, 1 },
	{ "Countermeas.", "avionics.cms", kSWITCH, kLIVE, 16, 0, 5, SET_SWITCH, 0, 1, 0 },
	{ "Warn banner", "avionics.banner", kCHOICE, kLIVE, 16, 0, 6, SET_AVX_BANNER, 0, 2, 2 },
	{ "Warn tone", "avionics.audio", kSWITCH, kLIVE, 16, 0, 7, SET_SWITCH, 0, 1, 1 },
	{ "TAD list", "avionics.tadstyle", kCHOICE, kLIVE, 16, 0, 8, SET_AVX_TAD, 0, 2, 0 },
	{ "Default RLD", "avionics.rlmode", kCHOICE, kLIVE, 16, 0, 9, SET_AVX_RLD, 0, 2, 0 },
	{ "3D brackets", "avionics.boxon", kSWITCH, kLIVE, 16, 0, 10, SET_SWITCH, 0, 1, 1 },
	{ "Bracket style", "avionics.boxstyle", kCHOICE, kLIVE, 16, 0, 11, SET_AVX_BSTYLE, 0, 3, 0 },
	{ "Bracket who", "avionics.boxfilter", kCHOICE, kLIVE, 16, 0, 12, SET_AVX_BFILTER, 0, 3, 1 },
	{ "Target HP bar", "avionics.boxhp", kSWITCH, kLIVE, 16, 0, 13, SET_SWITCH, 0, 1, 1 },
	{ "Enemy aim arrow", "avionics.leadpip", kSWITCH, kLIVE, 16, 0, 14, SET_SWITCH, 0, 1, 1 },
	{ "Offscr. arrow", "avionics.offscreen", kSWITCH, kLIVE, 16, 1, 0, SET_SWITCH, 0, 1, 1 },
	{ "TAD idle row", "avionics.tadidle", kSWITCH, kLIVE, 16, 1, 1, SET_SWITCH, 0, 1, 0 },
	{ "TAD max rows", "avionics.tadrows", kNUMBER, kLIVE, 16, 1, 2, SET_PERCENT, 1, 6, 4 },
	{ "Max brackets", "avionics.boxmax", kNUMBER, kLIVE, 16, 1, 3, SET_PERCENT, 1, 6, 3 },
	{ "Bracket size %", "avionics.boxscale", kNUMBER, kLIVE, 16, 1, 4, SET_PERCENT, 50, 200, 100 },
	{ "Line thick px", "avionics.boxthick", kNUMBER, kLIVE, 16, 1, 5, SET_PERCENT, 1, 4, 2 },
	{ "Bracket opac %", "avionics.boxalpha", kNUMBER, kLIVE, 16, 1, 6, SET_PERCENT, 10, 100, 90 },
	{ "Panel opac %", "avionics.opacity", kNUMBER, kLIVE, 16, 1, 7, SET_PERCENT, 0, 100, 55 },
	{ "Tone volume %", "avionics.volume", kNUMBER, kLIVE, 16, 1, 8, SET_PERCENT, 0, 100, 70 },
	{ "RWR hold .1s", "avionics.hold", kNUMBER, kLIVE, 16, 1, 9, SET_PERCENT, 5, 100, 30 },
	{ "CMS charges", "avionics.cmscharges", kNUMBER, kLIVE, 16, 1, 10, SET_PERCENT, 0, 6, 3 },
	{ "APD shift X", "avionics.apdx", kNUMBER, kLIVE, 16, 1, 11, SET_PERCENT, -800, 800, 0 },
	{ "APD shift Y", "avionics.apdy", kNUMBER, kLIVE, 16, 1, 12, SET_PERCENT, -800, 800, 0 },
	{ "Banner shift Y", "avionics.warny", kNUMBER, kLIVE, 16, 1, 13, SET_PERCENT, -800, 800, 0 },
	{ "Failure test", "avionics.testfail", kNUMBER, kLIVE, 16, 1, 14, SET_PERCENT, 0, 5, 0 },
    // Incoming damage: the victim's view, independent of outgoing hitmarks.
    { "Indicators", "damage.icons", kSWITCH, kDAMAGE, 7, 0, 0, SET_SWITCH, 0, 1, 1 },
    { "Size %", "damage.size", kNUMBER, kDAMAGE, 7, 0, 1, SET_PERCENT, 25, 300, 100 },
    { "Length %", "damage.width", kNUMBER, kDAMAGE, 7, 0, 2, SET_PERCENT, 25, 300, 100 },
    { "Thickness %", "damage.height", kNUMBER, kDAMAGE, 7, 0, 3, SET_PERCENT, 25, 300, 100 },
    { "Edge gap px", "damage.gap", kNUMBER, kDAMAGE, 7, 0, 4, SET_PERCENT, 0, 256, 8 },
    { "Shift X px", "damage.shiftx", kNUMBER, kDAMAGE, 7, 0, 5, SET_PERCENT, -512, 512, 0 },
    { "Shift Y px", "damage.shifty", kNUMBER, kDAMAGE, 7, 0, 6, SET_PERCENT, -512, 512, 0 },
    { "Icon alpha %", "vrv.view.hitflash", kNUMBER, kSCREEN, 7, 0, 7, SET_PERCENT, 0, 100, 70 },
    { "Icon time .1s", "vrv.view.hittime", kNUMBER, kSCREEN, 7, 0, 8, SET_PERCENT, 1, 20, 6 },
    // Around the crosshair: its own switch, geometry, opacity and duration.
    { "Aim arrows", "damage.aim", kSWITCH, kDAMAGE, 7, 1, 0, SET_SWITCH, 0, 1, 1 },
    { "Arrow size %", "damage.aimsize", kNUMBER, kDAMAGE, 7, 1, 1, SET_PERCENT, 25, 300, 100 },
    { "Arrow length %", "damage.aimlength", kNUMBER, kDAMAGE, 7, 1, 2, SET_PERCENT, 25, 300, 100 },
    { "Arrow width %", "damage.aimthick", kNUMBER, kDAMAGE, 7, 1, 3, SET_PERCENT, 25, 300, 100 },
    { "Arrow radius px", "damage.aimradius", kNUMBER, kDAMAGE, 7, 1, 4, SET_PERCENT, 8, 400, 48 },
    { "Arrow shift X", "damage.aimshiftx", kNUMBER, kDAMAGE, 7, 1, 5, SET_PERCENT, -256, 256, 0 },
    { "Arrow shift Y", "damage.aimshifty", kNUMBER, kDAMAGE, 7, 1, 6, SET_PERCENT, -256, 256, 0 },
    { "Arrow alpha %", "damage.aimalpha", kNUMBER, kDAMAGE, 7, 1, 7, SET_PERCENT, 0, 100, 80 },
    { "Arrow time .1s", "damage.aimtime", kNUMBER, kDAMAGE, 7, 1, 8, SET_PERCENT, 1, 50, 6 },
    { "Fade mask", "damage.mask", kSWITCH, kDAMAGE, 7, 0, 10, SET_SWITCH, 0, 1, 1 },
    { "Mask alpha %", "damage.strength", kNUMBER, kDAMAGE, 7, 0, 11, SET_PERCENT, 0, 100, 30 },
    { "Coverage %", "damage.coverage", kNUMBER, kDAMAGE, 7, 0, 12, SET_PERCENT, 5, 80, 25 },
    { "Mask time .1s", "damage.duration", kNUMBER, kDAMAGE, 7, 0, 13, SET_PERCENT, 1, 50, 6 },
    { "Fade curve %", "damage.softness", kNUMBER, kDAMAGE, 7, 0, 14, SET_PERCENT, 10, 400, 100 },
    { "Damage red", "vrv.view.hitred", kNUMBER, kSCREEN, 7, 1, 10, SET_PERCENT, 0, 255, 255 },
    { "Damage green", "vrv.view.hitgreen", kNUMBER, kSCREEN, 7, 1, 11, SET_PERCENT, 0, 255, 0 },
    { "Damage blue", "vrv.view.hitblue", kNUMBER, kSCREEN, 7, 1, 12, SET_PERCENT, 0, 255, 0 },
	{ "Preset", "radar.lines.style", kCHOICE, kRADAR, 8, 0, 0, SET_RADAR_STYLE, 0, 6, 0 },
	{ "Mode", "radar.lines.mode", kCHOICE, kRADAR, 8, 0, 1, SET_RADAR_MODE, 0, 2, 0 },
	{ "Hue", "radar.lines.hue", kNUMBER, kRADAR, 8, 0, 2, SET_HUE, 0, 359, 0 },
	{ "Saturation %", "radar.lines.sat", kNUMBER, kRADAR, 8, 0, 3, SET_PERCENT, 0, 100, 100 },
	{ "Light %", "radar.lines.light", kNUMBER, kRADAR, 8, 0, 4, SET_PERCENT, 0, 100, 100 },
	{ "Grid density %", "radar.grid.density", kNUMBER, kRADAR_GRID, 8, 0, 5, SET_RADAR_DENSITY, 25, 400, 100 },
	{ "Airborne line", "radar.air.line", kSWITCH, kRADAR_GRID, 8, 0, 6, SET_SWITCH, 0, 1, 1 },
	{ "Preset", "radar.sprite.style", kCHOICE, kRADAR, 8, 1, 0, SET_RADAR_STYLE, 0, 6, 0 },
	{ "Mode", "radar.sprite.mode", kCHOICE, kRADAR, 8, 1, 1, SET_RADAR_MODE, 0, 2, 0 },
	{ "Hue", "radar.sprite.hue", kNUMBER, kRADAR, 8, 1, 2, SET_HUE, 0, 359, 0 },
	{ "Saturation %", "radar.sprite.sat", kNUMBER, kRADAR, 8, 1, 3, SET_PERCENT, 0, 100, 100 },
	{ "Light %", "radar.sprite.light", kNUMBER, kRADAR, 8, 1, 4, SET_PERCENT, 0, 100, 100 },
	{ "Map stick %", "radar.map.stick", kNUMBER, kRADAR_GRID, 8, 1, 5, SET_PERCENT, 0, 100, 15 },
	{ "Stick = radar", "radar.map.reach", kSWITCH, kRADAR_GRID, 8, 1, 6, SET_SWITCH, 0, 1, 0 },
	{ "Bulletholes", "holes.on", kSWITCH, kLIVE, 10, 0, 0, SET_SWITCH, 0, 1, 1 },
	{ "Lifetime s", "holes.life", kNUMBER, kLIVE, 10, 0, 1, SET_RANGE, 1, 3600, 600 },
	{ "Fade seconds", "holes.fade", kNUMBER, kLIVE, 10, 0, 2, SET_RANGE, 0, 3600, 600 },
	{ "Range m", "holes.range", kNUMBER, kLIVE, 10, 0, 3, SET_RANGE, 50, 2000, 600 },
	{ "Size %", "holes.size", kNUMBER, kLIVE, 10, 0, 4, SET_PERCENT, 25, 800, 100 },
	{ "Opacity %", "holes.alpha", kNUMBER, kLIVE, 10, 0, 5, SET_PERCENT, 0, 100, 80 },
	{ "Stored limit", "holes.limit", kNUMBER, kLIVE, 10, 0, 6, SET_RANGE, 1024, 1048576, 262144 },
	{ "Draw limit", "holes.draw", kNUMBER, kLIVE, 10, 0, 7, SET_RANGE, 64, 65536, 4096 },
	{ "Surface tint %", "holes.adapt", kNUMBER, kLIVE, 10, 0, 8, SET_PERCENT, 0, 100, 100 },
	{ "Impact chips", "chips.on", kSWITCH, kLIVE, 10, 1, 0, SET_SWITCH, 0, 1, 1 },
	{ "Life 0.1s", "chips.life", kNUMBER, kLIVE, 10, 1, 1, SET_PERCENT, 5, 60, 40 },
	{ "Size %", "chips.size", kNUMBER, kLIVE, 10, 1, 2, SET_PERCENT, 25, 500, 150 },
	{ "Density %", "chips.density", kNUMBER, kLIVE, 10, 1, 3, SET_PERCENT, 0, 400, 100 },
	{ "Particle limit", "chips.limit", kNUMBER, kLIVE, 10, 1, 4, SET_RANGE, 128, 65536, 8192 },
	{ "Metal holes", "holes.metal", kSWITCH, kLIVE, 10, 1, 5, SET_SWITCH, 0, 1, 1 },
	{ "Metal blend", "holes.metalblend", kCHOICE, kLIVE, 10, 1, 6, SET_METAL_BLEND, 0, 4, 0 },
	{ "Scorch marks", "holes.scorch", kSWITCH, kLIVE, 10, 1, 7, SET_SWITCH, 0, 1, 1 },
	{ "Scorch size %", "holes.scorchsize", kNUMBER, kLIVE, 10, 1, 8, SET_PERCENT, 25, 400, 100 },
	// T-842: one weapon category's one decal kind (DecalProfiles.h). Weapon and
	// Decal pick it; the lines under them show and change it. Not in the main
	// menu's Prefs pages (their variables are made from this table): in play only.
	{ "Weapon", "decal.edit.weapon", kNUMBER, kLIVE, 10, 0, 14, SET_DECAL_STEP, 0, 8, 0 },
	{ "Decal", "decal.edit.kind", kNUMBER, kLIVE, 10, 0, 15, SET_DECAL_STEP, 0, 4, 0 },
	{ "Its decal", "decal.edit.on", kSWITCH, kLIVE, 10, 0, 16, SET_SWITCH, 0, 1, 1 },
	{ "Its size %", "decal.edit.size", kNUMBER, kLIVE, 10, 0, 17, SET_PERCENT, 10, 800, 100 },
	{ "Its opacity %", "decal.edit.alpha", kNUMBER, kLIVE, 10, 0, 18, SET_PERCENT, 0, 100, 80 },
	{ "Its life s", "decal.edit.life", kNUMBER, kLIVE, 10, 1, 14, SET_RANGE, 1, 3600, 600 },
	{ "Its fade s", "decal.edit.fade", kNUMBER, kLIVE, 10, 1, 15, SET_RANGE, 0, 3600, 600 },
	{ "Its range m", "decal.edit.range", kNUMBER, kLIVE, 10, 1, 16, SET_RANGE, 25, 2000, 600 },
	{ "Its tint %", "decal.edit.tint", kNUMBER, kLIVE, 10, 1, 17, SET_PERCENT, 0, 100, 100 },
	{ "Its blend", "decal.edit.blend", kNUMBER, kLIVE, 10, 1, 18, SET_DECAL_STEP, -1, 4, -1 },
	// T-859: the shipbits (EngineChunkBounce.h) read at the mission's start
	// (ChunkBounceProfile.h); a networked game keeps the fixed bounce.
	{ "Debris bounce %", "chunk.bounce", kNUMBER, kLIVE, 10, 1, 9, SET_PERCENT, 5, 100, 55 },
	{ "Debris bounces", "chunk.bounces", kNUMBER, kLIVE, 10, 1, 10, SET_PERCENT, 0, 8, 0 },
	{ "Hit numbers", "numbers.on", kSWITCH, kLIVE, 11, 0, 0, SET_SWITCH, 0, 1, 0 },
	{ "Damage", "numbers.damage", kSWITCH, kLIVE, 11, 0, 1, SET_SWITCH, 0, 1, 1 },
	{ "Healing", "numbers.heal", kSWITCH, kLIVE, 11, 0, 2, SET_SWITCH, 0, 1, 1 },
	{ "Show from", "numbers.scope", kCHOICE, kLIVE, 11, 0, 3, SET_NUMBER_SCOPE, 0, 2, 0 },
	{ "Animation", "numbers.motion", kCHOICE, kLIVE, 11, 0, 4, SET_NUMBER_MOTION, 0, 3, 0 },
	{ "Colour preset", "numbers.palette", kCHOICE, kLIVE, 11, 0, 5, SET_NUMBER_PALETTE, 0, 4, 0 },
	{ "Life 0.1s", "numbers.life", kNUMBER, kLIVE, 11, 0, 6, SET_PERCENT, 3, 100, 15 },
	{ "Size %", "numbers.size", kNUMBER, kLIVE, 11, 0, 7, SET_PERCENT, 25, 400, 100 },
	{ "Range m", "numbers.range", kNUMBER, kLIVE, 11, 0, 8, SET_RANGE, 25, 2000, 600 },
	{ "Visible limit", "numbers.limit", kNUMBER, kLIVE, 11, 0, 9, SET_PERCENT, 8, 256, 64 },
	{ "Opacity %", "numbers.alpha", kNUMBER, kLIVE, 11, 0, 10, SET_PERCENT, 0, 100, 100 },
	{ "Fade % life", "numbers.fade", kNUMBER, kLIVE, 11, 0, 11, SET_PERCENT, 5, 100, 45 },
	{ "Dark outline", "numbers.outline", kSWITCH, kLIVE, 11, 0, 12, SET_SWITCH, 0, 1, 1 },
	{ "Stack hits", "numbers.stack", kSWITCH, kLIVE, 11, 1, 9, SET_SWITCH, 0, 1, 0 },
	{ "Rise cm", "numbers.rise", kNUMBER, kLIVE, 11, 1, 0, SET_RANGE, 0, 1500, 200 },
	{ "Spread cm", "numbers.spread", kNUMBER, kLIVE, 11, 1, 1, SET_RANGE, 0, 1000, 60 },
	{ "Spawn height", "numbers.height", kNUMBER, kLIVE, 11, 1, 2, SET_RANGE, 0, 1000, 150 },
	{ "Damage red", "numbers.r", kNUMBER, kLIVE, 11, 1, 3, SET_HUE, 0, 255, 255 },
	{ "Damage green", "numbers.g", kNUMBER, kLIVE, 11, 1, 4, SET_HUE, 0, 255, 255 },
	{ "Damage blue", "numbers.b", kNUMBER, kLIVE, 11, 1, 5, SET_HUE, 0, 255, 255 },
	{ "Healing red", "numbers.hr", kNUMBER, kLIVE, 11, 1, 6, SET_HUE, 0, 255, 51 },
	{ "Healing green", "numbers.hg", kNUMBER, kLIVE, 11, 1, 7, SET_HUE, 0, 255, 255 },
	{ "Healing blue", "numbers.hb", kNUMBER, kLIVE, 11, 1, 8, SET_HUE, 0, 255, 89 },
	// The Races page (T-998): full per-race visual/HUD profiles with live
	// previews (HUD palette & parts, radar rim/colours/grid, crosshair pack/
	// size/tint, cursor size/colour, visual Extras and Fonts). While Race HUD
	// is On, HUD colours (Page 1) and Radar (Page 8) edit the picked race.
	{ "Race HUD", "race.hud", kSWITCH, kLOOK, 12, 0, 0, SET_SWITCH, 0, 1, 0 },
	{ "Race", "race.edit", kCHOICE, kLOOK, 12, 0, 1, SET_RACE, 0, 3, 0 },
	{ "Reticle", "race.ret.on", kSWITCH, kLOOK, 12, 0, 2, SET_SWITCH, 0, 1, 0 },
	{ "Reticle mode", "race.ret.mode", kCHOICE, kLOOK, 12, 0, 3, SET_TINT_MODE, 0, 3, 2 },
	{ "Reticle hue", "race.ret.hue", kNUMBER, kLOOK, 12, 0, 4, SET_HUE, 0, 359, 0 },
	{ "Reticle sat %", "race.ret.sat", kNUMBER, kLOOK, 12, 0, 5, SET_PERCENT, 0, 100, 100 },
	{ "Reticle light %", "race.ret.light", kNUMBER, kLOOK, 12, 0, 6, SET_PERCENT, 0, 100, 100 },
	{ "Crosshair", "race.xh.pack", kNUMBER, kLOOK, 12, 0, 7, SET_DECAL_STEP, -1, crosshair::kPACK_COUNT - 1, -1 },
	{ "Crosshair %", "race.xh.size", kNUMBER, kLOOK, 12, 0, 8, SET_DECAL_STEP, 0, 12, 0 },
	{ "Cursor colour", "race.cur.on", kSWITCH, kLOOK, 12, 0, 9, SET_SWITCH, 0, 1, 0 },
	{ "Cursor mode", "race.cur.mode", kCHOICE, kLOOK, 12, 0, 10, SET_TINT_MODE, 0, 3, 3 },
	{ "Cursor hue", "race.cur.hue", kNUMBER, kLOOK, 12, 0, 11, SET_HUE, 0, 359, 0 },
	{ "Cursor %", "race.cur.size", kNUMBER, kLOOK, 12, 0, 12, SET_DECAL_STEP, 0, 12, 0 },
	{ "Radar profile", "race.radar.on", kSWITCH, kLOOK, 12, 0, 13, SET_SWITCH, 0, 1, 0 },
	{ "UI layout", "race.ex.bzui", kCHOICE, kLOOK, 12, 0, 14, SET_RACE_BZUI, -1, 2, -1 },
	{ "ISDF", "race.0.on", kSWITCH, kLOOK, 12, 1, 0, SET_SWITCH, 0, 1, 0 },
	{ "Scion", "race.1.on", kSWITCH, kLOOK, 12, 1, 1, SET_SWITCH, 0, 1, 0 },
	{ "Hadean", "race.2.on", kSWITCH, kLOOK, 12, 1, 2, SET_SWITCH, 0, 1, 0 },
	{ "Cerberi", "race.3.on", kSWITCH, kLOOK, 12, 1, 3, SET_SWITCH, 0, 1, 0 },
	{ "Group icons", "race.ex.icons", kCHOICE, kLOOK, 12, 1, 4, SET_RACE_ICONS, -1, 3, -1 },
	{ "Horiz gauge", "race.ex.gauge", kCHOICE, kLOOK, 12, 1, 5, SET_RACE_TRISTATE, -1, 1, -1 },
	{ "Basic cursor", "race.ex.cursor", kCHOICE, kLOOK, 12, 1, 6, SET_RACE_TRISTATE, -1, 1, -1 },
	{ "Blackout bg", "race.ex.blackout", kCHOICE, kLOOK, 12, 1, 7, SET_RACE_TRISTATE, -1, 1, -1 },
	{ "Race fonts", "race.font.on", kSWITCH, kLOOK, 12, 1, 8, SET_SWITCH, 0, 1, 0 },
	// T-946: the Blood page (13): hit-blood colour, HP-damage scaling, cooldown, lifetime and rules.
	{ "Blood red", "holes.bloodr", kNUMBER, kLIVE, 13, 0, 0, SET_PERCENT, 0, 255, 80 },
	{ "Blood green", "holes.bloodg", kNUMBER, kLIVE, 13, 0, 1, SET_PERCENT, 0, 255, 10 },
	{ "Blood blue", "holes.bloodb", kNUMBER, kLIVE, 13, 0, 2, SET_PERCENT, 0, 255, 8 },
	{ "Opacity %", "holes.bloodalpha", kNUMBER, kLIVE, 13, 0, 3, SET_PERCENT, 0, 100, 80 },
	{ "Min dmg opac %", "holes.bloodminalpha", kNUMBER, kLIVE, 13, 0, 4, SET_PERCENT, 0, 100, 8 },
	{ "Blood size %", "holes.bloodsize", kNUMBER, kLIVE, 13, 0, 5, SET_PERCENT, 25, 400, 100 },
	{ "Min dmg size %", "holes.bloodminsize", kNUMBER, kLIVE, 13, 0, 6, SET_PERCENT, 10, 100, 35 },
	{ "Blood colour", "holes.bloodteam", kCHOICE, kLIVE, 13, 0, 7, SET_BLOOD_COLOUR, 0, 2, 2 },
	{ "Stack drops", "holes.bloodstack", kSWITCH, kLIVE, 13, 0, 8, SET_SWITCH, 0, 1, 0 },
	{ "Hit blood", "holes.blooddrops", kSWITCH, kLIVE, 13, 0, 9, SET_SWITCH, 0, 1, 1 },
	{ "Full dmg HP", "holes.bloodref", kNUMBER, kLIVE, 13, 1, 0, SET_RANGE, 10, 2000, 200 },
	{ "Cooldown s", "holes.bloodcd", kNUMBER, kLIVE, 13, 1, 1, SET_DECIMAL, 0, 120, 5 },
	{ "Blood bright %", "holes.bloodbright", kNUMBER, kLIVE, 13, 1, 2, SET_PERCENT, 10, 200, 100 },
	{ "Range m", "holes.bloodrange", kNUMBER, kLIVE, 13, 1, 3, SET_RANGE, 25, 2000, 600 },
	{ "Lifetime s", "holes.bloodlife", kNUMBER, kLIVE, 13, 1, 4, SET_RANGE, 1, 3600, 600 },
	{ "Fade s", "holes.bloodfade", kNUMBER, kLIVE, 13, 1, 5, SET_RANGE, 0, 3600, 600 },
	{ "Spray dir", "holes.blooddir", kCHOICE, kLIVE, 13, 1, 6, SET_BLOOD_DIR, 0, 3, 0 },
	{ "Surfaces", "holes.bloodon", kCHOICE, kLIVE, 13, 1, 7, SET_BLOOD_ON, 0, 2, 0 },
	{ "Targets", "holes.bloodtarget", kCHOICE, kLIVE, 13, 1, 8, SET_BLOOD_TARGET, 0, 3, 0 },
	{ "Trigger", "holes.bloodwhen", kCHOICE, kLIVE, 13, 1, 9, SET_BLOOD_WHEN, 0, 3, 0 },
	// Pilot death blood page (14): independent pilot blood pool controls.
	{ "Pilot red", "holes.pilotr", kNUMBER, kLIVE, 14, 0, 0, SET_PERCENT, 0, 255, 80 },
	{ "Pilot green", "holes.pilotg", kNUMBER, kLIVE, 14, 0, 1, SET_PERCENT, 0, 255, 10 },
	{ "Pilot blue", "holes.pilotb", kNUMBER, kLIVE, 14, 0, 2, SET_PERCENT, 0, 255, 8 },
	{ "Opacity %", "holes.pilotalpha", kNUMBER, kLIVE, 14, 0, 3, SET_PERCENT, 0, 100, 80 },
	{ "Bright %", "holes.pilotbright", kNUMBER, kLIVE, 14, 0, 4, SET_PERCENT, 10, 200, 100 },
	{ "Size %", "holes.pilotsize", kNUMBER, kLIVE, 14, 0, 5, SET_PERCENT, 25, 400, 100 },
	{ "Pilot colour", "holes.pilotteam", kCHOICE, kLIVE, 14, 0, 6, SET_BLOOD_COLOUR, 0, 2, 2 },
	{ "Pilot blood", "holes.blood", kSWITCH, kLIVE, 14, 0, 7, SET_SWITCH, 0, 1, 1 },
	{ "Lifetime s", "holes.pilotlife", kNUMBER, kLIVE, 14, 1, 0, SET_RANGE, 1, 3600, 600 },
	{ "Fade s", "holes.pilotfade", kNUMBER, kLIVE, 14, 1, 1, SET_RANGE, 0, 3600, 600 },
	{ "Range m", "holes.pilotrange", kNUMBER, kLIVE, 14, 1, 2, SET_RANGE, 25, 2000, 600 },
	// Spray page (15): hit-blood trajectory.
	{ "Spray angle", "holes.bloodangle", kNUMBER, kLIVE, 15, 0, 0, SET_PERCENT, 15, 90, 45 },
	{ "Max height m", "holes.bloodheight", kNUMBER, kLIVE, 15, 0, 1, SET_PERCENT, 1, 30, 6 },
	{ "Max reach m", "holes.bloodreach", kNUMBER, kLIVE, 15, 0, 2, SET_PERCENT, 1, 40, 10 },
	{ "Scatter %", "holes.bloodspread", kNUMBER, kLIVE, 15, 1, 0, SET_PERCENT, 0, 300, 100 },
	{ "Hit offset %", "holes.bloodexit", kNUMBER, kLIVE, 15, 1, 1, SET_PERCENT, 0, 200, 100 },
	{ "Shield bar", "avionics.boxshield", kSWITCH, kLIVE, 16, 0, 15, SET_SWITCH, 0, 1, 1 },
	{ "TAD arrows", "avionics.tadarrow", kSWITCH, kLIVE, 16, 0, 16, SET_SWITCH, 0, 1, 1 },
	{ "TAD shift X", "avionics.tadx", kNUMBER, kLIVE, 16, 0, 17, SET_PERCENT, -800, 800, 0 },
	{ "Aim length m", "avionics.aimlength", kNUMBER, kLIVE, 16, 1, 15, SET_PERCENT, 5, 80, 25 },
	{ "Banner shift X", "avionics.warnx", kNUMBER, kLIVE, 16, 1, 16, SET_PERCENT, -800, 800, 0 },
	{ "TAD shift Y", "avionics.tady", kNUMBER, kLIVE, 16, 1, 17, SET_PERCENT, -800, 800, 0 },
	{ "Template", "formation.shape", kCHOICE, kLIVE, 17, 0, 0, SET_FORMATION_SHAPE, 0, 4, 1 },
	{ "Spacing m", "formation.spacing", kNUMBER, kLIVE, 17, 0, 1, SET_PERCENT, 8, 40, 16 },
	{ "Columns", "formation.columns", kNUMBER, kLIVE, 17, 0, 2, SET_PERCENT, 0, 16, 0 },
	{ "Facing", "formation.facing", kCHOICE, kLIVE, 17, 0, 3, SET_FORMATION_FACING, 0, 1, 0 },
	{ "Max slope deg", "formation.slope", kNUMBER, kLIVE, 17, 0, 4, SET_PERCENT, 10, 50, 30 },
	{ "Search radius m", "formation.search", kNUMBER, kLIVE, 17, 0, 5, SET_PERCENT, 8, 96, 48 },
	{ "Footprint m", "formation.footprint", kNUMBER, kLIVE, 17, 0, 6, SET_PERCENT, 2, 10, 4 },
	{ "Click pulse", "pulse.on", kSWITCH, kLIVE, 17, 0, 7, SET_SWITCH, 0, 1, 1 },
	{ "Pulse colour", "pulse.color", kCHOICE, kLIVE, 17, 0, 8, SET_PATH_COLOUR, 0, 7, 2 },
	{ "Pulse size %", "pulse.size", kNUMBER, kLIVE, 17, 0, 9, SET_PERCENT, 25, 300, 100 },
	{ "Pulse opac %", "pulse.alpha", kNUMBER, kLIVE, 17, 0, 10, SET_PERCENT, 10, 100, 93 },
	{ "Pulse time ms", "pulse.ms", kNUMBER, kLIVE, 17, 0, 11, SET_PERCENT, 150, 2000, 640 },
	{ "Formation marks", "formation.places", kSWITCH, kLIVE, 17, 1, 0, SET_SWITCH, 0, 1, 0 },
	{ "Mark size m", "formation.marker", kNUMBER, kLIVE, 17, 1, 1, SET_PERCENT, 1, 6, 2 },
	{ "Mark shape", "formation.mshape", kCHOICE, kLIVE, 17, 1, 2, SET_FORM_SHAPE, 0, 6, 0 },
	{ "Mark colour", "formation.mcolor", kCHOICE, kLIVE, 17, 1, 3, SET_PATH_COLOUR, 0, 7, 2 },
	{ "Mark opac %", "formation.malpha", kNUMBER, kLIVE, 17, 1, 4, SET_PERCENT, 10, 100, 82 },
	{ "Direct paths", "formation.paths", kSWITCH, kLIVE, 17, 1, 5, SET_SWITCH, 0, 1, 1 },
	{ "Target rings", "formation.targets", kSWITCH, kLIVE, 17, 1, 6, SET_SWITCH, 0, 1, 1 },
	// The Paths page (18): ground path lines, line-end & enemy target marks, and target rings (39 settings).
	{ "Show paths", "path.show", kCHOICE, kLIVE, 18, 0, 0, SET_PATH_SHOW, 0, 2, 2 },
	{ "Line colour", "path.color", kCHOICE, kLIVE, 18, 0, 1, SET_PATH_COLOUR, 0, 7, 0 },
	{ "Saturation %", "path.sat", kNUMBER, kLIVE, 18, 0, 2, SET_PERCENT, 0, 200, 100 },
	{ "Opacity %", "path.alpha", kNUMBER, kLIVE, 18, 0, 3, SET_PERCENT, 10, 100, 68 },
	{ "Idle opacity %", "path.idlealpha", kNUMBER, kLIVE, 18, 0, 4, SET_PERCENT, 10, 100, 45 },
	{ "Width %", "path.width", kNUMBER, kLIVE, 18, 0, 5, SET_PERCENT, 10, 200, 100 },
	{ "Line style", "path.style", kCHOICE, kLIVE, 18, 0, 6, SET_PATH_STYLE, 0, 3, 0 },
	{ "Update per s", "path.rate", kNUMBER, kLIVE, 18, 0, 7, SET_PERCENT, 1, 20, 8 },
	{ "Line end", "path.end", kCHOICE, kLIVE, 18, 0, 8, SET_PATH_END, 0, 6, 1 },
	{ "End size m", "path.endsize", kNUMBER, kLIVE, 18, 0, 9, SET_PERCENT, 1, 8, 2 },
	{ "End colour", "path.endcolor", kCHOICE, kLIVE, 18, 0, 10, SET_PATH_COLOUR, 0, 7, 0 },
	{ "End opacity %", "path.endalpha", kNUMBER, kLIVE, 18, 0, 11, SET_PERCENT, 10, 100, 85 },
	{ "Target end", "path.targetend", kCHOICE, kLIVE, 18, 0, 12, SET_TG_END, 0, 7, 0 },
	{ "Target end col", "path.tgendcol", kCHOICE, kLIVE, 18, 0, 13, SET_G3D_CROSSCOL, 0, 7, 0 },
	{ "Move paths", "path.move", kSWITCH, kLIVE, 18, 0, 14, SET_SWITCH, 0, 1, 1 },
	{ "Attack paths", "path.attack", kSWITCH, kLIVE, 18, 0, 15, SET_SWITCH, 0, 1, 1 },
	{ "Queued paths", "path.queued", kSWITCH, kLIVE, 18, 0, 16, SET_SWITCH, 0, 1, 1 },
	{ "Idle rings %", "path.ringidle", kNUMBER, kLIVE, 18, 0, 17, SET_PERCENT, 10, 100, 100 },
	{ "Allied rings", "path.allies", kSWITCH, kLIVE, 18, 0, 18, SET_SWITCH, 0, 1, 1 },
	{ "Combat units", "path.combat", kCHOICE, kLIVE, 18, 1, 0, SET_PATH_RULE, 0, 2, 1 },
	{ "Turrets", "path.turrets", kCHOICE, kLIVE, 18, 1, 1, SET_PATH_RULE, 0, 2, 1 },
	{ "Service units", "path.service", kCHOICE, kLIVE, 18, 1, 2, SET_PATH_RULE, 0, 2, 1 },
	{ "Scavengers", "path.scav", kCHOICE, kLIVE, 18, 1, 3, SET_PATH_RULE, 0, 2, 1 },
	{ "Builders", "path.builders", kCHOICE, kLIVE, 18, 1, 4, SET_PATH_RULE, 0, 2, 1 },
	{ "Build targets", "path.buildpaths", kCHOICE, kLIVE, 18, 1, 5, SET_PATH_RULE, 0, 2, 1 },
	{ "Pool paths", "path.pool", kCHOICE, kLIVE, 18, 1, 6, SET_PATH_RULE, 0, 2, 1 },
	{ "All rings", "path.rings", kCHOICE, kLIVE, 18, 1, 7, SET_PATH_SHOW, 0, 2, 2 },
	{ "Attack rings", "path.attackring", kCHOICE, kLIVE, 18, 1, 8, SET_PATH_RULE, 0, 2, 1 },
	{ "Follow rings", "path.followring", kCHOICE, kLIVE, 18, 1, 9, SET_PATH_RULE, 0, 2, 1 },
	{ "Build rings", "path.buildring", kCHOICE, kLIVE, 18, 1, 10, SET_PATH_RULE, 0, 2, 1 },
	{ "Pool rings", "path.poolring", kCHOICE, kLIVE, 18, 1, 11, SET_PATH_RULE, 0, 2, 1 },
	{ "Scav rings", "path.scavring", kCHOICE, kLIVE, 18, 1, 12, SET_PATH_RULE, 0, 2, 1 },
	{ "Ring shape", "path.ringstyle", kCHOICE, kLIVE, 18, 1, 13, SET_RING_STYLE, 0, 7, 0 },
	{ "Ring thick %", "path.ringw", kNUMBER, kLIVE, 18, 1, 14, SET_PERCENT, 40, 250, 100 },
	{ "Ring anim", "path.ringanim", kCHOICE, kLIVE, 18, 1, 15, SET_G3D_ANIM, 0, 4, 0 },
	{ "Ring colour", "path.ringcolor", kCHOICE, kLIVE, 18, 1, 16, SET_PATH_COLOUR, 0, 7, 0 },
	{ "Attack col", "path.atkcol", kCHOICE, kLIVE, 18, 1, 17, SET_G3D_CROSSCOL, 0, 7, 0 },
	{ "Ring opacity %", "path.ringalpha", kNUMBER, kLIVE, 18, 1, 18, SET_PERCENT, 10, 100, 100 },
	{ "Ring size %", "path.ringsize", kNUMBER, kLIVE, 18, 1, 19, SET_PERCENT, 25, 200, 100 },
	// The Routes page (19): Map Radar & Cockpit Radar movement lines, destination markers and 3D Go To hologram.
	{ "Show routes", "rroute.show", kCHOICE, kLIVE, 19, 0, 0, SET_RROUTE_SHOW, 0, 3, 1 },
	{ "Map radar", "rroute.map", kSWITCH, kLIVE, 19, 0, 1, SET_SWITCH, 0, 1, 1 },
	{ "Cockpit radar", "rroute.cockpit", kSWITCH, kLIVE, 19, 0, 2, SET_SWITCH, 0, 1, 1 },
	{ "Line style", "rroute.style", kCHOICE, kLIVE, 19, 0, 3, SET_PATH_STYLE, 0, 3, 1 },
	{ "Line colour", "rroute.color", kCHOICE, kLIVE, 19, 0, 4, SET_PATH_COLOUR, 0, 7, 1 },
	{ "Line opacity %", "rroute.alpha", kNUMBER, kLIVE, 19, 0, 5, SET_PERCENT, 10, 100, 100 },
	{ "Map width px", "rroute.width", kNUMBER, kLIVE, 19, 0, 6, SET_PERCENT, 1, 5, 2 },
	{ "Map dash px", "rroute.dash", kNUMBER, kLIVE, 19, 0, 7, SET_PERCENT, 2, 24, 6 },
	{ "Map gap px", "rroute.gap", kNUMBER, kLIVE, 19, 0, 8, SET_PERCENT, 1, 20, 5 },
	{ "Cockpit dash %", "rroute.cdash", kNUMBER, kLIVE, 19, 0, 9, SET_PERCENT, 25, 300, 100 },
	{ "Cockpit gap %", "rroute.cgap", kNUMBER, kLIVE, 19, 0, 10, SET_PERCENT, 25, 300, 100 },
	{ "Cockpit lift m", "rroute.clift", kNUMBER, kLIVE, 19, 0, 11, SET_PERCENT, 0, 20, 3 },
	// T-1096: fog of war on the map radar (EngineMapFog.h), live.
	{ "Fog of war", "rroute.fog", kSWITCH, kLIVE, 19, 0, 12, SET_SWITCH, 0, 1, 1 },
	{ "Fog unseen %", "rroute.fogunseen", kNUMBER, kLIVE, 19, 0, 13, SET_PERCENT, 0, 100, 75 },
	{ "Fog seen %", "rroute.fogseen", kNUMBER, kLIVE, 19, 0, 14, SET_PERCENT, 0, 100, 35 },
	{ "Fog sight m", "rroute.fogsight", kNUMBER, kLIVE, 19, 0, 15, SET_RANGE, 50, 2000, 250 },
	// T-1116: the game.cheat bzradar cheat clears the fog unless this is off.
	{ "Cheat fog off", "rroute.fogcheat", kSWITCH, kLIVE, 19, 0, 16, SET_SWITCH, 0, 1, 1 },
	{ "Dest markers", "rroute.mark", kSWITCH, kLIVE, 19, 1, 0, SET_SWITCH, 0, 1, 1 },
	{ "Marker shape", "rroute.mshape", kCHOICE, kLIVE, 19, 1, 1, SET_RROUTE_MARK, 0, 7, 0 },
	{ "Marker colour", "rroute.mcolor", kCHOICE, kLIVE, 19, 1, 2, SET_PATH_COLOUR, 0, 7, 2 },
	{ "Marker opac %", "rroute.malpha", kNUMBER, kLIVE, 19, 1, 3, SET_PERCENT, 10, 100, 100 },
	{ "Map mark px", "rroute.msize", kNUMBER, kLIVE, 19, 1, 4, SET_PERCENT, 2, 14, 5 },
	{ "Map mark w px", "rroute.mwidth", kNUMBER, kLIVE, 19, 1, 5, SET_PERCENT, 1, 4, 2 },
	{ "Cockpit mark %", "rroute.cmsize", kNUMBER, kLIVE, 19, 1, 6, SET_PERCENT, 25, 300, 100 },
	{ "Move routes", "rroute.move", kSWITCH, kLIVE, 19, 1, 7, SET_SWITCH, 0, 1, 1 },
	{ "Attack routes", "rroute.attack", kSWITCH, kLIVE, 19, 1, 8, SET_SWITCH, 0, 1, 1 },
	{ "Build routes", "rroute.build", kSWITCH, kLIVE, 19, 1, 9, SET_SWITCH, 0, 1, 1 },
	{ "Pool routes", "rroute.pool", kSWITCH, kLIVE, 19, 1, 10, SET_SWITCH, 0, 1, 1 },
	{ "Cockpit opac %", "rroute.calpha", kNUMBER, kLIVE, 19, 1, 11, SET_PERCENT, 10, 100, 100 },
	{ "Cockpit mk col", "rroute.cmcolor", kCHOICE, kLIVE, 19, 1, 12, SET_G3D_CROSSCOL, 0, 7, 0 },
	{ "Unpicked %", "rroute.idlea", kNUMBER, kLIVE, 19, 1, 13, SET_PERCENT, 0, 100, 100 },
	// The 3DMark page (20): full 38-setting live customization of the 3D holographic Go To marker.
	{ "3D GoTo mark", "rroute.goto3d", kSWITCH, kLIVE, 20, 0, 0, SET_SWITCH, 0, 1, 1 },
	{ "Show on", "goto3d.scope", kCHOICE, kLIVE, 20, 0, 1, SET_G3D_SCOPE, 0, 2, 0 },
	{ "Overall size %", "rroute.goto3dsize", kNUMBER, kLIVE, 20, 0, 2, SET_PERCENT, 25, 300, 100 },
	{ "Opacity %", "goto3d.alpha", kNUMBER, kLIVE, 20, 0, 3, SET_PERCENT, 10, 100, 100 },
	{ "Unpicked %", "goto3d.idlea", kNUMBER, kLIVE, 20, 0, 4, SET_PERCENT, 0, 100, 85 },
	{ "Main colour", "goto3d.color", kCHOICE, kLIVE, 20, 0, 5, SET_PATH_COLOUR, 0, 7, 2 },
	{ "Dist scale %", "goto3d.dscale", kNUMBER, kLIVE, 20, 0, 6, SET_PERCENT, 0, 200, 100 },
	{ "Animation", "goto3d.anim", kCHOICE, kLIVE, 20, 0, 7, SET_G3D_ANIM, 0, 4, 0 },
	{ "Anim speed %", "goto3d.animspd", kNUMBER, kLIVE, 20, 0, 8, SET_PERCENT, 25, 300, 100 },
	{ "Outer shape", "goto3d.ring", kCHOICE, kLIVE, 20, 0, 9, SET_G3D_RING, 0, 7, 1 },
	{ "Ring radius %", "goto3d.ringr", kNUMBER, kLIVE, 20, 0, 10, SET_PERCENT, 40, 250, 100 },
	{ "Ring thick %", "goto3d.ringw", kNUMBER, kLIVE, 20, 0, 11, SET_PERCENT, 40, 250, 100 },
	{ "Ring colour", "goto3d.ringcol", kCHOICE, kLIVE, 20, 0, 12, SET_G3D_CROSSCOL, 0, 7, 0 },
	{ "Glow disc", "goto3d.glow", kSWITCH, kLIVE, 20, 0, 13, SET_SWITCH, 0, 1, 1 },
	{ "Glow opac %", "goto3d.glowa", kNUMBER, kLIVE, 20, 0, 14, SET_PERCENT, 0, 100, 42 },
	{ "Glow colour", "goto3d.glowcol", kCHOICE, kLIVE, 20, 0, 15, SET_G3D_CROSSCOL, 0, 7, 0 },
	{ "Ground lift %", "goto3d.lift", kNUMBER, kLIVE, 20, 0, 16, SET_PERCENT, 25, 300, 100 },
	{ "Light beam", "goto3d.beam", kCHOICE, kLIVE, 20, 0, 17, SET_G3D_BEAM, 0, 4, 0 },
	{ "Beam colour", "goto3d.beamcol", kCHOICE, kLIVE, 20, 0, 18, SET_G3D_CROSSCOL, 0, 7, 0 },
	{ "Beam height %", "goto3d.beamh", kNUMBER, kLIVE, 20, 1, 0, SET_PERCENT, 40, 300, 100 },
	{ "Beam opac %", "goto3d.beama", kNUMBER, kLIVE, 20, 1, 1, SET_PERCENT, 10, 100, 42 },
	{ "Crosshair", "goto3d.cross", kCHOICE, kLIVE, 20, 1, 2, SET_G3D_CROSS, 0, 6, 1 },
	{ "Cross colour", "goto3d.crosscol", kCHOICE, kLIVE, 20, 1, 3, SET_G3D_CROSSCOL, 0, 7, 3 },
	{ "Cross size %", "goto3d.crosssz", kNUMBER, kLIVE, 20, 1, 4, SET_PERCENT, 40, 250, 100 },
	{ "Down arrow", "goto3d.arrow", kCHOICE, kLIVE, 20, 1, 5, SET_G3D_ARROW, 0, 6, 1 },
	{ "Arrow colour", "goto3d.arrowcol", kCHOICE, kLIVE, 20, 1, 6, SET_G3D_CROSSCOL, 0, 7, 0 },
	{ "Arrow size %", "goto3d.arrowsz", kNUMBER, kLIVE, 20, 1, 7, SET_PERCENT, 40, 250, 100 },
	{ "Arrow lift %", "goto3d.arrowy", kNUMBER, kLIVE, 20, 1, 8, SET_PERCENT, 40, 250, 100 },
	{ "Unit icon", "goto3d.icon", kCHOICE, kLIVE, 20, 1, 9, SET_G3D_ICON, 0, 4, 1 },
	{ "Icon size %", "goto3d.iconsz", kNUMBER, kLIVE, 20, 1, 10, SET_PERCENT, 40, 250, 100 },
	{ "Icon lift %", "goto3d.icony", kNUMBER, kLIVE, 20, 1, 11, SET_PERCENT, 40, 250, 100 },
	{ "Icon opac %", "goto3d.icona", kNUMBER, kLIVE, 20, 1, 12, SET_PERCENT, 10, 100, 78 },
	{ "Icon tint", "goto3d.icontint", kCHOICE, kLIVE, 20, 1, 13, SET_G3D_TINT, 0, 3, 0 },
	{ "Group label", "goto3d.label", kSWITCH, kLIVE, 20, 1, 14, SET_SWITCH, 0, 1, 1 },
	{ "Label colour", "goto3d.labelcol", kCHOICE, kLIVE, 20, 1, 15, SET_G3D_CROSSCOL, 0, 7, 0 },
	{ "Label size %", "goto3d.labelsz", kNUMBER, kLIVE, 20, 1, 16, SET_PERCENT, 40, 250, 100 },
	{ "Label lift %", "goto3d.labely", kNUMBER, kLIVE, 20, 1, 17, SET_PERCENT, 40, 250, 100 },
	{ "Label back %", "goto3d.labelbg", kNUMBER, kLIVE, 20, 1, 18, SET_PERCENT, 0, 100, 36 },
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
static const int kTEAM_RGB[8][3] = {
	{ 255, 31, 31 }, { 31, 95, 255 }, { 31, 255, 31 }, { 255, 255, 31 },
	{ 31, 255, 255 }, { 255, 31, 255 }, { 255, 255, 255 }, { 255, 140, 0 }
};
static inline bool IsWave(const Line &l) { return !strncmp(l.key, "wave.", 5); }
static inline bool IsViewRamp(const Line &l) { return !strncmp(l.key, "view.", 5); }
static inline bool IsSat(const Line &l) { return !strncmp(l.key, "sat.", 4); }
static inline bool IsThird(const Line &l) { return !strncmp(l.key,"third.",6); }
// T-842: the per-weapon decal editor's lines. The main menu's Prefs pages leave
// them out (a menu line needs its own interface variables): in play only.
static inline bool IsDecalEdit(const Line &l) { return decals::IsEditKey(l.key); }
static inline bool InMenu(const Line &l) { return !IsDecalEdit(l); }
static inline bool IsBloodRgbKey(const char *key) { return key && (!strcmp(key,"holes.bloodr") || !strcmp(key,"holes.bloodg") || !strcmp(key,"holes.bloodb")); }
static inline bool IsPilotRgbKey(const char *key) { return key && (!strcmp(key,"holes.pilotr") || !strcmp(key,"holes.pilotg") || !strcmp(key,"holes.pilotb")); }
static inline const char *BloodModeKeyForRgb(const char *key) { return IsBloodRgbKey(key) ? "holes.bloodteam" : IsPilotRgbKey(key) ? "holes.pilotteam" : nullptr; }
static inline bool IsCombatVisual(const Line &l) {return !strncmp(l.key,"holes.",6) || !strncmp(l.key,"chips.",6) || !strncmp(l.key,"numbers.",8) || IsDecalEdit(l);}
static inline bool IsHit(const Line &l) { return l.target == kHIT; }
// T-859: the debris bounce (EngineChunkBounce.h), read by the mission's start
// (ChunkBounceProfile.h); the panel's value lives in VRV-prefs.txt.
static inline bool IsChunk(const Line &l) { return !strncmp(l.key,"chunk.",6); }
// T-812: the avionics' lines, read by AvionicsHost through LiveValue; no game variable.
static inline bool IsAvionics(const Line &l) { return !strncmp(l.key,"avionics.",9); }
static inline bool IsVrvLive(const Line &l) { return IsWave(l) || IsViewRamp(l) || IsSat(l) || IsThird(l) || IsCombatVisual(l) || IsChunk(l) || IsAvionics(l) || !strncmp(l.key,"command.",8) || !strncmp(l.key,"formation.",10) || !strncmp(l.key,"pulse.",6) || !strncmp(l.key,"path.",5) || !strncmp(l.key,"rroute.",7) || !strncmp(l.key,"goto3d.",7); }
// Display hardware gamma ramp (3 x 256 words for SetDeviceGammaRamp) from
// Scene bright %, Scene contr % and Scene gamma (100%, 100%, 1.00 = stock).
static inline void BuildGammaRamp(float brightnessPct, float contrastPct, float gamma, unsigned short ramp[3][256])
{
	const double b = (brightnessPct - 100.0) / 250.0;
	const double c = contrastPct / 100.0;
	const double invG = 1.0 / (gamma > 0.2f ? gamma : 0.2f);
	for(int i = 0; i < 256; ++i)
	{
		double x = i / 255.0;
		x = (x - 0.5) * c + 0.5 + b;
		if(x < 0.0) x = 0.0;
		if(x > 1.0) x = 1.0;
		x = std::pow(x, invG);
		int v = static_cast<int>(std::floor(x * 65280.0 + 0.5));
		const int center = i * 256;
		if(v < center - 32000) v = center - 32000;
		if(v > center + 32000) v = center + 32000;
		if(v < 0) v = 0;
		if(v > 65535) v = 65535;
		ramp[0][i] = ramp[1][i] = ramp[2][i] = static_cast<unsigned short>(v);
	}
}

// The panel's variables (made by its file: reading one before that ends the
// game) and window.
static const char *const kPRESS_VAR = "vrv.prefs.press";
static const char *const kCELL_VAR = "vrv.prefs.cell";
static const char *const kSTATUS_VAR = "vrv.prefs.status";
static const char *const kVALUE_VAR = "vrv.prefs.v"; // + the line
static const char *const kWINDOW = "|VrvGamePrefs";
static const char *const kPANEL_FILE = "vrv_game_prefs.cfg";

// A line's button's code (a press or a click): line * 16 + button + 1; a
// line's Reset kLINE_RESET_BASE + line; the page's Reset kRESET_BASE; all
// pages' Reset kALL_RESET_CODE; a tab HudTuner.h's; Close -1.
static const int kBUTTONS_MAX = 16, kRESET_BASE = 50000, kALL_RESET_CODE = 50001, kLINE_RESET_BASE = 51000, kCLOSE_CODE = hudtune::kCLOSE_CODE;
static inline int Code(int line, int button) { return line * kBUTTONS_MAX + button + 1; }
static inline int LineResetCode(int line) { return kLINE_RESET_BASE + line; }
static inline bool DecodeLineReset(int code, int &line)
{
	if(code < kLINE_RESET_BASE || code >= kLINE_RESET_BASE + kLINE_COUNT) return false;
	line = code - kLINE_RESET_BASE;
	return kLINES[line].set != SET_PRESET;
}
static inline bool Decode(int code, int &line, int &button)
{
	if(code < 1 || code > kLINE_COUNT * kBUTTONS_MAX) return false;
	line = (code - 1) / kBUTTONS_MAX;
	button = (code - 1) % kBUTTONS_MAX;
	return button < kSETS[kLINES[line].set].count;
}

// The layout in HUD units from the inside of the window, the HUD layout's
// size and place (HudTuner.h), so a page's tabs and Close stand where the
// Layout's do. A line: its name, its value, its buttons, and its Reset.
static const int kCOLUMN_X = hudtune::kCOLUMN_X, kTOP = 28, kLINE = hudtune::kLINE, kBUTTON_H = hudtune::kBUTTON_H, kBORDER = hudtune::kBORDER;
static const int kLABEL_W = 96, kVALUE_W = 44, kBUTTON_X = 144, kLINE_RESET_W = 38;
// "+1000" does not fit a number's button (the game cut it to "100").
static inline int Pitch(const Line &l) { return (l.set==SET_NUMBER_PALETTE || l.set==SET_METAL_BLEND || l.set==SET_RACE_ICONS || l.set==SET_G3D_ANIM || l.set==SET_G3D_BEAM || l.set==SET_G3D_ICON)?37:l.set==SET_RADAR_STYLE?31:(l.set==SET_G3D_CROSS || l.set==SET_G3D_ARROW || l.set==SET_PATH_END || l.set==SET_FORM_SHAPE)?27:(l.set==SET_HITCOLOUR || l.set==SET_HITSTROKE || l.set==SET_PATH_COLOUR || l.set==SET_RROUTE_MARK || l.set==SET_G3D_RING || l.set==SET_G3D_CROSSCOL || l.set==SET_RING_STYLE || l.set==SET_TG_END)?24:(l.set==SET_AVX_TAD || l.set==SET_AVX_BSTYLE)?50:l.kind == kCHOICE ? 45 : l.set == SET_RANGE ? 33 : l.set==SET_MULT?30:27; }
static inline int ButtonW(const Line &l) { return Pitch(l) - 2; }
static inline int LineX(const Line &l) { return l.column ? kCOLUMN_X : 0; }
// Page 9 mixes step rows (16 units) with three slider rows (34): range, hue
// and ring size; thirteen rows end above the help lines.
static const int kTHIRD_Y[13] = { 0, 16, 32, 48, 64, 98, 132, 166, 182, 198, 214, 230, 246 };
// Pages 13, 14 and 15 keep slider rows at 31 units and compact choice/switch rows below.
static const int kBLOOD_Y[10] = { 0, 31, 62, 93, 124, 155, 186, 218, 234, 250 };
static inline int LineY(const Line &l) { return l.page == 9 ? kTOP + kTHIRD_Y[l.row] : (l.page == 13 || l.page == 14 || l.page == 15) ? kTOP + kBLOOD_Y[l.row] : kTOP + l.row * (l.page == 6 || l.page == 8 ? 34 : l.page == 18 ? 13 : (l.page == 16 || l.page == 19 || l.page == 20) ? 14 : kLINE); }
// A value's field reaches left over what its label leaves empty. In 44 units a
// wide font (BZ1) showed "Standard" as "tANDARD" (T-693); the text is right-aligned,
// so it stands where it always did. A wide TINY takes 5.6 units a character.
static const int kWIDE_CHAR = 6;
static inline int ValueX(const Line &l)
{
	const int label = (static_cast<int>(std::strlen(l.label)) + 1) * kWIDE_CHAR;
	return LineX(l) + (label < kLABEL_W ? label : kLABEL_W);
}
static inline int ValueWidth(const Line &l) { return LineX(l) + kLABEL_W + kVALUE_W - ValueX(l); }
static inline bool HasLineReset(const Line &l) { return l.set != SET_PRESET; }
static inline int LineResetX(const Line &l) { return LineX(l) + kBUTTON_X + Pitch(l) * kSETS[l.set].count; }
static const char *const kSLIDER_VAR = "vrv.prefs.slider";
static inline bool HasLiveSlider(const Line &l) { return (l.page == 6 || l.page == 8 || l.page == 13 || l.page == 14 || l.page == 15 || (l.page == 9 && l.row >= 4 && l.row <= 6)) && l.kind == kNUMBER; }
static inline Box SliderBox(const Line &l) {
	return {LineX(l) + kBUTTON_X, LineY(l) + 18, Pitch(l) * kSETS[l.set].count - 2, 12, 0};
}
static inline int SliderLineAt(int page, float x, float y) {
	for(int i=0;i<kLINE_COUNT;++i) {
		const Line &l=kLINES[i]; if(l.page!=page || !HasLiveSlider(l)) continue;
		const Box b=SliderBox(l);
		if(x>=b.x && x<b.x+b.w && y>=b.y && y<b.y+b.h) return i;
	}
	return -1;
}
static inline float SliderValue(const Line &l, float x) {
	const Box b=SliderBox(l);
	float t=(x-(b.x+3))/static_cast<float>(b.w-6);
	if(t<0)t=0; if(t>1)t=1;
	return std::floor(l.low+(l.high-l.low)*t+0.5f);
}
static const int kPAGE_RESET_X = 0, kPAGE_RESET_W = 170, kALL_RESET_X = 178, kALL_RESET_W = 190;
// A page's window: down to the bottom line (its notes stand under the
// shared status line).
static const int kPAGE_H = hudtune::kSLOT_Y - 2;
static const int kPALETTE_SLOTS=5,kPALETTE_SAVE=53000,kPALETTE_LOAD=53010,kPALETTE_Y=260;

static inline std::vector<Box> Buttons(int page)
{
	std::vector<Box> out;
	for(int i = 0; i < kLINE_COUNT; ++i)
	{
		const Line &l = kLINES[i];
		if(l.page != page) continue;
		for(int b = 0; b < kSETS[l.set].count; ++b)
			out.push_back({ LineX(l) + kBUTTON_X + Pitch(l) * b, LineY(l), ButtonW(l), kBUTTON_H, Code(i, b) });
		if(HasLineReset(l))
			out.push_back({ LineResetX(l), LineY(l), kLINE_RESET_W, kBUTTON_H, LineResetCode(i) });
	}
	out.push_back({ kPAGE_RESET_X, hudtune::kSLOT_Y, kPAGE_RESET_W, kBUTTON_H, kRESET_BASE });
	out.push_back({ kALL_RESET_X, hudtune::kSLOT_Y, kALL_RESET_W, kBUTTON_H, kALL_RESET_CODE });
	if(page == 5) out.push_back({ 280, 280, 240, kBUTTON_H, 52000 });
	if(page == 5) out.push_back({ 560, 280, 240, kBUTTON_H, 52002 });
	if(page == 5) out.push_back({ 0, 280, 240, kBUTTON_H, 52001 });
	if(page == 6) out.push_back({ 0, 264, 300, kBUTTON_H, 52006 });
	if(page == 1) out.push_back({ 0, 226, 240, kBUTTON_H, 52004 });
	if(page == 12) out.push_back({ 0, 252, 198, kBUTTON_H, 52007 });
	if(page == 12) out.push_back({ 202, 252, 100, kBUTTON_H, 52008 });
	if(page == 12) out.push_back({ 306, 252, 98, kBUTTON_H, 52009 });
	if(page == 1) out.push_back({ 280, 226, 240, kBUTTON_H, 52005 });
	if(page==1)for(int i=0;i<kPALETTE_SLOTS;++i) {
		out.push_back({150+i*132,kPALETTE_Y,60,kBUTTON_H,kPALETTE_SAVE+i});
		out.push_back({212+i*132,kPALETTE_Y,60,kBUTTON_H,kPALETTE_LOAD+i});
	}
	for(int p = 0; p < kPAGES; ++p) out.push_back({ hudtune::TabX(p), hudtune::TabY(p), hudtune::kTAB_W, kBUTTON_H, kTAB_BASE + p });
	out.push_back({ hudtune::kCLOSE_X, hudtune::kCLOSE_Y, hudtune::kCLOSE_W, kBUTTON_H, kCLOSE_CODE });
    out.push_back({650,hudtune::kNOTE_Y,170,kBUTTON_H,52003});
	return out;
}
static inline int HitCode(int page, float x, float y)
{
	for(const Box &b : Buttons(page))
		if(x >= b.x - 0.5f && x < b.x + b.w + 0.5f && y >= b.y - 1 && y < b.y + b.h + 1) return b.code;
	return 0;
}
// Labels select a row for help without changing its value.
static inline int HelpLineAt(int page, float x, float y)
{
	for(int i=0;i<kLINE_COUNT;++i) {
		const Line &l=kLINES[i];
		if(l.page==page && x>=LineX(l) && x<LineX(l)+kBUTTON_X && y>=LineY(l) && y<LineY(l)+kBUTTON_H) return i;
	}
	return -1;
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
		if(l.target == kRADAR) return static_cast<float>((static_cast<int>(out) % 360 + 360) % 360);
		while(out > l.high) out -= 360.0;
		while(out < l.low) out += 360.0;
	}
	if(l.set == SET_DECAL_STEP) return static_cast<float>(out > l.high ? l.low : out < l.low ? l.high : out);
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
	if(l.set == SET_DECAL_STEP)
	{
		const int v = static_cast<int>(std::floor(value + 0.5f));
		if(!strcmp(l.key, decals::kEDIT_SOURCE) && v >= 0 && v < decals::Sources) return decals::SourceLabels[v];
		if(!strcmp(l.key, decals::kEDIT_KIND) && v >= 0 && v < decals::Kinds) return decals::KindLabels[v];
		if(!strcmp(l.key, decals::EditKeys[decals::Blend]) && v >= -1 && v <= 4) return decals::BlendLabels[v + 1];
		if(!strcmp(l.key, "race.xh.pack"))
		{
			if(v < 0) return "Base";
			if(v == 0) return "Stock";
			if(v < crosshair::kPACK_COUNT)
			{
				std::string label = crosshair::kPACKS[v].label;
				if(label.size() > 11) label.resize(11);
				return label;
			}
		}
		if(!strcmp(l.key, "race.xh.size") || !strcmp(l.key, "race.cur.size"))
		{
			if(v <= 0) return "Base";
			return std::to_string(v * 25) + "%";
		}
	}
	if(l.set == SET_MULT) snprintf(text, sizeof(text), "%.2f", value);
	else if(l.set == SET_DECIMAL) snprintf(text, sizeof(text), "%.1f", value);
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
static const char *const kPART_GROUPS[kPARTS][7] = {
	{ "COMMANDTEXT", "COMMANDICON", nullptr, nullptr },
	{ "GROUPBACK", "GROUPICON", nullptr, nullptr },
	{ "HULLGAUGE", "AMMOGAUGE", "HOLDER", nullptr },
	{ "MAGENTA", "BRIGHTMAGENTA", "BLACKBLUE", "LANCOLOR" },
	{ "DEFAULT", "LISTBOX", "BACKGROUND", "DARKBACKGROUND", "VRVBUTTON", "VRVTEXT", "VRVPANEL" },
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

// ---- The status line (kSTATUS_VAR) ----------------------------------------

// What a press did and what Enter would press. Each stays inside
// IFaceText.h's kTEXT_MAX for every line and value (GamePrefsTests.cpp):
// the game ends at a longer one (T-513).
static inline std::string Said(const char *format, ...)
{
	char text[256];
	va_list args;
	va_start(args, format);
	vsnprintf(text, sizeof(text), format, args);
	va_end(args);
	return text;
}
static inline const char *LookName(const Look &l) { return Plain(l) ? "the game's own" : PresetOf(l) >= 0 ? kPRESETS[PresetOf(l)].name : "your own"; }
static inline std::string LookSaid(const char *look, const Line &l, const std::string &was, const std::string &now)
{
	if(l.page == 12)
		return Said("Race profile %s (%s %s -> %s): preview updated & saved in VRV-prefs.txt.", look, l.label, was.c_str(), now.c_str());
	return Said("HUD colours %s (%s %s -> %s): on the HUD from the next mission or restart; After shows them.", look, l.label, was.c_str(), now.c_str());
}
static inline std::string TeamsSaid(const std::string &now, int value)
{
	return Said("Team colours: %s now (game.teamcolors %d), and at each mission's start.", now.c_str(), value);
}
static inline std::string LiveSaid(const Line &l, const std::string &was, const std::string &now, const std::string &game)
{
	return Said("%s: %s -> %s now (%s; the game's %s).", l.label, was.c_str(), now.c_str(), l.key, game.c_str());
}
// ours: addon\LocalPrefs.ini is VRV's, so the start-up line went there too.
static inline std::string StartSaid(const Line &l, const std::string &was, const std::string &now, bool ours)
{
	return ours ? Said("%s: %s -> %s from the next start of the game (addon\\LocalPrefs.ini %s).", l.label, was.c_str(), now.c_str(), l.key)
		: Said("%s: %s -> %s in VRV-prefs.txt only: addon\\LocalPrefs.ini is your own (%s).", l.label, was.c_str(), now.c_str(), l.key);
}
static inline std::string PickSaid(const Line &l, const std::string &value, int button)
{
	return Said("%s %s: Enter presses %s. Arrows pick a button, Backspace sets the line back, Page Up/Down: the pages.", l.label, value.c_str(), kSETS[l.set].labels[button]);
}
static inline std::string ResetSaid(const char *what, bool look, bool start)
{
	return Said("%s: the game's own again%s.", what, look ? " (the HUD from the next mission)" : start ? " (from the next start)" : "");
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
static inline bool SameRgba(Rgba a, Rgba b) { return a.r == b.r && a.g == b.g && a.b == b.b && a.a == b.a; }
// Unit and weapon icons (GROUPICON, COMMANDICON) multiply greyscale sprites by
// Background/Gradient (T-529): scaling them by panel Brightness % or dark
// channel sliders crushes enabled icons below stock disabled (127) and empty
// (63) slots. Keep enabled sprites crisp and preserve disabled/empty/alert states.
static inline Rgba IconTint(const Look &l)
{
	Rgba base = Apply(l, { 255, 255, 255, 255 }, false);
	const int peak = base.r > base.g ? (base.r > base.b ? base.r : base.b) : (base.g > base.b ? base.g : base.b);
	if(peak == 0) return { 191, 191, 191, 255 };
	if(peak < 191)
	{
		const double scale = 191.0 / peak;
		base.r = Clamp255(base.r * scale);
		base.g = Clamp255(base.g * scale);
		base.b = Clamp255(base.b * scale);
	}
	const double lum = 0.299 * base.r + 0.587 * base.g + 0.114 * base.b;
	if(lum < 160.0)
	{
		const double lift = (160.0 - lum) / (255.0 - lum);
		base.r = Clamp255(base.r + (255.0 - base.r) * lift);
		base.g = Clamp255(base.g + (255.0 - base.g) * lift);
		base.b = Clamp255(base.b + (255.0 - base.b) * lift);
	}
	return base;
}
static inline double TextLuminance(Rgba c)
{
	const auto linear=[](int n){const double v=n/255.0;return v<=.04045?v/12.92:std::pow((v+.055)/1.055,2.4);};
	return .2126*linear(c.r)+.7152*linear(c.g)+.0722*linear(c.b);
}
static inline double TextContrast(Rgba a,Rgba b)
{
	const double x=TextLuminance(a),y=TextLuminance(b);
	return ((std::max)(x,y)+.05)/((std::min)(x,y)+.05);
}
static inline Rgba ReadableInk(Rgba ink,Rgba back) {
	if(TextContrast(ink,back)>=4.5)return ink;
	const Rgba black={0,0,0,ink.a},white={255,255,255,ink.a};
	return TextContrast(black,back)>=TextContrast(white,back)?black:white;
}
// Foreground is font colour; Background/Gradient are the two fill ends.
// Preserve existing readable text, alpha and hue. When neither black nor
// white fits both ends, minimally move only the offending fill toward its
// contrasting endpoint. This is a nominal fill guarantee, not a claim about
// every 3D scene behind a translucent control.
static inline void ReadableLabels(std::vector<Colour>& colours)
{
	for(Colour& text:colours)if(text.kind==0){
		Colour* ends[2]={nullptr,nullptr};
		for(Colour& fill:colours)if(fill.state==text.state&&fill.kind>=1&&fill.kind<=2)ends[fill.kind-1]=&fill;
		if(!ends[0]||!ends[1]||!ends[0]->c.a||!ends[1]->c.a)continue;
		const auto worst=[&](Rgba ink){return (std::min)(TextContrast(ink,ends[0]->c),TextContrast(ink,ends[1]->c));};
		const Rgba black={0,0,0,text.c.a},white={255,255,255,text.c.a};
		if(worst(text.c)<4.5)text.c=worst(black)>=worst(white)?black:white;
		for(Colour* end:ends)if(TextContrast(text.c,end->c)<4.5){
			const Rgba original=end->c;const int toward=text.c.r?0:255;
			for(int step=1;step<=255;++step){
				const double amount=step/255.;
				end->c={Clamp255(original.r+(toward-original.r)*amount),Clamp255(original.g+(toward-original.g)*amount),Clamp255(original.b+(toward-original.b)*amount),original.a};
				if(TextContrast(text.c,end->c)>=4.5)break;
			}
		}
		// State bit 4 is disabled. Zeroed RGB sliders must not turn disabled
		// labels into the same white as enabled labels after contrast repair.
		if(text.state&4){
			const int tone=TextLuminance(text.c)>.5?160:64;
			const Rgba muted={tone,tone,tone,text.c.a};
			if(worst(muted)>=4.5)text.c=muted;
		}
	}
}
static inline void WeaponHighlights(std::vector<Colour>& colours)
{
	const auto light=[](Rgba c){return .299*c.r+.587*c.g+.114*c.b;};
	for(int state:{0,1})for(int kind:{1,2}){
		Colour* normal=nullptr;Colour* high=nullptr;
		for(Colour& c:colours)if(c.kind==kind){if(c.state==state)normal=&c;if(c.state==state+2)high=&c;}
		if(!normal||!high)continue;
		const double before=light(normal->c);
		if(before>180){const double scale=180/before;normal->c={Clamp255(normal->c.r*scale),Clamp255(normal->c.g*scale),Clamp255(normal->c.b*scale),normal->c.a};}
		const double target=light(normal->c)+48,now=light(high->c);
		if(now<target){const double mix=(target-now)/(255-now);high->c={Clamp255(high->c.r+(255-high->c.r)*mix),Clamp255(high->c.g+(255-high->c.g)*mix),Clamp255(high->c.b+(255-high->c.b)*mix),high->c.a};}
		high->c.a=(std::max)(high->c.a,192);
	}
}
static inline std::vector<Colour> LookGroup(const Look &l, const char *name, const std::vector<Colour> &source)
{
	if(Plain(l)) return source;
	std::vector<Colour> out = source;
	const bool isGroupIcon = !strcmp(name, "GROUPICON");
	const bool isCmdIcon = !strcmp(name, "COMMANDICON");
	if(isGroupIcon || isCmdIcon)
	{
		const Rgba tint = IconTint(l);
		for(size_t i = 0; i < out.size(); ++i)
		{
			const Rgba src = source[i].c;
			// GROUPICON states 1/3 flash pure red when a squad/building is under attack;
			// keep that canonical alert distinct in greyscale and one-hue themes.
			if(isGroupIcon && src.r == 255 && src.g == 0 && src.b == 0)
			{
				out[i].c = src;
				continue;
			}
			const int srcPeak = src.r > src.g ? (src.r > src.b ? src.r : src.b) : (src.g > src.b ? src.g : src.b);
			const double ratio = srcPeak / 255.0;
			out[i].c = { Clamp255(tint.r * ratio), Clamp255(tint.g * ratio), Clamp255(tint.b * ratio), src.a };
		}
		return out;
	}
	for(Colour &c : out) c.c = Apply(l, c.c, c.kind != 0);
	const bool isListbox = !strcmp(name, "LISTBOX") || !strcmp(name, "BLACKBLUE");
	if(isListbox)
	{
		const Rgba accent = IconTint(l);
		for(Colour &c : out)
		{
			if(c.state != 1 && c.state != 3) continue;
			if(c.kind == 0)
			{
				c.c = { Clamp255(accent.r > 200 ? accent.r : 255), Clamp255(accent.g > 200 ? accent.g : 255), Clamp255(accent.b > 200 ? accent.b : 255), c.c.a };
			}
			else
			{
				const double scale = c.state == 3 ? (c.kind == 1 ? 1.0 : 0.78) : (c.kind == 1 ? 0.82 : 0.60);
				c.c = { Clamp255(accent.r * scale), Clamp255(accent.g * scale), Clamp255(accent.b * scale), c.c.a };
			}
		}
		ReadableLabels(out);
		return out;
	}
	// Native BLINK alternates MAGENTA's 0/1 (2/3 while highlighted).
	// One hue and greyscale erase the stock hue-only distinction. Preserve
	// it as a brightness pulse, without changing alpha, hue or static groups.
	// In COMMANDTEXT (the weapon HUD panel) and DEFAULT (panel radio buttons),
	// state 0 is unselected and state 1 is selected; in stock they differ only by hue.
	const bool isCmdText = !strcmp(name, "COMMANDTEXT");
	const bool isDefault = !strcmp(name, "DEFAULT");
	if(strcmp(name, "MAGENTA") && !isCmdText && !isDefault){
		if(!strcmp(name,"VRVBUTTON")||!strcmp(name,"VRVTEXT")||!strcmp(name,"VRVPANEL")||
		   !strcmp(name,"GROUPBACK")||!strcmp(name,"BRIGHTMAGENTA")||!strcmp(name,"LANCOLOR"))ReadableLabels(out);
		return out;
	}
	for(int low : { 0, 2 })
	{
		bool sourceDiffers = false, resultDiffers = false;
		for(int kind = 0; kind < 3; ++kind)
		{
			int first = -1, second = -1;
			for(size_t i = 0; i < source.size(); ++i)
			{
				if(source[i].kind != kind) continue;
				if(source[i].state == low) first = static_cast<int>(i);
				if(source[i].state == low + 1) second = static_cast<int>(i);
			}
			if(first < 0 || second < 0) continue;
			sourceDiffers = sourceDiffers || !SameRgba(source[first].c, source[second].c);
			resultDiffers = resultDiffers || !SameRgba(out[first].c, out[second].c);
		}
		if(isDefault && sourceDiffers)
		{
			// Ensure DEFAULT radio buttons always keep a strong step between unselected (low)
			// and selected (low + 1), even in Dark, Black, Grey, or One-hue presets.
			if(!resultDiffers || l.brightness < 85)
			{
				Rgba accent = IconTint(l);
				for(Colour &c : out)
				{
					if(c.kind == 0) continue;
					if(c.state == low)
						c.c = { Clamp255(c.c.r * 0.55), Clamp255(c.c.g * 0.55), Clamp255(c.c.b * 0.55), c.c.a };
					else if(c.state == low + 1)
					{
						const double scale = (low == 2 ? 1.0 : 0.85) * (c.kind == 1 ? 1.0 : 0.65);
						c.c = { Clamp255(accent.r * scale), Clamp255(accent.g * scale), Clamp255(accent.b * scale), c.c.a };
					}
				}
			}
			continue;
		}
		if(!sourceDiffers || resultDiffers) continue;
		if(isCmdText)
		{
			// T-523: when a custom HUD theme collapses unselected and selected
			// weapon backgrounds to the same color, highlight the active weapon
			// (state 1/3) with solid alpha and brightened saturation/luminance.
			for(Colour &c : out) if(c.state == low + 1 && c.kind != 0)
			{
				c.c.r = Clamp255(c.c.r * 1.35 + 35);
				c.c.g = Clamp255(c.c.g * 1.35 + 35);
				c.c.b = Clamp255(c.c.b * 1.35 + 35);
				c.c.a = 255;
			}
			continue;
		}
		const auto dim = [](Rgba c) { return Rgba{ Clamp255(c.r * 0.55), Clamp255(c.g * 0.55), Clamp255(c.b * 0.55), c.a }; };
		bool changed = false;
		for(Colour &c : out) if(c.state == low && c.kind != 0)
		{
			const Rgba darker = dim(c.c);
			changed = changed || !SameRgba(c.c, darker);
			c.c = darker;
		}
		// With backgrounds explicitly black, pulse the label instead.
		if(!changed) for(Colour &c : out) if(c.state == low && c.kind == 0) c.c = dim(c.c);
	}
	if(isCmdText)WeaponHighlights(out);
	if(isCmdText||isDefault||!strcmp(name,"MAGENTA"))ReadableLabels(out);
	return out;
}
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
			for(const Colour &c : LookGroup(l, name, found->second))
			{
				const Rgba n = c.c;
				snprintf(line, sizeof(line), "\t\t%s(%d, %d, %d, %d, %d);\r\n", kKINDS[c.kind], c.state, n.r, n.g, n.b, n.a);
				out += line;
			}
			out += "\t}\r\n";
			++defined;
		}
	}
	return defined ? out + "}\r\n" : std::string();
}
// Some controls define their colours in their own resource, after init has
// run. Override there, before the first control copies its colours. Keep a
// removable block so a later trip or preset always starts from source RGB.
static const char kRESOURCE_BEGIN[] = "\r\n// VRV: resource colours begin\r\n";
static const char kRESOURCE_END[] = "// VRV: resource colours end\r\n";
static inline std::string ColourSource(std::string text)
{
	// The Font Tool's role lines (FontTool.h) are VRV's too.
	text = fonts::RestoreFonts(text);
	const size_t begin = text.find(kRESOURCE_BEGIN);
	if(begin != std::string::npos)
	{
		const size_t end = text.find(kRESOURCE_END, begin);
		if(end == std::string::npos) throw std::runtime_error("incomplete resource colour block");
		text.erase(begin, end + std::strlen(kRESOURCE_END) - begin);
	}
	return GameText(text);
}
typedef std::map<std::string, std::string> ColourFiles;
template<class Read> static inline ColourFiles ColourSources(Read read)
{
	ColourFiles files;
	const std::string init = ColourSource(read("bzgame_init.cfg"));
	if(init.empty()) return files;
	files.emplace("bzgame_init.cfg", init);
	for(const std::string &name : InitFiles(init))
	{
		const std::string text = ColourSource(read(name.c_str()));
		if(!text.empty()) files.emplace(name, text);
	}
	for(const char *name : { "bzgame_scrap.cfg", "vrv_shell_colors.cfg" })
	{
		const std::string text = ColourSource(read(name));
		if(!text.empty()) files.emplace(name, text);
	}
	return files;
}
static inline ColourFiles ProjectColourParts(const ColourFiles &source, const Look &look)
{
	ColourFiles files = source;
	const auto init = source.find("bzgame_init.cfg");
	if(init == source.end()) return files;
	Groups groups;
	ParseGroups(init->second, groups);
	for(const std::string &name : InitFiles(init->second))
	{
		const auto file = source.find(name);
		if(file != source.end()) ParseGroups(file->second, groups);
	}
	// Referenced init files are kept intact; the root overrides them last.
	const std::string block = ColourBlock(groups, look);
	if(!block.empty()) files[init->first] += std::string(kRESOURCE_BEGIN) + block.substr(block.find("ConfigureInterface")) + kRESOURCE_END;
	for(const char *name : { "bzgame_scrap.cfg", "vrv_shell_colors.cfg" })
	{
		const auto file = source.find(name);
		if(file == source.end()) continue;
		Groups own;
		ParseGroups(file->second, own);
		const std::string patch = ColourBlock(own, look);
		if(patch.empty()) continue;
		const size_t control = file->second.find("CreateControl(");
		files[name].insert(control == std::string::npos ? file->second.size() : control,
			std::string(kRESOURCE_BEGIN) + patch.substr(patch.find("ConfigureInterface")) + kRESOURCE_END);
	}
	return files;
}
// The colours, then the player's fonts (FontTool.h): their role lines in the
// interface files, only for the roles whose files the caller found where these
// files go (an unknown font file aborts the game at its first use).
static inline ColourFiles WithFonts(ColourFiles files, const fonts::Roles &fontRoles)
{
	const auto init = files.find("bzgame_init.cfg");
	if(init == files.end() || !fontRoles.Any()) return files;
	std::vector<std::string> names = InitFiles(init->second);
	names.insert(names.begin(), init->first);
	std::map<std::string, std::string> part;
	for(const auto &name : names) { const auto f = files.find(name); if(f != files.end()) part[name] = f->second; }
	fonts::ProjectFonts(part, fontRoles);
	for(const auto &f : part) files[f.first] = f.second;
	return files;
}
static inline ColourFiles ProjectColours(const ColourFiles &source, const Look &look, const fonts::Roles &fontRoles = {})
{
	return WithFonts(ProjectColourParts(source, look), fontRoles);
}
// The stream the next mission reads the HUD's colours through: the
// profile's Runtime\Colours over the game's files. Made again each time
// (the menu after each mission, a mission's end). Standard writes originals
// into existing indexed files rather than leaving stale copies mounted.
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
static const int kSWATCH_LABEL_X = 424, kSWATCH_NOW_X = 530, kSWATCH_AFTER_X = 676, kSWATCH_W = 128, kSWATCH_H = 22, kSWATCH_TOP = 70, kSWATCH_PITCH = 28;
static inline Rgba Find(const Groups &groups, const char *name, int kind, int state)
{
	const auto found = groups.find(name);
	if(found != groups.end())
		for(const Colour &c : found->second)
			if(c.kind == kind && c.state == state) return c.c;
	return { 255, 255, 255, 255 };
}
static inline Rgba LookColour(const Groups &groups, const Look &l, const char *name, int kind, int state)
{
	const auto found = groups.find(name);
	if(found != groups.end())
		for(const Colour &c : LookGroup(l, name, found->second))
			if(c.kind == kind && c.state == state) return c.c;
	return Apply(l, Find(groups, name, kind, state), kind != 0);
}
static inline bool PartOf(const char *group, int part)
{
	for(const char *name : kPART_GROUPS[part])
		if(name && !strcmp(name, group)) return true;
	return false;
}
// The swatches' groups: now (the look this mission started with), after
// (the panel's), and the picked race's preview (VRVRACE0..4 on Page 12); drawn
// opaque, so the panel's own colours under them do not change them.
static inline std::string SwatchGroups(const Groups &groups, const Look &now, const Look &after, const Look *raceLook = nullptr)
{
	std::string out = "ConfigureInterface()\r\n{\r\n";
	char text[256];
	auto emit = [&](const char *prefix, const Look &l) {
		const bool plain = Plain(l);
		for(int p = 0; p < kPARTS; ++p)
		{
			const Swatch &s = kSWATCHES[p];
			Rgba fore = Find(groups, s.fore, 0, s.foreState), back = Find(groups, s.back, 1, s.backState);
			if(!plain && l.parts[p] && PartOf(s.fore, p)) fore = LookColour(groups, l, s.fore, 0, s.foreState);
			if(!plain && l.parts[p] && PartOf(s.back, p)) back = LookColour(groups, l, s.back, 1, s.backState);
			// The unit groups' parts share the background: the gauges' swatch
			// takes the groups' look on it.
			if(!plain && p == 2 && l.parts[1]) back = LookColour(groups, l, s.back, 1, s.backState);
			// A gauge/icon colour is a fill on the HUD, not a font colour.
			// Keep the sample fill exact while making its explanatory label readable.
			fore=ReadableInk(fore,back);
			snprintf(text, sizeof(text), "\tDefineColorGroup(\"%s%d\") { Foreground(0, %d, %d, %d, 255); Background(0, %d, %d, %d, 255); Gradient(0, %d, %d, %d, 255); }\r\n",
				prefix, p, fore.r, fore.g, fore.b, back.r, back.g, back.b, back.r, back.g, back.b);
			out += text;
		}
	};
	emit("VRVPREFSN", now);
	emit("VRVPREFSA", after);
	emit("VRVRACE", raceLook ? *raceLook : after);
	return out + "}\r\n";
}

// ---- The player's values (VRV-prefs.txt) ----------------------------------

typedef std::map<std::string, float> Values;
static const char *const kFILE_HEAD = "VRV-prefs 1";

// ---- The Races page: a palette for each race ---------------------------------
// A race's palette lives in its own keys (race.<n>.mode ...), so the HUD
// colours page edits the picked race's palette while it is on and the player's
// own (colour.*) while it is off. race.last and the reticle's keys have no page
// row of their own (race.last none at all, the reticle's four the page's rows of
// the picked race).
static inline float Stored(const Values &v, const std::string &key, float fallback)
{
	const auto found = v.find(key);
	return found != v.end() ? found->second : fallback;
}
static inline bool RaceColoursOn(const Values &v) { return Stored(v, "race.hud", 0.0f) != 0.0f; }
static inline int RacePicked(const Values &v)
{
	const int race = static_cast<int>(std::floor(Stored(v, "race.edit", 0.0f) + 0.5f));
	return race >= 0 && race < kRACE_COUNT ? race : 0;
}
// The race the panel edits, -1 for the player's own palette.
static inline int RaceEdited(const Values &v) { return RaceColoursOn(v) ? RacePicked(v) : -1; }
// The race the player played in the last mission (RaceAtStart writes it): the
// palette the next mission's HUD is made with. -1 when the Races page is off or
// that race's own switch is Off.
static inline int PlayRace(const Values &v)
{
	if(!RaceColoursOn(v)) return -1;
	const int race = static_cast<int>(std::floor(Stored(v, "race.last", -1.0f) + 0.5f));
	if(race < 0 || race >= kRACE_COUNT) return -1;
	return Stored(v, "race." + std::to_string(race) + ".on", 0.0f) != 0.0f ? race : -1;
}
// "colour.hue" of race 2 -> "race.2.hue"; "colour.command" -> "race.2.command";
// "radar.lines.hue" -> "race.2.radar.lines.hue"; anything else unchanged.
static inline bool IsRaceRadarKeyName(const char *key)
{
	for(const char *rk : kRACE_RADAR_KEYS) if(!strcmp(key, rk)) return true;
	return false;
}
static inline std::string RacePaletteKey(int race, const char *key)
{
	for(int f = 0; f < 7; ++f)
		if(!strcmp(key, kCOLOUR_FIELD_KEYS[f])) return std::string("race.") + std::to_string(race) + "." + kRACE_FIELDS[f];
	for(int p = 0; p < kPARTS; ++p)
		if(!strcmp(key, kPART_KEYS[p])) return std::string("race.") + std::to_string(race) + "." + kRACE_PART_FIELDS[p];
	return key;
}
static inline std::string RaceRadarKey(int race, const char *key)
{
	return race >= 0 && IsRaceRadarKeyName(key) ? std::string("race.") + std::to_string(race) + "." + key : std::string(key);
}
static inline bool IsPickedRaceScopedKey(const char *key)
{
	return !strncmp(key, "race.ret.", 9) || !strncmp(key, "race.xh.", 8) ||
		!strncmp(key, "race.cur.", 9) || !strncmp(key, "race.radar.", 11) ||
		!strncmp(key, "race.ex.", 8) || !strncmp(key, "race.font.", 10);
}
// A line's key as the panel reads and writes it: the picked race's palette,
// HUD parts and radar while Race HUD is on; per-race rows on Page 12 follow
// the picked race always.
static inline std::string ValueKey(const Values &v, const char *key)
{
	if(IsPickedRaceScopedKey(key)) return std::string("race.") + std::to_string(RacePicked(v)) + (key + 4);
	const int race = RaceEdited(v);
	if(race < 0) return std::string(key);
	if(IsRaceRadarKeyName(key)) return RaceRadarKey(race, key);
	return RacePaletteKey(race, key);
}
// The reticle's colour for the race the player played last, when that race's
// Reticle switch is on (the Races page; CrosshairHost takes it as the reticle's
// tint, so the sheets of the next start are that race's).
static inline int RaceOfReticle(const Values &v)
{
	const int race = static_cast<int>(std::floor(Stored(v, "race.last", -1.0f) + 0.5f));
	if(race < 0 || race >= kRACE_COUNT) return -1;
	return Stored(v, "race." + std::to_string(race) + ".ret.on", 0.0f) != 0.0f ? race : -1;
}
static inline crosshair::Tint RaceReticle(const Values &v, int race)
{
	const std::string prefix = "race." + std::to_string(race) + ".ret.";
	return crosshair::MakeTintFor(crosshair::kTINT_RETICLES,
		static_cast<int>(std::floor(Stored(v, prefix + "mode", static_cast<float>(crosshair::kTINT_COLORIZE)) + 0.5f)),
		static_cast<int>(std::floor(Stored(v, prefix + "hue", 0.0f) + 0.5f)),
		static_cast<int>(std::floor(Stored(v, prefix + "sat", 100.0f) + 0.5f)),
		static_cast<int>(std::floor(Stored(v, prefix + "light", 100.0f) + 0.5f)));
}
static inline crosshair::Tint RaceCursorTint(const Values &v, int race)
{
	const std::string prefix = "race." + std::to_string(race) + ".cur.";
	return crosshair::MakeTintFor(crosshair::kTINT_CURSOR,
		static_cast<int>(std::floor(Stored(v, prefix + "mode", static_cast<float>(crosshair::kTINT_THEME)) + 0.5f)),
		static_cast<int>(std::floor(Stored(v, prefix + "hue", 0.0f) + 0.5f)),
		static_cast<int>(std::floor(Stored(v, prefix + "sat", 100.0f) + 0.5f)),
		static_cast<int>(std::floor(Stored(v, prefix + "light", 100.0f) + 0.5f)));
}
static inline crosshair::RaceProfile RaceCrosshair(const Values &v, int race)
{
	crosshair::RaceProfile p;
	if(race < 0 || race >= kRACE_COUNT) return p;
	const std::string base = "race." + std::to_string(race) + ".";
	p.pack = static_cast<int>(std::floor(Stored(v, base + "xh.pack", -1.0f) + 0.5f));
	p.size = static_cast<int>(std::floor(Stored(v, base + "xh.size", 0.0f) + 0.5f));
	p.retOn = Stored(v, base + "ret.on", 0.0f) != 0.0f;
	p.retTint = RaceReticle(v, race);
	p.curSize = static_cast<int>(std::floor(Stored(v, base + "cur.size", 0.0f) + 0.5f));
	p.curOn = Stored(v, base + "cur.on", 0.0f) != 0.0f;
	p.curTint = RaceCursorTint(v, race);
	p.active = p.pack >= 0 || p.size > 0 || p.retOn || p.curSize > 0 || p.curOn;
	return p;
}
static inline extras::RaceOverrides RaceExtras(const Values &v, int race)
{
	extras::RaceOverrides o;
	if(race < 0 || race >= kRACE_COUNT) return o;
	const std::string base = "race." + std::to_string(race) + ".ex.";
	o.bzui = static_cast<int>(std::floor(Stored(v, base + "bzui", -1.0f) + 0.5f));
	o.icons = static_cast<int>(std::floor(Stored(v, base + "icons", -1.0f) + 0.5f));
	o.gauge = static_cast<int>(std::floor(Stored(v, base + "gauge", -1.0f) + 0.5f));
	o.cursor = static_cast<int>(std::floor(Stored(v, base + "cursor", -1.0f) + 0.5f));
	o.blackout = static_cast<int>(std::floor(Stored(v, base + "blackout", -1.0f) + 0.5f));
	o.active = o.bzui >= 0 || o.icons >= 0 || o.gauge >= 0 || o.cursor >= 0 || o.blackout >= 0;
	return o;
}
static inline bool RaceFontsOn(const Values &v, int race)
{
	return race >= 0 && race < kRACE_COUNT && Stored(v, "race." + std::to_string(race) + ".font.on", 0.0f) != 0.0f;
}
static inline bool RaceHasRadar(const Values &v, int race)
{
	if(race < 0 || race >= kRACE_COUNT) return false;
	const std::string base = "race." + std::to_string(race) + ".";
	if(Stored(v, base + "radar.on", 0.0f) != 0.0f) return true;
	const std::string prefix = base + "radar.";
	for(const auto &e : v) if(e.first.compare(0, prefix.size(), prefix) == 0 && e.first != base + "radar.on") return true;
	return false;
}
static inline int PlayRadarRace(const Values &v)
{
	const int race = PlayRace(v);
	return race >= 0 && RaceHasRadar(v, race) ? race : -1;
}
static inline bool IsRaceStoredKey(const std::string &key)
{
	if(key == "race.hud" || key == "race.edit" || key == "race.last") return true;
	if(key.compare(0, 5, "race.") != 0 || key.size() < 8) return false;
	if(key[5] < '0' || key[5] > '0' + kRACE_COUNT - 1 || key[6] != '.') return false;
	const std::string rest = key.substr(7);
	if(rest == "on" || rest == "radar.on" || rest == "font.on") return true;
	for(int f = 0; f < 7; ++f) if(rest == kRACE_FIELDS[f]) return true;
	for(int p = 0; p < kPARTS; ++p) if(rest == kRACE_PART_FIELDS[p]) return true;
	if(IsRaceRadarKeyName(rest.c_str())) return true;
	return rest == "ret.on" || rest == "ret.mode" || rest == "ret.hue" || rest == "ret.sat" || rest == "ret.light" ||
		rest == "xh.pack" || rest == "xh.size" ||
		rest == "cur.on" || rest == "cur.mode" || rest == "cur.hue" || rest == "cur.sat" || rest == "cur.light" || rest == "cur.size" ||
		rest == "ex.bzui" || rest == "ex.icons" || rest == "ex.gauge" || rest == "ex.cursor" || rest == "ex.blackout";
}
static inline bool IsRaceStoredInRange(const std::string &key, float value)
{
	const std::string rest = key.size() > 7 ? key.substr(7) : std::string();
	if(rest == "on" || rest == "ret.on" || rest == "cur.on" || rest == "radar.on" || rest == "font.on" || rest == "mode") return value >= 0.0f && value <= 1.0f;
	for(int p = 0; p < kPARTS; ++p) if(rest == kRACE_PART_FIELDS[p]) return value >= 0.0f && value <= 1.0f;
	if(IsRaceRadarKeyName(rest.c_str())) { const int l = LineOf(rest.c_str()); return l >= 0 && value >= kLINES[l].low && value <= kLINES[l].high; }
	if(rest == "hue") return value >= -180.0f && value <= 179.0f;
	if(rest == "ret.mode" || rest == "cur.mode") return value >= 0.0f && value <= 3.0f;
	if(rest == "ret.hue" || rest == "cur.hue") return value >= 0.0f && value <= 359.0f;
	if(rest == "ret.sat" || rest == "ret.light" || rest == "cur.sat" || rest == "cur.light") return value >= 0.0f && value <= 100.0f;
	if(rest == "xh.pack") return value >= -1.0f && value <= static_cast<float>(crosshair::kPACK_COUNT - 1);
	if(rest == "xh.size" || rest == "cur.size") return value >= 0.0f && value <= 12.0f;
	if(rest == "ex.bzui") return value >= -1.0f && value <= 2.0f;
	if(rest == "ex.icons") return value >= -1.0f && value <= 3.0f;
	if(rest == "ex.gauge" || rest == "ex.cursor" || rest == "ex.blackout") return value >= -1.0f && value <= 1.0f;
	return value >= 0.0f && value <= 200.0f;
}
static inline float ValueOf(const Values &v, int line)
{
	const std::string key = ValueKey(v, kLINES[line].key);
	const auto found = v.find(key);
	if(found != v.end()) return found->second;
	if(key != kLINES[line].key && !IsPickedRaceScopedKey(kLINES[line].key))
	{
		const auto base = v.find(kLINES[line].key);
		if(base != v.end()) return base->second;
	}
	return kLINES[line].game;
}
static inline void SetKeyOrDefault(Values &v, const char *key, float val)
{
	const int idx = LineOf(key);
	if(idx < 0) return;
	if(val == kLINES[idx].game) v.erase(key);
	else v[key] = val;
}
// Bidirectional sync for mirrored master switches across Sat / Form / Paths so
// changing one page's switch never drifts out of sync with its twin.
static inline void SyncLinked(Values &v, const char *changedKey)
{
	if(!changedKey) return;
	const auto cur = [&](const char *k) { const int i = LineOf(k); return i >= 0 ? ValueOf(v, i) : 0.0f; };
	if(!strcmp(changedKey, "formation.targets")) {
		const bool on = cur("formation.targets") > 0.5f;
		if(!on) SetKeyOrDefault(v, "path.rings", 0.0f);
		else if(cur("path.rings") < 0.5f) SetKeyOrDefault(v, "path.rings", 2.0f);
	} else if(!strcmp(changedKey, "path.rings")) {
		SetKeyOrDefault(v, "formation.targets", cur("path.rings") > 0.5f ? 1.0f : 0.0f);
	} else if(!strcmp(changedKey, "formation.paths")) {
		const bool on = cur("formation.paths") > 0.5f;
		if(!on) SetKeyOrDefault(v, "path.show", 0.0f);
		else if(cur("path.show") < 0.5f) SetKeyOrDefault(v, "path.show", 2.0f);
	} else if(!strcmp(changedKey, "path.show")) {
		SetKeyOrDefault(v, "formation.paths", cur("path.show") > 0.5f ? 1.0f : 0.0f);
	} else if(!strcmp(changedKey, "sat.qpath")) {
		SetKeyOrDefault(v, "path.queued", cur("sat.qpath") > 0.5f ? 1.0f : 0.0f);
	} else if(!strcmp(changedKey, "path.queued")) {
		SetKeyOrDefault(v, "sat.qpath", cur("path.queued") > 0.5f ? 1.0f : 0.0f);
	} else if(!strcmp(changedKey, "path.end")) {
		SetKeyOrDefault(v, "formation.places", 0.0f);
	}
}
// Radar layers share the original style catalogue, but keep independent HSV
// settings. Explicit defaults retain ownership after resetting a layer.
// race == -2 uses RaceEdited(v); -1 uses global; 0..3 uses that race with global fallback.
static inline std::string RadarKey(bool sprite, const char *field) {
	return std::string(sprite ? "radar.sprite." : "radar.lines.") + field;
}
static inline int ResolveRadarRace(const Values &v, int race) { return race == -2 ? RaceEdited(v) : race; }
static inline float RadarValue(const Values &v, int race, const char *key) {
	const int r = ResolveRadarRace(v, race);
	if(r >= 0) {
		const auto rf = v.find(RaceRadarKey(r, key));
		if(rf != v.end()) return rf->second;
	}
	const auto gf = v.find(key);
	if(gf != v.end()) return gf->second;
	const int l = LineOf(key);
	return l >= 0 ? kLINES[l].game : 0.0f;
}
static inline crosshair::Tint RadarTint(const Values &v, bool sprite, int race = -2) {
	const auto value = [&](const char *field) { return static_cast<int>(std::floor(RadarValue(v, race, RadarKey(sprite, field).c_str()) + 0.5f)); };
	return crosshair::MakeTint(value("mode"), value("hue"), value("sat"), value("light"));
}
static inline int RadarStyle(const Values &v, bool sprite, int race = -2) {
	const int style = static_cast<int>(std::floor(RadarValue(v, race, RadarKey(sprite, "style").c_str()) + 0.5f));
	return style >= 0 && style < hudtune::kSTYLE_COUNT ? style : 0;
}
static inline bool OwnsRadar(const Values &v, bool sprite, int race = -2) {
	const int r = ResolveRadarRace(v, race);
	if(r >= 0) {
		const std::string rp = "race." + std::to_string(r) + "." + RadarKey(sprite, "");
		for(const auto &entry : v) if(entry.first.compare(0, rp.size(), rp) == 0) return true;
	}
	const std::string prefix = RadarKey(sprite, "");
	for(const auto &entry : v) if(entry.first.compare(0, prefix.size(), prefix) == 0) return true;
	return false;
}
static inline void RadarLineColour(const Values &v, uint8_t &r, uint8_t &g, uint8_t &b, int race = -2) {
	const auto &style = hudtune::kSTYLES[RadarStyle(v, false, race)];
	r = static_cast<uint8_t>(style.r); g = static_cast<uint8_t>(style.g); b = static_cast<uint8_t>(style.b);
	crosshair::TintedColour(RadarTint(v, false, race), r, g, b);
}
static inline void CopyGlobalRadarToRace(Values &v, int race) {
	if(race < 0 || race >= kRACE_COUNT) return;
	bool any = false;
	for(const char *rk : kRACE_RADAR_KEYS) {
		const auto found = v.find(rk);
		const std::string dst = RaceRadarKey(race, rk);
		if(found != v.end()) { v[dst] = found->second; any = true; }
		else v.erase(dst);
	}
	if(any) v["race." + std::to_string(race) + ".radar.on"] = 1.0f;
}
static inline satrts::ViewSettings ViewOf(const Values &v) {
	satrts::ViewSettings view;
	for(const auto &f:satrts::kViewFields) {
		const int line=LineOf(f.key); if(line<0) continue;
		const float value=ValueOf(v,line);
		if(std::isfinite(value)) view.*(f.member)=static_cast<int>(std::lround(value < -8192 ? -8192 : value > 8192 ? 8192 : value));
	}
	return satrts::NormalizeView(view);
}
static inline bool IsViewPose(const char *key) {
	return !strcmp(key,"sat.pitch") || !strcmp(key,"sat.yaw") || !strcmp(key,"sat.height") ||
		!strcmp(key,"sat.fov") || !strcmp(key,"sat.zoom") || !strcmp(key,"sat.minheight") ||
		!strcmp(key,"sat.maxheight") || !strcmp(key,"sat.minzoom") || !strcmp(key,"sat.maxzoom");
}
static inline void PutView(Values &v, satrts::ViewSettings view) {
	view=satrts::NormalizeView(view);
	for(const auto &f:satrts::kViewFields) {
		const int line=LineOf(f.key); if(line<0) continue;
		const float value=static_cast<float>(view.*(f.member));
		if(value==kLINES[line].game)v.erase(f.key);else v[f.key]=value;
	}
}
static inline void NormalizeCameraValues(Values &v, const char *editedKey=nullptr) {
	auto view=ViewOf(v);
	if(editedKey && IsViewPose(editedKey))view.viewPreset=satrts::VIEW_CUSTOM;
	PutView(v,satrts::WithViewPreset(view,view.viewPreset));
}
// A colour field of a race's palette (-1 for the player's own), the game's
// value when neither has it.
static inline float ColourValue(const Values &v, int race, const char *key)
{
	if(race >= 0)
	{
		const auto found = v.find(RacePaletteKey(race, key));
		if(found != v.end()) return found->second;
	}
	const auto found = v.find(key);
	return found != v.end() ? found->second : kLINES[LineOf(key)].game;
}
static inline Look LookOf(const Values &v, int race)
{
	Look l = {};
	l.mode = static_cast<int>(std::floor(ColourValue(v, race, "colour.mode") + 0.5f));
	l.hue = static_cast<int>(std::floor(ColourValue(v, race, "colour.hue") + 0.5f));
	l.saturation = static_cast<int>(std::floor(ColourValue(v, race, "colour.saturation") + 0.5f));
	l.brightness = static_cast<int>(std::floor(ColourValue(v, race, "colour.brightness") + 0.5f));
	l.red = static_cast<int>(std::floor(ColourValue(v, race, "colour.red") + 0.5f));
	l.green = static_cast<int>(std::floor(ColourValue(v, race, "colour.green") + 0.5f));
	l.blue = static_cast<int>(std::floor(ColourValue(v, race, "colour.blue") + 0.5f));
	// Per-race HUD parts fall back to the player's global part switches when unset.
	for(int p = 0; p < kPARTS; ++p) l.parts[p] = ColourValue(v, race, kPART_KEYS[p]) != 0.0f;
	return l;
}
static inline void PutLookPartsAt(Values &v, const Look &l, int race)
{
	for(int p = 0; p < kPARTS; ++p)
	{
		const std::string key = race < 0 ? std::string(kPART_KEYS[p]) : RacePaletteKey(race, kPART_KEYS[p]);
		const float val = l.parts[p] ? 1.0f : 0.0f;
		if(val == kLINES[LineOf(kPART_KEYS[p])].game) v.erase(key);
		else v[key] = val;
	}
}
// The look the panel shows and edits: the picked race's while the Races page is on.
static inline Look LookOf(const Values &v) { return LookOf(v, RaceEdited(v)); }
// The look the next mission's HUD is made with: the player's own or the race
// they played in the last mission.
static inline Look PlayLook(const Values &v) { return LookOf(v, PlayRace(v)); }
static inline void PutLookAt(Values &v, const Look &l, int race)
{
	const struct { const char *key; int value; } put[] = { { "colour.mode", l.mode }, { "colour.hue", Wrapped(l.hue) }, { "colour.saturation", l.saturation },
		{ "colour.brightness", l.brightness }, { "colour.red", l.red }, { "colour.green", l.green }, { "colour.blue", l.blue } };
	for(const auto &p : put)
	{
		const std::string key = race < 0 ? std::string(p.key) : RacePaletteKey(race, p.key);
		if(static_cast<float>(p.value) == kLINES[LineOf(p.key)].game) v.erase(key);
		else v[key] = static_cast<float>(p.value);
	}
}
// A preset's values (its parts aside) into the palette the panel edits: those
// that are the game's own are not kept.
static inline void PutLook(Values &v, const Look &l) { PutLookAt(v, l, RaceEdited(v)); }
static inline std::string Text(const Values &values)
{
	std::string out = std::string(kFILE_HEAD) + "\n";
	char line[160];
	for(const auto &v : values)
	{
		int source = 0, kind = 0, field = 0;
		if(LineOf(v.first.c_str()) < 0 && !decals::Decode(v.first, source, kind, field) && !IsRaceStoredKey(v.first)) continue;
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
		// T-842: a weapon category's decal setting has no line of its own.
		int source = 0, kind = 0, field = 0;
		if(l < 0 && decals::Decode(name, source, kind, field)) { if(decals::InRange(field, value)) values[name] = value; continue; }
		if(l < 0 && IsRaceStoredKey(name)) { if(IsRaceStoredInRange(name, value)) values[name] = value; continue; }
		if(l < 0 || l == LineOf("colour.preset") || !(value >= kLINES[l].low && value <= kLINES[l].high)) continue;
		values[name] = value;
	}
	return true;
}
static const char* const kPALETTE_KEYS[]={"colour.mode","colour.hue","colour.saturation","colour.brightness","colour.red","colour.green","colour.blue","colour.command","colour.groups","colour.gauges","colour.chat","colour.menus"};
static inline std::wstring PaletteFile(int slot) {
	return slot>=0&&slot<kPALETTE_SLOTS?L"VRV-colour-slot"+std::to_wstring(slot+1)+L".txt":std::wstring();
}
static const char kMENU_PALETTE[]="vrv.prefs.menu.palette";
static const char kMENU_PALETTE_STATUS[]="vrv.prefs.menu.palette_status";
static inline std::string PaletteText(const Look& look) {
	Values values;PutLookAt(values,look,-1);
	for(int i=0;i<kPARTS;++i)values[kPART_KEYS[i]]=look.parts[i]?1.f:0.f;
	for(const char* key:kPALETTE_KEYS)if(!values.count(key))values[key]=kLINES[LineOf(key)].game;
	return Text(values);
}
static inline bool ReadPalette(const std::string& text,Look& look) {
	Values values;
	if(text.size()>4096 || !Parse(text,values) || values.size()!=12)return false;
	std::istringstream input(text);std::string line;std::getline(input,line);int lines=0;
	while(std::getline(input,line)){if(!line.empty()&&line.back()=='\r')line.pop_back();if(!line.empty())++lines;}
	if(lines!=12)return false;
	for(const char* key:kPALETTE_KEYS)if(!values.count(key))return false;
	for(const auto& value:values)if(value.second!=std::floor(value.second))return false;
	look=LookOf(values);return true;
}
static inline void PutPalette(Values& values,const Look& look) {
	PutLook(values,look);
	for(int i=0;i<kPARTS;++i)values[kPART_KEYS[i]]=look.parts[i]?1.f:0.f;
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
		const bool isTeamStartup = l.set == SET_TEAMCOLOUR || !strcmp(l.key, "ScrambleTeamplayColors");
		if((l.target != kSTART && !isTeamStartup) || found == v.end()) continue;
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
	{ "Team colours, Team A/B, view range, scene gamma/contrast/brightness and Doppler wave settings change at once and stay (VRV-prefs.txt).",
		"Team A (player/allies, default Blue) and Team B (enemies, default Red) apply now and write addon\\LocalPrefs.ini for the next start.",
		"Click Reset on any row, Reset page or Reset all to restore defaults; Backspace resets the picked row. Page Up/Down: the pages." },
	{ "These the game reads as it starts: from the next start (the profile's addon\\LocalPrefs.ini, after VRV's colour limit).",
		"Sound: a share of each kind's loudness, 0 to 2 (1.00 the game's); above 1 counts only with the volume slider under full.",
		"Click a button or pick one with the arrows and press Enter; Backspace sets the line back. Page Up/Down: the pages." },
	{ "Modern RTS Satellite controls apply at once and stay (VRV-prefs.txt). WASD pans camera without moving your craft; Classic keeps stock keys.",
		"Satellite fog Off clears the wash only in this view; Range 700..2000 m sets clear sight and returns the game's values when you leave.",
		"Q: combat Attack-move / Attack; scavenger Scavenge here (white); service repair ally. E Follow, F Guard/hold, X Stop, Z Patrol, G Move, T Same-type." },
	{ "The hitmarker flashes an X around your reticle for damage you deal: a hit, a heavy one (over 40 % of the victim's hull in one attack) and a kill. Off by default.",
		"Each target switch stands alone: combat, service, pilots, buildings, extractors (the Scion CLASS_EXTRACTOR scrap maker) and other objects.",
		"Preview shows a class without damage. Size, gap, thickness and colours change at once; sounds look for hit_mark.wav, hit_crit.wav and hit_kill.wav in the game's files." },
	{ "Game keeps the native view; Top looks straight down; 45deg uses a diagonal side view. Editing a view value selects Own.",
		"Smoothing Off removes movement and angle glide without losing your amounts. Drag the sliders or use the step buttons; release saves.",
		"Height and zoom bounds limit the wheel. Zoom changes the base FOV; bounds keep the resulting field between 10 and 140 degrees." },
	{ "Incoming damage has three independent cues: edge icons, arrows around the real reticle and a soft edge mask. Each has its own switch, geometry and time.",
		"Coverage is mask depth as a share of the shorter viewport side. Higher Fade curve concentrates colour near the edge. Colour is shared by all three.",
		"Arrow radius is the distance from the reticle centre in HUD units; arrows follow the reticle live and stay on screen with their X/Y shift." },
	{ "Radar colours: lines apply live; full sprite and background apply after restarting the game.",
		"Each layer keeps its own preset and Hue / Colorize, saturation and light. Drag sliders; release saves.",
		"Previews show the selected colours; blips keep their team colours. HUD palette changes do not recolour the radar." },
	{ "Shift+F2 and Shift+F3 have separate settings. Cockpit uses the first-person reticle. Ring uses the BZ1-style surface mark.",
		"Laser beam brings the game's laser back. Ring size scales the ring; Aim distance is its range when the ray hits nothing.",
		"Rigid camera follows the drawn craft from behind; pitch and roll shares 0 keep the horizon level for hovering, Lift raises it." },
	{ "", "", "" },
	{ "", "", "" },
	{ "A palette for each race: turn Race HUD on, pick a race and set it on the HUD page (Preset, Hue, parts) as usual;",
		"that race's palette is then what a mission's HUD is made with while you play it. A race switched Off keeps your own palette.",
		"Reticle colours the reticle for the picked race (Colorize): area of the next start, like the reticle colours' page." },
	{ "Hit-blood drops scale opacity & size by actual HP removed per 1 hit, cooling down per target (default 5s) across fights.",
		"Spray dir Impact (default) splatters from the struck face/attacker angle instead of always through the back; Race colour by default.",
		"Full dmg HP sets the HP loss for 100% intensity/size; Min dmg opac/size keep tiny hits faint yet visible. Spray cone sits on Spray." },
	{ "Where a pilot dies, persistent blood pools stack separately on terrain or building pads underneath (independent of hit blood).",
		"Pilot colour Race (default): ISDF red, Scion white, Cerberi purple, Hadean brown; editing Pilot red/green/blue switches to Custom.",
		"Opacity %, brightness, size, lifetime, fade and range apply live and independently of hit-blood drops." },
	{ "Hit-blood spray trajectory: Spray angle, Max height m and Max reach m control how steeply droplets arc to the ground or pad.",
		"Scatter % widens the cone and Hit offset % shifts the start outward along the spray direction (Impact/Back/Reflect/Thru).",
		"The Pilots page controls blood pools beneath fallen pilots." },
	{ "VRV Tactical Radar (IA only): APD status bar, tight dynamic TAD contact list, RWR/MWS threat warnings, ECM pulse (Ctrl+Alt+C), and RLD modes (Ctrl+Alt+R).",
		"3D target brackets render at full FPS locked to interpolated mesh bounds with automatic distance scaling, optional HP bar, ballistic lead pip, and off-screen arrows.",
		"Ctrl+Alt+T cycles TAD designation (Shift reverses), Ctrl+Alt+X clears. All visual bracket settings apply live without rebuilding textures." },
	{ "Space orders Attack-move. Ctrl+Space orders Forced Go To. Each unit gets its own reachable place.",
		"Columns 0 means automatic. Facing Travel aligns with the approach. Search looks for a replacement when a place is blocked.",
		"Green marks show places. Red rings show attack targets, cyan shows Follow, and gold shows a pool claimed by an allied scavenger." },
	{ "Ground path lines: direct orders, queued Satellite waypoints, a builder's build site and a scavenger's claimed pool.",
		"Show paths Off hides all lines; Picked draws them only for the selected units. Colours, width, style and the end marker apply live.",
		"The switches below choose the units whose paths show. Updates per second trades smoothness for frame time (8 is the default)." },
	{ "Map Radar and Cockpit Radar route lines and destination markers. Show routes Paths follows the Paths page; Picked or Always runs on its own.",
		"Line style, colour, opacity, dash/gap lengths, width and marker shape/size/colour apply live on both radars without restarting.",
		"Fog of war: Fog of war switch, Fog unseen/seen %, Fog sight m and Cheat fog off for game.cheat bzradar. In play: Ctrl+. > Routes." },
	{ "3D holographic Go To ground marker: ring style, glow disc, light beam, crosshair, pointer arrow, hovering unit icon and F1..F10 group badge.",
		"Every size, lift, opacity, colour, tint and animation setting updates live over the battlefield without restarting or affecting lockstep.",
		"Set Show on Waypt to mark every queued point or All to include Attack/Build/Pool destinations; Unpicked 0 % shows selected units only." },
};

static inline std::string Quoted(const char *text) { return std::string("\"") + text + "\""; }
// A button: the frame the game draws is x, y, w, kBUTTON_H (its border
// outside its Size, HudTuner.h); with a variable, a radio button of it
// lit at Value.
static inline std::string ButtonCfg(const std::string &name, int x, int y, int w, const char *text, const std::string &command, int value = 0, const char *var = nullptr, const char *font = "TINY")
{
	char out[896];
	const std::string style = var ? std::string("Style(\"ROLLOVER\", \"RADIO\", \"OUTLINE\"); UseVar(") + Quoted(var) + "); Value(" + std::to_string(value) + ");"
		: "Style(\"ROLLOVER\", \"OUTLINE\");";
	// Native RADIO buttons in the Escape menu emit Button::Select rather than
	// Button::Press; bind both so mouse clicks fire in Play and in Escape.
	const std::string notify = var
		? std::string("NotifyParent(\"Button::Press\", \"") + name + "\"); NotifyParent(\"Button::Select\", \"" + name + "\");"
		: std::string("NotifyParent(\"Button::Press\", \"") + name + "\");";
	snprintf(out, sizeof(out), "\t\tCreateControl(\"%s\", \"BUTTON\") { Position(%d, %d); Size(%d, %d); BorderSize(%d); BevelSize(2); Font(\"%s\"); Text(\"%s\"); %s Cursor(\"Highlight\"); %s }\r\n"
		"\t\tOnEvent(\"%s\") { %s }\r\n",
		name.c_str(), x + kBORDER, y + kBORDER, w - 2 * kBORDER, kBUTTON_H - 2 * kBORDER, kBORDER, font, text, style.c_str(), notify.c_str(), name.c_str(), command.c_str());
	return out;
}
static inline std::string StaticCfg(const std::string &name, int x, int y, int w, int h, const char *text, const char *var, const char *justify, const char *extra = "Style(\"TRANSPARENT\");", const char *font = "TINY")
{
	char out[640];
	snprintf(out, sizeof(out), "\t\tCreateControl(\"%s\", \"STATIC\") { Position(%d, %d); Size(%d, %d); Font(\"%s\"); Text(\"%s\");%s%s%s JustifyText(\"%s\"); %s }\r\n",
		name.c_str(), x, y, w, h, font, text, var ? " UseVar(\"" : "", var ? var : "", var ? "\");" : "", justify, extra);
	return out;
}
static inline std::string PressCmd(int code) { return "Cmd(\"" + std::string(kPRESS_VAR) + " " + std::to_string(code) + "\");"; }

// One explicit semantic description per offered setting. Selection is separate
// from editing, so reading help never writes a preference or previews audio.
struct SettingHelp { const char *key, *text; };
static const SettingHelp kSETTING_HELP[] = {
	{"formation.shape", "Choose a grid, staggered grid, line, column or wedge."},
	{"formation.spacing", "Sets the distance between places in metres."},
	{"formation.columns", "Sets the grid or wedge width. Zero fits the width to the group."},
	{"formation.facing", "Travel faces along the approach. Map uses a fixed map heading."},
	{"formation.slope", "Reject places and final approaches steeper than this angle."},
	{"formation.search", "Search this many metres around each blocked place for level, reachable ground."},
	{"formation.footprint", "Check the ground out to this radius around each place."},
	{"formation.places", "Optional separate pad for formation slots when 3DMark is Off (replaces Line end on formation seats; default Off)."},
	{"formation.marker", "Set the radius of formation slot markers in metres (1 to 6)."},
	{"formation.mshape", "Shape of formation slot markers: Sqr (box), Dia (diamond), Cir (disc), Rng (ring), Hex, Pls (+) or X."},
	{"formation.mcolor", "Colour of formation slot markers (default Grn; Def also uses green)."},
	{"formation.malpha", "Opacity of formation slot markers on the terrain, 10 to 100 percent (default 82)."},
	{"formation.paths", "Master toggle for ground path lines (live-synced with Paths > Show paths)."},
	{"formation.targets", "Master toggle for target rings (live-synced with Paths > All rings)."},
	{"pulse.on", "Show the converging 4-arrow ground pulse animation when issuing Go To or Attack orders."},
	{"pulse.color", "Colour of the 4-arrow click order ground pulse (default Grn)."},
	{"pulse.size", "Scale of the 4-arrow click order ground pulse in percent, 25 to 300 (default 100)."},
	{"pulse.alpha", "Peak opacity of the 4-arrow click order ground pulse, 10 to 100 percent (default 93)."},
	{"pulse.ms", "Duration of the 4-arrow click order ground pulse in milliseconds, 150 to 2000 (default 640)."},
	{"path.show", "Off hides every ground path line (synced with Form > Direct paths). Picked draws selected only; Always draws all."},
	{"path.color", "Def keeps each order's own colour (green Move, red Attack, cyan Patrol, yellow Defend). Others paint every path one colour."},
	{"path.sat", "Saturation of the path colour: 0% is grey and 100% keeps the colour as it is."},
	{"path.alpha", "Opacity of the path line ribbon."},
	{"path.width", "Line width as a share of the normal 0.7 m ribbon; 100% is the default."},
	{"path.style", "Solid draws a continuous ribbon. Dashed, Dotted and Dash-dot break it into a repeating pattern along the route."},
	{"path.rate", "How many times a second the paths are rebuilt. Higher follows the craft more closely and costs more frame time."},
	{"path.end", "Flat marker shape at the end of a path or waypoint: Off, Dia, Cir, Sqr, Pls (+), X or Rng (ring)."},
	{"path.endsize", "The path line-end marker's radius in metres (1 to 8)."},
	{"path.targetend", "Shape of the flat mark under attacked enemy or followed unit targets: Sam (Line end), Off (hide), Dia, Cir, Sqr, Pls, X or Rng."},
	{"path.tgendcol", "Independent colour for the flat line-end mark under enemy or unit targets; Sam follows End colour."},
	{"path.move", "Draw direct Move, Go To and Defend ground path lines."},
	{"path.attack", "Draw ground path lines to attacked targets."},
	{"path.queued", "Draw queued multi-leg Satellite waypoint path lines (live-synced with Sat > Queue paths)."},
	{"path.ringidle", "Opacity of a target ring whose owning unit is not selected (when All rings is Always)."},
	{"path.combat", "Combat craft (excluding turrets): Off hides, On follows Show paths/rings, Always shows even when Picked and unselected."},
	{"path.turrets", "Turrets: Off hides, On follows Show paths/rings, Always shows even when Picked and unselected."},
	{"path.service", "Service trucks and medics: Off hides, On follows Show paths/rings, Always shows even when Picked and unselected."},
	{"path.scav", "Scavengers: Off hides, On follows Show paths/rings, Always shows all scavenger paths/rings even when unselected."},
	{"path.builders", "Construction rigs: Off hides, On follows Show paths/rings, Always shows all builder paths/rings even when unselected."},
	{"path.buildpaths", "Builder path to build/upgrade site: Off hides, On follows Show paths, Always shows even when Picked and unselected."},
	{"path.pool", "Scavenger path to claimed pool: Off hides, On follows Show paths, Always shows even when Picked and unselected."},
	{"path.rings", "Master mode for all 5 ring types below (synced with Form > Target rings): Off, Picked (selected units), or Always."},
	{"path.attackring", "Enemy attack target rings: Off hides, On follows All rings, Always shows even when Picked and unselected."},
	{"path.followring", "Cyan Follow target rings: Off hides, On shows when follower is selected, Always shows even when unselected."},
	{"path.buildring", "Cyan build/upgrade site rings: Off hides, On follows All rings, Always shows even when Picked and unselected."},
	{"path.poolring", "Gold claimed-pool rings: Off hides, On follows All rings, Always shows even when Picked and unselected."},
	{"path.scavring", "Gold rings on scavengers claiming a pool: Off hides, On follows All rings, Always shows even when Picked and unselected."},
	{"path.ringstyle", "Target ring geometry under enemies, allies, build sites and pools: Sft, Sld, Sg8, Sg4, Dbl, Hex, Sqr or Dia."},
	{"path.ringw", "Band thickness of target rings in percent, 40 to 250 (default 100)."},
	{"path.ringanim", "Live animation on target rings: Off, Pulse, Spin, Both, or Wave (expanding ripple)."},
	{"path.ringcolor", "Def keeps each ring's own colour (red Attack, cyan Follow/Build, gold Pool/Scav). Others paint all rings one colour."},
	{"path.atkcol", "Independent colour specifically for enemy Attack target rings; Sam follows Ring colour."},
	{"path.ringalpha", "Opacity scale of target rings in percent (100% keeps each ring's full strength)."},
	{"path.ringsize", "Radius scale of target rings in percent (100% is the default size)."},
	{"path.allies", "On includes allied teammates' target rings; Off restricts target rings to your own units."},
	{"path.idlealpha", "Opacity of a path whose unit is not selected (100% ignores the distinction)."},
	{"path.endcolor", "Colour of path end markers: Def keeps each order's true colour (red Attack, green Move, cyan Build, gold Pool)."},
	{"path.endalpha", "Opacity of the flat end marker at destinations and waypoints."},
    {"command.keepopen", "On keeps the command menu and units selected after an order, in FPS and Satellite. Off closes it as in stock. Tab still closes it. Saved for this player; applies immediately."},
    {"command.gotomode", "Default Go To and Go To Nav mode: Forced ignores enemies, React fights back if hit, Attack engages enemies along the way. Ctrl still forces."},
	{"radar.lines.style", "Choose the lines' original radar preset. The sprite preset and its tint stay unchanged."},
	{"radar.lines.mode", "Off preserves the preset. Hue rotates its colours; Colorize selects one hue. Radar lines apply live."},
	{"radar.lines.hue", "Line hue angle, 0 to 359 degrees. Hue rotates the preset; Colorize uses this angle as the final hue."},
	{"radar.lines.sat", "Radar line saturation. Zero is grey; 100% keeps the preset saturation in Hue mode."},
	{"radar.lines.light", "Radar line brightness, from black at 0% to the preset at 100%. Team blips and other HUD parts stay unchanged."},
	{"radar.sprite.style", "Choose the full radar sprite's original preset. Its separate tint applies on top, after a game restart."},
	{"radar.sprite.mode", "Off keeps the preset. Hue rotates colours, so white/grey stays grey; Colorize paints one hue. Restart the game to apply."},
	{"radar.sprite.hue", "Full sprite hue angle, 0 to 359 degrees. Its preview changes here; restart the game to apply to the radar."},
	{"radar.sprite.sat", "Full sprite saturation. Zero is grey; 100% keeps the original saturation in Hue mode. Requires a game restart."},
	{"radar.sprite.light", "Full sprite brightness, from black at 0% to the original at 100%. Requires a game restart."},
	{"radar.grid.density", "Grid density, 25-400% of stock, at stops 25, 50, 100, 200 and 400%; other percents round to the nearer one. Drag the slider or use the buttons. Applies live."},
	{"radar.air.line", "While you are in the air, a line on the radar from you straight down to the ground, in the radar's line colour. Applies live. Off draws nothing."},
	{"radar.map.stick", "Length of the white heading stick on the map radar, as a share of the map's width. 0 is the stock 10 pixels. Applies live."},
	{"radar.map.reach", "On: the map stick's tip ends where your craft's radar ends (its scan range at the map's scale). Off: Map stick %. Applies live."},
	{"avionics.on", "Enables the Tactical Radar panels, contact list and threat alerts in IA. The T target bracket has its own switch."},
	{"avionics.apd", "Annunciator row TVL IFF TAD RWR CMS: green works, grey off, amber degraded, dark not available yet."},
	{"avionics.iff", "Classify contacts as FRIENDLY or HOSTILE from team relations. Off masks every contact to UNKNOWN."},
	{"avionics.rwr", "TRACKING alert when an enemy your team sees has picked you as its engine target. Never from distance alone."},
	{"avionics.banner", "The centred warning line: TRACKING with range, then THREAT CLEARED. Clock puts the bearing in the text (3 O'CLOCK); Arrow shows it as an arrow left of the line."},
	{"avionics.audio", "A short double tone when a new track starts, at most once in 2 seconds."},
	{"avionics.volume", "Volume of the track and missile warning tones."},
	{"avionics.hold", "How long an RWR track alert stays lit after the last confirmed sample, in tenths of a second."},
	{"avionics.tadstyle", "TAD contact list above APD: Compact bearings, Full O'CLOCK bearings, or Off. The background fits the visible text."},
	{"avionics.tadrows", "Maximum simultaneous contact rows shown in the TAD list (1 to 6). Only active rows take space."},
	{"avionics.tadidle", "Off hides the TAD list when no contacts are visible. On keeps one compact RLD mode status row."},
	{"avionics.rlmode", "Default cockpit radar mode on mission start: DEM (stock), TSM (50% grid), or THR (25% grid, hostiles first). Cycle with Ctrl+Alt+R."},
	{"avionics.boxon", "Shows the current T target bracket even with Tactical Radar off. With Radar on, the bracket filter adds other contacts."},
	{"avionics.boxstyle", "3D bracket shape: Corners (L-brackets), Box (full frame), Diam (tactical diamond), or Cross (4 inward ticks)."},
	{"avionics.boxfilter", "Chooses additional brackets when Tactical Radar is on. Pri shows one target at a time. The current T target takes priority."},
	{"avionics.boxmax", "Maximum simultaneous 3D target brackets drawn on screen (1 to 6)."},
	{"avionics.boxscale", "Scale multiplier for 3D target bracket size around the projected target silhouette (50 to 200 percent)."},
	{"avionics.boxthick", "Line stroke thickness of 3D brackets, lead pip, and off-screen chevrons in screen pixels (1 to 4 px)."},
	{"avionics.boxalpha", "Opacity of 3D brackets, HP bar, lead pip, and off-screen arrows (10 to 100 percent)."},
	{"avionics.boxhp", "Show hull health above the target frame."},
	{"avionics.leadpip", "Show a yellow dotted arrow along the hostile craft's aim reticle."},
	{"avionics.boxshield", "Show the target's purple shield meter below the frame."},
	{"avionics.tadarrow", "Show a bearing arrow beside each contact in the TAD list."},
	{"avionics.aimlength", "Length of the enemy aim arrow in world metres."},
	{"avionics.warnx", "Moves the warning line right (+) or left (-), in HUD units."},
	{"avionics.tadx", "Moves the TAD contact list right (+) or left (-), in HUD units."},
	{"avionics.tady", "Moves the TAD contact list down (+) or up (-), in HUD units."},
	{"avionics.offscreen", "Show a directional edge chevron pointing toward a priority missile, RWR threat, or TAD target outside your view."},
	{"avionics.opacity", "Background shade opacity of the APD, TAD rows, and warning banner (0 transparent to 100 solid)."},
	{"avionics.apdx", "Moves the APD row and TAD list right (+) or left (-), in HUD units."},
	{"avionics.apdy", "Moves the APD row and TAD list down (+) or up (-), in HUD units."},
	{"avionics.warny", "Moves the warning line down (+) or up (-), in HUD units."},
	{"avionics.mws", "MISSILE INBOUND / TARGETED when a hostile guided missile's engine target is your craft; the range line falls as it closes. A linear closing test, not an intercept prediction."},
	{"avionics.cms", "Experimental ECM pulse (Ctrl+Alt+C): clears one confirmed guided missile's engine target. Not flares or chaff, no immunity, and refused in network games. Each press spends a charge."},
	{"avionics.cmscharges", "Charges per craft; a respawn or a new craft refills them."},
	{"avionics.testfail", "Local diagnostic only: 0 off; 1 TVL, 2 IFF, 3 TAD, 4 RWR, 5 CMS show FAILED for 6 seconds, then one bounded restart. No world damage."},
	{"colour.preset", "Apply a complete HUD palette. Individual HUD-part switches stay as you chose them."},
	{"colour.mode", "Shift rotates existing hues; One hue recolours every enabled HUD part with the selected Hue."},
	{"colour.hue", "Colour-wheel angle in degrees. Shift adds this angle; One hue uses it as the final colour."},
	{"colour.saturation", "Colour intensity. Zero makes the enabled HUD parts grey; 100% preserves their saturation."},
	{"colour.brightness", "Background brightness of enabled HUD parts. Text keeps its own brightness for readability."},
	{"colour.red", "Red-channel multiplier for the enabled HUD parts. 100% leaves this channel unchanged."},
	{"colour.green", "Green-channel multiplier for the enabled HUD parts. 100% leaves this channel unchanged."},
	{"colour.blue", "Blue-channel multiplier for the enabled HUD parts. 100% leaves this channel unchanged."},
	{"colour.command", "Include the command panel's text and icons in your HUD palette."},
	{"colour.groups", "Include the unit-group panel's backgrounds and icons in your HUD palette."},
	{"colour.gauges", "Include hull, ammo and holder gauges in your HUD palette."},
	{"colour.chat", "Include chat and score colour groups in your HUD palette."},
	{"colour.menus", "Include menu backgrounds, lists, buttons and labels in your HUD palette."},
	{"teams.colours", "Choose the game's team-colour mode: stock behaviour, disabled, individual players or teams."},
	{"gameprefs.VisibilityMult", "Fraction of the map's view range to draw. Pulls the range inward; cannot extend the map's limit."},
	{"gameprefs.MaxVisibility", "Maximum visible distance in metres, still bounded by the map and visibility multiplier."},
	{"gameprefs.MinFogRange", "Distance in metres where fog may begin. The map's own fog limits still apply."},
	{"gameprefs.MaxFogRange", "Distance in metres where fog reaches its far limit. The map's own fog limits still apply."},
	{"view.gamma", "Scene gamma ramp. Higher values brighten midtones; 1.00 preserves the stock curve."},
	{"view.contrast", "Scene contrast around mid-grey. 100% preserves the stock contrast."},
	{"view.brightness", "Scene brightness offset. 100% preserves the stock brightness."},
	{"TeamColorTeamA", "Colour for your team and allies. Applies now and is kept for the next game start."},
	{"TeamColorTeamB", "Colour for enemy teams. Applies now and is kept for the next game start."},
	{"ScrambleTeamplayColors", "Allow the game's teamplay colour scrambling instead of keeping the fixed team colours."},
	{"wave.volume", "Strength of the Doppler wave's loudness modulation. Zero removes that modulation."},
	{"wave.pitch", "Strength of Doppler pitch modulation on moving sounds."},
	{"wave.shift", "Strength of Doppler frequency shifting on moving sounds."},
	{"wave.wah", "Strength of the Doppler wave's wah modulation."},
	{"wave.echo", "Strength of terrain echo in the Doppler wave effect."},
	{"wave.speed", "Rate of the Doppler wave modulation; higher values run the effect faster."},
	{"view.saturation", "Scene colour intensity. Zero produces greyscale; 100% preserves normal saturation."},
	{"ShowFPS", "Show the engine's frames-per-second counter."},
	{"ShowVersion", "Show the engine version overlay."},
	{"PauseSPOnAlttab", "Pause a single-player mission when the game loses focus."},
	{"AudioWhenAltTabbed", "Continue playing game audio while another window has focus."},
	{"Enable3DAudio", "Enable the game's spatial 3D audio path."},
	{"TimestampOnscreenChat", "Add time stamps to on-screen chat messages."},
	{"ShowAIonAIKillMessages", "Allow the engine's kill messages for AI killing AI."},
	{"ShowHistogram", "Show the engine's score histogram."},
	{"ScoresVisible", "Keep the engine's score display visible."},
	{"ClearChatBetweenGames", "Clear the previous game's chat when starting another game."},
	{"ShowWarningOnOptionsRequireRestart", "Show the engine's notice when an option requires restarting the game."},
	{"AudioMultiplier_UNIT_DLG", "Unit acknowledgement voice volume. 1.00 is stock; above 1 helps only below full master volume."},
	{"AudioMultiplier_MISSION_DLG", "Mission dialogue volume. 1.00 is stock; above 1 helps only below full master volume."},
	{"AudioMultiplier_INTERFACE", "Interface sound volume. 1.00 is stock; above 1 helps only below full master volume."},
	{"AudioMultiplier_WEAPON", "Weapon sound volume. 1.00 is stock; above 1 helps only below full master volume."},
	{"AudioMultiplier_ORDNANCE", "Projectile sound volume. 1.00 is stock; above 1 helps only below full master volume."},
	{"AudioMultiplier_EXPLOSION", "Explosion sound volume. 1.00 is stock; above 1 helps only below full master volume."},
	{"AudioMultiplier_ENGINE", "Vehicle engine sound volume. 1.00 is stock; above 1 helps only below full master volume."},
	{"AudioMultiplier_AMBIENT", "Ambient sound volume. Values above 1 help only below full master volume."},
	{"sat.profile", "Classic keeps stock Satellite keys; WASD pans with movement keys; Edge uses the screen edges."},
	{"sat.grid", "Auto follows the camera profile. QEFXZG: Q Attack, E Follow, F Defend, X Stop, Z Patrol, G Move; Stock keeps native keys."},
	{"sat.edge", "Pan when the pointer reaches the screen edge. Auto follows the selected camera profile."},
	{"sat.drag", "Mouse button used to drag-pan the Satellite camera: right, middle, both or disabled."},
	{"sat.invdrag", "Reverse the direction of Satellite drag-panning."},
	{"sat.recenter", "Choose how to centre the Satellite camera on a selected group: double-tap, Space or disabled."},
	{"sat.qpath", "Draw queued Satellite waypoints and connecting paths. Shift+left-click queues ground waypoints."},
	{"sat.mapframe", "Black frame around the Satellite minimap when it turns with the camera (45deg view), turned with it (default on). Off: the turned map alone."},
	{"sat.panspd", "Satellite camera pan speed. 100% is the standard VRV speed."},
	{"sat.accel", "Satellite camera pan acceleration. Higher values build camera speed faster."},
	{"sat.edgepx", "Width of the edge-scroll activation strip, in screen pixels."},
	{"sat.dragsens", "Satellite camera distance moved per drag-pixel. 100% is standard sensitivity."},
	{"sat.dragpx", "Pointer travel required before a held mouse button becomes a camera drag instead of a click."},
	{"sat.zoomspd", "Satellite camera zoom response speed. 100% is standard."},
	{"sat.fog", "Keep the map's fog in Satellite view. Off (default) clears the fog past the view's draw distance and restores it when you leave."},
	{"sat.dist", "Satellite sight range, 700 to 2000 m (default 1000). With fog off it is clear; leaving restores the game's own values."},
	{"sat.smooth", "Satellite camera smoothing amount. Zero removes smoothing; larger values soften movement."},
	{"sat.view", "Game keeps the native view. Top looks straight down; 45deg (default) is a diagonal side view; Own uses your view values."},
	{"sat.pitch", "Camera angle below the horizon, in degrees. 90 looks straight down; 45 is an oblique side view. Editing selects Own."},
	{"sat.yaw", "Camera heading in degrees. Zero keeps the normal north-facing view; 45 turns the map diagonally. Editing selects Own."},
	{"third.f1.bobble", "Cockpit view bobble: Off holds the eye steady on the hull as it drives and turns; On keeps the native cockpit sway. F2 and F3 have their own switches on the 3rd page."},
	{"third.f2.bobble", "Shift+F2 View bobble: Off follows turns immediately; On keeps native rotation smoothing. Saved separately from Shift+F3."},
	{"third.f3.bobble", "Shift+F3 View bobble: Off follows turns immediately; On keeps native rotation smoothing. Saved separately from Shift+F2."},
	{"third.f2.aim", "Shift+F2: Cockpit draws the first-person reticle at the hit point. Ring draws the outlined BZ1-style mark."},
	{"third.f3.aim", "Shift+F3: Cockpit draws the first-person reticle at the hit point. Ring draws the outlined BZ1-style mark."},
	{"third.f2.laser", "Shift+F2: Laser beam On draws the game's laser sight alongside the aim reticle."},
	{"third.f3.laser", "Shift+F3: Laser beam On draws the game's laser sight alongside the aim reticle."},
	{"third.f2.single", "Shift+F2: One reticle merges the weapons into one ring at their mean aim. Off draws a ring for each weapon."},
	{"third.f3.single", "Shift+F3: One reticle merges the weapons into one ring at their mean aim. Off draws a ring for each weapon."},
	{"third.f2.distance", "Shift+F2 marker range in metres when the aim ray hits nothing. Actual surface hits keep their true position."},
	{"third.f3.distance", "Shift+F3 marker range in metres when the aim ray hits nothing. Actual surface hits keep their true position."},
	{"third.f2.hue", "Shift+F2 ring and laser hue: 0 red, 60 yellow, 120 green, 180 cyan, 240 blue, 300 purple."},
	{"third.f3.hue", "Shift+F3 ring and laser hue: 0 red, 60 yellow, 120 green, 180 cyan, 240 blue, 300 purple."},
	{"third.f2.size", "Shift+F2 ring size, percent of the default (25 to 400). The ring keeps that size on screen at any range."},
	{"third.f3.size", "Shift+F3 ring size, percent of the default (25 to 400). The ring keeps that size on screen at any range."},
	{"third.f2.yunlock", "Shift+F2: allow vertical native aim while in third person. Horizontal aiming keeps the game's normal behavior. Default Off."},
	{"third.f3.yunlock", "Shift+F3: allow vertical native aim while in third person. Horizontal aiming keeps the game's normal behavior. Default Off."},
	{"third.f2.rigid", "Shift+F2: rigid camera stays behind the drawn craft and turns with it; pitch and roll follow their shares. Default Off."},
	{"third.f3.rigid", "Shift+F3: rigid camera stays behind the drawn craft and turns with it; pitch and roll follow their shares. Default Off."},
	{"third.f2.pitch", "Shift+F2 rigid camera: share of the craft's pitch it follows. 0 keeps the horizon level for hovering; 100 follows fully."},
	{"third.f3.pitch", "Shift+F3 rigid camera: share of the craft's pitch it follows. 0 keeps the horizon level for hovering; 100 follows fully."},
	{"third.f2.roll", "Shift+F2 rigid camera: share of the craft's roll it follows. 0 keeps the horizon level; 100 rolls with the craft."},
	{"third.f3.roll", "Shift+F3 rigid camera: share of the craft's roll it follows. 0 keeps the horizon level; 100 rolls with the craft."},
	{"third.f2.smooth", "Shift+F2 rigid camera: turn smoothing in percent. 0 follows the drawn craft at once; higher values glide (max 95)."},
	{"third.f3.smooth", "Shift+F3 rigid camera: turn smoothing in percent. 0 follows the drawn craft at once; higher values glide (max 95)."},
	{"third.f2.lift", "Shift+F2 rigid camera: extra height in metres above the craft (0 to 20), so the craft hides less of the target."},
	{"third.f3.lift", "Shift+F3 rigid camera: extra height in metres above the craft (0 to 20), so the craft hides less of the target."},
	{"sat.height", "Camera offset from the ground focus, in metres. Pitch affects vertical height. Editing selects Own."},
	{"sat.fov", "Base field of view in degrees, before zoom. A lower value narrows the view; combine it with more height for a distant view."},
	{"sat.zoom", "Initial zoom for Own and the view presets. 100% uses the base FOV; larger values narrow it. The wheel can change zoom."},
	{"sat.orbitspd", "Arrow-key camera rotation speed. 100% keeps the native rate. Applies in modern profiles or with an adjustable view."},
	{"sat.smoothon", "Off (default) removes VRV movement and angle glide. On restores both saved amounts. Classic/Game keeps native motion."},
	{"sat.anglesmooth", "Camera rotation smoothing. Zero turns instantly; higher values soften rotation. Smoothing Off bypasses this amount."},
	{"sat.minheight", "Lowest camera height for an adjustable view and its wheel zoom. Cannot exceed the maximum height."},
	{"sat.maxheight", "Highest camera height for an adjustable view and its wheel zoom. Raise this to move farther from the battlefield."},
	{"sat.minzoom", "Widest allowed zoom for an adjustable view. Bounds also keep the resulting field of view within 10 to 140 degrees."},
	{"sat.maxzoom", "Closest allowed zoom for an adjustable view. Must be at least Min zoom; the field of view stays within 10 to 140 degrees."},
	{hitmarker::kKEY_ENABLED, "Flash a mark around the reticle for damage you deal. Disabled in network play."},
	{hitmarker::kKEY_SIZE, "Scale the hitmark's arms. Gap and stroke thickness have their own controls."},
	{hitmarker::kKEY_GAP, "Space between the reticle and the hitmark, in screen pixels."},
	{hitmarker::kKEY_STROKE, "Thickness of the hitmark's arms."},
	{hitmarker::kKEY_NORMAL, "Colour for an ordinary confirmed hit."},
	{hitmarker::kKEY_HEAVY, "Colour for a single attack dealing more than 40% of the victim's hull."},
	{hitmarker::kKEY_KILL, "Colour for a confirmed kill."},
	{hitmarker::kKEY_ANIMATE, "Animate hitmarks instead of showing a static flash."},
	{hitmarker::kKEY_SOUNDS, "Play the local normal, heavy and kill hit sounds when a mark appears."},
	{hitmarker::kKEY_VOLUME, "Volume of local hitmark sounds as a percentage."},
	{hitmarker::kKEY_PREVIEW, "Show an isolated normal, heavy or kill sample without damage or saving a preview state."},
	{hitmarker::kTARGET_KEYS[hitmarker::kCOMBAT], "Allow hitmarks for damage to combat vehicles."},
	{hitmarker::kTARGET_KEYS[hitmarker::kSERVICE], "Allow hitmarks for damage to service vehicles such as scavengers and constructors."},
	{hitmarker::kTARGET_KEYS[hitmarker::kPILOT], "Allow hitmarks for damage to pilots."},
	{hitmarker::kTARGET_KEYS[hitmarker::kBUILDING], "Allow hitmarks for damage to buildings."},
	{hitmarker::kTARGET_KEYS[hitmarker::kEXTRACTOR], "Allow hitmarks for damage to Scion extractors that produce scrap."},
	{hitmarker::kTARGET_KEYS[hitmarker::kOTHER], "Allow hitmarks for damage to other eligible destructible objects."},
	{"damage.icons", "Show four Half-Life-style edge indicators. Icon alpha must exceed zero; the fade mask has its own switch and opacity."},
	{"damage.size", "Scale all damage icons. Length and Thickness stretch the long and short axes independently."},
	{"damage.width", "Length of each icon along its screen edge, as a percentage of its normal length."},
	{"damage.height", "Thickness of each icon inward from its screen edge, as a percentage of normal."},
	{"damage.gap", "Space between the screen edge and the icon, in HUD pixels. The soft mask still begins at the screen edge."},
	{"damage.shiftx", "Move all four icons horizontally in HUD pixels. Positive moves right; icons remain inside the viewport."},
	{"damage.shifty", "Move all four icons vertically in HUD pixels. Positive moves down; icons remain inside the viewport."},
	{"damage.mask", "Blend a coloured fade inward from the incoming-damage side. Works with or without the icons."},
	{"damage.strength", "Maximum opacity at the damaged screen edge. Zero hides the mask without changing the icons."},
	{"damage.coverage", "How far the mask reaches inward, as a percentage of the shorter viewport side."},
	{"damage.duration", "Mask fade duration in tenths of a second. Separate from the icon duration."},
	{"damage.softness", "Mask fade curve. Larger values keep the colour closer to the edge; lower values spread it inward."},
	{"damage.aim", "Show damage arrows around the real reticle. The screen-edge icons and mask keep their own switches."},
	{"damage.aimsize", "Scale the reticle arrows. Length and Width stretch the radial and sideways axes independently."},
	{"damage.aimlength", "Arrow length along the line from the reticle to its side, as a percentage of normal."},
	{"damage.aimthick", "Arrow width across that line, as a percentage of normal. A wider arrow reads from farther away."},
	{"damage.aimradius", "Distance in HUD units from the reticle centre to each arrow. The layer follows the reticle, including its offsets."},
	{"damage.aimshiftx", "Move all four reticle arrows horizontally in HUD units. Arrows remain inside the viewport."},
	{"damage.aimshifty", "Move all four reticle arrows vertically in HUD units. Arrows remain inside the viewport."},
	{"damage.aimalpha", "Maximum arrow opacity. Zero hides only the reticle arrows; the edge icons and mask keep their own opacity."},
	{"damage.aimtime", "Reticle arrow fade duration in tenths of a second. Separate from the icon and mask durations."},
	{"vrv.view.hitflash", "Damage icon opacity. This is the same setting as Esc > Play > Screen; zero hides only the edge icons."},
	{"vrv.view.hittime", "Damage icon fade duration in tenths of a second. The mask has a separate duration."},
	{"vrv.view.hitred", "Red component shared by all three incoming-damage layers. Uses the same value as Esc > Play > Screen."},
	{"vrv.view.hitgreen", "Green component shared by all three incoming-damage layers. Uses the same value as Esc > Play > Screen."},
	{"vrv.view.hitblue", "Blue component shared by all three incoming-damage layers. Uses the same value as Esc > Play > Screen."},
	{"holes.on", "Keep weapon impacts on measured terrain, walls and visible hull surfaces. Local presentation only."},
	{"holes.life", "Lifetime in seconds. Default 600 seconds is ten minutes; marks are cleared when a mission ends or loads."},
	{"holes.fade", "Fade duration in seconds, bounded by lifetime. Default 600 fades slowly over the full ten minutes."},
	{"holes.range", "Maximum drawing distance in metres. Stored marks remain available when you return."},
	{"holes.size", "Scale the dark impact mark on its collision surface."},
	{"holes.alpha", "Maximum opacity; lifetime fade multiplies this value."},
	{"holes.limit", "Maximum stored marks. Default 262144, up to 1048576. The oldest expires first when full."},
	{"holes.draw", "Maximum visible marks drawn per frame. Increase for crowded battlefields at a GPU cost."},
	{"holes.adapt", "How much a mark takes the colour of what it lies on (terrain, wall, hull): 100 darkens that surface, 0 is the old flat grey."},
	{"holes.metal", "Craft and race buildings (ISDF, Scion, Hadean, Cerberi) get dented metal holes; rocks, props and ground keep plain ones."},
	{"holes.metalblend", "Metal holes meet the hull by: Mult (its colour, default), Alpha (grey decal), Add or Screen (light only), Overlay (2x)."},
	{"holes.scorch", "Blasts scorch the ground as wide as the round is strong; a mortar leaves its crack."},
	{"holes.scorchsize", "Scales every scorch mark and mortar crack (100 = by the round's damage)."},
	{"holes.blood", "Where a pilot dies, a persistent blood pool stacks on the ground or pad underneath (separate from hit blood)."},
	{"holes.blooddrops", "Enable directional hit-blood splatter weighted by HP lost per hit (independent of Pilot blood)."},
	{"holes.bloodstack", "On stacks hit-blood drops; Off (default) merges overlapping hit drops like CS 1.6. Pilot blood always stacks."},
	{"holes.bloodteam", "Hit-blood colour: Race (ISDF red, Scion white, Cerberi purple, Hadean brown), Custom RGB sliders, or Team colour."},
	{"holes.bloodalpha", "Hit-blood splatter peak opacity percentage, 0 to 100 percent (default 80), at Full dmg HP."},
	{"holes.bloodminalpha", "Minimum opacity scale (%) for tiny 1 HP hits (0 to 100, default 8); rises toward 100% at Full dmg HP."},
	{"holes.bloodbright", "Hit-blood decal brightness and intensity, 10 to 200 percent (default 100)."},
	{"holes.bloodsize", "Peak hit-blood splatter size scale, 25 to 400 percent (default 100), reached at Full dmg HP."},
	{"holes.bloodminsize", "Minimum size scale (%) for small hits (10 to 100, default 35); scales up to 100% at Full dmg HP."},
	{"holes.bloodref", "Single-hit HP loss needed for 100% hit-blood opacity and size (10 to 2000 HP, default 200)."},
	{"holes.bloodcd", "Per-target hit-blood generation cooldown in seconds (0 to 120, default 5); 0 paints every hit."},
	{"holes.blooddir", "Spray direction: Impact (attacker angle + surface normal), Back (-shot), Reflect (ricochet), or Thru (behind)."},
	{"holes.bloodlife", "Hit-blood splatter lifetime in seconds, 1 to 3600 (default 600)."},
	{"holes.bloodfade", "Hit-blood splatter fade duration in seconds, 0 to 3600 (default 600)."},
	{"holes.bloodrange", "Maximum draw distance for hit-blood splatters in metres, 25 to 2000 (default 600)."},
	{"holes.bloodr", "Custom hit-blood red component (0 to 255); editing automatically switches Blood colour to Custom."},
	{"holes.bloodg", "Custom hit-blood green component (0 to 255); editing automatically switches Blood colour to Custom."},
	{"holes.bloodb", "Custom hit-blood blue component (0 to 255); editing automatically switches Blood colour to Custom."},
	{"holes.pilotteam", "Pilot pool colour: Race (ISDF red, Scion white, Cerberi purple, Hadean brown), Custom RGB sliders, or Team colour."},
	{"holes.pilotalpha", "Pilot death blood opacity percentage, 0 to 100 percent (default 80), independent of hit blood."},
	{"holes.pilotbright", "Pilot death blood brightness and intensity, 10 to 200 percent (default 100)."},
	{"holes.pilotsize", "Scale pilot death blood pools, 25 to 400 percent (default 100)."},
	{"holes.pilotr", "Custom pilot blood red component (0 to 255); editing automatically switches Pilot colour to Custom."},
	{"holes.pilotg", "Custom pilot blood green component (0 to 255); editing automatically switches Pilot colour to Custom."},
	{"holes.pilotb", "Custom pilot blood blue component (0 to 255); editing automatically switches Pilot colour to Custom."},
	{"holes.pilotlife", "Pilot death blood lifetime in seconds, 1 to 3600 (default 600)."},
	{"holes.pilotfade", "Pilot death blood fade duration in seconds, 0 to 3600 (default 600)."},
	{"holes.pilotrange", "Maximum draw distance for pilot death blood in metres, 25 to 2000 (default 600)."},
	{"holes.bloodangle", "Downward spray cone angle in degrees (15 shallow to 90 steep, default 45)."},
	{"holes.bloodheight", "Maximum drop height in metres (1 to 30, default 6) above surface; higher airborne hits drop no puddle."},
	{"holes.bloodreach", "Maximum horizontal spray distance from hit in metres (1 to 40, default 10)."},
	{"holes.bloodspread", "Angle and sideways spray scatter in percent (0 straight, 100 normal, 300 wide)."},
	{"holes.bloodexit", "Outward offset along spray direction in percent (0 drops at impact, 100 normal, 200 far)."},
	{"holes.bloodon", "Surfaces painted by hit blood: Both ground and building pads, Ground only, or Pads only."},
	{"holes.bloodtarget", "Which living units bleed on hit: Mobile (craft + pilots), Pilots only, Craft only, or All units."},
	{"holes.bloodwhen", "Which weapon hits trigger blooddrops: All hits, Direct hits only, Splash/Hits, or Kills only."},
	{"decal.edit.weapon", "Pick a weapon category (its wpnCategory: Guns, Cannons, Rockets...). The lines below set its own decals; Other is the rest."},
	{"decal.edit.kind", "Pick the decal: plain holes, metal holes (craft, buildings), scorch, a mortar's crack, or pilot blood (one for all)."},
	{"decal.edit.on", "Whether this weapon category leaves this decal. Guns leave no scorch or crack by default. Master switches still apply."},
	{"decal.edit.size", "This decal's size for this weapon category. Unset follows Size % (holes) or Scorch size %. Ground decals: new marks."},
	{"decal.edit.alpha", "This decal's opacity for this weapon category, times its fade. Unset follows Opacity %."},
	{"decal.edit.life", "Seconds this decal stays for this weapon category. Unset follows Lifetime s."},
	{"decal.edit.fade", "Seconds this decal fades out at the end of its life. Unset follows Fade seconds."},
	{"decal.edit.range", "How far this decal is drawn, in metres. Unset follows Range m."},
	{"decal.edit.tint", "How much these holes take the colour of what they lie on. Holes only. Unset follows Surface tint %."},
	{"decal.edit.blend", "How these metal holes meet the hull. Base follows Metal blend. Metal holes only."},
	{"chips.on", "Add bouncing hot fragments at weapon impacts. Particle definitions update at the next mission."},
	{"chips.life", "Fragment lifetime in tenths of a second, 5 to 60. Default 40 is four seconds; longer costs frames in big fights. Next mission."},
	{"chips.size", "Scale the small point and streak particles at impacts. Default 150 percent. Next mission."},
	{"chips.density", "Fragment count as a percentage of normal. Zero removes added fragments. Next mission."},
	{"chips.limit", "Maximum live particles per added impact class before the oldest are culled. Next mission."},
	{"chunk.bounce", "A shipbit (the piece a wreck throws) leaves a bounce with this share of the speed it hit the ground with, 5 to 100 percent. Default 55. Next mission; a multiplayer game keeps the fixed bounce."},
	{"chunk.bounces", "Most bounces a shipbit makes before the stock explosion, 0 to 8. Zero ends them by speed alone, about three from 10 m. Next mission; a multiplayer game keeps the fixed bounce."},
	{"numbers.on", "Show actual hull damage and healing as independent world sprites. Off by default."},
	{"numbers.stack", "Add repeated hits on the same unit into one total. Damage and healing stay separate; each hit refreshes the lifetime. Off keeps individual numbers."},
	{"numbers.damage", "Show actual hull health lost, after armour and shields. Fully absorbed shots show no damage number."},
	{"numbers.heal", "Show actual health restored with a plus sign. Overhealing is capped at maximum health."},
	{"numbers.scope", "Mine shows your attacks and allied medics; Team includes allies; Visible includes observed combat. Hidden victims never show."},
	{"numbers.motion", "Rise, Arc, Scatter or Pop. Each number moves from its birth position independently of the victim."},
	{"numbers.palette", "Choose damage/healing colours together. Own preserves the six editable RGB values."},
	{"numbers.life", "Lifetime in tenths of a second. Default 15 is one and a half seconds."},
	{"numbers.size", "Readable sprite size as a percentage of normal. Does not scale with victim size."},
	{"numbers.range", "Maximum visible distance of floating numbers in metres."},
	{"numbers.limit", "Maximum simultaneous numbers. The oldest disappears first when full."},
	{"numbers.alpha", "Opacity of the independent number sprites."},
	{"numbers.fade", "The final percentage of lifetime used for fading out."},
	{"numbers.outline", "Dark outline improves readability over bright explosions and terrain."},
	{"numbers.rise", "Total vertical travel in centimetres over the number lifetime."},
	{"numbers.spread", "Sideways motion in centimetres for Arc, Scatter and Pop."},
	{"numbers.height", "Extra clearance above the model roof in centimetres. Numbers begin above the scaled, rotated model and then move independently."},
	{"numbers.r", "Damage number red component, 0 to 255."},
	{"numbers.g", "Damage number green component, 0 to 255."},
	{"numbers.b", "Damage number blue component, 0 to 255."},
	{"numbers.hr", "Healing number red component, 0 to 255."},
	{"numbers.hg", "Healing number green component, 0 to 255."},
	{"numbers.hb", "Healing number blue component, 0 to 255."},
	{"race.hud", "Enable per-race profiles: HUD colours and Radar pages edit the picked race, and each mission uses the active race's look."},
	{"race.edit", "Select which race profile (ISDF, Scion, Hadean, Cerberi) to edit and preview here, on HUD colours, and on Radar."},
	{"race.ret.on", "Override the crosshair reticle colour for this race; applies from the next game start, like VRV Crosshair."},
	{"race.ret.mode", "Reticle colour mode for this race: Off, Hue shift, Colorize, or Theme (follows this race's HUD theme colour)."},
	{"race.ret.hue", "This race's reticle hue angle, 0 to 359 degrees."},
	{"race.ret.sat", "This race's reticle saturation; 100 % keeps full saturation."},
	{"race.ret.light", "This race's reticle brightness; 100 % keeps normal brightness."},
	{"race.xh.pack", "Per-race crosshair pack: Base keeps your global pack; Stock or any pack overrides it for this race."},
	{"race.xh.size", "Per-race crosshair reticle scale (25% to 300%): Base keeps your global VRV Crosshair size."},
	{"race.cur.on", "Override the mouse cursor colour for this race; Theme fills the cursor with this race's HUD theme colour."},
	{"race.cur.mode", "Cursor colour mode for this race: Off (grey), Hue shift, Colorize, or Theme (this race's HUD theme colour)."},
	{"race.cur.hue", "This race's cursor hue angle, 0 to 359 degrees."},
	{"race.cur.size", "Per-race mouse cursor size (25% to 300%): Base keeps your global cursor size."},
	{"race.radar.on", "Enable per-race radar rim, line colours and grid settings; edit them on the Radar page while Race HUD is On."},
	{"race.ex.bzui", "Per-race UI layout extra: Base follows VRV Extras; Stock, BZ1 or Mirrored overrides it for this race."},
	{"race.0.on", "Use ISDF's full visual profile when playing ISDF; Off keeps your global profile for ISDF."},
	{"race.1.on", "Use Scion's full visual profile when playing Scion; Off keeps your global profile for Scion."},
	{"race.2.on", "Use Hadean's full visual profile when playing Hadean; Off keeps your global profile for Hadean."},
	{"race.3.on", "Use Cerberi's full visual profile when playing Cerberi; Off keeps your global profile for Cerberi."},
	{"race.ex.icons", "Per-race F1-F10 group icon set: Base follows VRV Extras; Std, Grey, Old or OldG overrides it for this race."},
	{"race.ex.gauge", "Per-race Horizontal Gauge override: Base follows VRV Extras; Off or On overrides it for this race."},
	{"race.ex.cursor", "Per-race Basic Cursor override: Base follows VRV Extras; Off uses VRV arrow, On uses Basic Cursor."},
	{"race.ex.blackout", "Per-race Blackout Background override: Base follows VRV Extras; Off or On overrides it for this race."},
	{"race.font.on", "Use this race's saved Font Tool snapshot (copied via Copy current into race); Off keeps your global fonts."},
	{"rroute.show", "When routes draw on Map Radar and Cockpit Radar: Off, Paths (inherit Paths filters), Picked (selected units), or Always."},
	{"rroute.map", "Draw unit route lines and destination markers on the 2D Map Radar (rotates with the Satellite minimap)."},
	{"rroute.cockpit", "Draw unit route lines and destination markers on the 3D Cockpit Radar terrain disc."},
	{"rroute.style", "Line pattern on Map Radar and Cockpit Radar: Solid, Dash, Dot or Dash-dot."},
	{"rroute.color", "Route line colour on both radars. Def colours by order type (white Move, red Attack, cyan Build, gold Pool)."},
	{"rroute.alpha", "Opacity of route lines on Map Radar and Cockpit Radar, 10 to 100 percent."},
	{"rroute.width", "Line thickness on the 2D Map Radar in pixels, 1 to 5 (default 2)."},
	{"rroute.dash", "Dash length on the 2D Map Radar in pixels, 2 to 24 (default 6)."},
	{"rroute.gap", "Gap between dashes on the 2D Map Radar in pixels, 1 to 20 (default 5)."},
	{"rroute.cdash", "Cockpit Radar dash length scale in percent, 25 to 300 (default 100)."},
	{"rroute.cgap", "Cockpit Radar gap length scale in percent, 25 to 300 (default 100)."},
	{"rroute.clift", "Height of Cockpit Radar route lines above the terrain grid in metres, 0 to 20 (default 3)."},
	{"rroute.fog", "Fog of war on the 2D Map Radar: ground your team and allies have never seen is darkened by Fog unseen %, ground seen before but out of sight now by Fog seen %. Only your screen changes. Applies live."},
	{"rroute.fogcheat", "When the cheat game.cheat bzradar is active, turn the map radar Fog of war off so the whole map is visible; Off keeps the Fog of war setting as chosen. Applies live."},
	{"rroute.fogunseen", "How dark the Map Radar is where your team and allies have never looked, 0 (clear) to 100 percent (black); default 75."},
	{"rroute.fogseen", "How dark the Map Radar is where your team has looked before but sees nothing now, 0 (clear) to 100 percent; default 35."},
	{"rroute.fogsight", "Your team's and allies' units clear the Map Radar fog as far as their radar reaches; units and buildings without one clear this far, 50 to 2000 m; default 250."},
	{"rroute.mark", "Draw destination markers at the end of each visible route on Map Radar and Cockpit Radar."},
	{"rroute.mshape", "Radar destination marker shape: Pls (+), X, Dia (diamond), Sqr (box), Rng (octagon), Tri (triangle), Dot or Str (8-ray star)."},
	{"rroute.mcolor", "Colour of radar destination markers. Def follows order type (green Move, red Attack, cyan Build, gold Pool)."},
	{"rroute.malpha", "Opacity of radar destination markers, 10 to 100 percent."},
	{"rroute.msize", "Half-arm size of destination markers on the 2D Map Radar in pixels, 2 to 14 (default 5)."},
	{"rroute.mwidth", "Stroke thickness of destination markers on the 2D Map Radar in pixels, 1 to 4 (default 2)."},
	{"rroute.cmsize", "Scale of destination markers on the 3D Cockpit Radar in percent, 25 to 300 (default 100)."},
	{"rroute.move", "Show normal Move / Go To unit routes on Map Radar and Cockpit Radar."},
	{"rroute.attack", "Show Attack-move and Attack target routes on Map Radar and Cockpit Radar."},
	{"rroute.build", "Show constructor build-site routes on Map Radar and Cockpit Radar."},
	{"rroute.pool", "Show scavenger scrap-pool routes on Map Radar and Cockpit Radar."},
	{"rroute.calpha", "Separate opacity multiplier for 3D Cockpit Radar route lines, 10 to 100 percent (default 100)."},
	{"rroute.cmcolor", "Independent destination marker colour on Cockpit Radar; Sam inherits Marker colour."},
	{"rroute.idlea", "Opacity of routes and destination markers for unselected units on both radars, 0 to 100 percent (0 hides unselected)."},
	{"rroute.goto3d", "Show the 3D holographic Go To marker (glow ring, crosshair, arrow, icon and F-group label) at ground destinations."},
	{"rroute.goto3dsize", "Overall scale of the 3D holographic Go To marker in percent, 25 to 300 (default 100)."},
	{"goto3d.scope", "Which destinations get the 3D mark: Move (final Go To point and a scavenger's scrap pool, labelled with its F group), Waypt (all queued Go To waypoints and pool trips), or All (Move, Attack, Build, Pool)."},
	{"goto3d.alpha", "Master opacity of every layer of the 3D holographic Go To marker, 10 to 100 percent (default 100)."},
	{"goto3d.idlea", "Opacity of 3D marks for unselected units, 0 to 100 percent (default 85); 0 hides marks on unselected units."},
	{"goto3d.color", "Main colour of the marker layers set to Sam. Def colours by order type (green Move, red Attack, cyan Build, gold Pool)."},
	{"goto3d.dscale", "Camera-distance auto-scaling, 0 to 200 percent (default 100); 0 keeps a fixed world size regardless of zoom."},
	{"goto3d.anim", "Live animation: Off, Pulse (glow pulse + bob), Spin (rotating ring), Both, or Wave (expanding sonar ripple)."},
	{"goto3d.animspd", "Speed multiplier for ring rotation, pulse/bob and sonar wave animation, 25 to 300 percent (default 100)."},
	{"goto3d.ring", "Outer ground shape: Off, Sg8 (8 arcs), Sg4 (4 arcs), Sld (circle), Dbl (double ring), Hex, Sqr (box) or Tri."},
	{"goto3d.ringr", "Outer ground shape and glow disc radius scale, 40 to 250 percent (default 100)."},
	{"goto3d.ringw", "Outer ground shape band thickness scale, 40 to 250 percent (default 100)."},
	{"goto3d.ringcol", "Independent colour for the outer ground ring/shape; Sam inherits Main colour."},
	{"goto3d.glow", "Draw the soft radial glow disc on the terrain underneath the ground ring."},
	{"goto3d.glowa", "Peak opacity of the radial terrain glow disc, 0 to 100 percent (default 42)."},
	{"goto3d.glowcol", "Independent colour for the soft radial terrain glow disc; Sam inherits Main colour."},
	{"goto3d.lift", "Vertical lift of ground ring, glow and crosshair above terrain, 25 to 300 percent (default 100)."},
	{"goto3d.beam", "Vertical holographic light beam style: Off, Thin, Med, Wide pillar, or Cone (flared projector beam)."},
	{"goto3d.beamcol", "Independent colour for the vertical holographic light beam; Sam inherits Main colour."},
	{"goto3d.beamh", "Height scale of the vertical holographic light beam, 40 to 300 percent (default 100)."},
	{"goto3d.beama", "Base opacity of the vertical holographic light beam, 10 to 100 percent (default 42)."},
	{"goto3d.cross", "Center ground reticle shape: Off, Pls (+), X, Dia (diamond), Dot, Rng (inner circle) or Str (8-ray star)."},
	{"goto3d.crosscol", "Colour of the center ground reticle. Sam follows Main colour; default Cyn keeps the classic blue-cyan reticle."},
	{"goto3d.crosssz", "Scale of the center ground reticle arms and thickness, 40 to 250 percent (default 100)."},
	{"goto3d.arrow", "Vertical pointer shape above center: Off, Arr (arrow), Chv (double chevron), Pin, Spk (spike), Orb or Hlo (halo ring)."},
	{"goto3d.arrowcol", "Independent colour for the vertical pointer arrow/chevron/pin/orb; Sam inherits Main colour."},
	{"goto3d.arrowsz", "Scale of the vertical pointer shape above the ground, 40 to 250 percent (default 100)."},
	{"goto3d.arrowy", "Height of the vertical pointer above the ground, 40 to 250 percent (default 100)."},
	{"goto3d.icon", "Hovering unit hologram above pointer: Off, Sprt (unit icon sprite), Diam, Hex or Star geometric crest."},
	{"goto3d.iconsz", "Scale of the hovering unit hologram icon or geometric crest, 40 to 250 percent (default 100)."},
	{"goto3d.icony", "Hover altitude of the unit hologram above the ground, 40 to 250 percent (default 100)."},
	{"goto3d.icona", "Opacity of the hovering unit hologram icon or crest, 10 to 100 percent (default 78)."},
	{"goto3d.icontint", "Unit sprite tint: Holo (luminous hologram), True (natural icon colour), Mtch (Main colour), or Neon (bright core)."},
	{"goto3d.label", "Show the F1..F10 control-group label hovering above the unit hologram."},
	{"goto3d.labelcol", "Independent colour for the F1..F10 control-group label glyphs; Sam inherits Main colour."},
	{"goto3d.labelsz", "Size of the F1..F10 group label glyphs, 40 to 250 percent (default 100)."},
	{"goto3d.labely", "Altitude multiplier for the F1..F10 group label above the marker, 40 to 250 percent (default 100)."},
	{"goto3d.labelbg", "Opacity of the dark legibility backing badge behind F1..F10, 0 to 100 percent (default 36; 0 hides the badge)."},
};
static inline const char *HelpOf(const Line &line) {
	for(const auto &h:kSETTING_HELP) if(!strcmp(line.key,h.key)) return h.text;
	return "";
}
// Native strings are capped at 127 bytes. Two reserved lines avoid both that
// crash boundary and one-line clipping; wrapping never discards a word.
static inline std::vector<std::string> HelpLines(const std::string &text, size_t width=110) {
	std::vector<std::string> out; size_t at=0;
	while(at<text.size()) {
		size_t end=at+width;
		if(end>text.size())end=text.size();
		while(end>at && uitext::Width(text.substr(at,end-at))>hudtune::kPANEL_W) --end;
		if(end<text.size()) { const size_t space=text.rfind(' ',end); if(space!=std::string::npos && space>at) end=space; }
		else end=text.size();
		out.push_back(text.substr(at,end-at)); at=end;
		while(at<text.size() && text[at]==' ') ++at;
	}
	return out;
}
static inline std::string HelpCfg(const std::string &prefix) {
	std::string out;
	for(int n=0;n<2;++n) out+=StaticCfg("Help"+std::to_string(n),0,hudtune::kHELP_Y+n*kLINE,hudtune::kPANEL_W,12,"%s",(prefix+".help"+std::to_string(n)).c_str(),"LEFT");
	return out+StaticCfg("Defaults",0,hudtune::kDEFAULT_Y,hudtune::kPANEL_W,12,"%s",(prefix+".defaults").c_str(),"LEFT");
}
static inline std::string HelpVars(const std::string &prefix) {
	return "CreateString(\""+prefix+".help0\",\"\");CreateString(\""+prefix+".help1\",\"\");CreateString(\""+prefix+".defaults\",\"\");\r\n";
}
static inline std::string PanelWindow(const char *name,const char *title) {
	return std::string("CreateControl(\"")+name+"\",\"WINDOW\"){Geometry(\"HCENTRE\",\"VCENTRE\");Position(0,0);Size("+std::to_string(hudtune::kPANEL_W)+","+std::to_string(hudtune::kPANEL_H)+");BorderSize(10);BevelSize(5);Style(\"OUTLINE\");Title(\""+title+"\");TitleFont(\"MEDIUM\");\n";
}
static inline std::vector<Box> HotkeyGuideButtons() {
    std::vector<Box> out;
    for(int m=0;m<hotkeys::Count;++m) out.push_back({m*116,26,112,kBUTTON_H,52010+m});
    return out;
}
static inline int HotkeyGuideHit(float x,float y) {
    for(const auto &b:HotkeyGuideButtons()) if(x>=b.x&&x<b.x+b.w&&y>=b.y&&y<b.y+b.h)return b.code;
    return 0;
}
static inline std::string HotkeyGuideCfg() {
    std::string out="CreateControl(\"Hotkeys\",\"WINDOW\"){Position(0,0);Size(820,296);Style(\"TRANSPARENT\",\"INERT\");\n";
    out+=StaticCfg("Title",0,6,820,14,"Hotkeys by mode - Left/Right chooses mode; Enter/Backspace returns.",nullptr,"LEFT");
    for(int m=0;m<hotkeys::Count;++m){
        out+=ButtonCfg("Mode"+std::to_string(m),m*116,26,112,hotkeys::Modes[m].name,PressCmd(52010+m));
        out+="CreateControl(\"ModePage"+std::to_string(m)+"\",\"WINDOW\"){Position(0,50);Size(820,240);Style(\"TRANSPARENT\",\"INERT\");\n";
        for(int r=0;r<14;++r)if(hotkeys::Modes[m].lines[r])out+=StaticCfg("Row"+std::to_string(r),0,r*16,820,14,hotkeys::Modes[m].lines[r],nullptr,"LEFT");
        out+="}\n";
    }
    return out+"}\n";
}
// Shared subpanel geometry is also its input map, including the empty gaps.
// T-649, T-609: a row of the Announcer and Killfeed editors has ten buttons,
// -100 -50 -10 -5 - + +5 +10 +50 +100. The single - and + use the row's own step
// (1 on a count, a choice, a switch, 0.25 s); the eight others add their amount in
// the number's own units (clamped) and are shown only on rows that hold a number.
// The two outer ones are wider: "+100" does not fit a button of 26. The row ends
// at the panel's right edge, 820.
static const int kEDITOR_TOP=28,kEDITOR_PITCH=18;
static const int kEDITOR_STEP_X=534,kEDITOR_STEP_PITCH=28,kEDITOR_STEP_W=26,kEDITOR_STEP_WIDE=30,kEDITOR_STEPS=8;
static const int kEDITOR_INNER_X=kEDITOR_STEP_X+kEDITOR_STEP_WIDE+2;
static const int kEDITOR_MINUS=kEDITOR_INNER_X+3*kEDITOR_STEP_PITCH,kEDITOR_PLUS=kEDITOR_INNER_X+4*kEDITOR_STEP_PITCH;
static const int kEDITOR_STEP[kEDITOR_STEPS]={-100,-50,-10,-5,5,10,50,100};
static const char *const kEDITOR_STEP_TEXT[kEDITOR_STEPS]={"-100","-50","-10","-5","+5","+10","+50","+100"};
static inline int EditorStepX(int k){return k==0?kEDITOR_STEP_X:kEDITOR_INNER_X+(k<4?k-1:k+1)*kEDITOR_STEP_PITCH;}
static inline int EditorStepW(int k){return k==0||k==kEDITOR_STEPS-1?kEDITOR_STEP_WIDE:kEDITOR_STEP_W;}
// What the row's name and value may take, left of the buttons.
static const int kEDITOR_TEXT_RIGHT=kEDITOR_STEP_X-5;
static inline int EditorStepCode(int row,int k){return 200+row*kEDITOR_STEPS+k;}
// A big step button's row and amount; false for every other code.
static inline bool EditorStep(int code,int rows,int &row,int &delta) {
	if(code<200 || code>=200+rows*kEDITOR_STEPS) return false;
	row=(code-200)/kEDITOR_STEPS;delta=kEDITOR_STEP[(code-200)%kEDITOR_STEPS];return true;
}
static inline int EditorRowAt(float y,int count) {
	if(y<kEDITOR_TOP) return -1;
	const int row=static_cast<int>((y-kEDITOR_TOP)/kEDITOR_PITCH);
	return row<count && y<kEDITOR_TOP+row*kEDITOR_PITCH+kBUTTON_H?row:-1;
}
static inline std::vector<Box> EditorButtons(int rows,int sections,int minus=kEDITOR_MINUS,int plus=kEDITOR_PLUS,int width=28,bool steps=false) {
	std::vector<Box> out;
	for(int i=0;i<rows;++i) {
		out.push_back({minus,kEDITOR_TOP+i*kEDITOR_PITCH,width,kBUTTON_H,100+i*2});
		out.push_back({plus,kEDITOR_TOP+i*kEDITOR_PITCH,width,kBUTTON_H,101+i*2});
		if(steps) for(int k=0;k<kEDITOR_STEPS;++k) out.push_back({EditorStepX(k),kEDITOR_TOP+i*kEDITOR_PITCH,EditorStepW(k),kBUTTON_H,EditorStepCode(i,k)});
	}
	out.push_back({0,hudtune::kSLOT_Y,190,kBUTTON_H,2});
	out.push_back({194,hudtune::kSLOT_Y,230,kBUTTON_H,3});
	for(int i=0;i<sections;++i) out.push_back({i*94,hudtune::kTAB_Y,92,kBUTTON_H,10+i});
	out.push_back({hudtune::kCLOSE_X,hudtune::kCLOSE_Y,hudtune::kCLOSE_W,kBUTTON_H,1});
	return out;
}
static inline int EditorHit(const std::vector<Box> &buttons,float x,float y) {
	for(const auto &b:buttons) if(x>=b.x && x<b.x+b.w && y>=b.y && y<b.y+b.h) return b.code;
	return 0;
}
// The Announcer and Killfeed editors' buttons: every row's ten.
static inline std::vector<Box> EditorStepButtons(int rows,int sections) {
	return EditorButtons(rows,sections,kEDITOR_MINUS,kEDITOR_PLUS,kEDITOR_STEP_W,true);
}
// One row's ten buttons (Minus<n>, Plus<n>, Step<code>), pressing pressVar.
static inline std::string EditorRowCfg(int row,const char *pressVar) {
	const int y=kEDITOR_TOP+row*kEDITOR_PITCH;const auto n=std::to_string(row);
	const auto press=[&](int code){return "Cmd(\""+std::string(pressVar)+" "+std::to_string(code)+"\");";};
	std::string out=ButtonCfg("Minus"+n,kEDITOR_MINUS,y,kEDITOR_STEP_W,"-",press(100+row*2))+ButtonCfg("Plus"+n,kEDITOR_PLUS,y,kEDITOR_STEP_W,"+",press(101+row*2));
	for(int k=0;k<kEDITOR_STEPS;++k){const int code=EditorStepCode(row,k);out+=ButtonCfg("Step"+std::to_string(code),EditorStepX(k),y,EditorStepW(k),kEDITOR_STEP_TEXT[k],press(code));}
	return out;
}
// The value a big step leaves: the number plus the amount, inside its range.
static inline double EditorStepValue(double value,int delta,double low,double high) {
	const double next=value+delta;return next<low?low:next>high?high:next;
}

// Live DDS preview textures for the Races page (Page 12, T-998): radar lines,
// radar rim/sprite, crosshair reticle, cursor, and rendered bitmap font sample.
struct RacePreviewFiles
{
	std::string radarLines, radarSprite, reticle, cursor, font;
};
static const char *const kRACE_PREVIEW_VARS[5] = {
	"vrv.prefs.race.summary", "vrv.prefs.race.radar", "vrv.prefs.race.extras0",
	"vrv.prefs.race.extras1", "vrv.prefs.race.font"
};

// The window: a child window a page (Page1..3, the DLL shows one), the
// status line and the bottom line (the page's Reset, the tabs, Close).
static inline std::string PanelCfg(const std::string &radarLines = {}, const std::string &radarSprite = {}, const char *fontButton = "TINY", const RacePreviewFiles &racePreview = {})
{
	std::string out = "// VRV: the settings pages of Ctrl+. (T-494), made by the mission DLL from src\\shared\\GamePrefs.h.\r\nConfigureVarSys()\r\n{\r\n";
	out += std::string("\tCreateInteger(\"") + kPRESS_VAR + "\", 0);\r\n\tCreateInteger(\"" + kCELL_VAR + "\", 0);\r\n\tCreateInteger(\"" + hudtune::kPAGE_VAR + "\", 0);\r\n";
	out += std::string("\tCreateString(\"") + kSTATUS_VAR + "\", \"\");\r\n";
	for(const char *rv : kRACE_PREVIEW_VARS) out += std::string("\tCreateString(\"") + rv + "\", \"\");\r\n";
	out += HelpVars("vrv.prefs");
	for(int i = 0; i < kLINE_COUNT; ++i) {
		out += std::string("\tCreateString(\"") + kVALUE_VAR + std::to_string(i) + "\", \"\");\r\n";
		if(HasLiveSlider(kLINES[i])) {
			const std::string var=kSLIDER_VAR+std::to_string(i);
			out+="\tCreateFloat(\""+var+"\", "+std::to_string(kLINES[i].game)+");\r\n";
			out+="\tSetFloatRange(\""+var+"\", "+std::to_string(kLINES[i].low)+", "+std::to_string(kLINES[i].high)+");\r\n";
		}
	}
	out += "}\r\n" + PressCmd(0) + "\r\n";
	// The previews' own white group (PictureGroup.h), before a control uses it.
	out += ui::PictureGroupCfg();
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
		const char *const left[]={"","Palette / HUD parts","Teams and scene","Game behaviour","Camera and actions","Hitmarker appearance","View and distance","Half-Life edge icons","Radar lines - live","Shift+F2 - Forward view","Bulletholes - live; Weapon + Decal: their own","Floating hull numbers - live, default Off","The picked race","Colour, opacity & HP scaling - live","Pilot blood appearance - live sliders","Hit-blood spray cone - live sliders","Tactical Radar systems & 3D brackets","Formation and terrain","Paths - live","Radar routes & lines - live","3D Go To mark, ring & anim - live"};
		const char *const right[]={"","","Sound and colour","Sound mix","Camera response","Sound and eligible targets","Smoothing and limits","Around-crosshair arrows","Full sprite / background - restart game","Shift+F3 - Chase view","Impact chips - next mission; metal holes - live","Motion and independent colours","A palette for each race","Cooldown, ref HP, dir & rules - live","Pilot blood lifetime & range - live","Spray scatter & offset - live sliders","3D bracket tuning, TAD & HUD placement","Order markers","Units and orders shown","Destination markers & filters - live","Crosshair, arrow, icon & label - live"};
		static_assert(sizeof(left)/sizeof(left[0]) == kPAGES && sizeof(right)/sizeof(right[0]) == kPAGES,
			"every settings page has section titles");
		out += StaticCfg("GroupLeft",0,8,400,12,left[page],nullptr,"LEFT");
		if(*right[page]) out += StaticCfg("GroupRight",kCOLUMN_X,8,400,12,right[page],nullptr,"LEFT");
		for(int i = 0; i < kLINE_COUNT; ++i)
		{
			const Line &l = kLINES[i];
			if(l.page != page) continue;
			const std::string tag = "L" + std::to_string(i);
			const std::string var = kVALUE_VAR + std::to_string(i);
			out += StaticCfg(tag + "Label", LineX(l), LineY(l), ValueX(l) - LineX(l), kLINE - 2, l.label, nullptr, "LEFT");
			out += StaticCfg(tag + "Value", ValueX(l), LineY(l), ValueWidth(l), kLINE - 2, "%s", var.c_str(), "RIGHT");
			const Set &s = kSETS[l.set];
			for(int b = 0; b < s.count; ++b)
				out += ButtonCfg(tag + "B" + std::to_string(b), LineX(l) + kBUTTON_X + Pitch(l) * b, LineY(l), ButtonW(l), s.labels[b], PressCmd(Code(i, b)), Code(i, b), kCELL_VAR);
			if(HasLineReset(l))
				out += ButtonCfg(tag + "Reset", LineResetX(l), LineY(l), kLINE_RESET_W, "Reset", PressCmd(LineResetCode(i)));
			if(HasLiveSlider(l)) {
				const Box b=SliderBox(l);
				out+="CreateControl(\""+tag+"Slider\",\"SLIDER\"){ColorGroup(\"LISTBOX\");Position("+
					std::to_string(b.x+3)+","+std::to_string(b.y+3)+");Size("+std::to_string(b.w-6)+",6);"+
					"BorderSize(3);BevelSize(3);Style(\"ROLLOVER\");Cursor(\"Highlight\");UseVar(\""+
					kSLIDER_VAR+std::to_string(i)+"\");}\r\n";
			}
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
		if(page == 7) out += StaticCfg("MaskGroup",0,LineY(kLINES[0])+9*kLINE,390,12,"Directional fade mask",nullptr,"LEFT");
		if(page == 7) out += StaticCfg("ColourGroup",kCOLUMN_X,LineY(kLINES[0])+9*kLINE,390,12,"Shared colour / switches",nullptr,"LEFT");
		if(page == 6) out += ButtonCfg("VideoEditor", 0, 264, 300, "Video editing update >>", PressCmd(52006));
		if(page == 5) out += ButtonCfg("Announcer", 280, 280, 240, "Announcer >>", PressCmd(52000));
		if(page == 5) out += ButtonCfg("Killfeed", 560, 280, 240, "Killfeed >>", PressCmd(52002));
		if(page == 5) out += ButtonCfg("HitEditor", 0, 280, 240, "Hitmarker studio >>", PressCmd(52001));
		if(page == 1) out += ButtonCfg("RadarColours", 0, 226, 240, "Radar colours >>", PressCmd(52004));
		if(page == 12)
		{
			out += ButtonCfg("RaceCopy", 0, 252, 198, "Copy current into race", PressCmd(52007));
			out += ButtonCfg("RaceGoHud", 202, 252, 100, "HUD colours >>", PressCmd(52008));
			out += ButtonCfg("RaceGoRadar", 306, 252, 98, "Radar >>", PressCmd(52009));
			out += StaticCfg("RaceHint", 0, 270, 404, 12, "%s", kRACE_PREVIEW_VARS[3], "LEFT");
			out += StaticCfg("RaceHint2", 0, 284, 404, 12, "HUD & Radar pages edit the picked race while Race HUD is On.", nullptr, "LEFT");
			out += StaticCfg("RacePrevHead", 414, 156, 406, 12, "%s", kRACE_PREVIEW_VARS[0], "LEFT");
			for(int p = 0; p < kPARTS; ++p)
			{
				const std::string group = "ColorGroup(\"VRVRACE" + std::to_string(p) + "\");";
				out += StaticCfg("RaceSwatch" + std::to_string(p), 414, 170 + 16 * p, 130, 14, kSWATCHES[p].text, nullptr, "CENTER", group.c_str());
			}
			out += StaticCfg("RaceRadarTitle", 550, 170, 142, 12, "Radar lines / rim", nullptr, "LEFT");
			if(!racePreview.radarLines.empty()) out += StaticCfg("RaceRadarLines", 550, 184, 68, 64, "", nullptr, "CENTER", ("ColorGroup(\"" + std::string(ui::kPICTURE_GROUP) + "\"); Image(\"" + racePreview.radarLines + "\",0,0,96,80);").c_str());
			if(!racePreview.radarSprite.empty()) out += StaticCfg("RaceRadarSprite", 622, 184, 68, 64, "", nullptr, "CENTER", ("ColorGroup(\"" + std::string(ui::kPICTURE_GROUP) + "\"); Image(\"" + racePreview.radarSprite + "\",0,0,512,512);").c_str());
			out += StaticCfg("RaceRetTitle", 698, 170, 122, 12, "Crosshair / Cur", nullptr, "LEFT");
			if(!racePreview.reticle.empty()) out += StaticCfg("RaceReticleImg", 698, 184, 58, 58, "", nullptr, "CENTER", ("ColorGroup(\"" + std::string(ui::kPICTURE_GROUP) + "\"); Image(\"" + racePreview.reticle + "\",0,0,64,64);").c_str());
			if(!racePreview.cursor.empty()) out += StaticCfg("RaceCursorImg", 760, 184, 58, 58, "", nullptr, "CENTER", ("ColorGroup(\"" + std::string(ui::kPICTURE_GROUP) + "\"); Image(\"" + racePreview.cursor + "\",0,0,64,64);").c_str());
			out += StaticCfg("RaceRadarInfo", 414, 252, 200, 12, "%s", kRACE_PREVIEW_VARS[1], "LEFT");
			out += StaticCfg("RaceExtrasInfo", 414, 266, 200, 12, "%s", kRACE_PREVIEW_VARS[2], "LEFT");
			out += StaticCfg("RaceFontInfo", 414, 280, 200, 12, "%s", kRACE_PREVIEW_VARS[4], "LEFT");
			if(!racePreview.font.empty()) out += StaticCfg("RaceFontImg", 618, 252, 202, 40, "", nullptr, "CENTER", ("ColorGroup(\"" + std::string(ui::kPICTURE_GROUP) + "\"); Image(\"" + racePreview.font + "\",0,0,202,40);").c_str());
		}
		// The Font Tool (FontToolHost.h), in its own readable font when there is one.
		if(page == 1) out += ButtonCfg("FontTool", 280, 226, 240, "Fonts >>", PressCmd(52005), 0, nullptr, fontButton);
		if(page==1) {
			out+=StaticCfg("PaletteSlots",0,kPALETTE_Y,140,12,"Palette slots:",nullptr,"LEFT");
			for(int i=0;i<kPALETTE_SLOTS;++i) {
				const auto n=std::to_string(i+1);
				out+=ButtonCfg("PaletteSave"+n,150+i*132,kPALETTE_Y,60,("Save "+n).c_str(),PressCmd(kPALETTE_SAVE+i));
				out+=ButtonCfg("PaletteLoad"+n,212+i*132,kPALETTE_Y,60,("Load "+n).c_str(),PressCmd(kPALETTE_LOAD+i));
			}
		}
		// Rows 5 and 6 of the right column are the Map stick and Stick = radar (live,
		// T-837, T-847); this note sits under them, left of the texture
		// preview's title.
		if(page == 8) out += StaticCfg("RadarWhen",kCOLUMN_X,264,250,12,"Map stick live; sprite: restart.",nullptr,"LEFT");
		if(page == 8) {
			// Beside the Airborne line row, which ends at x 236.
			out += StaticCfg("RadarLineTitle",124,248,128,12,"Line/grid preview",nullptr,"RIGHT");
			// Right of the Map stick's slider (to kCOLUMN_X+304) and under its
			// Reset (row 5, to y 211): the preview once covered the slider (T-857).
			out += StaticCfg("RadarSpriteTitle",kCOLUMN_X+174,248,128,12,"Texture preview",nullptr,"RIGHT");
			if(!radarLines.empty()) out += StaticCfg("RadarLinePreview",260,216,80,80,"",nullptr,"CENTER",("ColorGroup(\""+std::string(ui::kPICTURE_GROUP)+"\"); Image(\""+radarLines+"\",0,0,96,80);").c_str());
			if(!radarSprite.empty()) out += StaticCfg("RadarSpritePreview",kCOLUMN_X+310,216,80,80,"",nullptr,"CENTER",("ColorGroup(\""+std::string(ui::kPICTURE_GROUP)+"\"); Image(\""+radarSprite+"\",0,0,512,512);").c_str());
		}
		out += "\t}\r\n";
	}
    out += HotkeyGuideCfg();
    out += HelpCfg("vrv.prefs");
	out += StaticCfg("Status", 0, hudtune::kSTATUS_Y, hudtune::kPANEL_W, kLINE - 2, "%s", kSTATUS_VAR, "LEFT");
    out += StaticCfg("Keys",0,hudtune::kNOTE_Y,640,12,"Arrows select; Enter edits; Backspace resets row; PgUp/PgDn changes page.",nullptr,"LEFT");
    out += ButtonCfg("HotkeyGuide",650,hudtune::kNOTE_Y,170,"Hotkeys by mode >>",PressCmd(52003));
	out += ButtonCfg("PageReset", kPAGE_RESET_X, hudtune::kSLOT_Y, kPAGE_RESET_W, "Reset this page", PressCmd(kRESET_BASE));
	out += ButtonCfg("AllReset", kALL_RESET_X, hudtune::kSLOT_Y, kALL_RESET_W, "Reset these settings pages", PressCmd(kALL_RESET_CODE));
	out += StaticCfg("ResetScope",380,hudtune::kSLOT_Y,440,12,"All: settings pages only. Layout and studios reset separately.",nullptr,"LEFT");
	for(int p = 0; p < kPAGES; ++p)
		out += ButtonCfg("T" + std::to_string(p), hudtune::TabX(p), hudtune::TabY(p), hudtune::kTAB_W, hudtune::kPAGE_LABELS[p], PressCmd(kTAB_BASE + p), p, hudtune::kPAGE_VAR);
	out += ButtonCfg("Close", hudtune::kCLOSE_X, hudtune::kCLOSE_Y, hudtune::kCLOSE_W, "Close", std::string("Deactivate(\"") + kWINDOW + "\");");
	return vrv::uistyle::Project(out + "}\r\n" + video::UiCfg());
}

// ---- The main menu's copy (T-507) ---------------------------------------------
//
// The main menu's Options run no mission DLL, so the pages there are a file
// of their own (MenuCfg, the profile's addon\VRV Menu\vrv_shell_prefs.cfg,
// which the projected options screen runs, RuntimeData.h
// ProjectShellOptions): the same lines on the same pages, each line's value
// a variable of the menu's (a choice or a switch radio buttons, a number a
// slider, a share in hundredths), set as the DLL last wrote the file, with a
// twin (.was) that keeps that value. The next mission takes the lines whose
// variable is no longer its twin into VRV-prefs.txt: team colours and the
// view at once, the HUD's colours from the mission after it, the start-up
// settings from the next start. vrv_heal_vars.cfg makes kMENU_MADE and
// kMENU_SHOWN, so a mission reads them without the file; the file sets
// kMENU_MADE to its table's mark once its variables are made (reading one
// that is not ends the game), opening the options screen kMENU_SHOWN.
static const char *const kMENU_FILE = "vrv_shell_prefs.cfg";
static const char *const kMENU_MADE = "vrv.prefs.menu.made";
static const char *const kMENU_SHOWN = "vrv.prefs.menu.shown";
static const char *const kMENU_PAGE = "vrv.prefs.menu.page";
static const char *const kMENU_WINDOWS[kPAGES] = { "", "VrvShellPrefs1", "VrvShellPrefs2", "VrvShellPrefs3", "VrvShellPrefs4", "VrvShellPrefs5", "VrvShellPrefs6", "VrvShellPrefs7", "VrvShellPrefs8", "VrvShellPrefs9", "VrvShellPrefs10", "VrvShellPrefs11", "VrvShellPrefs12", "VrvShellPrefs13", "VrvShellPrefs14", "VrvShellPrefs15", "VrvShellPrefs16", "VrvShellPrefs17", "VrvShellPrefs18", "VrvShellPrefs19", "VrvShellPrefs20" };
static inline std::string MenuVar(int line) { return std::string("vrv.prefs.menu.") + kLINES[line].key; }
static const char *const kMENU_VIEW_PICK = "vrv.prefs.menu.viewpick";
// Values are leaves in native VarSys, so their saved twins need a separate
// scope, never a child of the value itself (owner startup crash, T-512).
static inline std::string MenuWas(int line) { return std::string("vrv.prefs.menu.was.") + kLINES[line].key; }
static inline int MenuScale(const Line &l) { return l.set == SET_MULT ? 100 : 1; }
static inline int MenuInt(const Line &l, float value) { return static_cast<int>(std::floor(value * MenuScale(l) + 0.5f)); }
static inline float MenuValue(const Line &l, int value) { return static_cast<float>(value) / static_cast<float>(MenuScale(l)); }
// The table's mark: a file of another table (another VRV) names other
// variables, so the mission takes nothing from it.
static inline int MenuMark()
{
	// Include the variable-name schema; an older file cannot authorize reads
	// of variables it never created.
	unsigned hash = (2166136261u ^ 3u) * 16777619u;
	for(const Line &l : kLINES)
		for(const char *c = l.key; ; ++c)
		{
			hash = (hash ^ static_cast<unsigned char>(*c)) * 16777619u;
			if(!*c) break;
		}
	return static_cast<int>(hash % 999999u) + 1;
}
static inline bool IsPreset(const Line &l) { return l.set == SET_PRESET; }

// The layout in the menu's units inside the page's window (as VRV's other
// pages there, 740 x 300): a line's name, a number's value, its radio
// buttons or slider; page 3 has two columns. A button's frame is its Size
// and BorderSize(4) a side (HudTuner.h), kMENU_PITCH - 2 wide.
static const int kMENU_W = 740, kMENU_H = 315, kMENU_LINE = 16, kMENU_LABEL_W = 96, kMENU_VALUE_W = 44, kMENU_CONTROL_X = 146;
static const int kMENU_COLUMN_X = 370, kMENU_SLIDER_W = 206, kMENU_BUTTON_BORDER = 4, kMENU_NOTE_Y = 214, kMENU_BOTTOM_Y = 268;
static inline int MenuPitch(const Line &l) { return (l.set==SET_NUMBER_PALETTE || l.set==SET_METAL_BLEND || l.set==SET_RACE_ICONS || l.set==SET_G3D_ANIM || l.set==SET_G3D_BEAM || l.set==SET_G3D_ICON)?37:(l.set==SET_NUMBER_MOTION || l.set==SET_BLOOD_TARGET || l.set==SET_BLOOD_WHEN || l.set==SET_BLOOD_DIR || l.set==SET_TINT_MODE || l.set==SET_RACE_BZUI || l.set==SET_RACE || l.set==SET_AVX_BSTYLE || l.set==SET_AVX_BFILTER || l.set==SET_FORMATION_SHAPE || l.set==SET_RROUTE_SHOW || l.set==SET_G3D_TINT)?45:l.set==SET_RADAR_STYLE?31:(l.set==SET_G3D_CROSS || l.set==SET_G3D_ARROW || l.set==SET_PATH_END || l.set==SET_FORM_SHAPE)?29:(l.set==SET_HITCOLOUR || l.set==SET_HITSTROKE || l.set==SET_PATH_COLOUR || l.set==SET_RROUTE_MARK || l.set==SET_G3D_RING || l.set==SET_G3D_CROSSCOL || l.set==SET_RING_STYLE || l.set==SET_TG_END)?26:IsPreset(l) ? 42 : 56; }
static inline int MenuX(const Line &l) { return l.column ? kMENU_COLUMN_X : 0; }
static inline int MenuY(const Line &l) { return (l.page == 18 || l.page == 20) ? l.row * 13 : l.row * (l.page == 16 || l.page == 19 ? 14 : kMENU_LINE); }
// Two rows of up to 10 page tabs between Back and Reset: 52 + 9*62 + 60 = 670 < 682.
static const char *const kMENU_TAB_LABELS[kPAGES]={"","HUD","Teams","Start","Sat","Combat","Camera","Damage","Radar","3rd","Holes","Hits","Races","Blood","Pilots","Spray","Tac","Form","Paths","Routes","3DMark"};
static const int kMENU_BACK_X = 0, kMENU_TAB_X = 52, kMENU_RESET_X = 682, kMENU_BOTTOM_PITCH = 62, kMENU_BOTTOM_W = 48, kMENU_TAB_W = 60, kMENU_TABS_PER_ROW = 10, kMENU_TAB_ROW_PITCH = 15;
// The Damage, Combat, Holes, Races, Tac, Paths and 3DMark pages carry rows down to row 14+.
// Their notes and footer stand lower so no row and no note share a pixel.
static inline int MenuNoteY(int page) { return page == 18 ? 259 : page == 16 || page == 19 || page == 20 ? 252 : page == 7 || page == 5 || page == 10 || page == 12 ? kMENU_NOTE_Y + 32 : kMENU_NOTE_Y; }
static inline int MenuNotePitch(int page) { return page == 18 ? 8 : page == 7 || page == 5 || page == 10 || page == 12 || page == 16 || page == 19 || page == 20 ? 10 : 12; }
static inline int MenuBottomY(int page) { return page == 7 || page == 5 || page == 10 || page == 12 || page == 16 || page == 18 || page == 19 || page == 20 ? 284 : kMENU_BOTTOM_Y; }

static const char *const kMENU_TITLES[kPAGES] = { "", "VRV settings: HUD colours (in play: Ctrl+.)", "VRV settings: teams, view (in play: Ctrl+.)",
	"VRV settings: start-up (in play: Ctrl+.)", "VRV settings: Satellite RTS (in play: Ctrl+.)", "VRV settings: hitmarkers (in play: Ctrl+.)", "VRV settings: camera view (in play: Ctrl+.)", "VRV settings: damage cues - edge, reticle, mask (in play: Ctrl+.)", "VRV settings: radar colours (in play: Ctrl+.)", "VRV settings: third-person views (in play: Ctrl+.)",	"VRV settings: Bulletholes (in play: Ctrl+.)", "VRV settings: hit numbers (in play: Ctrl+.)",
	"VRV settings: a HUD palette for each race (in play: Ctrl+.)", "VRV settings: Blood & hit splatter (in play: Ctrl+.)", "VRV settings: Pilot death blood (in play: Ctrl+.)", "VRV settings: Blood spray cone (in play: Ctrl+.)", "VRV settings: Tactical Radar (in play: Ctrl+.)", "VRV settings: Formations and Orders (in play: Ctrl+.)",
	"VRV settings: ground paths (in play: Ctrl+.)", "VRV settings: radar routes and markers (in play: Ctrl+.)", "VRV settings: 3D Go To ground marker (in play: Ctrl+.)" };
static const char *const kMENU_NOTES[kPAGES][3] = {
	{ "", "", "" },
	{ "The next mission takes these into your profile; the HUD shows the colours from the mission after it (a restart too): the game makes its HUD",
		"as a mission starts, before VRV. Brightness is the backgrounds' (text keeps its own); Mode One hue gives every colour the Hue.",
		"The same pages in play: Ctrl+. (or Esc > Play > Screen >> > Ctrl+. menu >>), with a preview of the colours; Page Up/Down the pages. Fonts: in play, HUD colours > Fonts >>." },
	{ "The next mission takes these into your profile: team colours and the view at once; the view only pulls in, never past the map's own.",
		"Team A, Team B and Mixed colours are read as the game starts: from the start after that mission (the profile's addon\\LocalPrefs.ini).",
		"The same pages in play: Ctrl+. (or Esc > Play > Screen >> > Ctrl+. menu >>); Page Up/Down the pages." },
	{ "The next mission takes these into your profile; the game reads them as it starts: from the start after that mission.",
		"Sound: a share of each kind's loudness, 0 to 200% (100% the game's); above 100% counts only with the volume slider under full.",
		"The same pages in play: Ctrl+. (or Esc > Play > Screen >> > Ctrl+. menu >>); Page Up/Down the pages." },
	{ "The next mission takes these into your profile: WASD or Edge Satellite camera, RMB/MMB drag pan, zoom speed, smoothing and 3D waypoint paths.",
		"Satellite fog Off and Range 700..2000 m apply only inside the view; leaving restores the game's fog and visibility. QEFXZG grid (WASD): Q Attack, E Follow, F Defend, X Stop, Z Patrol, G Move, T Same-type.",
		"The same pages in play: Ctrl+. (or Esc > Play > Screen >> > Ctrl+. menu >>); Classic preset keeps stock BZCC Satellite controls." },
	{ "The next mission takes these into your profile: an X around the reticle for damage you deal (a hit, over 40 % of the hull, a kill), off until you turn it on.",
		"Size, gap, thickness and colours apply at once. The class is measured on the victim's hull; marks stay off in a network game (damage out of sight stays hidden).",
		"The same pages in play: Ctrl+. (or Esc > Play > Screen >> > Ctrl+. menu >>), with Preview buttons for the three marks." },
	{ "Top looks straight down; 45deg is a diagonal view. Height, base FOV, zoom and their bounds are adjustable; editing selects Own.",
		"Smoothing Off removes glide without losing your amounts. In play, the same sliders update the camera immediately and save on release.",
		"In play: Ctrl+. The next mission keeps these settings; base FOV / zoom stays within 10 to 140 degrees." },
	{ "These are incoming damage cues, separate from outgoing hitmarkers: edge icons, reticle arrows and a fade mask. Changes are saved for the next mission.",
		"Mask alpha, coverage, fade curve and time control the red wash; edge icons and reticle arrows have separate size, shift, opacity and time.",
		"All three layers switch off independently. Colour is shared; the arrows follow the real reticle. In play: Ctrl+. > Damage." },
	{ "Left: radar lines. Right: full sprite and background. Each has a separate preset, Hue / Colorize, saturation and light.",
		"The next mission saves these settings: lines apply then; the full sprite and background need a game restart after that mission.",
		"In play: Ctrl+. > HUD colours > Radar colours >>, with live sliders and previews. Team blips keep their own colours." },
	{ "Left: Shift+F2. Right: Shift+F3. Cockpit uses the first-person reticle. Ring puts a BZ1-style mark on the surface.",
		"Rigid camera follows the drawn craft; pitch and roll shares 0 keep the horizon level for hovering, Lift raises the camera.",
		"Y aim unlock permits vertical native aim. Saved for the next mission. In play: Ctrl+. > 3rd person." },
	{ "Weapon impact marks fade over ten minutes by default. Store up to 1048576; the separate draw limit controls visible cost.",
		"Left: Bulletholes, live. Right: impact chips and shipbit bounces (next mission) and metal holes on craft and buildings, live, with a blend to compare.",
		"Marks follow a hit hull; terrain and wall marks stay on their surface. Each weapon's own decals (Weapon + Decal): in play, Ctrl+. > Bulletholes." },
	{ "Off by default. Actual hull damage is shown with a minus; restored health with a plus. Shields and overheal do not invent HP.",
		"Mine includes allied medics healing another ally. Numbers move from their birth position; they never stick to a moving unit.",
		"Stack hits adds a unit's repeated damage into one total. Pick Rise, Arc, Scatter or Pop and separate damage/healing colours. In play: Ctrl+. > Hit numbers." },
	{ "A palette for each race: turn Race HUD on, pick a race, and set its colours on the HUD colours page as usual; that race's palette is what a mission's HUD",
		"is made with while you play it. A race switched Off keeps your own palette. Copy my palette into this race starts it from the one you use now.",
		"The reticle's colour is per race too (Colorize), from the next game start as the reticle colours' page. In play: Ctrl+. > Races." },
	{ "Hit-blood drops scale opacity & size by actual HP removed in 1 hit (Full dmg HP, Min dmg opac/size) with per-target Cooldown s (default 5s).",
		"Spray dir Impact (default) splatters from the struck face/attacker angle instead of through the back; Race colour, Custom RGB or Team.",
		"Changes save for the next mission and apply at once in play. In play: Ctrl+. > Blood (with live sliders)." },
	{ "Pilot death blood pools stack separately under fallen pilots, independent of hit-blood drops and Bulletholes opacity or size.",
		"Pilot colour Race (default): ISDF red, Scion white, Cerberi purple, Hadean brown; Opacity %, brightness, size, Custom RGB or Team colour.",
		"Lifetime s, Fade s, Range m and sliders save for the next mission and apply at once in play. In play: Ctrl+. > Pilots (with live sliders)." },
	{ "Hit-blood spray trajectory: Spray angle, Max height m and Max reach m control how steeply droplets trace down to ground or pads.",
		"Scatter % widens sideways fan and Hit offset % shifts the start along Spray dir (Impact, Back, Reflect or Thru).",
		"In play: Ctrl+. > Spray." },
	{ "VRV Tactical Radar (IA only): APD bar, compact TAD list (zero dead space), RWR/MWS alerts, ECM pulse (Ctrl+Alt+C), and RLD modes (Ctrl+Alt+R).",
		"3D target brackets render at full FPS scaled to interpolated 3D bounds with optional HP bar, ballistic lead pip, and off-screen arrows.",
		"Changes save for the next mission and apply live in play. In play: Ctrl+. > Tac." },
	{ "Space orders Attack-move in a formation. Ctrl+Space orders Forced Go To.",
		"Set the footprint and maximum slope to suit your craft, then tune spacing and the replacement search radius.",
		"Settings apply to your next order. In play: Ctrl+. > Form." },
	{ "Ground path lines: direct orders, queued Satellite waypoints, a builder's build site and a scavenger's claimed pool.",
		"Show paths Off hides every line; Picked draws them only for the selected units. Colour, saturation, opacity, width, style and the end marker apply live.",
		"The switches choose the units and orders whose paths show. Update per s trades smoothness for frame time; 8 is the default. In play: Ctrl+. > Paths." },
	{ "Map Radar and Cockpit Radar route lines and destination markers. Show routes Paths follows the Paths page; Picked or Always runs on its own.",
		"Line style, colour, opacity, dash/gap lengths, width and marker shape/size/colour apply live on both radars without restarting.",
		"Fog of war: Fog of war switch, Fog unseen/seen %, Fog sight m and Cheat fog off for game.cheat bzradar. In play: Ctrl+. > Routes." },
	{ "3D holographic Go To ground marker: ring style, glow disc, light beam, crosshair, pointer arrow, hovering unit icon and F1..F10 group badge.",
		"Tune sizes, altitudes, opacities, colours, icon tint and live spin/pulse animations. Applies live in play without affecting lockstep.",
		"Show on Move, Waypt (all queued points) or All orders; Unpicked 0 % marks selected units only. In play: Ctrl+. > 3DMark." },
};

// A variable's value for the file: nine places (including million-mark limits), so the
// file keeps its size (the game indexes the addon folder as it starts).
static inline std::string MenuSet(const std::string &var, int value)
{
	char line[160];
	snprintf(line, sizeof(line), "Cmd(\"%s %9d\");\r\n", var.c_str(), value);
	return line;
}
static inline std::string MenuButton(const std::string &name, int x, int y, int w, const char *text, const char *var, int value, const char *notify)
{
	char out[640];
	const int b = kMENU_BUTTON_BORDER;
	snprintf(out, sizeof(out), "\t\tCreateControl(\"%s\", \"BUTTON\") { ColorGroup(\"LISTBOX\"); Position(%d, %d); Size(%d, 4); BorderSize(%d); BevelSize(2); "
		"Style(\"ROLLOVER\"%s, \"OUTLINE\"); Font(\"TINY\"); Text(\"%s\"); Cursor(\"Highlight\");%s%s%s%s%s }\r\n",
		name.c_str(), x + b, y + b, w - 2 * b, b, var ? ", \"RADIO\"" : "", text, var ? " UseVar(\"" : "", var ? var : "", var ? (std::string("\"); Value(") + std::to_string(value) + ");").c_str() : "",
		notify ? (std::string(" NotifyParent(\"") + (var ? "Button::Select" : "Button::Press") + "\", \"").c_str() : "", notify ? (std::string(notify) + "\");").c_str() : "");
	return out;
}
static inline std::string MenuStatic(const std::string &name, int x, int y, int w, const char *font, const char *text, const char *var, const char *justify)
{
	char out[640];
	snprintf(out, sizeof(out), "\t\tCreateControl(\"%s\", \"STATIC\") { Position(%d, %d); Size(%d, 8); Font(\"%s\"); JustifyText(\"%s\"); Text(\"%s\");%s%s%s Style(\"TRANSPARENT\"); }\r\n",
		name.c_str(), x, y, w, font, justify, text, var ? " UseVar(\"" : "", var ? var : "", var ? "\");" : "");
	return out;
}
// What a tab or Back does: this page goes, another shows.
static inline std::string MenuGo(int from, int to)
{
	std::string out = std::string("FadeOut(\"|") + kMENU_WINDOWS[from] + "\");";
	if(to) out += std::string(" Cmd(\"") + kMENU_PAGE + " " + std::to_string(to) + "\"); FadeIn(\"|" + kMENU_WINDOWS[to] + "\");";
	else out += " FadeIn(\"|EscapePlay\"); FadeIn(\"|VrvShellPlay\");";
	return out;
}

// The file: value[] the player's (as the panel shows them), game[] the
// game's own (a page's Reset), preset the preset lit (-1 none).
static inline std::string MenuCfg(const float value[kLINE_COUNT], const float game[kLINE_COUNT], int preset)
{
	std::string out = "// VRV writes this file: the settings pages of Ctrl+. for the main menu's Options (src\\shared\\GamePrefs.h MenuCfg, T-507).\r\n"
		"ConfigureVarSys()\r\n{\r\n";
	out += std::string("\tCreateInteger(\"")+kMENU_VIEW_PICK+"\", -1);\r\n";
	out+="CreateInteger(\""+std::string(kMENU_PALETTE)+"\",0);CreateString(\""+kMENU_PALETTE_STATUS+"\",\"Palette slots\");\n";
	for(int i = 0; i < kLINE_COUNT; ++i)
	{
		const Line &l = kLINES[i];
		if(!InMenu(l)) continue;
		const int low = IsPreset(l) ? -1 : MenuInt(l, l.low), high = MenuInt(l, l.high);
		out += "\tCreateInteger(\"" + MenuVar(i) + "\", " + std::to_string(low) + ");\r\n\tSetIntegerRange(\"" + MenuVar(i) + "\", " + std::to_string(low) + ", " + std::to_string(high) + ");\r\n";
		if(!IsPreset(l)) out += "\tCreateInteger(\"" + MenuWas(i) + "\", " + std::to_string(low) + ");\r\n";
	}
	out += "}\r\n";
	out += MenuSet(kMENU_VIEW_PICK,-1);
	for(int i = 0; i < kLINE_COUNT; ++i)
	{
		const Line &l = kLINES[i];
		if(!InMenu(l)) continue;
		const int v = IsPreset(l) ? preset : MenuInt(l, value[i]);
		out += MenuSet(MenuVar(i), v);
		if(!IsPreset(l)) out += MenuSet(MenuWas(i), v);
	}
	out += MenuSet(kMENU_MADE, MenuMark());
	for(int page = 1; page < kPAGES; ++page)
	{
		char head[640];
		snprintf(head, sizeof(head), "CreateControl(\"%s\", \"WINDOW\")\r\n{\r\n\tGeometry(\"HCENTRE\", \"VCENTRE\");\r\n\tPosition(0, 0);\r\n\tSize(760, 345);\r\n\tBorderSize(10);\r\n"
			"\tBevelSize(5);\r\n\tStyle(\"OUTLINE\", \"INERT\");\r\n\tTitle(\"%s\");\r\n\tTitleFont(\"MEDIUM\");\r\n\tCreateControl(\"Page\", \"WINDOW\")\r\n\t{\r\n"
			"\t\tPosition(10, 20);\r\n\t\tSize(%d, %d);\r\n\t\tStyle(\"TRANSPARENT\", \"INERT\");\r\n", kMENU_WINDOWS[page], kMENU_TITLES[page], kMENU_W, kMENU_H);
		out += head;
		std::string reset;
		for(int i = 0; i < kLINE_COUNT; ++i)
		{
			const Line &l = kLINES[i];
			if(l.page != page || !InMenu(l)) continue;
			const std::string tag = "L" + std::to_string(i), var = MenuVar(i);
			const int x = MenuX(l), y = MenuY(l);
			out += MenuStatic(tag + "Label", x, y + 2, kMENU_LABEL_W, "Small", l.label, nullptr, "LEFT");
			if(l.kind == kNUMBER)
			{
				out += MenuStatic(tag + "Value", x + kMENU_LABEL_W, y + 2, kMENU_VALUE_W, "Small", l.set == SET_MULT ? "%d%%" : "%d", var.c_str(), "RIGHT");
				char slider[512];
				snprintf(slider, sizeof(slider), "\t\tCreateControl(\"%sSlider\", \"SLIDER\") { ColorGroup(\"LISTBOX\"); Position(%d, %d); Size(%d, 6); BorderSize(3); BevelSize(3); "
					"Style(\"ROLLOVER\"); Cursor(\"Highlight\"); UseVar(\"%s\"); }\r\n", tag.c_str(), x + kMENU_CONTROL_X + 3, y + 3, kMENU_SLIDER_W - 6, var.c_str());
				out += slider;
			}
			else
			{
				const Set &s = kSETS[l.set];
				for(int b = 0; b < s.count; ++b)
				{
					const std::string name = tag + "B" + std::to_string(b);
					const bool cameraPreset=!strcmp(l.key,"sat.view");
					out += MenuButton(name, x + kMENU_CONTROL_X + MenuPitch(l) * b, y, MenuPitch(l) - 2, s.labels[b], var.c_str(), static_cast<int>(s.values[b]), IsPreset(l)||cameraPreset ? name.c_str() : nullptr);
					if(cameraPreset) {
						out += "\t\tOnEvent(\""+name+"\") { Cmd(\""+kMENU_VIEW_PICK+" "+std::to_string(b)+"\");";
						if(b!=satrts::VIEW_CUSTOM) {
							const auto view=satrts::WithViewPreset(satrts::ViewSettings{},b);
							for(const auto &f:satrts::kViewFields) if(IsViewPose(f.key)) {
								const int line=LineOf(f.key), v=view.*(f.member);
								out += " Cmd(\""+MenuVar(line)+" "+std::to_string(v)+"\"); Cmd(\""+MenuWas(line)+" "+std::to_string(v)+"\");";
							}
						}
						out += " }\r\n";
					}
					if(!IsPreset(l)) continue;
					// A preset sets the colour lines as the panel's does (its parts aside).
					const Look k = PresetLook(b, Look{});
					const struct { const char *key; int v; } put[] = { { "colour.mode", k.mode }, { "colour.hue", Wrapped(k.hue) }, { "colour.saturation", k.saturation },
						{ "colour.brightness", k.brightness }, { "colour.red", k.red }, { "colour.green", k.green }, { "colour.blue", k.blue } };
					out += "\t\tOnEvent(\"" + name + "\") {";
					for(const auto &p : put) out += " Cmd(\"" + MenuVar(LineOf(p.key)) + " " + std::to_string(p.v) + "\");";
					out += " }\r\n";
				}
			}
			reset += " Cmd(\"" + var + " " + std::to_string(IsPreset(l) ? 0 : MenuInt(l, game[i])) + "\");";
		}
		for(int n = 0; n < 3; ++n)
		{
			if(n==0 && page==1) {
				out+=MenuStatic("ColourPreviewTitle",410,28,220,"SMALL","Colour preview",nullptr,"LEFT");
				for(int p=0;p<kPARTS;++p) {
					out+=MenuStatic("ColourPreviewLabel"+std::to_string(p),410,50+p*24,105,"TINY",kPART_NAMES[p],nullptr,"LEFT");
					out+="CreateControl(\"VrvColourPreview"+std::to_string(p)+"\", \"STATIC\") { Position(520, "+std::to_string(48+p*24)+"); Size(150, 16); Style(\"TRANSPARENT\", \"INERT\"); }\n";
				}
			}
			out += MenuStatic("Note" + std::to_string(n), 0, MenuNoteY(page) + n * MenuNotePitch(page), kMENU_W, "TINY", kMENU_NOTES[page][n], nullptr, "LEFT");
		}
		if(page==1) {
			out+=MenuStatic("PaletteSlots",410,164,260,"TINY","%s",kMENU_PALETTE_STATUS,"LEFT");
			for(int i=0;i<kPALETTE_SLOTS;++i)for(int load=0;load<2;++load) {
				const auto n=std::to_string(i+1),name=std::string(load?"PaletteLoad":"PaletteSave")+n;
				const int code=(load?kPALETTE_LOAD:kPALETTE_SAVE)+i;
				out+=MenuButton(name,410+(i%3)*88+load*43,180+(i/3)*16,40,(std::string(load?"Load ":"Save ")+n).c_str(),nullptr,0,name.c_str());
				out+="OnEvent(\""+name+"\") { Cmd(\""+kMENU_PALETTE+" "+std::to_string(code)+"\"); }\n";
			}
		}
		out += MenuButton("Back", kMENU_BACK_X, MenuBottomY(page) + kMENU_TAB_ROW_PITCH, kMENU_BOTTOM_W, "<< Play", nullptr, 0, "Back");
		out += "\t\tOnEvent(\"Back\") { " + MenuGo(page, 0) + " }\r\n";
		for(int p = 1; p < kPAGES; ++p)
		{
			const std::string name = "T" + std::to_string(p);
			const int idx = p - 1;
			const int row = idx / kMENU_TABS_PER_ROW, col = idx % kMENU_TABS_PER_ROW;
			out += MenuButton(name, kMENU_TAB_X + kMENU_BOTTOM_PITCH * col, MenuBottomY(page) + kMENU_TAB_ROW_PITCH * row, kMENU_TAB_W, kMENU_TAB_LABELS[p], kMENU_PAGE, p, name.c_str());
			out += "\t\tOnEvent(\"" + name + "\") { " + MenuGo(page, p) + " }\r\n";
		}
		out += MenuButton("Reset", kMENU_RESET_X, MenuBottomY(page) + kMENU_TAB_ROW_PITCH, kMENU_BOTTOM_W, "Reset", nullptr, 0, "Reset");
		if(page==6) {
			reset += " Cmd(\""+std::string(kMENU_VIEW_PICK)+" 0\");";
			for(int i=0;i<kLINE_COUNT;++i) if(IsViewPose(kLINES[i].key))
				reset += " Cmd(\""+MenuWas(i)+" "+std::to_string(MenuInt(kLINES[i],game[i]))+"\");";
		}
		out += "\t\tOnEvent(\"Reset\") {" + reset + " }\r\n\t}\r\n}\r\n";
	}
	// Root windows may come up shown; the options screen shows them.
	for(int page = 1; page < kPAGES; ++page) out += std::string("Cmd(\"iface.deactivate ") + kMENU_WINDOWS[page] + "\");\r\n";
	return vrv::uistyle::Project(std::move(out));
}

} }
