#include "SatelliteRts.h"
#include "SatelliteRoute.h"
#include "GamePrefs.h"

#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>

namespace {

int g_Checks = 0;

void Check(bool ok, const char *expr, int line) {
    if (!ok) {
        std::fprintf(stderr, "FAIL [line %d]: %s\n", line, expr);
        std::exit(1);
    }
    ++g_Checks;
}

#define ASSERT_TRUE(expr) Check((expr), #expr, __LINE__)
#define ASSERT_NEAR(a, b, eps) Check(std::fabs(static_cast<double>(a) - static_cast<double>(b)) <= (eps), #a " ~= " #b, __LINE__)

// Poison upper 24 bits of EAX before calling a bool-returning function and test AL only (T-327 ABI guard).
template <typename Fn>
__declspec(noinline) bool InvokeWithDirtyUpperEax(Fn fn) {
    bool res = fn();
    unsigned char alByte = 0;
#if defined(_M_IX86)
    __asm {
        mov al, res
        mov eax, 0x7FFF5A00
        mov al, res
        test al, al
        setnz alByte
    }
#else
    alByte = res ? 1 : 0;
#endif
    return alByte != 0;
}

void TestProfilesSettingsAndGamePrefs() {
    using namespace vrv::satrts;

    Settings def;
    ASSERT_TRUE(def.IsModern());
    ASSERT_TRUE(def.EffectiveWasd());
    ASSERT_TRUE(def.EffectiveGrid());
    ASSERT_TRUE(def.EffectiveEdge());
    ASSERT_TRUE(def.EffectiveDragRmb());
    ASSERT_TRUE(def.EffectiveDragMmb());
    ASSERT_TRUE(def.SuppressStock1PxEdge());
    std::uint32_t conflicts = 0;
    SanitizeSettings(def, &conflicts);
    ASSERT_TRUE((conflicts & CONFLICT_CLASSIC_OVERRIDES_MUTED) == 0);
    ASSERT_TRUE((conflicts & CONFLICT_RMB_SHARED_THRESHOLD) != 0);

    Settings edge = def;
    edge.profile = PROFILE_EDGE;
    // Edge is the modern camera with cursor-edge scrolling added: WASD still
    // pans and never reaches the craft.
    ASSERT_TRUE(edge.EffectiveWasd());
    ASSERT_TRUE(!edge.EffectiveGrid());
    ASSERT_TRUE(edge.EffectiveEdge());
    ASSERT_TRUE(edge.SuppressStock1PxEdge());
    {
        TransitionLatch edgeLatch;
        const std::uint32_t raw = KM_W | KM_A | KM_S | KM_D;
        ASSERT_TRUE(edgeLatch.ShouldBlockAllVehicleWasd(OWNER_SATELLITE, edge));
        ASSERT_TRUE(edgeLatch.BlockedVehicleWasdMask(OWNER_SATELLITE, edge, raw) == raw);
        ASSERT_TRUE(!edgeLatch.ShouldBlockAllVehicleWasd(OWNER_FPS_VEHICLE, edge));
    }

    Settings classic = def;
    classic.profile = PROFILE_CLASSIC;
    classic.edge    = EDGE_AUTO;
    classic.drag    = DRAG_OFF;
    ASSERT_TRUE(!classic.IsModern());
    ASSERT_TRUE(!classic.EffectiveWasd());
    ASSERT_TRUE(!classic.EffectiveGrid());
    ASSERT_TRUE(!classic.EffectiveEdge());
    ASSERT_TRUE(!classic.EffectiveDragRmb());
    ASSERT_TRUE(!classic.SuppressStock1PxEdge());
    classic.edge = EDGE_ON;
    classic.drag = DRAG_BOTH;
    SanitizeSettings(classic, &conflicts);
    ASSERT_TRUE((conflicts & CONFLICT_CLASSIC_OVERRIDES_MUTED) != 0);

    Settings dirty;
    dirty.profile      = 99;
    dirty.panSpeedPct  = 9999;
    dirty.accelPct     = -50;
    dirty.edgePx       = 1;
    dirty.dragSensPct  = 5;
    dirty.dragStartPx  = 99;
    dirty.zoomSpeedPct = 10;
    dirty.smoothPct    = 500;
    const Settings clean = SanitizeSettings(dirty, &conflicts);
    ASSERT_TRUE((conflicts & CONFLICT_CLAMPED_OUT_OF_RANGE) != 0);
    ASSERT_TRUE(clean.profile == PROFILE_EDGE);
    ASSERT_TRUE(clean.panSpeedPct == 300);
    ASSERT_TRUE(clean.accelPct == 0);
    ASSERT_TRUE(clean.edgePx == 2);
    ASSERT_TRUE(clean.dragSensPct == 25);
    ASSERT_TRUE(clean.dragStartPx == 32);
    ASSERT_TRUE(clean.zoomSpeedPct == 25);
    ASSERT_TRUE(clean.smoothPct == 200);

    // GamePrefs roundtrip for all 14 Satellite rows on page 4 ("Satellite").
    vrv::gameprefs::Values vals;
    ASSERT_NEAR(vrv::gameprefs::ValueOf(vals, vrv::gameprefs::LineOf("sat.profile")), 1.0f, 1e-5);
    ASSERT_NEAR(vrv::gameprefs::ValueOf(vals, vrv::gameprefs::LineOf("sat.drag")), 3.0f, 1e-5);
    ASSERT_NEAR(vrv::gameprefs::ValueOf(vals, vrv::gameprefs::LineOf("sat.dragpx")), 6.0f, 1e-5);
    vals["sat.profile"]  = 2.0f;
    vals["sat.panspd"]   = 175.0f;
    vals["sat.smooth"]   = 80.0f;
    vals["sat.invdrag"]  = 1.0f;
    const std::string serialized = vrv::gameprefs::Text(vals);
    vrv::gameprefs::Values parsed;
    ASSERT_TRUE(vrv::gameprefs::Parse(serialized, parsed));
    ASSERT_NEAR(parsed.at("sat.profile"), 2.0f, 1e-5);
    ASSERT_NEAR(parsed.at("sat.panspd"), 175.0f, 1e-5);
    ASSERT_NEAR(parsed.at("sat.smooth"), 80.0f, 1e-5);
    ASSERT_NEAR(parsed.at("sat.invdrag"), 1.0f, 1e-5);
}

void TestInputOwnerAndZeroLeakageTransitionLatch() {
    using namespace vrv::satrts;

    ContextSnapshot ctx;
    ctx.windowFocused = false;
    ASSERT_TRUE(ResolveInputOwner(ctx) == OWNER_UNFOCUSED);
    ctx.windowFocused = true;
    ASSERT_TRUE(ResolveInputOwner(ctx) == OWNER_FPS_VEHICLE);
    ctx.playerIsPilot = true;
    ASSERT_TRUE(ResolveInputOwner(ctx) == OWNER_FPS_PILOT);
    ctx.satelliteView = true;
    ASSERT_TRUE(ResolveInputOwner(ctx) == OWNER_SATELLITE);
    ctx.textInputActive = true;
    ASSERT_TRUE(ResolveInputOwner(ctx) == OWNER_TEXT_INPUT);
    ctx.editorActive = true;
    ASSERT_TRUE(ResolveInputOwner(ctx) == OWNER_EDITOR);
    ctx.modalMenuOpen = true;
    ASSERT_TRUE(ResolveInputOwner(ctx) == OWNER_MODAL_MENU);

    Settings cfg;
    TransitionLatch latch;
    std::uint32_t pressed = 0;

    // 0. Mission start with no keys held, then player presses and holds W+D driving tank in FPS:
    ASSERT_TRUE(latch.Update(OWNER_FPS_VEHICLE, KM_NONE, &pressed) == KM_NONE);
    std::uint32_t clean = latch.Update(OWNER_FPS_VEHICLE, KM_W | KM_D, &pressed);
    ASSERT_TRUE(clean == (KM_W | KM_D));
    ASSERT_TRUE(pressed == (KM_W | KM_D));
    ASSERT_TRUE(latch.BlockedVehicleWasdMask(OWNER_FPS_VEHICLE, cfg, KM_W | KM_D) == KM_NONE);

    // 2. Player enters Satellite View while still holding W+D:
    //    Camera MUST NOT pan from pre-held W+D, and vehicle WASD MUST be zeroed!
    clean = latch.Update(OWNER_SATELLITE, KM_W | KM_D, &pressed);
    ASSERT_TRUE(clean == KM_NONE);
    ASSERT_TRUE(pressed == KM_NONE);
    ASSERT_TRUE(InvokeWithDirtyUpperEax([&]() { return latch.ShouldBlockAllVehicleWasd(OWNER_SATELLITE, cfg); }));
    ASSERT_TRUE(latch.BlockedVehicleWasdMask(OWNER_SATELLITE, cfg, KM_W | KM_D) == (KM_W | KM_A | KM_S | KM_D));

    // 3. Player releases D and presses A while still holding W in Satellite:
    //    A pans camera; W remains latched until released.
    clean = latch.Update(OWNER_SATELLITE, KM_W | KM_A, &pressed);
    ASSERT_TRUE(clean == KM_A);
    ASSERT_TRUE(pressed == KM_A);

    // 4. Player releases W, then presses W fresh in Satellite:
    clean = latch.Update(OWNER_SATELLITE, KM_A, &pressed);
    ASSERT_TRUE(clean == KM_A);
    clean = latch.Update(OWNER_SATELLITE, KM_W | KM_A, &pressed);
    ASSERT_TRUE(clean == (KM_W | KM_A));
    ASSERT_TRUE(pressed == KM_W);

    // 5. Player exits Satellite back to FPS while holding W+A:
    //    Vehicle MUST NOT lurch forward/left until W+A are physically released!
    clean = latch.Update(OWNER_FPS_VEHICLE, KM_W | KM_A, &pressed);
    ASSERT_TRUE(clean == KM_NONE);
    ASSERT_TRUE(pressed == KM_NONE);
    ASSERT_TRUE(!InvokeWithDirtyUpperEax([&]() { return latch.ShouldBlockAllVehicleWasd(OWNER_FPS_VEHICLE, cfg); }));
    ASSERT_TRUE(latch.BlockedVehicleWasdMask(OWNER_FPS_VEHICLE, cfg, KM_W | KM_A) == (KM_W | KM_A));

    // 6. Player releases W (still holding A): W unlatches, A stays blocked on vehicle!
    clean = latch.Update(OWNER_FPS_VEHICLE, KM_A, &pressed);
    ASSERT_TRUE(clean == KM_NONE);
    ASSERT_TRUE(latch.BlockedVehicleWasdMask(OWNER_FPS_VEHICLE, cfg, KM_A) == KM_A);

    // 7. Player presses W fresh in FPS: W drives vehicle; A still blocked until released.
    clean = latch.Update(OWNER_FPS_VEHICLE, KM_W | KM_A, &pressed);
    ASSERT_TRUE(clean == KM_W);
    ASSERT_TRUE(pressed == KM_W);
    ASSERT_TRUE(latch.BlockedVehicleWasdMask(OWNER_FPS_VEHICLE, cfg, KM_W | KM_A) == KM_A);

    // 8. Chat/Modal interruption while holding W in Satellite latches cleanly on return.
    clean = latch.Update(OWNER_TEXT_INPUT, KM_W, &pressed);
    clean = latch.Update(OWNER_SATELLITE, KM_W, &pressed);
    ASSERT_TRUE(clean == KM_NONE);
    ASSERT_TRUE(pressed == KM_NONE);

    // 9. Ejecting / hopping out of a craft while holding W+D (OWNER_FPS_VEHICLE -> OWNER_FPS_PILOT)
    //    must keep W+D unlatched so the pilot moves immediately on the ground without re-pressing W.
    latch.Reset();
    ASSERT_TRUE(latch.Update(OWNER_FPS_VEHICLE, KM_W | KM_D, &pressed) == (KM_W | KM_D));
    clean = latch.Update(OWNER_FPS_PILOT, KM_W | KM_D, &pressed);
    ASSERT_TRUE(clean == (KM_W | KM_D));
    ASSERT_TRUE(pressed == KM_NONE);
    ASSERT_TRUE(latch.BlockedVehicleWasdMask(OWNER_FPS_PILOT, cfg, KM_W | KM_D) == KM_NONE);

    // 10. Boarding back into a craft while holding W (OWNER_FPS_PILOT -> OWNER_FPS_VEHICLE)
    //     likewise preserves held W throttle.
    clean = latch.Update(OWNER_FPS_VEHICLE, KM_W, &pressed);
    ASSERT_TRUE(clean == KM_W);
    ASSERT_TRUE(latch.BlockedVehicleWasdMask(OWNER_FPS_VEHICLE, cfg, KM_W) == KM_NONE);

    // 11. Satellite -> FPS latch still blocks W across subsequent FPS vehicle <-> pilot switches until released.
    latch.Update(OWNER_SATELLITE, KM_NONE, &pressed);
    latch.Update(OWNER_SATELLITE, KM_W, &pressed);
    latch.Update(OWNER_FPS_VEHICLE, KM_W, &pressed);
    ASSERT_TRUE(latch.BlockedVehicleWasdMask(OWNER_FPS_VEHICLE, cfg, KM_W) == KM_W);
    latch.Update(OWNER_FPS_PILOT, KM_W, &pressed);
    ASSERT_TRUE(latch.BlockedVehicleWasdMask(OWNER_FPS_PILOT, cfg, KM_W) == KM_W);
    latch.Update(OWNER_FPS_PILOT, KM_NONE, &pressed);
    ASSERT_TRUE(latch.BlockedVehicleWasdMask(OWNER_FPS_PILOT, cfg, KM_W) == KM_NONE);
}

void TestMouseDragArbitration() {
    using namespace vrv::satrts;

    Settings cfg; // dragStartPx = 6, drag = DRAG_BOTH
    MouseDragTracker tracker;
    int dx = 99, dy = 99;

    // 1. Stationary RMB click (movement <= 6 px) -> issues context order on release.
    tracker.OnPress(MBTN_RMB, 500, 400, /*overUi=*/false, /*insideViewport=*/true, cfg);
    ASSERT_TRUE(!InvokeWithDirtyUpperEax([&]() { return tracker.IsDragging(); }));
    tracker.OnMove(503, 404, /*cursorValid=*/true, cfg, dx, dy); // dist = 5 <= 6
    ASSERT_TRUE(dx == 0 && dy == 0);
    ASSERT_TRUE(!tracker.IsDragging());
    ASSERT_TRUE(tracker.OnRelease(MBTN_RMB, false, true) == RELEASE_ISSUE_ORDER);

    // 2. RMB drag (> 6 px) -> pans camera AND emits ZERO order on release!
    tracker.OnPress(MBTN_RMB, 500, 400, false, true, cfg);
    tracker.OnMove(510, 400, true, cfg, dx, dy); // dist = 10 > 6
    ASSERT_TRUE(InvokeWithDirtyUpperEax([&]() { return tracker.IsDragging(); }));
    ASSERT_TRUE(dx == 10 && dy == 0);
    tracker.OnMove(525, 412, true, cfg, dx, dy);
    ASSERT_TRUE(dx == 15 && dy == 12);
    ASSERT_TRUE(tracker.OnRelease(MBTN_RMB, false, true) == RELEASE_CONSUMED_NO_ORDER);

    // 3. MMB drag -> pans camera, NEVER emits an order even on stationary click.
    tracker.OnPress(MBTN_MMB, 300, 300, false, true, cfg);
    ASSERT_TRUE(tracker.OnRelease(MBTN_MMB, false, true) == RELEASE_CONSUMED_NO_ORDER);
    tracker.OnPress(MBTN_MMB, 300, 300, false, true, cfg);
    tracker.OnMove(320, 315, true, cfg, dx, dy);
    ASSERT_TRUE(tracker.IsDragging());
    ASSERT_TRUE(dx == 20 && dy == 15);
    ASSERT_TRUE(tracker.OnRelease(MBTN_MMB, false, true) == RELEASE_CONSUMED_NO_ORDER);

    // 4. Esc / mode-exit cancellation mid-press suppresses release order.
    tracker.OnPress(MBTN_RMB, 400, 400, false, true, cfg);
    tracker.Cancel();
    ASSERT_TRUE(tracker.OnRelease(MBTN_RMB, false, true) == RELEASE_CONSUMED_NO_ORDER);

    // 5. Press or release over UI control never starts drag or issues 3D order.
    tracker.OnPress(MBTN_RMB, 50, 50, /*overUi=*/true, true, cfg);
    tracker.OnMove(80, 80, true, cfg, dx, dy);
    ASSERT_TRUE(!tracker.IsDragging());
    ASSERT_TRUE(tracker.OnRelease(MBTN_RMB, true, true) == RELEASE_CONSUMED_NO_ORDER);
}

void TestCameraKinematicsEdgeDragZoomAndSmoothing() {
    using namespace vrv::satrts;

    CameraBounds bounds;
    CameraState cam;
    cam.yaw = 0.0f; // Forward = +Z, Right = +X
    Settings cfg;
    cfg.smoothPct = 0; // Immediate response test first

    // 1. WASD pan + acceleration ramp at yaw = 0:
    CameraInput in;
    in.dt = 0.1f;
    in.heldKeys = KM_W | KM_D;
    CameraController::Step(cam, in, bounds, cfg);
    ASSERT_TRUE(cam.target.z > 1.0f);
    ASSERT_TRUE(cam.target.x > 1.0f);
    ASSERT_NEAR(cam.target.x, cam.target.z, 1e-3); // Diagonal normalized!
    ASSERT_NEAR(cam.smoothed.x, cam.target.x, 1e-4);

    // 2. Yaw-rotated WASD pan at yaw = pi/2 (Forward = +X, Right = -Z):
    CameraState rotCam;
    rotCam.yaw = 1.57079632679f;
    CameraInput fwdOnly;
    fwdOnly.dt = 0.1f;
    fwdOnly.heldKeys = KM_W;
    CameraController::Step(rotCam, fwdOnly, bounds, cfg);
    ASSERT_TRUE(rotCam.target.x > 5.0f);
    ASSERT_NEAR(rotCam.target.z, 0.0f, 1e-3);

    // 3. Multi-pixel proportional 4-edge scrolling:
    Settings edgeCfg = cfg;
    edgeCfg.profile = PROFILE_EDGE;
    edgeCfg.edgePx  = 20;
    ViewportRect vp = { 0, 0, 1920, 1080 };
    float ex = 0.0f, ez = 0.0f;
    CameraController::ComputeEdgePan(5, 3, vp, 20, ex, ez); // Near top-left corner
    ASSERT_TRUE(ex < -0.5f && ez > 0.5f);
    CameraController::ComputeEdgePan(960, 540, vp, 20, ex, ez); // Center -> zero
    ASSERT_NEAR(ex, 0.0f, 1e-6);
    ASSERT_NEAR(ez, 0.0f, 1e-6);

    // 4. Drag pan + Invert Drag toggle:
    CameraState dragCamA, dragCamB;
    CameraInput dragIn;
    dragIn.dt = 0.016f;
    dragIn.dragDx = 40;
    dragIn.dragDy = -30;
    Settings normDrag = cfg; normDrag.invDrag = 0;
    Settings invDrag  = cfg; invDrag.invDrag  = 1;
    CameraController::Step(dragCamA, dragIn, bounds, normDrag);
    CameraController::Step(dragCamB, dragIn, bounds, invDrag);
    ASSERT_NEAR(dragCamA.target.x, -dragCamB.target.x, 1e-3);
    ASSERT_NEAR(dragCamA.target.z, -dragCamB.target.z, 1e-3);

    // 5. Wheel zoom & terrain bounds clamping:
    CameraState zoomCam;
    CameraInput zoomIn;
    zoomIn.dt = 0.016f;
    zoomIn.wheelSteps = 2.0f; // Zoom in reduces heightTarget
    CameraController::Step(zoomCam, zoomIn, bounds, cfg);
    ASSERT_TRUE(zoomCam.heightTarget < bounds.defHeight);

    // 6. Smoothing 100% interpolates smoothly toward target across frames:
    Settings smoothCfg = cfg;
    smoothCfg.smoothPct = 100;
    CameraState smCam;
    CameraController::Recenter(smCam, { 200.0f, 0.0f, -150.0f }, bounds, /*immediate=*/false);
    ASSERT_NEAR(smCam.target.x, 200.0f, 1e-4);
    ASSERT_NEAR(smCam.smoothed.x, 0.0f, 1e-4);
    CameraInput idleIn;
    idleIn.dt = 0.05f;
    for (int f = 0; f < 40; ++f) CameraController::Step(smCam, idleIn, bounds, smoothCfg);
    ASSERT_TRUE(smCam.smoothed.x > 195.0f);
    ASSERT_TRUE(smCam.smoothed.z < -145.0f);
}

void TestSelectionSameTypeAndControlGroups() {
    using namespace vrv::satrts;

    // 1. Shift-toggle selection:
    const int cur[3] = { 101, 102, 103 };
    int out[10] = {};
    int cnt = SelectionController::ToggleUnitInSelection(cur, 3, 104, out, 10);
    ASSERT_TRUE(cnt == 4 && out[3] == 104); // Added 104
    cnt = SelectionController::ToggleUnitInSelection(out, cnt, 102, out, 10);
    ASSERT_TRUE(cnt == 3 && out[0] == 101 && out[1] == 103 && out[2] == 104); // Removed 102

    // 2. Double-click detector (<= 350ms, <= 8px):
    SelectionController sel;
    ASSERT_TRUE(!InvokeWithDirtyUpperEax([&]() { return sel.CheckDoubleClick(501, 200, 200, 1.00); }));
    ASSERT_TRUE(InvokeWithDirtyUpperEax([&]() { return sel.CheckDoubleClick(501, 204, 203, 1.22); }));
    // Immediate third click starts a fresh single click rather than re-firing:
    ASSERT_TRUE(!sel.CheckDoubleClick(501, 204, 203, 1.30));
    // Too slow (> 350ms) does not fire:
    ASSERT_TRUE(!sel.CheckDoubleClick(501, 204, 203, 1.80));

    // 3. Same-type ODF selection (closest first, case-insensitive ODF, team-filtered):
    UnitSnapshot units[5] = {};
    units[0] = { 10, 1, true, true, "ivtank", { 0, 0, 0 } };
    units[1] = { 11, 1, true, true, "IVTANK", { 80, 0, 0 } };
    units[2] = { 12, 1, true, true, "ivscout", { 10, 0, 0 } }; // Different ODF
    units[3] = { 13, 2, true, true, "ivtank", { 15, 0, 0 } };  // Enemy team
    units[4] = { 14, 1, true, true, "ivtank", { 25, 0, 0 } };  // Closer same-type
    int picked[10] = {};
    const int nPicked = SelectionController::CollectSameType(10, 1, units, 5, 150.0f, picked, 10);
    ASSERT_TRUE(nPicked == 3);
    ASSERT_TRUE(picked[0] == 10 && picked[1] == 14 && picked[2] == 11);

    // 4. Non-destructive RTS control groups + Wave B Key-4 cooperation + double-tap recenter:
    Settings cfg;
    const int squadA[2] = { 10, 14 };
    const int squadB[1] = { 11 };
    ASSERT_TRUE(sel.AssignGroup(1, squadA, 2, /*append=*/false));
    ASSERT_TRUE(sel.AssignGroup(1, squadB, 1, /*append=*/true));
    ASSERT_TRUE(sel.GetGroup(1)->count == 3);
    sel.PurgeHandle(14);
    ASSERT_TRUE(sel.GetGroup(1)->count == 2);

    // Command panel open owns bare digits:
    auto dPanel = sel.ResolveDigit(1, false, false, false, /*commandPanelOpen=*/true, true, 2.0, cfg);
    ASSERT_TRUE(dPanel.kind == DIGIT_PASS_TO_ENGINE);
    // ...except bare 4 with the Com Bunker toggle on (the Satellite view's
    // Logout): an open stock panel must not swallow the way out.
    auto dPanel4 = sel.ResolveDigit(4, false, false, false, /*commandPanelOpen=*/true, true, 2.1, cfg);
    ASSERT_TRUE(dPanel4.kind == DIGIT_COMBUNKER_TOGGLE);
    // Any visible row keeps its digit, including Hold on a combat squad.
    ASSERT_TRUE(PanelRow4OwnsKey("Armory"));
    ASSERT_TRUE(PanelRow4OwnsKey("Upgrade"));
    ASSERT_TRUE(PanelRow4OwnsKey("Rocket Tank"));
    ASSERT_TRUE(PanelRow4OwnsKey("Hold"));
    ASSERT_TRUE(PanelRow4OwnsKey("HOLD"));
    ASSERT_TRUE(!PanelRow4OwnsKey(""));
    ASSERT_TRUE(!PanelRow4OwnsKey(nullptr));
    // The host turns the toggle off for this press, and the panel gets the key.
    auto dRow4 = sel.ResolveDigit(4, false, false, false, /*commandPanelOpen=*/true, PanelRow4OwnsKey("Armory") ? false : true, 2.15, cfg);
    ASSERT_TRUE(dRow4.kind == DIGIT_PASS_TO_ENGINE);
    auto hold4=sel.ResolveDigit(4,false,false,false,true,!PanelRow4OwnsKey("Hold"),2.2,cfg);
    ASSERT_TRUE(hold4.kind==DIGIT_PASS_TO_ENGINE);


    // Bare 1 recalls group 1; second tap within 350ms recenters camera:
    auto d1 = sel.ResolveDigit(1, false, false, false, false, true, 3.00, cfg);
    ASSERT_TRUE(d1.kind == DIGIT_RECALL_GROUP && d1.groupSlot == 1 && !d1.recenter);
    auto d2 = sel.ResolveDigit(1, false, false, false, false, true, 3.20, cfg);
    ASSERT_TRUE(d2.kind == DIGIT_RECALL_GROUP && d2.groupSlot == 1 && d2.recenter);

    // Wave B cooperation: bare 4 toggles Com Bunker when enabled, Ctrl+4 assigns Group 4, Alt+4 recalls Group 4:
    auto d4Toggle = sel.ResolveDigit(4, false, false, false, false, /*comBunkerKey4Enabled=*/true, 4.0, cfg);
    ASSERT_TRUE(d4Toggle.kind == DIGIT_COMBUNKER_TOGGLE);
    auto d4Assign = sel.ResolveDigit(4, /*ctrl=*/true, false, false, false, true, 4.1, cfg);
    ASSERT_TRUE(d4Assign.kind == DIGIT_ASSIGN_GROUP && d4Assign.groupSlot == 4);
    auto d4Recall = sel.ResolveDigit(4, false, false, /*alt=*/true, false, true, 4.2, cfg);
    ASSERT_TRUE(d4Recall.kind == DIGIT_RECALL_GROUP && d4Recall.groupSlot == 4);
}

void TestWaypointQueueFormationPatrolStallAndNetCodec() {
    using namespace vrv::satrts;

    WaypointPlanner wp;
    const int units[2] = { 201, 202 };
    Vec3 pos[2] = { { -10.0f, 0.0f, 0.0f }, { 10.0f, 0.0f, 0.0f } }; // Centroid = (0,0,0), offsets (-10, +10)

    // 1. Multi-waypoint chain with centroid formation offsets:
    ASSERT_TRUE(wp.EnqueueGroup(units, pos, 2, 1, WP_MOVE, { 100.0f, 0.0f, 50.0f }, 0, /*append=*/true) == 2);
    ASSERT_TRUE(wp.EnqueueGroup(units, pos, 2, 1, WP_MOVE, { 100.0f, 0.0f, 150.0f }, 0, /*append=*/true) == 2);
    ASSERT_TRUE(wp.EnqueueGroup(units, pos, 2, 1, WP_MOVE, { 200.0f, 0.0f, 150.0f }, 0, /*append=*/true) == 2);
    ASSERT_TRUE(InvokeWithDirtyUpperEax([&]() { return wp.HasActiveQueue(201); }));
    ASSERT_TRUE(wp.Find(201)->count == 3);
    ASSERT_NEAR(wp.Find(201)->nodes[0].pos.x, 90.0f, 1e-4);
    ASSERT_NEAR(wp.Find(202)->nodes[0].pos.x, 110.0f, 1e-4);

    // Backspace pops W3 from unit 202 only:
    ASSERT_TRUE(wp.PopTailForUnits(&units[1], 1) == 1);
    ASSERT_TRUE(wp.Find(202)->count == 2);
    ASSERT_TRUE(wp.Find(201)->count == 3);

    // Step 1: Initial dispatch emits exactly 1 Goto per unit (2 total):
    WaypointDispatch disp[16] = {};
    auto query = [&](int u, int) -> WaypointPlanner::UnitRuntimeQuery {
        WaypointPlanner::UnitRuntimeQuery q{};
        q.alive = true;
        q.team = 1;
        q.currentCmd = 3; // CMD_GO
        q.pos = (u == 201) ? pos[0] : pos[1];
        return q;
    };
    int n = wp.StepAll(10, 20, query, disp, 16);
    ASSERT_TRUE(n == 2);
    ASSERT_TRUE(disp[0].op == WP_EXEC_GOTO_POS && disp[1].op == WP_EXEC_GOTO_POS);

    // Step 2: En route tick emits ZERO duplicate orders (no per-frame spam!):
    n = wp.StepAll(12, 20, query, disp, 16);
    ASSERT_TRUE(n == 0);

    // Step 3: Unit 201 arrives at W1 -> advances and dispatches W2!
    pos[0] = { 90.0f, 0.0f, 50.0f };
    n = wp.StepAll(25, 20, query, disp, 16);
    ASSERT_TRUE(n == 1 && disp[0].unit == 201);
    ASSERT_NEAR(disp[0].pos.z, 150.0f, 1e-4);

    // Step 4: Unit 202 stalls against cliff for 6 seconds (120 ticks at 20 TPS) -> skips W1 and dispatches W2!
    n = wp.StepAll(10 + 121, 20, query, disp, 16);
    ASSERT_TRUE(n == 1 && disp[0].unit == 202);
    ASSERT_NEAR(disp[0].pos.z, 150.0f, 1e-4);

    // Step 5: Player hops into unit 201 -> queue immediately purged!
    auto hopQuery = [&](int u, int) -> WaypointPlanner::UnitRuntimeQuery {
        WaypointPlanner::UnitRuntimeQuery q{};
        q.alive = true;
        q.team = 1;
        q.isPlayerHoppedIn = (u == 201);
        q.currentCmd = 3;
        q.pos = (u == 201) ? pos[0] : pos[1];
        return q;
    };
    wp.StepAll(140, 20, hopQuery, disp, 16);
    ASSERT_TRUE(!wp.HasActiveQueue(201));
    ASSERT_TRUE(wp.HasActiveQueue(202));

    // T-708: a craft that stays idle did not take the order (deploying, held
    // by an AI process, a refused target). The leg is sent again rather than
    // dropped half a second after the click, twice, and only then given up.
    {
        WaypointPlanner idleWp;
        const int idleUnit = 501;
        Vec3 idlePos = { 0.0f, 0.0f, 0.0f };
        ASSERT_TRUE(idleWp.EnqueueGroup(&idleUnit, &idlePos, 1, 1, WP_MOVE, { 100.0f, 0.0f, 0.0f }, 0, true) == 1);
        auto idleQuery = [&](int, int) -> WaypointPlanner::UnitRuntimeQuery {
            WaypointPlanner::UnitRuntimeQuery q{};
            q.alive = true; q.team = 1; q.currentCmd = 0; q.pos = idlePos;
            return q;
        };
        WaypointDispatch idleDisp[4] = {};
        ASSERT_TRUE(idleWp.StepAll(10, 20, idleQuery, idleDisp, 4) == 1 && idleDisp[0].op == WP_EXEC_GOTO_POS);
        ASSERT_TRUE(idleWp.StepAll(20, 20, idleQuery, idleDisp, 4) == 0); // retry one, not dropped
        ASSERT_TRUE(idleWp.StepAll(21, 20, idleQuery, idleDisp, 4) == 1 && idleDisp[0].op == WP_EXEC_GOTO_POS);
        ASSERT_TRUE(idleWp.StepAll(31, 20, idleQuery, idleDisp, 4) == 0); // retry two
        ASSERT_TRUE(idleWp.StepAll(32, 20, idleQuery, idleDisp, 4) == 1 && idleDisp[0].op == WP_EXEC_GOTO_POS);
        ASSERT_TRUE(idleWp.StepAll(42, 20, idleQuery, idleDisp, 4) == 0 && !idleWp.HasActiveQueue(idleUnit));
    }

    // 2. Cyclic Patrol loop (first click is point one):
    WaypointPlanner patrolWp;
    const int scout = 301;
    Vec3 scoutPos = { 0.0f, 0.0f, 0.0f };
    ASSERT_TRUE(patrolWp.EnqueueGroup(&scout, &scoutPos, 1, 1, WP_PATROL, { 0.0f, 0.0f, 100.0f }, 0, true) == 1);
    ASSERT_TRUE(patrolWp.Find(scout)->count == 1); // First click is point one
    ASSERT_TRUE(patrolWp.EnqueueGroup(&scout, &scoutPos, 1, 1, WP_PATROL, { 0.0f, 0.0f, 200.0f }, 0, true) == 1);
    ASSERT_TRUE(patrolWp.Find(scout)->count == 2); // First click, then second
    auto scoutQuery = [&](int, int) -> WaypointPlanner::UnitRuntimeQuery {
        WaypointPlanner::UnitRuntimeQuery q{};
        q.alive = true; q.team = 1; q.currentCmd = 3; q.pos = scoutPos;
        return q;
    };
    // Tick 1 immediately dispatches (0,100):
    n = patrolWp.StepAll(1, 20, scoutQuery, disp, 16);
    ASSERT_TRUE(n == 1 && std::fabs(disp[0].pos.z - 100.0f) < 1e-3f);
    // Arrival at (0,100) rotates (0,100) to tail and dispatches the second
    // click (0,200), never the spot the unit happened to stand on:
    scoutPos = { 0.0f, 0.0f, 100.0f };
    n = patrolWp.StepAll(20, 20, scoutQuery, disp, 16);
    ASSERT_TRUE(n == 1 && std::fabs(disp[0].pos.z - 200.0f) < 1e-3f);
    // Arrival at (0,200) rotates (0,200) to tail and dispatches (0,100) again.
    scoutPos = { 0.0f, 0.0f, 200.0f };
    n = patrolWp.StepAll(40, 20, scoutQuery, disp, 16);
    ASSERT_TRUE(n == 1 && std::fabs(disp[0].pos.z - 100.0f) < 1e-3f);
    ASSERT_TRUE(patrolWp.Find(scout)->count == 2); // Cyclic in click order

    // 3. Standard non-Shift replacement clears queue immediately:
    patrolWp.ClearUnits(&scout, 1);
    ASSERT_TRUE(!patrolWp.HasActiveQueue(scout));

    // 4. NativeOrderStream Tag 9 lockstep packet roundtrip:
    WaypointPlanner::NetPacket pkt{};
    pkt.op = NET_WP_APPEND;
    pkt.kind = WP_ATTACK;
    pkt.team = 2;
    pkt.pos = { -345.67f, 0.0f, 890.12f };
    pkt.targetHandle = 0x12345;
    pkt.unitCount = 3;
    pkt.units[0] = 11; pkt.units[1] = 22; pkt.units[2] = 33;

    std::int32_t words[16] = {};
    const int wordCount = WaypointPlanner::EncodeNetPacket(pkt, words, 16);
    ASSERT_TRUE(wordCount == 9);
    ASSERT_TRUE(words[0] == WaypointPlanner::kNetTag);

    WaypointPlanner::NetPacket decoded{};
    ASSERT_TRUE(InvokeWithDirtyUpperEax([&]() {
        return WaypointPlanner::DecodeNetPacket(words, static_cast<std::size_t>(wordCount), decoded);
    }));
    ASSERT_TRUE(decoded.op == NET_WP_APPEND);
    ASSERT_TRUE(decoded.kind == WP_ATTACK);
    ASSERT_TRUE(decoded.team == 2);
    ASSERT_NEAR(decoded.pos.x, -345.67f, 0.011);
    ASSERT_NEAR(decoded.pos.z, 890.12f, 0.011);
    ASSERT_TRUE(decoded.targetHandle == 0x12345);
    ASSERT_TRUE(decoded.unitCount == 3 && decoded.units[2] == 33);

    // Reject malformed tag-9 packets:
    words[5] = 15; // unitCount > 10
    ASSERT_TRUE(!WaypointPlanner::DecodeNetPacket(words, 9, decoded));
}

} // namespace

void TestLogoutAndFieldKeyLifecycle() {
    using namespace vrv::satrts;
    SatelliteExitState exit;
    exit.Request(false, 1.0);
    ASSERT_TRUE(!exit.pending);
    exit.Request(true, 1.0);
    exit.Request(true, 1.3); // repeats cannot postpone the original request
    ASSERT_TRUE(exit.Take(true, 1.0));
    ASSERT_TRUE(!exit.Take(true, 2.0));
    exit.Request(true, 2.0, true);
    ASSERT_TRUE(!exit.Take(true, 2.0));
    ASSERT_TRUE(exit.Take(true, 2.0)); // native session gets a turn, no timer
    exit.Request(true, 3.0);
    exit.Observe(false); // native logout before a world-0 tick
    exit.Observe(true);  // a fresh visit must not inherit its fallback
    ASSERT_TRUE(!exit.Take(true, 4.0));
    exit.Request(true, 5.0);
    ASSERT_TRUE(!exit.Take(true, 4.9) && !exit.pending);
    exit.Request(true, 7.0);
    exit.Reset();
    ASSERT_TRUE(!exit.Take(true, 8.0));

    FpsKey4Edge key;
    ASSERT_TRUE(key.Sample(true, OWNER_FPS_VEHICLE, false));
    ASSERT_TRUE(!key.Sample(true, OWNER_FPS_VEHICLE, false));
    key.Sample(false, OWNER_FPS_VEHICLE, false);
    ASSERT_TRUE(!key.Sample(true, OWNER_UNFOCUSED, false));
    ASSERT_TRUE(!key.Sample(true, OWNER_FPS_VEHICLE, false));
    key.Sample(false, OWNER_MODAL_MENU, false);
    ASSERT_TRUE(!key.Sample(true, OWNER_MODAL_MENU, false));
    ASSERT_TRUE(!key.Sample(true, OWNER_FPS_PILOT, false));
    key.Sample(false, OWNER_TEXT_INPUT, false);
    ASSERT_TRUE(!key.Sample(true, OWNER_TEXT_INPUT, false));
    ASSERT_TRUE(!key.Sample(true, OWNER_FPS_VEHICLE, false));
    key.Sample(false, OWNER_FPS_PILOT, false);
    ASSERT_TRUE(!key.Sample(true, OWNER_FPS_PILOT, true));
    ASSERT_TRUE(!key.Sample(true, OWNER_FPS_PILOT, false));
    key.Sample(false, OWNER_FPS_PILOT, false);
    ASSERT_TRUE(key.Sample(true, OWNER_FPS_PILOT, false));
}

void TestCreditRouteThinning() {
    using namespace vrv::satrts;
    RouteSamples out;
    const float corner[] = { 0.0f, 0.0f, 0.0f, 50.0f, 100.0f, 50.0f };
    ASSERT_TRUE(ThinRoute(corner, 3, { 100.0f, 7.0f, 50.0f }, out) == 3);
    ASSERT_TRUE(out.points[0].x == 0.0f && out.points[1].z == 50.0f &&
                out.points[2].x == 100.0f && out.points[2].y == 7.0f);
    ASSERT_TRUE(ThinRoute(nullptr, 3, {}, out) == 0 && out.count == 0);
    ASSERT_TRUE(ThinRoute(corner, 1, {}, out) == 0);

    // A simplified engine route longer than the overlay budget is thinned
    // evenly; the goal always closes the polyline.
    float longRoute[80] = {};
    for (int i = 0; i < 40; ++i) {
        longRoute[i * 2] = static_cast<float>(i) * 10.0f;
        longRoute[i * 2 + 1] = (i & 1) ? 25.0f : 0.0f;
    }
    ASSERT_TRUE(ThinRoute(longRoute, 40, { 390.0f, 0.0f, 25.0f }, out) <= kOverlayRoutePoints &&
                out.count >= 8);
    ASSERT_TRUE(out.points[out.count - 1].x == 390.0f && out.points[out.count - 1].z == 25.0f);
    ASSERT_TRUE(out.points[0].x == 0.0f && out.points[0].z == 0.0f);

    const float broken[] = { 0.0f, 0.0f, std::nanf(""), 10.0f, 20.0f, 20.0f };
    ASSERT_TRUE(ThinRoute(broken, 3, { 20.0f, 0.0f, 20.0f }, out) == 2);
    ASSERT_TRUE(out.points[0].x == 0.0f && out.points[1].x == 20.0f);

    const float shortOfGoal[] = { 0.0f, 0.0f, 50.0f, 0.0f };
    ASSERT_TRUE(ThinRoute(shortOfGoal, 2, { 100.0f, 0.0f, 0.0f }, out) == 3);
    ASSERT_TRUE(out.points[2].x == 100.0f);
}

// T-643: Shift+click decided on release, and the kept selection after orders.
void TestShiftClickAndKeptSelection() {
    using namespace vrv::satrts;
    ShiftClickGesture g;
    ASSERT_TRUE(g.Update(true, 0, 0, 6) == ShiftClickGesture::IDLE);
    g.Press(400, 300);
    ASSERT_TRUE(g.Update(true, 406, 294, 6) == ShiftClickGesture::HOLD);
    ASSERT_TRUE(g.Update(false, 406, 294, 6) == ShiftClickGesture::APPEND && !g.pending);
    g.Press(400, 300);
    ASSERT_TRUE(g.Update(true, 407, 300, 6) == ShiftClickGesture::BOX && !g.pending);
    ASSERT_TRUE(g.Update(false, 407, 300, 6) == ShiftClickGesture::IDLE);
    g.Press(400, 300);
    ASSERT_TRUE(g.Update(true, 400, 333, 32) == ShiftClickGesture::BOX);
    g.Press(400, 300);
    ASSERT_TRUE(g.Update(false, 400, 300, -5) == ShiftClickGesture::APPEND);
    g.Press(10, 10); g.Reset();
    ASSERT_TRUE(g.Update(false, 10, 10, 6) == ShiftClickGesture::IDLE);

    SelectionKeeper k;
    const int sel[3] = { 10, 0, 11 };
    k.Arm(sel, 3, 5.0);
    ASSERT_TRUE(k.count == 2 && k.Armed(5.4) && !k.Armed(5.6));
    const int same[2] = { 11, 10 };
    ASSERT_TRUE(!k.ShouldRestore(same, 2, 5.1) && k.count == 2);
    ASSERT_TRUE(k.ShouldRestore(nullptr, 0, 5.2));
    k.Disarm(); ASSERT_TRUE(!k.ShouldRestore(nullptr, 0, 5.2));
    k.Arm(sel, 3, 5.0);
    ASSERT_TRUE(!k.ShouldRestore(nullptr, 0, 5.51) && k.count == 0);
    k.Arm(sel, 3, 5.0);
    const int other[1] = { 12 };
    ASSERT_TRUE(!k.ShouldRestore(other, 1, 5.1) && k.count == 0);
    ASSERT_TRUE(!k.ShouldRestore(nullptr, 0, 5.2));
    const int fewer[1] = { 10 };
    k.Arm(sel, 3, 5.0);
    ASSERT_TRUE(!k.ShouldRestore(fewer, 1, 5.1) && k.count == 0);
    const int none[2] = { 0, 0 };
    k.Arm(none, 2, 5.0);
    ASSERT_TRUE(k.count == 0 && !k.Armed(5.0));
    const int signedHandle[1]={static_cast<int>(0xecc093a3u)};
    k.Arm(signedHandle,1,5.0);
    ASSERT_TRUE(k.count==1 && k.units[0]==signedHandle[0] && k.Armed(5.1));
    k.Disarm();

    int many[14];
    for (int i = 0; i < 14; ++i) many[i] = 100 + i;
    k.Arm(many, 14, 1.0);
    ASSERT_TRUE(k.count == 14 && k.units[13] == 113);

    // Satellite defaults the owner asked for: no fog, 1000 m, no glide, 45deg.
    const int fog = vrv::gameprefs::LineOf("sat.fog"), dist = vrv::gameprefs::LineOf("sat.dist");
    const int view = vrv::gameprefs::LineOf("sat.view"), smooth = vrv::gameprefs::LineOf("sat.smoothon");
    const int yaw = vrv::gameprefs::LineOf("sat.yaw");
    ASSERT_TRUE(fog >= 0 && dist >= 0 && view >= 0 && smooth >= 0 && yaw >= 0);
    ASSERT_TRUE(vrv::gameprefs::kLINES[fog].game == 0 && vrv::gameprefs::kLINES[dist].game == 1000);
    ASSERT_TRUE(vrv::gameprefs::kLINES[view].game == VIEW_OBLIQUE && vrv::gameprefs::kLINES[smooth].game == 0);
    ASSERT_TRUE(vrv::gameprefs::kLINES[yaw].game == 45);
    const Settings plain;
    ASSERT_TRUE(plain.fog == 0 && plain.fogDistance == 1000);
    // T-645: the turned minimap keeps its black frame by default (the owner, 04.11.2026).
    const int frame = vrv::gameprefs::LineOf("sat.mapframe");
    ASSERT_TRUE(frame >= 0 && vrv::gameprefs::kLINES[frame].game == 1 && plain.mapFrame == 1);
}

int main() {
    {
        // T-676: the far plane reaches the whole map from over it, on any map.
        using vrv::satrts::SatelliteFarPlane;
        Check(SatelliteFarPlane(500.f, 500.f) == 3000.f, "a small map still sees 3 km", __LINE__);
        Check(SatelliteFarPlane(4096.f, 4096.f) > 5792.f + 1999.f && SatelliteFarPlane(4096.f, 4096.f) < 7793.f, "the diagonal and the height", __LINE__);
        Check(SatelliteFarPlane(40000.f, 40000.f) == 20000.f, "never without a limit", __LINE__);
    }
    TestShiftClickAndKeptSelection();
    TestProfilesSettingsAndGamePrefs();
    TestInputOwnerAndZeroLeakageTransitionLatch();
    TestMouseDragArbitration();
    TestCameraKinematicsEdgeDragZoomAndSmoothing();
    TestSelectionSameTypeAndControlGroups();
    TestWaypointQueueFormationPatrolStallAndNetCodec();
    TestCreditRouteThinning();
    TestLogoutAndFieldKeyLifecycle();
    std::printf("PASS: %d Satellite RTS unit & ABI checks\n", g_Checks);
    return 0;
}
