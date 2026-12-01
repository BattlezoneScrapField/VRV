// The HUD the mission DLL makes for the HUD scale the game started with, at
// every scale of the Options (1.0 to 5.0 in steps of 0.5): the target's bars
// along its camera view (TargetHud.h) meet the view's edges to the pixel,
// segment by segment, and the jet's and shield's bands along the gauge
// (GaugeHud.h) lie where the gauge is at that scale. Every control is drawn
// as the game draws it (its place in units times the scale) and its texture
// read back pixel by pixel.
#include "GaugeHud.h"
#include "RuntimeData.h"
#include "WireIcon.h"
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
		Check(cfg.find("CreateControl(\"Wait\"") == std::string::npos && cfg.find("CreateControl(\"Ready\"") == std::string::npos &&
			cfg.find("JET") == std::string::npos, "T-1013: the jet's band carries no JET word and no counter");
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
		Check(cfg.find("Size(55, 12)") == std::string::npos, "T-1013: no jet text by the bars either");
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
		Check(cfg.find("Size(55, 12)") == std::string::npos, "T-1013: no jet text above the lying band");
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

// The Portable Service Pod row (GaugeHud.h, UnitOrders::PocketHud, T-1013):
// the weapon panel one row taller (its children stay, the free strip is at
// its bottom), the craft wireframe above it lifted with the panel, and the
// row's own file laid on that strip: the icon and the two charge cells, the
// fill segments for the block, the "use scrap" word. The cells' textures are
// read back pixel by pixel: light blue and grey.
static const char kWEAPON_PANEL[] =
	"CreateControl(\"WeaponPanel\", \"STATIC\")\n{\n\tGeom(\"RIGHT\", \"BOTTOM\");\n\tPos(-5, -5);\n\tSize(128, 70);\n\tStyle(\"TRANSPARENT\");\n"
	"\tCreateControl(\"Slot1\", \"STATIC\") { Pos(0, 0); Size(128, 16); }\n}\n"
	"CreateControl(\"StatusIcon\", \"STATIC\")\n{\n\tGeom(\"RIGHT\", \"BOTTOM\");\n\tPos(-5, -80);\n\tSize(128, 128);\n}\n";
static const char kMIRROR_PANEL[] =
	"CreateControl(\"WeaponPanel\", \"STATIC\")\n{\n\tGeom(\"LEFT\", \"BOTTOM\");\n\tPos(5, 0);\n\tSize(128, 70);\n\tStyle(\"TRANSPARENT\");\n"
	"\tCreateControl(\"Slot1\", \"STATIC\") { Pos(0, 0); Size(128, 16); }\n}\n"
	"CreateControl(\"StatusIcon\", \"STATIC\")\n{\n\tGeom(\"BOTTOM\");\n\tPos(72, 16);\n\tSize(128, 128);\n}\n";
static void PocketRow(float scale)
{
	using namespace vrv::hud;
	const std::string grown = GrowWeaponPanel(kWEAPON_PANEL);
	WeaponPanelRow row = {};
	Check(grown.find("Size(128, 88)") != std::string::npos, "the weapon panel is one row taller");
	Check(grown.find("Pos(-5, -98)") != std::string::npos, "the craft wireframe above the panel rises with it");
	Check(grown.find("Size(128, 128)") != std::string::npos, "the craft wireframe keeps stock 128x128 so ISDF/Scion stay full size");
	Check(GrowWeaponPanel(grown) == grown, "a panel already grown is left as it is");
	{
		// Oversized full-bleed 128x128 wire DDS (Hadean/Cerberi layout) is normalized
		// to stock ISDF/Scion bottom-right bounds (x 124..252, y 148..216 on 256x256).
		std::vector<unsigned char> fullBleed(128 * 128 * 4, 0);
		for(int y = 8; y < 120; ++y) for(int x = 12; x < 116; ++x) {
			auto *p = fullBleed.data() + (static_cast<size_t>(y) * 128 + x) * 4;
			p[0] = 200; p[1] = 160; p[2] = 60; p[3] = 255;
		}
		const std::string fullDds = vrv::hitmarker::Dds(128, 128, fullBleed);
		const std::string packed = vrv::wireicon::NormalizeDds(fullDds);
		Check(!packed.empty(), "full-bleed wireframe DDS is normalized");
		vrv::wireicon::Image out;
		Check(vrv::wireicon::DecodeDds(packed, out) && out.width == 256 && out.height == 256,
			"normalized wireframe DDS decodes as 256x256");
		int minX = 256, minY = 256, maxX = -1, maxY = -1;
		for(int y = 0; y < 256; ++y) for(int x = 0; x < 256; ++x) {
			const auto *p = out.rgba.data() + (static_cast<size_t>(y) * 256 + x) * 4;
			if(p[3] > 16) { minX = (std::min)(minX, x); minY = (std::min)(minY, y); maxX = (std::max)(maxX, x); maxY = (std::max)(maxY, y); }
		}
		Check(minX >= 124 && maxX <= 252 && minY >= 148 && maxY <= 216,
			"normalized wireframe sits inside stock bottom-right HUD bounds");
		// Stock-sized 256x256 bottom-right icon is left untouched.
		Check(vrv::wireicon::NormalizeDds(packed).empty(),
			"stock-sized wireframe DDS is not shrunk again");
		// DX10 BC3_UNORM_SRGB (DXGI_FORMAT=78, 128x128 full-bleed as shipped by Hadean/Cerberi).
		std::string bc3(148 + (32 * 32 * 16), '\0');
		memcpy(&bc3[0], "DDS ", 4);
		const unsigned hdrSize = 124, dim = 128, pfSize = 32, pfFourCC = 4, dxgiBc3 = 78;
		memcpy(&bc3[4], &hdrSize, 4); memcpy(&bc3[12], &dim, 4); memcpy(&bc3[16], &dim, 4);
		memcpy(&bc3[76], &pfSize, 4); memcpy(&bc3[80], &pfFourCC, 4); memcpy(&bc3[84], "DX10", 4);
		memcpy(&bc3[128], &dxgiBc3, 4);
		for(int by = 2; by < 30; ++by) for(int bx = 2; bx < 30; ++bx) {
			unsigned char *blk = reinterpret_cast<unsigned char *>(&bc3[148 + (by * 32 + bx) * 16]);
			blk[0] = 255; blk[1] = 255;
			blk[8] = 0xff; blk[9] = 0xff; blk[10] = 0xff; blk[11] = 0xff;
		}
		Check(!vrv::wireicon::NormalizeDds(bc3).empty(),
			"DX10 BC3_UNORM_SRGB full-bleed wireframe DDS is normalized");
	}
	Check(WeaponPanelRect(grown, row) && row.right && row.x == -5 && row.y == -5 && row.w == 128 && row.h == 70 + kPSP_PANEL_GROW,
		"the row reads the panel's corner, place and grown size");
	const std::string mirror = GrowWeaponPanel(kMIRROR_PANEL);
	WeaponPanelRow left = {};
	Check(WeaponPanelRect(mirror, left) && !left.right && left.x == 5 && left.y == 0 && left.h == 70 + kPSP_PANEL_GROW,
		"a panel at the left grows the same way");
	Check(mirror.find("Pos(72, 16)") != std::string::npos, "an icon elsewhere on the screen is not moved");
	const auto files = PspHudFiles(scale, row);
	Check(files.count(kPOCKET_HUD_CFG) == 1, "the Portable Service Pod row's file");
	const std::string &cfg = files.at(kPOCKET_HUD_CFG);
	const Rect box = Box(cfg);
	Check(box.x == -5 && box.y == -5 && box.w == 128 && box.h == kPSP_ROW_H, "the row stands on the panel's bottom 16 units");
	Check(cfg.find("\"Bg\"") != std::string::npos && cfg.find("\"BgDim\"") != std::string::npos, "the weapon rows' band and a grey one");
	Check(cfg.find("\"IconPod\"") != std::string::npos && cfg.find("Image(\"vrv_psp_pod.tga\")") != std::string::npos &&
		cfg.find("\"IconScrap\"") != std::string::npos && cfg.find("Image(\"vrv_psp_scrap.tga\")") != std::string::npos,
		"the owner's two icons");
	Check(cfg.find("Text(\"use scrap\")") != std::string::npos, "the empty pocket reads use scrap");
	const auto controls = Controls(cfg);
	std::vector<const Control *> full, wait, dim, cyan, orange, white;
	for(const auto &c : controls)
	{
		if(c.name == "Full1" || c.name == "Full2") full.push_back(&c);
		else if(c.name == "Wait1" || c.name == "Wait2") wait.push_back(&c);
		else if(c.name == "Dim1" || c.name == "Dim2") dim.push_back(&c);
		else if(c.name.size() > 8 && c.name.compare(0, 8, "FillCyan") == 0) cyan.push_back(&c);
		else if(c.name.size() > 10 && c.name.compare(0, 10, "FillOrange") == 0) orange.push_back(&c);
		else if(c.name.size() > 9 && c.name.compare(0, 9, "FillWhite") == 0) white.push_back(&c);
	}
	Check(full.size() == 2 && wait.size() == 2 && dim.size() == 2 && cyan.size() == (size_t)kPSP_FILL_SEGMENTS &&
		orange.size() == (size_t)kPSP_FILL_SEGMENTS && white.size() == (size_t)kPSP_FILL_SEGMENTS,
		"two charges (ready, cooldown-grey, spent) and one fill segment per step in each blocking colour");
	Check(full[0]->x == kPSP_BAR_X && full[0]->y == kPSP_BAR_Y && full[0]->h == kPSP_BAR_H &&
		wait[0]->x == full[0]->x && wait[1]->x == full[1]->x && dim[0]->x == full[0]->x && dim[1]->x == full[1]->x,
		"the cooldown-grey and spent cells overlay each charge's place");
	Check(full[0]->x + full[0]->w <= full[1]->x && full[1]->x + full[1]->w <= 128 - kPSP_BAR_RIGHT,
		"the two cells stand in order inside the panel's width");
	Check(cyan[0]->x + cyan[0]->w == 128 - kPSP_BAR_RIGHT && cyan[0]->w >= 1 && cyan[kPSP_FILL_SEGMENTS - 1]->x == kPSP_BAR_X,
		"the fill runs across the cells from right to left");
	for(int k = 1; k < kPSP_FILL_SEGMENTS; ++k)
		Check(cyan[(size_t)k]->x + cyan[(size_t)k]->w == cyan[(size_t)k - 1]->x, "the right-to-left fill's segments touch, no gap");
	const unsigned char *lit = Pixels(files, *full[0], scale), *waitPx = Pixels(files, *wait[0], scale), *grey = Pixels(files, *dim[0], scale);
	const int w = Round((float)full[0]->w * scale), h = Round((float)full[0]->h * scale);
	const int cx = w / 2, cy = h / 2;
	const unsigned char *a = lit + (cy * w + cx) * 4, *b = waitPx + (cy * w + cx) * 4, *g = grey + (cy * w + cx) * 4;
	Check(a[3] > 0 && a[0] > a[2] && a[1] > a[2], "a carried ready charge is light blue");
	Check(b[3] > 0 && b[0] == b[1] && b[1] == b[2] && b[2] > g[2], "a carried charge on cooldown is unavailable grey, lighter than spent");
	Check(g[3] > 0 && g[0] == g[1] && g[1] == g[2] && g[2] < 200, "a spent charge is darker grey");
	Check(cfg.find("Size(" + std::to_string(128 - kPSP_BAR_X - kPSP_BAR_RIGHT - 4) + ", " + std::to_string(kPSP_ROW_H) + "); Style(\"TRANSPARENT\"); JustifyText(\"LEFT\"); Font(\"SMALL\"); Text(\"use scrap\")") != std::string::npos,
		"UseScrap uses the full weapon row height so custom fonts do not clip");
	const std::string bz1Grown = GrowWeaponPanel(kBARS_PANEL);
	Check(bz1Grown.find("Size(102, 128)") != std::string::npos && GrowWeaponPanel(bz1Grown) == bz1Grown,
		"BZ1 UI weapon panel grows by one row idempotently");
	Check(PspFill(-1.0) == 0 && PspFill(0.0) == 0 && PspFill(0.5) == kPSP_FILL_SEGMENTS / 2 &&
		PspFill(1.0) == kPSP_FILL_SEGMENTS && PspFill(2.0) == kPSP_FILL_SEGMENTS, "the fill's steps");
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
		PocketRow(scale);
		// T-1016: Untouchable inner ammo band (#3932FF) on ring, bars, and lying bars.
		{
			const auto files = GaugeHudFiles(scale);
			Check(files.count(kUNTOUCHABLE_HUD_CFG) == 1, "T-1016: Untouchable HUD config emitted");
			const std::string &cfg = files.at(kUNTOUCHABLE_HUD_CFG);
			const auto controls = Controls(cfg);
			Check(controls.size() == 3u * kGAUGE_SEGMENTS && cfg.find("VrvUntouchableHud") != std::string::npos,
				"T-1016: Untouchable band has 3 layers x 10 segments");
			const Control *seg1 = NULL, *dim1 = NULL, *seg10 = NULL;
			for(const auto &c : controls)
			{
				if(c.name == "Seg1") seg1 = &c;
				else if(c.name == "Dim1") dim1 = &c;
				else if(c.name == "Seg10") seg10 = &c;
			}
			Check(seg1 && dim1 && seg10, "T-1016: Seg1, Dim1, and Seg10 exist");
			if(seg1 && dim1 && seg10)
			{
				Check(seg1->x >= 0 && seg1->y >= 0 && seg1->x + seg1->w <= kGAUGE_BOX_W && seg1->y + seg1->h <= kGAUGE_BOX_H,
					"T-1016: Untouchable segment fits in gauge box");
				const unsigned char *px = Pixels(files, *seg1, scale);
				const unsigned char *dpx = Pixels(files, *dim1, scale);
				const int w = Round((float)seg1->w * scale), h = Round((float)seg1->h * scale);
				bool sawColor = false, sawDim = false;
				for(int i = 0; i < w * h; ++i)
				{
					if(px[i * 4 + 3] >= 200)
					{
						Check(px[i * 4 + 0] == 255 && px[i * 4 + 1] == 50 && px[i * 4 + 2] == 57,
							"T-1016: Untouchable Seg pixel color is exact #3932FF (BGRA 255,50,57)");
						sawColor = true;
					}
					if(dpx[i * 4 + 3] >= 90 && dpx[i * 4 + 3] <= 120)
						sawDim = true;
				}
				Check(sawColor && sawDim, "T-1016: Untouchable Seg and Dim textures have expected alpha and #3932FF color");
				// Inner arc lies strictly inside the outer ammo edge (closer to ring center than Jet).
				const Point outerMid = GaugeEdge(45.0, kAMMO_EDGE), innerMid = InnerAmmoOffset(45.0, (kBAND_FROM + kBAND_TO) / 2.0);
				const double outerDist = hypot(outerMid.x - kRING_X, outerMid.y - kRING_Y);
				const double innerDist = hypot(innerMid.x - kRING_X, innerMid.y - kRING_Y);
				Check(innerDist < outerDist * 0.60 && innerDist > outerDist * 0.45,
					"T-1016: Untouchable band sits cleanly along the inner edge of the ammo arc");
			}
			GaugeBars bars = {};
			Check(StatusBars(kBARS_PANEL, bars), "T-1016: StatusBars parses BZ1 UI");
			const auto barFiles = GaugeHudFiles(scale, &bars);
			Check(barFiles.count(kUNTOUCHABLE_HUD_CFG) == 1 && Controls(barFiles.at(kUNTOUCHABLE_HUD_CFG)).size() == 3u * kGAUGE_SEGMENTS,
				"T-1016: Untouchable band generated for BZ1 UI bars");
		}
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
