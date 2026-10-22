// The target's bars along its camera view (TargetHud.h): where the view is
// for the game's own settings and the owner's, and that the bars' file covers
// its top and bottom edges exactly, segment by segment, in HUD units.
#include "TargetHud.h"
#include "RuntimeData.h"
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>

static int checks = 0;
static void Check(bool ok, const char *text) { ++checks; if(!ok) { fprintf(stderr, "FAIL: %s\n", text); exit(1); } }

struct Control { std::string name; int x, y, w, h; std::string image; };
static std::vector<Control> Controls(const std::string &cfg)
{
	std::vector<Control> out;
	for(size_t at = cfg.find("\tCreateControl(\""); at != std::string::npos; at = cfg.find("\tCreateControl(\"", at + 1))
	{
		Control c;
		char name[64] = "", image[96] = "";
		if(sscanf_s(cfg.c_str() + at, "\tCreateControl(\"%63[^\"]\", \"STATIC\") { ColorGroup(\"WHITE\"); Pos(%d, %d); Size(%d, %d); Image(\"%95[^\"]\"",
			name, (unsigned)sizeof(name), &c.x, &c.y, &c.w, &c.h, image, (unsigned)sizeof(image)) == 6)
		{
			c.name = name;
			c.image = image;
			out.push_back(c);
		}
	}
	return out;
}

// View and Height in HUD units of Scale pixels.
static void Bars(const vrv::hud::Rect &view, int height, float scale, const char *what)
{
	using namespace vrv::hud;
	const auto files = TargetHudFiles(view, height, scale);
	Check(files.count(kTARGET_HUD_CFG) == 1, what);
	// Every file is a name a runtime session takes (RuntimeSession.h OutputName:
	// a name it refuses takes the whole projection down, seen in play).
	for(const auto &file : files)
		Check(vrv::runtime::SafeName(file.first, ".dds") || vrv::runtime::SafeName(file.first, ".cfg"), "a runtime session takes every file's name");
	const std::string &cfg = files.at(kTARGET_HUD_CFG);
	int px = 0, py = 0, pw = 0, ph = 0;
	const size_t pos = cfg.find("\tPos(");
	Check(pos != std::string::npos && sscanf_s(cfg.c_str() + pos, "\tPos(%d, %d);\r\n\tSize(%d, %d);", &px, &py, &pw, &ph) == 4, "the bars' box has a place and a size");
	const auto controls = Controls(cfg);
	Check(controls.size() == 7u * kTARGET_SEGMENTS, "seven rows of segments");
	for(const char *kind : { "HpBack", "Hp", "Ammo", "AllyBack", "Ally", "ShBack", "Sh" })
	{
		int left = 0, count = 0, row = -1;
		for(const auto &c : controls)
		{
			if(c.name.compare(0, strlen(kind), kind) || (c.name.size() == strlen(kind)) || !isdigit((unsigned char)c.name[strlen(kind)])) continue;
			Check(atoi(c.name.c_str() + strlen(kind)) == count + 1, "segments come in order, 1 at the left");
			Check(c.x == left, "each segment starts where the one before ends");
			Check(c.h == kTARGET_THICK, "a bar is the thickness");
			Check(row < 0 || c.y == row, "a bar is one row");
			row = c.y;
			left += c.w;
			++count;
			const std::string dds = c.image.substr(0, c.image.size() - 4) + ".dds";
			const int wpx = Round((float)c.w * scale), hpx = Round((float)c.h * scale);
			Check(files.count(dds) == 1 && files.at(dds).size() == 128u + 4u * wpx * hpx, "a segment's texture is its control's size in pixels");
		}
		Check(count == kTARGET_SEGMENTS && left == view.w, "a bar is as wide as the view");
		const int y = py + row;
		const int edge = (view.y >= kTARGET_THICK) ? view.y - kTARGET_THICK : view.y;
		if(kind[0] == 'A' && kind[1] == 'l')
			Check(y == ((edge >= kTARGET_THICK) ? edge - kTARGET_THICK : edge + kTARGET_THICK), "an ally's hull is a bar above its ammo");
		else if(kind[0] != 'S')
			Check(y == edge, "a foe's hull and an ally's ammo lie on the view's top edge");
		else
			Check((view.y + view.h + kTARGET_THICK <= height) ? (y == view.y + view.h) : (y + kTARGET_THICK == view.y + view.h), "the shield's bar lies on the view's bottom edge");
	}
	Check(px == view.x && pw == view.w, "the box spans the view");
}

int main(void)
{
	using namespace vrv::hud;
	Check(UiScale(0) == 1.0f && UiScale(2) == 2.0f && UiScale(3) == 2.5f && UiScale(-1) == 2.0f && UiScale(9) == 2.0f, "the UI scale by its step");
	// The owner's launch.ini (the game read gameuiscale 0 while its HUD was at 2.0).
	const std::string launch = "[config]\r\nglobalConfigWorkshopId = 3820486276\r\nhudScale = 9.0\r\n\r\n[video]\r\nadapter = 0\r\n"
		"resolution = 1920x1080\r\nhudScale = 2.000000\r\n\r\n[mpSort]\r\nsortKey = 0\r\n";
	Check(LaunchHudScale(launch) == 2.0f, "launch.ini [video] hudScale");
	Check(LaunchHudScale("[video]\nhudScale=1.5\n") == 1.5f && LaunchHudScale("[video]\nadapter = 0\n") == 0.0f &&
		LaunchHudScale("[config]\nhudScale = 2.0\n") == 0.0f && LaunchHudScale("[video]\nhudScale = 40\n") == 0.0f, "hudScale only from [video], within reason");
	// The game's own settings (GamePrefs.ini) at 1920 x 1080: the owner's sketch.
	const Rect stock = TargetViewRect(DefaultTargetView(), 1920, 1080);
	Check(stock.x == 1430 && stock.y == 60 && stock.w == 480 && stock.h == 270, "the game's own view at 1920 x 1080");
	const Rect stockUnits = InUnits(stock, 2.0f);
	Check(stockUnits.x == 715 && stockUnits.y == 30 && stockUnits.w == 240 && stockUnits.h == 135, "the view in HUD units at the UI scale 2.0");
	Bars(stockUnits, 540, 2.0f, "the game's own view has bars");
	// The owner's window (1914 x 1055 client), seen in play at 1426 60, 479 x 264.
	const Rect window = TargetViewRect(DefaultTargetView(), 1914, 1055);
	Check(window.x == 1426 && window.y == 60 && window.w == 479 && window.h == 264, "the view follows the window's size");
	const Rect windowUnits = InUnits(window, 2.0f);
	Check(windowUnits.x == 713 && windowUnits.x + windowUnits.w == 953 && windowUnits.y == 30 && windowUnits.y + windowUnits.h == 162, "its edges within a unit");
	Bars(windowUnits, Round(1055.0f / 2.0f), 2.0f, "a window's view has bars");
	// An addon's settings (the owner's VACUI: x from the left edge), other scales.
	const TargetView vacui = { 0.208f, 0.22f, 0.0f, 1428.0f, 0.0f, 60.0f };
	const Rect addon = TargetViewRect(vacui, 1920, 1080);
	Check(addon.x == 1428 && addon.w == 399 && addon.h == 238, "an addon's own settings");
	for(float scale : { 1.0f, 1.5f, 2.5f })
		Bars(InUnits(addon, scale), Round(1080.0f / scale), scale, "an addon's view has bars at any UI scale");
	// A view at the top and bottom edges: the bars go inside it.
	const TargetView edge = { 0.5f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f };
	const Rect full = TargetViewRect(edge, 1280, 720);
	Check(full.y == 0 && full.h == 720, "a view as tall as the window");
	Bars(InUnits(full, 2.0f), 360, 2.0f, "the bars of a view without room stay inside it");
	// Out of the window: kept inside it.
	const TargetView off = { 0.25f, 0.25f, 1.0f, 50.0f, 1.0f, 0.0f };
	const Rect clamped = TargetViewRect(off, 1920, 1080);
	Check(clamped.x + clamped.w == 1920 && clamped.y + clamped.h == 1080, "a view past the window's edge is kept inside it");
	// The texture is the uncompressed DDS the HUD's other segments are.
	const std::string dds = SolidDds(3, 2, 230, 40, 40, 235);
	Check(dds.size() == 128 + 24 && !dds.compare(0, 4, "DDS ") && (unsigned char)dds[128] == 40 && (unsigned char)dds[130] == 230 && (unsigned char)dds[131] == 235,
		"a texture is BGRA after the header");
	printf("PASS: %d target HUD checks\n", checks);
	return 0;
}
