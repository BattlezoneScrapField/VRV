#ifndef VRV_TARGET_HUD_H
#define VRV_TARGET_HUD_H
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <map>
#include <string>

// The target's hull and shield as bars along the game's own target camera
// view (the owner's sketch, 2026-10-22: the hull red along the view's top
// edge, the shield purple along its bottom edge, each as wide as the view;
// a bar under the reticle distracted). The game places that view by its
// gameprefs (GamePrefs.ini, LocalPrefs.ini or an addon's bzgame_init.cfg):
// x = XMult * width + XDiff, y = YMult * height + YDiff, WidthMult * width
// by HeightMult * height, in the window's pixels. The mission DLL reads them
// as the mission starts and writes the bars' interface file and textures
// (plain colour, each segment's own size) into the runtime projection
// (WorkshopBootstrap), loaded at HUD scale as the jet's band is (unscaled,
// nothing showed in play): units of Scale pixels, the game's UI scale
// (launch.ini hudScale, else options.graphics.gameuiscale: 1.0 and 0.5
// more a step).
// UnitOrders::ShieldHud lights them.
namespace vrv { namespace hud {
struct TargetView { float widthMult, heightMult, xMult, xDiff, yMult, yDiff; };
inline TargetView DefaultTargetView() { return { 0.25f, 0.25f, 0.75f, -10.0f, 0.0f, 60.0f }; }
struct Rect { int x, y, w, h; };
static const int kTARGET_SEGMENTS = 40; // a bar's segments, 2.5 % each
static const int kTARGET_THICK = 3;     // HUD units (6 px at the UI scale 2.0)
static const char *const kTARGET_HUD_CFG = "vrv_target_hud.cfg";

inline int Round(float value) { return (int)((value < 0.0f) ? value - 0.5f : value + 0.5f); }

// The view in the window's pixels, inside the window.
inline Rect TargetViewRect(const TargetView &View, int Width, int Height)
{
	Rect r = { Round(View.xMult * (float)Width + View.xDiff), Round(View.yMult * (float)Height + View.yDiff),
		Round(View.widthMult * (float)Width), Round(View.heightMult * (float)Height) };
	if(r.w < 8) r.w = 8;
	if(r.h < 8) r.h = 8;
	if(r.w > Width) r.w = Width;
	if(r.h > Height) r.h = Height;
	if(r.x < 0) r.x = 0;
	if(r.y < 0) r.y = 0;
	if(r.x + r.w > Width) r.x = Width - r.w;
	if(r.y + r.h > Height) r.y = Height - r.h;
	return r;
}

// The game's UI scale (pixels a HUD unit) from options.graphics.gameuiscale.
inline float UiScale(int Step) { return ((Step >= 0) && (Step <= 8)) ? 1.0f + 0.5f * (float)Step : 2.0f; }

// The UI scale the game started with: launch.ini [video] hudScale (in play
// options.graphics.gameuiscale read 0 while the owner's HUD was at 2.0, and
// the bars landed twice as far, off the screen). 0 when it has none.
inline float LaunchHudScale(const std::string &Ini)
{
	bool video = false;
	size_t at = 0;
	while(at < Ini.size())
	{
		size_t end = Ini.find('\n', at);
		if(end == std::string::npos) end = Ini.size();
		std::string line = Ini.substr(at, end - at);
		at = end + 1;
		while(!line.empty() && ((line.back() == '\r') || (line.back() == ' ') || (line.back() == '\t'))) line.pop_back();
		size_t first = line.find_first_not_of(" \t");
		if(first == std::string::npos) continue;
		line = line.substr(first);
		if(line[0] == '[') { video = (line == "[video]"); continue; }
		const size_t equals = line.find('=');
		if(!video || (equals == std::string::npos)) continue;
		std::string key = line.substr(0, equals);
		while(!key.empty() && ((key.back() == ' ') || (key.back() == '\t'))) key.pop_back();
		if(key != "hudScale") continue;
		const float value = (float)atof(line.c_str() + equals + 1);
		return ((value >= 0.5f) && (value <= 8.0f)) ? value : 0.0f;
	}
	return 0.0f;
}

// A rectangle in pixels as HUD units of Scale pixels.
inline Rect InUnits(const Rect &Px, float Scale)
{
	const int x = Round((float)Px.x / Scale), y = Round((float)Px.y / Scale);
	return { x, y, Round((float)(Px.x + Px.w) / Scale) - x, Round((float)(Px.y + Px.h) / Scale) - y };
}

// An uncompressed 32-bit DDS of one colour (B, G, R, A bytes), as
// tools/New-JetHud.py writes the HUD's segments.
inline std::string SolidDds(int W, int H, uint8_t R, uint8_t G, uint8_t B, uint8_t A)
{
	const int32_t header[31] = { 124, 0x100F, H, W, W * 4, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
		32, 0x41, 0, 32, 0x00FF0000, 0x0000FF00, 0x000000FF, (int32_t)0xFF000000, 0x1000, 0, 0, 0, 0 };
	std::string bytes("DDS ");
	bytes.append((const char *)header, sizeof(header));
	for(int i = 0; i < W * H; ++i)
	{
		const char pixel[4] = { (char)B, (char)G, (char)R, (char)A };
		bytes.append(pixel, 4);
	}
	return bytes;
}

// The bars' interface file and textures for a view (in HUD units) in a
// window Height units tall: VrvTargetHud with Hp1..N (a foe's hull) or
// Ammo1..N (an ally's ammo) on the view's top edge, Ally1..N (an ally's
// hull) a bar higher (the owner's sketch: green over blue), and Sh1..N
// under its bottom edge (inside the view where the window has no room),
// with HpBack/AllyBack/ShBack behind them, segment 1 at the left; each
// texture as many pixels as its control at Scale.
inline std::map<std::string, std::string> TargetHudFiles(const Rect &View, int Height, float Scale, int Thick = kTARGET_THICK, int Segments = kTARGET_SEGMENTS)
{
	std::map<std::string, std::string> files;
	const int hpY = (View.y >= Thick) ? View.y - Thick : View.y;
	const int allyY = (hpY >= Thick) ? hpY - Thick : hpY + Thick;
	const int top = (allyY < hpY) ? allyY : hpY;
	const int shY = (View.y + View.h + Thick <= Height) ? View.y + View.h : View.y + View.h - Thick;
	const int thickPx = (Round((float)Thick * Scale) > 0) ? Round((float)Thick * Scale) : 1;
	// The hull red for a foe, green for an ally (the owner: bright, not dim).
	// The game lifts these textures' colours as a 2.2 gamma (50 255 70 showed
	// as 122 255 143, pale): channels near 0 keep them pure on the screen
	// (6 shows as about 46, 4 as 38). Ammo is the game's own ammo blue.
	struct Kind { const char *name, *texture; uint8_t r, g, b, a; int y; };
	const Kind kinds[7] = {
		{ "HpBack", "vrv_target_back", 0, 0, 0, 150, hpY }, { "Hp", "vrv_target_hp", 255, 6, 3, 255, hpY },
		{ "Ammo", "vrv_target_ammo", 3, 50, 255, 255, hpY },
		{ "AllyBack", "vrv_target_back", 0, 0, 0, 150, allyY }, { "Ally", "vrv_target_ally", 4, 255, 8, 255, allyY },
		{ "ShBack", "vrv_target_back", 0, 0, 0, 150, shY }, { "Sh", "vrv_target_shield", 175, 70, 255, 230, shY } };
	char line[256];
	std::string cfg = "// VRV: the target's hull and shield along its camera view (TargetHud.h,\r\n"
		"// UnitOrders::ShieldHud), written by the mission DLL for this window.\r\n";
	snprintf(line, sizeof(line), "// View %d %d %d x %d units.\r\nCreateControl(\"VrvTargetHud\", \"STATIC\")\r\n{\r\n"
		"\tGeom(\"LEFT\", \"TOP\");\r\n\tPos(%d, %d);\r\n\tSize(%d, %d);\r\n\tStyle(\"TRANSPARENT\");\r\n",
		View.x, View.y, View.w, View.h, View.x, top, View.w, shY + Thick - top);
	cfg += line;
	for(const Kind &k : kinds)
		for(int i = 0; i < Segments; ++i)
		{
			const int from = i * View.w / Segments, to = (i + 1) * View.w / Segments;
			const int widthPx = (Round((float)(to - from) * Scale) > 0) ? Round((float)(to - from) * Scale) : 1;
			char texture[64];
			snprintf(texture, sizeof(texture), "%s_%dx%d", k.texture, widthPx, thickPx);
			const std::string dds = std::string(texture) + ".dds";
			if(!files.count(dds))
				files.emplace(dds, SolidDds(widthPx, thickPx, k.r, k.g, k.b, k.a));
			snprintf(line, sizeof(line), "\tCreateControl(\"%s%d\", \"STATIC\") { ColorGroup(\"WHITE\"); Pos(%d, %d); Size(%d, %d); Image(\"%s.tga\"); }\r\n",
				k.name, i + 1, from, k.y - top, to - from, Thick, texture);
			cfg += line;
		}
	cfg += "}\r\n";
	files.emplace(kTARGET_HUD_CFG, cfg);
	return files;
}
} }
#endif
