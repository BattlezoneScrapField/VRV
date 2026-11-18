#pragma once
#include <vector>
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
// The hooks on the editor's height, colour and texture brushes are in while
// live is on and out otherwise. Also logs the stroke the brush finished
// since the last tick.
void SetLive(const Live &live);

// The hook out at a mission's end.
void Release();

// T-720: the running map's ground written whole by the editor's own height
// calls, without a stroke and without a restart. CanWriteGround is false on
// another engine; WriteHeightRows writes rows [row, row + rows) of a
// row-major width x depth block whose first point is cell (minX, minZ) and
// rebuilds them; RefreshGround rebuilds the world's ground once at the end.
bool CanWriteGround();
int WriteHeightRows(int minX, int minZ, int width, int depth, int row, int rows, const float *heights);
void RefreshGround();

// Direct terrain heights without collision mesh intersection.
float DirectHeight(float x, float z);
struct HeightSnapshot { int x0 = 0, z0 = 0, width = 0, depth = 0; std::vector<float> heights; };
HeightSnapshot CaptureGround(float cx, float cz, float radiusMeters);
void RestoreGround(const HeightSnapshot &snapshot);

// T-723: put the folder of the newest .bzn under the profile's addon folder
// into the engine's file-dialog path, so the editor's Load starts there.
void RememberLastFolder(bool editorOpen);

// The engine's 260-character file-dialog path (RVA 0xa8b0d98), so the
// editor's own Load opens in a folder VRV picks (T-719); false on another
// engine.
bool SetDialogFolder(const std::wstring &folder);

// T-837: Blend ten times as strong at every pressure (the engine's factor
// 1/2550 -> 1/255); Release puts it back.
void BoostPressure(bool editorOpen);

// What the brush did while live, for the test build's log: its touches and
// copies since the game started, the cells of the last touch and the
// texture of the last texture stroke.
struct Seen { unsigned touches = 0, copied = 0; int last[4] = {}; int texture = -1; };
const Seen &Watched();

// A point's colour (0xAARRGGBB) and a texture's weight there (0..255), by
// the editor's own calls, for the test build; false on another engine.
bool PointColour(int x, int z, unsigned &colour);
bool PointWeight(int x, int z, int texture, int &weight);
// The tile (0-15) a texture layer has in the block of 16 cells round a point.
bool PointTile(int x, int z, int layer, int &tile);

// The running map loaded again at once, as the engine's own restart does
// after its "Are you sure?" (T-502); false on another engine, where the
// caller falls back to mission.restart.
bool RestartWithoutAsking();

// Writes an incremental editor snapshot (.bzn, .ter, .trn, .sky, .wat) to
// bznPath via 2.0.185's direct save path without opening the modal file
// dialog and without renaming the running map in memory.
bool SaveBackupWithoutRenaming(const wchar_t *bznPath);

} }
