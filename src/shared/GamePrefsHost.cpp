// The settings pages of Ctrl+. in the game (GamePrefsHost.h, GamePrefs.h):
// the panel's file, the game's variables and team colours, the profile's
// VRV-prefs.txt, the HUD's colours for the next mission (Runtime\Colours),
// the start-up settings (addon\LocalPrefs.ini) and the pages' copy for the
// main menu's Options (addon\VRV Menu, T-507). The panel's variables
// exist only once its file has run (reading one before that ends the game),
// so nothing reads them before a page first shows in a mission.
#include <ScriptUtils.h>
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <string>
#include <unordered_map>
#include "ClassicWrecks.h"
#include "GamePrefs.h"
#include "GaugeHud.h"
#include "GamePrefsHost.h"
#include "HitmarkerHost.h"
#include "DamageDirectionHost.h"
#include "AnnouncerHost.h"
#include "KillfeedHost.h"
#include "VideoEditingHost.h"
#include "FontToolHost.h"
#include "IFaceText.h"
#include "ProfilePath.h"
#include "PresentationDiskCache.h"
#include "VrvLog.h"
#include "VrvPreferences.h"
#include "PlayNowMenu.h"
#include "WorkshopBootstrap.h"
#include "CrosshairHost.h"
#include "CrosshairSize.h"
#include "CursorAsset.h"
#include "ExtrasHost.h"
#include "RuntimeSession.h"
#include "EngineRadarGrid.h"
#include "EngineMapHeading.h"
#include "EngineMapFog.h"
#include "EngineCheats.h"
#include "MapUtils.h"
#include <memory>

#pragma comment(lib, "user32.lib")
#pragma comment(lib, "gdi32.lib")

namespace vrv { namespace gameprefs {

namespace {

namespace fs = std::filesystem;

// Audit X (P0-B01): stage timings for the settings panel. The owner's live log
// measured 1,758 ms on the first Form page, so each stage of the build is
// logged separately when a build is slow. This is instrumentation only; the
// native IFace execution and the preview generation are timed apart.
std::uint64_t NowUs()
{
	return static_cast<std::uint64_t>(std::chrono::duration_cast<std::chrono::microseconds>(
		std::chrono::steady_clock::now().time_since_epoch()).count());
}

struct State
{
	bool made = false, menuScaled = false, restored = false, teamsSynced = false, rampActive = false;
	int page = 1;                  // the page shown (or last shown)
	int line = -1, button = 0;     // the picked button: its line (kLINES) and place
	int held[5] = {};              // ticks the arrows and Enter have been down
	bool backDown = false;
	int hitLinkPicked = 0;
    bool hotkeys = false;
    int hotkeyMode = 0;
	Values mine;                   // the player's (VRV-prefs.txt)
	float game[kLINE_COUNT] = {};  // the game's own values (the view's as this game's first mission found them)
	Look now = {};                 // the look this mission's HUD was made with
	Groups groups;                 // the game's colour groups
	ColourFiles sources;           // original colour-defining resources
	std::string shown[kLINE_COUNT];
	std::string raceShown[5];
	std::map<int, float> sliderShown;
	int slider = -1;
	bool sliderDirty = false;
	int viewStamp = 0, viewCommand = satrts::VIEW_EDIT_NONE;
	std::string radarError;
	std::string gridError;
	std::string stickError; // the map radar's heading stick (T-837)
	std::string experimentalError; // T-1018: write-failure reporting for VRV-experimental.txt
	int avionicsGridOverride = 0; // T-1018: RLD mode density override (0 = player setting)
	std::uint32_t revision = 1; // Bumped on any preference load/edit so hot overlays cache settings in O(1)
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
bool UsesExperimentalRadar(const Line &line)
{
	return std::strcmp(line.key, experimental::kRADAR_PREF) == 0 && VrvPreferences::ExperimentalPrimed() &&
		!IsNetworkOn() && DoesFileExist("vrv_heal_vars.cfg");
}
// A line's value as the player has it: their own, else the game's.
float Kept(const State &s, int line)
{
    if(UsesExperimentalRadar(kLINES[line])) return static_cast<float>(IFace_GetInteger(experimental::kRADAR_VAR));
    if(kLINES[line].target==kSCREEN)return static_cast<float>(IFace_GetInteger(kLINES[line].key));
	const auto found = s.mine.find(ValueKey(s.mine, kLINES[line].key));
	return found != s.mine.end() ? found->second : GameOf(s, line);
}
void Put(State &s, int line, float value)
{
    if(++s.revision > 16000000u) s.revision = 1;
    if(UsesExperimentalRadar(kLINES[line])) {
        const int next = value != 0.0f ? 1 : 0;
        if(IFace_GetInteger(experimental::kRADAR_VAR) != next) IFace_SetInteger(experimental::kRADAR_VAR, next);
        s.experimentalError = VrvPreferences::PollExperimental() ? std::string() :
            "Tactical Radar changed this mission; VRV-experimental.txt could not be saved.";
        if(!s.experimentalError.empty())
            VrvLog("Experimental settings: could not write VRV-experimental.txt");
        s.mine.erase(experimental::kRADAR_PREF);
        return;
    }
    if(kLINES[line].target==kSCREEN){IFace_SetInteger(kLINES[line].key,static_cast<int>(std::lround(value)));return;}
	if(kLINES[line].target==kRADAR)
	{
		s.mine[ValueKey(s.mine, kLINES[line].key)] = value;
		if(const int race = RaceEdited(s.mine); race >= 0)
			s.mine["race." + std::to_string(race) + ".radar.on"] = 1.0f;
		return;
	}
	// The colour, HUD-part and radar keys follow the race the Races page edits (GamePrefs.h ValueKey).
	const std::string key = ValueKey(s.mine, kLINES[line].key);
	if(value == GameOf(s, line)) s.mine.erase(key);
	else s.mine[key] = value;
	if(kLINES[line].target == kRADAR_GRID && RaceEdited(s.mine) >= 0)
		s.mine["race." + std::to_string(RaceEdited(s.mine)) + ".radar.on"] = 1.0f;
	if(!strcmp(kLINES[line].key,"numbers.palette"))combatvisuals::Palette(s.mine,static_cast<int>(value));
	else if(!strcmp(kLINES[line].key,"numbers.r") || !strcmp(kLINES[line].key,"numbers.g") || !strcmp(kLINES[line].key,"numbers.b") ||
	    !strcmp(kLINES[line].key,"numbers.hr") || !strcmp(kLINES[line].key,"numbers.hg") || !strcmp(kLINES[line].key,"numbers.hb"))s.mine["numbers.palette"]=4;
	SyncLinked(s.mine, kLINES[line].key);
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

void ApplyDamage(const State& s){vrv::damagedirection::SetSettings(vrv::damagedirection::SettingsFromValues(s.mine));}
void SaveScreen(){
    int profile[VrvPreferences::COUNT];VrvPreferences::Load(profile);
    VrvPreferences::Capture(profile,VrvPreferences::SCREEN,VrvPreferences::SCREEN_END);
    if(!VrvPreferences::Store(profile,true))VrvLog("Incoming damage: local Screen preferences could not be saved");
}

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
	const fs::path path = fs::path(folder) / kMENU_FILE;
	// P0-05: Stamp-cached MenuCfg generation. If preferences, preset, extras and
	// existing file size match our stamp, reuse the already-projected file bytes
	// directly instead of rebuilding and re-projecting the 437-line CFG on Tick 1.
	const int preset = PresetOf(LookOf(s.mine));
	const std::string extrasTxt = ReadAll(ProfileFile(L"VRV-extras.txt"));
	std::uint64_t sigHash = vrv::prescache::Fnv1a64(value, sizeof(value));
	sigHash ^= vrv::prescache::Fnv1a64(game, sizeof(game)) * 0x9e3779b97f4a7c15ULL;
	sigHash ^= vrv::prescache::Fnv1a64(extrasTxt.data(), extrasTxt.size()) * 0xbf58476d1ce4e5b9ULL;
	const std::string stampKey = "VRV_MENU_STAMP_V1|" + std::to_string(preset) + "|" + std::to_string(sigHash) + "|";
	const fs::path rtMenu = ProfileFile(L"Runtime");
	const fs::path stampPath = rtMenu.empty() ? fs::path() : (rtMenu / L"vrv_menu_stamp.txt");
	std::error_code szErr;
	if(!stampPath.empty() && fs::is_regular_file(path, szErr))
	{
		const std::string expectedStamp = stampKey + std::to_string(fs::file_size(path, szErr));
		if(ReadAll(stampPath) == expectedStamp)
		{
			const std::string existing = ReadAll(path);
			if(!existing.empty())
			{
				vrv::playnow::RefreshSessions({ { kMENU_FILE, existing } });
				return;
			}
		}
	}
	const std::string text = vrv::uistyle::Project(MenuCfg(value, game, preset));
	const bool wroteOk = (ReadAll(path) == text) || WriteAll(path, text);
	if(!wroteOk) VrvLog("Settings: could not write %ls", path.c_str());
	else if(!stampPath.empty())
	{
		std::error_code dirErr;
		fs::create_directories(stampPath.parent_path(), dirErr);
		WriteAll(stampPath, stampKey + std::to_string(text.size()));
	}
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
	bool poseChanged = false;
	const int viewPick=IFace_GetInteger(kMENU_VIEW_PICK);
	IFace_SetInteger(kMENU_VIEW_PICK,-1);
	if(viewPick>=satrts::VIEW_GAME && viewPick<=satrts::VIEW_CUSTOM)
	{
		// Preset events also update comparison twins. Keep their pose fields
		// before detecting a subsequent shell-slider edit against those twins.
		for(int i=0;i<kLINE_COUNT;++i) if(IsViewPose(kLINES[i].key)) {
			const Line &l=kLINES[i];
			const float v=MenuValue(l,IFace_GetInteger(MenuVar(i).c_str()));
			if(v>=l.low && v<=l.high) Put(s,i,v);
		}
	}
	bool teams = false, wave = false, ramp = false, hit = false, damage = false, screen = false;
	bool bloodRgb = false, bloodMode = false, pilotRgb = false, pilotMode = false;
	for(int i = 0; i < kLINE_COUNT; ++i)
	{
		const Line &l = kLINES[i];
		// T-842: a line the menu leaves out has no variable there to read.
		if(IsPreset(l) || !InMenu(l) || !strcmp(l.key, vrv::hitmarker::kKEY_PREVIEW)) continue;
		const int now = IFace_GetInteger(MenuVar(i).c_str()), was = IFace_GetInteger(MenuWas(i).c_str());
		const float v = MenuValue(l, now);
		if(now == was || !(v >= l.low && v <= l.high)) continue;
		Put(s, i, v);
		poseChanged=poseChanged || IsViewPose(l.key);
		if(IsBloodRgbKey(l.key)) bloodRgb = true;
		if(IsPilotRgbKey(l.key)) pilotRgb = true;
		if(!strcmp(l.key, "holes.bloodteam")) bloodMode = true;
		if(!strcmp(l.key, "holes.pilotteam")) pilotMode = true;
		// As the panel's press: the game's own again too.
		if(l.target == kLIVE)
		{
			if(IsWave(l)) wave = true;
			else if(IsViewRamp(l)) ramp = true;
			else if(IsThird(l)) vrv::thirdperson::SetValues(s.mine);
			else if(IsCombatVisual(l)) { vrv::decals::Edited(s.mine, nullptr); vrv::combatvisuals::SetValues(s.mine); }
			else if(!IsSat(l) && !IsAvionics(l)) IFace_SetFloat(l.key, v);
		}
		else if(l.target == kTEAMS) teams = true;
		else if(l.target == kHIT) hit = true;
        else if(l.target == kDAMAGE) damage = true;
        else if(l.target == kSCREEN) screen = true;
		IFace_SetInteger(MenuWas(i).c_str(), now);
		VrvLog("Settings: main menu Options: %s %d -> %d", l.key, was, now);
		++changed;
	}
	if(teams) ApplyTeams(s);
	if(wave) ApplyWave(s);
	if(ramp) ApplyViewRamp(s);
	if(hit) ApplyHitmarkers(s);
    if(damage) ApplyDamage(s);
    if(screen) SaveScreen();
	auto syncRgbMode = [&](bool editedRgb, bool editedMode, const char *modeKey) {
		if(editedRgb && !editedMode) {
			const int modeLine = LineOf(modeKey);
			if(modeLine >= 0) { Put(s, modeLine, 0.f); vrv::combatvisuals::SetValues(s.mine); ++changed; }
		}
	};
	syncRgbMode(bloodRgb, bloodMode, "holes.bloodteam");
	syncRgbMode(pilotRgb, pilotMode, "holes.pilotteam");
	if(poseChanged) { NormalizeCameraValues(s.mine,"sat.pitch"); ++changed; }
	else if(viewPick>=satrts::VIEW_GAME && viewPick<=satrts::VIEW_CUSTOM) {
		PutView(s.mine,satrts::WithViewPreset(ViewOf(s.mine),viewPick));
		++changed;
	}
	else NormalizeCameraValues(s.mine);
	return changed;
}

bool Store(const Values &values)
{
	if(++Current().revision > 16000000u) Current().revision = 1;
	const fs::path path = ProfileFile(L"VRV-prefs.txt");
	const bool saved = !path.empty() && WriteAll(path, Text(values));
	if(!saved) VrvLog("Settings: could not write %ls", path.c_str());
	WriteMenu(Current());
	return saved;
}

void ViewEdited(State &s, const char *key)
{
	NormalizeCameraValues(s.mine, key);
	if(strcmp(key,"sat.view") && !IsViewPose(key)) return;
	s.viewStamp = (s.viewStamp + 1) & 65535;
	s.viewCommand = !strcmp(key,"sat.view") ? satrts::VIEW_APPLY_PRESET :
		!strcmp(key,"sat.pitch") ? satrts::VIEW_EDIT_PITCH : !strcmp(key,"sat.yaw") ? satrts::VIEW_EDIT_YAW :
		!strcmp(key,"sat.height") ? satrts::VIEW_EDIT_HEIGHT : !strcmp(key,"sat.fov") ? satrts::VIEW_EDIT_FOV :
		!strcmp(key,"sat.zoom") ? satrts::VIEW_EDIT_ZOOM : satrts::VIEW_EDIT_LIMITS;
}

void SetStatus(const std::string &text);
void ApplyRaceProfiles(State &s)
{
	const int playRace = PlayRace(s.mine);
	const int retRace = playRace >= 0 ? playRace : RaceOfReticle(s.mine);
	crosshair::RaceProfile rp;
	if(playRace >= 0) rp = RaceCrosshair(s.mine, playRace);
	else if(retRace >= 0)
	{
		rp.active = true;
		rp.retOn = true;
		rp.retTint = RaceReticle(s.mine, retRace);
	}
	vrv::crosshair::SetRaceProfile(rp);
	vrv::extras::SetRaceOverrides(playRace >= 0 ? RaceExtras(s.mine, playRace) : extras::RaceOverrides{});
	vrv::extras::SyncRaceOverrides();
	vrv::fonttool::ApplyRaceFonts(playRace, playRace >= 0 && RaceFontsOn(s.mine, playRace));
}
bool ApplyGridDensity(State &s)
{
	const int radarRace = PlayRadarRace(s.mine);
	const int savedDensity = static_cast<int>(std::floor(RadarValue(s.mine, radarRace, "radar.grid.density") + 0.5f));
	const int density = s.avionicsGridOverride > 0 ? s.avionicsGridOverride : savedDensity;
	const bool airLine = RadarValue(s.mine, radarRace, "radar.air.line") != 0.0f;
	const bool ok = vrv::radargrid::renderer.Apply(density, airLine);
	vrv::radargrid::renderer.SetRoutes(true);
	s.gridError = ok ? "" : "Radar grid unavailable; saved selection was not applied.";
	if(!ok) VrvLog("Radar grid: native adapter unavailable; requested density %d, airborne line %d", density, airLine ? 1 : 0);
	// T-837: the map radar's heading stick (EngineMapHeading.h); T-847: its
	// tip at the player's radar range instead.
	const int stick = static_cast<int>(std::floor(RadarValue(s.mine, radarRace, "radar.map.stick") + 0.5f));
	const bool reach = RadarValue(s.mine, radarRace, "radar.map.reach") != 0.0f;
	vrv::mapheading::stick.Reach(reach);
	s.stickError = vrv::mapheading::stick.Set(stick) ? "" : "Map stick unavailable on this game build; the stock stick stays.";
	if(!s.stickError.empty()) VrvLog("Map radar: heading stick patch unavailable; requested %d %%, radar reach %d", stick, reach ? 1 : 0);
	return ok;
}
// Read the original sprite from the selected preset, never from our own
// projected override: repeated edits must not compound the tint.
std::string RadarSpriteSource(const State &s, int race = -2)
{
	const auto &style = hudtune::kSTYLES[RadarStyle(s.mine, true, race)];
	if(style.rim) return Resource(style.rim);
	wchar_t exe[MAX_PATH] = {};
	if(!GetModuleFileNameW(nullptr, exe, MAX_PATH)) return {};
	return ReadAll(fs::path(exe).parent_path() / L"bz2r_res" / L"baked" / L"HUD" / L"ihrad00.dds");
}
crosshair::Picture MakeRadarLinesPicture(const Values &values, int race, int densityPercent)
{
	crosshair::Picture lines;
	lines.w = 96; lines.h = 80; lines.srgb = true; lines.rgba.resize(96 * 80 * 4, 0);
	uint8_t r, g, b;
	RadarLineColour(values, r, g, b, race);
	const int percent = densityPercent > 0 ? densityPercent : vrv::radargrid::Standard;
	int xStep = (12 * 100 + percent / 2) / percent; if(xStep < 2) xStep = 2;
	int yStep = (10 * 100 + percent / 2) / percent; if(yStep < 2) yStep = 2;
	for(int y = 0; y < 80; ++y) for(int x = 0; x < 96; ++x) if(y % yStep == 0 || x % xStep == 0)
	{
		const size_t at = static_cast<size_t>(y * 96 + x) * 4;
		lines.rgba[at] = r; lines.rgba[at + 1] = g; lines.rgba[at + 2] = b; lines.rgba[at + 3] = 255;
	}
	return lines;
}
struct RadarPreview {
	std::unique_ptr<runtime::RuntimeSession> session;
	std::string stream, lines, sprite, panel, signature;
};
RadarPreview &RadarPreviewState() { static RadarPreview preview; return preview; }
void MakeRadarPreview(const State &s)
{
	auto &p = RadarPreviewState();
	const int picked = RacePicked(s.mine);
	const crosshair::Snapshot snap = vrv::crosshair::CurrentSnapshot();
	const std::string fontSummary = vrv::fonttool::RaceFontSummary(picked, RaceFontsOn(s.mine, picked));
	std::string signature;
	for(const auto &entry : s.mine)
		if(entry.first.compare(0, 6, "radar.") == 0 || entry.first.compare(0, 5, "race.") == 0 || entry.first.compare(0, 7, "colour.") == 0)
			signature += entry.first + "=" + std::to_string(entry.second) + ";";
	const int density = vrv::radargrid::renderer.Effective();
	signature += "effective-grid=" + std::to_string(density);
	signature += ";xh=" + std::to_string(snap.pack) + "," + std::to_string(snap.size) + "," + std::to_string(snap.cursorSize) + "," + std::to_string(snap.cursorSource);
	signature += "," + std::to_string(snap.reticleTint.mode) + "," + std::to_string(snap.reticleTint.hue) + "," + std::to_string(snap.reticleTint.saturation) + "," + std::to_string(snap.reticleTint.light);
	signature += "," + std::to_string(snap.cursorTint.mode) + "," + std::to_string(snap.cursorTint.hue) + "," + std::to_string(snap.cursorTint.saturation) + "," + std::to_string(snap.cursorTint.light);
	signature += ";font=" + fontSummary;
	if(p.session && p.signature == signature) return;
	const std::uint64_t tStart = NowUs();
	try {
		const fs::path root = ProfileFile(L"Runtime");
		if(root.empty() || !fs::is_directory(root)) return;
		const std::string suffix = std::to_string(GetTickCount64());
		std::vector<std::pair<std::string, std::string>> blobs;
		std::string lineName, spriteName;
		// Page 8 radar previews (follows the edited race when Race HUD is On, else global).
		const int page8Density = RaceEdited(s.mine) >= 0 ? static_cast<int>(std::floor(RadarValue(s.mine, -2, "radar.grid.density") + 0.5f)) : density;
		lineName = "vrv_radar_lines_" + suffix + ".dds";
		blobs.push_back({ lineName, crosshair::PictureDds(MakeRadarLinesPicture(s.mine, -2, page8Density)) });
		crosshair::Picture sprite;
		if(crosshair::DecodeDds(RadarSpriteSource(s, -2), sprite) && sprite.w == 512 && sprite.h == 512)
		{
			crosshair::Colour(sprite, RadarTint(s.mine, true, -2));
			spriteName = "vrv_radar_sprite_" + suffix + ".dds";
			blobs.push_back({ spriteName, crosshair::PictureDds(sprite) });
		}
		// Page 12 Races live previews (radar lines, radar rim, crosshair, cursor, font sample).
		RacePreviewFiles raceFiles;
		const int raceDensity = static_cast<int>(std::floor(RadarValue(s.mine, picked, "radar.grid.density") + 0.5f));
		raceFiles.radarLines = "vrv_race_radar_lines_" + suffix + ".dds";
		blobs.push_back({ raceFiles.radarLines, crosshair::PictureDds(MakeRadarLinesPicture(s.mine, picked, raceDensity)) });
		crosshair::Picture raceSprite;
		if(crosshair::DecodeDds(RadarSpriteSource(s, picked), raceSprite) && raceSprite.w == 512 && raceSprite.h == 512)
		{
			crosshair::Colour(raceSprite, RadarTint(s.mine, true, picked));
			raceFiles.radarSprite = "vrv_race_radar_sprite_" + suffix + ".dds";
			blobs.push_back({ raceFiles.radarSprite, crosshair::PictureDds(raceSprite) });
		}
		const Look raceLook = LookOf(s.mine, picked);
		uint8_t themeRgb[3] = { 0, 112, 224 };
		vrv::crosshair::ThemeCursorRgb(raceLook.mode, raceLook.hue, raceLook.saturation, raceLook.brightness,
			raceLook.red, raceLook.green, raceLook.blue, themeRgb[0], themeRgb[1], themeRgb[2]);
		const crosshair::RaceProfile rp = RaceCrosshair(s.mine, picked);
		const extras::RaceOverrides eo = RaceExtras(s.mine, picked);
		const int effPack = rp.pack >= 0 ? rp.pack : snap.pack;
		const int effSize = rp.size > 0 ? rp.size : snap.size;
		const crosshair::Tint effRetTint = rp.retOn ? rp.retTint : snap.reticleTint;
		crosshair::Picture retPic;
		if(vrv::crosshair::RenderRaceReticlePreview(effPack, effSize, effRetTint, themeRgb, retPic))
		{
			raceFiles.reticle = "vrv_race_reticle_" + suffix + ".dds";
			blobs.push_back({ raceFiles.reticle, crosshair::PictureDds(retPic) });
		}
		const int effCurSize = rp.curSize > 0 ? rp.curSize : snap.cursorSize;
		const crosshair::Tint effCurTint = rp.curOn ? rp.curTint : snap.cursorTint;
		const int effCurSrc = eo.cursor >= 0 ? eo.cursor : snap.cursorSource;
		crosshair::Picture curPic;
		if(vrv::crosshair::RenderRaceCursorPreview(effCurSize, effCurTint, effCurSrc, themeRgb, curPic))
		{
			raceFiles.cursor = "vrv_race_cursor_" + suffix + ".dds";
			blobs.push_back({ raceFiles.cursor, crosshair::PictureDds(curPic) });
		}
		Rgba fontFg = Find(s.groups, "COMMANDTEXT", 0, 0), fontBg = Find(s.groups, "COMMANDTEXT", 1, 0);
		if(!Plain(raceLook) && raceLook.parts[0])
		{
			fontFg = LookColour(s.groups, raceLook, "COMMANDTEXT", 0, 0);
			fontBg = LookColour(s.groups, raceLook, "COMMANDTEXT", 1, 0);
		}
		fontFg = ReadableInk(fontFg, fontBg);
		std::string fontDds;
		if(vrv::fonttool::RenderRaceFontPreview(picked, RaceFontsOn(s.mine, picked), kRACE_NAMES[picked],
			fontFg.r, fontFg.g, fontFg.b, fontBg.r, fontBg.g, fontBg.b, fontDds))
		{
			raceFiles.font = "vrv_race_font_" + suffix + ".dds";
			blobs.push_back({ raceFiles.font, std::move(fontDds) });
		}
		const std::string panelName = "vrv_radar_panel_" + suffix + ".cfg";
		blobs.push_back({ panelName, PanelCfg(lineName, spriteName, vrv::fonttool::OwnFont(), raceFiles) });
		const std::uint64_t tRender = NowUs();
		std::vector<std::string> names;
		names.reserve(blobs.size());
		for(const auto &b : blobs) names.push_back(b.first);
		auto session = std::make_unique<runtime::RuntimeSession>(root, names);
		for(const auto &b : blobs) if(!WriteAll(session->Path() / b.first, b.second)) return;
		const std::uint64_t tWrite = NowUs();
		const std::string stream = "vrv_radar_preview_" + suffix;
		const std::string mount = "ConfigureFileSystem(){ConfigureStream(\"" + stream + "\"){AddDirRecurse(\"@mydocsdir\\Runtime\\" + session->Path().filename().string() + "\");AddStream(\"vrv_runtime\");}SetActiveStream(\"" + stream + "\");}";
		session->RetainFiles();
		if(!ExecRuntimeCfg(mount)) return;
		const std::uint64_t tMount = NowUs();
		if(p.session && ExecRuntimeCfg("ConfigureFileSystem(){DeleteStream(\"" + p.stream + "\");}")) p.session->RemoveFilesOnRelease();
		const std::uint64_t tRelease = NowUs();
		// A slider move rebuilds this preview; the split names the expensive
		// half when the owner's 118-128 ms setting operations appear again.
		if(tRelease - tStart >= 20000)
			VrvLog("Radar preview: built in %llu ms (render %llu, write %llu, mount %llu, release %llu; %zu file(s))",
				static_cast<unsigned long long>((tRelease - tStart) / 1000),
				static_cast<unsigned long long>((tRender - tStart) / 1000),
				static_cast<unsigned long long>((tWrite - tRender) / 1000),
				static_cast<unsigned long long>((tMount - tWrite) / 1000),
				static_cast<unsigned long long>((tRelease - tMount) / 1000), blobs.size());
		p.session = std::move(session); p.stream = stream; p.lines = lineName; p.sprite = spriteName; p.panel = panelName; p.signature = signature;
	} catch(const std::exception &e) { VrvLog("Radar colours preview: %s", e.what()); }
}
void ApplyRadarColours(State &s, bool saveSprite)
{
	s.radarError.clear();
	const int radarRace = PlayRadarRace(s.mine);
	if(OwnsRadar(s.mine, false, radarRace)) {
		uint8_t r, g, b; RadarLineColour(s.mine, r, g, b, radarRace);
		const int rgb[] = { r, g, b };
		for(int c = 0; c < 3; ++c) if(IFace_GetInteger(hudtune::kSTYLE_COLOURS[c]) != rgb[c])
			IFace_SetInteger(hudtune::kSTYLE_COLOURS[c], rgb[c]);
	}
	if(!saveSprite || !OwnsRadar(s.mine, true, radarRace)) return;
	const fs::path profile = ProfileFile(L"addon");
	if(profile.empty()) { s.radarError = "Radar sprite not saved: no profile folder."; return; }
	const fs::path folder = profile / hudtune::kRIM_FOLDER, path = folder / hudtune::kRIM_FILE;
	const auto tint = RadarTint(s.mine, true, radarRace);
	std::error_code error;
	if(!RadarStyle(s.mine, true, radarRace) && crosshair::Plain(tint)) {
		fs::remove(path, error); // only VRV's exact owned override
		if(error) s.radarError = "Radar sprite reset failed: could not remove VRV's override.";
		return;
	}
	const std::string rawSource = RadarSpriteSource(s, radarRace);
	const std::string radarStampKey = "VRV_RADAR_STAMP_V1|" +
		std::to_string(RadarStyle(s.mine, true, radarRace)) + "|" +
		std::to_string(tint.mode) + "," + std::to_string(tint.hue) + "," +
		std::to_string(tint.saturation) + "," + std::to_string(tint.light) + "|" +
		std::to_string(rawSource.size()) + ":" +
		std::to_string(vrv::prescache::Fnv1a64(rawSource.data(), rawSource.size())) + "|";
	const fs::path rtRadar = ProfileFile(L"Runtime");
	const fs::path radarStampPath = rtRadar.empty() ? fs::path() : (rtRadar / L"vrv_radar_stamp.txt");
	if(!radarStampPath.empty() && fs::is_regular_file(path, error)) {
		const std::string expected = radarStampKey + std::to_string(fs::file_size(path, error));
		if(ReadAll(radarStampPath) == expected) return;
	}
	crosshair::Picture picture;
	if(!crosshair::DecodeDds(rawSource, picture)) {
		s.radarError = "Radar sprite not saved: could not decode the original texture.";
		VrvLog("Radar colours: could not decode the original radar sprite"); return;
	}
	crosshair::Colour(picture, tint);
	const std::string bytes = crosshair::PictureDds(picture);
	if(ReadAll(path) != bytes) {
		fs::create_directories(folder, error);
		if(error || !WriteAll(path, bytes)) { s.radarError = "Radar sprite not saved: could not write the profile override."; VrvLog("Radar colours: could not write %ls", path.c_str()); return; }
	}
	if(!radarStampPath.empty()) {
		fs::create_directories(radarStampPath.parent_path(), error);
		WriteAll(radarStampPath, radarStampKey + std::to_string(bytes.size()));
	}
}
void AdoptLegacyRadar(State &s)
{
	if(OwnsRadar(s.mine,false)) return;
	crosshair::Tint tint;
	const std::string old=ReadAll(ProfileFile(L"VRV-crosshair.txt"));
	if(!crosshair::ParseTintLine(old,crosshair::kTINT_RADAR,tint) || crosshair::Plain(tint)) return;
	s.mine["radar.lines.style"]=1; // the old crosshair page tinted stock grey
	for(int f=0;f<4;++f) s.mine[RadarKey(false,crosshair::kTINT_FIELDS[f])]=static_cast<float>(crosshair::TintField(tint,f));
	Store(s.mine);
}
void Remake(State &s);
void EndSlider(State &s)
{
	const int line = s.slider;
	const bool radar = line >= 0 && kLINES[line].target == kRADAR;
	const bool visual = line >= 0 && IsCombatVisual(kLINES[line]);
	s.slider = -1;
	if(!s.sliderDirty) return;
	s.sliderDirty = false;
	const bool saved = Store(s.mine);
	if(radar) { ApplyRadarColours(s,true); Remake(s); SetStatus(!s.radarError.empty()?s.radarError:saved ? "Radar saved: lines live; full sprite and background after restarting game." : "Radar changed this mission; VRV-prefs.txt could not be saved."); return; }
	if(visual) {
		SetStatus(saved ? "Blood setting applied and saved in VRV-prefs.txt." :
			"Blood setting applied this mission; VRV-prefs.txt could not be saved.");
		return;
	}
	SetStatus(saved ? "Camera value applied and saved in VRV-prefs.txt." :
		"Camera value applied this mission; VRV-prefs.txt could not be saved.");
}

void Slide(State &s, float x, bool force)
{
	const Line &l = kLINES[s.slider];
	const float value = SliderValue(l,x);
	if(!force && value == ValueOf(s.mine,s.slider)) return;
	const Values before = s.mine;
	if(l.set == SET_RADAR_DENSITY) {
		// The slider is continuous; the grid is not. It lands on the nearer stop
		// and that stop is applied while dragging.
		Put(s,s.slider,static_cast<float>(vrv::RadarDensityStop(static_cast<int>(value))));
		ApplyGridDensity(s);
	}
	else Put(s,s.slider,value);
	if(l.target == kRADAR) ApplyRadarColours(s,false);
	else if(l.set == SET_RADAR_DENSITY) {}
	else if(IsThird(l)) vrv::thirdperson::SetValues(s.mine);
	else if(IsCombatVisual(l)) {
		if(const char *modeKey = BloodModeKeyForRgb(l.key)) {
			const int modeLine = LineOf(modeKey);
			if(modeLine >= 0) Put(s, modeLine, 0.f);
		}
		vrv::decals::Edited(s.mine,nullptr); vrv::combatvisuals::SetValues(s.mine);
	}
	else ViewEdited(s,l.key);
	s.sliderDirty = s.sliderDirty || before != s.mine;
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
	// The palette of the race the player played last (PlayLook): the game makes
	// its HUD as a mission starts, so it has to be here before that mission.
	const Look l = PlayLook(s.mine);
	const int race = PlayRace(s.mine);
	uint8_t themeR = 0, themeG = 112, themeB = 224;
	vrv::crosshair::ThemeCursorRgb(l.mode, l.hue, l.saturation, l.brightness, l.red, l.green, l.blue, themeR, themeG, themeB);
	vrv::crosshair::SetThemeCursorRgb(themeR, themeG, themeB);
	int cursorPx = 0;
	std::string cursorName, cursorBytes;
	const bool hasCursorAsset = vrv::crosshair::ActiveCursorAsset(cursorPx, cursorName, cursorBytes);
	const ColourFiles colours = ProjectColourParts(s.sources, l);
	// The Font Tool's roles (FontTool.h): here only those whose files the
	// engine has indexed, in a menu session only those the session holds.
	const fs::path fontFolder = folder / fonts::kFOLDER;
	const fonts::Applied applied = fonts::ReadApplied(fontFolder);
	ColourFiles files = WithFonts(colours, fonts::Resolvable(applied, [](const std::string &name) { return DoesFileExist(name.c_str()) != 0; }));
	for(auto& file:files)file.second=vrv::uistyle::Project(std::move(file.second));
	// T-1013: keep bzgame_weapon.cfg grown in Runtime\Colours and startup
	// sessions so restarts and HUD Extra switches load the 5-row WeaponPanel
	// before BuildMission.
	const std::string weaponRaw = NextGameFile("bzgame_weapon.cfg");
	const std::string weaponGrown = weaponRaw.empty() ? std::string() : vrv::uistyle::Project(vrv::hud::GrowWeaponPanel(weaponRaw));
	if(!weaponGrown.empty()) files["bzgame_weapon.cfg"] = weaponGrown;
	// T-997: only patch ConfigureCursors when the exact size-scoped cursor DDS
	// is co-written into Runtime\Colours (prevents 0xC0000094 divide-by-zero in
	// cursor.cpp when returning to Shell after resizing the cursor in-game).
	fs::remove(folder / L"vrv_cursor.dds", error);
	for(int z = 1; z <= vrv::crosshair::kSIZE_COUNT; ++z)
	{
		const std::string oldName = vrv::crosshair::CursorDdsName(vrv::crosshair::CursorPixels(z));
		if(!hasCursorAsset || oldName != cursorName) fs::remove(folder / oldName, error);
	}
	if(hasCursorAsset)
	{
		files[cursorName] = cursorBytes;
		vrv::crosshair::PatchCursorConfig(files, cursorPx);
	}
	unsigned changed = 0;
	for(const auto &file : files)
	{
		const fs::path path = folder / file.first;
		if(ReadAll(path) == file.second) continue;
		if(!WriteAll(path, file.second)) VrvLog("Settings: could not write %ls", path.c_str());
		else ++changed;
	}
	const auto fontFiles = fonts::AppliedFiles(fontFolder, applied.roles);
	vrv::playnow::RefreshSessions([&](const fs::path &session) {
		ColourFiles out = WithFonts(colours, fonts::Resolvable(applied, [&](const std::string &name) { std::error_code e; return fs::is_regular_file(session / name, e); }));
		for(auto& file:out)file.second=vrv::uistyle::Project(std::move(file.second));
		if(hasCursorAsset)
		{
			std::error_code e;
			if(fs::is_regular_file(session / cursorName, e))
			{
				out[cursorName] = cursorBytes;
				vrv::crosshair::PatchCursorConfig(out, cursorPx);
			}
			else
			{
				for(int z = 1; z <= vrv::crosshair::kSIZE_COUNT; ++z)
				{
					const int sessionPx = vrv::crosshair::CursorPixels(z);
					const std::string sessionName = vrv::crosshair::CursorDdsName(sessionPx);
					if(fs::is_regular_file(session / sessionName, e))
					{
						vrv::crosshair::PatchCursorConfig(out, sessionPx);
						break;
					}
				}
			}
		}
		if(!weaponGrown.empty()) out["bzgame_weapon.cfg"] = weaponGrown;
		out.insert(fontFiles.begin(), fontFiles.end());
		return out;
	});
	if(changed) VrvLog("Settings: HUD colours %s for the next mission and menu (%u resource files; %s)",
		LookName(l), changed, race < 0 ? "the player's own palette" : kRACE_NAMES[race]);
}

// ---- The panel ----

float Now(const State &s, int line)
{
	const Line &l = kLINES[line];
	if(UsesExperimentalRadar(l)) return Kept(s, line);
	if(l.target==kSCREEN)return static_cast<float>(IFace_GetInteger(l.key));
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
void ShowRacePreviewText(State &s)
{
	const int picked = RacePicked(s.mine);
	const bool raceOn = Stored(s.mine, "race." + std::to_string(picked) + ".on", 0.0f) != 0.0f;
	const bool hudOn = RaceColoursOn(s.mine);
	const Look raceLook = LookOf(s.mine, picked);
	const int playRace = PlayRace(s.mine);
	int partsOn = 0;
	for(int p = 0; p < kPARTS; ++p) if(raceLook.parts[p]) ++partsOn;
	const int lStyle = RadarStyle(s.mine, false, picked), sStyle = RadarStyle(s.mine, true, picked);
	const int gridPct = static_cast<int>(std::floor(RadarValue(s.mine, picked, "radar.grid.density") + 0.5f));
	const crosshair::RaceProfile rp = RaceCrosshair(s.mine, picked);
	const crosshair::Snapshot snap = vrv::crosshair::CurrentSnapshot();
	const int effPack = rp.pack >= 0 ? rp.pack : snap.pack;
	const int effSize = rp.size > 0 ? rp.size : snap.size;
	const int effCurSize = rp.curSize > 0 ? rp.curSize : snap.cursorSize;
	const extras::RaceOverrides eo = RaceExtras(s.mine, picked);
	const char *const bzuiNames[] = { "Base", "Stock", "BZ1", "Mirr" };
	const char *const iconNames[] = { "Base", "Std", "Grey", "Old", "OldG" };
	const char *const triNames[] = { "Base", "Off", "On" };
	const auto clampIdx = [](int v, int lo, int hi) { return v < lo ? lo : (v > hi ? hi : v); };
	const std::string packLabel = effPack == 0 ? "Stock" : (effPack > 0 && effPack < crosshair::kPACK_COUNT ? crosshair::kPACKS[effPack].label : "Std");
	const std::string texts[5] = {
		Said("%s live preview (%s, %s) | %s",
			kRACE_NAMES[picked],
			!hudOn ? "Race HUD off" : (raceOn ? "ACTIVE" : "inactive"),
			LookName(raceLook),
			playRace >= 0 ? (std::string("Playing: ") + kRACE_NAMES[playRace]).c_str() : "Playing: global"),
		Said("Radar: %s (%s/%s %d%%)",
			RaceHasRadar(s.mine, picked) ? "Own" : "Base",
			hudtune::kSTYLES[lStyle].label, hudtune::kSTYLES[sStyle].label, gridPct),
		Said("UI:%s Icn:%s Gg:%s Cur:%s Bk:%s",
			bzuiNames[clampIdx(eo.bzui + 1, 0, 3)],
			iconNames[clampIdx(eo.icons + 1, 0, 4)],
			triNames[clampIdx(eo.gauge + 1, 0, 2)],
			triNames[clampIdx(eo.cursor + 1, 0, 2)],
			triNames[clampIdx(eo.blackout + 1, 0, 2)]),
		Said("XH:%s %d%% | Cur:%s %d%% | Parts:%d/5",
			packLabel.c_str(), effSize * 25,
			rp.curOn ? kSETS[SET_TINT_MODE].labels[clampIdx(rp.curTint.mode, 0, 3)] : "Base",
			effCurSize * 25, partsOn),
		std::string("Fonts: ") + vrv::fonttool::RaceFontSummary(picked, RaceFontsOn(s.mine, picked)),
	};
	for(int k = 0; k < 5; ++k)
	{
		const std::string fitted = vrv::iface::Fit(texts[k]);
		if(fitted == s.raceShown[k]) continue;
		IFace_SetString(kRACE_PREVIEW_VARS[k], fitted.c_str());
		s.raceShown[k] = fitted;
	}
}
void ShowValues(State &s)
{
	for(int i = 0; i < kLINE_COUNT; ++i)
	{
		if(HasLiveSlider(kLINES[i]))
		{
			const float value=Now(s,i);
			const auto prior=s.sliderShown.find(i);
			if(prior==s.sliderShown.end() || prior->second!=value) {
				IFace_SetFloat((kSLIDER_VAR+std::to_string(i)).c_str(),value);
				s.sliderShown[i]=value;
			}
		}
		const std::string text = ValueText(s, i);
		if(text == s.shown[i]) continue;
		IFace_SetString((kVALUE_VAR + std::to_string(i)).c_str(), text.c_str());
		s.shown[i] = text;
	}
	ShowRacePreviewText(s);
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
        if(p == s.page && !s.hotkeys && !shown) IFace_Activate(name);
        else if((p != s.page || s.hotkeys) && shown) IFace_Deactivate(name);
	}
    const std::string root=std::string(kWINDOW+1)+".Hotkeys";
    if(s.hotkeys != (IFace_IsActive(root.c_str())!=0)) {if(s.hotkeys)IFace_Activate(root.c_str());else IFace_Deactivate(root.c_str());}
    for(int m=0;m<hotkeys::Count;++m){
        const std::string name=root+".ModePage"+std::to_string(m);
        const bool show=s.hotkeys&&s.hotkeyMode==m;
        if(show != (IFace_IsActive(name.c_str())!=0)){if(show)IFace_Activate(name.c_str());else IFace_Deactivate(name.c_str());}
    }
}
// The panel's file, after its preview's groups (the look now and after).
bool Make(State &s, bool menuScaled)
{
	if(!DoesFileExist(kPANEL_FILE)) return false;
	const std::uint64_t tStart = NowUs();
	const Look raceLook = LookOf(s.mine, RacePicked(s.mine));
	if(!ExecRuntimeCfg(SwatchGroups(s.groups, s.now, LookOf(s.mine), &raceLook))) return false;
	const std::uint64_t tSwatches = NowUs();
	MakeRadarPreview(s);
	const std::uint64_t tPreview = NowUs();
	auto &preview=RadarPreviewState();
	// ExecRuntimeCfg owns a 4096-byte mount file. The full panel is already
	// indexed in the preview session; execute that CFG by name instead. Only
	// one stream is active: a layer mounted since (Killfeed, hitmarkers, bars)
	// hides the preview's files, and Exec of a file not found aborts the game
	// (T-653). The preview's stream goes first; still not found, the plain panel.
	const bool own=!preview.panel.empty() && ExecRuntimeCfg("ConfigureFileSystem(){SetActiveStream(\""+preview.stream+"\");}") &&
		DoesFileExist(preview.panel.c_str());
	const std::uint64_t tStream = NowUs();
	if(!own && !preview.panel.empty()) { VrvLog("Radar colours preview: %s is not found; the plain panel",preview.panel.c_str()); preview.signature.clear(); }
	if(!own && !DoesFileExist(kPANEL_FILE)) return false;
	// Play (Ctrl+.) runs on the HUD scale domain (IFace_Exec); Escape menu runs
	// on the 854x480 menu canvas (IFace_ExecScaled(..., true)). Mounting with
	// menuScaled=true in play shrinks the window to ~1 px/unit with huge text.
	const char *cfg = own ? preview.panel.c_str() : kPANEL_FILE;
	if(menuScaled) IFace_ExecScaled(cfg, true);
	else IFace_Exec(cfg);
	const std::uint64_t tExec = NowUs();
	// The page's own first build is the one the owner saw as 1,758 ms. Split
	// it so a slow one names the stage instead of the whole panel.
	if(tExec - tStart >= 20000)
		VrvLog("Settings panel: made in %llu ms (swatches %llu, preview %llu, stream %llu, native exec %llu, menu %d, cfg %s)",
			static_cast<unsigned long long>((tExec - tStart) / 1000),
			static_cast<unsigned long long>((tSwatches - tStart) / 1000),
			static_cast<unsigned long long>((tPreview - tSwatches) / 1000),
			static_cast<unsigned long long>((tStream - tPreview) / 1000),
			static_cast<unsigned long long>((tExec - tStream) / 1000),
			menuScaled ? 1 : 0, cfg);
#ifdef VRV_TEST_HOOKS
	VrvLog("TEST prefs panel: made from %s (menuScaled %d)", cfg, menuScaled ? 1 : 0);
#endif
	for(std::string &t : s.shown) t.clear();
	for(std::string &t : s.raceShown) t.clear();
	s.sliderShown.clear();
	s.made = true;
	s.menuScaled = menuScaled;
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
	const std::uint64_t tStart = NowUs();
	// A window made again under its name is a new one in play: the old one
	// stays drawn (page 1 over the others) unless it is hidden first.
	IFace_Deactivate(kWINDOW);
	if(!Make(s, s.menuScaled)) return;
	const std::uint64_t tMade = NowUs();
	IFace_Activate(kWINDOW);
	IFace_SetInteger(hudtune::kPAGE_VAR, s.page);
	Lit(s);
	ShowChildren(s);
	ShowValues(s);
	const std::uint64_t tDone = NowUs();
	if(tDone - tStart >= 20000)
		VrvLog("Settings panel: remade in %llu ms (make %llu, rest %llu; page %d)",
			static_cast<unsigned long long>((tDone - tStart) / 1000),
			static_cast<unsigned long long>((tMade - tStart) / 1000),
			static_cast<unsigned long long>((tDone - tMade) / 1000), s.page);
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
	EndSlider(s);
	const Line &l = kLINES[line];
	std::string status;
	const std::string was = ValueText(s, line);
	if(l.target == kLOOK)
	{
		if(!strcmp(l.key, "colour.preset")) PutLook(s.mine, PresetLook(button, LookOf(s.mine)));
		else Put(s, line, Pressed(l, ValueOf(s.mine, line), button));
		Store(s.mine);
		if(!strncmp(l.key, "race.", 5))
		{
			ApplyRaceProfiles(s);
			ApplyRadarColours(s, true);
			ApplyGridDensity(s);
		}
		WriteColours(s);
		status = LookSaid(LookName(LookOf(s.mine)), l, was, ValueText(s, line));
		Remake(s);
	}
	else if(l.target == kRADAR)
	{
		Put(s,line,Pressed(l,ValueOf(s.mine,line),button));
		Store(s.mine);
		ApplyRadarColours(s,true);
		Remake(s);
		status = s.radarError.empty()?"Radar saved: lines live; full sprite and background after restarting game.":s.radarError;
	}
	else if(l.target == kRADAR_GRID)
	{
		const bool densityRow=!strcmp(l.key,"radar.grid.density");
		if(densityRow) {
			// The grid draws at five stops, so the row's two buttons walk them: -
			// one stop, + one stop (the slider under the row jumps straight there).
			int stop=vrv::RadarDensityStop(static_cast<int>(ValueOf(s.mine,line))),at=0;
			for(int i=0;i<vrv::kDensityStopCount;++i) if(vrv::kRadarDensityStops[i]==stop) at=i;
			const int delta=(button==1?1:button==0?-1:0);
			at+=delta;at=at<0?0:at>=vrv::kDensityStopCount?vrv::kDensityStopCount-1:at;
			Put(s,line,static_cast<float>(vrv::kRadarDensityStops[at]));
		}
		else Put(s,line,Pressed(l,ValueOf(s.mine,line),button));
		const bool saved=Store(s.mine);
		const bool applied=ApplyGridDensity(s);
		Remake(s);
		if(!strcmp(l.key,"radar.map.stick"))
			status=!s.stickError.empty()?s.stickError:!saved?"Map stick changed; VRV-prefs.txt could not be saved.":
				ValueOf(s.mine,LineOf("radar.map.reach"))!=0?"Map stick saved: "+ValueText(s,line)+"; it shows while your radar's range is unknown.":
				"Map stick saved: "+ValueText(s,line)+" of the map radar's width.";
		else if(!strcmp(l.key,"radar.map.reach"))
			status=!s.stickError.empty()?s.stickError:!saved?"Stick = radar changed; VRV-prefs.txt could not be saved.":
				ValueOf(s.mine,line)!=0?"Stick = radar saved: the stick's tip ends where your craft's radar ends.":
				"Stick = radar off: the stick is Map stick % of the map radar's width.";
		else status=!applied?s.gridError:!saved?(densityRow?"Grid density changed; VRV-prefs.txt could not be saved.":"Airborne line changed; VRV-prefs.txt could not be saved."):
			!densityRow?"Airborne line saved; it shows while you are in the air.":
			vrv::radargrid::renderer.Effective()!=static_cast<int>(ValueOf(s.mine,line))?
			"Grid density saved; this radar range uses the standard grid.":"Grid density applied and saved; radar range and blips unchanged.";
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
		const float cur = Now(s, line);
		const float v = Pressed(l, cur, button);
		// T-842: a decal editor line keeps its value (Put drops one equal to the
		// line's default), so the picked profile takes it, whatever it is.
		if(IsDecalEdit(l)) s.mine[l.key] = v;
		else Put(s, line, v);
		if(IsWave(l)) ApplyWave(s);
		else if(IsViewRamp(l)) ApplyViewRamp(s);
		else if(IsSat(l)) ViewEdited(s,l.key);
		else if(IsThird(l)) vrv::thirdperson::SetValues(s.mine);
		else if(IsCombatVisual(l)) {
			if(const char *modeKey = BloodModeKeyForRgb(l.key)) {
				const int modeLine = LineOf(modeKey);
				if(modeLine >= 0) Put(s, modeLine, 0.f);
			}
			vrv::decals::Edited(s.mine, IsDecalEdit(l) ? l.key : nullptr); vrv::combatvisuals::SetValues(s.mine);
		}
		else if(!IsVrvLive(l)) IFace_SetFloat(l.key, v);
		Store(s.mine);
		status = (UsesExperimentalRadar(l) && !s.experimentalError.empty()) ? s.experimentalError : LiveSaid(l, was, ValueText(s, line), Shown(l, s.game[line]));
		if(IsDecalEdit(l))
		{
			const int source = vrv::decals::Picked(s.mine, vrv::decals::kEDIT_SOURCE, vrv::decals::Sources);
			const int kind = vrv::decals::Picked(s.mine, vrv::decals::kEDIT_KIND, vrv::decals::Kinds);
			status = vrv::decals::EditField(l.key) < 0 ? Said("Decal settings of %s: %s. Lines below show and change them, live.",
				kind == vrv::decals::Blood ? "all pilots" : vrv::decals::SourceLabels[source], vrv::decals::KindLabels[kind])
				: Said("%s, %s: %s %s -> %s; live, saved%s.", kind == vrv::decals::Blood ? "Pilots" : vrv::decals::SourceLabels[source],
				vrv::decals::KindLabels[kind], l.label, was.c_str(), ValueText(s, line).c_str(),
				!strcmp(l.key, "decal.edit.size") && kind != vrv::decals::Hole && kind != vrv::decals::Metal ? " (new marks)" : "");
		}
		if(!strncmp(l.key,"chips.",6))status="Impact chip setting saved; applies when the next mission loads effects.";
		if(!strncmp(l.key,"chunk.",6))status="Shipbit bounce saved; the next mission bounces a wreck's pieces that way, a networked game keeps the fixed bounce.";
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
    else if(l.target==kDAMAGE || l.target==kSCREEN)
    {
        Put(s,line,Pressed(l,Now(s,line),button));
        ApplyDamage(s);
        if(l.target==kSCREEN)SaveScreen();
        Store(s.mine);
        status=Said("%s: %s -> %s; incoming damage, applied and saved.",l.label,was.c_str(),ValueText(s,line).c_str());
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
	EndSlider(s);
	bool look = false, start = false, teams = false, wave = false, ramp = false, hit = false, damage = false, screen = false, radar = false, grid = false;
	for(int i = 0; i < kLINE_COUNT; ++i)
	{
		const Line &l = kLINES[i];
		if(only >= 0 ? i != only : (only == -1 && l.page != s.page)) continue;
		if(UsesExperimentalRadar(l)) Put(s, i, l.game);
		s.mine.erase(ValueKey(s.mine, l.key));
		if(l.target == kRADAR)
		{
			if(RaceEdited(s.mine) < 0) s.mine[l.key] = l.game;
			radar = true;
			continue;
		}
		if(l.target == kRADAR_GRID) {grid=true;continue;}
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
			else if(!IsVrvLive(l)) IFace_SetFloat(l.key, s.game[i]);
		}
		else if(l.target == kHIT) hit = true;
        else if(l.target == kDAMAGE) damage = true;
        else if(l.target == kSCREEN) {IFace_SetInteger(l.key,static_cast<int>(l.game));screen=true;}
		else start = true;
	}
	// A page reset of the colours or of the Races page takes every race's
	// stored profile keys with it (a single row's reset leaves other races alone).
	if(only == -2 || (only == -1 && s.page == 1))
	{
		for(int r = 0; r < kRACE_COUNT; ++r)
		{
			for(int f = 0; f < 7; ++f) s.mine.erase(RacePaletteKey(r, kCOLOUR_FIELD_KEYS[f]));
			for(int p = 0; p < kPARTS; ++p) s.mine.erase(RacePaletteKey(r, kPART_KEYS[p]));
		}
	}
	if(only == -2 || (only == -1 && s.page == 8))
	{
		const int edited = RaceEdited(s.mine);
		for(int r = 0; r < kRACE_COUNT; ++r)
		{
			if(only == -1 && r != edited) continue;
			for(const char *rk : kRACE_RADAR_KEYS) s.mine.erase(RaceRadarKey(r, rk));
			s.mine.erase("race." + std::to_string(r) + ".radar.on");
		}
	}
	if(only == -2 || (only == -1 && s.page == 12))
	{
		for(auto it = s.mine.begin(); it != s.mine.end(); )
		{
			if(it->first.compare(0, 5, "race.") == 0 && it->first != "race.last") it = s.mine.erase(it);
			else ++it;
		}
		look = radar = grid = true;
	}
	const bool raceRowReset = only >= 0 && !strncmp(kLINES[only].key, "race.", 5);
	if(raceRowReset) { radar = grid = true; }
	const bool cameraReset=only==-2 || (only==-1 && s.page==6) ||
		(only>=0 && kLINES[only].page==6);
	// T-842: a decal field's Reset: the picked profile follows its base line
	// again; a picker's: back to Guns, plain holes; the Bulletholes page's or
	// all pages': every weapon's own decal settings go.
	if(only >= 0 && IsDecalEdit(kLINES[only]))
	{
		const int field = vrv::decals::EditField(kLINES[only].key);
		if(field >= 0) vrv::decals::Reset(s.mine, field);
		else vrv::decals::Edited(s.mine, nullptr);
	}
	else if(only == -2 || (only == -1 && s.page == 10)) vrv::decals::Reset(s.mine, -1);
	else vrv::decals::Edited(s.mine, nullptr);
	if(only>=0 && !strcmp(kLINES[only].key,"numbers.palette"))combatvisuals::Palette(s.mine,0);
	if(only>=0) SyncLinked(s.mine, kLINES[only].key);
	if(cameraReset) ViewEdited(s,only>=0 ? kLINES[only].key : "sat.view");
	Store(s.mine);
	if(only == -2 || (only == -1 && s.page == 12) || raceRowReset) ApplyRaceProfiles(s);
	if(radar) {ApplyRadarColours(s,true); Remake(s);}
	vrv::thirdperson::SetValues(s.mine);
	vrv::combatvisuals::SetValues(s.mine);
	if(grid) {ApplyGridDensity(s);Remake(s);}
	if(hit) ApplyHitmarkers(s);
    if(damage) ApplyDamage(s);
    if(screen) SaveScreen();
	if(teams) ApplyTeams(s);
	if(wave) ApplyWave(s);
	if(ramp) ApplyViewRamp(s);
	if(look) { WriteColours(s); Remake(s); }
	if(start) WriteStartup(s);
	const char *what = only >= 0 ? kLINES[only].label : (only == -2 ? "All pages" : hudtune::kPAGE_LABELS[s.page]);
	SetStatus(ResetSaid(what, look, start));
	if(radar) SetStatus(s.radarError.empty()?"Radar reset: lines live; full sprite and background after restarting game.":s.radarError);
	if(grid&&!radar) SetStatus(s.gridError.empty()?"Radar grid reset to Standard; colours and range unchanged.":s.gridError);
	VrvLog("Settings: %s reset", only >= 0 ? kLINES[only].key : what);
}
void ShowPick(State &s)
{
	Lit(s);
	if(s.line < 0) return;
	SetStatus(PickSaid(kLINES[s.line], ValueText(s, s.line), s.button));
}
void ShowHelp(State &s)
{
    if(s.hotkeys){IFace_SetString("vrv.prefs.help0","Read the mode you use; Satellite camera and grid actions follow your settings.");IFace_SetString("vrv.prefs.help1","Visible command rows and real text editing take priority where described.");IFace_SetString("vrv.prefs.defaults","This guide changes no settings. Enter/Backspace returns; page tabs leave the guide.");return;}
	if(s.line<0 || s.line>=kLINE_COUNT) return;
	const Line &l=kLINES[s.line];
	const auto lines=HelpLines(std::string(l.label)+": "+HelpOf(l));
	for(int n=0;n<2;++n) IFace_SetString(("vrv.prefs.help"+std::to_string(n)).c_str(),n<(int)lines.size()?vrv::iface::Fit(lines[n]).c_str():"");
	const std::string value=Shown(l,l.target==kLIVE && !IsVrvLive(l)?s.game[s.line]:l.game);
	const char *when=l.target==kLOOK || !strncmp(l.key,"chips.",6)?"next mission":l.target==kSTART || (l.target==kRADAR && l.column==1)?"next game start":"now";
	const std::string defaults=HasLineReset(l)?Said("Default: %s. Row Reset: this setting. Page Reset: %s. Applies %s.",value.c_str(),hudtune::kPAGE_LABELS[s.page],when)
		:"Default: Standard. Page Reset restores the palette and HUD-part switches. Applies next mission.";
	IFace_SetString("vrv.prefs.defaults",vrv::iface::Fit(defaults).c_str());
}
int Act(State &s, int code)
{
	EndSlider(s);
	if((code>=kPALETTE_SAVE&&code<kPALETTE_SAVE+kPALETTE_SLOTS) || (code>=kPALETTE_LOAD&&code<kPALETTE_LOAD+kPALETTE_SLOTS)) {
		if(s.page!=1 || s.hotkeys)return kSTAY;
		const bool load=code>=kPALETTE_LOAD;const int slot=code-(load?kPALETTE_LOAD:kPALETTE_SAVE);
		const auto path=ProfileFile(PaletteFile(slot).c_str());
		if(path.empty()){SetStatus("Palette slot: profile unavailable.");return kSTAY;}
		if(!load) {
			SetStatus(WriteAll(path,PaletteText(LookOf(s.mine)))?Said("Saved palette slot %d (colours and HUD-part switches).",slot+1):"Palette slot could not be saved.");
		} else {
			Look look;
			if(!ReadPalette(ReadAll(path),look)){SetStatus(Said("Palette slot %d is empty or invalid; current colours kept.",slot+1));return kSTAY;}
			PutPalette(s.mine,look);const bool saved=Store(s.mine);WriteColours(s);Remake(s);
			SetStatus(saved?Said("Loaded palette slot %d; preview now, HUD from the next mission.",slot+1):"Palette loaded; current settings could not be saved.");
		}
		return kSTAY;
	}
    if(code==52003){s.hotkeys=!s.hotkeys;ShowChildren(s);ShowHelp(s);return kSTAY;}
    if(s.hotkeys && code>=52010 && code<52010+hotkeys::Count){s.hotkeyMode=code-52010;ShowChildren(s);return kSTAY;}
    if(s.hotkeys && code!=kCLOSE_CODE && hudtune::TabOf(code)<0)return kSTAY;
	if(code == 52000) { vrv::announcer::Open(); return kSTAY; }
	if(code == 52005) { vrv::fonttool::Open(); return kSTAY; }
	if(code == 52006) { vrv::video::Open(RuntimeHudScale()); return kSTAY; }
	if(code == 52002) { vrv::killfeed::Open(); return kSTAY; }
	if(code == 52001) { vrv::hitmarker::EditorOpen(); return kSTAY; }
	if(code == 52004) return 8;
	if(code == 52007)
	{
		// The Races page's Copy button: snapshot all current global visual/HUD
		// settings (HUD palette & parts, radar rim/colours/grid, crosshair pack/
		// size/tint, cursor size/tint, visual Extras, and Font Tool roles) into
		// the picked race profile.
		const int race = RacePicked(s.mine);
		const std::string base = "race." + std::to_string(race) + ".";
		s.mine["race.hud"] = 1.0f;
		s.mine[base + "on"] = 1.0f;
		const Look globalLook = LookOf(s.mine, -1);
		PutLookAt(s.mine, globalLook, race);
		PutLookPartsAt(s.mine, globalLook, race);
		CopyGlobalRadarToRace(s.mine, race);
		const crosshair::Snapshot snap = vrv::crosshair::CurrentSnapshot();
		s.mine[base + "xh.pack"] = static_cast<float>(snap.pack);
		s.mine[base + "xh.size"] = static_cast<float>(snap.size);
		s.mine[base + "ret.on"] = crosshair::Plain(snap.reticleTint) ? 0.0f : 1.0f;
		s.mine[base + "ret.mode"] = static_cast<float>(snap.reticleTint.mode);
		s.mine[base + "ret.hue"] = static_cast<float>(snap.reticleTint.hue);
		s.mine[base + "ret.sat"] = static_cast<float>(snap.reticleTint.saturation);
		s.mine[base + "ret.light"] = static_cast<float>(snap.reticleTint.light);
		s.mine[base + "cur.size"] = static_cast<float>(snap.cursorSize);
		s.mine[base + "cur.on"] = crosshair::Plain(snap.cursorTint) ? 0.0f : 1.0f;
		s.mine[base + "cur.mode"] = static_cast<float>(snap.cursorTint.mode);
		s.mine[base + "cur.hue"] = static_cast<float>(snap.cursorTint.hue);
		s.mine[base + "cur.sat"] = static_cast<float>(snap.cursorTint.saturation);
		s.mine[base + "cur.light"] = static_cast<float>(snap.cursorTint.light);
		int exChoices[extras::kSWITCH_COUNT] = {};
		vrv::extras::CurrentChoices(exChoices);
		const auto copyEx = [&](const char *name) {
			const int idx = extras::SwitchOf(name);
			if(idx >= 0) s.mine[base + "ex." + name] = static_cast<float>(exChoices[idx]);
		};
		copyEx("bzui");
		copyEx("icons");
		copyEx("gauge");
		copyEx("cursor");
		copyEx("blackout");
		if(vrv::fonttool::CopyCurrentFontsToRace(race)) s.mine[base + "font.on"] = 1.0f;
		const bool saved = Store(s.mine);
		ApplyRaceProfiles(s);
		ApplyRadarColours(s, true);
		ApplyGridDensity(s);
		WriteColours(s); Remake(s);
		SetStatus(saved ? Said("Copied HUD, radar, crosshair, cursor, extras & fonts into %s.", kRACE_NAMES[race])
			: "Race profile copied; VRV-prefs.txt could not be saved.");
		return kSTAY;
	}
	if(code == 52008)
	{
		if(!RaceColoursOn(s.mine)) { s.mine["race.hud"] = 1.0f; Store(s.mine); ApplyRaceProfiles(s); WriteColours(s); }
		return 1;
	}
	if(code == 52009)
	{
		if(!RaceColoursOn(s.mine)) { s.mine["race.hud"] = 1.0f; Store(s.mine); ApplyRaceProfiles(s); ApplyRadarColours(s, true); ApplyGridDensity(s); }
		return 8;
	}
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
	if(!vrv::radargrid::renderer.Remove()) VrvLog("Radar grid: previous adapter could not be restored");
	EndSlider(s);
	s.made = s.menuScaled = s.restored = s.teamsSynced = false;
	s.avionicsGridOverride = 0;
	s.line = -1;
    s.hotkeys = false;
    s.hotkeyMode = 0;
    s.backDown = false;
    if(++s.revision > 16000000u) s.revision = 1;
}

void Restore()
{
	State &s = Current();
	if(s.restored) return;
	s.restored = true;
	if(++s.revision > 16000000u) s.revision = 1;
	Load(s.mine);
	const int radarLine = LineOf(experimental::kRADAR_PREF);
	if(radarLine >= 0 && UsesExperimentalRadar(kLINES[radarLine])) {
		const auto legacy = s.mine.find(experimental::kRADAR_PREF);
		if(legacy != s.mine.end()) {
			// Import the previous enable bit once. Write the destination before
			// removing the old preference, so a failed write cannot lose it.
			auto switches = VrvPreferences::ExperimentalSeen();
			const bool enable = legacy->second >= 0.5f && !switches.radar;
			switches.radar = 1;
			if(!enable || experimental::StoreToFolder(vrv::profile::Folder(), switches)) {
				if(enable) Put(s, radarLine, 1.0f);
				s.mine.erase(experimental::kRADAR_PREF);
				Store(s.mine);
			}
		}
	}
	AdoptLegacyRadar(s);
	NormalizeCameraValues(s.mine);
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
	s.now = PlayLook(s.mine);
	// The player's race of this mission: the palette of the race they play is
	// what the next mission's HUD is made with (GamePrefs.h PlayRace). Its team
	// exists by this first tick.
	if(const int race = RaceOfLetter(GetRaceOfTeam(GetLocalPlayerTeamNumber())); race >= 0)
	{
		const auto known = s.mine.find("race.last");
		if(known == s.mine.end() || static_cast<int>(std::floor(known->second + 0.5f)) != race)
		{
			s.mine["race.last"] = static_cast<float>(race);
			Store(s.mine);
			VrvLog("Settings: the player's race is %s; the next mission's HUD takes its palette", kRACE_NAMES[race]);
		}
	}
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
	vrv::thirdperson::SetValues(s.mine);
	vrv::decals::Edited(s.mine, nullptr);
	vrv::combatvisuals::SetValues(s.mine);
    ApplyDamage(s);
	const int teams = static_cast<int>(ValueOf(s.mine, LineOf("teams.colours")));
	if(s.mine.count("teams.colours") || s.mine.count("TeamColorTeamA") || s.mine.count("TeamColorTeamB") || s.mine.count("ScrambleTeamplayColors"))
		ApplyTeams(s);
	ReadGame(s);
	ApplyRaceProfiles(s);
	ApplyRadarColours(s,true);
	ApplyGridDensity(s);
	WriteColours(s);
	WriteStartup(s);
	WriteMenu(s);
	if(!s.mine.empty()) VrvLog("Settings: %u of the player's values (VRV-prefs.txt), team colours %d, %u colour groups of the game",
		static_cast<unsigned>(s.mine.size()), teams, static_cast<unsigned>(s.groups.size()));
}

bool ShowScaled(int page, bool menuScaled)
{
	State &s = Current();
	EndSlider(s);
	if(page < 1 || page >= kPAGES) return false;
	const std::uint64_t tStart = NowUs();
	const bool built = !s.made;
	if(s.made && s.menuScaled != menuScaled) {
		IFace_Deactivate(kWINDOW);
		s.made = false;
	}
	if(!s.made && !Make(s, menuScaled)) return false;
	const std::uint64_t tMade = NowUs();
	s.page = page;
    s.hotkeys = false;
	IFace_Activate(kWINDOW);
	IFace_SetInteger(hudtune::kPAGE_VAR, page);
	Pick(s);
	const std::uint64_t tPage = NowUs();
	ShowChildren(s);
	const std::uint64_t tChildren = NowUs();
	ShowValues(s);
	const std::uint64_t tValues = NowUs();
	ShowPick(s);
	const std::uint64_t tPick = NowUs();
	if(s.menuScaled) IFace_SetInteger(kCELL_VAR, 0);
	// The subsequent page switches in the owner's log were 118-128 ms; this
	// line names what the switch itself spends once the panel exists.
	if(tPick - tStart >= 20000)
		VrvLog("Settings page %d: shown in %llu ms (make %llu, page vars %llu, children %llu, values %llu, pick %llu; built %d)",
			page, static_cast<unsigned long long>((tPick - tStart) / 1000),
			static_cast<unsigned long long>((tMade - tStart) / 1000),
			static_cast<unsigned long long>((tPage - tMade) / 1000),
			static_cast<unsigned long long>((tChildren - tPage) / 1000),
			static_cast<unsigned long long>((tValues - tChildren) / 1000),
			static_cast<unsigned long long>((tPick - tValues) / 1000),
			built ? 1 : 0);
	return true;
}
bool Show(int page) { return ShowScaled(page, false); }
bool ShowHotkeys(){if(!ShowScaled(4, Current().menuScaled))return false;State&s=Current();s.hotkeys=true;ShowChildren(s);ShowHelp(s);return true;}

void Hide() { EndSlider(Current()); if(Current().made) IFace_Deactivate(kWINDOW); }
bool Shown() { return Current().made && IFace_IsActive(kWINDOW + 1); }

int Click(int px, int py, int width, int height)
{
	State &s = Current();
	EndSlider(s);
	const float scale = s.menuScaled ? 1.0f : RuntimeHudScale();
	float x = 0.0f, y = 0.0f;
	hudtune::ToPanel(px, py, width, height, scale > 0.0f ? scale : 1.0f, s.menuScaled, x, y);
	const int slider = s.hotkeys ? -1 : SliderLineAt(s.page,x,y);
	if(slider>=0 && Shown()) {
		s.line=s.slider=slider;
		Slide(s,x,true);
		ShowValues(s); ShowHelp(s);
		return kSTAY;
	}
    int code = HitCode(s.page, x, y);
    if(s.hotkeys){
        const int modeCode=HotkeyGuideHit(x,y);
        if(modeCode)code=modeCode;
        else if(y<hudtune::kNOTE_Y)code=0;
    }
	VrvLog("Settings: click at %d %d of %d x %d (panel %.1f %.1f at scale %.2f, menu %d, page %d): button %d",
		px, py, width, height, x, y, s.menuScaled ? hudtune::CanvasScale(width,height) : static_cast<double>(scale), s.menuScaled ? 1 : 0, s.page, code);
	const int line=HelpLineAt(s.page,x,y);
	if(!s.hotkeys && !code && line>=0) { s.line=line; s.hitLinkPicked=0; if(s.button>=kSETS[kLINES[line].set].count)s.button=0; ShowPick(s); }
	const int next=code ? Act(s, code) : kSTAY;
	ShowHelp(s);
	return next;
}

void Drag(bool held, int px, int py, int width, int height)
{
	State &s=Current();
	if(s.slider<0) return;
	if(!held || !Shown() || s.hotkeys || kLINES[s.slider].page!=s.page || width<=0 || height<=0) {EndSlider(s);return;}
	float x=0,y=0;
	const float scale = s.menuScaled ? 1.0f : RuntimeHudScale();
	hudtune::ToPanel(px,py,width,height,scale>0.0f?scale:1.0f,s.menuScaled,x,y);
	Slide(s,x,false);
	ShowValues(s);
}

int Keyboard(const hudtune::Keys &k)
{
	State &s = Current();
	const bool down[5] = { k.up, k.down, k.left, k.right, k.enter };
	bool act[5];
	for(int i = 0; i < 5; ++i) act[i] = hudtune::Repeats(down[i], s.held[i]);
    if(s.hotkeys){
        if(act[0]||act[1]||act[2]||act[3])s.hotkeyMode=(s.hotkeyMode+hotkeys::Count+(act[1]||act[3]?1:-1))%hotkeys::Count;
        if(act[4]||(k.back&&!s.backDown))s.hotkeys=false;
        s.backDown=k.back;ShowChildren(s);ShowHelp(s);return kSTAY;
    }
	Pick(s);
	if(s.line < 0) return kSTAY;
	if(s.page == 6 && s.hitLinkPicked==4) {
		if(act[4]) {s.hitLinkPicked=0;video::Open(RuntimeHudScale());return kSTAY;}
		if(act[0]||act[1])s.hitLinkPicked=0;else return kSTAY;
	}
	else if(s.page==6 && act[1]) {
		int last=-1;for(int i=0;i<kLINE_COUNT;++i)if(kLINES[i].page==6)last=i;
		if(s.line==last){s.hitLinkPicked=4;SetStatus("Video editing update >>: Enter opens free camera, Camera Pod, world time, HUD mask and hotkeys.");return kSTAY;}
	}
	if(s.page == 5 && s.hitLinkPicked)
	{
		if(act[4]) {const int picked=s.hitLinkPicked;s.hitLinkPicked=0;if(picked==1)vrv::hitmarker::EditorOpen();else if(picked==2)vrv::announcer::Open();else vrv::killfeed::Open();return kSTAY;}
		if(act[1] && s.hitLinkPicked==2){s.hitLinkPicked=3;SetStatus("Killfeed >>: Enter opens tactical Killfeed settings.");return kSTAY;}
		if(act[0] && s.hitLinkPicked==3){s.hitLinkPicked=2;SetStatus("Announcer >>: Enter opens announcer settings.");return kSTAY;}
		if(act[1] && s.hitLinkPicked==1){s.hitLinkPicked=2;SetStatus("Announcer >>: Enter opens announcer settings.");return kSTAY;}
		if(act[0] && s.hitLinkPicked==2){s.hitLinkPicked=1;SetStatus("Hitmarker studio >>: Enter edits weapon profiles, geometry, colours and animation.");return kSTAY;}
		if(act[0] || act[1]) s.hitLinkPicked=0;
		else return kSTAY;
	}
	else if(s.page == 5 && act[1] && s.line == LineOf(vrv::hitmarker::kTARGET_KEYS[vrv::hitmarker::kOTHER]))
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
		if(s.menuScaled && IFace_GetInteger("options.entered") != 0)
			IFace_SetInteger(kCELL_VAR, 0);
	}
	if(Shown())
	{
		ShowChildren(s);
		ShowValues(s);
		ShowHelp(s);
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

// Every UI tick (HudTunerHost): the stick follows the radar's width and, with
// Stick = radar (T-847), the player's craft's radar range. The range is read
// from the ODF only when the player's craft changes.
void FollowMapStick()
{
	auto &stick=vrv::mapheading::stick;
	if(stick.Reaching())
	{
		static std::string craft;
		static float range=0.0f;
		char cfg[64]="";
		const Handle player=GetPlayerHandle();
		if(player!=0 && GetObjInfo(player,Get_CFG,cfg) && cfg[0]!='\0')
		{
			if(craft!=cfg)
			{
				craft=cfg;
				std::string name=cfg;
				if(name.size()>4 && _stricmp(name.c_str()+name.size()-4,".odf")==0) name.resize(name.size()-4);
				char scan[32]="";
				const bool found=GetODFStringInherited(name.c_str(),"CraftClass","rangeScan",scan,sizeof(scan));
				range=vrv::mapheading::ScanRange(found?scan:nullptr);
				VrvLog("Map radar: the stick reaches %s's radar, %.0f m%s",name.c_str(),range,found?"":" (no rangeScan: the class default)");
			}
		}
		else {craft.clear();range=0.0f;}
		stick.Range(range);
	}
	stick.Follow();
}

// Every UI tick (HudTunerHost): fog of war on the map radar (T-1096,
// EngineMapFog.h), set on the Routes page. Twice a second the map is
// repainted from where the local team's and its allies' craft, pilots and
// buildings stand, each clearing as far as its radar reaches (T-1103), Fog
// sight m when it has none. It only reads the world and only changes this screen, so
// a multiplayer game stays in step. A spectator (team 0) sees no fog.
void FollowMapFog()
{
	auto &fog = vrv::mapfog::fog;
	static bool unavailable = false;
	if(unavailable) return;
	const int local = GetLocalPlayerTeamNumber();
	const int bzradar = vrv::cheats::State("game.cheat bzradar");
	const bool cheatClearsFog = LiveValue("rroute.fogcheat") != 0.0f;
	const bool settingOn = LiveValue("rroute.fog") != 0.0f;
	const bool effectiveOn = vrv::mapfog::Enabled(settingOn, local, bzradar == 1, cheatClearsFog);
	static int loggedBzradar = -2, loggedLocal = -1;
	static bool loggedCheatClears = false, loggedSetting = false, loggedEffective = false;
	if(bzradar != loggedBzradar || cheatClearsFog != loggedCheatClears ||
	   settingOn != loggedSetting || local != loggedLocal || effectiveOn != loggedEffective)
	{
		loggedBzradar = bzradar; loggedCheatClears = cheatClearsFog;
		loggedSetting = settingOn; loggedLocal = local; loggedEffective = effectiveOn;
		VrvLog("Map radar fog: game.cheat bzradar %s, Fog of war %s, Cheat fog off %s, team %d -> fog %s",
			bzradar == 1 ? "on" : bzradar == 0 ? "off" : "unknown",
			settingOn ? "on" : "off", cheatClearsFog ? "on" : "off", local,
			effectiveOn ? "on" : "off");
	}
	vrv::mapfog::Settings want;
	want.on = effectiveOn;
	want.unseen = static_cast<int>(std::lround(LiveValue("rroute.fogunseen")));
	want.seen = static_cast<int>(std::lround(LiveValue("rroute.fogseen")));
	want.sight = static_cast<int>(std::lround(LiveValue("rroute.fogsight")));
	if(!fog.Installed() && !want.on) return; // the builder's call is taken only once the fog is wanted
	if(!fog.Configure(want))
	{
		unavailable = true;
		VrvLog("Map radar fog: unavailable on this game build; the map radar stays clear");
		return;
	}
	fog.Team(local); // T-1105: a saved explored map is taken for its own team only
	// VRV_FOG_TRACE=1 logs the fog every 5 s; =panel also frames from the
	// panel only, as T-1096 did (the probe's control).
	static const int trace = [] {
		char v[16] = "";
		if(GetEnvironmentVariableA("VRV_FOG_TRACE", v, sizeof(v)) == 0) return 0;
		return _stricmp(v, "panel") == 0 ? 2 : (v[0] == '1' ? 1 : 0);
	}();
	fog.PanelOnly(trace == 2);
	fog.Tick(GetTickCount(), [local](std::vector<vrv::mapfog::Eye> &eyes) {
		static std::vector<Handle> all;
		// T-1103: each eye clears as far as its radar reaches (ODF rangeScan,
		// EngineMapFog.h RadarRange), read once per ODF; no radar is Fog sight m.
		struct Reach { float normal = 0.0f, deployed = 0.0f; bool morph = false; };
		static std::unordered_map<std::string, Reach> reaches;
		const auto reach = [](Handle h, bool craft) -> float {
			char cfg[64] = "";
			if(!GetObjInfo(h, Get_CFG, cfg) || cfg[0] == '\0') return 0.0f;
			std::string name = cfg;
			if(name.size() > 4 && _stricmp(name.c_str() + name.size() - 4, ".odf") == 0) name.resize(name.size() - 4);
			auto it = reaches.find(name);
			if(it == reaches.end())
			{
				if(reaches.size() > 4096) reaches.clear();
				char cls[64] = "";
				GetObjInfo(h, Get_GOClass, cls);
				const auto read = [&name](const char *block, bool inherited) -> std::string {
					char text[32] = "";
					if(inherited) GetODFStringInherited(name.c_str(), block, "rangeScan", text, sizeof(text));
					else
					{
						const std::string file = name + ".odf";
						if(OpenODF(file.c_str()))
						{
							GetODFString(file.c_str(), block, "rangeScan", sizeof(text), text, "");
							CloseODF(file.c_str());
						}
					}
					return text;
				};
				Reach r;
				r.morph = _stricmp(cls, "CLASS_MORPHTANK") == 0;
				r.normal = vrv::mapfog::RadarRange(cls, craft, false, read);
				r.deployed = r.morph ? vrv::mapfog::RadarRange(cls, craft, true, read) : r.normal;
				it = reaches.emplace(name, r).first;
				if(r.morph) VrvLog("Map radar fog: %s (%s) clears %.0f m, %.0f m deployed (radar)", name.c_str(), cls, r.normal, r.deployed);
				else if(r.normal > 0.0f) VrvLog("Map radar fog: %s (%s) clears %.0f m (radar)", name.c_str(), cls, r.normal);
				else VrvLog("Map radar fog: %s (%s) has no radar: Fog sight m", name.c_str(), cls);
			}
			return it->second.morph && IsDeployed(h) ? it->second.deployed : it->second.normal;
		};
		size_t count = 0;
		GetAllGameObjectHandles(count, nullptr);
		if(count == 0 || count > 65536) return;
		all.resize(count);
		if(!GetAllGameObjectHandles(count, all.data())) return;
		for(size_t i = 0; i < count && i < all.size(); ++i)
		{
			const Handle h = all[i];
			if(h == 0 || !IsAround(h)) continue;
			const int team = GetTeamNum(h);
			if(team <= 0 || (team != local && !IsTeamAllied(local, team))) continue;
			const bool craft = IsCraftOrPerson(h);
			if(!craft && !IsBuilding(h)) continue;
			const Vector p = GetPosition(h);
			eyes.push_back({ p.x, p.z, reach(h, craft) });
		}
	});
	unsigned pixels = 0;
	int savedTeam = 0;
	const int restored = fog.TakeRestore(pixels, savedTeam);
	if(restored > 0) VrvLog("Map radar fog: the explored map came back from the save, %u pixels (team %d)", pixels, local);
	else if(restored < 0) VrvLog("Map radar fog: the save's explored map was for team %d, you are team %d; the map starts unexplored", savedTeam, local);
	static DWORD lastTrace = 0;
	if(trace && GetTickCount() - lastTrace >= 5000)
	{
		lastTrace = GetTickCount();
		VrvLog("Map radar fog trace: seen %u px, %u repaints, frames %u from the bounds, %u from the panel, 2D map shown %d%s",
			fog.Seen(), fog.Repaints(), fog.BoundsFrames(), fog.PanelFrames(), fog.MapShown(), trace == 2 ? " (panel only)" : "");
	}
}

float LiveValue(const char *key)
{
	if(!key || !*key) return 0.0f;
	if(!strcmp(key,"vrv.prefs.rev")) return static_cast<float>(Current().revision);
	if(!strcmp(key,"sat.viewstamp")) return static_cast<float>(Current().viewStamp);
	if(!strcmp(key,"sat.viewcommand")) return static_cast<float>(Current().viewCommand);
	static const std::vector<std::pair<const char *, int>> sortedLines = [] {
		std::vector<std::pair<const char *, int>> v;
		v.reserve(kLINE_COUNT);
		for(int i = 0; i < kLINE_COUNT; ++i) v.emplace_back(kLINES[i].key, i);
		std::sort(v.begin(), v.end(), [](const auto &a, const auto &b) { return strcmp(a.first, b.first) < 0; });
		return v;
	}();
	const auto it = std::lower_bound(sortedLines.begin(), sortedLines.end(), key,
		[](const auto &entry, const char *k) { return strcmp(entry.first, k) < 0; });
	if(it == sortedLines.end() || strcmp(it->first, key) != 0) return 0.0f;
	const int idx = it->second;
	const State &s = Current();
	if(UsesExperimentalRadar(kLINES[idx])) return Kept(s, idx);
	if(!s.restored) return kLINES[idx].game;
	return ValueOf(s.mine, idx);
}
bool RadarColoursOwned() { return OwnsRadar(Current().mine, false, PlayRadarRace(Current().mine)); }
void UseRadarStyle(int style)
{
	if(style<0 || style>=hudtune::kSTYLE_COUNT) return;
	Restore();
	auto &s=Current();
	for(bool sprite:{false,true}) {
		s.mine[RadarKey(sprite,"style")]=static_cast<float>(style);
		for(int f=0;f<4;++f) s.mine[RadarKey(sprite,crosshair::kTINT_FIELDS[f])]=static_cast<float>(crosshair::kTINT_DEFAULT[f]);
	}
	Store(s.mine);
	ApplyRadarColours(s,true);
}
void ForgetRadarColours()
{
	auto &s=Current();
	for(auto entry=s.mine.begin();entry!=s.mine.end();)
		if(entry->first.compare(0,12,"radar.lines.")==0||entry->first.compare(0,13,"radar.sprite.")==0) entry=s.mine.erase(entry); else ++entry;
	Store(s.mine);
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
void SetAvionicsGridOverride(int density)
{
	State &s = Current();
	const int clamped = density > 0 ? vrv::radargrid::Normalize(density) : 0;
	if(s.avionicsGridOverride == clamped) return;
	s.avionicsGridOverride = clamped;
	if(s.restored) ApplyGridDensity(s);
}

} }
