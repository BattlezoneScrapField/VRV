// The HUD layout panel in the game (HudTuner.h): the panel's file, the
// game's variables and the profile's VRV-hud.txt (and a radar style's rim in
// the profile's addon\VRV Radar for the next start). The panel's variables
// exist only once its file has run (reading one before that ends the game),
// so nothing reads them before the first Ctrl+. of a mission.
#include <ScriptUtils.h>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <string>
#include "GamePrefsHost.h"
#include "GamePrefs.h"
#include "AnnouncerHost.h"
#include "FontToolHost.h"
#include "KillfeedHost.h"
#include "VideoEditingHost.h"
#include "HitmarkerHost.h"
#include "HudCursor.h"
#include "HudTuner.h"
#include "HudTunerHost.h"
#include "IFaceText.h"
#include "ProfilePath.h"
#include "VrvLog.h"
#include "WorkshopBootstrap.h"

namespace vrv { namespace hudtune {

namespace {

namespace fs = std::filesystem;

struct State
{
	bool made = false, menuScaled = false, keyDown = false, restored = false;
	bool behindEscape = false;   // shown when the Esc menu opened
	bool afterEscape = false;    // asked for from the Esc menu (ShowAfterEscape)
	bool inEscape = false;
	int pageBeforeEscape = 0;
	int picked = -1;             // the style the Extras page's radar cards show (kPICK_VAR), -1 not yet
	int row = 0, step = 7;       // the picked button, its line and column: +1 of the first row
	int held[6] = {};            // ticks each key of Keys but Ctrl+. has been down
	int page = 0;                // the page Ctrl+. shows (kPAGES: 0 this panel, the others GamePrefsHost.h)
	bool pageKeys[2] = {};       // Page Up and Page Down down
	float game[kROW_COUNT] = {}; // the game's values, for Reset
	Values mine;                  // the player's
};
// The game's values as the first mission of this game found them, before VRV
// set the player's: a later mission may start with the player's still in
// place, and the mission DLL's own memory ends with each mission.
static const char kGAME_ENV[] = "VRV_HUD_GAME";
State &Current() { static State state; return state; }

// The player's values (VRV-hud.txt), or a layout kept aside (VRV-hud-1.txt
// for slot 1).
fs::path File(int slot = 0)
{
	const std::wstring profile = vrv::profile::Folder();
	if(profile.empty()) return fs::path();
	return fs::path(profile) / (slot ? L"VRV-hud-" + std::to_wstring(slot) + L".txt" : std::wstring(L"VRV-hud.txt"));
}
void Load(Values &values, int slot = 0)
{
	values.clear();
	const fs::path path = File(slot);
	std::ifstream in(path, std::ios::binary);
	if(path.empty() || !in) return;
	const std::string text((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
	if(!Parse(text, values)) VrvLog("HUD layout: %ls is not a VRV-hud file, left as it is", path.c_str());
}
void Store(const Values &values, int slot = 0)
{
	const fs::path path = File(slot);
	if(path.empty()) return;
	std::ofstream out(path, std::ios::binary | std::ios::trunc);
	const std::string text = Text(values);
	if(!out.write(text.data(), static_cast<std::streamsize>(text.size()))) VrvLog("HUD layout: could not write %ls", path.c_str());
}

// The panel's status line, as IFaceText.h fits it (a longer text ends the game).
void Say(const char *text) { IFace_SetString(kSTATUS_VAR, vrv::iface::Fit(text).c_str()); }

float Get(const Row &r) { return r.integer ? static_cast<float>(IFace_GetInteger(r.var)) : IFace_GetFloat(r.var); }
void Set(const Row &r, float value)
{
	if(r.integer) IFace_SetInteger(r.var, static_cast<int>(value >= 0.0f ? value + 0.5f : value - 0.5f));
	else IFace_SetFloat(r.var, value);
}
void Show(const Row &r, float value, char *out, size_t size)
{
	if(r.integer) snprintf(out, size, "%d", static_cast<int>(value >= 0.0f ? value + 0.5f : value - 0.5f));
	else snprintf(out, size, "%.2f", value);
}

// VRV's copy of a style's rim for the next start (HudTuner.h kSTYLES), from
// the item's file; none for the game's own. True when it is as asked.
bool ProjectRim(const char *rim)
{
	const std::wstring profile = vrv::profile::Folder();
	if(profile.empty()) return false;
	const fs::path folder = fs::path(profile) / L"addon" / kRIM_FOLDER, path = folder / kRIM_FILE;
	std::error_code error;
	if(!rim)
	{
		fs::remove(path, error);
		fs::remove(folder, error); // only while empty
		return !fs::exists(path, error);
	}
	size_t size = 0;
	if(DoesFileExist(rim)) LoadFile(rim, nullptr, size); // asked for its size only, it answers false
	if(!size)
	{
		VrvLog("HUD layout: the radar's rim %s is not in VRV's files", rim);
		return false;
	}
	std::string bytes(size, '\0');
	if(!LoadFile(rim, &bytes[0], size)) return false;
	bytes.resize(size);
	{
		std::ifstream in(path, std::ios::binary);
		if(in && std::string((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>()) == bytes) return true;
	}
	fs::create_directories(folder, error);
	fs::path temporary = path;
	temporary += L".tmp";
	{
		std::ofstream out(temporary, std::ios::binary | std::ios::trunc);
		if(!out.write(bytes.data(), static_cast<std::streamsize>(bytes.size()))) return false;
	}
	fs::rename(temporary, path, error);
	if(error) VrvLog("HUD layout: could not write %ls", path.c_str());
	return !error;
}

// A style (HudTuner.h kSTYLES): its colours now, as the player's, and its
// rim for the next start.
void PickStyle(State &s, int style)
{
	const Style &st = kSTYLES[style];
	const int colour[3] = { st.r, st.g, st.b };
	for(int c = 0; c < 3; ++c)
	{
		const int row = RowOf(kSTYLE_COLOURS[c]);
		Set(kROWS[row], static_cast<float>(colour[c]));
		if(colour[c] == s.game[row]) s.mine.erase(kROWS[row].var);
		else s.mine[kROWS[row].var] = static_cast<float>(colour[c]);
	}
	Store(s.mine);
	const bool rim = ProjectRim(st.rim);
	vrv::gameprefs::UseRadarStyle(style);
	char line[160];
	if(!rim) snprintf(line, sizeof(line), "Radar style %s: its colours now; its rim could not be put in place (VRV.log).", st.name);
	else snprintf(line, sizeof(line), "Radar style %s: its colours now, %s from the next start of the game.", st.name, st.rim ? "its rim" : "the game's own rim");
	if(s.made) Say(line); // the panel's variable: there once its file ran
	VrvLog("HUD layout: radar style %s (%d %d %d), rim %s for the next start%s", st.name, st.r, st.g, st.b, st.rim ? st.rim : "the game's", rim ? "" : " NOT written");
}

// The style the cockpit radar's colours are now, -1 for none.
int StyleNow() { return StyleOf(IFace_GetInteger(kSTYLE_COLOURS[0]), IFace_GetInteger(kSTYLE_COLOURS[1]), IFace_GetInteger(kSTYLE_COLOURS[2])); }

// The style the cockpit radar's colours are now, on the panel.
void ShowStyle()
{
	const int style = StyleNow();
	IFace_SetString(kSTYLE_VAR, style >= 0 ? kSTYLES[style].name : "Own");
}

// The Extras page's radar cards (kPICK_VAR): a style the player picked
// there is picked here; else the colours' style goes there when it changes.
// Only a change is written: the same value again cancels the page's radio
// press (KNOWLEDGE, native UI equal-value notify).
void PickFromPage(State &s)
{
	const int now = StyleNow(), shown = now >= 0 ? now : kSTYLE_COUNT;
	const int asked = IFace_GetInteger(kPICK_VAR);
	if(s.picked >= 0 && asked != s.picked && asked >= 0 && asked < kSTYLE_COUNT)
	{
		PickStyle(s, asked);
		s.picked = asked;
		return;
	}
	if(shown != s.picked)
	{
		if(asked != shown) IFace_SetInteger(kPICK_VAR, shown);
		s.picked = shown;
	}
}

// A layout kept aside (HudTuner.h kSLOTS): Save keeps every row's value as
// it is now, Load sets them all again; a value that is the game's own is
// not the player's.
void Slot(State &s, int slot, bool save)
{
	char line[160];
	Values kept;
	if(save)
	{
		for(int i = 0; i < kROW_COUNT; ++i) kept[kROWS[i].var] = Get(kROWS[i]);
		Store(kept, slot);
		snprintf(line, sizeof(line), "Layout %d saved: every value as it is now (VRV-hud-%d.txt).", slot, slot);
		Say(line);
		VrvLog("HUD layout: layout %d saved", slot);
		return;
	}
	Load(kept, slot);
	if(kept.empty())
	{
		snprintf(line, sizeof(line), "Layout %d is empty: its Save keeps the values as they are now.", slot);
		Say(line);
		return;
	}
	for(const auto &v : kept)
	{
		const int row = RowOf(v.first.c_str());
		Set(kROWS[row], v.second);
		if(v.second == s.game[row]) s.mine.erase(v.first);
		else s.mine[v.first] = v.second;
	}
	Store(s.mine);
	snprintf(line, sizeof(line), "Layout %d loaded: %u values.", slot, static_cast<unsigned>(kept.size()));
	Say(line);
	VrvLog("HUD layout: layout %d loaded, %u values", slot, static_cast<unsigned>(kept.size()));
}

void ShowPage(State &s, int page);

void Press(State &s, int code)
{
    if(code==52003){if(vrv::gameprefs::ShowHotkeys()){if(s.made)IFace_Deactivate(kWINDOW);s.page=4;}return;}
	char line[160];
	if(const int tab = TabOf(code); tab >= 0)
	{
		ShowPage(s, tab);
		return;
	}
	bool save = false;
	if(const int slot = SlotOf(code, save))
	{
		Slot(s, slot, save);
		return;
	}
	const int style = StyleOfCode(code);
	if(style >= 0)
	{
		PickStyle(s, style);
		return;
	}
	if(code >= kRESET_BASE && code - kRESET_BASE < kROW_COUNT)
	{
		const int first = code - kRESET_BASE;
		for(int i = 0; i < kROW_COUNT; ++i)
		{
			if(!SameGroup(i, first)) continue;
			Set(kROWS[i], s.game[i]);
			s.mine.erase(kROWS[i].var);
		}
		Store(s.mine);
		// The cockpit radar's: the game's rim again from the next start.
		const bool radar = SameGroup(first, RowOf(kSTYLE_COLOURS[0]));
		if(radar) { ProjectRim(nullptr); vrv::gameprefs::ForgetRadarColours(); }
		snprintf(line, sizeof(line), "%s: the game's values again%s.", kROWS[first].group, radar ? ", its rim from the next start" : "");
		Say(line);
		VrvLog("HUD layout: %s reset to the game's values", kROWS[first].group);
		return;
	}
	int row = 0, step = 0;
	if(!Decode(code, row, step)) return;
	const Row &r = kROWS[row];
	const float before = Get(r), after = Stepped(r, before, step);
	Set(r, after);
	s.mine[r.var] = after;
	Store(s.mine);
	char was[32], now[32];
	Show(r, before, was, sizeof(was));
	Show(r, after, now, sizeof(now));
	snprintf(line, sizeof(line), "%s %s: %s -> %s (%s).", r.group, r.label, was, now, r.var);
	Say(line);
	VrvLog("HUD layout: %s %s -> %s", r.var, was, now);
}

void ShowHelp(State &s)
{
	const int row=LineRow(s.row);
	std::string help,defaults;
	if(row<0) {
		help="Radar style sets the three line colours now and the radar rim from the next game start.";
		defaults="Default: Standard. Group Reset: cockpit radar. Saved layouts 1-3 stay until you Save over them.";
	} else {
		const Row &r=kROWS[row];help=std::string(r.group)+" / "+r.label+": "+HelpOf(r);
		char value[32];Show(r,s.game[row],value,sizeof(value));
		defaults=std::string("Default: ")+value+". Group Reset: "+r.group+". Saved layouts 1-3 stay until you Save over them.";
	}
	const auto lines=vrv::gameprefs::HelpLines(help);
	for(int n=0;n<2;++n)IFace_SetString(("vrv.hud.help"+std::to_string(n)).c_str(),n<(int)lines.size()?vrv::iface::Fit(lines[n]).c_str():"");
	IFace_SetString("vrv.hud.defaults",vrv::iface::Fit(defaults).c_str());
}
// The picked button lit, and named in the status line.
void ShowPick(State &s)
{
	IFace_SetInteger(kCELL_VAR, CellCode(s.row, s.step));
	ShowHelp(s);
	char value[32], line[160];
	if(LineRow(s.row) < 0)
	{
		snprintf(line, sizeof(line), "Cockpit radar Style: Enter picks %s (colours now, rim from the next start). Arrows pick a button.", kSTYLES[s.step].name);
		Say(line);
		return;
	}
	const Row &r = kROWS[LineRow(s.row)];
	Show(r, Get(r), value, sizeof(value));
	snprintf(line, sizeof(line), "%s %s %s: Enter adds %s%g. Arrows pick a button, Backspace resets %s.", r.group, r.label, value,
		kSTEPS[s.step] > 0.0f ? "+" : "", kSTEPS[s.step], r.group);
	Say(line);
}

// A page of Ctrl+. (kPAGES): this panel, or a settings page (GamePrefsHost.h);
// a settings page that cannot show (no runtime files) leaves this one up.
void ShowPage(State &s, int page)
{
	const bool wantMenu = s.inEscape;
	if(page > 0 && (wantMenu ? vrv::gameprefs::ShowScaled(page, true) : vrv::gameprefs::Show(page)))
	{
		if(s.made) IFace_Deactivate(kWINDOW);
		s.page = page;
		return;
	}
	vrv::gameprefs::Hide();
	if(s.made && s.menuScaled != wantMenu)
	{
		IFace_Deactivate(kWINDOW);
		s.made = false;
	}
	if(!s.made)
	{
		// HUD scale in play (IFace_Exec); menu canvas in Escape (IFace_ExecScaled true).
		if(wantMenu) IFace_ExecScaled("vrv_hud_tuner.cfg", true);
		else IFace_Exec("vrv_hud_tuner.cfg");
		s.made = true;
		s.menuScaled = wantMenu;
		ShowPick(s);
	}
	IFace_Activate(kWINDOW);
	IFace_SetInteger(kPAGE_VAR, 0);
	if(wantMenu) IFace_SetInteger(kCELL_VAR, 0);
	s.page = 0;
	if(page > 0) Say("The settings pages need VRV's runtime files (the Workshop item's): this mission has none (VRV.log).");
}
// What a settings page asks for next (GamePrefsHost.h): a page, or Close.
void Go(State &s, int next)
{
	if(next == vrv::gameprefs::kHIDE)
	{
		if(s.inEscape) {
			IFace_ConsoleCmd("script.vrv.escape.opengame");
			return;
		}
		vrv::gameprefs::Hide();
		if(s.made) IFace_Deactivate(kWINDOW);
	}
	else if(next >= 0 && next != s.page) ShowPage(s, next);
}

// The panel's keys while it shows (Keys).
void Keyboard(State &s, const Keys &k)
{
	const bool down[6] = { k.up, k.down, k.left, k.right, k.enter, k.back };
	bool act[6];
	for(int i = 0; i < 6; ++i) act[i] = Repeats(down[i], s.held[i]);
	if(act[0] || act[1] || act[2] || act[3])
	{
		Pick(s.row, s.step, (act[1] ? 1 : 0) - (act[0] ? 1 : 0), (act[3] ? 1 : 0) - (act[2] ? 1 : 0));
		ShowPick(s);
	}
	if(act[4]) Press(s, CellCode(s.row, s.step));
	const int row = LineRow(s.row) >= 0 ? LineRow(s.row) : RowOf(kSTYLE_COLOURS[0]);
	if(act[5] && s.held[5] == 1) Press(s, kRESET_BASE + GroupFirst(row));
}

// A left click of the panel's cursor (HudCursor.h), in the game's client
// area: the button there, found in the panel's layout at the HUD's scale.
void Click(State &s, int px, int py, int width, int height)
{
	const float scale = s.menuScaled ? 1.0f : RuntimeHudScale();
	float x = 0.0f, y = 0.0f;
	ToPanel(px, py, width, height, scale > 0.0f ? scale : 1.0f, s.menuScaled, x, y);
	const int code = HitCode(x, y);
	VrvLog("HUD layout: click at %d %d of %d x %d (panel %.1f %.1f at scale %.2f, menu %d): button %d",
		px, py, width, height, x, y, s.menuScaled ? CanvasScale(width,height) : static_cast<double>(scale), s.menuScaled ? 1 : 0, code);
	if(code == kCLOSE_CODE)
	{
		IFace_Deactivate(kWINDOW);
		return;
	}
	int row = 0, step = 0;
	if(!code) {
		const int picked=HelpRowAt(x,y);
		if(picked>=0){s.row=picked;Pick(s.row,s.step,0,0);ShowPick(s);}
		return;
	}
	if(Decode(code, row, step) || StyleOfCode(code) >= 0)
	{
		s.row = StyleOfCode(code) >= 0 ? StyleLine() : RowLine(row);
		s.step = StyleOfCode(code) >= 0 ? StyleOfCode(code) : step;
		IFace_SetInteger(kCELL_VAR, code);
	}
	if(code) Press(s, code);
	ShowHelp(s);
}

void Restore(State &s)
{
	Values game;
	char text[4096] = "";
	size_t size = 0;
	const bool known = getenv_s(&size, text, sizeof(text), kGAME_ENV) == 0 && size > 1 && Parse(text, game);
	for(int i = 0; i < kROW_COUNT; ++i)
	{
		const auto found = game.find(kROWS[i].var);
		s.game[i] = found != game.end() ? found->second : Get(kROWS[i]);
	}
	if(!known)
	{
		for(int i = 0; i < kROW_COUNT; ++i) game[kROWS[i].var] = s.game[i];
		_putenv_s(kGAME_ENV, Text(game).c_str());
	}
    Load(s.mine);
    // A layout saved before a row existed owns only the rows it names. Fill the
    // rest from the game's values so an old partial file cannot move the target
    // view by silently dropping its multipliers (owner screenshot, T-989).
    if(!s.mine.empty()) {
        bool filled = false;
        for(int i = 0; i < kROW_COUNT; ++i)
            if(!s.mine.count(kROWS[i].var)) { s.mine[kROWS[i].var] = s.game[i]; filled = true; }
        if(filled) Store(s.mine);
    }
    for(const auto &v : s.mine)
    {
        const int row = RowOf(v.first.c_str());
        if(row >= 0) Set(kROWS[row], v.second);
    }
	s.restored = true;
	if(!s.mine.empty()) VrvLog("HUD layout: %u of the player's values set (VRV-hud.txt)", static_cast<unsigned>(s.mine.size()));
}

} // namespace

void Begin()
{
	State &s = Current();
	s.made = s.menuScaled = s.restored = s.behindEscape = s.afterEscape = s.inEscape = false;
	s.picked = -1;
	s.page = 0;
	vrv::gameprefs::Begin();
}

void Update(const Keys &keys)
{
	if(vrv::hudcursor::Suspended()) {
		auto &s = Current();s.keyDown = keys.toggle;
		for(int &held : s.held) held = 0;
		s.pageKeys[0] = keys.pageUp;s.pageKeys[1] = keys.pageDown;
		vrv::gameprefs::Drag(false,0,0,0,0);
		return;
	}
	if(vrv::video::Shown())
	{
		vrv::gameprefs::Drag(false,0,0,0,0);
		if(IFace_GetInteger("options.entered") != 0) vrv::video::Hide();
		else {
			vrv::hudcursor::Show(true);
			int x=0,y=0,w=0,h=0;
			while(vrv::hudcursor::TakeClick(x,y,w,h)) vrv::video::Click(x,y,w,h);
			vrv::video::Keyboard(keys);Current().keyDown=keys.toggle;return;
		}
	}
	if(vrv::killfeed::Shown())
	{
		vrv::gameprefs::Drag(false,0,0,0,0);
		if(IFace_GetInteger("options.entered") != 0) vrv::killfeed::Hide();
		else {
			vrv::hudcursor::Show(true);
			int x=0,y=0,w=0,h=0;
			while(vrv::hudcursor::TakeClick(x,y,w,h)) vrv::killfeed::Click(x,y,w,h);
			vrv::killfeed::Keyboard(keys);Current().keyDown=keys.toggle;return;
		}
	}
	if(vrv::hitmarker::EditorShown())
	{
		vrv::gameprefs::Drag(false,0,0,0,0);
		if(IFace_GetInteger("options.entered") != 0) vrv::hitmarker::EditorHide();
		else {
			vrv::hudcursor::Show(true);
			int x=0,y=0,w=0,h=0;
			while(vrv::hudcursor::TakeClick(x,y,w,h))vrv::hitmarker::EditorClick(x,y,w,h);
			vrv::hitmarker::EditorKeyboard(keys);Current().keyDown=keys.toggle;return;
		}
	}
	if(vrv::fonttool::Shown())
	{
		vrv::gameprefs::Drag(false,0,0,0,0);
		if(IFace_GetInteger("options.entered") != 0) vrv::fonttool::Hide();
		else
		{
			vrv::hudcursor::Show(true);
			int x=0,y=0,w=0,h=0;
			while(vrv::hudcursor::TakeClick(x,y,w,h)) vrv::fonttool::Click(x,y,w,h);
			vrv::fonttool::Keyboard(keys);
			Current().keyDown=keys.toggle;
			return;
		}
	}
	if(vrv::announcer::Shown())
	{
		vrv::gameprefs::Drag(false,0,0,0,0);
		if(IFace_GetInteger("options.entered") != 0) vrv::announcer::Hide();
		else
		{
			vrv::hudcursor::Show(true);
			int x=0,y=0,w=0,h=0;
			while(vrv::hudcursor::TakeClick(x,y,w,h)) vrv::announcer::Click(x,y,w,h);
			vrv::announcer::Keyboard(keys);
			Current().keyDown=keys.toggle;
			return;
		}
	}
	State &s = Current();
	const bool keyDown = keys.toggle;
	if(!s.restored)
	{
		Restore(s);
		vrv::gameprefs::Restore(); // and the settings pages' (GamePrefsHost.h)
	}
	vrv::gameprefs::FollowMapStick(); // the map radar's stick at its share of the radar (T-837)
	vrv::gameprefs::FollowMapFog(); // fog of war on the map radar (T-1096)
	PickFromPage(s);
	// The Esc menu draws over the HUD but under the panel: the panel steps
	// aside while it is open and comes back after.
	const bool escape = IFace_GetInteger("options.entered") != 0;
	const bool editing = !IsNetworkOn() && IFace_IsActive("EditMenu");
	const bool up = (s.made && IFace_IsActive(kWINDOW + 1)) || vrv::gameprefs::Shown();
	if(s.inEscape && escape && !up) Go(s, vrv::gameprefs::kHIDE);
	if(((escape && !s.inEscape) || editing) && up)
	{
		if(s.made) IFace_Deactivate(kWINDOW);
		vrv::gameprefs::Hide();
		if(escape) s.behindEscape = true;
	}
	else if(s.made && !escape && !editing && s.behindEscape)
	{
		ShowPage(s, s.page);
		s.behindEscape = false;
	}
	if(keyDown && !s.keyDown && !escape && !editing)
	{
		// Ctrl+. shows the page last shown.
		if(up) Go(s, vrv::gameprefs::kHIDE);
		else ShowPage(s, s.page);
	}
	else if(s.afterEscape && !escape && !editing)
	{
		// As Ctrl+. would, from the Esc menu.
		s.afterEscape = false;
		if(!up) ShowPage(s, s.page);
	}
	s.keyDown = keyDown;
	if(!s.made && !s.inEscape) return;
	// The mouse is the panel's while it shows (HudCursor.h).
	const bool tuner = (!escape || s.inEscape) && !editing && IFace_IsActive(kWINDOW + 1);
	const bool prefs = (!escape || s.inEscape) && !editing && vrv::gameprefs::Shown();
	const bool shown = tuner || prefs;
	vrv::hudcursor::Show(shown && !escape);
	int px = 0, py = 0, width = 0, height = 0;
	while(vrv::hudcursor::TakeClick(px, py, width, height))
	{
		if(tuner) Click(s, px, py, width, height);
		else if(prefs) Go(s, vrv::gameprefs::Click(px, py, width, height));
	}
	const bool heldPointer = vrv::hudcursor::HeldPointer(px, py, width, height);
	vrv::gameprefs::Drag(prefs && heldPointer, px, py, width, height);
	if(tuner) Keyboard(s, keys);
	else for(int &h : s.held) h = 0;
	if(prefs) Go(s, vrv::gameprefs::Keyboard(keys));
	// Page Up and Page Down: the page before and after, round.
	const bool pageKeys[2] = { keys.pageUp, keys.pageDown };
	for(int i = 0; i < 2; ++i)
	{
		if(shown && pageKeys[i] && !s.pageKeys[i]) ShowPage(s, (s.page + (i ? 1 : kPAGES - 1)) % kPAGES);
		s.pageKeys[i] = pageKeys[i];
	}
	if(tuner) ShowStyle();
	const int code = IFace_GetInteger(kPRESS_VAR);
	if(code)
	{
		IFace_SetInteger(kPRESS_VAR, 0);
		Press(s, code);
		if(s.inEscape) IFace_SetInteger(kCELL_VAR, 0);
	}
	Go(s, vrv::gameprefs::Tick());
	// The target's bars where the view is now (WorkshopBootstrap.h).
	FollowTargetView();
}

void ShowAfterEscape() { Current().afterEscape = true; }

bool ShowInEscape(int page)
{
	if(!vrv::gameprefs::ShowScaled(page, true)) return false;
	State &s = Current();
	if(s.made) IFace_Deactivate(kWINDOW);
	if(!s.inEscape) s.pageBeforeEscape = s.page;
	s.page = page;
	s.inEscape = true;
	return true;
}

void HideInEscape()
{
	State &s = Current();
	if(!s.inEscape) return;
	s.inEscape = false;
	s.page = s.pageBeforeEscape;
	vrv::gameprefs::Hide();
	if(s.made) IFace_Deactivate(kWINDOW);
}

Values Stored()
{
	Values values;
	Load(values);
	return values;
}

} }
