#ifndef VRV_PREFERENCES_H__
#define VRV_PREFERENCES_H__

#include <ScriptUtils.h>
#include "ProfilePath.h"
#include "NativeOrderStream.h"
#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include <wchar.h>
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#ifdef near
#undef near
#endif
#ifdef far
#undef far
#endif
#include "ExperimentalPrefs.h"
#include "HudSharpPrefs.h"

// Local preferences are separate from mission state. Loading a save only
// displays its own settings; only subsequent user edits update this file.
namespace VrvPreferences
{
// GRAPHICS..COUNT: the game's own graphics options VRV sets a default for
// (Esc > Graphics: Default FOV (on entry), Anisotropic Filtering), last;
// VRV's Defaults button leaves them alone.
enum { SECURE_SHARE = 8, HEAL_RECYCLER = 10, DEFEND_DEEPNESS = 17, HEAL_FACTORY = 11, HEAL_BUILDINGS = 12, BUILD_RECYCLER = 18, BUILD_FACTORY = 19, BUILD_PRIORITY = 20, DEFEND_SHARE = 21, NEW_TURRETS = 24, INPUT_PITCH = 25, INPUT_STEER = 26, TAUNTS = 27, SCREEN = 28, HIT_FLASH = 28, POD_FLASH = 32, AMMO_FLASH = 37, HIT_TIME = 42, SHIELD_FLASH = 43, SCREEN_END = 48,
	JET = 48, JET_KEY = 53, JET_END = 55, ORDERS = 56, GRAPHICS = 72, FOV = 72, ANISOTROPY = 73,
	SECURE_NAV = 74, LOD = 78, BUILD_DELAY = 79, AI_JET = 80, POCKET_KEY = 81, MIN_SCAVENGERS = 82,
	POCKET_AUTO = 83, POCKET_AUTO_HP = 84, POCKET_AUTO_AMMO = 85,
	ROLL_LEFT = 86, ROLL_RIGHT = 87, ROLL_RATE = 88, ROLL_ACCELERATION = 89, ROLL_BANK = 90,
	ROLL_CONTINUOUS = 91, ROLL_LEVEL = 92, ROLL_ENABLED = 93, ROLL_PROGRESSIVE = 94,
	ROLL_START_HEIGHT = 95, ROLL_RAMP_HEIGHT = 96, ROLL_RESPONSE = 97, COUNT = 98 };
struct Option { const char *name; int min, max, initial; };
static const Option options[COUNT] = {
	{ "options.instant.bool20", 0, 1, 0 },
	{ "vrv.orders.repairpercent", 1, 50, 25 },
	{ "vrv.orders.podseconds", 5, 15, 10 },
	{ "options.instant.bool24", 0, 3, 3 }, // new combat craft: Secure Pools
	{ "options.instant.bool25", 0, 1, 0 },
	{ "options.instant.bool27", 0, 1, 0 },
	{ "options.instant.bool28", 0, 19, 13 }, // Factory 3: Tank.
	{ "vrv.orders.autotarget", 0, 1, 1 }, // Auto Target on by default
	{ "vrv.orders.turretsecureshare", 10, 100, 100 },
	{ "vrv.heal.mode", 0, 2, 2 }, // Heal All: Base
	{ "vrv.heal.recycler", 0, 95, 65 },
	{ "vrv.heal.factory", 0, 95, 50 },
	{ "vrv.heal.buildings", 0, 95, 35 },
	{ "vrv.heal.share", 10, 100, 50 },
	{ "vrv.heal.patient", 50, 100, 90 },
	{ "vrv.orders.securemode", 0, 2, 2 }, // Aggressive by default (closes the enemy perimeter)
	{ "vrv.orders.huntmode", 0, 3, 2 }, // Hunt: Chaos, Group, Adaptive (default), Destroy
	{ "vrv.orders.defenddeepness", 10, 100, 100 },
	{ "vrv.orders.buildrecycleritem", 1, 9, 1 },
	{ "vrv.orders.buildfactoryitem", 1, 10, 3 },
	{ "vrv.orders.buildpriority", 0, 2, 2 },
	{ "vrv.orders.turretdefendshare", 10, 100, 100 },
	{ "vrv.orders.autobasenav", 0, 1, 1 },
	{ "vrv.orders.apcwait", 10, 120, 30 }, // APC ground wait after a drop, seconds
	{ "vrv.orders.newturrets", 0, 2, 2 }, // new turrets: Secure Pools by default
	// Native input scales display ten percent per step. 0 is what the engine
	// reports before its input variables exist: never a choice (it stuck at 10 %).
	{ "inputbind.pitch.scale", 1, 10, 4 },
	{ "inputbind.steer.scale", 1, 10, 7 },
	// Talkative AI (Esc > Play): the computers' taunts in the message box, off
	// by default (seen in play: the box hung over the view). The game's own
	// switch; VRV keeps its choice. The landing page stays at ORDERS - 1.
	{ "options.play.taunts", 0, 1, 0 },
	// SCREEN..SCREEN_END, Esc > Play > VRV Screen (UnitOrders::ScreenEffects),
	// the player's own view: incoming-damage edges (strength, % opacity,
	// colour and, last, tenths of a second), and a flash in a pod's colour
	// when a pod repairs or rearms the ship (strength, tenths of a second,
	// colour). Edges default to70% for0.6s; pod flashes remain faint/short.
	// Existing saved choices keep their values; no preference record widens.
	{ "vrv.view.hitflash", 0, 100, 70 },
	{ "vrv.view.hitred", 0, 255, 255 },
	{ "vrv.view.hitgreen", 0, 255, 0 },
	{ "vrv.view.hitblue", 0, 255, 0 },
	{ "vrv.view.podflash", 0, 100, 5 },
	{ "vrv.view.podtime", 1, 20, 1 },
	{ "vrv.view.podred", 0, 255, 40 },
	{ "vrv.view.podgreen", 0, 255, 120 },
	{ "vrv.view.podblue", 0, 255, 255 },
	{ "vrv.view.ammoflash", 0, 100, 0 },
	{ "vrv.view.ammotime", 1, 20, 1 },
	{ "vrv.view.ammored", 0, 255, 0 },
	{ "vrv.view.ammogreen", 0, 255, 1 },
	{ "vrv.view.ammoblue", 0, 255, 0 },
	{ "vrv.view.hittime", 1, 20, 6 },
	// The player's shield back whole (UnitOrders::Shields): a faint purple
	// flash (strength, tenths of a second, colour).
	{ "vrv.view.shieldflash", 0, 100, 5 },
	{ "vrv.view.shieldtime", 1, 20, 3 },
	{ "vrv.view.shieldred", 0, 255, 170 },
	{ "vrv.view.shieldgreen", 0, 255, 60 },
	{ "vrv.view.shieldblue", 0, 255, 255 },
	// JET..JET_END, Esc > Play > Jet >> (UnitOrders::PlayerJets,
	// JetBoost.h), the player's own control: the jet key pushes the craft
	// along its own up with the thrust (metres per second, each second) for
	// the burn (tenths of a second), anywhere, once per cooldown (tenths of a
	// second, after a whole burn; a shorter one waits its share). On by
	// default, the owner's values: 60 m/s each second for 0.6 s, about 40 m
	// up from level ground, 10 s after a whole burn. Two keys, Windows key
	// codes the player binds on the page (UnitOrders::JetKeys), 0 none: Alt
	// and none by default.
	{ "vrv.jet.on", 0, 1, 1 },
	{ "vrv.jet.thrust", 10, 80, 60 },
	{ "vrv.jet.burn", 1, 30, 6 },
	{ "vrv.jet.ground", 1, 10, 4 }, // the old start height: kept in profiles, unused (the jet fires anywhere)
	{ "vrv.jet.cooldown", 0, 300, 100 },
	{ "vrv.jet.key1", 0, 255, 18 }, // Alt
	{ "vrv.jet.key2", 0, 255, 0 },
	{ "vrv.escape.landing", 0, 2, 0 }, // Local UI only, never mission/lockstep state.
	{ "options.instant.bool4", 0, 1, 1 },
	{ "options.instant.bool5", 0, 100, 30 },
	{ "options.instant.bool6", 4, 30, 12 },
	{ "options.instant.bool7", 0, 6, 2 },
	{ "options.instant.bool8", 2, 60, 11 },
	{ "options.instant.bool9", 0, 30, 4 },
	{ "options.instant.bool10", 50, 500, 220 },
	{ "options.instant.bool11", 2, 12, 6 },
	{ "options.instant.bool12", 0, 1, 1 },
	{ "options.instant.bool13", 0, 100, 30 },
	{ "options.instant.bool14", 4, 30, 12 },
	{ "options.instant.bool15", 0, 6, 2 },
	{ "options.instant.bool16", 2, 60, 11 },
	{ "options.instant.bool17", 0, 30, 4 },
	{ "options.instant.bool18", 50, 500, 220 },
	{ "options.instant.bool19", 2, 12, 6 },
	{ "options.graphics.defaultfov", 30, 150, 90 }, // VRV plays at a 90 degree field of view by default
	{ "options.graphics.anisotropy", 0, 16, 16 }, // and at the highest anisotropic filtering
	{ "vrv.orders.secureturretnav", 0, 1, 0 },
	{ "vrv.orders.secureturretnavpriority", 0, 1, 0 }, // 0 far first, 1 near first
	{ "vrv.orders.secureunitnav", 0, 1, 0 },
	{ "vrv.orders.secureunitnavpriority", 0, 1, 0 },
	{ "vrv.lod", 0, 1, 1 }, // T-705: the game draws VRV's LOD models while this is On
	// T-704: seconds the AutoBuild cap waits with the scrap full before it
	// spends it; 0 builds at once, as before.
	{ "vrv.orders.builddelay", 0, 60, 0 },
	{ "vrv.jet.ai", 0, 1, 1 },
	// T-917: the pocket service charge's key (PocketService.h), a Windows key
	// code the player binds on VRV's Hotkeys page (UnitOrders::PocketKey).
	{ "vrv.pocket.key", 0, 255, 20 }, // CapsLock
	// T-990: the minimum number of scavengers AutoBuild builds at the opening
	// regardless of the normal rules. 1 keeps the earlier behaviour.
	{ "vrv.orders.minscavengers", 0, 10, 1 },
	{ "vrv.orders.portablepod", 0, 1, 0 },
	{ "vrv.orders.portablepodhp", 0, 100, 50 },
	{ "vrv.orders.portablepodammo", 0, 100, 25 },
	{ "vrv.airroll.left", 0, 255, 81 }, // Q
	{ "vrv.airroll.right", 0, 255, 69 }, // E
	{ "vrv.airroll.rate", 30, 360, 200 },
	{ "vrv.airroll.acceleration", 90, 1800, 900 },
	{ "vrv.airroll.bank", 15, 85, 55 },
	{ "vrv.airroll.continuous", 0, 1, 0 },
	{ "vrv.airroll.level", 0, 1, 1 },
	{ "vrv.airroll.enabled", 0, 1, 1 },
	{ "vrv.airroll.progressive", 0, 1, 1 },
	{ "vrv.airroll.startheight", 2, 30, 8 },
	{ "vrv.airroll.rampheight", 2, 50, 15 },
	{ "vrv.airroll.response", 40, 320, 140 }
};
// Presentation only: retain the two legacy flags in profiles, saves and MPI.
// The UI exposes one choice: Off=0, Far first=1, Near first=2. Its last
// published value lives in native UI state, shared by prediction observers.
inline void SecureNavUi(bool CaptureEdits)
{
	const char *modes[] = { "vrv.orders.secureturretnavmode", "vrv.orders.secureunitnavmode" };
	const char *seen[] = { "vrv.orders.secureturretnavmodeseen", "vrv.orders.secureunitnavmodeseen" };
	for(int row=0;row<2;++row)
	{
		const int index=SECURE_NAV+2*row;
		const int current=IFace_GetInteger(modes[row]);
		const int previous=IFace_GetInteger(seen[row]);
		if(CaptureEdits && previous>=0 && current!=previous && current>=0 && current<=2)
		{
			const int enabled=current?1:0;
			if(IFace_GetInteger(options[index].name)!=enabled) IFace_SetInteger(options[index].name,enabled);
			// Off retains the old priority, including an explicit saved choice.
			if(current && IFace_GetInteger(options[index+1].name)!=current-1)
				IFace_SetInteger(options[index+1].name,current-1);
		}
		const int published=IFace_GetInteger(options[index].name)==1 ? 1+(IFace_GetInteger(options[index+1].name)==1?1:0) : 0;
		// Equal native writes cancel a radio's in-progress mouse press.
		if(current!=published) IFace_SetInteger(modes[row],published);
		if(previous!=published) IFace_SetInteger(seen[row],published);
	}
}
inline bool Valid(int i, int value)
{
	return (value >= options[i].min) && (value <= options[i].max) && !((i == 6) && (value == 10));
}
inline void Defaults(int *values)
{
	for(int i = 0; i < COUNT; ++i) values[i] = options[i].initial;
}
// Name: a file in the profile folder (ProfilePath.h).
inline bool ProfileFile(wchar_t *path, size_t capacity, const wchar_t *Name)
{
	const std::wstring root = vrv::profile::Folder();
	if(root.empty() || (root.size() >= 1024)) return false;
	return swprintf_s(path, capacity, L"%s%s", root.c_str(), Name) > 0;
}
inline bool Path(wchar_t *path, size_t capacity)
{
	return ProfileFile(path, capacity, L"VRV-preferences.txt");
}
// Seen (optional): which settings the file holds.
inline bool Load(int *values, bool *Seen = NULL, bool *NeedsProfileUpgrade = NULL)
{
	Defaults(values);
	if(NeedsProfileUpgrade) *NeedsProfileUpgrade = false;
	bool seen[COUNT] = {};
	if(Seen) memset(Seen, 0, sizeof(bool) * COUNT);
	wchar_t path[1100];
	if(!Path(path, _countof(path))) return false;
	FILE *file = NULL;
	if(_wfopen_s(&file, path, L"r") != 0) return false;
	char line[256];
	// Version 1 files are from before the base-call defaults of 0.3.12,
	// version 2 from before the faint screen defaults of 0.3.14.
	if(!fgets(line, sizeof(line), file) || (strcmp(line, "VRV-preferences 1\n") && strcmp(line, "VRV-preferences 2\n") &&
		strcmp(line, "VRV-preferences 3\n") && strcmp(line, "VRV-preferences 4\n")))
	{
		fclose(file);
		return false;
	}
	const bool beforeAirRoll = strcmp(line, "VRV-preferences 4\n") != 0;
	const bool before312 = strcmp(line, "VRV-preferences 1\n") == 0;
	const bool before314 = before312 || (strcmp(line, "VRV-preferences 2\n") == 0);
	while(fgets(line, sizeof(line), file))
	{
		char name[96], extra;
		int value;
		if(sscanf_s(line, "%95s %d %c", name, (unsigned)sizeof(name), &value, &extra, 1u) != 2) continue;
		for(int i = 0; i < COUNT; ++i)
			if((strcmp(name, options[i].name) == 0) && Valid(i, value)) { values[i] = value; seen[i] = true; }
	}
	// Profiles from the single-selector menu retain that producer's choice.
	const int old = values[6];
	if(!seen[BUILD_PRIORITY]) values[BUILD_PRIORITY] = old == 0 ? 0 : old < 10 ? 1 : 2;
	if(!seen[BUILD_RECYCLER] && old > 0 && old < 10) values[BUILD_RECYCLER] = old;
	if(!seen[BUILD_FACTORY] && old > 10 && old < 20) values[BUILD_FACTORY] = old-10;
	// Migrate the old untouched repair default; new profiles can still
	// explicitly choose 10, and mission saves retain their own threshold.
	if(!seen[BUILD_PRIORITY] && values[1]==10) values[1]=25;
	// Profiles from before New turrets hold the old 50 % turret shares, all but
	// always untouched: the new default, 100 %, replaces them.
	if(!seen[NEW_TURRETS] && values[SECURE_SHARE]==50) values[SECURE_SHARE]=100;
	if(!seen[NEW_TURRETS] && values[DEFEND_SHARE]==50) values[DEFEND_SHARE]=100;
	// Base calls and turret Deepness: a version 1 profile holds the old
	// defaults (recycler 50 %, factory 30 %, other buildings never, Deepness
	// 40 %), all but always untouched; once, the new ones (65, 50, 35, 100 %)
	// replace them. The file is version 2 after.
	if(before312 && values[HEAL_RECYCLER]==50) values[HEAL_RECYCLER]=65;
	if(before312 && values[HEAL_FACTORY]==30) values[HEAL_FACTORY]=50;
	if(before312 && values[HEAL_BUILDINGS]==0) values[HEAL_BUILDINGS]=35;
	if(before312 && values[DEFEND_DEEPNESS]==40) values[DEFEND_DEEPNESS]=100;
	// Ancient default values migrate to the current indicator/pod defaults;
	// other choices and current-version profiles retain their saved values.
	if(!seen[HIT_TIME] && values[HIT_FLASH]==100) values[HIT_FLASH]=options[HIT_FLASH].initial;
	if(!seen[HIT_TIME] && values[POD_FLASH]==60) values[POD_FLASH]=options[POD_FLASH].initial;
	if(!seen[HIT_TIME] && values[AMMO_FLASH]==60) values[AMMO_FLASH]=options[AMMO_FLASH].initial;
	// The same one-time migration covers the 0.3.12 default values.
	// Old profiles stored the Pod's Q default even if it was never edited.
	if(beforeAirRoll && values[POCKET_KEY] == 'Q') values[POCKET_KEY] = options[POCKET_KEY].initial;
	if(before314 && values[HIT_FLASH]==25) values[HIT_FLASH]=options[HIT_FLASH].initial;
	if(before314 && values[POD_FLASH]==10) values[POD_FLASH]=options[POD_FLASH].initial;
	if(before314 && values[POD_FLASH + 1]==2) values[POD_FLASH + 1]=options[POD_FLASH + 1].initial;
	const bool ok = !ferror(file);
	fclose(file);
	if(Seen) memcpy(Seen, seen, sizeof(seen));
	if(NeedsProfileUpgrade) *NeedsProfileUpgrade = ok && beforeAirRoll;
	return ok;
}
// The main menu's Options run no mission DLL. VRV's pages there (the game's
// options screen with vrv_shell_options.cfg, WorkshopBootstrap) show the
// profile through addon\VRV Menu\vrv_menu_values.cfg, which Store keeps up
// to date; the game finds the folder's files from its next start (it mounts
// addon as it starts). Opening the Options sets kMENU_SHOWN, the player's
// changes stay in the variables, and the next mission takes them into the
// profile (AdoptMenu).
static const char kMENU_SHOWN[] = "vrv.menu.shown";
// The jet keys' names on VRV's pages: string variables of VRV's own
// (vrv_heal_vars.cfg makes them).
static const char *const kJET_KEY_NAMES[2] = { "vrv.jet.name1", "vrv.jet.name2" };
// T-917: the pocket service charge's key name on VRV's Hotkeys page.
static const char kPOCKET_KEY_NAME[] = "vrv.pocket.name";
static constexpr const char *kROLL_KEY_NAMES[] = { "vrv.airroll.leftname", "vrv.airroll.rightname" };
// A key's name in ASCII, without spaces or quotes (the main menu's values
// file sets it with Cmd, in single quotes): VRV's own for letters, digits, the mouse and the keys Windows
// names by the keyboard layout's language, else Windows' name when it is
// ASCII (the punctuation keys), else KEY and the key code.
#pragma comment(lib, "user32.lib")
inline void KeyName(int Key, char *Name, size_t Size)
{
	static const struct { int key; const char *name; } own[] = { { 0x01, "MOUSE1" }, { 0x02, "MOUSE2" }, { 0x04, "MOUSE3" },
		{ 0x05, "MOUSE4" }, { 0x06, "MOUSE5" }, { 0x08, "BACKSPACE" }, { 0x09, "TAB" }, { 0x0D, "ENTER" }, { 0x10, "SHIFT" },
		{ 0x11, "CTRL" }, { 0x12, "ALT" }, { 0x13, "PAUSE" }, { 0x14, "CAPSLOCK" }, { 0x20, "SPACE" }, { 0x21, "PAGEUP" },
		{ 0x22, "PAGEDOWN" }, { 0x23, "END" }, { 0x24, "HOME" }, { 0x25, "LEFT" }, { 0x26, "UP" }, { 0x27, "RIGHT" },
		{ 0x28, "DOWN" }, { 0x2C, "PRINTSCREEN" }, { 0x2D, "INSERT" }, { 0x2E, "DELETE" }, { 0x5D, "MENU" }, { 0x6A, "NUM*" },
		{ 0x6B, "NUM+" }, { 0x6D, "NUM-" }, { 0x6E, "NUM." }, { 0x6F, "NUM/" }, { 0x90, "NUMLOCK" }, { 0x91, "SCROLLLOCK" } };
	if(Key <= 0) { strcpy_s(Name, Size, "-"); return; }
	for(const auto &k : own) if(k.key == Key) { strcpy_s(Name, Size, k.name); return; }
	if(((Key >= '0') && (Key <= '9')) || ((Key >= 'A') && (Key <= 'Z'))) { sprintf_s(Name, Size, "%c", (char)Key); return; }
	if((Key >= 0x60) && (Key <= 0x69)) { sprintf_s(Name, Size, "NUM%d", Key - 0x60); return; }
	if((Key >= 0x70) && (Key <= 0x87)) { sprintf_s(Name, Size, "F%d", Key - 0x6F); return; }
	char text[64] = "";
	const UINT scan = MapVirtualKeyA((UINT)Key, 0 /* MAPVK_VK_TO_VSC */);
	if(scan) GetKeyNameTextA((LONG)(scan << 16), text, (int)sizeof(text));
	size_t n = 0;
	for(const char *c = text; *c && (n + 1 < Size); ++c)
	{
		if((unsigned char)*c >= 0x80) { n = 0; break; }
		if((*c != ' ') && (*c != '"') && (*c != '\'')) Name[n++] = (char)toupper((unsigned char)*c);
	}
	if(n == 0) { sprintf_s(Name, Size, "KEY%d", Key); return; }
	Name[n] = '\0';
}
// T-705: whether the game may draw VRV's LOD models. The LOD lines are put
// into the ODFs at the start of a mission, so the value is read from the
// profile itself: the mission's variables carry it only later.
inline bool LodModels()
{
	int values[COUNT];
	return Load(values) ? (values[LOD] != 0) : true;
}
inline bool MenuSetting(int i)
{
	// The game's own input scales are not on VRV's pages, and outside a
	// mission the game reports them as 0.
	return ((i >= 0) && (i < ORDERS) && (i != INPUT_PITCH) && (i != INPUT_STEER)) ||
		(i == MIN_SCAVENGERS) || ((i >= POCKET_AUTO) && (i < COUNT));
}
inline bool MenuFolder(wchar_t *path, size_t capacity)
{
	wchar_t addon[1100];
	if(!ProfileFile(addon, _countof(addon), L"addon") || !ProfileFile(path, capacity, L"addon\\VRV Menu")) return false;
	CreateDirectoryW(addon, NULL);
	CreateDirectoryW(path, NULL);
	return true;
}
inline bool StoreMenu(const int *values)
{
	wchar_t folder[1100], path[1140], temporary[1160];
	if(!MenuFolder(folder, _countof(folder)) || (swprintf_s(path, L"%s\\vrv_menu_values.cfg", folder) < 0) ||
		(swprintf_s(temporary, L"%s.tmp", path) < 0))
		return false;
	FILE *file = NULL;
	if(_wfopen_s(&file, temporary, L"w") != 0) return false;
	bool ok = fputs("// VRV writes this file: VRV's settings in this profile, for the main menu's Options.\n", file) >= 0;
	for(int i = 0; i < COUNT; ++i)
		if(MenuSetting(i))
			ok = (fprintf(file, "Cmd(\"%s %d\");\n", options[i].name, Valid(i, values[i]) ? values[i] : options[i].initial) >= 0) && ok;
	for(int k = 0; k < 2; ++k)
	{
		char name[48];
		KeyName(Valid(JET_KEY + k, values[JET_KEY + k]) ? values[JET_KEY + k] : options[JET_KEY + k].initial, name, sizeof(name));
		// Quoted as the game's own cfgs quote text in Cmd: bare, "-" (no key)
		// read as a number ("Error : (col 15) Numeric value required").
		ok = (fprintf(file, "Cmd(\"%s '%s'\");\n", kJET_KEY_NAMES[k], name) >= 0) && ok;
	}
	{
		char name[48];
		KeyName(Valid(POCKET_KEY, values[POCKET_KEY]) ? values[POCKET_KEY] : options[POCKET_KEY].initial, name, sizeof(name));
		ok = (fprintf(file, "Cmd(\"%s '%s'\");\n", kPOCKET_KEY_NAME, name) >= 0) && ok;
	}
	{
		for(int k = 0; k < 2; ++k)
		{
			char name[48];
			const int index = ROLL_LEFT + k;
			KeyName(Valid(index, values[index]) ? values[index] : options[index].initial, name, sizeof(name));
			ok = (fprintf(file, "Cmd(\"%s '%s'\");\n", kROLL_KEY_NAMES[k], name) >= 0) && ok;
		}
        const std::string expCmds = vrv::experimental::MenuCommands(vrv::experimental::LoadFromFolder(vrv::profile::Folder()));
		if(!expCmds.empty()) ok = (fputs(expCmds.c_str(), file) >= 0) && ok;
		const std::string hsCmd = vrv::hudsharp::MenuCommand(vrv::hudsharp::LoadFromFolder(vrv::profile::Folder()));
		if(!hsCmd.empty()) ok = (fputs(hsCmd.c_str(), file) >= 0) && ok;
	}
	if(fclose(file) != 0) ok = false;
	if(ok) ok = MoveFileExW(temporary, path, MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH) != 0;
	if(!ok) _wremove(temporary);
	return ok;
}
inline bool Store(const int *values,bool PersonalOnly=false)
{
	if(IsNetworkOn() && !PersonalOnly) return false;
	wchar_t path[1100], temporary[1120];
	if(!Path(path, _countof(path)) || (swprintf_s(temporary, L"%s.tmp", path) < 0)) return false;
	FILE *file = NULL;
	if(_wfopen_s(&file, temporary, L"w") != 0) return false;
	bool ok = fputs("VRV-preferences 4\n", file) >= 0;
	for(int i = 0; i < COUNT; ++i)
		ok = (fprintf(file, "%s %d\n", options[i].name, Valid(i, values[i]) ? values[i] : options[i].initial) >= 0) && ok;
	if(fclose(file) != 0) ok = false;
	if(ok) ok = MoveFileExW(temporary, path, MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH) != 0;
	if(!ok) _wremove(temporary);
	if(ok) StoreMenu(values);
	return ok;
}
// The start of a mission, before it shows VRV's settings: what the player
// changed in the main menu's Options goes into the profile. How many
// settings changed; -1 when the profile cannot be written.
inline int AdoptMenu(void)
{
	if(IFace_GetInteger(kMENU_SHOWN) != 1) return 0;
	const bool network = IsNetworkOn();
	IFace_SetInteger(kMENU_SHOWN, 0);
	int expChanged = 0;
	bool expWriteFailed = false;
	if(!network)
	{
		using namespace vrv::experimental;
		const std::wstring folder = vrv::profile::Folder();
		const Settings cur = LoadFromFolder(folder);
		Settings fromMenu;
		fromMenu.ragdoll = IFace_GetInteger(kRAGDOLL_VAR) == 1 ? 1 : 0;
		fromMenu.radar = IFace_GetInteger(kRADAR_VAR) == 1 ? 1 : 0;
		if(fromMenu != cur)
		{
			if(StoreToFolder(folder, fromMenu))
				expChanged = (fromMenu.ragdoll != cur.ragdoll ? 1 : 0) + (fromMenu.radar != cur.radar ? 1 : 0);
			else
				expWriteFailed = true;
		}
	}
	int profile[COUNT];
	Load(profile);
	int changed = 0;
	// Air Roll is the pilot's own tuning. The network mission offers it
	// through the native input stream after loading the local profile.
	const int first = network ? ROLL_RATE : 0;
	const int end = network ? ROLL_RESPONSE + 1 : COUNT;
	for(int i = first; i < end; ++i)
	{
		if(!MenuSetting(i)) continue;
		const int value = IFace_GetInteger(options[i].name);
		if(Valid(i, value) && (value != profile[i])) { profile[i] = value; ++changed; }
	}
	if(changed) return (Store(profile, network) && !expWriteFailed) ? (changed + expChanged) : -1;
	if(expWriteFailed) return -1;
	if(expChanged) return StoreMenu(profile) ? expChanged : -1;
	return 0;
}
inline vrv::experimental::Settings &ExperimentalSeen(void)
{
	static vrv::experimental::Settings seen;
	return seen;
}
inline bool &ExperimentalPrimed(void)
{
	static bool primed = false;
	return primed;
}
inline void ApplyExperimental(void)
{
	using namespace vrv::experimental;
	if(IsNetworkOn())
	{
		IFace_SetInteger(kRAGDOLL_VAR, 0);
		IFace_SetInteger(kRADAR_VAR, 0);
		ExperimentalSeen() = Settings{};
		ExperimentalPrimed() = true;
		return;
	}
	const Settings cur = LoadFromFolder(vrv::profile::Folder());
	IFace_SetInteger(kRAGDOLL_VAR, cur.ragdoll);
	IFace_SetInteger(kRADAR_VAR, cur.radar);
	ExperimentalSeen() = cur;
	ExperimentalPrimed() = true;
}
inline bool PollExperimental(void)
{
	using namespace vrv::experimental;
	if(IsNetworkOn()) return true;
	if(!ExperimentalPrimed()) { ApplyExperimental(); return true; }
	Settings now;
	now.ragdoll = IFace_GetInteger(kRAGDOLL_VAR) == 1 ? 1 : 0;
	now.radar = IFace_GetInteger(kRADAR_VAR) == 1 ? 1 : 0;
	if(now == ExperimentalSeen()) return true;
	ExperimentalSeen() = now;
	if(!StoreToFolder(vrv::profile::Folder(), now)) return false;
	int profile[COUNT];
	Load(profile);
	return StoreMenu(profile);
}
inline vrv::hudsharp::Settings &HudSharpSeen(void)
{
	static vrv::hudsharp::Settings seen;
	return seen;
}
inline bool &HudSharpPrimed(void)
{
	static bool primed = false;
	return primed;
}
inline void ApplyHudSharp(void)
{
	using namespace vrv::hudsharp;
	const Settings cur = LoadFromFolder(vrv::profile::Folder());
	IFace_SetInteger(kVAR, cur.enabled ? 1 : 0);
	HudSharpSeen() = cur;
	HudSharpPrimed() = true;
	NotifyLive(cur.enabled != 0);
}
inline bool PollHudSharp(void)
{
	using namespace vrv::hudsharp;
	if(!HudSharpPrimed()) { ApplyHudSharp(); return true; }
	Settings now;
	now.enabled = IFace_GetInteger(kVAR) != 0 ? 1 : 0;
	if(now == HudSharpSeen()) return true;
	HudSharpSeen() = now;
	NotifyLive(now.enabled != 0);
	return StoreToFolder(vrv::profile::Folder(), now);
}
inline void Capture(int *values, int first, int end)
{
	for(int i = first; i < end; ++i)
	{
		const int value = IFace_GetInteger(options[i].name);
		values[i] = Valid(i, value) ? value : options[i].initial;
	}
}
inline void Apply(const int *values, int first, int end,bool Profile=false)
{
	for(int i = first; i < end; ++i)
		if(!Profile || !IsNetworkOn() || vrv::orders::ScopeOf(i)==vrv::orders::OptionScope::Personal)
			IFace_SetInteger(options[i].name, values[i]);
}
// Talkative AI before a mission's first taunt: the game-start taunt comes
// before the orders apply the profile, and the game's own switch is on by
// default (seen in play). The profile's choice; the default in a network game.
inline void ApplyTaunts(void)
{
	int values[COUNT];
	Load(values);
	Apply(values, TAUNTS, TAUNTS + 1);
}
inline bool Changed(int *seen, int first, int end)
{
	int now[COUNT];
	Capture(now, first, end);
	bool changed = false;
	for(int i = first; i < end; ++i)
		if(!IsNetworkOn() || vrv::orders::ScopeOf(i)==vrv::orders::OptionScope::Personal)
			changed = changed || (now[i] != seen[i]);
	if(!changed) return true;
	int profile[COUNT];
	Load(profile);
	for(int i = first; i < end; ++i)
		if((!IsNetworkOn() || vrv::orders::ScopeOf(i)==vrv::orders::OptionScope::Personal) && now[i]!=seen[i]) profile[i]=now[i];
	if(!Store(profile,IsNetworkOn())) return false;
	for(int i = first; i < end; ++i) seen[i] = now[i];
	return true;
}
// The game's own limit on screen colours, GamePrefs.ini MaxColorFade: 2.0 by
// default, the most a colour fade shows (seconds and, up to 1, opacity). The
// game takes it from the profile's addon\LocalPrefs.ini as it starts. Its
// red screen when hit lands after VRV's turn, so under fire only this limit
// keeps it down (seen in play: at 0 % the screen stayed red). VRV writes the
// file while it is VRV's (its first line); a LocalPrefs.ini the player wrote
// stays as it is.
static const float kGAME_FADE_LIMIT = 2.0f;
static const char kLIMIT_MARK[] = "// VRV: Esc > Play > VRV Screen";
inline bool LimitPath(wchar_t *path, size_t capacity)
{
	return ProfileFile(path, capacity, L"addon\\LocalPrefs.ini");
}
// A LocalPrefs.ini line: its MaxColorFade into Limit.
inline void LineLimit(const char *Line, float &Limit)
{
	float value = 0.0f;
	if((_strnicmp(Line, "MaxColorFade", 12) == 0) && (sscanf_s(Line + 12, " = %f", &value) == 1)) Limit = (value < 0.0f) ? 0.0f : value;
}
// The MaxColorFade of a LocalPrefs.ini's text, else the game's own.
inline float ParseLimit(const char *Text)
{
	float limit = kGAME_FADE_LIMIT;
	for(const char *line = Text; line && *line; line = strchr(line, '\n'), line = line ? line + 1 : NULL)
		LineLimit(line, limit);
	return limit;
}
// The limit in this game: the MaxColorFade of a LocalPrefs.ini written before
// the game started, else Found, the one the game finds in its data (VRV's
// own, VRV\Config\LocalPrefs.ini, ahead of the game's empty one).
inline float StartLimit(float Found = kGAME_FADE_LIMIT)
{
	wchar_t path[1100];
	WIN32_FILE_ATTRIBUTE_DATA data;
	FILETIME created, exited, kernel, user;
	if(!LimitPath(path, _countof(path)) || !GetFileAttributesExW(path, GetFileExInfoStandard, &data) ||
		!GetProcessTimes(GetCurrentProcess(), &created, &exited, &kernel, &user) ||
		(CompareFileTime(&data.ftLastWriteTime, &created) >= 0))
		return Found;
	FILE *file = NULL;
	if(_wfopen_s(&file, path, L"r") != 0) return Found;
	float limit = kGAME_FADE_LIMIT;
	char line[256];
	while(fgets(line, sizeof(line), file))
		LineLimit(line, limit);
	fclose(file);
	return limit;
}
// The start-up settings of the Ctrl+. panel (GamePrefs.h, T-494) stand
// after this line, under the limit: each writer keeps the other's part.
static const char kSTART_MARK[] = "// VRV: Ctrl+. > Start-up, read as the game starts";
// The file's text (up to 16 KB), empty when it is not there.
inline bool ReadLocal(const wchar_t *path, char *text, size_t size)
{
	text[0] = '\0';
	FILE *file = NULL;
	if(_wfopen_s(&file, path, L"r") != 0) return false;
	const size_t length = fread(text, 1, size - 1, file);
	fclose(file);
	text[length] = '\0';
	return true;
}
inline bool WriteLocal(const wchar_t *path, const char *text)
{
	wchar_t temporary[1120], folder[1100];
	if(!ProfileFile(folder, _countof(folder), L"addon") || (swprintf_s(temporary, L"%s.tmp", path) < 0)) return false;
	CreateDirectoryW(folder, NULL);
	FILE *file = NULL;
	if(_wfopen_s(&file, temporary, L"w") != 0) return false;
	bool ok = fputs(text, file) >= 0;
	if(fclose(file) != 0) ok = false;
	if(ok) ok = MoveFileExW(temporary, path, MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH) != 0;
	if(!ok) _wremove(temporary);
	return ok;
}
// VRV's head of the file: its mark and the limit.
inline bool LimitText(char *text, size_t size, int Percent)
{
	return sprintf_s(text, size, "%s writes this file; the game reads it as it starts.\n"
		"// The game's limit on screen colours (its own is 2.0): the strongest of the hit\n"
		"// and pod flash strengths there. A LocalPrefs.ini without the first line is the\n"
		"// player's own, and VRV leaves it as it is.\n"
		"[UserPrefs]\nMaxColorFade = %.2f\n", kLIMIT_MARK, (float)((Percent > 0) ? Percent : 1) / 100.0f) >= 0;
}
// Percent: the limit as a strength, 100 % full opacity (1.0); 0 % writes
// 0.01 (1 %, 10 ms: nothing to see), never 0, which the game's notes leave
// open as perhaps "no limit". False when the file is the player's own or
// cannot be written. The start-up settings under kSTART_MARK stay.
inline bool StoreLimit(int Percent)
{
	wchar_t path[1100];
	if(!LimitPath(path, _countof(path))) return false;
	static char text[20480], old[16384];
	if(!LimitText(text, sizeof(text), Percent)) return false;
	if(ReadLocal(path, old, sizeof(old)))
	{
		if(strncmp(old, kLIMIT_MARK, sizeof(kLIMIT_MARK) - 1) != 0) return false;
		if(const char *tail = strstr(old, kSTART_MARK)) strcat_s(text, tail);
		if(strcmp(old, text) == 0) return true;
	}
	return WriteLocal(path, text);
}
// The start-up settings (Lines: "Key = value" a line, GamePrefs.h
// StartupLines) under VRV's limit: a new file takes the limit the game
// found in its data (Found, VRV\Config\LocalPrefs.ini's), an old one keeps
// its own. False when the file is the player's own or cannot be written.
inline bool StoreStartup(const char *Lines, float Found)
{
	wchar_t path[1100];
	if(!LimitPath(path, _countof(path))) return false;
	static char text[20480], old[16384];
	if(ReadLocal(path, old, sizeof(old)))
	{
		if(strncmp(old, kLIMIT_MARK, sizeof(kLIMIT_MARK) - 1) != 0) return false;
		// The head: the file up to its start-up settings.
		const char *tail = strstr(old, kSTART_MARK);
		const size_t head = tail ? (size_t)(tail - old) : strlen(old);
		if(strncpy_s(text, old, head) != 0) return false;
	}
	else if(!LimitText(text, sizeof(text), (int)(Found * 100.0f + 0.5f))) return false;
	if(Lines && *Lines)
	{
		if((strcat_s(text, kSTART_MARK) != 0) || (strcat_s(text, "\n") != 0) || (strcat_s(text, Lines) != 0)) return false;
	}
	if(strcmp(old, text) == 0) return true;
	return WriteLocal(path, text);
}
}
#endif
