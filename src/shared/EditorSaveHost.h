#pragma once
// The map editor's Save dialog (EditorSave.h): name, description and author
// with the map's numbers, and the satellite picture taken on every save.
// Local games only, while VRV's editor files are loaded.

namespace vrv { namespace editorsave {

// Every UI tick: loads the running map's saved details once, keeps the
// dialog's numbers current and runs a pressed Save or Clear button.
void Update(bool editorOpen);

} }
