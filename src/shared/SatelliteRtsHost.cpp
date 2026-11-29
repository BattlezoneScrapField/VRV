#include <ScriptUtils.h>
#pragma push_macro("RGB")
#undef RGB
#include <Windows.h>
#pragma pop_macro("RGB")

#include "SatelliteRtsHost.h"
#include "EngineCommandInput.h"
#include "EngineEvents.h"
#include "EngineCommandMarker.h"
#include "EngineMessages.h"
#include "GamePrefs.h"
#include "ProfilePath.h"
#include "VrvLog.h"

#include <atomic>
#include <cmath>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <mutex>
#include <string>
#include <vector>

#pragma comment(lib, "user32.lib")

namespace vrv { namespace satrts {

namespace {

// Verified Public BZCC 2.0.185 RVAs (SCOUT T-536, ImageBase-independent):
constexpr DWORD kRvaSatelliteUpdate     = 0x117c7b;
constexpr DWORD kRvaRegister3DOverlay   = 0x14f032;
constexpr DWORD kRvaUnregister3DOverlay = 0x14f047;
constexpr DWORD kRvaSetObjectSelected   = 0x15694b;
constexpr DWORD kRvaGetObjectBySeqNo    = 0x156c88;
constexpr DWORD kRvaPlayerWasdGate      = 0x1958c4;
constexpr DWORD kRvaCommandProcess      = 0x19f9bb;
constexpr DWORD kRvaRebuildSelection    = 0x1a2e15;
constexpr DWORD kRvaSetGroupSelected    = 0x1a304e;
constexpr DWORD kRvaSatelliteControl   = 0x1b2455;

// Verified Public BZCC 2.0.185 data RVAs:
constexpr DWORD kRvaLocalTeam           = 0x45d72c;
constexpr DWORD kRvaCurWorld            = 0x45d730;
constexpr DWORD kRvaLocalWorld          = 0x45d740;
constexpr DWORD kRvaCurUser             = 0x45d768;
constexpr DWORD kRvaDefHeight           = 0x467eb4;
constexpr DWORD kRvaMinHeight           = 0x467eb8;
constexpr DWORD kRvaMaxHeight           = 0x467ebc;
constexpr DWORD kRvaDefZoom             = 0x467ec0;
constexpr DWORD kRvaMinZoom             = 0x467ec4;
constexpr DWORD kRvaMaxZoom             = 0x467ec8;
constexpr DWORD kRvaTerrainMaxZ         = 0x483dd8;
constexpr DWORD kRvaTerrainMinZ         = 0x483ddc;
constexpr DWORD kRvaTerrainMaxX         = 0x483de0;
constexpr DWORD kRvaTerrainMinX         = 0x483de4;
constexpr DWORD kRvaCmdLClick           = 0x48d990;
constexpr DWORD kRvaCmdRClick           = 0x48d991;
// Reticle::Process (0x1b1927) records the LMB press point here on cmd_lclick
// and opens the box once the held span exceeds 100 px²; X < 0 disables it.
constexpr DWORD kRvaBoxStartX           = 0x476ca8; // float, client px
constexpr DWORD kRvaBoxStartY           = 0x476cac;
constexpr DWORD kRvaCommandMenuMode     = 0x48ed70;
constexpr DWORD kRvaActiveTerminal      = 0x4b0e24; // Handle[world]: the logged-in terminal, 0 when none
constexpr DWORD kRvaSelectionDirty      = 0x4a3f19;
constexpr DWORD kRvaMaxGroups           = 0x4a3f1c;
constexpr DWORD kRvaGroupMembers        = 0x4a3f30;
constexpr DWORD kRvaSelectedUnits       = 0x4a5860;
constexpr DWORD kRvaSelectedCount       = 0x4a773c;
constexpr DWORD kRvaGroupCounts         = 0x4a9b20;
constexpr DWORD kRvaPointedHandle       = 0x4b0e0c;
constexpr DWORD kRvaTerrainHitValid     = 0x4b0e14;
constexpr DWORD kRvaDragBoxActive       = 0x4b0e15;
constexpr DWORD kRvaNavEditFocused      = 0x4b0e34;
constexpr DWORD kRvaSimClockPtr         = 0x4c8e18;
constexpr DWORD kRvaViewportRect        = 0x5fc270; // int[4]: L, T, R, B
constexpr DWORD kRvaFocusTarget         = 0x6d84fc; // float[3]: X, Y, Z
constexpr DWORD kRvaFocusSmooth         = 0x6d8508; // float[3]: X, Y, Z
constexpr DWORD kRvaInputThrottleUp     = 0x8062e8; // W
constexpr DWORD kRvaInputThrottleDown   = 0x8062e9; // S
constexpr DWORD kRvaInputStrafeRight    = 0x8062ea; // D
constexpr DWORD kRvaInputStrafeLeft     = 0x8062eb; // A
constexpr DWORD kRvaTerrainHitPos       = 0x82813c; // float[3]
constexpr DWORD kRvaCursorX             = 0xa860394;
constexpr DWORD kRvaCursorY             = 0xa860398;
constexpr DWORD kRvaUiMouseOver         = 0xa8987c; // native generation-checked IControl reference
constexpr DWORD kRvaUiMouseCapture      = 0xa89214;
constexpr DWORD kRvaUiModal             = 0xa88b4c;
constexpr DWORD kRvaUiKeyFocus          = 0xa891bc; // generation-checked IControl with the keyboard
constexpr DWORD kRvaEditVtable          = 0x41b788; // ICEdit, MenuKeysSites.h kCLASSES
constexpr DWORD kRvaUiRoot              = 0xa8ee2dc; // desktop/root IControl*
constexpr DWORD kRvaViewModeTable       = 0xa87b730; // uint32[world], 4 == SATELLITE
constexpr DWORD kRvaViewCommandRing     = 0xa87b740; // int[128]: the view requests the game consumes
constexpr DWORD kRvaViewCommandPending  = 0xa87c0a8; // byte: a request is waiting in the ring
constexpr DWORD kRvaPitchSmooth         = 0xa87b948;
constexpr DWORD kRvaPitchTarget         = 0xa87b944;
constexpr DWORD kRvaMinPitch            = 0xa87b94c;
constexpr DWORD kRvaMaxPitch            = 0x467e68;
constexpr DWORD kRvaDefaultPitch        = 0x46760c;
constexpr DWORD kRvaMinYaw              = 0x467e6c;
constexpr DWORD kRvaMaxYaw              = 0x467eb0;
constexpr DWORD kRvaYawTarget           = 0xa87b950;
constexpr DWORD kRvaDefaultYaw          = 0xa87b958;
constexpr DWORD kRvaCameraOwner         = 0x4c2ec0;
constexpr DWORD kRvaCameraRecord        = 0x5fc298; // the camera SatelliteView::Update works on
constexpr DWORD kRvaLastFieldOfView     = 0xa87b970; // the view rebuilds its projection when the zoom leaves this
constexpr DWORD kRvaOrbitInput          = 0x48e1cc; // pitch +,-,reset; yaw -,+,reset; zoom +,-,reset
constexpr DWORD kRvaNativePanX          = 0x8062d8; // signed native camera axes
constexpr DWORD kRvaNativePanY          = 0x8062dc;
constexpr DWORD kRvaYawSmooth           = 0xa87b954;
constexpr DWORD kRvaHeightTarget        = 0xa87b95c;
constexpr DWORD kRvaHeightSmooth        = 0xa87b960;
constexpr DWORD kRvaZoomTarget          = 0xa87b964;
constexpr DWORD kRvaZoomSmooth          = 0xa87b968;

constexpr unsigned char kPrologue6Std[6] = { 0x55, 0x8b, 0xec, 0x83, 0xe4, 0xf0 };
constexpr unsigned char kReg3DSig[5]     = { 0x8b, 0xc1, 0x8b, 0x0d };
constexpr unsigned char kSatelliteControlEntry[8] = { 0x55, 0x8b, 0xec, 0xb8, 0x2f, 0x92, 0x6b, 0x3a };

struct InlineDetour6 {
    unsigned char *entry  = nullptr;
    unsigned char *bridge = nullptr;
    unsigned char  saved[6] = {};
    unsigned char  patch[6] = {};

    bool Install(unsigned char *target, const unsigned char expected[6], const void *detourFn) {
        using vrv::messages::Readable;
        if (entry) return Readable(entry, 6) && !std::memcmp(entry, patch, 6);
        if (!target || !detourFn || !Readable(target, 6) || std::memcmp(target, expected, 6))
            return false;
        MEMORY_BASIC_INFORMATION region = {};
        if (!VirtualQuery(target, &region, sizeof(region)) ||
            !(region.Protect & (PAGE_EXECUTE_READ | PAGE_EXECUTE_READWRITE | PAGE_EXECUTE_WRITECOPY)))
            return false;
        HMODULE owner = nullptr;
        if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_PIN,
                                reinterpret_cast<LPCWSTR>(detourFn), &owner))
            return false;
        auto *tramp = static_cast<unsigned char *>(VirtualAlloc(nullptr, 32, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE));
        if (!tramp) return false;
        std::memcpy(tramp, expected, 6);
        vrv::messages::Jump(tramp + 6, target + 6);
        DWORD oldProt = 0;
        if (!VirtualProtect(tramp, 32, PAGE_EXECUTE_READ, &oldProt) ||
            !FlushInstructionCache(GetCurrentProcess(), tramp, 32)) {
            VirtualFree(tramp, 0, MEM_RELEASE);
            return false;
        }
        unsigned char jmpPatch[6] = { 0xe9, 0, 0, 0, 0, 0x90 };
        const auto rel = static_cast<std::uint32_t>(
            reinterpret_cast<std::uintptr_t>(detourFn) - reinterpret_cast<std::uintptr_t>(target + 5));
        std::memcpy(jmpPatch + 1, &rel, 4);
        if (!VirtualProtect(target, 6, PAGE_EXECUTE_READWRITE, &oldProt)) {
            VirtualFree(tramp, 0, MEM_RELEASE);
            return false;
        }
        std::memcpy(saved, expected, 6);
        std::memcpy(patch, jmpPatch, 6);
        entry  = target;
        bridge = tramp;
        std::memcpy(entry, patch, 6);
        const bool flushed = FlushInstructionCache(GetCurrentProcess(), entry, 6) != FALSE;
        DWORD ignored = 0;
        const bool restored = VirtualProtect(entry, 6, oldProt, &ignored) != FALSE;
        if (!flushed || !restored) {
            Remove();
            return false;
        }
        return true;
    }

    bool Remove() {
        if (!entry) return true;
        if (!vrv::messages::Readable(entry, 6) || std::memcmp(entry, patch, 6)) return false;
        DWORD oldProt = 0;
        if (!VirtualProtect(entry, 6, PAGE_EXECUTE_READWRITE, &oldProt)) return false;
        std::memcpy(entry, saved, 6);
        const bool flushed = FlushInstructionCache(GetCurrentProcess(), entry, 6) != FALSE;
        DWORD ignored = 0;
        const bool restored = VirtualProtect(entry, 6, oldProt, &ignored) != FALSE;
        VirtualFree(bridge, 0, MEM_RELEASE);
        entry = bridge = nullptr;
        return flushed && restored;
    }
};

// Mid-function observer hook for RVA 0x1958c4 (mov cl, [image+0x8062e8]).
// Preserves all GPRs, EFLAGS, and x87/XMM registers via FXSAVE/FXRSTOR, calls
// a void __cdecl observer, then executes the relocated 6-byte instruction.
struct MidFunctionObserver6 {
    unsigned char *entry = nullptr;
    unsigned char *code  = nullptr;
    unsigned char  saved[6] = {};
    unsigned char  patch[6] = {};

    bool Install(unsigned char *target, const unsigned char expected[6], void (__cdecl *observerFn)()) {
        using vrv::messages::Readable;
        if (entry) return Readable(entry, 6) && !std::memcmp(entry, patch, 6);
        if (!target || !observerFn || !Readable(target, 6) || std::memcmp(target, expected, 6))
            return false;
        HMODULE owner = nullptr;
        if (!GetModuleHandleExW(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_PIN,
                                reinterpret_cast<LPCWSTR>(observerFn), &owner))
            return false;
        auto *buf = static_cast<unsigned char *>(VirtualAlloc(nullptr, 96, MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE));
        if (!buf) return false;
        // pushfd; pushad; mov ebp, esp; sub esp, 0x210; and esp, 0xfffffff0; fxsave [esp];
        // mov eax, imm32; call eax; fxrstor [esp]; mov esp, ebp; popad; popfd; <saved6>; jmp target+6
        const unsigned char stub[] = {
            0x9c, 0x60, 0x8b, 0xec, 0x81, 0xec, 0x10, 0x02, 0x00, 0x00,
            0x83, 0xe4, 0xf0, 0x0f, 0xae, 0x04, 0x24,
            0xb8, 0, 0, 0, 0, 0xff, 0xd0,
            0x0f, 0xae, 0x0c, 0x24, 0x8b, 0xe5, 0x61, 0x9d
        };
        std::memcpy(buf, stub, sizeof(stub));
        const auto fnAddr = reinterpret_cast<std::uintptr_t>(observerFn);
        std::memcpy(buf + 18, &fnAddr, 4);
        std::memcpy(buf + sizeof(stub), expected, 6);
        vrv::messages::Jump(buf + sizeof(stub) + 6, target + 6);

        DWORD oldProt = 0;
        if (!VirtualProtect(buf, 96, PAGE_EXECUTE_READ, &oldProt) ||
            !FlushInstructionCache(GetCurrentProcess(), buf, 96)) {
            VirtualFree(buf, 0, MEM_RELEASE);
            return false;
        }
        unsigned char jmpPatch[6] = { 0xe9, 0, 0, 0, 0, 0x90 };
        const auto rel = static_cast<std::uint32_t>(
            reinterpret_cast<std::uintptr_t>(buf) - reinterpret_cast<std::uintptr_t>(target + 5));
        std::memcpy(jmpPatch + 1, &rel, 4);
        if (!VirtualProtect(target, 6, PAGE_EXECUTE_READWRITE, &oldProt)) {
            VirtualFree(buf, 0, MEM_RELEASE);
            return false;
        }
        std::memcpy(saved, expected, 6);
        std::memcpy(patch, jmpPatch, 6);
        entry = target;
        code  = buf;
        std::memcpy(entry, patch, 6);
        const bool flushed = FlushInstructionCache(GetCurrentProcess(), entry, 6) != FALSE;
        DWORD ignored = 0;
        const bool restored = VirtualProtect(entry, 6, oldProt, &ignored) != FALSE;
        if (!flushed || !restored) {
            Remove();
            return false;
        }
        return true;
    }

    bool Remove() {
        if (!entry) return true;
        if (!vrv::messages::Readable(entry, 6) || std::memcmp(entry, patch, 6)) return false;
        DWORD oldProt = 0;
        if (!VirtualProtect(entry, 6, PAGE_EXECUTE_READWRITE, &oldProt)) return false;
        std::memcpy(entry, saved, 6);
        const bool flushed = FlushInstructionCache(GetCurrentProcess(), entry, 6) != FALSE;
        DWORD ignored = 0;
        const bool restored = VirtualProtect(entry, 6, oldProt, &ignored) != FALSE;
        VirtualFree(code, 0, MEM_RELEASE);
        entry = code = nullptr;
        return flushed && restored;
    }
};

struct OverlayUnitPath {
    struct Route {
        unsigned char count = 0;
        Vec3          points[kOverlayRoutePoints] = {};
    };
    int          unit      = 0;
    int          count     = 0;
    UnitRole     role      = UNIT_COMBAT;
    WaypointNode nodes[16] = {};
    Route        routes[16] = {};
};

struct RuntimeHostState {
    unsigned char       *image            = nullptr;
    bool                 installed        = false;
    bool                 overlayRegistered = false;
    HHOOK                msgHook          = nullptr;
    MidFunctionObserver6 wasdHook;
    InlineDetour6        satUpdateHook;
    InlineDetour6        cmdProcessHook;
    vrv::engine185::EventHook satelliteControlHook;

    TransitionLatch      latch;
    MouseDragTracker     mouseDrag;
    SelectionController  selection;
    CameraState          camera;
    bool                 camSynced        = false;
    Vec3                 lastFocus        = {}; // the focus VRV left in the engine last frame
    bool                 lastFocusValid   = false;
    bool                 viewInitialized  = false;
    Settings             appliedView;
    unsigned             blockedOrbit = 0;
    unsigned             blockedPan = 0;
    InputOwner           owner            = OWNER_UNFOCUSED;

    std::atomic<int>     wheelNotchQ120{0};
    bool                 pendingRmbClickOrder = false;
    bool                 pendingRmbShift      = false;
    bool                 pendingRmbAlt        = false;
    bool                 prevRmbDown          = false;
    bool                 prevMmbDown          = false;
    bool                 prevEscDown          = false;
    ShiftClickGesture    shiftClick;
    HostOrderRequest     shiftClickReq        = {};
    SelectionKeeper      keeper;
    SelectionKeeper      productionKeeper;
    std::uint64_t        productionEpoch=0;

    std::mutex           reqMutex;
    HostOrderRequest     requests[16]     = {};
    int                  reqHead          = 0;
    int                  reqCount         = 0;

    std::atomic<bool>    comBunkerKey4Enabled{false};
    std::atomic<bool>    comBunkerTogglePending{false};

    bool                 satelliteWasOn  = false;
    FpsKey4Edge          key4Edge;
    std::atomic<bool>    fpsKey4Press{false};
    SatelliteExitState   exitState;

    OverlayUnitPath      overlayPaths[64] = {};
    int                  overlayCount     = 0;
    int                  overlayTeam      = 1;

    float              (*prefReader)(const char *) = nullptr;
    bool                 fallbackLoaded   = false;
    std::map<std::string, float> fallbackPrefs;

    void SuspendCameraInput() {
        mouseDrag.Reset();
        shiftClick.Reset();
        keeper.Disarm();
        pendingRmbClickOrder = false;
        pendingRmbShift = false;
        pendingRmbAlt = false;
        camSynced = false;
        lastFocusValid = false;
        wheelNotchQ120.store(0, std::memory_order_relaxed);
    }
};

RuntimeHostState &Host() {
    static RuntimeHostState s;
    return s;
}

double NowSeconds() {
    LARGE_INTEGER freq = {}, counter = {};
    if (!QueryPerformanceFrequency(&freq) || freq.QuadPart <= 0) return 0.0;
    QueryPerformanceCounter(&counter);
    return static_cast<double>(counter.QuadPart) / static_cast<double>(freq.QuadPart);
}

bool GameWindowForeground() {
    HWND fg = GetForegroundWindow();
    if (!fg) return false;
    DWORD pid = 0;
    GetWindowThreadProcessId(fg, &pid);
    return pid == GetCurrentProcessId();
}

bool KeyDown(int vk) {
    return (GetAsyncKeyState(vk) & 0x8000) != 0;
}

std::uint32_t SamplePhysicalKeys() {
    if (!GameWindowForeground()) return KM_NONE;
    std::uint32_t m = KM_NONE;
    if (KeyDown('W'))         m |= KM_W;
    if (KeyDown('A'))         m |= KM_A;
    if (KeyDown('S'))         m |= KM_S;
    if (KeyDown('D'))         m |= KM_D;
    if (KeyDown('Q'))         m |= KM_Q;
    if (KeyDown('E'))         m |= KM_E;
    if (KeyDown('F'))         m |= KM_F;
    if (KeyDown('X'))         m |= KM_X;
    if (KeyDown('Z'))         m |= KM_Z;
    if (KeyDown('G'))         m |= KM_G;
    if (KeyDown('T'))         m |= KM_T;
    if (KeyDown(VK_BACK))     m |= KM_BACKSPACE;
    if (KeyDown(VK_HOME))     m |= KM_HOME;
    if (KeyDown(VK_SPACE))    m |= KM_SPACE;
    if (KeyDown(VK_LBUTTON))  m |= KM_LMB;
    if (KeyDown(VK_RBUTTON))  m |= KM_RMB;
    if (KeyDown(VK_MBUTTON))  m |= KM_MMB;
    for (int d = 0; d <= 9; ++d) {
        if (KeyDown('0' + d)) m |= DigitKeyBit(d);
    }
    return m;
}

float QueryPref(const char *key, float fallbackDefault) {
    RuntimeHostState &h = Host();
    if (h.prefReader) return h.prefReader(key);
    if (!h.fallbackLoaded) {
        h.fallbackLoaded = true;
        const std::wstring folder = vrv::profile::Folder();
        if (!folder.empty()) {
            std::ifstream in(std::filesystem::path(folder) / "VRV-prefs.txt");
            if (in) {
                const std::string text((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
                vrv::gameprefs::Values parsed;
                if (vrv::gameprefs::Parse(text, parsed)) {
                    h.fallbackPrefs = std::move(parsed);
                }
            }
        }
    }
    const auto it = h.fallbackPrefs.find(key ? key : "");
    if (it != h.fallbackPrefs.end()) return it->second;
    const int idx = vrv::gameprefs::LineOf(key ? key : "");
    return idx >= 0 ? vrv::gameprefs::kLINES[idx].game : fallbackDefault;
}

Settings ReadLiveSettings() {
    Settings s;
    s.profile      = static_cast<int>(std::lround(QueryPref("sat.profile", 1.0f)));
    s.grid         = static_cast<int>(std::lround(QueryPref("sat.grid", 0.0f)));
    s.edge         = static_cast<int>(std::lround(QueryPref("sat.edge", 0.0f)));
    s.drag         = static_cast<int>(std::lround(QueryPref("sat.drag", 3.0f)));
    s.invDrag      = static_cast<int>(std::lround(QueryPref("sat.invdrag", 0.0f)));
    s.recenter     = static_cast<int>(std::lround(QueryPref("sat.recenter", 0.0f)));
    s.queuePath    = static_cast<int>(std::lround(QueryPref("sat.qpath", 1.0f)));
    s.panSpeedPct  = static_cast<int>(std::lround(QueryPref("sat.panspd", 100.0f)));
    s.accelPct     = static_cast<int>(std::lround(QueryPref("sat.accel", 100.0f)));
    s.edgePx       = static_cast<int>(std::lround(QueryPref("sat.edgepx", 18.0f)));
    s.dragSensPct  = static_cast<int>(std::lround(QueryPref("sat.dragsens", 100.0f)));
    s.dragStartPx  = static_cast<int>(std::lround(QueryPref("sat.dragpx", 6.0f)));
    s.zoomSpeedPct = static_cast<int>(std::lround(QueryPref("sat.zoomspd", 100.0f)));
    s.smoothPct    = static_cast<int>(std::lround(QueryPref("sat.smooth", 100.0f)));
    s.fog          = static_cast<int>(std::lround(QueryPref("sat.fog", 0.0f)));
    s.fogDistance  = static_cast<int>(std::lround(QueryPref("sat.dist", 1000.0f)));
    s.mapFrame     = static_cast<int>(std::lround(QueryPref("sat.mapframe", 1.0f)));
    for (const auto &row : kViewFields) {
        const float v = QueryPref(row.key, static_cast<float>(s.*(row.member)));
        if (std::isfinite(v)) s.*(row.member) = static_cast<int>(std::lround(ClampFloat(v, -8192.0f, 8192.0f)));
    }
    const float stamp = QueryPref("sat.viewstamp", 0.0f);
    const float command = QueryPref("sat.viewcommand", 0.0f);
    if (std::isfinite(stamp)) s.viewStamp = static_cast<int>(ClampFloat(stamp, 0.0f, 65535.0f));
    if (std::isfinite(command)) s.viewCommand = static_cast<int>(ClampFloat(command, VIEW_EDIT_NONE, VIEW_EDIT_LIMITS));
    return WithViewPreset(s, s.viewPreset);
}

// The engine's own key focus, checked the way it checks it (0x1df6fb9):
// generation word, its generation slot, then the focused IControl. A focused
// ICEdit owns the typed characters; the ordinary Satellite Nav Name box is
// one even while the native command menu is closed.
bool FocusedEdit(const unsigned char *image) {
    using vrv::messages::Readable;
    if (!image || !Readable(image + kRvaUiKeyFocus, 12)) return false;
    const unsigned char *ref = image + kRvaUiKeyFocus;
    const unsigned *slot = *reinterpret_cast<const unsigned *const *>(ref + 4);
    if (!slot || !Readable(slot, sizeof(unsigned)) ||
        *slot != *reinterpret_cast<const unsigned *>(ref)) return false;
    const unsigned char *control = *reinterpret_cast<unsigned char *const *>(ref + 8);
    if (!control || !Readable(control, sizeof(unsigned))) return false;
    return *reinterpret_cast<const unsigned *>(control) - reinterpret_cast<unsigned>(image) == kRvaEditVtable;
}

ContextSnapshot CaptureContext(unsigned char *image) {
    ContextSnapshot ctx;
    ctx.windowFocused = GameWindowForeground();
    if (!image) return ctx;

    const int curWorld = *reinterpret_cast<const int *>(image + kRvaCurWorld);
    const int safeWorld = (curWorld >= 0 && curWorld < 4) ? curWorld : 0;
    const std::uint32_t viewMode = *reinterpret_cast<const std::uint32_t *>(image + kRvaViewModeTable + safeWorld * 4);
    ctx.satelliteView = (viewMode == 4u);
    RuntimeHostState &h = Host();
    h.exitState.Observe(ctx.satelliteView);
    if (ctx.satelliteView != h.satelliteWasOn) {
        h.satelliteWasOn = ctx.satelliteView;
        h.viewInitialized = false;
        if (ctx.satelliteView) {
            const Settings live = ReadLiveSettings();
            VrvLog("SatelliteRTS: view active (profile %d, grid %d, edge %d, drag %d, terminal %d)",
                   live.profile, live.grid, live.edge, live.drag,
                   *reinterpret_cast<const int *>(image + kRvaActiveTerminal + safeWorld * 4));
        } else {
            VrvLog("SatelliteRTS: view left");
        }
    }

    const int menuMode = *reinterpret_cast<const int *>(image + kRvaCommandMenuMode);
    // Producer and build pages can remain visible with native menu mode zero.
    // Their displayed commands still own number keys, including disabled rows.
    ctx.commandPanelOpen = menuMode != 0 || IFace_IsVisible("|CommandPanel");

    const bool escOpen = IFace_GetInteger("options.entered") != 0;
    const bool tunerOpen = IFace_IsActive("VrvHudTuner") != 0 ||
                           IFace_IsActive("VrvGamePrefs") != 0 ||
                           IFace_IsActive("VrvAnnouncer") != 0 ||
                           IFace_IsActive("VrvKillfeedSettings") != 0 ||
                           IFace_IsActive("VrvHitEditor") != 0 ||
                           IFace_IsActive("VrvGamePrefs1") != 0 ||
                           IFace_IsActive("VrvGamePrefs2") != 0 ||
                           IFace_IsActive("VrvGamePrefs3") != 0 ||
                           IFace_IsActive("VrvGamePrefs4") != 0;
    ctx.modalMenuOpen = escOpen || tunerOpen;
    ctx.editorActive  = IFace_IsActive("EditMenu") != 0;

    // 0x4b0e34 is navigation-panel visibility, also true in ordinary Satellite.
    // The native edit page is mode 0x19; visibility alone does not own typing.
    // The stock Satellite Nav Name box is neither: clicking it focuses a real
    // ICEdit while menuMode stays 0, so the engine's key focus decides.
    const bool navEdit = (menuMode == 0x19);
    const bool chatEdit = IFace_IsActive("StatsPanel.GameChatEdit") != 0 ||
                          IFace_IsActive("GameChatEdit") != 0 ||
                          IFace_IsActive("ChatEdit") != 0;
    ctx.textInputActive = navEdit || chatEdit || FocusedEdit(image);

    const Handle player = GetPlayerHandle();
    if (player != 0) {
        char cls[64] = {};
        if (GetObjInfo(player, Get_GOClass, cls)) {
            ctx.playerIsPilot = (_stricmp(cls, "CLASS_PERSON") == 0);
        }
    }
    return ctx;
}

void PushOrderRequest(const HostOrderRequest &req) {
    RuntimeHostState &h = Host();
    std::lock_guard<std::mutex> lock(h.reqMutex);
    if (h.reqCount >= 16) {
        h.reqHead = (h.reqHead + 1) % 16;
        --h.reqCount;
    }
    const int tail = (h.reqHead + h.reqCount) % 16;
    h.requests[tail] = req;
    ++h.reqCount;
}

std::vector<Handle> AllObjects() {
    size_t count = 0;
    GetAllGameObjectHandles(count, nullptr);
    std::vector<Handle> handles(count);
    if (count > 0 && !GetAllGameObjectHandles(count, handles.data())) {
        handles.clear();
    }
    return handles;
}

int ReadSelectedUnits(unsigned char *image, int *outUnits, Vec3 *outPositions, int maxUnits = 10) {
    if (!image || !outUnits || maxUnits <= 0) return 0;
    const int rawCount = *reinterpret_cast<const int *>(image + kRvaSelectedCount);
    const int *arr     = reinterpret_cast<const int *>(image + kRvaSelectedUnits);
    const int localTeam = *reinterpret_cast<const int *>(image + kRvaLocalTeam);
    const int limit = rawCount < 0 ? 0 : (rawCount > 255 ? 255 : rawCount);
    int count = 0;
    for (int i = 0; i < limit && count < maxUnits; ++i) {
        const int h = arr[i];
        if (!h || !IsAround(h)) continue;
        if (localTeam > 0 && GetTeamNum(h) != localTeam) continue;
        outUnits[count] = h;
        if (outPositions) {
            Vector p = GetPosition(h);
            outPositions[count] = { p.x, p.y, p.z };
        }
        ++count;
    }
    return count;
}

void NativeSetSelected(unsigned char *image, int handle, bool selected) {
    if (!image || !handle) return;
    using GetObjFn = void *(__fastcall *)(int);
    using SetSelFn = void (__thiscall *)(void *, int);
    void *obj = reinterpret_cast<GetObjFn>(image + kRvaGetObjectBySeqNo)(handle);
    if (!obj) return;
    reinterpret_cast<SetSelFn>(image + kRvaSetObjectSelected)(obj, selected ? 1 : 0);
}

void NativeApplySelection(unsigned char *image, const int *newHandles, int newCount) {
    if (!image) return;
    // First deselect currently selected units, plus any selected native group tabs.
    const int maxGroups = *reinterpret_cast<const int *>(image + kRvaMaxGroups);
    using SetGroupSelFn = void (__fastcall *)(int, int);
    auto setGroupSel = reinterpret_cast<SetGroupSelFn>(image + kRvaSetGroupSelected);
    for (int g = 0; g < maxGroups && g < 10; ++g) {
        setGroupSel(g, 0);
    }
    const int curCount = *reinterpret_cast<const int *>(image + kRvaSelectedCount);
    const int *curArr  = reinterpret_cast<const int *>(image + kRvaSelectedUnits);
    for (int i = 0; i < curCount && i < 255; ++i) {
        if (curArr[i] != 0) NativeSetSelected(image, curArr[i], false);
    }
    for (int i = 0; i < newCount && i < 255; ++i) {
        if (newHandles[i] != 0 && IsAround(newHandles[i])) {
            NativeSetSelected(image, newHandles[i], true);
        }
    }
    *reinterpret_cast<std::uint8_t *>(image + kRvaSelectionDirty) = 1;
    using RebuildFn = void (__cdecl *)();
    reinterpret_cast<RebuildFn>(image + kRvaRebuildSelection)();
}

bool CameraCursorOverUi(unsigned char *image) {
    if (!image) return true;
    const bool live = image == reinterpret_cast<const unsigned char *>(GetModuleHandleW(nullptr));
    // Public185's UI tick (0x316689) hit-tests the desktop and publishes the
    // hovered control independently of CurUser's currently selected command.
    // Mouse dispatch (0x31538a) gives capture and modal controls precedence.
    // Match its weak-reference generation check (0x16fb9), without mutating it.
    const auto controlAt = [image, live](DWORD rva) -> const void * {
        const auto *ref = image + rva;
        const auto *generation = *reinterpret_cast<const unsigned *const *>(ref + 4);
        if (!generation || (live ? (reinterpret_cast<std::uintptr_t>(generation) < 0x10000u) : !vrv::messages::Readable(generation, sizeof(*generation))) ||
            *generation != *reinterpret_cast<const unsigned *>(ref)) return nullptr;
        return *reinterpret_cast<const void *const *>(ref + 8);
    };
    if (controlAt(kRvaUiMouseCapture) || controlAt(kRvaUiModal)) return true;
    const void *hovered = controlAt(kRvaUiMouseOver);
    const void *root = *reinterpret_cast<const void *const *>(image + kRvaUiRoot);
    return hovered && hovered != root;
}

// The engine's terrain pick (kRvaTerrainHitValid/Pos) is valid while the
// cursor hovers the world, but reads 0 on the turns a mouse button goes down
// (T-616, in-game probe: valid 0 with the button held, the position still the
// hovered ground). The last valid pick, taken at the same cursor pixel with
// the camera focus unchanged, stands in for those turns.
struct CursorHitCache {
    int    x = 0, y = 0;
    Vec3   focus = {};
    Vec3   pos = {};
    double at = -1.0;
};

CursorHitCache &LastCursorHit() {
    static CursorHitCache cache;
    return cache;
}

void NoteCursorHit(unsigned char *image) {
    if (!image || *reinterpret_cast<const std::uint8_t *>(image + kRvaTerrainHitValid) == 0) return;
    const float *tp = reinterpret_cast<const float *>(image + kRvaTerrainHitPos);
    if (!std::isfinite(tp[0]) || !std::isfinite(tp[1]) || !std::isfinite(tp[2])) return;
    CursorHitCache &c = LastCursorHit();
    c.x = *reinterpret_cast<const int *>(image + kRvaCursorX);
    c.y = *reinterpret_cast<const int *>(image + kRvaCursorY);
    c.focus = *reinterpret_cast<const Vec3 *>(image + kRvaFocusSmooth);
    c.pos = { tp[0], tp[1], tp[2] };
    c.at = NowSeconds();
}

bool CachedCursorHit(unsigned char *image, Vec3 &outGround) {
    const CursorHitCache &c = LastCursorHit();
    if (c.at < 0.0 || NowSeconds() - c.at > 0.25) return false;
    if (c.x != *reinterpret_cast<const int *>(image + kRvaCursorX) ||
        c.y != *reinterpret_cast<const int *>(image + kRvaCursorY)) return false;
    const Vec3 focus = *reinterpret_cast<const Vec3 *>(image + kRvaFocusSmooth);
    const float dx = focus.x - c.focus.x, dz = focus.z - c.focus.z;
    if (!(dx * dx + dz * dz <= 0.25f)) return false;
    outGround = c.pos;
    return true;
}

// Ground or unit under the Satellite cursor. CurUser +0x70 is not a "cursor
// over the world" flag (0 over open terrain in game, T-616): gating on it
// sent every Shift+click, RMB and grid order to the native handler. The gate
// is the native UI hover/capture/modal test.
bool ReadCursorGroundOrTarget(unsigned char *image, Vec3 &outGround, int &outHandle) {
    outGround = {};
    outHandle = 0;
    if (!image || CameraCursorOverUi(image)) return false;
    outHandle = *reinterpret_cast<const int *>(image + kRvaPointedHandle);
    if (*reinterpret_cast<const std::uint8_t *>(image + kRvaTerrainHitValid) != 0) {
        const float *tp = reinterpret_cast<const float *>(image + kRvaTerrainHitPos);
        outGround = { tp[0], tp[1], tp[2] };
        return true;
    }
    if (CachedCursorHit(image, outGround)) return true;
    const bool live = image == reinterpret_cast<const unsigned char *>(GetModuleHandleW(nullptr));
    const auto *curUser = *reinterpret_cast<const unsigned char *const *>(image + kRvaCurUser);
    const float *hp = curUser && (live ? (reinterpret_cast<std::uintptr_t>(curUser) >= 0x10000u) : vrv::messages::Readable(curUser, 0x84))
        ? *reinterpret_cast<const float *const *>(curUser + 0x7c) : nullptr;
    if (hp && (live ? (reinterpret_cast<std::uintptr_t>(hp) >= 0x10000u) : vrv::messages::Readable(hp, 12))) {
        outGround = { hp[0], hp[1], hp[2] };
        return true;
    }
    if (outHandle > 0 && IsAround(outHandle)) {
        const Vector p = GetPosition(outHandle);
        outGround = { p.x, p.y, p.z };
        return true;
    }
    return false;
}

LRESULT CALLBACK ThreadGetMsgHook(int code, WPARAM wParam, LPARAM lParam) {
    RuntimeHostState &h = Host();
    if (code == HC_ACTION && wParam == PM_REMOVE && lParam != 0) {
        const MSG *msg = reinterpret_cast<const MSG *>(lParam);
        if (msg->message == WM_MOUSEWHEEL && h.owner == OWNER_SATELLITE) {
            const short delta = GET_WHEEL_DELTA_WPARAM(msg->wParam);
            if (delta != 0) {
                h.wheelNotchQ120.fetch_add(static_cast<int>(delta), std::memory_order_relaxed);
            }
        }
    }
    return CallNextHookEx(h.msgHook, code, wParam, lParam);
}

// The native Satellite scope is independent of the control.command scope.
// Observe completed Logout dispatch, without consuming it or calling IFace.
void __cdecl SatelliteControlEvent(const vrv::engine185::Registers* registers) {
    if (!registers) return;
    // pushfd precedes pushad: saved ESP is entry ESP-4, argument is ESP+8.
    const auto* argument = reinterpret_cast<const unsigned long*>(registers->esp + 8u);
    if (vrv::messages::Readable(argument, sizeof(*argument)) && *argument == 0xbc955feaUL)
        vrv::input::SatelliteLogoutRequests() = 1;
}

// Hook 1: Zero discrete vehicle/pilot WASD bytes before PlayerControlProcess
// reads them whenever Satellite WASD camera owns W/A/S/D or TransitionLatch holds.
void __cdecl OnBeforePlayerWasd() {
    RuntimeHostState &h = Host();
    unsigned char *image = h.image;
    if (!image) return;
    const Settings cfg = ReadLiveSettings();
    const ContextSnapshot ctx = CaptureContext(image);
    const InputOwner owner = ResolveInputOwner(ctx);
    h.owner = owner;
    const std::uint32_t raw = SamplePhysicalKeys();
    unsigned orbit = 0;
    for (unsigned i = 0; i < 9; ++i) if (image[kRvaOrbitInput + i]) orbit |= 1u << i;
    if (KeyDown(VK_OEM_PLUS) || KeyDown(VK_ADD)) orbit |= 1u << 6;
    if (KeyDown(VK_OEM_MINUS) || KeyDown(VK_SUBTRACT)) orbit |= 1u << 7;
    h.blockedOrbit &= orbit;
    if (owner != OWNER_SATELLITE) h.blockedOrbit |= orbit;
    const unsigned pan = (*reinterpret_cast<const short *>(image+kRvaNativePanX) ? 1u : 0u) |
                         (*reinterpret_cast<const short *>(image+kRvaNativePanY) ? 2u : 0u);
    h.blockedPan &= pan;
    if (owner != OWNER_SATELLITE) h.blockedPan |= pan;
    h.latch.ObserveOwner(owner, raw);
    if (owner != OWNER_SATELLITE) h.SuspendCameraInput();
    // The engine's command menu is the only path that reports number keys, so
    // a bare 4 with no menu open never reaches the Depth-4 handler. Sample it
    // here, once per frame, and let the world-0 turn decide (a menu, Esc, the
    // editor or a text box keeps the key native).
    const bool modifiers = KeyDown(VK_CONTROL) || KeyDown(VK_SHIFT) || KeyDown(VK_MENU);
    const bool fps = owner == OWNER_FPS_VEHICLE || owner == OWNER_FPS_PILOT;
    const bool key4Down = KeyDown('4');
    // Native item4 can close its menu before this observer runs. Its held
    // physical key still belongs to that build/Hold/member selection.
    if (!key4Down) vrv::input::NativeSeenKeys() &= ~vrv::input::KEY4;
    const bool nativeKey4 = (vrv::input::NativeSeenKeys() & vrv::input::KEY4) != 0;
    if (!fps || modifiers || ctx.commandPanelOpen || nativeKey4)
        h.fpsKey4Press.store(false, std::memory_order_relaxed);
    if (h.key4Edge.Sample(key4Down, owner, modifiers) && !ctx.commandPanelOpen && !nativeKey4)
        h.fpsKey4Press.store(true, std::memory_order_relaxed);
    // A focused text box in Satellite (the Nav Name field) still owns the
    // craft: its letters must not leave the camera pan and the vehicle both
    // live while the field takes the characters.
    const bool blockAllWasd = h.latch.ShouldBlockAllVehicleWasd(owner, cfg) ||
                              (owner == OWNER_TEXT_INPUT && ctx.satelliteView && cfg.EffectiveWasd());
    const std::uint32_t blocked = blockAllWasd ? KM_WASD : h.latch.BlockedVehicleWasdMask(owner, cfg, raw);
    if (blocked == KM_NONE) return;

    if (blockAllWasd) {
        image[kRvaInputThrottleUp]   = 0;
        image[kRvaInputThrottleDown] = 0;
        image[kRvaInputStrafeRight]  = 0;
        image[kRvaInputStrafeLeft]   = 0;
    } else {
        if (blocked & KM_W) image[kRvaInputThrottleUp]   = 0;
        if (blocked & KM_S) image[kRvaInputThrottleDown] = 0;
        if (blocked & KM_D) image[kRvaInputStrafeRight]  = 0;
        if (blocked & KM_A) image[kRvaInputStrafeLeft]   = 0;
    }
}

void HandleSatelliteHotkeys(RuntimeHostState &h, unsigned char *image, const ContextSnapshot &ctx,
                            const Settings &cfg, std::uint32_t justPressed, CameraBounds &bounds) {
    const bool ctrlDown  = KeyDown(VK_CONTROL);
    const bool shiftDown = KeyDown(VK_SHIFT);
    const bool altDown   = KeyDown(VK_MENU);
    const double nowSec  = NowSeconds();
    const int localTeam  = *reinterpret_cast<const int *>(image + kRvaLocalTeam);

    // 1. Top-row digits 1..0: RTS Control Groups + Wave B Key-4 cooperation.
    for (int d = 0; d <= 9; ++d) {
        if (!(justPressed & DigitKeyBit(d))) continue;
        // Native Hold can close the menu before this observer runs.
        if(d==4 && (vrv::input::NativeSeenKeys() & vrv::input::KEY4)) continue;
        bool key4Toggles = h.comBunkerKey4Enabled.load(std::memory_order_relaxed);
        if (d == 4 && key4Toggles && ctx.commandPanelOpen) {
            // T-671: Armory on 4 of a constructor's Build page must be built, not Logout.
            // The text variable outlives its row (a page without row 4 keeps the last page's
            // text and hides the button), so only a visible row counts.
            char row4[64] = {};
            if (IFace_IsVisible("|CommandPanel.Command4"))
                IFace_GetString("control.command.item4.text", row4, sizeof(row4));
            if (PanelRow4OwnsKey(row4)) key4Toggles = false;
        }
        const DigitDecision dec = h.selection.ResolveDigit(
            d, ctrlDown, shiftDown, altDown, ctx.commandPanelOpen,
            key4Toggles, nowSec, cfg);
        if (dec.kind == DIGIT_COMBUNKER_TOGGLE) {
            h.comBunkerTogglePending.store(true, std::memory_order_relaxed);
            continue;
        }
        if (dec.kind == DIGIT_ASSIGN_GROUP) {
            int sel[10] = {};
            const int cnt = ReadSelectedUnits(image, sel, nullptr, 10);
            if (cnt > 0) {
                h.selection.AssignGroup(dec.groupSlot, sel, cnt, dec.append);
            }
            continue;
        }
        if (dec.kind == DIGIT_RECALL_GROUP) {
            int recall[10] = {};
            int recallCount = 0;
            const auto *grp = h.selection.GetGroup(dec.groupSlot);
            if (grp && grp->bound && grp->count > 0) {
                for (int i = 0; i < grp->count && recallCount < 10; ++i) {
                    if (grp->handles[i] > 0 && IsAround(grp->handles[i]) &&
                        GetTeamNum(grp->handles[i]) == localTeam) {
                        recall[recallCount++] = grp->handles[i];
                    }
                }
            } else if (dec.groupSlot >= 1 && dec.groupSlot <= 10 && localTeam > 0 && localTeam < 16) {
                // Unbound RTS slot falls back non-destructively to native F-group squad.
                const int gIdx = dec.groupSlot - 1;
                const int teamBase = localTeam * 10 + gIdx;
                const int gCount = reinterpret_cast<const int *>(image + kRvaGroupCounts)[teamBase];
                const int *members = reinterpret_cast<const int *>(image + kRvaGroupMembers + teamBase * 40);
                for (int i = 0; i < gCount && i < 10 && recallCount < 10; ++i) {
                    if (members[i] > 0 && IsAround(members[i])) {
                        recall[recallCount++] = members[i];
                    }
                }
            }
            if (recallCount > 0) {
                NativeApplySelection(image, recall, recallCount);
                if (dec.recenter) {
                    Vec3 c = {};
                    for (int i = 0; i < recallCount; ++i) {
                        const Vector p = GetPosition(recall[i]);
                        c.x += p.x; c.y += p.y; c.z += p.z;
                    }
                    c.x /= static_cast<float>(recallCount);
                    c.y /= static_cast<float>(recallCount);
                    c.z /= static_cast<float>(recallCount);
                    CameraController::Recenter(h.camera, c, bounds, cfg.smoothPct <= 0);
                }
            }
        }
    }

    // 2. Recenter on Player (Home, or Space when configured and no command menu/selection).
    if ((justPressed & KM_HOME) && !ctrlDown && !altDown) {
        const Handle player = GetPlayerHandle();
        if (player != 0 && IsAround(player)) {
            const Vector p = GetPosition(player);
            CameraController::Recenter(h.camera, { p.x, p.y, p.z }, bounds, cfg.smoothPct <= 0);
        }
    }
    if ((justPressed & KM_SPACE) && cfg.EffectiveSpaceRecenter() && !ctx.commandPanelOpen &&
        *reinterpret_cast<const int *>(image + kRvaSelectedCount) == 0) {
        const Handle player = GetPlayerHandle();
        if (player != 0 && IsAround(player)) {
            const Vector p = GetPosition(player);
            CameraController::Recenter(h.camera, { p.x, p.y, p.z }, bounds, cfg.smoothPct <= 0);
        }
    }

    // 3. Backspace: pop last queued waypoint from selected units.
    if ((justPressed & KM_BACKSPACE) && !ctx.commandPanelOpen) {
        HostOrderRequest req = {};
        req.kind      = HREQ_QUEUE_POP_TAIL;
        req.unitCount = ReadSelectedUnits(image, req.units, req.unitPos, 10);
        if (req.unitCount > 0) PushOrderRequest(req);
    }

    // 4. QEFXZG + T RTS tactical grid (when enabled and Ctrl/Alt not held).
    if (!cfg.EffectiveGrid() || ctrlDown || altDown) return;

    // T: select nearby owned units of the same ODF as pointed or primary selected unit.
    if (justPressed & KM_T) {
        int anchor = *reinterpret_cast<const int *>(image + kRvaPointedHandle);
        int curSel[10] = {};
        const int curCnt = ReadSelectedUnits(image, curSel, nullptr, 10);
        if ((anchor <= 0 || !IsAround(anchor) || GetTeamNum(anchor) != localTeam) && curCnt > 0) {
            anchor = curSel[0];
        }
        if (anchor > 0 && IsAround(anchor) && GetTeamNum(anchor) == localTeam) {
            UnitSnapshot snaps[128] = {};
            int snapCount = 0;
            for (Handle obj : AllObjects()) {
                if (snapCount >= 128) break;
                if (obj <= 0 || !IsAround(obj) || GetTeamNum(obj) != localTeam || !IsCraftButNotPerson(obj))
                    continue;
                UnitSnapshot &u = snaps[snapCount];
                u.handle     = obj;
                u.team       = localTeam;
                u.alive      = true;
                u.selectable = true;
                if (!GetObjInfo(obj, Get_CFG, u.odf)) continue;
                const Vector p = GetPosition(obj);
                u.pos = { p.x, p.y, p.z };
                ++snapCount;
            }
            int same[10] = {};
            const int sameCnt = SelectionController::CollectSameType(anchor, localTeam, snaps, snapCount, 180.0f, same, 10);
            if (sameCnt > 0) NativeApplySelection(image, same, sameCnt);
        }
    }

    int selUnits[10] = {};
    Vec3 selPos[10]  = {};
    const int selCount = ReadSelectedUnits(image, selUnits, selPos, 10);
    if (selCount <= 0) return;

    if (justPressed & KM_X) {
        HostOrderRequest req = {};
        req.kind      = HREQ_QUEUE_CLEAR_STOP;
        req.unitCount = selCount;
        std::memcpy(req.units, selUnits, sizeof(selUnits));
        std::memcpy(req.unitPos, selPos, sizeof(selPos));
        PushOrderRequest(req);
        return;
    }

    Vec3 ground = {};
    int pointed = 0;
    const bool hasCursorHit = ReadCursorGroundOrTarget(image, ground, pointed);
    if (!hasCursorHit) return;

    auto emitGridOrder = [&](WaypointKind wpKind, int target, bool forceQueue) {
        HostOrderRequest req = {};
        req.kind         = (shiftDown || forceQueue) ? HREQ_WAYPOINT_APPEND : HREQ_WAYPOINT_REPLACE;
        req.wpKind       = wpKind;
        req.pos          = ground;
        req.targetHandle = target;
        req.unitCount    = selCount;
        std::memcpy(req.units, selUnits, sizeof(selUnits));
        std::memcpy(req.unitPos, selPos, sizeof(selPos));
        PushOrderRequest(req);
    };

    if (justPressed & KM_G) {
        emitGridOrder(WP_MOVE, 0, false);
    } else if (justPressed & KM_Z) {
        emitGridOrder(WP_PATROL, 0, true);
    } else if (justPressed & KM_Q) {
        // The simulation resolves Q per craft: combat attacks an enemy,
        // a service craft repairs a friendly target, scavengers collect here.
        const int actionTarget = (pointed > 0 && IsAround(pointed)) ? pointed : 0;
        emitGridOrder(WP_ATTACK, actionTarget, false);
    } else if (justPressed & KM_E) {
        const int allyTarget = (pointed > 0 && IsAround(pointed) && IsTeamAllied(GetTeamNum(pointed), localTeam)) ? pointed : 0;
        if (allyTarget > 0) emitGridOrder(WP_FOLLOW, allyTarget, false);
    } else if (justPressed & KM_F) {
        const int defendTarget = (pointed > 0 && IsAround(pointed) && IsTeamAllied(GetTeamNum(pointed), localTeam)) ? pointed : 0;
        emitGridOrder(WP_DEFEND, defendTarget, false);
    }
}

void ApplyViewPreferences(RuntimeHostState &h, unsigned char *image, const Settings &cfg, CameraBounds &bounds) {
    constexpr float radians = 0.017453292519943295f;
    const bool first = !h.viewInitialized;
    const bool modeChanged = cfg.viewPreset != h.appliedView.viewPreset;
    const bool requested = !first && cfg.viewStamp != h.appliedView.viewStamp;
    const bool reset = first || (requested && cfg.viewCommand == VIEW_APPLY_PRESET) ||
        (modeChanged && (!requested || cfg.viewPreset == VIEW_GAME || h.appliedView.viewPreset == VIEW_GAME));
    const bool custom = cfg.viewPreset != VIEW_GAME;
    if (custom) {
        bounds.minHeight = static_cast<float>(cfg.minHeightM);
        bounds.maxHeight = static_cast<float>(cfg.maxHeightM);
        bounds.defHeight = static_cast<float>(cfg.heightM);
        bounds.minZoom = cfg.minZoomPct * 0.01f;
        bounds.maxZoom = cfg.maxZoomPct * 0.01f;
        bounds.defZoom = cfg.zoomPct * 0.01f;
    }
    const auto putAngle = [image, reset, &cfg](DWORD target, DWORD smooth, float value) {
        *reinterpret_cast<float *>(image + target) = value;
        if (reset || cfg.EffectiveAngleSmoothPct() == 0)
            *reinterpret_cast<float *>(image + smooth) = value;
    };
    const auto putHeight = [&h, image, reset, &cfg](float value) {
        *reinterpret_cast<float *>(image + kRvaHeightTarget) = value;
        h.camera.heightTarget = value;
        if (reset || cfg.EffectiveSmoothPct() == 0) {
            *reinterpret_cast<float *>(image + kRvaHeightSmooth) = value;
            h.camera.heightSmooth = value;
        }
    };
    const auto putZoom = [&h, image, reset, &cfg](float value) {
        *reinterpret_cast<float *>(image + kRvaZoomTarget) = value;
        h.camera.zoomTarget = value;
        if (reset || cfg.EffectiveSmoothPct() == 0) {
            *reinterpret_cast<float *>(image + kRvaZoomSmooth) = value;
            h.camera.zoomSmooth = value;
        }
    };
    if (custom) {
        if (reset || cfg.pitchDeg != h.appliedView.pitchDeg || (requested && cfg.viewCommand == VIEW_EDIT_PITCH))
            putAngle(kRvaPitchTarget, kRvaPitchSmooth, cfg.pitchDeg * radians);
        if (reset || cfg.yawDeg != h.appliedView.yawDeg || (requested && cfg.viewCommand == VIEW_EDIT_YAW))
            putAngle(kRvaYawTarget, kRvaYawSmooth, cfg.yawDeg * radians);
        if (reset || cfg.heightM != h.appliedView.heightM || (requested && cfg.viewCommand == VIEW_EDIT_HEIGHT)) putHeight(static_cast<float>(cfg.heightM));
        if (reset || cfg.zoomPct != h.appliedView.zoomPct || (requested && cfg.viewCommand == VIEW_EDIT_ZOOM)) putZoom(cfg.zoomPct * 0.01f);
    } else if (modeChanged || (requested && cfg.viewCommand == VIEW_APPLY_PRESET)) {
        putAngle(kRvaPitchTarget, kRvaPitchSmooth, *reinterpret_cast<const float *>(image + kRvaDefaultPitch));
        putAngle(kRvaYawTarget, kRvaYawSmooth, *reinterpret_cast<const float *>(image + kRvaDefaultYaw));
        putHeight(bounds.defHeight); putZoom(bounds.defZoom);
    }
    h.appliedView = cfg;
    h.viewInitialized = true;
}

float CameraFrameDt(unsigned char *image) {
    const bool live = image && image == reinterpret_cast<const unsigned char *>(GetModuleHandleW(nullptr));
    const auto *clock = *reinterpret_cast<const unsigned char *const *>(image + kRvaSimClockPtr);
    if (clock && (live ? (reinterpret_cast<std::uintptr_t>(clock) >= 0x10000u) : vrv::messages::Readable(clock, 0xb0))) {
        const float dt = *reinterpret_cast<const float *>(clock + 0xa8);
        if (std::isfinite(dt) && dt >= 0.0f && dt <= 0.5f) return dt;
    }
    return 1.0f / 60.0f;
}

// The original camera still builds its own projection and pose. Supply one
// smoothed angle sample, and restore temporary input/bounds/FOV ownership as
// soon as that call returns. No persistent FPS or video preference is changed.
struct NativeCameraScope {
    unsigned char *image;
    unsigned char inputs[9] = {};
    short pan[2] = {};
    float savedLimits[4] = {};
    unsigned char *fov = nullptr;
    unsigned char savedFov = 0;
    float pitchTarget = 0, yawTarget = 0;
    bool angles = false, limits = false, zoom = false, restored = false;

    NativeCameraScope(RuntimeHostState &h, const Settings &cfg, const CameraBounds &bounds, float dt, bool inputOwned) : image(h.image) {
        std::memcpy(inputs, image + kRvaOrbitInput, sizeof(inputs));
        const DWORD panFields[] = {kRvaNativePanX,kRvaNativePanY};
        unsigned rawPan=0;
        for (unsigned i=0;i<2;++i) {pan[i]=*reinterpret_cast<short *>(image+panFields[i]);if(pan[i])rawPan|=1u<<i;}
        h.blockedPan &= rawPan;
        if (!inputOwned) h.blockedPan |= rawPan;
        for (unsigned i=0;i<2;++i) if(h.blockedPan & (1u<<i)) *reinterpret_cast<short *>(image+panFields[i])=0;
        unsigned raw = 0;
        for (unsigned i = 0; i < 9; ++i) if (inputs[i]) raw |= 1u << i;
        if (KeyDown(VK_OEM_PLUS) || KeyDown(VK_ADD)) raw |= 1u << 6;
        if (KeyDown(VK_OEM_MINUS) || KeyDown(VK_SUBTRACT)) raw |= 1u << 7;
        h.blockedOrbit &= raw;
        if (!inputOwned) h.blockedOrbit |= raw;
        unsigned char active[9];
        for (unsigned i = 0; i < 9; ++i) active[i] = inputOwned && !(h.blockedOrbit & (1u << i)) ? inputs[i] : 0;
        angles = cfg.IsModern() || cfg.viewPreset != VIEW_GAME || !inputOwned || h.blockedOrbit != 0;
        zoom = cfg.IsModern() || cfg.viewPreset != VIEW_GAME || !inputOwned || h.blockedOrbit != 0;
        limits = cfg.viewPreset != VIEW_GAME;
        if (angles) {
            auto &pt = *reinterpret_cast<float *>(image + kRvaPitchTarget);
            auto &ps = *reinterpret_cast<float *>(image + kRvaPitchSmooth);
            auto &yt = *reinterpret_cast<float *>(image + kRvaYawTarget);
            auto &ys = *reinterpret_cast<float *>(image + kRvaYawSmooth);
            const float rate = ClampFloat(dt, 0.0f, 0.25f) * cfg.orbitSpeedPct * 0.01f;
            const float minPitch = limits ? 0.0f : *reinterpret_cast<const float *>(image + kRvaMinPitch);
            const float maxPitch = limits ? 1.57079632679f : *reinterpret_cast<const float *>(image + kRvaMaxPitch);
            pitchTarget = active[2] ? *reinterpret_cast<const float *>(image + kRvaDefaultPitch) :
                pt + (active[0] ? 1.0f : active[1] ? -1.0f : 0.0f) * rate * 0.5f;
            pitchTarget = ClampFloat(pitchTarget, minPitch, maxPitch);
            yawTarget = active[5] ? *reinterpret_cast<const float *>(image + kRvaDefaultYaw) :
                yt + (active[3] ? -1.0f : active[4] ? 1.0f : 0.0f) * rate;
            yawTarget = ClampFloat(yawTarget, *reinterpret_cast<const float *>(image + kRvaMinYaw),
                *reinterpret_cast<const float *>(image + kRvaMaxYaw));
            const float alpha = CameraController::SmoothAlpha(cfg.EffectiveAngleSmoothPct(), dt);
            ps += (pitchTarget - ps) * alpha;
            ys += std::remainder(yawTarget - ys, 6.28318530718f) * alpha;
            pt = ps; yt = ys; // stock interpolation now sees equal endpoints
            std::memset(image + kRvaOrbitInput, 0, 6);
        }
        if (zoom) {
            std::memset(image + kRvaOrbitInput + 6, 0, 3);
            if (active[8]) {
                h.camera.heightTarget = bounds.defHeight;
                h.camera.zoomTarget = bounds.defZoom;
            }
        }
        if (limits) {
            const DWORD fields[] = {kRvaMinHeight, kRvaMaxHeight, kRvaMinZoom, kRvaMaxZoom};
            const float values[] = {bounds.minHeight, bounds.maxHeight, bounds.minZoom, bounds.maxZoom};
            for (int i=0;i<4;++i) {
                auto &value = *reinterpret_cast<float *>(image + fields[i]);
                savedLimits[i] = value; value = values[i];
            }
            auto *owner = *reinterpret_cast<unsigned char **>(image + kRvaCameraOwner);
            const bool liveOwner = image && image == reinterpret_cast<const unsigned char *>(GetModuleHandleW(nullptr));
            if (owner && (liveOwner ? (reinterpret_cast<std::uintptr_t>(owner) >= 0x10000u) : vrv::messages::Readable(owner, 0xd17))) {
                fov = owner + 0xd16; savedFov = *fov;
                *fov = static_cast<unsigned char>(cfg.baseFovDeg);
            }
        }
    }
    void Restore() {
        if (restored) return;
        restored = true;
        if (fov) *fov = savedFov;
        *reinterpret_cast<short *>(image+kRvaNativePanX)=pan[0];
        *reinterpret_cast<short *>(image+kRvaNativePanY)=pan[1];
        if (angles) {
            *reinterpret_cast<float *>(image + kRvaPitchTarget) = pitchTarget;
            *reinterpret_cast<float *>(image + kRvaYawTarget) = yawTarget;
            std::memcpy(image + kRvaOrbitInput, inputs, 6);
        }
        if (zoom) std::memcpy(image + kRvaOrbitInput + 6, inputs + 6, 3);
        if (limits) {
            const DWORD fields[] = {kRvaMinHeight, kRvaMaxHeight, kRvaMinZoom, kRvaMaxZoom};
            for (int i=0;i<4;++i) *reinterpret_cast<float *>(image + fields[i]) = savedLimits[i];
        }
    }
    ~NativeCameraScope() { Restore(); }
};

// The view reads its far plane from the camera whenever it rebuilds the
// projection, which forgetting its last field of view asks for. Leaving
// Satellite gives the camera back to the view that sets its own.
void KeepObjectsInView(unsigned char *image, const CameraBounds &bounds) {
    unsigned char *const camera = *reinterpret_cast<unsigned char **>(image + kRvaCameraRecord);
    if (!camera) return;
    float *const farPlane = reinterpret_cast<float *>(camera + 0x3c4);
    const float wanted = SatelliteFarPlane(bounds.maxX - bounds.minX, bounds.maxZ - bounds.minZ);
    if (*farPlane == wanted) return;
    *farPlane = wanted;
    *reinterpret_cast<float *>(image + kRvaLastFieldOfView) = -1.0f;
}

// Hook 2: SatelliteView::Update (__thiscall on View/Camera*).
void __fastcall HookedSatelliteUpdate(void *self, void *) {
    RuntimeHostState &h = Host();
    unsigned char *image = h.image;
    using OrigFn = void (__thiscall *)(void *);
    auto orig = reinterpret_cast<OrigFn>(h.satUpdateHook.bridge);
    if (!image || !orig) {
        if (orig) orig(self);
        return;
    }

    const Settings cfg = ReadLiveSettings();
    const ContextSnapshot ctx = CaptureContext(image);
    const InputOwner owner = ResolveInputOwner(ctx);
    h.owner = owner;
    const bool inputOwned = owner == OWNER_SATELLITE;

    const std::uint32_t rawHeld = SamplePhysicalKeys();
    std::uint32_t justPressed = KM_NONE;
    const std::uint32_t cleanHeld = h.latch.Update(owner, rawHeld, &justPressed);

    const bool escNow = KeyDown(VK_ESCAPE);
    if ((escNow && !h.prevEscDown) || owner != OWNER_SATELLITE) {
        h.mouseDrag.Cancel();
    }
    h.prevEscDown = escNow;

    if (owner != OWNER_SATELLITE) {
        h.SuspendCameraInput();
        h.prevRmbDown = KeyDown(VK_RBUTTON);
        h.prevMmbDown = KeyDown(VK_MBUTTON);
        if (!ctx.satelliteView || owner == OWNER_EDITOR) {
            orig(self);
            return;
        }
    }

    // Read current engine Satellite globals and bounds.
    CameraBounds bounds;
    bounds.minX      = *reinterpret_cast<const float *>(image + kRvaTerrainMinX);
    bounds.maxX      = *reinterpret_cast<const float *>(image + kRvaTerrainMaxX);
    bounds.minZ      = *reinterpret_cast<const float *>(image + kRvaTerrainMinZ);
    bounds.maxZ      = *reinterpret_cast<const float *>(image + kRvaTerrainMaxZ);
    bounds.defHeight = *reinterpret_cast<const float *>(image + kRvaDefHeight);
    bounds.minHeight = *reinterpret_cast<const float *>(image + kRvaMinHeight);
    bounds.maxHeight = *reinterpret_cast<const float *>(image + kRvaMaxHeight);
    bounds.defZoom   = *reinterpret_cast<const float *>(image + kRvaDefZoom);
    bounds.minZoom   = *reinterpret_cast<const float *>(image + kRvaMinZoom);
    bounds.maxZoom   = *reinterpret_cast<const float *>(image + kRvaMaxZoom);
    if (bounds.minX > bounds.maxX) { const float t = bounds.minX; bounds.minX = bounds.maxX; bounds.maxX = t; }
    if (bounds.minZ > bounds.maxZ) { const float t = bounds.minZ; bounds.minZ = bounds.maxZ; bounds.maxZ = t; }
    ApplyViewPreferences(h, image, cfg, bounds);
    KeepObjectsInView(image, bounds);

    float *engTarget = reinterpret_cast<float *>(image + kRvaFocusTarget);
    float *engSmooth = reinterpret_cast<float *>(image + kRvaFocusSmooth);
    float *engHTgt   = reinterpret_cast<float *>(image + kRvaHeightTarget);
    float *engHSmo   = reinterpret_cast<float *>(image + kRvaHeightSmooth);
    float *engZTgt   = reinterpret_cast<float *>(image + kRvaZoomTarget);
    float *engZSmo   = reinterpret_cast<float *>(image + kRvaZoomSmooth);

    if (!h.camSynced) {
        h.camera.target       = { engTarget[0], engTarget[1], engTarget[2] };
        h.camera.smoothed     = { engSmooth[0], engSmooth[1], engSmooth[2] };
        h.camera.heightTarget = *engHTgt;
        h.camera.heightSmooth = *engHSmo;
        h.camera.zoomTarget   = *engZTgt;
        h.camera.zoomSmooth   = *engZSmo;
        h.camera.wasdHoldSec  = 0.0f;
        h.camSynced = true;
    }
    // A native jump between frames (a click on the minimap, T-645: 0x117bdc writes
    // the focus target and smooth) moved the focus VRV left there: follow it
    // instead of writing the old focus back.
    if (h.lastFocusValid && cfg.EffectiveCameraPan()) {
        const float jx = engTarget[0] - h.lastFocus.x, jz = engTarget[2] - h.lastFocus.z;
        if (jx * jx + jz * jz > 1.0f) {
            h.camera.target   = { engTarget[0], engTarget[1], engTarget[2] };
            h.camera.smoothed = { engSmooth[0], engSmooth[1], engSmooth[2] };
        }
    }
    const float dt = CameraFrameDt(image);
    NativeCameraScope native(h, cfg, bounds, dt, inputOwned);
    h.camera.yaw   = *reinterpret_cast<const float *>(image + kRvaYawSmooth);
    h.camera.pitch = *reinterpret_cast<const float *>(image + kRvaPitchSmooth);
    h.camera.heightTarget = ClampFloat(h.camera.heightTarget, bounds.minHeight, bounds.maxHeight);
    h.camera.heightSmooth = ClampFloat(h.camera.heightSmooth, bounds.minHeight, bounds.maxHeight);
    h.camera.zoomTarget = ClampFloat(h.camera.zoomTarget, bounds.minZoom, bounds.maxZoom);
    h.camera.zoomSmooth = ClampFloat(h.camera.zoomSmooth, bounds.minZoom, bounds.maxZoom);

    const int *vpRaw = reinterpret_cast<const int *>(image + kRvaViewportRect);
    ViewportRect vp = { vpRaw[0], vpRaw[1], vpRaw[2], vpRaw[3] };
    int *pCursorX = reinterpret_cast<int *>(image + kRvaCursorX);
    int *pCursorY = reinterpret_cast<int *>(image + kRvaCursorY);
    const int cx = *pCursorX;
    const int cy = *pCursorY;
    const bool insideVp = vp.Contains(cx, cy);
    // A camera gesture needs viewport pixels and UI ownership, not an active
    // command or a raycast target. Empty ground/sky and no selection can pan.
    const bool overUi   = CameraCursorOverUi(image);

    // Logout is observed at the actual control.satellite.exit dispatch.
    // A mouse-down over guessed HUD coordinates is not a completed click.
    // Update mouse press/movement-threshold tracker (A.3).
    const bool rmbNow = inputOwned && (cleanHeld & KM_RMB) != 0;
    const bool mmbNow = inputOwned && (cleanHeld & KM_MMB) != 0;
    if (rmbNow && !h.prevRmbDown) {
        h.mouseDrag.OnPress(MBTN_RMB, cx, cy, overUi, insideVp, cfg);
    }
    if (mmbNow && !h.prevMmbDown) {
        h.mouseDrag.OnPress(MBTN_MMB, cx, cy, overUi, insideVp, cfg);
    }
    int dragDx = 0, dragDy = 0;
    h.mouseDrag.OnMove(cx, cy, ctx.windowFocused && insideVp, cfg, dragDx, dragDy);

    if (!rmbNow && h.prevRmbDown) {
        const MouseReleaseAction act = h.mouseDrag.OnRelease(MBTN_RMB, overUi, insideVp);
        if (act == RELEASE_ISSUE_ORDER) {
            h.pendingRmbClickOrder = true;
            h.pendingRmbShift      = KeyDown(VK_SHIFT);
            h.pendingRmbAlt        = KeyDown(VK_MENU);
        }
    }
    if (!mmbNow && h.prevMmbDown) {
        h.mouseDrag.OnRelease(MBTN_MMB, overUi, insideVp);
    }
    h.prevRmbDown = rmbNow;
    h.prevMmbDown = mmbNow;

    // Hotkeys (control groups, double-tap recenter, QEFXZG+T grid, Backspace).
    if (inputOwned) HandleSatelliteHotkeys(h, image, ctx, cfg, justPressed, bounds);

    const int wheelQ120 = h.wheelNotchQ120.exchange(0, std::memory_order_relaxed);
    CameraInput cin;
    cin.dt          = dt;
    cin.heldKeys    = inputOwned ? cleanHeld : KM_NONE;
    cin.cursorX     = cx;
    cin.cursorY     = cy;
    cin.cursorValid = inputOwned && ctx.windowFocused && insideVp;
    cin.overModalUi = ctx.modalMenuOpen;
    cin.viewport    = vp;
    cin.dragDx      = dragDx;
    cin.dragDy      = dragDy;
    cin.wheelSteps  = static_cast<float>(wheelQ120) / 120.0f;
    cin.keyZoomDir  = inputOwned ?
        ((((native.inputs[6] || KeyDown(VK_OEM_PLUS) || KeyDown(VK_ADD)) && !(h.blockedOrbit & (1u << 6))) ? 1.0f : 0.0f) -
         (((native.inputs[7] || KeyDown(VK_OEM_MINUS) || KeyDown(VK_SUBTRACT)) && !(h.blockedOrbit & (1u << 7))) ? 1.0f : 0.0f)) : 0.0f;
    // Native zoom-out wins opposing commands; reset wins all zoom commands.
    if (inputOwned && native.inputs[7] && !(h.blockedOrbit & (1u << 7))) cin.keyZoomDir = -1.0f;
    if (inputOwned && native.inputs[8] && !(h.blockedOrbit & (1u << 8))) cin.keyZoomDir = 0.0f;

    if (cfg.EffectiveCameraPan()) {
        CameraController::Step(h.camera, cin, bounds, cfg);
        h.camera.target.y   = TerrainFindFloor(h.camera.target.x, h.camera.target.z);
        h.camera.smoothed.y = TerrainFindFloor(h.camera.smoothed.x, h.camera.smoothed.z);
        // Feed smoothed focus into both target and smoothed before native matrix
        // build so this frame renders our exact smoothed camera position.
        engTarget[0] = h.camera.smoothed.x;
        engTarget[1] = h.camera.smoothed.y;
        engTarget[2] = h.camera.smoothed.z;
        engSmooth[0] = h.camera.smoothed.x;
        engSmooth[1] = h.camera.smoothed.y;
        engSmooth[2] = h.camera.smoothed.z;
    } else if (cfg.viewPreset != VIEW_GAME) {
        // Classic still owns focus and pan. Its explicit custom view shares
        // only height/zoom interpolation and the native orbit commands.
        cin.heldKeys = KM_NONE; cin.cursorValid = false; cin.dragDx = cin.dragDy = 0;
        cin.wheelSteps = 0;
        CameraController::Step(h.camera, cin, bounds, cfg);
    }
    if (cfg.IsModern() || cfg.viewPreset != VIEW_GAME) {
            *engHTgt = h.camera.heightSmooth;
            *engHSmo = h.camera.heightSmooth;
            *engZTgt = h.camera.zoomSmooth;
            *engZSmo = h.camera.zoomSmooth;
    }

    const Vec3 preOrigTarget = { engTarget[0], engTarget[1], engTarget[2] };
    const int savedCx = *pCursorX;
    const int savedCy = *pCursorY;
    if ((!inputOwned || cfg.SuppressStock1PxEdge()) && vp.Width() > 4 && vp.Height() > 4) {
        if (*pCursorX <= vp.left)       *pCursorX = vp.left + 1;
        if (*pCursorX >= vp.right - 1)  *pCursorX = vp.right - 2;
        if (*pCursorY <= vp.top)        *pCursorY = vp.top + 1;
        if (*pCursorY >= vp.bottom - 1) *pCursorY = vp.bottom - 2;
    }

    orig(self);

    native.Restore();

    *pCursorX = savedCx;
    *pCursorY = savedCy;

    if (cfg.EffectiveCameraPan()) {
        // Detect if native Ctrl+C / Ctrl+R / Insert snapped focus or zoom inside orig(self).
        const float dx = engTarget[0] - preOrigTarget.x;
        const float dz = engTarget[2] - preOrigTarget.z;
        if (dx * dx + dz * dz > 1.0f || (!cfg.IsModern() && (dx != 0.0f || dz != 0.0f))) {
            h.camera.target   = { engTarget[0], engTarget[1], engTarget[2] };
            h.camera.smoothed = { engSmooth[0], engSmooth[1], engSmooth[2] };
        } else {
            engTarget[0] = h.camera.target.x;
            engTarget[1] = h.camera.target.y;
            engTarget[2] = h.camera.target.z;
        }
    }
    if (cfg.IsModern() || cfg.viewPreset != VIEW_GAME) {
        *engHTgt = h.camera.heightTarget;
        *engZTgt = h.camera.zoomTarget;
    }
    h.lastFocus = { engTarget[0], engTarget[1], engTarget[2] };
    h.lastFocusValid = cfg.EffectiveCameraPan();
}

// A left press VRV handles itself must not leave the native box armed with
// the start point of an earlier click: the hold would then span from there
// and replace the selection (T-643).
void ConsumeLeftClick(unsigned char *image) {
    *(image + kRvaCmdLClick) = 0;
    *reinterpret_cast<float *>(image + kRvaBoxStartX) = -1.0f;
    *reinterpret_cast<float *>(image + kRvaBoxStartY) = -1.0f;
}

// T-643: put back the units the engine deselected after an order.
void RestoreKeptSelection(RuntimeHostState &h, unsigned char *image, int localTeam, SelectionKeeper *source=nullptr) {
    SelectionKeeper &keeper=source?*source:h.keeper;
    int keep[SelectionKeeper::kMaxUnits] = {};
    int n = 0;
    for (int i = 0; i < keeper.count; ++i) {
        const int u = keeper.units[i];
        if (u != 0 && IsAround(u) && GetTeamNum(u) == localTeam) keep[n++] = u;
    }
    keeper.Disarm();
    if (n > 0) NativeApplySelection(image, keep, n);
}

// Hook 3: CommandProcess (__cdecl) — enforces RMB drag vs order arbitration,
// Shift+Click / Alt+Click waypoint queueing, Shift-toggle & double-click same-type.
void __cdecl HookedCommandProcess() {
    RuntimeHostState &h = Host();
    unsigned char *image = h.image;
    using OrigFn = void (__cdecl *)();
    auto orig = reinterpret_cast<OrigFn>(h.cmdProcessHook.bridge);
    if (!image || !orig) {
        if (orig) orig();
        return;
    }

    const int curWorld = *reinterpret_cast<const int *>(image + kRvaCurWorld);
    const int safeWorld = (curWorld >= 0 && curWorld < 4) ? curWorld : 0;
    const bool inSatellite = (*reinterpret_cast<const std::uint32_t *>(image + kRvaViewModeTable + safeWorld * 4) == 4u);

    const bool keepCommandMenu=QueryPref("command.keepopen",0.f)>0.5f;
    const bool fpsInput=h.owner==OWNER_FPS_VEHICLE || h.owner==OWNER_FPS_PILOT;
    if(!keepCommandMenu || KeyDown(VK_TAB) || KeyDown(VK_ESCAPE) || KeyDown(VK_RBUTTON)) h.keeper.Disarm();
    if(!inSatellite && fpsInput && keepCommandMenu) {
        int selected[10]={};const int count=ReadSelectedUnits(image,selected,nullptr,10);
        const bool panel=*reinterpret_cast<const int *>(image+kRvaCommandMenuMode)!=0 || IFace_IsVisible("|CommandPanel");
        bool order=KeyDown(VK_SPACE) || (image[kRvaCmdLClick] && !CameraCursorOverUi(image));
        for(int digit=0;digit<=9 && !order;++digit) order=KeyDown('0'+digit);
        if(panel && order && count>0 && !KeyDown(VK_TAB) && !KeyDown(VK_ESCAPE)) h.keeper.Arm(selected,count,NowSeconds());
    }
    if (inSatellite && h.owner == OWNER_SATELLITE) {
        NoteCursorHit(image);
        const Settings cfg = ReadLiveSettings();
        std::uint8_t *pLClick = image + kRvaCmdLClick;
        std::uint8_t *pRClick = image + kRvaCmdRClick;
        const int localTeam   = *reinterpret_cast<const int *>(image + kRvaLocalTeam);

        // A.4: Shift-toggle single-unit selection & Double-click same-type selection.
        if (*pLClick != 0 && cfg.IsModern() && *reinterpret_cast<const std::uint8_t *>(image + kRvaDragBoxActive) == 0) {
            const int pointed = *reinterpret_cast<const int *>(image + kRvaPointedHandle);
            if (pointed > 0 && IsAround(pointed) && GetTeamNum(pointed) == localTeam && IsCraftButNotPerson(pointed)) {
                const bool shiftDown = KeyDown(VK_SHIFT);
                const int cx = *reinterpret_cast<const int *>(image + kRvaCursorX);
                const int cy = *reinterpret_cast<const int *>(image + kRvaCursorY);
                if (shiftDown) {
                    int curSel[10] = {}, nextSel[10] = {};
                    const int curCnt  = ReadSelectedUnits(image, curSel, nullptr, 10);
                    const int nextCnt = SelectionController::ToggleUnitInSelection(curSel, curCnt, pointed, nextSel, 10);
                    NativeApplySelection(image, nextSel, nextCnt);
                    ConsumeLeftClick(image);
                } else if (h.selection.CheckDoubleClick(pointed, cx, cy, NowSeconds())) {
                    UnitSnapshot snaps[128] = {};
                    int snapCount = 0;
                    for (Handle obj : AllObjects()) {
                        if (snapCount >= 128) break;
                        if (obj <= 0 || !IsAround(obj) || GetTeamNum(obj) != localTeam || !IsCraftButNotPerson(obj))
                            continue;
                        UnitSnapshot &u = snaps[snapCount];
                        u.handle = obj; u.team = localTeam; u.alive = true; u.selectable = true;
                        if (!GetObjInfo(obj, Get_CFG, u.odf)) continue;
                        const Vector p = GetPosition(obj);
                        u.pos = { p.x, p.y, p.z };
                        ++snapCount;
                    }
                    int same[10] = {};
                    const int sameCnt = SelectionController::CollectSameType(pointed, localTeam, snaps, snapCount, 180.0f, same, 10);
                    if (sameCnt > 0) {
                        NativeApplySelection(image, same, sameCnt);
                        ConsumeLeftClick(image);
                    }
                }
            }
        }

        // A.3 + A.5: RMB Drag vs Stationary Click Order & Shift/Alt Waypoint Queueing.
        int selUnits[10] = {};
        Vec3 selPos[10]  = {};
        int selCount = ReadSelectedUnits(image, selUnits, selPos, 10);
        const double now = NowSeconds();
        const bool keepSelection = QueryPref("command.keepopen",0.f)>0.5f;
        // A native box replaces the selection on purpose; Tab and Esc close it.
        if (!keepSelection || KeyDown(VK_TAB) || KeyDown(VK_ESCAPE) ||
            *reinterpret_cast<const std::uint8_t *>(image + kRvaDragBoxActive) != 0) h.keeper.Disarm();
        if (keepSelection && h.keeper.ShouldRestore(selUnits, selCount, now)) {
            RestoreKeptSelection(h, image, localTeam);
            selCount = ReadSelectedUnits(image, selUnits, selPos, 10);
        }

        // Shift+LMB on the world appends a direction without letting native
        // selection clear the selected group. Friendly craft retain their
        // Shift-selection gesture. T-643: the press is decided on release, so
        // a jittered click queues its point and a real drag becomes the
        // native Shift box from where the press started.
        const int cursorX = *reinterpret_cast<const int *>(image + kRvaCursorX);
        const int cursorY = *reinterpret_cast<const int *>(image + kRvaCursorY);
        switch (h.shiftClick.Update(KeyDown(VK_LBUTTON), cursorX, cursorY, cfg.dragStartPx)) {
        case ShiftClickGesture::HOLD:
            *reinterpret_cast<float *>(image + kRvaBoxStartX) = -1.0f;
            break;
        case ShiftClickGesture::APPEND:
            PushOrderRequest(h.shiftClickReq);
            break;
        case ShiftClickGesture::BOX:
            *reinterpret_cast<float *>(image + kRvaBoxStartX) = static_cast<float>(h.shiftClick.x);
            *reinterpret_cast<float *>(image + kRvaBoxStartY) = static_cast<float>(h.shiftClick.y);
            break;
        default:
            break;
        }
        if (*pLClick != 0 && KeyDown(VK_SHIFT) && selCount > 0 &&
            *reinterpret_cast<const std::uint8_t *>(image + kRvaDragBoxActive) == 0) {
            Vec3 ground = {};
            int pointed = 0;
            if (ReadCursorGroundOrTarget(image, ground, pointed) &&
                !(pointed > 0 && IsAround(pointed) && GetTeamNum(pointed) == localTeam && IsCraftButNotPerson(pointed))) {
                HostOrderRequest req = {};
                req.kind = HREQ_WAYPOINT_APPEND;
                req.wpKind = pointed > 0 && IsAround(pointed) &&
                    !IsTeamAllied(GetTeamNum(pointed), localTeam) ? WP_ATTACK : WP_MOVE;
                req.pos = ground;
                req.targetHandle = req.wpKind == WP_ATTACK ? pointed : 0;
                req.unitCount = selCount;
                std::memcpy(req.units, selUnits, sizeof(selUnits));
                std::memcpy(req.unitPos, selPos, sizeof(selPos));
                h.shiftClickReq = req;
                h.shiftClick.Press(cursorX, cursorY);
                ConsumeLeftClick(image);
            }
        }

        if (cfg.EffectiveDragRmb()) {
            // Suppress immediate press-time cmd_rclick so camera drags NEVER emit orders.
            if (*pRClick != 0) {
                *pRClick = 0;
            }
            if (h.pendingRmbClickOrder) {
                h.pendingRmbClickOrder = false;
                Vec3 ground = {};
                int pointed = 0;
                const bool validHit = ReadCursorGroundOrTarget(image, ground, pointed);
                if (validHit && selCount > 0 && (h.pendingRmbShift || h.pendingRmbAlt)) {
                    HostOrderRequest req = {};
                    req.kind         = HREQ_WAYPOINT_APPEND;
                    req.wpKind       = h.pendingRmbAlt ? WP_PATROL :
                                       (pointed > 0 && !IsTeamAllied(GetTeamNum(pointed), localTeam) ? WP_ATTACK : WP_MOVE);
                    req.pos          = ground;
                    req.targetHandle = (req.wpKind == WP_ATTACK) ? pointed : 0;
                    req.unitCount    = selCount;
                    std::memcpy(req.units, selUnits, sizeof(selUnits));
                    std::memcpy(req.unitPos, selPos, sizeof(selPos));
                    PushOrderRequest(req);
                } else {
                    if (selCount > 0) {
                        // Clear any prior waypoint queue so normal Go To replaces cleanly.
                        HostOrderRequest clr = {};
                        clr.kind      = HREQ_WAYPOINT_REPLACE;
                        clr.wpKind    = WP_MOVE;
                        clr.pos       = ground;
                        clr.targetHandle = -1; // Marker: native *pRClick dispatches actual command
                        clr.unitCount = selCount;
                        std::memcpy(clr.units, selUnits, sizeof(selUnits));
                        PushOrderRequest(clr);
                    }
                    *pRClick = 1;
                }
            }
        } else if (*pRClick != 0 && selCount > 0) {
            // Classic or MMB-only drag: still support Shift+RMB / Alt+RMB waypoint queueing!
            const bool shiftDown = KeyDown(VK_SHIFT);
            const bool altDown   = KeyDown(VK_MENU);
            Vec3 ground = {};
            int pointed = 0;
            if ((shiftDown || altDown) && ReadCursorGroundOrTarget(image, ground, pointed)) {
                HostOrderRequest req = {};
                req.kind         = HREQ_WAYPOINT_APPEND;
                req.wpKind       = altDown ? WP_PATROL :
                                   (pointed > 0 && !IsTeamAllied(GetTeamNum(pointed), localTeam) ? WP_ATTACK : WP_MOVE);
                req.pos          = ground;
                req.targetHandle = (req.wpKind == WP_ATTACK) ? pointed : 0;
                req.unitCount    = selCount;
                std::memcpy(req.units, selUnits, sizeof(selUnits));
                std::memcpy(req.unitPos, selPos, sizeof(selPos));
                PushOrderRequest(req);
                *pRClick = 0;
            } else {
                HostOrderRequest clr = {};
                clr.kind         = HREQ_WAYPOINT_REPLACE;
                clr.targetHandle = -1;
                clr.unitCount    = selCount;
                std::memcpy(clr.units, selUnits, sizeof(selUnits));
                PushOrderRequest(clr);
            }
        }

        // T-643: an order given to the world (LMB, Space, or a menu digit)
        // keeps its units selected; the engine deselects them right after.
        // The native Satellite RMB is the command panel's Cancel (seen in
        // game: selection cleared, no new goal), so it still deselects.
        if (*pRClick != 0) h.keeper.Disarm();
        else if (keepSelection && selCount > 0 && !h.shiftClick.pending &&
                 *reinterpret_cast<const std::uint8_t *>(image + kRvaDragBoxActive) == 0) {
            const bool menuOpen = *reinterpret_cast<const int *>(image + kRvaCommandMenuMode) != 0 ||
                IFace_IsVisible("|CommandPanel");
            bool orderKey = KeyDown(VK_SPACE);
            for (int d = 0; d <= 9 && menuOpen && !orderKey; ++d) orderKey = KeyDown('0' + d);
            const bool worldClick = *pLClick != 0 && !CameraCursorOverUi(image);
            if (worldClick || orderKey) h.keeper.Arm(selUnits, selCount, now);
        }
    }

    orig();

    if(h.productionKeeper.count) {
        if(KeyDown(VK_TAB) || KeyDown(VK_ESCAPE) || KeyDown(VK_RBUTTON) ||
            h.productionEpoch!=vrv::input::PanelEpoch() || (!fpsInput && h.owner!=OWNER_SATELLITE)) h.productionKeeper.Disarm();
        else {
            int after[SelectionKeeper::kMaxUnits]={};const int count=ReadSelectedUnits(image,after,nullptr,SelectionKeeper::kMaxUnits);
            if(h.productionKeeper.ShouldRestore(after,count,NowSeconds()))
                RestoreKeptSelection(h,image,*reinterpret_cast<const int*>(image+kRvaLocalTeam),&h.productionKeeper);
        }
    }
    if (keepCommandMenu && (fpsInput || (inSatellite && h.owner==OWNER_SATELLITE)) && h.keeper.count > 0) {
        int after[10] = {};
        const int afterCount = ReadSelectedUnits(image, after, nullptr, 10);
        if (h.keeper.ShouldRestore(after, afterCount, NowSeconds()))
            RestoreKeptSelection(h, image, *reinterpret_cast<const int *>(image + kRvaLocalTeam));
    }
}

// Hook 4: 3D terrain-draped waypoint markers and connecting path ribbons.
void AppendTerrainQuad(vrv::marker::Mesh &mesh, int texture, unsigned flags,
                       float x0, float z0, float x1, float z1,
                       float x2, float z2, float x3, float z3,
                       const float rgba[4], float u, float v) {
    if (mesh.vertexCount + 4 > static_cast<int>(mesh.vertices.size()) ||
        mesh.indexCount + 6 > static_cast<int>(mesh.indices.size())) {
        if (mesh.vertexCount > 0) {
            vrv::marker::Submit(mesh, texture, flags);
        }
        mesh.vertexCount = 0;
        mesh.indexCount  = 0;
    }
    const float xs[4] = { x0, x1, x2, x3 };
    const float zs[4] = { z0, z1, z2, z3 };
    const int base = mesh.vertexCount;
    for (int i = 0; i < 4; ++i) {
        const float y = TerrainFindFloor(xs[i], zs[i]);
        if (!std::isfinite(y)) return;
        mesh.vertices[mesh.vertexCount++] = {
            xs[i], y + 0.30f, zs[i], rgba[0], rgba[1], rgba[2], rgba[3], u, v
        };
    }
    const int tris[6] = { 0, 1, 2, 0, 2, 3 };
    for (int idx : tris) {
        mesh.indices[mesh.indexCount++] = static_cast<std::uint16_t>(base + idx);
    }
}

void WaypointColor(WaypointKind kind, float outRgba[4], UnitRole role = UNIT_COMBAT) {
    if(kind == WP_ATTACK && role == UNIT_SCAVENGER) {
        outRgba[0] = outRgba[1] = outRgba[2] = 1.0f; outRgba[3] = 0.90f; return;
    }
    if(kind == WP_ATTACK && role == UNIT_SERVICE) {
        outRgba[0] = 0.35f; outRgba[1] = 0.95f; outRgba[2] = 0.90f; outRgba[3] = 0.90f; return;
    }
    if(kind == WP_ATTACK && role == UNIT_UTILITY) kind = WP_MOVE;
    switch (kind) {
    case WP_PATROL: outRgba[0] = 0.20f; outRgba[1] = 0.82f; outRgba[2] = 1.00f; outRgba[3] = 0.88f; break;
    case WP_ATTACK: outRgba[0] = 1.00f; outRgba[1] = 0.24f; outRgba[2] = 0.18f; outRgba[3] = 0.90f; break;
    case WP_DEFEND: outRgba[0] = 1.00f; outRgba[1] = 0.78f; outRgba[2] = 0.16f; outRgba[3] = 0.88f; break;
    case WP_FOLLOW: outRgba[0] = 0.35f; outRgba[1] = 0.95f; outRgba[2] = 0.82f; outRgba[3] = 0.88f; break;
    default:        outRgba[0] = 0.18f; outRgba[1] = 0.95f; outRgba[2] = 0.38f; outRgba[3] = 0.88f; break;
    }
}

void __cdecl RenderWaypointOverlays() {
    RuntimeHostState &h = Host();
    if (!h.image || h.overlayCount <= 0) return;
    if (ReadLiveSettings().queuePath == 0) return;
    if (!vrv::marker::markerImage || !vrv::marker::backend.findSprite) return;

    const int spriteCount = *reinterpret_cast<const int *>(vrv::marker::markerImage + 0xa8b2ecc);
    if (spriteCount <= 0 || spriteCount > 1024) return;
    if (vrv::marker::whiteSprite < 0) {
        vrv::marker::whiteSprite = reinterpret_cast<int (__fastcall *)(const char *)>(
            vrv::marker::backend.findSprite)("square.1");
    }
    if (vrv::marker::whiteSprite < 0 || vrv::marker::whiteSprite >= spriteCount) return;
    const auto *sprite = vrv::marker::markerImage + 0xa8b5ed0 + vrv::marker::whiteSprite * 48;
    const bool liveMarker = vrv::marker::markerImage == reinterpret_cast<const unsigned char *>(GetModuleHandleW(nullptr));
    if (!liveMarker && !vrv::messages::Readable(sprite, 48)) return;
    const float u = (*reinterpret_cast<const float *>(sprite + 4) + *reinterpret_cast<const float *>(sprite + 20)) * 0.5f;
    const float v = (*reinterpret_cast<const float *>(sprite + 12) + *reinterpret_cast<const float *>(sprite + 28)) * 0.5f;
    if (!std::isfinite(u) || !std::isfinite(v)) return;
    const int texture    = *reinterpret_cast<const int *>(sprite);
    const unsigned flags = *reinterpret_cast<const unsigned *>(sprite + 44);

    vrv::marker::Mesh mesh;
    for (int i = 0; i < h.overlayCount; ++i) {
        const OverlayUnitPath &up = h.overlayPaths[i];
        if (up.unit <= 0 || up.count <= 0 || !IsAround(up.unit)) continue;
        // Draw queued paths for selected units (or all owned queued units while in Satellite).
        const int curWorld = *reinterpret_cast<const int *>(h.image + kRvaCurWorld);
        const bool inSat = (*reinterpret_cast<const std::uint32_t *>(
            h.image + kRvaViewModeTable + ((curWorld >= 0 && curWorld < 4) ? curWorld : 0) * 4) == 4u);
        if (!IsSelected(up.unit) && !inSat) continue;
        const float alphaBoost = IsSelected(up.unit) ? 1.0f : 0.45f;

        // Subdivided terrain-draped ribbon between two points. The actual
        // engine route is fed through this span by span, so corners and
        // obstacle detours stay where the unit will really drive.
        auto drawRibbon = [&](const Vector &a, const Vector &b, const float lineRgba[4]) {
            const float dx = b.x - a.x;
            const float dz = b.z - a.z;
            const float len = std::sqrt(dx * dx + dz * dz);
            if (len <= 0.75f || len >= 8192.0f) return;
            const float nx = (dz / len) * 0.35f;
            const float nz = (-dx / len) * 0.35f;
            const int segs = len > 96.0f ? 12 : (static_cast<int>(len / 8.0f) + 1);
            for (int s = 0; s < segs; ++s) {
                const float t0 = static_cast<float>(s) / static_cast<float>(segs);
                const float t1 = static_cast<float>(s + 1) / static_cast<float>(segs);
                const float ax = a.x + dx * t0, az = a.z + dz * t0;
                const float bx = a.x + dx * t1, bz = a.z + dz * t1;
                AppendTerrainQuad(mesh, texture, flags,
                                  ax - nx, az - nz, ax + nx, az + nz,
                                  bx + nx, bz + nz, bx - nx, bz - nz,
                                  lineRgba, u, v);
            }
        };

        Vector prev = GetPosition(up.unit);
        for (int n = 0; n < up.count; ++n) {
            const WaypointNode &wp = up.nodes[n];
            Vector goal = { wp.pos.x, wp.pos.y, wp.pos.z };
            if (wp.target > 0 && IsAround(wp.target)) {
                goal = GetPosition(wp.target);
            }
            float rgba[4] = {};
            WaypointColor(wp.kind, rgba, up.role);
            rgba[3] *= alphaBoost;
            float lineRgba[4] = { rgba[0], rgba[1], rgba[2], rgba[3] * 0.68f };

            const OverlayUnitPath::Route &route = up.routes[n];
            if (route.count >= 2) {
                for (int r = 0; r < route.count; ++r) {
                    const Vector p = { route.points[r].x, route.points[r].y, route.points[r].z };
                    drawRibbon(prev, p, lineRgba);
                    prev = p;
                }
                drawRibbon(prev, goal, lineRgba);
            } else {
                drawRibbon(prev, goal, lineRgba);
            }

            // Crisp diamond waypoint marker at goal.
            const float r = IsSelected(up.unit) ? 2.1f : 1.4f;
            AppendTerrainQuad(mesh, texture, flags,
                              goal.x,     goal.z + r,
                              goal.x + r, goal.z,
                              goal.x,     goal.z - r,
                              goal.x - r, goal.z,
                              rgba, u, v);
            prev = goal;
        }
    }
    if (mesh.vertexCount > 0) {
        vrv::marker::Submit(mesh, texture, flags);
    }
}

} // namespace

void InstallHooks() {
    RuntimeHostState &h = Host();
    if (h.installed) return;
    unsigned char *image = vrv::messages::VerifiedImage(GetModuleHandleW(nullptr));
    if (!image) return;

    // Verify relocated 6-byte mov cl, [image + kRvaInputThrottleUp] at kRvaPlayerWasdGate.
    unsigned char expectedWasd[6] = { 0x8a, 0x0d, 0, 0, 0, 0 };
    const auto vaThrottleUp = static_cast<std::uint32_t>(
        reinterpret_cast<std::uintptr_t>(image + kRvaInputThrottleUp));
    std::memcpy(expectedWasd + 2, &vaThrottleUp, 4);

    if (!vrv::messages::Readable(image + kRvaRegister3DOverlay, 5) ||
        std::memcmp(image + kRvaRegister3DOverlay, kReg3DSig, 4) != 0 ||
        !vrv::messages::Readable(image + kRvaUnregister3DOverlay, 5) ||
        std::memcmp(image + kRvaUnregister3DOverlay, kReg3DSig, 4) != 0) {
        VrvLog("SatelliteRTS: 3D overlay registry signature mismatch; hooks skipped");
        return;
    }

    h.image = image;
    h.latch.Reset();
    h.mouseDrag.Reset();
    h.key4Edge.held = KeyDown('4');
    h.camSynced = false;
    h.lastFocusValid = false;

    const bool okWasd = h.wasdHook.Install(image + kRvaPlayerWasdGate, expectedWasd, &OnBeforePlayerWasd);
    const bool okSat  = h.satUpdateHook.Install(image + kRvaSatelliteUpdate, kPrologue6Std, &HookedSatelliteUpdate);
    const bool okCmd  = h.cmdProcessHook.Install(image + kRvaCommandProcess, kPrologue6Std, &HookedCommandProcess);
    const bool okLogout = h.satelliteControlHook.Install(reinterpret_cast<HMODULE>(image),
        kRvaSatelliteControl, kSatelliteControlEntry, sizeof(kSatelliteControlEntry), &SatelliteControlEvent);
    if (!okWasd || !okSat || !okCmd || !okLogout) {
        h.satelliteControlHook.Remove();
        h.cmdProcessHook.Remove();
        h.satUpdateHook.Remove();
        h.wasdHook.Remove();
        h.image = nullptr;
        VrvLog("SatelliteRTS: hook installation failed (wasd=%d sat=%d cmd=%d logout=%d)",
               okWasd ? 1 : 0, okSat ? 1 : 0, okCmd ? 1 : 0, okLogout ? 1 : 0);
        return;
    }

    if (!h.msgHook) {
        h.msgHook = SetWindowsHookExW(WH_GETMESSAGE, &ThreadGetMsgHook, nullptr, GetCurrentThreadId());
    }

    if (!h.overlayRegistered) {
        using RegOverlayFn = void (__fastcall *)(void (__cdecl *)());
        reinterpret_cast<RegOverlayFn>(image + kRvaRegister3DOverlay)(&RenderWaypointOverlays);
        h.overlayRegistered = true;
    }

    h.comBunkerKey4Enabled.store(true, std::memory_order_relaxed);
    h.installed = true;
    VrvLog("SatelliteRTS: hooks installed (camera, command, WASD, native Logout); native view request ring ready");
}

void RemoveHooks() {
    RuntimeHostState &h = Host();
    h.satelliteControlHook.Remove();
    if (h.overlayRegistered && h.image) {
        using UnregOverlayFn = void (__fastcall *)(void (__cdecl *)());
        reinterpret_cast<UnregOverlayFn>(h.image + kRvaUnregister3DOverlay)(&RenderWaypointOverlays);
        h.overlayRegistered = false;
    }
    if (h.msgHook) {
        UnhookWindowsHookEx(h.msgHook);
        h.msgHook = nullptr;
    }
    h.cmdProcessHook.Remove();
    h.satUpdateHook.Remove();
    h.wasdHook.Remove();
    h.mouseDrag.Reset();
    h.latch.Reset();
    h.exitState.Reset();
    h.satelliteWasOn = false;
    h.key4Edge.Reset();
    h.fpsKey4Press.store(false, std::memory_order_relaxed);
    h.comBunkerTogglePending.store(false, std::memory_order_relaxed);
    vrv::input::SatelliteLogoutRequests() = 0;
    h.overlayCount = 0;
    h.camSynced    = false;
    h.lastFocusValid = false;
    h.installed    = false;
    h.image        = nullptr;
}

bool HooksActive() {
    return Host().installed;
}

void SetPreferenceReader(float (*readerFn)(const char *key)) {
    Host().prefReader = readerFn;
}

Settings CurrentSettings() {
    return ReadLiveSettings();
}

InputOwner CurrentOwner() {
    return Host().owner;
}

bool IsSatelliteActive() {
    RuntimeHostState &h = Host();
    if (!h.image) return false;
    const int curWorld = *reinterpret_cast<const int *>(h.image + kRvaCurWorld);
    const int safeWorld = (curWorld >= 0 && curWorld < 4) ? curWorld : 0;
    return (*reinterpret_cast<const std::uint32_t *>(h.image + kRvaViewModeTable + safeWorld * 4) == 4u);
}

bool PopOrderRequest(HostOrderRequest &outReq) {
    RuntimeHostState &h = Host();
    std::lock_guard<std::mutex> lock(h.reqMutex);
    if (h.reqCount <= 0) return false;
    outReq = h.requests[h.reqHead];
    h.reqHead = (h.reqHead + 1) % 16;
    --h.reqCount;
    return true;
}

// Actual native route for a Satellite leg (Public 2.0.185 AiPath): vtable,
// name, point count at +0x8, interleaved XZ points at +0xc, path type at
// +0x10 (3 = BAD_PATH, the engine's straight two-point fallback). Resolved by
// its exported name so the mission DLL gains no link dependency and the
// standalone fixture stays inert.
bool EngineAiRoute(const Vec3 &start, const Vec3 &goal, RouteSamples &out) {
    out.count = 0;
    struct AiPathImage {
        void        *vtable;
        const char  *name;
        int          count;
        const float *points;
        int          pathType;
        int          stamp;
    };
    typedef AiPathImage *(__cdecl *FindAiPathFn)(const Vec3 &, const Vec3 &);
    typedef void (__cdecl *FreeAiPathFn)(AiPathImage *);
    static FindAiPathFn find = nullptr;
    static FreeAiPathFn release = nullptr;
    static bool resolved = false;
    if (!resolved) {
        resolved = true;
        HMODULE game = GetModuleHandleW(nullptr);
        if (game) {
            find = reinterpret_cast<FindAiPathFn>(GetProcAddress(game,
                "?FindAiPath@@YAPAVAiPath@@ABUVector@@0@Z"));
            release = reinterpret_cast<FreeAiPathFn>(GetProcAddress(game,
                "?FreeAiPath@@YAXPAVAiPath@@@Z"));
        }
    }
    static bool noted = false;
    if (!noted) {
        noted = true;
        VrvLog("Satellite route: %s", find && release
            ? "native FindAiPath available" : "native FindAiPath unavailable (straight lines)");
    }
    if (!find || !release) return false;

    struct CacheEntry {
        int          sx = 0, sz = 0, gx = 0, gz = 0;
        unsigned     stamp = 0;
        RouteSamples samples;
    };
    static CacheEntry cache[32];
    static unsigned calls = 0, windowCalls = 0, computed = 0;
    ++calls;
    // Bound pathfinder work per overlay publish; cached legs fill in first.
    if (calls - windowCalls >= 256) { windowCalls = calls; computed = 0; }
    const int sx = static_cast<int>(std::lround(start.x * 0.5f));
    const int sz = static_cast<int>(std::lround(start.z * 0.5f));
    const int gx = static_cast<int>(std::lround(goal.x * 0.5f));
    const int gz = static_cast<int>(std::lround(goal.z * 0.5f));
    for (const CacheEntry &entry : cache) {
        if (entry.stamp == 0 || entry.sx != sx || entry.sz != sz ||
            entry.gx != gx || entry.gz != gz) continue;
        if (calls - entry.stamp > 4096) continue;
        out = entry.samples;
        return out.count >= 2;
    }
    if (computed >= 8) return false;
    ++computed;

    AiPathImage *path = find(start, goal);
    if (!path) return false;
    int copied = 0;
    if (path->count >= 2 && path->count <= 4096 && path->points) {
        copied = ThinRoute(path->points, path->count, goal, out);
    }
    release(path);
    if (copied < 2) return false;
    static bool routed = false;
    if (!routed) {
        routed = true;
        VrvLog("Satellite route: native path with %d of %d points", copied, out.count);
    }
    for (int i = 0; i < out.count; ++i) {
        const float y = TerrainFindFloor(out.points[i].x, out.points[i].z);
        out.points[i].y = std::isfinite(y) ? y : goal.y;
    }
    CacheEntry &slot = cache[calls % 32];
    slot.sx = sx; slot.sz = sz; slot.gx = gx; slot.gz = gz;
    slot.stamp = calls;
    slot.samples = out;
    return true;
}

void PublishOverlayState(const WaypointPlanner &planner, int localTeam) {
    RuntimeHostState &h = Host();
    h.overlayTeam  = localTeam;
    int outIdx     = 0;
    const int n    = planner.TrackedUnitCount();
    for (int i = 0; i < n && outIdx < 64; ++i) {
        const UnitQueue *q = planner.TrackedSlot(i);
        if (!q || q->unit <= 0 || q->count <= 0) continue;
        if (localTeam > 0 && q->team > 0 && q->team != localTeam) continue;
        OverlayUnitPath &dst = h.overlayPaths[outIdx++];
        dst.unit  = q->unit;
        dst.role  = q->role;
        dst.count = q->count > 16 ? 16 : q->count;
        const Vector unit = GetPosition(q->unit);
        Vec3 from = { unit.x, unit.y, unit.z };
        for (int k = 0; k < dst.count; ++k) {
            dst.nodes[k]  = q->nodes[k];
            dst.routes[k].count = 0;
            Vec3 goal = q->nodes[k].pos;
            if (q->nodes[k].target > 0 && IsAround(q->nodes[k].target)) {
                const Vector target = GetPosition(q->nodes[k].target);
                goal = { target.x, target.y, target.z };
            }
            // Target-order legs move with the target; only ground legs have a
            // stable route the engine can draw.
            if (q->nodes[k].target == 0) {
                RouteSamples samples;
                if (EngineAiRoute(from, goal, samples) &&
                    samples.count >= 2 && samples.count <= kOverlayRoutePoints) {
                    dst.routes[k].count = static_cast<unsigned char>(samples.count);
                    for (int r = 0; r < samples.count; ++r) dst.routes[k].points[r] = samples.points[r];
                }
            }
            from = goal;
        }
    }
    h.overlayCount = outIdx;
}

SelectionController &Groups() {
    return Host().selection;
}

void NotifyUnitRemoved(int handle) {
    Host().selection.PurgeHandle(handle);
}

void KeepProductionSelection() {
    RuntimeHostState &h=Host();if(!h.image) return;
    int selected[SelectionKeeper::kMaxUnits]={};const int count=ReadSelectedUnits(h.image,selected,nullptr,SelectionKeeper::kMaxUnits);
    if(count>0) {h.productionKeeper.Arm(selected,count,NowSeconds());h.productionEpoch=vrv::input::PanelEpoch();}
}

// T-746: Build() is a native build order and closes the player's command
// panel. KeepProductionSelection armed the selection; put it back at once so
// the panel returns, instead of waiting for the keeper's next tick.
void RestoreProductionSelection() {
    RuntimeHostState &h=Host();
    if(!h.image||!h.productionKeeper.count) return;
    RestoreKeptSelection(h,h.image,*reinterpret_cast<const int*>(h.image+kRvaLocalTeam),&h.productionKeeper);
}

// T-866: in the owner's game every group key opened an empty command panel
// for minutes. The group select (image+0x1a304e) keeps a bit per selected
// group (image+0x4a59f8) and selects the members of the local team's group;
// this names that state for VRV.log. Reads only.
void DescribeNativeSelection(char *out, size_t size) {
    if (!out || size == 0) return;
    out[0] = 0;
    RuntimeHostState &h = Host();
    if (!h.image) return;
    constexpr DWORD kRvaSelectedGroupMask = 0x4a59f8;
    const int team = *reinterpret_cast<const int *>(h.image + kRvaLocalTeam);
    int written = sprintf_s(out, size, "native menu %d, selected %d, group mask %03x, keeper %d, team %d, group sizes",
        *reinterpret_cast<const int *>(h.image + kRvaCommandMenuMode),
        *reinterpret_cast<const int *>(h.image + kRvaSelectedCount),
        *reinterpret_cast<const unsigned *>(h.image + kRvaSelectedGroupMask) & 0x3ffu,
        h.productionKeeper.count, team);
    if (team <= 0 || team >= 16) return;
    const int *counts = reinterpret_cast<const int *>(h.image + kRvaGroupCounts) + team * 10;
    for (int g = 0; g < 10 && written > 0 && static_cast<size_t>(written) < size; ++g) {
        const int n = sprintf_s(out + written, size - written, "%s%d", g ? "/" : " ", counts[g]);
        if (n < 0) break;
        written += n;
    }
}

void SelectLocalUnits(const int *handles, int count) {
    RuntimeHostState &h = Host();
    if (h.image && handles && count > 0) {
        NativeApplySelection(h.image, handles, count);
    }
}

void SetComBunkerKey4Enabled(bool enabled) {
    Host().comBunkerKey4Enabled.store(enabled, std::memory_order_relaxed);
}

bool ComBunkerKey4Enabled() {
    return Host().comBunkerKey4Enabled.load(std::memory_order_relaxed);
}

bool PopComBunkerToggleRequest() {
    return Host().comBunkerTogglePending.exchange(false, std::memory_order_relaxed);
}

namespace {
// The game's own view requests: view.set.* writes one into this ring and the
// view manager consumes it on its next frame. The ring index is the clock's
// request counter, masked to the 128 slots the game uses.
bool PushViewRequest(unsigned char *image, int requestedView) {
    if (!image) return false;
    auto *clock = *reinterpret_cast<unsigned char *const *>(image + kRvaSimClockPtr);
    if (!clock || !vrv::messages::Readable(clock, 0x80)) return false;
    const int slot = (*reinterpret_cast<const int *>(clock + 0x68) + 1) & 0x7f;
    auto *ring = reinterpret_cast<int *>(image + kRvaViewCommandRing);
    ring[slot] = requestedView;
    *reinterpret_cast<unsigned *>(image + kRvaViewCommandPending) = 1;
    return true;
}
} // namespace

void NoteSatelliteLogout() {
    RuntimeHostState &h = Host();
    if (!IsSatelliteActive() || h.exitState.pending) return;
    int terminal = 0;
    if (h.image) {
        const int curWorld = *reinterpret_cast<const int *>(h.image + kRvaCurWorld);
        const int world = (curWorld >= 0 && curWorld < 4) ? curWorld : 0;
        terminal = *reinterpret_cast<const int *>(h.image + kRvaActiveTerminal + world * 4);
    }
    h.exitState.Request(true, NowSeconds(), terminal != 0);
    VrvLog("SatelliteRTS: logout requested (terminal %d)", terminal);
}

bool EnterSatellite() {
    RuntimeHostState &h = Host();
    if (!h.image || IsSatelliteActive()) return false;
    // view.set.satellite is a cheat-gated debug command in public185. Our
    // callers already require a friendly powered terminal: queue the native
    // view request directly, including after loading an ordinary saved game.
    if (!PushViewRequest(h.image, 4)) return false;
    VrvLog("SatelliteRTS: native Satellite view request queued from Key 4");
    return true;
}

bool ExitSatellite() {
    NoteSatelliteLogout(); // the engine reports the same command; this arms it first
    IFace_ConsoleCmd("control.satellite.exit");
    return true;
}

void ApplySatelliteExitFallback() {
    RuntimeHostState &h = Host();
    if (!h.image) { h.exitState.Reset(); return; }
    // A real terminal gets one turn for CMD_LOGOFF. Sessionless Key4 entry
    // has nothing to log off and queues its view removal on this same turn.
    if (!h.exitState.Take(IsSatelliteActive(), NowSeconds())) return;
    // Native requests add a priority slot unless bit 0x100 removes it.
    // Adding FPS leaves Satellite above it; remove Satellite's own slot so
    // the native stack reveals the player's existing view (including FPS 0).
    if (!PushViewRequest(h.image, 0x100 | 4)) {
        VrvLog("SatelliteRTS: logout fallback has no view ring");
        return;
    }
    VrvLog("SatelliteRTS: engine logout left no session; native Satellite removal queued");
}

bool TakeFpsKey4Press() {
    return Host().fpsKey4Press.exchange(false, std::memory_order_relaxed);
}

bool CommandPanelOpen() {
    RuntimeHostState &h = Host();
    return h.image && (*reinterpret_cast<const int *>(h.image + kRvaCommandMenuMode) != 0 ||
                       IFace_IsVisible("|CommandPanel"));
}

bool CommandMenuComposing() {
    RuntimeHostState &h = Host();
    return h.image && *reinterpret_cast<const int *>(h.image + kRvaCommandMenuMode) != 0;
}

} } // namespace vrv::satrts
