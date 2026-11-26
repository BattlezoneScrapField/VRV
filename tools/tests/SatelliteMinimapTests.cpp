// Satellite minimap turned with the camera (T-645): the pure turn and the x86
// code the hooks run, executed here with dirty registers in the debug and the
// exact release flags (Test-SatelliteRts.ps1).
#pragma push_macro("RGB")
#undef RGB
#include <Windows.h>
#pragma pop_macro("RGB")
#include "SatelliteMinimap.h"
#include "SatelliteMinimapCode.h"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <initializer_list>

using namespace vrv::satmap;

static int checks = 0;
static void Check(bool ok, const char *why) {
    ++checks;
    if (!ok) { std::fprintf(stderr, "FAIL Satellite minimap: %s\n", why); std::exit(1); }
}
static bool Near(float a, float b, float eps = 0.01f) { return std::fabs(a - b) <= eps; }

// ---- executed code -------------------------------------------------------
struct Regs { unsigned eax, ecx, edx; float xmm[8][4]; };
static Regs g_after;
static float g_sentinel[8][4];
static unsigned char *g_code;
static float *g_turnSeen;
static void *g_observed;
static Regs g_inTarget;

static float *__cdecl TestTurn(float *out) {
    g_turnSeen = out;
    out[0] += 1000.f;
    out[1] += 2000.f;
    volatile float burn = out[0] * 3.f; (void)burn; // the compiler may use any XMM register here
    return out;
}
static void __cdecl TestObserve(void *vertices) {
    g_observed = vertices;
    static_cast<float *>(vertices)[0] = 77.f;
}

// Calls `g_code` as WorldToMap (ECX = out; x, y, z on the stack) with EDX and
// XMM0-7 dirty; records EAX, ECX, EDX and XMM after the call.
__declspec(naked) static void RunPoint(float * /*out*/, float /*x*/, float /*y*/, float /*z*/) {
    __asm {
        push ebx
        lea ebx, g_sentinel
        movups xmm0, [ebx]
        movups xmm1, [ebx + 16]
        movups xmm2, [ebx + 32]
        movups xmm3, [ebx + 48]
        movups xmm4, [ebx + 64]
        movups xmm5, [ebx + 80]
        movups xmm6, [ebx + 96]
        movups xmm7, [ebx + 112]
        mov edx, 0x5eedbeef
        mov ecx, [esp + 8]
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        push dword ptr [esp + 20]
        call dword ptr [g_code]
        add esp, 12
        lea ebx, g_after
        mov [ebx], eax
        mov [ebx + 4], ecx
        mov [ebx + 8], edx
        movups [ebx + 12], xmm0
        movups [ebx + 28], xmm1
        movups [ebx + 44], xmm2
        movups [ebx + 60], xmm3
        movups [ebx + 76], xmm4
        movups [ebx + 92], xmm5
        movups [ebx + 108], xmm6
        movups [ebx + 124], xmm7
        pop ebx
        ret
    }
}

// The native callee the quad observer continues into: records what it got.
__declspec(naked) static void FakeUnlock() {
    __asm {
        push ebx
        lea ebx, g_inTarget
        mov [ebx], eax
        mov [ebx + 4], ecx
        mov [ebx + 8], edx
        movups [ebx + 12], xmm0
        movups [ebx + 28], xmm1
        movups [ebx + 44], xmm2
        movups [ebx + 60], xmm3
        movups [ebx + 76], xmm4
        movups [ebx + 92], xmm5
        movups [ebx + 108], xmm6
        movups [ebx + 124], xmm7
        pop ebx
        mov eax, 0x600d
        ret
    }
}

// Calls `g_code` as the retargeted `call Unlock` with ECX, EDX, EAX and XMM0-7 set.
__declspec(naked) static unsigned RunQuad(void * /*vertices*/) {
    __asm {
        push ebx
        lea ebx, g_sentinel
        movups xmm0, [ebx]
        movups xmm1, [ebx + 16]
        movups xmm2, [ebx + 32]
        movups xmm3, [ebx + 48]
        movups xmm4, [ebx + 64]
        movups xmm5, [ebx + 80]
        movups xmm6, [ebx + 96]
        movups xmm7, [ebx + 112]
        mov edx, [esp + 8]
        mov ecx, 0x0b0b0b0b
        mov eax, 0x0a0a0a0a
        call dword ptr [g_code]
        pop ebx
        ret
    }
}

// The backdrop's mov ecx, [ebp-8]; call Unlock, entered by a jump with ECX =
// the vertices and [ebp-8] = the vertex buffer; the stub resumes at ResumeRet.
__declspec(naked) static void ResumeRet() { __asm { ret } }
__declspec(naked) static unsigned RunBackdrop(void * /*vertices*/) {
    __asm {
        push ebp
        mov ebp, esp
        push ebx
        sub esp, 16
        mov dword ptr [ebp - 8], 0x0c0c0c0c
        lea ebx, g_sentinel
        movups xmm0, [ebx]
        movups xmm1, [ebx + 16]
        movups xmm2, [ebx + 32]
        movups xmm3, [ebx + 48]
        movups xmm4, [ebx + 64]
        movups xmm5, [ebx + 80]
        movups xmm6, [ebx + 96]
        movups xmm7, [ebx + 112]
        mov ecx, [ebp + 8]
        mov edx, 0x0d0d0d0d
        mov eax, 0x0a0a0a0a
        call dword ptr [g_code]
        add esp, 16
        pop ebx
        pop ebp
        ret
    }
}

static bool XmmIs(const float (&got)[4], int reg) {
    return std::memcmp(got, g_sentinel[reg], sizeof(got)) == 0;
}

int main() {
    {
        // The view frame's corners stay on the map (T-676).
        float v = -50.f; KeepInside(v, 10.f, 200.f); Check(v == 10.f, "a corner left of the map stops at its edge");
        v = 9000.f; KeepInside(v, 10.f, 200.f); Check(v == 200.f, "a corner past the map stops at its edge");
        v = 77.f; KeepInside(v, 10.f, 200.f); Check(v == 77.f, "a corner on the map stays");
    }
    // ---- the turn ---------------------------------------------------------
    const float pi = 3.14159265f;
    Check(!Make(false, pi / 4, 100.f, 100.f, 200.f, 200.f, 0.f, 0.f, 0.f, 0.f).on, "off when not wanted (Game preset, ordinary view)");
    Check(!Make(true, 0.f, 100.f, 100.f, 200.f, 200.f, 0.f, 0.f, 0.f, 0.f).on, "a north-up camera leaves the engine's map");
    Check(!Make(true, std::nanf(""), 100.f, 100.f, 200.f, 200.f, 0.f, 0.f, 0.f, 0.f).on, "an unreadable yaw leaves the map");
    Check(!Make(true, pi / 4, 200.f, 100.f, 100.f, 200.f, 0.f, 0.f, 0.f, 0.f).on, "an empty panel leaves the map");

    const Turn diamond = Make(true, pi / 4, 100.f, 100.f, 200.f, 200.f, 0.f, 0.f, 0.f, 0.f);
    Check(diamond.on && diamond.k == 1.f && diamond.cx == 150.f && diamond.cy == 150.f &&
          diamond.hw == 50.f && diamond.hh == 50.f,
        "45deg on a square panel: its centre, the map's own size");
    {
        float bl, bt, br, bb;
        Bounds(diamond, bl, bt, br, bb);
        Check(Near(bl, 79.289f) && Near(bt, 79.289f) && Near(br, 220.711f) && Near(bb, 220.711f),
            "the diamond's box is larger than the un-turned panel");
        Check(Contains(diamond, 150.f, 79.289f) && Contains(diamond, 220.711f, 150.f) &&
              Contains(diamond, 150.f, 220.711f) && Contains(diamond, 79.289f, 150.f),
            "all four tips of the diamond take a click");
        Check(!Contains(diamond, 80.f, 80.f) && !Contains(diamond, 220.f, 220.f) &&
              !Contains(diamond, 150.f, 79.f),
            "the empty corners outside the diamond do not");
        Check(Contains(diamond, 150.f, 150.f), "the middle of the diamond takes a click");
    }
    float x = 100.f, y = 100.f;
    Forward(diamond, x, y);
    Check(Near(x, 79.289f) && Near(y, 150.f), "the north-west corner becomes the diamond's left point");
    x = 200.f; y = 100.f;
    Forward(diamond, x, y);
    Check(Near(x, 150.f) && Near(y, 79.289f), "the north-east corner becomes the top point");
    // Camera front (sin yaw, cos yaw) in world = map delta (sin yaw, -cos yaw): it must point up.
    x = 150.f + 10.f * std::sin(pi / 4); y = 150.f - 10.f * std::cos(pi / 4);
    Forward(diamond, x, y);
    Check(Near(x, 150.f) && y < 150.f, "the camera's heading points up the map");
    for (float px : {100.f, 137.f, 200.f}) for (float py : {100.f, 163.f, 200.f}) {
        float fx = px, fy = py;
        Forward(diamond, fx, fy);
        Check(Near(std::hypot(fx - 150.f, fy - 150.f), std::hypot(px - 150.f, py - 150.f)),
            "the turned map keeps its size (owner: turn only, no shrink)");
        Inverse(diamond, fx, fy);
        Check(Near(fx, px) && Near(fy, py), "a click on the turned map finds the engine's own map point");
    }
    const Turn wide = Make(true, pi / 2, 0.f, 0.f, 200.f, 100.f, 0.f, 0.f, 0.f, 0.f);
    Check(wide.on && wide.k == 1.f, "a 90deg turn keeps the map's size too");
    const Turn back = Make(true, pi, 0.f, 0.f, 100.f, 100.f, 0.f, 0.f, 0.f, 0.f);
    x = 10.f; y = 20.f;
    Forward(back, x, y);
    Check(back.on && Near(x, 90.f) && Near(y, 80.f), "a camera facing south turns the map upside down");
    Check(Whole(10.5f) == 11.f && Whole(10.49f) == 10.f && Whole(-0.5f) == 0.f, "points snap to whole pixels");
    float quad[4][8] = {{100.f, 100.f, 1.f, 1.f, 5.f, 6.f, 0.f, 0.f}, {200.f, 100.f, 1.f, 1.f, 5.f, 6.f, 1.f, 0.f},
                        {200.f, 200.f, 1.f, 1.f, 5.f, 6.f, 1.f, 1.f}, {100.f, 200.f, 1.f, 1.f, 5.f, 6.f, 0.f, 1.f}};
    TurnQuad(diamond, quad, 4, 32);
    Check(Near(quad[0][0], 79.289f) && Near(quad[0][1], 150.f) && Near(quad[1][0], 150.f) && Near(quad[1][1], 79.289f) &&
          Near(quad[2][0], 220.711f) && Near(quad[2][1], 150.f) && Near(quad[3][0], 150.f) && Near(quad[3][1], 220.711f),
        "the terrain quad becomes the diamond");
    Check(quad[0][6] == 0.f && quad[2][7] == 1.f && quad[1][4] == 5.f, "the quad keeps its texture and colours");
    float backdrop[4][8] = {{97.f, 97.f, 1.f, 1.f, 5.f, 6.f, 0.f, 0.f}, {203.f, 97.f, 1.f, 1.f, 5.f, 6.f, 0.f, 0.f},
                            {203.f, 203.f, 1.f, 1.f, 5.f, 6.f, 0.f, 0.f}, {97.f, 203.f, 1.f, 1.f, 5.f, 6.f, 0.f, 0.f}};
    HideQuad(Make(false, pi / 4, 100.f, 100.f, 200.f, 200.f, 0.f, 0.f, 0.f, 0.f), backdrop, 4, 32);
    Check(backdrop[2][0] == 203.f && backdrop[3][1] == 203.f, "the north-up map keeps its black backdrop");
    HideQuad(diamond, backdrop, 4, 32);
    bool hidden = true;
    for (auto &v : backdrop) hidden = hidden && v[0] == 150.f && v[1] == 150.f && v[4] == 5.f;
    Check(hidden, "the turned map has no black corners: its backdrop shrinks to nothing");
    // sat.mapframe on: the host turns the backdrop as the terrain, a black diamond frame round the map.
    float frame[4][8] = {{97.f, 97.f, 1.f, 1.f, 5.f, 6.f, 0.f, 0.f}, {203.f, 97.f, 1.f, 1.f, 5.f, 6.f, 0.f, 0.f},
                         {203.f, 203.f, 1.f, 1.f, 5.f, 6.f, 0.f, 0.f}, {97.f, 203.f, 1.f, 1.f, 5.f, 6.f, 0.f, 0.f}};
    TurnQuad(diamond, frame, 4, 32);
    Check(Near(frame[0][0], 75.047f) && Near(frame[0][1], 150.f) && Near(frame[1][1], 75.047f) &&
          Near(frame[2][0], 224.953f) && Near(frame[3][1], 224.953f) && frame[0][4] == 5.f,
        "the frame turns with the map: a diamond 3 px wider than the terrain on every side");

    // ---- the tips stay on screen (owner: the tip touches the edge) ---------
    const Turn none = Make(true, pi / 4, 60.f, 779.f, 315.f, 1034.f, 0.f, 0.f, 0.f, 0.f);
    Check(none.on && none.ox == 0.f && none.oy == 0.f, "no usable screen: no shift");
    const Turn owner = Make(true, pi / 4, 60.f, 779.f, 315.f, 1034.f, 0.f, 0.f, 1914.f, 1055.f);
    Check(owner.on && owner.ox == 0.f && Near(owner.oy, -31.81f),
        "the owner's panel at 45deg: the bottom tip would leave the screen, the map moves up 32 px");
    {
        float bl, bt, br, bb;
        Bounds(owner, bl, bt, br, bb);
        Check(Near(bl, 7.19f) && Near(bt, 694.38f) && Near(br, 367.81f) && Near(bb, 1055.f),
            "the button's box follows the map's own shift");
        Check(Contains(owner, 187.5f, 1055.f) && !Contains(owner, 8.f, 812.f),
            "the moved map's bottom tip clicks, its empty box corner does not");
    }
    x = 60.f; y = 1034.f;
    Forward(owner, x, y);
    Check(Near(x, 187.5f) && Near(y, 1055.f), "the bottom tip touches the screen's bottom edge");
    x = 60.f; y = 779.f;
    Forward(owner, x, y);
    Check(x >= 0.f && Near(x, 7.19f), "the left tip stays on screen unmoved");
    for (float px : {60.f, 200.f, 315.f}) for (float py : {779.f, 900.f, 1034.f}) {
        float fx = px, fy = py;
        Forward(owner, fx, fy);
        Check(fx >= -0.01f && fy >= -0.01f && fx <= 1914.01f && fy <= 1055.01f, "every map point is on screen");
        Inverse(owner, fx, fy);
        Check(Near(fx, px) && Near(fy, py), "a click on the moved map finds the engine's own map point");
    }
    const Turn framed = Make(true, pi / 4, 57.f, 776.f, 318.f, 1037.f, 0.f, 0.f, 1914.f, 1055.f);
    Check(framed.cx == owner.cx && framed.cy == owner.cy && Near(framed.oy, -36.05f),
        "with the frame (panel + 3 px border) its tip touches the edge, the centre unchanged");
    const Turn corner = Make(true, pi / 4, 0.f, 0.f, 100.f, 100.f, 0.f, 0.f, 1000.f, 1000.f);
    Check(Near(corner.ox, 20.711f) && Near(corner.oy, 20.711f), "a map in the top-left corner moves right and down");
    const Turn north = Make(true, pi / 4, 450.f, 450.f, 550.f, 550.f, 0.f, 0.f, 1000.f, 1000.f);
    Check(north.ox == 0.f && north.oy == 0.f, "a map well inside the screen does not move");
    const Turn huge = Make(true, pi / 4, 0.f, 0.f, 1000.f, 1000.f, 0.f, 0.f, 800.f, 600.f);
    Check(Near(huge.cx + huge.ox, 400.f) && Near(huge.cy + huge.oy, 300.f),
        "a map larger than the screen stays centred on it");
    float shifted[4][8] = {{97.f, 97.f, 1.f, 1.f, 5.f, 6.f, 0.f, 0.f}, {203.f, 97.f, 1.f, 1.f, 5.f, 6.f, 0.f, 0.f},
                           {203.f, 203.f, 1.f, 1.f, 5.f, 6.f, 0.f, 0.f}, {97.f, 203.f, 1.f, 1.f, 5.f, 6.f, 0.f, 0.f}};
    Turn moved = diamond;
    moved.ox = 4.f; moved.oy = -6.f;
    HideQuad(moved, shifted, 4, 32);
    Check(shifted[0][0] == 154.f && shifted[3][1] == 144.f, "the hidden backdrop sits at the moved map's centre");

    // ---- the code ----------------------------------------------------------
    for (int r = 0; r < 8; ++r) for (int i = 0; i < 4; ++i) g_sentinel[r][i] = 100.f * r + i + 0.25f;
    auto *page = static_cast<unsigned char *>(VirtualAlloc(nullptr, 4096, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE));
    Check(page != nullptr, "executable test page");
    std::memset(page, 0xcc, 4096);
    // A native-shaped WorldToMap: the same 5-byte prologue, out = (x, z), clobbers XMM0/XMM1.
    unsigned char *native = page;
    const unsigned char body[] = {
        0x55, 0x8b, 0xec, 0x51, 0x51,             // push ebp; mov ebp, esp; push ecx; push ecx
        0xf3, 0x0f, 0x10, 0x45, 0x08,             // movss xmm0, [ebp+8]
        0xf3, 0x0f, 0x11, 0x01,                   // movss [ecx], xmm0
        0xf3, 0x0f, 0x10, 0x45, 0x10,             // movss xmm0, [ebp+0x10]
        0xf3, 0x0f, 0x11, 0x41, 0x04,             // movss [ecx+4], xmm0
        0x0f, 0x57, 0xc9,                         // xorps xmm1, xmm1
        0x8b, 0xc1, 0xc9, 0xc3};                  // mov eax, ecx; leave; ret
    std::memcpy(native, body, sizeof(body));
    unsigned char *bridge = page + 64, *wrapper = page + 128, *observer = page + 320, *hider = page + 576;
    const unsigned char prologue[5] = {0x55, 0x8b, 0xec, 0x51, 0x51};
    Check(EmitBridge(bridge, prologue, 5, native + 5) == 10, "bridge: prologue + jmp");
    const std::size_t wrapSize = EmitPointWrapper(wrapper, bridge, reinterpret_cast<const void *>(&TestTurn));
    Check(wrapSize > 0 && wrapSize < 192, "point wrapper fits its slot");
    const std::size_t obsSize = EmitVertexObserver(observer, reinterpret_cast<const void *>(&TestObserve), VERTS_IN_EDX,
                                                   nullptr, 0, reinterpret_cast<const void *>(&FakeUnlock), nullptr);
    Check(obsSize > 0 && obsSize < 128, "quad observer fits the host's 128-byte slot");
    const unsigned char replay[3] = {0x8b, 0x4d, 0xf8}; // mov ecx, [ebp-8]
    const std::size_t hideSize = EmitVertexObserver(hider, reinterpret_cast<const void *>(&TestObserve), VERTS_IN_ECX,
        replay, sizeof(replay), reinterpret_cast<const void *>(&FakeUnlock), reinterpret_cast<const void *>(&ResumeRet));
    Check(hideSize > 0 && hideSize < 192, "backdrop observer fits the host's slot");
    FlushInstructionCache(GetCurrentProcess(), page, 4096);

    float out[2] = {-1.f, -1.f};
    g_code = wrapper;
    RunPoint(out, 12.f, 34.f, 56.f);
    Check(out[0] == 1012.f && out[1] == 2056.f, "the native point, then the turn");
    Check(g_turnSeen == out && g_after.eax == reinterpret_cast<unsigned>(out), "EAX returns the out pointer");
    Check(g_after.ecx == reinterpret_cast<unsigned>(out), "ECX is still the out pointer");
    Check(g_after.edx == 0x5eedbeef, "EDX survives the wrapper");
    for (int r = 2; r < 8; ++r) Check(XmmIs(g_after.xmm[r], r), "XMM2-7 survive the wrapper");

    float verts[4][8] = {};
    g_code = observer;
    const unsigned result = RunQuad(verts);
    Check(g_observed == verts && verts[0][0] == 77.f, "the observer gets EDX = the vertices");
    Check(result == 0x600d, "the native callee's EAX comes back");
    Check(g_inTarget.edx == reinterpret_cast<unsigned>(verts) && g_inTarget.ecx == 0x0b0b0b0b &&
          g_inTarget.eax == 0x0a0a0a0a, "the native callee gets ECX, EDX and EAX unchanged");
    for (int r = 0; r < 8; ++r) Check(XmmIs(g_inTarget.xmm[r], r), "the native callee gets XMM0-7 unchanged");

    float backVerts[4][8] = {};
    g_observed = nullptr;
    g_inTarget = Regs();
    g_code = hider;
    const unsigned backResult = RunBackdrop(backVerts);
    Check(g_observed == backVerts && backVerts[0][0] == 77.f, "the backdrop observer gets ECX = the vertices");
    Check(backResult == 0x600d, "the backdrop stub calls the native callee and resumes after it");
    Check(g_inTarget.ecx == 0x0c0c0c0c, "the replayed mov ecx, [ebp-8] hands the native callee its vertex buffer");
    Check(g_inTarget.edx == 0x0d0d0d0d && g_inTarget.eax == 0x0a0a0a0a, "the backdrop stub keeps EDX and EAX");
    for (int r = 0; r < 8; ++r) Check(XmmIs(g_inTarget.xmm[r], r), "the backdrop stub keeps XMM0-7");

    // imm8 is sign-extended: 0x80 must not become sub esp, -128.
    unsigned char probe[16] = {};
    CodeWriter w(probe);
    w.SubEsp(0x80);
    Check(w.Size() == 6 && probe[0] == 0x81 && probe[1] == 0xec && probe[2] == 0x80 && probe[3] == 0,
        "sub esp, 0x80 uses imm32");
    VirtualFree(page, 0, MEM_RELEASE);

    // ---- minimap cursor-stick guard (T-997) --------------------------------
    {
        MapDragState drag;
        Check(!UpdateMapDrag(drag, true, false, true, true, true), "released physical LMB cancels stuck ICButton state");
        Check(!UpdateMapDrag(drag, true, true, false, true, true), "unfocused window cancels minimap drag");
        // Press starting in empty corner outside rotated diamond must not latch when cursor moves into diamond.
        Check(!UpdateMapDrag(drag, true, true, true, true, false), "press starting in empty corner does not drag");
        Check(!UpdateMapDrag(drag, true, true, true, true, true), "moving from empty corner into diamond while still held does not latch");
        Check(!UpdateMapDrag(drag, false, true, true, true, true), "button release resets drag state");
        // Valid press inside rotated diamond drags while held, drops if cursor leaves or LMB releases.
        Check(UpdateMapDrag(drag, true, true, true, true, true), "valid press inside diamond drags");
        Check(!UpdateMapDrag(drag, true, true, true, true, false), "leaving diamond pauses drag");
        Check(UpdateMapDrag(drag, true, true, true, true, true), "re-entering diamond while still held resumes drag");
        Check(!UpdateMapDrag(drag, true, false, true, true, true), "releasing physical LMB immediately ends drag even if ICButton still reports pressed");
        // Unturned map still requires physical LMB + foreground.
        Check(UpdateMapDrag(drag, true, true, true, false, false), "unturned map drags when LMB held in foreground");
        Check(!UpdateMapDrag(drag, true, false, true, false, false), "unturned map stops dragging when LMB released");
    }

    std::printf("PASS: %d Satellite minimap turn and hook code checks\n", checks);
    return 0;
}
