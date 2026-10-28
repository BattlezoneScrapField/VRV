// Test builds only (VRV_TEST_HOOKS): the editor's Mirror tab in the real
// game (T-469), from the UI timer (UnitOrders::RefreshEscape), which runs
// while the editor is open and the mission's Execute does not.
//
// editormirror, on a flat Map Creator map, in three phases kept in the
// process's environment (a restart keeps the DLL, the phase must survive):
//   A  opens the editor and saves the map (game.save, Resave Terrain Yes;
//      the test's driver answers the Windows dialog), then writes squares
//      of four heights into the saved .ter, one per quarter (+10 SW, +20 NW,
//      +30 SE, +40 NE) and restarts (the driver confirms);
//   B  opens the editor again, checks the squares stand, sets the Mirror
//      tab to two mirror lines and presses its button (EditorTerrainHost
//      does the rest: check, write, restart);
//   C  logs the four squares: each should now stand as high as the one in
//      the quarter under the camera (the editor's camera starts over the
//      north-east one: 140), then presses Shape's Relief - at 50 %;
//   D  logs the squares (about 120: halfway to the mean), presses Undo;
//   E  logs them back at 140.
// A file in VRV_SIGNAL_DIR (restart1, restart2) tells the driver a restart
// asks for its OK.
//
// editorobjects: opens the editor, builds a tank and a turret east and a
// scout west of the map's centre, mirrors the objects left and right (the
// camera's slice is the source), logs every object of the test's kinds,
// undoes and logs them again; then mirrors again, saves (the driver answers
// the dialog), restarts (editorobjects2) and logs what the saved map holds.
//
// editorpages: opens the editor and shows VRV's four tabs' windows in turn,
// a screenshot each (shot-sun, shot-air, shot-mirror, shot-shape), to see
// their buttons apart.
//
// editorlive: the live brush (EditorBrush.h): a stroke of the editor's own
// Raise brush (the driver drags the mouse) and its mirror, then Undo (LiveTick).
#ifdef VRV_TEST_HOOKS
#include <ScriptUtils.h>
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <string>
#include <vector>
#include "EditorBrush.h"
#include "EditorBrushHost.h"
#include "EditorEnvironment.h"
#include "EditorTerrain.h"
#include "EditorTerrainHost.h"
#include "ProfilePath.h"
#include "TerrainFile.h"
#include "VrvLog.h"

namespace {

const float kSQUARE = 232.0f; // the squares' centres at (+-232, +-232), 64 m wide
float Lift(float x, float z) { return (x < 0.0f ? (z < 0.0f ? 10.0f : 20.0f) : (z < 0.0f ? 30.0f : 40.0f)); }

void Signal(const char *name)
{
	char dir[512] = "";
	size_t size = 0;
	if(getenv_s(&size, dir, sizeof(dir), "VRV_SIGNAL_DIR") != 0 || !dir[0]) return;
	std::ofstream(std::string(dir) + "\\" + name + ".txt") << name;
}
void Phase(const char *name) { _putenv_s("VRV_SCENARIO", name); }

// A VRV tab's page as its button shows it: the stock windows and the other
// VRV windows hidden (New-EditorEnvironment.ps1).
void ShowPage(int page, const char *window)
{
	for(const char *w : { "|EditSaveGame", "|EditHeight", "|EditColor", "|EditTexture", "|EditWater", "|EditEnviron", "|EditObject", "|EditPath", "|EditFog",
		"|EditSky", "|EditStars", "|EditRain", "|VrvEditorSun", "|VrvEditorAir", "|VrvEditorMirror", "|VrvEditorShape" }) IFace_Deactivate(w);
	IFace_SetInteger("editor.page", page);
	IFace_Activate(window);
}

// Opens the editor: its command, then with the editor cheat switched.
bool OpenEditor(int ticks, int &asked)
{
	const bool open = IFace_IsActive("EditMenu");
	if(open) return true;
	if(asked == 0 && ticks > 200) { IFace_ConsoleCmd("mission.edit"); asked = ticks; }
	else if(asked > 0 && ticks > asked + 40) { IFace_ConsoleCmd("game.cheat bzeditor"); IFace_ConsoleCmd("mission.edit"); asked = -ticks; }
	return false;
}

void LogSquares(const char *phase)
{
	double cx = 0.0, cz = 0.0;
	vrv::editorterrain::CameraGround(cx, cz);
	Vector pos(0.0f, 0.0f, 0.0f), dir(0.0f, 0.0f, 0.0f);
	GetCameraPosition(pos, dir);
	VrvLog("TEST editormirror %s: camera at %.1f, %.1f, %.1f looking %.2f, %.2f, %.2f", phase, pos.x, pos.y, pos.z, dir.x, dir.y, dir.z);
	VrvLog("TEST editormirror %s: SW %.2f NW %.2f SE %.2f NE %.2f, centre %.2f; camera ground %.0f, %.0f; mission %s", phase,
		TerrainFindFloor(-kSQUARE, -kSQUARE), TerrainFindFloor(-kSQUARE, kSQUARE), TerrainFindFloor(kSQUARE, -kSQUARE), TerrainFindFloor(kSQUARE, kSQUARE),
		TerrainFindFloor(0.0f, 0.0f), cx, cz, GetMissionFilename() ? GetMissionFilename() : "?");
}

// Phase A's squares, written into the .ter the save made.
void WriteSquares()
{
	const std::string base = vrv::editorterrain::Base(GetMapTRNFilename());
	const std::filesystem::path path = std::filesystem::path(vrv::profile::Folder()) / L"addon" / (base + ".ter");
	std::ifstream in(path, std::ios::binary);
	const std::string bytes((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
	in.close();
	vrv::terrain::Grid g;
	if(!vrv::terrain::Read(bytes, g)) { VrvLog("TEST editormirror A: no version 5 ground at %ls", path.c_str()); return; }
	for(int j = 0; j < g.depth; ++j)
		for(int i = 0; i < g.width; ++i)
		{
			const float x = (g.minX + i) * 2.0f, z = (g.minZ + j) * 2.0f;
			if(std::fabs(std::fabs(x) - kSQUARE) <= 32.0f && std::fabs(std::fabs(z) - kSQUARE) <= 32.0f) g.height[g.At(i, j)] += Lift(x, z);
		}
	std::ofstream(path, std::ios::binary | std::ios::trunc) << vrv::terrain::Write(g);
	VrvLog("TEST editormirror A: squares written into %ls (%dx%d from %d, %d)", path.c_str(), g.width, g.depth, g.minX, g.minZ);
}

// Every object of the test's kinds, with its place and heading.
void LogObjects(const char *phase)
{
	size_t count = 0;
	GetAllGameObjectHandles(count, nullptr);
	std::vector<Handle> handles(count);
	if(count && !GetAllGameObjectHandles(count, handles.data())) count = 0;
	int all = 0;
	for(size_t i = 0; i < count && i < handles.size(); ++i)
	{
		char odf[64] = "";
		if(!handles[i] || !GetObjInfo(handles[i], Get_CFG, odf)) continue;
		++all;
		if(strcmp(odf, "ivtank") && strcmp(odf, "ivscout") && strcmp(odf, "ivturr")) continue;
		Matrix m;
		GetPosition(handles[i], m);
		const char *label = GetLabel(handles[i]);
		VrvLog("TEST editorobjects %s: %s team %d at %.2f, %.2f, %.2f (ground %.2f) facing %.1f deg, up %.2f, %.2f, %.2f, label %s", phase, odf, GetTeamNum(handles[i]),
			m.posit.x, m.posit.y, m.posit.z, TerrainFindFloor(m.posit.x, m.posit.z), vrv::terrain::Compass(m.front.x, m.front.z), m.up.x, m.up.y, m.up.z, label ? label : "-");
	}
	char one[64] = "", two[64] = "";
	IFace_GetString(vrv::editorterrain::kSTATUS_VARS[0], one, sizeof(one));
	IFace_GetString(vrv::editorterrain::kSTATUS_VARS[1], two, sizeof(two));
	VrvLog("TEST editorobjects %s: %d objects; status '%s' '%s'", phase, all, one, two);
}

void ObjectsTick(const std::string &phase)
{
	static std::string s_Phase;
	static int s_Ticks = 0, s_Asked = 0, s_Open = 0, s_Step = 0;
	if(s_Phase != phase) { s_Phase = phase; s_Ticks = s_Asked = s_Open = s_Step = 0; }
	// After the restart: wait for the map to load, then for the editor.
	if(++s_Ticks < 300 && phase == "editorobjects2") return;
	if(!OpenEditor(s_Ticks, s_Asked)) return;
	if(!s_Open) { s_Open = s_Ticks; VrvLog("TEST %s: editor open at tick %d", phase.c_str(), s_Ticks); }
	const int since = s_Ticks - s_Open;
	using namespace vrv::editorterrain;
	if(phase == "editorobjects2")
	{
		if(s_Step == 0 && since > 60)
		{
			LogObjects("saved and restarted");
			Signal("done");
			s_Step = 99;
		}
		return;
	}
	if(s_Step == 0 && since > 60)
	{
		LogObjects("before");
		// A tank east of the centre facing 30 deg on the ground, a turret 3 m
		// up, a scout west (to be replaced).
		const auto Place = [](const char *odf, float x, float above, float z, float heading) {
			const float h = heading * 0.017453292f;
			const Matrix m(Vector(std::cos(h), 0.0f, -std::sin(h)), Vector(0.0f, 1.0f, 0.0f), Vector(std::sin(h), 0.0f, std::cos(h)),
				Vector(x, TerrainFindFloor(x, z) + above, z));
			const Handle made = BuildObject(odf, 1, m);
			VrvLog("TEST editorobjects: built %s at %.0f, %.0f: handle %d", odf, x, z, made);
		};
		Place("ivtank", 300.0f, 0.0f, 120.0f, 30.0f);
		Place("ivturr", 250.0f, 3.0f, -150.0f, 300.0f);
		Place("ivscout", -280.0f, 0.0f, 60.0f, 0.0f);
		IFace_SetInteger("vrv.editor.sym.mirror", 1);
		IFace_SetInteger("vrv.editor.sym.count", 1);
		IFace_SetInteger("vrv.editor.sym.seam", 0);
		ShowPage(kMIRROR_PAGE, kMIRROR_WINDOW);
		s_Step = 1;
	}
	else if(s_Step == 1 && since > 120)
	{
		LogObjects("placed");
		char source[64] = "";
		IFace_GetString(kSOURCE_VAR, source, sizeof(source));
		VrvLog("TEST editorobjects: source line '%s'", source);
		IFace_SetInteger(kVARS[kV_ACTION].name, kOBJECTS);
		s_Step = 2;
	}
	else if(s_Step == 2 && since > 180)
	{
		LogObjects("mirrored");
		Signal("shot-objects");
		s_Step = 3;
	}
	else if(s_Step == 3 && since > 300)
	{
		IFace_SetInteger(kVARS[kV_ACTION].name, kUNDO_OBJECTS);
		s_Step = 4;
	}
	else if(s_Step == 4 && since > 360)
	{
		LogObjects("undone");
		Signal("shot-undone");
		// Mirrored again, saved (the driver answers the dialog) and restarted:
		// the editor's Save keeps the copies.
		IFace_SetInteger(kVARS[kV_ACTION].name, kOBJECTS);
		s_Step = 5;
	}
	else if(s_Step == 5 && since > 420)
	{
		LogObjects("mirrored again");
		IFace_SetInteger("game.terrainsave", 1);
		IFace_ConsoleCmd("game.save");
		s_Step = 6;
	}
	else if(s_Step == 6 && since > 600)
	{
		VrvLog("TEST editorobjects: saved as %s", GetMissionFilename() ? GetMissionFilename() : "?");
		Phase("editorobjects2");
		IFace_ConsoleCmd("mission.restart");
		Signal("restart1");
		s_Step = 99;
	}
}

// editorpages: a tab's window every 90 ticks once the editor is open.
void PagesTick()
{
	static int s_Ticks = 0, s_Asked = 0, s_Open = 0, s_Shown = 0;
	++s_Ticks;
	if(!OpenEditor(s_Ticks, s_Asked)) return;
	if(!s_Open) { s_Open = s_Ticks; VrvLog("TEST editorpages: editor open at tick %d", s_Ticks); }
	using namespace vrv::editorterrain;
	using namespace vrv::editorenv;
	struct Page { int page; const char *window, *shot; };
	static const Page kPAGES[] = { { kSUN_PAGE, kSUN_WINDOW, "shot-sun" }, { kAIR_PAGE, kAIR_WINDOW, "shot-air" },
		{ kMIRROR_PAGE, kMIRROR_WINDOW, "shot-mirror" }, { kSHAPE_PAGE, kSHAPE_WINDOW, "shot-shape" } };
	const int since = s_Ticks - s_Open, count = static_cast<int>(sizeof(kPAGES) / sizeof(kPAGES[0]));
	if(s_Shown < count && since > 60 + 90 * s_Shown)
	{
		ShowPage(kPAGES[s_Shown].page, kPAGES[s_Shown].window);
		VrvLog("TEST editorpages: %s shown", kPAGES[s_Shown].window);
		++s_Shown;
	}
	// The screenshot a while after its window shows.
	if(s_Shown > 0 && s_Shown <= count && since == 60 + 90 * (s_Shown - 1) + 30) Signal(kPAGES[s_Shown - 1].shot);
	if(s_Shown == count && since == 60 + 90 * count) { Signal("done"); ++s_Shown; }
}

// editorlive: how the ground moved since `before` (every point of the map):
// the points that moved in each quarter, the most, and the worst difference
// of a moved point from its mirror across the north-south line (and with
// an even count of lines across the east-west one too).
void LiveCompare(const char *phase, const vrv::terrain::Grid &m, const std::vector<float> &before, int lines)
{
	long long moved[4] = {};
	float most = 0.0f, worst = 0.0f;
	for(int j = 0; j < m.depth; ++j)
		for(int i = 0; i < m.width; ++i)
		{
			const float x = (m.minX + i) * 2.0f, z = (m.minZ + j) * 2.0f, h = TerrainFindFloor(x, z), d = h - before[m.At(i, j)];
			if(std::fabs(d) < 0.01f) continue;
			++moved[(2 * i < m.width ? 0 : 2) + (2 * j < m.depth ? 0 : 1)];
			most = std::max(most, std::fabs(d));
			worst = std::max(worst, std::fabs(h - TerrainFindFloor((m.minX + m.width - 1 - i) * 2.0f, z)));
			if(lines % 2 == 0) worst = std::max(worst, std::fabs(h - TerrainFindFloor(x, (m.minZ + m.depth - 1 - j) * 2.0f)));
		}
	const vrv::editorbrush::Seen &seen = vrv::editorbrush::Watched();
	char line[64] = "";
	IFace_GetString(vrv::editorterrain::kLIVE_VAR, line, sizeof(line));
	VrvLog("TEST editorlive %s: page %d, line %s '%s'", phase, IFace_GetInteger("editor.page"), IFace_IsActive(vrv::editorterrain::kLIVE_WINDOW + 1) ? "shown" : "hidden", line);
	VrvLog("TEST editorlive %s: points moved SW %lld NW %lld SE %lld NE %lld, most %.2f m; worst against its mirror %.3f m; %u touches, %u copied, last cells %d..%d x %d..%d",
		phase, moved[0], moved[1], moved[2], moved[3], most, worst, seen.touches, seen.copied, seen.last[0], seen.last[2], seen.last[1], seen.last[3]);
}

// editorlive (T-476): opens the editor on its Height page in Raise, turns
// the Mirror tab's live brush on (VRV_LIVE_LINES mirror lines, 1 if unset;
// seam north), keeps every point's ground, asks the driver for a stroke
// with the left button (drag), logs how the ground moved in each quarter
// and against its mirror, then runs the editor's Undo and logs the ground
// against the kept one.
void LiveTick()
{
	static int s_Ticks = 0, s_Asked = 0, s_Open = 0, s_Step = 0, s_Quiet = 0, s_Lines = 1;
	static unsigned s_Seen = 0;
	static vrv::terrain::Grid s_Map; // the map's points, bounds only
	static std::vector<float> s_Before;
	++s_Ticks;
	if(!OpenEditor(s_Ticks, s_Asked)) return;
	if(!s_Open) { s_Open = s_Ticks; VrvLog("TEST editorlive: editor open at tick %d", s_Ticks); }
	const int since = s_Ticks - s_Open;
	if(s_Step == 0 && since > 60)
	{
		char lines[8] = "";
		size_t size = 0;
		if(getenv_s(&size, lines, sizeof(lines), "VRV_LIVE_LINES") == 0 && lines[0] >= '1' && lines[0] <= '8') s_Lines = lines[0] - '0';
		IFace_SetInteger("vrv.editor.sym.mirror", 1);
		IFace_SetInteger("vrv.editor.sym.count", s_Lines);
		IFace_SetInteger("vrv.editor.sym.seam", 0);
		IFace_SetInteger("vrv.editor.sym.live", 1);
		IFace_SetInteger("editor.height.mode.value", 2);
		IFace_ConsoleCmd("editor.height.mode.raise");
		s_Step = 1;
	}
	else if(s_Step == 1 && since > 120)
	{
		s_Map = vrv::brush::Bounds(GetTerrainMinX(), GetTerrainMaxX(), GetTerrainMinZ(), GetTerrainMaxZ());
		if(s_Map.width < 2 || s_Map.depth < 2 || s_Map.Count() > 4u * 1024u * 1024u) { VrvLog("TEST editorlive: no map (%dx%d)", s_Map.width, s_Map.depth); Signal("done"); s_Step = 99; return; }
		s_Before.resize(s_Map.Count());
		for(int j = 0; j < s_Map.depth; ++j)
			for(int i = 0; i < s_Map.width; ++i) s_Before[s_Map.At(i, j)] = TerrainFindFloor((s_Map.minX + i) * 2.0f, (s_Map.minZ + j) * 2.0f);
		VrvLog("TEST editorlive: map cells %d..%d x %d..%d kept; live %d", s_Map.minX, s_Map.minX + s_Map.width - 1, s_Map.minZ,
			s_Map.minZ + s_Map.depth - 1, IFace_GetInteger("vrv.editor.sym.live"));
		s_Seen = vrv::editorbrush::Watched().touches;
		Signal("drag");
		s_Step = 2;
	}
	else if(s_Step == 2)
	{
		// The stroke is over once no touch came for 120 ticks.
		const unsigned touches = vrv::editorbrush::Watched().touches;
		if(touches != s_Seen) { s_Seen = touches; s_Quiet = 0; return; }
		if(touches > 0 && ++s_Quiet > 120)
		{
			LiveCompare("stroke", s_Map, s_Before, s_Lines);
			Signal("shot-stroke");
			s_Step = 3;
			s_Quiet = 0;
		}
		else if(since > 3000) { LiveCompare("no stroke", s_Map, s_Before, s_Lines); Signal("done"); s_Step = 99; }
	}
	else if(s_Step == 3 && ++s_Quiet > 90)
	{
		IFace_ConsoleCmd("editor.undo");
		s_Step = 4;
		s_Quiet = 0;
	}
	else if(s_Step == 4 && ++s_Quiet > 90)
	{
		LiveCompare("undone", s_Map, s_Before, s_Lines);
		Signal("shot-undone");
		s_Step = 5;
		s_Quiet = 0;
	}
	else if(s_Step == 5 && ++s_Quiet > 60) { Signal("done"); s_Step = 99; }
}

} // namespace

void HudTunerTestTick(const char *which); // HudTunerTest.cpp

void VrvTestUiTick()
{
	static std::string s_Phase;
	static int s_Ticks = 0, s_Asked = 0, s_Open = 0, s_Step = 0, s_Wait = 0;
	static bool s_Ready = false;
	char which[32] = "";
	size_t size = 0;
	if(getenv_s(&size, which, sizeof(which), "VRV_SCENARIO") != 0 || IsNetworkOn()) return;
	if(!strncmp(which, "editorobjects", 13)) { ObjectsTick(which); return; }
	if(!strncmp(which, "hud", 3)) { HudTunerTestTick(which); return; }
	if(!strcmp(which, "editorpages")) { PagesTick(); return; }
	if(!strcmp(which, "editorlive")) { LiveTick(); return; }
	if(strncmp(which, "editormirror", 12)) return;
	if(s_Phase != which) { s_Phase = which; s_Ticks = s_Asked = s_Open = s_Step = s_Wait = 0; s_Ready = s_Phase == "editormirror"; }
	// After a restart: wait for the map's new ground, at most 3000 ticks;
	// then count from there.
	if(!s_Ready)
	{
		const float sw = TerrainFindFloor(-kSQUARE, -kSQUARE), nw = TerrainFindFloor(-kSQUARE, kSQUARE), se = TerrainFindFloor(kSQUARE, -kSQUARE),
			ne = TerrainFindFloor(kSQUARE, kSQUARE), centre = TerrainFindFloor(0.0f, 0.0f);
		const bool alike = std::fabs(sw - ne) < 0.5f && std::fabs(nw - ne) < 0.5f && std::fabs(se - ne) < 0.5f;
		if(s_Phase == "editormirror2") s_Ready = ne - centre > 5.0f && sw - centre > 5.0f; // B: the squares stand
		else if(s_Phase == "editormirror3") s_Ready = alike;                               // C: mirrored
		else if(s_Phase == "editormirror4") s_Ready = alike && ne < 130.0f;                // D: Relief -
		else s_Ready = alike && ne > 139.0f;                                               // E: undone
		if(++s_Wait % 300 == 0) LogSquares("waiting");
		if(!s_Ready && s_Wait < 3000) return;
		s_Ready = true;
		VrvLog("TEST %s: the new ground after %d ticks", which, s_Wait);
	}
	++s_Ticks;
	if(!OpenEditor(s_Ticks, s_Asked)) return;
	if(!s_Open) { s_Open = s_Ticks; VrvLog("TEST %s: editor open at tick %d", which, s_Ticks); }
	const int since = s_Ticks - s_Open;
	using namespace vrv::editorterrain;
	auto Press = [&](Action action, const char *next, const char *signal) {
		Phase(next);
		IFace_SetInteger(kVARS[kV_ACTION].name, action);
		Signal(signal);
		s_Step = 99;
	};
	if(s_Phase == "editormirror")
	{
		if(s_Step == 0 && since > 60)
		{
			LogSquares("A");
			IFace_SetInteger("game.terrainsave", 1);
			IFace_ConsoleCmd("game.save");
			s_Step = 1;
		}
		else if(s_Step == 1 && since > 200)
		{
			VrvLog("TEST editormirror A: saved as %s", GetMapTRNFilename() ? GetMapTRNFilename() : "?");
			WriteSquares();
			Phase("editormirror2");
			IFace_ConsoleCmd("mission.restart");
			Signal("restart1");
			s_Step = 99;
		}
	}
	else if(s_Phase == "editormirror2")
	{
		if(s_Step == 0 && since > 60)
		{
			LogSquares("B");
			if(!IFace_IsActive("VrvEditorTabs")) { VrvLog("TEST editormirror B: VRV's tabs are missing"); s_Step = 99; return; }
			IFace_SetInteger("vrv.editor.sym.mirror", 1);
			IFace_SetInteger("vrv.editor.sym.count", 2);
			IFace_SetInteger("vrv.editor.sym.seam", 0);
			ShowPage(kMIRROR_PAGE, kMIRROR_WINDOW);
			s_Step = 1;
		}
		else if(s_Step == 1 && since > 100)
		{
			// The driver holds the arrow keys: the editor's camera moves, and
			// the source line with it.
			Signal("camera");
			s_Step = 2;
		}
		else if(s_Step == 2 && since > 400)
		{
			LogSquares("B moved");
			char source[64] = "";
			IFace_GetString(kSOURCE_VAR, source, sizeof(source));
			VrvLog("TEST editormirror B: source line '%s'", source);
			Press(kSYMMETRY, "editormirror3", "restart2");
		}
	}
	else if(s_Phase == "editormirror3")
	{
		if(s_Step == 0 && since > 60)
		{
			LogSquares("C");
			IFace_SetInteger("vrv.editor.shape.strength", 50);
			ShowPage(kSHAPE_PAGE, kSHAPE_WINDOW);
			Signal("shot-shape");
			s_Step = 1;
		}
		else if(s_Step == 1 && since > 200) Press(kRELIEF_DOWN, "editormirror4", "restart3");
	}
	else if(s_Phase == "editormirror4")
	{
		if(s_Step == 0 && since > 60) { LogSquares("D (Relief - 50: squares 120)"); s_Step = 1; }
		else if(s_Step == 1 && since > 120) Press(kUNDO, "editormirror5", "restart4");
	}
	else if(s_Phase == "editormirror5" && s_Step == 0 && since > 60)
	{
		LogSquares("E (Undo: squares 140)");
		s_Step = 99;
	}
}
#endif