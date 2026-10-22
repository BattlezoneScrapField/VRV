#ifndef VRV_TARGET_HUD_H
#define VRV_TARGET_HUD_H
#include <cstdint>
#include <cstdio>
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
// (WorkshopBootstrap), loaded unscaled, so in pixels; UnitOrders::ShieldHud
// lights them.
namespace vrv { namespace hud {
struct TargetView { float widthMult, heightMult, xMult, xDiff, yMult, yDiff; };
inline TargetView DefaultTargetView() { return { 0.25f, 0.25f, 0.75f, -10.0f, 0.0f, 60.0f }; }
struct Rect { int x, y, w, h; };
static const int kTARGET_SEGMENTS = 40; // a bar's segments, 2.5 % each
static const int kTARGET_THICK = 6;     // px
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

// The bars' interface file and textures for a view in a Width x Height
// window: VrvTargetHud with Hp1..N over the view's top edge and Sh1..N under
// its bottom edge (inside the view where the window has no room), each with
// its HpBack/ShBack, segment 1 at the left.
inline std::map<std::string, std::string> TargetHudFiles(const Rect &View, int Height, int Thick = kTARGET_THICK, int Segments = kTARGET_SEGMENTS)
{
	std::map<std::string, std::string> files;
	const int hpY = (View.y >= Thick) ? View.y - Thick : View.y;
	const int shY = (View.y + View.h + Thick <= Height) ? View.y + View.h : View.y + View.h - Thick;
	struct Kind { const char *name, *texture; uint8_t r, g, b, a; int y; };
	const Kind kinds[4] = {
		{ "HpBack", "vrv_target_back", 0, 0, 0, 150, hpY }, { "Hp", "vrv_target_hp", 230, 40, 40, 235, hpY },
		{ "ShBack", "vrv_target_back", 0, 0, 0, 150, shY }, { "Sh", "vrv_target_shield", 175, 70, 255, 230, shY } };
	char line[256];
	std::string cfg = "// VRV: the target's hull and shield along its camera view (TargetHud.h,\r\n"
		"// UnitOrders::ShieldHud), written by the mission DLL for this window.\r\n";
	snprintf(line, sizeof(line), "// View %d %d %d x %d.\r\nCreateControl(\"VrvTargetHud\", \"STATIC\")\r\n{\r\n"
		"\tGeom(\"LEFT\", \"TOP\");\r\n\tPos(%d, %d);\r\n\tSize(%d, %d);\r\n\tStyle(\"TRANSPARENT\");\r\n",
		View.x, View.y, View.w, View.h, View.x, hpY, View.w, shY + Thick - hpY);
	cfg += line;
	for(const Kind &k : kinds)
		for(int i = 0; i < Segments; ++i)
		{
			const int from = i * View.w / Segments, to = (i + 1) * View.w / Segments;
			char texture[64];
			snprintf(texture, sizeof(texture), "%s_%dx%d", k.texture, to - from, Thick);
			const std::string dds = std::string(texture) + ".dds";
			if(!files.count(dds))
				files.emplace(dds, SolidDds(to - from, Thick, k.r, k.g, k.b, k.a));
			snprintf(line, sizeof(line), "\tCreateControl(\"%s%d\", \"STATIC\") { ColorGroup(\"WHITE\"); Pos(%d, %d); Size(%d, %d); Image(\"%s.tga\"); }\r\n",
				k.name, i + 1, from, k.y - hpY, to - from, Thick, texture);
			cfg += line;
		}
	cfg += "}\r\n";
	files.emplace(kTARGET_HUD_CFG, cfg);
	return files;
}
} }
#endif
