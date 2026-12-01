// The load bar (T-800): LoadBar.cpp's thunks called as the engine calls its
// rectangle and its text, against an image laid out as the engine's; the
// placing and the colours; the code sites against the recorded 2.0.185 image.
// The fixture has no profile: the animation's diagnostics go nowhere.
inline void VrvLog(const char*, ...) {}

#include "../../src/shared/LoadBar.cpp"
#include "../../src/shared/LoadingAnimation.cpp"
#include <cstdio>
#include <string>
#include <vector>

using namespace vrv::loadbar;

static int g_Failed = 0, g_Checks = 0;
#define CHECK(x) do { ++g_Checks; if(!(x)) { printf("FAIL line %d: %s\n", __LINE__, #x); ++g_Failed; } } while(0)

// ---- The engine's two functions, as the engine has them ---------------------

struct RectCall { float x0, y0, x1, y1; unsigned colour; };
static std::vector<RectCall> g_Rects;
static void __cdecl NoteRect(float x0, float y0, unsigned colour, float x1, float y1) { g_Rects.push_back({ x0, y0, x1, y1, colour }); }
// XMM2 x0, XMM3 y0; stack: colour, x1, y1; the caller pops. It leaves no
// register as it was, as the engine's may.
static __declspec(naked) void FakeRect()
{
	__asm {
		push dword ptr [esp + 0xc]
		push dword ptr [esp + 0xc]
		push dword ptr [esp + 0xc]
		sub esp, 8
		movss dword ptr [esp], xmm2
		movss dword ptr [esp + 4], xmm3
		call NoteRect
		add esp, 0x14
		xorps xmm0, xmm0
		xorps xmm2, xmm2
		xorps xmm3, xmm3
		xor eax, eax
		xor ecx, ecx
		xor edx, edx
		ret
	}
}

struct TextCall { void *font; int x, y; std::wstring text; int count; unsigned colour; };
static std::vector<TextCall> g_Texts;
static void __fastcall FakeText(void *font, void *, int x, int y, const wchar_t *text, int count, unsigned colour)
{
	g_Texts.push_back({ font, x, y, std::wstring(text, text + count), count, colour });
}

// ---- The image ---------------------------------------------------------------

static unsigned char *g_Fake = nullptr;
static unsigned char g_Font[kFONT_BYTES];
template<typename T> static void Put(Rva rva, T value) { memcpy(g_Fake + rva, &value, sizeof(value)); }

static void Screen(int l, int t, int r, int b, float scale, int now, int total)
{
	Put<int>(kRVA_SCREEN, l); Put<int>(kRVA_SCREEN + 4, t); Put<int>(kRVA_SCREEN + 8, r); Put<int>(kRVA_SCREEN + 12, b);
	Put<float>(kRVA_SCALE, scale);
	Put<int>(kRVA_NOW, now); Put<int>(kRVA_TOTAL, total);
	Put<unsigned char *>(kRVA_FONT, g_Font);
}

static unsigned g_Player = 0;
static int g_Asked = 0;
static unsigned PlayerColour() { ++g_Asked; return g_Player; }

static void Reset()
{
	g_Rects.clear(); g_Texts.clear();
	g_Off = false; g_Placed = false; g_Rest = 0; g_LastDraw = 0; g_LastNow = 0;
	g_Image = g_Fake; g_Rect = &FakeRect; g_Text = &FakeText; g_Colour = &PlayerColour;
	g_Player = 0; g_Asked = 0;
	memset(g_Font, 0, sizeof(g_Font));
	const int height = 20;
	memcpy(g_Font + kFONT_HEIGHT, &height, sizeof(height));
	for(int c = 0; c < 256; ++c)
	{
		const float advance = 10.0f;
		memcpy(g_Font + kFONT_ROWS + c * kFONT_ROW + kROW_ADVANCE, &advance, sizeof(advance));
	}
}

// The engine's call of its rectangle: every register it holds must come back
// from a redirected call as the thunk got it, the stack as it was.
struct Kept { unsigned ebx, esi, edi, ecx, edx, esp; float xmm1, xmm5; };
static Kept CallRect(void *thunk, float x0, float y0, float x1, float y1, unsigned colour)
{
	Kept kept = {};
	unsigned before = 0, after = 0, ebx_ = 0, esi_ = 0, edi_ = 0, ecx_ = 0, edx_ = 0;
	float one = 1.5f, five = 5.5f, got1 = 0, got5 = 0;
	__asm {
		push ebx
		push esi
		push edi
		mov ebx, 0x0b0b0b0b
		mov esi, 0x51515151
		mov edi, 0x0d1d1d1d
		mov ecx, 0x0c0c0c0c
		mov edx, 0x0d0d0d0d
		movss xmm1, one
		movss xmm5, five
		movss xmm2, x0
		movss xmm3, y0
		mov before, esp
		push y1
		push x1
		push colour
		mov eax, thunk
		call eax
		add esp, 0xc
		mov after, esp
		mov ebx_, ebx
		mov esi_, esi
		mov edi_, edi
		mov ecx_, ecx
		mov edx_, edx
		movss got1, xmm1
		movss got5, xmm5
		pop edi
		pop esi
		pop ebx
	}
	kept.ebx = ebx_; kept.esi = esi_; kept.edi = edi_; kept.ecx = ecx_; kept.edx = edx_;
	kept.esp = after - before; kept.xmm1 = got1; kept.xmm5 = got5;
	return kept;
}

static unsigned CallText(void *thunk, void *font, int x, int y, const wchar_t *text, int count, unsigned colour)
{
	unsigned before = 0, after = 0;
	__asm {
		mov before, esp
		push colour
		push count
		push text
		push y
		push x
		mov ecx, font
		mov eax, thunk
		call eax
		mov after, esp
	}
	return after - before; // 0: the callee pops
}

static bool Near(float a, float b) { return a - b < 0.01f && b - a < 0.01f; }

// ---- Tests -------------------------------------------------------------------

static void TestRules()
{
	// 1920x1080 at the game's scale 2: 26 px on the bottom edge, the whole width.
	Bar bar = Place(0, 0, 1920, 1080, 2.0f, 20, 30, 120);
	CHECK(bar.l == 0 && bar.r == 1920 && bar.b == 1080 && bar.t == 1054 && bar.split == 480);
	// A font taller than the strip makes the strip taller.
	CHECK(Place(0, 0, 1920, 1080, 2.0f, 40, 0, 1).t == 1080 - 42);
	// Nothing known of the progress, or more than all of it.
	CHECK(Place(0, 0, 1920, 1080, 2.0f, 20, 5, 0).split == 0);
	CHECK(Place(0, 0, 1920, 1080, 2.0f, 20, -3, 10).split == 0);
	CHECK(Place(0, 0, 1920, 1080, 2.0f, 20, 50, 10).split == 1920);
	// A window that does not start at 0, another scale, a scale that is no number.
	bar = Place(3, 22, 1917, 1077, 1.0f, 12, 1, 2);
	CHECK(bar.l == 3 && bar.r == 1917 && bar.b == 1077 && bar.t == 1077 - 14 && bar.split == 3 + 957);
	CHECK(Place(0, 0, 1920, 1080, 0.0f, 0, 0, 1).t == 1054);
	CHECK(!SaneScreen(0, 0, 0, 0) && !SaneScreen(0, 0, 100, 100) && SaneScreen(0, 0, 640, 480) && !SaneScreen(0, 0, 100000, 480));

	// The width: left offset and advance a glyph; the first's offset never below 0.
	unsigned char font[kFONT_BYTES] = {};
	for(int c = 0; c < 256; ++c) { const float a = 7.25f; memcpy(font + kFONT_ROWS + c * kFONT_ROW + kROW_ADVANCE, &a, 4); }
	font[kFONT_LEFT + 'A'] = static_cast<unsigned char>(-2);
	font[kFONT_LEFT + 'b'] = 1;
	CHECK(Width(font, L"A", 1) == 8);                  // 7.25, the offset held at 0
	CHECK(Width(font, L"bA", 2) == 14);                // 1 + 7.25 - 2 + 7.25 = 13.5
	CHECK(Width(font, L"xxxx", 4) == 29);
	CHECK(Width(font, L"xxxx", 2) == 15);
	CHECK(Width(font, L"x\0xx", 4) == 8);              // ends at the text's end
	CHECK(Width(font, L"\x416\x434", 2) == Width(font, L"##", 2)); // drawn as '#'
	const float bad = -1.0e30f;
	memcpy(font + kFONT_ROWS + 'q' * kFONT_ROW + kROW_ADVANCE, &bad, 4);
	CHECK(Width(font, L"q", 1) == 0);

	// Texts from the left, one after another, then a line above.
	bar = Place(0, 0, 1920, 1080, 2.0f, 20, 0, 1);
	Cursor cursor = Start(bar, 2.0f);
	CHECK(cursor.x == 8 && cursor.line == 0);
	Spot spot = Next(cursor, bar, 2.0f, 300, 20);
	CHECK(spot.x == 8 && spot.y == 1054 + 3 && !spot.newLine);
	spot = Next(cursor, bar, 2.0f, 500, 20);
	CHECK(spot.x == 8 + 300 + 20 && spot.y == 1057 && !spot.newLine);
	spot = Next(cursor, bar, 2.0f, 1200, 20);              // 848 + 1200 > 1912
	CHECK(spot.newLine && spot.x == 8 && spot.y == 1057 - 26 && cursor.line == 1);
	// The first text of a line stays on it however long it is.
	cursor = Start(bar, 2.0f);
	spot = Next(cursor, bar, 2.0f, 5000, 20);
	CHECK(!spot.newLine && spot.x == 8 && cursor.line == 0);
	spot = Next(cursor, bar, 2.0f, 10, 20);
	CHECK(spot.newLine && cursor.line == 1);

	// The colours: the game's blue as it is; black, white and a dim one held readable.
	CHECK(Done(kSTOCK) == 0xff003f7f);
	CHECK(Rest(0xff003f7f) == 0xff00162c);
	CHECK(Done(0xff000000) == 0xff484848);
	CHECK(Done(0x00100804) == 0xff482412);                // alpha always full, the hue kept
	const unsigned white = Done(0xffffffff);
	CHECK(white == 0xff8c8c8c);
	const unsigned yellow = Done(0xffffff00);
	CHECK(((yellow >> 16) & 0xff) == ((yellow >> 8) & 0xff) && (yellow & 0xff) == 0);
	CHECK((299 * ((yellow >> 16) & 0xff) + 587 * ((yellow >> 8) & 0xff)) / 1000 <= 140);
	for(unsigned colour : { 0xffff0000u, 0xff00ff00u, 0xff0000ffu, 0xffb49a3cu, 0xff00d5ffu })
	{
		const unsigned done = Done(colour), rest = Rest(done);
		const int luma = (299 * ((done >> 16) & 0xff) + 587 * ((done >> 8) & 0xff) + 114 * (done & 0xff)) / 1000;
		CHECK(luma <= 140 && (done >> 24) == 0xff && (rest >> 24) == 0xff && rest != done);
	}
}

static void TestBar()
{
	Reset();
	Screen(0, 0, 1920, 1080, 2.0f, 30, 120);
	// The game's own two rectangles, as it passes them.
	Kept kept = CallRect(&DoneThunk, 20.0f, 20.0f, 148.0f, 44.0f, 0xff003f7f);
	CHECK(kept.esp == 0 && kept.ebx == 0x0b0b0b0b && kept.esi == 0x51515151 && kept.edi == 0x0d1d1d1d);
	CHECK(kept.ecx == 0x0c0c0c0c && kept.edx == 0x0d0d0d0d && kept.xmm1 == 1.5f && kept.xmm5 == 5.5f);
	CHECK(g_Rects.size() == 1 && g_Asked == 1);
	if(g_Rects.size() == 1)
	{
		const RectCall &r = g_Rects[0];
		CHECK(Near(r.x0, 0) && Near(r.y0, 1054) && Near(r.x1, 480) && Near(r.y1, 1080) && r.colour == 0xff003f7f);
	}
	kept = CallRect(&RestThunk, 148.0f, 20.0f, 532.0f, 44.0f, 0xff00003f);
	CHECK(kept.esp == 0 && kept.ebx == 0x0b0b0b0b && kept.ecx == 0x0c0c0c0c && kept.xmm5 == 5.5f);
	CHECK(g_Rects.size() == 2);
	if(g_Rects.size() == 2)
	{
		const RectCall &r = g_Rects[1];
		CHECK(Near(r.x0, 480) && Near(r.y0, 1054) && Near(r.x1, 1920) && Near(r.y1, 1080) && r.colour == 0xff00162c);
	}
	// Its three texts: on the strip, from the left, the text and colour its own.
	const wchar_t *stage = L"Loading Mission DLL", *waiting = L"Waiting on: Player 2", *escape = L"Press Escape to abort";
	CHECK(CallText(&TextThunk, g_Font, 24, 20, stage, 19, 0xffffffff) == 0);
	CHECK(CallText(&TextThunk, g_Font, 24, 48, waiting, 20, 0xffffffff) == 0);
	CHECK(CallText(&TextThunk, g_Font, 24, 76, escape, 21, 0xffffffff) == 0);
	CHECK(g_Texts.size() == 3 && g_Rects.size() == 2);
	if(g_Texts.size() == 3)
	{
		CHECK(g_Texts[0].font == g_Font && g_Texts[0].x == 8 && g_Texts[0].y == 1057 && g_Texts[0].text == stage && g_Texts[0].count == 19 && g_Texts[0].colour == 0xffffffff);
		CHECK(g_Texts[1].x == 8 + 190 + 20 && g_Texts[1].y == 1057 && g_Texts[1].text == waiting);
		CHECK(g_Texts[2].x == 218 + 200 + 20 && g_Texts[2].y == 1057 && g_Texts[2].text == escape);
	}

	// The next frame starts from the left again; the colour is not asked again.
	CallRect(&DoneThunk, 20.0f, 20.0f, 148.0f, 44.0f, 0xff003f7f);
	CallText(&TextThunk, g_Font, 24, 20, stage, 19, 0xffffffff);
	CHECK(g_Asked == 1 && g_Texts.size() == 4 && g_Texts.back().x == 8);

	// A narrow window: the text that does not fit gets a line above, on a strip of its own.
	Reset();
	Screen(0, 0, 400, 300, 2.0f, 1, 4);
	CallRect(&DoneThunk, 20.0f, 20.0f, 148.0f, 44.0f, 0xff003f7f);
	CallRect(&RestThunk, 148.0f, 20.0f, 532.0f, 44.0f, 0xff00003f);
	CallText(&TextThunk, g_Font, 24, 20, stage, 19, 0xffffffff);     // 190 wide
	CallText(&TextThunk, g_Font, 24, 48, waiting, 20, 0xffffffff);   // 218 + 200 > 392
	CHECK(g_Texts.size() == 2 && g_Rects.size() == 3);
	if(g_Texts.size() == 2 && g_Rects.size() == 3)
	{
		CHECK(g_Texts[1].x == 8 && g_Texts[1].y == 300 - 26 - 26 + 3);
		const RectCall &r = g_Rects[2];
		CHECK(Near(r.x0, 0) && Near(r.y0, 248) && Near(r.x1, 400) && Near(r.y1, 274) && r.colour == 0xff00162c);
	}

	// Nothing done yet: no done part, the rest over the whole width.
	Reset();
	Screen(0, 0, 1920, 1080, 2.0f, 0, 120);
	CallRect(&DoneThunk, 20.0f, 20.0f, 20.0f, 44.0f, 0xff003f7f);
	CallRect(&RestThunk, 20.0f, 20.0f, 532.0f, 44.0f, 0xff00003f);
	CHECK(g_Rects.size() == 1 && Near(g_Rects[0].x0, 0) && Near(g_Rects[0].x1, 1920));
}

static void TestColour()
{
	// The player's colour is asked at a load's start: the first frame, a count
	// that went back, a second without a draw.
	Reset();
	Screen(0, 0, 1920, 1080, 2.0f, 60, 120);
	g_Player = 0xffb48c28;
	CallRect(&DoneThunk, 20.0f, 20.0f, 148.0f, 44.0f, 0xff003f7f);
	CHECK(g_Asked == 1 && g_Rects.back().colour == Done(0xffb48c28));
	CallRect(&RestThunk, 148.0f, 20.0f, 532.0f, 44.0f, 0xff00003f);
	CHECK(g_Rects.back().colour == Rest(Done(0xffb48c28)));
	g_Player = 0xff00ff00;
	Put<int>(kRVA_NOW, 80);
	CallRect(&DoneThunk, 20.0f, 20.0f, 148.0f, 44.0f, 0xff003f7f);
	CHECK(g_Asked == 1 && g_Rects.back().colour == Done(0xffb48c28));
	Put<int>(kRVA_NOW, 2);
	CallRect(&DoneThunk, 20.0f, 20.0f, 148.0f, 44.0f, 0xff003f7f);
	CHECK(g_Asked == 2 && g_Rects.back().colour == Done(0xff00ff00));
	g_Player = 0;                       // the game's own
	g_LastDraw = GetTickCount() - 5000;
	CallRect(&DoneThunk, 20.0f, 20.0f, 148.0f, 44.0f, 0xff003f7f);
	CHECK(g_Asked == 3 && g_Rects.back().colour == 0xff003f7f);
	g_Colour = nullptr;
	g_LastDraw = GetTickCount() - 5000;
	CallRect(&DoneThunk, 20.0f, 20.0f, 148.0f, 44.0f, 0xff003f7f);
	CHECK(g_Rects.back().colour == 0xff003f7f);
}

static void TestOwnBar()
{
	// A screen that is no screen: the game's own bar, with what the game passed.
	Reset();
	Screen(0, 0, 0, 0, 2.0f, 30, 120);
	Kept kept = CallRect(&DoneThunk, 20.0f, 21.0f, 148.0f, 44.0f, 0xff003f7f);
	CHECK(kept.esp == 0 && kept.ebx == 0x0b0b0b0b && kept.esi == 0x51515151 && kept.edi == 0x0d1d1d1d);
	CallRect(&RestThunk, 148.0f, 21.0f, 532.0f, 44.0f, 0xff00003f);
	CHECK(CallText(&TextThunk, g_Font, 24, 20, L"Loading", 7, 0xffffffff) == 0);
	CHECK(g_Rects.size() == 2 && g_Texts.size() == 1 && !g_Off);
	if(g_Rects.size() == 2 && g_Texts.size() == 1)
	{
		CHECK(Near(g_Rects[0].x0, 20) && Near(g_Rects[0].y0, 21) && Near(g_Rects[0].x1, 148) && Near(g_Rects[0].y1, 44) && g_Rects[0].colour == 0xff003f7f);
		CHECK(Near(g_Rects[1].x0, 148) && Near(g_Rects[1].y0, 21) && Near(g_Rects[1].x1, 532) && g_Rects[1].colour == 0xff00003f);
		CHECK(g_Texts[0].x == 24 && g_Texts[0].y == 20 && g_Texts[0].text == L"Loading");
	}

	// A font or a text that cannot be read: that text where the game put it.
	Reset();
	Screen(0, 0, 1920, 1080, 2.0f, 30, 120);
	CallRect(&DoneThunk, 20.0f, 20.0f, 148.0f, 44.0f, 0xff003f7f);
	CHECK(CallText(&TextThunk, g_Font, 24, 20, L"", 0, 0xffffffff) == 0);
	CHECK(g_Texts.size() == 1 && g_Texts[0].x == 24 && g_Texts[0].y == 20 && !g_Off);
	CHECK(CallText(&TextThunk, g_Font, 24, 20, L"Loading", 7, 0xffffffff) == 0);
	CHECK(g_Texts.size() == 2 && g_Texts[1].x == 8); // the empty one took no room

	// A fault while placing: off, the game's own bar from then on.
	Reset();
	Screen(0, 0, 1920, 1080, 2.0f, 30, 120);
	g_Image = reinterpret_cast<unsigned char *>(static_cast<uintptr_t>(0x1000) - kRVA_SCREEN); // nothing to read there
	CallRect(&DoneThunk, 20.0f, 21.0f, 148.0f, 44.0f, 0xff003f7f);
	CHECK(g_Off && g_Rects.size() == 1 && Near(g_Rects[0].x0, 20) && Near(g_Rects[0].y0, 21) && g_Rects[0].colour == 0xff003f7f);
	g_Image = g_Fake;
	CallRect(&RestThunk, 148.0f, 21.0f, 532.0f, 44.0f, 0xff00003f);
	CallText(&TextThunk, g_Font, 24, 20, L"Loading", 7, 0xffffffff);
	CHECK(g_Rects.size() == 2 && Near(g_Rects[1].x0, 148) && g_Texts.size() == 1 && g_Texts[0].x == 24);
	CallRect(&DoneThunk, 20.0f, 21.0f, 148.0f, 44.0f, 0xff003f7f);
	CHECK(g_Rects.size() == 3 && Near(g_Rects[2].x0, 20));

	// This program is not the game: nothing is installed.
	g_Image = nullptr;
	CHECK(std::string(Install(GetModuleHandleW(nullptr), nullptr)).find("another build") != std::string::npos);
	CHECK(!g_Image);
}

static std::vector<unsigned char> MapImage(const char *path, unsigned &base)
{
	std::vector<unsigned char> file;
	FILE *in = nullptr;
	if(fopen_s(&in, path, "rb") || !in) return file;
	fseek(in, 0, SEEK_END);
	file.resize((size_t)ftell(in));
	fseek(in, 0, SEEK_SET);
	fread(file.data(), 1, file.size(), in);
	fclose(in);
	const auto *dos = reinterpret_cast<const IMAGE_DOS_HEADER *>(file.data());
	const auto *nt = reinterpret_cast<const IMAGE_NT_HEADERS32 *>(file.data() + dos->e_lfanew);
	base = nt->OptionalHeader.ImageBase;
	std::vector<unsigned char> image(nt->OptionalHeader.SizeOfImage);
	const IMAGE_SECTION_HEADER *section = IMAGE_FIRST_SECTION(nt);
	for(int i = 0; i < nt->FileHeader.NumberOfSections; ++i, ++section)
	{
		const size_t bytes = section->SizeOfRawData;
		if(section->VirtualAddress + bytes <= image.size() && section->PointerToRawData + bytes <= file.size())
			memcpy(image.data() + section->VirtualAddress, file.data() + section->PointerToRawData, bytes);
	}
	return image;
}

static void TestRecordedImage(const char *path)
{
	unsigned base = 0;
	std::vector<unsigned char> image = MapImage(path, base);
	if(image.empty()) { printf("FAIL: cannot read %s\n", path); ++g_Failed; return; }
	const vrv::menukeys::Rva wrong = CheckSites(image.data(), base);
	if(wrong) printf("FAIL: the recorded image differs at %#lx\n", wrong);
	CHECK(wrong == 0);
	CHECK(vrv::loadinganimation::CheckSites(image.data(), base));
	// The numbers the placing stands on, as the recorded image has them.
	float scale = 0.0f;
	memcpy(&scale, image.data() + kRVA_SCALE, sizeof(scale));
	CHECK(scale == 2.0f);
	// And the check does fail on something else.
	image[kRVA_DONE_CALL - 4] ^= 0xff;                 // another colour pushed
	CHECK(CheckSites(image.data(), base) == kRVA_DONE_CALL);
	image[kRVA_DONE_CALL - 4] ^= 0xff;
	image[kRVA_REST_CALL + 1] ^= 1;                    // another function called
	CHECK(CheckSites(image.data(), base) == kRVA_REST_CALL);
	image[kRVA_REST_CALL + 1] ^= 1;
	for(const Rva call : kRVA_TEXT_CALLS)
	{
		image[call + 2] ^= 1;
		CHECK(CheckSites(image.data(), base) == call);
		image[call + 2] ^= 1;
	}
	image[kRVA_RECT + 5] ^= 0xff;
	CHECK(CheckSites(image.data(), base) == kRVA_RECT);
	image[kRVA_RECT + 5] ^= 0xff;
	image[kRVA_TEXT_RET + 1] = 0x10;                   // another count of arguments
	CHECK(CheckSites(image.data(), base) == kRVA_TEXT_RET);
	image[kRVA_TEXT_RET + 1] = 0x14;
	image[kDATA[3].operand] ^= 4;                      // another font
	CHECK(CheckSites(image.data(), base) == kDATA[3].operand);
	image[kDATA[3].operand] ^= 4;
	CHECK(CheckSites(image.data(), base) == 0);
	printf("PASS: the load bar's code sites match the recorded 2.0.185 image\n");
}

static void TestAnimation(const char* path)
{
	namespace animation = vrv::loadinganimation;
	CHECK(animation::FrameAt(0) == 0);
	CHECK(animation::FrameAt(1000) == 30);
	CHECK(animation::FrameAt(8133) == 243);
	CHECK(animation::FrameAt(8134) == 0);
	CHECK(animation::FrameAt(18000) == 52);
	const auto box = animation::Place({80, 30, 2000, 1110}, 26);
	CHECK(box.left == 92 && box.top == 914 && box.right == 218 && box.bottom == 1072);

	FILE* file = nullptr;
	CHECK(fopen_s(&file, path, "rb") == 0 && file);
	if(!file) return;
	fseek(file, 0, SEEK_END);
	std::vector<BYTE> bytes(static_cast<size_t>(ftell(file)));
	rewind(file);
	CHECK(fread(bytes.data(), 1, bytes.size(), file) == bytes.size());
	fclose(file);
	const HRESULT com = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
	CHECK(SUCCEEDED(com));
	if(FAILED(com)) return;
	{
		animation::AtlasBitmap atlas;
		CHECK(atlas.Decode(bytes));
		DIBSECTION info = {};
		if(atlas.bitmap && GetObjectW(atlas.bitmap, sizeof(info), &info) == sizeof(info)) {
			auto* pixels = static_cast<const unsigned*>(info.dsBm.bmBits);
			const auto digest = [&](unsigned frame) {
				const auto origin = animation::FrameOrigin(frame);
				unsigned hash = 0;
				unsigned opaque = 0, transparent = 0;
				for(int y = 0; y < animation::kSideH; ++y) {
					for(int x = 0; x < animation::kSideW; ++x) {
						const unsigned pixel = pixels[(origin.y + y) * info.dsBm.bmWidth + origin.x + x];
						hash = hash * 33 + pixel;
						if(pixel >> 24) ++opaque;
						else ++transparent;
					}
				}
				CHECK(opaque && transparent);
				return hash;
			};
			CHECK(digest(0) != digest(30));
			CHECK(digest(30) != digest(243));
		} else {
			CHECK(false);
		}
	}
	CoUninitialize();
}

int main(int argc, char **argv)
{
	g_Fake = static_cast<unsigned char *>(VirtualAlloc(nullptr, 0x600000, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE));
	if(!g_Fake) { printf("FAIL: no memory\n"); return 1; }
	TestRules();
	TestBar();
	TestColour();
	TestOwnBar();
	if(argc > 1) TestAnimation(argv[1]);
	if(argc > 2) TestRecordedImage(argv[2]);
	if(g_Failed) { printf("FAIL: %d of %d load bar checks\n", g_Failed, g_Checks); return 1; }
	printf("PASS: %d load bar checks\n", g_Checks);
	return 0;
}
