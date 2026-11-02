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
// away again. Besides the owner's pack 0.6 the page offers each of the
// owner's reticle mods on its own (T-498), with a row of its frames to see.
#include <cstdio>
#include <cstring>
#include <string>

namespace vrv { namespace crosshair {

// The game's reticles.
static const char *const kRETICLES[] = { "ir_cann", "ir_com", "ir_horn", "ir_mag", "ir_mort", "ir_rckt", "ir_shad", "sr_cann", "sr_mort", "sr_rcksp" };
static const int kRETICLE_COUNT = static_cast<int>(sizeof(kRETICLES) / sizeof(kRETICLES[0]));

// A pack: its name (the profile's and the page's), its button, the start of
// its files' names in VRV's files (none: the game's own reticles) and the
// reticles it leaves to the game, as the owner's mod did (none: it carries
// all ten).
struct Pack { const char *name, *label, *prefix, *without; };
static const Pack kPACKS[] = {
	{ "Standard", "Game's own", nullptr },
	// vacuum34's reticles 0.6 (crosshair\SOURCES.md): VACUI's reticles_0.6,
	// the reticles of the BZ1 User Interface mod.
	{ "vac34_crosshair_pack_0.6", "vac34 0.6", "vac34_xh06_" },
	// vacuum34's reticle mods of the Workshop, one by one (T-498,
	// crosshair\SOURCES.md): each sheet as the owner published it.
	{ "vac34_circle_reticles", "Circle", "vac34_xm01_" },
	{ "vac34_cross_reticles", "Cross", "vac34_xm02_" },
	{ "vac34_crosshair_dynamic_v1", "Dynamic v1", "vac34_xm03_" },
	{ "vac34_crosshair_reticles_1", "Reticles 1", "vac34_xm04_", "ir_horn" },
	{ "vac34_crosshair_reticles_2", "Reticles 2", "vac34_xm05_" },
	{ "vac34_crosshair_reticles_incross", "Incross", "vac34_xm06_" },
	{ "vac34_crosshair_reticles_incross_green", "Incross Green", "vac34_xm07_" },
	{ "vac34_crosshair_reticles_incross_greenbox", "Incross Greenbox", "vac34_xm08_" },
	{ "vac34_crosshair_reticles_outcross", "Outcross", "vac34_xm09_" },
	{ "vac34_crosshair_reticles_plane", "Plane", "vac34_xm10_" },
	{ "vac34_crosshair_reticles_plane_dot", "Plane Dot", "vac34_xm11_" },
	{ "vac34_crosshair_reticles_rotated", "Rotated", "vac34_xm12_" },
	{ "vac34_crosshair_reticles_rotated_dot", "Rotated Dot", "vac34_xm13_" },
	{ "vac34_crosshair_reticles_static_small", "Static Small", "vac34_xm14_" },
	{ "vac34_crosshair_reticles_static_tiny", "Static Tiny", "vac34_xm15_" },
	{ "vac34_crosshair_static", "Static", "vac34_xm16_" },
	{ "vac34_crosshair_t_style_reticles", "T-Style", "vac34_xm17_" },
	{ "vac34_crosshair_t_style_reticles_small", "T-Style Small", "vac34_xm18_" },
	{ "vac34_dot_reticles", "Dot", "vac34_xm19_" },
	{ "vac34_dot_reticles_big", "Dot Big", "vac34_xm20_" },
	{ "vac34_dot_reticles_tiny", "Dot Tiny", "vac34_xm21_" },
	{ "vac34_target_reticles", "Target Reticles", "vac34_xm22_" },
	{ "vac34_target_reticles_dot", "Target Dot", "vac34_xm23_" },
	{ "vac34_no_reticles", "No reticles", "vac34_xm24_" },
};
static const int kPACK_COUNT = static_cast<int>(sizeof(kPACKS) / sizeof(kPACKS[0]));
static inline int PackOf(const char *name)
{
	for(int i = 0; i < kPACK_COUNT; ++i)
		if(!strcmp(kPACKS[i].name, name)) return i;
	return -1;
}
// Whether a pack has its own copy of a reticle (the rest stay the game's).
static inline bool Carries(int pack, int reticle)
{
	const Pack &p = kPACKS[pack];
	if(!p.prefix) return false;
	if(!p.without) return true;
	const size_t length = strlen(kRETICLES[reticle]);
	for(const char *at = strstr(p.without, kRETICLES[reticle]); at; at = strstr(at + 1, kRETICLES[reticle]))
		if((at == p.without || at[-1] == ' ') && (at[length] == '\0' || at[length] == ' ')) return false;
	return true;
}
// A pack's copy of a reticle in VRV's files.
static inline std::string ItemFile(int pack, int reticle) { return std::string(kPACKS[pack].prefix) + kRETICLES[reticle] + ".dds"; }
// A pack's preview on the page: each of its sheets made small, in a row
// (tools/New-CrosshairPack.ps1).
static inline std::string PreviewFile(int pack) { return std::string(kPACKS[pack].prefix) + "preview.dds"; }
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
