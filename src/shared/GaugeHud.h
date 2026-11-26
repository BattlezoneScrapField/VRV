#ifndef VRV_GAUGE_HUD_H
#define VRV_GAUGE_HUD_H
#include "RuntimeData.h"
#include "TargetHud.h"
#include <cmath>
#include <cstdio>
#include <map>
#include <string>
#include <vector>

// The jet's and the shield's bands along the game's hull and ammo gauge
// (UnitOrders::JetHud, UnitOrders::ShieldHud): vrv_jet_hud.cfg and
// vrv_shield_hud.cfg with their textures, made by the mission DLL for the HUD
// scale the game started with and written into the runtime projection
// (WorkshopBootstrap), as the target's bars are (TargetHud.h).
//
// The game draws the gauge itself, a half ring of flat segments
// (bz2r_res HUD/gauge.dds is only a white tile), in its StatusPanel at the
// bottom right, in HUD units of Scale pixels: the gauge is one shape in HUD
// units at every scale (measured at 2.0, its outer edge within a pixel of
// that shape in the owner's shot at 1.0, 2026-10-22). In units of the 260 x
// 120 box at the bottom right it is an ellipse ring centred at 121.5, 75.25,
// the outer edge of its ammo half 68.5 x 38.625 units times a cubic of the
// ellipse's angle t (0 straight down, 90 to the left, 180 up), its hull half
// another cubic. The ammo edge was measured in two shots registered on
// earlier bands, each placed to the pixel by its HUD units: below 39 degrees
// a full-size shot (0.3.14 test build 88bfee5), above it a fourfold zoom of
// the top (10f93f2), which agree at 39 to 42 degrees; the fit is within half
// a pixel at 2.0: 1.008 at the bottom, 1.04 at 60 to 70 degrees, 1.01 at the
// top (a plain ellipse left the band's tip 3 to 4 px off the arc at the top).
// The hull edge, from two 1:1 shots of a 1914 x 1055 client, is within a
// pixel: 1.01 of the ellipse at the left, 0.82 at the top. The game splits
// both arcs at the same angles (the hull's at 90 more, the owner's shot).
//
// Each band lies 0.75 to 3.75 units out from its arc's edge along the edge's
// normal, split as the arc is, a gap of 0.6 degrees at each split. The jet's
// band runs along the ammo arc from the bottom up (segment 1 at the bottom),
// the shield's along the hull arc from the top down (1 at the top). Every
// segment's control lies on even units of the box: an even number of units is
// whole pixels at every scale the Options give (1.0 to 5.0 in steps of 0.5),
// so nothing is rounded there. Its texture is as many pixels as the control,
// each pixel's alpha the segment's share of it (4 x 4 samples).
//
// A HUD with bars of its own in place of the ring (BZ1 User Interface,
// T-496: HullGauge and AmmoGauge, upright GAUGE controls in its StatusPanel,
// bzgame_weapon.cfg) gets straight bands: the shield's right of the hull bar,
// the jet's right of the ammo bar, 0.75 to 3.75 units out as by the ring, the
// bar's height split in ten with a gap of 0.5 units at each split, the jet's
// text under the panel. Lying bars at the bottom's middle (Horizontal Gauge,
// Mirrored UI, T-504: the hull bar Size(-128, 5) left of the middle, the ammo
// bar right of it) get lying bands above them, the box at the bottom's middle:
// segment 1 of each band at the end where it stands by upright bars, the
// jet's at its bar's empty end (the middle), the shield's at the full end,
// the jet's text above its band's far end. (By the ring the bands stood on
// Mirrored UI's radar.)
namespace vrv { namespace hud {
static const int kGAUGE_BOX_W = 260, kGAUGE_BOX_H = 120;
static const double kRING_X = 121.5, kRING_Y = 75.25, kRING_RX = 68.5, kRING_RY = 38.625;
static const double kAMMO_EDGE[4] = { -3.3324901e-07, 3.33624274e-05, -0.000257886512, 1.00836606 };
static const double kHULL_EDGE[4] = { 2.39922151e-07, -8.36257366e-05, 0.00684147558, 0.905314921 };
static const double kBAND_FROM = 0.75, kBAND_TO = 3.75;
static const int kGAUGE_SEGMENTS = 10;
static const double kGAUGE_SPLITS[kGAUGE_SEGMENTS + 1] = { 0.0, 9.8, 20.1, 30.0, 39.5, 48.8, 57.8, 66.2, 74.7, 82.6, 90.0 };
static const double kGAUGE_GAP = 0.6;
static const int kGAUGE_SAMPLES = 4;
static const double kBAR_GAP = 0.5;
// The Portable Service Pod row (T-1013, owner's mock): the weapon panel's
// bottom row, 16 units like a weapon row, the icon 16 units at the left and
// the charges in a strip from x 18. The strip's fill splits into segments so
// the block reads like the building rows' fill (UnitOrders::PocketHud).
static const int kPSP_ROW_H = 16, kPSP_ICON = 16;
// The panel grows one row and the weapon rows' 2-unit gap with it, so the
// row lands on the same 18-unit grid as the weapon slots (T-1013).
static const int kPSP_PANEL_GROW = kPSP_ROW_H + 2;
static const int kPSP_BAR_X = 18, kPSP_BAR_Y = 2, kPSP_BAR_H = 12, kPSP_BAR_RIGHT = 2;
static const int kPSP_FILL_SEGMENTS = 20;
	static const char *const kJET_HUD_CFG = "vrv_jet_hud.cfg";
	static const char *const kSHIELD_HUD_CFG = "vrv_shield_hud.cfg";
	static const char *const kUNTOUCHABLE_HUD_CFG = "vrv_untouchable_hud.cfg";
	static const char *const kPOCKET_HUD_CFG = "vrv_pocket_hud.cfg";

// How many of the fill's segments a running timer has lit (T-1013):
// 0 at its start, kPSP_FILL_SEGMENTS at its end.
inline int PspFill(double Share)
{
	if(!(Share > 0.0))
		return 0;
	int lit = static_cast<int>(std::floor(Share * kPSP_FILL_SEGMENTS));
	if(lit < 0)
		lit = 0;
	if(lit > kPSP_FILL_SEGMENTS)
		lit = kPSP_FILL_SEGMENTS;
	return lit;
}

struct Point { double x, y; };

// The HUD's own hull and ammo bars in units of the box, and its status
// panel's bottom; across: lying bars, the box at the bottom's middle, each
// bar empty at its right end where its Size is negative (fromRight).
struct GaugeBars { Rect hull, ammo; int bottom; bool across, hullFromRight, ammoFromRight; };

// The status panel's own bars, from the HUD's bzgame_weapon.cfg: false for
// the game's (no bars, the ring) or a panel laid out another way.
inline bool StatusBars(const std::string &Weapon, GaugeBars &Bars)
{
	using namespace vrv::runtime;
	try
	{
		const std::string text = Join(Lines(Weapon));
		const size_t panel = OnlyBlock(text, R"vrv(CreateControl\("StatusPanel",\s*"STATIC"\)\s*\{)vrv");
		if(panel == std::string::npos) return false;
		const size_t end = ClosingBrace(text, panel);
		// A block's own lines, before its first child.
		const auto own = [&](size_t open) { const size_t child = text.find("CreateControl(", open), close = ClosingBrace(text, open); return text.substr(open, ((child < close) ? child : close) - open); };
		const std::regex corner(R"vrv(Geom(etry)?\(\s*"RIGHT",\s*"BOTTOM"\s*\))vrv"), middle(R"vrv(Geom(etry)?\(\s*"HCENTRE",\s*"BOTTOM"\s*\))vrv"),
			geom(R"vrv(Geom(etry)?\()vrv"), bottom(R"vrv(Geom(etry)?\(\s*"BOTTOM"\s*\))vrv"), lying(R"vrv(Orientation\(\s*"HORIZONTAL"\s*\))vrv");
		int px = 0, py = 0, pw = 0, ph = 0;
		if(!OwnPair(text, panel, "Pos", px, py) || !OwnPair(text, panel, "Size", pw, ph)) return false;
		Bars.across = std::regex_search(own(panel), middle);
		if(!Bars.across && !std::regex_search(own(panel), corner)) return false;
		// The panel's top left in the box: centred in it, or at its corner.
		if(Bars.across && (kGAUGE_BOX_W - pw) % 2) return false;
		const int left = Bars.across ? (kGAUGE_BOX_W - pw) / 2 + px : kGAUGE_BOX_W + px - pw, top = kGAUGE_BOX_H + py - ph;
		Rect *bars[2] = { &Bars.hull, &Bars.ammo };
		bool *fromRight[2] = { &Bars.hullFromRight, &Bars.ammoFromRight };
		const char *names[2] = { "HullGauge", "AmmoGauge" };
		for(int b = 0; b < 2; ++b)
		{
			const size_t gauge = OnlyBlock(text, std::string("CreateControl\\(\"") + names[b] + "\",\\s*\"GAUGE\"\\)\\s*\\{", panel, end);
			if(gauge == std::string::npos || !OwnPair(text, gauge, "Pos", bars[b]->x, bars[b]->y) || !OwnPair(text, gauge, "Size", bars[b]->w, bars[b]->h)) return false;
			*fromRight[b] = false;
			if(Bars.across)
			{
				// At the panel's bottom, Pos up from there; a negative width
				// reaches left of Pos.
				const std::string mine = own(gauge);
				if(!std::regex_search(mine, bottom) || !std::regex_search(mine, lying)) return false;
				if(bars[b]->w < 0) { bars[b]->x += bars[b]->w; bars[b]->w = -bars[b]->w; *fromRight[b] = true; }
				bars[b]->x += left;
				bars[b]->y += top + ph - bars[b]->h;
				if(bars[b]->x < 0 || bars[b]->w <= 0 || bars[b]->h <= 0 || bars[b]->x + bars[b]->w > kGAUGE_BOX_W ||
					bars[b]->y - kBAND_TO - 12.0 < 0.0 || bars[b]->y + bars[b]->h > kGAUGE_BOX_H) return false;
				continue;
			}
			if(std::regex_search(own(gauge), geom)) return false;
			bars[b]->x += left;
			bars[b]->y += top;
			if(bars[b]->x < 0 || bars[b]->y < 0 || bars[b]->w <= 0 || bars[b]->h <= 0 || bars[b]->x + bars[b]->w + kBAND_TO + 1.0 > kGAUGE_BOX_W ||
				bars[b]->y + bars[b]->h > kGAUGE_BOX_H) return false;
		}
		Bars.bottom = kGAUGE_BOX_H + py;
		return Bars.bottom >= 0 && Bars.bottom <= kGAUGE_BOX_H;
	}
	catch(const std::exception &) { return false; }
}

// A straight band's segment K (0 at the bottom) right of Bar: its outline.
inline std::vector<Point> BarSegment(const Rect &Bar, int K)
{
	const double x0 = Bar.x + Bar.w + kBAND_FROM, x1 = Bar.x + Bar.w + kBAND_TO, step = (double)Bar.h / kGAUGE_SEGMENTS;
	const double bottom = Bar.y + Bar.h - K * step - kBAR_GAP, top = Bar.y + Bar.h - (K + 1) * step + kBAR_GAP;
	return { { x0, top }, { x1, top }, { x1, bottom }, { x0, bottom } };
}

// A lying band's segment K (0 at the bar's empty end) above Bar: its outline.
inline std::vector<Point> AcrossSegment(const Rect &Bar, bool FromRight, int K)
{
	const double step = (double)Bar.w / kGAUGE_SEGMENTS, top = Bar.y - kBAND_TO, bottom = Bar.y - kBAND_FROM;
	const double at = FromRight ? Bar.x + Bar.w - (K + 1) * step : Bar.x + K * step, x0 = at + kBAR_GAP, x1 = at + step - kBAR_GAP;
	return { { x0, top }, { x1, top }, { x1, bottom }, { x0, bottom } };
}

// An arc's outer edge at T degrees (Edge: kAMMO_EDGE or kHULL_EDGE), in
// units of the box.
inline Point GaugeEdge(double T, const double *Edge)
{
	const double k = ((Edge[0] * T + Edge[1]) * T + Edge[2]) * T + Edge[3];
	const double a = T * 3.14159265358979323846 / 180.0;
	return { kRING_X - kRING_RX * k * sin(a), kRING_Y + kRING_RY * k * cos(a) };
}

// The point D units out from the edge at T, along the edge's normal.
inline Point GaugeOffset(double T, double D, const double *Edge)
{
	const Point before = GaugeEdge(T - 0.05, Edge), after = GaugeEdge(T + 0.05, Edge), at = GaugeEdge(T, Edge);
	const double tx = after.x - before.x, ty = after.y - before.y, n = sqrt(tx * tx + ty * ty);
	double nx = ty / n, ny = -tx / n;
	if((at.x - kRING_X) * nx + (at.y - kRING_Y) * ny < 0.0) { nx = -nx; ny = -ny; }
	return { at.x + D * nx, at.y + D * ny };
}

// A band's segment from A0 to A1 degrees: its outline, the inner side from
// A0 to A1, then the outer side back.
inline std::vector<Point> GaugeSegment(double A0, double A1, const double *Edge)
{
	const int steps = 24;
	std::vector<Point> outline;
	for(int i = 0; i <= steps; ++i) outline.push_back(GaugeOffset(A0 + (A1 - A0) * i / steps, kBAND_FROM, Edge));
	for(int i = 0; i <= steps; ++i) outline.push_back(GaugeOffset(A1 - (A1 - A0) * i / steps, kBAND_TO, Edge));
	return outline;
}

// The inner edge of the ammo arc at T degrees (0..90), measured against the
// owner's T-1016 mockup: radial ratio 0.610 at the bottom (0 deg) to 0.630 at
// the left (90 deg). Untouchable steps inward from this edge along its normal,
// using the exact same thickness and 10-segment splits as Jet and Shield.
inline Point InnerAmmoEdge(double T)
{
	const double outerK = ((kAMMO_EDGE[0] * T + kAMMO_EDGE[1]) * T + kAMMO_EDGE[2]) * T + kAMMO_EDGE[3];
	const double ratio = 0.610 + 0.020 * (T / 90.0);
	const double k = outerK * ratio;
	const double a = T * 3.14159265358979323846 / 180.0;
	return { kRING_X - kRING_RX * k * sin(a), kRING_Y + kRING_RY * k * cos(a) };
}

inline Point InnerAmmoOffset(double T, double D)
{
	const Point before = InnerAmmoEdge(T - 0.05), after = InnerAmmoEdge(T + 0.05), at = InnerAmmoEdge(T);
	const double tx = after.x - before.x, ty = after.y - before.y, n = sqrt(tx * tx + ty * ty);
	double nx = ty / n, ny = -tx / n;
	// Step INWARD toward (kRING_X, kRING_Y), opposite to the outer bands.
	if((at.x - kRING_X) * nx + (at.y - kRING_Y) * ny > 0.0) { nx = -nx; ny = -ny; }
	return { at.x + D * nx, at.y + D * ny };
}

inline std::vector<Point> InnerAmmoSegment(double A0, double A1)
{
	const int steps = 24;
	std::vector<Point> outline;
	for(int i = 0; i <= steps; ++i) outline.push_back(InnerAmmoOffset(A0 + (A1 - A0) * i / steps, kBAND_FROM));
	for(int i = 0; i <= steps; ++i) outline.push_back(InnerAmmoOffset(A1 - (A1 - A0) * i / steps, kBAND_TO));
	return outline;
}

// Straight inner band left of Bar (upright BZ1 UI bars) or stacked cleanly
// above Jet (lying Horizontal / Mirrored UI bars).
inline std::vector<Point> InnerBarSegment(const Rect &Bar, int K)
{
	const double x1 = (Bar.x - kBAND_FROM > 3.0) ? (Bar.x - kBAND_FROM) : 3.0;
	const double x0 = (Bar.x - kBAND_TO > 0.0) ? (Bar.x - kBAND_TO) : 0.0;
	const double step = (double)Bar.h / kGAUGE_SEGMENTS;
	const double bottom = Bar.y + Bar.h - K * step - kBAR_GAP, top = Bar.y + Bar.h - (K + 1) * step + kBAR_GAP;
	return { { x0, top }, { x1, top }, { x1, bottom }, { x0, bottom } };
}

inline std::vector<Point> InnerAcrossSegment(const Rect &Bar, bool FromRight, int K)
{
	const double step = (double)Bar.w / kGAUGE_SEGMENTS;
	const double bottom = Bar.y - kBAND_TO - 1.0 - kBAND_FROM, top = bottom - (kBAND_TO - kBAND_FROM);
	const double at = FromRight ? Bar.x + Bar.w - (K + 1) * step : Bar.x + K * step, x0 = at + kBAR_GAP, x1 = at + step - kBAR_GAP;
	return { { x0, top }, { x1, top }, { x1, bottom }, { x0, bottom } };
}

// A disc of Radius units at (X, Y) in the box: a 48-sided outline, a
// circle at every HUD scale the Options give.
inline std::vector<Point> Disc(double X, double Y, double Radius)
{
	std::vector<Point> outline;
	for(int i = 0; i < 48; ++i)
	{
		const double a = i * 2.0 * 3.14159265358979323846 / 48.0;
		outline.push_back({ X + Radius * cos(a), Y + Radius * sin(a) });
	}
	return outline;
}

inline bool InsideOutline(const std::vector<Point> &Outline, double X, double Y)
{
	bool inside = false;
	for(size_t i = 0, j = Outline.size() - 1; i < Outline.size(); j = i++)
		if(((Outline[i].y > Y) != (Outline[j].y > Y)) &&
			(X < (Outline[j].x - Outline[i].x) * (Y - Outline[i].y) / (Outline[j].y - Outline[i].y) + Outline[i].x))
			inside = !inside;
	return inside;
}

// A segment's control (Box, in units of the box) and its share of each of
// the texture's W x H pixels, rows from the top.
struct GaugeCover { Rect box; int w, h; std::vector<float> share; };
inline GaugeCover CoverSegment(const std::vector<Point> &Outline, float Scale)
{
	double left = Outline[0].x, right = left, top = Outline[0].y, bottom = top;
	for(const Point &p : Outline)
	{
		left = (p.x < left) ? p.x : left; right = (p.x > right) ? p.x : right;
		top = (p.y < top) ? p.y : top; bottom = (p.y > bottom) ? p.y : bottom;
	}
	GaugeCover cover;
	cover.box.x = 2 * (int)floor(left / 2.0);
	cover.box.y = 2 * (int)floor(top / 2.0);
	cover.box.w = 2 * (int)ceil(right / 2.0) - cover.box.x;
	cover.box.h = 2 * (int)ceil(bottom / 2.0) - cover.box.y;
	cover.w = (Round((float)cover.box.w * Scale) > 0) ? Round((float)cover.box.w * Scale) : 1;
	cover.h = (Round((float)cover.box.h * Scale) > 0) ? Round((float)cover.box.h * Scale) : 1;
	const double unitsX = (double)cover.box.w / cover.w, unitsY = (double)cover.box.h / cover.h;
	cover.share.resize((size_t)cover.w * cover.h);
	for(int py = 0; py < cover.h; ++py)
		for(int px = 0; px < cover.w; ++px)
		{
			int hits = 0;
			for(int sy = 0; sy < kGAUGE_SAMPLES; ++sy)
				for(int sx = 0; sx < kGAUGE_SAMPLES; ++sx)
					if(InsideOutline(Outline, cover.box.x + (px + (sx + 0.5) / kGAUGE_SAMPLES) * unitsX,
						cover.box.y + (py + (sy + 0.5) / kGAUGE_SAMPLES) * unitsY))
						++hits;
			cover.share[(size_t)py * cover.w + px] = (float)hits / (kGAUGE_SAMPLES * kGAUGE_SAMPLES);
		}
	return cover;
}

// A texture of one colour, each pixel's alpha A times its share.
inline std::string CoverDds(const GaugeCover &Cover, uint8_t R, uint8_t G, uint8_t B, uint8_t A)
{
	std::string pixels;
	pixels.reserve(Cover.share.size() * 4);
	for(float share : Cover.share)
	{
		const char pixel[4] = { (char)B, (char)G, (char)R, (char)Round((float)A * share) };
		pixels.append(pixel, 4);
	}
	return BgraDds(Cover.w, Cover.h, pixels);
}

// Both bands' interface files and textures at Scale pixels a unit: VrvJetHud
// with Back1..10, Dim1..10 and Seg1..10 (the jet's: a dark segment shows
// where it is, a faint yellow one over it fills as the cooldown runs, all
// turn full yellow once the jet is ready), its Wait and Ready texts, and
// VrvShieldHud with its own (purple, lit for what is left, dim while a
// broken one recharges). Bars: the HUD's own bars (StatusBars), or none for
// the game's ring.
inline std::map<std::string, std::string> GaugeHudFiles(float Scale, const GaugeBars *Bars = nullptr)
{
	struct Colour { uint8_t r, g, b, a; };
	struct Band { const char *cfg, *control, *texture, *about; const double *edge; double from; bool down, inner; Colour back, dim, lit; };
	const Band bands[3] = {
		{ kJET_HUD_CFG, "VrvJetHud", "vrv_jet", "the jet's HUD by the hull and ammo gauge (UnitOrders::JetHud)",
			kAMMO_EDGE, 0.0, false, false, { 0, 0, 0, 150 }, { 220, 175, 60, 110 }, { 255, 160, 40, 235 } },
		{ kSHIELD_HUD_CFG, "VrvShieldHud", "vrv_shield", "the shield's HUD (UnitOrders::ShieldHud): the player's own along the hull gauge, filling from the top down",
			kHULL_EDGE, 90.0, true, false, { 0, 0, 0, 150 }, { 140, 80, 210, 110 }, { 175, 70, 255, 230 } },
		{ kUNTOUCHABLE_HUD_CFG, "VrvUntouchableHud", "vrv_untouchable", "the Untouchable speed bonus HUD (UnitOrders::UntouchableHud): along the inner ammo arc in #3932FF",
			kAMMO_EDGE, 0.0, false, true, { 0, 0, 0, 150 }, { 57, 50, 255, 115 }, { 57, 50, 255, 235 } } };
	std::map<std::string, std::string> files;
	// Room for the longest line: the shield's head by bars is 334 bytes (a
	// cut head left the file unreadable, the HUD's other files unloaded).
	char line[512];
	for(const Band &band : bands)
	{
		snprintf(line, sizeof(line), "// VRV: %s,\r\n// written by the mission DLL for the HUD scale %.2f%s (GaugeHud.h).\r\n"
			"CreateControl(\"%s\", \"STATIC\")\r\n{\r\n\tGeom(\"%s\", \"BOTTOM\");\r\n\tPos(0, 0);\r\n\tSize(%d, %d);\r\n\tStyle(\"TRANSPARENT\");\r\n",
			band.about, Scale, Bars ? (Bars->across ? ", by the HUD's own lying bars" : ", by the HUD's own bars") : "", band.control, (Bars && Bars->across) ? "HCENTRE" : "RIGHT",
			kGAUGE_BOX_W, kGAUGE_BOX_H);
		std::string cfg = line;
		const Rect *bar = Bars ? ((band.edge == kHULL_EDGE) ? &Bars->hull : &Bars->ammo) : nullptr;
		for(int k = 0; k < kGAUGE_SEGMENTS; ++k)
		{
			const int n = band.down ? kGAUGE_SEGMENTS - k : k + 1;
			const bool fromRight = bar && ((band.edge == kHULL_EDGE) ? Bars->hullFromRight : Bars->ammoFromRight);
			const double a0 = band.from + kGAUGE_SPLITS[k] + kGAUGE_GAP;
			const double a1 = band.from + kGAUGE_SPLITS[k + 1] - kGAUGE_GAP;
			const std::vector<Point> outline = band.inner
				? (bar ? (Bars->across ? InnerAcrossSegment(*bar, fromRight, k) : InnerBarSegment(*bar, k)) : InnerAmmoSegment(a0, a1))
				: (bar ? (Bars->across ? AcrossSegment(*bar, fromRight, k) : BarSegment(*bar, k)) : GaugeSegment(a0, a1, band.edge));
			const GaugeCover cover = CoverSegment(outline, Scale);
			const struct { const char *kind, *texture; Colour colour; } layers[3] = {
				{ "Back", "back", band.back }, { "Dim", "dim", band.dim }, { "Seg", "seg", band.lit } };
			for(const auto &layer : layers)
			{
				char texture[64];
				snprintf(texture, sizeof(texture), "%s_%s%d", band.texture, layer.texture, n);
				files[std::string(texture) + ".dds"] = CoverDds(cover, layer.colour.r, layer.colour.g, layer.colour.b, layer.colour.a);
				snprintf(line, sizeof(line), "\tCreateControl(\"%s%d\", \"STATIC\") { ColorGroup(\"WHITE\"); Pos(%d, %d); Size(%d, %d); Image(\"%s.tga\"); }\r\n",
					layer.kind, n, cover.box.x, cover.box.y, cover.box.w, cover.box.h, texture);
				cfg += line;
			}
		}
		cfg += "}\r\n";
		files[band.cfg] = cfg;
	}
	return files;
}

// A rounded box texture for the Portable Service Pod row (T-1013): the
// corner radius is units x Scale, so a charge cell reads as a cell.
inline std::string PspBoxDds(int W, int H, uint8_t R, uint8_t G, uint8_t B, uint8_t A, int Radius)
{
	std::string pixels((size_t)W * H * 4, '\0');
	const int r = (Radius < 1) ? 0 : ((Radius > (H / 2)) ? (H / 2) : Radius);
	for(int y = 0; y < H; ++y)
		for(int x = 0; x < W; ++x)
		{
			const int cx = (x < r) ? (r - x) : ((x >= W - r) ? (x - (W - 1 - r)) : 0);
			const int cy = (y < r) ? (r - y) : ((y >= H - r) ? (y - (H - 1 - r)) : 0);
			if((cx > 0) && (cy > 0) && (cx * cx + cy * cy > r * r))
				continue;
			char *pixel = &pixels[((size_t)y * W + x) * 4];
			pixel[0] = (char)B; pixel[1] = (char)G; pixel[2] = (char)R; pixel[3] = (char)A;
		}
	return BgraDds(W, H, pixels);
}

// The weapon panel's rectangle, as the row overlay needs it: the corner its
// Geom names and its Pos and Size (after GrowWeaponPanel). The stock panel
// and the Gauge skin are RIGHT/BOTTOM Pos(-5,-5) Size(128,70); Mirrored UI
// puts its panel at the left; BZ1 UI's is 102 x 110 at Pos(-14,-12).
struct WeaponPanelRow { bool right = true; int x = -5, y = -5, w = 128, h = 88; };

inline bool WeaponPanelRect(const std::string &Source, WeaponPanelRow &Row)
{
	using namespace vrv::runtime;
	try
	{
		const std::string text = Join(Lines(Source));
		const size_t panel = OnlyBlock(text, R"vrv(CreateControl\("WeaponPanel",\s*"STATIC"\)\s*\{)vrv");
		if(panel == std::string::npos) return false;
		int px = 0, py = 0, pw = 0, ph = 0;
		if(!OwnPair(text, panel, "Pos", px, py) || !OwnPair(text, panel, "Size", pw, ph)) return false;
		const size_t close = ClosingBrace(text, panel), child = text.find("CreateControl(", panel);
		const std::string own = text.substr(panel, ((child < close) ? child : close) - panel);
		Row.right = std::regex_search(own, std::regex(R"vrv(Geom(etry)?\(\s*"RIGHT")vrv"));
		Row.x = px; Row.y = py; Row.w = pw; Row.h = ph;
		return (pw > 0) && (ph > 0);
	}
	catch(const std::exception &) { return false; }
}

// The weapon panel one row taller (T-1013, owner's request: "move the 4
// Weapons up so exactly one place is free below"): its children keep their
// offsets, so the panel's top rises by kPSP_PANEL_GROW and the bottom 16 units are
// free for the Portable Service Pod row, which PspHudFiles lays there. The
// craft wireframe above the panel (StatusIcon) rises with it when it stands
// just over the panel's top. A file this function already grew (the marker
// line) is returned as it is.
inline std::string GrowWeaponPanel(const std::string &Source)
{
	using namespace vrv::runtime;
	static const char kMARK[] = "// VRV: one row taller for the Portable Service Pod row (T-1013).";
	try
	{
		std::string text = Join(Lines(Source));
		if(text.find(kMARK) != std::string::npos) return text;
		const size_t panel = OnlyBlock(text, R"vrv(CreateControl\("WeaponPanel",\s*"STATIC"\)\s*\{)vrv");
		if(panel == std::string::npos) return Source;
		int px = 0, py = 0, pw = 0, ph = 0;
		if(!OwnPair(text, panel, "Pos", px, py) || !OwnPair(text, panel, "Size", pw, ph)) return Source;
		const size_t close = ClosingBrace(text, panel), child = text.find("CreateControl(", panel);
		const size_t ownEnd = (child < close) ? child : close;
		const std::string own = text.substr(panel, ownEnd - panel);
		std::smatch size;
		if(!std::regex_search(own, size, std::regex(R"vrv(Size\(\s*(-?\d+)\s*,\s*(-?\d+)\s*\))vrv"))) return Source;
		const std::string grown = own.substr(0, size.position()) + "Size(" + size[1].str() + ", " + std::to_string(ph + kPSP_PANEL_GROW) + ")" +
			own.substr(size.position() + size.length());
		text = text.substr(0, panel) + grown + text.substr(ownEnd);
		// The craft wireframe just above the panel's old top moves up by the
		// same row, so the gap stays; a panel elsewhere (Mirrored UI's left
		// one, BZ1 UI's icon at the bottom's middle) is left where it is.
		const size_t icon = OnlyBlock(text, R"vrv(CreateControl\("StatusIcon",\s*"STATIC"\)\s*\{)vrv");
		if(icon != std::string::npos)
		{
			int ix = 0, iy = 0;
			if(OwnPair(text, icon, "Pos", ix, iy) && (-iy >= (ph - py) - 12))
			{
				const size_t iconClose = ClosingBrace(text, icon), iconChild = text.find("CreateControl(", icon);
				const size_t iconEnd = (iconChild < iconClose) ? iconChild : iconClose;
				const std::string iconOwn = text.substr(icon, iconEnd - icon);
				std::smatch pos;
				if(std::regex_search(iconOwn, pos, std::regex(R"vrv(Pos\(\s*(-?\d+)\s*,\s*(-?\d+)\s*\))vrv")))
				{
					const std::string moved = iconOwn.substr(0, pos.position()) + "Pos(" + pos[1].str() + ", " + std::to_string(iy - kPSP_PANEL_GROW) + ")" +
						iconOwn.substr(pos.position() + pos.length());
					text = text.substr(0, icon) + moved + text.substr(iconEnd);
				}
			}
		}
		return std::string(kMARK) + "\r\n" + text;
	}
	catch(const std::exception &) { return Source; }
}

// The Portable Service Pod row (T-1013, owner's mock in the request): the
// weapon panel's bottom row, drawn like a weapon row — the game's colorize
// band and a 16-unit icon at the left, the two charges as cells where the
// ammo count stands. A carried charge is light blue when ready and grey while
// blocked by cooldown or hit, a spent one darker grey; with both spent the
// cells go, the owner's scrap icon replaces the pod icon and the row reads
// "use scrap". The block's fill runs across the cells from right to left as a
// building row's progress does: cyan for the 60 s use cooldown, orange for
// the 15 s hit block, whitish for the scrap's 30 s cooldown or hit block.
// UnitOrders::PocketHud switches the parts by their names.
inline std::map<std::string, std::string> PspHudFiles(float Scale, const WeaponPanelRow &Panel)
{
	std::map<std::string, std::string> files;
	const int w = (Panel.w > (kPSP_BAR_X + 20)) ? Panel.w : 128;
	const int barW = w - kPSP_BAR_X - kPSP_BAR_RIGHT;
	if(barW <= 0) return files;
	const int gap = 2, cellW = (barW - gap) / 2;
	const float s = (Scale > 0.0f) ? Scale : 1.0f;
	const auto px = [s](int units) { const int p = static_cast<int>(units * s + 0.5f); return (p > 0) ? p : 1; };
	const int radius = static_cast<int>(2.0f * s + 0.5f);
	files["vrv_psp_cell_full.dds"] = PspBoxDds(px(cellW), px(kPSP_BAR_H), 175, 225, 245, 235, radius);
	files["vrv_psp_cell_wait.dds"] = PspBoxDds(px(cellW), px(kPSP_BAR_H), 145, 145, 145, 220, radius);
	files["vrv_psp_cell_dim.dds"] = PspBoxDds(px(cellW), px(kPSP_BAR_H), 75, 75, 75, 185, radius);
	files["vrv_psp_bg.dds"] = PspBoxDds(px(w), px(kPSP_ROW_H), 60, 60, 60, 120, radius);
	files["vrv_psp_fill_cyan.dds"] = PspBoxDds(px(4), px(kPSP_BAR_H), 0, 185, 235, 180, 0);
	files["vrv_psp_fill_orange.dds"] = PspBoxDds(px(4), px(kPSP_BAR_H), 245, 145, 35, 180, 0);
	files["vrv_psp_fill_white.dds"] = PspBoxDds(px(4), px(kPSP_BAR_H), 240, 235, 220, 175, 0);
	char line[512];
	std::string cfg = "// VRV: the Portable Service Pod row under the weapon panel (T-1013).\r\n"
		"CreateControl(\"VrvPocketHud\", \"STATIC\")\r\n{\r\n";
	snprintf(line, sizeof(line), "\tGeom(\"%s\", \"BOTTOM\");\r\n\tPos(%d, %d);\r\n\tSize(%d, %d);\r\n\tStyle(\"TRANSPARENT\");\r\n",
		Panel.right ? "RIGHT" : "LEFT", Panel.x, Panel.y, w, kPSP_ROW_H);
	cfg += line;
	snprintf(line, sizeof(line), "\tCreateControl(\"Bg\", \"STATIC\") { ColorGroup(\"COMMANDTEXT\"); Pos(0, 0); Size(%d, %d); Image(\"colorize.tga\", 0, 0); }\r\n", w, kPSP_ROW_H);
	cfg += line;
	snprintf(line, sizeof(line), "\tCreateControl(\"BgDim\", \"STATIC\") { ColorGroup(\"WHITE\"); Pos(0, 0); Size(%d, %d); Image(\"vrv_psp_bg.tga\"); }\r\n", w, kPSP_ROW_H);
	cfg += line;
	for(int i = 1; i <= 2; ++i)
	{
		const int x = kPSP_BAR_X + (i - 1) * (cellW + gap);
		snprintf(line, sizeof(line), "\tCreateControl(\"Full%d\", \"STATIC\") { ColorGroup(\"WHITE\"); Pos(%d, %d); Size(%d, %d); Image(\"vrv_psp_cell_full.tga\"); }\r\n",
			i, x, kPSP_BAR_Y, cellW, kPSP_BAR_H);
		cfg += line;
		snprintf(line, sizeof(line), "\tCreateControl(\"Wait%d\", \"STATIC\") { ColorGroup(\"WHITE\"); Pos(%d, %d); Size(%d, %d); Image(\"vrv_psp_cell_wait.tga\"); }\r\n",
			i, x, kPSP_BAR_Y, cellW, kPSP_BAR_H);
		cfg += line;
		snprintf(line, sizeof(line), "\tCreateControl(\"Dim%d\", \"STATIC\") { ColorGroup(\"WHITE\"); Pos(%d, %d); Size(%d, %d); Image(\"vrv_psp_cell_dim.tga\"); }\r\n",
			i, x, kPSP_BAR_Y, cellW, kPSP_BAR_H);
		cfg += line;
	}
	snprintf(line, sizeof(line), "\tCreateControl(\"UseScrap\", \"STATIC\") { ColorGroup(\"COMMANDTEXT\"); Pos(%d, 0); Size(%d, %d); Style(\"TRANSPARENT\"); JustifyText(\"LEFT\"); Font(\"SMALL\"); Text(\"use scrap\"); }\r\n",
		kPSP_BAR_X + 2, barW - 4, kPSP_ROW_H);
	cfg += line;
	for(int k = 0; k < kPSP_FILL_SEGMENTS; ++k)
	{
		const int x1 = kPSP_BAR_X + barW - (k * barW) / kPSP_FILL_SEGMENTS;
		const int x0 = kPSP_BAR_X + barW - ((k + 1) * barW) / kPSP_FILL_SEGMENTS;
		if(x1 <= x0) continue;
		struct Fill { const char *kind, *texture; };
		static const Fill fills[3] = { { "FillCyan", "vrv_psp_fill_cyan" }, { "FillOrange", "vrv_psp_fill_orange" }, { "FillWhite", "vrv_psp_fill_white" } };
		for(const Fill &fill : fills)
		{
			snprintf(line, sizeof(line), "\tCreateControl(\"%s%d\", \"STATIC\") { ColorGroup(\"WHITE\"); Pos(%d, %d); Size(%d, %d); Image(\"%s.tga\"); }\r\n",
				fill.kind, k + 1, x0, kPSP_BAR_Y, x1 - x0, kPSP_BAR_H, fill.texture);
			cfg += line;
		}
	}
	snprintf(line, sizeof(line), "\tCreateControl(\"IconPod\", \"STATIC\") { ColorGroup(\"WHITE\"); Pos(0, 0); Size(%d, %d); Image(\"vrv_psp_pod.tga\"); }\r\n", kPSP_ICON, kPSP_ICON);
	cfg += line;
	snprintf(line, sizeof(line), "\tCreateControl(\"IconScrap\", \"STATIC\") { ColorGroup(\"WHITE\"); Pos(0, 0); Size(%d, %d); Image(\"vrv_psp_scrap.tga\"); }\r\n", kPSP_ICON, kPSP_ICON);
	cfg += line;
	cfg += "}\r\n";
	files[kPOCKET_HUD_CFG] = cfg;
	return files;
}
} }
#endif
