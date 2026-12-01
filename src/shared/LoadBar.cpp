// The engine's side of the load bar (T-800). The game's draw (0x1a5cc6) goes on
// deciding what is shown: its two rectangles and its texts are only placed
// elsewhere and coloured. The mission DLL is loaded by the load this bar shows,
// so the calls are redirected once, from the startup mission, into this module,
// which stays loaded. A bad read gives the game's own bar back.
#include "LoadBar.h"
#include "LoadBarRules.h"
#include "LoadingAnimation.h"
#include "EngineMessages.h"

namespace vrv { namespace loadbar {

namespace {

const DWORD kNEW_LOAD_MS = 1000; // no draw for this long: another load

unsigned char *g_Image = nullptr;
void *g_Rect = nullptr;   // the engine's two, jumped to from the thunks
void *g_Text = nullptr;
ColourFn g_Colour = nullptr;
bool g_Off = false;       // a bad read: the game's own bar
bool g_Placed = false;    // this frame's strip is known
unsigned g_Done = kSTOCK, g_Rest = 0;
DWORD g_LastDraw = 0;
int g_LastNow = 0;
float g_Scale = 2.0f;
Bar g_Bar = {};
Cursor g_Cursor = {};

template<typename T> T Field(Rva rva) { return *reinterpret_cast<const T *>(g_Image + rva); }

void EngineRect(int l, int t, int r, int b, unsigned colour)
{
	if(r <= l || b <= t) return;
	const float x0 = static_cast<float>(l), y0 = static_cast<float>(t), x1 = static_cast<float>(r), y1 = static_cast<float>(b);
	void *rect = g_Rect;
	__asm {
		movss xmm2, x0
		movss xmm3, y0
		push y1
		push x1
		push colour
		call rect
		add esp, 0xc
	}
}

// The first rectangle of a frame: where this frame's strip is.
void Frame()
{
	g_Placed = false;
	const int *screen = reinterpret_cast<const int *>(g_Image + kRVA_SCREEN);
	if(!SaneScreen(screen[0], screen[1], screen[2], screen[3])) return;
	const int now = Field<int>(kRVA_NOW), total = Field<int>(kRVA_TOTAL);
	const DWORD tick = GetTickCount();
	if(!g_Rest || tick - g_LastDraw > kNEW_LOAD_MS || now < g_LastNow)
	{
		const unsigned colour = g_Colour ? g_Colour() : 0;
		g_Done = Done(colour ? colour : kSTOCK);
		g_Rest = Rest(g_Done);
	}
	g_LastDraw = tick;
	g_LastNow = now;
	g_Scale = SaneScale(Field<float>(kRVA_SCALE));
	const unsigned char *font = Field<const unsigned char *>(kRVA_FONT);
	const int height = font && vrv::messages::Readable(font, sizeof(int)) ? *reinterpret_cast<const int *>(font + kFONT_HEIGHT) : 0;
	g_Bar = Place(screen[0], screen[1], screen[2], screen[3], g_Scale, height, now, total);
	g_Cursor = Start(g_Bar, g_Scale);
	g_Placed = true;
	loadinganimation::Draw({screen[0], screen[1], screen[2], screen[3]}, g_Bar.b - g_Bar.t);
}

bool GuardedFrame()
{
	__try { Frame(); }
	__except(EXCEPTION_EXECUTE_HANDLER) { g_Off = true; g_Placed = false; }
	return g_Placed;
}

// False: the game draws its own rectangle with what it passed.
bool __cdecl DrawDone()
{
	if(g_Off || !GuardedFrame()) return false;
	EngineRect(g_Bar.l, g_Bar.t, g_Bar.split, g_Bar.b, g_Done);
	return true;
}

bool __cdecl DrawRest()
{
	if(g_Off || !g_Placed) return false;
	EngineRect(g_Bar.split, g_Bar.t, g_Bar.r, g_Bar.b, g_Rest);
	return true;
}

void PlaceText(const unsigned char *font, const wchar_t *text, int count, int &x, int &y)
{
	if(count <= 0 || !text || !font || !vrv::messages::Readable(font, kFONT_BYTES)) return;
	if(count > 1023) count = 1023; // the engine's own text buffer
	if(!vrv::messages::Readable(text, static_cast<size_t>(count) * sizeof(wchar_t))) return;
	const int width = Width(font, text, count);
	if(width <= 0) return;
	const int fontHeight = *reinterpret_cast<const int *>(font + kFONT_HEIGHT);
	const Spot spot = Next(g_Cursor, g_Bar, g_Scale, width, fontHeight);
	if(spot.newLine)
	{
		const int height = g_Bar.b - g_Bar.t, top = g_Bar.t - g_Cursor.line * height;
		EngineRect(g_Bar.l, top, g_Bar.r, top + height, g_Rest);
	}
	x = spot.x;
	y = spot.y;
}

// args: the engine's own on its stack (x, y, text, count, colour).
void __cdecl PlaceArgs(const unsigned char *font, int *args)
{
	if(g_Off || !g_Placed) return;
	__try { PlaceText(font, reinterpret_cast<const wchar_t *>(args[2]), args[3], args[0], args[1]); }
	__except(EXCEPTION_EXECUTE_HANDLER) { g_Off = true; }
}

// The engine is linked as one program: what its two functions leave in which
// register is its own knowledge. So every register is given back as it came,
// and the engine's function is reached by a jump with the engine's own stack.
// movups, lea and popad leave the flags of the test.
#define VRV_KEEP \
	__asm pushad \
	__asm sub esp, 0x80 \
	__asm movups xmmword ptr [esp], xmm0 \
	__asm movups xmmword ptr [esp + 0x10], xmm1 \
	__asm movups xmmword ptr [esp + 0x20], xmm2 \
	__asm movups xmmword ptr [esp + 0x30], xmm3 \
	__asm movups xmmword ptr [esp + 0x40], xmm4 \
	__asm movups xmmword ptr [esp + 0x50], xmm5 \
	__asm movups xmmword ptr [esp + 0x60], xmm6 \
	__asm movups xmmword ptr [esp + 0x70], xmm7
#define VRV_GIVE_BACK \
	__asm movups xmm0, xmmword ptr [esp] \
	__asm movups xmm1, xmmword ptr [esp + 0x10] \
	__asm movups xmm2, xmmword ptr [esp + 0x20] \
	__asm movups xmm3, xmmword ptr [esp + 0x30] \
	__asm movups xmm4, xmmword ptr [esp + 0x40] \
	__asm movups xmm5, xmmword ptr [esp + 0x50] \
	__asm movups xmm6, xmmword ptr [esp + 0x60] \
	__asm movups xmm7, xmmword ptr [esp + 0x70] \
	__asm lea esp, [esp + 0x80] \
	__asm popad

// x86 returns bool in AL only (docs/DEVELOPMENT.md, Native command ABI).
__declspec(naked) void DoneThunk()
{
	VRV_KEEP
	__asm call DrawDone
	__asm test al, al
	VRV_GIVE_BACK
	__asm {
		jnz drawn
		jmp dword ptr [g_Rect]
	drawn:
		ret
	}
}

__declspec(naked) void RestThunk()
{
	VRV_KEEP
	__asm call DrawRest
	__asm test al, al
	VRV_GIVE_BACK
	__asm {
		jnz drawn
		jmp dword ptr [g_Rect]
	drawn:
		ret
	}
}

// 0xa4: the kept registers and the return address.
__declspec(naked) void TextThunk()
{
	VRV_KEEP
	__asm lea eax, [esp + 0xa4]
	__asm push eax
	__asm push ecx
	__asm call PlaceArgs
	__asm add esp, 8
	VRV_GIVE_BACK
	__asm jmp dword ptr [g_Text]
}
#undef VRV_KEEP
#undef VRV_GIVE_BACK

bool Patch(unsigned char *call, const void *target)
{
	DWORD old = 0;
	if(!VirtualProtect(call, 5, PAGE_EXECUTE_READWRITE, &old)) return false;
	*reinterpret_cast<unsigned *>(call + 1) = reinterpret_cast<unsigned>(target) - reinterpret_cast<unsigned>(call + 5);
	const bool flushed = FlushInstructionCache(GetCurrentProcess(), call, 5) != FALSE;
	DWORD ignored = 0;
	return VirtualProtect(call, 5, old, &ignored) != FALSE && flushed;
}

menukeys::Rva GuardedCheck(const unsigned char *image)
{
	__try { return CheckSites(image, reinterpret_cast<unsigned>(image)); }
	__except(EXCEPTION_EXECUTE_HANDLER) { return 1; }
}

} // namespace

const char *Install(HMODULE exe, ColourFn colour)
{
	if(g_Image) return g_Off ? "off" : "active";
	unsigned char *image = vrv::messages::VerifiedImage(exe);
	if(!image) return "the game's own, another build of the game";
	if(GuardedCheck(image)) return "the game's own, the game's code differs";
	HMODULE owner = nullptr;
	if(!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_PIN,
		reinterpret_cast<LPCWSTR>(&TextThunk), &owner)) return "the game's own, cannot stay loaded";
	g_Rect = image + kRVA_RECT;
	g_Text = image + kRVA_TEXT;
	g_Colour = colour;
	g_Image = image;
	// One call left as it was would leave a part of the game's own bar among
	// VRV's: then all of them step aside.
	bool all = Patch(image + kRVA_DONE_CALL, reinterpret_cast<const void *>(&DoneThunk)) &&
		Patch(image + kRVA_REST_CALL, reinterpret_cast<const void *>(&RestThunk));
	for(const Rva call : kRVA_TEXT_CALLS) all = all && Patch(image + call, reinterpret_cast<const void *>(&TextThunk));
	if(!all) { g_Off = true; return "the game's own, the game's code cannot be changed"; }
	loadinganimation::Prepare(image);
	return "active";
}

} }
