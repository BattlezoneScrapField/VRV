#include "HudCursor.h"
#include "VrvLog.h"
#include <windows.h>
#include <atomic>
#include <mutex>
#include <vector>
#pragma comment(lib, "user32.lib")
#pragma comment(lib, "gdi32.lib")

namespace vrv { namespace hudcursor {

namespace {

struct Click { int x, y, width, height; };
struct State
{
	std::atomic<DWORD> thread{0};
	std::atomic<HWND> game{nullptr}; // the game's window, in front when the thread started
	std::atomic<HWND> arrow{nullptr};
	std::atomic<HWND> followPending{nullptr}; // one queued update, owned by its arrow window
	std::mutex lock;
	std::vector<Click> clicks;
	std::atomic<bool> leftHeld{false};
	unsigned held = 0; // the hook thread's: buttons down at its start, whose release stays the game's
	// The game's thread's: the game's raw mouse registration while it is off.
	RAWINPUTDEVICE mouse = {};
	bool mouseOff = false, mouseFailed = false;
};
State &Shared() { static State state; return state; }

const wchar_t kCLASS[] = L"VrvHudCursor";
const UINT kFOLLOW = WM_APP + 0x68; // the hook moved the cursor: the arrow follows
const UINT_PTR kWATCH = 1;          // and a timer for the rest (the game behind another window)
const UINT kWATCH_MS = 50;
const size_t kQUEUE = 16;
// The classic pointer's outline, half as large again; its tip is the hot spot.
const POINT kARROW[] = { { 0, 0 }, { 0, 25 }, { 6, 19 }, { 10, 29 }, { 15, 27 }, { 11, 18 }, { 18, 18 } };
const int kARROW_W = 20, kARROW_H = 31;
// The mouse buttons (WM_*BUTTON*), as bits of State::held.
const unsigned kLEFT = 1, kRIGHT = 2, kMIDDLE = 4, kX = 8;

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

void Follow(HWND arrow)
{
	POINT at;
	if(!GameInFront(Shared().game.load()) || !GetCursorPos(&at))
	{
		if(IsWindowVisible(arrow)) ShowWindow(arrow, SW_HIDE);
		return;
	}
	RECT shown;
	if(IsWindowVisible(arrow) && GetWindowRect(arrow, &shown) && shown.left == at.x && shown.top == at.y) return;
	SetWindowPos(arrow, HWND_TOPMOST, at.x, at.y, 0, 0, SWP_NOSIZE | SWP_NOACTIVATE | SWP_SHOWWINDOW);
}

LRESULT CALLBACK ArrowProc(HWND w, UINT message, WPARAM wp, LPARAM lp)
{
	switch(message)
	{
	case WM_MOUSEACTIVATE: return MA_NOACTIVATE;
	case WM_NCHITTEST: return HTTRANSPARENT;
	case WM_PAINT:
	{
		PAINTSTRUCT ps;
		HDC dc = BeginPaint(w, &ps);
		HRGN shape = CreatePolygonRgn(kARROW, static_cast<int>(sizeof(kARROW) / sizeof(kARROW[0])), WINDING);
		FillRgn(dc, shape, static_cast<HBRUSH>(GetStockObject(WHITE_BRUSH)));
		FrameRgn(dc, shape, static_cast<HBRUSH>(GetStockObject(BLACK_BRUSH)), 1, 1);
		DeleteObject(shape);
		EndPaint(w, &ps);
		return 0;
	}
	case WM_TIMER:
		if(wp == kWATCH) Follow(w);
		return 0;
	default:
		if(message == kFOLLOW) {
			HWND pending = w;
			Shared().followPending.compare_exchange_strong(pending, nullptr);
			Follow(w);
			return 0;
		}
	}
	return DefWindowProcW(w, message, wp, lp);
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
			if(now.x != x || now.y != y) {
				SetCursorPos(x, y);
				if(const HWND arrow = s.arrow.load()) {
					HWND pending = nullptr;
					if(s.followPending.compare_exchange_strong(pending, arrow) && !PostMessageW(arrow, kFOLLOW, 0, 0)) {
						pending = arrow;
						s.followPending.compare_exchange_strong(pending, nullptr);
					}
				}
			}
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
	WNDCLASSEXW wc = {};
	wc.cbSize = sizeof(wc);
	wc.lpfnWndProc = ArrowProc;
	wc.hInstance = module;
	wc.lpszClassName = kCLASS;
	RegisterClassExW(&wc);
	HWND arrow = CreateWindowExW(WS_EX_TOPMOST | WS_EX_NOACTIVATE | WS_EX_TOOLWINDOW, kCLASS, L"", WS_POPUP, 0, 0, kARROW_W, kARROW_H,
		nullptr, nullptr, module, nullptr);
	if(arrow)
	{
		SetWindowRgn(arrow, CreatePolygonRgn(kARROW, static_cast<int>(sizeof(kARROW) / sizeof(kARROW[0])), WINDING), FALSE);
		SetTimer(arrow, kWATCH, kWATCH_MS, nullptr);
		s.followPending = nullptr;
		s.arrow = arrow;
	}
	// The cursor starts in the middle of the game's window, on the panel.
	RECT r;
	if(ClientRect(s.game.load(), r)) SetCursorPos((r.left + r.right) / 2, (r.top + r.bottom) / 2);
	if(arrow) Follow(arrow);
	HHOOK hook = SetWindowsHookExW(WH_MOUSE_LL, MouseHook, module, 0);
	VrvLog("HUD cursor: hook %s, arrow %s", hook ? "installed" : "FAILED", arrow ? "made" : "FAILED");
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
	HWND mine = arrow;
	s.arrow.compare_exchange_strong(mine, nullptr); // a thread started since keeps its own
	if(arrow) DestroyWindow(arrow);
	UnregisterClassW(kCLASS, module);
	FreeLibraryAndExitThread(module, 0);
}

} // namespace

void Show(bool on)
{
	State &s = Shared();
	if(!on) { Stop(); return; }
	if(s.thread.load()) { MouseOff(s); return; }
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
	MouseOff(s);
}

bool TakeClick(int &x, int &y, int &width, int &height)
{
	State &s = Shared();
	std::lock_guard<std::mutex> guard(s.lock);
	if(!GameInFront(s.game.load())) { s.clicks.clear(); s.leftHeld = false; return false; }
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
	if(!s.thread.load() || !GameInFront(s.game.load()) || !GetCursorPos(&p) || !ClientRect(s.game.load(), r))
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
	s.followPending = nullptr;
	MouseBack(s);
	if(const DWORD id = s.thread.exchange(0)) PostThreadMessageW(id, WM_QUIT, 0, 0);
}

} }
