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
#include "EngineRigApproach.h"
#include "DrapedRouteCache.h"
#include "FrameGuard.h"
#include "FrameAttribution.h"
#include "GamePrefs.h"
#include "GotoMarker.h"
#include "MotionTrace.h"
#include "ProfilePath.h"
#include "VisualRouteScheduler.h"
#include "WorldObjectIndex.h"
#include "VrvLog.h"

#include <atomic>
#include <cctype>
#include <cmath>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <mutex>
#include <set>
#include <string>
#include <unordered_map>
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
    enum PathKind { PathNormal, PathPool, PathBuild };
    struct Route {
        unsigned char count = 0;
        bool          straight = true;
        Vec3          points[kOverlayRoutePoints] = {};
    };
    int          unit      = 0;
    int          count     = 0;
    UnitRole     role      = UNIT_COMBAT;
    bool         isTurret  = false;
    bool         direct    = false;
    PathKind     kind      = PathNormal;
    WaypointNode nodes[16] = {};
    Route        routes[16] = {};
};

struct GroundOrderWatch {
    struct Unit {
        Handle handle = 0;
        int command = CMD_NONE;
        Handle target = 0;
        vrv::marker::Point point{};
    };
    vrv::marker::Point requested{};
    std::array<Unit, formation::kMaxUnits> units{};
    formation::Order order = formation::Move;
    bool hasRequested = true;
    bool repeat = false;
    int count = 0;
    std::uint64_t at = 0;
};

struct OrderCue {
    enum Kind { Attack, Follow, Pool, Build, Scavenger };
    Handle unit, target;
    Kind kind;
    UnitRole role = UNIT_COMBAT;
    Vec3 pos{}; // Build: the site when no target handle names it
    bool isTurret = false;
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
    bool                 prevSatLmbDown       = false;
    bool                 prevEscDown          = false;
    bool                 groundOrderSpaceDown = false;
    std::atomic<std::uint64_t> groundOrderSpaceQueuedAt{0};
    std::atomic<bool>    groundOrderSpaceCtrl{false};
    GroundOrderWatch     groundOrder;
    ShiftClickGesture    shiftClick;
    HostOrderRequest     shiftClickReq        = {};
    SelectionKeeper      keeper;
    SelectionKeeper      productionKeeper;
    std::uint64_t        productionEpoch=0;

    std::mutex           reqMutex;
    HostOrderRequest     requests[16]     = {};
    int                  reqHead          = 0;
    int                  reqCount         = 0;
    struct VrvGotoRecord { Handle unit = 0; Vec3 pos{}; std::uint64_t at = 0; };
    VrvGotoRecord        recentVrvGotos[64] = {};
    int                  recentVrvGotoNext  = 0;
    Vec3                 lastFormationOrigin = {};
    std::uint64_t        lastFormationOriginAt = 0;

    std::atomic<bool>    comBunkerKey4Enabled{false};
    std::atomic<bool>    comBunkerTogglePending{false};

    bool                 satelliteWasOn  = false;
    FpsKey4Edge          key4Edge;
    std::atomic<bool>    fpsKey4Press{false};
    SatelliteExitState   exitState;

    static constexpr int kMaxOverlayPaths = 128;
    struct PrevRouteEntry {
        Handle                   unit = 0;
        std::uint8_t             leg  = 0;
        OverlayUnitPath::PathKind kind = OverlayUnitPath::PathNormal;
        float                    goalX = 0.0f, goalZ = 0.0f;
        float                    minX = 0.0f, minZ = 0.0f, maxX = 0.0f, maxZ = 0.0f;
        OverlayUnitPath::Route   route{};
    };
    OverlayUnitPath      overlayPaths[kMaxOverlayPaths] = {};
    int                  overlayCount     = 0;
    int                  overlayTeam      = 1;
    std::vector<PrevRouteEntry> prevRoutes;
    unsigned             prevRoutesGen    = 0;
    std::vector<formation::Slot> formationPlaces;
    std::vector<OrderCue> orderCues;
    std::vector<PoolOrderCue> poolOrders;
    unsigned routeGeneration = 1;
    int                  routeWorld       = -1;
    PublishClock         routeClock{};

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
        prevSatLmbDown = false;
        groundOrder.count = 0;
        groundOrderSpaceDown = false;
        groundOrderSpaceQueuedAt.store(0, std::memory_order_relaxed);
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
    // A newer ground formation replace supersedes any unconsumed older ground
    // replace already queued, preventing rapid Space/click spam from replaying
    // a stale destination after the latest order.
    if (req.kind == HREQ_WAYPOINT_REPLACE && req.targetHandle == 0 && h.reqCount > 0) {
        HostOrderRequest kept[16] = {};
        int keptCount = 0;
        for (int i = 0; i < h.reqCount; ++i) {
            const auto &old = h.requests[(h.reqHead + i) % 16];
            if (old.kind == HREQ_WAYPOINT_REPLACE && old.targetHandle == 0) continue;
            kept[keptCount++] = old;
        }
        for (int i = 0; i < keptCount; ++i) h.requests[i] = kept[i];
        h.reqHead = 0;
        h.reqCount = keptCount;
    }
    if (h.reqCount >= 16) {
        h.reqHead = (h.reqHead + 1) % 16;
        --h.reqCount;
    }
    const int tail = (h.reqHead + h.reqCount) % 16;
    h.requests[tail] = req;
    ++h.reqCount;
}

std::vector<Handle> AllObjects() {
    std::vector<Handle> handles;
    vrv::worldindex::CopyHandles(handles, [](size_t &c, Handle *p) { return GetAllGameObjectHandles(c, p); });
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
    const int dx = *reinterpret_cast<const int *>(image + kRvaCursorX) - c.x;
    const int dy = *reinterpret_cast<const int *>(image + kRvaCursorY) - c.y;
    if (dx < -8 || dx > 8 || dy < -8 || dy > 8) return false;
    const Vec3 focus = *reinterpret_cast<const Vec3 *>(image + kRvaFocusSmooth);
    const float fx = focus.x - c.focus.x, fz = focus.z - c.focus.z;
    if (!(fx * fx + fz * fz <= 0.25f)) return false;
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
    if (outHandle != 0 && IsAround(outHandle)) {
        const Vector p = GetPosition(outHandle);
        outGround = { p.x, p.y, p.z };
        return true;
    }
    return false;
}

// FPS-view reticle terrain raycast when kRvaTerrainHitValid (Satellite pick)
// is unavailable. Reads the same live camera record as KeepObjectsInView.
bool RaycastReticleGround(unsigned char *image, Vec3 &outGround) {
    outGround = {};
    if (!image) return false;
    const bool live = image == reinterpret_cast<const unsigned char *>(GetModuleHandleW(nullptr));
    const auto *camera = *reinterpret_cast<const unsigned char *const *>(image + kRvaCameraRecord);
    if (!camera || (live ? (reinterpret_cast<std::uintptr_t>(camera) < 0x10000u) : !vrv::messages::Readable(camera, 0x90)))
        return false;
    Vec3 camDir{}, camPos{};
    std::memcpy(&camDir, camera + 0x70, sizeof(camDir));
    std::memcpy(&camPos, camera + 0x80, sizeof(camPos));
    const float len = std::sqrt(camDir.x * camDir.x + camDir.y * camDir.y + camDir.z * camDir.z);
    if (!std::isfinite(len) || len < 0.01f || !std::isfinite(camPos.x) || !std::isfinite(camPos.y) || !std::isfinite(camPos.z))
        return false;
    camDir.x /= len; camDir.y /= len; camDir.z /= len;
    float prevT = 4.0f;
    for (float t = 4.0f; t <= 500.0f; t += 3.0f) {
        const float px = camPos.x + camDir.x * t;
        const float py = camPos.y + camDir.y * t;
        const float pz = camPos.z + camDir.z * t;
        const float floorY = TerrainFindFloor(px, pz);
        if (std::isfinite(floorY) && py - floorY <= 0.0f) {
            float lo = prevT, hi = t;
            for (int k = 0; k < 6; ++k) {
                const float mid = 0.5f * (lo + hi);
                const float mx = camPos.x + camDir.x * mid;
                const float my = camPos.y + camDir.y * mid;
                const float mz = camPos.z + camDir.z * mid;
                const float fy = TerrainFindFloor(mx, mz);
                if (std::isfinite(fy) && my - fy > 0.0f) lo = mid; else hi = mid;
            }
            const float hitT = 0.5f * (lo + hi);
            outGround.x = camPos.x + camDir.x * hitT;
            outGround.z = camPos.z + camDir.z * hitT;
            outGround.y = TerrainFindFloor(outGround.x, outGround.z);
            return std::isfinite(outGround.x) && std::isfinite(outGround.y) && std::isfinite(outGround.z);
        }
        prevT = t;
    }
    return false;
}

GroundOrderWatch::Unit GroundOrderOf(Handle handle) {
    const Vector where = GetCurrentCommandWhere(handle);
    return {handle, GetCurrentCommand(handle), GetCurrentWho(handle), {where.x, where.y, where.z}};
}

bool IsRecentVrvGoto(Handle unit, vrv::marker::Point pt, std::uint64_t now) {
    RuntimeHostState &h = Host();
    {
        std::lock_guard<std::mutex> lock(h.reqMutex);
        for (const auto &rec : h.recentVrvGotos) {
            if (rec.unit != unit || rec.at == 0 || now < rec.at || now - rec.at > 6000) continue;
            const float dx = rec.pos.x - pt.x, dz = rec.pos.z - pt.z;
            if (dx * dx + dz * dz <= 6.25f) return true;
        }
    }
    for (const auto &slot : h.formationPlaces) {
        if (slot.unit == unit) {
            const float dx = slot.destination.x - pt.x, dz = slot.destination.z - pt.z;
            if (dx * dx + dz * dz <= 4.0f) return true;
        }
    }
    return false;
}

void ObserveGroundOrder(GroundOrderWatch& watch, std::uint64_t now) {
    if(watch.count == 0) return;
    if(now - watch.at > 1000) {
        watch.count = 0;
        return;
    }
    Vec3 prevOrigin{};
    bool hasPrevOrigin = false;
    {
        RuntimeHostState &h = Host();
        std::lock_guard<std::mutex> lock(h.reqMutex);
        if(h.lastFormationOriginAt != 0 && now >= h.lastFormationOriginAt && now - h.lastFormationOriginAt <= 1500) {
            prevOrigin = h.lastFormationOrigin;
            hasPrevOrigin = true;
        }
    }
    const auto isStaleOrigin = [&](vrv::marker::Point pt) {
        if(!hasPrevOrigin) return false;
        const float dx = prevOrigin.x - pt.x, dz = prevOrigin.z - pt.z;
        if(dx * dx + dz * dz > 16.0f) return false;
        if(watch.order == formation::ForcedMove) return false;
        if(watch.hasRequested && vrv::marker::NearGround(pt, watch.requested, 16.0f)) return false;
        return true;
    };
    struct Sample {
        GroundOrderWatch::Unit after{};
        bool alive = false;
        bool ground = false;
        bool changed = false;
        bool vrvOwn = false;
        bool staleOrigin = false;
    };
    std::array<Sample, formation::kMaxUnits> samples{};
    int aliveCount = 0;
    for(int i = 0; i < watch.count; ++i) {
        const auto& before = watch.units[i];
        if(!IsAround(before.handle) || !IsAlive2(before.handle)) continue;
        ++aliveCount;
        auto& s = samples[i];
        s.alive = true;
        s.after = GroundOrderOf(before.handle);
        const int cmd = s.after.command;
        s.ground = !s.after.target && (cmd == CMD_GO || cmd == CMD_DEPLOY ||
            cmd == CMD_ATTACK || cmd == CMD_DEFEND || cmd == CMD_PATROL) &&
            std::isfinite(s.after.point.x) && std::isfinite(s.after.point.z);
        s.changed = !(before.command == s.after.command && before.target == s.after.target &&
            vrv::marker::NearGround(before.point, s.after.point, 0.05f));
        s.vrvOwn = (cmd == CMD_GO) && IsRecentVrvGoto(before.handle, s.after.point, now);
        s.staleOrigin = (cmd == CMD_GO) && isStaleOrigin(s.after.point);
    }

    int chosen = -1;
    // Multi-unit consensus: native BZCC group Go To sends 2+ units to the exact
    // same point, whereas VRV formations give each unit a distinct spaced seat.
    if(aliveCount >= 2) {
        int bestAgree = 1;
        int bestChanged = 0;
        for(int i = 0; i < watch.count; ++i) {
            const auto& si = samples[i];
            if(!si.alive || !si.ground || si.after.command != CMD_GO || si.staleOrigin) continue;
            int agree = 0, changedAgree = 0, nonVrvAgree = 0;
            for(int j = 0; j < watch.count; ++j) {
                const auto& sj = samples[j];
                if(!sj.alive || !sj.ground || sj.after.command != CMD_GO) continue;
                if(vrv::marker::NearGround(sj.after.point, si.after.point, 1.5f)) {
                    ++agree;
                    if(sj.changed) ++changedAgree;
                    if(!sj.vrvOwn) ++nonVrvAgree;
                }
            }
            if(agree < 2) continue;
            if(changedAgree == 0) {
                const bool nearAim = watch.hasRequested && vrv::marker::NearGround(si.after.point, watch.requested, 16.0f);
                const bool sameAim = watch.repeat && (nearAim || (watch.order == formation::ForcedMove && !watch.hasRequested));
                if(!sameAim) continue;
            }
            if(nonVrvAgree == 0 && !watch.repeat) continue;
            if(agree > bestAgree || (agree == bestAgree && changedAgree > bestChanged)) {
                bestAgree = agree;
                bestChanged = changedAgree;
                chosen = i;
            }
        }
    }

    // First staggered unit (or single-unit / non-CMD_GO) path: ignores VRV's
    // own formation slots and stale delayed CMD_GO from the prior Space press.
    if(chosen < 0) {
        for(int i = 0; i < watch.count; ++i) {
            const auto& s = samples[i];
            if(!s.alive || !s.ground) continue;
            if(s.after.command == CMD_GO) {
                if(s.staleOrigin) continue;
                if(s.vrvOwn && !(watch.hasRequested && vrv::marker::NearGround(s.after.point, watch.requested, 12.0f)))
                    continue;
            }
            if(!s.changed) {
                bool converged = false;
                if(s.after.command == CMD_GO && watch.repeat) {
                    const bool nearAim = watch.hasRequested && vrv::marker::NearGround(s.after.point, watch.requested, 16.0f);
                    converged = nearAim || (watch.order == formation::ForcedMove && !watch.hasRequested);
                }
                if(!converged) continue;
            }
            chosen = i;
            break;
        }
    }

    if(chosen < 0) return;
    const auto& picked = samples[chosen].after;
    const vrv::marker::Point targetPt = picked.point;
    bool pushedFormation = false;
    if(picked.command == CMD_GO) {
        HostOrderRequest req{};
        req.kind = HREQ_WAYPOINT_REPLACE;
        req.wpKind = watch.order == formation::AttackMove ? WP_ATTACK : WP_MOVE;
        req.groundOrder = watch.order;
        req.pos = {targetPt.x, targetPt.y, targetPt.z};
        for(int n = 0; n < watch.count; ++n) {
            const Handle u = watch.units[n].handle;
            if(!IsAround(u) || !IsAlive2(u)) continue;
            req.units[req.unitCount++] = u;
        }
        if(req.unitCount > 0) {
            PushOrderRequest(req);
            pushedFormation = true;
        }
    }
    if(!(watch.repeat && pushedFormation))
        vrv::marker::NoteGroundOrder(targetPt);
    watch.count = 0;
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
        } else if (msg->message == WM_KEYDOWN && msg->wParam == VK_SPACE && (msg->lParam & 0x40000000) == 0) {
            h.groundOrderSpaceCtrl.store((GetKeyState(VK_CONTROL) & 0x8000) != 0, std::memory_order_relaxed);
            h.groundOrderSpaceQueuedAt.store(GetTickCount64(), std::memory_order_release);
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
    if ((raw & KM_SPACE) == 0) h.groundOrderSpaceDown = false;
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
    vrv::input::ShiftGroundArmed() = (fps && !ctx.satelliteView && ctx.commandPanelOpen &&
        KeyDown(VK_SHIFT) && !KeyDown(VK_CONTROL)) ? 1 : 0;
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

formation::Order DefaultGroundOrder(bool ctrlDown) {
    if (ctrlDown) return formation::ForcedMove;
    const int mode = static_cast<int>(QueryPref("command.gotomode", 2.0f) + 0.5f);
    if (mode <= 0) return formation::ForcedMove;
    if (mode == 1) return formation::Move;
    return formation::AttackMove;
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
                    if (grp->handles[i] != 0 && IsAround(grp->handles[i]) &&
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
                    if (members[i] != 0 && IsAround(members[i])) {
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
        if ((anchor == 0 || !IsAround(anchor) || GetTeamNum(anchor) != localTeam) && curCnt > 0) {
            anchor = curSel[0];
        }
        if (anchor != 0 && IsAround(anchor) && GetTeamNum(anchor) == localTeam) {
            UnitSnapshot snaps[128] = {};
            int snapCount = 0;
            for (Handle obj : AllObjects()) {
                if (snapCount >= 128) break;
                if (obj == 0 || !IsAround(obj) || GetTeamNum(obj) != localTeam || !IsCraftButNotPerson(obj))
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
        if(!target && wpKind == WP_MOVE)
            req.groundOrder = DefaultGroundOrder(KeyDown(VK_CONTROL));
        if(!target && (wpKind == WP_MOVE || wpKind == WP_ATTACK)) {
            req.unitCount = ReadSelectedUnits(image, req.units, nullptr, formation::kMaxUnits);
        } else {
            req.unitCount = selCount;
            std::memcpy(req.units, selUnits, sizeof(selUnits));
            std::memcpy(req.unitPos, selPos, sizeof(selPos));
        }
        PushOrderRequest(req);
    };

    if (justPressed & KM_G) {
        emitGridOrder(WP_MOVE, 0, false);
    } else if (justPressed & KM_Z) {
        emitGridOrder(WP_PATROL, 0, true);
    } else if (justPressed & KM_Q) {
        // The simulation resolves Q per craft: combat attacks an enemy,
        // a service craft repairs a friendly target, scavengers collect here.
        const int actionTarget = (pointed != 0 && IsAround(pointed)) ? pointed : 0;
        emitGridOrder(WP_ATTACK, actionTarget, false);
    } else if (justPressed & KM_E) {
        const int allyTarget = (pointed != 0 && IsAround(pointed) && IsTeamAllied(GetTeamNum(pointed), localTeam)) ? pointed : 0;
        if (allyTarget != 0) emitGridOrder(WP_FOLLOW, allyTarget, false);
    } else if (justPressed & KM_F) {
        const int defendTarget = (pointed != 0 && IsAround(pointed) && IsTeamAllied(GetTeamNum(pointed), localTeam)) ? pointed : 0;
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
    SatProfile().lastFarPlane = wanted;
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
            if (!ctx.satelliteView) SatProfile().wasActive = false;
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

    const std::uint64_t satEnterUs = vrv::motion::Trace::Now();
    SatRenderProfile &satProf = SatProfile();
    const bool isTransition = !satProf.wasActive;
    if (isTransition) {
        satProf.wasActive = true;
        ++satProf.transitions;
        size_t objCount = 0;
        GetAllGameObjectHandles(objCount, nullptr);
        if (objCount > satProf.peakWorldObjects) satProf.peakWorldObjects = objCount;
    }
    ++satProf.frames;

    if (cfg.EffectiveCameraPan()) {
        static thread_local float lastTgtX = 1e30f, lastTgtZ = 1e30f, lastTgtY = 0.0f;
        static thread_local float lastSmoX = 1e30f, lastSmoZ = 1e30f, lastSmoY = 0.0f;
        CameraController::Step(h.camera, cin, bounds, cfg);
        if (h.camera.target.x != lastTgtX || h.camera.target.z != lastTgtZ) {
            lastTgtX = h.camera.target.x; lastTgtZ = h.camera.target.z;
            lastTgtY = TerrainFindFloor(lastTgtX, lastTgtZ);
        }
        h.camera.target.y = lastTgtY;
        if (h.camera.smoothed.x != lastSmoX || h.camera.smoothed.z != lastSmoZ) {
            lastSmoX = h.camera.smoothed.x; lastSmoZ = h.camera.smoothed.z;
            lastSmoY = TerrainFindFloor(lastSmoX, lastSmoZ);
        }
        h.camera.smoothed.y = lastSmoY;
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

    const std::uint64_t origStartUs = vrv::motion::Trace::Now();
    orig(self);
    const std::uint64_t origEndUs = vrv::motion::Trace::Now();
    const std::uint64_t nativeUs = origEndUs >= origStartUs ? origEndUs - origStartUs : 0;
    const std::uint64_t totalUs = origEndUs >= satEnterUs ? origEndUs - satEnterUs : 0;
    satProf.nativeUpdateUs += nativeUs;
    satProf.vrvPrepUs += totalUs >= nativeUs ? totalUs - nativeUs : 0;
    if (isTransition && totalUs > satProf.transitionMaxUs) satProf.transitionMaxUs = totalUs;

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
        const auto IsEnemyTarget = [](int hObj, int myTeam) {
            if (hObj == 0 || !IsAround(hObj)) return false;
            const int t = GetTeamNum(hObj);
            return t > 0 && !IsTeamAllied(t, myTeam);
        };

        // A.4: Shift-toggle single-unit selection & Double-click same-type selection.
        const bool lmbNow = KeyDown(VK_LBUTTON);
        const bool lmbPressed = lmbNow && !h.prevSatLmbDown;
        h.prevSatLmbDown = lmbNow;
        bool lmbConsumedByToggle = false;
        if ((*pLClick != 0 || (lmbPressed && !CameraCursorOverUi(image))) &&
            cfg.IsModern() && *reinterpret_cast<const std::uint8_t *>(image + kRvaDragBoxActive) == 0) {
            const int pointed = *reinterpret_cast<const int *>(image + kRvaPointedHandle);
            if (pointed != 0 && IsAround(pointed) && GetTeamNum(pointed) == localTeam && IsCraftButNotPerson(pointed)) {
                const bool shiftDown = KeyDown(VK_SHIFT);
                const int cx = *reinterpret_cast<const int *>(image + kRvaCursorX);
                const int cy = *reinterpret_cast<const int *>(image + kRvaCursorY);
                if (shiftDown) {
                    int curSel[10] = {}, nextSel[10] = {};
                    const int curCnt  = ReadSelectedUnits(image, curSel, nullptr, 10);
                    const int nextCnt = SelectionController::ToggleUnitInSelection(curSel, curCnt, pointed, nextSel, 10);
                    NativeApplySelection(image, nextSel, nextCnt);
                    ConsumeLeftClick(image);
                    lmbConsumedByToggle = true;
                } else if (*pLClick != 0 && h.selection.CheckDoubleClick(pointed, cx, cy, NowSeconds())) {
                    UnitSnapshot snaps[128] = {};
                    int snapCount = 0;
                    for (Handle obj : AllObjects()) {
                        if (snapCount >= 128) break;
                        if (obj == 0 || !IsAround(obj) || GetTeamNum(obj) != localTeam || !IsCraftButNotPerson(obj))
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
        if ((*pLClick != 0 || (lmbPressed && !CameraCursorOverUi(image))) &&
            !lmbConsumedByToggle && KeyDown(VK_SHIFT) && selCount > 0 && !h.shiftClick.pending &&
            *reinterpret_cast<const std::uint8_t *>(image + kRvaDragBoxActive) == 0) {
            Vec3 ground = {};
            int pointed = 0;
            if (ReadCursorGroundOrTarget(image, ground, pointed) &&
                !(pointed != 0 && IsAround(pointed) && GetTeamNum(pointed) == localTeam && IsCraftButNotPerson(pointed))) {
                HostOrderRequest req = {};
                req.kind = HREQ_WAYPOINT_APPEND;
                req.wpKind = IsEnemyTarget(pointed, localTeam) ? WP_ATTACK : WP_MOVE;
                req.pos = ground;
                req.targetHandle = req.wpKind == WP_ATTACK ? pointed : 0;
                if(req.wpKind == WP_MOVE && req.targetHandle == 0)
                    req.groundOrder = DefaultGroundOrder(KeyDown(VK_CONTROL));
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
                                       (IsEnemyTarget(pointed, localTeam) ? WP_ATTACK : WP_MOVE);
                    req.pos          = ground;
                    req.targetHandle = (req.wpKind == WP_ATTACK) ? pointed : 0;
                    if(req.wpKind == WP_MOVE && req.targetHandle == 0)
                        req.groundOrder = DefaultGroundOrder(KeyDown(VK_CONTROL));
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
                                   (IsEnemyTarget(pointed, localTeam) ? WP_ATTACK : WP_MOVE);
                req.pos          = ground;
                req.targetHandle = (req.wpKind == WP_ATTACK) ? pointed : 0;
                if(req.wpKind == WP_MOVE && req.targetHandle == 0)
                    req.groundOrder = DefaultGroundOrder(KeyDown(VK_CONTROL));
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

    const bool spaceDown = KeyDown(VK_SPACE);
    const auto spaceNow = GetTickCount64();
    const auto queuedAt = h.groundOrderSpaceQueuedAt.exchange(0, std::memory_order_acq_rel);
    const bool queuedSpace = queuedAt != 0 && spaceNow >= queuedAt && (spaceNow - queuedAt) <= 300;
    const bool queuedCtrl = queuedSpace && h.groundOrderSpaceCtrl.load(std::memory_order_relaxed);
    const bool pressedSpace = queuedSpace || (spaceDown && !h.groundOrderSpaceDown);
    h.groundOrderSpaceDown = spaceDown;
    const bool orderInput = inSatellite ? h.owner == OWNER_SATELLITE : fpsInput;
    if(!orderInput) h.groundOrder.count = 0;
    GroundOrderWatch preSnap{};
    bool havePreSnap = false;
    if(orderInput) {
        const auto now = GetTickCount64();
        ObserveGroundOrder(h.groundOrder, now);
        const bool clickOrder = image[kRvaCmdLClick] && !CameraCursorOverUi(image);
        const bool satDragOrRmb = inSatellite && (image[kRvaCmdRClick] || image[kRvaDragBoxActive]);
        // Alt is a waypoint queue modifier in Satellite only; in FPS Alt is
        // commonly bound to Jet and must never disable ground formations.
        const bool queueGesture = inSatellite ? (KeyDown(VK_SHIFT) || KeyDown(VK_MENU)) : KeyDown(VK_SHIFT);
        if(!satDragOrRmb && !queueGesture) {
            int selected[formation::kMaxUnits]{};
            const int count = ReadSelectedUnits(image, selected, nullptr, formation::kMaxUnits);
            if(count > 0) {
                auto fillWatch = [&](GroundOrderWatch &dst, bool repeat, bool ctrl) {
                    dst = {};
                    Vec3 hint{};
                    int ignoredTarget = 0;
                    if(inSatellite ? ReadCursorGroundOrTarget(image, hint, ignoredTarget) : RaycastReticleGround(image, hint)) {
                        dst.hasRequested = true;
                        dst.requested = {hint.x, hint.y, hint.z};
                    } else {
                        dst.hasRequested = false;
                    }
                    dst.at = now;
                    dst.repeat = repeat;
                    dst.order = DefaultGroundOrder(ctrl);
                    for(int i = 0; i < count; ++i) {
                        if(selected[i] && IsAlive2(selected[i]) && IsCraftButNotPerson(selected[i]) && !IsPlayer(selected[i]))
                            dst.units[dst.count++] = GroundOrderOf(selected[i]);
                    }
                };
                if(pressedSpace || clickOrder) {
                    fillWatch(h.groundOrder, pressedSpace, queuedCtrl || KeyDown(VK_CONTROL));
                } else if(h.groundOrder.count == 0) {
                    fillWatch(preSnap, false, KeyDown(VK_CONTROL));
                    havePreSnap = preSnap.count > 0;
                }
            }
        }
    }

    orig();
    if(orderInput) {
        const auto afterNow = GetTickCount64();
        if(h.groundOrder.count > 0) {
            ObserveGroundOrder(h.groundOrder, afterNow);
        } else if(havePreSnap) {
            // Even when a rapid Space tap or custom binding escapes GetAsyncKeyState,
            // catch any native ground CMD_GO orig() just wrote—or if orig() closed
            // selection (deferred native dispatch), arm h.groundOrder so
            // PollGroundOrderWatch catches the staggered CMD_GO on the next sim tick.
            bool anyChanged = false;
            for(int i = 0; i < preSnap.count; ++i) {
                const auto &before = preSnap.units[i];
                if(!IsAround(before.handle) || !IsAlive2(before.handle)) continue;
                const auto after = GroundOrderOf(before.handle);
                if(!(before.command == after.command && before.target == after.target &&
                     vrv::marker::NearGround(before.point, after.point, 0.05f))) {
                    anyChanged = true;
                    break;
                }
            }
            if(anyChanged) {
                ObserveGroundOrder(preSnap, afterNow);
            } else if(*reinterpret_cast<const int *>(image + kRvaSelectedCount) == 0 &&
                      !KeyDown(VK_TAB) && !KeyDown(VK_ESCAPE) && !KeyDown(VK_RBUTTON)) {
                h.groundOrder = preSnap;
                h.groundOrder.at = afterNow;
            }
        }
    }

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

// Pure terrain heightmap at 2 m cell vertices (0x27254d), ignoring building
// collision roofs so path ribbons and target rings never drape up structures.
__declspec(noinline) float PathTerrainCell(const void *fn, int gx, int gz) {
    float height = 0.0f;
    __asm {
        mov eax, fn
        mov ecx, gx
        mov edx, gz
        call eax
        movss height, xmm0
    }
    return height;
}

TerrainCellCache &OverlayTerrainCells() {
    static TerrainCellCache cache;
    return cache;
}

RibbonGeometryCache &OverlayRibbonCache() {
    static RibbonGeometryCache cache;
    return cache;
}

OverlayRenderStats &OverlayStats() {
    static OverlayRenderStats stats;
    return stats;
}

float PathTerrainHeight(const unsigned char *image, float x, float z) {
    static const unsigned char *const liveExeImage = reinterpret_cast<const unsigned char *>(GetModuleHandleW(nullptr));
    static const unsigned char *checkedImage = nullptr;
    static bool directOk = false;
    if (image && image == liveExeImage) {
        if (checkedImage != image) {
            constexpr unsigned char sig[] = { 0x56, 0x57, 0x8b, 0xf2, 0x8b, 0xf9, 0xe8 };
            directOk = vrv::messages::Readable(image + 0x27254d, sizeof(sig)) &&
                std::memcmp(image + 0x27254d, sig, sizeof(sig)) == 0;
            checkedImage = image;
        }
        if (directOk && std::isfinite(x) && std::isfinite(z)) {
            const float sx = x * 0.5f, sz = z * 0.5f;
            if (sx >= -2048.0f && sx < 2047.0f && sz >= -2048.0f && sz < 2047.0f) {
                const int gx = static_cast<int>(std::floor(sx));
                const int gz = static_cast<int>(std::floor(sz));
                if (static_cast<unsigned>(gx + 0x800) <= 0xffeu && static_cast<unsigned>(gz + 0x800) <= 0xffeu) {
                    const void *fn = image + 0x27254d;
                    TerrainCellCache &cells = OverlayTerrainCells();
                    OverlayRenderStats *st = &OverlayStats();
                    auto fetch = [fn](int cx, int cz) { return PathTerrainCell(fn, cx, cz); };
                    const std::uint64_t cellNowUs = OverlayRibbonCache().currentNowUs;
                    const float h00 = cells.Get(gx,     gz,     fetch, st, cellNowUs);
                    const float h10 = cells.Get(gx + 1, gz,     fetch, st, cellNowUs);
                    const float h01 = cells.Get(gx,     gz + 1, fetch, st, cellNowUs);
                    const float h11 = cells.Get(gx + 1, gz + 1, fetch, st, cellNowUs);
                    if (std::isfinite(h00) && std::isfinite(h10) && std::isfinite(h01) && std::isfinite(h11)) {
                        const float fx = sx - static_cast<float>(gx);
                        const float fz = sz - static_cast<float>(gz);
                        const float y = (h00 + (h10 - h00) * fx) * (1.0f - fz) +
                                        (h01 + (h11 - h01) * fx) * fz;
                        if (std::isfinite(y)) return y;
                    }
                }
            }
        }
    }
    return TerrainFindFloor(x, z);
}

// Hook 4: 3D terrain-draped waypoint markers and connecting path ribbons.
void AppendTerrainQuad(vrv::marker::Mesh &mesh, int texture, unsigned flags,
                       float x0, float z0, float x1, float z1,
                       float x2, float z2, float x3, float z3,
                       const float rgba[4], float u, float v,
                       const float *precomputedYs = nullptr) {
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
    float ys[4];
    float minY = 1e30f, maxY = -1e30f;
    for (int i = 0; i < 4; ++i) {
        ys[i] = precomputedYs ? precomputedYs[i] : TerrainFindFloor(xs[i], zs[i]);
        if (!std::isfinite(ys[i])) return;
        if (ys[i] < minY) minY = ys[i];
        if (ys[i] > maxY) maxY = ys[i];
    }
    if (maxY - minY > 8.0f) return;
    const int base = mesh.vertexCount;
    for (int i = 0; i < 4; ++i) {
        mesh.vertices[mesh.vertexCount++] = {
            xs[i], ys[i] + 0.30f, zs[i], rgba[0], rgba[1], rgba[2], rgba[3], u, v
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

// The Paths page (Ctrl+. > Paths): the line's look and the units and orders
// it covers. Read live, so every value applies to the next frame.
struct PathLook {
    int show = 2, colour = 0, sat = 100, alpha = 68, width = 100;
    int style = 0, end = 1, endSize = 2, idleAlpha = 45;
    int endColour = 0, endAlpha = 85;
    int targetEnd = 0, targetEndColour = 0;
    int movePaths = 1, attackPaths = 1, queuedPaths = 1;
    int combat = 1, turrets = 1, service = 1, scav = 1, builders = 1;
    int buildPaths = 1, poolPaths = 1;
    int rings = 2, attackRing = 1, followRing = 1, buildRing = 1, poolRing = 1, scavRing = 1;
    int ringStyle = 0, ringThick = 100, ringAnim = 0;
    int ringColour = 0, attackRingColour = 0, ringAlpha = 100, ringIdleAlpha = 100, ringSize = 100, allies = 1;
    int RuleFor(UnitRole role, bool isTurret = false) const {
        if(isTurret) return turrets;
        switch(role) {
        case UNIT_COMBAT:    return combat;
        case UNIT_SERVICE:   return service;
        case UNIT_SCAVENGER: return scav;
        case UNIT_UTILITY:   return builders;
        default:             return 0;
        }
    }
    bool Wants(UnitRole role, bool isTurret = false) const { return RuleFor(role, isTurret) != 0; }
};

PathLook ReadPathLook() {
    PathLook p;
    const auto pref = [](const char *key, float fallback) {
        const float v = QueryPref(key, fallback);
        return std::isfinite(v) ? v : fallback;
    };
    const auto rule = [&](const char *key, float fallback) {
        return (std::clamp)(static_cast<int>(std::lround(pref(key, fallback))), 0, 2);
    };
    p.show            = rule("path.show", 2.0f);
    p.colour          = (std::clamp)(static_cast<int>(std::lround(pref("path.color", 0.0f))), 0, 7);
    p.sat             = (std::clamp)(static_cast<int>(std::lround(pref("path.sat", 100.0f))), 0, 200);
    p.alpha           = (std::clamp)(static_cast<int>(std::lround(pref("path.alpha", 68.0f))), 0, 100);
    p.width           = (std::clamp)(static_cast<int>(std::lround(pref("path.width", 100.0f))), 10, 200);
    p.style           = (std::clamp)(static_cast<int>(std::lround(pref("path.style", 0.0f))), 0, 3);
    p.end             = (std::clamp)(static_cast<int>(std::lround(pref("path.end", 1.0f))), 0, 6);
    p.endSize         = (std::clamp)(static_cast<int>(std::lround(pref("path.endsize", 2.0f))), 1, 8);
    p.idleAlpha       = (std::clamp)(static_cast<int>(std::lround(pref("path.idlealpha", 45.0f))), 10, 100);
    p.endColour       = (std::clamp)(static_cast<int>(std::lround(pref("path.endcolor", 0.0f))), 0, 7);
    p.endAlpha        = (std::clamp)(static_cast<int>(std::lround(pref("path.endalpha", 85.0f))), 10, 100);
    p.targetEnd       = (std::clamp)(static_cast<int>(std::lround(pref("path.targetend", 0.0f))), 0, 7);
    p.targetEndColour = (std::clamp)(static_cast<int>(std::lround(pref("path.tgendcol", 0.0f))), 0, 7);
    p.movePaths       = pref("path.move", 1.0f) > 0.5f;
    p.attackPaths     = pref("path.attack", 1.0f) > 0.5f;
    p.queuedPaths     = pref("path.queued", 1.0f) > 0.5f;
    p.combat          = rule("path.combat", 1.0f);
    p.turrets         = rule("path.turrets", 1.0f);
    p.service         = rule("path.service", 1.0f);
    p.scav            = rule("path.scav", 1.0f);
    p.builders        = rule("path.builders", 1.0f);
    p.buildPaths      = rule("path.buildpaths", 1.0f);
    p.poolPaths       = rule("path.pool", 1.0f);
    p.rings           = rule("path.rings", 2.0f);
    p.attackRing      = rule("path.attackring", 1.0f);
    p.followRing      = rule("path.followring", 1.0f);
    p.buildRing       = rule("path.buildring", 1.0f);
    p.poolRing        = rule("path.poolring", 1.0f);
    p.scavRing        = rule("path.scavring", 1.0f);
    p.ringStyle       = (std::clamp)(static_cast<int>(std::lround(pref("path.ringstyle", 0.0f))), 0, 7);
    p.ringThick       = (std::clamp)(static_cast<int>(std::lround(pref("path.ringw", 100.0f))), 40, 250);
    p.ringAnim        = (std::clamp)(static_cast<int>(std::lround(pref("path.ringanim", 0.0f))), 0, 4);
    p.ringColour      = (std::clamp)(static_cast<int>(std::lround(pref("path.ringcolor", 0.0f))), 0, 7);
    p.attackRingColour= (std::clamp)(static_cast<int>(std::lround(pref("path.atkcol", 0.0f))), 0, 7);
    p.ringAlpha       = (std::clamp)(static_cast<int>(std::lround(pref("path.ringalpha", 100.0f))), 10, 100);
    p.ringIdleAlpha   = (std::clamp)(static_cast<int>(std::lround(pref("path.ringidle", 100.0f))), 10, 100);
    p.ringSize        = (std::clamp)(static_cast<int>(std::lround(pref("path.ringsize", 100.0f))), 25, 200);
    p.allies          = pref("path.allies", 1.0f) > 0.5f;
    return p;
}

vrv::radarroutes::Settings ReadRadarSettings() {
    vrv::radarroutes::Settings rset{};
    rset.showMode         = (std::clamp)(static_cast<int>(std::lround(QueryPref("rroute.show", 1.0f))), 0, 3);
    rset.mapOn            = QueryPref("rroute.map", 1.0f) > 0.5f;
    rset.cockpitOn        = QueryPref("rroute.cockpit", 1.0f) > 0.5f;
    rset.lineStyle        = (std::clamp)(static_cast<int>(std::lround(QueryPref("rroute.style", 1.0f))), 0, 3);
    rset.lineColor        = (std::clamp)(static_cast<int>(std::lround(QueryPref("rroute.color", 1.0f))), 0, 7);
    rset.lineAlpha        = (std::clamp)(static_cast<int>(std::lround(QueryPref("rroute.alpha", 100.0f))), 10, 100);
    rset.mapWidth         = (std::clamp)(static_cast<int>(std::lround(QueryPref("rroute.width", 2.0f))), 1, 5);
    rset.mapDash          = (std::clamp)(static_cast<int>(std::lround(QueryPref("rroute.dash", 6.0f))), 2, 24);
    rset.mapGap           = (std::clamp)(static_cast<int>(std::lround(QueryPref("rroute.gap", 5.0f))), 1, 20);
    rset.cockpitDashPct   = (std::clamp)(static_cast<int>(std::lround(QueryPref("rroute.cdash", 100.0f))), 25, 300);
    rset.cockpitGapPct    = (std::clamp)(static_cast<int>(std::lround(QueryPref("rroute.cgap", 100.0f))), 25, 300);
    rset.cockpitLiftM     = (std::clamp)(static_cast<int>(std::lround(QueryPref("rroute.clift", 3.0f))), 0, 20);
    rset.cockpitAlpha     = (std::clamp)(static_cast<int>(std::lround(QueryPref("rroute.calpha", 100.0f))), 10, 100);
    rset.destMark         = QueryPref("rroute.mark", 1.0f) > 0.5f;
    rset.markShape        = (std::clamp)(static_cast<int>(std::lround(QueryPref("rroute.mshape", 0.0f))), 0, 7);
    rset.markColor        = (std::clamp)(static_cast<int>(std::lround(QueryPref("rroute.mcolor", 2.0f))), 0, 7);
    rset.cockpitMarkColor = (std::clamp)(static_cast<int>(std::lround(QueryPref("rroute.cmcolor", 0.0f))), 0, 7);
    rset.markAlpha        = (std::clamp)(static_cast<int>(std::lround(QueryPref("rroute.malpha", 100.0f))), 10, 100);
    rset.mapMarkPx        = (std::clamp)(static_cast<int>(std::lround(QueryPref("rroute.msize", 5.0f))), 2, 14);
    rset.mapMarkWidth     = (std::clamp)(static_cast<int>(std::lround(QueryPref("rroute.mwidth", 2.0f))), 1, 4);
    rset.cockpitMarkPct   = (std::clamp)(static_cast<int>(std::lround(QueryPref("rroute.cmsize", 100.0f))), 25, 300);
    rset.unpickedPct      = (std::clamp)(static_cast<int>(std::lround(QueryPref("rroute.idlea", 100.0f))), 0, 100);
    rset.moveOn           = QueryPref("rroute.move", 1.0f) > 0.5f;
    rset.attackOn         = QueryPref("rroute.attack", 1.0f) > 0.5f;
    rset.buildOn          = QueryPref("rroute.build", 1.0f) > 0.5f;
    rset.poolOn           = QueryPref("rroute.pool", 1.0f) > 0.5f;
    rset.goto3dOn         = QueryPref("rroute.goto3d", 1.0f) > 0.5f;
    rset.goto3dSizePct    = (std::clamp)(static_cast<int>(std::lround(QueryPref("rroute.goto3dsize", 100.0f))), 25, 300);
    return rset;
}

// T-1068 P0-01: one per-route consumer policy shared by the publisher and the
// renderer. The publisher asks it whether a route has any consumer at all (so
// no native A* work is spent on an invisible route), and the renderer uses the
// same answer instead of re-deriving visibility rules that had already drifted.
struct RouteDemand {
    PathLook look{};
    vrv::radarroutes::Settings radar{};
    bool directPaths = true; // formation.paths
    bool queuePaths = true;  // sat.qpath && path.queued
    bool satellite = false;

    // 0 = no ground consumer; 1 = drawn for selected units only; 2 = always.
    int GroundRule(OverlayUnitPath::PathKind kind, UnitRole role, bool isTurret,
                   bool direct, bool isAttack) const {
        int rule = 0;
        if (kind == OverlayUnitPath::PathPool) {
            if (!directPaths || !look.poolPaths || !look.scav) return 0;
            rule = (std::max)(look.poolPaths, look.scav);
        } else if (kind == OverlayUnitPath::PathBuild) {
            if (!directPaths || !look.buildPaths || !look.builders) return 0;
            rule = (std::max)(look.buildPaths, look.builders);
        } else if (direct) {
            const int roleRule = look.RuleFor(role, isTurret);
            if (!directPaths || !roleRule ||
                (isAttack ? !look.attackPaths : !look.movePaths)) return 0;
            rule = roleRule;
        } else {
            const int roleRule = look.RuleFor(role, isTurret);
            if (!queuePaths || !roleRule) return 0;
            rule = roleRule;
        }
        return rule;
    }

    bool GroundDraws(OverlayUnitPath::PathKind kind, UnitRole role, bool isTurret,
                     bool direct, bool isAttack, bool selected) const {
        if (look.show == 0) return false;
        const int rule = GroundRule(kind, role, isTurret, direct, isAttack);
        if (!rule) return false;
        const bool forceAlways = (rule == 2);
        if (look.show == 1 && !selected && !forceAlways) return false;
        if (!direct && !selected && !satellite && !forceAlways) return false;
        return true;
    }

    bool RadarDraws(OverlayUnitPath::PathKind kind, bool isAttack, bool selected,
                    bool groundDrawn) const {
        if (radar.showMode == 0) return false;
        if (!(radar.mapOn || radar.cockpitOn)) return false;
        if (radar.showMode == 1 && look.show == 0) return false;
        if (!selected && radar.unpickedPct <= 0) return false;
        bool kindOn = true;
        if (kind == OverlayUnitPath::PathBuild) kindOn = radar.buildOn;
        else if (kind == OverlayUnitPath::PathPool) kindOn = radar.poolOn;
        else kindOn = isAttack ? radar.attackOn : radar.moveOn;
        if (!kindOn) return false;
        if (radar.showMode == 1) return groundDrawn;
        if (radar.showMode == 2) return selected;
        return true;
    }

    bool Draws(OverlayUnitPath::PathKind kind, UnitRole role, bool isTurret,
               bool direct, bool isAttack, bool selected) const {
        const bool ground = GroundDraws(kind, role, isTurret, direct, isAttack, selected);
        return ground || RadarDraws(kind, isAttack, selected, ground);
    }

    // Exact whole-overlay gate: false iff NO possible route tuple (with
    // selected <= anySelected) can satisfy Draws(). Individual routes are
    // still filtered per-route by Draws() in both publisher and renderer.
    bool AnyConsumer(bool anySelected) const {
        bool ground = false;
        if (look.show != 0) {
            const bool anyRole = look.combat != 0 || look.turrets != 0 ||
                look.service != 0 || look.scav != 0 || look.builders != 0;
            const bool anyRoleForce = look.combat == 2 || look.turrets == 2 ||
                look.service == 2 || look.scav == 2 || look.builders == 2;
            const bool poolForce  = (std::max)(look.poolPaths, look.scav) == 2;
            const bool buildForce = (std::max)(look.buildPaths, look.builders) == 2;
            const bool poolOk = directPaths && look.poolPaths != 0 && look.scav != 0 &&
                (look.show == 2 || anySelected || poolForce);
            const bool buildOk = directPaths && look.buildPaths != 0 && look.builders != 0 &&
                (look.show == 2 || anySelected || buildForce);
            const bool directNormalOk = directPaths && (look.movePaths != 0 || look.attackPaths != 0) &&
                anyRole && (look.show == 2 || anySelected || anyRoleForce);
            const bool queuedNormalOk = queuePaths && anyRole &&
                (anySelected || anyRoleForce || (look.show == 2 && satellite));
            ground = poolOk || buildOk || directNormalOk || queuedNormalOk;
        }
        bool radarActive = false;
        if (radar.showMode != 0 && (radar.mapOn || radar.cockpitOn) &&
            (radar.moveOn || radar.attackOn || radar.buildOn || radar.poolOn)) {
            if (radar.showMode == 1) {
                radarActive = ground && (anySelected || radar.unpickedPct > 0);
            } else if (radar.showMode == 2) {
                radarActive = anySelected;
            } else {
                radarActive = anySelected || radar.unpickedPct > 0;
            }
        }
        return ground || radarActive;
    }
};

void ApplyColourPalette(float rgba[4], int colour, int sat, int alpha) {
    static const float kCOLOURS[8][3] = {
        {}, // Kind: WaypointColor's own
        { 1.00f, 1.00f, 1.00f }, { 0.20f, 1.00f, 0.30f }, { 0.20f, 0.85f, 1.00f },
        { 1.00f, 0.85f, 0.20f }, { 1.00f, 0.24f, 0.18f }, { 1.00f, 0.55f, 0.15f },
        { 0.72f, 0.40f, 1.00f },
    };
    if(colour > 0 && colour < 8) {
        rgba[0] = kCOLOURS[colour][0];
        rgba[1] = kCOLOURS[colour][1];
        rgba[2] = kCOLOURS[colour][2];
    }
    const float luma = 0.299f * rgba[0] + 0.587f * rgba[1] + 0.114f * rgba[2];
    const float s = static_cast<float>(sat) / 100.0f;
    for(int i = 0; i < 3; ++i)
        rgba[i] = (std::clamp)(luma + (rgba[i] - luma) * s, 0.0f, 1.0f);
    rgba[3] = (std::clamp)(rgba[3] * (static_cast<float>(alpha) / 100.0f), 0.0f, 1.0f);
}

void PathColour(float rgba[4], const PathLook &look) {
    ApplyColourPalette(rgba, look.colour, look.sat, look.alpha);
}

// Terrain marker supporting 7 shapes:
//   1=Dia (diamond), 2=Cir (octagon disc), 3=Sqr (square),
//   4=Pls (plus cross), 5=X (diagonal cross), 6=Rng (hollow ring), 7=Hex (hexagon).
void AppendTerrainMark(vrv::marker::Mesh &mesh, int texture, unsigned flags,
                       float cx, float cz, float r, int style,
                       const float rgba[4], float u, float v)
{
    if(style <= 0 || !(r > 0.0f)) return;
    const unsigned char *image = Host().image;
    if(style == 4 || style == 5) {
        // Plus ('+') or diagonal X made of 2 crossed terrain quads.
        const float w = (std::max)(0.22f, r * 0.24f);
        if(style == 4) {
            AppendTerrainQuad(mesh, texture, flags, cx - r, cz + w, cx + r, cz + w, cx + r, cz - w, cx - r, cz - w, rgba, u, v);
            AppendTerrainQuad(mesh, texture, flags, cx - w, cz + r, cx + w, cz + r, cx + w, cz - r, cx - w, cz - r, rgba, u, v);
        } else {
            const float d = r * 0.78f, o = w * 0.707f;
            AppendTerrainQuad(mesh, texture, flags, cx - d - o, cz - d + o, cx + d - o, cz + d + o, cx + d + o, cz + d - o, cx - d + o, cz - d - o, rgba, u, v);
            AppendTerrainQuad(mesh, texture, flags, cx - d + o, cz + d + o, cx + d + o, cz - d + o, cx + d - o, cz - d - o, cx - d - o, cz + d - o, rgba, u, v);
        }
        return;
    }
    if(style == 6) {
        // Hollow 12-segment terrain ring
        constexpr int kSegs = 12;
        if(mesh.vertexCount + kSegs * 2 + 2 > static_cast<int>(mesh.vertices.size()) ||
           mesh.indexCount + kSegs * 6 > static_cast<int>(mesh.indices.size())) {
            if(mesh.vertexCount > 0) vrv::marker::Submit(mesh, texture, flags);
            mesh.vertexCount = mesh.indexCount = 0;
        }
        const float rIn = r * 0.68f, rOut = r * 1.05f;
        const int base = mesh.vertexCount;
        constexpr float kTwoPi = 6.283185307f;
        for(int i = 0; i <= kSegs; ++i) {
            const float a = kTwoPi * static_cast<float>(i) / static_cast<float>(kSegs);
            const float c = std::cos(a), s = std::sin(a);
            const float ix = cx + c * rIn, iz = cz + s * rIn;
            const float ox = cx + c * rOut, oz = cz + s * rOut;
            const float iy = PathTerrainHeight(image, ix, iz), oy = PathTerrainHeight(image, ox, oz);
            if(!std::isfinite(iy) || !std::isfinite(oy)) { mesh.vertexCount = base; return; }
            mesh.vertices[mesh.vertexCount++] = { ix, iy + 0.30f, iz, rgba[0], rgba[1], rgba[2], rgba[3], u, v };
            mesh.vertices[mesh.vertexCount++] = { ox, oy + 0.30f, oz, rgba[0], rgba[1], rgba[2], rgba[3], u, v };
        }
        for(int i = 0; i < kSegs; ++i) {
            const std::uint16_t b0 = static_cast<std::uint16_t>(base + i * 2);
            const std::uint16_t b1 = static_cast<std::uint16_t>(b0 + 1);
            const std::uint16_t b2 = static_cast<std::uint16_t>(b0 + 2);
            const std::uint16_t b3 = static_cast<std::uint16_t>(b0 + 3);
            mesh.indices[mesh.indexCount++] = b0; mesh.indices[mesh.indexCount++] = b2; mesh.indices[mesh.indexCount++] = b3;
            mesh.indices[mesh.indexCount++] = b0; mesh.indices[mesh.indexCount++] = b3; mesh.indices[mesh.indexCount++] = b1;
        }
        return;
    }
    const bool isFan = (style == 2 || style == 7);
    const int sides = (style == 7) ? 6 : 8;
    const int neededVerts = isFan ? (sides + 1) : 4;
    const int neededIndices = isFan ? (sides * 3) : 6;
    if(mesh.vertexCount + neededVerts > static_cast<int>(mesh.vertices.size()) ||
       mesh.indexCount + neededIndices > static_cast<int>(mesh.indices.size())) {
        if(mesh.vertexCount > 0) vrv::marker::Submit(mesh, texture, flags);
        mesh.vertexCount = 0;
        mesh.indexCount = 0;
    }
    float xs[9], zs[9];
    int count = 4;
    if(isFan) {
        count = sides + 1;
        xs[0] = cx; zs[0] = cz;
        for(int i = 0; i < sides; ++i) {
            const float a = static_cast<float>(i) * 6.283185307f / static_cast<float>(sides);
            xs[i + 1] = cx + std::cos(a) * r;
            zs[i + 1] = cz + std::sin(a) * r;
        }
    } else if(style == 3) {
        xs[0] = cx - r; zs[0] = cz - r;
        xs[1] = cx + r; zs[1] = cz - r;
        xs[2] = cx + r; zs[2] = cz + r;
        xs[3] = cx - r; zs[3] = cz + r;
    } else {
        xs[0] = cx;     zs[0] = cz - r;
        xs[1] = cx + r; zs[1] = cz;
        xs[2] = cx;     zs[2] = cz + r;
        xs[3] = cx - r; zs[3] = cz;
    }
    float ys[9];
    float minY = 1e30f, maxY = -1e30f;
    for(int i = 0; i < count; ++i) {
        ys[i] = PathTerrainHeight(image, xs[i], zs[i]);
        if(!std::isfinite(ys[i])) return;
        if(ys[i] < minY) minY = ys[i];
        if(ys[i] > maxY) maxY = ys[i];
    }
    if(maxY - minY > 8.0f) return;
    const int base = mesh.vertexCount;
    for(int i = 0; i < count; ++i)
        mesh.vertices[mesh.vertexCount++] = { xs[i], ys[i] + 0.30f, zs[i], rgba[0], rgba[1], rgba[2], rgba[3], u, v };
    if(isFan) {
        for(int i = 0; i < sides; ++i) {
            mesh.indices[mesh.indexCount++] = static_cast<std::uint16_t>(base);
            mesh.indices[mesh.indexCount++] = static_cast<std::uint16_t>(base + 1 + i);
            mesh.indices[mesh.indexCount++] = static_cast<std::uint16_t>(base + 1 + (i + 1) % sides);
        }
    } else {
        const int tris[6] = { 0, 1, 2, 0, 2, 3 };
        for(int idx : tris) mesh.indices[mesh.indexCount++] = static_cast<std::uint16_t>(base + idx);
    }
}

bool GroundLegPassable(Vec3 from, Vec3 goal, float maxGrade, float spanLimit, float stepSize) {
    const float distance = std::sqrt(formation::DistanceSq(from, goal));
    if(!std::isfinite(distance) || !std::isfinite(goal.y)) return false;
    const float span = (std::min)(spanLimit, distance);
    if(span <= 0.1f) return true;
    const int steps = (std::clamp)(static_cast<int>(std::ceil(span / stepSize)), 1, 128);
    const float interval = span / steps;
    float previous = goal.y;
    for(int i = 1; i <= steps; ++i) {
        const float t = i * interval / distance;
        const float y = TerrainFindFloor(goal.x + (from.x - goal.x) * t, goal.z + (from.z - goal.z) * t);
        if(!std::isfinite(y) || std::abs(y - previous) > interval * maxGrade) return false;
        previous = y;
    }
    return true;
}

bool UnitSelectedNow(unsigned char *image, Handle unit) {
    if (!unit) return false;
    if (IsSelected(unit)) return true;
    if (!image) return false;
    const int rawCount = *reinterpret_cast<const int *>(image + kRvaSelectedCount);
    const int *arr     = reinterpret_cast<const int *>(image + kRvaSelectedUnits);
    const int limit = rawCount < 0 ? 0 : (rawCount > 255 ? 255 : rawCount);
    for (int i = 0; i < limit; ++i) {
        if (arr[i] == unit) return true;
    }
    return false;
}

void __cdecl RenderWaypointOverlays() {
    RuntimeHostState &h = Host();
    if (!h.image || (h.overlayCount <= 0 && h.formationPlaces.empty() && h.orderCues.empty())) {
        vrv::radarroutes::Clear();
        return;
    }
    if (!vrv::marker::markerImage || !vrv::marker::backend.findSprite) return;

    const int spriteCount = *reinterpret_cast<const int *>(vrv::marker::markerImage + 0xa8b2ecc);
    if (spriteCount <= 0 || spriteCount > 1024) return;
    if (vrv::marker::whiteSprite < 0) {
        vrv::marker::whiteSprite = reinterpret_cast<int (__fastcall *)(const char *)>(
            vrv::marker::backend.findSprite)("square.1");
    }
    if (vrv::marker::whiteSprite < 0 || vrv::marker::whiteSprite >= spriteCount) return;
    const auto *sprite = vrv::marker::markerImage + 0xa8b5ed0 + vrv::marker::whiteSprite * 48;
    static const unsigned char *const liveMarkerExe =
        reinterpret_cast<const unsigned char *>(GetModuleHandleW(nullptr));
    const bool liveMarker = vrv::marker::markerImage == liveMarkerExe;
    if (!liveMarker && !vrv::messages::Readable(sprite, 48)) return;
    const float u = (*reinterpret_cast<const float *>(sprite + 4) + *reinterpret_cast<const float *>(sprite + 20)) * 0.5f;
    const float v = (*reinterpret_cast<const float *>(sprite + 12) + *reinterpret_cast<const float *>(sprite + 28)) * 0.5f;
    if (!std::isfinite(u) || !std::isfinite(v)) return;
    const int texture    = *reinterpret_cast<const int *>(sprite);
    const unsigned flags = *reinterpret_cast<const unsigned *>(sprite + 44);

    static thread_local vrv::marker::Mesh mesh;
    mesh.vertexCount = 0;
    mesh.indexCount = 0;
    const int team = h.overlayTeam;
    const auto* image = h.image;
    if(team <= 0 || team != *reinterpret_cast<const int *>(image + kRvaLocalTeam)) return;

    struct CachedOverlayPrefs {
        float (*reader)(const char *) = nullptr;
        float rev = -1.0f;
        PathLook pathLook{};
        bool formMarksOn = false;
        float formMarkRadius = 2.0f;
        int formMarkStyle = 3;
        float formCol[4] = { 0.20f, 1.0f, 0.30f, 1.0f };
        bool formTargetsOn = true;
        bool queuePaths = true;
        bool directPaths = true;
        vrv::radarroutes::Settings rset{};
        vrv::gotomarker::Style g3d{};
    };
    static thread_local CachedOverlayPrefs prefCache;
    const float liveRev = QueryPref("vrv.prefs.rev", 0.0f);
    const bool prefDirty = (liveRev <= 0.0f) || (liveRev != prefCache.rev) || (h.prefReader != prefCache.reader);
    if (prefDirty) {
        prefCache.reader = h.prefReader;
        prefCache.rev = liveRev;
        prefCache.pathLook = ReadPathLook();
        {
            vrv::marker::PulseStyle ps{};
            ps.enabled    = QueryPref("pulse.on", 1.0f) > 0.5f;
            ps.color      = (std::clamp)(static_cast<int>(std::lround(QueryPref("pulse.color", 2.0f))), 0, 7);
            ps.sizePct    = (std::clamp)(static_cast<int>(std::lround(QueryPref("pulse.size", 100.0f))), 25, 300);
            ps.alphaPct   = (std::clamp)(static_cast<int>(std::lround(QueryPref("pulse.alpha", 93.0f))), 10, 100);
            ps.durationMs = (std::clamp)(static_cast<int>(std::lround(QueryPref("pulse.ms", 640.0f))), 150, 2000);
            vrv::marker::SetPulseStyle(ps);
        }
        prefCache.formMarksOn = QueryPref("formation.places", 0.0f) > 0.5f;
        prefCache.formMarkRadius = (std::clamp)(QueryPref("formation.marker", 2.0f), 1.0f, 6.0f);
        const int formShapeIdx = (std::clamp)(static_cast<int>(std::lround(QueryPref("formation.mshape", 0.0f))), 0, 6);
        static constexpr int kFormShapeMap[7] = { 3, 1, 2, 6, 7, 4, 5 };
        prefCache.formMarkStyle = kFormShapeMap[formShapeIdx];
        const int formMarkCol = (std::clamp)(static_cast<int>(std::lround(QueryPref("formation.mcolor", 2.0f))), 0, 7);
        const int formMarkAlp = (std::clamp)(static_cast<int>(std::lround(QueryPref("formation.malpha", 82.0f))), 10, 100);
        prefCache.formCol[0] = 0.20f; prefCache.formCol[1] = 1.0f; prefCache.formCol[2] = 0.30f; prefCache.formCol[3] = 1.0f;
        ApplyColourPalette(prefCache.formCol, formMarkCol, 100, formMarkAlp);
        prefCache.formTargetsOn = QueryPref("formation.targets", 1.0f) > 0.5f;
        prefCache.queuePaths = QueryPref("sat.qpath", 1.0f) > 0.5f && prefCache.pathLook.queuedPaths != 0;
        prefCache.directPaths = QueryPref("formation.paths", 1.0f) > 0.5f;

        prefCache.rset = ReadRadarSettings();
        const vrv::radarroutes::Settings &rset = prefCache.rset;
        vrv::radarroutes::SetSettings(rset);

        vrv::gotomarker::Style &g3d = prefCache.g3d;
        g3d = {};
        g3d.enabled        = rset.goto3dOn;
        g3d.scope          = (std::clamp)(static_cast<int>(std::lround(QueryPref("goto3d.scope", 0.0f))), 0, 2);
        g3d.sizePct        = rset.goto3dSizePct;
        g3d.alphaPct       = (std::clamp)(static_cast<int>(std::lround(QueryPref("goto3d.alpha", 100.0f))), 10, 100);
        g3d.unpickedPct    = (std::clamp)(static_cast<int>(std::lround(QueryPref("goto3d.idlea", 85.0f))), 0, 100);
        g3d.color          = (std::clamp)(static_cast<int>(std::lround(QueryPref("goto3d.color", 2.0f))), 0, 7);
        g3d.distScalePct   = (std::clamp)(static_cast<int>(std::lround(QueryPref("goto3d.dscale", 100.0f))), 0, 200);
        g3d.animMode       = (std::clamp)(static_cast<int>(std::lround(QueryPref("goto3d.anim", 0.0f))), 0, 4);
        g3d.animSpeedPct   = (std::clamp)(static_cast<int>(std::lround(QueryPref("goto3d.animspd", 100.0f))), 25, 300);
        g3d.ringStyle      = (std::clamp)(static_cast<int>(std::lround(QueryPref("goto3d.ring", 1.0f))), 0, 7);
        g3d.ringRadiusPct  = (std::clamp)(static_cast<int>(std::lround(QueryPref("goto3d.ringr", 100.0f))), 40, 250);
        g3d.ringThickPct   = (std::clamp)(static_cast<int>(std::lround(QueryPref("goto3d.ringw", 100.0f))), 40, 250);
        g3d.ringColor      = (std::clamp)(static_cast<int>(std::lround(QueryPref("goto3d.ringcol", 0.0f))), 0, 7);
        g3d.glowOn         = QueryPref("goto3d.glow", 1.0f) > 0.5f;
        g3d.glowAlphaPct   = (std::clamp)(static_cast<int>(std::lround(QueryPref("goto3d.glowa", 42.0f))), 0, 100);
        g3d.glowColor      = (std::clamp)(static_cast<int>(std::lround(QueryPref("goto3d.glowcol", 0.0f))), 0, 7);
        g3d.groundLiftPct  = (std::clamp)(static_cast<int>(std::lround(QueryPref("goto3d.lift", 100.0f))), 25, 300);
        g3d.beamStyle      = (std::clamp)(static_cast<int>(std::lround(QueryPref("goto3d.beam", 0.0f))), 0, 4);
        g3d.beamColor      = (std::clamp)(static_cast<int>(std::lround(QueryPref("goto3d.beamcol", 0.0f))), 0, 7);
        g3d.beamHeightPct  = (std::clamp)(static_cast<int>(std::lround(QueryPref("goto3d.beamh", 100.0f))), 40, 300);
        g3d.beamAlphaPct   = (std::clamp)(static_cast<int>(std::lround(QueryPref("goto3d.beama", 42.0f))), 10, 100);
        g3d.crossStyle     = (std::clamp)(static_cast<int>(std::lround(QueryPref("goto3d.cross", 1.0f))), 0, 6);
        g3d.crossColor     = (std::clamp)(static_cast<int>(std::lround(QueryPref("goto3d.crosscol", 3.0f))), 0, 7);
        g3d.crossSizePct   = (std::clamp)(static_cast<int>(std::lround(QueryPref("goto3d.crosssz", 100.0f))), 40, 250);
        g3d.arrowStyle     = (std::clamp)(static_cast<int>(std::lround(QueryPref("goto3d.arrow", 1.0f))), 0, 6);
        g3d.arrowColor     = (std::clamp)(static_cast<int>(std::lround(QueryPref("goto3d.arrowcol", 0.0f))), 0, 7);
        g3d.arrowSizePct   = (std::clamp)(static_cast<int>(std::lround(QueryPref("goto3d.arrowsz", 100.0f))), 40, 250);
        g3d.arrowLiftPct   = (std::clamp)(static_cast<int>(std::lround(QueryPref("goto3d.arrowy", 100.0f))), 40, 250);
        g3d.iconMode       = (std::clamp)(static_cast<int>(std::lround(QueryPref("goto3d.icon", 1.0f))), 0, 4);
        g3d.iconSizePct    = (std::clamp)(static_cast<int>(std::lround(QueryPref("goto3d.iconsz", 100.0f))), 40, 250);
        g3d.iconLiftPct    = (std::clamp)(static_cast<int>(std::lround(QueryPref("goto3d.icony", 100.0f))), 40, 250);
        g3d.iconAlphaPct   = (std::clamp)(static_cast<int>(std::lround(QueryPref("goto3d.icona", 78.0f))), 10, 100);
        g3d.iconTintMode   = (std::clamp)(static_cast<int>(std::lround(QueryPref("goto3d.icontint", 0.0f))), 0, 3);
        g3d.labelOn        = QueryPref("goto3d.label", 1.0f) > 0.5f;
        g3d.labelColor     = (std::clamp)(static_cast<int>(std::lround(QueryPref("goto3d.labelcol", 0.0f))), 0, 7);
        g3d.labelSizePct   = (std::clamp)(static_cast<int>(std::lround(QueryPref("goto3d.labelsz", 100.0f))), 40, 250);
        g3d.labelLiftPct   = (std::clamp)(static_cast<int>(std::lround(QueryPref("goto3d.labely", 100.0f))), 40, 250);
        g3d.labelBackPct   = (std::clamp)(static_cast<int>(std::lround(QueryPref("goto3d.labelbg", 36.0f))), 0, 100);
    }

    vrv::perf::AttrScope overlayAttrScope(vrv::perf::AttrBucket::HookOutsideUpdate);
    const std::uint64_t renderBeginUs = vrv::motion::Trace::Now();
    OverlayRenderStats &renderStats = OverlayStats();
    RibbonGeometryCache &ribbonCache = OverlayRibbonCache();
    static unsigned lastOverlayGen = 0;
    if (lastOverlayGen != h.routeGeneration) {
        OverlayTerrainCells().InvalidateAll();
        ribbonCache.InvalidateAll();
        lastOverlayGen = h.routeGeneration;
    }
    ribbonCache.BeginFrame(renderBeginUs);

    std::uint64_t frameSubmitUs = 0;
    auto submitTimed = [&](const vrv::marker::Mesh &m, int tex, unsigned flg) {
        const std::uint64_t s0 = vrv::motion::Trace::Now();
        vrv::marker::Submit(m, tex, flg);
        const std::uint64_t s1 = vrv::motion::Trace::Now();
        const std::uint64_t dur = s1 >= s0 ? s1 - s0 : 0;
        frameSubmitUs += dur;
        renderStats.RecordSubmit(dur);
    };
    auto submitWhite = [&](const vrv::marker::Mesh &m) {
        submitTimed(m, texture, flags);
    };

    const PathLook &pathLook = prefCache.pathLook;
    const float g3dAnimSeconds = static_cast<float>(GetTickCount64() % 3600000ULL) * 0.001f;
    const bool formMarksOn = prefCache.formMarksOn;
    const float formMarkRadius = prefCache.formMarkRadius;
    const int formMarkStyle = prefCache.formMarkStyle;
    const float (&formCol)[4] = prefCache.formCol;
    const bool queuePaths = prefCache.queuePaths;
    const bool directPaths = prefCache.directPaths;
    const vrv::radarroutes::Settings &rset = prefCache.rset;
    const vrv::gotomarker::Style &g3d = prefCache.g3d;

    static thread_local std::vector<Handle> formationUnitVec;
    static thread_local std::vector<Handle> formationSlotHandledVec;
    static thread_local std::vector<std::pair<Handle, OrderCue::Kind>> drawnCuesVec;
    formationUnitVec.clear();
    formationSlotHandledVec.clear();
    const auto hasHandle = [](const std::vector<Handle> &vec, Handle v) {
        return std::find(vec.begin(), vec.end(), v) != vec.end();
    };
    if (formMarksOn) {
        for(const auto& slot : h.formationPlaces) {
            if(IsAround(slot.unit) && GetTeamNum(slot.unit) == team && !hasHandle(formationUnitVec, slot.unit))
                formationUnitVec.push_back(slot.unit);
        }
    }
    if(prefCache.formTargetsOn && pathLook.rings != 0) {
        const float wave = 0.5f + 0.5f * std::sin(float(GetTickCount64() % 2200) * (6.283185307f / 2200.0f));
        const float sizeScale = static_cast<float>(pathLook.ringSize) / 100.0f;
        static thread_local vrv::marker::Mesh ringMesh;
        drawnCuesVec.clear();
        for(const auto& cue : h.orderCues) {
            if(!IsAlive2(cue.unit)) continue;
            const bool hasTarget = cue.target != 0 && IsAround(cue.target);
            if(!hasTarget && (cue.kind != OrderCue::Build || cue.target)) continue;
            const int owner = GetTeamNum(cue.unit);
            if(owner != team && (!pathLook.allies || !IsTeamAllied(team, owner))) continue;
            const int roleRule = pathLook.RuleFor(cue.role, cue.isTurret);
            int ringRule = 0;
            if(cue.kind == OrderCue::Attack) {
                if(!pathLook.attackRing || !roleRule) continue;
                ringRule = (std::max)(pathLook.attackRing, roleRule);
            } else if(cue.kind == OrderCue::Follow) {
                if(!pathLook.followRing) continue;
                ringRule = pathLook.followRing;
            } else if(cue.kind == OrderCue::Build) {
                if(!pathLook.buildRing || !pathLook.builders) continue;
                ringRule = (std::max)(pathLook.buildRing, pathLook.builders);
            } else if(cue.kind == OrderCue::Pool) {
                if(!pathLook.poolRing || !pathLook.scav) continue;
                ringRule = (std::max)(pathLook.poolRing, pathLook.scav);
            } else if(cue.kind == OrderCue::Scavenger) {
                if(!pathLook.scavRing || !pathLook.scav) continue;
                ringRule = (std::max)(pathLook.scavRing, pathLook.scav);
            }
            const bool selected = (owner == team) && UnitSelectedNow(h.image, cue.unit);
            const bool forceAlways = (ringRule == 2);
            if(pathLook.rings == 1 && !selected && !forceAlways) continue;
            const int command = GetCurrentCommand(cue.unit);
            if(cue.kind == OrderCue::Follow && (command != CMD_FOLLOW || owner != team ||
                (!selected && !forceAlways) || GetCurrentWho(cue.unit) != cue.target)) continue;
            if(cue.kind == OrderCue::Attack && (command != CMD_ATTACK || GetCurrentWho(cue.unit) != cue.target ||
                !IsAlive2(cue.target) || !IsVisibleTo(cue.target, team))) continue;
            if(cue.kind == OrderCue::Pool && command != CMD_GO && command != CMD_DEPLOY && command != CMD_UNDEPLOY) continue;
            if(cue.kind == OrderCue::Scavenger && command != CMD_GO && command != CMD_DEPLOY && command != CMD_UNDEPLOY) continue;
            if(cue.kind == OrderCue::Build && command != CMD_BUILD && command != CMD_DROPOFF &&
               command != CMD_UPGRADE && command != CMD_DEPLOY && !(command == CMD_GO && !cue.target)) continue;
            const std::pair<Handle, OrderCue::Kind> cueKey{ cue.kind == OrderCue::Build && !cue.target ? cue.unit : cue.target, cue.kind };
            if(std::find(drawnCuesVec.begin(), drawnCuesVec.end(), cueKey) != drawnCuesVec.end()) continue;
            drawnCuesVec.push_back(cueKey);
            Vector p = hasTarget ? GetPosition(cue.target) : GetPosition(cue.unit);
            if(!hasTarget) { p.x = cue.pos.x; p.y = cue.pos.y; p.z = cue.pos.z; }
            const float attack[] = {1.0f, 0.08f, 0.06f, 0.94f};
            const float follow[] = {0.24f, 0.92f, 1.0f, 0.76f};
            const float pool[] = {1.0f, 0.83f, 0.22f, 0.28f + wave * 0.25f};
            const float scav[] = {1.0f, 0.86f, 0.28f, 0.45f + wave * 0.30f};
            const float build[] = {0.40f, 0.84f, 1.0f, 0.82f};
            const float baseRadius = cue.kind == OrderCue::Pool ? 9.0f + wave * 1.5f :
                cue.kind == OrderCue::Scavenger ? 4.8f + wave * 0.6f :
                cue.kind == OrderCue::Build ? (hasTarget && IsBuilding(cue.target) ? 10.0f : 7.0f) : IsBuilding(cue.target) ? 12.0f : 5.0f;
            const float radius = baseRadius * sizeScale;
            auto height = [image](float x, float z) { return PathTerrainHeight(image, x, z); };
            const float* baseColor = cue.kind == OrderCue::Attack ? attack : cue.kind == OrderCue::Follow ? follow :
                cue.kind == OrderCue::Build ? build : cue.kind == OrderCue::Scavenger ? scav : pool;
            float color[4] = { baseColor[0], baseColor[1], baseColor[2], baseColor[3] };
            const int effectiveRingCol = (cue.kind == OrderCue::Attack && pathLook.attackRingColour > 0)
                ? pathLook.attackRingColour : pathLook.ringColour;
            ApplyColourPalette(color, effectiveRingCol, pathLook.sat, pathLook.ringAlpha);
            if(!selected) color[3] *= static_cast<float>(pathLook.ringIdleAlpha) / 100.0f;
            const float ringThick = static_cast<float>(pathLook.ringThick) * 0.01f;
            if(vrv::marker::BuildStyledOrderRing({p.x, p.y, p.z}, radius, color,
                   pathLook.ringStyle, ringThick, pathLook.ringAnim, g3dAnimSeconds, u, v, height, ringMesh))
                AppendMeshBatched(mesh, ringMesh, submitWhite, &renderStats);
        }
    }
    const int world = *reinterpret_cast<const int *>(image + kRvaCurWorld);
    const bool inSat = *reinterpret_cast<const std::uint32_t *>(
        image + kRvaViewModeTable + ((world >= 0 && world < 4) ? world : 0) * 4) == 4u;

    const bool radarAny = rset.showMode != 0 && (rset.mapOn || rset.cockpitOn) &&
                          (rset.showMode != 1 || pathLook.show != 0);
    if (pathLook.show == 0 && !radarAny) {
        vrv::radarroutes::Clear();
        if (mesh.vertexCount > 0) submitWhite(mesh);
        const std::uint64_t renderEndUs = vrv::motion::Trace::Now();
        const std::uint64_t totalDur = renderEndUs >= renderBeginUs ? renderEndUs - renderBeginUs : 0;
        renderStats.RecordBuild(totalDur >= frameSubmitUs ? totalDur - frameSubmitUs : 0);
        return;
    }

    // Read live camera position once for camera-facing 3D Goto Markers.
    vrv::marker::Point camPt{ 0.0f, 80.0f, 0.0f };
    bool haveCamPt = false;
    {
        const auto *camera = *reinterpret_cast<const unsigned char *const *>(image + kRvaCameraRecord);
        if (camera && (liveMarker ? (reinterpret_cast<std::uintptr_t>(camera) >= 0x10000u)
                                  : vrv::messages::Readable(camera, 0x90))) {
            float pos3[3]{};
            std::memcpy(pos3, camera + 0x80, sizeof(pos3));
            if (std::isfinite(pos3[0]) && std::isfinite(pos3[1]) && std::isfinite(pos3[2])) {
                camPt = { pos3[0], pos3[1], pos3[2] };
                haveCamPt = true;
            }
        }
    }

    // Native group slot (1..10 for F1..F10, 0 if ungrouped) from the engine's group table.
    const auto readUnitGroupSlot = [image, team](Handle unit) -> int {
        if (unit == 0 || team <= 0 || team >= 16) return 0;
        const int maxG = *reinterpret_cast<const int *>(image + kRvaMaxGroups);
        const int limitG = (maxG > 0 && maxG <= 10) ? maxG : 10;
        for (int g = 0; g < limitG; ++g) {
            const int teamBase = team * 10 + g;
            const int gCount = reinterpret_cast<const int *>(image + kRvaGroupCounts)[teamBase];
            if (gCount <= 0 || gCount > 10) continue;
            const int *members = reinterpret_cast<const int *>(image + kRvaGroupMembers + teamBase * 40);
            for (int m = 0; m < gCount; ++m) {
                if (members[m] == unit) return g + 1;
            }
        }
        return 0;
    };

    // Cached unit icon texture (icon_<cfg>.tga -> .dds via engine texture loader 0x2c2310).
    // P1-B03: Per-handle fast cache avoids GetObjInfo + std::string + std::map on every frame.
    static std::map<std::string, const unsigned char *> unitIconTextures;
    static std::unordered_map<Handle, const unsigned char *> unitHandleIconCache;
    static unsigned unitIconCacheGen = 0;
    if (unitIconCacheGen != h.routeGeneration) {
        unitIconTextures.clear();
        unitHandleIconCache.clear();
        unitIconCacheGen = h.routeGeneration;
    }
    const auto loadUnitIconTex = [&](Handle unit) -> int {
        if (!liveMarker || unit == 0) return 0;
        const auto hIt = unitHandleIconCache.find(unit);
        if (hIt != unitHandleIconCache.end()) {
            if (!hIt->second) return 0;
            if (*reinterpret_cast<const int *>(hIt->second + 0x90) != 0)
                return static_cast<int>(reinterpret_cast<std::uintptr_t>(hIt->second));
            unitHandleIconCache.erase(hIt);
        }
        char cfg[64] = {};
        if (!GetObjInfo(unit, Get_CFG, cfg) || !cfg[0]) return 0;
        std::string key;
        for (const char *p = cfg; *p && *p != '.' && *p != ':'; ++p) {
            char c = *p;
            if (c >= 'A' && c <= 'Z') c = static_cast<char>(c - 'A' + 'a');
            key += c;
        }
        if (key.empty()) return 0;
        auto it = unitIconTextures.find(key);
        if (it != unitIconTextures.end()) {
            if (!it->second) {
                if (unitHandleIconCache.size() < 512) unitHandleIconCache[unit] = nullptr;
                return 0;
            }
            if (*reinterpret_cast<const int *>(it->second + 0x90) != 0) {
                if (unitHandleIconCache.size() < 512) unitHandleIconCache[unit] = it->second;
                return static_cast<int>(reinterpret_cast<std::uintptr_t>(it->second));
            }
            unitIconTextures.erase(it);
        }
        const auto loader = reinterpret_cast<void *(__cdecl *)(int, int, const char *, int, int, int)>(
            const_cast<unsigned char *>(image) + 0x2c2310);
        const auto tryLoad = [&](const std::string &stem) -> const unsigned char * {
            if (stem.empty()) return nullptr;
            const std::string ddsName = "icon_" + stem + ".dds";
            const std::string tgaName = "icon_" + stem + ".tga";
            if (!DoesFileExist(ddsName.c_str()) && !DoesFileExist(tgaName.c_str()))
                return nullptr;
            const auto *tex = static_cast<const unsigned char *>(loader(0, 0, tgaName.c_str(), 0x5b, 1, 0));
            if (tex && (liveMarker || vrv::messages::Readable(tex + 0x90, 4)) &&
                *reinterpret_cast<const int *>(tex + 0x90) != 0)
                return tex;
            return nullptr;
        };
        const unsigned char *found = tryLoad(key);
        if (!found) {
            const size_t us = key.find('_');
            if (us != std::string::npos && us >= 3)
                found = tryLoad(key.substr(0, us));
        }
        unitIconTextures[key] = found;
        if (unitHandleIconCache.size() < 512) unitHandleIconCache[unit] = found;
        return found ? static_cast<int>(reinterpret_cast<std::uintptr_t>(found)) : 0;
    };

    static thread_local vrv::radarroutes::Snapshot radarSnap;
    radarSnap.count = 0;
    auto heightFn = [image](float x, float z) { return PathTerrainHeight(image, x, z); };

    // Track per-unit last rendered XZ so moving first spans stream directly
    // (using TerrainCellCache without polluting RibbonGeometryCache), while
    // stationary units and multi-frame spans between 20 TPS ticks hit cache.
    struct UnitLastPos { Handle unit = 0; float x = 0.0f, z = 0.0f; std::uint64_t frame = 0; };
    static thread_local std::array<UnitLastPos, RuntimeHostState::kMaxOverlayPaths> prevUnitPos{};
    auto unitPosUnchanged = [&](Handle unit, float x, float z) -> bool {
        const std::uint64_t curF = ribbonCache.frameSeq;
        int freeIdx = -1;
        for (int idx = 0; idx < static_cast<int>(prevUnitPos.size()); ++idx) {
            auto &e = prevUnitPos[static_cast<size_t>(idx)];
            if (e.unit == unit) {
                const bool same = (e.x == x && e.z == z && e.frame + 1 >= curF);
                e.x = x; e.z = z; e.frame = curF;
                return same;
            }
            if (freeIdx < 0 && (e.unit == 0 || e.frame + 8 < curF)) freeIdx = idx;
        }
        if (freeIdx >= 0) prevUnitPos[static_cast<size_t>(freeIdx)] = { unit, x, z, curF };
        return false;
    };

    const RouteDemand demand{ pathLook, rset, directPaths, queuePaths, inSat };
    for (int i = 0; i < h.overlayCount; ++i) {
        const OverlayUnitPath &up = h.overlayPaths[i];
        if (up.unit == 0 || up.count <= 0 || !IsAround(up.unit)) continue;
        const int owner = GetTeamNum(up.unit);
        if (owner != team && !(up.kind == OverlayUnitPath::PathPool && pathLook.allies && IsTeamAllied(team, owner))) continue;
        const bool isAttackOrder = (up.kind == OverlayUnitPath::PathNormal && up.nodes[0].kind == WP_ATTACK);
        const bool selected = (owner == team) && UnitSelectedNow(h.image, up.unit);
        const bool drawGround = demand.GroundDraws(up.kind, up.role, up.isTurret,
            up.direct, isAttackOrder, selected);
        const bool drawRadar = demand.RadarDraws(up.kind, isAttackOrder, selected, drawGround);
        if (!drawGround && !drawRadar) continue;
        int radarKind = 0;
        if (up.kind == OverlayUnitPath::PathBuild) radarKind = 2;
        else if (up.kind == OverlayUnitPath::PathPool) radarKind = 3;
        else if (isAttackOrder) radarKind = 1;
        const float widthScale = static_cast<float>(pathLook.width) / 100.0f;
        const float alphaBoost = selected ? 1.0f : static_cast<float>(pathLook.idleAlpha) / 100.0f;
        const int style = pathLook.style;
        const float halfWidth = (std::clamp)(0.35f * widthScale, 0.04f, 1.5f);
        const float dash = style == 1 ? 3.0f : style == 2 ? 0.9f : 3.4f;
        const float gap = style == 1 ? 2.2f : style == 2 ? 1.8f : 1.4f;
        const float dot = 0.9f;
        const float period = style == 3 ? (dash + gap + dot + gap) : (dash + gap);
        float pattern = 0.0f;

        // Terrain-draped ribbon between two points, backed by RibbonGeometryCache
        // (static spans reuse cached terrain stations with zero height queries;
        // moving first spans recalculate independently using TerrainCellCache).
        auto drawRibbon = [&](const Vector &a, const Vector &b, const float lineRgba[4], bool cacheable) {
            ribbonCache.EmitSpan(mesh, submitWhite,
                { a.x, a.y, a.z }, { b.x, b.y, b.z },
                halfWidth, style, dash, gap, dot, period,
                pattern, lineRgba, u, v, h.routeGeneration,
                cacheable, heightFn, &renderStats);
        };

        vrv::radarroutes::Route *radRoute = nullptr;
        if (drawRadar && radarSnap.count < vrv::radarroutes::kMaxRoutes) {
            radRoute = &radarSnap.routes[radarSnap.count];
            *radRoute = {};
            radRoute->unit = up.unit;
            radRoute->group = readUnitGroupSlot(up.unit) - 1;
            radRoute->kind = radarKind;
            radRoute->selected = selected;
        }
        auto pushRadarPoint = [&](float wx, float wz) {
            if (!radRoute || !std::isfinite(wx) || !std::isfinite(wz)) return;
            if (radRoute->count > 0) {
                const float dx = wx - radRoute->x[radRoute->count - 1];
                const float dz = wz - radRoute->z[radRoute->count - 1];
                if (dx * dx + dz * dz < 4.0f) return;
            }
            if (radRoute->count < vrv::radarroutes::kMaxPoints) {
                radRoute->x[radRoute->count] = wx;
                radRoute->z[radRoute->count] = wz;
                ++radRoute->count;
            } else {
                radRoute->x[vrv::radarroutes::kMaxPoints - 1] = wx;
                radRoute->z[vrv::radarroutes::kMaxPoints - 1] = wz;
            }
        };

        Vector prev = GetPosition(up.unit);
        const bool firstSpanStable = unitPosUnchanged(up.unit, prev.x, prev.z);
        pushRadarPoint(prev.x, prev.z);
        for (int n = 0; n < up.count; ++n) {
            const WaypointNode &wp = up.nodes[n];
            if(wp.kind == WP_FOLLOW || (wp.kind == WP_ATTACK && up.role == UNIT_SCAVENGER)) break;
            Vector goal = { wp.pos.x, wp.pos.y, wp.pos.z };
            if (wp.target != 0) {
                if(!IsAround(wp.target) || (wp.kind == WP_ATTACK && !IsVisibleTo(wp.target, team))) break;
                goal = GetPosition(wp.target);
            }
            float baseRgba[4] = {};
            WaypointColor(wp.kind, baseRgba, up.role);
            float rgba[4] = { baseRgba[0], baseRgba[1], baseRgba[2], baseRgba[3] };
            PathColour(rgba, pathLook);
            rgba[3] *= alphaBoost;
            float lineRgba[4] = { rgba[0], rgba[1], rgba[2], rgba[3] };

            const bool goalStable = (wp.target == 0);
            const OverlayUnitPath::Route &route = up.routes[n];
            if (route.count >= 2) {
                // Skip leading route points the craft has already driven past
                // since the last publish, so the line never hooks backwards.
                int startIdx = 0;
                if (n == 0) {
                    while (startIdx < route.count) {
                        const Vec3 &pt = route.points[startIdx];
                        const Vec3 next = (startIdx + 1 < route.count)
                            ? route.points[startIdx + 1]
                            : Vec3{ goal.x, goal.y, goal.z };
                        if (RouteScheduler::WaypointPassed(prev.x, prev.z, pt, next, 36.0f)) {
                            ++startIdx;
                            continue;
                        }
                        break;
                    }
                }
                for (int r = startIdx; r < route.count; ++r) {
                    const Vector p = { route.points[r].x, route.points[r].y, route.points[r].z };
                    const bool isMovingFirst = (n == 0 && r == startIdx && !firstSpanStable);
                    if (drawGround) drawRibbon(prev, p, lineRgba, !isMovingFirst);
                    pushRadarPoint(p.x, p.z);
                    prev = p;
                }
                const bool lastSpanCacheable = goalStable && !(n == 0 && startIdx >= route.count && !firstSpanStable);
                if (drawGround) drawRibbon(prev, goal, lineRgba, lastSpanCacheable);
                pushRadarPoint(goal.x, goal.z);
            } else if(!up.direct || route.straight) {
                const bool straightCacheable = goalStable && (n > 0 || firstSpanStable);
                if (drawGround) drawRibbon(prev, goal, lineRgba, straightCacheable);
                pushRadarPoint(goal.x, goal.z);
            }

            if (radRoute && n == up.count - 1) {
                radRoute->destX = goal.x;
                radRoute->destZ = goal.z;
                radRoute->hasDest = true;
            }

            // Full customizable 3D Goto Marker at ground destinations (Ctrl+. > 3DMark).
            const bool isFinalWp = (n == up.count - 1);
            const bool g3dKindOk = (g3d.scope == 2)
                ? (wp.target == 0)
                : ((g3d.scope == 1 ? true : isFinalWp) && wp.target == 0 && up.kind == OverlayUnitPath::PathNormal);
            const bool g3dUnitVis = selected || (g3d.unpickedPct > 0);
            if (drawGround && g3d.enabled && g3dKindOk && g3dUnitVis) {
                const vrv::marker::Point markerCam = haveCamPt
                    ? camPt
                    : vrv::marker::Point{ goal.x, goal.y + 45.0f, goal.z - 45.0f };
                const int groupSlot = (owner == team) ? readUnitGroupSlot(up.unit) : 0;
                const int iconTex = (g3d.iconMode == 1) ? loadUnitIconTex(up.unit) : 0;
                const float selScale = selected ? 1.0f : (static_cast<float>(g3d.unpickedPct) * 0.01f);
                const float markerAlpha = (std::clamp)(alphaBoost * selScale, 0.0f, 1.0f);
                const int routeKind = radarKind;
                vrv::gotomarker::Style wpStyle = g3d;
                if (!isFinalWp) {
                    // Intermediate queued waypoints scale slightly smaller for visual hierarchy.
                    wpStyle.sizePct = (std::max)(25, static_cast<int>(std::lround(wpStyle.sizePct * 0.80f)));
                }
                static thread_local vrv::gotomarker::Mesh groundMesh, skyMesh, labelMesh;
                static thread_local vrv::gotomarker::IconMesh iconMesh;
                groundMesh.vertexCount = groundMesh.indexCount = 0;
                skyMesh.vertexCount = skyMesh.indexCount = 0;
                labelMesh.vertexCount = labelMesh.indexCount = 0;
                iconMesh.vertexCount = iconMesh.indexCount = 0;
                if (vrv::gotomarker::BuildStyledWorldMarkerPasses(
                        { goal.x, goal.y, goal.z }, markerCam, groupSlot, routeKind,
                        markerAlpha, iconTex != 0, g3dAnimSeconds, wpStyle,
                        u, v, heightFn, groundMesh, skyMesh, iconMesh, labelMesh)) {
                    // Batch all white-sprite passes into the shared mesh; only
                    // custom unit-icon texture passes submit separately.
                    if (groundMesh.vertexCount > 0) AppendMeshBatched(mesh, groundMesh, submitWhite, &renderStats);
                    if (skyMesh.vertexCount > 0)    AppendMeshBatched(mesh, skyMesh, submitWhite, &renderStats);
                    if (iconTex != 0 && iconMesh.vertexCount > 0) {
                        if (mesh.vertexCount > 0) { submitWhite(mesh); mesh.vertexCount = mesh.indexCount = 0; }
                        submitTimed(iconMesh, iconTex, flags);
                    }
                    if (labelMesh.vertexCount > 0)  AppendMeshBatched(mesh, labelMesh, submitWhite, &renderStats);
                }
                if (isFinalWp) formationSlotHandledVec.push_back(up.unit);
            } else if (drawGround) {
                const bool isUnitTarget = (wp.target != 0);
                if (!isUnitTarget && isFinalWp && up.kind == OverlayUnitPath::PathNormal && formMarksOn &&
                    hasHandle(formationUnitVec, up.unit) && !hasHandle(formationSlotHandledVec, up.unit)) {
                    // Explicit Form > Formation marks override replaces Paths > Line end on formation seats
                    // without stacking two flat markers on top of each other.
                    AppendTerrainMark(mesh, texture, flags, goal.x, goal.z, formMarkRadius, formMarkStyle, formCol, u, v);
                    formationSlotHandledVec.push_back(up.unit);
                } else {
                    // targetEnd: 0=Sam (pathLook.end), 1=Off, 2..7 -> AppendTerrainMark style 1..6.
                    const int endStyle = !isUnitTarget ? pathLook.end
                        : (pathLook.targetEnd == 0 ? pathLook.end
                           : (pathLook.targetEnd == 1 ? 0 : pathLook.targetEnd - 1));
                    if (endStyle > 0) {
                        float endRgba[4] = { baseRgba[0], baseRgba[1], baseRgba[2], baseRgba[3] };
                        const int endCol = (isUnitTarget && pathLook.targetEndColour > 0)
                            ? pathLook.targetEndColour : pathLook.endColour;
                        ApplyColourPalette(endRgba, endCol, pathLook.sat, pathLook.endAlpha);
                        endRgba[3] *= alphaBoost;
                        const float r = static_cast<float>(pathLook.endSize) * (selected ? 1.0f : 0.8f);
                        AppendTerrainMark(mesh, texture, flags, goal.x, goal.z, r, endStyle, endRgba, u, v);
                    }
                }
            }
            prev = goal;
        }
        if (radRoute && (radRoute->count >= 2 || radRoute->hasDest)) {
            ++radarSnap.count;
        }
    }
    // Optional fallback: if Direct paths is Off while Form > Formation marks is explicitly On
    // (and 3DMark is Off), still show the committed formation seat pads.
    if (formMarksOn && pathLook.show != 0 && !g3d.enabled && !directPaths) {
        for (const auto& slot : h.formationPlaces) {
            if (!IsAround(slot.unit) || GetTeamNum(slot.unit) != team) continue;
            if (hasHandle(formationSlotHandledVec, slot.unit)) continue;
            if (pathLook.show == 1 && !UnitSelectedNow(h.image, slot.unit)) continue;
            const Vec3 p = slot.destination;
            AppendTerrainMark(mesh, texture, flags, p.x, p.z, formMarkRadius, formMarkStyle, formCol, u, v);
        }
    }
    vrv::radarroutes::Publish(radarSnap);
    if (mesh.vertexCount > 0) {
        submitWhite(mesh);
    }
    const std::uint64_t renderEndUs = vrv::motion::Trace::Now();
    const std::uint64_t totalDur = renderEndUs >= renderBeginUs ? renderEndUs - renderBeginUs : 0;
    renderStats.RecordBuild(totalDur >= frameSubmitUs ? totalDur - frameSubmitUs : 0);

    static ULONGLONG overlayLogAt = 0;
    const ULONGLONG logNow = GetTickCount64();
    if (renderStats.drawRibbonCalls > 0 &&
        (overlayLogAt == 0 || (logNow >= overlayLogAt && logNow - overlayLogAt >= 10000))) {
        VrvLog("Overlay geometry: %llu frames, ribbons %llu (hit %llu miss %llu move1 %llu), "
               "segs %llu quads %llu, hCalls %llu (cellHit %llu cellMiss %llu), "
               "verts %llu idx %llu, submits %llu, build %.1f ms (max %.1f ms), submit %.1f ms (max %.1f ms)",
            renderStats.frames, renderStats.drawRibbonCalls,
            renderStats.spanCacheHits, renderStats.spanCacheMisses, renderStats.movingFirstSpans,
            renderStats.segmentsEvaluated, renderStats.appendQuadCalls,
            renderStats.terrainHeightCalls, renderStats.terrainCellHits, renderStats.terrainCellMisses,
            renderStats.verticesGenerated, renderStats.indicesGenerated, renderStats.submitCalls,
            static_cast<double>(renderStats.buildTotalUs) / 1000.0,
            static_cast<double>(renderStats.buildMaxUs) / 1000.0,
            static_cast<double>(renderStats.submitTotalUs) / 1000.0,
            static_cast<double>(renderStats.submitMaxUs) / 1000.0);
        renderStats.Reset();
        overlayLogAt = logNow;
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
    ++h.routeGeneration;
    h.routeWorld = -1;
    h.routeClock.Reset();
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
    {
        SatRenderProfile &sp = SatProfile();
        if (sp.frames > 0) {
            VrvLog("SatelliteRTS profile: frames=%llu transitions=%llu (maxTrans=%.2fms) vrvPrep=%.2fms nativeUpdate=%.2fms farPlane=%.0fm peakObjects=%zu",
                static_cast<unsigned long long>(sp.frames),
                static_cast<unsigned long long>(sp.transitions),
                static_cast<double>(sp.transitionMaxUs) / 1000.0,
                static_cast<double>(sp.vrvPrepUs) / 1000.0,
                static_cast<double>(sp.nativeUpdateUs) / 1000.0,
                sp.lastFarPlane, sp.peakWorldObjects);
        }
        sp.Reset();
    }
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
    h.formationPlaces.clear();
    h.orderCues.clear();
    h.poolOrders.clear();
    ++h.routeGeneration;
    h.routeWorld = -1;
    h.routeClock.Reset();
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

void NoteVrvGoto(int handle, Vec3 pos) {
    if (handle == 0 || !std::isfinite(pos.x) || !std::isfinite(pos.z)) return;
    RuntimeHostState &h = Host();
    const auto now = GetTickCount64();
    std::lock_guard<std::mutex> lock(h.reqMutex);
    h.recentVrvGotos[h.recentVrvGotoNext++ % 64] = { handle, pos, now };
}

void NoteFormationOrigin(Vec3 origin) {
    if (!std::isfinite(origin.x) || !std::isfinite(origin.z)) return;
    RuntimeHostState &h = Host();
    const auto now = GetTickCount64();
    std::lock_guard<std::mutex> lock(h.reqMutex);
    h.lastFormationOrigin = origin;
    h.lastFormationOriginAt = now;
}

void PollGroundOrderWatch() {
    RuntimeHostState &h = Host();
    if (!KeyDown(VK_SPACE)) h.groundOrderSpaceDown = false;
    if (!h.image || h.groundOrder.count == 0) return;
    ObserveGroundOrder(h.groundOrder, GetTickCount64());
}

int PathRefreshDivisor(int TPS) {
    const float rate = QueryPref("path.rate", 8.0f);
    const int perSecond = std::isfinite(rate) ? (std::clamp)(static_cast<int>(std::lround(rate)), 1, 20) : 8;
    return (std::max)(1, TPS / perSecond);
}

bool PathRefreshDue(int TPS, int turn, std::uint64_t nowUs) {
    RuntimeHostState &h = Host();
    const float rate = QueryPref("path.rate", 8.0f);
    return h.routeClock.Due(TPS, turn, nowUs, rate);
}

formation::Settings ReadFormationSettings() {
    formation::Settings result{};
    for(int i = 0; i < formation::SettingCount; ++i) {
        const auto& range = formation::settings[i];
        const float value = QueryPref(range.key, static_cast<float>(range.initial));
        result[i] = std::isfinite(value)
            ? static_cast<int>(std::lround((std::clamp)(value, float(range.minimum), float(range.maximum))))
            : range.initial;
    }
    return result;
}

namespace {
// Public 2.0.185's BAD_PATH is a two-point fallback through the obstruction.
struct NativeAiRoutes {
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
    FindAiPathFn find = nullptr;
    FreeAiPathFn release = nullptr;

    NativeAiRoutes() {
        HMODULE game = GetModuleHandleW(nullptr);
        if (game) {
            find = reinterpret_cast<FindAiPathFn>(GetProcAddress(game,
                "?FindAiPath@@YAPAVAiPath@@ABUVector@@0@Z"));
            release = reinterpret_cast<FreeAiPathFn>(GetProcAddress(game,
                "?FreeAiPath@@YAXPAVAiPath@@@Z"));
        }
    }
    bool Available() const { return find && release; }
    static bool Usable(const AiPathImage& path) {
        return path.pathType != 3 && path.count >= 2 && path.count <= 4096 && path.points;
    }
};

const NativeAiRoutes& NativeRoutes() {
    static const NativeAiRoutes routes;
    return routes;
}
}

bool FormationReachable(Vec3 from, Vec3 goal, float maxGrade) {
    const auto& routes = NativeRoutes();
    if(formation::DistanceSq(from, goal) < 1.0f) return true;
    if(routes.Available()) {
        auto* path = routes.find(from, goal);
        if(!path) return false;
        const bool usable = routes.Usable(*path);
        if(usable) {
            // Validate the actual final approach against the chosen slope limit.
            const float* end = path->points + (path->count - 1) * 2;
            if(formation::DistanceSq(goal, {end[0], 0, end[1]}) <= 4.0f) end -= 2;
            from = {end[0], 0, end[1]};
        }
        routes.release(path);
        if(!usable && formation::DistanceSq(from, goal) > 64.0f) return false;
    }
    return GroundLegPassable(from, goal, maxGrade, 24.0f, 3.0f);
}

namespace {
// T-1068 Wave 1 repair: host adapter around the persistent fair RouteScheduler
// (VisualRouteScheduler.h), binding BZCC's native FindAiPath / FreeAiPath /
// TerrainFindFloor / PickNearBuildApproachFast and bounded 10 s diagnostics.
struct VisualRoutes {
    RouteScheduler scheduler;
    ULONGLONG      statLogAt = 0;

    static std::uint64_t NowUs() {
        return vrv::motion::Trace::Now();
    }

    static RouteScheduler::NativePathResult NativeFindPath(void *, const Vec3 &start, const Vec3 &goal) {
        vrv::perf::AttrScope navScope(vrv::perf::AttrBucket::NativeNavigation);
        RouteScheduler::NativePathResult out{};
        const auto &native = NativeRoutes();
        if (!native.Available()) return out;
        auto *path = native.find(start, goal);
        if (!path) return out;
        out.handle = path;
        out.usable = native.Usable(*path);
        out.points = path->points;
        out.count  = path->count;
        return out;
    }

    static void NativeReleasePath(void *, void *handle) {
        if (!handle) return;
        const auto &native = NativeRoutes();
        if (native.release) native.release(static_cast<NativeAiRoutes::AiPathImage *>(handle));
    }

    static float NativeTerrainFloor(void *, float x, float z) {
        return TerrainFindFloor(x, z);
    }

    static bool NativeRigApproach(void *, int, float fromX, float fromZ,
                                  float toX, float toZ, float buildRadius,
                                  float &outNearX, float &outNearZ) {
        vrv::perf::AttrScope rigScope(vrv::perf::AttrBucket::NativeBuilderPlanPath);
        RuntimeHostState &h = Host();
        if (!h.image) return false;
        return vrv::rigapproach::PickNearBuildApproachFast(
            h.image, fromX, fromZ, toX, toZ, buildRadius,
            false, 0.0f, 0.0f, 0.0f, 0.0f, false, false, outNearX, outNearZ);
    }

    static RouteScheduler::Callbacks MakeCallbacks() {
        RouteScheduler::Callbacks cb{};
        cb.ctx          = nullptr;
        cb.nowUs        = &RouteScheduler::DefaultNowUs;
        cb.findPath     = &NativeFindPath;
        cb.releasePath  = &NativeReleasePath;
        cb.terrainFloor = &NativeTerrainFloor;
        cb.rigApproach  = &NativeRigApproach;
        return cb;
    }

    void SyncGeneration() {
        const unsigned gen = Host().routeGeneration;
        if (scheduler.generation != gen) {
            scheduler.InvalidateAll(gen);
        }
    }

    void InvalidateAll(unsigned gen) {
        scheduler.InvalidateAll(gen);
    }

    void InvalidateRegion(float cx, float cz, float radius) {
        scheduler.InvalidateRegion(cx, cz, radius);
    }

    void CancelUnit(int unit) {
        scheduler.CancelUnit(unit);
    }

    bool GetForConsumer(int unit, std::uint8_t leg, RouteScheduler::RequestKind kind,
                        const Vec3 &start, const Vec3 &goal, RouteSamples &out) {
        SyncGeneration();
        const RouteScheduler::RequestId id{ unit, leg, kind, 0u };
        return scheduler.QueryRoute(id, start, goal, NativeRoutes().Available(), MakeCallbacks(), out);
    }

    bool LookupCached(const Vec3 &start, const Vec3 &goal, RouteSamples &out) const {
        return scheduler.LookupCachedRoute(start, goal, MakeCallbacks(), out);
    }

    bool Get(const Vec3 &start, const Vec3 &goal, RouteSamples &out) {
        return GetForConsumer(0, 0, RouteScheduler::kReqAnonymous, start, goal, out);
    }

    bool GetBuildApproach(int unit, const Vec3 &from, const Vec3 &to,
                          float buildRadius, bool liveImage,
                          float &outNearX, float &outNearZ) {
        SyncGeneration();
        return scheduler.QueryBuildApproach(unit, from, to, buildRadius,
            liveImage && Host().image != nullptr, MakeCallbacks(), outNearX, outNearZ);
    }

    void BeginPublish() {
        SyncGeneration();
        scheduler.BeginPublish();
    }

    void LogIfDue() {
        const ULONGLONG now = GetTickCount64();
        if (statLogAt != 0 && now >= statLogAt && now - statLogAt < 10000) return;
        const RouteMetrics &m = scheduler.metrics;
        const auto rig = vrv::rigapproach::TakeStats();
        const bool anyRoute = m.HasActivity();
        const bool anyRig   = (rig.resolveCalls > 0 || rig.planCalls > 0);
        if (!anyRoute && !anyRig) return;
        if (anyRoute) {
            VrvLog("Satellite routes: A* %llu (%.1f ms tot, %.1f ms max, p95 %.1f ms; "
                   "rel %.1f thin %.1f post %.1f ter %.1f store %.1f adm %.1f); "
                   "app %llu (%.1f ms, max %.1f ms); "
                   "flush %llu (%.1f ms, max %.1f ms, iss=%llu us, exec=%.1f/%.1f ms, over %llu/%.1f ms); "
                   "cb trips=%llu def=%llu/%llu rec=%llu/%.1f ms; "
                   "pub %llu (%.1f ms, max %.1f ms); "
                   "rcache h=%llu s=%llu n=%llu m=%llu; acache h=%llu s=%llu n=%llu m=%llu; "
                   "q adm=%llu coal=%llu rej=%llu ev=%llu canc=%llu srv=%llu(f=%llu s=%llu a=%llu) "
                   "pend=%d age=%.1f ms(fr=%.1f sr=%.1f fa=%.1f sa=%.1f)",
                m.findAiPath.count,
                static_cast<double>(m.findAiPath.totalUs) / 1000.0,
                static_cast<double>(m.findAiPath.maxUs) / 1000.0,
                static_cast<double>(m.findPct.Percentile(95)) / 1000.0,
                static_cast<double>(m.releasePath.totalUs) / 1000.0,
                static_cast<double>(m.thinRoute.totalUs) / 1000.0,
                static_cast<double>(m.routePostProcess.totalUs) / 1000.0,
                static_cast<double>(m.terrainQueries.totalUs) / 1000.0,
                static_cast<double>(m.cacheStore.totalUs) / 1000.0,
                static_cast<double>(m.queueAdmission.totalUs) / 1000.0,
                m.rigApproach.count,
                static_cast<double>(m.rigApproach.totalUs) / 1000.0,
                static_cast<double>(m.rigApproach.maxUs) / 1000.0,
                m.flushTotal.count,
                static_cast<double>(m.flushTotal.totalUs) / 1000.0,
                static_cast<double>(m.flushTotal.maxUs) / 1000.0,
                static_cast<unsigned long long>(m.lastIssuingBudgetUs),
                static_cast<double>(m.actualNativeExec.totalUs) / 1000.0,
                static_cast<double>(m.actualNativeExec.maxUs) / 1000.0,
                m.budgetOvershootCount,
                static_cast<double>(m.budgetOvershootMaxUs) / 1000.0,
                m.circuitTrips, m.circuitDeferredFlushes, m.circuitDeferredJobs,
                m.circuitRecoveries, static_cast<double>(m.circuitRecoveryMaxUs) / 1000.0,
                m.publishTotal.count,
                static_cast<double>(m.publishTotal.totalUs) / 1000.0,
                static_cast<double>(m.publishTotal.maxUs) / 1000.0,
                m.cacheHits, m.cacheStale, m.cacheNegative, m.cacheMiss,
                m.approachHits, m.approachStale, m.approachNegative, m.approachMiss,
                m.admitted, m.coalesced, m.rejected, m.evicted, m.cancelled,
                m.served, m.servedFresh, m.servedStale, m.servedApproach,
                m.pendingNow,
                static_cast<double>(m.oldestPendingAgeUs) / 1000.0,
                static_cast<double>(m.maxFreshRouteAgeUs) / 1000.0,
                static_cast<double>(m.maxStaleRouteAgeUs) / 1000.0,
                static_cast<double>(m.maxFreshApproachAgeUs) / 1000.0,
                static_cast<double>(m.maxStaleApproachAgeUs) / 1000.0);
            scheduler.metrics.ResetWindow();
        }
        if (anyRig) {
            VrvLog("Rig approach (native): resolve %llu (sub %llu back %llu fail %llu, %.1f ms tot, %.1f ms max); "
                   "PlanPath %llu (%.1f ms tot, %.1f ms max)",
                rig.resolveCalls, rig.resolveSubstituted, rig.resolveBackoffs, rig.resolveFails,
                static_cast<double>(rig.resolveTotalUs) / 1000.0,
                static_cast<double>(rig.resolveMaxUs) / 1000.0,
                rig.planCalls,
                static_cast<double>(rig.planTotalUs) / 1000.0,
                static_cast<double>(rig.planMaxUs) / 1000.0);
        }
        statLogAt = now;
    }

    void Flush() {
        SyncGeneration();
        scheduler.maxCallsPerFlush = vrv::perf::RouteMaxCalls();
        scheduler.budgetUsPerFlush = static_cast<std::uint64_t>(vrv::perf::RouteBudgetUs());
        scheduler.frameGuardSlow   = vrv::perf::Slow();
        scheduler.Flush(MakeCallbacks());
        LogIfDue();
    }
};

VisualRoutes &VisualRouteWork() {
    static VisualRoutes work;
    return work;
}
}

bool EngineAiRoute(const Vec3 &start, const Vec3 &goal, RouteSamples &out) {
    return VisualRouteWork().Get(start, goal, out);
}

void InvalidateRouteCache() {
    RuntimeHostState &h = Host();
    ++h.routeGeneration;
    h.routeWorld = -1;
    h.routeClock.Reset();
    h.prevRoutes.clear();
    h.prevRoutesGen = h.routeGeneration;
    VisualRouteWork().InvalidateAll(h.routeGeneration);
    OverlayTerrainCells().InvalidateAll();
    OverlayRibbonCache().InvalidateAll();
}

void InvalidateRouteRegion(float cx, float cz, float radius, bool terrainChanged) {
    RuntimeHostState &h = Host();
    if (std::isfinite(cx) && std::isfinite(cz) && radius > 0.0f && !h.prevRoutes.empty()) {
        const float minX = cx - radius, maxX = cx + radius;
        const float minZ = cz - radius, maxZ = cz + radius;
        h.prevRoutes.erase(
            std::remove_if(h.prevRoutes.begin(), h.prevRoutes.end(),
                [&](const RuntimeHostState::PrevRouteEntry &e) {
                    return e.maxX >= minX && e.minX <= maxX && e.maxZ >= minZ && e.minZ <= maxZ;
                }),
            h.prevRoutes.end());
    }
    VisualRouteWork().InvalidateRegion(cx, cz, radius);
    if (terrainChanged) {
        OverlayTerrainCells().InvalidateRegion(cx, cz, radius);
        OverlayRibbonCache().InvalidateRegion(cx, cz, radius);
    }
}

void PublishOverlayState(const WaypointPlanner &planner, int localTeam) {
    vrv::perf::AttrScope prepScope(vrv::perf::AttrBucket::RenderPrep);
    const std::uint64_t pubBeginUs = vrv::motion::Trace::Now();
    RuntimeHostState &h = Host();
    const int world = GetCurWorld();
    if (world != h.routeWorld) {
        // A mission load or world rebuild replaces the navigation mesh the
        // cached routes were built against.
        h.routeWorld = world;
        ++h.routeGeneration;
    }
    VisualRoutes &routes = VisualRouteWork();
    routes.BeginPublish();

    h.overlayTeam  = localTeam;
    h.formationPlaces.clear();
    h.orderCues.clear();
    const PathLook look = ReadPathLook();
    const vrv::radarroutes::Settings rset = ReadRadarSettings();
    const bool showDirectPaths = QueryPref("formation.paths", 1.0f) > 0.5f;
    const bool showQueuePaths = QueryPref("sat.qpath", 1.0f) > 0.5f && look.queuedPaths != 0;
    const bool inSat = IsSatelliteActive();
    const RouteDemand demand{ look, rset, showDirectPaths, showQueuePaths, inSat };

    // Snapshot native selection once so per-route consumer checks stay O(selCount)
    // without re-reading engine selection tables for every unit on the map.
    int selHandles[255] = {};
    int selCount = 0;
    if (h.image) {
        const int rawCount = *reinterpret_cast<const int *>(h.image + kRvaSelectedCount);
        const int limit = rawCount < 0 ? 0 : (rawCount > 255 ? 255 : rawCount);
        const int *arr = reinterpret_cast<const int *>(h.image + kRvaSelectedUnits);
        for (int i = 0; i < limit; ++i) {
            if (arr[i]) selHandles[selCount++] = arr[i];
        }
    }
    const auto isUnitSelected = [&](Handle unit) -> bool {
        if (!unit) return false;
        if (IsSelected(unit)) return true;
        for (int i = 0; i < selCount; ++i) {
            if (selHandles[i] == unit) return true;
        }
        return false;
    };

    // Retain previously published valid A* routes for this nav generation so a
    // moving unit crossing an 8 m grid cell or hitting a budget/transient miss
    // never flashes a straight line through obstacles while its refresh runs.
    if (h.prevRoutesGen != h.routeGeneration) {
        h.prevRoutes.clear();
        h.prevRoutesGen = h.routeGeneration;
    } else {
        for (int i = 0; i < h.overlayCount; ++i) {
            const OverlayUnitPath &oldUp = h.overlayPaths[i];
            if (!oldUp.unit) continue;
            for (int k = 0; k < oldUp.count; ++k) {
                const OverlayUnitPath::Route &r = oldUp.routes[k];
                if (r.count < 2 || r.straight) continue;
                const WaypointNode &wp = oldUp.nodes[k];
                float gx = wp.pos.x, gz = wp.pos.z;
                if (wp.target != 0 && IsAround(wp.target)) {
                    const Vector tp = GetPosition(wp.target);
                    gx = tp.x; gz = tp.z;
                }
                if (!std::isfinite(gx) || !std::isfinite(gz)) continue;
                float mnX = gx, mxX = gx, mnZ = gz, mxZ = gz;
                for (int j = 0; j < r.count; ++j) {
                    mnX = (std::min)(mnX, r.points[j].x);
                    mxX = (std::max)(mxX, r.points[j].x);
                    mnZ = (std::min)(mnZ, r.points[j].z);
                    mxZ = (std::max)(mxZ, r.points[j].z);
                }
                bool updated = false;
                for (auto &pe : h.prevRoutes) {
                    if (pe.unit == oldUp.unit && pe.leg == static_cast<std::uint8_t>(k) && pe.kind == oldUp.kind) {
                        pe.goalX = gx; pe.goalZ = gz;
                        pe.minX = mnX; pe.minZ = mnZ; pe.maxX = mxX; pe.maxZ = mxZ;
                        pe.route = r;
                        updated = true;
                        break;
                    }
                }
                if (!updated) {
                    if (h.prevRoutes.size() >= 256u) {
                        h.prevRoutes.erase(h.prevRoutes.begin());
                    }
                    h.prevRoutes.push_back({ oldUp.unit, static_cast<std::uint8_t>(k), oldUp.kind,
                                             gx, gz, mnX, mnZ, mxX, mxZ, r });
                }
            }
        }
    }

    h.overlayCount = 0;
    static thread_local std::vector<Handle> poolScavengers;
    poolScavengers.clear();
    for(const auto& pool : h.poolOrders) {
        if(!pool.scavenger || !pool.pool || !IsAlive2(pool.scavenger) || !IsAround(pool.pool)) continue;
        if(look.poolRing) h.orderCues.push_back({pool.scavenger, pool.pool, OrderCue::Pool, UNIT_SCAVENGER, {}});
        if(look.scavRing) h.orderCues.push_back({pool.scavenger, pool.scavenger, OrderCue::Scavenger, UNIT_SCAVENGER, {}});
        poolScavengers.push_back(pool.scavenger);
    }
    const auto isPoolScav = [](Handle unit) -> bool {
        return std::find(poolScavengers.begin(), poolScavengers.end(), unit) != poolScavengers.end();
    };

    struct PendingBackfill {
        int                       slot = 0;
        Handle                    unit = 0;
        std::uint8_t              leg  = 0;
        OverlayUnitPath::PathKind kind = OverlayUnitPath::PathNormal;
        Vec3                      from{};
        Vec3                      goal{};
    };
    static thread_local std::vector<PendingBackfill> pendingBackfill;
    pendingBackfill.clear();

    int outIdx = 0;
    const auto sampleRoute = [&](Handle unit, std::uint8_t leg, RouteScheduler::RequestKind reqKind,
                                 bool needRoute, Vec3 from, Vec3 goal, OverlayUnitPath::Route& route) {
        route.count = 0;
        route.straight = false;
        if(!needRoute) { route.straight = true; return; }
        if(!std::isfinite(from.x) || !std::isfinite(from.z) || !std::isfinite(goal.x) || !std::isfinite(goal.z))
            return;
        RouteSamples samples;
        if(routes.GetForConsumer(unit, leg, reqKind, from, goal, samples) &&
           samples.count >= 2 && samples.count <= kOverlayRoutePoints) {
            route.count = static_cast<unsigned char>(samples.count);
            std::copy_n(samples.points, samples.count, route.points);
        } else {
            route.straight = true;
            if (outIdx > 0) {
                const int slotIdx = outIdx - 1;
                pendingBackfill.push_back({ slotIdx, unit, leg, h.overlayPaths[slotIdx].kind, from, goal });
            }
        }
    };

    const int n    = planner.TrackedUnitCount();
    for (int i = 0; i < n; ++i) {
        const UnitQueue *q = planner.TrackedSlot(i);
        if (!q || q->unit == 0 || q->count <= 0 || q->team != localTeam || !IsAround(q->unit)) continue;
        char qcls[64] = {};
        GetObjInfo(q->unit, Get_GOClass, qcls);
        const bool isTurret = (_stricmp(qcls, "CLASS_TURRETTANK") == 0);
        if(!look.Wants(q->role, isTurret)) continue;
        const bool formationLeg = IsFormationLeg(q->nodes[0].kind);
        if(formationLeg) h.formationPlaces.push_back({q->unit, q->nodes[0].pos});
        const bool direct = formationLeg || (q->nodes[0].kind == WP_ATTACK && q->nodes[0].target != 0);
        if(outIdx >= RuntimeHostState::kMaxOverlayPaths || (direct ? !showDirectPaths : !showQueuePaths)) continue;
        OverlayUnitPath &dst = h.overlayPaths[outIdx++];
        dst.unit     = q->unit;
        dst.role     = q->role;
        dst.isTurret = isTurret;
        dst.direct   = direct;
        dst.kind     = OverlayUnitPath::PathNormal;
        dst.count    = q->count > 16 ? 16 : q->count;
        const bool firstAttack = (q->engagedTarget != 0) || (q->nodes[0].kind == WP_ATTACK);
        const bool selected = isUnitSelected(q->unit);
        const bool needRoute = demand.Draws(dst.kind, dst.role, dst.isTurret, dst.direct, firstAttack, selected);
        const Vector unit = GetPosition(q->unit);
        Vec3 from = { unit.x, unit.y, unit.z };
        for (int k = 0; k < dst.count; ++k) {
            dst.nodes[k]  = q->nodes[k];
            dst.routes[k].count = 0;
            if(k == 0 && q->engagedTarget != 0)
                dst.nodes[k] = {WP_ATTACK, q->engagedTarget, {}};
            const auto& leg = dst.nodes[k];
            if(leg.kind == WP_FOLLOW || (leg.kind == WP_ATTACK && dst.role == UNIT_SCAVENGER)) {
                dst.count = k;
                break;
            }
            Vec3 goal = leg.pos;
            if (leg.target != 0) {
                if(!IsAround(leg.target) || (leg.kind == WP_ATTACK && !IsVisibleTo(leg.target, localTeam))) {
                    dst.count = k;
                    break;
                }
                const Vector target = GetPosition(leg.target);
                goal = { target.x, target.y, target.z };
            }
            sampleRoute(q->unit, static_cast<std::uint8_t>(k), RouteScheduler::kReqNormal,
                        needRoute, from, goal, dst.routes[k]);
            from = goal;
        }
        if(!dst.count) --outIdx;
    }

    // Wave 2 (presentation-only): unified single-pass object classification
    // covering both construction rigs and general units without double-scanning.
    const std::vector<Handle> allObjs = AllObjects();
    static const unsigned char *const liveExePtr =
        reinterpret_cast<const unsigned char *>(GetModuleHandleW(nullptr));
    const bool liveImage = h.image && h.image == liveExePtr;
    const auto fastRead = [&](const void *ptr, size_t bytes) -> bool {
        if (!ptr || reinterpret_cast<std::uintptr_t>(ptr) < 0x10000u) return false;
        return liveImage ? true : vrv::messages::Readable(ptr, bytes);
    };
    const auto readClassRadius = [&](const unsigned char *objCls) -> float {
        if (!fastRead(objCls, 0x7e4u)) return 0.0f;
        const float r0 = *reinterpret_cast<const float *>(objCls + 0x7e0u);
        const float r1 = *reinterpret_cast<const float *>(objCls + 0x11cu);
        float r = 0.0f;
        if (std::isfinite(r0) && r0 > r && r0 < 500.0f) r = r0;
        if (std::isfinite(r1) && r1 > r && r1 < 500.0f) r = r1;
        return r;
    };
    const auto readRigBuildSite = [&](Handle rigHandle, bool tracked, Vector &outSite, float &outBuildRadius) -> bool {
        if (!liveImage) return false;
        using GetObjFn = unsigned char *(__fastcall *)(int);
        unsigned char *obj = reinterpret_cast<GetObjFn>(h.image + kRvaGetObjectBySeqNo)(rigHandle);
        const size_t needBytes = tracked ? 0xa70u : 0x9a0u;
        if (!fastRead(obj, needBytes)) return false;
        const size_t clsOff = tracked ? 0xa04u : 0x934u;
        const size_t posOff = tracked ? 0xa60u : 0x990u;
        const auto *buildClass = *reinterpret_cast<const unsigned char *const *>(obj + clsOff);
        if (!buildClass || reinterpret_cast<std::uintptr_t>(buildClass) < 0x10000u) return false;
        const float *pos = reinterpret_cast<const float *>(obj + posOff);
        if (!std::isfinite(pos[0]) || !std::isfinite(pos[2])) return false;
        if (std::abs(pos[0]) < 0.01f && std::abs(pos[2]) < 0.01f) return false;
        outSite = { pos[0], std::isfinite(pos[1]) ? pos[1] : TerrainFindFloor(pos[0], pos[2]), pos[2] };
        const float bRad = readClassRadius(buildClass);
        const auto *rigClass = *reinterpret_cast<const unsigned char *const *>(obj + 0x478u);
        const float rRad = tracked ? readClassRadius(rigClass) : 10.0f;
        if (bRad > 1.0f) outBuildRadius = bRad + (rRad > 1.0f ? rRad : 10.0f);
        return true;
    };
    const auto readTargetBuildRadius = [&](Handle rigHandle, Handle tgtHandle, bool tracked) -> float {
        if (!liveImage || !tgtHandle) return 0.0f;
        using GetObjFn = unsigned char *(__fastcall *)(int);
        unsigned char *tgt = reinterpret_cast<GetObjFn>(h.image + kRvaGetObjectBySeqNo)(tgtHandle);
        if (!fastRead(tgt, 0x47cu)) return 0.0f;
        const auto *tgtClass = *reinterpret_cast<const unsigned char *const *>(tgt + 0x478u);
        const float bRad = readClassRadius(tgtClass);
        if (bRad <= 1.0f) return 0.0f;
        float pad = 10.0f;
        if (tracked) {
            unsigned char *rig = reinterpret_cast<GetObjFn>(h.image + kRvaGetObjectBySeqNo)(rigHandle);
            if (fastRead(rig, 0x47cu)) {
                const float rRad = readClassRadius(*reinterpret_cast<const unsigned char *const *>(rig + 0x478u));
                if (rRad > 1.0f) pad = rRad;
            }
        }
        return bRad + pad;
    };

    const bool buildersEnabled = look.builders && (look.buildPaths || look.buildRing);
    for(Handle unit : allObjs) {
        if(!IsAround(unit) || !IsAlive2(unit) || !IsCraftButNotPerson(unit) || IsPlayer(unit)) continue;
        const int team = GetTeamNum(unit);
        if(team <= 0 || (team != localTeam && !IsTeamAllied(team, localTeam))) continue;
        char cls[64] = {};
        GetObjInfo(unit, Get_GOClass, cls);
        const auto command = GetCurrentCommand(unit);
        const auto target = GetCurrentWho(unit);

        // Construction rig build/upgrade path & ring (scheduled approach + route).
        bool handledAsBuildRig = false;
        if(buildersEnabled && team == localTeam &&
           (_stricmp(cls, "CLASS_CONSTRUCTIONRIG") == 0 || _stricmp(cls, "CLASS_CONSTRUCTIONRIGT") == 0)) {
            const bool trackedRig = (_stricmp(cls, "CLASS_CONSTRUCTIONRIGT") == 0);
            Vector rigSite{0.0f, 0.0f, 0.0f};
            float buildRadius = 22.0f;
            const bool hasRigSite = readRigBuildSite(unit, trackedRig, rigSite, buildRadius);
            const bool rigBuilding = (command == CMD_BUILD || command == CMD_DROPOFF || command == CMD_UPGRADE ||
               command == CMD_DEPLOY);
            if((rigBuilding || (command == CMD_GO && hasRigSite)) &&
               (target ? IsAround(target) : command != CMD_UPGRADE)) {
                if (target) {
                    const float tgtRad = readTargetBuildRadius(unit, target, trackedRig);
                    if (tgtRad > 4.0f) buildRadius = tgtRad;
                }
                Vector to = target ? GetPosition(target)
                          : (hasRigSite ? rigSite : GetCurrentCommandWhere(unit));
                const Vector from = GetPosition(unit);
                if(std::isfinite(to.x) && std::isfinite(to.z) &&
                   (std::abs(to.x - from.x) >= 0.5f || std::abs(to.z - from.z) >= 0.5f)) {
                    handledAsBuildRig = true;
                    if(look.buildRing)
                        h.orderCues.push_back({unit, target, OrderCue::Build, UNIT_UTILITY, {to.x, to.y, to.z}});
                    if(look.buildPaths && showDirectPaths && outIdx < RuntimeHostState::kMaxOverlayPaths) {
                        auto& dst = h.overlayPaths[outIdx++];
                        dst.unit = unit; dst.role = UNIT_UTILITY; dst.isTurret = false; dst.direct = true; dst.kind = OverlayUnitPath::PathBuild; dst.count = 1;
                        dst.nodes[0] = {WP_MOVE, target, {to.x, to.y, to.z}};
                        const bool selected = isUnitSelected(unit);
                        const bool needBuildRoute = demand.Draws(OverlayUnitPath::PathBuild, UNIT_UTILITY, false, true, false, selected);
                        Vec3 routeGoal{to.x, to.y, to.z};
                        if (liveImage && needBuildRoute) {
                            float nearX = to.x, nearZ = to.z;
                            if (routes.GetBuildApproach(unit, {from.x, from.y, from.z}, {to.x, to.y, to.z},
                                                        buildRadius, liveImage, nearX, nearZ)) {
                                routeGoal = { nearX, to.y, nearZ };
                            }
                        }
                        sampleRoute(unit, 0, RouteScheduler::kReqBuildRoute,
                                    needBuildRoute, {from.x, from.y, from.z}, routeGoal, dst.routes[0]);
                    }
                }
            }
        }

        const UnitRole role = RoleForClass(cls);
        const bool isTurret = (_stricmp(cls, "CLASS_TURRETTANK") == 0);
        if(target && IsAround(target)) {
            if(command == CMD_ATTACK && IsVisibleTo(target, localTeam)) h.orderCues.push_back({unit, target, OrderCue::Attack, role, {}, isTurret});
            if(command == CMD_FOLLOW && team == localTeam) h.orderCues.push_back({unit, target, OrderCue::Follow, role, {}, isTurret});
        }
        if(handledAsBuildRig || !showDirectPaths || outIdx >= RuntimeHostState::kMaxOverlayPaths ||
           team != localTeam || planner.HasActiveQueue(unit) || isPoolScav(unit)) continue;
        if(!look.Wants(role, isTurret)) continue;
        if(command == CMD_FORMATION && target && IsAround(target) && look.movePaths) {
            Handle leader = target;
            for(int hop = 0; hop < 4 && leader && IsAround(leader) && GetCurrentCommand(leader) == CMD_FORMATION; ++hop) {
                const Handle next = GetCurrentWho(leader);
                if(!next || next == leader || next == unit) break;
                leader = next;
            }
            Vector g{0.0f, 0.0f, 0.0f};
            Handle goalTarget = 0;
            bool hasGoal = false;
            if(leader && IsAround(leader)) {
                if(const UnitQueue *lq = planner.Find(leader); lq && lq->count > 0 &&
                   (lq->nodes[0].kind == WP_MOVE || IsFormationLeg(lq->nodes[0].kind))) {
                    const auto &tail = lq->nodes[lq->count - 1];
                    if(tail.target != 0 && IsAround(tail.target)) {
                        g = GetPosition(tail.target);
                        goalTarget = tail.target;
                        hasGoal = true;
                    } else if(tail.target == 0) {
                        g = { tail.pos.x, tail.pos.y, tail.pos.z };
                        hasGoal = true;
                    }
                } else if(GetCurrentCommand(leader) == CMD_GO) {
                    const Handle lWho = GetCurrentWho(leader);
                    g = lWho && IsAround(lWho) ? GetPosition(lWho) : GetCurrentCommandWhere(leader);
                    goalTarget = (lWho && IsAround(lWho)) ? lWho : 0;
                    hasGoal = true;
                }
            }
            if(hasGoal && std::isfinite(g.x) && std::isfinite(g.z)) {
                const Vector p = GetPosition(unit);
                if(std::abs(g.x - p.x) >= 0.5f || std::abs(g.z - p.z) >= 0.5f) {
                    auto& dst = h.overlayPaths[outIdx++];
                    dst.unit = unit;
                    dst.count = 1;
                    dst.role = role;
                    dst.isTurret = isTurret;
                    dst.direct = true;
                    dst.kind = OverlayUnitPath::PathNormal;
                    dst.nodes[0] = {WP_MOVE, goalTarget, {g.x, g.y, g.z}};
                    const bool needRoute = demand.Draws(dst.kind, dst.role, dst.isTurret, true, false, isUnitSelected(unit));
                    sampleRoute(unit, 0, RouteScheduler::kReqNormal, needRoute, {p.x, p.y, p.z}, {g.x, g.y, g.z}, dst.routes[0]);
                }
            }
            continue;
        }
        if(command != CMD_GO && command != CMD_ATTACK) continue;
        const bool attack = command == CMD_ATTACK;
        if(attack ? !look.attackPaths : !look.movePaths) continue;
        if(attack && (!target || !IsAlive2(target) || !IsVisibleTo(target, localTeam))) continue;
        const Vector p = GetPosition(unit);
        const Vector g = target && IsAround(target) ? GetPosition(target) : GetCurrentCommandWhere(unit);
        auto& dst = h.overlayPaths[outIdx++];
        dst.unit = unit;
        dst.count = 1;
        dst.role = role;
        dst.isTurret = isTurret;
        dst.direct = true;
        dst.kind = OverlayUnitPath::PathNormal;
        dst.nodes[0] = {attack ? WP_ATTACK : WP_MOVE, target, {g.x, g.y, g.z}};
        const bool needRoute = demand.Draws(dst.kind, dst.role, dst.isTurret, true, attack, isUnitSelected(unit));
        sampleRoute(unit, 0, RouteScheduler::kReqNormal, needRoute, {p.x, p.y, p.z}, {g.x, g.y, g.z}, dst.routes[0]);
    }
    if(look.poolPaths && look.scav && showDirectPaths) {
        for(const auto& pool : h.poolOrders) {
            if(outIdx >= RuntimeHostState::kMaxOverlayPaths) break;
            const Handle scav = pool.scavenger, poolUnit = pool.pool;
            if(!scav || !poolUnit || !IsAround(scav) || !IsAlive2(scav) || !IsAround(poolUnit)) continue;
            const int team = GetTeamNum(scav);
            if(team != localTeam && (!look.allies || !IsTeamAllied(team, localTeam))) continue;
            const Vector from = GetPosition(scav), to = GetPosition(poolUnit);
            auto& dst = h.overlayPaths[outIdx++];
            dst.unit = scav; dst.role = UNIT_SCAVENGER; dst.isTurret = false; dst.direct = true; dst.kind = OverlayUnitPath::PathPool; dst.count = 1;
            dst.nodes[0] = {WP_MOVE, 0, {to.x, to.y, to.z}};
            const bool selected = (team == localTeam) && isUnitSelected(scav);
            const bool needPoolRoute = demand.Draws(OverlayUnitPath::PathPool, UNIT_SCAVENGER, false, true, false, selected);
            sampleRoute(scav, 0, RouteScheduler::kReqPool, needPoolRoute, {from.x, from.y, from.z}, {to.x, to.y, to.z}, dst.routes[0]);
        }
    }
    routes.Flush();

    // Same-tick backfill: apply routes Flush() just computed immediately, and if
    // a moving unit's refresh was deferred by budget/circuit or hit a transient
    // unnavigable cell, preserve its previous valid A* route for the same goal
    // rather than flashing a straight line through obstacles.
    for (const auto &pb : pendingBackfill) {
        if (pb.slot < 0 || pb.slot >= outIdx) continue;
        OverlayUnitPath &dst = h.overlayPaths[pb.slot];
        if (dst.unit != pb.unit || dst.kind != pb.kind || pb.leg >= dst.count) continue;
        OverlayUnitPath::Route &route = dst.routes[pb.leg];
        RouteSamples samples;
        if (routes.LookupCached(pb.from, pb.goal, samples) &&
            samples.count >= 2 && samples.count <= kOverlayRoutePoints) {
            route.count = static_cast<unsigned char>(samples.count);
            std::copy_n(samples.points, samples.count, route.points);
            route.straight = false;
            continue;
        }
        for (const auto &pe : h.prevRoutes) {
            if (pe.unit == pb.unit && pe.leg == pb.leg && pe.kind == pb.kind) {
                const float dgx = pe.goalX - pb.goal.x;
                const float dgz = pe.goalZ - pb.goal.z;
                if (dgx * dgx + dgz * dgz <= 256.0f && pe.route.count >= 2) {
                    route = pe.route;
                    route.straight = false;
                }
                break;
            }
        }
    }
    h.overlayCount = outIdx;

    const std::uint64_t pubEndUs = vrv::motion::Trace::Now();
    const std::uint64_t pubDurUs = pubEndUs >= pubBeginUs ? pubEndUs - pubBeginUs : 0;
    routes.scheduler.metrics.publishTotal.Add(pubDurUs);
    routes.scheduler.metrics.publishPct.Add(pubDurUs);
}

void PublishPoolOrders(const PoolOrderCue *pools, int count) {
    Host().poolOrders.assign(pools, pools + count);
}

SelectionController &Groups() {
    return Host().selection;
}

void NotifyUnitRemoved(int handle) {
    RuntimeHostState &h = Host();
    h.selection.PurgeHandle(handle);
    if (handle != 0 && !h.prevRoutes.empty()) {
        h.prevRoutes.erase(
            std::remove_if(h.prevRoutes.begin(), h.prevRoutes.end(),
                [handle](const RuntimeHostState::PrevRouteEntry &e) { return e.unit == handle; }),
            h.prevRoutes.end());
    }
    VisualRouteWork().CancelUnit(handle);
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
