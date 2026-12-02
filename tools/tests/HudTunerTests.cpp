// The HUD layout panel without the game (T-468, HudTuner.h): its rows, the
// buttons' numbers, a step's value and the profile's VRV-hud.txt.
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include "HudTuner.h"
#include "SettingsLayoutChecks.h"

using namespace vrv::hudtune;
static int checks;
static void Check(bool ok, const char *label) { ++checks; if(!ok) { std::fprintf(stderr, "FAIL: %s\n", label); std::exit(1); } }

int main(int argc, char **argv)
{
	// Test-HudTuner.ps1: the buttons where the DLL looks for them, to match
	// against the panel's file.
	if(argc > 1 && !std::strcmp(argv[1], "boxes"))
	{
		for(const Box &b : Buttons()) std::printf("%d %d %d %d %d\n", b.code, b.x, b.y, b.w, b.h);
		return 0;
	}
	// The rows: each variable once, a range, a group's rows together.
	for(int i = 0; i < kROW_COUNT; ++i)
	{
		const Row &r = kROWS[i];
		Check(!std::strncmp(r.var, "gameprefs.", 10) && r.low < r.high, "a row is a gameprefs variable with a range");
		for(int k = 0; k < i; ++k) Check(std::strcmp(r.var, kROWS[k].var) != 0, "each variable is one row");
		if(i > 0 && !SameGroup(i, i - 1))
			for(int k = 0; k < i - 1; ++k) Check(!SameGroup(i, k), "a group's rows stand together");
		const bool whole = std::strstr(r.label, "Width") == r.label || std::strstr(r.label, "Height") == r.label || !std::strcmp(r.label, "Red") ||
			!std::strcmp(r.label, "Green") || !std::strcmp(r.label, "Blue");
		Check(r.integer == (whole && !std::strstr(r.label, "mult")), "the game's integer variables are the sizes and colours (docs/iface/CATALOGUE.md)");
		Check(RowOf(r.var) == i, "a variable finds its row");
	}
	Check(kROW_COUNT == 31 && RowOf("gameprefs.Nothing") < 0, "31 rows, and no row for another name");
	// The buttons' numbers.
	for(int i = 0; i < kROW_COUNT; ++i)
		for(int s = 0; s < kSTEP_COUNT; ++s)
		{
			int row = -1, step = -1;
			const bool fits = StepFits(kROWS[i], s);
			Check(Decode(PressCode(i, s), row, step) == fits && (!fits || (row == i && step == s)), "a button's number gives its row and step back");
		}
	int row = 0, step = 0;
	Check(!Decode(0, row, step) && !Decode(kROW_COUNT * kSTEP_COUNT + 1, row, step) && !Decode(kRESET_BASE, row, step), "other numbers are no step");
	Check(kRESET_BASE > kROW_COUNT * kSTEP_COUNT, "a Reset's number is no step's");
	// A step's value.
	const Row &mult = kROWS[RowOf("gameprefs.TargetViewWidthMult")];
	float v = 0.25f;
	for(int k = 0; k < 10; ++k) v = Stepped(mult, v, 5);
	Check(std::fabs(v - 0.35f) < 1e-6f, "ten steps of +0.01 add 0.1 exactly (to the hundredth)");
	Check(Stepped(mult, 0.25f, 9) == 1.0f && Stepped(mult, 0.25f, 0) == 0.01f, "a mult stays inside its range");
	const Row &width = kROWS[RowOf("gameprefs.Play_MapRadarWidth")];
	Check(Stepped(width, 128.0f, 7) == 129.0f && Stepped(width, 128.0f, 9) == 228.0f && Stepped(width, 20.0f, 0) == 16.0f && Stepped(width, 2000.0f, 9) == 2048.0f,
		"a size moves by whole steps inside its range");
	const Row &diff = kROWS[RowOf("gameprefs.TargetViewXDiff")];
	Check(std::fabs(Stepped(diff, -10.0f, 3) - -10.1f) < 1e-4f && Stepped(diff, -10.0f, 0) == -110.0f, "a diff takes every step, below zero too");
	// The profile's file.
	Values mine;
	mine["gameprefs.Play_MapRadarWidth"] = 228.0f;
	mine["gameprefs.TargetViewXDiff"] = -10.1f;
	const std::string text = Text(mine);
	Check(text == "VRV-hud 1\ngameprefs.Play_MapRadarWidth 228\ngameprefs.TargetViewXDiff -10.10\n", "the file: a first line, then a variable and its value a line");
	Values back;
	Check(Parse(text, back) && back.size() == 2 && back["gameprefs.Play_MapRadarWidth"] == 228.0f && std::fabs(back["gameprefs.TargetViewXDiff"] - -10.1f) < 1e-4f,
		"the file reads back");
	Check(Parse("VRV-hud 1\r\ngameprefs.Play_MapRadarWidth 300\r\ngameprefs.Other 5\r\ngameprefs.TargetViewWidthMult 7\r\nbroken\r\n", back) && back.size() == 1 &&
		back["gameprefs.Play_MapRadarWidth"] == 300.0f, "unknown names, values out of range and broken lines are left out");
	Check(!Parse("VRV-preferences 1\n", back) && back.empty() && !Parse("", back), "another file is not read");
	// The panel's keys: picking a button with the arrows.
	for(int i = 0; i < kROW_COUNT; ++i)
	{
		Check(GroupFirst(i) <= i && SameGroup(GroupFirst(i), i) && (GroupFirst(i) == 0 || !SameGroup(GroupFirst(i) - 1, i)), "a row's group starts at its first row");
		for(int s = 0; s < kSTEP_COUNT; ++s)
		{
			const int fit = FitStep(kROWS[i], s);
			Check(StepFits(kROWS[i], fit) && (kSTEPS[fit] < 0.0f) == (kSTEPS[s] < 0.0f) && (StepFits(kROWS[i], s) ? fit == s : std::fabs(kSTEPS[fit]) == 1.0f),
				"a step a row lacks becomes its nearest one on the same side");
		}
	}
	const int cockpitHeight = RowOf("gameprefs.Play_CockpitRadarHeight"), cockpitX = RowOf("gameprefs.Play_CockpitRadarXMult");
	row = 0; step = 7;
	for(int k = 0; k < cockpitHeight; ++k) Pick(row, step, 1, 0);
	Check(row == cockpitHeight && step == 7, "Down moves a row, the step stays");
	Pick(row, step, 0, 1);
	Check(row == cockpitHeight && step == 8, "Right moves a step");
	Pick(row, step, 0, -1);
	Pick(row, step, 0, -1);
	Check(step == 2, "Left over an integer row's fractions goes from +1 to -1");
	Pick(row, step, 0, -1); Pick(row, step, 0, -1); Pick(row, step, 0, -1);
	Check(step == 0, "the steps stop at -100");
	Pick(row, step, 0, 1); Pick(row, step, 0, 1);
	Check(step == 2, "Right from -100 comes back to -1");
	Pick(row, step, 0, 1);
	Check(step == 7, "an integer row's -1 is next to its +1");
	step = 5; row = cockpitX; Pick(row, step, -1, 0);
	Check(row == cockpitHeight && step == 7, "onto an integer row a fraction becomes the whole step on its side");
	row = 0; Pick(row, step, -1, 0);
	Check(row == kLINE_COUNT - 1, "Up from the first line wraps to the last");
	Pick(row, step, 1, 0);
	Check(row == 0, "Down from the last row wraps to the first");
	step = 9; Pick(row, step, 0, 1);
	Check(step == 9, "the steps stop at +100");
	// The cursor's clicks: the owner's window (1914 x 1055 at HUD scale 2) and
	// the cockpit radar's +10 height, measured on a screenshot at 860 485 of
	// the client area with the panel 290 high (312 now: 11 units, 22 pixels up).
	const std::vector<Box> boxes = Buttons();
	for(const auto &b:boxes) {
		int r=0,s=0;
		if(Decode(b.code,r,s)) {
			char label[32];snprintf(label,sizeof(label),"%+g",kSTEPS[s]);
			CheckTinyText(label,b.w-2*kBORDER,b.h-2*kBORDER,Check);
			if(s==0)Check(HelpRowAt(static_cast<float>(b.x-kSTEP_X+2),static_cast<float>(b.y+2))==RowLine(r),"every layout row can be selected for help without pressing a value");
		}
	}
	for(const auto &r:kROWS) {Check(*HelpOf(r)!=0,"every layout setting has semantic help");CheckTinyText(r.label,kLABEL_W,12,Check);}
	Check(static_cast<int>(boxes.size()) == 1 + 5 + 31 * 10 - 9 * 4 + 2 * kSLOTS + kSTYLE_COUNT + kPAGES + 1,
		"layout steps, resets, slots, styles, page tabs, Close and the mode hotkey guide each have a button");
	// The pages' tabs (T-494): two rows left of Close, each its page's code, none another button's.
	for(int page = 0; page < kPAGES; ++page)
	{
		int tabRow = 0, tabStep = 0;
		bool tabSave = false;
		Check(TabOf(kTAB_BASE + page) == page && !Decode(kTAB_BASE + page, tabRow, tabStep) && !SlotOf(kTAB_BASE + page, tabSave) &&
			StyleOfCode(kTAB_BASE + page) < 0, "a tab's code names its page and nothing else");
		Check(HitCode(TabX(page) + 2.0f, TabY(page) + 5.0f) == kTAB_BASE + page, "a tab is where the panel shows it");
		CheckTinyText(kPAGE_LABELS[page], kTAB_W - 2 * kBORDER, kBUTTON_H - 2 * kBORDER, Check);
	}
	Check(kSLOT_Y + kBUTTON_H < kTAB_TOP_Y && kTAB_TOP_Y + kBUTTON_H < kTAB_Y &&
		TabX(kTABS_PER_ROW - 1) + kTAB_W < kCLOSE_X && TabOf(kTAB_BASE + kPAGES) < 0 && TabOf(kSLOT_LOAD + 1) < 0,
		"the two tab rows sit below the saved layouts and left of Close without overlap");
	for(const Box &b : boxes)
	{
		Check(b.x >= 0 && b.y >= 0 && b.x + b.w <= kPANEL_W && b.y + b.h <= kPANEL_H, "a button lies inside the panel");
		Check(HitCode(b.x + b.w * 0.5f, b.y + b.h * 0.5f) == b.code, "a click in a button's middle is that button");
	}
	float px = 0.0f, py = 0.0f;
	ToPanel(845, 399, 1914, 1055, 2.0f, true, px, py);
	Check(HitCode(px, py) == PressCode(RowOf("gameprefs.Play_CockpitRadarHeight"), 8), "a click on the screen finds its button");
	// The layouts kept aside (T-475): a slot's Save and Load on the bottom
	// line, each its own code, none another button's.
	for(int slot = 1; slot <= kSLOTS; ++slot)
	{
		bool save = false;
		Check(SlotOf(kSLOT_SAVE + slot, save) == slot && save && SlotOf(kSLOT_LOAD + slot, save) == slot && !save, "a slot's codes name it");
		int slotRow = 0, slotStep = 0;
		Check(!Decode(kSLOT_SAVE + slot, slotRow, slotStep) && !Decode(kSLOT_LOAD + slot, slotRow, slotStep), "a slot's code is no step");
		Check(HitCode(SlotX(slot, true) + 1.0f, kSLOT_Y + 5.0f) == kSLOT_SAVE + slot && HitCode(SlotX(slot, false) + 1.0f, kSLOT_Y + 5.0f) == kSLOT_LOAD + slot,
			"Save and Load are where the panel shows them");
	}
	bool save = true;
	Check(SlotOf(kSLOT_SAVE, save) == 0 && SlotOf(kSLOT_LOAD + kSLOTS + 1, save) == 0 && SlotOf(kRESET_BASE, save) == 0 && SlotOf(1, save) == 0, "other codes are no slot's");
	Check(SlotX(kSLOTS, false) + kSLOT_W < kCLOSE_X && HitCode(kCLOSE_X + 1.0f, kCLOSE_Y + 5.0f) == kCLOSE_CODE, "Close is on its own navigation row");
	ToPanel(957, 527, 1914, 1055, 2.0f, true, px, py);
	Check(std::fabs(px - kPANEL_W / 2.0f) < 1.0f && std::fabs(py - (kPANEL_H / 2.0f - kTITLE_U / 2.0f)) < 1.0f, "the window's middle is the panel's, half a title above the client's");
	// The Esc menu's own geometry (owner screenshot 21.02.39, 1914 x 1055,
	// HUD scale 2.0): a click on the drawn Tac tab is the Tac tab, and the
	// drawn first row of that page is the row's own button.
	// Two-row tabs (10 per row, pitch 73): Tac (page 16) sits at row 1, col 6 under the 1914 x 1055 menu mapping.
	ToPanel(1097, 982, 1914, 1055, 2.0f, true, px, py);
	Check(HitCode(px, py) == kTAB_BASE + 16, "a click on the drawn Tac tab in the Esc menu finds it");
	ToPanel(1097, 982, 1914, 1055, 2.0f, false, px, py);
	Check(HitCode(px, py) != kTAB_BASE + 16, "the same click at the HUD scale is not the Esc menu's");
	ToPanel(62, 147, 1914, 1055, 2.0f, true, px, py);
	Check(std::fabs(px) < 4.0f && std::fabs(py - vrv::gameprefs::kTOP) < 2.0f, "the drawn first settings row is the panel's (0, its kTOP)");
	Check(HitCode(-1.0f, 50.0f) == 0 && HitCode(kSTEP_X - 2.5f, kTOP + kLINE + 2.0f) == 0, "outside the buttons nothing");
	// The frames the game draws keep apart (the border is outside a Size, the
	// box is the frame), and a click between two takes the nearer.
	Check(kSTEP_W + 1 <= kSTEP_PITCH && kBUTTON_H + 1 <= kLINE && kSLOT_W + 1 <= SlotX(1, false) - SlotX(1, true), "the steps, rows and a slot's two buttons stand apart");
	Check(kBUTTON_H > 2 * kBORDER && kSTEP_W - 2 * kBORDER >= 24, "a step's Size holds its text, \"+0.01\"");
	Check(HitCode(kSTEP_X + 8 * kSTEP_PITCH + kSTEP_W + 0.25f, kTOP + kLINE + 2.0f) == PressCode(0, 8)
		&& HitCode(kSTEP_X + 9 * kSTEP_PITCH - 0.25f, kTOP + kLINE + 2.0f) == PressCode(0, 9), "a click between two steps takes the nearer");
	// The cockpit radar's styles (T-500): a line under its Blue row, a style
	// a column, each its own code; Standard is the game's own.
	Check(kSTYLE_COUNT >= 2 && kSTYLE_COUNT <= kSTEP_COUNT && kSTYLE_BASE > kSLOT_LOAD + kSLOTS, "the styles fit the columns, their codes past the slots'");
	Check(!std::strcmp(kSTYLES[0].name, "Standard") && kSTYLES[0].r == 0 && kSTYLES[0].g == 120 && kSTYLES[0].b == 255 && !kSTYLES[0].rim,
		"Standard is the game's colours (GamePrefs.ini) and its rim");
	for(int i = 0; i < kSTYLE_COUNT; ++i)
	{
		const Style &st = kSTYLES[i];
		Check(std::strlen(st.label) <= 4 && st.r >= 0 && st.r <= 255 && st.g >= 0 && st.g <= 255 && st.b >= 0 && st.b <= 255, "a style's label fits its button (four letters: Amber lost its A and r in play), its colours the rows' range");
		Check(StyleOf(st.r, st.g, st.b) == i && StyleOfCode(kSTYLE_BASE + i) == i, "a style's colours and code name it");
		Check(i == 0 || (st.rim && !std::strncmp(st.rim, "vrv_radar_", 10) && std::strstr(st.rim, ".dds")), "every other style has a rim of its own");
		for(int k = 0; k < i; ++k) Check(std::strcmp(st.name, kSTYLES[k].name) != 0 && StyleOf(kSTYLES[k].r, kSTYLES[k].g, kSTYLES[k].b) != i, "each style once");
	}
	Check(StyleOf(1, 2, 3) == -1 && StyleOfCode(kSTYLE_BASE - 1) == -1 && StyleOfCode(kSTYLE_BASE + kSTYLE_COUNT) == -1 && StyleOfCode(PressCode(0, 0)) == -1,
		"other colours and codes are no style");
	for(const char *var : kSTYLE_COLOURS) Check(RowOf(var) >= 0 && kROWS[RowOf(var)].integer && SameGroup(RowOf(var), RowOf(kSTYLE_COLOURS[0])), "a style sets the cockpit radar's colour rows");
	Check(StyleLine() == RowOf(kSTYLE_COLOURS[2]) + 1 && LineRow(StyleLine()) == -1, "the styles' line stands under Blue");
	for(int i = 0; i < kROW_COUNT; ++i) Check(LineRow(RowLine(i)) == i && RowLine(i) != StyleLine(), "a row's line gives the row back");
	for(int s = 0; s < kSTEP_COUNT; ++s)
		Check(CellFits(StyleLine(), s) == (s < kSTYLE_COUNT) && (!CellFits(StyleLine(), s) || CellCode(StyleLine(), s) == kSTYLE_BASE + s), "a style a column");
	row = StyleLine() - 1; step = 9;
	Pick(row, step, 1, 0);
	Check(row == StyleLine() && step == kSTYLE_COUNT - 1, "Down from Blue's +100 is the last style");
	Pick(row, step, 0, 1);
	Check(step == kSTYLE_COUNT - 1, "Right stops at the last style");
	Pick(row, step, 0, -1);
	Check(step == kSTYLE_COUNT - 2, "Left picks the style before");
	Pick(row, step, 1, 0);
	Check(LineRow(row) == RowOf("gameprefs.TargetViewWidthMult"), "Down from the styles is the next group's first row");
	for(const Box &b : boxes)
		if(StyleOfCode(b.code) >= 0)
			for(const Box &blue : boxes)
				if(blue.code == PressCode(RowOf(kSTYLE_COLOURS[2]), 7)) Check(b.y == blue.y + kLINE && b.x == kSTEP_X + kSTEP_PITCH * StyleOfCode(b.code), "a style's button under Blue's, in its column");

	// A held key: once, then after the delay again and again.
	int held = 0, fired = 0;
	for(int t = 0; t < kREPEAT_DELAY; ++t) fired += Repeats(true, held) ? 1 : 0;
	Check(fired == 1, "a key acts once at its press");
	for(int t = 0; t < kREPEAT_EVERY * 4; ++t) fired += Repeats(true, held) ? 1 : 0;
	Check(fired == 5, "held past the delay it acts every few ticks");
	Check(!Repeats(false, held) && held == 0 && Repeats(true, held), "let go, the next press acts at once");
	std::printf("PASS: %d HUD layout checks\n", checks);
	return 0;
}
