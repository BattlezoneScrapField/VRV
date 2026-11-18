#pragma once
// The editor's brush overlay at a high camera (EditorPreview.h, T-725): the
// engine draws the green preview 0.1 m above the terrain and hides it in the
// depth buffer when the camera is far away. Raise the engine's shared lift
// while the editor is open and put the stock value back when it closes.

namespace vrv { namespace editorpreview {

// Every UI tick. editorOpen is the engine's own EditMenu state, local games
// only, the same condition the editor tools use.
void Update(bool editorOpen);

// T-837: the satellite picture puts the brush far under the ground while it
// runs (the engine draws it even with the editor's windows hidden), and
// Update leaves the lift alone until Bury(false).
void Bury(bool on);

} }
