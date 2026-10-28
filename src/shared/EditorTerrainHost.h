#pragma once
// The editor's Mirror and Shape tabs in the game (EditorTerrain.h,
// EditorTerrainHost.cpp).

namespace vrv { namespace editorterrain {

// Every UI tick of a local game: whether the editor is open and VRV's tabs
// exist. Hides the tabs' windows on other pages, keeps the Mirror window's
// source line and runs a pressed button.
void Update(bool editorOpen, bool tabsMade);

// The point on the ground the camera looks at (under it when it looks
// level), world x and z.
void CameraGround(double &x, double &z);

} }
