// Where the menu keys touch 2.0.185 (T-680; CLAUDE.md, "Интерфейс 2.0.185
// изнутри"). Every address is checked before anything is patched, so another
// build of the game only loses the keys. A test runs the same check over the
// recorded image.
#pragma once

namespace vrv { namespace menukeys {

typedef unsigned long Rva;

// Data.
const Rva kRVA_ROOT = 0xa8ee2dc;         // the desktop, IControl*
const Rva kRVA_MODAL = 0xa88b4c;         // weak references to a control, 12 bytes
const Rva kRVA_CAPTURE = 0xa89214;
const Rva kRVA_KEY_FOCUS = 0xa891bc;
const Rva kRVA_CURSOR_COUNT = 0xa8edf68; // above 0: there is a mouse cursor
const Rva kRVA_INPUT_TYPE = 0x6ac208;    // word, the type of an input event
const Rva kRVA_LEFT_BUTTON = 0x6ac1fc;   // int, the code of the left button
const Rva kRVA_UI_FLAGS = 0xa8194c;      // bit 0x800: the UI is scaled
const Rva kRVA_CURRENT_WORLD = 0x45d730;
const Rva kRVA_VIEW_MODES = 0xa87b730;   // int[3], 10 = Shift+F12 freeeye

// Code.
const Rva kRVA_POP_CALL = 0x314a3a;      // the event pump's loop: call pop
const Rva kRVA_POP = 0x314a4f;           // bool thiscall(Event *)
const Rva kRVA_PAINT_CALL = 0x3170db;    // after this the children are painted
const Rva kRVA_PAINT = 0x326f90;         // void thiscall(int), ret 4
const Rva kRVA_HIT_TEST = 0x31fdc7;      // IControl *thiscall(int x, int y, int depth)
const Rva kRVA_CLEAR_KEY_FOCUS = 0x3164bb;
const Rva kRVA_VAR_READ = 0x333966;      // int thiscall()
const Rva kRVA_VAR_SET = 0x333987;       // void thiscall(int)
const Rva kRVA_DRAW_RECT = 0x325e60;     // ECX rect, EDX texture, stack colours

// IControl.
const int kOFF_RECT = 0xe0;       // l, t, r, b in its own coordinates
const int kOFF_CLIENT = 0xd0;
const int kOFF_NAME = 0xfc;       // std::string
const int kOFF_FLAGS = 0x118;     // 0x10 active, 0x20 visible
const int kOFF_STYLE = 0x11c;     // 0x10 INERT
const int kOFF_X = 0x14c;
const int kOFF_Y = 0x150;
const int kOFF_PARENT = 0x154;
const int kOFF_CHILDREN = 0x17c;  // byte set, +4 head, +8 tail, +0xc count
const int kVT_DEACTIVATE = 0x38;
const int kVT_HANDLE_EVENT = 0x3c;
const int kVT_SET_VALUE = 0x44;
// ICListBox.
const int kLIST_STYLE = 0x2bc;    // bit 2 NOSELECTION
const int kLIST_TOP = 0x3e0, kLIST_ROWS = 0x3f0, kLIST_SELECTED = 0x400;
// ICSlider.
const int kSLIDER_VALUE = 0x2dc, kSLIDER_LOW = 0x2e0, kSLIDER_RANGE = 0x2e8, kSLIDER_STEP = 0x2f0;
// ICCheckList.
const int kCHECK_ROW_HEIGHT = 0x3b0, kCHECK_TOP = 0x3dc, kCHECK_ROWS = 0x3ec;

const int kFLAG_ON = 0x30;
const int kSTYLE_INERT = 0x10;
const int kLIST_NO_SELECTION = 2;

// What a player can press, by the class's vtable. Everything else with
// children is only walked through; the rest of the class list (windows, labels,
// gauges, timers, viewers) takes no key and no click of its own.
struct ClassSite { Rva vtable, handler; int kind; };
const ClassSite kCLASSES[] = {
	{ 0x41af74, 0x322f30, 0 }, // ICButton
	{ 0x41b8e8, 0x322f30, 0 }, // ICSystemButton
	{ 0x41a45c, 0x317360, 1 }, // ICListBox
	{ 0x41b5c0, 0x327776, 2 }, // ICSlider
	{ 0x41b788, 0x328f9e, 3 }, // ICEdit
	{ 0x41aff8, 0x323505, 4 }, // ICCheckList
};

struct CodeSite { Rva rva; const char *bytes; };
const CodeSite kCODE[] = {
	{ kRVA_POP,             "56 8b 35 ?? ?? ?? ?? 57 6a 00" },
	{ kRVA_PAINT,           "55 8b ec" },
	{ kRVA_HIT_TEST,        "55 8b ec 83 ec 14 a1 ?? ?? ?? ?? 33 c5 89 45 fc" },
	{ kRVA_CLEAR_KEY_FOCUS, "56 b9 ?? ?? ?? ?? e8 f3 0a d0 ff 33 f6 84 c0 74 1e" },
	{ kRVA_VAR_READ,        "56 8b f1 e8 ce f9 ff ff 8d 4e 04 e8 43 36 ce ff" },
	{ kRVA_VAR_SET,         "55 8b ec 56 8b f1 e8 aa f9 ff ff 8d 4e 04 e8 1f 36 ce ff" },
	{ kRVA_DRAW_RECT,       "53 8b dc 51 51 83 e4 f0 83 c4 04 55 8b 6b 04" },
	{ 0x322f30,             "55 8b ec 83 e4 f8 83 ec 0c 53 56 8b 75 08 8b d9" },
	{ 0x317360,             "55 8b ec 83 ec 10 33 d2 42 53 56 57 8b f9 8b 4d 08" },
	{ 0x327776,             "55 8b ec 83 e4 f8 83 ec 10 56 8b 75 08 57 8b f9" },
	{ 0x328f9e,             "55 8b ec 83 e4 f8 83 ec 1c a1 ?? ?? ?? ?? 33 c4" },
	{ 0x323505,             "55 8b ec 83 ec 0c 53 8b d9 8b 4d 08 0f b7 01" },
};

inline int HexDigit(char c)
{
	if(c >= '0' && c <= '9') return c - '0';
	if(c >= 'a' && c <= 'f') return c - 'a' + 10;
	return -1;
}

inline bool BytesMatch(const unsigned char *at, const char *pattern)
{
	for(const char *p = pattern; *p;)
	{
		if(*p == ' ') { ++p; continue; }
		if(p[0] != '?')
		{
			const int high = HexDigit(p[0]), low = HexDigit(p[1]);
			if(high < 0 || low < 0 || *at != (unsigned char)(high * 16 + low)) return false;
		}
		p += 2;
		++at;
	}
	return true;
}

inline unsigned ReadU32(const unsigned char *at)
{
	return (unsigned)at[0] | ((unsigned)at[1] << 8) | ((unsigned)at[2] << 16) | ((unsigned)at[3] << 24);
}

// The E8 at site calls target?
inline bool CallsTo(const unsigned char *image, Rva site, Rva target)
{
	const unsigned char *call = image + site;
	return call[0] == 0xe8 && site + 5 + ReadU32(call + 1) == target;
}

// image: the loaded exe's bytes at their RVAs. base: what absolute addresses in
// them count from. Returns 0 if all is as expected, else the failing RVA.
inline Rva CheckSites(const unsigned char *image, unsigned base)
{
	if(!CallsTo(image, kRVA_POP_CALL, kRVA_POP)) return kRVA_POP_CALL;
	if(!CallsTo(image, kRVA_PAINT_CALL, kRVA_PAINT)) return kRVA_PAINT_CALL;
	// The pump tests AL right after, and the paint call's argument is pushed before.
	if(!BytesMatch(image + kRVA_POP_CALL + 5, "84 c0 75 c9")) return kRVA_POP_CALL + 5;
	if(!BytesMatch(image + kRVA_PAINT_CALL - 1, "51")) return kRVA_PAINT_CALL - 1;
	for(const CodeSite &site : kCODE) if(!BytesMatch(image + site.rva, site.bytes)) return site.rva;
	for(const ClassSite &c : kCLASSES)
		if(ReadU32(image + c.vtable + kVT_HANDLE_EVENT) - base != c.handler) return c.vtable;
	return 0;
}

} }
