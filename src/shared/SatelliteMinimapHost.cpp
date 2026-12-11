// Satellite minimap turned with the camera (T-645). In VRV's Satellite views
// (any preset but Game) the engine's minimap turns so the camera's heading
// points up (SatelliteMinimap.h). Three public 2.0.185 places carry it:
//   WorldToMap 0x1a91c1 (every blip, the view frame) - wrapped at its entry;
//   the black backdrop quad's unlock 0x1a7d51 (ECX = its vertices), hidden
//     or, with the player's sat.mapframe, turned with the map as its frame;
//   the terrain quad's unlock call 0x1a7f22 (EDX = its 4 filled vertices);
//   the map click's two cursor reads 0x1a9865 / 0x1a98a9 (screen -> map).
// The turn is decided once per drawn map (the quad) and used by the points and
// the click until the next one. Local drawing and the camera jump only: no
// simulation state, order or save field is touched.
#include <ScriptUtils.h>
#pragma push_macro("RGB")
#undef RGB
#include <Windows.h>
#pragma pop_macro("RGB")

#include "SatelliteMinimap.h"
#include "SatelliteMinimapCode.h"
#include "SatelliteMinimapHost.h"
#include "SatelliteRtsHost.h"
#include "EngineMessages.h"
#include "VrvLog.h"

#include <chrono>
#include <cstdint>
#include <cstring>

namespace vrv { namespace satmap {
namespace {

constexpr DWORD kRvaWorldToMap   = 0x1a91c1;
constexpr DWORD kRvaFrameCorner  = 0x1a8fc7; // call WorldToMap: a corner of the camera's view frame
constexpr DWORD kRvaBackdropUnlock = 0x1a7d51; // mov ecx, [ebp-8]; call VertexBuffer::Unlock (backdrop)
constexpr DWORD kRvaBackdropResume = 0x1a7d59;
constexpr DWORD kRvaQuadUnlock   = 0x1a7f22; // call VertexBuffer::Unlock after the terrain quad
constexpr DWORD kRvaUnlock       = 0x2c76c0;
constexpr DWORD kRvaClickReadX   = 0x1a9865; // call ReadCursorX
constexpr DWORD kRvaClickReadY   = 0x1a98a9; // call ReadCursorY
constexpr DWORD kRvaClickPressed = 0x1a9858; // call the map button's pressed-state test
constexpr DWORD kRvaPressedFn    = 0x323465; // ICButton::GetValue, AL
constexpr DWORD kRvaCursorXFn    = 0x314830;
constexpr DWORD kRvaCursorYFn    = 0x314806;
constexpr DWORD kRvaMapScaleY    = 0x828104; // the first global WorldToMap reads
constexpr DWORD kRvaMapRect      = 0x4aa0d8; // int left, top, right, bottom
constexpr DWORD kRvaMapButton    = 0x4aa0e8; // ICButton* that receives clicks on the panel
constexpr DWORD kRvaUiMouseCapture = 0xa89214; // generation-checked IControl mouse-capture weak ref
constexpr DWORD kRvaYawSmooth    = 0xa87b954; // Satellite camera yaw, radians
constexpr DWORD kRvaViewportRect = 0x5fc270; // int left, top, right, bottom: the game's view
constexpr int   kQuadStride      = 0x20;
constexpr std::size_t kCodeBytes = 640;

constexpr unsigned char kPrologue[5] = {0x55, 0x8b, 0xec, 0x51, 0x51};
// mov [edx+0x7c], 1.0: the quad's last vertex field, just before the unlock call.
constexpr unsigned char kQuadTail[7] = {0xc7, 0x42, 0x7c, 0x00, 0x00, 0x80, 0x3f};
// mov [ecx+0x7c], 1.0 then mov ecx, [ebp-8] before the backdrop's unlock call.
constexpr unsigned char kBackdropTail[7] = {0xc7, 0x41, 0x7c, 0x00, 0x00, 0x80, 0x3f};
constexpr unsigned char kBackdropReplay[3] = {0x8b, 0x4d, 0xf8};

using CursorFn = int(__cdecl *)();

struct Site {
    unsigned char *at = nullptr;
    int            size = 5;
    unsigned char  saved[8] = {};
    unsigned char  patch[8] = {};
};

struct State {
    unsigned char *image = nullptr;
    unsigned char *code  = nullptr;
    Site           sites[7];
    Turn           turn;
    MapDragState   drag;
    bool           frame = false;
    float          margin = 0.f; // the backdrop's border past the panel, pixels
    bool           logged = false;
    bool           buttonTurned = false;
    // P1-B03: Avoid redundant sin/cos + FitButton recompute when ObserveQuad
    // immediately follows ObserveBackdrop or when camera yaw/rect are unchanged.
    bool           cacheValid = false;
    bool           cacheWanted = false;
    bool           cacheFrame = false;
    float          cacheYaw = 0.f;
    float          cacheMargin = 0.f;
    int            cacheRect[4] = {};
    float          cacheScreen[4] = {};
    std::uint64_t  decideCalls = 0;
    std::uint64_t  decideRebuilds = 0;
    std::uint64_t  turnPoints = 0;
} g;

using PressedFn = unsigned char(__thiscall *)(void *);

bool CallsTo(const unsigned char *site, const unsigned char *target) {
    if (!vrv::messages::Readable(site, 5) || site[0] != 0xe8) return false;
    std::int32_t rel = 0;
    std::memcpy(&rel, site + 1, 4);
    return site + 5 + rel == target;
}

bool WriteSite(Site &site, unsigned char *at, unsigned char opcode, const void *target, int size = 5) {
    site.size = size;
    std::memset(site.patch, 0x90, sizeof(site.patch));
    site.patch[0] = opcode;
    const auto rel = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(target) -
                                                reinterpret_cast<std::uintptr_t>(at + 5));
    std::memcpy(site.patch + 1, &rel, 4);
    std::memcpy(site.saved, at, size);
    DWORD old = 0;
    if (!VirtualProtect(at, size, PAGE_EXECUTE_READWRITE, &old)) return false;
    std::memcpy(at, site.patch, size);
    const bool flushed = FlushInstructionCache(GetCurrentProcess(), at, size) != FALSE;
    DWORD ignored = 0;
    VirtualProtect(at, size, old, &ignored);
    site.at = at;
    return flushed;
}

bool RestoreSite(Site &site) {
    if (!site.at) return true;
    if (!vrv::messages::Readable(site.at, site.size) || std::memcmp(site.at, site.patch, site.size)) return false;
    DWORD old = 0;
    if (!VirtualProtect(site.at, site.size, PAGE_EXECUTE_READWRITE, &old)) return false;
    std::memcpy(site.at, site.saved, site.size);
    FlushInstructionCache(GetCurrentProcess(), site.at, site.size);
    DWORD ignored = 0;
    VirtualProtect(site.at, site.size, old, &ignored);
    site.at = nullptr;
    return true;
}

// In a VRV Satellite view (not the Game preset); `frame` the player's
// sat.mapframe then. One settings read per drawn quad.
bool Wanted(bool &frame) {
    frame = false;
    if (!satrts::HooksActive() || !satrts::IsSatelliteActive()) return false;
    const satrts::Settings s = satrts::CurrentSettings();
    frame = s.mapFrame != 0;
    return s.viewPreset != satrts::VIEW_GAME;
}

// The screen the turned map's tips stay on: the game's view, none (no
// shift) if it reads as nothing usable.
void Screen(float &left, float &top, float &right, float &bottom) {
    const int *view = reinterpret_cast<const int *>(g.image + kRvaViewportRect);
    left = top = right = bottom = 0.f;
    if (view[0] < 0 || view[1] < 0 || view[2] <= view[0] || view[3] <= view[1] || view[2] > 32768 || view[3] > 32768)
        return;
    left = static_cast<float>(view[0]);
    top = static_cast<float>(view[1]);
    right = static_cast<float>(view[2]);
    bottom = static_cast<float>(view[3]);
}

// The native click target is an ICButton with an axis-aligned frame at +0xe0.
// Its frame is local to its position (+0x14c/+0x150 on itself and its parents);
// while the map is turned the frame becomes the diamond's box, so the engine
// delivers presses at its tips. The click is still checked against the diamond
// in MapPressed, so the empty corners of that box do nothing.
bool LiveImage() {
    return g.image && g.image == reinterpret_cast<const unsigned char *>(GetModuleHandleW(nullptr));
}

bool AbsoluteOffset(const unsigned char *control, int &x, int &y) {
    x = y = 0;
    const bool live = LiveImage();
    for (int depth = 0; control && depth < 16; ++depth) {
        if (live ? (reinterpret_cast<std::uintptr_t>(control) < 0x10000u) : !vrv::messages::Readable(control, 0x158)) return false;
        x += *reinterpret_cast<const int *>(control + 0x14c);
        y += *reinterpret_cast<const int *>(control + 0x150);
        control = *reinterpret_cast<unsigned char *const *>(control + 0x154);
    }
    return control == nullptr;
}

void FitButton() {
    auto *slot = reinterpret_cast<unsigned char **>(g.image + kRvaMapButton);
    unsigned char *button = *slot;
    const bool live = LiveImage();
    if (!button || (live ? (reinterpret_cast<std::uintptr_t>(button) < 0x10000u) : !vrv::messages::Readable(button, 0x158))) return;
    int ax = 0, ay = 0;
    if (!AbsoluteOffset(button, ax, ay)) return;
    float left, top, right, bottom;
    if (g.turn.on) {
        Bounds(g.turn, left, top, right, bottom);
    } else {
        const int *rect = reinterpret_cast<const int *>(g.image + kRvaMapRect);
        left = static_cast<float>(rect[0]);
        top = static_cast<float>(rect[1]);
        right = static_cast<float>(rect[2]);
        bottom = static_cast<float>(rect[3]);
    }
    const int frame[4] = {static_cast<int>(Whole(left - ax)), static_cast<int>(Whole(top - ay)),
                          static_cast<int>(Whole(right - ax)), static_cast<int>(Whole(bottom - ay))};
    std::memcpy(button + 0xe0, frame, sizeof(frame));
}

bool GameForeground() {
    HWND fg = GetForegroundWindow();
    if (!fg) return false;
    DWORD pid = 0;
    GetWindowThreadProcessId(fg, &pid);
    return pid == GetCurrentProcessId();
}

// T-997: if the minimap ICButton retained UI mouse capture after LMB was
// released (Alt+Tab, cursor leaving window, or empty-corner press), release
// that stuck capture so the cursor never glues to the minimap.
void ReleaseStuckMapCapture() {
    if (!g.image) return;
    // P1-B03: Fast pointer check before Win32 GetAsyncKeyState/GetForegroundWindow
    // syscalls (avoids 6 syscalls per frame when the minimap has no mouse capture).
    auto *slot = reinterpret_cast<const void *const *>(g.image + kRvaMapButton);
    const void *mapBtn = *slot;
    unsigned char *ref = g.image + kRvaUiMouseCapture;
    const void *captured = *reinterpret_cast<const void *const *>(ref + 8);
    const bool hasMapCapture = (mapBtn != nullptr && captured == mapBtn);
    if (!hasMapCapture && !g.drag.active && !g.drag.prevButtonDown) return;
    const bool anyBtn = ((GetAsyncKeyState(VK_LBUTTON) | GetAsyncKeyState(VK_RBUTTON) | GetAsyncKeyState(VK_MBUTTON)) & 0x8000) != 0;
    if (anyBtn && GameForeground()) return;
    g.drag.Reset();
    if (!hasMapCapture) return;
    const auto *genPtr = *reinterpret_cast<const unsigned *const *>(ref + 4);
    const bool live = LiveImage();
    if (!genPtr || (live ? (reinterpret_cast<std::uintptr_t>(genPtr) < 0x10000u) : !vrv::messages::Readable(genPtr, sizeof(*genPtr))) ||
        *genPtr != *reinterpret_cast<const unsigned *>(ref)) return;
    std::memset(ref, 0, 12);
}

// The drawn map decides the turn: its backdrop and its terrain quad come in
// that order each frame; the points and the click use the last decision.
void DecideTurn() {
    ++g.decideCalls;
    ReleaseStuckMapCapture();
    const int *rect = reinterpret_cast<const int *>(g.image + kRvaMapRect);
    const float yaw = *reinterpret_cast<const float *>(g.image + kRvaYawSmooth);
    bool frame = false;
    const bool wanted = Wanted(frame);
    float sl = 0.f, st = 0.f, sr = 0.f, sb = 0.f;
    if (wanted) Screen(sl, st, sr, sb);
    const float m = frame ? g.margin : 0.f;
    if (g.cacheValid && g.cacheWanted == wanted && g.cacheFrame == frame &&
        g.cacheYaw == yaw && g.cacheMargin == m &&
        std::memcmp(g.cacheRect, rect, sizeof(g.cacheRect)) == 0 &&
        g.cacheScreen[0] == sl && g.cacheScreen[1] == st &&
        g.cacheScreen[2] == sr && g.cacheScreen[3] == sb) {
        return;
    }
    ++g.decideRebuilds;
    g.cacheValid = true;
    g.cacheWanted = wanted;
    g.cacheFrame = frame;
    g.cacheYaw = yaw;
    g.cacheMargin = m;
    std::memcpy(g.cacheRect, rect, sizeof(g.cacheRect));
    g.cacheScreen[0] = sl; g.cacheScreen[1] = st; g.cacheScreen[2] = sr; g.cacheScreen[3] = sb;
    // With the frame its tip, not the map's, touches the screen's edge: the
    // panel grows by the border on every side, so its centre stays.
    g.turn = Make(wanted, yaw, static_cast<float>(rect[0]) - m, static_cast<float>(rect[1]) - m,
                  static_cast<float>(rect[2]) + m, static_cast<float>(rect[3]) + m, sl, st, sr, sb);
    g.frame = g.turn.on && frame;
    if (g.turn.on && !g.logged) {
        g.logged = true;
        VrvLog("Satellite minimap: turned with the camera (yaw %.1f deg, panel %d,%d..%d,%d, screen %.0f,%.0f..%.0f,%.0f, "
               "shift %.1f,%.1f, frame %s)",
               yaw * 57.29578f, rect[0], rect[1], rect[2], rect[3], sl, st, sr, sb, g.turn.ox, g.turn.oy,
               g.frame ? "on" : "off");
    }
    if (!g.turn.on) g.logged = false;
    if (g.turn.on || g.buttonTurned) {
        FitButton();
        g.buttonTurned = g.turn.on;
    }
}

// The backdrop is the panel grown by the engine's border on every side.
float BorderOf(const void *vertices) {
    if (!vertices) return 0.f;
    const int *rect = reinterpret_cast<const int *>(g.image + kRvaMapRect);
    const auto *bytes = static_cast<const unsigned char *>(vertices);
    float border = 0.f;
    for (int i = 0; i < 4; ++i) {
        const float *xy = reinterpret_cast<const float *>(bytes + i * kQuadStride);
        const float out[4] = {static_cast<float>(rect[0]) - xy[0], static_cast<float>(rect[1]) - xy[1],
                              xy[0] - static_cast<float>(rect[2]), xy[1] - static_cast<float>(rect[3])};
        for (float d : out) if (d > border) border = d;
    }
    return border <= 64.f ? border : 0.f;
}

void __cdecl ObserveBackdrop(void *vertices) {
    g.margin = BorderOf(vertices);
    DecideTurn();
    if (g.frame) TurnQuad(g.turn, vertices, 4, kQuadStride);
    else HideQuad(g.turn, vertices, 4, kQuadStride);
}

void __cdecl ObserveQuad(void *vertices) {
    DecideTurn();
    TurnQuad(g.turn, vertices, 4, kQuadStride);
}

float *__cdecl TurnPoint(float *out) {
    if (g.turn.on && out) {
        ++g.turnPoints;
        Forward(g.turn, out[0], out[1]);
        out[0] = Whole(out[0]);
        out[1] = Whole(out[1]);
    }
    return out;
}

// A corner of the view frame is where its ray meets the ground or else the
// far plane: with the Satellite view's far plane (T-676) a ray over the horizon
// ends kilometres off the map and its line would cross the screen.
float *__cdecl FrameCorner(float *out) {
    const int *rect = reinterpret_cast<const int *>(g.image + kRvaMapRect);
    if (out && rect[2] > rect[0] && rect[3] > rect[1]) {
        KeepInside(out[0], static_cast<float>(rect[0]), static_cast<float>(rect[2]));
        KeepInside(out[1], static_cast<float>(rect[1]), static_cast<float>(rect[3]));
    }
    return TurnPoint(out);
}

void RawCursor(int &x, int &y) {
    x = reinterpret_cast<CursorFn>(g.image + kRvaCursorXFn)();
    y = reinterpret_cast<CursorFn>(g.image + kRvaCursorYFn)();
}

void CursorOnMap(int &x, int &y) {
    RawCursor(x, y);
    if (!g.turn.on) return;
    float fx = static_cast<float>(x), fy = static_cast<float>(y);
    Inverse(g.turn, fx, fy);
    x = static_cast<int>(Whole(fx));
    y = static_cast<int>(Whole(fy));
}

int __cdecl ClickX() { int x = 0, y = 0; CursorOnMap(x, y); return x; }
int __cdecl ClickY() { int x = 0, y = 0; CursorOnMap(x, y); return y; }

// The map button's own pressed-state test, guarded against stuck capture (T-997)
// and empty-corner clicks outside the rotated diamond.
bool __fastcall MapPressed(void *self) {
    const unsigned char pressed = reinterpret_cast<PressedFn>(g.image + kRvaPressedFn)(self);
    const bool lmbDown = (GetAsyncKeyState(VK_LBUTTON) & 0x8000) != 0;
    const bool fg = GameForeground();
    if (!lmbDown || !fg) {
        ReleaseStuckMapCapture();
        g.drag.Reset();
        return false;
    }
    int x = 0, y = 0;
    bool inDiamond = true;
    if (g.turn.on) {
        RawCursor(x, y);
        inDiamond = Contains(g.turn, static_cast<float>(x), static_cast<float>(y));
    }
    return UpdateMapDrag(g.drag, pressed != 0, lmbDown, fg, g.turn.on, inDiamond);
}

void Release() {
    if (g.decideCalls > 0) {
        VrvLog("Satellite minimap profile: decideCalls=%llu rebuilds=%llu turnedPoints=%llu",
            static_cast<unsigned long long>(g.decideCalls),
            static_cast<unsigned long long>(g.decideRebuilds),
            static_cast<unsigned long long>(g.turnPoints));
    }
    bool restored = true;
    for (int i = 6; i >= 0; --i) restored = RestoreSite(g.sites[i]) && restored;
    // The code page stays mapped if a site could not be put back.
    if (restored && g.code) VirtualFree(g.code, 0, MEM_RELEASE);
    if (!restored) VrvLog("Satellite minimap: native sites changed; code page kept");
    g = State();
}

} // namespace

void Install() {
    if (g.image) return;
    unsigned char *image = vrv::messages::VerifiedImage(GetModuleHandleW(nullptr));
    if (!image) return;
    unsigned char *entry = image + kRvaWorldToMap;
    const auto scaleY = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(image + kRvaMapScaleY));
    unsigned char expected[13] = {0x55, 0x8b, 0xec, 0x51, 0x51, 0xf3, 0x0f, 0x10, 0x0d};
    std::memcpy(expected + 9, &scaleY, 4);
    unsigned char *quad = image + kRvaQuadUnlock;
    unsigned char *backdrop = image + kRvaBackdropUnlock;
    if (!vrv::messages::Readable(entry, sizeof(expected)) || std::memcmp(entry, expected, sizeof(expected)) ||
        !vrv::messages::Readable(quad - sizeof(kQuadTail), sizeof(kQuadTail)) ||
        std::memcmp(quad - sizeof(kQuadTail), kQuadTail, sizeof(kQuadTail)) ||
        !CallsTo(quad, image + kRvaUnlock) ||
        !vrv::messages::Readable(backdrop - sizeof(kBackdropTail), sizeof(kBackdropTail) + 8) ||
        std::memcmp(backdrop - sizeof(kBackdropTail), kBackdropTail, sizeof(kBackdropTail)) ||
        std::memcmp(backdrop, kBackdropReplay, sizeof(kBackdropReplay)) ||
        !CallsTo(backdrop + sizeof(kBackdropReplay), image + kRvaUnlock) ||
        !CallsTo(image + kRvaFrameCorner, entry) ||
        !CallsTo(image + kRvaClickReadX, image + kRvaCursorXFn) ||
        !CallsTo(image + kRvaClickReadY, image + kRvaCursorYFn) ||
        !CallsTo(image + kRvaClickPressed, image + kRvaPressedFn) ||
        !vrv::messages::Readable(image + kRvaMapButton, sizeof(void *)) ||
        !vrv::messages::Readable(image + kRvaUiMouseCapture, 12)) {
        VrvLog("Satellite minimap: native signature mismatch; the map stays north-up");
        return;
    }
    HMODULE self = nullptr;
    if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_PIN,
                            reinterpret_cast<LPCWSTR>(&TurnPoint), &self)) return;
    auto *code = static_cast<unsigned char *>(VirtualAlloc(nullptr, kCodeBytes, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE));
    if (!code) return;
    std::memset(code, 0xcc, kCodeBytes);
    unsigned char *bridge = code, *wrapper = code + 32, *observer = code + 192, *hider = code + 320, *corner = code + 448;
    EmitBridge(bridge, kPrologue, sizeof(kPrologue), entry + sizeof(kPrologue));
    EmitPointWrapper(wrapper, bridge, reinterpret_cast<const void *>(&TurnPoint));
    EmitPointWrapper(corner, bridge, reinterpret_cast<const void *>(&FrameCorner));
    EmitVertexObserver(observer, reinterpret_cast<const void *>(&ObserveQuad), VERTS_IN_EDX, nullptr, 0,
                       image + kRvaUnlock, nullptr);
    EmitVertexObserver(hider, reinterpret_cast<const void *>(&ObserveBackdrop), VERTS_IN_ECX, kBackdropReplay,
                       sizeof(kBackdropReplay), image + kRvaUnlock, image + kRvaBackdropResume);
    DWORD old = 0;
    if (!VirtualProtect(code, kCodeBytes, PAGE_EXECUTE_READ, &old) || !FlushInstructionCache(GetCurrentProcess(), code, kCodeBytes)) {
        VirtualFree(code, 0, MEM_RELEASE);
        return;
    }
    g.image = image;
    g.code = code;
    // Callers first, the shared entry last.
    const bool ok = WriteSite(g.sites[0], image + kRvaClickReadX, 0xe8, reinterpret_cast<const void *>(&ClickX)) &&
                    WriteSite(g.sites[1], image + kRvaClickReadY, 0xe8, reinterpret_cast<const void *>(&ClickY)) &&
                    WriteSite(g.sites[2], quad, 0xe8, observer) &&
                    WriteSite(g.sites[3], backdrop, 0xe9, hider, 8) &&
                    WriteSite(g.sites[4], image + kRvaFrameCorner, 0xe8, corner) &&
                    WriteSite(g.sites[5], image + kRvaClickPressed, 0xe8, reinterpret_cast<const void *>(&MapPressed)) &&
                    WriteSite(g.sites[6], entry, 0xe9, wrapper);
    if (!ok) {
        VrvLog("Satellite minimap: patch failed; the map stays north-up");
        Release();
        return;
    }
    VrvLog("Satellite minimap: hooks installed (WorldToMap, backdrop, terrain quad, map click)");
}

void Remove() {
    if (g.image) Release();
}

Turn LastTurn() {
    return g.turn;
}

} } // namespace vrv::satmap
