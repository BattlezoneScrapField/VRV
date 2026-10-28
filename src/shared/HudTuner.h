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
// value inside its row's range and stores it.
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
// wrap around), Enter presses it, Backspace resets the picked row's group.
struct Keys { bool toggle, up, down, left, right, enter, back; };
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
// An arrow: rows wrap around, steps stop at the row's ends and pass over the
// ones the row does not take.
static inline void Pick(int &row, int &step, int rows, int steps)
{
	row = ((row + rows) % kROW_COUNT + kROW_COUNT) % kROW_COUNT;
	if(steps)
	{
		int s = step;
		do s += steps; while(s >= 0 && s < kSTEP_COUNT && !StepFits(kROWS[row], s));
		if(s >= 0 && s < kSTEP_COUNT) step = s;
	}
	step = FitStep(kROWS[row], step);
}

// The panel's layout in HUD units from the inside of its window, which is
// centred on the screen (tools/New-HudTuner.ps1 writes the file from these,
// Test-HudTuner.ps1 checks the two agree). Two columns of groups, the first
// kLEFT_GROUPS on the left; a group: a title line with its Reset, then a line
// a row: its name, its value, its steps in their columns. A button's box is
// the frame the game draws: the engine draws a button's border outside its
// Size, so the file gives each kBORDER less a side (seen in play: Size 26 x
// 10 with BorderSize 3 drew 32 x 16 and the steps lay on one another). The
// text keeps to the Size: "+0.01" wants 24 units (at 21 it lost its "+").
static const int kPANEL_W = 760, kPANEL_H = 312;
static const int kCOLUMN_X = 386, kTOP = 6, kLINE = 12, kGROUP_GAP = 5, kLEFT_GROUPS = 2;
static const int kLABEL_W = 58, kVALUE_W = 40, kSTEP_X = 102, kSTEP_PITCH = 27, kSTEP_W = 26, kBUTTON_H = 10, kBORDER = 1;
static const int kRESET_X = 322, kRESET_W = 50;
static const int kSTATUS_Y = 250, kNOTE_Y = 263, kNOTE_W = 680;
// The bottom line: each slot's name, Save and Load, then Close.
static const int kSLOT_Y = 299, kSLOT_PITCH = 140, kSLOT_LABEL_W = 46, kSLOT_W = 40;
static const int kCLOSE_X = 690, kCLOSE_Y = kSLOT_Y, kCLOSE_W = 70;
static const int kCLOSE_CODE = -1; // the Close button's code (a step's is its press code, a Reset's its own)
static inline int SlotX(int slot, bool save) { return (slot - 1) * kSLOT_PITCH + kSLOT_LABEL_W + (save ? 0 : kSLOT_W + 2); }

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
	}
	for(int slot = 1; slot <= kSLOTS; ++slot)
	{
		out.push_back({ SlotX(slot, true), kSLOT_Y, kSLOT_W, kBUTTON_H, kSLOT_SAVE + slot });
		out.push_back({ SlotX(slot, false), kSLOT_Y, kSLOT_W, kBUTTON_H, kSLOT_LOAD + slot });
	}
	out.push_back({ kCLOSE_X, kCLOSE_Y, kCLOSE_W, kBUTTON_H, kCLOSE_CODE });
	return out;
}
// A point of the game's client area (pixels) on the panel (units), at the
// HUD's scale.
static inline void ToPanel(int px, int py, int width, int height, float scale, float &x, float &y)
{
	x = (static_cast<float>(px) - (width - kPANEL_W * scale) * 0.5f) / scale;
	y = (static_cast<float>(py) - (height - kPANEL_H * scale) * 0.5f) / scale;
}
// The button at a point of the panel, 0 for none. A click between two takes
// the nearer: the steps stand a unit apart, the rows two.
static inline int HitCode(float x, float y)
{
	for(const Box &b : Buttons())
		if(x >= b.x - 0.5f && x < b.x + b.w + 0.5f && y >= b.y - 1 && y < b.y + b.h + 1) return b.code;
	return 0;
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
