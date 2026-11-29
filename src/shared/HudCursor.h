#pragma once
// A mouse cursor over the game while the HUD layout panel shows in play
// (T-468, HudTunerHost.h). In play the game's mouse steers and fires and its
// interface takes no clicks; the game's own cursor comes only with the Esc
// menu's pause, where the HUD is not drawn (seen in play), so the panel's
// changes could not be watched. The game reads the mouse as raw input, which
// no hook stops, so its raw mouse registration is off while the cursor is
// on and comes back as it was. A low-level mouse hook in a thread of its
// own keeps the mouse's messages from the game too, moves the Windows
// cursor itself inside the game's window and hands each left click to the
// panel. While another window is in front everything is the system's again.
//
// The arrow is drawn by the game's own interface, last in its paint, while the
// panel shows (HudArrow.h). It must stay there: a window of its own, topmost
// over the game, threw exclusive fullscreen away the moment it appeared
// (T-689: "Deactivate App", the game minimised or back in a window).
//
// The thread holds a reference to this DLL and leaves with it when the panel
// hides or the mission ends (Stop, from PostRun), so the hook never outlives
// the code. windows.h stays in HudCursor.cpp: in a mission's TU it would
// turn the SDK's RGB() into a Windows COLORREF without alpha.

namespace vrv { namespace hudcursor {

// Every UI tick: whether the panel shows in play. The thread starts when it
// does and stops when it does not.
void Show(bool on);
// A native dialog owns mouse and keyboard, including while the mission is paused.
bool Suspended();
// A left click since the last call: its point in the game window's client
// area and that area's size, in pixels.
bool TakeClick(int &x, int &y, int &width, int &height);
// A fresh panel-owned LMB press, until release, focus loss or Stop.
bool HeldPointer(int &x, int &y, int &width, int &height);
// The mission's end.
void Stop();

// Local 2D pixel-space HUD overlay painter drawn during the native IFace paint
// pass (1:1 screen pixels, full render FPS). Presentation only.
using FillRectFn = void (*)(int l, int t, int r, int b, unsigned argb);
using HudOverlayFn = void (*)(FillRectFn fill);
bool SetHudOverlay(HudOverlayFn fn);

} }
