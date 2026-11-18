// The HUD the mission DLL makes for the HUD scale the game started with, at
// every scale of the Options (1.0 to 5.0 in steps of 0.5): the target's bars
// along its camera view (TargetHud.h) meet the view's edges to the pixel,
// segment by segment, and the jet's and shield's bands along the gauge
// (GaugeHud.h) lie where the gauge is at that scale. Every control is drawn
// as the game draws it (its place in units times the scale) and its texture
// read back pixel by pixel.
#include "GaugeHud.h"
#include "RuntimeData.h"
#include <cctype>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <vector>

static int checks = 0;
static void Check(bool ok, const char *text) { ++checks; if(!ok) { fprintf(stderr, "FAIL: %s\n", text); exit(1); } }

static const float kSCALES[9] = { 1.0f, 1.5f, 2.0f, 2.5f, 3.0f, 3.5f, 4.0f, 4.5f, 5.0f };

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
// The box every control is placed in: Pos and Size of the outer control.
static vrv::hud::Rect Box(const std::string &cfg)
{
	vrv::hud::Rect box = { 0, 0, 0, 0 };
	const size_t pos = cfg.find("\tPos(");
	Check(pos != std::string::npos && sscanf_s(cfg.c_str() + pos, "\tPos(%d, %d);\r\n\tSize(%d, %d);", &box.x, &box.y, &box.w, &box.h) == 4, "a HUD's box has a place and a size");
	return box;
}
// A texture's pixels (B, G, R, A), checked to be the size its control is drawn.
static const unsigned char *Pixels(const std::map<std::string, std::string> &files, const Control &c, float scale)
{
	const std::string dds = c.image.substr(0, c.image.size() - 4) + ".dds";
	Check(files.count(dds) == 1, "every control's texture is there");
	const std::string &bytes = files.at(dds);
	const int w = vrv::hud::Round((float)c.w * scale), h = vrv::hud::Round((float)c.h * scale);
	Check(bytes.size() == 128u + 4u * w * h && *(const int32_t *)(bytes.data() + 12) == h && *(const int32_t *)(bytes.data() + 16) == w,
		"a texture is its control's size in pixels");
	return (const unsigned char *)bytes.data() + 128;
}
static bool Whole(float units) { return fabs(units - floor(units + 0.5)) < 1e-4; }

// The target's bars for a view (window pixels) in a window Height px tall.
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
	const Rect box = Box(cfg);
	const auto controls = Controls(cfg);
	Check(controls.size() == 7u * kTARGET_SEGMENTS, "seven rows of segments");
	const int thick = Round((float)kTARGET_THICK * scale);
	const int edge = (view.y >= thick) ? view.y - thick : view.y;
	const int ally = (edge >= thick) ? edge - thick : edge + thick;
	const int shield = (view.y + view.h + thick <= height) ? view.y + view.h : view.y + view.h - thick;
	for(const char *kind : { "HpBack", "Hp", "Ammo", "AllyBack", "Ally", "ShBack", "Sh" })
	{
		const int row = (kind[0] == 'S') ? shield : ((kind[0] == 'A') && (kind[1] == 'l')) ? ally : edge;
		int count = 0, alpha = -1;
		for(const auto &c : controls)
		{
			if(c.name.compare(0, strlen(kind), kind) || (c.name.size() == strlen(kind)) || !isdigit((unsigned char)c.name[strlen(kind)])) continue;
			Check(atoi(c.name.c_str() + strlen(kind)) == count + 1, "segments come in order, 1 at the left");
			const int i = count++;
			// Where the game draws it: whole pixels at every scale of the Options.
			const float x = (float)(box.x + c.x) * scale, y = (float)(box.y + c.y) * scale;
			Check(Whole(x) && Whole(y) && Whole((float)c.w * scale) && Whole((float)c.h * scale), "a control lies on whole pixels");
			const unsigned char *pixels = Pixels(files, c, scale);
			const int x0 = Round(x), y0 = Round(y), w = Round((float)c.w * scale), h = Round((float)c.h * scale);
			// Its colour exactly on its segment's pixels, nothing around them.
			const int from = view.x + i * view.w / kTARGET_SEGMENTS, to = view.x + (i + 1) * view.w / kTARGET_SEGMENTS;
			for(int py = 0; py < h; ++py)
				for(int px = 0; px < w; ++px)
				{
					const int a = pixels[(py * w + px) * 4 + 3];
					const bool on = (x0 + px >= from) && (x0 + px < to) && (y0 + py >= row) && (y0 + py < row + thick);
					if(on && (alpha < 0)) alpha = a;
					if(on ? (a == 0 || a != alpha) : (a != 0)) { fprintf(stderr, "%s%d at %.1f: pixel %d %d\n", kind, i + 1, scale, x0 + px, y0 + py); Check(false, "a segment is its pixels, to the pixel"); }
				}
		}
		Check(count == kTARGET_SEGMENTS, "a bar has its segments");
	}
	// The bars meet the view: on its top edge, under its bottom edge.
	Check(view.y < thick || edge + thick == view.y, "a foe's hull and an ally's ammo lie on the view's top edge");
	Check(edge < thick || ally + thick == edge, "an ally's hull is a bar above its ammo");
	Check((view.y + view.h + thick > height) || shield == view.y + view.h, "the shield's bar lies on the view's bottom edge");
}

// The area and the centre of an outline (units).
static void Shape(const std::vector<vrv::hud::Point> &outline, double &area, double &cx, double &cy)
{
	area = cx = cy = 0.0;
	for(size_t i = 0, j = outline.size() - 1; i < outline.size(); j = i++)
	{
		const double cross = outline[j].x * outline[i].y - outline[i].x * outline[j].y;
		area += cross;
		cx += (outline[j].x + outline[i].x) * cross;
		cy += (outline[j].y + outline[i].y) * cross;
	}
	area *= 0.5;
	cx /= 6.0 * area;
	cy /= 6.0 * area;
	area = fabs(area);
}

// The jet's and shield's bands at Scale.
static void Bands(float scale)
{
	using namespace vrv::hud;
	const auto files = GaugeHudFiles(scale);
	for(const auto &file : files)
		Check(vrv::runtime::SafeName(file.first, ".dds") || vrv::runtime::SafeName(file.first, ".cfg"), "a runtime session takes every band file's name");
	struct Band { const char *cfg; const double *edge; double from; bool down; };
	for(const Band &band : { Band{ kJET_HUD_CFG, kAMMO_EDGE, 0.0, false }, Band{ kSHIELD_HUD_CFG, kHULL_EDGE, 90.0, true } })
	{
		Check(files.count(band.cfg) == 1, "both bands have their file");
		const std::string &cfg = files.at(band.cfg);
		const Rect box = Box(cfg);
		Check(box.x == 0 && box.y == 0 && box.w == kGAUGE_BOX_W && box.h == kGAUGE_BOX_H && cfg.find("Geom(\"RIGHT\", \"BOTTOM\")") != std::string::npos,
			"a band's box is the gauge's, at the bottom right");
		Check(band.down || (cfg.find("CreateControl(\"Wait\"") != std::string::npos && cfg.find("CreateControl(\"Ready\"") != std::string::npos),
			"the jet's band says how long the jet waits");
		const auto controls = Controls(cfg);
		Check(controls.size() == 3u * kGAUGE_SEGMENTS, "three layers of ten segments");
		for(int k = 0; k < kGAUGE_SEGMENTS; ++k)
		{
			const int n = band.down ? kGAUGE_SEGMENTS - k : k + 1;
			const double a0 = band.from + kGAUGE_SPLITS[k] + kGAUGE_GAP, a1 = band.from + kGAUGE_SPLITS[k + 1] - kGAUGE_GAP;
			const auto outline = GaugeSegment(a0, a1, band.edge);
			double area, cx, cy;
			Shape(outline, area, cx, cy);
			const unsigned char *layers[3] = {};
			Control seg = {};
			for(int l = 0; l < 3; ++l)
			{
				char name[16];
				snprintf(name, sizeof(name), "%s%d", (l == 0) ? "Back" : (l == 1) ? "Dim" : "Seg", n);
				const Control *found = NULL;
				for(const auto &c : controls) if(c.name == name) found = &c;
				Check(found != NULL, "every segment has its back, dim and lit layer");
				// Even units of the box, which lies on whole pixels itself (260
				// and 120 units from the window's corner): whole pixels.
				Check(!(found->x % 2) && !(found->y % 2) && !(found->w % 2) && !(found->h % 2) && found->x >= 0 && found->y >= 0 &&
					found->x + found->w <= kGAUGE_BOX_W && found->y + found->h <= kGAUGE_BOX_H, "a segment lies on even units inside the box");
				Check(Whole((float)found->w * scale) && Whole((float)found->h * scale), "a segment is whole pixels");
				Check(l == 0 || (found->x == seg.x && found->y == seg.y && found->w == seg.w && found->h == seg.h), "a segment's layers lie on each other");
				seg = *found;
				layers[l] = Pixels(files, *found, scale);
			}
			const int w = Round((float)seg.w * scale), h = Round((float)seg.h * scale);
			// The segment's share of every pixel (sixteenths: the back's alpha is
			// 150 times it) adds up to its area, around its centre.
			double sum = 0.0, sx = 0.0, sy = 0.0;
			for(int py = 0; py < h; ++py)
				for(int px = 0; px < w; ++px)
				{
					const int back = layers[0][(py * w + px) * 4 + 3];
					const float share = (float)Round((float)back * 16.0f / 150.0f) / 16.0f;
					Check(back == Round(150.0f * share) && layers[1][(py * w + px) * 4 + 3] == Round(110.0f * share) &&
						layers[2][(py * w + px) * 4 + 3] == Round((band.down ? 230.0f : 235.0f) * share), "the dim and lit layers cover what the back covers");
					sum += share;
					sx += share * (px + 0.5);
					sy += share * (py + 0.5);
				}
			const double pxArea = area * scale * scale;
			Check(fabs(sum - pxArea) < 0.01 * pxArea + 2.0, "a segment's pixels add up to its area");
			const double ex = (cx - seg.x) * scale, ey = (cy - seg.y) * scale;
			if(fabs(sx / sum - ex) > 0.15 || fabs(sy / sum - ey) > 0.15) { fprintf(stderr, "segment %d at %.1f: centre %.2f %.2f, outline's %.2f %.2f\n", n, scale, sx / sum, sy / sum, ex, ey); Check(false, "a segment's pixels lie where its outline is"); }
			// Across the band at its middle: nothing a unit inside the gauge's edge
			// or a unit beyond the band, the band's middle covered.
			const double mid = (a0 + a1) / 2.0;
			const struct { double d, share; } across[3] = { { -1.0, 0.0 }, { (kBAND_FROM + kBAND_TO) / 2.0, 1.0 }, { kBAND_TO + 1.0, 0.0 } };
			for(const auto &at : across)
			{
				const Point p = GaugeOffset(mid, at.d, band.edge);
				const int px = (int)floor((p.x - seg.x) * scale), py = (int)floor((p.y - seg.y) * scale);
				const double share = ((px >= 0) && (px < w) && (py >= 0) && (py < h)) ? layers[0][(py * w + px) * 4 + 3] / 150.0 : 0.0;
				if(fabs(share - at.share) > 0.01) { fprintf(stderr, "segment %d at %.1f, %.2f units out: share %.2f\n", n, scale, at.d, share); Check(false, "a band lies 0.75 to 3.75 units out from the gauge's edge"); }
			}
		}
	}
}

// The bands by a HUD's own bars (BZ1 User Interface, T-496) at Scale.
static const char *const kBARS_PANEL = "CreateControl(\"StatusPanel\", \"STATIC\")\n{\n    Style(\"TRANSPARENT\", \"INERT\");\n    Geom(\"RIGHT\", \"BOTTOM\");\n"
	"    Pos(-64, -12);\n    Size(116, 110);\n    CreateControl(\"StatusBG\", \"STATIC\") { Pos(0, 24); Size(116, 84); }\n"
	"    CreateControl(\"HullGauge\", \"GAUGE\")\n    {\n        Pos(6, 44);\n        Size(30, 57);\n        Orientation(\"VERTICAL\");\n    }\n"
	"    CreateControl(\"AmmoGauge\", \"GAUGE\")\n    {\n        Style(\"TRANSPARENT\");\n        Pos(43, 44);\n        Size(13, 57);\n    }\n}\n"
	"CreateControl(\"WeaponPanel\", \"STATIC\") { Geom(\"RIGHT\", \"BOTTOM\"); Pos(-14, -12); Size(102, 110); }\n";
static void BarBands(float scale)
{
	using namespace vrv::hud;
	GaugeBars bars = {};
	Check(StatusBars(kBARS_PANEL, bars), "a status panel with its own bars");
	// The panel's left at 260 - 64 - 116 = 80 units of the box, its top at
	// 120 - 12 - 110 = -2 (measured in play: the hull bar at 1566 899 px).
	Check(bars.hull.x == 86 && bars.hull.y == 42 && bars.hull.w == 30 && bars.hull.h == 57 && bars.ammo.x == 123 && bars.ammo.y == 42 &&
		bars.ammo.w == 13 && bars.ammo.h == 57 && bars.bottom == 108, "the bars in units of the box");
	const auto files = GaugeHudFiles(scale, &bars);
	struct Band { const char *cfg; const Rect *bar; bool down; };
	for(const Band &band : { Band{ kJET_HUD_CFG, &bars.ammo, false }, Band{ kSHIELD_HUD_CFG, &bars.hull, true } })
	{
		const std::string &cfg = files.at(band.cfg);
		const auto controls = Controls(cfg);
		Check(controls.size() == 3u * kGAUGE_SEGMENTS && cfg.find("by the HUD's own bars") != std::string::npos, "three layers of ten segments by the bars");
		// The whole head (a cut one broke the HUD in play), the box the ring's.
		const Rect box = Box(cfg);
		Check(box.x == 0 && box.y == 0 && box.w == kGAUGE_BOX_W && box.h == kGAUGE_BOX_H && cfg.find("\tStyle(\"TRANSPARENT\");\r\n\tCreateControl(") != std::string::npos &&
			std::count(cfg.begin(), cfg.end(), '{') == std::count(cfg.begin(), cfg.end(), '}'), "a bars' band file is whole");
		Check(band.down || cfg.find("Pos(85, 108); Size(55, 12);") != std::string::npos, "the jet's text under the panel, ending at its band");
		for(int k = 0; k < kGAUGE_SEGMENTS; ++k)
		{
			const int n = band.down ? kGAUGE_SEGMENTS - k : k + 1;
			char name[16];
			snprintf(name, sizeof(name), "Back%d", n);
			const Control *seg = NULL;
			for(const auto &c : controls) if(c.name == name) seg = &c;
			Check(seg && !(seg->x % 2) && !(seg->y % 2) && !(seg->w % 2) && !(seg->h % 2) && seg->x + seg->w <= kGAUGE_BOX_W && seg->y + seg->h <= kGAUGE_BOX_H,
				"a bar's segment lies on even units inside the box");
			const unsigned char *back = Pixels(files, *seg, scale);
			const int w = Round((float)seg->w * scale), h = Round((float)seg->h * scale);
			// Its share of the pixels adds up to the segment: 3 units across, a
			// tenth of the bar less the gaps.
			double sum = 0.0;
			for(int p = 0; p < w * h; ++p) sum += back[p * 4 + 3] / 150.0;
			const double area = (kBAND_TO - kBAND_FROM) * (band.bar->h / (double)kGAUGE_SEGMENTS - 2.0 * kBAR_GAP) * scale * scale;
			Check(fabs(sum - area) < 0.02 * area + 1.0, "a bar's segment is its band's size");
			// At its middle: covered 2.25 units out from the bar, nothing a unit
			// inside the bar or a unit beyond the band. Segment 1 at the
			// bottom (the jet's) or the top (the shield's).
			const double my = band.bar->y + band.bar->h - (k + 0.5) * band.bar->h / kGAUGE_SEGMENTS;
			const struct { double d, share; } across[3] = { { -1.0, 0.0 }, { 2.25, 1.0 }, { kBAND_TO + 1.0, 0.0 } };
			for(const auto &at : across)
			{
				const int px = (int)floor((band.bar->x + band.bar->w + at.d - seg->x) * scale), py = (int)floor((my - seg->y) * scale);
				const double share = ((px >= 0) && (px < w) && (py >= 0) && (py < h)) ? back[(py * w + px) * 4 + 3] / 150.0 : 0.0;
				Check(fabs(share - at.share) < 0.01, "a bar's band lies 0.75 to 3.75 units right of it");
			}
			Check((band.down ? n == kGAUGE_SEGMENTS - k : n == k + 1), "the jet's band from the bottom, the shield's from the top");
		}
	}
}

// The bands above lying bars at the bottom's middle (Horizontal Gauge,
// Mirrored UI, T-504) at Scale: their StatusPanel as the owner made it.
static const char *const kLYING_PANEL = "CreateControl(\"StatusPanel\", \"STATIC\")\n{\n\tStyle(\"TRANSPARENT\");\n\tGeom(\"HCENTRE\", \"BOTTOM\");\n\tPos(0, 0);\n\tSize(90, 90);\n"
	"\tCreateControl(\"Hull\", \"STATIC\")\n\t{\n\t\tGeom(\"BOTTOM\");\n\t\tPos(0, -8);\n\t\tSize(45, 12);\n\t}\n"
	"\tCreateControl(\"HullGauge\", \"GAUGE\")\n{\n    ColorGroup(\"HULLGAUGE\");\n    Geom(\"BOTTOM\");\n    Pos(45, 0);\n    Size(-128, 5);\n    Orientation(\"HORIZONTAL\");\n}\n"
	"\tCreateControl(\"AmmoGauge\", \"GAUGE\")\n\t{\n\t\tGeom(\"BOTTOM\");\n\t\tPos(45, 0);\n\t\tSize(128, 5);\n\t\tOrientation(\"HORIZONTAL\");\n\t}\n}\n";
static void LyingBands(float scale)
{
	using namespace vrv::hud;
	GaugeBars bars = {};
	Check(StatusBars(kLYING_PANEL, bars) && bars.across, "a status panel with lying bars");
	// The panel's left at (260 - 90) / 2 = 85 units of the box, its bottom
	// the box's: the hull bar from 85 + 45 - 128 to the middle, the ammo bar
	// from the middle on, both 5 units high at the bottom.
	Check(bars.hull.x == 2 && bars.hull.y == 115 && bars.hull.w == 128 && bars.hull.h == 5 && bars.hullFromRight && bars.ammo.x == 130 && bars.ammo.y == 115 &&
		bars.ammo.w == 128 && bars.ammo.h == 5 && !bars.ammoFromRight && bars.bottom == 120, "the lying bars in units of the box");
	const auto files = GaugeHudFiles(scale, &bars);
	struct Band { const char *cfg; const Rect *bar; bool down, fromRight; };
	for(const Band &band : { Band{ kJET_HUD_CFG, &bars.ammo, false, false }, Band{ kSHIELD_HUD_CFG, &bars.hull, true, true } })
	{
		const std::string &cfg = files.at(band.cfg);
		const auto controls = Controls(cfg);
		Check(controls.size() == 3u * kGAUGE_SEGMENTS && cfg.find("by the HUD's own lying bars") != std::string::npos && cfg.find("\tGeom(\"HCENTRE\", \"BOTTOM\");\r\n") != std::string::npos,
			"three layers of ten segments by the lying bars, the box at the bottom's middle");
		Check(std::count(cfg.begin(), cfg.end(), '{') == std::count(cfg.begin(), cfg.end(), '}'), "a lying bars' band file is whole");
		Check(band.down || cfg.find("Pos(203, 99); Size(55, 12);") != std::string::npos, "the jet's text above its band's far end");
		for(int k = 0; k < kGAUGE_SEGMENTS; ++k)
		{
			const int n = band.down ? kGAUGE_SEGMENTS - k : k + 1;
			char name[16];
			snprintf(name, sizeof(name), "Back%d", n);
			const Control *seg = NULL;
			for(const auto &c : controls) if(c.name == name) seg = &c;
			Check(seg && !(seg->x % 2) && !(seg->y % 2) && !(seg->w % 2) && !(seg->h % 2) && seg->x >= 0 && seg->x + seg->w <= kGAUGE_BOX_W && seg->y + seg->h <= kGAUGE_BOX_H,
				"a lying bar's segment lies on even units inside the box");
			const unsigned char *back = Pixels(files, *seg, scale);
			const int w = Round((float)seg->w * scale), h = Round((float)seg->h * scale);
			double sum = 0.0;
			for(int p = 0; p < w * h; ++p) sum += back[p * 4 + 3] / 150.0;
			const double area = (kBAND_TO - kBAND_FROM) * (band.bar->w / (double)kGAUGE_SEGMENTS - 2.0 * kBAR_GAP) * scale * scale;
			Check(fabs(sum - area) < 0.02 * area + 1.0, "a lying bar's segment is its band's size");
			// At its middle: covered 2.25 units above the bar, nothing a unit
			// inside the bar or a unit beyond the band. Segment K from the
			// bar's empty end: the middle of the screen.
			const double mx = band.fromRight ? band.bar->x + band.bar->w - (k + 0.5) * band.bar->w / kGAUGE_SEGMENTS : band.bar->x + (k + 0.5) * band.bar->w / kGAUGE_SEGMENTS;
			Check(fabs(mx - 130.0) < 13.0 * (k + 1), "segment K counts from the middle");
			const struct { double d, share; } across[3] = { { -1.0, 0.0 }, { 2.25, 1.0 }, { kBAND_TO + 1.0, 0.0 } };
			for(const auto &at : across)
			{
				const int px = (int)floor((mx - seg->x) * scale), py = (int)floor((band.bar->y - at.d - seg->y) * scale);
				const double share = ((px >= 0) && (px < w) && (py >= 0) && (py < h)) ? back[(py * w + px) * 4 + 3] / 150.0 : 0.0;
				Check(fabs(share - at.share) < 0.01, "a lying bar's band lies 0.75 to 3.75 units above it");
			}
		}
	}
	// The weapon panels VRV carries: Horizontal Gauge's and Mirrored UI's.
	GaugeBars none = {};
	Check(!StatusBars(std::regex_replace(std::string(kLYING_PANEL), std::regex("\"HORIZONTAL\""), "\"VERTICAL\""), none) &&
		!StatusBars(std::regex_replace(std::string(kLYING_PANEL), std::regex("Size\\(90, 90\\)"), "Size(91, 90)"), none), "lying bars placed another way: the ring");
}

// The pocket service charges (GaugeHud.h, UnitOrders::PocketHud) at Scale:
// two discs by the hull bar, a dark ring and a grey and a lit face each, and
// the use cooldown's arcs outside them, one twelfth of the circle each,
// standing in order and clear of the bar (T-914, SRC-796). The ground scrap
// bonus shares the right disc: its green shard inside it and its own twelve
// arcs around it, no third circle, the word SCRAP centred under the two discs
// (T-925, SRC-806; below the discs since T-922, where it stays off the main
// gauge).
static void PocketDiscs(float scale)
{
	using namespace vrv::hud;
	GaugeBars bars = {};
	Check(StatusBars(kBARS_PANEL, bars), "a status panel with its own bars");
	const auto files = GaugeHudFiles(scale, &bars);
	Check(files.count(kPOCKET_HUD_CFG) == 1, "the pocket charges' file");
	const std::string &cfg = files.at(kPOCKET_HUD_CFG);
	const Rect box = Box(cfg);
	Check(box.x == 0 && box.y == 0 && box.w == kGAUGE_BOX_W && box.h == kGAUGE_BOX_H, "the pocket charges' box is the gauge's");
	const auto controls = Controls(cfg);
	Check(controls.size() == 2u * (3u + kPOCKET_RING_SEGMENTS) + (1u + kPOCKET_RING_SEGMENTS),
		"two charges, a dark ring, a grey and a lit face and the cooldown arcs each, and the scrap shard with its arcs");
	const Control *back[2] = { NULL, NULL }, *full[2] = { NULL, NULL }, *dim[2] = { NULL, NULL };
	std::vector<const Control *> ring[2];
	for(const auto &c : controls)
	{
		if(c.name == "Back1") back[0] = &c; else if(c.name == "Back2") back[1] = &c;
		else if(c.name == "Full1") full[0] = &c; else if(c.name == "Full2") full[1] = &c;
		else if(c.name == "Dim1") dim[0] = &c; else if(c.name == "Dim2") dim[1] = &c;
		else if(c.name.size() > 6 && c.name.compare(0, 4, "Ring") == 0)
		{
			const int charge = c.name[4] - '1', segment = atoi(c.name.c_str() + 6) - 1;
			Check(charge >= 0 && charge < 2 && segment >= 0 && segment < kPOCKET_RING_SEGMENTS, "a cooldown arc's name");
			if(charge >= 0 && charge < 2)
				ring[charge].push_back(&c);
		}
	}
	for(int i = 0; i < 2; ++i)
	{
		Check(back[i] && full[i] && dim[i] && ring[i].size() == (size_t)kPOCKET_RING_SEGMENTS, "a charge's layers are all there");
		Check(back[i]->x == full[i]->x && back[i]->y == full[i]->y && back[i]->x == dim[i]->x && back[i]->y == dim[i]->y &&
			back[i]->w == full[i]->w && back[i]->h == full[i]->h && back[i]->w == dim[i]->w,
			"a charge's ring, grey face and lit face share one place");
		Check(2 * back[i]->x + back[i]->w == 2 * ring[i][0]->x + ring[i][0]->w &&
			2 * back[i]->y + back[i]->h == 2 * ring[i][0]->y + ring[i][0]->h,
			"a charge's disc and its cooldown ring share one centre");
		Check(back[i]->x > 0 && back[i]->y > 0 && back[i]->x + back[i]->w <= kGAUGE_BOX_W && back[i]->y + back[i]->h <= kGAUGE_BOX_H,
			"a charge's disc lies inside the gauge's box");
		Check(back[i]->x + back[i]->w <= bars.hull.x, "a charge's disc stays clear of the hull bar");
		Check(back[i]->image == "vrv_pocket_back.tga" && full[i]->image == "vrv_pocket_full.tga" && dim[i]->image == "vrv_pocket_dim.tga",
			"a charge's own textures");
		const unsigned char *raised = Pixels(files, *back[i], scale), *lit = Pixels(files, *full[i], scale), *grey = Pixels(files, *dim[i], scale);
		const int w = Round((float)back[i]->w * scale), h = Round((float)back[i]->h * scale);
		const int cx = w / 2, cy = h / 2;
		Check(raised[(cy * w + cx) * 4 + 3] == 0, "a spent charge is hollow at its middle");
		Check(raised[(cy * w + cx - Round(6.0f * scale)) * 4 + 3] > 0, "a spent charge shows its rim");
		Check(lit[(cy * w + cx) * 4 + 3] > 0, "a carried charge is a full disc");
		Check(grey[(cy * w + cx) * 4 + 3] > 0 && grey[(cy * w + cx) * 4 + 2] < 200 &&
			grey[(cy * w + cx) * 4 + 2] == grey[(cy * w + cx) * 4 + 1] && grey[(cy * w + cx) * 4 + 1] == grey[(cy * w + cx) * 4],
			"an unavailable charge is grey");
		const double pi = 3.14159265358979323846, radius = 8.1 * scale;
		for(int k = 0; k < kPOCKET_RING_SEGMENTS; ++k)
		{
			const Control *seg = ring[i][(size_t)k];
			char wanted[48];
			snprintf(wanted, sizeof(wanted), "vrv_pocket_ring%d.tga", k + 1);
			Check(seg->image == wanted, "a cooldown arc's own texture");
			Check(seg->x == ring[i][0]->x && seg->y == ring[i][0]->y && seg->w == ring[i][0]->w && seg->h == ring[i][0]->h,
				"a charge's cooldown arcs share one place");
			Check(seg->x + seg->w <= kGAUGE_BOX_W && seg->y > 0 && seg->y + seg->h <= kGAUGE_BOX_H, "a cooldown arc lies inside the gauge's box");
			Check(seg->x + seg->w <= bars.hull.x, "a cooldown arc stays clear of the hull bar");
			const unsigned char *arc = Pixels(files, *seg, scale);
			const int aw = Round((float)seg->w * scale), ah = Round((float)seg->h * scale);
			const double angle = (180.0 + 360.0 * k / kPOCKET_RING_SEGMENTS + 180.0 / kPOCKET_RING_SEGMENTS) * pi / 180.0;
			const int px = aw / 2 + (int)floor(radius * cos(angle)), py = ah / 2 + (int)floor(radius * sin(angle));
			Check(arc[(py * aw + px) * 4 + 3] > 0, "a cooldown arc lights its own part of the ring");
			const int qx = aw / 2 + (int)floor(radius * cos(angle + pi)), qy = ah / 2 + (int)floor(radius * sin(angle + pi));
			Check(arc[(qy * aw + qx) * 4 + 3] == 0, "a cooldown arc leaves the rest of the ring dark");
		}
	}
	Check(back[0]->x + back[0]->w <= back[1]->x && back[1]->x + back[1]->w <= bars.hull.x, "the two charges stand in order by the hull bar");
	// The scrap bonus's own indicator, sharing the file: its twelve arcs wrap
	// the right-hand disc, the green shard stands inside that disc, and the
	// word SCRAP is centred under the two discs, so no third circle is drawn
	// (T-925, SRC-806). The word is a text control (no Image), so its place
	// is read on its own.
	const Control *scrapShard = NULL, *scrapBack = NULL;
	std::vector<const Control *> scrapRing;
	for(const auto &c : controls)
	{
		if(c.name == "ScrapBack") scrapBack = &c;
		else if(c.name == "ScrapShard") scrapShard = &c;
		else if(c.name.size() > 9 && c.name.compare(0, 9, "ScrapRing") == 0)
		{
			const int segment = atoi(c.name.c_str() + 9) - 1;
			Check(segment >= 0 && segment < kPOCKET_RING_SEGMENTS, "a scrap cooldown arc's name");
			scrapRing.push_back(&c);
		}
	}
	Check(!scrapBack, "the scrap bonus draws no third disc (T-925)");
	Check(scrapShard && scrapRing.size() == (size_t)kPOCKET_RING_SEGMENTS, "the scrap bonus's arcs and shard are all there");
	Check(scrapShard->image == "vrv_scrap_ready.tga", "the scrap indicator's texture");
	for(int k = 0; k < kPOCKET_RING_SEGMENTS; ++k)
	{
		const Control *seg = scrapRing[(size_t)k];
		char wanted[48];
		snprintf(wanted, sizeof(wanted), "vrv_scrap_ring%d.tga", k + 1);
		Check(seg->image == wanted, "a scrap cooldown arc's own texture");
		Check(seg->x == ring[1][(size_t)0]->x && seg->y == ring[1][(size_t)0]->y &&
			seg->w == ring[1][(size_t)0]->w && seg->h == ring[1][(size_t)0]->h,
			"the scrap cooldown arcs wrap the right-hand disc");
	}
	Check(abs((2 * scrapShard->x + scrapShard->w) - (2 * back[1]->x + back[1]->w)) <= 1 &&
		abs((2 * scrapShard->y + scrapShard->h) - (2 * back[1]->y + back[1]->h)) <= 1,
		"the shard sits in the right-hand disc");
	{
		int labelX = 0, labelY = 0, labelW = 0, labelH = 0;
		const size_t at = cfg.find("\tCreateControl(\"ScrapLabel\"");
		Check(at != std::string::npos && sscanf_s(cfg.c_str() + at,
			"\tCreateControl(\"ScrapLabel\", \"STATIC\") { ColorGroup(\"%*[^\"]\"); Pos(%d, %d); Size(%d, %d);",
			&labelX, &labelY, &labelW, &labelH) == 4, "the word SCRAP has a place");
		Check(abs(2 * labelX + labelW - (back[0]->x + back[1]->x + back[1]->w)) <= 2,
			"the word SCRAP is centred under the two discs (T-925)");
		Check(labelY >= back[0]->y + back[0]->h, "the word SCRAP stands below the discs");
		Check(labelX >= 0 && labelX + labelW <= bars.hull.x && labelY + labelH <= kGAUGE_BOX_H,
			"the word SCRAP stays clear of the hull bar and inside the box");
	}
	{
		const unsigned char *shard = Pixels(files, *scrapShard, scale);
		const int w = Round((float)scrapShard->w * scale), h = Round((float)scrapShard->h * scale);
		const unsigned char *middle = shard + ((h / 2) * w + w / 2) * 4;
		Check(middle[3] > 0 && middle[1] > middle[0] && middle[1] > middle[2], "the available shard is green");
	}
	const double pi = 3.14159265358979323846, radius = 8.1 * scale;
	for(int k = 0; k < kPOCKET_RING_SEGMENTS; ++k)
	{
		const Control *seg = scrapRing[(size_t)k];
		const unsigned char *arc = Pixels(files, *seg, scale);
		const int aw = Round((float)seg->w * scale), ah = Round((float)seg->h * scale);
		const double angle = (180.0 + 360.0 * k / kPOCKET_RING_SEGMENTS + 180.0 / kPOCKET_RING_SEGMENTS) * pi / 180.0;
		const int px = aw / 2 + (int)floor(radius * cos(angle)), py = ah / 2 + (int)floor(radius * sin(angle));
		Check(arc[(py * aw + px) * 4 + 3] > 0, "a scrap arc lights its own part of the ring");
		const int qx = aw / 2 + (int)floor(radius * cos(angle + pi)), qy = ah / 2 + (int)floor(radius * sin(angle + pi));
		Check(arc[(qy * aw + qx) * 4 + 3] == 0, "a scrap arc leaves the rest of the ring dark");
	}
	Check(cfg.find("CreateControl(\"ScrapLabel\"") != std::string::npos && cfg.find("Text(\"SCRAP\")") != std::string::npos &&
		cfg.find("ColorGroup(\"HULLGAUGE\")") != std::string::npos, "the word SCRAP sits under the discs");
	Check(cfg.find("UseVar(") == std::string::npos, "no part of the pocket HUD follows a variable (T-931: no digits)");
	// By the game's own ring gauge the same file is made without the panel's
	// bars: the shard still sits in the right disc, its arcs wrap that disc
	// and the word stands below the discs inside the box (T-925).
	{
		const auto ringFiles = GaugeHudFiles(scale);
		const std::string &ringCfg = ringFiles.at(kPOCKET_HUD_CFG);
		const auto ringControls = Controls(ringCfg);
		const Control *rBack[2] = { NULL, NULL }, *rShard = NULL, *rArc = NULL, *rRing2 = NULL;
		for(const auto &c : ringControls)
		{
			if(c.name == "Back1") rBack[0] = &c;
			else if(c.name == "Back2") rBack[1] = &c;
			else if(c.name == "ScrapShard") rShard = &c;
			else if(c.name == "ScrapRing1") rArc = &c;
			else if(c.name == "Ring2_1") rRing2 = &c;
		}
		Check(rBack[0] && rBack[1] && rShard && rArc && rRing2, "the ring HUD's discs, scrap shard and arcs are all there");
		Check(rArc->x == rRing2->x && rArc->y == rRing2->y && rArc->w == rRing2->w && rArc->h == rRing2->h,
			"by the game's ring the scrap arcs wrap the right disc");
		Check(abs((2 * rShard->x + rShard->w) - (2 * rBack[1]->x + rBack[1]->w)) <= 1 &&
			abs((2 * rShard->y + rShard->h) - (2 * rBack[1]->y + rBack[1]->h)) <= 1,
			"by the game's ring the shard sits in the right disc");
		int rLabelX = 0, rLabelY = 0, rLabelW = 0, rLabelH = 0;
		const size_t rAt = ringCfg.find("\tCreateControl(\"ScrapLabel\"");
		Check(rAt != std::string::npos && sscanf_s(ringCfg.c_str() + rAt,
			"\tCreateControl(\"ScrapLabel\", \"STATIC\") { ColorGroup(\"%*[^\"]\"); Pos(%d, %d); Size(%d, %d);",
			&rLabelX, &rLabelY, &rLabelW, &rLabelH) == 4, "the ring HUD's word SCRAP has a place");
		Check(abs(2 * rLabelX + rLabelW - (rBack[0]->x + rBack[1]->x + rBack[1]->w)) <= 2,
			"by the game's ring the word SCRAP is centred under the two discs (T-925)");
		Check(rLabelX >= 0 && rLabelX + rLabelW <= kGAUGE_BOX_W && rLabelY >= rBack[0]->y + rBack[0]->h &&
			rLabelY + rLabelH <= kGAUGE_BOX_H, "by the game's ring the word SCRAP stands below the discs inside the box");
	}
}

int main(void)
{
	using namespace vrv::hud;
	GaugeBars none = {};
	Check(!StatusBars("", none) && !StatusBars("CreateControl(\"StatusPanel\", \"STATIC\")\n{\n\tGeom(\"RIGHT\", \"BOTTOM\");\n\tPos(-138, 0);\n\tSize(90, 90);\n"
		"\tCreateControl(\"Hull\", \"STATIC\") { Pos(0, -8); }\n}\n", none), "the game's panel has no bars: the ring");
	Check(!StatusBars(std::regex_replace(std::string(kBARS_PANEL), std::regex("Orientation"), "Geom(\"RIGHT\", \"TOP\"); Orientation"), none) &&
		!StatusBars(std::regex_replace(std::string(kBARS_PANEL), std::regex("\"AmmoGauge\""), "\"AmmoBar\""), none), "bars placed another way: the ring");
	Check(UiScale(0) == 1.0f && UiScale(2) == 2.0f && UiScale(3) == 2.5f && UiScale(8) == 5.0f && UiScale(-1) == 2.0f && UiScale(9) == 2.0f, "the UI scale by its step");
	// The owner's launch.ini (the game read gameuiscale 0 while its HUD was at 2.0).
	const std::string launch = "[config]\r\nglobalConfigWorkshopId = 3820486276\r\nhudScale = 9.0\r\n\r\n[video]\r\nadapter = 0\r\n"
		"resolution = 1920x1080\r\nhudScale = 2.000000\r\n\r\n[mpSort]\r\nsortKey = 0\r\n";
	Check(LaunchHudScale(launch) == 2.0f, "launch.ini [video] hudScale");
	Check(LaunchHudScale("[video]\nhudScale=1.5\n") == 1.5f && LaunchHudScale("[video]\nadapter = 0\n") == 0.0f &&
		LaunchHudScale("[config]\nhudScale = 2.0\n") == 0.0f && LaunchHudScale("[video]\nhudScale = 40\n") == 0.0f, "hudScale only from [video], within reason");
	Check(EvenUnit(1430, 2.0f, false) == 714 && EvenUnit(1430, 2.0f, true) == 716 && EvenUnit(1428, 2.0f, true) == 714 &&
		EvenUnit(1431, 1.5f, false) == 954 && EvenUnit(1431, 1.5f, true) == 954 && EvenUnit(1432, 1.5f, true) == 956, "even units around a pixel");
	// The game's own settings (GamePrefs.ini) at 1920 x 1080: the owner's sketch.
	const Rect stock = TargetViewRect(DefaultTargetView(), 1920, 1080);
	Check(stock.x == 1430 && stock.y == 60 && stock.w == 480 && stock.h == 270, "the game's own view at 1920 x 1080");
	// The owner's window (1914 x 1055 client), seen in play at 1426 60, 479 x 264.
	const Rect window = TargetViewRect(DefaultTargetView(), 1914, 1055);
	Check(window.x == 1426 && window.y == 60 && window.w == 479 && window.h == 264, "the view follows the window's size");
	// An addon's settings (the owner's VACUI: x from the left edge).
	const TargetView vacui = { 0.208f, 0.22f, 0.0f, 1428.0f, 0.0f, 60.0f };
	const Rect addon = TargetViewRect(vacui, 1920, 1080);
	Check(addon.x == 1428 && addon.w == 399 && addon.h == 238, "an addon's own settings");
	// Views at the window's top and bottom edges: the bars go inside them.
	const Rect full = TargetViewRect({ 0.5f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f }, 1280, 720);
	Check(full.y == 0 && full.h == 720, "a view as tall as the window");
	const Rect low = TargetViewRect({ 0.3f, 0.3f, 0.1f, 7.0f, 0.7f, 3.0f }, 2560, 1440);
	// Out of the window: kept inside it.
	const Rect clamped = TargetViewRect({ 0.25f, 0.25f, 1.0f, 50.0f, 1.0f, 0.0f }, 1920, 1080);
	Check(clamped.x + clamped.w == 1920 && clamped.y + clamped.h == 1080, "a view past the window's edge is kept inside it");
	for(float scale : kSCALES)
	{
		Bars(stock, 1080, scale, "the game's own view has bars");
		Bars(window, 1055, scale, "a window's view has bars");
		Bars(addon, 1080, scale, "an addon's view has bars");
		Bars(full, 720, scale, "the bars of a view without room stay inside it");
		Bars(low, 1440, scale, "a view low in a large window has bars");
		Bars(clamped, 1080, scale, "a view at the window's corner has bars");
		Bands(scale);
		BarBands(scale);
		LyingBands(scale);
		PocketDiscs(scale);
	}
	// A scale off the Options' steps (launch.ini edited by hand) still makes them.
	Check(TargetHudFiles(stock, 1080, 1.3f).count(kTARGET_HUD_CFG) == 1 && GaugeHudFiles(1.3f).count(kJET_HUD_CFG) == 1, "any scale makes the files");
	// The texture is the uncompressed DDS the HUD's other segments are.
	const std::string dds = SolidDds(3, 2, 230, 40, 40, 235);
	Check(dds.size() == 128 + 24 && !dds.compare(0, 4, "DDS ") && (unsigned char)dds[128] == 40 && (unsigned char)dds[130] == 230 && (unsigned char)dds[131] == 235,
		"a texture is BGRA after the header");
	printf("PASS: %d HUD checks at the scales 1.0 to 5.0\n", checks);
	return 0;
}
