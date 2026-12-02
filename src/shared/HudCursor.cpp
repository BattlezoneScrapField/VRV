#include "HudCursor.h"
#include "HudArrow.h"
#include "EngineMessages.h"
#include "MenuKeysSites.h"
#include "VrvLog.h"
#include <windows.h>
#include <atomic>
#include <mutex>
#include <vector>
#pragma comment(lib, "user32.lib")

namespace vrv { namespace hudcursor {

namespace {

struct Click { int x, y, width, height; };
struct State
{
	std::atomic<DWORD> thread{0};
	std::atomic<HWND> game{nullptr}; // the game's window, in front when the thread started
	std::mutex lock;
	std::vector<Click> clicks;
	std::atomic<bool> leftHeld{false};
	std::atomic<bool> nativeUI{false}; // published by the game's paint, even while simulation is paused
	unsigned held = 0; // the hook thread's: buttons down at its start, whose release stays the game's
	// The game's thread's: the game's raw mouse registration while it is off.
	RAWINPUTDEVICE mouse = {};
	bool mouseOff = false, mouseFailed = false;
};
State &Shared() { static State state; return state; }

const size_t kQUEUE = 16;
// The mouse buttons (WM_*BUTTON*), as bits of State::held.
const unsigned kLEFT = 1, kRIGHT = 2, kMIDDLE = 4, kX = 8;

// The arrow's place in the game's paint; g_Image is set while it is there. A UI
// rectangle is multiplied by the UI's scale only while this bit is set
// (0x325323), so with it clear the arrow is in pixels.
const unsigned kUI_SCALED = 0x800;
const menukeys::Rva kRVA_RECT_SCALED = 0x325323; // test dword ptr [flags], 0x800
unsigned char *g_Image = nullptr;
unsigned char *g_Previous = nullptr;
unsigned g_PaintRel = 0, g_ArrowRel = 0;
bool g_ArrowOff = false;
HudOverlayFn g_HudOverlay = nullptr;
bool g_OverlayOff = false;
ArrowRun g_Runs[kARROW_RUNS];
int g_RunCount = 0;

bool GameInFront(HWND game) { return game && GetForegroundWindow() == game; }

bool ClientRect(HWND game, RECT &r)
{
	if(!GetClientRect(game, &r)) return false;
	POINT a = { r.left, r.top }, b = { r.right, r.bottom };
	ClientToScreen(game, &a);
	ClientToScreen(game, &b);
	r.left = a.x; r.top = a.y; r.right = b.x; r.bottom = b.y;
	return r.right > r.left && r.bottom > r.top;
}

void FillPixels(int l, int t, int r, int b, unsigned colour)
{
	const int rect[4] = { l, t, r, b };
	const int *where = rect;
	void *draw = g_Image + menukeys::kRVA_DRAW_RECT;
	__asm {
		push 0
		push 0
		push 0
		push colour
		push colour
		mov ecx, where
		xor edx, edx
		call draw
		add esp, 0x14
	}
}

// Every frame the interface paints: the cursor is read here, so the arrow is never behind it.
void DrawArrow()
{
	const HWND game = Shared().game.load();
	POINT at;
	RECT client;
	if(!GameInFront(game) || !GetCursorPos(&at) || !ClientRect(game, client)) return;
	const int x = at.x - client.left, y = at.y - client.top;
	for(int i = 0; i < g_RunCount; ++i)
	{
		const ArrowRun &run = g_Runs[i];
		FillPixels(x + run.x0, y + run.y, x + run.x1, y + run.y + 1, run.white ? 0xffffffffu : 0xff000000u);
	}
}

void MouseOff(State &s);
void MouseBack(State &s);

bool NativeUI()
{
	if(!g_Image) return false;
	__try {
		// Satellite view (RTS mode == 4) keeps one native mouse cursor shown during
		// normal play; only an extra cursor requester (>1) or an active native modal
		// (e.g. Escape / Alt+X Exit) suspends the Ctrl+. panel's pointer ownership.
		const int world = *reinterpret_cast<const int *>(g_Image + menukeys::kRVA_CURRENT_WORLD);
		const int safeWorld = (world >= 0 && world < 4) ? world : 0;
		const bool inSatellite = *reinterpret_cast<const unsigned *>(g_Image + menukeys::kRVA_VIEW_MODES + safeWorld * 4) == 4u;
		const int cursorBase = inSatellite ? 1 : 0;
		if(*reinterpret_cast<const int *>(g_Image + menukeys::kRVA_CURSOR_COUNT) > cursorBase) return true;
		const unsigned char *ref = g_Image + menukeys::kRVA_MODAL;
		const unsigned *generation = *reinterpret_cast<const unsigned *const *>(ref + 4);
		if(!generation || *generation != *reinterpret_cast<const unsigned *>(ref)) return false;
		const unsigned char *control = *reinterpret_cast<const unsigned char *const *>(ref + 8);
		return control && (*reinterpret_cast<const int *>(control + menukeys::kOFF_FLAGS) & menukeys::kFLAG_ON) == menukeys::kFLAG_ON;
	} __except(EXCEPTION_EXECUTE_HANDLER) { return true; }
}

void SyncInput()
{
	State &s = Shared();
	const bool native = NativeUI();
	s.nativeUI = native;
	if(native) {
		s.leftHeld = false;
		{ std::lock_guard<std::mutex> guard(s.lock); s.clicks.clear(); }
		MouseBack(s);
	} else if(s.thread.load()) MouseOff(s);
}

void __cdecl GuardedArrow()
{
	if(!g_Image) return;
	const bool cursorActive = Shared().thread.load() != 0;
	const bool overlayOnly = g_HudOverlay != nullptr && !cursorActive;
	if(!overlayOnly) SyncInput();
	unsigned *flags = reinterpret_cast<unsigned *>(g_Image + menukeys::kRVA_UI_FLAGS);
	const unsigned kept = *flags;
	const bool modal = overlayOnly ? NativeUI() : Shared().nativeUI.load();
	if(g_HudOverlay && !g_OverlayOff && !modal)
	{
		__try { *flags = kept & ~kUI_SCALED; g_HudOverlay(&FillPixels); }
		__except(EXCEPTION_EXECUTE_HANDLER) { g_OverlayOff = true; }
		*flags = kept;
	}
	if(overlayOnly || modal || g_ArrowOff) return;
	__try { *flags = kept & ~kUI_SCALED; DrawArrow(); }
	__except(EXCEPTION_EXECUTE_HANDLER) { g_ArrowOff = true; }
	*flags = kept;
}

unsigned ButtonOf(WPARAM message, const MSLLHOOKSTRUCT *m)
{
	switch(message)
	{
	case WM_LBUTTONDOWN: case WM_LBUTTONUP: return kLEFT;
	case WM_RBUTTONDOWN: case WM_RBUTTONUP: return kRIGHT;
	case WM_MBUTTONDOWN: case WM_MBUTTONUP: return kMIDDLE;
	case WM_XBUTTONDOWN: case WM_XBUTTONUP: return kX << (HIWORD(m->mouseData) == XBUTTON2 ? 1 : 0);
	}
	return 0;
}

LRESULT CALLBACK MouseHook(int code, WPARAM message, LPARAM data)
{
	State &s = Shared();
	const HWND game = s.game.load();
	if(s.nativeUI.load()) {
		s.leftHeld = false;
		const auto *event = reinterpret_cast<const MSLLHOOKSTRUCT *>(data);
		if(code == HC_ACTION) {
			const unsigned button = ButtonOf(message, event);
			const bool up = message == WM_LBUTTONUP || message == WM_RBUTTONUP || message == WM_MBUTTONUP || message == WM_XBUTTONUP;
			if(up) s.held &= ~button; else s.held |= button;
		}
		return CallNextHookEx(nullptr, code, message, data);
	}
	if(!GameInFront(game)) s.leftHeld = false;
	if(code != HC_ACTION || !GameInFront(game) || message == WM_MOUSEWHEEL || message == WM_MOUSEHWHEEL)
		return CallNextHookEx(nullptr, code, message, data);
	const auto *m = reinterpret_cast<const MSLLHOOKSTRUCT *>(data);
	RECT r;
	if(message == WM_MOUSEMOVE)
	{
		// Where the system would put the cursor, kept inside the game's window,
		// without the move ever reaching the game (its raw input steers).
		POINT now;
		if(GetCursorPos(&now) && ClientRect(game, r))
		{
			const LONG x = m->pt.x < r.left ? r.left : m->pt.x >= r.right ? r.right - 1 : m->pt.x;
			const LONG y = m->pt.y < r.top ? r.top : m->pt.y >= r.bottom ? r.bottom - 1 : m->pt.y;
			if(now.x != x || now.y != y) SetCursorPos(x, y);
		}
		return 1;
	}
	const unsigned button = ButtonOf(message, m);
	const bool up = message == WM_LBUTTONUP || message == WM_RBUTTONUP || message == WM_MBUTTONUP || message == WM_XBUTTONUP;
	if(up && (s.held & button))
	{
		s.held &= ~button;
		return CallNextHookEx(nullptr, code, message, data);
	}
	if(message == WM_LBUTTONUP) s.leftHeld = false;
	if(message == WM_LBUTTONDOWN && !(s.held & kLEFT) && ClientRect(game, r))
	{
		s.leftHeld = true;
		std::lock_guard<std::mutex> guard(s.lock);
		if(s.clicks.size() < kQUEUE) s.clicks.push_back({ m->pt.x - r.left, m->pt.y - r.top, r.right - r.left, r.bottom - r.top });
	}
	return button ? 1 : CallNextHookEx(nullptr, code, message, data);
}

// The game reads the mouse as raw input (usage page 1, usage 2, with
// RIDEV_INPUTSINK, seen 28.10.2026), which no hook stops: the craft turned
// under the panel. While the cursor is on, that registration is off (the
// process has one a device class, any of its threads may change it); the
// game's own comes back as it was. Looked at every tick: the game may
// register again (it does on a window's activation, say).
void MouseOff(State &s)
{
	RAWINPUTDEVICE devices[16];
	UINT count = 16;
	const UINT got = GetRegisteredRawInputDevices(devices, &count, sizeof(RAWINPUTDEVICE));
	if(got == static_cast<UINT>(-1)) return;
	for(UINT i = 0; i < got; ++i)
	{
		if(devices[i].usUsagePage != 1 || devices[i].usUsage != 2) continue;
		RAWINPUTDEVICE off = devices[i];
		off.dwFlags = RIDEV_REMOVE;
		off.hwndTarget = nullptr;
		if(RegisterRawInputDevices(&off, 1, sizeof(off)))
		{
			if(!s.mouseOff) VrvLog("HUD cursor: the game's raw mouse off (flags 0x%lx)", devices[i].dwFlags);
			s.mouse = devices[i];
			s.mouseOff = true;
		}
		else if(!s.mouseFailed)
		{
			s.mouseFailed = true;
			VrvLog("HUD cursor: the game's raw mouse stays on (error %lu): the mouse still steers", GetLastError());
		}
	}
}
void MouseBack(State &s)
{
	s.mouseFailed = false;
	if(!s.mouseOff) return;
	s.mouseOff = false;
	if(RegisterRawInputDevices(&s.mouse, 1, sizeof(s.mouse))) VrvLog("HUD cursor: the game's raw mouse back");
	else VrvLog("HUD cursor: the game's raw mouse could not come back (error %lu)", GetLastError());
}

DWORD WINAPI Loop(void *parameter)
{
	const HMODULE module = static_cast<HMODULE>(parameter);
	State &s = Shared();
	MSG msg;
	PeekMessageW(&msg, nullptr, WM_USER, WM_USER, PM_NOREMOVE); // the thread's queue, before Stop can post
	s.held = (GetAsyncKeyState(VK_LBUTTON) < 0 ? kLEFT : 0) | (GetAsyncKeyState(VK_RBUTTON) < 0 ? kRIGHT : 0) |
		(GetAsyncKeyState(VK_MBUTTON) < 0 ? kMIDDLE : 0) | (GetAsyncKeyState(VK_XBUTTON1) < 0 ? kX : 0) | (GetAsyncKeyState(VK_XBUTTON2) < 0 ? kX << 1 : 0);
	// The cursor starts in the middle of the game's window, on the panel.
	RECT r;
	if(ClientRect(s.game.load(), r)) SetCursorPos((r.left + r.right) / 2, (r.top + r.bottom) / 2);
	HHOOK hook = SetWindowsHookExW(WH_MOUSE_LL, MouseHook, module, 0);
	VrvLog("HUD cursor: hook %s", hook ? "installed" : "FAILED");
#ifdef VRV_TEST_HOOKS
	{
		RAWINPUTDEVICE devices[16];
		UINT count = 16;
		const UINT got = GetRegisteredRawInputDevices(devices, &count, sizeof(RAWINPUTDEVICE));
		for(UINT i = 0; got != static_cast<UINT>(-1) && i < got; ++i)
			VrvLog("HUD cursor: raw input %u: page %u usage %u flags 0x%x window %p (game %p)", i, devices[i].usUsagePage, devices[i].usUsage,
				devices[i].dwFlags, devices[i].hwndTarget, s.game.load());
		if(got == static_cast<UINT>(-1)) VrvLog("HUD cursor: raw input registrations unread (%lu)", GetLastError());
	}
#endif
	while(hook && GetMessageW(&msg, nullptr, 0, 0) > 0) DispatchMessageW(&msg);
	if(hook) UnhookWindowsHookEx(hook);
	FreeLibraryAndExitThread(module, 0);
}

// The paint call can already be another's (MenuKeys.cpp); that one goes on being called.
__declspec(naked) void ArrowPaintThunk()
{
	__asm {
		push dword ptr [esp + 4]
		call dword ptr [g_Previous] // its ret 4 takes the copy; ECX is as the caller set it
		call GuardedArrow
		ret 4
	}
}

bool WriteRel(unsigned char *call, unsigned rel)
{
	DWORD old = 0;
	if(!VirtualProtect(call, 5, PAGE_EXECUTE_READWRITE, &old)) return false;
	*reinterpret_cast<unsigned *>(call + 1) = rel;
	const bool flushed = FlushInstructionCache(GetCurrentProcess(), call, 5) != FALSE;
	DWORD ignored = 0;
	return VirtualProtect(call, 5, old, &ignored) != FALSE && flushed;
}

bool PaintOn()
{
	if(g_Image) return true;
	unsigned char *image = messages::VerifiedImage(GetModuleHandleW(nullptr));
	if(!image) { VrvLog("HUD cursor: no arrow, another build of the game"); return false; }
	unsigned char *call = image + menukeys::kRVA_PAINT_CALL;
	const unsigned char *scaled = image + kRVA_RECT_SCALED;
	const unsigned flagsAt = reinterpret_cast<unsigned>(image) + menukeys::kRVA_UI_FLAGS;
	if(call[0] != 0xe8 || !menukeys::BytesMatch(call - 1, "51") ||
	   !menukeys::BytesMatch(image + menukeys::kRVA_DRAW_RECT, "53 8b dc 51 51 83 e4 f0 83 c4 04 55 8b 6b 04") ||
	   !menukeys::BytesMatch(scaled, "f7 05 ?? ?? ?? ?? 00 08 00 00") || menukeys::ReadU32(scaled + 2) != flagsAt)
	{
		VrvLog("HUD cursor: no arrow, the game's paint differs");
		return false;
	}
	g_PaintRel = menukeys::ReadU32(call + 1);
	g_Previous = call + 5 + static_cast<int>(g_PaintRel);
	g_ArrowRel = reinterpret_cast<unsigned>(&ArrowPaintThunk) - reinterpret_cast<unsigned>(call + 5);
	g_RunCount = ArrowRuns(g_Runs, kARROW_RUNS);
	g_ArrowOff = false;
	g_Image = image;
	if(!WriteRel(call, g_ArrowRel))
	{
		g_Image = nullptr;
		VrvLog("HUD cursor: no arrow, the game's code cannot be changed");
		return false;
	}
	return true;
}

void PaintOff()
{
	if(!g_Image || g_HudOverlay) return;
	unsigned char *call = g_Image + menukeys::kRVA_PAINT_CALL;
	// Nothing else takes this call while a mission runs; if it did, its call must stay.
	if(menukeys::ReadU32(call + 1) == g_ArrowRel && !WriteRel(call, g_PaintRel))
		VrvLog("HUD cursor: the game's paint could not be restored");
	g_Image = nullptr;
}

} // namespace

void Show(bool on)
{
	State &s = Shared();
	if(!on) { Stop(); return; }
	if(s.thread.load()) { if(!s.nativeUI.load()) MouseOff(s); return; }
	// The game's window is the one in front; until it is, no cursor.
	const HWND front = GetForegroundWindow();
	DWORD owner = 0;
	GetWindowThreadProcessId(front, &owner);
	if(owner != GetCurrentProcessId()) return;
	HMODULE module = nullptr;
	if(!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS, reinterpret_cast<LPCWSTR>(&MouseHook), &module)) return;
	s.game = front;
	{
		std::lock_guard<std::mutex> guard(s.lock);
		s.clicks.clear();
	}
	DWORD id = 0;
	HANDLE thread = CreateThread(nullptr, 0, Loop, module, 0, &id);
	if(!thread) { FreeLibrary(module); return; }
	s.thread = id;
	CloseHandle(thread);
	PaintOn();
	MouseOff(s);
}

bool TakeClick(int &x, int &y, int &width, int &height)
{
	State &s = Shared();
	std::lock_guard<std::mutex> guard(s.lock);
	if(s.nativeUI.load() || !GameInFront(s.game.load())) { s.clicks.clear(); s.leftHeld = false; return false; }
	if(s.clicks.empty()) return false;
	const Click c = s.clicks.front();
	s.clicks.erase(s.clicks.begin());
	x = c.x; y = c.y; width = c.width; height = c.height;
	return true;
}

bool HeldPointer(int &x, int &y, int &width, int &height)
{
	State &s = Shared();
	POINT p;
	RECT r;
	if(s.nativeUI.load() || !s.thread.load() || !GameInFront(s.game.load()) || !GetCursorPos(&p) || !ClientRect(s.game.load(), r))
	{
		s.leftHeld = false;
		return false;
	}
	if(!s.leftHeld.load()) return false;
	x = static_cast<int>(p.x < r.left ? 0 : p.x >= r.right ? r.right-r.left-1 : p.x-r.left);
	y = static_cast<int>(p.y < r.top ? 0 : p.y >= r.bottom ? r.bottom-r.top-1 : p.y-r.top);
	width = r.right-r.left; height = r.bottom-r.top;
	return true;
}

void Stop()
{
	State &s = Shared();
	s.leftHeld = false;
	s.nativeUI = false;
	PaintOff();
	MouseBack(s);
	if(const DWORD id = s.thread.exchange(0)) PostThreadMessageW(id, WM_QUIT, 0, 0);
}

bool SetHudOverlay(HudOverlayFn fn)
{
	g_HudOverlay = fn;
	g_OverlayOff = false;
	if(fn) return PaintOn();
	if(!Shared().thread.load()) PaintOff();
	return true;
}

bool Suspended() { return Shared().nativeUI.load(); }

} }
