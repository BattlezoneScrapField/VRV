#pragma once
// The crosshair's size (T-505): 25 % to 300 % of the reticles' own in steps
// of 25 %, on the Esc menu's VRV Crosshair page, from the next start as the
// pack is. The game draws a reticle W x H HUD units of the sprite table
// (interface\sprite.stb) big, with its picture from U V W H of a sheet TW x
// TH units big: all six times the size draw it that much bigger from the
// same place of its sheet (proven in the game, T-505). The sheets are made
// again from the source with nearest-neighbour sampling only, so the game
// draws the new sheet one texel to a pixel, without added smoothing.
// Pure code for tools\tests\CrosshairTests.cpp.
#include <algorithm>
#include <cstdint>
#include <cstring>
#include <cmath>
#include <string>
#include <vector>
#include "Crosshair.h"
#include "CrosshairColour.h"

namespace vrv { namespace crosshair {

// The page's radio buttons (vrv.crosshair.size, VRV's variables): 1..12 for
// 25 % .. 300 %, 4 the reticles' own size.
static const char *const kSIZE_VAR = "vrv.crosshair.size";
static const int kSIZE_COUNT = 12, kSIZE_STEP = 25, kSIZE_OWN = 4;
static inline int ClampSize(int size) { return size >= 1 && size <= kSIZE_COUNT ? size : kSIZE_OWN; }
static inline int Percent(int size) { return kSIZE_STEP * ClampSize(size); }
static inline int SizeOf(int percent) { return percent % kSIZE_STEP == 0 ? ClampSize(percent / kSIZE_STEP) : kSIZE_OWN; }

// An RGBA picture, rows from the top; Srgb: its sheet's colours are sRGB
// (the game's own), else as they are (the packs', UNORM).
struct Picture
{
	int w = 0, h = 0;
	bool srgb = false;
	std::vector<uint8_t> rgba;
};

// The top mip of a DDS: BC1, BC3 or 32 bits a pixel (DX10 or not).
static inline void Bc565(uint16_t c, uint8_t *out)
{
	out[0] = (uint8_t)(((c >> 11) & 31) * 255 / 31);
	out[1] = (uint8_t)(((c >> 5) & 63) * 255 / 63);
	out[2] = (uint8_t)((c & 31) * 255 / 31);
}
static inline void BcColours(const uint8_t *block, bool four, uint8_t (*pixels)[4])
{
	const uint16_t c0 = (uint16_t)(block[0] | (block[1] << 8)), c1 = (uint16_t)(block[2] | (block[3] << 8));
	uint8_t p[4][4] = {};
	Bc565(c0, p[0]);
	Bc565(c1, p[1]);
	p[0][3] = p[1][3] = p[2][3] = p[3][3] = 255;
	for(int k = 0; k < 3; ++k)
	{
		if(four || c0 > c1)
		{
			p[2][k] = (uint8_t)((2 * p[0][k] + p[1][k]) / 3);
			p[3][k] = (uint8_t)((p[0][k] + 2 * p[1][k]) / 3);
		}
		else
		{
			p[2][k] = (uint8_t)((p[0][k] + p[1][k]) / 2);
			p[3][k] = 0;
		}
	}
	if(!four && c0 <= c1) p[3][3] = 0;
	const uint32_t bits = (uint32_t)block[4] | ((uint32_t)block[5] << 8) | ((uint32_t)block[6] << 16) | ((uint32_t)block[7] << 24);
	for(int i = 0; i < 16; ++i) memcpy(pixels[i], p[(bits >> (2 * i)) & 3], 4);
}
static inline void Bc3Alpha(const uint8_t *block, uint8_t (*pixels)[4])
{
	uint8_t a[8] = { block[0], block[1] };
	for(int i = 2; i < 8; ++i)
		a[i] = a[0] > a[1] ? (uint8_t)(((8 - i) * a[0] + (i - 1) * a[1]) / 7)
			: i < 6 ? (uint8_t)(((6 - i) * a[0] + (i - 1) * a[1]) / 5) : (uint8_t)(i == 6 ? 0 : 255);
	uint64_t bits = 0;
	for(int i = 0; i < 6; ++i) bits |= (uint64_t)block[2 + i] << (8 * i);
	for(int i = 0; i < 16; ++i) pixels[i][3] = a[(bits >> (3 * i)) & 7];
}
// Shared DDS header + payload bounds validator used by both DecodeDds and the
// common reticle source resolver so source selection and decoding never diverge.
struct DdsLayout
{
	enum Kind { kNONE, kBC1, kBC3, kRGBA, kBGRA } kind = kNONE;
	int w = 0, h = 0;
	size_t dataOffset = 0;
	bool srgb = false;
	bool blocks = false;
};

static inline bool ParseDdsLayout(const std::string &bytes, DdsLayout &layout, int maxDim = 8192, int MaxSide = 0)
{
	layout = DdsLayout();
	if(bytes.size() < 128 || memcmp(bytes.data(), "DDS ", 4)) return false;
	uint32_t head[32];
	memcpy(head, bytes.data(), 128);
	int h = (int)head[3], w = (int)head[4];
	const uint32_t flags = head[20], four = head[21], bitsPixel = head[22];
	size_t at = 128;
	DdsLayout::Kind kind = DdsLayout::kNONE;
	bool srgb = false;
	if(flags & 4)
	{
		if(four == 0x31545844u) kind = DdsLayout::kBC1; // DXT1
		else if(four == 0x35545844u) kind = DdsLayout::kBC3; // DXT5
		else if(four == 0x30315844u && bytes.size() >= 148) // DX10
		{
			uint32_t dxgi = 0;
			memcpy(&dxgi, bytes.data() + 128, 4);
			at = 148;
			if(dxgi == 71 || dxgi == 72) kind = DdsLayout::kBC1;
			else if(dxgi == 77 || dxgi == 78) kind = DdsLayout::kBC3;
			else if(dxgi == 28 || dxgi == 29) kind = DdsLayout::kRGBA;
			else if(dxgi == 87 || dxgi == 91) kind = DdsLayout::kBGRA;
			srgb = dxgi == 72 || dxgi == 78 || dxgi == 29 || dxgi == 91;
		}
	}
	else if((flags & 0x40) && bitsPixel == 32) kind = head[23] == 0x000000FFu ? DdsLayout::kRGBA : DdsLayout::kBGRA;
	if(kind == DdsLayout::kNONE || w <= 0 || h <= 0 || w > maxDim || h > maxDim) return false;
	const bool blocks = kind == DdsLayout::kBC1 || kind == DdsLayout::kBC3;
	for(uint32_t mip = 1; MaxSide > 0 && mip < head[7] && (w > MaxSide || h > MaxSide) && w >= 8 && h >= 8; ++mip)
	{
		if(blocks && (w % 4 || h % 4)) return false;
		const size_t level = blocks ? (size_t)(w / 4) * (h / 4) * (kind == DdsLayout::kBC1 ? 8 : 16) : (size_t)w * h * 4;
		if(level > bytes.size() - at) return false;
		at += level;
		w /= 2;
		h /= 2;
	}
	if(blocks && (w % 4 || h % 4)) return false;
	const size_t need = blocks ? (size_t)(w / 4) * (h / 4) * (kind == DdsLayout::kBC1 ? 8 : 16) : (size_t)w * h * 4;
	if(bytes.size() < at + need) return false;
	layout.kind = kind;
	layout.w = w;
	layout.h = h;
	layout.dataOffset = at;
	layout.srgb = srgb;
	layout.blocks = blocks;
	return true;
}

static inline bool ValidateDds(const std::string &bytes, int maxDim = 8192, int MaxSide = 0)
{
	DdsLayout layout;
	return ParseDdsLayout(bytes, layout, maxDim, MaxSide);
}

// MaxSide: the first mip that fits it (T-647: a mesh's picture needs no 4K texture).
static inline bool DecodeDds(const std::string &bytes, Picture &out, int MaxSide = 0)
{
	out = Picture();
	DdsLayout layout;
	if(!ParseDdsLayout(bytes, layout, 8192, MaxSide)) return false;
	const int w = layout.w, h = layout.h;
	const bool blocks = layout.blocks;
	const DdsLayout::Kind kind = layout.kind;
	out.w = w;
	out.h = h;
	out.srgb = layout.srgb;
	out.rgba.assign((size_t)w * h * 4, 0);
	const uint8_t *data = (const uint8_t *)bytes.data() + layout.dataOffset;
	if(!blocks)
	{
		for(size_t i = 0; i < (size_t)w * h; ++i)
		{
			const uint8_t *p = data + 4 * i;
			uint8_t *q = &out.rgba[4 * i];
			if(kind == DdsLayout::kRGBA) memcpy(q, p, 4);
			else { q[0] = p[2]; q[1] = p[1]; q[2] = p[0]; q[3] = p[3]; }
		}
		return true;
	}
	const size_t step = kind == DdsLayout::kBC1 ? 8 : 16;
	for(int by = 0; by < h / 4; ++by)
		for(int bx = 0; bx < w / 4; ++bx, data += step)
		{
			uint8_t pixels[16][4];
			BcColours(data + (kind == DdsLayout::kBC3 ? 8 : 0), kind == DdsLayout::kBC3, pixels);
			if(kind == DdsLayout::kBC3) Bc3Alpha(data, pixels);
			for(int i = 0; i < 16; ++i)
				memcpy(&out.rgba[(((size_t)by * 4 + i / 4) * w + bx * 4 + i % 4) * 4], pixels[i], 4);
		}
	return true;
}

static inline Picture Nearest(const Picture &src, int w, int h)
{
	Picture out;
	if(w <= 0 || h <= 0 || w > 8192 || h > 8192 || src.w <= 0 || src.h <= 0 ||
		src.rgba.size() != (size_t)src.w * src.h * 4) return out;
	out.w = w;
	out.h = h;
	out.srgb = src.srgb;
	out.rgba.resize((size_t)w * h * 4);
	for(int y = 0; y < h; ++y)
	{
		const int v = (int)(((int64_t)y * 2 + 1) * src.h / (2 * h));
		for(int x = 0; x < w; ++x)
		{
			const int u = (int)(((int64_t)x * 2 + 1) * src.w / (2 * w));
			memcpy(&out.rgba[((size_t)y * w + x) * 4], &src.rgba[((size_t)v * src.w + u) * 4], 4);
		}
	}
	return out;
}

// A sheet's side for the game's HUD scale (its 128 units of hudScale
// pixels) and the side at a size.
static const int kSHEET_UNITS = 128;
static inline int LookSide(float hud) { return std::isfinite(hud) && hud >= 0.25f && hud <= 8.0f ? (int)(kSHEET_UNITS * hud + 0.5f) : kSHEET_UNITS; }
static inline int SizedSide(float hud, int size) { return (LookSide(hud) * Percent(size) + 50) / 100; }
// One sampling pass from the original. Repeated changes never resample a
// previously resized image or average adjacent pixels.
static inline Picture Sized(const Picture &sheet, float hud, int size)
{
	return Nearest(sheet, SizedSide(hud, size), SizedSide(hud, size));
}

// The minigun's first frame (gminigun): ir_cann, U=V=32, W=H=32,
// TW=TH=128. Crop before scaling to avoid bleeding from adjacent frames.
static inline int MinigunSide(float hud, int size) { return (SizedSide(hud, size) + 2) / 4; }
static inline Picture Minigun(const Picture &sheet, float hud, int size)
{
	if(sheet.w <= 0 || sheet.w != sheet.h || sheet.w % 4 || sheet.rgba.size() != (size_t)sheet.w * sheet.h * 4) return Picture();
	Picture frame;
	frame.w = frame.h = sheet.w / 4;
	frame.srgb = sheet.srgb;
	frame.rgba.resize((size_t)frame.w * frame.h * 4);
	for(int y = 0; y < frame.h; ++y)
		memcpy(&frame.rgba[(size_t)y * frame.w * 4], &sheet.rgba[((size_t)(y + frame.h) * sheet.w + frame.w) * 4], (size_t)frame.w * 4);
	const int side = MinigunSide(hud, size);
	return Nearest(frame, side, side);
}

// The Minigun's Now / After on the page's SizePreview boxes
// (vrv_escape_crosshair.cfg, New-InstantPages.ps1: 660 x 110 at 50, 222 of
// the 760 x 373 page, two boxes 330 x 98 under 12 units of labels). The Esc
// menu draws every window menu-scaled, a unit MenuScale pixels (the client's
// height / 480 on a wide screen, 2.1979 at 1914 x 1055; HUD-scaled windows
// that much more again), so no unit is a whole number of pixels there. IFace
// draws a picture with nearest texels: the picture is the flight's
// (MinigunSide texels, one a pixel in flight) and its control the nearest
// whole units to as many pixels, within a unit of the flight's size and
// without smoothing.
static const int kBOXES_W = 660, kBOXES_H = 110, kBOXES_X = 50, kBOXES_Y = 222, kBOX_W = 330, kBOX_H = 98, kBOX_TOP = 12;
static const int kPAGE_W = 760, kPAGE_H = 373;
static inline double MenuScale(int w, int h) { return w > 0 && h > 0 ? (std::min)(w / 640.0, h / 480.0) : 1.0; }
struct Spot { int x = 0, y = 0, units = 0, texels = 0; };
// Box 0 (Now) or 1 (After): the reticle's top-left in menu units in the
// boxes, centred in its box.
static inline Spot PreviewSpot(int w, int h, float hud, int size, int box)
{
	Spot spot;
	spot.texels = MinigunSide(hud, size);
	spot.units = (std::max)(1, (int)std::floor(spot.texels / MenuScale(w, h) + 0.5));
	spot.x = box * kBOX_W + (kBOX_W - spot.units) / 2;
	spot.y = kBOX_TOP + (kBOX_H - spot.units) / 2;
	return spot;
}
// The mouse cursor after the colour (T-508): its first frame (the top-left
// quarter of the 4 x 4 sheet the game draws 32 units big) twice as big, in
// the After box's bottom-right corner, clear of the Minigun.
static const int kCURSOR_ZOOM = 2;
static inline Picture CursorFrame(const Picture &sheet)
{
	if(sheet.w <= 0 || sheet.w != sheet.h || sheet.w % 4 || sheet.rgba.size() != (size_t)sheet.w * sheet.h * 4) return Picture();
	Picture frame;
	frame.w = frame.h = sheet.w / 4;
	frame.srgb = sheet.srgb;
	frame.rgba.resize((size_t)frame.w * frame.h * 4);
	for(int y = 0; y < frame.h; ++y) memcpy(&frame.rgba[(size_t)y * frame.w * 4], &sheet.rgba[(size_t)y * sheet.w * 4], (size_t)frame.w * 4);
	return Nearest(frame, frame.w * kCURSOR_ZOOM, frame.h * kCURSOR_ZOOM);
}
static inline Spot CursorSpot(int w, int h, int texels)
{
	Spot spot;
	spot.texels = texels;
	spot.units = (std::min)(kBOX_H - 8, (std::max)(1, (int)std::floor(texels / MenuScale(w, h) + 0.5)));
	spot.x = 2 * kBOX_W - spot.units - 6;
	spot.y = kBOX_TOP + kBOX_H - spot.units - 4;
	return spot;
}

// The profile's VRV-crosshair.txt: the pack (Crosshair.h Text), its size,
// optional cursor size (T-996) and the colours (CrosshairColour.h, T-508).
static inline std::string SettingsText(int pack, int size, int cursorSize, const Tint (&tint)[kTINT_TARGETS])
{
	std::string text = Text(pack) + "size " + std::to_string(Percent(size)) + "\ncursorsize " + std::to_string(Percent(cursorSize)) + "\n";
	for(int t = 0; t < kTINT_TARGETS; ++t) text += TintLine(t, tint[t]);
	return text;
}
static inline std::string SettingsText(int pack, int size, const Tint (&tint)[kTINT_TARGETS])
{
	std::string text = Text(pack) + "size " + std::to_string(Percent(size)) + "\n";
	for(int t = 0; t < kTINT_TARGETS; ++t) text += TintLine(t, tint[t]);
	return text;
}
static inline std::string SettingsText(int pack, int size) { Tint plain[kTINT_TARGETS]; return SettingsText(pack, size, plain); }
static inline bool ParseSettings(const std::string &text, int &pack, int &size, int &cursorSize, Tint (&tint)[kTINT_TARGETS])
{
	size = kSIZE_OWN;
	cursorSize = kSIZE_OWN;
	for(int t = 0; t < kTINT_TARGETS; ++t) tint[t] = DefaultTint(t);
	if(!Parse(text, pack)) return false;
	const size_t at = text.find("\nsize ");
	if(at != std::string::npos)
	{
		int percent = 0;
		if(sscanf_s(text.c_str() + at, "\nsize %d", &percent) != 1 || percent < 25 || percent > 300 || percent % 25) return false;
		size = SizeOf(percent);
	}
	const size_t cat = text.find("\ncursorsize ");
	if(cat != std::string::npos)
	{
		int percent = 0;
		if(sscanf_s(text.c_str() + cat, "\ncursorsize %d", &percent) != 1 || percent < 25 || percent > 300 || percent % 25) return false;
		cursorSize = SizeOf(percent);
	}
	for(int t = 0; t < kTINT_TARGETS; ++t)
		if(!ParseTintLine(text, t, tint[t])) { for(int u = 0; u < kTINT_TARGETS; ++u) tint[u] = DefaultTint(u); return false; }
	return true;
}
static inline bool ParseSettings(const std::string &text, int &pack, int &size, Tint (&tint)[kTINT_TARGETS])
{
	int cursorSize = kSIZE_OWN;
	return ParseSettings(text, pack, size, cursorSize, tint);
}
static inline bool ParseSettings(const std::string &text, int &pack, int &size) { Tint tint[kTINT_TARGETS]; return ParseSettings(text, pack, size, tint); }

// A picture in its colour (CrosshairColour.h, T-508): the tint on its
// colours as the game shows them, the picture sRGB so that the game shows
// the tinted colours as they are. Plain, the picture as it was.
static inline void Colour(Picture &p, const Tint &t)
{
	if(Plain(t)) return;
	if(!p.srgb) ShownColours(p.rgba);
	ApplyTint(p.rgba, t);
	p.srgb = true;
}

// A DDS of a picture: DX10, R8G8B8A8 (UNORM or UNORM_SRGB as the picture's
// sheet was), one mip level: the game draws it one texel to a pixel.
static inline std::string PictureDds(const Picture &p)
{
	std::string bytes(148, '\0');
	const auto put = [&](size_t at, uint32_t value) { memcpy(&bytes[at], &value, 4); };
	memcpy(&bytes[0], "DDS ", 4);
	put(4, 124);
	put(8, 0x0000100F); // caps, height, width, pitch, pixel format
	put(12, (uint32_t)p.h);
	put(16, (uint32_t)p.w);
	put(20, (uint32_t)p.w * 4);
	put(28, 1);
	put(76, 32);
	put(80, 4); // FourCC
	memcpy(&bytes[84], "DX10", 4);
	put(108, 0x1000); // texture
	put(128, p.srgb ? 29 : 28); // DXGI_FORMAT_R8G8B8A8_UNORM(_SRGB)
	put(132, 3); // 2D
	put(140, 1); // one image
	bytes.append((const char *)p.rgba.data(), p.rgba.size());
	return bytes;
}

// The sprite table (interface\sprite.stb): 56 bytes a sprite, its name (32),
// its sheet's name (8), U V W H TW TH (16 bits each) and its flags. The
// reticles' sprites (kRETICLES' sheets) times the size; two of the game's
// ("dot", "sight") are not on a 4 unit grid and round to the nearest unit.
static const size_t kSPRITE_BYTES = 56;
static inline bool ReticleSprite(const char *record)
{
	char sheet[9] = {};
	memcpy(sheet, record + 32, 8);
	for(int r = 0; r < kRETICLE_COUNT; ++r)
		if(!strcmp(sheet, kRETICLES[r])) return true;
	return false;
}
static inline bool SizedSprites(const std::string &table, int size, std::string &out, int &changed)
{
	changed = 0;
	out = table;
	if(table.empty() || table.size() % kSPRITE_BYTES) return false;
	const int percent = Percent(size);
	for(size_t at = 0; at < out.size(); at += kSPRITE_BYTES)
	{
		if(!ReticleSprite(&out[at])) continue;
		for(int k = 0; k < 6; ++k)
		{
			uint16_t value = 0;
			memcpy(&value, &out[at + 40 + 2 * k], 2);
			const uint32_t sized = ((uint32_t)value * percent + 50) / 100;
			if(sized > 0xFFFF) return false;
			value = (uint16_t)sized;
			memcpy(&out[at + 40 + 2 * k], &value, 2);
		}
		++changed;
	}
	return changed > 0;
}

// What the profile's addon\VRV Crosshair holds (kMADE_FILE): the pack, size
// and reticles' colour VRV made there, for the page's Now: the game shows
// what was there as it started.
static const char *const kMADE_FILE = "vrv_crosshair_made.txt";
static const char *const kMADE_HEAD = "VRV-crosshair-made 1";
struct Made { std::string pack; int size = kSIZE_OWN; float hud = 0.0f; Tint tint; };
static inline std::string MadeText(const Made &m)
{
	char text[256];
	snprintf(text, sizeof(text), "%s\npack %s\nsize %d\nhud %.2f\n", kMADE_HEAD, m.pack.c_str(), Percent(m.size), m.hud);
	return text + TintLine(kTINT_RETICLES, m.tint);
}
// The sheets' side VRV made: resized or coloured sheets are made at the
// flight's size (Sized), the packs' and the game's own are 512.
static inline bool Resized(int size, const Tint &tint) { return size != kSIZE_OWN || !Plain(tint); }
static inline bool ParseMade(const std::string &text, Made &m)
{
	m = Made();
	if(text.substr(0, text.find('\n')) != kMADE_HEAD) return false;
	char pack[128] = "";
	int size = 0;
	float hud = 0.0f;
	const char *at = strstr(text.c_str(), "\npack ");
	if(!at || sscanf_s(at, "\npack %127s\nsize %d\nhud %f", pack, (unsigned)sizeof(pack), &size, &hud) != 3 ||
		PackOf(pack) < 0 || size < 25 || size > 300 || size % 25 || !std::isfinite(hud) || hud < 0.25f || hud > 8.0f) return false;
	Tint tint;
	if(!ParseTintLine(text, kTINT_RETICLES, tint)) return false;
	m.pack = pack;
	m.size = SizeOf(size);
	m.hud = hud;
	m.tint = tint;
	return true;
}

} }
