#pragma once
// The HUD layout panel (T-468, Ctrl+.): the game's own placement of the map
// radar, the cockpit radar, the target camera view, the score histogram and
// the cockpit timer, changed while the game runs by buttons of -100 to +100.
// These are the engine's gameprefs variables (catalogued in
// docs/iface/CATALOGUE.md): bzgame_init.cfg sets most of them at each start,
// so VRV keeps the player's own values in its profile (VRV-hud.txt) and sets
// them again at each mission's start.
//
// The panel (vrv_hud_tuner.cfg, tools/New-HudTuner.ps1, made from kROWS)
// shows each variable live and sends a press as one number to
// kPRESS_VAR: row * kSTEP_COUNT + step + 1; its keys (Keys) press the same
// buttons. The UI timer (UnitOrders::RefreshEscape) adds the step, keeps the
// value inside its row's range and stores it. Under the cockpit radar's
// colours a line of styles sets all three at once (kSTYLES, T-500).
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <map>
#include <string>
#include <vector>

namespace vrv { namespace hudtune {

struct Row { const char *group, *label, *var; bool integer; float low, high; };
// Positions: the game takes the screen's size times the mult plus the diff
// (HUD units) as the top-left corner, turned to bottom or right when the item
// would leave the screen (GamePrefs.ini). The histogram and the timer count
// negative positions from the right and the bottom.
static const Row kROWS[] = {
	{ "Map radar", "Width", "gameprefs.Play_MapRadarWidth", true, 16.0f, 2048.0f },
	{ "Map radar", "Height", "gameprefs.Play_MapRadarHeight", true, 16.0f, 2048.0f },
	{ "Map radar", "X mult", "gameprefs.Play_MapRadarXMult", false, 0.0f, 1.0f },
	{ "Map radar", "X diff", "gameprefs.Play_MapRadarXDiff", false, -8192.0f, 8192.0f },
	{ "Map radar", "Y mult", "gameprefs.Play_MapRadarYMult", false, 0.0f, 1.0f },
	{ "Map radar", "Y diff", "gameprefs.Play_MapRadarYDiff", false, -8192.0f, 8192.0f },
	{ "Cockpit radar", "Width", "gameprefs.Play_CockpitRadarWidth", true, 16.0f, 2048.0f },
	{ "Cockpit radar", "Height", "gameprefs.Play_CockpitRadarHeight", true, 16.0f, 2048.0f },
	{ "Cockpit radar", "X mult", "gameprefs.Play_CockpitRadarXMult", false, 0.0f, 1.0f },
	{ "Cockpit radar", "X diff", "gameprefs.Play_CockpitRadarXDiff", false, -8192.0f, 8192.0f },
	{ "Cockpit radar", "Y mult", "gameprefs.Play_CockpitRadarYMult", false, 0.0f, 1.0f },
	{ "Cockpit radar", "Y diff", "gameprefs.Play_CockpitRadarYDiff", false, -8192.0f, 8192.0f },
	{ "Cockpit radar", "Red", "gameprefs.Play_CockpitRadarColorR", true, 0.0f, 255.0f },
	{ "Cockpit radar", "Green", "gameprefs.Play_CockpitRadarColorG", true, 0.0f, 255.0f },
	{ "Cockpit radar", "Blue", "gameprefs.Play_CockpitRadarColorB", true, 0.0f, 255.0f },
	{ "Target view", "Width mult", "gameprefs.TargetViewWidthMult", false, 0.01f, 1.0f },
	{ "Target view", "Height mult", "gameprefs.TargetViewHeightMult", false, 0.01f, 1.0f },
	{ "Target view", "X mult", "gameprefs.TargetViewXMult", false, 0.0f, 1.0f },
	{ "Target view", "X diff", "gameprefs.TargetViewXDiff", false, -8192.0f, 8192.0f },
	{ "Target view", "Y mult", "gameprefs.TargetViewYMult", false, 0.0f, 1.0f },
	{ "Target view", "Y diff", "gameprefs.TargetViewYDiff", false, -8192.0f, 8192.0f },
	{ "Editor radar", "Width", "gameprefs.Edit_MapRadarWidth", true, 16.0f, 2048.0f },
	{ "Editor radar", "Height", "gameprefs.Edit_MapRadarHeight", true, 16.0f, 2048.0f },
	{ "Editor radar", "X mult", "gameprefs.Edit_MapRadarXMult", false, 0.0f, 1.0f },
	{ "Editor radar", "X diff", "gameprefs.Edit_MapRadarXDiff", false, -8192.0f, 8192.0f },
	{ "Editor radar", "Y mult", "gameprefs.Edit_MapRadarYMult", false, 0.0f, 1.0f },
	{ "Editor radar", "Y diff", "gameprefs.Edit_MapRadarYDiff", false, -8192.0f, 8192.0f },
	{ "Score and timer", "Score X", "gameprefs.HistogramPosX", false, -8192.0f, 8192.0f },
	{ "Score and timer", "Score Y", "gameprefs.HistogramPosY", false, -8192.0f, 8192.0f },
	{ "Score and timer", "Timer X", "gameprefs.Play_CockpitTimerPosX", false, -8192.0f, 8192.0f },
	{ "Score and timer", "Timer Y", "gameprefs.Play_CockpitTimerPosY", false, -8192.0f, 8192.0f },
};
static const int kROW_COUNT = static_cast<int>(sizeof(kROWS) / sizeof(kROWS[0]));
static const int kSTEP_COUNT = 10;
static const float kSTEPS[kSTEP_COUNT] = { -100.0f, -10.0f, -1.0f, -0.1f, -0.01f, 0.01f, 0.1f, 1.0f, 10.0f, 100.0f };
// A step an integer row has (whole steps only).
static inline bool StepFits(const Row &r, int step) { return step >= 0 && step < kSTEP_COUNT && (!r.integer || std::fabs(kSTEPS[step]) >= 1.0f); }

static const char *const kPRESS_VAR = "vrv.hud.press";
// A group's Reset: kRESET_BASE + the group's first row.
static const int kRESET_BASE = 10000;
// The player's layouts kept aside (T-475): a slot's Save keeps every row's
// value now (VRV-hud-<slot>.txt), its Load sets them all again. Their
// codes: kSLOT_SAVE or kSLOT_LOAD + the slot, 1 to kSLOTS.
static const int kSLOTS = 3;
static const int kSLOT_SAVE = 20000, kSLOT_LOAD = 20100;
static inline int SlotOf(int code, bool &save)
{
	save = code > kSLOT_SAVE && code <= kSLOT_SAVE + kSLOTS;
	if(save) return code - kSLOT_SAVE;
	return code > kSLOT_LOAD && code <= kSLOT_LOAD + kSLOTS ? code - kSLOT_LOAD : 0;
}
static const char *const kWINDOW = "|VrvHudTuner";
static const char *const kSTATUS_VAR = "vrv.hud.status";
// The picked button's press code: the step buttons are radio buttons of it,
// so the picked one is lit (and a click picks one too).
static const char *const kCELL_VAR = "vrv.hud.cell";

// In play the mouse steers the craft and the panel takes no clicks, so its
// keys do the buttons' work while it shows: the arrows pick a button (rows
// wrap around), Enter presses it, Backspace resets the picked row's group,
// Page Up and Page Down go to the page before and after (kPAGES).
struct Keys { bool toggle, up, down, left, right, enter, back, pageUp, pageDown; };
// A held arrow or Enter acts at once, then after kREPEAT_DELAY ticks of the
// UI timer (30 ms) every kREPEAT_EVERY ticks.
static const int kREPEAT_DELAY = 12, kREPEAT_EVERY = 3;
static inline bool Repeats(bool down, int &held)
{
	if(!down) { held = 0; return false; }
	++held;
	return held == 1 || (held > kREPEAT_DELAY && (held - kREPEAT_DELAY) % kREPEAT_EVERY == 0);
}

static inline int PressCode(int row, int step) { return row * kSTEP_COUNT + step + 1; }
static inline bool Decode(int code, int &row, int &step)
{
	if(code < 1 || code > kROW_COUNT * kSTEP_COUNT) return false;
	row = (code - 1) / kSTEP_COUNT;
	step = (code - 1) % kSTEP_COUNT;
	return StepFits(kROWS[row], step);
}

// The value after a step: kept to the row's range, whole for an integer
// row, and to the hundredth (adding 0.01 ten times gives 0.1, not 0.0999).
static inline float Stepped(const Row &r, float value, int step)
{
	double v = static_cast<double>(value) + kSTEPS[step];
	v = r.integer ? std::floor(v + 0.5) : std::floor(v * 100.0 + 0.5) / 100.0;
	if(v < r.low) v = r.low;
	if(v > r.high) v = r.high;
	return static_cast<float>(v);
}
static inline int RowOf(const char *var)
{
	for(int i = 0; i < kROW_COUNT; ++i)
		if(!strcmp(kROWS[i].var, var)) return i;
	return -1;
}
// The cockpit radar's styles (T-500), a line of buttons under its colour
// rows: a style sets the three colours of the radar's lines at once, and its
// rim (the ring with N E S W) from the next start of the game. The game loads
// the rim, ihrad00.dds, as it starts and keeps it (seen in play: a rim put
// into the mission's files changed nothing, the map loaded again neither), so
// VRV puts the style's copy into the profile's addon folder as the owner's
// Grey Radar and BZ1 Radar mods do. Standard is the game's own rim.
struct Style { const char *name, *label; int r, g, b; const char *rim; };
static const Style kSTYLES[] = {
	{ "Standard", "Std", 0, 120, 255, nullptr },
	{ "Grey", "Grey", 75, 75, 75, "vrv_radar_grey.dds" },
	{ "BZ1", "BZ1", 0, 192, 0, "vrv_radar_bz1.dds" },
	{ "Gold", "Gold", 255, 170, 0, "vrv_radar_gold.dds" },
	{ "Red", "Red", 230, 40, 40, "vrv_radar_red.dds" },
	{ "Cyan", "Cyan", 0, 200, 220, "vrv_radar_cyan.dds" },
	{ "Ice", "Ice", 200, 230, 255, "vrv_radar_ice.dds" },
};
static const int kSTYLE_COUNT = static_cast<int>(sizeof(kSTYLES) / sizeof(kSTYLES[0]));
// A style's code: kSTYLE_BASE + the style.
static const int kSTYLE_BASE = 30000;
static inline int StyleOfCode(int code) { return code >= kSTYLE_BASE && code < kSTYLE_BASE + kSTYLE_COUNT ? code - kSTYLE_BASE : -1; }
// The style's name on the panel (a string its file makes).
static const char *const kSTYLE_VAR = "vrv.hud.radarstyle";
// The colours a style sets, Red, Green and Blue rows; the line stands under Blue.
static const char *const kSTYLE_COLOURS[3] = { "gameprefs.Play_CockpitRadarColorR", "gameprefs.Play_CockpitRadarColorG", "gameprefs.Play_CockpitRadarColorB" };
// The style these colours are, -1 for none.
static inline int StyleOf(int r, int g, int b)
{
	for(int i = 0; i < kSTYLE_COUNT; ++i)
		if(kSTYLES[i].r == r && kSTYLES[i].g == g && kSTYLES[i].b == b) return i;
	return -1;
}
// The rim's name in the game, and VRV's copy of it under the profile's addon.
static const char *const kRIM_FILE = "ihrad00.dds";
static const wchar_t *const kRIM_FOLDER = L"VRV Radar";
// The VRV Extras page's radar cards (T-495, Grey Radar and BZ1 Radar): a
// card's radio button sets the style's place in kSTYLES, VRV picks that
// style; the colours' style is set there again as they change (on the
// panel too), kSTYLE_COUNT for colours of no style (VRV's variables,
// vrv_heal_vars.cfg).
static const char *const kPICK_VAR = "vrv.extras.radar";

static inline bool SameGroup(int a, int b) { return a >= 0 && b >= 0 && !strcmp(kROWS[a].group, kROWS[b].group); }
static inline int GroupFirst(int row)
{
	while(row > 0 && SameGroup(row - 1, row)) --row;
	return row;
}

// The step of a row nearest to step, away from zero on the same side: an
// integer row has no fraction, its -0.1 is -1.
static inline int FitStep(const Row &r, int step)
{
	if(step < 0) step = 0;
	if(step >= kSTEP_COUNT) step = kSTEP_COUNT - 1;
	const int away = kSTEPS[step] < 0.0f ? -1 : 1;
	for(int s = step; s >= 0 && s < kSTEP_COUNT; s += away)
		if(StepFits(r, s)) return s;
	return step;
}
// The panel's lines: the rows, and the styles' line under the Blue row.
static const int kLINE_COUNT = kROW_COUNT + 1;
static inline int StyleLine() { return RowOf(kSTYLE_COLOURS[2]) + 1; }
// A line's row (-1: the styles' line), and a row's line.
static inline int LineRow(int line) { return line == StyleLine() ? -1 : line < StyleLine() ? line : line - 1; }
static inline int RowLine(int row) { return row < StyleLine() ? row : row + 1; }
// A line's button in a step's column: whether there is one, and its code.
static inline bool CellFits(int line, int step)
{
	const int row = LineRow(line);
	return row < 0 ? step >= 0 && step < kSTYLE_COUNT : StepFits(kROWS[row], step);
}
static inline int CellCode(int line, int step) { const int row = LineRow(line); return row < 0 ? kSTYLE_BASE + step : PressCode(row, step); }

// An arrow: lines wrap around, steps stop at the line's ends and pass over
// the ones the line does not take.
static inline void Pick(int &line, int &step, int lines, int steps)
{
	line = ((line + lines) % kLINE_COUNT + kLINE_COUNT) % kLINE_COUNT;
	if(steps)
	{
		int s = step;
		do s += steps; while(s >= 0 && s < kSTEP_COUNT && !CellFits(line, s));
		if(s >= 0 && s < kSTEP_COUNT) step = s;
	}
	const int row = LineRow(line);
	step = row >= 0 ? FitStep(kROWS[row], step) : step < 0 ? 0 : step < kSTYLE_COUNT ? step : kSTYLE_COUNT - 1;
}

// The panel's layout in HUD units from the inside of its window, which is
// centred on the screen (tools/New-HudTuner.ps1 writes the file from these,
// Test-HudTuner.ps1 checks the two agree). Two columns of groups, the first
// kLEFT_GROUPS on the left; a group: a title line with its Reset, then a line
// a row: its name, its value, its steps in their columns (the styles' line:
// its name, the style now, a style a column). A button's box is
// the frame the game draws: the engine draws a button's border outside its
// Size, so the file gives each kBORDER less a side (seen in play: Size 26 x
// 10 with BorderSize 3 drew 32 x 16 and the steps lay on one another). The
// text keeps to the Size: "+0.01" wants 24 units (at 21 it lost its "+").
// Public185 bounds HUD scale against 854x480 (captured RVA 2b3000).
// Leave room for the window's border and title inside that native canvas.
static const int kPANEL_W = 820, kPANEL_H = 420;
static const int kCOLUMN_X = 414, kTOP = 8, kLINE = 14, kGROUP_GAP = 6, kLEFT_GROUPS = 2;
static const int kLABEL_W = 66, kVALUE_W = 40, kSTEP_X = 108, kSTEP_PITCH = 29, kSTEP_W = 28, kBUTTON_H = 12, kBORDER = 1;
static const int kRESET_X = 340, kRESET_W = 60;
static const int kHELP_Y = 298, kDEFAULT_Y = 325, kSTATUS_Y = 338, kNOTE_Y = 352, kNOTE_W = 820;
// Saved layouts and reset scopes sit above the two navigation tab rows.
static const int kSLOT_Y = 368, kSLOT_PITCH = 136, kSLOT_LABEL_W = 46, kSLOT_W = 42;
static const int kTAB_ROWS = 2, kTABS_PER_ROW = 11, kTAB_TOP_Y = 386, kTAB_ROW_PITCH = 16;
static const int kTAB_Y = 402, kCLOSE_X = 740, kCLOSE_Y = 402, kCLOSE_W = 80;
static const int kCLOSE_CODE = -1; // the Close button's code (a step's is its press code, a Reset's its own)
static inline int SlotX(int slot, bool save) { return (slot - 1) * kSLOT_PITCH + kSLOT_LABEL_W + (save ? 0 : kSLOT_W + 2); }

// The panel's pages (T-494, T-536): two rows of tabs at the bottom left of
// Close, the same in each page's window. Layout is this panel, the others
// the settings panel (GamePrefs.h). A tab's code: kTAB_BASE + its page; the
// page shown lights its tab (kPAGE_VAR).
static const int kPAGES = 21;
static const char *const kPAGE_LABELS[kPAGES] = {
	"Layout", "HUD", "Teams", "Start", "Sat", "Combat", "Camera", "Damage", "Radar", "3rd", "Holes",
	"Hits", "Races", "Blood", "Pilots", "Spray", "Tac", "Form", "Paths", "Routes", "3DMark"
};
static const int kTAB_BASE = 40000;
// Two rows of up to 11 page tabs left of Close (kCLOSE_X = 740): 10*67 + 65 = 735.
static const int kTAB_X = 0, kTAB_PITCH = 67, kTAB_W = 65;
static const char *const kPAGE_VAR = "vrv.prefs.page";
static inline int TabRow(int page) { return page / kTABS_PER_ROW; }
static inline int TabX(int page) { return kTAB_X + kTAB_PITCH * (page % kTABS_PER_ROW); }
static inline int TabY(int page) { return kTAB_TOP_Y + kTAB_ROW_PITCH * TabRow(page); }
static inline int TabOf(int code) { return code >= kTAB_BASE && code < kTAB_BASE + kPAGES ? code - kTAB_BASE : -1; }

// A button: where it is and its code.
struct Box { int x, y, w, h, code; };
static inline std::vector<Box> Buttons()
{
	std::vector<Box> out;
	int group = -1, y = kTOP, x0 = 0;
	for(int i = 0; i < kROW_COUNT; ++i)
	{
		if(i == 0 || !SameGroup(i, i - 1))
		{
			if(++group) y += kGROUP_GAP;
			if(group == kLEFT_GROUPS) y = kTOP;
			x0 = group < kLEFT_GROUPS ? 0 : kCOLUMN_X;
			out.push_back({ x0 + kRESET_X, y, kRESET_W, kBUTTON_H, kRESET_BASE + i });
			y += kLINE;
		}
		for(int s = 0; s < kSTEP_COUNT; ++s)
			if(StepFits(kROWS[i], s)) out.push_back({ x0 + kSTEP_X + kSTEP_PITCH * s, y, kSTEP_W, kBUTTON_H, PressCode(i, s) });
		y += kLINE;
		if(RowLine(i) + 1 != StyleLine()) continue;
		for(int s = 0; s < kSTYLE_COUNT; ++s) out.push_back({ x0 + kSTEP_X + kSTEP_PITCH * s, y, kSTEP_W, kBUTTON_H, kSTYLE_BASE + s });
		y += kLINE;
	}
	for(int slot = 1; slot <= kSLOTS; ++slot)
	{
		out.push_back({ SlotX(slot, true), kSLOT_Y, kSLOT_W, kBUTTON_H, kSLOT_SAVE + slot });
		out.push_back({ SlotX(slot, false), kSLOT_Y, kSLOT_W, kBUTTON_H, kSLOT_LOAD + slot });
	}
	for(int page = 0; page < kPAGES; ++page) out.push_back({ TabX(page), TabY(page), kTAB_W, kBUTTON_H, kTAB_BASE + page });
	out.push_back({ kCLOSE_X, kCLOSE_Y, kCLOSE_W, kBUTTON_H, kCLOSE_CODE });
    out.push_back({650,kNOTE_Y,170,kBUTTON_H,52003});
	return out;
}
// The Esc menu's own canvas (SETTINGS.md, clamp RVA 0x2b3000): 854 x 480
// logical units, one unit CanvasScale(client) pixels. The game does NOT draw
// these windows at the HUD scale here: at 1914 x 1055 the menu unit is
// 2.1979 pixels whatever options.graphics.gameuiscale says, so a click
// mapped with the HUD scale (2.0) landed 40 units above the button it aimed
// at and every page looked dead after a tab press. The mount decides which
// mapping a click uses. Ctrl+. settings use this canvas in play as well.
static const int kCANVAS_W = 854, kCANVAS_H = 480;
// The window frame inside the canvas: BorderSize 10 + BevelSize 5 on every
// side, and a MEDIUM title bar 18 units tall, so a child window's (0, 0) is
// the window's outer corner + (15, 33).
static const int kFRAME_U = 15, kTITLE_U = 18;
static inline double CanvasScale(int width, int height)
{
	return width > 0 && height > 0 ? (std::min)(width / static_cast<double>(kCANVAS_W), height / static_cast<double>(kCANVAS_H)) : 1.0;
}
// A point of the game's client area (pixels) on the panel (units). menuScaled
// for a window mounted on the menu canvas (including its frame), false for
// a window mounted on the HUD.
static inline void ToPanel(int px, int py, int width, int height, float scale, bool menuScaled, float &x, float &y)
{
	if(!menuScaled)
	{
		x = (static_cast<float>(px) - (width - kPANEL_W * scale) * 0.5f) / scale;
		y = (static_cast<float>(py) - (height - kPANEL_H * scale) * 0.5f) / scale;
		return;
	}
	const double m = CanvasScale(width, height);
	const double windowW = kPANEL_W + 2.0 * kFRAME_U, windowH = kPANEL_H + 2.0 * kFRAME_U + kTITLE_U;
	x = static_cast<float>((px - (width - kCANVAS_W * m) * 0.5) / m - (kCANVAS_W - windowW) * 0.5 - kFRAME_U);
	y = static_cast<float>((py - (height - kCANVAS_H * m) * 0.5) / m - (kCANVAS_H - windowH) * 0.5 - kFRAME_U - kTITLE_U);
}
// The button at a point of the panel, 0 for none. A click between two takes
// the nearer: the steps stand a unit apart, the rows two.
static inline int HitCode(float x, float y)
{
	for(const Box &b : Buttons())
		if(x >= b.x - 0.5f && x < b.x + b.w + 0.5f && y >= b.y - 1 && y < b.y + b.h + 1) return b.code;
	return 0;
}
static inline const char *HelpOf(const Row &r)
{
	if(!strcmp(r.label,"Red")) return "Red channel of the cockpit radar lines, from 0 to 255.";
	if(!strcmp(r.label,"Green")) return "Green channel of the cockpit radar lines, from 0 to 255.";
	if(!strcmp(r.label,"Blue")) return "Blue channel of the cockpit radar lines, from 0 to 255.";
	if(strstr(r.label,"mult")) return "Screen-size fraction used for this dimension or position. 0.50 means half of the corresponding screen axis.";
	if(strstr(r.label,"diff")) return "Offset added to the screen-size fraction, in HUD units. Negative values move left or up.";
	if(!strcmp(r.label,"Width")) return "Width of this radar in HUD units, scaled with the game's HUD scale.";
	if(!strcmp(r.label,"Height")) return "Height of this radar in HUD units, scaled with the game's HUD scale.";
	return "Screen position of the score display or timer. Negative positions count from the right or bottom edge.";
}
static inline int HelpRowAt(float x,float y)
{
	for(const auto &b:Buttons()) {
		int row=0,step=0;
		if(Decode(b.code,row,step) && step==0 && x>=b.x-kSTEP_X && x<b.x && y>=b.y && y<b.y+b.h) return RowLine(row);
		if(b.code==kSTYLE_BASE && x>=b.x-kSTEP_X && x<b.x && y>=b.y && y<b.y+b.h) return StyleLine();
	}
	return -1;
}

// The player's values (VRV-hud.txt): a first line, then "<variable> <value>"
// a line, only the rows the player changed.
typedef std::map<std::string, float> Values;
static const char *const kFILE_HEAD = "VRV-hud 1";
static inline std::string Text(const Values &values)
{
	std::string out = std::string(kFILE_HEAD) + "\n";
	char line[160];
	for(const auto &v : values)
	{
		const int row = RowOf(v.first.c_str());
		if(row < 0) continue;
		if(kROWS[row].integer) snprintf(line, sizeof(line), "%s %d\n", v.first.c_str(), static_cast<int>(std::floor(v.second + 0.5f)));
		else snprintf(line, sizeof(line), "%s %.2f\n", v.first.c_str(), v.second);
		out += line;
	}
	return out;
}
// Unknown variables and values outside their rows' ranges are left out.
static inline bool Parse(const std::string &text, Values &values)
{
	values.clear();
	size_t at = 0, end = text.find('\n');
	std::string first = text.substr(0, end);
	if(!first.empty() && first.back() == '\r') first.pop_back();
	if(first != kFILE_HEAD) return false;
	while(end != std::string::npos)
	{
		at = end + 1;
		end = text.find('\n', at);
		std::string line = text.substr(at, end == std::string::npos ? std::string::npos : end - at);
		if(!line.empty() && line.back() == '\r') line.pop_back();
		char name[96] = "";
		float value = 0.0f;
		if(sscanf_s(line.c_str(), "%95s %f", name, static_cast<unsigned>(sizeof(name)), &value) != 2) continue;
		const int row = RowOf(name);
		if(row < 0 || !(value >= kROWS[row].low && value <= kROWS[row].high)) continue;
		values[name] = value;
	}
	return true;
}

} }
