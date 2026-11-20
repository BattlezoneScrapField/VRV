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
//
// editorchecks: the editor's zoom out past 500 m and Shape's Smooth with the
// restart that asks nothing (ChecksTick).
//
// boxes: the objective box's and the scoreboard's switches (HudBoxesHost.cpp),
// in network games too.
//
// editorpic: the save's satellite picture and the editor's exit after it
// (PictureTick, T-837).
//
// editorsun: the ground's light after Sun commands and VRV's relight
// (SunTick, T-837).
//
// editorpool: the Object tool's textured pool, made, in the game's files
// at once and built beside the stock one (PoolTick, T-837).
#ifdef VRV_TEST_HOOKS
#include <ScriptUtils.h>
#include <algorithm>
#include <chrono>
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
#include "EditorProjects.h"
#include "EditorSaveHost.h"
#include "EditorTerrain.h"
#include "EditorTerrainHost.h"
#include "EditorWheel.h"
#include "CrosshairHost.h"
#include "ExtrasHost.h"
#include "HudBoxesHost.h"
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

// editorlive: a point's value on the brush's page (0 height, 1 colour, 2 a
// texture's weight), a colour packed whole; and how far two values are
// apart (a colour: its most different channel).
double LiveValue(int page, int texture, int x, int z)
{
	if(page == 1) { unsigned c = 0; return vrv::editorbrush::PointColour(x, z, c) ? static_cast<double>(c) : 0.0; }
	if(page == 2) { int w = 0; return vrv::editorbrush::PointWeight(x, z, texture, w) ? static_cast<double>(w) : 0.0; }
	return TerrainFindFloor(x * 2.0f, z * 2.0f);
}
double LiveApart(int page, double a, double b)
{
	if(page != 1) return std::fabs(a - b);
	const unsigned ca = static_cast<unsigned>(a), cb = static_cast<unsigned>(b);
	int most = 0;
	for(int shift = 0; shift < 32; shift += 8) most = std::max(most, std::abs(static_cast<int>((ca >> shift) & 0xff) - static_cast<int>((cb >> shift) & 0xff)));
	return most;
}

// editorlive: how the page's values moved since `before` (every point of
// the map): the points that moved in each quarter, the most, and the worst
// difference of a moved point from its mirror across the north-south line
// (and with an even count of lines across the east-west one too).
void LiveCompare(const char *phase, const vrv::terrain::Grid &m, const std::vector<double> &before, int lines, int page, int texture)
{
	long long moved[4] = {}, tilesApart = 0;
	double most = 0.0, worst = 0.0;
	const double still = page == 0 ? 0.01 : 0.5;
	for(int j = 0; j < m.depth; ++j)
		for(int i = 0; i < m.width; ++i)
		{
			const int x = m.minX + i, z = m.minZ + j;
			const double v = LiveValue(page, texture, x, z), d = LiveApart(page, v, before[m.At(i, j)]);
			if(d < still) continue;
			++moved[(2 * i < m.width ? 0 : 2) + (2 * j < m.depth ? 0 : 1)];
			most = std::max(most, d);
			worst = std::max(worst, LiveApart(page, v, LiveValue(page, texture, m.minX + m.width - 1 - i, z)));
			if(lines % 2 == 0) worst = std::max(worst, LiveApart(page, v, LiveValue(page, texture, x, m.minZ + m.depth - 1 - j)));
			// A texture's weight shows the layer's tile of its block: the
			// mirror's block should hold the same one.
			int tile = 0, mirrored = 0;
			if(page == 2 && vrv::editorbrush::PointTile(x, z, texture, tile) &&
			   vrv::editorbrush::PointTile(m.minX + m.width - 1 - i, z, texture, mirrored) && tile != mirrored) ++tilesApart;
		}
	if(page == 2) VrvLog("TEST editorlive %s: layer %d, %lld moved points whose mirror's block has another tile", phase, texture, tilesApart);
	const vrv::editorbrush::Seen &seen = vrv::editorbrush::Watched();
	char line[64] = "";
	IFace_GetString(vrv::editorterrain::kLIVE_VAR, line, sizeof(line));
	VrvLog("TEST editorlive %s: page %d, line %s '%s'", phase, IFace_GetInteger("editor.page"), IFace_IsActive(vrv::editorterrain::kLIVE_WINDOW + 1) ? "shown" : "hidden", line);
	VrvLog("TEST editorlive %s: %s; points moved SW %lld NW %lld SE %lld NE %lld, most %.2f; worst against its mirror %.3f; %u touches, %u copied, last cells %d..%d x %d..%d",
		phase, page == 1 ? "colour (channel 0-255)" : page == 2 ? "texture weight (0-255)" : "height (m)", moved[0], moved[1], moved[2], moved[3], most, worst,
		seen.touches, seen.copied, seen.last[0], seen.last[2], seen.last[1], seen.last[3]);
}

// editorlive (T-476): opens the editor on its Height page in Raise, turns
// the Mirror tab's live brush on (VRV_LIVE_LINES mirror lines, 1 if unset;
// seam north), keeps every point's ground, asks the driver for a stroke
// with the left button (drag), logs how the ground moved in each quarter
// and against its mirror, then runs the editor's Undo and logs the ground
// against the kept one. VRV_LIVE_PAGE=colour or texture does the same on
// the Color page (Paint, magenta) or the Texture page (Paint, layer 1, tile
// 7): the colours, or layer 1's weights, of the map's middle are kept and
// compared instead, and each moved point's block tile against its
// mirror's (T-486).
void LiveTick()
{
	static int s_Ticks = 0, s_Asked = 0, s_Open = 0, s_Step = 0, s_Quiet = 0, s_Lines = 1, s_Page = 0;
	static unsigned s_Seen = 0;
	static vrv::terrain::Grid s_Map; // the map's points, bounds only
	static std::vector<double> s_Before[4]; // by texture layer (the texture page keeps layer 1)
	++s_Ticks;
	if(!OpenEditor(s_Ticks, s_Asked)) return;
	if(!s_Open) { s_Open = s_Ticks; VrvLog("TEST editorlive: editor open at tick %d", s_Ticks); }
	const int since = s_Ticks - s_Open;
	// Compares with the kept values of the texture the stroke painted.
	const auto Compare = [](const char *phase) {
		const int t = s_Page != 2 ? 0 : vrv::editorbrush::Watched().texture;
		if(t < 0 || t > 3 || s_Before[t].empty()) VrvLog("TEST editorlive %s: texture %d is not one of those kept", phase, t);
		else LiveCompare(phase, s_Map, s_Before[t], s_Lines, s_Page, t);
	};
	if(s_Step == 0 && since > 60)
	{
		char lines[8] = "", page[16] = "";
		size_t size = 0;
		if(getenv_s(&size, lines, sizeof(lines), "VRV_LIVE_LINES") == 0 && lines[0] >= '1' && lines[0] <= '8') s_Lines = lines[0] - '0';
		if(getenv_s(&size, page, sizeof(page), "VRV_LIVE_PAGE") == 0) s_Page = !strcmp(page, "colour") ? 1 : !strcmp(page, "texture") ? 2 : 0;
		IFace_SetInteger("vrv.editor.sym.mirror", 1);
		IFace_SetInteger("vrv.editor.sym.count", s_Lines);
		IFace_SetInteger("vrv.editor.sym.seam", 0);
		IFace_SetInteger("vrv.editor.sym.live", 1);
		// Paint (mode 0; the page opens in Eyedrop), the colour magenta.
		if(s_Page == 1)
		{
			ShowPage(1, "|EditColor");
			for(const char *c : { "editor.color.foreground.red 255", "editor.color.foreground.green 0", "editor.color.foreground.blue 255",
				"editor.color.mode.value 0", "editor.color.mode.paint" }) IFace_ConsoleCmd(c);
		}
		else if(s_Page == 2)
		{
			ShowPage(2, "|EditTexture");
			// Layer 1 (layer 0 is full everywhere), tile 7.
			for(const char *c : { "editor.texture.layer 1", "editor.texture.index 7", "editor.texture.mode.value 0", "editor.texture.mode.paint" })
				IFace_ConsoleCmd(c);
		}
		else
		{
			IFace_SetInteger("editor.height.mode.value", 2);
			IFace_ConsoleCmd("editor.height.mode.raise");
		}
		s_Step = 1;
	}
	else if(s_Step == 1 && since > 120)
	{
		s_Map = vrv::brush::Bounds(GetTerrainMinX(), GetTerrainMaxX(), GetTerrainMinZ(), GetTerrainMaxZ());
		if(s_Map.width < 2 || s_Map.depth < 2 || s_Map.Count() > 4u * 1024u * 1024u) { VrvLog("TEST editorlive: no map (%dx%d)", s_Map.width, s_Map.depth); Signal("done"); s_Step = 99; return; }
		// The colour and texture pages read each point through the editor
		// (a texture weight ~20 us): keep only the middle 320 x 320 cells,
		// symmetric round the map's middle so its mirror lines stay, and
		// only layer 1, the one painted. A whole map froze the game for a
		// minute (Windows: Not Responding).
		if(s_Page != 0)
		{
			int w = std::min(320, s_Map.width), d = std::min(320, s_Map.depth);
			w -= (s_Map.width - w) % 2;
			d -= (s_Map.depth - d) % 2;
			s_Map.minX += (s_Map.width - w) / 2;
			s_Map.minZ += (s_Map.depth - d) / 2;
			s_Map.width = w;
			s_Map.depth = d;
		}
		for(int t = s_Page == 2 ? 1 : 0; t < (s_Page == 2 ? 2 : 1); ++t)
		{
			s_Before[t].resize(s_Map.Count());
			for(int j = 0; j < s_Map.depth; ++j)
				for(int i = 0; i < s_Map.width; ++i) s_Before[t][s_Map.At(i, j)] = LiveValue(s_Page, t, s_Map.minX + i, s_Map.minZ + j);
		}
		unsigned colour = 0;
		int weight = 0;
		VrvLog("TEST editorlive: page %d, map cells %d..%d x %d..%d kept; live %d; engine colour %s, texture weight %s", s_Page, s_Map.minX,
			s_Map.minX + s_Map.width - 1, s_Map.minZ, s_Map.minZ + s_Map.depth - 1, IFace_GetInteger("vrv.editor.sym.live"),
			vrv::editorbrush::PointColour(0, 0, colour) ? "read" : "unavailable", vrv::editorbrush::PointWeight(0, 0, 0, weight) ? "read" : "unavailable");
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
			Compare("stroke");
			Signal("shot-stroke");
			s_Step = 3;
			s_Quiet = 0;
		}
		else if(since > 3000) { Compare("no stroke"); Signal("done"); s_Step = 99; }
	}
	else if(s_Step == 3 && ++s_Quiet > 90)
	{
		IFace_ConsoleCmd("editor.undo");
		s_Step = 4;
		s_Quiet = 0;
	}
	else if(s_Step == 4 && ++s_Quiet > 90)
	{
		Compare("undone");
		Signal("shot-undone");
		s_Step = 5;
		s_Quiet = 0;
	}
	else if(s_Step == 5 && ++s_Quiet > 60) { Signal("done"); s_Step = 99; }
}

} // namespace

void HudTunerTestTick(const char *which); // HudTunerTest.cpp

// editorchecks: the editor's zoom and Shape's Smooth in play (T-503, T-490,
// T-502), on a saved map. Phase 1 logs the camera's distance, the driver
// holds - (signal zoom), the distance is logged again (past the stock 500 m)
// and Rough + is pressed at 100 % (a flat map has nothing to smooth); every
// press must restart the map without the engine's question (the driver
// presses nothing, shot-restart shows the screen). Phase 2 logs how rough
// the ground is and presses Smooth at 100 %, phase 3 logs it again and
// presses Undo, phase 4 logs it back. Roughness: the mean height step to the
// mean of the four neighbours, every 8 m over 512 m round the map's centre.
double Roughness()
{
	double sum = 0.0;
	int n = 0;
	for(int i = -31; i <= 31; ++i)
		for(int j = -31; j <= 31; ++j)
		{
			const float x = i * 8.0f, z = j * 8.0f, h = TerrainFindFloor(x, z);
			const float around = (TerrainFindFloor(x + 8.0f, z) + TerrainFindFloor(x - 8.0f, z) + TerrainFindFloor(x, z + 8.0f) + TerrainFindFloor(x, z - 8.0f)) / 4.0f;
			sum += std::fabs(h - around); ++n;
		}
	return sum / n;
}
void ChecksTick(const char *which)
{
	static std::string s_Phase;
	static int s_Ticks = 0, s_Asked = 0, s_Open = 0, s_Step = 0;
	if(s_Phase != which) { s_Phase = which; s_Ticks = s_Asked = s_Open = s_Step = 0; VrvLog("TEST %s: tick 0, roughness %.4f m", which, Roughness()); }
	if(++s_Ticks < 100 || !OpenEditor(s_Ticks, s_Asked)) return;
	if(!s_Open) { s_Open = s_Ticks; VrvLog("TEST %s: editor open at tick %d", which, s_Ticks); }
	const int since = s_Ticks - s_Open;
	using namespace vrv::editorterrain;
	auto Press = [&](Action action, const char *next) {
		Phase(next);
		IFace_SetInteger(kVARS[kV_ACTION].name, action);
		Signal("shot-restart");
		s_Step = 99;
	};
	if(s_Phase == "editorchecks")
	{
		if(s_Step == 0 && since > 60) { VrvLog("TEST editorchecks: zoom %.1f m, roughness %.4f m", vrv::editorwheel::Distance(), Roughness()); Signal("zoom"); s_Step = 1; }
		else if(s_Step == 1 && since > 700) { VrvLog("TEST editorchecks: zoom after holding - %.1f m (stock stops at 500)", vrv::editorwheel::Distance()); Signal("shot-zoom"); s_Step = 2; }
		else if(s_Step == 2 && since > 760)
		{
			IFace_SetInteger("vrv.editor.shape.strength", 100);
			ShowPage(kSHAPE_PAGE, kSHAPE_WINDOW);
			s_Step = 3;
		}
		else if(s_Step == 3 && since > 820) Press(kROUGH_UP, "editorchecks2");
	}
	else if(s_Phase == "editorchecks2")
	{
		if(s_Step == 0 && since > 60) { VrvLog("TEST editorchecks2: after Rough + 100 %%: roughness %.4f m, zoom %.1f m", Roughness(), vrv::editorwheel::Distance()); Signal("shot-rough"); s_Step = 1; }
		else if(s_Step == 1 && since > 120) { ShowPage(kSHAPE_PAGE, kSHAPE_WINDOW); Press(kSMOOTH, "editorchecks3"); }
	}
	else if(s_Phase == "editorchecks3")
	{
		if(s_Step == 0 && since > 60) { VrvLog("TEST editorchecks3: after Smooth 100 %%: roughness %.4f m", Roughness()); Signal("shot-smooth"); s_Step = 1; }
		else if(s_Step == 1 && since > 120) Press(kUNDO, "editorchecks4");
	}
	else if(s_Phase == "editorchecks4" && s_Step == 0 && since > 60)
	{
		VrvLog("TEST editorchecks4: after Undo: roughness %.4f m (as after Rough +)", Roughness());
		Signal("done");
		s_Step = 99;
	}
}

// editorpool (T-837): the Object tool's "Generate textured pool" for the
// Texture page's tile 6 (dune6.tga on vrv_new_blank). Opens the editor, sets
// the tile and presses the button the way the Object tool's Cmd does, then
// checks the pool's three files are in the game's files at once, builds it
// and the stock Biometal Pool (mire plate) side by side in front of the
// editor's camera and takes a screenshot of both.
void PoolTick()
{
	static int s_Ticks = 0, s_Asked = 0, s_Open = 0, s_Step = 0;
	++s_Ticks;
	if(s_Step >= 4) return;
	if(s_Ticks < 100 || !OpenEditor(s_Ticks, s_Asked)) return;
	if(!s_Open) { s_Open = s_Ticks; VrvLog("TEST editorpool: editor open at tick %d, tabs %s", s_Ticks, IFace_IsActive("VrvEditorTabs") ? "up" : "down"); }
	const int since = s_Ticks - s_Open;
	if(s_Step == 0 && since > 40)
	{
		IFace_SetInteger("editor.texture.index", 6);
		IFace_ConsoleCmd("vrv.editor.pool.press 1"); // the Object tool's button
		VrvLog("TEST editorpool: tile 6 chosen, Generate textured pool pressed (save page %s)", IFace_IsActive("VrvEditorSave") ? "up" : "down");
		s_Step = 1;
	}
	else if(s_Step == 1 && since > 50)
	{
		char config[64] = "";
		IFace_GetString("editor.object.config", config, sizeof(config));
		VrvLog("TEST editorpool: press %d left; Pool_dune6.odf %s, .msh %s; Place's config '%s'", IFace_GetInteger("vrv.editor.pool.press"),
			DoesFileExist("Pool_dune6.odf") ? "found" : "MISSING", DoesFileExist("Pool_dune6.msh") ? "found" : "MISSING", config);
		Vector at, look;
		GetCameraPosition(at, look);
		const float flat = std::sqrt(look.x * look.x + look.z * look.z);
		Vector ahead(at.x + (flat > 0.01f ? look.x / flat : 0.0f) * 70.0f, 0.0f, at.z + (flat > 0.01f ? look.z / flat : 1.0f) * 70.0f);
		const float rx = flat > 0.01f ? -look.z / flat : 1.0f, rz = flat > 0.01f ? look.x / flat : 0.0f;
		Vector left(ahead.x - rx * 14.0f, 0.0f, ahead.z - rz * 14.0f), right(ahead.x + rx * 14.0f, 0.0f, ahead.z + rz * 14.0f);
		left.y = TerrainFindFloor(left.x, left.z);
		right.y = TerrainFindFloor(right.x, right.z);
		const Handle made = BuildObject("Pool_dune6", 0, left), stock = BuildObject("mepool01", 0, right);
		char odf[64] = "";
		if(made) GetObjInfo(made, Get_ODF, odf);
		VrvLog("TEST editorpool: camera (%.0f, %.0f, %.0f) looking (%.2f, %.2f, %.2f); Pool_dune6 %s at (%.0f, %.0f) odf '%s', mepool01 %s at (%.0f, %.0f)",
			at.x, at.y, at.z, look.x, look.y, look.z, made ? "built" : "NOT built", left.x, left.z, odf, stock ? "built" : "NOT built", right.x, right.z);
		s_Step = 2;
	}
	else if(s_Step == 2 && since > 110)
	{
		IFace_ConsoleCmd("iface.screenshot");
		VrvLog("TEST editorpool: shot (left the generated pool, right the stock one)");
		s_Step = 3;
	}
	else if(s_Step == 3 && since > 150)
	{
		s_Step = 4;
		Signal("done");
	}
}

// editorsun (T-837): the owner's Sun settings showed on the ground only
// after a brush stroke. Opens the editor; shot a; the sun red and the shadow
// blue as bare commands; shot b (the ground as it was if the engine keeps its
// lighting); terrain.recomputevalues, timed; shot c; then VRV's own Sun
// sliders (green sun) as a player moves them; shot d, after VRV's relight.
void SunTick()
{
	static int s_Ticks = 0, s_Asked = 0, s_Open = 0, s_Step = 0;
	++s_Ticks;
	if(s_Step >= 6) return;
	if(s_Ticks < 100 || !OpenEditor(s_Ticks, s_Asked)) return;
	if(!s_Open) { s_Open = s_Ticks; VrvLog("TEST editorsun: editor open at tick %d, tabs %s", s_Ticks, IFace_IsActive("VrvEditorTabs") ? "up" : "down"); }
	const int since = s_Ticks - s_Open;
	if(s_Step == 0 && since > 40)
	{
		IFace_ConsoleCmd("iface.screenshot");
		VrvLog("TEST editorsun: shot a (stock light)");
		s_Step = 1;
	}
	else if(s_Step == 1 && since > 60)
	{
		IFace_ConsoleCmd("sun.color 255 0 0");
		IFace_ConsoleCmd("sky.ambientColor 0 0 255");
		VrvLog("TEST editorsun: sun.color 255 0 0, sky.ambientColor 0 0 255 sent");
		s_Step = 2;
	}
	else if(s_Step == 2 && since > 110)
	{
		IFace_ConsoleCmd("iface.screenshot");
		VrvLog("TEST editorsun: shot b (commands only)");
		s_Step = 3;
	}
	else if(s_Step == 3 && since > 130)
	{
		const auto start = std::chrono::steady_clock::now();
		IFace_ConsoleCmd("terrain.recomputevalues");
		const double ms = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - start).count();
		VrvLog("TEST editorsun: terrain.recomputevalues took %.1f ms (map %.0f..%.0f x %.0f..%.0f)", ms, GetTerrainMinX(), GetTerrainMaxX(), GetTerrainMinZ(), GetTerrainMaxZ());
		s_Step = 4;
	}
	else if(s_Step == 4 && since > 180)
	{
		IFace_ConsoleCmd("iface.screenshot");
		VrvLog("TEST editorsun: shot c (after recompute)");
		// The player's way: VRV's Sun sliders, a green sun.
		IFace_SetInteger("vrv.editor.sun.red", 30);
		IFace_SetInteger("vrv.editor.sun.green", 255);
		IFace_SetInteger("vrv.editor.sun.blue", 30);
		VrvLog("TEST editorsun: VRV sun sliders set green");
		s_Step = 5;
	}
	else if(s_Step == 5 && since > 260)
	{
		IFace_ConsoleCmd("iface.screenshot");
		VrvLog("TEST editorsun: shot d (VRV's sliders)");
		s_Step = 6;
		Signal("done");
	}
}

// editorpic (T-837): opens the editor, builds a recycler in the map's
// north-east quarter and a factory in its south-west one (the picture must
// show north up and the map edge to edge), takes the save's satellite picture
// into VRV_SIGNAL_DIR, logs the camera while it runs, closes the editor and
// logs the game's time 150 UI ticks later (the old picture left the engine's
// CINERACTIVE view behind: about a turn a second, no HUD).
void PictureTick(bool saveProject = false)
{
	static int s_Ticks = 0, s_Asked = 0, s_Open = 0, s_Step = 0, s_Closed = 0, s_Started = 0, s_Wait = 0;
	static float s_Time = 0.0f;
	++s_Ticks;
	if(s_Step >= 4)
	{
		const int after = s_Ticks - s_Closed;
		if(s_Step == 4 && after == 10) { s_Time = static_cast<float>(GetTime()); VrvLog("TEST editorpic: editor closed, menu %s, game time %.2f", IFace_IsActive("EditMenu") ? "up" : "down", s_Time); }
		if(s_Step == 4 && after == 160)
		{
			const float now = static_cast<float>(GetTime());
			VrvLog("TEST editorpic: 150 UI ticks later game time %.2f (+%.2f s)", now, now - s_Time);
			Signal("shot-after");
			IFace_ConsoleCmd("iface.screenshot"); // the game after the editor: cockpit and HUD
			s_Step = 5;
		}
		if(s_Step == 5 && after == 200) { Signal("done"); s_Step = 6; }
		return;
	}
	if(s_Ticks < 100 || !OpenEditor(s_Ticks, s_Asked)) return;
	if(!s_Open) { s_Open = s_Ticks; VrvLog("TEST editorpic: editor open at tick %d", s_Ticks); }
	const int since = s_Ticks - s_Open;
	if(s_Step == 0 && since > 40)
	{
		const float minX = GetTerrainMinX(), maxX = GetTerrainMaxX(), minZ = GetTerrainMinZ(), maxZ = GetTerrainMaxZ();
		const float cx = (minX + maxX) * 0.5f, cz = (minZ + maxZ) * 0.5f, qx = (maxX - minX) * 0.25f, qz = (maxZ - minZ) * 0.25f;
		const Vector ne(cx + qx, TerrainFindFloor(cx + qx, cz + qz), cz + qz), sw(cx - qx, TerrainFindFloor(cx - qx, cz - qz), cz - qz);
		const Handle a = BuildObject("ibrecy", 1, ne), b = BuildObject("ibfact", 1, sw);
		VrvLog("TEST editorpic: map %.0f..%.0f x %.0f..%.0f; ibrecy %s at NE (%.0f, %.0f), ibfact %s at SW (%.0f, %.0f)", minX, maxX, minZ, maxZ,
			a ? "built" : "FAILED", ne.x, ne.z, b ? "built" : "FAILED", sw.x, sw.z);
		Signal("shot-before");
		IFace_ConsoleCmd("iface.screenshot"); // the editor as the player sees it
		s_Step = 1;
	}
	else if(s_Step == 1 && since > 100)
	{
		char dir[512] = "";
		size_t size = 0;
		if(getenv_s(&size, dir, sizeof(dir), "VRV_SIGNAL_DIR") != 0 || !dir[0]) { VrvLog("TEST editorpic: no VRV_SIGNAL_DIR"); Signal("done"); s_Step = 6; return; }
		const std::wstring folder(dir, dir + strlen(dir));
		if(saveProject) vrv::editorsave::TestSave("T954 Test Map");
		else vrv::editorsave::TestPicture(folder.c_str(), "t837pic");
		s_Started = s_Ticks;
		VrvLog("TEST editorpic: picture %s", vrv::editorsave::PictureRunning() ? "started" : "did NOT start");
		s_Step = 2;
	}
	else if(s_Step == 2)
	{
		Vector at, look;
		GetCameraPosition(at, look);
		if((s_Ticks - s_Started) % 8 == 4) VrvLog("TEST editorpic: tick %d camera (%.0f, %.0f, %.0f) looking (%.2f, %.2f, %.2f), menu %s", s_Ticks - s_Started, at.x, at.y, at.z, look.x, look.y, look.z, IFace_IsActive("EditMenu") ? "up" : "down");
		if(!vrv::editorsave::PictureRunning() && s_Ticks - s_Started > 3)
		{
			VrvLog("TEST editorpic: picture over after %d ticks; menu %s; camera (%.0f, %.0f, %.0f)", s_Ticks - s_Started, IFace_IsActive("EditMenu") ? "up" : "down", at.x, at.y, at.z);
			Signal("shot-back");
			if(saveProject) {
				const auto file = std::filesystem::path(vrv::profile::Folder()) /
					L"addon/Missions/Instant/VRV Skirmish/t954_test_map/t954_test_map.bzn";
				VrvLog("TEST editorsave: loose BZN %d, indexed BZN %d", std::filesystem::exists(file) ? 1 : 0,
					DoesFileExist("t954_test_map.bzn") ? 1 : 0);
				if(!std::filesystem::exists(file) || !DoesFileExist("t954_test_map.bzn")) {
					Phase("");
					Signal("done");
					return;
				}
				Phase("editorreload");
				IFace_ConsoleCmd(vrv::editorprojects::LoadCommand(file.wstring()).c_str(), false);
				return;
			}
			s_Step = 3;
		}
		else if(s_Ticks - s_Started > 400) { VrvLog("TEST editorpic: picture still running after 400 ticks"); s_Step = 3; }
	}
	else if(s_Step == 3)
	{
		if(++s_Wait < 40) return;
		if(s_Wait == 40) { Vector at, look; GetCameraPosition(at, look); VrvLog("TEST editorpic: 40 ticks after: menu %s, camera (%.0f, %.0f, %.0f)", IFace_IsActive("EditMenu") ? "up" : "down", at.x, at.y, at.z); }
		IFace_ConsoleCmd("mission.edit"); // the editor's own key: closes it
		s_Closed = s_Ticks;
		s_Step = 4;
		VrvLog("TEST editorpic: closing the editor");
	}
}

void VrvTestUiTick()
{
	static std::string s_Phase;
	static int s_Ticks = 0, s_Asked = 0, s_Open = 0, s_Step = 0, s_Wait = 0;
	static bool s_Ready = false;
	char which[32] = "";
	size_t size = 0;
	if(getenv_s(&size, which, sizeof(which), "VRV_SCENARIO") != 0) return;
	if(!strcmp(which, "boxes")) { vrv::hudboxes::TestTick(); return; } // network games too (the scoreboard)
	if(!strcmp(which, "crosshair")) { vrv::crosshair::TestTick(); return; }
	if(!strcmp(which, "extras")) { vrv::extras::TestTick(); return; }
	if(IsNetworkOn()) return;
	if(!strncmp(which, "editorobjects", 13)) { ObjectsTick(which); return; }
	if(!strncmp(which, "hud", 3)) { HudTunerTestTick(which); return; }
	if(!strcmp(which, "editorpages")) { PagesTick(); return; }
	if(!strcmp(which, "editorlive")) { LiveTick(); return; }
	if(!strcmp(which, "editorpic")) { PictureTick(); return; }
	if(!strcmp(which, "editorsave")) { PictureTick(true); return; }
	if(!strcmp(which, "editorreload")) {
		const char* terrain = GetMapTRNFilename();
		if(terrain && std::string(terrain).find("t954_test_map") != std::string::npos) {
			VrvLog("TEST editorsave: reloaded %s", terrain);
			Signal("done");
			Phase("");
		}
		return;
	}
	if(!strcmp(which, "editorsun")) { SunTick(); return; }
	if(!strcmp(which, "editorpool")) { PoolTick(); return; }
	if(!strncmp(which, "editorchecks", 12)) { ChecksTick(which); return; }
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
