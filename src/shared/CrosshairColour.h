#pragma once
// The reticles', the mouse cursor's and the cockpit radar's colour (T-508):
// the Esc menu's VRV Crosshair page shifts their hue or colorizes them, the
// pictures from the next start as the pack is (the game loads them as it
// starts), the radar at once (its lines are gameprefs). A pixel keeps its
// alpha; of its colour's HSV, Hue turns the hue by Hue degrees and Colorize
// gives every pixel the Hue at Saturation (white and grey reticles, the
// owner's, take the colour; Hue leaves them white); both scale the value by
// Light, and Hue the saturation by Saturation. Pure code for
// tools\tests\CrosshairTests.cpp.
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <string>
#include <vector>

namespace vrv { namespace crosshair {

enum { kTINT_OFF, kTINT_HUE, kTINT_COLORIZE, kTINT_MODES };
struct Tint
{
	int mode = kTINT_OFF, hue = 0, saturation = 100, light = 100;
	bool operator==(const Tint &o) const { return mode == o.mode && hue == o.hue && saturation == o.saturation && light == o.light; }
	bool operator!=(const Tint &o) const { return !(*this == o); }
};
// The two colours: the reticles' and the mouse cursor's.
enum { kTINT_RETICLES, kTINT_CURSOR, kTINT_RADAR, kTINT_TARGETS };
static const char *const kTINT_NAMES[kTINT_TARGETS] = { "colour", "cursor", "radar" };

// The page's controls (vrv_escape_crosshair.cfg, VRV's variables in
// vrv_heal_vars.cfg): vrv.crosshair.<colour|cursor>.<mode|hue|sat|light>.
static const char *const kTINT_FIELDS[4] = { "mode", "hue", "sat", "light" };
static const int kTINT_MIN[4] = { 0, 0, 0, 0 }, kTINT_MAX[4] = { kTINT_MODES - 1, 359, 100, 100 }, kTINT_DEFAULT[4] = { kTINT_OFF, 0, 100, 100 };
static inline std::string TintVar(int target, int field) { return std::string("vrv.crosshair.") + kTINT_NAMES[target] + "." + kTINT_FIELDS[field]; }
static inline int TintField(const Tint &t, int field) { return field == 0 ? t.mode : field == 1 ? t.hue : field == 2 ? t.saturation : t.light; }
// A value outside its range is its default.
static inline Tint MakeTint(int mode, int hue, int saturation, int light)
{
	const int value[4] = { mode, hue, saturation, light };
	int kept[4];
	for(int f = 0; f < 4; ++f) kept[f] = value[f] >= kTINT_MIN[f] && value[f] <= kTINT_MAX[f] ? value[f] : kTINT_DEFAULT[f];
	Tint t;
	t.mode = kept[0]; t.hue = kept[1]; t.saturation = kept[2]; t.light = kept[3];
	return t;
}
// Whether a tint leaves every pixel as it is.
static inline bool Plain(const Tint &t) { return t.mode == kTINT_OFF || (t.mode == kTINT_HUE && t.hue == 0 && t.saturation == 100 && t.light == 100); }

// HSV of 0..1 channels, the hue in degrees.
static inline void ToHsv(double r, double g, double b, double &h, double &s, double &v)
{
	const double top = (std::max)(r, (std::max)(g, b)), low = (std::min)(r, (std::min)(g, b)), d = top - low;
	v = top;
	s = top > 0.0 ? d / top : 0.0;
	if(d <= 0.0) h = 0.0;
	else if(top == r) h = 60.0 * ((g - b) / d);
	else if(top == g) h = 60.0 * ((b - r) / d + 2.0);
	else h = 60.0 * ((r - g) / d + 4.0);
	if(h < 0.0) h += 360.0;
}
static inline void FromHsv(double h, double s, double v, double &r, double &g, double &b)
{
	h = std::fmod(h, 360.0);
	if(h < 0.0) h += 360.0;
	const double c = v * s, x = c * (1.0 - std::fabs(std::fmod(h / 60.0, 2.0) - 1.0)), m = v - c;
	const int sector = (std::min)(5, static_cast<int>(h / 60.0));
	const double rgb[6][3] = { { c, x, 0 }, { x, c, 0 }, { 0, c, x }, { 0, x, c }, { x, 0, c }, { c, 0, x } };
	r = rgb[sector][0] + m; g = rgb[sector][1] + m; b = rgb[sector][2] + m;
}
static inline uint8_t Channel(double c) { return static_cast<uint8_t>((std::min)(255.0, (std::max)(0.0, std::floor(c * 255.0 + 0.5)))); }

// The game takes a UNORM picture's colours as linear and shows them sRGB
// encoded, an sRGB picture's as they are (measured in flight, T-508: Colorize
// 200's 0 170 255 of a UNORM sheet was 0 213 255 on the screen; the menu's
// pictures alike, T-495). A UNORM picture's colours as shown, every pixel
// not wholly transparent.
static inline void ShownColours(std::vector<uint8_t> &rgba)
{
	uint8_t shown[256];
	for(int c = 0; c < 256; ++c)
	{
		const double linear = c / 255.0;
		shown[c] = Channel(linear <= 0.0031308 ? 12.92 * linear : 1.055 * std::pow(linear, 1.0 / 2.4) - 0.055);
	}
	for(size_t i = 0; i + 3 < rgba.size(); i += 4)
		if(rgba[i + 3]) { rgba[i] = shown[rgba[i]]; rgba[i + 1] = shown[rgba[i + 1]]; rgba[i + 2] = shown[rgba[i + 2]]; }
}

// RGBA rows, the tint on every pixel not wholly transparent.
static inline void ApplyTint(std::vector<uint8_t> &rgba, const Tint &t)
{
	if(Plain(t)) return;
	for(size_t i = 0; i + 3 < rgba.size(); i += 4)
	{
		uint8_t *p = &rgba[i];
		if(!p[3]) continue;
		double h, s, v, r, g, b;
		ToHsv(p[0] / 255.0, p[1] / 255.0, p[2] / 255.0, h, s, v);
		if(t.mode == kTINT_HUE) { h += t.hue; s *= t.saturation / 100.0; }
		else { h = t.hue; s = t.saturation / 100.0; }
		v *= t.light / 100.0;
		FromHsv(h, s, v, r, g, b);
		p[0] = Channel(r); p[1] = Channel(g); p[2] = Channel(b);
	}
}

// The cockpit radar's lines are one colour the game draws (gameprefs
// Play_CockpitRadarColorR/G/B), not a picture: the same colour through the
// same tint, as its block on the page reads (CrosshairHost.cpp).
static inline void TintedColour(const Tint &t, uint8_t &r, uint8_t &g, uint8_t &b)
{
	if(Plain(t)) return;
	double h, s, v, red, green, blue;
	ToHsv(r / 255.0, g / 255.0, b / 255.0, h, s, v);
	if(t.mode == kTINT_HUE) { h += t.hue; s *= t.saturation / 100.0; }
	// Radar colorization selects the line colour itself; unlike picture
	// pixels, the stock grey must not cap the selected colour's brightness.
	else { h = t.hue; s = t.saturation / 100.0; v = 1.0; }
	v *= t.light / 100.0;
	FromHsv(h, s, v, red, green, blue);
	r = Channel(red); g = Channel(green); b = Channel(blue);
}

// The Races page's reticle colour for the race the player played last
// (GamePrefs.h RaceReticle): while it is on, it takes the reticles' tint, so the
// pictures of the next start are that race's, and the page's own tint is kept
// for when the switch goes off again.
inline bool gRaceTintOn = false;
inline Tint gRaceTint;
inline void SetRaceTint(bool on, const Tint &t) { gRaceTintOn = on; gRaceTint = t; }
inline void RaceOverride(Tint &t) { if(gRaceTintOn) t = gRaceTint; }

// A tint as VRV-crosshair.txt keeps it: "<colour|cursor> mode hue sat light".
static inline std::string TintLine(int target, const Tint &t)
{
	char line[64];
	snprintf(line, sizeof(line), "%s %d %d %d %d\n", kTINT_NAMES[target], t.mode, t.hue, t.saturation, t.light);
	return line;
}
// The line of the target in the text, "" when there is none; false when it
// is there but not four values in their ranges.
static inline bool ParseTintLine(const std::string &text, int target, Tint &t)
{
	t = Tint();
	const std::string key = std::string("\n") + kTINT_NAMES[target] + " ";
	const size_t at = text.find(key);
	if(at == std::string::npos) return true;
	int value[4] = {};
	char end = 0;
	const std::string line = text.substr(at + key.size(), text.find('\n', at + key.size()) - at - key.size());
	if(sscanf_s(line.c_str(), "%d %d %d %d%c", &value[0], &value[1], &value[2], &value[3], &end, 1u) < 4 || (end && end != '\r')) return false;
	for(int f = 0; f < 4; ++f) if(value[f] < kTINT_MIN[f] || value[f] > kTINT_MAX[f]) return false;
	t = MakeTint(value[0], value[1], value[2], value[3]);
	return true;
}

} }
