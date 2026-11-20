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
#include "DamageDirectionHost.h"
#include "AnnouncerHost.h"
#include "KillfeedHost.h"
#include "VideoEditingHost.h"
#include "FontToolHost.h"
#include "IFaceText.h"
#include "ProfilePath.h"
#include "VrvLog.h"
#include "VrvPreferences.h"
#include "PlayNowMenu.h"
#include "WorkshopBootstrap.h"
#include "CrosshairSize.h"
#include "RuntimeSession.h"
#include "EngineRadarGrid.h"
#include "EngineMapHeading.h"
#include "MapUtils.h"
#include <memory>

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
    bool hotkeys = false;
    int hotkeyMode = 0;
	Values mine;                   // the player's (VRV-prefs.txt)
	float game[kLINE_COUNT] = {};  // the game's own values (the view's as this game's first mission found them)
	Look now = {};                 // the look this mission's HUD was made with
	Groups groups;                 // the game's colour groups
	ColourFiles sources;           // original colour-defining resources
	std::string shown[kLINE_COUNT];
	std::map<int, float> sliderShown;
	int slider = -1;
	bool sliderDirty = false;
	int viewStamp = 0, viewCommand = satrts::VIEW_EDIT_NONE;
	std::string radarError;
	std::string gridError;
	std::string stickError; // the map radar's heading stick (T-837)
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
    if(kLINES[line].target==kSCREEN)return static_cast<float>(IFace_GetInteger(kLINES[line].key));
	const auto found = s.mine.find(ValueKey(s.mine, kLINES[line].key));
	return found != s.mine.end() ? found->second : GameOf(s, line);
}
void Put(State &s, int line, float value)
{
    if(kLINES[line].target==kSCREEN){IFace_SetInteger(kLINES[line].key,static_cast<int>(std::lround(value)));return;}
	if(kLINES[line].target==kRADAR){s.mine[kLINES[line].key]=value;return;}
	// The colour keys follow the race the Races page edits (GamePrefs.h ValueKey).
	const std::string key = ValueKey(s.mine, kLINES[line].key);
	if(value == GameOf(s, line)) s.mine.erase(key);
	else s.mine[key] = value;
	if(!strcmp(kLINES[line].key,"numbers.palette"))combatvisuals::Palette(s.mine,static_cast<int>(value));
	else if(!strcmp(kLINES[line].key,"numbers.r") || !strcmp(kLINES[line].key,"numbers.g") || !strcmp(kLINES[line].key,"numbers.b") ||
	    !strcmp(kLINES[line].key,"numbers.hr") || !strcmp(kLINES[line].key,"numbers.hg") || !strcmp(kLINES[line].key,"numbers.hb"))s.mine["numbers.palette"]=4;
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
	const std::string text = vrv::uistyle::Project(MenuCfg(value, game, PresetOf(LookOf(s.mine))));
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
bool ApplyGridDensity(State &s)
{
	const int density=static_cast<int>(ValueOf(s.mine,LineOf("radar.grid.density")));
	const bool airLine=ValueOf(s.mine,LineOf("radar.air.line"))!=0;
	const bool ok=vrv::radargrid::renderer.Apply(density,airLine);
	s.gridError=ok?"":"Radar grid unavailable; saved selection was not applied.";
	if(!ok) VrvLog("Radar grid: native adapter unavailable; requested density %d, airborne line %d",density,airLine?1:0);
	// T-837: the map radar's heading stick (EngineMapHeading.h); T-847: its
	// tip at the player's radar range instead.
	const int stick=static_cast<int>(ValueOf(s.mine,LineOf("radar.map.stick")));
	const bool reach=ValueOf(s.mine,LineOf("radar.map.reach"))!=0;
	vrv::mapheading::stick.Reach(reach);
	s.stickError=vrv::mapheading::stick.Set(stick)?"":"Map stick unavailable on this game build; the stock stick stays.";
	if(!s.stickError.empty()) VrvLog("Map radar: heading stick patch unavailable; requested %d %%, radar reach %d",stick,reach?1:0);
	return ok;
}
// Read the original sprite from the selected preset, never from our own
// projected override: repeated edits must not compound the tint.
std::string RadarSpriteSource(const State &s)
{
	const auto &style=hudtune::kSTYLES[RadarStyle(s.mine,true)];
	if(style.rim) return Resource(style.rim);
	wchar_t exe[MAX_PATH]={};
	if(!GetModuleFileNameW(nullptr,exe,MAX_PATH)) return {};
	return ReadAll(fs::path(exe).parent_path()/L"bz2r_res"/L"baked"/L"HUD"/L"ihrad00.dds");
}
struct RadarPreview {
	std::unique_ptr<runtime::RuntimeSession> session;
	std::string stream, lines, sprite, panel, signature;
};
RadarPreview &RadarPreviewState() { static RadarPreview preview; return preview; }
void MakeRadarPreview(const State &s)
{
	auto &p=RadarPreviewState();
	std::string signature;
	for(const auto &entry:s.mine) if(entry.first.compare(0,6,"radar.")==0)
		signature+=entry.first+"="+std::to_string(entry.second)+";";
	const int density=vrv::radargrid::renderer.Effective();
	signature+="effective-grid="+std::to_string(density);
	if(p.session && p.signature==signature) return;
	try {
		crosshair::Picture sprite;
		if(!crosshair::DecodeDds(RadarSpriteSource(s),sprite) || sprite.w!=512 || sprite.h!=512) return;
		crosshair::Colour(sprite,RadarTint(s.mine,true));
		crosshair::Picture lines;
		lines.w=96; lines.h=80; lines.srgb=true; lines.rgba.resize(96*80*4,0);
		uint8_t r,g,b; RadarLineColour(s.mine,r,g,b);
		// The preview's lines follow the density as the slider sets it: 100 % is the
		// stock 12/10-pixel pitch, 400 % four times as many lines.
		const int percent=density>0?density:vrv::radargrid::Standard;
		int xStep=(12*100+percent/2)/percent;if(xStep<2) xStep=2;
		int yStep=(10*100+percent/2)/percent;if(yStep<2) yStep=2;
		for(int y=0;y<80;++y) for(int x=0;x<96;++x) if(y%yStep==0 || x%xStep==0) {
			const size_t at=static_cast<size_t>(y*96+x)*4;
			lines.rgba[at]=r;lines.rgba[at+1]=g;lines.rgba[at+2]=b;lines.rgba[at+3]=255;
		}
		const std::string suffix=std::to_string(GetTickCount64());
		const std::string lineName="vrv_radar_lines_"+suffix+".dds",spriteName="vrv_radar_sprite_"+suffix+".dds",panelName="vrv_radar_panel_"+suffix+".cfg";
		const fs::path root=ProfileFile(L"Runtime");
		if(root.empty() || !fs::is_directory(root)) return;
		auto session=std::make_unique<runtime::RuntimeSession>(root,std::vector<std::string>{lineName,spriteName,panelName});
		if(!WriteAll(session->Path()/lineName,crosshair::PictureDds(lines)) || !WriteAll(session->Path()/spriteName,crosshair::PictureDds(sprite)) ||
			!WriteAll(session->Path()/panelName,PanelCfg(lineName,spriteName,vrv::fonttool::OwnFont()))) return;
		const std::string stream="vrv_radar_preview_"+suffix;
		const std::string mount="ConfigureFileSystem(){ConfigureStream(\""+stream+"\"){AddDirRecurse(\"@mydocsdir\\Runtime\\"+session->Path().filename().string()+"\");AddStream(\"vrv_runtime\");}SetActiveStream(\""+stream+"\");}";
		session->RetainFiles();
		if(!ExecRuntimeCfg(mount)) return;
		if(p.session && ExecRuntimeCfg("ConfigureFileSystem(){DeleteStream(\""+p.stream+"\");}")) p.session->RemoveFilesOnRelease();
		p.session=std::move(session);p.stream=stream;p.lines=lineName;p.sprite=spriteName;p.panel=panelName;p.signature=signature;
	} catch(const std::exception &e) { VrvLog("Radar colours preview: %s",e.what()); }
}
void ApplyRadarColours(State &s, bool saveSprite)
{
	s.radarError.clear();
	if(OwnsRadar(s.mine,false)) {
		uint8_t r,g,b; RadarLineColour(s.mine,r,g,b);
		const int rgb[]={r,g,b};
		for(int c=0;c<3;++c) if(IFace_GetInteger(hudtune::kSTYLE_COLOURS[c])!=rgb[c])
			IFace_SetInteger(hudtune::kSTYLE_COLOURS[c],rgb[c]);
	}
	if(!saveSprite || !OwnsRadar(s.mine,true)) return;
	const fs::path profile=ProfileFile(L"addon");
	if(profile.empty()) {s.radarError="Radar sprite not saved: no profile folder.";return;}
	const fs::path folder=profile/hudtune::kRIM_FOLDER,path=folder/hudtune::kRIM_FILE;
	const auto tint=RadarTint(s.mine,true);
	std::error_code error;
	if(!RadarStyle(s.mine,true) && crosshair::Plain(tint)) {
		fs::remove(path,error); // only VRV's exact owned override
		if(error) s.radarError="Radar sprite reset failed: could not remove VRV's override.";
		return;
	}
	crosshair::Picture picture;
	if(!crosshair::DecodeDds(RadarSpriteSource(s),picture)) {
		s.radarError="Radar sprite not saved: could not decode the original texture.";
		VrvLog("Radar colours: could not decode the original radar sprite"); return;
	}
	crosshair::Colour(picture,tint);
	const std::string bytes=crosshair::PictureDds(picture);
	if(ReadAll(path)==bytes) return;
	fs::create_directories(folder,error);
	if(error || !WriteAll(path,bytes)) {s.radarError="Radar sprite not saved: could not write the profile override."; VrvLog("Radar colours: could not write %ls",path.c_str());}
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
	const ColourFiles colours = ProjectColourParts(s.sources, l);
	// The Font Tool's roles (FontTool.h): here only those whose files the
	// engine has indexed, in a menu session only those the session holds.
	const fs::path fontFolder = folder / fonts::kFOLDER;
	const fonts::Applied applied = fonts::ReadApplied(fontFolder);
	ColourFiles files = WithFonts(colours, fonts::Resolvable(applied, [](const std::string &name) { return DoesFileExist(name.c_str()) != 0; }));
	for(auto& file:files)file.second=vrv::uistyle::Project(std::move(file.second));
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
bool Make(State &s)
{
	if(!DoesFileExist(kPANEL_FILE)) return false;
	if(!ExecRuntimeCfg(SwatchGroups(s.groups, s.now, LookOf(s.mine)))) return false;
	MakeRadarPreview(s);
	auto &preview=RadarPreviewState();
	// ExecRuntimeCfg owns a 4096-byte mount file. The full panel is already
	// indexed in the preview session; execute that CFG by name instead. Only
	// one stream is active: a layer mounted since (Killfeed, hitmarkers, bars)
	// hides the preview's files, and Exec of a file not found aborts the game
	// (T-653). The preview's stream goes first; still not found, the plain panel.
	const bool own=!preview.panel.empty() && ExecRuntimeCfg("ConfigureFileSystem(){SetActiveStream(\""+preview.stream+"\");}") &&
		DoesFileExist(preview.panel.c_str());
	if(!own && !preview.panel.empty()) { VrvLog("Radar colours preview: %s is not found; the plain panel",preview.panel.c_str()); preview.signature.clear(); }
	if(!own && !DoesFileExist(kPANEL_FILE)) return false;
	IFace_Exec(own ? preview.panel.c_str() : kPANEL_FILE);
#ifdef VRV_TEST_HOOKS
	VrvLog("TEST prefs panel: made from %s", own ? preview.panel.c_str() : kPANEL_FILE);
#endif
	for(std::string &t : s.shown) t.clear();
	s.sliderShown.clear();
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
	EndSlider(s);
	const Line &l = kLINES[line];
	std::string status;
	const std::string was = ValueText(s, line);
	if(l.target == kLOOK)
	{
		if(!strcmp(l.key, "colour.preset")) PutLook(s.mine, PresetLook(button, LookOf(s.mine)));
		else Put(s, line, Pressed(l, ValueOf(s.mine, line), button));
		Store(s.mine);
		WriteColours(s);
		// A reticle row of the Races page: the reticles' tint follows at once.
		if(!strncmp(l.key, "race.ret.", 9))
		{
			const int reticleRace = RaceOfReticle(s.mine);
			crosshair::SetRaceTint(reticleRace >= 0, reticleRace >= 0 ? RaceReticle(s.mine, reticleRace) : crosshair::Tint());
		}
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
		const float cur = IsVrvLive(l) ? ValueOf(s.mine, line) : IFace_GetFloat(l.key);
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
		else if(!IsSat(l) && !IsChunk(l) && !IsAvionics(l)) IFace_SetFloat(l.key, v);
		Store(s.mine);
		status = LiveSaid(l, was, ValueText(s, line), Shown(l, s.game[line]));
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
		s.mine.erase(ValueKey(s.mine, l.key));
		if(l.target == kRADAR) { s.mine[l.key]=l.game; radar=true; continue; }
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
	// palette with it (a single row's reset leaves the other races alone).
	if(only == -2 || (only == -1 && (s.page == 1 || s.page == 12)))
	{
		for(int r = 0; r < kRACE_COUNT; ++r)
		{
			for(int f = 0; f < 7; ++f) s.mine.erase(RacePaletteKey(r, kCOLOUR_FIELD_KEYS[f]));
			for(const char *field : { "ret.on", "ret.hue", "ret.sat", "ret.light" })
				s.mine.erase(std::string("race.") + std::to_string(r) + "." + field);
		}
	}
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
	if(cameraReset) ViewEdited(s,only>=0 ? kLINES[only].key : "sat.view");
	Store(s.mine);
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
		// The Races page's button: the palette the player already uses, taken as
		// this race's starting point.
		const int race = RaceEdited(s.mine);
		if(race < 0) { SetStatus("Race HUD is off; turn it on and pick a race."); return kSTAY; }
		PutLookAt(s.mine, LookOf(s.mine, -1), race);
		const bool saved = Store(s.mine);
		WriteColours(s); Remake(s);
		SetStatus(saved ? Said("%s now takes your own palette; the HUD page edits it.", kRACE_NAMES[race])
			: "Palette copied; VRV-prefs.txt could not be saved.");
		return kSTAY;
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
	s.made = s.restored = s.teamsSynced = false;
	s.line = -1;
    s.hotkeys = false;
    s.hotkeyMode = 0;
    s.backDown = false;
}

void Restore()
{
	State &s = Current();
	if(s.restored) return;
	s.restored = true;
	Load(s.mine);
	// The Races page's reticle colour of the race the player played last: the
	// reticles' tint, so the pictures of the next start are that race's.
	if(const int reticleRace = RaceOfReticle(s.mine); reticleRace >= 0) crosshair::SetRaceTint(true, RaceReticle(s.mine, reticleRace));
	else crosshair::SetRaceTint(false, crosshair::Tint());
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
	ApplyRadarColours(s,true);
	ApplyGridDensity(s);
	WriteColours(s);
	WriteStartup(s);
	WriteMenu(s);
	if(!s.mine.empty()) VrvLog("Settings: %u of the player's values (VRV-prefs.txt), team colours %d, %u colour groups of the game",
		static_cast<unsigned>(s.mine.size()), teams, static_cast<unsigned>(s.groups.size()));
}

bool Show(int page)
{
	State &s = Current();
	EndSlider(s);
	if(page < 1 || page >= kPAGES) return false;
	if(!s.made && !Make(s)) return false;
	s.page = page;
    s.hotkeys = false;
	IFace_Activate(kWINDOW);
	IFace_SetInteger(hudtune::kPAGE_VAR, page);
	Pick(s);
	ShowChildren(s);
	ShowValues(s);
	ShowPick(s);
	return true;
}
bool ShowHotkeys(){if(!Show(4))return false;State&s=Current();s.hotkeys=true;ShowChildren(s);ShowHelp(s);return true;}

void Hide() { EndSlider(Current()); if(Current().made) IFace_Deactivate(kWINDOW); }
bool Shown() { return Current().made && IFace_IsActive(kWINDOW + 1); }

int Click(int px, int py, int width, int height)
{
	State &s = Current();
	EndSlider(s);
	const float scale = RuntimeHudScale();
	float x = 0.0f, y = 0.0f;
	hudtune::ToPanel(px, py, width, height, scale > 0.0f ? scale : 1.0f, x, y);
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
	VrvLog("Settings: click at %d %d of %d x %d (panel %.1f %.1f at scale %.2f, page %d): button %d", px, py, width, height, x, y, scale, s.page, code);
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
	const float scale=RuntimeHudScale();
	hudtune::ToPanel(px,py,width,height,scale>0?scale:1.0f,x,y);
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

float LiveValue(const char *key)
{
	if(key && !strcmp(key,"sat.viewstamp")) return static_cast<float>(Current().viewStamp);
	if(key && !strcmp(key,"sat.viewcommand")) return static_cast<float>(Current().viewCommand);
	const int idx = LineOf(key);
	if(idx < 0) return 0.0f;
	const State &s = Current();
	if(!s.restored) return kLINES[idx].game;
	return ValueOf(s.mine, idx);
}
bool RadarColoursOwned() { return OwnsRadar(Current().mine,false); }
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

} }
