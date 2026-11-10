// The load bar of 2.0.185 as VRV shows it (T-800): one strip along the bottom
// edge of the screen, in the player's HUD colour, every text on it from the left.
// The engine's own (LoadBar draw 0x1a5cc6) is a 256-unit box at the top left with
// its texts under each other. This file is the addresses, the placing and the
// colours, pure and tested; the engine's side is LoadBar.cpp.
#pragma once
#include <cstring>
#include "MenuKeysSites.h"

namespace vrv { namespace loadbar {

typedef unsigned long Rva;

// Code. The draw makes two rectangles and up to three texts; each of the five
// calls is redirected.
const Rva kRVA_DRAW = 0x1a5cc6;
const Rva kRVA_DONE_CALL = 0x1a5f07;      // the done part, 0xff003f7f
const Rva kRVA_REST_CALL = 0x1a5fd5;      // what is left, 0xff00003f
const Rva kRVA_TEXT_CALLS[3] = { 0x1a6043, 0x1a60bb, 0x1a6132 }; // the stage, who is waited on, Press Esc
const Rva kRVA_RECT = 0x280429;           // XMM2 x0, XMM3 y0; stack: colour, x1, y1; the caller pops
const Rva kRVA_TEXT = 0x31a987;           // thiscall(font; x, y, wchar_t *, count, colour), ret 0x14
const Rva kRVA_TEXT_RET = 0x31ad52;
// Data, each named by the draw itself.
const Rva kRVA_NOW = 0x4a9f30;            // int, steps done
const Rva kRVA_TOTAL = 0x4a9f34;          // int, steps in all
const Rva kRVA_SCALE = 0x45d770;          // float, pixels a unit (2.0)
const Rva kRVA_FONT = 0x4aa0b8;           // the bar's font
const Rva kRVA_SCREEN = 0x5fc270;         // int left, top, right, bottom
struct DataSite { Rva operand, data; };
const DataSite kDATA[] = { { 0x1a5d30, kRVA_NOW }, { 0x1a5d38, kRVA_TOTAL }, { 0x1a5e37, kRVA_SCALE }, { 0x1a6018, kRVA_FONT } };

// The font (EngineFontSwap.h): the draw adds a glyph's left offset and its advance.
const int kFONT_HEIGHT = 0;       // int
const int kFONT_LEFT = 0xc;       // signed char[256]
const int kFONT_ROWS = 0x420;     // 256 rows of 40 bytes
const int kFONT_ROW = 0x28;
const int kROW_ADVANCE = 4;       // float
const int kFONT_BYTES = kFONT_ROWS + 256 * kFONT_ROW;

const unsigned kSTOCK = 0xff003f7f; // the game's bar

// In units of the engine's scale.
const float kHEIGHT = 13.0f;      // the strip (the game's box is 12)
const float kTEXT_HEIGHT = 12.0f; // a line of the bar's font when its height cannot be read
const float kGAP = 4.0f;          // from the screen's edge to the first text
const float kBETWEEN = 10.0f;     // between two texts

inline menukeys::Rva CheckSites(const unsigned char *image, unsigned base)
{
	using menukeys::BytesMatch; using menukeys::CallsTo; using menukeys::ReadU32;
	if(!BytesMatch(image + kRVA_DRAW, "55 8b ec 83 e4 f8 83 ec 28 a1")) return kRVA_DRAW;
	// push colour; call rect; and the caller pops after.
	if(!BytesMatch(image + kRVA_DONE_CALL - 5, "68 7f 3f 00 ff e8") || !CallsTo(image, kRVA_DONE_CALL, kRVA_RECT) ||
	   !BytesMatch(image + kRVA_DONE_CALL + 5, "f3 0f 10 05 ?? ?? ?? ?? 83 c4 04")) return kRVA_DONE_CALL;
	if(!BytesMatch(image + kRVA_REST_CALL - 5, "68 3f 00 00 ff e8") || !CallsTo(image, kRVA_REST_CALL, kRVA_RECT) ||
	   !BytesMatch(image + kRVA_REST_CALL + 5, "b9 ?? ?? ?? ?? 83 c4 0c")) return kRVA_REST_CALL;
	// push text; push y; push x; call text.
	for(const Rva call : kRVA_TEXT_CALLS)
		if(!BytesMatch(image + call - 1, "50 e8") || !CallsTo(image, call, kRVA_TEXT)) return call;
	if(!BytesMatch(image + kRVA_RECT, "55 8b ec 83 ec 10 53 56 57 6a 00 8d 45 fc f3 0f 11 5d f4")) return kRVA_RECT;
	if(!BytesMatch(image + kRVA_TEXT, "55 8b ec 83 ec 28 53 56 8b f1 8b 4d 14")) return kRVA_TEXT;
	if(!BytesMatch(image + kRVA_TEXT_RET, "c2 14 00")) return kRVA_TEXT_RET;
	for(const DataSite &site : kDATA) if(ReadU32(image + site.operand) - base != site.data) return site.operand;
	return 0;
}

inline int Round(float v) { return static_cast<int>(v + 0.5f); }
inline float SaneScale(float scale) { return scale >= 0.5f && scale <= 16.0f ? scale : 2.0f; }
inline bool SaneScreen(int l, int t, int r, int b)
{
	return r - l >= 320 && r - l <= 16384 && b - t >= 200 && b - t <= 16384;
}
// A line of the bar's font, in pixels.
inline int TextHeight(float scale, int fontHeight)
{
	return fontHeight > 0 && fontHeight <= 96 ? fontHeight : Round(SaneScale(scale) * kTEXT_HEIGHT);
}

// The strip: the whole width, on the bottom edge. split: where the done part ends.
struct Bar { int l, t, r, b, split; };
inline Bar Place(int l, int t, int r, int b, float scale, int fontHeight, int now, int total)
{
	scale = SaneScale(scale);
	int height = Round(scale * kHEIGHT);
	if(fontHeight > 0 && fontHeight <= 96 && height < fontHeight + 2) height = fontHeight + 2;
	if(height > (b - t) / 4) height = (b - t) / 4;
	double part = total > 0 ? static_cast<double>(now) / total : 0.0;
	if(!(part > 0.0)) part = 0.0;
	if(part > 1.0) part = 1.0;
	return { l, b - height, r, b, l + static_cast<int>((r - l) * part + 0.5) };
}

// A text's width as the engine's draw advances over it: each glyph's left
// offset (never below 0 for the first) and its advance; a character above 255
// is drawn as '#'. The pairs' kerning is left out.
inline int Width(const unsigned char *font, const wchar_t *text, int count)
{
	float width = 0.0f;
	for(int i = 0; i < count && text[i]; ++i)
	{
		const unsigned c = text[i] < 0x100 ? text[i] : '#';
		int left = static_cast<signed char>(font[kFONT_LEFT + c]);
		if(!i && left < 0) left = 0;
		float advance = 0.0f;
		memcpy(&advance, font + kFONT_ROWS + c * kFONT_ROW + kROW_ADVANCE, sizeof(advance));
		if(!(advance >= 0.0f && advance <= 256.0f)) advance = 0.0f;
		width += static_cast<float>(left) + advance;
	}
	return static_cast<int>(width + 0.999f);
}

// Where the next text starts. line 0 is the strip; a text that does not fit
// after the one before it starts a line above, so nothing is cut off.
struct Cursor { int x, line; };
struct Spot { int x, y; bool newLine; };
inline Cursor Start(const Bar &bar, float scale) { return { bar.l + Round(SaneScale(scale) * kGAP), 0 }; }
inline Spot Next(Cursor &cursor, const Bar &bar, float scale, int width, int fontHeight)
{
	scale = SaneScale(scale);
	const int gap = Round(scale * kGAP), height = bar.b - bar.t;
	Spot spot = {};
	if(cursor.x > bar.l + gap && cursor.x + width > bar.r - gap)
	{
		++cursor.line;
		cursor.x = bar.l + gap;
		spot.newLine = true;
	}
	spot.x = cursor.x;
	spot.y = bar.t - cursor.line * height + (height - TextHeight(scale, fontHeight)) / 2;
	cursor.x += width + Round(scale * kBETWEEN);
	return spot;
}

// The done part's colour: the player's, held where the bar's white text with its
// black shadow reads on it and where it still differs from black.
inline unsigned Done(unsigned colour)
{
	int c[3] = { static_cast<int>((colour >> 16) & 0xff), static_cast<int>((colour >> 8) & 0xff), static_cast<int>(colour & 0xff) };
	const int kLOW = 72, kHIGH = 140;
	const int peak = c[0] > c[1] ? (c[0] > c[2] ? c[0] : c[2]) : (c[1] > c[2] ? c[1] : c[2]);
	if(!peak) c[0] = c[1] = c[2] = kLOW;
	else if(peak < kLOW) for(int &v : c) v = v * kLOW / peak;
	const int luma = (299 * c[0] + 587 * c[1] + 114 * c[2]) / 1000;
	if(luma > kHIGH) for(int &v : c) v = v * kHIGH / luma;
	return 0xff000000u | (static_cast<unsigned>(c[0]) << 16) | (static_cast<unsigned>(c[1]) << 8) | static_cast<unsigned>(c[2]);
}
// What is left to load: the same colour, dark.
inline unsigned Rest(unsigned done)
{
	const unsigned r = ((done >> 16) & 0xff) * 35 / 100, g = ((done >> 8) & 0xff) * 35 / 100, b = (done & 0xff) * 35 / 100;
	return 0xff000000u | (r << 16) | (g << 8) | b;
}

} }
