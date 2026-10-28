#pragma once
// The live mirror brush in the game (EditorBrush.h, EngineEditorBrush.h,
// EditorBrushHost.cpp).

namespace vrv { namespace editorbrush {

// The Mirror tab's settings for the live brush, handed over every UI tick:
// on only with the editor open, VRV's tabs made, Live brush on and the map's
// points known (its .ter's bounds, cells of 2 m).
struct Live
{
	bool on = false;
	bool mirror = true;
	int count = 1, seam = 0;
	int minX = 0, minZ = 0, width = 0, depth = 0;
};
// The hook on the editor's height brush is in while live is on and out
// otherwise. Also logs the stroke the brush finished since the last tick.
void SetLive(const Live &live);

// The hook out at a mission's end.
void Release();

// What the brush did while live, for the test build's log: its touches and
// copies since the game started, and the cells of the last touch.
struct Seen { unsigned touches = 0, copied = 0; int last[4] = {}; };
const Seen &Watched();

} }
