#pragma once
// The map editor's Save dialog (EditorSave.h): name, description and author
// with the map's numbers, and the satellite picture taken on every save.
// Local games only, while VRV's editor files are loaded.

namespace vrv { namespace editorsave {

// Every UI tick: loads the running map's saved details once, keeps the
// dialog's numbers current and runs a pressed Save or Clear button.
void Update(bool editorOpen);

// At the mission's end: a picture still running gives the editor camera, the
// player's field of view and the cursor back (T-837).
void Release();

#ifdef VRV_TEST_HOOKS
void TestSave(const char *name);
// Test builds: the picture alone, into <folder>\<stem>.dds and _load.dds.
void TestPicture(const wchar_t *folder, const char *stem);
bool PictureRunning();
#endif

} }
