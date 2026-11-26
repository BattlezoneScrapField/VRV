#pragma once
// VRV's default arrow cursor (T-996, vrv_cursor.cur): multi-size 32-bit cursor
// with pure white outline and neutral grey interior mask. The interior takes
// either the player's active HUD theme colour (Theme mode, default) or a custom
// colour while the outline stays pure white (255, 255, 255). Pure code for
// tools\tests\CrosshairTests.cpp, CrosshairHost.cpp, GamePrefsHost.cpp and
// MapPreparation.cpp.
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <map>
#include <string>
#include <vector>
#include "CrosshairSize.h"

namespace vrv { namespace crosshair {

static const char *const kDEFAULT_CURSOR_CUR = "vrv_cursor.cur";
static const char *const kDEFAULT_CURSOR_PREFIX = "vrv_cursor_";
static const wchar_t *const kDEFAULT_CURSOR_PREFIX_W = L"vrv_cursor_";
static const char *const kCURSOR_SIZE_VAR = "vrv.crosshair.cursor.size";

// 25%..300% of the stock 32 px cursor: 8..96 px in 8 px steps.
// 50%..300% (16..96 px) match the native entries inside vrv_cursor.cur 1:1.
static inline int CursorPixels(int size) { return 8 * ClampSize(size); }

// Size-scoped cursor texture name (T-997): BZCC's Bitmap::Manager caches
// textures by filename, and cursor.cpp divides texW by Size(W,H). Encoding the
// pixel size in the filename prevents a stale cached 32x32 bitmap from ever
// colliding with a resized Size(48,48) cursor (0xC0000094 divide-by-zero).
static inline std::string CursorDdsName(int side) { return std::string(kDEFAULT_CURSOR_PREFIX) + std::to_string(side) + ".dds"; }
static inline std::wstring CursorDdsNameW(int side) { return std::wstring(kDEFAULT_CURSOR_PREFIX_W) + std::to_wstring(side) + L".dds"; }
static inline std::string CursorTgaName(int side) { return std::string(kDEFAULT_CURSOR_PREFIX) + std::to_string(side) + ".tga"; }

static inline uint8_t CursorClampByte(double v)
{
	return v <= 0.0 ? 0 : v >= 255.0 ? 255 : static_cast<uint8_t>(std::floor(v + 0.5));
}

// Decode a 32-bit uncompressed DIB entry from a Windows .cur file at targetSide.
// Exact native size is selected when present; otherwise the smallest entry >=
// targetSide (or largest available) is nearest-scaled without smoothing.
static inline bool DecodeCur(const std::string &bytes, int targetSide, Picture &out)
{
	out = Picture();
	if(targetSide <= 0 || targetSide > 256 || bytes.size() < 6) return false;
	const auto u16 = [&](size_t at) -> uint16_t {
		return static_cast<uint16_t>(static_cast<uint8_t>(bytes[at]) | (static_cast<uint16_t>(static_cast<uint8_t>(bytes[at + 1])) << 8));
	};
	const auto u32 = [&](size_t at) -> uint32_t {
		return static_cast<uint32_t>(static_cast<uint8_t>(bytes[at])) |
			(static_cast<uint32_t>(static_cast<uint8_t>(bytes[at + 1])) << 8) |
			(static_cast<uint32_t>(static_cast<uint8_t>(bytes[at + 2])) << 16) |
			(static_cast<uint32_t>(static_cast<uint8_t>(bytes[at + 3])) << 24);
	};
	const uint16_t reserved = u16(0), type = u16(2), count = u16(4);
	if(reserved != 0 || (type != 1 && type != 2) || count == 0) return false;
	if(bytes.size() < 6 + static_cast<size_t>(count) * 16) return false;

	struct Entry { int w, h; size_t pixOff; };
	std::vector<Entry> entries;
	for(uint16_t i = 0; i < count; ++i)
	{
		const size_t e = 6 + static_cast<size_t>(i) * 16;
		int w = static_cast<uint8_t>(bytes[e]);
		int h = static_cast<uint8_t>(bytes[e + 1]);
		if(w == 0) w = 256;
		if(h == 0) h = 256;
		const uint32_t dataSize = u32(e + 8);
		const uint32_t offset = u32(e + 12);
		if(offset > bytes.size() || dataSize < 40 || static_cast<size_t>(offset) + dataSize > bytes.size()) continue;
		const uint32_t bihSize = u32(offset);
		if(bihSize < 40 || bihSize > dataSize) continue;
		const uint16_t bpp = u16(offset + 14);
		const uint32_t comp = u32(offset + 16);
		if(bpp != 32 || comp != 0) continue;
		const size_t pixBytes = static_cast<size_t>(w) * static_cast<size_t>(h) * 4;
		if(static_cast<size_t>(offset) + bihSize + pixBytes > bytes.size()) continue;
		entries.push_back({ w, h, static_cast<size_t>(offset) + bihSize });
	}
	if(entries.empty()) return false;

	const Entry *best = nullptr;
	for(const Entry &e : entries)
	{
		if(e.w == targetSide && e.h == targetSide) { best = &e; break; }
		if(e.w == e.h && e.w >= targetSide && (!best || best->w < targetSide || e.w < best->w)) best = &e;
		else if(e.w == e.h && (!best || (best->w < targetSide && e.w > best->w))) best = &e;
	}
	if(!best) best = &entries[0];

	Picture raw;
	raw.w = best->w;
	raw.h = best->h;
	raw.srgb = true;
	raw.rgba.resize(static_cast<size_t>(raw.w) * raw.h * 4);
	for(int y = 0; y < raw.h; ++y)
	{
		const size_t srcRow = best->pixOff + static_cast<size_t>(raw.h - 1 - y) * raw.w * 4;
		for(int x = 0; x < raw.w; ++x)
		{
			const size_t s = srcRow + static_cast<size_t>(x) * 4;
			const size_t d = (static_cast<size_t>(y) * raw.w + x) * 4;
			raw.rgba[d + 0] = static_cast<uint8_t>(bytes[s + 2]); // R
			raw.rgba[d + 1] = static_cast<uint8_t>(bytes[s + 1]); // G
			raw.rgba[d + 2] = static_cast<uint8_t>(bytes[s + 0]); // B
			raw.rgba[d + 3] = static_cast<uint8_t>(bytes[s + 3]); // A
		}
	}
	out = (raw.w == targetSide && raw.h == targetSide) ? std::move(raw) : Nearest(raw, targetSide, targetSide);
	return !out.rgba.empty();
}

// Compute the cursor interior RGB from the active HUD look (GamePrefs.h Look),
// using stock BZCC's primary interface blue (0, 112, 224) as the saturated base
// so every preset (Standard, Dark, Black, Light, Grey, Gold, Green, Red, Cyan,
// Orange, Purple, Ice, Invert) and custom palette yields a vivid fill that
// stays clearly distinct from the pure white outline.
static inline void ThemeCursorRgb(int mode, int hue, int saturation, int brightness, int red, int green, int blue,
	uint8_t &outR, uint8_t &outG, uint8_t &outB)
{
	double r = 0.0 / 255.0, g = 112.0 / 255.0, b = 224.0 / 255.0;
	const double high = (std::max)(r, (std::max)(g, b)), low = (std::min)(r, (std::min)(g, b));
	double v = high, s = high > 0.0 ? (high - low) / high : 0.0, h = 0.0;
	if(high > low)
	{
		const double d = high - low;
		h = high == r ? std::fmod((g - b) / d, 6.0) : high == g ? (b - r) / d + 2.0 : (r - g) / d + 4.0;
		h *= 60.0;
		if(h < 0.0) h += 360.0;
	}
	h = mode ? ((hue % 360) + 360) % 360 : h + hue;
	h = std::fmod(std::fmod(h, 360.0) + 360.0, 360.0);
	s *= saturation / 100.0;
	if(s > 1.0) s = 1.0;
	v *= brightness / 100.0;
	if(v > 1.0) v = 1.0;
	double fr = 0.0, fg = 0.0, fb = 0.0;
	FromHsv(h, s, v, fr, fg, fb);
	int cr = CursorClampByte(fr * 255.0 * red / 100.0);
	int cg = CursorClampByte(fg * 255.0 * green / 100.0);
	int cb = CursorClampByte(fb * 255.0 * blue / 100.0);
	const int top = (std::max)(cr, (std::max)(cg, cb)), bot = (std::min)(cr, (std::min)(cg, cb));
	// Neutral grey themes keep interior <= 200 so the white outline stays crisp.
	if(top - bot <= 12 && top > 200)
	{
		const double scale = 200.0 / top;
		cr = CursorClampByte(cr * scale);
		cg = CursorClampByte(cg * scale);
		cb = CursorClampByte(cb * scale);
	}
	outR = static_cast<uint8_t>(cr);
	outG = static_cast<uint8_t>(cg);
	outB = static_cast<uint8_t>(cb);
}

// Resolve the interior fill RGB for the active cursor colour mode:
// - Off:      original neutral grey (200, 200, 200)
// - Theme:    user's active HUD theme colour (themeR/G/B)
// - Colorize: custom absolute HSV from Hue / Saturation / Light sliders
// - Hue:      HUD theme colour rotated by Hue and scaled by Saturation / Light
static inline void MaskFillRgb(const Tint &tint, uint8_t themeR, uint8_t themeG, uint8_t themeB,
	uint8_t &outR, uint8_t &outG, uint8_t &outB)
{
	if(tint.mode == kTINT_OFF) { outR = 200; outG = 200; outB = 200; return; }
	if(tint.mode == kTINT_THEME) { outR = themeR; outG = themeG; outB = themeB; return; }
	if(tint.mode == kTINT_COLORIZE)
	{
		double r = 0.0, g = 0.0, b = 0.0;
		FromHsv(tint.hue, tint.saturation / 100.0, tint.light / 100.0, r, g, b);
		outR = Channel(r); outG = Channel(g); outB = Channel(b);
		return;
	}
	double h = 0.0, s = 0.0, v = 0.0, r = 0.0, g = 0.0, b = 0.0;
	ToHsv(themeR / 255.0, themeG / 255.0, themeB / 255.0, h, s, v);
	h += tint.hue;
	s *= tint.saturation / 100.0;
	v *= tint.light / 100.0;
	FromHsv(h, s, v, r, g, b);
	outR = Channel(r); outG = Channel(g); outB = Channel(b);
}

// Apply interior-only colour tinting to the white-outline / grey-interior mask
// (vrv_cursor.cur): pure white outline pixels (255,255,255) remain pure white,
// grey interior pixels (<= 200) take exact fillRGB, and anti-aliased boundary
// pixels (200..255) blend linearly between white and fillRGB. Alpha is preserved.
static inline void TintCursorMask(Picture &p, uint8_t fillR, uint8_t fillG, uint8_t fillB)
{
	for(size_t i = 0; i + 3 < p.rgba.size(); i += 4)
	{
		uint8_t *px = &p.rgba[i];
		if(!px[3]) continue;
		const double grey = (px[0] + px[1] + px[2]) / 3.0;
		double weight = (255.0 - grey) / 55.0;
		if(weight < 0.0) weight = 0.0;
		else if(weight > 1.0) weight = 1.0;
		px[0] = CursorClampByte(255.0 * (1.0 - weight) + fillR * weight);
		px[1] = CursorClampByte(255.0 * (1.0 - weight) + fillG * weight);
		px[2] = CursorClampByte(255.0 * (1.0 - weight) + fillB * weight);
	}
	p.srgb = true;
}

static inline std::string CursorConfigBlock(int side)
{
	if(side < 8) side = 8;
	if(side > 128) side = 128;
	const std::string image = CursorTgaName(side);
	char buf[512];
	snprintf(buf, sizeof(buf),
		"ConfigureCursors()\r\n"
		"{\r\n"
		"\tCreateCursor(\"Default\")\r\n"
		"\t{\r\n"
		"\t\tSize(%d, %d);\r\n"
		"\t\tHotspot(0, 0);\r\n"
		"\t\tImage(\"%s\");\r\n"
		"\t\tFrames(0, 0);\r\n"
		"\t\tFrameRate(1);\r\n"
		"\t}\r\n"
		"\tCreateCursor(\"Highlight\")\r\n"
		"\t{\r\n"
		"\t\tSize(%d, %d);\r\n"
		"\t\tHotspot(0, 0);\r\n"
		"\t\tImage(\"%s\");\r\n"
		"\t\tFrames(0, 0);\r\n"
		"\t\tFrameRate(1);\r\n"
		"\t}\r\n"
		"\tStandardCursors()\r\n"
		"\t{\r\n"
		"\t\tDefault(\"Default\");\r\n"
		"\t\tIBeam(\"Default\");\r\n"
		"\t\tWait(\"Default\");\r\n"
		"\t\tNo(\"Default\");\r\n"
		"\t}\r\n"
		"}",
		side, side, image.c_str(), side, side, image.c_str());
	return buf;
}

static inline bool ReplaceConfigureCursors(std::string &text, int side)
{
	size_t at = 0;
	while((at = text.find("ConfigureCursors", at)) != std::string::npos)
	{
		const size_t lineStart = text.rfind('\n', at);
		const size_t comment = text.find("//", lineStart == std::string::npos ? 0 : lineStart + 1);
		if(comment != std::string::npos && comment < at) { at += 16; continue; }
		const size_t open = text.find('{', at);
		if(open == std::string::npos) return false;
		int depth = 0;
		size_t close = open;
		for(; close < text.size(); ++close)
		{
			if(text[close] == '{') ++depth;
			else if(text[close] == '}' && --depth == 0) break;
		}
		if(depth != 0) return false;
		text.replace(at, close - at + 1, CursorConfigBlock(side));
		return true;
	}
	return false;
}

// Patch ConfigureCursors() in BZ1 UI's bzgame_init_cursor.cfg (when present) or
// stock/Mirrored UI's bzgame_init.cfg so the engine loads vrv_cursor.tga at the
// player's chosen cursor size with Hotspot(0, 0).
static inline bool PatchCursorConfig(std::map<std::string, std::string> &files, int side)
{
	if(side < 8 || side > 128) return false;
	auto cur = files.find("bzgame_init_cursor.cfg");
	if(cur != files.end() && ReplaceConfigureCursors(cur->second, side)) return true;
	auto init = files.find("bzgame_init.cfg");
	if(init != files.end() && ReplaceConfigureCursors(init->second, side)) return true;
	return false;
}

} }
