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
// The pocket charge's disc is 7 units out; its spent state is a ring from
// this radius, so the middle shows what is behind it.
static const double kRING_INNER = 4.6;
// The use cooldown's ring sits outside that disc, split into arcs that light
// clockwise from the left as the cooldown runs out (T-914, SRC-796).
static const int kPOCKET_RING_SEGMENTS = 12;
static const double kPOCKET_RING_INNER = 7.2, kPOCKET_RING_OUTER = 9.0;
static const int kGAUGE_SEGMENTS = 10;
static const double kGAUGE_SPLITS[kGAUGE_SEGMENTS + 1] = { 0.0, 9.8, 20.1, 30.0, 39.5, 48.8, 57.8, 66.2, 74.7, 82.6, 90.0 };
static const double kGAUGE_GAP = 0.6;
static const int kGAUGE_SAMPLES = 4;
static const double kBAR_GAP = 0.5;
	static const char *const kJET_HUD_CFG = "vrv_jet_hud.cfg";
	static const char *const kSHIELD_HUD_CFG = "vrv_shield_hud.cfg";
	static const char *const kPOCKET_HUD_CFG = "vrv_pocket_hud.cfg";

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

// The same, as a ring: only the share kRING_INNER to kRING_OUTER units from
// the cover's centre takes the colour, so the middle stays clear.
inline std::string CoverRingDds(const GaugeCover &Cover, uint8_t R, uint8_t G, uint8_t B, uint8_t A)
{
	std::string pixels;
	pixels.reserve(Cover.share.size() * 4);
	const double centreX = Cover.box.x + Cover.box.w / 2.0, centreY = Cover.box.y + Cover.box.h / 2.0;
	const double unitsX = (double)Cover.box.w / Cover.w, unitsY = (double)Cover.box.h / Cover.h;
	for(int py = 0; py < Cover.h; ++py)
		for(int px = 0; px < Cover.w; ++px)
		{
			const double x = Cover.box.x + (px + 0.5) * unitsX - centreX, y = Cover.box.y + (py + 0.5) * unitsY - centreY;
			const float share = Cover.share[(size_t)py * Cover.w + px] * ((x * x + y * y >= kRING_INNER * kRING_INNER) ? 1.0f : 0.0f);
			const char pixel[4] = { (char)B, (char)G, (char)R, (char)Round((float)A * share) };
			pixels.append(pixel, 4);
		}
	return BgraDds(Cover.w, Cover.h, pixels);
}

// The same, as one arc of a ring: only pixels Inner to Outer units from the
// cover's centre and inside A0 to A1 degrees (0 at the right edge, growing
// clockwise on screen) take the colour. The pocket charge's cooldown fills
// its rim this way (T-914).
inline std::string CoverArcDds(const GaugeCover &Cover, uint8_t R, uint8_t G, uint8_t B, uint8_t A,
	double Inner, double Outer, double A0, double A1)
{
	std::string pixels;
	pixels.reserve(Cover.share.size() * 4);
	const double centreX = Cover.box.x + Cover.box.w / 2.0, centreY = Cover.box.y + Cover.box.h / 2.0;
	const double unitsX = (double)Cover.box.w / Cover.w, unitsY = (double)Cover.box.h / Cover.h;
	const double span = A1 - A0;
	double start = std::fmod(A0, 360.0);
	if(start < 0.0) start += 360.0;
	for(int py = 0; py < Cover.h; ++py)
		for(int px = 0; px < Cover.w; ++px)
		{
			const double x = Cover.box.x + (px + 0.5) * unitsX - centreX, y = Cover.box.y + (py + 0.5) * unitsY - centreY;
			const double r2 = x * x + y * y;
			double delta = std::atan2(y, x) * 180.0 / 3.14159265358979323846 - start;
			if(delta < 0.0) delta += 360.0;
			const float share = Cover.share[(size_t)py * Cover.w + px] *
				(((r2 >= Inner * Inner) && (r2 <= Outer * Outer) && (delta < span)) ? 1.0f : 0.0f);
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
	struct Band { const char *cfg, *control, *texture, *about; const double *edge; double from; bool down; Colour back, dim, lit; };
	const Band bands[2] = {
		{ kJET_HUD_CFG, "VrvJetHud", "vrv_jet", "the jet's HUD by the hull and ammo gauge (UnitOrders::JetHud)",
			kAMMO_EDGE, 0.0, false, { 0, 0, 0, 150 }, { 220, 175, 60, 110 }, { 255, 160, 40, 235 } },
		{ kSHIELD_HUD_CFG, "VrvShieldHud", "vrv_shield", "the shield's HUD (UnitOrders::ShieldHud): the player's own along the hull gauge, filling from the top down",
			kHULL_EDGE, 90.0, true, { 0, 0, 0, 150 }, { 140, 80, 210, 110 }, { 175, 70, 255, 230 } } };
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
			const GaugeCover cover = CoverSegment(bar ? (Bars->across ? AcrossSegment(*bar, fromRight, k) : BarSegment(*bar, k)) : GaugeSegment(band.from + kGAUGE_SPLITS[k] + kGAUGE_GAP,
				band.from + kGAUGE_SPLITS[k + 1] - kGAUGE_GAP, band.edge), Scale);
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
		if(!band.down)
		{
			// By the ring: left of it at the bottom; by bars: under the panel,
			// ending at the band; by lying bars: above the band's far end.
			int x = bar ? (int)ceil(bar->x + bar->w + kBAND_TO) - 55 : 10, y = bar ? ((Bars->bottom + 12 <= kGAUGE_BOX_H) ? Bars->bottom : kGAUGE_BOX_H - 12) : 106;
			if(bar && Bars->across)
			{
				x = Bars->ammoFromRight ? bar->x : bar->x + bar->w - 55;
				y = (int)floor(bar->y - kBAND_TO) - 12;
			}
			snprintf(line, sizeof(line), "\tCreateControl(\"Wait\", \"STATIC\") { ColorGroup(\"COMMANDTEXT\"); Pos(%d, %d); Size(55, 12); Style(\"TRANSPARENT\"); JustifyText(\"RIGHT\"); Font(\"MEDIUM\"); Text(\"JET %%d\"); UseVar(\"vrv.jet.wait\"); }\r\n", x, y);
			cfg += line;
			snprintf(line, sizeof(line), "\tCreateControl(\"Ready\", \"STATIC\") { ColorGroup(\"HULLGAUGE\"); Pos(%d, %d); Size(55, 12); Style(\"TRANSPARENT\"); JustifyText(\"RIGHT\"); Font(\"MEDIUM\"); Text(\"JET\"); }\r\n", x, y);
			cfg += line;
		}
		cfg += "}\r\n";
		files[band.cfg] = cfg;
	}
	// The pocket service charges (PocketService.h, UnitOrders::PocketHud):
	// two discs by the hull gauge, clear of its bar, a dark ring always, a
	// grey disc while that charge cannot be spent and a lit one when it can.
	// While the use cooldown runs, a ring outside the disc fills clockwise
	// from the left, so what is left of the 30 s reads at a glance; it is
	// hidden once the charge is ready again (T-914, SRC-796). Both discs
	// share one set of textures; only their Pos differs.
	const GaugeCover disc = CoverSegment(Disc(0.0, 0.0, 7.0), Scale);
	const GaugeCover ring = CoverSegment(Disc(0.0, 0.0, kPOCKET_RING_OUTER), Scale);
	int cx = -ring.box.x, cy = 86;
	if(Bars)
	{
		cx = 2 * (int)floor((Bars->hull.x - kBAND_TO - 30.0) / 2.0);
		cy = Bars->across ? (int)floor(Bars->hull.y - kBAND_TO) - 18 : Bars->hull.y + (Bars->hull.h - 16) / 2;
	}
	if(cx + ring.box.x < 0) cx = -ring.box.x;
	if(cy + ring.box.y < 0) cy = -ring.box.y;
	if(cy + ring.box.y + ring.box.h > kGAUGE_BOX_H) cy = kGAUGE_BOX_H - ring.box.h - ring.box.y;
	files["vrv_pocket_back.dds"] = CoverRingDds(disc, 0, 0, 0, 150);
	files["vrv_pocket_full.dds"] = CoverDds(disc, 90, 200, 255, 235);
	files["vrv_pocket_dim.dds"] = CoverDds(disc, 128, 128, 128, 235);
	for(int k = 0; k < kPOCKET_RING_SEGMENTS; ++k)
	{
		char name[40];
		snprintf(name, sizeof(name), "vrv_pocket_ring%d.dds", k + 1);
		files[name] = CoverArcDds(ring, 90, 200, 255, 235, kPOCKET_RING_INNER, kPOCKET_RING_OUTER,
			180.0 + 360.0 * k / kPOCKET_RING_SEGMENTS, 180.0 + 360.0 * (k + 1) / kPOCKET_RING_SEGMENTS);
	}
	// The ground scrap bonus (ScrapRestore.h, UnitOrders::PocketHud): the
	// shard stands in the right-hand charge disc, and the 60 s cooldown's
	// twelve arcs wrap that same disc, so no third circle is drawn (T-925,
	// SRC-806). The right disc is free whenever the bonus can show, since it
	// needs both charges spent. The word SCRAP is centred under the two
	// discs, clear of the HUD's own ammo gauge (T-922, SRC-804; the owner
	// still saw it touch the ammo reading while it stood beside the ring).
	// While the cooldown runs its arcs light clockwise from the left, as the
	// pocket's do; the shard shows while the bonus is available and the word
	// carries the seconds left while it is blocked (T-931, SRC-812). Nothing
	// shows with the pocket carrying a charge, and a hit's 15 s block takes
	// the shard away and counts down in the word.
	const std::vector<Point> shard = { { -4.0, -5.0 }, { 4.0, -6.0 }, { 6.0, 2.0 }, { -2.0, 6.0 } };
	const GaugeCover scrap = CoverSegment(shard, Scale);
	files["vrv_scrap_ready.dds"] = CoverDds(scrap, 120, 255, 140, 235);
	for(int k = 0; k < kPOCKET_RING_SEGMENTS; ++k)
	{
		char name[40];
		snprintf(name, sizeof(name), "vrv_scrap_ring%d.dds", k + 1);
		files[name] = CoverArcDds(ring, 120, 255, 140, 235, kPOCKET_RING_INNER, kPOCKET_RING_OUTER,
			180.0 + 360.0 * k / kPOCKET_RING_SEGMENTS, 180.0 + 360.0 * (k + 1) / kPOCKET_RING_SEGMENTS);
	}
	const int scrapX = cx + 18 + ring.box.x, scrapY = cy + ring.box.y;
	const int scrapShardX = cx + 18 + disc.box.x + disc.box.w / 2 - scrap.box.w / 2;
	const int scrapShardY = cy + disc.box.y + disc.box.h / 2 - scrap.box.h / 2;
	const int scrapLabelW = 40, scrapLabelH = 12;
	int scrapLabelX = cx + disc.box.x + (18 + disc.box.w) / 2 - scrapLabelW / 2;
	int scrapLabelY = cy + disc.box.y + disc.box.h + 1;
	if(scrapLabelX < 0) scrapLabelX = 0;
	if(scrapLabelX + scrapLabelW > kGAUGE_BOX_W) scrapLabelX = kGAUGE_BOX_W - scrapLabelW;
	if(Bars && (scrapLabelX + scrapLabelW > Bars->hull.x))
	{
		// The HUD's own hull bar stands where the word would run: end the
		// word at the bar instead of across it (T-924). A quarter more than
		// the face's measured 35 units keeps every word left of the bar.
		scrapLabelX = Bars->hull.x - scrapLabelW;
		if(scrapLabelX < 0) scrapLabelX = 0;
	}
	if(scrapLabelY + scrapLabelH > kGAUGE_BOX_H) scrapLabelY = kGAUGE_BOX_H - scrapLabelH;
	if(scrapLabelY < 0) scrapLabelY = 0;
	snprintf(line, sizeof(line), "// VRV: the pocket service charges by the hull and ammo gauge,\r\n// written by the mission DLL for the HUD scale %.2f (GaugeHud.h).\r\n"
		"CreateControl(\"VrvPocketHud\", \"STATIC\")\r\n{\r\n\tGeom(\"%s\", \"BOTTOM\");\r\n\tPos(0, 0);\r\n\tSize(%d, %d);\r\n\tStyle(\"TRANSPARENT\");\r\n",
		Scale, (Bars && Bars->across) ? "HCENTRE" : "RIGHT", kGAUGE_BOX_W, kGAUGE_BOX_H);
	std::string pocket = line;
	struct PocketLayer { const char *kind, *texture; };
	const PocketLayer layers[3] = { { "Back", "vrv_pocket_back" }, { "Dim", "vrv_pocket_dim" }, { "Full", "vrv_pocket_full" } };
	for(int i = 1; i <= 2; ++i)
		for(const PocketLayer &layer : layers)
		{
			const int x = cx + (i - 1) * 18;
			snprintf(line, sizeof(line), "\tCreateControl(\"%s%d\", \"STATIC\") { ColorGroup(\"WHITE\"); Pos(%d, %d); Size(%d, %d); Image(\"%s.tga\"); }\r\n",
				layer.kind, i, x + disc.box.x, cy + disc.box.y, disc.box.w, disc.box.h, layer.texture);
			pocket += line;
		}
	for(int i = 1; i <= 2; ++i)
		for(int k = 1; k <= kPOCKET_RING_SEGMENTS; ++k)
		{
			snprintf(line, sizeof(line), "\tCreateControl(\"Ring%d_%d\", \"STATIC\") { ColorGroup(\"WHITE\"); Pos(%d, %d); Size(%d, %d); Image(\"vrv_pocket_ring%d.tga\"); }\r\n",
				i, k, cx + (i - 1) * 18 + ring.box.x, cy + ring.box.y, ring.box.w, ring.box.h, k);
			pocket += line;
		}
	// The scrap bonus's ring, shard and word (ScrapRestore.h): the arcs wrap
	// the right disc, the shard stands inside it and SCRAP under the two.
	for(int k = 1; k <= kPOCKET_RING_SEGMENTS; ++k)
	{
		snprintf(line, sizeof(line), "\tCreateControl(\"ScrapRing%d\", \"STATIC\") { ColorGroup(\"WHITE\"); Pos(%d, %d); Size(%d, %d); Image(\"vrv_scrap_ring%d.tga\"); }\r\n",
			k, scrapX, scrapY, ring.box.w, ring.box.h, k);
		pocket += line;
	}
	snprintf(line, sizeof(line), "\tCreateControl(\"ScrapShard\", \"STATIC\") { ColorGroup(\"WHITE\"); Pos(%d, %d); Size(%d, %d); Image(\"vrv_scrap_ready.tga\"); }\r\n",
		scrapShardX, scrapShardY, scrap.box.w, scrap.box.h);
	pocket += line;
	snprintf(line, sizeof(line), "\tCreateControl(\"ScrapLabel\", \"STATIC\") { ColorGroup(\"HULLGAUGE\"); Pos(%d, %d); Size(%d, %d); Style(\"TRANSPARENT\"); JustifyText(\"LEFT\"); Font(\"MEDIUM\"); Text(\"SCRAP\"); }\r\n",
		scrapLabelX, scrapLabelY, scrapLabelW, scrapLabelH);
	pocket += line;
	pocket += "}\r\n";
	files[kPOCKET_HUD_CFG] = pocket;
	return files;
}
} }
#endif
