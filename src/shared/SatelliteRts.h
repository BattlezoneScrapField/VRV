#pragma once
// Modern RTS Satellite View core state machines (T-536 / Wave A).
// Pure C++17 header: intentionally free of <windows.h> and <ScriptUtils.h> so
// mission TUs avoid the 3-arg Win32 RGB() vs 4-arg ScriptUtils RGB() collision
// and standalone unit tests compile in both Debug (/Od) and Release (/O2).

#include <cmath>
#include <cstdint>
#include <cstring>
#include <algorithm>
#include <vector>
#include "SatelliteViewSettings.h"

namespace vrv { namespace satrts {

enum Profile : int {
    PROFILE_CLASSIC = 0, // Stock BZCC Satellite behavior + Shift-queue support
    PROFILE_WASD    = 1, // Modern RTS WASD camera + Q/E/F/X/Z/G/T grid (default)
    PROFILE_EDGE    = 2  // Modern RTS Cursor-Edge + Mouse-Drag camera
};

enum GridMode : int {
    GRID_AUTO   = 0, // QEFXZG grid in WASD profile; stock keys otherwise
    GRID_QEFXZG = 1, // Force QEFXZG grid in Modern profiles
    GRID_STOCK  = 2  // Disable QEFXZG grid
};

enum EdgeMode : int {
    EDGE_AUTO = 0, // Multi-pixel proportional edge scroll in WASD & Edge profiles
    EDGE_OFF  = 1, // Disable edge scrolling completely (suppresses stock 1px border too)
    EDGE_ON   = 2  // Enable multi-pixel proportional edge scrolling
};

enum DragButton : int {
    DRAG_OFF  = 0,
    DRAG_RMB  = 1,
    DRAG_MMB  = 2,
    DRAG_BOTH = 3
};

enum RecenterMode : int {
    RECENTER_DBLTAP     = 0, // Double-tap group 1..0 + Home / Ctrl+C / Ctrl+R
    RECENTER_HOME_SPACE = 1, // Space (when command menu closed) + Double-tap + Home
    RECENTER_OFF        = 2  // Disable double-tap group recenter (explicit Home/Ctrl+C stays)
};

enum ConflictBits : std::uint32_t {
    CONFLICT_NONE                    = 0u,
    CONFLICT_CLASSIC_OVERRIDES_MUTED = 1u << 0,
    CONFLICT_RMB_SHARED_THRESHOLD    = 1u << 1,
    CONFLICT_SPACE_MENU_PRIORITY     = 1u << 2,
    CONFLICT_CLAMPED_OUT_OF_RANGE    = 1u << 3
};

struct Settings : ViewSettings {
    int viewStamp = 0, viewCommand = VIEW_EDIT_NONE; // transient editor intent, never a saved view value
    int profile      = PROFILE_WASD;
    int grid         = GRID_AUTO;
    int edge         = EDGE_AUTO;
    int drag         = DRAG_BOTH;
    int invDrag      = 0;
    int recenter     = RECENTER_DBLTAP;
    int queuePath    = 1;
    int panSpeedPct  = 100; // 25..300
    int accelPct     = 100; // 0..200
    int edgePx       = 24;  // 2..96
    int dragSensPct  = 100; // 25..300
    int dragStartPx  = 6;   // 2..32
    int zoomSpeedPct = 100; // 25..300
    int smoothPct    = 80;  // 0..200 (0 = instant, 80 = crisp RTS glide, 200 = heavy glide)
    // Satellite-only atmosphere: its own fog switch and a daylight range.
    // T-643: fog off and 1000 m by default, so the whole battle is visible.
    int fog          = 0;   // 0 removes fog; 1 keeps the map's fog
    int fogDistance  = 1000; // 700..2000 m visible with no fog
    // T-645: the minimap turned with the camera keeps the engine's black frame,
    // turned with it (the owner: keep it by default); 0 the map alone.
    int mapFrame     = 1;
    int EffectiveSmoothPct() const { return smoothOn ? smoothPct : 0; }
    int EffectiveAngleSmoothPct() const { return smoothOn ? angleSmoothPct : 0; }

    bool IsModern() const { return profile == PROFILE_WASD || profile == PROFILE_EDGE; }
    // Both modern profiles pan with W/A/S/D: Edge is WASD plus cursor-edge
    // scrolling, so the keys never fall through to the craft on the ground.
    bool EffectiveWasd() const { return IsModern(); }
    bool EffectiveGrid() const {
        if (!IsModern()) return false;
        if (grid == GRID_STOCK) return false;
        if (grid == GRID_QEFXZG) return true;
        return profile == PROFILE_WASD;
    }
    bool EffectiveEdge() const {
        if (edge == EDGE_OFF) return false;
        if (edge == EDGE_ON) return true;
        return IsModern();
    }
    // Classic may explicitly enable proportional edges while its keyboard,
    // mouse-drag and zoom controls retain native ownership.
    bool EffectiveCameraPan() const { return IsModern() || EffectiveEdge(); }
    bool SuppressStock1PxEdge() const {
        return edge == EDGE_OFF || EffectiveEdge();
    }
    bool EffectiveDragRmb() const {
        if (profile == PROFILE_CLASSIC && drag == DRAG_OFF) return false;
        if (profile == PROFILE_CLASSIC) return false;
        return drag == DRAG_RMB || drag == DRAG_BOTH;
    }
    bool EffectiveDragMmb() const {
        if (profile == PROFILE_CLASSIC) return false;
        return drag == DRAG_MMB || drag == DRAG_BOTH;
    }
    bool EffectiveDoubleTapRecenter() const {
        return IsModern() && recenter != RECENTER_OFF;
    }
    bool EffectiveSpaceRecenter() const {
        return IsModern() && recenter == RECENTER_HOME_SPACE;
    }
};

inline int ClampInt(int v, int lo, int hi, bool *clamped = nullptr) {
    if (v < lo) { if (clamped) *clamped = true; return lo; }
    if (v > hi) { if (clamped) *clamped = true; return hi; }
    return v;
}

inline float ClampFloat(float v, float lo, float hi) {
    return v < lo ? lo : (v > hi ? hi : v);
}

inline Settings SanitizeSettings(const Settings &raw, std::uint32_t *outConflicts = nullptr) {
    bool clamped = false;
    Settings s = raw;
    s.profile      = ClampInt(s.profile, PROFILE_CLASSIC, PROFILE_EDGE, &clamped);
    s.grid         = ClampInt(s.grid, GRID_AUTO, GRID_STOCK, &clamped);
    s.edge         = ClampInt(s.edge, EDGE_AUTO, EDGE_ON, &clamped);
    s.drag         = ClampInt(s.drag, DRAG_OFF, DRAG_BOTH, &clamped);
    s.invDrag      = ClampInt(s.invDrag, 0, 1, &clamped);
    s.recenter     = ClampInt(s.recenter, RECENTER_DBLTAP, RECENTER_OFF, &clamped);
    s.queuePath    = ClampInt(s.queuePath, 0, 1, &clamped);
    s.panSpeedPct  = ClampInt(s.panSpeedPct, 25, 300, &clamped);
    s.accelPct     = ClampInt(s.accelPct, 0, 200, &clamped);
    s.edgePx       = ClampInt(s.edgePx, 2, 96, &clamped);
    s.dragSensPct  = ClampInt(s.dragSensPct, 25, 300, &clamped);
    s.dragStartPx  = ClampInt(s.dragStartPx, 2, 32, &clamped);
    s.zoomSpeedPct = ClampInt(s.zoomSpeedPct, 25, 300, &clamped);
    s.smoothPct    = ClampInt(s.smoothPct, 0, 200, &clamped);
    s.fog          = ClampInt(s.fog, 0, 1, &clamped);
    s.fogDistance  = ClampInt(s.fogDistance, 700, 2000, &clamped);
    s.mapFrame     = ClampInt(s.mapFrame, 0, 1, &clamped);
    static_cast<ViewSettings &>(s) = NormalizeView(s, &clamped);

    std::uint32_t conflicts = CONFLICT_NONE;
    if (clamped) conflicts |= CONFLICT_CLAMPED_OUT_OF_RANGE;
    if (s.profile == PROFILE_CLASSIC && (s.grid == GRID_QEFXZG || s.drag != DRAG_OFF))
        conflicts |= CONFLICT_CLASSIC_OVERRIDES_MUTED;
    if (s.EffectiveDragRmb())
        conflicts |= CONFLICT_RMB_SHARED_THRESHOLD;
    if (s.EffectiveSpaceRecenter())
        conflicts |= CONFLICT_SPACE_MENU_PRIORITY;
    if (outConflicts) *outConflicts = conflicts;
    return s;
}

// How far the Satellite camera draws (T-676). The game's view stops at 500 m, its
// ODF's farPlane, so a base 500 m from a tilted or raised camera simply is not
// drawn: the whole map from anywhere over it, past the height the camera can have.
inline float SatelliteFarPlane(float mapWidth, float mapDepth) {
    const float diagonal = sqrtf(mapWidth * mapWidth + mapDepth * mapDepth) + 2000.0f;
    return diagonal < 3000.0f ? 3000.0f : (diagonal > 20000.0f ? 20000.0f : diagonal);
}

inline Settings WithViewPreset(Settings s, int preset) {
    static_cast<ViewSettings &>(s) = WithViewPreset(static_cast<ViewSettings>(s), preset);
    return SanitizeSettings(s);
}

// ============================================================================
// A.2: Explicit Input Ownership & Transition Latch
// ============================================================================

enum InputOwner : int {
    OWNER_UNFOCUSED   = 0,
    OWNER_MODAL_MENU  = 1,
    OWNER_EDITOR      = 2,
    OWNER_TEXT_INPUT  = 3,
    OWNER_SATELLITE   = 4,
    OWNER_FPS_VEHICLE = 5,
    OWNER_FPS_PILOT   = 6
};

struct ContextSnapshot {
    bool windowFocused    = true;
    bool modalMenuOpen    = false; // Esc shell / Options / Ctrl+. HudTuner
    bool editorActive     = false; // Map / object editor active
    bool textInputActive  = false; // Chat box or Satellite NavEdit box
    bool satelliteView    = false; // ViewMode[curWorld] == 4
    bool playerIsPilot    = false; // Local player craft is CLASS_PERSON
    bool commandPanelOpen = false; // CommandPanel / FactoryPanel owns 1..0 & Space
};

inline bool IsFpsOwner(InputOwner owner) {
    return owner == OWNER_FPS_VEHICLE || owner == OWNER_FPS_PILOT;
}

inline InputOwner ResolveInputOwner(const ContextSnapshot &ctx) {
    if (!ctx.windowFocused)   return OWNER_UNFOCUSED;
    if (ctx.modalMenuOpen)    return OWNER_MODAL_MENU;
    if (ctx.editorActive)     return OWNER_EDITOR;
    if (ctx.textInputActive)  return OWNER_TEXT_INPUT;
    if (ctx.satelliteView)    return OWNER_SATELLITE;
    return ctx.playerIsPilot ? OWNER_FPS_PILOT : OWNER_FPS_VEHICLE;
}

// A logout request belongs to one visit to Satellite. Leaving normally must
// retire it before a later visit, even when no world-0 turn ran in between.
struct SatelliteExitState {
    bool pending = false;
    bool nativeFrameDue = false;
    double requestedAt = 0;
    void Reset() { pending = nativeFrameDue = false; requestedAt = 0; }
    void Observe(bool satellite) { if (!satellite) Reset(); }
    void Request(bool satellite, double now, bool nativeSession = false) {
        if (!satellite || pending || !std::isfinite(now)) return;
        pending = true; requestedAt = now; nativeFrameDue = nativeSession;
    }
    bool Take(bool satellite, double now) {
        if (!satellite || !std::isfinite(now) || now < requestedAt) { Reset(); return false; }
        if (!pending) return false;
        if (nativeFrameDue) { nativeFrameDue = false; return false; }
        Reset(); return true;
    }
};

// Keep physical edges separate from the camera latch. Sampling a key while
// unfocused/modal still records it as held, so returning to FPS cannot turn
// that held key into a fresh command.
struct FpsKey4Edge {
    bool held = false;
    void Reset() { held = false; }
    bool Sample(bool down, InputOwner owner, bool modified) {
        const bool pressed = down && !held;
        held = down;
        return pressed && !modified && (owner == OWNER_FPS_VEHICLE || owner == OWNER_FPS_PILOT);
    }
};

enum KeyMask : std::uint32_t {
    KM_NONE      = 0u,
    KM_W         = 1u << 0,
    KM_A         = 1u << 1,
    KM_S         = 1u << 2,
    KM_D         = 1u << 3,
    KM_WASD      = KM_W | KM_A | KM_S | KM_D,
    KM_Q         = 1u << 4,
    KM_E         = 1u << 5,
    KM_F         = 1u << 6,
    KM_X         = 1u << 7,
    KM_Z         = 1u << 8,
    KM_G         = 1u << 9,
    KM_T         = 1u << 10,
    KM_BACKSPACE = 1u << 11,
    KM_HOME      = 1u << 12,
    KM_SPACE     = 1u << 13,
    KM_LMB       = 1u << 14,
    KM_RMB       = 1u << 15,
    KM_MMB       = 1u << 16,
    KM_DIGIT1    = 1u << 17,
    KM_DIGIT2    = 1u << 18,
    KM_DIGIT3    = 1u << 19,
    KM_DIGIT4    = 1u << 20,
    KM_DIGIT5    = 1u << 21,
    KM_DIGIT6    = 1u << 22,
    KM_DIGIT7    = 1u << 23,
    KM_DIGIT8    = 1u << 24,
    KM_DIGIT9    = 1u << 25,
    KM_DIGIT0    = 1u << 26
};

inline std::uint32_t DigitKeyBit(int digit) {
    if (digit == 0) return KM_DIGIT0;
    if (digit >= 1 && digit <= 9) return KM_DIGIT1 << (digit - 1);
    return KM_NONE;
}

class TransitionLatch {
    InputOwner    lastOwner_   = OWNER_UNFOCUSED;
    bool          initialized_ = false;
    std::uint32_t latched_     = KM_NONE;
    std::uint32_t prevClean_   = KM_NONE;
public:
    void Reset() {
        lastOwner_   = OWNER_UNFOCUSED;
        initialized_ = false;
        latched_     = KM_NONE;
        prevClean_   = KM_NONE;
    }

    // The pre-PlayerControl hook also runs in FPS, after SatelliteView stops
    // updating. Observe transitions there without consuming camera hotkey edges.
    void ObserveOwner(InputOwner owner, std::uint32_t rawHeld) {
        // Release latches for any key that is now physically up.
        latched_ &= rawHeld;
        if (!initialized_) {
            initialized_ = true;
            lastOwner_   = owner;
            // Starting directly in FPS (launch/quickload/re-hook) must not
            // swallow a physical WASD movement key that is already held down.
            latched_     = IsFpsOwner(owner) ? (rawHeld & ~KM_WASD) : rawHeld;
            prevClean_   = KM_NONE;
        } else if (owner != lastOwner_) {
            // Vehicle <-> pilot transitions (ejecting, hopping out, boarding,
            // or a transient null handle) keep continuous FPS WASD motion.
            const bool fpsTransfer = IsFpsOwner(lastOwner_) && IsFpsOwner(owner);
            lastOwner_ = owner;
            if (!fpsTransfer) {
                latched_  |= rawHeld;
                prevClean_ = KM_NONE;
            }
        }
    }

    // Masks held transition keys until release and consumes rising edges only
    // when the Satellite camera/command adapter requests them.
    std::uint32_t Update(InputOwner owner, std::uint32_t rawHeld, std::uint32_t *outJustPressed = nullptr) {
        ObserveOwner(owner, rawHeld);
        const std::uint32_t clean = rawHeld & ~latched_;
        if (outJustPressed) *outJustPressed = clean & ~prevClean_;
        prevClean_ = clean;
        return clean;
    }

    InputOwner Owner() const { return lastOwner_; }
    std::uint32_t LatchedMask() const { return latched_; }

    // True whenever native vehicle/pilot WASD discrete & analog throttle/strafe
    // must be zeroed so Satellite WASD panning (or a held WASD key surviving
    // Satellite -> FPS exit) cannot move the controlled craft/pilot.
    std::uint32_t BlockedVehicleWasdMask(InputOwner owner, const Settings &cfg, std::uint32_t rawHeld) const {
        if (owner == OWNER_SATELLITE && cfg.EffectiveWasd())
            return KM_WASD;
        return latched_ & KM_WASD & rawHeld;
    }

    bool ShouldBlockAllVehicleWasd(InputOwner owner, const Settings &cfg) const {
        return owner == OWNER_SATELLITE && cfg.EffectiveWasd();
    }
};

// ============================================================================
// A.3: Deliberate Press / Movement-Threshold Mouse Button Policy
// ============================================================================

enum MouseButtonId : int {
    MBTN_NONE = 0,
    MBTN_RMB  = 1,
    MBTN_MMB  = 2
};

enum MouseDragState : int {
    MOUSE_IDLE      = 0,
    MOUSE_ARMED     = 1,
    MOUSE_DRAGGING  = 2,
    MOUSE_CANCELLED = 3
};

enum MouseReleaseAction : int {
    RELEASE_NONE              = 0,
    RELEASE_ISSUE_ORDER       = 1, // Stationary RMB click -> dispatch context order
    RELEASE_CONSUMED_NO_ORDER = 2  // Camera drag ended or interrupted -> ZERO order
};

class MouseDragTracker {
    MouseDragState state_   = MOUSE_IDLE;
    MouseButtonId  button_  = MBTN_NONE;
    int            anchorX_ = 0;
    int            anchorY_ = 0;
    int            lastX_   = 0;
    int            lastY_   = 0;
public:
    void Reset() {
        state_  = MOUSE_IDLE;
        button_ = MBTN_NONE;
        anchorX_ = anchorY_ = lastX_ = lastY_ = 0;
    }

    MouseDragState State() const { return state_; }
    MouseButtonId ActiveButton() const { return button_; }
    bool IsDragging() const { return state_ == MOUSE_DRAGGING; }
    bool SuppressNativeRmbOrder() const {
        // While RMB is armed, dragging, or cancelled before release, suppress
        // stock immediate cmd_rclick so orders only fire on a clean stationary release.
        return button_ == MBTN_RMB && state_ != MOUSE_IDLE;
    }

    // Returns true if this press was captured by the drag/threshold tracker.
    bool OnPress(MouseButtonId btn, int x, int y, bool overUi, bool insideViewport, const Settings &cfg) {
        const bool enabled = (btn == MBTN_RMB && cfg.EffectiveDragRmb()) ||
                             (btn == MBTN_MMB && cfg.EffectiveDragMmb());
        if (!enabled) return false;
        if (state_ != MOUSE_IDLE) {
            // Chord press of second drag button ignores new press cleanly.
            return button_ == btn;
        }
        anchorX_ = lastX_ = x;
        anchorY_ = lastY_ = y;
        button_  = btn;
        if (overUi || !insideViewport) {
            // Press began over UI or outside game viewport: never start camera
            // drag and never emit a world ground order on release.
            state_ = MOUSE_CANCELLED;
            return false;
        }
        state_ = (btn == MBTN_MMB && cfg.dragStartPx <= 2) ? MOUSE_DRAGGING : MOUSE_ARMED;
        return true;
    }

    // Processes cursor motion; outputs pixel drag delta (outDx, outDy) only once
    // movement from press anchor reaches dragStartPx.
    bool OnMove(int x, int y, bool insideWindow, const Settings &cfg, int &outDx, int &outDy) {
        outDx = 0;
        outDy = 0;
        if (state_ == MOUSE_IDLE || state_ == MOUSE_CANCELLED) return false;
        if (!insideWindow && state_ == MOUSE_ARMED) {
            state_ = MOUSE_CANCELLED;
            return false;
        }
        if (state_ == MOUSE_ARMED) {
            const int dx0 = x - anchorX_;
            const int dy0 = y - anchorY_;
            const int thresh = cfg.dragStartPx < 2 ? 2 : cfg.dragStartPx;
            if (dx0 * dx0 + dy0 * dy0 < thresh * thresh) {
                return false;
            }
            state_ = MOUSE_DRAGGING;
            // Emit delta from lastX_/lastY_ (anchored at press) without dead-zone jump:
            lastX_ = anchorX_;
            lastY_ = anchorY_;
        }
        if (state_ == MOUSE_DRAGGING) {
            outDx = x - lastX_;
            outDy = y - lastY_;
            lastX_ = x;
            lastY_ = y;
            return (outDx != 0 || outDy != 0);
        }
        return false;
    }

    // Interrupts an active press/drag (Esc, modal dialog, lost focus, leaving Satellite).
    void Cancel() {
        if (state_ == MOUSE_ARMED || state_ == MOUSE_DRAGGING) {
            state_ = MOUSE_CANCELLED;
        }
    }

    MouseReleaseAction OnRelease(MouseButtonId btn, bool overUi, bool insideViewport) {
        if (state_ == MOUSE_IDLE || button_ != btn) return RELEASE_NONE;
        const MouseDragState prev = state_;
        Reset();
        if (prev == MOUSE_ARMED && btn == MBTN_RMB && !overUi && insideViewport) {
            return RELEASE_ISSUE_ORDER;
        }
        return RELEASE_CONSUMED_NO_ORDER;
    }
};

// ============================================================================
// A.1: Modern RTS Satellite Camera Controller
// ============================================================================

struct Vec3 {
    float x = 0.0f;
    float y = 0.0f;
    float z = 0.0f;
};

struct ViewportRect {
    int left   = 0;
    int top    = 0;
    int right  = 1920;
    int bottom = 1080;
    int Width() const { return right > left ? (right - left) : 1; }
    int Height() const { return bottom > top ? (bottom - top) : 1; }
    bool Contains(int x, int y) const {
        return x >= left && x < right && y >= top && y < bottom;
    }
};

struct CameraBounds {
    float minX = -4096.0f, maxX = 4096.0f;
    float minZ = -4096.0f, maxZ = 4096.0f;
    float minHeight = 40.0f, maxHeight = 260.0f, defHeight = 128.0f;
    float minZoom   = 0.5f,  maxZoom   = 4.0f,   defZoom   = 1.0f;
};

struct CameraState {
    Vec3  target      = {};
    Vec3  smoothed    = {};
    float yaw         = 0.0f;
    float pitch       = 1.0f;
    float heightTarget = 128.0f;
    float heightSmooth = 128.0f;
    float zoomTarget   = 1.0f;
    float zoomSmooth   = 1.0f;
    float wasdHoldSec  = 0.0f;
};

struct CameraInput {
    float         dt           = 0.0f;
    std::uint32_t heldKeys     = KM_NONE;
    int           cursorX      = 0;
    int           cursorY      = 0;
    bool          cursorValid  = false;
    bool          overModalUi  = false;
    ViewportRect  viewport     = {};
    int           dragDx       = 0;
    int           dragDy       = 0;
    float         wheelSteps   = 0.0f; // +1 = wheel up (zoom in), -1 = wheel down (zoom out)
    float         keyZoomDir   = 0.0f; // +1 = zoom in (= / Num+), -1 = zoom out (- / Num-)
};

class CameraController {
public:
    static float SmoothAlpha(int percent, float dt) {
        if (percent <= 0) return 1.0f;
        const float rate = 22.0f / (0.35f + static_cast<float>(percent) * 0.01f);
        return ClampFloat(1.0f - std::exp(-rate * ClampFloat(dt, 0.0f, 0.25f)), 0.0f, 1.0f);
    }
    // Computes normalized proportional edge push [-1, +1] across an edgePx border.
    static void ComputeEdgePan(int cx, int cy, const ViewportRect &vp, int edgePx,
                               float &outRight, float &outForward) {
        outRight   = 0.0f;
        outForward = 0.0f;
        if (!vp.Contains(cx, cy)) return;
        const int w = vp.Width();
        const int h = vp.Height();
        const int bandX = edgePx * 3 > w ? (w / 3) : edgePx;
        const int bandY = edgePx * 3 > h ? (h / 3) : edgePx;
        if (bandX > 0) {
            const int distL = cx - vp.left;
            const int distR = (vp.right - 1) - cx;
            if (distL < bandX)
                outRight -= static_cast<float>(bandX - distL) / static_cast<float>(bandX);
            else if (distR < bandX)
                outRight += static_cast<float>(bandX - distR) / static_cast<float>(bandX);
        }
        if (bandY > 0) {
            const int distT = cy - vp.top;
            const int distB = (vp.bottom - 1) - cy;
            if (distT < bandY)
                outForward += static_cast<float>(bandY - distT) / static_cast<float>(bandY);
            else if (distB < bandY)
                outForward -= static_cast<float>(bandY - distB) / static_cast<float>(bandY);
        }
    }

    static void Recenter(CameraState &cam, const Vec3 &pos, const CameraBounds &bounds, bool snapImmediate = false) {
        cam.target.x = ClampFloat(pos.x, bounds.minX, bounds.maxX);
        cam.target.y = pos.y;
        cam.target.z = ClampFloat(pos.z, bounds.minZ, bounds.maxZ);
        if (snapImmediate) {
            cam.smoothed = cam.target;
        }
    }

    static void Step(CameraState &cam, const CameraInput &in, const CameraBounds &bounds, const Settings &cfg) {
        const float dt = ClampFloat(in.dt, 0.0f, 0.25f);
        const float zoomSafe = cam.zoomSmooth > 0.1f ? cam.zoomSmooth : 1.0f;
        const float heightSafe = cam.heightSmooth > 10.0f ? cam.heightSmooth : 128.0f;
        // Scale ground speed naturally with camera altitude / zoom so panning feels
        // uniform in screen space whether zoomed in close or zoomed out wide.
        const float viewSpan = heightSafe / zoomSafe;

        // 1. WASD pan with configurable acceleration ramp.
        float keyRight = 0.0f;
        float keyFwd   = 0.0f;
        if (cfg.EffectiveWasd()) {
            if (in.heldKeys & KM_D) keyRight += 1.0f;
            if (in.heldKeys & KM_A) keyRight -= 1.0f;
            if (in.heldKeys & KM_W) keyFwd   += 1.0f;
            if (in.heldKeys & KM_S) keyFwd   -= 1.0f;
            const float magSq = keyRight * keyRight + keyFwd * keyFwd;
            if (magSq > 1.001f) {
                const float inv = 1.0f / std::sqrt(magSq);
                keyRight *= inv;
                keyFwd   *= inv;
            }
            if (magSq > 0.0f) {
                cam.wasdHoldSec = ClampFloat(cam.wasdHoldSec + dt, 0.0f, 1.0f);
            } else {
                cam.wasdHoldSec = 0.0f;
            }
        } else {
            cam.wasdHoldSec = 0.0f;
        }

        // 2. Proportional multi-pixel edge pan (disabled while actively mouse-dragging).
        float edgeRight = 0.0f;
        float edgeFwd   = 0.0f;
        if (cfg.EffectiveEdge() && in.cursorValid && !in.overModalUi &&
            in.dragDx == 0 && in.dragDy == 0) {
            ComputeEdgePan(in.cursorX, in.cursorY, in.viewport, cfg.edgePx, edgeRight, edgeFwd);
        }

        const float baseSpeed = 1.65f * viewSpan * (static_cast<float>(cfg.panSpeedPct) * 0.01f);
        const float accelBoost = 1.0f + (static_cast<float>(cfg.accelPct) * 0.01f) * 0.65f *
                                        ClampFloat(cam.wasdHoldSec / 0.35f, 0.0f, 1.0f);
        float rightDelta = (keyRight * accelBoost + edgeRight) * baseSpeed * dt;
        float fwdDelta   = (keyFwd   * accelBoost + edgeFwd)   * baseSpeed * dt;

        // 3. Mouse drag pan ("grab terrain" by default; invDrag flips direction).
        if ((in.dragDx != 0 || in.dragDy != 0) && cfg.IsModern()) {
            const float vpH = static_cast<float>(in.viewport.Height() > 64 ? in.viewport.Height() : 1080);
            const float metersPerPx = (1.85f * viewSpan / vpH) * (static_cast<float>(cfg.dragSensPct) * 0.01f);
            const float sign = cfg.invDrag ? 1.0f : -1.0f;
            rightDelta += sign * static_cast<float>(in.dragDx) * metersPerPx;
            fwdDelta   -= sign * static_cast<float>(in.dragDy) * metersPerPx;
        }

        // Project (rightDelta, fwdDelta) onto ground plane using Satellite yaw basis:
        // front = (sin(yaw), cos(yaw)), right = (cos(yaw), -sin(yaw)).
        if (rightDelta != 0.0f || fwdDelta != 0.0f) {
            const float s = std::sin(cam.yaw);
            const float c = std::cos(cam.yaw);
            cam.target.x = ClampFloat(cam.target.x + s * fwdDelta + c * rightDelta, bounds.minX, bounds.maxX);
            cam.target.z = ClampFloat(cam.target.z + c * fwdDelta - s * rightDelta, bounds.minZ, bounds.maxZ);
        }

        // 4. Mouse Wheel & keyboard zoom scaling (adjusts height within engine bounds
        // and zoom factor smoothly).
        const float zoomScale = static_cast<float>(cfg.zoomSpeedPct) * 0.01f;
        const float totalZoomInput = in.wheelSteps + in.keyZoomDir * dt * 3.5f;
        if (totalZoomInput != 0.0f && (cfg.IsModern() || cfg.viewPreset != VIEW_GAME)) {
            const float heightSpan = bounds.maxHeight - bounds.minHeight;
            const float stepH = (heightSpan > 10.0f ? heightSpan * 0.10f : 18.0f) * zoomScale;
            cam.heightTarget = ClampFloat(cam.heightTarget - totalZoomInput * stepH,
                                          bounds.minHeight, bounds.maxHeight);
            const float stepZ = 0.14f * zoomScale;
            cam.zoomTarget = ClampFloat(cam.zoomTarget + totalZoomInput * stepZ,
                                        bounds.minZoom, bounds.maxZoom);
        }

        // 5. Exponential smoothing (0% = instant lock, 80% = crisp RTS, 200% = soft).
        if (!cfg.EffectiveCameraPan() && cfg.viewPreset == VIEW_GAME) return;
        if (cfg.EffectiveSmoothPct() <= 0 || dt <= 0.0f) {
            if (cfg.EffectiveSmoothPct() <= 0) {
                cam.smoothed     = cam.target;
                cam.heightSmooth = cam.heightTarget;
                cam.zoomSmooth   = cam.zoomTarget;
            }
            return;
        }
        const float alpha = SmoothAlpha(cfg.EffectiveSmoothPct(), dt);
        cam.smoothed.x   += (cam.target.x - cam.smoothed.x) * alpha;
        cam.smoothed.y   += (cam.target.y - cam.smoothed.y) * alpha;
        cam.smoothed.z   += (cam.target.z - cam.smoothed.z) * alpha;
        cam.heightSmooth += (cam.heightTarget - cam.heightSmooth) * alpha;
        cam.zoomSmooth   += (cam.zoomTarget - cam.zoomSmooth) * alpha;
    }
};

// ============================================================================
// A.4: Unit Selection, Double-Click Same-Type & Non-Destructive Control Groups
// ============================================================================

struct UnitSnapshot {
    int   handle   = 0;
    int   team     = 0;
    bool  alive    = false;
    bool  selectable = false;
    char  odf[24]  = {};
    Vec3  pos      = {};
};

enum DigitActionKind : int {
    DIGIT_PASS_TO_ENGINE  = 0, // Active command/build/squad panel owns 1..0
    DIGIT_ASSIGN_GROUP    = 1, // Ctrl + 1..0 (replace) or Ctrl + Shift + 1..0 (append)
    DIGIT_RECALL_GROUP    = 2, // Recall RTS group (or fallback squad); center on double-tap
    DIGIT_COMBUNKER_TOGGLE = 3 // Reserved priority hook for Wave B Key-4 toggle
};

struct DigitDecision {
    DigitActionKind kind      = DIGIT_PASS_TO_ENGINE;
    int             groupSlot = 0; // 1..10 (digit 0 -> 10)
    bool            append    = false;
    bool            recenter  = false;
};

// A visible native row owns its digit, including Hold. Bare 4 with no
// command row remains the Satellite toggle.
inline bool PanelRow4OwnsKey(const char *row4Text) {
    return row4Text && row4Text[0];
}

// T-643: Shift+LMB on the ground belongs to VRV until the button comes up.
// The native box starts as soon as the held cursor spans more than 100 px²
// from its recorded start, and a press VRV consumed never records one, so a
// stale start from an earlier click turned a Shift+click into a box that
// replaced the selection. A press that stays within dragStartPx appends its
// waypoint on release; moving further hands the gesture to the native box
// from the press point.
struct ShiftClickGesture {
    enum Step : int { IDLE = 0, HOLD = 1, APPEND = 2, BOX = 3 };
    bool pending = false;
    int  x = 0, y = 0;
    void Press(int cx, int cy) { pending = true; x = cx; y = cy; }
    void Reset() { pending = false; }
    Step Update(bool buttonDown, int cx, int cy, int thresholdPx) {
        if (!pending) return IDLE;
        const int limit = thresholdPx < 0 ? 0 : thresholdPx;
        const int dx = cx > x ? cx - x : x - cx;
        const int dy = cy > y ? cy - y : y - cy;
        if (dx > limit || dy > limit) { pending = false; return BOX; }
        if (buttonDown) return HOLD;
        pending = false;
        return APPEND;
    }
};

// T-643: the engine deselects the ordered units right after a click or menu
// order. Modern Satellite keeps them selected: the host arms this with the
// selection seen on an order gesture and puts it back if the engine empties
// it within the window. A different selection, or an explicit close (Tab,
// Esc), disarms it.
struct SelectionKeeper {
    static constexpr int    kMaxUnits = 255;
    static constexpr double kWindowSec = 0.5;
    int    units[kMaxUnits] = {};
    int    count = 0;
    double until = -1.0;
    void Arm(const int *sel, int n, double now) {
        count = 0;
        for (int i = 0; i < n && i < kMaxUnits; ++i) if (sel[i] != 0) units[count++] = sel[i];
        until = count > 0 ? now + kWindowSec : -1.0;
    }
    void Disarm() { count = 0; until = -1.0; }
    bool Armed(double now) const { return count > 0 && now <= until; }
    // True once: the engine emptied the armed selection in time. The caller
    // re-applies units[0..count) and the keeper disarms.
    bool ShouldRestore(const int *sel, int n, double now) {
        if (count <= 0) return false;
        if (now > until) { Disarm(); return false; }
        if (n <= 0) return true;
        bool same = n == count;
        for (int i = 0; same && i < n; ++i) {
            bool found = false;
            for (int j = 0; j < count && !found; ++j) found = units[j] == sel[i];
            same = found;
        }
        if (!same) Disarm();
        return false;
    }
};

class SelectionController {
public:
    static constexpr int kMaxGroupSlots = 10; // Slots 1..10 (keys 1..9, 0)
    static constexpr int kMaxUnitsPerGroup = 10; // Matches BZCC simultaneous selection cap
    static constexpr double kDoubleClickSec = 0.35;
    static constexpr int kDoubleClickPx = 8;

    struct ControlGroup {
        bool bound = false;
        int  count = 0;
        int  handles[kMaxUnitsPerGroup] = {};
    };

private:
    ControlGroup groups_[kMaxGroupSlots] = {};
    int          lastClickHandle_ = 0;
    double       lastClickTime_   = -10.0;
    int          lastClickX_      = -1000;
    int          lastClickY_      = -1000;
    int          lastGroupSlot_   = 0;
    double       lastGroupTime_   = -10.0;

public:
    void Reset() {
        std::memset(groups_, 0, sizeof(groups_));
        lastClickHandle_ = 0;
        lastClickTime_   = -10.0;
        lastClickX_ = lastClickY_ = -1000;
        lastGroupSlot_   = 0;
        lastGroupTime_   = -10.0;
    }

    static int DigitToSlot(int digit) {
        if (digit == 0) return 10;
        if (digit >= 1 && digit <= 9) return digit;
        return 0;
    }

    // Shift-click toggle on a single unit: removes unit if already selected,
    // adds unit (up to cap 10) if unselected, preserving remaining selection.
    static int ToggleUnitInSelection(const int *current, int currentCount, int clickedHandle,
                                     int *outSelection, int maxSelect = kMaxUnitsPerGroup) {
        int outCount = 0;
        bool removed = false;
        for (int i = 0; i < currentCount; ++i) {
            if (current[i] == clickedHandle) {
                removed = true;
                continue;
            }
            if (outCount < maxSelect) outSelection[outCount++] = current[i];
        }
        if (!removed && clickedHandle != 0 && outCount < maxSelect) {
            outSelection[outCount++] = clickedHandle;
        }
        return outCount;
    }

    // Detects double-LMB click on an owned selectable unit within 350 ms and 8 px.
    bool CheckDoubleClick(int clickedHandle, int x, int y, double nowSec) {
        if (clickedHandle == 0) {
            lastClickHandle_ = 0;
            return false;
        }
        const int dx = x - lastClickX_;
        const int dy = y - lastClickY_;
        const bool isDouble = (clickedHandle == lastClickHandle_) &&
                              (nowSec - lastClickTime_ >= 0.0) &&
                              (nowSec - lastClickTime_ <= kDoubleClickSec) &&
                              (dx * dx + dy * dy <= kDoubleClickPx * kDoubleClickPx);
        if (isDouble) {
            lastClickHandle_ = 0;
            lastClickTime_   = -10.0;
            return true;
        }
        lastClickHandle_ = clickedHandle;
        lastClickTime_   = nowSec;
        lastClickX_      = x;
        lastClickY_      = y;
        return false;
    }

    // Collects up to maxSelect closest same-ODF owned units around anchor unit
    // within radiusMeters (always including anchorHandle first).
    static int CollectSameType(int anchorHandle, int localTeam, const UnitSnapshot *candidates,
                               int candidateCount, float radiusMeters,
                               int *outHandles, int maxSelect = kMaxUnitsPerGroup) {
        const UnitSnapshot *anchor = nullptr;
        for (int i = 0; i < candidateCount; ++i) {
            if (candidates[i].handle == anchorHandle && candidates[i].alive &&
                candidates[i].selectable && candidates[i].team == localTeam &&
                candidates[i].odf[0] != '\0') {
                anchor = &candidates[i];
                break;
            }
        }
        if (!anchor || maxSelect <= 0) return 0;

        struct Ranked { int handle; float distSq; };
        Ranked ranked[128] = {};
        int rankedCount = 0;
        const float maxDistSq = radiusMeters * radiusMeters;

        for (int i = 0; i < candidateCount; ++i) {
            const UnitSnapshot &u = candidates[i];
            if (u.handle == anchorHandle || !u.alive || !u.selectable || u.team != localTeam)
                continue;
            bool sameOdf = true;
            for (int c = 0; c < 24; ++c) {
                char a = anchor->odf[c];
                char b = u.odf[c];
                if (a >= 'A' && a <= 'Z') a = static_cast<char>(a - 'A' + 'a');
                if (b >= 'A' && b <= 'Z') b = static_cast<char>(b - 'A' + 'a');
                if (a != b) { sameOdf = false; break; }
                if (a == '\0') break;
            }
            if (!sameOdf) continue;
            const float dx = u.pos.x - anchor->pos.x;
            const float dz = u.pos.z - anchor->pos.z;
            const float d2 = dx * dx + dz * dz;
            if (d2 > maxDistSq) continue;
            if (rankedCount < 128) {
                ranked[rankedCount++] = { u.handle, d2 };
            }
        }

        // Insertion sort by distance so closest same-type units fill the 10-slot cap.
        for (int i = 1; i < rankedCount; ++i) {
            const Ranked key = ranked[i];
            int j = i - 1;
            while (j >= 0 && ranked[j].distSq > key.distSq) {
                ranked[j + 1] = ranked[j];
                --j;
            }
            ranked[j + 1] = key;
        }

        int outCount = 0;
        outHandles[outCount++] = anchorHandle;
        for (int i = 0; i < rankedCount && outCount < maxSelect; ++i) {
            outHandles[outCount++] = ranked[i].handle;
        }
        return outCount;
    }

    bool AssignGroup(int slot, const int *handles, int count, bool append) {
        if (slot < 1 || slot > kMaxGroupSlots) return false;
        ControlGroup &g = groups_[slot - 1];
        if (!append || !g.bound) {
            g.count = 0;
        }
        g.bound = true;
        for (int i = 0; i < count; ++i) {
            const int h = handles[i];
            if (h == 0) continue;
            bool exists = false;
            for (int k = 0; k < g.count; ++k) {
                if (g.handles[k] == h) { exists = true; break; }
            }
            if (!exists && g.count < kMaxUnitsPerGroup) {
                g.handles[g.count++] = h;
            }
        }
        if (g.count == 0) g.bound = false;
        return g.bound;
    }

    void PurgeHandle(int handle) {
        if (handle == 0) return;
        for (int s = 0; s < kMaxGroupSlots; ++s) {
            ControlGroup &g = groups_[s];
            int write = 0;
            for (int i = 0; i < g.count; ++i) {
                if (g.handles[i] != handle) g.handles[write++] = g.handles[i];
            }
            g.count = write;
            if (g.count == 0) g.bound = false;
        }
    }

    const ControlGroup *GetGroup(int slot) const {
        if (slot < 1 || slot > kMaxGroupSlots) return nullptr;
        return &groups_[slot - 1];
    }

    ControlGroup *MutableGroup(int slot) {
        if (slot < 1 || slot > kMaxGroupSlots) return nullptr;
        return &groups_[slot - 1];
    }

    void ConvertHandles(int (*convertFn)(int)) {
        if (!convertFn) return;
        for (int s = 0; s < kMaxGroupSlots; ++s) {
            ControlGroup &g = groups_[s];
            int write = 0;
            for (int i = 0; i < g.count; ++i) {
                const int nh = convertFn(g.handles[i]);
                if (nh != 0) g.handles[write++] = nh;
            }
            g.count = write;
            if (g.count == 0) g.bound = false;
        }
    }

    DigitDecision ResolveDigit(int digit, bool ctrlDown, bool shiftDown, bool altDown,
                               bool commandPanelOpen, bool comBunkerKey4Enabled,
                               double nowSec, const Settings &cfg) {
        DigitDecision d = {};
        const int slot = DigitToSlot(digit);
        if (slot == 0 || !cfg.IsModern()) {
            d.kind = DIGIT_PASS_TO_ENGINE;
            return d;
        }
        d.groupSlot = slot;
        if (ctrlDown && !altDown) {
            d.kind   = DIGIT_ASSIGN_GROUP;
            d.append = shiftDown;
            return d;
        }
        // Explicit Wave B cooperation: bare 4 (without Ctrl/Alt/Shift) toggles Com Bunker
        // when Com Bunker Key-4 mode is enabled; Alt+4 recalls RTS Control Group 4. This
        // outranks the open command panel unless the caller turned the mode off for this
        // press because the panel's row 4 owns the key (PanelRow4OwnsKey, T-671).
        if (digit == 4 && comBunkerKey4Enabled && !ctrlDown && !altDown && !shiftDown) {
            d.kind = DIGIT_COMBUNKER_TOGGLE;
            return d;
        }
        if (commandPanelOpen && !altDown) {
            d.kind = DIGIT_PASS_TO_ENGINE;
            return d;
        }
        d.kind = DIGIT_RECALL_GROUP;
        if (cfg.EffectiveDoubleTapRecenter() && slot == lastGroupSlot_ &&
            (nowSec - lastGroupTime_ >= 0.0) && (nowSec - lastGroupTime_ <= kDoubleClickSec)) {
            d.recenter = true;
            lastGroupSlot_ = 0;
            lastGroupTime_ = -10.0;
        } else {
            lastGroupSlot_ = slot;
            lastGroupTime_ = nowSec;
        }
        return d;
    }
};

// ============================================================================
// A.5: Per-Unit Logical Waypoint Queues, Formation Offsets & Lockstep Codec
// ============================================================================

enum WaypointKind : std::uint8_t {
    WP_MOVE   = 0, // Navigate to ground waypoint
    WP_PATROL = 1, // Cyclic patrol waypoint (re-appended to tail on arrival)
    WP_ATTACK = 2, // Attack target handle (advances when target dies) or Attack-Move ground
    WP_DEFEND = 3, // Defend target handle or guard ground point
    WP_FOLLOW = 4, // Follow friendly handle
    WP_FORMATION_MOVE = 5,
    WP_FORMATION_ATTACK = 6
};

inline bool IsFormationLeg(WaypointKind kind) {
    return kind == WP_FORMATION_MOVE || kind == WP_FORMATION_ATTACK;
}

struct WaypointNode {
    WaypointKind kind   = WP_MOVE;
    int          target = 0;
    Vec3         pos    = {};
};

enum UnitRole : std::uint8_t { UNIT_COMBAT, UNIT_SCAVENGER, UNIT_SERVICE, UNIT_UTILITY, UNIT_STATIC };
inline UnitRole RoleForClass(const char *name) {
    if (!name) return UNIT_UTILITY;
    const auto is = [name](const char *value) { return std::strcmp(name, value) == 0; };
    if (is("CLASS_SCAVENGER") || is("CLASS_SCAVENGERH")) return UNIT_SCAVENGER;
    if (is("CLASS_SERVICE") || is("CLASS_SERVICEH")) return UNIT_SERVICE;
    if (is("CLASS_WINGMAN") || is("CLASS_HOVER") || is("CLASS_ASSAULTTANK") ||
        is("CLASS_ASSAULTHOVER") || is("CLASS_WALKER") || is("CLASS_MORPHTANK") ||
        is("CLASS_ARTILLERY") || is("CLASS_TURRETTANK") || is("CLASS_TRACKEDVEHICLE") ||
        is("CLASS_APC")) return UNIT_COMBAT;
    if (is("CLASS_BUILDING") || is("CLASS_RECYCLER") || is("CLASS_FACTORY") ||
        is("CLASS_ARMORY") || is("CLASS_EXTRACTOR") || is("CLASS_TURRET")) return UNIT_STATIC;
    return UNIT_UTILITY;
}
struct UnitQueue {
    int          unit              = 0;
    int          team              = 0;
    int          count             = 0;
    WaypointNode nodes[16]         = {};
    bool         headDispatched    = false;
    int          dispatchTick      = 0;
    int          lastProgressTick  = 0;
    float        lastDistSq        = 1.0e30f;
    // Reconstructed from the native command after load; not part of SaveTail
    // or tag-9 packets. The existing serialized queue layout remains unchanged.
    UnitRole     role              = UNIT_COMBAT;
    int          engagedTarget     = 0;
    Vec3         engagementOrigin  = {};
    int          lastScanTick      = 0;
    // T-708: the leg was sent again because the craft stayed idle; transient,
    // like the reconstructed fields below, and not part of the saved queue.
    int          retries           = 0;
    bool         actionStarted     = false;
    bool         hasExpectedCommand = false;
    int          expectedCommand   = 0;
    int          expectedTarget    = 0;
    Vec3         expectedPosition  = {};
    Vec3         progressPosition  = {};
    Vec3         formationOrigin   = {};
    bool         hasFormationOrigin = false;
    int          clobberReemits    = 0;
    bool         reactiveMove      = false;
    int          reactiveShotMs    = 0;
};

enum WaypointDispatchOp : int {
    WP_EXEC_NONE        = 0,
    WP_EXEC_GOTO_POS    = 1,
    WP_EXEC_ATTACK_OBJ  = 2,
    WP_EXEC_DEFEND_OBJ  = 3,
    WP_EXEC_FOLLOW_OBJ  = 4,
    WP_EXEC_STOP        = 5,
    WP_EXEC_SCAVENGE_POS = 6,
    WP_EXEC_SERVICE_OBJ  = 7,
    WP_EXEC_GUARD_POS    = 8
};

struct WaypointDispatch {
    WaypointDispatchOp op     = WP_EXEC_NONE;
    int                unit   = 0;
    int                target = 0;
    Vec3               pos    = {};
};

// Multiplayer NativeOrderStream tag 9 operations:
enum NetWaypointOp : std::int32_t {
    NET_WP_APPEND  = 1,
    NET_WP_REPLACE = 2,
    NET_WP_CLEAR   = 3,
    NET_WP_POP     = 4
};

class WaypointPlanner {
public:
    static constexpr int kMaxTrackedUnits = 512;
    static constexpr int kMaxWaypoints    = 16;
    static constexpr std::int32_t kNetTag = 9;
    static constexpr float kDefaultArrivalRadius = 16.0f;
    static constexpr float kStallTimeoutSec      = 6.0f;
    // T-708: how many times a leg is sent again while the craft stays idle.
    static constexpr int   kMaxOrderRetries      = 2;
    static constexpr float kMaxFormationOffset   = 36.0f;

    // Why a craft's order ended before its goal (T-837: Q worked on one craft
    // and did nothing on another). Read by the host for VRV.log only; not
    // saved, not sent, never part of the simulation.
    enum DropReason : std::uint8_t { DROP_LEFT = 1, DROP_NATIVE, DROP_IDLE, DROP_STALL };
    struct Drop {
        int        unit     = 0;
        DropReason reason   = DROP_LEFT;
        int        command  = 0; // the craft's native command then
        int        expected = 0; // the command the leg sent (0: none yet)
        UnitRole   role     = UNIT_COMBAT;
    };
    static constexpr int kMaxDrops = 16;
    int TakeDrops(Drop *out, int max) {
        const int n = (out && max > 0) ? (dropCount_ < max ? dropCount_ : max) : 0;
        for (int i = 0; i < n; ++i) out[i] = drops_[i];
        dropCount_ = 0;
        return n;
    }

private:
    std::vector<UnitQueue> queues_ = std::vector<UnitQueue>(kMaxTrackedUnits);
    int       activeCount_              = 0;
    Drop      drops_[kMaxDrops]         = {};
    int       dropCount_                = 0;

    void NoteDrop(const UnitQueue &q, DropReason reason, int command) {
        if (dropCount_ >= kMaxDrops) return;
        Drop &d = drops_[dropCount_++];
        d.unit = q.unit; d.reason = reason; d.command = command;
        d.expected = q.hasExpectedCommand ? q.expectedCommand : 0; d.role = q.role;
    }

    UnitQueue *FindMutable(int unit) {
        if (unit == 0) return nullptr;
        for (int i = 0; i < activeCount_; ++i) {
            if (queues_[i].unit == unit) return &queues_[i];
        }
        return nullptr;
    }

    UnitQueue *FindOrAlloc(int unit, int team) {
        if (unit == 0) return nullptr;
        if (UnitQueue *existing = FindMutable(unit)) {
            if (existing->team != team && team > 0) {
                RemoveUnit(unit);
            } else {
                return existing;
            }
        }
        if (activeCount_ >= kMaxTrackedUnits) {
            // Reclaim any empty slot first.
            for (int i = 0; i < activeCount_; ++i) {
                if (queues_[i].count == 0) {
                    queues_[i] = UnitQueue{};
                    queues_[i].unit = unit;
                    queues_[i].team = team;
                    return &queues_[i];
                }
            }
            return nullptr;
        }
        UnitQueue &q = queues_[activeCount_++];
        q = UnitQueue{};
        q.unit = unit;
        q.team = team;
        return &q;
    }

    static void ResetHeadTracking(UnitQueue &q) {
        q.headDispatched   = false;
        q.dispatchTick     = 0;
        q.lastProgressTick = 0;
        q.lastDistSq       = 1.0e30f;
        q.engagedTarget = 0;
        q.engagementOrigin = {};
        q.lastScanTick = 0;
        q.retries = 0;
        q.actionStarted = false;
        q.hasExpectedCommand = false;
        q.expectedCommand = 0;
        q.expectedTarget = 0;
        q.expectedPosition = {};
        q.clobberReemits = 0;
    }

    static void PopHead(UnitQueue &q, bool cyclePatrol) {
        if (q.count <= 0) return;
        const WaypointNode head = q.nodes[0];
        for (int i = 1; i < q.count; ++i) {
            q.nodes[i - 1] = q.nodes[i];
        }
        --q.count;
        if (cyclePatrol && head.kind == WP_PATROL && q.count > 0 && q.count < kMaxWaypoints) {
            q.nodes[q.count++] = head;
        }
        q.hasFormationOrigin = false;
        ResetHeadTracking(q);
    }

public:
    void Reset() {
        std::fill(queues_.begin(), queues_.end(), UnitQueue{});
        activeCount_ = 0;
        dropCount_ = 0;
    }

    int TrackedUnitCount() const { return activeCount_; }
    const UnitQueue *TrackedSlot(int index) const {
        return (index >= 0 && index < activeCount_) ? &queues_[index] : nullptr;
    }
    UnitQueue *MutableTrackedSlot(int index) {
        return (index >= 0 && index < activeCount_) ? &queues_[index] : nullptr;
    }
    void SetTrackedUnitCount(int count) {
        activeCount_ = (count < 0) ? 0 : (count > kMaxTrackedUnits ? kMaxTrackedUnits : count);
    }

    const UnitQueue *Find(int unit) const {
        if (unit == 0) return nullptr;
        for (int i = 0; i < activeCount_; ++i) {
            if (queues_[i].unit == unit && queues_[i].count > 0) return &queues_[i];
        }
        return nullptr;
    }

    bool HasActiveQueue(int unit) const {
        return Find(unit) != nullptr;
    }

    void SetFormationOrigin(int unit, const Vec3 &origin) {
        if (UnitQueue *q = FindMutable(unit)) {
            q->formationOrigin = origin;
            q->hasFormationOrigin = true;
            q->clobberReemits = 0;
        }
    }

    void SetReactiveMove(int unit, bool reactive, int shotMs) {
        if (UnitQueue *q = FindMutable(unit)) {
            q->reactiveMove = reactive;
            q->reactiveShotMs = shotMs;
        }
    }

    void RemoveUnit(int unit) {
        if (unit == 0) return;
        for (int i = 0; i < activeCount_; ++i) {
            if (queues_[i].unit == unit) {
                queues_[i] = queues_[activeCount_ - 1];
                queues_[activeCount_ - 1] = UnitQueue{};
                --activeCount_;
                return;
            }
        }
    }

    // Standard non-Shift order replacement: clears any queued waypoints so the
    // new order immediately supersedes the prior queue.
    void ClearUnits(const int *units, int unitCount) {
        for (int i = 0; i < unitCount; ++i) {
            RemoveUnit(units[i]);
        }
    }

    // Backspace: pops the most recently appended waypoint from each selected unit.
    // Returns number of units whose queues were modified.
    int PopTailForUnits(const int *units, int unitCount) {
        int changed = 0;
        for (int i = 0; i < unitCount; ++i) {
            UnitQueue *q = FindMutable(units[i]);
            if (!q || q->count <= 0) continue;
            --q->count;
            ++changed;
            if (q->count == 0) {
                RemoveUnit(units[i]);
            }
        }
        return changed;
    }

    // Appends (or replaces) a waypoint across a multi-unit selection, preserving
    // clamped formation offsets around the selection centroid for ground destinations.
    int EnqueueGroup(const int *units, const Vec3 *unitPositions, int unitCount, int team,
                     WaypointKind kind, const Vec3 &clickPos, int targetHandle,
                     bool append, bool unitBusyWithExistingOrder = false,
                     const Vec3 *existingGoalOrOrigin = nullptr) {
        if (!units || unitCount <= 0) return 0;

        Vec3 centroid = {};
        int validPosCount = 0;
        if (unitPositions && unitCount > 1 && targetHandle == 0) {
            for (int i = 0; i < unitCount; ++i) {
                if (units[i] == 0) continue;
                centroid.x += unitPositions[i].x;
                centroid.z += unitPositions[i].z;
                ++validPosCount;
            }
            if (validPosCount > 0) {
                centroid.x /= static_cast<float>(validPosCount);
                centroid.z /= static_cast<float>(validPosCount);
            }
        }

        int queuedUnits = 0;
        for (int i = 0; i < unitCount; ++i) {
            const int h = units[i];
            if (h == 0) continue;
            if (!append) RemoveUnit(h);
            UnitQueue *q = FindOrAlloc(h, team);
            if (!q) continue;

            Vec3 dest = clickPos;
            if (validPosCount > 1 && unitPositions) {
                float ox = unitPositions[i].x - centroid.x;
                float oz = unitPositions[i].z - centroid.z;
                const float d2 = ox * ox + oz * oz;
                if (d2 > kMaxFormationOffset * kMaxFormationOffset) {
                    const float scale = kMaxFormationOffset / std::sqrt(d2);
                    ox *= scale;
                    oz *= scale;
                }
                dest.x += ox;
                dest.z += oz;
            }

            // Patrol stores exactly the points the player clicks. The first
            // click is point one, not an implicit origin at the unit's feet;
            // later clicks append, and the queue cycles through them in order.
            if (kind == WP_PATROL && q->count == 0) {
                WaypointNode leg = {};
                leg.kind   = WP_PATROL;
                leg.target = targetHandle;
                leg.pos    = dest;
                q->nodes[0] = leg;
                q->count    = 1;
                ResetHeadTracking(*q);
                ++queuedUnits;
                continue;
            }

            // If Shift-appending to a unit that already has an active non-queued Move
            // order in flight and its current goal is known, preserve that in-flight leg
            // as already-dispatched node 0 before appending the new waypoint!
            if (append && unitBusyWithExistingOrder && q->count == 0 && existingGoalOrOrigin) {
                WaypointNode inFlight = {};
                inFlight.kind = WP_MOVE;
                inFlight.pos  = *existingGoalOrOrigin;
                q->nodes[q->count++] = inFlight;
                q->headDispatched = true;
            }

            // Deduplicate identical consecutive ground waypoint clicks (< 1.5 m apart).
            if (q->count > 0 && targetHandle == 0) {
                const WaypointNode &tail = q->nodes[q->count - 1];
                if (tail.kind == kind && tail.target == 0) {
                    const float dx = tail.pos.x - dest.x;
                    const float dz = tail.pos.z - dest.z;
                    if (dx * dx + dz * dz < 2.25f) {
                        ++queuedUnits;
                        continue;
                    }
                }
            }

            if (q->count >= kMaxWaypoints) continue;
            WaypointNode node = {};
            node.kind   = kind;
            node.target = targetHandle;
            node.pos    = dest;
            q->nodes[q->count++] = node;
            if (q->count == 1) ResetHeadTracking(*q);
            ++queuedUnits;
        }
        return queuedUnits;
    }

    struct UnitRuntimeQuery {
        bool  alive           = false;
        int   team            = 0;
        bool  isPlayerHoppedIn = false;
        Vec3  pos             = {};
        int   currentCmd      = 0; // Engine GetCurrentCommand(unit) (CMD_NONE == 0)
        bool  targetAlive     = false;
        float arrivalRadius   = kDefaultArrivalRadius;
        UnitRole role         = UNIT_COMBAT;
        int currentTarget     = 0;
        Vec3 commandPosition  = {};
        bool commandPositionKnown = false;
        bool targetRelationKnown = false;
        bool targetAllied     = false;
        Vec3 targetPosition   = {};
        int nearbyEnemy       = 0;
        bool scannedForEnemy  = false;
        bool resupplying      = false;
    };

    // Advances a single unit's queue for the current simulation tick.
    // Never spams per-frame orders: dispatches once per waypoint head and advances
    // on arrival, target completion, or 6-second stall/unreachable timeout.
    template <typename QueryFn>
    int StepAll(int currentTick, int tps, QueryFn &&queryUnit,
                WaypointDispatch *outDispatches, int maxDispatches) {
        const int safeTps = tps > 0 ? tps : 20;
        const int stallTicks = static_cast<int>(kStallTimeoutSec * static_cast<float>(safeTps));
        int emitted = 0;
        if (!outDispatches || maxDispatches <= 0) return 0;
        int i = 0;
        while (i < activeCount_) {
            UnitQueue &q = queues_[i];
            if (q.unit == 0 || q.count <= 0) {
                queues_[i] = queues_[activeCount_ - 1];
                queues_[--activeCount_] = UnitQueue{};
                continue;
            }
            bool removed = false;
            // A dead target may expose another queued target in this same turn.
            for (int attempt = 0; attempt <= kMaxWaypoints; ++attempt) {
                if (q.count <= 0) { RemoveUnit(q.unit); removed = true; break; }
                WaypointNode &head = q.nodes[0];
                const UnitRuntimeQuery st = queryUnit(q.unit, q.engagedTarget != 0 ? q.engagedTarget : head.target);
                q.role = st.role;
                if (st.scannedForEnemy) q.lastScanTick = currentTick;
                if (!st.alive || (q.team > 0 && st.team != q.team) || st.isPlayerHoppedIn || st.role == UNIT_STATIC) {
                    if (st.alive) NoteDrop(q, DROP_LEFT, st.currentCmd);
                    RemoveUnit(q.unit); removed = true; break;
                }
                if (st.resupplying) {
                    ResetHeadTracking(q);
                    break;
                }
                // Q is contextual. A utility craft never attacks the pointed enemy.
                if (head.kind == WP_ATTACK && (st.role == UNIT_SCAVENGER || st.role == UNIT_UTILITY ||
                    (st.role == UNIT_COMBAT && st.targetRelationKnown && st.targetAllied) ||
                    (st.role == UNIT_SERVICE && (!st.targetRelationKnown || !st.targetAllied)))) head.target = 0;
                const bool harvest = head.kind == WP_ATTACK && st.role == UNIT_SCAVENGER;
                const bool guard = head.kind == WP_DEFEND && head.target == 0;
                const bool combatRoute = st.role == UNIT_COMBAT &&
                    ((head.kind == WP_ATTACK && head.target == 0) || head.kind == WP_PATROL ||
                     head.kind == WP_FORMATION_ATTACK || (q.reactiveMove && head.kind == WP_FORMATION_MOVE));
                const float dx = head.pos.x - st.pos.x, dz = head.pos.z - st.pos.z;
                const float distSq = dx * dx + dz * dz;
                const float radius = st.arrivalRadius > 0.0f ? st.arrivalRadius : kDefaultArrivalRadius;
                const bool arrived = distSq <= radius * radius;
                auto emit = [&](WaypointDispatchOp op, int target) {
                    if (emitted >= maxDispatches) return false;
                    WaypointDispatch d{}; d.op = op; d.unit = q.unit; d.target = target; d.pos = head.pos;
                    outDispatches[emitted++] = d;
                    q.headDispatched = true; q.dispatchTick = currentTick;
                    q.lastProgressTick = currentTick; q.lastDistSq = distSq;
                    q.progressPosition = st.pos;
                    q.hasExpectedCommand = true; q.expectedTarget = target; q.expectedPosition = head.pos;
                    q.expectedCommand = op == WP_EXEC_GOTO_POS ? 3 : op == WP_EXEC_ATTACK_OBJ ? 4 :
                        op == WP_EXEC_FOLLOW_OBJ ? 5 : op == WP_EXEC_STOP ? 2 :
                        op == WP_EXEC_SCAVENGE_POS ? 20 : op == WP_EXEC_SERVICE_OBJ ? 29 : 17;
                    return true;
                };
                // Existing saves contain the native command but no transient battle
                // phase. Recover it without extending their six-integer queue header.
                if (!q.hasExpectedCommand && q.headDispatched) {
                    if (IsFormationLeg(head.kind) && st.currentCmd == 3) {
                        q.hasExpectedCommand = true; q.expectedCommand = 3; q.expectedPosition = head.pos;
                        q.progressPosition = st.pos;
                    }
                    if (combatRoute && st.currentCmd == 4 && st.currentTarget != 0 && !q.engagedTarget) {
                        q.engagedTarget = st.currentTarget; q.engagementOrigin = st.pos;
                        q.hasExpectedCommand = true; q.expectedCommand = 4; q.expectedTarget = st.currentTarget;
                        continue;
                    }
                    if ((harvest && st.currentCmd == 20) || (guard && st.currentCmd == (st.role == UNIT_COMBAT ? 17 : 2))) {
                        q.actionStarted = true; q.hasExpectedCommand = true; q.expectedCommand = st.currentCmd;
                    }
                }
                // BZCC delivers native group Space/Go To staggered across 1..5
                // AI think ticks. If a late native CMD_GO lands at the raw click
                // origin after our formation seat was dispatched, retake the seat
                // instead of dropping the formation back to a single point.
                if (q.hasExpectedCommand && q.hasFormationOrigin && IsFormationLeg(head.kind) &&
                    st.currentCmd == 3 && st.commandPositionKnown) {
                    const float ox = st.commandPosition.x - q.formationOrigin.x;
                    const float oz = st.commandPosition.z - q.formationOrigin.z;
                    const float gx = st.commandPosition.x - q.expectedPosition.x;
                    const float gz = st.commandPosition.z - q.expectedPosition.z;
                    if (ox * ox + oz * oz <= 25.0f && gx * gx + gz * gz > 9.0f) {
                        if (currentTick - q.dispatchTick >= 2 && q.clobberReemits < 6 &&
                            emit(WP_EXEC_GOTO_POS, 0)) {
                            ++q.clobberReemits;
                        }
                        break;
                    }
                }
                // Explicit native orders take ownership away from an older route.
                if (q.hasExpectedCommand && st.currentCmd != 0 && currentTick - q.dispatchTick >= safeTps / 2) {
                    const bool resourceTrip = harvest && q.actionStarted && (st.currentCmd == 3 || st.currentCmd == 8);
                    const float gx = st.commandPosition.x - q.expectedPosition.x;
                    const float gz = st.commandPosition.z - q.expectedPosition.z;
                    const bool newGoal = q.expectedCommand == 3 && st.commandPositionKnown && gx * gx + gz * gz > 16.0f;
                    if (!resourceTrip && (st.currentCmd != q.expectedCommand ||
                        (q.expectedTarget != 0 && st.targetAlive && st.currentTarget != q.expectedTarget) || newGoal)) {
                        NoteDrop(q, DROP_NATIVE, st.currentCmd);
                        RemoveUnit(q.unit); removed = true; break;
                    }
                }
                if (q.engagedTarget != 0) {
                    const float ux = st.pos.x - q.engagementOrigin.x, uz = st.pos.z - q.engagementOrigin.z;
                    const float ex = st.targetPosition.x - q.engagementOrigin.x, ez = st.targetPosition.z - q.engagementOrigin.z;
                    if (st.targetAlive && (!st.targetRelationKnown || !st.targetAllied) &&
                        ux * ux + uz * uz <= 250.0f * 250.0f && ex * ex + ez * ez <= 300.0f * 300.0f) {
                        q.lastProgressTick = currentTick; // fighting is not a pathing stall
                        break;
                    }
                    q.engagedTarget = 0; q.headDispatched = false; q.hasExpectedCommand = false;
                }
                if (head.target != 0) {
                    const bool wantsEnemy = head.kind == WP_ATTACK && st.role == UNIT_COMBAT;
                    if (!st.targetAlive || (st.targetRelationKnown && st.targetAllied == wantsEnemy)) {
                        PopHead(q, true); continue;
                    }
                    if (!q.headDispatched) {
                        const auto op = head.kind == WP_FOLLOW ? WP_EXEC_FOLLOW_OBJ :
                            st.role == UNIT_SERVICE ? WP_EXEC_SERVICE_OBJ :
                            head.kind == WP_ATTACK ? WP_EXEC_ATTACK_OBJ :
                            st.role == UNIT_COMBAT ? WP_EXEC_DEFEND_OBJ : WP_EXEC_FOLLOW_OBJ;
                        emit(op, head.target);
                    }
                    break;
                }
                if (combatRoute && st.nearbyEnemy != 0) {
                    if (emit(WP_EXEC_ATTACK_OBJ, st.nearbyEnemy)) {
                        q.engagedTarget = st.nearbyEnemy; q.engagementOrigin = st.pos;
                    }
                    break;
                }
                if ((harvest || guard) && (arrived || q.actionStarted)) {
                    if (!q.actionStarted) {
                        if (emit(harvest ? WP_EXEC_SCAVENGE_POS : st.role == UNIT_COMBAT ? WP_EXEC_GUARD_POS : WP_EXEC_STOP, 0))
                            q.actionStarted = true;
                    } else if (harvest && q.count > 1 && st.currentCmd == 0 && currentTick - q.dispatchTick >= safeTps / 2) {
                        PopHead(q, true); continue;
                    }
                    break;
                }
                if (IsFormationLeg(head.kind) && arrived && q.count == 1) {
                    if (q.headDispatched && st.currentCmd == 3) {
                        // The native arrival tolerance handles braking. Stop
                        // here only if a fight ended inside the assigned seat.
                        PopHead(q, false);
                    } else if (st.currentCmd == 0 || emit(WP_EXEC_STOP, 0)) {
                        PopHead(q, false);
                    }
                    if (q.count == 0) { RemoveUnit(q.unit); removed = true; }
                    break;
                }
                if (q.headDispatched) {
                    bool advance = arrived;
                    // An idle craft half a second after the order did not take
                    // it yet (a deploy, an AI process holding it, a refused
                    // target): send the same leg again instead of silently
                    // dropping the player's click (T-708: Q worked on one
                    // craft and did nothing on another).
                    if (!advance && st.currentCmd == 0 && currentTick - q.dispatchTick >= safeTps / 2) {
                        if (q.retries < kMaxOrderRetries) {
                            ++q.retries;
                            q.headDispatched = false;
                            q.hasExpectedCommand = false;
                            break;
                        }
                        NoteDrop(q, DROP_IDLE, st.currentCmd);
                        advance = true;
                    }
                    if (!advance) {
                        const float px = st.pos.x - q.progressPosition.x, pz = st.pos.z - q.progressPosition.z;
                        const bool progress = IsFormationLeg(head.kind)
                            ? px * px + pz * pz > 4.0f : distSq + 4.0f < q.lastDistSq;
                        if (progress) {
                            q.lastDistSq = distSq; q.lastProgressTick = currentTick; q.progressPosition = st.pos;
                        } else if (currentTick - q.lastProgressTick >= stallTicks) {
                            if (IsFormationLeg(head.kind) && q.count == 1 && !emit(WP_EXEC_STOP, 0)) break;
                            NoteDrop(q, DROP_STALL, st.currentCmd);
                            advance = true;
                        }
                    }
                    // A single patrol point holds there instead of vanishing;
                    // the next click then makes it the first cyclic leg.
                    if (advance && arrived && q.count == 1 && head.kind == WP_PATROL) advance = false;
                    if (advance) { PopHead(q, true); continue; }
                } else emit(WP_EXEC_GOTO_POS, 0);
                break;
            }
            if (!removed) ++i;
        }
        return emitted;
    }

    void ConvertHandles(int (*convertFn)(int)) {
        if (!convertFn) return;
        int writeSlot = 0;
        for (int i = 0; i < activeCount_; ++i) {
            UnitQueue q = queues_[i];
            q.unit = convertFn(q.unit);
            if (q.unit == 0) continue;
            for (int n = 0; n < q.count; ++n) {
                if (q.nodes[n].target != 0) {
                    q.nodes[n].target = convertFn(q.nodes[n].target);
                }
            }
            queues_[writeSlot++] = q;
        }
        for (int i = writeSlot; i < activeCount_; ++i) {
            queues_[i] = UnitQueue{};
        }
        activeCount_ = writeSlot;
    }

    // Multiplayer NativeOrderStream lockstep packet codec (max 16 int32 words):
    // w[0] = kNetTag (9)
    // w[1] = op | (kind << 8) | (team << 16)
    // w[2] = quantized X (cm, int32)
    // w[3] = quantized Z (cm, int32)
    // w[4] = targetHandle
    // w[5] = unitCount (1..10)
    // w[6..5+unitCount] = unit handles
    struct NetPacket {
        NetWaypointOp op           = NET_WP_APPEND;
        WaypointKind  kind         = WP_MOVE;
        int           team         = 0;
        Vec3          pos          = {};
        int           targetHandle = 0;
        int           unitCount    = 0;
        int           units[10]    = {};
    };

    static int EncodeNetPacket(const NetPacket &pkt, std::int32_t *outWords, int maxWords = 16) {
        if (!outWords || maxWords < 6 || pkt.unitCount <= 0) return 0;
        const int count = pkt.unitCount > 10 ? 10 : pkt.unitCount;
        if (6 + count > maxWords) return 0;
        outWords[0] = kNetTag;
        outWords[1] = (static_cast<std::int32_t>(pkt.op) & 0xFF) |
                      ((static_cast<std::int32_t>(pkt.kind) & 0xFF) << 8) |
                      ((static_cast<std::int32_t>(pkt.team) & 0xFF) << 16);
        outWords[2] = static_cast<std::int32_t>(std::lround(pkt.pos.x * 100.0f));
        outWords[3] = static_cast<std::int32_t>(std::lround(pkt.pos.z * 100.0f));
        outWords[4] = static_cast<std::int32_t>(pkt.targetHandle);
        outWords[5] = static_cast<std::int32_t>(count);
        for (int i = 0; i < count; ++i) {
            outWords[6 + i] = static_cast<std::int32_t>(pkt.units[i]);
        }
        return 6 + count;
    }

    static bool DecodeNetPacket(const std::int32_t *words, std::size_t wordCount, NetPacket &outPkt) {
        if (!words || wordCount < 6 || words[0] != kNetTag) return false;
        const int op   = words[1] & 0xFF;
        const int kind = (words[1] >> 8) & 0xFF;
        const int team = (words[1] >> 16) & 0xFF;
        const int cnt  = words[5];
        if (op < NET_WP_APPEND || op > NET_WP_POP) return false;
        if (kind < WP_MOVE || kind > WP_FOLLOW) return false;
        if (cnt <= 0 || cnt > 10 || static_cast<std::size_t>(6 + cnt) > wordCount) return false;

        outPkt = NetPacket{};
        outPkt.op           = static_cast<NetWaypointOp>(op);
        outPkt.kind         = static_cast<WaypointKind>(kind);
        outPkt.team         = team;
        outPkt.pos.x        = static_cast<float>(words[2]) * 0.01f;
        outPkt.pos.y        = 0.0f;
        outPkt.pos.z        = static_cast<float>(words[3]) * 0.01f;
        outPkt.targetHandle = words[4];
        outPkt.unitCount    = cnt;
        for (int i = 0; i < cnt; ++i) {
            outPkt.units[i] = words[6 + i];
        }
        return true;
    }
};

// P1-B03: Satellite camera transition, visibility range, native update & object telemetry.
struct SatRenderProfile {
    std::uint64_t frames = 0;
    std::uint64_t transitions = 0;
    std::uint64_t vrvPrepUs = 0;
    std::uint64_t nativeUpdateUs = 0;
    std::uint64_t transitionMaxUs = 0;
    float lastFarPlane = 0.0f;
    std::size_t peakWorldObjects = 0;
    bool wasActive = false;
    void Reset() { *this = {}; }
};
inline SatRenderProfile &SatProfile() { static SatRenderProfile p; return p; }

} } // namespace vrv::satrts
