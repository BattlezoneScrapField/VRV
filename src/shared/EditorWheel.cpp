#include "EditorWheel.h"
#include "VrvLog.h"
#include <windows.h>
#include "EngineMessages.h"
#include <algorithm>
#include <atomic>
#include <cmath>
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
const float kZOOM_OUT_LIMIT = 6000.0f, kZOOM_IN_LIMIT = 10.0f;
// One wheel notch (Windows' WHEEL_DELTA) changes the distance by 14 %. The
// editor's own camera code then smooths the distance to the new target, the
// same way Satellite's camera does; the old four key taps took about 400 ms
// and were the slow part.
const float kZOOM_STEP = 1.14f;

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

struct State
{
	std::atomic<bool> open{false};
	std::atomic<DWORD> thread{0};
	unsigned char *image = nullptr; // the engine image, set before the hook starts
};
State &Shared() { static State state; return state; }

// One wheel event, in the game's own editor camera state. The hook does not
// swallow the wheel: the game's normal input still sees it. Only the EDITOR
// camera's distance changes, so a wheel over a menu does nothing extra.
void ZoomByDelta(int delta)
{
	State &s = Shared();
	if(!s.image || !vrv::messages::Readable(s.image + kZOOM_DISTANCE, 4)) return;
	float *target = reinterpret_cast<float *>(s.image + kZOOM_DISTANCE);
	float distance = *target;
	if(!(distance >= kZOOM_IN_LIMIT) || distance > kZOOM_OUT_LIMIT) distance = kZOOM_IN_LIMIT;
	// A high-resolution wheel sends 30 or 60 instead of 120: accumulate the
	// remainder on the hook thread, which receives every event in order.
	static int remainder = 0;
	remainder += delta;
	const int notches = remainder / WHEEL_DELTA;
	remainder -= notches * WHEEL_DELTA;
	if(!notches) return;
	// Wheel up (positive) is nearer, as in Satellite and the game's own zoom.
	const float factor = std::pow(kZOOM_STEP, static_cast<float>(-notches));
	float next = distance * factor;
	if(next < kZOOM_IN_LIMIT) next = kZOOM_IN_LIMIT;
	if(next > kZOOM_OUT_LIMIT) next = kZOOM_OUT_LIMIT;
	*target = next;
	static int logged = 0;
	if(!logged++)
		VrvLog("Editor wheel: first notch %s, direct zoom %.1f -> %.1f m", notches > 0 ? "up" : "down", distance, next);
}

LRESULT CALLBACK MouseHook(int code, WPARAM message, LPARAM data)
{
	if(code == HC_ACTION && message == WM_MOUSEWHEEL && Shared().open.load())
	{
		DWORD owner = 0;
		GetWindowThreadProcessId(GetForegroundWindow(), &owner);
		if(owner == GetCurrentProcessId())
		{
			const short delta = static_cast<short>(HIWORD(reinterpret_cast<const MSLLHOOKSTRUCT *>(data)->mouseData));
			if(delta) ZoomByDelta(delta);
		}
	}
	return CallNextHookEx(nullptr, code, message, data);
}

DWORD WINAPI Loop(void *module)
{
	MSG msg;
	PeekMessageW(&msg, nullptr, WM_USER, WM_USER, PM_NOREMOVE); // the thread's queue, before Stop can post
	HHOOK hook = SetWindowsHookExW(WH_MOUSE_LL, MouseHook, static_cast<HMODULE>(module), 0);
	// The one line that tells a live session whether the wheel can work at all.
	VrvLog("Editor wheel: hook %s%s",hook?"installed":"FAILED",hook?"":" (is the game elevated?)");
	while(hook && GetMessageW(&msg, nullptr, 0, 0) > 0) {}
	if(hook) UnhookWindowsHookEx(hook);
	FreeLibraryAndExitThread(static_cast<HMODULE>(module), 0);
}

void KeepEditorFrustum(unsigned char *image)
{
	if(!image || !vrv::messages::Readable(image + 0x5fc298, 4)) return;
	unsigned char *camera = *reinterpret_cast<unsigned char *const *>(image + 0x5fc298);
	if(!camera || !vrv::messages::Readable(camera + 0x3c4, 4)) return;
	float &farPlane = *reinterpret_cast<float *>(camera + 0x3c4);
	float distance = Distance();
	if(distance <= 0.0f) return;
	const float wantedFar = (std::min)((std::max)(distance * 2.5f + 2000.0f, 2000.0f), 16000.0f);
	if(wantedFar > farPlane + 10.0f || (distance < 500.0f && farPlane > 2500.0f))
	{
		farPlane = wantedFar;
		if(vrv::messages::Readable(image + 0xa87b970, 4))
		{
			*reinterpret_cast<float *>(image + 0xa87b970) = -1.0f;
		}
	}
}

}

void Update(bool editorOpen)
{
	auto &s = Shared();
	s.open = editorOpen;
	if(!s.image) s.image = vrv::messages::VerifiedImage(GetModuleHandleW(nullptr));
	if(editorOpen)
	{
		LiftZoomLimit();
		KeepEditorFrustum(s.image);
	}
	if(!editorOpen || s.thread.load()) return;
	HMODULE module = nullptr;
	if(!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS, reinterpret_cast<LPCWSTR>(&MouseHook), &module)) return;
	s.image = vrv::messages::VerifiedImage(GetModuleHandleW(nullptr));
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
