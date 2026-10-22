// The target's bars along its camera view (TargetHud.h): where the view is
// for the game's own settings and the owner's, and that the bars' file covers
// its top and bottom edges exactly, segment by segment.
#include "TargetHud.h"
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

static void Bars(const vrv::hud::Rect &view, int height, const char *what)
{
	using namespace vrv::hud;
	const auto files = TargetHudFiles(view, height);
	Check(files.count(kTARGET_HUD_CFG) == 1, what);
	const std::string &cfg = files.at(kTARGET_HUD_CFG);
	int px = 0, py = 0, pw = 0, ph = 0;
	const size_t pos = cfg.find("\tPos(");
	Check(pos != std::string::npos && sscanf_s(cfg.c_str() + pos, "\tPos(%d, %d);\r\n\tSize(%d, %d);", &px, &py, &pw, &ph) == 4, "the bars' box has a place and a size");
	const auto controls = Controls(cfg);
	Check(controls.size() == 4u * kTARGET_SEGMENTS, "four rows of segments");
	for(const char *kind : { "HpBack", "Hp", "ShBack", "Sh" })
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
			Check(files.count(dds) == 1 && files.at(dds).size() == 128u + 4u * c.w * c.h, "a segment's texture is its own size");
		}
		Check(count == kTARGET_SEGMENTS && left == view.w, "a bar is as wide as the view");
		const int y = py + row;
		if(kind[0] == 'H')
			Check((view.y >= kTARGET_THICK) ? (y == view.y - kTARGET_THICK) : (y == view.y), "the hull's bar lies on the view's top edge");
		else
			Check((view.y + view.h + kTARGET_THICK <= height) ? (y == view.y + view.h) : (y + kTARGET_THICK == view.y + view.h), "the shield's bar lies on the view's bottom edge");
	}
	Check(px == view.x && pw == view.w, "the box spans the view");
}

int main(void)
{
	using namespace vrv::hud;
	// The game's own settings (GamePrefs.ini) at 1920 x 1080: the owner's sketch.
	const Rect stock = TargetViewRect(DefaultTargetView(), 1920, 1080);
	Check(stock.x == 1430 && stock.y == 60 && stock.w == 480 && stock.h == 270, "the game's own view at 1920 x 1080");
	Bars(stock, 1080, "the game's own view has bars");
	// The owner's window (1914 x 1055 client).
	const Rect window = TargetViewRect(DefaultTargetView(), 1914, 1055);
	Check(window.x == 1426 && window.y == 60 && window.w == 479 && window.h == 264, "the view follows the window's size");
	Bars(window, 1055, "a window's view has bars");
	// An addon's settings (the owner's VACUI: x from the left edge).
	const TargetView vacui = { 0.208f, 0.22f, 0.0f, 1428.0f, 0.0f, 60.0f };
	const Rect addon = TargetViewRect(vacui, 1920, 1080);
	Check(addon.x == 1428 && addon.w == 399 && addon.h == 238, "an addon's own settings");
	Bars(addon, 1080, "an addon's view has bars");
	// A view at the top and bottom edges: the bars go inside it.
	const TargetView edge = { 0.5f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f };
	const Rect full = TargetViewRect(edge, 1280, 720);
	Check(full.y == 0 && full.h == 720, "a view as tall as the window");
	Bars(full, 720, "the bars of a view without room stay inside it");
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
