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
#include "ClassicWrecks.h"
#include "GamePrefs.h"
#include "GamePrefsHost.h"
#include "HitmarkerHost.h"
#include "AnnouncerHost.h"
#include "IFaceText.h"
#include "ProfilePath.h"
#include "VrvLog.h"
#include "VrvPreferences.h"
#include "PlayNowMenu.h"
#include "WorkshopBootstrap.h"

#pragma comment(lib, "user32.lib")
#pragma comment(lib, "gdi32.lib")

namespace vrv { namespace gameprefs {

namespace {

namespace fs = std::filesystem;

struct State
{
	bool made = false, restored = false, teamsSynced = false, rampActive = false;
	int page = 1;                  // the page shown (or last shown)
	int line = -1, button = 0;     // the picked button: its line (kLINES) and place
	int held[5] = {};              // ticks the arrows and Enter have been down
	bool backDown = false;
	int hitLinkPicked = 0;
	Values mine;                   // the player's (VRV-prefs.txt)
	float game[kLINE_COUNT] = {};  // the game's own values (the view's as this game's first mission found them)
	Look now = {};                 // the look this mission's HUD was made with
	Groups groups;                 // the game's colour groups
	ColourFiles sources;           // original colour-defining resources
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
void ApplyTeams(const State &s)
{
	const int mode = static_cast<int>(ValueOf(s.mine, LineOf("teams.colours")));
	const int teamA = static_cast<int>(ValueOf(s.mine, LineOf("TeamColorTeamA"))) & 7;
	const int teamB = static_cast<int>(ValueOf(s.mine, LineOf("TeamColorTeamB"))) & 7;
	const bool mixed = ValueOf(s.mine, LineOf("ScrambleTeamplayColors")) != 0.0f;
	char command[48];
	sprintf_s(command, "game.teamcolors %d", mode);
	IFace_ConsoleCmd(command);
	if(mode <= 0)
	{
		ClearTeamColors();
		SetFFATeamColors(TEAMCOLOR_TYPE_DEFAULT);
		return;
	}
	SetFFATeamColors(TEAMCOLOR_TYPE_DEFAULT);
	const Handle player = GetPlayerHandle();
	const int human = player ? GetTeamNum(player) : 1;
	if(mode == 1)
	{
		SetTeamColor(human, kTEAM_RGB[teamA][0], kTEAM_RGB[teamA][1], kTEAM_RGB[teamA][2]);
		for(int t = 1; t < 16; ++t)
		{
			if(t == human || IsTeamAllied(human, t)) continue;
			SetTeamColor(t, kTEAM_RGB[teamB][0], kTEAM_RGB[teamB][1], kTEAM_RGB[teamB][2]);
			break;
		}
		return;
	}
	for(int t = 1; t < 16; ++t)
	{
		const bool allied = (t == human) || IsTeamAllied(human, t);
		const int *c = kTEAM_RGB[allied ? teamA : teamB];
		const int shift = (mixed && mode == 2 && t != human) ? ((t % 3) - 1) * 24 : 0;
		const auto clamp = [](int v) { return v < 0 ? 0 : (v > 255 ? 255 : v); };
		SetTeamColor(t, clamp(c[0] + shift), clamp(c[1] + shift), clamp(c[2] + shift));
	}
}
// The hitmarker's settings into the mission (Hitmarker.h): its page's
// values are presentation only, and the host makes their files again when a
// size, a gap, a stroke or a colour has changed.
void ApplyHitmarkers(const State &s) { vrv::hitmarker::SetSettings(vrv::hitmarker::SettingsFromValues(s.mine)); }

void ApplyWave(const State &s)
{
	::SetExplosionWaveTuning(
		ValueOf(s.mine, LineOf("wave.volume")) * 0.01f,
		ValueOf(s.mine, LineOf("wave.pitch")) * 0.01f,
		ValueOf(s.mine, LineOf("wave.shift")) * 0.01f,
		ValueOf(s.mine, LineOf("wave.wah")) * 0.01f,
		ValueOf(s.mine, LineOf("wave.echo")) * 0.01f,
		ValueOf(s.mine, LineOf("wave.speed")) * 0.01f);
}

struct MagColorEffect {
	float transform[5][5];
};
typedef BOOL (WINAPI *PFN_MagInitialize)();
typedef BOOL (WINAPI *PFN_MagUninitialize)();
typedef BOOL (WINAPI *PFN_MagSetFullscreenColorEffect)(MagColorEffect *pEffect);

static void ApplyMagnification(float brightnessPct, float contrastPct, float saturationPct, bool custom)
{
	static HMODULE hMag = nullptr;
	static PFN_MagInitialize pMagInit = nullptr;
	static PFN_MagUninitialize pMagUninit = nullptr;
	static PFN_MagSetFullscreenColorEffect pMagSet = nullptr;
	static bool magInitialized = false;

	if(!hMag)
	{
		hMag = LoadLibraryA("magnification.dll");
		if(hMag)
		{
			pMagInit = reinterpret_cast<PFN_MagInitialize>(GetProcAddress(hMag, "MagInitialize"));
			pMagUninit = reinterpret_cast<PFN_MagUninitialize>(GetProcAddress(hMag, "MagUninitialize"));
			pMagSet = reinterpret_cast<PFN_MagSetFullscreenColorEffect>(GetProcAddress(hMag, "MagSetFullscreenColorEffect"));
		}
	}
	if(!pMagInit || !pMagSet || !pMagUninit) return;

	if(!magInitialized)
	{
		if(!pMagInit()) return;
		magInitialized = true;
	}

	MagColorEffect effect = {};
	if(!custom)
	{
		for(int i = 0; i < 5; ++i) effect.transform[i][i] = 1.0f;
		pMagSet(&effect);
		pMagUninit();
		magInitialized = false;
		return;
	}

	const float b = brightnessPct * 0.01f;
	const float c = contrastPct * 0.01f;
	const float s = saturationPct * 0.01f;

	const float rw = 0.2126f;
	const float gw = 0.7152f;
	const float bw = 0.0722f;

	const float scale = c * b;
	effect.transform[0][0] = ((1.0f - s) * rw + s) * scale;
	effect.transform[0][1] = ((1.0f - s) * rw) * scale;
	effect.transform[0][2] = ((1.0f - s) * rw) * scale;

	effect.transform[1][0] = ((1.0f - s) * gw) * scale;
	effect.transform[1][1] = ((1.0f - s) * gw + s) * scale;
	effect.transform[1][2] = ((1.0f - s) * gw) * scale;

	effect.transform[2][0] = ((1.0f - s) * bw) * scale;
	effect.transform[2][1] = ((1.0f - s) * bw) * scale;
	effect.transform[2][2] = ((1.0f - s) * bw + s) * scale;

	effect.transform[3][3] = 1.0f;

	const float offset = 0.5f * (1.0f - c) + (b - 1.0f);
	effect.transform[4][0] = offset;
	effect.transform[4][1] = offset;
	effect.transform[4][2] = offset;
	effect.transform[4][4] = 1.0f;

	pMagSet(&effect);
}

void ApplyViewRamp(State &s)
{
	const float b = ValueOf(s.mine, LineOf("view.brightness"));
	const float c = ValueOf(s.mine, LineOf("view.contrast"));
	const float g = ValueOf(s.mine, LineOf("view.gamma"));
	const float sat = ValueOf(s.mine, LineOf("view.saturation"));
	const bool custom = std::fabs(b - 100.0f) > 0.01f || std::fabs(c - 100.0f) > 0.01f ||
		std::fabs(g - 1.0f) > 0.001f || std::fabs(sat - 100.0f) > 0.01f;
	if(!custom && !s.rampActive) return;

	ApplyMagnification(b, c, sat, custom);

	unsigned short ramp[3][256] = {};
	BuildGammaRamp(b, c, g, ramp);
	if(const HDC hdc = GetDC(nullptr))
	{
		SetDeviceGammaRamp(hdc, ramp);
		ReleaseDC(nullptr, hdc);
	}

	s.rampActive = custom;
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
	bool teams = false, wave = false, ramp = false, hit = false;
	for(int i = 0; i < kLINE_COUNT; ++i)
	{
		const Line &l = kLINES[i];
		if(IsPreset(l) || !strcmp(l.key, vrv::hitmarker::kKEY_PREVIEW)) continue;
		const int now = IFace_GetInteger(MenuVar(i).c_str()), was = IFace_GetInteger(MenuWas(i).c_str());
		const float v = MenuValue(l, now);
		if(now == was || !(v >= l.low && v <= l.high)) continue;
		Put(s, i, v);
		// As the panel's press: the game's own again too.
		if(l.target == kLIVE)
		{
			if(IsWave(l)) wave = true;
			else if(IsViewRamp(l)) ramp = true;
			else if(!IsSat(l)) IFace_SetFloat(l.key, v);
		}
		else if(l.target == kTEAMS) teams = true;
		else if(l.target == kHIT) hit = true;
		IFace_SetInteger(MenuWas(i).c_str(), now);
		VrvLog("Settings: main menu Options: %s %d -> %d", l.key, was, now);
		++changed;
	}
	if(teams) ApplyTeams(s);
	if(wave) ApplyWave(s);
	if(ramp) ApplyViewRamp(s);
	if(hit) ApplyHitmarkers(s);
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
	s.sources = ColourSources(NextGameFile);
	s.groups.clear();
	const auto init = s.sources.find("bzgame_init.cfg");
	if(init == s.sources.end()) return;
	ParseGroups(init->second, s.groups);
	for(const std::string &file : InitFiles(init->second)) ParseGroups(s.sources[file], s.groups);
	for(const char *file : { "bzgame_scrap.cfg", "vrv_shell_colors.cfg" })
	{
		const auto found = s.sources.find(file);
		if(found != s.sources.end()) ParseGroups(found->second, s.groups);
	}
}
// Rewrite originals even at Standard: already indexed copies must not keep
// an old preset when the engine opens the first startup mount again.
void WriteColours(State &s)
{
	const fs::path runtime = ProfileFile(L"Runtime");
	if(runtime.empty()) return;
	std::error_code error;
	const fs::path folder = runtime / kCOLOUR_FOLDER;
	fs::create_directories(folder, error);
	const Look l = LookOf(s.mine);
	const ColourFiles files = ProjectColours(s.sources, l);
	unsigned changed = 0;
	for(const auto &file : files)
	{
		const fs::path path = folder / file.first;
		if(ReadAll(path) == file.second) continue;
		if(!WriteAll(path, file.second)) VrvLog("Settings: could not write %ls", path.c_str());
		else ++changed;
	}
	vrv::playnow::RefreshSessions(files);
	if(changed) VrvLog("Settings: HUD colours %s for the next mission and menu (%u resource files)",
		LookName(l), changed);
}

// ---- The panel ----

float Now(const State &s, int line)
{
	const Line &l = kLINES[line];
	if(l.target == kLIVE && !IsVrvLive(l)) return IFace_GetFloat(l.key);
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
void SetStatus(const std::string &text) { if(Current().made) IFace_SetString(kSTATUS_VAR, vrv::iface::Fit(text).c_str()); }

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
	std::string status;
	const std::string was = ValueText(s, line);
	if(l.target == kLOOK)
	{
		if(!strcmp(l.key, "colour.preset")) PutLook(s.mine, PresetLook(button, LookOf(s.mine)));
		else Put(s, line, Pressed(l, ValueOf(s.mine, line), button));
		Store(s.mine);
		WriteColours(s);
		status = LookSaid(LookName(LookOf(s.mine)), l, was, ValueText(s, line));
		Remake(s);
	}
	else if(l.target == kTEAMS)
	{
		const float v = Pressed(l, ValueOf(s.mine, line), button);
		Put(s, line, v);
		Store(s.mine);
		ApplyTeams(s);
		WriteStartup(s);
		status = TeamsSaid(ValueText(s, line), static_cast<int>(v));
	}
	else if(l.target == kLIVE)
	{
		const float cur = IsVrvLive(l) ? ValueOf(s.mine, line) : IFace_GetFloat(l.key);
		const float v = Pressed(l, cur, button);
		Put(s, line, v);
		if(IsWave(l)) ApplyWave(s);
		else if(IsViewRamp(l)) ApplyViewRamp(s);
		else if(!IsSat(l)) IFace_SetFloat(l.key, v);
		Store(s.mine);
		status = LiveSaid(l, was, ValueText(s, line), Shown(l, s.game[line]));
		if(IsSat(l))
		{
			const int prof = static_cast<int>(ValueOf(s.mine, LineOf("sat.profile")));
			const int grid = static_cast<int>(ValueOf(s.mine, LineOf("sat.grid")));
			const int drag = static_cast<int>(ValueOf(s.mine, LineOf("sat.drag")));
			if(prof == 0 && (grid == 1 || drag != 0))
				status = "Classic preset active: modern grid & mouse-drag overrides stay muted until WASD or Edge is picked.";
			else if(!strcmp(l.key, "sat.drag") && (drag == 1 || drag == 3))
				status = Said("Drag button -> %s: short RMB click orders; RMB drag >= Drag start px pans with zero move order.", ValueText(s, line).c_str());
		}
	}
	else if(l.target == kHIT)
	{
		const float v = Pressed(l, ValueOf(s.mine, line), button);
		if(!strcmp(l.key, vrv::hitmarker::kKEY_PREVIEW))
		{
			// A preview is shown at once and kept out of the profile: the
			// line stays Off so that the same button previews again.
			if(v > 0.0f) vrv::hitmarker::Preview((vrv::hitmarker::Kind)((int)v - 1));
			status = Said("Hitmarker preview: %s, shown around the reticle now (no damage, nothing kept).", kSETS[l.set].labels[button]);
		}
		else
		{
			Put(s, line, v);
			Store(s.mine);
			ApplyHitmarkers(s);
			status = Said("%s: %s -> %s now (hitmarkers; VRV-prefs.txt).", l.label, was.c_str(), ValueText(s, line).c_str());
		}
	}
	else
	{
		Put(s, line, Pressed(l, ValueOf(s.mine, line), button));
		Store(s.mine);
		status = StartSaid(l, was, ValueText(s, line), WriteStartup(s));
	}
	SetStatus(status);
	VrvLog("Settings: %s %s -> %s", l.key, was.c_str(), ValueText(s, line).c_str());
}
// A line, every line of the page (-1), or every line on all pages (-2), as the game has it.
void Reset(State &s, int only)
{
	bool look = false, start = false, teams = false, wave = false, ramp = false, hit = false;
	for(int i = 0; i < kLINE_COUNT; ++i)
	{
		const Line &l = kLINES[i];
		if(only >= 0 ? i != only : (only == -1 && l.page != s.page)) continue;
		s.mine.erase(l.key);
		if(l.target == kLOOK)
		{
			look = true;
			if(!strcmp(l.key, "colour.preset")) PutLook(s.mine, PresetLook(0, LookOf(s.mine)));
		}
		else if(l.target == kTEAMS) { teams = true; start = true; }
		else if(l.target == kLIVE)
		{
			if(IsWave(l)) wave = true;
			else if(IsViewRamp(l)) ramp = true;
			else if(!IsSat(l)) IFace_SetFloat(l.key, s.game[i]);
		}
		else if(l.target == kHIT) hit = true;
		else start = true;
	}
	Store(s.mine);
	if(hit) ApplyHitmarkers(s);
	if(teams) ApplyTeams(s);
	if(wave) ApplyWave(s);
	if(ramp) ApplyViewRamp(s);
	if(look) { WriteColours(s); Remake(s); }
	if(start) WriteStartup(s);
	const char *what = only >= 0 ? kLINES[only].label : (only == -2 ? "All pages" : hudtune::kPAGE_LABELS[s.page]);
	SetStatus(ResetSaid(what, look, start));
	VrvLog("Settings: %s reset", only >= 0 ? kLINES[only].key : what);
}
void ShowPick(State &s)
{
	Lit(s);
	if(s.line < 0) return;
	SetStatus(PickSaid(kLINES[s.line], ValueText(s, s.line), s.button));
}
int Act(State &s, int code)
{
	if(code == 52000) { vrv::announcer::Open(); return kSTAY; }
	if(code == 52001) { vrv::hitmarker::EditorOpen(); return kSTAY; }
	if(const int tab = hudtune::TabOf(code); tab >= 0) return tab;
	if(code == kCLOSE_CODE) return kHIDE;
	if(code == kRESET_BASE) { Reset(s, -1); return kSTAY; }
	if(code == kALL_RESET_CODE) { Reset(s, -2); return kSTAY; }
	int line = 0, button = 0;
	if(DecodeLineReset(code, line))
	{
		if(kLINES[line].page == s.page) Reset(s, line);
		return kSTAY;
	}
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
	s.made = s.restored = s.teamsSynced = false;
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
		if(IsVrvLive(kLINES[i])) { s.game[i] = kLINES[i].game; continue; }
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
		if(kLINES[i].target == kLIVE && !IsVrvLive(kLINES[i]) && mine != s.mine.end())
			IFace_SetFloat(kLINES[i].key, mine->second);
	}
	ApplyWave(s);
	ApplyViewRamp(s);
	ApplyHitmarkers(s);
	const int teams = static_cast<int>(ValueOf(s.mine, LineOf("teams.colours")));
	if(s.mine.count("teams.colours") || s.mine.count("TeamColorTeamA") || s.mine.count("TeamColorTeamB") || s.mine.count("ScrambleTeamplayColors"))
		ApplyTeams(s);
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
	if(s.page == 5 && s.hitLinkPicked)
	{
		if(act[4]) {const int picked=s.hitLinkPicked;s.hitLinkPicked=0;if(picked==1)vrv::hitmarker::EditorOpen();else vrv::announcer::Open();return kSTAY;}
		if(act[1] && s.hitLinkPicked==1){s.hitLinkPicked=2;SetStatus("Announcer >>: Enter opens announcer settings.");return kSTAY;}
		if(act[0] && s.hitLinkPicked==2){s.hitLinkPicked=1;SetStatus("Hitmarker studio >>: Enter edits weapon profiles, geometry, colours and animation.");return kSTAY;}
		if(act[0] || act[1]) s.hitLinkPicked=0;
		else return kSTAY;
	}
	else if(s.page == 5 && act[1] && s.line == kLINE_COUNT-1)
	{
		s.hitLinkPicked=1;
		SetStatus("Hitmarker studio >>: Enter edits weapon profiles, geometry, colours and animation.");
		return kSTAY;
	}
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
	if(!s.teamsSynced && s.restored && GetTime() > 0.2f)
	{
		s.teamsSynced = true;
		if(s.mine.count("teams.colours") || s.mine.count("TeamColorTeamA") || s.mine.count("TeamColorTeamB") || s.mine.count("ScrambleTeamplayColors"))
			ApplyTeams(s);
	}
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

float LiveValue(const char *key)
{
	const int idx = LineOf(key);
	if(idx < 0) return 0.0f;
	const State &s = Current();
	if(!s.restored) return kLINES[idx].game;
	return ValueOf(s.mine, idx);
}
void SaveHitmarkers(const hitmarker::Settings&s)
{
	State&state=Current();
	const struct {const char*key;int value;} fields[]={
		{hitmarker::kKEY_SIZE,s.size},{hitmarker::kKEY_GAP,s.gap},{hitmarker::kKEY_STROKE,s.stroke},
		{hitmarker::kKEY_NORMAL,s.colour[0]},{hitmarker::kKEY_HEAVY,s.colour[1]},{hitmarker::kKEY_KILL,s.colour[2]},
		{hitmarker::kKEY_ANIMATE,s.animate?1:0}};
	for(const auto&f:fields)Put(state,LineOf(f.key),static_cast<float>(f.value));
	Store(state.mine);
}

} }
