#pragma once
// The crosshair packs (T-499): the reticles of every weapon swapped for a
// pack's, on the Esc menu's VRV Crosshair page (opened from VRV Screen). The
// game's reticles are ten pictures, bz2r_res\baked\HUD\reticles, each a 4 x 4
// sheet. A pack carries its own copy of each under its own name in VRV's
// files (made by tools/New-CrosshairPack.ps1 from crosshair\<pack>\*.png, so
// it does not take the game's place while it is off); the switch puts them
// under the game's names into the profile's addon\VRV Crosshair, which the
// game searches before its own, for the next start, as the owner's reticle
// mods and the radar's rim (HudTuner.h) do. The game's own pack takes them
// away again.
#include <cstdio>
#include <cstring>
#include <string>

namespace vrv { namespace crosshair {

// The game's reticles, a pack carries all of them.
static const char *const kRETICLES[] = { "ir_cann", "ir_com", "ir_horn", "ir_mag", "ir_mort", "ir_rckt", "ir_shad", "sr_cann", "sr_mort", "sr_rcksp" };
static const int kRETICLE_COUNT = static_cast<int>(sizeof(kRETICLES) / sizeof(kRETICLES[0]));

// A pack: its name (the profile's and the page's), its button, and the start
// of its files' names in VRV's files (none: the game's own reticles).
struct Pack { const char *name, *label, *prefix; };
static const Pack kPACKS[] = {
	{ "Standard", "Game's own", nullptr },
	// vacuum34's reticles 0.6 (crosshair\SOURCES.md): VACUI's reticles_0.6,
	// the reticles of the BZ1 User Interface mod.
	{ "vac34_crosshair_pack_0.6", "vac34 0.6", "vac34_xh06_" },
};
static const int kPACK_COUNT = static_cast<int>(sizeof(kPACKS) / sizeof(kPACKS[0]));
static inline int PackOf(const char *name)
{
	for(int i = 0; i < kPACK_COUNT; ++i)
		if(!strcmp(kPACKS[i].name, name)) return i;
	return -1;
}
// A pack's copy of a reticle in VRV's files.
static inline std::string ItemFile(int pack, int reticle) { return std::string(kPACKS[pack].prefix) + kRETICLES[reticle] + ".dds"; }
// The reticle under the game's name.
static inline std::string GameFile(int reticle) { return std::string(kRETICLES[reticle]) + ".dds"; }

// The page's radio buttons (vrv_escape_crosshair.cfg): the pack's place in
// kPACKS (VRV's variables, vrv_heal_vars.cfg).
static const char *const kPACK_VAR = "vrv.crosshair.pack";
static inline int Clamp(int value) { return value >= 0 && value < kPACK_COUNT ? value : 0; }

// VRV's copies: the folder under the profile's addon.
static const wchar_t *const kFOLDER = L"VRV Crosshair";

// The player's pack in the profile (VRV-crosshair.txt): a first line, then
// the pack's name. The game's own when the file is missing, not VRV's or
// names a pack this VRV does not carry.
static const char *const kFILE_HEAD = "VRV-crosshair 1";
static inline std::string Text(int pack)
{
	return std::string(kFILE_HEAD) + "\n" + kPACKS[Clamp(pack)].name + "\n";
}
static inline bool Parse(const std::string &text, int &pack)
{
	pack = 0;
	const size_t end = text.find('\n');
	std::string first = text.substr(0, end);
	if(!first.empty() && first.back() == '\r') first.pop_back();
	if(first != kFILE_HEAD || end == std::string::npos) return false;
	std::string name = text.substr(end + 1);
	name = name.substr(0, name.find_first_of("\r\n"));
	const int found = PackOf(name.c_str());
	if(found < 0) return false;
	pack = found;
	return true;
}

} }
