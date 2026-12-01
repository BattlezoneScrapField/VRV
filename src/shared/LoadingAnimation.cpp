#include "LoadingAnimation.h"
#include "EngineMessages.h"
#include "VrvLog.h"
#include "MenuKeysSites.h"
#include <ScriptUtils.h>
#include <atomic>
#include <dxgi.h>
#include <memory>
#include <vector>
#include <wincodec.h>
#include <wrl/client.h>

#pragma comment(lib, "gdi32.lib")
#pragma comment(lib, "user32.lib")
#pragma comment(lib, "ole32.lib")
#pragma comment(lib, "windowscodecs.lib")

namespace vrv::loadinganimation {
namespace {
using Microsoft::WRL::ComPtr;
using menukeys::BytesMatch;
using menukeys::ReadU32;

// Public 2.0.185: LoadBar::Draw checks this byte before drawing. The
// loader clears it on leaving the loading screen, including cancellation.
constexpr DWORD kLoadFlag = 0x483522;
constexpr DWORD kLoadFlagCheck = 0x1a5cda;
constexpr DWORD kLoadTexture = 0x2c2310;
constexpr DWORD kVideoState = 0x5fc3e0;
constexpr DWORD kVideoStateRead = 0x2d6725;
constexpr DWORD kSwapChainRead = 0x2c380e;
constexpr unsigned kSwapChainOffset = 0x18;
constexpr unsigned kUiScaled = 0x800;
constexpr size_t kMaxAtlasBytes = 6 * 1024 * 1024;

unsigned char* g_Image = nullptr;
bool g_NativeOff = false;
HANDLE g_Wake = nullptr;
std::atomic<bool> g_DesktopReady{false};
std::atomic<HWND> g_Window{nullptr};
std::atomic<int> g_BarHeight{0};
std::atomic<ULONGLONG> g_Started{0};
// The engine's own load flag and the bar's draws are both the load's clock.
// The bar alone is not enough: the mission-DLL screen (the owner's report)
// shows the splash and its text but draws no bar, so its flag is the only
// signal the overlay gets while that screen is up.
std::atomic<ULONGLONG> g_LastDraw{0};
// The last moment either signal said "loading". An episode begins only after
// a real gap: a slow loader step between two bar draws must not restart the
// emblem at frame 0, which the owner saw as "it flashes and plays again".
std::atomic<ULONGLONG> g_LoadSeen{0};
constexpr ULONGLONG kDrawWindowMs = 500;
constexpr ULONGLONG kEpisodeGapMs = 4000;
constexpr ULONGLONG kHoldMs = 1500;
constexpr ULONGLONG kFirstFrameMs = 1000 / kFps; // frame 0 is almost empty; start at 1

LRESULT CALLBACK OverlayProc(HWND window, UINT message, WPARAM wParam, LPARAM lParam)
{
    if(message == WM_NCHITTEST) return HTTRANSPARENT;
    if(message == WM_MOUSEACTIVATE) return MA_NOACTIVATE;
    return DefWindowProcW(window, message, wParam, lParam);
}

struct AtlasBitmap {
    HDC dc = CreateCompatibleDC(nullptr);
    HBITMAP bitmap = nullptr;
    HGDIOBJ previous = nullptr;

    ~AtlasBitmap()
    {
        if(previous) SelectObject(dc, previous);
        if(bitmap) DeleteObject(bitmap);
        if(dc) DeleteDC(dc);
    }

    bool Decode(std::vector<BYTE>& bytes)
    {
        ComPtr<IWICImagingFactory> factory;
        ComPtr<IWICStream> stream;
        ComPtr<IWICBitmapDecoder> decoder;
        ComPtr<IWICBitmapFrameDecode> frame;
        ComPtr<IWICFormatConverter> pixels;
        UINT width = 0, height = 0;
        if(!dc || FAILED(CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&factory))) ||
            FAILED(factory->CreateStream(&stream)) ||
            FAILED(stream->InitializeFromMemory(bytes.data(), static_cast<DWORD>(bytes.size()))) ||
            FAILED(factory->CreateDecoderFromStream(stream.Get(), nullptr, WICDecodeMetadataCacheOnLoad, &decoder)) ||
            FAILED(decoder->GetFrame(0, &frame)) || FAILED(frame->GetSize(&width, &height)) ||
            width != kAtlasW || height != kAtlasH ||
            FAILED(factory->CreateFormatConverter(&pixels)) ||
            FAILED(pixels->Initialize(frame.Get(), GUID_WICPixelFormat32bppPBGRA, WICBitmapDitherTypeNone,
                nullptr, 0, WICBitmapPaletteTypeCustom))) return false;

        BITMAPINFO info = {};
        info.bmiHeader.biSize = sizeof(info.bmiHeader);
        info.bmiHeader.biWidth = static_cast<LONG>(width);
        info.bmiHeader.biHeight = -static_cast<LONG>(height);
        info.bmiHeader.biPlanes = 1;
        info.bmiHeader.biBitCount = 32;
        void* data = nullptr;
        bitmap = CreateDIBSection(dc, &info, DIB_RGB_COLORS, &data, nullptr, 0);
        if(!bitmap || FAILED(pixels->CopyPixels(nullptr, width * 4, width * height * 4, static_cast<BYTE*>(data))))
            return false;
        previous = SelectObject(dc, bitmap);
        return previous != nullptr;
    }
};

struct DesktopWork {
    std::vector<BYTE> bytes;
    HMODULE module = nullptr;
};

bool DesktopBounds(HWND game, RECT& screen)
{
    if(!game || GetForegroundWindow() != game || IsIconic(game) || !GetClientRect(game, &screen))
        return false;
    POINT origin = {};
    if(!ClientToScreen(game, &origin)) return false;
    OffsetRect(&screen, origin.x, origin.y);
    return true;
}

// The engine's byte the loader sets for the whole loading screen and clears
// when it leaves it, including cancellation (the same byte LoadBar::Draw
// checks before drawing).
bool EngineLoading()
{
    const auto* image = g_Image;
    if(!image) return false;
    __try { return *(image + kLoadFlag) != 0; }
    __except(EXCEPTION_EXECUTE_HANDLER) { return false; }
}

HWND SafeWindowedGame();

void AnimateWindow(HWND overlay, HDC atlas)
{
    bool visible = false;
    unsigned shownFrame = kFrames;
    RECT shown = {};
    for(;;) {
        const auto now = GetTickCount64();
        const auto last = g_LastDraw.load();
        const bool barDraw = last && now - last < kDrawWindowMs;
        const bool loading = barDraw || EngineLoading();
        const auto seen = g_LoadSeen.load();
        if(loading) {
            // A new loading screen only after a real absence; the engine's
            // flag can drop for a frame between loader steps.
            if(seen == 0 || now - seen > kEpisodeGapMs)
                g_Started.store(now > kFirstFrameMs ? now - kFirstFrameMs : 1);
            g_LoadSeen.store(now);
        }
        // Hold the overlay across a bar-less step of the same load, so the
        // emblem does not vanish and start again on the next bar draw.
        const bool held = loading || (seen && now - seen < kHoldMs);
        HWND game = g_Window.load();
        if(held && !game) {
            game = SafeWindowedGame();
            if(game) g_Window.store(game);
        }
        RECT screen = {};
        const bool haveScreen = held && DesktopBounds(game, screen);
        const RECT box = Place(screen, g_BarHeight.load());
        if(haveScreen && box.top >= screen.top && box.right <= screen.right) {
            const auto started = g_Started.load();
            const unsigned frame = FrameAt(now >= started ? now - started : 0);
            if(!visible || frame != shownFrame || !EqualRect(&box, &shown)) {
                POINT target = {box.left, box.top};
                POINT source = FrameOrigin(frame);
                SIZE size = {kSideW, kSideH};
                BLENDFUNCTION blend = {AC_SRC_OVER, 0, 255, AC_SRC_ALPHA};
                if(UpdateLayeredWindow(overlay, nullptr, &target, &size, atlas, &source, 0, &blend, ULW_ALPHA)) {
                    if(!visible) SetWindowPos(overlay, HWND_TOPMOST, 0, 0, 0, 0,
                        SWP_SHOWWINDOW | SWP_NOACTIVATE | SWP_NOMOVE | SWP_NOSIZE);
                    static bool told = false;
                    if(!visible && !told) {
                        told = true;
                        VrvLog("Loading animation: windowed overlay shows %ldx%ld at %ld,%ld", size.cx, size.cy, box.left, box.top);
                    }
                    visible = true;
                    shown = box;
                    shownFrame = frame;
                }
            }
        } else if(visible) {
            ShowWindow(overlay, SW_HIDE);
            visible = false;
        }
        // No timeout based on the progress bar's draws. In windowed modes the
        // compositor can present this window even while the loader is blocked;
        // outside a load the flag is polled at a tenth of a second so a new
        // loading screen starts the emblem without waiting for a bar frame.
        const DWORD wait = MsgWaitForMultipleObjects(1, &g_Wake, FALSE, held ? 16 : 100, QS_ALLINPUT);
        if(wait == WAIT_FAILED) return;
        MSG msg = {};
        while(PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            if(msg.message == WM_QUIT) return;
            DispatchMessageW(&msg);
        }
    }
}

DWORD WINAPI RunDesktop(void* data)
{
    std::unique_ptr<DesktopWork> work(static_cast<DesktopWork*>(data));
    if(FAILED(CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED))) return 0;
    {
        AtlasBitmap atlas;
        if(atlas.Decode(work->bytes)) {
            const HMODULE module = work->module;
            work.reset();
            const wchar_t name[] = L"VRV.LoadingAnimation";
            WNDCLASSW wc = {};
            wc.lpfnWndProc = OverlayProc;
            wc.hInstance = module;
            wc.lpszClassName = name;
            if(RegisterClassW(&wc)) {
                const HWND window = CreateWindowExW(WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_NOACTIVATE | WS_EX_TOOLWINDOW,
                    name, L"", WS_POPUP, 0, 0, kSideW, kSideH, nullptr, nullptr, module, nullptr);
                if(window) {
                    g_DesktopReady.store(true);
                    AnimateWindow(window, atlas.dc);
                    g_DesktopReady.store(false);
                    DestroyWindow(window);
                }
                UnregisterClassW(name, module);
            }
        }
    }
    CoUninitialize();
    return 0;
}

HWND WindowedGame()
{
    const auto* video = *reinterpret_cast<const unsigned char* const*>(g_Image + kVideoState);
    if(!video) return nullptr;
    auto* chain = *reinterpret_cast<IDXGISwapChain* const*>(video + kSwapChainOffset);
    BOOL fullscreen = TRUE;
    DXGI_SWAP_CHAIN_DESC desc = {};
    if(!chain || FAILED(chain->GetFullscreenState(&fullscreen, nullptr)) || fullscreen ||
        FAILED(chain->GetDesc(&desc))) return nullptr;
    return desc.OutputWindow;
}

void NativeDraw(const RECT& box, unsigned frame, void* texture)
{
    if(!texture) return;
    const POINT origin = FrameOrigin(frame);
    constexpr float width = kAtlasW;
    constexpr float height = kAtlasH;
    const float uv[4] = {origin.x / width, origin.y / height,
        (origin.x + kSideW) / width, (origin.y + kSideH) / height};
    const void* where = &box;
    const void* coords = uv;
    void* draw = g_Image + menukeys::kRVA_DRAW_RECT;
    auto* flags = reinterpret_cast<unsigned*>(g_Image + menukeys::kRVA_UI_FLAGS);
    const unsigned saved = *flags;
    *flags = saved & ~kUiScaled;
    __try {
        __asm {
            push 0
            push 0
            push coords
            push -1
            push -1
            mov ecx, where
            mov edx, texture
            call draw
            add esp, 0x14
        }
    } __finally {
        *flags = saved;
    }
}

// Resolve the engine's current texture by name (0x2c2310) on each native draw
// instead of caching a raw Texture* from startup: mission transitions and video
// resets purge and recycle texture slots, so a startup pointer can alias an
// unrelated mission texture (or freed memory). Valid while +0x90 is non-null.
void* ResolveNativeTexture(unsigned char* image)
{
    if(!image) return nullptr;
    using LoadTexture = void* (__cdecl*)(int, int, const char*, int, int, int);
    __try {
        // Same load arguments as the engine's intro.dds.
        void* tex = reinterpret_cast<LoadTexture>(image + kLoadTexture)(0, 0, kAsset, 0x5b, 1, 0);
        const auto* bytes = static_cast<const unsigned char*>(tex);
        if(!bytes || !messages::Readable(bytes + 0x90, 4) ||
            *reinterpret_cast<const int*>(bytes + 0x90) == 0)
            return nullptr;
        return tex;
    } __except(EXCEPTION_EXECUTE_HANDLER) {
        return nullptr;
    }
}

HWND SafeWindowedGame()
{
    __try { return WindowedGame(); }
    __except(EXCEPTION_EXECUTE_HANDLER) { return nullptr; }
}

bool CheckSites(const unsigned char* image, unsigned base)
{
    return BytesMatch(image + kLoadFlagCheck, "80 3d ?? ?? ?? ?? 00") &&
        ReadU32(image + kLoadFlagCheck + 2) == base + kLoadFlag &&
        BytesMatch(image + kVideoStateRead, "a1 ?? ?? ?? ?? 85 c0") &&
        ReadU32(image + kVideoStateRead + 1) == base + kVideoState &&
        BytesMatch(image + kSwapChainRead, "8b 46 18 8b 35") &&
        BytesMatch(image + kLoadTexture, "55 8b ec 81 ec 0c 01 00 00") &&
        BytesMatch(image + menukeys::kRVA_DRAW_RECT, "53 8b dc 51 51 83 e4 f0");
}
}

void Prepare(unsigned char* image)
{
    if(g_Image) return;
    if(!CheckSites(image, reinterpret_cast<unsigned>(image)))
    {
        VrvLog("Loading animation: off, the game's code differs at the load, video, texture or rect site");
        return;
    }
    try {
        size_t size = 0;
        if(!DoesFileExist(kAsset)) { VrvLog("Loading animation: off, %s is not mounted", kAsset); return; }
        LoadFile(kAsset, nullptr, size);
        if(!size || size > kMaxAtlasBytes) { VrvLog("Loading animation: off, %s is %zu bytes", kAsset, size); return; }
        auto work = std::make_unique<DesktopWork>();
        work->bytes.resize(size);
        if(!LoadFile(kAsset, work->bytes.data(), size) || !size || size > work->bytes.size())
        {
            VrvLog("Loading animation: off, %s could not be read", kAsset);
            return;
        }
        work->bytes.resize(size);
        g_Image = image;
        void* initialTexture = ResolveNativeTexture(image);
        g_Window.store(SafeWindowedGame());
        VrvLog("Loading animation: %s %zu bytes, atlas %u frames of %dx%d at %u fps, native texture %s",
            kAsset, size, kFrames, kSideW, kSideH, kFps, initialTexture ? "loaded" : "NOT loaded (exclusive fullscreen only)");
        if(!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
            reinterpret_cast<LPCWSTR>(&RunDesktop), &work->module)) return;
        g_Wake = CreateEventW(nullptr, FALSE, FALSE, nullptr);
        if(!g_Wake) return;
        auto* data = work.release();
        if(HANDLE thread = CreateThread(nullptr, 0, RunDesktop, data, 0, nullptr)) {
            CloseHandle(thread);
        } else {
            work.reset(data);
            CloseHandle(g_Wake);
            g_Wake = nullptr;
        }
    } catch(...) {
        OutputDebugStringA("VRV: loading animation could not be prepared\n");
        VrvLog("Loading animation: off, preparation failed");
    }
}

void Draw(const RECT& screen, int barHeight)
{
    if(!g_Image) return;
    const RECT box = Place(screen, barHeight);
    if(box.top < screen.top || box.right > screen.right) return;
    const auto now = GetTickCount64();
    g_LastDraw.store(now);
    const auto seen = g_LoadSeen.exchange(now);
    // Only a real gap starts a new load; sparse bar draws inside one load
    // keep the wall-clock frame instead of jumping back to the first one.
    // Check g_LoadSeen (not g_LastDraw) so EngineLoading() holding an active
    // load across a slow bar-less step never restarts the emblem mid-load.
    if(!seen || now - seen > kEpisodeGapMs)
        g_Started.store(now > kFirstFrameMs ? now - kFirstFrameMs : 1);
    __try {
        const HWND realWindow = WindowedGame();
        g_BarHeight.store(barHeight);
        g_Window.store(realWindow);
        if(g_Wake) SetEvent(g_Wake);
        const HWND window = g_DesktopReady.load() ? realWindow : nullptr;
        // Exclusive fullscreen keeps all drawing inside the engine. The same
        // wall-clock frame is used on its next present after a slow load step.
        const auto start = g_Started.load();
        if(!window && !g_NativeOff) {
            if(void* texture = ResolveNativeTexture(g_Image)) {
                static bool told = false;
                if(!told) {
                    told = true;
                    VrvLog("Loading animation: engine path draws %dx%d at %ld,%ld (bar %d high, screen %ld..%ld)",
                        kSideW, kSideH, box.left, box.top, barHeight, screen.left, screen.right);
                }
                NativeDraw(box, FrameAt(now >= start ? now - start : 0), texture);
            }
        }
    } __except(EXCEPTION_EXECUTE_HANDLER) {
        g_Window.store(nullptr);
        g_NativeOff = true;
    }
}

}
