// Test builds only (VRV_TEST_HOOKS): the HUD layout panel (T-468) in the
// real game, from the UI timer.
//
// hudpanel, in play on a sandbox map: logs every row of HudTuner.h and
// targets the nearest enemy (a neutral tank ahead without one: its camera
// view shows); the driver moves the mouse with no panel (the craft turns),
// presses Ctrl+. (the panel opens); the probe presses the panel's +100 of
// the cockpit radar's width and of the target view's x diff and +0.1 of its
// width the way its buttons do (the press variable); the driver presses the
// panel's keys (Down x7, Right, Enter: the cockpit radar's height +10, then
// Backspace: its group reset), moves the mouse (the craft keeps its
// heading, the panel's cursor moves), clicks the cockpit radar's +10 height
// and Close (the panel hides), Ctrl+. again, opens and shuts the Esc menu
// (the panel steps aside and comes back) and Ctrl+. hides it. Screenshots
// after each; VRV-hud.txt is logged at the end.
//
// hudcursor: what the Esc menu's pause gives the panel (seen 28.10.2026: the
// game's cursor and its clicks, but no HUD drawn, so no change to watch).
// hudbars: the target's bars after the target view moved, and the layouts
// kept aside (BarsProbe).
// hudkeys: the Esc menu's Hotkeys page opens and goes back (KeysProbe).
// hudstyle, hudstyle2: the cockpit radar's styles (StyleProbe, T-500).
// hudprefs: the settings pages, the HUD's colours in the restarted mission
// (PrefsProbe, T-494).
#ifdef VRV_TEST_HOOKS
#include <ScriptUtils.h>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <string>
#include "AnnouncerHost.h"
#include "GamePrefs.h"
#include "GamePrefsHost.h"
#include "HudTuner.h"
#include "HudTunerHost.h"
#include "KillfeedHost.h"
#include "ProfilePath.h"
#include "VrvLog.h"
#include "WorkshopBootstrap.h"

namespace {

void Signal(const char *name)
{
	char dir[512] = "";
	size_t size = 0;
	if(getenv_s(&size, dir, sizeof(dir), "VRV_SIGNAL_DIR") != 0 || !dir[0]) return;
	std::ofstream(std::string(dir) + "\\" + name + ".txt") << name;
}

float Value(const vrv::hudtune::Row &r) { return r.integer ? static_cast<float>(IFace_GetInteger(r.var)) : IFace_GetFloat(r.var); }

void LogRows(const char *phase)
{
	using namespace vrv::hudtune;
	std::string line;
	char one[96];
	for(const Row &r : kROWS)
	{
		snprintf(one, sizeof(one), "%s %s %.2f; ", r.group, r.label, Value(r));
		line += one;
	}
	VrvLog("TEST hudpanel %s: panel %s; %s", phase, IFace_IsActive(kWINDOW + 1) ? "shown" : "hidden", line.c_str());
}

void LogStatus(const char *phase)
{
	char status[160] = "";
	IFace_GetString(vrv::hudtune::kSTATUS_VAR, status, sizeof(status));
	VrvLog("TEST hudpanel %s: status '%s', cell %d, panel %s, Esc menu %s", phase, status, IFace_GetInteger(vrv::hudtune::kCELL_VAR),
		IFace_IsActive(vrv::hudtune::kWINDOW + 1) ? "shown" : "hidden", IFace_GetInteger("options.entered") ? "open" : "shut");
}

// The nearest enemy as the player's target, else a neutral tank 60 m ahead:
// a target whose camera view and bars show.
void TargetAhead()
{
	Handle target = GetNearestEnemy(GetPlayerHandle());
	if(!target)
	{
		Matrix m;
		GetPosition(GetPlayerHandle(), m);
		m.posit.x += m.front.x * 60.0f;
		m.posit.z += m.front.z * 60.0f;
		m.posit.y = TerrainFindFloor(m.posit.x, m.posit.z) + 1.0f;
		target = BuildObject("ivtank", 0, m);
	}
	char odf[64] = "none";
	if(target)
	{
		SetUserTarget(target);
		GetObjInfo(target, Get_ODF, odf);
	}
	VrvLog("TEST hud: target %s", odf);
}

// The player's craft's heading, degrees.
float Heading()
{
	Matrix m;
	GetPosition(GetPlayerHandle(), m);
	return std::atan2(m.front.x, m.front.z) * 57.2958f;
}

void CursorProbe()
{
	static int s_Ticks = 0, s_Step = 0;
	++s_Ticks;
	auto state = [](const char *phase) {
		// (options.pauseentered is no integer: reading it as one ends the game.)
		VrvLog("TEST hudcursor %s: entered %d, EscapePlay %d, StatusPanel %d, time %.2f", phase, IFace_GetInteger("options.entered"),
			IFace_IsActive("EscapePlay") ? 1 : 0, IFace_IsActive("StatusPanel") ? 1 : 0, GetTime());
	};
	// The Esc menu's pause: its own panel away, the HUD and the layout panel
	// in, then a click on the cockpit radar's +10 height.
	if(s_Step == 0 && s_Ticks > 400) { state("start"); Signal("shot-c0"); Signal("esc"); s_Step = 1; }
	else if(s_Step == 1 && s_Ticks > 470)
	{
		state("esc");
		IFace_Deactivate("EscapePanel");
		IFace_Activate("StatusPanel");
		IFace_Exec("vrv_hud_tuner.cfg");
		IFace_Activate(vrv::hudtune::kWINDOW);
		s_Step = 2;
	}
	else if(s_Step == 2 && s_Ticks > 520) { state("panel in"); Signal("shot-c1"); Signal("click"); s_Step = 3; }
	else if(s_Step == 3 && s_Ticks > 660)
	{
		state("clicked");
		VrvLog("TEST hudcursor: press %d, cell %d", IFace_GetInteger(vrv::hudtune::kPRESS_VAR), IFace_GetInteger(vrv::hudtune::kCELL_VAR));
		Signal("shot-c2");
		IFace_Deactivate(vrv::hudtune::kWINDOW);
		Signal("esc2");
		s_Step = 4;
	}
	else if(s_Step == 4 && s_Ticks > 760) { state("end"); Signal("shot-c3"); Signal("done"); s_Step = 99; }
}

void PanelProbe()
{
	using namespace vrv::hudtune;
	static int s_Ticks = 0, s_Step = 0;
	static float s_Heading = 0.0f;
	++s_Ticks;
	// Each step: when (UI ticks of 30 ms) and what.
	switch(s_Step)
	{
	case 0:
		if(s_Ticks < 400) return;
		TargetAhead();
		LogRows("start");
		s_Heading = Heading();
		Signal("shot-start");
		Signal("mousemove1");
		break;
	case 1:
		if(s_Ticks < 470) return;
		VrvLog("TEST hudpanel: the mouse with no panel: heading %.1f -> %.1f", s_Heading, Heading());
		Signal("ctrlperiod1");
		break;
	case 2:
		if(s_Ticks < 530) return;
		LogRows("Ctrl+.");
		Signal("shot-panel");
		if(IFace_IsActive(kWINDOW + 1)) IFace_SetInteger(kPRESS_VAR, PressCode(RowOf("gameprefs.Play_CockpitRadarWidth"), 9));
		break;
	case 3:
		if(s_Ticks < 540) return;
		if(IFace_IsActive(kWINDOW + 1)) IFace_SetInteger(kPRESS_VAR, PressCode(RowOf("gameprefs.TargetViewXDiff"), 0));
		break;
	case 4:
		if(s_Ticks < 550) return;
		if(IFace_IsActive(kWINDOW + 1)) IFace_SetInteger(kPRESS_VAR, PressCode(RowOf("gameprefs.TargetViewWidthMult"), 6));
		break;
	case 5:
		if(s_Ticks < 590) return;
		LogRows("pressed");
		LogStatus("pressed");
		Signal("shot-pressed");
		// The keys: from the first row's +1 seven rows down (the cockpit
		// radar's height), one step right (+10), Enter.
		for(int k = 1; k <= 7; ++k)
		{
			char name[16];
			snprintf(name, sizeof(name), "k%02d-down", k);
			Signal(name);
		}
		Signal("k08-right");
		Signal("k09-enter");
		break;
	case 6:
		if(s_Ticks < 790) return;
		LogRows("keys");
		LogStatus("keys");
		Signal("shot-keys");
		Signal("k10-back");
		break;
	case 7:
		if(s_Ticks < 860) return;
		LogRows("Backspace");
		LogStatus("Backspace");
		s_Heading = Heading();
		Signal("mousemove2");
		break;
	case 8:
		if(s_Ticks < 930) return;
		VrvLog("TEST hudpanel: the mouse with the panel: heading %.1f -> %.1f", s_Heading, Heading());
		Signal("shot-cursor");
		// The cockpit radar's +10 height on the owner's screen (HudTunerTests.cpp).
		Signal("clickat-863-485");
		break;
	case 9:
		if(s_Ticks < 1000) return;
		LogRows("clicked");
		LogStatus("clicked");
		Signal("shot-clicked");
		Signal("clickat-1650-846"); // Close
		break;
	case 10:
		if(s_Ticks < 1070) return;
		LogStatus("Close");
		Signal("shot-closed");
		Signal("ctrlperiod2");
		break;
	case 11:
		if(s_Ticks < 1130) return;
		LogStatus("Ctrl+. again");
		Signal("esc");
		break;
	case 12:
		if(s_Ticks < 1230) return;
		LogStatus("Esc");
		Signal("shot-esc");
		break;
	case 13:
		if(s_Ticks < 1310) return;
		Signal("esc2");
		break;
	case 14:
		if(s_Ticks < 1390) return;
		LogStatus("Esc again");
		Signal("shot-after-esc");
		Signal("ctrlperiod3");
		break;
	case 15:
		if(s_Ticks < 1470) return;
		{
			LogRows("Ctrl+. to hide");
			std::ifstream in(std::filesystem::path(vrv::profile::Folder()) / L"VRV-hud.txt", std::ios::binary);
			std::string text((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
			for(char &c : text) if(c == '\n') c = '|';
			VrvLog("TEST hudpanel: VRV-hud.txt '%s'", text.c_str());
		}
		Signal("shot-end");
		Signal("done");
		break;
	default:
		return;
	}
	++s_Step;
}

// hudmouse: does the mouse still steer the craft while the panel's cursor is
// on? The heading every 1.5 s, the mouse 100 pixels right and back, without
// the panel and with it (the turn rate, not the heading: the game's mouse is
// a stick that keeps its deflection).
void MouseProbe()
{
	static int s_Ticks = 0, s_Step = 0;
	++s_Ticks;
	static const char *const kSIGNALS[] = { "mouseright1", "mouseleft1", nullptr, "ctrlperiod1", nullptr, "mouseright2", "mouseleft2", nullptr, "ctrlperiod2", "done" };
	const int count = static_cast<int>(sizeof(kSIGNALS) / sizeof(kSIGNALS[0]));
	if(s_Step > 0 && s_Step <= count && s_Ticks == 400 + 50 * (s_Step - 1) + 25)
	{
		const VehicleControls c = GetControls(GetPlayerHandle());
		VrvLog("TEST hudmouse %d+: heading %.1f, steer %.3f, pitch %.3f", s_Step - 1, Heading(), c.steer, c.pitch);
	}
	if(s_Step >= count || s_Ticks < 400 + 50 * s_Step) return;
	const VehicleControls c = GetControls(GetPlayerHandle());
	VrvLog("TEST hudmouse %d: heading %.1f, steer %.3f, pitch %.3f, panel %s", s_Step, Heading(), c.steer, c.pitch,
		IFace_IsActive(vrv::hudtune::kWINDOW + 1) ? "shown" : "hidden");
	if(kSIGNALS[s_Step]) Signal(kSIGNALS[s_Step]);
	++s_Step;
}

// hudbars (T-474, T-475): the panel moves the target view (X mult -0.3, Y
// mult +0.1) and the target's bars follow it in the same mission; layout 1
// keeps that, the target view's Reset takes view and bars back, layout 1
// brings them out again, an empty layout 2 says so, and a last Reset leaves
// the player's view as it was. Screenshots with the panel hidden.
void BarsProbe()
{
	using namespace vrv::hudtune;
	static int s_Ticks = 0, s_Step = 0;
	++s_Ticks;
	const int xMult = RowOf("gameprefs.TargetViewXMult"), yMult = RowOf("gameprefs.TargetViewYMult");
	const int reset = kRESET_BASE + GroupFirst(xMult);
	auto press = [](int code) { IFace_SetInteger(kPRESS_VAR, code); };
	auto bars = [](const char *phase) {
		int generation = 0;
		const char *root = TargetHudRoot(&generation);
		VrvLog("TEST hudbars %s: view %.2f %.2f, bars %s (generation %d, %s), panel %s", phase, IFace_GetFloat("gameprefs.TargetViewXMult"),
			IFace_GetFloat("gameprefs.TargetViewYMult"), root, generation, IFace_IsActive(root) ? "shown" : "hidden",
			IFace_IsActive(kWINDOW + 1) ? "shown" : "hidden");
	};
	struct Step { int at; int what; };
	// what: 1 target and Ctrl+., 2..4 X mult -0.1, 5 Y mult +0.1, 6 Ctrl+.,
	// 7 screenshot, 8 Ctrl+., 9 Save 1, 10 Reset, 11 Ctrl+., 12 screenshot,
	// 13 Ctrl+., 14 Load 1, 15 Ctrl+., 16 screenshot, 17 Load 2, 18 Reset,
	// 19 the end.
	static const Step kSTEPS_AT[] = { { 400, 1 }, { 470, 2 }, { 475, 3 }, { 480, 4 }, { 485, 5 }, { 540, 6 }, { 600, 7 }, { 620, 8 }, { 660, 9 },
		{ 670, 10 }, { 720, 11 }, { 780, 12 }, { 800, 13 }, { 840, 14 }, { 890, 15 }, { 950, 16 }, { 960, 17 }, { 975, 18 }, { 1040, 19 } };
	if(s_Step >= static_cast<int>(sizeof(kSTEPS_AT) / sizeof(kSTEPS_AT[0])) || s_Ticks < kSTEPS_AT[s_Step].at) return;
	char status[160] = "";
	switch(kSTEPS_AT[s_Step].what)
	{
	case 1: TargetAhead(); bars("start"); Signal("shot-bars0"); Signal("ctrlperiod1"); break;
	case 2: case 3: case 4: press(PressCode(xMult, 3)); break;
	case 5: press(PressCode(yMult, 6)); break;
	case 6: bars("moved"); Signal("ctrlperiod2"); break;
	case 7: bars("moved, panel hidden"); Signal("shot-bars1"); break;
	case 8: Signal("ctrlperiod3"); break;
	case 9: press(kSLOT_SAVE + 1); break;
	case 10: press(reset); break;
	case 11: bars("reset"); Signal("ctrlperiod4"); break;
	case 12: bars("reset, panel hidden"); Signal("shot-bars2"); break;
	case 13: Signal("ctrlperiod5"); break;
	case 14: press(kSLOT_LOAD + 1); break;
	case 15: IFace_GetString(kSTATUS_VAR, status, sizeof(status)); VrvLog("TEST hudbars load 1: status '%s'", status); bars("layout 1"); Signal("ctrlperiod6"); break;
	case 16: bars("layout 1, panel hidden"); Signal("shot-bars3"); break;
	case 17: press(kSLOT_LOAD + 2); break;
	case 18: IFace_GetString(kSTATUS_VAR, status, sizeof(status)); VrvLog("TEST hudbars load 2: status '%s'", status); press(reset); break;
	case 19: bars("end"); Signal("shot-bars4"); Signal("done"); break;
	}
	++s_Step;
}

// hudkeys (T-480): the Esc menu's Hotkeys page. The driver opens the menu,
// the page's own command shows the page (as Hotkeys >> does), its Back
// command the Play page again, and the driver shuts the menu. Which pages
// are up is logged at each step, with a screenshot.
void KeysProbe()
{
	static int s_Ticks = 0, s_Step = 0;
	++s_Ticks;
	auto pages = [](const char *phase) {
		VrvLog("TEST hudkeys %s: entered %d, EscapePlay %d, aces %d, keys %d, key row %d, orders %d", phase, IFace_GetInteger("options.entered"),
			IFace_IsActive("EscapePlay") ? 1 : 0, IFace_IsActive("VrvEscapeAces") ? 1 : 0, IFace_IsActive("VrvEscapeKeys") ? 1 : 0,
			IFace_IsActive("VrvEscapeKeys.Keys.Key1") ? 1 : 0, IFace_IsActive("VrvEscapeOrders") ? 1 : 0);
	};
	if(s_Step == 0 && s_Ticks > 400) { pages("start"); Signal("esc"); s_Step = 1; }
	else if(s_Step == 1 && s_Ticks > 480) { pages("menu"); Signal("shot-k0"); IFace_ConsoleCmd("script.vrv.escape.openkeys"); s_Step = 2; }
	else if(s_Step == 2 && s_Ticks > 540) { pages("hotkeys"); Signal("shot-k1"); s_Step = 3; }
	else if(s_Step == 3 && s_Ticks > 620) { IFace_ConsoleCmd("script.vrv.escape.opengame"); s_Step = 4; }
	else if(s_Step == 4 && s_Ticks > 660) { pages("back"); Signal("shot-k2"); Signal("esc2"); s_Step = 5; }
	else if(s_Step == 5 && s_Ticks > 760) { pages("end"); Signal("done"); s_Step = 99; }
}

// hudstyle (T-500): the cockpit radar's styles. The driver opens the panel
// (Ctrl+.: its Style line in the screenshot), the probe hides it and presses
// Amber, Grey and BZ1 the way their buttons do (hudstyle2: Standard), a
// screenshot after each: the radar's lines change at once, its rim stays
// until the next start. VRV.log has the colours and VRV's rim in the
// profile's addon.
void StyleProbe(const char *which)
{
	using namespace vrv::hudtune;
	static int s_Ticks = 0, s_Step = 0;
	++s_Ticks;
	auto state = [](const char *phase) {
		std::error_code error;
		const std::filesystem::path rim = std::filesystem::path(vrv::profile::Folder()) / L"addon" / kRIM_FOLDER / kRIM_FILE;
		const bool there = std::filesystem::exists(rim, error);
		VrvLog("TEST hudstyle %s: colour %d %d %d, rim %s (%d bytes)", phase, IFace_GetInteger(kSTYLE_COLOURS[0]), IFace_GetInteger(kSTYLE_COLOURS[1]),
			IFace_GetInteger(kSTYLE_COLOURS[2]), there ? "VRV's" : "the game's", there ? static_cast<int>(std::filesystem::file_size(rim, error)) : 0);
	};
	static const int kFIRST[] = { 3, 1, 2 }, kSECOND[] = { 0 };
	const bool second = !strcmp(which, "hudstyle2");
	const int *presses = second ? kSECOND : kFIRST;
	const int count = second ? 1 : 3;
	static const char *const kSHOTS[] = { "shot-s1", "shot-s2", "shot-s3" };
	if(s_Step == 0 && s_Ticks > 400) { state("start"); Signal("shot-s0"); Signal("ctrlperiod1"); s_Step = 1; s_Ticks = 0; }
	else if(s_Step == 1 && s_Ticks > 90) { Signal("shot-panel"); s_Step = 2; s_Ticks = 0; }
	else if(s_Step == 2 && s_Ticks > 30) { IFace_Deactivate(kWINDOW); s_Step = 3; s_Ticks = 0; }
	else if(s_Step >= 3 && s_Step < 3 + 2 * count && s_Ticks > 60)
	{
		const int k = (s_Step - 3) / 2;
		if((s_Step - 3) % 2 == 0) IFace_SetInteger(kPRESS_VAR, kSTYLE_BASE + presses[k]);
		else { state(kSTYLES[presses[k]].name); Signal(kSHOTS[k]); }
		++s_Step;
		s_Ticks = 0;
	}
	else if(s_Step == 3 + 2 * count && s_Ticks > 60) { Signal("done"); s_Step = 99; }
}

// hudtarget (T-504): a target, a screenshot of its view and bars with the
// HUD at hand (the driver's probe folder: Mirrored UI's), then the end.
void TargetProbe()
{
	static int s_Ticks = 0, s_Step = 0;
	++s_Ticks;
	if(s_Step == 0 && s_Ticks > 400) { TargetAhead(); s_Step = 1; s_Ticks = 0; }
	else if(s_Step == 1 && s_Ticks > 40)
	{
		int generation = 0;
		const char *root = TargetHudRoot(&generation);
		VrvLog("TEST hudtarget: view %.2f %.0f %.2f %.0f, bars %s %s", IFace_GetFloat("gameprefs.TargetViewXMult"), IFace_GetFloat("gameprefs.TargetViewXDiff"),
			IFace_GetFloat("gameprefs.TargetViewYMult"), IFace_GetFloat("gameprefs.TargetViewYDiff"), root, IFace_IsActive(root) ? "shown" : "hidden");
		Signal("shot-t1");
		s_Step = 2;
		s_Ticks = 0;
	}
	else if(s_Step == 2 && s_Ticks > 60) { Signal("done"); s_Step = 3; }
}

// hudprefs (T-494): the settings pages of Ctrl+. A tank of the player's
// team and one of team 6 ahead; Ctrl+. (the layout), a click on the HUD
// colours tab; Gold, Hue +90 and Red pressed the way their buttons do (the
// press variable), a shot after each (the preview's After); a click on the
// Teams, view tab, Teams and the view's range cut by 0.5; Page Down to
// Start-up, Show FPS on; Close clicked; the mission restarted (Enter takes
// the game's question). In the restarted mission (the mission's time went
// back): a shot of the HUD in Red, Ctrl+., the colours tab (Now is Red),
// Standard pressed again and the team colours the game's; the end.
std::string FileText(const std::filesystem::path &path)
{
	std::ifstream in(path, std::ios::binary);
	std::string text = in ? std::string((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>()) : std::string();
	for(char &c : text) if(c == '\r' || c == '\n') c = '/';
	return text;
}
void PrefsState(const char *phase)
{
	using namespace vrv::gameprefs;
	const std::filesystem::path profile(vrv::profile::Folder());
	std::error_code error;
	const std::filesystem::path colours = profile / L"Runtime" / kCOLOUR_FOLDER / L"bzgame_init.cfg";
	const bool there = std::filesystem::exists(colours, error);
	std::string local = FileText(profile / L"addon" / L"LocalPrefs.ini");
	const size_t start = local.find("Start-up");
	char status[300] = "";
	if(Shown()) IFace_GetString(kSTATUS_VAR, status, sizeof(status));
	VrvLog("TEST hudprefs %s: time %.1f, layout %s, settings %s, colours file %s (%d bytes), view x %.2f, VRV-prefs '%s', LocalPrefs start-up '%s', status '%s'",
		phase, static_cast<float>(GetTime()), IFace_IsActive(vrv::hudtune::kWINDOW + 1) ? "shown" : "hidden", Shown() ? "shown" : "hidden",
		there ? "VRV's" : "none", there ? static_cast<int>(std::filesystem::file_size(colours, error)) : 0, IFace_GetFloat("gameprefs.VisibilityMult"),
		FileText(profile / L"VRV-prefs.txt").c_str(), start == std::string::npos ? "" : local.substr(start).c_str(), status);
}
// hudradar (T-570): Ctrl+., the radar settings page, real clicks on the Airborne
// line row's Off and On. The driver (T-570/Run-Page.ps1) takes the pictures and
// copies VRV-prefs.txt with each.
void RadarPageProbe()
{
	using namespace vrv::gameprefs;
	static int s_Ticks = 0;
	++s_Ticks;
	switch(s_Ticks)
	{
	case 400: Signal("ctrlperiod1"); break;
	case 520: VrvLog("TEST hudradar: page shown %d", Show(8) ? 1 : 0); break;
	case 620: Signal("shot-1-on"); break;
	case 700: Signal("click-449-584"); break;
	case 880: Signal("shot-2-off"); break;
	case 960: Signal("click-503-584"); break;
	case 1140: Signal("shot-3-on"); break;
	case 1240: VrvLog("TEST hudradar: done"); Signal("done"); break;
	default: break;
	}
}
void PrefsProbe()
{
	using namespace vrv::gameprefs;
	static int s_Ticks = 0, s_Step = 0;
	++s_Ticks;
	char phase[64] = "";
	size_t size = 0;
	getenv_s(&size, phase, sizeof(phase), "VRV_PREFS_PHASE");
	// The restarted mission: its time went back past the restart's.
	if(s_Step < 100 && phase[0] == '2' && static_cast<float>(GetTime()) + 1.0f < static_cast<float>(atof(phase + 2))) { s_Step = 100; s_Ticks = 0; }
	const auto tank = [](int team, float side) {
		Matrix m;
		GetPosition(GetPlayerHandle(), m);
		m.posit.x += m.front.x * 40.0f + m.right.x * side;
		m.posit.z += m.front.z * 40.0f + m.right.z * side;
		m.posit.y = TerrainFindFloor(m.posit.x, m.posit.z) + 1.0f;
		BuildObject("ivtank", team, m);
	};
	struct Step { int after; void (*run)(); };
	static const Step kSTEPS[] = {
		{ 400, [] { PrefsState("start"); Signal("shot-p0"); } },
		{ 25, [] { Signal("ctrlperiod1"); } },
		{ 60, [] { PrefsState("Ctrl+."); Signal("shot-p1-layout"); } },
		{ 25, [] { Signal("clickc-1227-823"); } },
		{ 60, [] { PrefsState("colours tab"); Signal("shot-p2-colours"); } },
		{ 20, [] { if(Shown()) IFace_SetInteger(kPRESS_VAR, Code(LineOf("colour.preset"), 5)); } },
		{ 40, [] { PrefsState("Gold"); Signal("shot-p3-gold"); } },
		{ 20, [] { if(Shown()) IFace_SetInteger(kPRESS_VAR, Code(LineOf("colour.hue"), 5)); } },
		{ 40, [] { PrefsState("Hue +90"); Signal("shot-p4-hue"); } },
		{ 20, [] { if(Shown()) IFace_SetInteger(kPRESS_VAR, Code(LineOf("colour.preset"), 8)); } },
		{ 40, [] { PrefsState("Red"); Signal("shot-p5-red"); } },
		{ 25, [] { Signal("clickc-1363-823"); } },
		{ 60, [] { PrefsState("teams tab"); Signal("shot-p6-teams"); } },
		{ 20, [] { if(Shown()) IFace_SetInteger(kPRESS_VAR, Code(LineOf("teams.colours"), 3)); } },
		{ 10, [] { if(Shown()) IFace_SetInteger(kPRESS_VAR, Code(LineOf("gameprefs.VisibilityMult"), 0)); } },
		{ 10, [] { if(Shown()) IFace_SetInteger(kPRESS_VAR, Code(LineOf("gameprefs.VisibilityMult"), 0)); } },
		{ 10, [] { if(Shown()) IFace_SetInteger(kPRESS_VAR, Code(LineOf("gameprefs.VisibilityMult"), 0)); } },
		{ 10, [] { if(Shown()) IFace_SetInteger(kPRESS_VAR, Code(LineOf("gameprefs.VisibilityMult"), 0)); } },
		{ 10, [] { if(Shown()) IFace_SetInteger(kPRESS_VAR, Code(LineOf("gameprefs.VisibilityMult"), 0)); } },
		{ 60, [] { PrefsState("Teams, view x 0.5"); Signal("shot-p7-teamsview"); } },
		{ 25, [] { Signal("key-22-51"); } },
		{ 50, [] { PrefsState("Page Down"); Signal("shot-p8-startup"); } },
		{ 20, [] { if(Shown()) IFace_SetInteger(kPRESS_VAR, Code(LineOf("ShowFPS"), 1)); } },
		{ 40, [] { PrefsState("Show FPS"); Signal("shot-p9-fps"); } },
		{ 25, [] { Signal("clickc-1647-823"); } },
		{ 40, [] { PrefsState("Close"); Signal("shot-p10-closed"); } },
		{ 30, [] {
			char at[64];
			sprintf_s(at, "2:%.1f", static_cast<float>(GetTime()));
			_putenv_s("VRV_PREFS_PHASE", at);
			VrvLog("TEST hudprefs: mission.restart at %s", at);
			IFace_ConsoleCmd("mission.restart");
		} },
		{ 40, [] { Signal("shot-p11-restart"); } },
		{ 25, [] { Signal("key-0d-1c"); } },
	};
	static const Step kAFTER[] = {
		{ 300, [] { PrefsState("restarted"); Signal("shot-r0-hud"); } },
		{ 25, [] { Signal("ctrlperiod2"); } },
		// The driver takes a signal's name once: the restart's clicks get their own.
		{ 60, [] { PrefsState("restarted Ctrl+."); Signal("clickc-1227-823-r"); } },
		{ 60, [] { PrefsState("restarted colours tab"); Signal("shot-r1-colours"); } },
		{ 20, [] { if(Shown()) IFace_SetInteger(kPRESS_VAR, Code(LineOf("colour.preset"), 0)); } },
		{ 40, [] { PrefsState("Standard again"); Signal("shot-r2-standard"); } },
		{ 25, [] { Signal("clickc-1363-823-r"); } },
		{ 60, [] { if(Shown()) IFace_SetInteger(kPRESS_VAR, Code(LineOf("teams.colours"), 0)); } },
		{ 40, [] { PrefsState("team colours the game's"); Signal("shot-r3-end"); } },
		// A stream over a folder that is not there (the colour stream's when
		// the player took Runtime away): the game goes on or not.
		{ 20, [] { VrvLog("TEST hudprefs: a stream over a missing folder: %s", ExecRuntimeCfg("ConfigureFileSystem() { ConfigureStream(\"vrv_missing\") { AddDirRecurse(\"@mydocsdir\\Runtime\\NoSuchFolder\"); AddStream(\"base\"); } }") ? "run" : "not run"); } },
		{ 60, [] { VrvLog("TEST hudprefs: the game went on after the missing folder"); Signal("shot-r4-missing"); Signal("done"); } },
	};
	if(s_Step == 0 && s_Ticks == 300) { tank(GetTeamNum(GetPlayerHandle()), -12.0f); tank(6, 12.0f); }
	const bool after = s_Step >= 100;
	const int index = after ? s_Step - 100 : s_Step;
	const Step *steps = after ? kAFTER : kSTEPS;
	const int count = after ? static_cast<int>(sizeof(kAFTER) / sizeof(kAFTER[0])) : static_cast<int>(sizeof(kSTEPS) / sizeof(kSTEPS[0]));
	if(index >= count || s_Ticks < steps[index].after) return;
	steps[index].run();
	++s_Step;
	s_Ticks = 0;
}

// hudann (T-649): the Announcer's Events page (the spree group's top tier,
// then the multi-kill) and the Killfeed's Geometry page, opened as their links
// open them. Arrows and pages go through each panel's own Keyboard; the step
// buttons (T-609: to -100 and +100) through the press variable their Cmd sets. Screenshots between,
// the saved settings logged at the end.
void AnnouncerProbe()
{
	using vrv::hudtune::Keys;
	static int s_Ticks = 0, s_Step = 0;
	++s_Ticks;
	struct Step { int after; void (*run)(); };
	static const auto key = [](void (*keyboard)(const Keys &), bool Keys::*which, int times) {
		for(int n = 0; n < times; ++n) { Keys none = {}, on = {}; on.*which = true; keyboard(none); keyboard(on); keyboard(none); }
	};
	static const auto saved = [](const wchar_t *folder, const char *pick) {
		std::ifstream in(std::filesystem::path(vrv::profile::Folder()) / folder / L"settings.txt");
		std::string line, found;
		while(std::getline(in, line)) if(line.find(pick) != std::string::npos) found += line + "; ";
		VrvLog("TEST hudann: %ls settings %s", folder, found.empty() ? "(none)" : found.c_str());
	};
	static const Step kSTEPS[] = {
		{ 300, [] { vrv::announcer::Open(); VrvLog("TEST hudann: Announcer shown %d", vrv::announcer::Shown()); } },
		{ 100, [] { key(vrv::announcer::Keyboard, &Keys::pageDown, 3); key(vrv::announcer::Keyboard, &Keys::left, 1);
			key(vrv::announcer::Keyboard, &Keys::down, 1); key(vrv::announcer::Keyboard, &Keys::left, 1); key(vrv::announcer::Keyboard, &Keys::down, 2); } },
		{ 60, [] { Signal("shot-1-events-spree-top"); } },
		{ 100, [] { IFace_SetInteger("vrv.ann.press", vrv::gameprefs::EditorStepCode(3, 1)); } },
		{ 60, [] { Signal("shot-2-events-minus50"); saved(L"Announcer", "combo10.threshold"); } },
		{ 100, [] { IFace_SetInteger("vrv.ann.press", vrv::gameprefs::EditorStepCode(3, 7)); } },
		{ 60, [] { Signal("shot-2b-events-plus100"); saved(L"Announcer", "combo10.threshold"); } },
		{ 100, [] { IFace_SetInteger("vrv.ann.press", vrv::gameprefs::EditorStepCode(3, 0)); } },
		{ 60, [] { Signal("shot-2c-events-minus100"); saved(L"Announcer", "combo10.threshold"); } },
		{ 100, [] { key(vrv::announcer::Keyboard, &Keys::up, 3); key(vrv::announcer::Keyboard, &Keys::left, 1); key(vrv::announcer::Keyboard, &Keys::down, 3); } },
		{ 60, [] { Signal("shot-3-events-multikill"); } },
		{ 100, [] { key(vrv::announcer::Keyboard, &Keys::up, 3); key(vrv::announcer::Keyboard, &Keys::left, 1); key(vrv::announcer::Keyboard, &Keys::down, 1); key(vrv::announcer::Keyboard, &Keys::right, 8); } },
		{ 60, [] { Signal("shot-4-events-special"); } },
		{ 100, [] { vrv::announcer::Hide(); vrv::killfeed::Open(); VrvLog("TEST hudann: Killfeed shown %d", vrv::killfeed::Shown()); } },
		{ 100, [] { key(vrv::killfeed::Keyboard, &Keys::pageUp, 1); key(vrv::killfeed::Keyboard, &Keys::down, 5); } },
		{ 60, [] { Signal("shot-5-killfeed-geometry"); } },
		{ 100, [] { IFace_SetInteger("vrv.kf.press", vrv::gameprefs::EditorStepCode(5, 6)); } },
		{ 60, [] { Signal("shot-6-killfeed-plus50"); saved(L"Killfeed", "width="); } },
		{ 100, [] { IFace_SetInteger("vrv.kf.press", vrv::gameprefs::EditorStepCode(5, 7)); } },
		{ 60, [] { Signal("shot-7-killfeed-plus100"); saved(L"Killfeed", "width="); } },
		{ 100, [] { vrv::killfeed::Hide(); Signal("done"); } },
	};
	const int count = static_cast<int>(sizeof(kSTEPS) / sizeof(kSTEPS[0]));
	if(s_Step >= count || s_Ticks < kSTEPS[s_Step].after) return;
	kSTEPS[s_Step++].run();
	s_Ticks = 0;
}

// hudstream (T-653): Ctrl+.'s panel made again (a colour preset, as the
// owner pressed) while a stream mounted later is the active one, as the
// Killfeed's was in the crash log. Before T-653 its Exec of the radar
// preview's panel aborted the game ("Internal exception").
void StreamProbe()
{
	using namespace vrv::gameprefs;
	static int s_Ticks = 0, s_Step = 0;
	++s_Ticks;
	struct Step { int after; void (*run)(); };
	static const Step kSTEPS[] = {
		// Ctrl+. as the UI timer passes it (UnitOrders::RefreshEscape -> Update):
		// a synthetic key is not seen without the game's window in front (T-513).
		{ 300, [] { vrv::hudtune::Keys none = {}, on = {}; on.toggle = true; vrv::hudtune::Update(none); vrv::hudtune::Update(on); vrv::hudtune::Update(none); } },
		{ 100, [] { Signal("shot-0-layout"); } },
		// Page Down: Layout -> HUD colours, the settings pages' first (GamePrefsHost).
		{ 60, [] { vrv::hudtune::Keys none = {}, on = {}; on.pageDown = true; vrv::hudtune::Update(none); vrv::hudtune::Update(on); vrv::hudtune::Update(none); } },
		{ 100, [] { VrvLog("TEST hudstream: Ctrl+. HUD colours shown %d", Shown() ? 1 : 0); Signal("shot-1-panel"); } },
		{ 60, [] {
			const bool later = ExecRuntimeCfg("ConfigureFileSystem(){ConfigureStream(\"vrv_t653_layer\"){AddStream(\"vrv_runtime\");}SetActiveStream(\"vrv_t653_layer\");}");
			VrvLog("TEST hudstream: a later stream is active %d", later ? 1 : 0);
			// Tick reads the press as Ctrl+.'s owner does each UI tick: Remake, then Make.
			if(Shown()) { IFace_SetInteger(kPRESS_VAR, Code(LineOf("colour.preset"), 5)); Tick(); }
			VrvLog("TEST hudstream: Gold pressed, press left %d", IFace_GetInteger(kPRESS_VAR));
		} },
		{ 100, [] { VrvLog("TEST hudstream: panel made again, the game went on, shown %d", Shown() ? 1 : 0); Signal("shot-2-remade"); } },
		{ 60, [] { vrv::hudtune::Keys none = {}, on = {}; on.toggle = true; vrv::hudtune::Update(none); vrv::hudtune::Update(on); vrv::hudtune::Update(none); Signal("done"); } },
	};
	const int count = static_cast<int>(sizeof(kSTEPS) / sizeof(kSTEPS[0]));
	if(s_Step >= count || s_Ticks < kSTEPS[s_Step].after) return;
	kSTEPS[s_Step++].run();
	s_Ticks = 0;
}

} // namespace

void HudTunerTestTick(const char *which)
{
	if(!strcmp(which, "hudann")) { AnnouncerProbe(); return; }
	if(!strcmp(which, "hudstream")) { StreamProbe(); return; }
	if(!strncmp(which, "hudstyle", 8)) StyleProbe(which);
	else if(!strcmp(which, "hudkeys")) KeysProbe();
	else if(!strcmp(which, "hudbars")) BarsProbe();
	else if(!strcmp(which, "hudtarget")) TargetProbe();
	else if(!strcmp(which, "hudprefs")) PrefsProbe();
	else if(!strcmp(which, "hudradar")) RadarPageProbe();
	else if(!strcmp(which, "hudmouse")) MouseProbe();
	else if(!strcmp(which, "hudcursor")) CursorProbe();
	else if(!strcmp(which, "hudpanel")) PanelProbe();
}
#endif
