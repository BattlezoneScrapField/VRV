// The settings pages of Ctrl+. in the game (GamePrefsHost.h, GamePrefs.h):
// the panel's file, the game's variables and team colours, the profile's
// VRV-prefs.txt, the HUD's colours for the next mission (Runtime\Colours),
// the start-up settings (addon\LocalPrefs.ini) and the pages' copy for the
// main menu's Options (addon\VRV Menu, T-507). The panel's variables
// exist only once its file has run (reading one before that ends the game),
// so nothing reads them before a page first shows in a mission.
#include <ScriptUtils.h>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <string>
#include "GamePrefs.h"
#include "GamePrefsHost.h"
#include "ProfilePath.h"
#include "VrvLog.h"
#include "VrvPreferences.h"
#include "PlayNowMenu.h"
#include "WorkshopBootstrap.h"

namespace vrv { namespace gameprefs {

namespace {

namespace fs = std::filesystem;

struct State
{
	bool made = false, restored = false;
	int page = 1;                  // the page shown (or last shown)
	int line = -1, button = 0;     // the picked button: its line (kLINES) and place
	int held[5] = {};              // ticks the arrows and Enter have been down
	bool backDown = false;
	Values mine;                   // the player's (VRV-prefs.txt)
	float game[kLINE_COUNT] = {};  // the game's own values (the view's as this game's first mission found them)
	Look now = {};                 // the look this mission's HUD was made with
	Groups groups;                 // the game's colour groups
	std::string base;              // the game's bzgame_init.cfg
	std::string shown[kLINE_COUNT];
};
State &Current() { static State state; return state; }
// The view's values as the first mission of this game found them, before
// VRV set the player's: the mission DLL's memory ends with each mission.
static const char kGAME_ENV[] = "VRV_PREFS_GAME";

fs::path ProfileFile(const wchar_t *name)
{
	const std::wstring profile = vrv::profile::Folder();
	return profile.empty() ? fs::path() : fs::path(profile) / name;
}
std::string ReadAll(const fs::path &path)
{
	std::ifstream in(path, std::ios::binary);
	return in ? std::string((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>()) : std::string();
}
bool WriteAll(const fs::path &path, const std::string &text)
{
	fs::path temporary = path;
	temporary += L".tmp";
	{
		std::ofstream out(temporary, std::ios::binary | std::ios::trunc);
		if(!out.write(text.data(), static_cast<std::streamsize>(text.size()))) return false;
	}
	std::error_code error;
	fs::rename(temporary, path, error);
	return !error;
}
// A file of the game's (the active stream's), "" when it is not there.
std::string Resource(const char *name)
{
	size_t size = 0;
	if(DoesFileExist(name)) LoadFile(name, nullptr, size); // asked for its size only, it answers false
	if(!size) return std::string();
	std::string bytes(size, '\0');
	if(!LoadFile(name, &bytes[0], size)) return std::string();
	bytes.resize(size);
	return bytes;
}

void Load(Values &values)
{
	values.clear();
	const fs::path path = ProfileFile(L"VRV-prefs.txt");
	if(path.empty() || !fs::exists(path)) return;
	if(!Parse(ReadAll(path), values)) VrvLog("Settings: %ls is not a VRV-prefs file, left as it is", path.c_str());
}

float GameOf(const State &s, int line) { return kLINES[line].target == kLIVE ? s.game[line] : kLINES[line].game; }
// A line's value as the player has it: their own, else the game's.
float Kept(const State &s, int line)
{
	const auto found = s.mine.find(kLINES[line].key);
	return found != s.mine.end() ? found->second : GameOf(s, line);
}
void Put(State &s, int line, float value)
{
	if(value == GameOf(s, line)) s.mine.erase(kLINES[line].key);
	else s.mine[kLINES[line].key] = value;
}
void ApplyTeams(int value)
{
	char command[48];
	sprintf_s(command, "game.teamcolors %d", value);
	IFace_ConsoleCmd(command);
}

// ---- The main menu's copy (GamePrefs.h MenuCfg) ----

// The pages for the main menu's Options as the player's values are now: the
// game sees the file from its next start (it indexes addon as it starts).
void WriteMenu(const State &s)
{
	wchar_t folder[1100];
	if(!VrvPreferences::MenuFolder(folder, _countof(folder))) return;
	float value[kLINE_COUNT], game[kLINE_COUNT];
	for(int i = 0; i < kLINE_COUNT; ++i)
	{
		value[i] = Kept(s, i);
		game[i] = GameOf(s, i);
	}
	const std::string text = MenuCfg(value, game, PresetOf(LookOf(s.mine)));
	const fs::path path = fs::path(folder) / kMENU_FILE;
	if(ReadAll(path) != text && !WriteAll(path, text)) VrvLog("Settings: could not write %ls", path.c_str());
	// The startup preparation mounted this name before addon could index the
	// player's file. Keep those process-owned copies current too.
	vrv::playnow::RefreshSessions({ { kMENU_FILE, text } });
}
// What the player changed in the main menu's copy: the lines whose variable
// is no longer its twin; the twin then takes the value, so it is taken once.
int AdoptMenu(State &s)
{
	if(!DoesFileExist("vrv_heal_vars.cfg") || IFace_GetInteger(kMENU_SHOWN) != 1 || IFace_GetInteger(kMENU_MADE) != MenuMark()) return 0;
	IFace_SetInteger(kMENU_SHOWN, 0);
	int changed = 0;
	for(int i = 0; i < kLINE_COUNT; ++i)
	{
		const Line &l = kLINES[i];
		if(IsPreset(l)) continue;
		const int now = IFace_GetInteger(MenuVar(i).c_str()), was = IFace_GetInteger(MenuWas(i).c_str());
		const float v = MenuValue(l, now);
		if(now == was || !(v >= l.low && v <= l.high)) continue;
		Put(s, i, v);
		// As the panel's press: the game's own again too.
		if(l.target == kLIVE) IFace_SetFloat(l.key, v);
		else if(l.target == kTEAMS) ApplyTeams(static_cast<int>(v));
		IFace_SetInteger(MenuWas(i).c_str(), now);
		VrvLog("Settings: main menu Options: %s %d -> %d", l.key, was, now);
		++changed;
	}
	return changed;
}

void Store(const Values &values)
{
	const fs::path path = ProfileFile(L"VRV-prefs.txt");
	if(!path.empty() && !WriteAll(path, Text(values))) VrvLog("Settings: could not write %ls", path.c_str());
	WriteMenu(Current());
}

// ---- The HUD's colours ----

// The game's colour file as the next mission finds it: VRV Extras' copy
// (written for the next start, Extras.h), else the game's own next to its
// exe (the item and its asset packs carry none), else the one the game
// reads now.
std::string NextGameFile(const char *name)
{
	const fs::path extras = ProfileFile(L"addon") / L"VRV Extras" / name;
	std::error_code error;
	if(fs::exists(extras, error)) return ReadAll(extras);
	wchar_t exe[MAX_PATH] = L"";
	const DWORD length = GetModuleFileNameW(nullptr, exe, MAX_PATH);
	if(length && length < MAX_PATH)
	{
		const fs::path stock = fs::path(exe).parent_path() / L"bz2r_res" / L"config" / L"game" / name;
		if(fs::exists(stock, error)) return ReadAll(stock);
	}
	return Resource(name);
}
void ReadGame(State &s)
{
	s.base = GameText(NextGameFile("bzgame_init.cfg"));
	s.groups.clear();
	ParseGroups(s.base, s.groups);
	for(const std::string &file : InitFiles(s.base)) ParseGroups(NextGameFile(file.c_str()), s.groups);
}
fs::path ColourFile() { return ProfileFile(L"Runtime") / kCOLOUR_FOLDER / L"bzgame_init.cfg"; }
// The next mission's bzgame_init.cfg: the game's with the player's look
// after it; none for the game's own colours. The folder stays: the stream
// (kCOLOUR_STREAM) names it.
void WriteColours(State &s)
{
	const fs::path path = ColourFile();
	if(path.empty()) return;
	std::error_code error;
	fs::create_directories(path.parent_path(), error);
	const Look l = LookOf(s.mine);
	const std::string block = s.base.empty() ? std::string() : ColourBlock(s.groups, l);
	if(block.empty())
	{
		if(fs::exists(path, error) && !fs::remove(path, error)) VrvLog("Settings: could not remove %ls", path.c_str());
		return;
	}
	// The block on a line of its own.
	const std::string text = s.base + (s.base.back() == '\n' ? "" : "\r\n") + block;
	if(ReadAll(path) == text) return;
	if(!WriteAll(path, text)) VrvLog("Settings: could not write %ls", path.c_str());
	else VrvLog("Settings: HUD colours %s for the next mission (%u groups' file, %u bytes)", PresetOf(l) >= 0 ? kPRESETS[PresetOf(l)].name : "of the player's own",
		static_cast<unsigned>(s.groups.size()), static_cast<unsigned>(text.size()));
}

// ---- The panel ----

float Now(const State &s, int line)
{
	const Line &l = kLINES[line];
	if(l.target == kLIVE) return IFace_GetFloat(l.key);
	return ValueOf(s.mine, line);
}
std::string ValueText(const State &s, int line)
{
	if(!strcmp(kLINES[line].key, "colour.preset"))
	{
		const int preset = PresetOf(LookOf(s.mine));
		return preset >= 0 ? kPRESETS[preset].name : "Own";
	}
	return Shown(kLINES[line], Now(s, line));
}
void ShowValues(State &s)
{
	for(int i = 0; i < kLINE_COUNT; ++i)
	{
		const std::string text = ValueText(s, i);
		if(text == s.shown[i]) continue;
		IFace_SetString((kVALUE_VAR + std::to_string(i)).c_str(), text.c_str());
		s.shown[i] = text;
	}
}
// The page's child window shown, the others hidden: showing the window
// shows every child again, so this runs each tick (as ExtrasHost's ShowPage).
void ShowChildren(const State &s)
{
	for(int p = 1; p < kPAGES; ++p)
	{
		char name[64];
		sprintf_s(name, "%s.Page%d", kWINDOW + 1, p);
		const bool shown = IFace_IsActive(name);
		if(p == s.page && !shown) IFace_Activate(name);
		else if(p != s.page && shown) IFace_Deactivate(name);
	}
}
// The panel's file, after its preview's groups (the look now and after).
bool Make(State &s)
{
	if(!DoesFileExist(kPANEL_FILE)) return false;
	if(!ExecRuntimeCfg(SwatchGroups(s.groups, s.now, LookOf(s.mine)))) return false;
	IFace_Exec(kPANEL_FILE);
	for(std::string &t : s.shown) t.clear();
	s.made = true;
	return true;
}
void Pick(State &s)
{
	if(s.line >= 0 && kLINES[s.line].page == s.page) return;
	s.line = -1;
	for(int i = 0; i < kLINE_COUNT && s.line < 0; ++i)
		if(kLINES[i].page == s.page) s.line = i;
	s.button = 0;
}
void Lit(const State &s) { if(s.line >= 0) IFace_SetInteger(kCELL_VAR, Code(s.line, s.button)); }
// Made again with the preview's new colours: a control takes its group's
// colours as it is made.
void Remake(State &s)
{
	if(!s.made || !Shown()) return;
	// A window made again under its name is a new one in play: the old one
	// stays drawn (page 1 over the others) unless it is hidden first.
	IFace_Deactivate(kWINDOW);
	if(!Make(s)) return;
	IFace_Activate(kWINDOW);
	IFace_SetInteger(hudtune::kPAGE_VAR, s.page);
	Lit(s);
	ShowChildren(s);
	ShowValues(s);
}
void SetStatus(const char *text) { if(Current().made) IFace_SetString(kSTATUS_VAR, text); }

// The start-up settings into LocalPrefs.ini: false when it is the player's own.
bool WriteStartup(const State &s)
{
	const std::string lines = StartupLines(s.mine);
	const fs::path path = ProfileFile(L"addon") / L"LocalPrefs.ini";
	std::error_code error;
	if(lines.empty() && !fs::exists(path, error)) return true;
	const float found = VrvPreferences::ParseLimit(Resource("LocalPrefs.ini").c_str());
	const bool ok = VrvPreferences::StoreStartup(lines.c_str(), found);
	if(!ok) VrvLog("Settings: addon\\LocalPrefs.ini is not VRV's (or could not be written): the start-up settings stay in VRV-prefs.txt only");
	return ok;
}

void Press(State &s, int line, int button)
{
	const Line &l = kLINES[line];
	char status[240];
	const std::string was = ValueText(s, line);
	if(l.target == kLOOK)
	{
		if(!strcmp(l.key, "colour.preset")) PutLook(s.mine, PresetLook(button, LookOf(s.mine)));
		else Put(s, line, Pressed(l, ValueOf(s.mine, line), button));
		Store(s.mine);
		WriteColours(s);
		const Look look = LookOf(s.mine);
		const int preset = PresetOf(look);
		snprintf(status, sizeof(status), "HUD colours %s (%s %s -> %s): the HUD has them from the next mission (a restart too); After shows them.",
			Plain(look) ? "the game's own" : preset >= 0 ? kPRESETS[preset].name : "of your own", l.label, was.c_str(), ValueText(s, line).c_str());
		Remake(s);
	}
	else if(l.target == kTEAMS)
	{
		const float v = Pressed(l, ValueOf(s.mine, line), button);
		Put(s, line, v);
		Store(s.mine);
		ApplyTeams(static_cast<int>(v));
		snprintf(status, sizeof(status), "Team colours: %s now (game.teamcolors %d), and at each mission's start.", ValueText(s, line).c_str(), static_cast<int>(v));
	}
	else if(l.target == kLIVE)
	{
		const float v = Pressed(l, IFace_GetFloat(l.key), button);
		IFace_SetFloat(l.key, v);
		Put(s, line, v);
		Store(s.mine);
		snprintf(status, sizeof(status), "%s: %s -> %s now (%s; the game's %s).", l.label, was.c_str(), ValueText(s, line).c_str(), l.key, Shown(l, s.game[line]).c_str());
	}
	else
	{
		Put(s, line, Pressed(l, ValueOf(s.mine, line), button));
		Store(s.mine);
		const bool ok = WriteStartup(s);
		snprintf(status, sizeof(status), ok ? "%s: %s -> %s from the next start of the game (addon\\LocalPrefs.ini %s)."
			: "%s: %s -> %s kept in VRV-prefs.txt; addon\\LocalPrefs.ini is your own, VRV leaves it (%s).", l.label, was.c_str(), ValueText(s, line).c_str(), l.key);
	}
	SetStatus(status);
	VrvLog("Settings: %s %s -> %s", l.key, was.c_str(), ValueText(s, line).c_str());
}
// A line, or every line of the page, as the game has it.
void Reset(State &s, int only)
{
	bool look = false, start = false;
	for(int i = 0; i < kLINE_COUNT; ++i)
	{
		const Line &l = kLINES[i];
		if(only >= 0 ? i != only : l.page != s.page) continue;
		s.mine.erase(l.key);
		if(l.target == kLOOK)
		{
			look = true;
			if(!strcmp(l.key, "colour.preset")) PutLook(s.mine, PresetLook(0, LookOf(s.mine)));
		}
		else if(l.target == kTEAMS) ApplyTeams(static_cast<int>(l.game));
		else if(l.target == kLIVE) IFace_SetFloat(l.key, s.game[i]);
		else start = true;
	}
	Store(s.mine);
	if(look) { WriteColours(s); Remake(s); }
	if(start) WriteStartup(s);
	char status[160];
	snprintf(status, sizeof(status), "%s: the game's own again%s.", only >= 0 ? kLINES[only].label : hudtune::kPAGE_LABELS[s.page],
		look ? " (the HUD from the next mission)" : start ? " (from the next start)" : "");
	SetStatus(status);
	VrvLog("Settings: %s reset", only >= 0 ? kLINES[only].key : hudtune::kPAGE_LABELS[s.page]);
}
void ShowPick(State &s)
{
	Lit(s);
	if(s.line < 0) return;
	const Line &l = kLINES[s.line];
	char status[200];
	snprintf(status, sizeof(status), "%s %s: Enter presses %s. Arrows pick a button, Backspace sets the line back, Page Up/Down: the pages.",
		l.label, ValueText(s, s.line).c_str(), kSETS[l.set].labels[s.button]);
	SetStatus(status);
}
int Act(State &s, int code)
{
	if(const int tab = hudtune::TabOf(code); tab >= 0) return tab;
	if(code == kCLOSE_CODE) return kHIDE;
	if(code == kRESET_BASE) { Reset(s, -1); return kSTAY; }
	int line = 0, button = 0;
	if(!Decode(code, line, button) || kLINES[line].page != s.page) return kSTAY;
	s.line = line;
	s.button = button;
	Lit(s);
	Press(s, line, button);
	return kSTAY;
}

} // namespace

void Begin()
{
	State &s = Current();
	s.made = s.restored = false;
	s.line = -1;
}

void Restore()
{
	State &s = Current();
	if(s.restored) return;
	s.restored = true;
	Load(s.mine);
	Values game;
	char text[4096] = "";
	size_t size = 0;
	const bool known = getenv_s(&size, text, sizeof(text), kGAME_ENV) == 0 && size > 1 && Parse(text, game);
	for(int i = 0; i < kLINE_COUNT; ++i)
	{
		if(kLINES[i].target != kLIVE) continue;
		const auto found = game.find(kLINES[i].key);
		s.game[i] = found != game.end() ? found->second : IFace_GetFloat(kLINES[i].key);
		if(!known) game[kLINES[i].key] = s.game[i];
	}
	if(!known) _putenv_s(kGAME_ENV, Text(game).c_str());
	// The look the shell's stream gave this mission's HUD (the file the last
	// mission left), before the main menu's changes.
	s.now = LookOf(s.mine);
	if(const int adopted = AdoptMenu(s))
	{
		Store(s.mine);
		VrvLog("Settings: main menu Options: %d setting(s) taken into the profile", adopted);
	}
	for(int i = 0; i < kLINE_COUNT; ++i)
	{
		const auto mine = s.mine.find(kLINES[i].key);
		if(kLINES[i].target == kLIVE && mine != s.mine.end()) IFace_SetFloat(kLINES[i].key, mine->second);
	}
	const int teams = static_cast<int>(ValueOf(s.mine, LineOf("teams.colours")));
	if(teams != static_cast<int>(kLINES[LineOf("teams.colours")].game)) ApplyTeams(teams);
	ReadGame(s);
	WriteColours(s);
	WriteStartup(s);
	WriteMenu(s);
	if(!s.mine.empty()) VrvLog("Settings: %u of the player's values (VRV-prefs.txt), team colours %d, %u colour groups of the game",
		static_cast<unsigned>(s.mine.size()), teams, static_cast<unsigned>(s.groups.size()));
}

bool Show(int page)
{
	State &s = Current();
	if(page < 1 || page >= kPAGES) return false;
	if(!s.made && !Make(s)) return false;
	s.page = page;
	IFace_Activate(kWINDOW);
	IFace_SetInteger(hudtune::kPAGE_VAR, page);
	Pick(s);
	ShowChildren(s);
	ShowValues(s);
	ShowPick(s);
	return true;
}

void Hide() { if(Current().made) IFace_Deactivate(kWINDOW); }
bool Shown() { return Current().made && IFace_IsActive(kWINDOW + 1); }

int Click(int px, int py, int width, int height)
{
	State &s = Current();
	const float scale = RuntimeHudScale();
	float x = 0.0f, y = 0.0f;
	hudtune::ToPanel(px, py, width, height, scale > 0.0f ? scale : 1.0f, x, y);
	const int code = HitCode(s.page, x, y);
	VrvLog("Settings: click at %d %d of %d x %d (panel %.1f %.1f at scale %.2f, page %d): button %d", px, py, width, height, x, y, scale, s.page, code);
	return code ? Act(s, code) : kSTAY;
}

int Keyboard(const hudtune::Keys &k)
{
	State &s = Current();
	const bool down[5] = { k.up, k.down, k.left, k.right, k.enter };
	bool act[5];
	for(int i = 0; i < 5; ++i) act[i] = hudtune::Repeats(down[i], s.held[i]);
	Pick(s);
	if(s.line < 0) return kSTAY;
	if(act[0] || act[1])
	{
		// The page's lines in the table's order, round.
		const int step = act[1] ? 1 : -1;
		int line = s.line;
		do line = (line + step + kLINE_COUNT) % kLINE_COUNT; while(kLINES[line].page != s.page);
		s.line = line;
		if(s.button >= kSETS[kLINES[line].set].count) s.button = kSETS[kLINES[line].set].count - 1;
	}
	if(act[2] && s.button > 0) --s.button;
	if(act[3] && s.button + 1 < kSETS[kLINES[s.line].set].count) ++s.button;
	if(act[0] || act[1] || act[2] || act[3]) ShowPick(s);
	if(act[4]) Press(s, s.line, s.button);
	if(k.back && !s.backDown) Reset(s, s.line);
	s.backDown = k.back;
	return kSTAY;
}

int Tick()
{
	State &s = Current();
	if(!s.made) return kSTAY;
	const int code = IFace_GetInteger(kPRESS_VAR);
	int next = kSTAY;
	if(code)
	{
		IFace_SetInteger(kPRESS_VAR, 0);
		next = Act(s, code);
	}
	if(Shown())
	{
		ShowChildren(s);
		ShowValues(s);
	}
	return next;
}

void Status(const char *text) { SetStatus(text); }

void Refresh()
{
	State &s = Current();
	if(!s.restored) return;
	ReadGame(s);
	WriteColours(s);
}

} }
