#include "EditorWheel.h"
#include "VrvLog.h"
#include <windows.h>
#include "EngineMessages.h"
#include <atomic>
#include <cstring>
#pragma comment(lib, "user32.lib")

namespace vrv { namespace editorwheel {

namespace {

// The EDITOR camera (2.0.185, registered by name at RVA115c61) keeps its
// distance at RVAa87b424: Zoom Reset puts 100 m, zoom in stops at 10 m and
// zoom out at the 500.0 the instruction at RVA1155b8 loads from RVA41d6b0
// (movss xmm0, [abs]). The patch points that load at VRV's own limit
// (T-503): far enough for any map (cells -2048..2047, 8 km), finite so a
// held - cannot grow the distance to infinity. Zoom in keeps its 10 m.
const DWORD kZOOM_LOAD = 0x1155b8, kZOOM_LIMIT = 0x41d6b0, kZOOM_DISTANCE = 0xa87b424;
const float kZOOM_OUT_LIMIT = 32768.0f;
struct ZoomPatch { unsigned char *at = nullptr; std::uint32_t saved = 0; };
ZoomPatch &Zoom() { static ZoomPatch patch; return patch; }

bool WriteAddress(unsigned char *at, std::uint32_t value)
{
	DWORD old = 0, ignored = 0;
	if(!VirtualProtect(at, 4, PAGE_EXECUTE_READWRITE, &old)) return false;
	std::memcpy(at, &value, 4);
	const bool flushed = FlushInstructionCache(GetCurrentProcess(), at, 4) != FALSE;
	return VirtualProtect(at, 4, old, &ignored) != FALSE && flushed;
}

void LiftZoomLimit()
{
	if(Zoom().at) return;
	unsigned char *image = vrv::messages::VerifiedImage(GetModuleHandleW(nullptr));
	if(!image) { VrvLog("Editor zoom: unknown engine, zoom-out limit kept"); return; }
	// movss xmm0, [limit]; movaps xmm2, xmm4; mulss xmm2, xmm7; addss xmm2, xmm6; mulss xmm2, [distance]
	unsigned char expect[] = { 0xf3,0x0f,0x10,0x05,0,0,0,0, 0x0f,0x28,0xd4, 0xf3,0x0f,0x59,0xd7, 0xf3,0x0f,0x58,0xd6, 0xf3,0x0f,0x59,0x15,0,0,0,0 };
	const auto limit = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(image + kZOOM_LIMIT));
	const auto distance = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(image + kZOOM_DISTANCE));
	std::memcpy(expect + 4, &limit, 4); std::memcpy(expect + 23, &distance, 4);
	float stock = 0.0f;
	if(!vrv::messages::Readable(image + kZOOM_LOAD, sizeof(expect)) || std::memcmp(image + kZOOM_LOAD, expect, sizeof(expect)) ||
		!vrv::messages::Readable(image + kZOOM_LIMIT, 4) || (std::memcpy(&stock, image + kZOOM_LIMIT, 4), stock != 500.0f))
	{
		VrvLog("Editor zoom: EDITOR camera code not as expected, zoom-out limit kept");
		return;
	}
	const auto own = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(&kZOOM_OUT_LIMIT));
	if(!WriteAddress(image + kZOOM_LOAD + 4, own)) { VrvLog("Editor zoom: patch FAILED"); return; }
	Zoom().at = image + kZOOM_LOAD + 4; Zoom().saved = limit;
	VrvLog("Editor zoom: zoom out up to %.0f m (stock 500 m)", kZOOM_OUT_LIMIT);
}

// Before the DLL (and the limit it points at) goes away.
void RestoreZoomLimit()
{
	ZoomPatch &z = Zoom();
	if(!z.at) return;
	const auto own = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(&kZOOM_OUT_LIMIT));
	std::uint32_t now = 0; std::memcpy(&now, z.at, 4);
	if(now == own && WriteAddress(z.at, z.saved)) VrvLog("Editor zoom: stock zoom-out limit restored");
	z.at = nullptr;
}

struct State { std::atomic<bool> open{false}; std::atomic<DWORD> thread{0}; };
State &Shared() { static State state; return state; }
// A notch is four taps of its key (one tap a notch was a quarter of the
// zoom the owner wanted, T-459). A tap is pressed for a turn at the default
// 20 per second (50 ms) and released briefly, so the game's keyboard sees
// every tap; a fast spin queues at most four notches.
const UINT kNOTCH = WM_APP + 0x57;
const UINT kPRESS_MS = 60, kGAP_MS = 40;
const int kTAPS = 4;
const int kQUEUE = 4 * kTAPS;
const WORD kNEARER = 0x0D, kFARTHER = 0x0C; // scan codes of = and -

LRESULT CALLBACK MouseHook(int code, WPARAM message, LPARAM data)
{
	if(code == HC_ACTION && message == WM_MOUSEWHEEL && Shared().open.load())
	{
		DWORD owner = 0;
		GetWindowThreadProcessId(GetForegroundWindow(), &owner);
		if(owner == GetCurrentProcessId())
		{
			const short delta = static_cast<short>(HIWORD(reinterpret_cast<const MSLLHOOKSTRUCT *>(data)->mouseData));
			if(delta) PostThreadMessageW(GetCurrentThreadId(), kNOTCH, delta > 0 ? 1 : 0, 0);
		}
	}
	return CallNextHookEx(nullptr, code, message, data);
}

void Key(WORD scan, bool up)
{
	INPUT input{};
	input.type = INPUT_KEYBOARD;
	input.ki.wVk = scan == kNEARER ? VK_OEM_PLUS : VK_OEM_MINUS;
	input.ki.wScan = scan;
	input.ki.dwFlags = up ? KEYEVENTF_KEYUP : 0;
	SendInput(1, &input, sizeof(input));
}

DWORD WINAPI Loop(void *module)
{
	MSG msg;
	PeekMessageW(&msg, nullptr, WM_USER, WM_USER, PM_NOREMOVE); // the thread's queue, before Stop can post
	HHOOK hook = SetWindowsHookExW(WH_MOUSE_LL, MouseHook, static_cast<HMODULE>(module), 0);
	// The one line that tells a live session whether the wheel can work at all.
	VrvLog("Editor wheel: hook %s%s",hook?"installed":"FAILED",hook?"":" (is the game elevated?)");
	int queued = 0, notches = 0;
	WORD down = 0;
	UINT_PTR timer = 0;
	auto Step = [&]() {
		if(down) { Key(down, true); down = 0; }
		else if(queued) { down = queued > 0 ? kNEARER : kFARTHER; queued += queued > 0 ? -1 : 1; Key(down, false); }
		// The next step: the tap's release, the next tap, or the end.
		if(down || queued) { timer = SetTimer(nullptr, timer, down ? kPRESS_MS : kGAP_MS, nullptr); return; }
		KillTimer(nullptr, timer);
		timer = 0;
	};
	while(hook && GetMessageW(&msg, nullptr, 0, 0) > 0)
	{
		if(msg.message == kNOTCH)
		{
			// Seen in VRV.log: the hook hears the wheel, the rest is the game's = and -.
			if(!notches++) VrvLog("Editor wheel: first notch %s, tapping %s",msg.wParam?"up":"down",msg.wParam?"=":"-");
			queued += msg.wParam ? kTAPS : -kTAPS;
			if(queued > kQUEUE) queued = kQUEUE;
			if(queued < -kQUEUE) queued = -kQUEUE;
			if(!timer) Step();
		}
		else if(msg.message == WM_TIMER && msg.wParam == timer) Step();
	}
	if(down) Key(down, true);
	if(timer) KillTimer(nullptr, timer);
	if(hook) UnhookWindowsHookEx(hook);
	FreeLibraryAndExitThread(static_cast<HMODULE>(module), 0);
}

}

void Update(bool editorOpen)
{
	auto &s = Shared();
	s.open = editorOpen;
	if(editorOpen) LiftZoomLimit();
	if(!editorOpen || s.thread.load()) return;
	HMODULE module = nullptr;
	if(!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS, reinterpret_cast<LPCWSTR>(&MouseHook), &module)) return;
	DWORD id = 0;
	HANDLE thread = CreateThread(nullptr, 0, Loop, module, 0, &id);
	if(!thread) { FreeLibrary(module); return; }
	s.thread = id;
	CloseHandle(thread);
	VrvLog("Editor wheel: editor open, hook thread started");
}

float Distance()
{
	unsigned char *image = vrv::messages::VerifiedImage(GetModuleHandleW(nullptr));
	float distance = -1.0f;
	if(image && vrv::messages::Readable(image + kZOOM_DISTANCE, 4)) std::memcpy(&distance, image + kZOOM_DISTANCE, 4);
	return distance;
}

void Stop()
{
	auto &s = Shared();
	s.open = false;
	RestoreZoomLimit();
	if(const DWORD id = s.thread.exchange(0)) {VrvLog("Editor wheel: mission end, hook thread stopped");PostThreadMessageW(id, WM_QUIT, 0, 0);}
}

} }
