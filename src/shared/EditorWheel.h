#pragma once
// The mouse wheel as the editor's camera zoom (T-457). The game's zoom
// actions sit on = and - (bzinput_common.cfg zoom_factor_plus/minus); the
// old wheel hook tapped those keys, which was slow (four taps, about 400 ms
// a notch). A low-level mouse hook in a thread of its own now writes the
// EDITOR camera's own distance target (EditorWheel.cpp), so each notch is
// one immediate step and the editor's camera smooths it like Satellite's.
// The hook does not swallow the wheel: the game's normal input still gets it.
//
// While the editor is open the EDITOR camera also zooms out past the
// engine's 500 m (T-503, EditorWheel.cpp); Stop puts the stock limit back.
//
// The thread holds a reference to this DLL and leaves with it when the
// mission ends (Stop, from PostRun), so the hook never outlives the code.
// windows.h stays in EditorWheel.cpp: in a mission's TU it would turn the
// SDK's RGB() into a Windows COLORREF without alpha.

namespace vrv { namespace editorwheel {

// Every UI tick of a local game: whether the editor is open. The thread
// starts the first time it is.
void Update(bool editorOpen);

// The mission's end: the zoom limit goes back, the thread unhooks and lets
// the DLL go.
void Stop();

// The EDITOR camera's distance in metres, for the test build's log; -1 on
// another engine.
float Distance();

} }
