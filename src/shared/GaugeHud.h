#ifndef VRV_GAUGE_HUD_H
#define VRV_GAUGE_HUD_H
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
static const char *const kJET_HUD_CFG = "vrv_jet_hud.cfg";
static const char *const kSHIELD_HUD_CFG = "vrv_shield_hud.cfg";

struct Point { double x, y; };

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
// broken one recharges).
inline std::map<std::string, std::string> GaugeHudFiles(float Scale)
{
	struct Colour { uint8_t r, g, b, a; };
	struct Band { const char *cfg, *control, *texture, *about; const double *edge; double from; bool down; Colour back, dim, lit; };
	const Band bands[2] = {
		{ kJET_HUD_CFG, "VrvJetHud", "vrv_jet", "the jet's HUD by the hull and ammo gauge (UnitOrders::JetHud)",
			kAMMO_EDGE, 0.0, false, { 0, 0, 0, 150 }, { 220, 175, 60, 110 }, { 255, 160, 40, 235 } },
		{ kSHIELD_HUD_CFG, "VrvShieldHud", "vrv_shield", "the shield's HUD (UnitOrders::ShieldHud): the player's own along the hull gauge, filling from the top down",
			kHULL_EDGE, 90.0, true, { 0, 0, 0, 150 }, { 140, 80, 210, 110 }, { 175, 70, 255, 230 } } };
	std::map<std::string, std::string> files;
	char line[320];
	for(const Band &band : bands)
	{
		snprintf(line, sizeof(line), "// VRV: %s,\r\n// written by the mission DLL for the HUD scale %.2f (GaugeHud.h).\r\n"
			"CreateControl(\"%s\", \"STATIC\")\r\n{\r\n\tGeom(\"RIGHT\", \"BOTTOM\");\r\n\tPos(0, 0);\r\n\tSize(%d, %d);\r\n\tStyle(\"TRANSPARENT\");\r\n",
			band.about, Scale, band.control, kGAUGE_BOX_W, kGAUGE_BOX_H);
		std::string cfg = line;
		for(int k = 0; k < kGAUGE_SEGMENTS; ++k)
		{
			const int n = band.down ? kGAUGE_SEGMENTS - k : k + 1;
			const GaugeCover cover = CoverSegment(GaugeSegment(band.from + kGAUGE_SPLITS[k] + kGAUGE_GAP,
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
			cfg += "\tCreateControl(\"Wait\", \"STATIC\") { ColorGroup(\"COMMANDTEXT\"); Pos(10, 106); Size(55, 12); Style(\"TRANSPARENT\"); JustifyText(\"RIGHT\"); Font(\"MEDIUM\"); Text(\"JET %d\"); UseVar(\"vrv.jet.wait\"); }\r\n"
				"\tCreateControl(\"Ready\", \"STATIC\") { ColorGroup(\"HULLGAUGE\"); Pos(10, 106); Size(55, 12); Style(\"TRANSPARENT\"); JustifyText(\"RIGHT\"); Font(\"MEDIUM\"); Text(\"JET\"); }\r\n";
		cfg += "}\r\n";
		files[band.cfg] = cfg;
	}
	return files;
}
} }
#endif
