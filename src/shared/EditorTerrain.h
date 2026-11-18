#pragma once
// The map editor's Mirror and Shape tabs (T-469): symmetry round the map's
// centre and Smooth, Rough and Relief for the whole map at once.
//
// No SDK call writes the ground of a running map (a search of the game's
// memory found no array of the file's heights); only the editor's own
// height calls do, which the live brush uses for the cells it paints
// (EditorBrush.h). The tabs' whole-map buttons change the map's saved .ter
// and restart the map, the way the player's own Save and Restart would:
//   1. the editor's Save writes the whole map (.bzn, .trn, .ter, .sky, .wat)
//      under the name the player gives, in the folder its window opens
//      (<profile>\addon), and the running map takes that name
//      (GetMapTRNFilename gives the new .trn: seen in play);
//   2. VRV finds that .ter (the newest of the name under addon; nothing
//      outside the player's own addon folder is ever written), checks it
//      against the ground in play point by point (TerrainFindFloor; a
//      difference is an edit not saved, which the restart would lose),
//      keeps it beside as <name>.ter.vrvundo and writes the changed ground;
//   3. the map loads again with the new ground (seen in play: a square
//      raised in the file stood 40 m higher), by the engine's restart call
//      without its "Are you sure you want to restart?" (T-502: the player
//      already chose the change; mission.restart with the question only on
//      another engine).
// Undo swaps the file and its .vrvundo, so a second Undo redoes.
//
// The map's objects are copied live (ObjectSymmetry.h, PressObjects): the
// game builds and removes them while the editor is open, and the player's
// next Save keeps them. Their Undo lasts until the map restarts.
//
// The windows (vrv_editor_env.cfg, tools/New-EditorEnvironment.ps1) move
// the integer variables of kVARS, made from this table; a button sets the
// action variable and the UI timer (UnitOrders::RefreshEscape, through
// EditorTerrainHost.cpp) runs it and sets it back to 0. The source slice is the
// one under the editor's camera, shown live in the Mirror window.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>
#include "ObjectSymmetry.h"
#include "TerrainFile.h"
#include "TerrainShape.h"

namespace vrv { namespace editorterrain {

struct Var { const char *name; int low, high, initial; };
enum VarIndex
{
	kV_MIRROR, kV_COUNT, kV_SEAM, kV_HEIGHTS, kV_COLOURS, kV_TEXTURES, kV_LIVE,
	kV_STRENGTH, kV_GRAIN, kV_CONTRAST, kV_SOFTNESS, kV_KEEP,
	kV_AUTOSAVE_ON, kV_AUTOSAVE_MINUTES, kV_AUTOSAVE_KEEP,
	kV_ACTION, kVAR_COUNT
};
static const Var kVARS[kVAR_COUNT] = {
	{ "vrv.editor.sym.mirror", 0, 1, 1 },     // 1 mirror lines, 0 turned copies
	{ "vrv.editor.sym.count", 1, 32, 1 },     // mirror lines, or copies round the centre
	{ "vrv.editor.sym.seam", 0, 359, 0 },     // the first seam's compass direction
	{ "vrv.editor.sym.heights", 0, 1, 1 },
	{ "vrv.editor.sym.colours", 0, 1, 1 },
	{ "vrv.editor.sym.textures", 0, 1, 1 },
	{ "vrv.editor.sym.live", 0, 1, 0 },       // the editor's height brush paints every slice (EditorBrush.h)
	{ "vrv.editor.shape.strength", 0, 100, 50 },
	{ "vrv.editor.shape.grain", 2, 64, 16 },  // metres
	{ "vrv.editor.shape.contrast", 0, 100, 0 },
	{ "vrv.editor.shape.softness", 0, 100, 50 },
	{ "vrv.editor.shape.keep", 0, 1, 1 },     // Rough keeps the Mirror tab's symmetry
	{ "vrv.editor.autosave.on", 0, 1, 1 },    // 1 timed incremental backups while editing (on by default, SRC-613)
	{ "vrv.editor.autosave.minutes", 1, 30, 5 }, // minutes between incremental auto-saves
	{ "vrv.editor.autosave.keep", 1, 20, 5 }, // rolling incremental backup slots (_autosave_01..keep)
	{ "vrv.editor.terrain.action", 0, 10, 0 }, // a pressed button (Action); back to 0 when done
};
enum Action { kNONE, kSYMMETRY, kSMOOTH, kROUGH_UP, kROUGH_DOWN, kRELIEF_UP, kRELIEF_DOWN, kUNDO, kOBJECTS, kUNDO_OBJECTS, kBACKUP_NOW };
static const char *const kSTATUS_VARS[2] = { "vrv.editor.terrain.status1", "vrv.editor.terrain.status2" };
static const char *const kSOURCE_VAR = "vrv.editor.sym.source";
// The line under the Height page while the live brush is on.
static const char *const kLIVE_VAR = "vrv.editor.sym.liveline";
static const char *const kLIVE_WINDOW = "|VrvEditorLive";
static const int kHEIGHT_PAGE = 0; // the editor's own Height tab
static const int kCOLOR_PAGE = 1, kTEXTURE_PAGE = 2; // and its Color and Texture tabs (the live brush's too)

// VRV's tabs beside the editor's top bar (EditorEnvironment.h has 11, 12 and 15).
static const int kMIRROR_PAGE = 13, kSHAPE_PAGE = 14, kSAVE_PAGE = 16;
static const char *const kMIRROR_WINDOW = "|VrvEditorMirror";
static const char *const kSHAPE_WINDOW = "|VrvEditorShape";
static const char *const kSAVE_WINDOW = "|VrvEditorSave";
static const char *const kUNDO_SUFFIX = ".vrvundo";
static const char *const kAUTOSAVE_TAG = "_autosave_";

static inline int Clamped(const Var &v, int value) { return value < v.low ? v.low : (value > v.high ? v.high : value); }

// The windows' settings; get(name) reads a variable. x, z: the camera's
// ground point (the source slice).
template<class Get> static terrain::Symmetry ReadSymmetry(Get get, double x, double z)
{
	terrain::Symmetry s;
	s.mirror = Clamped(kVARS[kV_MIRROR], get(kVARS[kV_MIRROR].name)) != 0;
	s.count = Clamped(kVARS[kV_COUNT], get(kVARS[kV_COUNT].name));
	s.seam = Clamped(kVARS[kV_SEAM], get(kVARS[kV_SEAM].name));
	s.x = x;
	s.z = z;
	s.parts = (Clamped(kVARS[kV_HEIGHTS], get(kVARS[kV_HEIGHTS].name)) ? terrain::kHEIGHTS : 0) |
		(Clamped(kVARS[kV_COLOURS], get(kVARS[kV_COLOURS].name)) ? terrain::kCOLOURS : 0) |
		(Clamped(kVARS[kV_TEXTURES], get(kVARS[kV_TEXTURES].name)) ? terrain::kTEXTURES : 0);
	return s;
}
template<class Get> static terrain::Shape ReadShape(Get get)
{
	terrain::Shape s;
	s.strength = Clamped(kVARS[kV_STRENGTH], get(kVARS[kV_STRENGTH].name));
	s.grain = Clamped(kVARS[kV_GRAIN], get(kVARS[kV_GRAIN].name));
	s.contrast = Clamped(kVARS[kV_CONTRAST], get(kVARS[kV_CONTRAST].name));
	s.softness = Clamped(kVARS[kV_SOFTNESS], get(kVARS[kV_SOFTNESS].name));
	return s;
}

// The bumps' seed: the map's name, so Rough - takes away what Rough + added.
static inline unsigned Seed(const std::string &name)
{
	unsigned h = 2166136261u;
	for(const char c : name) { h ^= static_cast<unsigned char>(c >= 'A' && c <= 'Z' ? c - 'A' + 'a' : c); h *= 16777619u; }
	return h;
}
// The name without its folder and extension: "vrv_symtest.trn" -> "vrv_symtest".
static inline std::string Base(const char *file)
{
	if(!file) return std::string();
	std::string s(file);
	const size_t slash = s.find_last_of("\\/");
	if(slash != std::string::npos) s.erase(0, slash + 1);
	const size_t dot = s.find_last_of('.');
	if(dot != std::string::npos) s.erase(dot);
	return s;
}

// Bounded reads of the indexed map resources, including binary .ter bytes.
template<class Load> static std::string ReadResource(const std::string &name, size_t limit, Load load)
{
	if(name.empty()) return std::string();
	size_t count = 0;
	load(name.c_str(), nullptr, count); // SDK size queries return false; count is the result.
	if(!count || count > limit) return std::string();
	std::string bytes(count, '\0');
	if(!load(name.c_str(), &bytes[0], count) || count > bytes.size()) return std::string();
	bytes.resize(count);
	return bytes;
}
// A .trn's HeightGranularity (0.1 when it has none).
static inline float Granularity(const std::string &trn)
{
	const char *const key = "HeightGranularity";
	size_t at = 0;
	while((at = trn.find(key, at)) != std::string::npos)
	{
		const bool lineStart = at == 0 || trn[at - 1] == '\n' || trn[at - 1] == ' ' || trn[at - 1] == '\t';
		at += strlen(key);
		size_t k = at;
		while(k < trn.size() && (trn[k] == ' ' || trn[k] == '\t')) ++k;
		if(!lineStart || k >= trn.size() || trn[k] != '=') continue;
		const float g = static_cast<float>(atof(trn.c_str() + k + 1));
		if(g > 0.0f && g <= 10.0f) return g;
	}
	return 0.1f;
}

// The compass direction from the map's centre and the slice it falls in,
// for the live line of the Mirror window.
static inline void SourceLine(const terrain::Grid &bounds, const terrain::Symmetry &s, char *out, size_t size)
{
	terrain::Folder f;
	if(!terrain::Lay(bounds, s, f)) { snprintf(out, size, "Turn needs 2 copies or more"); return; }
	const double u = s.x / 2.0 - bounds.minX - f.cx, v = s.z / 2.0 - bounds.minZ - f.cz;
	const int heading = static_cast<int>(terrain::Compass(u, v) + 0.5) % 360;
	snprintf(out, size, "Source %d/%d: camera at %d deg", f.source + 1, f.slices, heading);
}

// The live brush's line: what it copies to.
static inline void LiveLine(const terrain::Symmetry &s, char *out, size_t size)
{
	if(s.mirror) snprintf(out, size, "Live brush (VRV): %d mirror line%s", s.count, s.count == 1 ? "" : "s");
	else if(s.count < 2) snprintf(out, size, "Live brush (VRV): needs 2 copies");
	else snprintf(out, size, "Live brush (VRV): %d turned copies", s.count);
}

enum Outcome { kDONE, kNO_MAP, kNOT_SAVED, kBAD_FILE, kUNSAVED, kNOTHING, kNO_PARTS, kNO_UNDO, kWRITE_FAILED, kTOO_MANY, kSTALE_UNDO };
// The window's two status lines for an outcome.
static inline void Status(Outcome o, Action a, char *line1, char *line2, size_t size)
{
	const char *one = "", *two = "";
	switch(o)
	{
	case kDONE: one = a == kUNDO ? "Swapped with the last change." : "Done; Undo puts it back."; two = "The map restarts to show it."; break;
	case kNO_MAP: one = "No map is loaded."; break;
	case kNOT_SAVED: one = "Save the map first (Save,"; two = "Resave Terrain Yes, in addon)."; break;
	case kBAD_FILE: one = "This map's .ter is not one"; two = "VRV can change (not 2.0.185)."; break;
	case kUNSAVED: one = "The ground has unsaved edits:"; two = "Save (Resave Terrain Yes) first."; break;
	case kNOTHING: one = "Nothing to copy:"; two = "Turn needs 2 copies or more."; break;
	case kNO_PARTS: one = "Pick what to copy: ground,"; two = "colour or textures."; break;
	case kNO_UNDO: one = "Nothing to undo for this map."; break;
	case kWRITE_FAILED: one = "Could not write the map's .ter."; break;
	case kTOO_MANY: one = "Over 4096 copies: fewer slices"; two = "or fewer objects in the source."; break;
	case kSTALE_UNDO: one = "The map restarted since then:"; two = "those objects are not there."; break;
	}
	snprintf(line1, size, "%s", one);
	snprintf(line2, size, "%s", two);
}

// A press. env gives the game and the files:
//   std::string Trn()                          the running map's .trn name
//   bool Find(const std::string &base, P &path) the newest <base>.ter under addon
//   bool Load(const P &path, std::string &bytes), bool Store(const P &path, const std::string &bytes)
//   P Undo(const P &path)                      path + kUNDO_SUFFIX
//   std::string TrnText()                      the .trn's text ("" for none)
//   float Floor(float x, float z)              the ground in play
//   void Camera(double &x, double &z)          the camera's ground point
//   void Restart()                             mission.restart
// report gets the check's result for the log: points compared, points that
// differ and the largest difference.
struct Report { long long compared = 0, differ = 0; float worst = 0.0f; int width = 0, depth = 0; };

// The file part of a press, with no write and no restart (T-720): reads the
// map's .ter into g, checks it against the ground in play, then puts the
// tool's result in g (for Undo, the ground the .vrvundo holds). bytes keeps
// the file as it was (the Undo's copy), path where it was found. The host
// writes the heights into the running ground by the editor's own calls and
// stores the files itself, so the map need not reload.
template<class Env, class Get> static Outcome Plan(Env &env, Action action, Get get, Report &report, terrain::Grid &g, typename Env::Path &path, std::string &bytes)
{
	using namespace terrain;
	report = Report();
	const std::string base = Base(env.Trn().c_str());
	if(base.empty()) return kNO_MAP;
	if(!env.Find(base, path)) return kNOT_SAVED;
	if(!env.Load(path, bytes) || !Read(bytes, g)) return kBAD_FILE;
	report.width = g.width;
	report.depth = g.depth;
	// Every point against the ground in play: within half a height step.
	const float granularity = Granularity(env.TrnText()), tolerance = granularity * 0.5f + 0.01f;
	for(int j = 0; j < g.depth; ++j)
		for(int i = 0; i < g.width; ++i)
		{
			const float d = std::fabs(env.Floor((g.minX + i) * 2.0f, (g.minZ + j) * 2.0f) - g.height[g.At(i, j)]);
			++report.compared;
			if(d > tolerance) ++report.differ;
			if(d > report.worst) report.worst = d;
		}
	if(report.differ) return kUNSAVED;
	if(action == kUNDO)
	{
		std::string previous;
		Grid check;
		if(!env.Load(env.Undo(path), previous) || !Read(previous, check)) return kNO_UNDO;
		g = check;
		return kDONE;
	}
	double x = 0.0, z = 0.0;
	env.Camera(x, z);
	const Symmetry symmetry = ReadSymmetry(get, x, z);
	Shape shape = ReadShape(get);
	shape.seed = Seed(base);
	shape.limit = HeightLimit(granularity);
	Folder keep;
	const bool keeping = Clamped(kVARS[kV_KEEP], get(kVARS[kV_KEEP].name)) && Lay(g, symmetry, keep);
	switch(action)
	{
	case kSYMMETRY:
		if(!symmetry.parts) return kNO_PARTS;
		if(!Symmetrize(g, symmetry)) return kNOTHING;
		break;
	case kSMOOTH: Smooth(g, shape); break;
	case kROUGH_UP: Rough(g, shape, 1, keeping ? &keep : nullptr); break;
	case kROUGH_DOWN: Rough(g, shape, -1, keeping ? &keep : nullptr); break;
	case kRELIEF_UP: Relief(g, shape, 1); break;
	case kRELIEF_DOWN: Relief(g, shape, -1); break;
	default: return kNOTHING;
	}
	return kDONE;
}

// A press that writes the files and restarts the map: the whole-map change
// for an engine without the editor's own height calls, and for the Mirror
// tab's colours and textures, which are not written live.
template<class Env, class Get> static Outcome Press(Env &env, Action action, Get get, Report &report)
{
	using namespace terrain;
	typename Env::Path path;
	Grid g;
	std::string bytes;
	const Outcome outcome = Plan(env, action, get, report, g, path, bytes);
	if(outcome != kDONE) return outcome;
	const typename Env::Path undo = env.Undo(path);
	if(action == kUNDO)
	{
		std::string previous;
		Grid check;
		if(!env.Load(undo, previous) || !Read(previous, check)) return kNO_UNDO;
		if(!env.Store(undo, bytes) || !env.Store(path, previous)) return kWRITE_FAILED;
	}
	else if(!env.Store(undo, bytes) || !env.Store(path, Write(g))) return kWRITE_FAILED;
	env.Restart();
	return kDONE;
}

// The objects' press: counts for the status lines and the log.
struct ObjectReport { size_t things = 0, source = 0, built = 0, removed = 0, restored = 0, failed = 0, outside = 0, same = 0; };
// What the last "Mirror the objects" did, for its Undo: the copies it built
// (id and kind) and the objects it removed.
struct ObjectUndo { bool any = false; std::vector<terrain::Thing> made, gone; };

// A press of the objects' buttons. world gives the running map:
//   bool Bounds(terrain::Grid &bounds)          the map's .ter bounds
//   void Camera(double &x, double &z)           the camera's ground point
//   void Things(std::vector<terrain::Thing> &)  every object
//   float Floor(float x, float z)               the ground in play
//   int Build(const terrain::Thing &kind, const terrain::Pose &pose, bool label)  0 when it failed
//   void Remove(int id), bool Around(const terrain::Thing &made)
template<class World, class Get> static Outcome PressObjects(World &world, Action action, Get get, ObjectUndo &undo, ObjectReport &report)
{
	using namespace terrain;
	report = ObjectReport();
	if(action == kUNDO_OBJECTS)
	{
		if(!undo.any) return kNO_UNDO;
		// A restart rebuilt the map: its copies are gone, and its removed
		// objects are back (or saved away).
		for(const Thing &made : undo.made)
			if(!world.Around(made)) { undo = ObjectUndo(); return kSTALE_UNDO; }
		for(const Thing &made : undo.made) { world.Remove(made.id); ++report.removed; }
		std::vector<Thing> now;
		world.Things(now);
		report.things = now.size();
		for(const Thing &o : undo.gone)
		{
			bool there = false;
			for(const Thing &n : now) there = there || (n.odf == o.odf && Near(n.pose, o.pose));
			if(there) continue;
			if(world.Build(o, o.pose, true)) ++report.restored;
			else ++report.failed;
		}
		undo = ObjectUndo();
		return kDONE;
	}
	if(action != kOBJECTS) return kNOTHING;
	Grid bounds;
	if(!world.Bounds(bounds) || bounds.width < 2 || bounds.depth < 2) return kNO_MAP;
	double x = 0.0, z = 0.0;
	world.Camera(x, z);
	Folder f;
	if(!Lay(bounds, ReadSymmetry(get, x, z), f)) return kNOTHING;
	std::vector<Thing> things;
	world.Things(things);
	ObjectPlan plan;
	PlanObjects(bounds, f, things, [&world](double px, double pz) { return static_cast<double>(world.Floor(static_cast<float>(px), static_cast<float>(pz))); }, plan);
	report.things = things.size();
	report.source = plan.source;
	report.outside = plan.outside;
	report.same = plan.same;
	if(plan.build.size() > kMAX_OBJECT_COPIES) return kTOO_MANY;
	ObjectUndo next;
	next.any = true;
	for(const size_t r : plan.remove)
	{
		next.gone.push_back(things[r]);
		world.Remove(things[r].id);
		++report.removed;
	}
	for(const Copy &c : plan.build)
	{
		Thing made = things[c.of];
		made.id = world.Build(made, c.pose, false);
		if(!made.id) { ++report.failed; continue; }
		made.pose = c.pose;
		next.made.push_back(made);
		++report.built;
	}
	undo = next;
	return kDONE;
}

// The window's lines after an objects' press.
static inline void ObjectStatus(Outcome o, Action a, const ObjectReport &r, char *line1, char *line2, size_t size)
{
	if(o != kDONE)
	{
		Status(o, a, line1, line2, size);
		if(o == kNO_UNDO) snprintf(line1, size, "No objects to undo.");
		if(o == kNO_MAP) snprintf(line1, size, "The map's .ter cannot be read.");
		return;
	}
	if(a == kUNDO_OBJECTS)
	{
		snprintf(line1, size, "%u copies gone, %u back.", static_cast<unsigned>(r.removed), static_cast<unsigned>(r.restored));
		if(r.failed) snprintf(line2, size, "%u could not be built again.", static_cast<unsigned>(r.failed));
		else snprintf(line2, size, "Save keeps it.");
		return;
	}
	snprintf(line1, size, "%u copied, %u removed.", static_cast<unsigned>(r.built), static_cast<unsigned>(r.removed));
	if(r.failed) snprintf(line2, size, "%u failed; Save keeps the rest.", static_cast<unsigned>(r.failed));
	else snprintf(line2, size, "Save keeps them; Undo too.");
}

struct AutosaveConfig { bool on = false; int minutes = 5, keep = 5; };
template<class Get> static AutosaveConfig ReadAutosave(Get get)
{
	AutosaveConfig c;
	c.on = Clamped(kVARS[kV_AUTOSAVE_ON], get(kVARS[kV_AUTOSAVE_ON].name)) != 0;
	c.minutes = Clamped(kVARS[kV_AUTOSAVE_MINUTES], get(kVARS[kV_AUTOSAVE_MINUTES].name));
	c.keep = Clamped(kVARS[kV_AUTOSAVE_KEEP], get(kVARS[kV_AUTOSAVE_KEEP].name));
	return c;
}

// Strips any trailing _autosave_NN from a map stem so opening an incremental
// backup to continue editing keeps writing into the same <map>_autosave_01..keep
// ring instead of nesting <map>_autosave_01_autosave_01, and never touches <map>.
static inline std::string BackupBase(const std::string &fileOrBase)
{
	std::string s = Base(fileOrBase.c_str());
	const size_t tagLen = std::strlen(kAUTOSAVE_TAG);
	while(s.size() > tagLen + 2)
	{
		size_t digits = 0;
		while(digits < s.size() && s[s.size() - 1 - digits] >= '0' && s[s.size() - 1 - digits] <= '9') ++digits;
		if(digits < 1 || digits > 3 || s.size() <= tagLen + digits) break;
		const size_t at = s.size() - tagLen - digits;
		bool match = true;
		for(size_t i = 0; i < tagLen; ++i)
		{
			const char a = s[at + i], b = kAUTOSAVE_TAG[i];
			const char la = (a >= 'A' && a <= 'Z') ? static_cast<char>(a - 'A' + 'a') : a;
			if(la != b) { match = false; break; }
		}
		if(!match) break;
		s.erase(at);
	}
	return s;
}

static inline int NextBackupSlot(int lastSlot, int keep)
{
	const int k = Clamped(kVARS[kV_AUTOSAVE_KEEP], keep);
	if(lastSlot < 1 || lastSlot > k) return 1;
	return (lastSlot % k) + 1;
}

static inline std::string BackupStem(const std::string &fileOrBase, int slot)
{
	const std::string clean = BackupBase(fileOrBase);
	if(clean.empty()) return std::string();
	const int clampedSlot = slot < 1 ? 1 : (slot > 99 ? 99 : slot);
	char suffix[32];
	snprintf(suffix, sizeof(suffix), "%s%02d", kAUTOSAVE_TAG, clampedSlot);
	return clean + suffix;
}

struct AutosaveState
{
	bool on = false;
	int minutes = 5, keep = 5, lastSlot = 0;
	double elapsedSeconds = 0.0;
	unsigned savedCount = 0;
	std::string mapBase, lastStem;
};

// Advances the editor's incremental auto-save timer; returns true when the
// interval has elapsed and an automatic incremental backup should be written now.
template<class Get> static bool AutosaveStep(AutosaveState &state, const std::string &currentTrnOrBzn, double dtSeconds, Get get)
{
	const AutosaveConfig cfg = ReadAutosave(get);
	const std::string clean = BackupBase(currentTrnOrBzn);
	if(clean != state.mapBase)
	{
		state.mapBase = clean;
		state.elapsedSeconds = 0.0;
		state.lastSlot = 0;
		state.lastStem.clear();
	}
	if(!cfg.on && state.on) state.elapsedSeconds = 0.0;
	state.on = cfg.on;
	state.minutes = cfg.minutes;
	state.keep = cfg.keep;
	if(!state.on || state.mapBase.empty()) return false;
	if(dtSeconds > 0.0) state.elapsedSeconds += dtSeconds;
	const double interval = static_cast<double>(state.minutes) * 60.0;
	if(state.elapsedSeconds + 1e-6 < interval) return false;
	state.elapsedSeconds = 0.0;
	return true;
}

static inline void AutosaveStatus(const AutosaveState &state, char *line1, char *line2, size_t size)
{
	const int nextSlot = NextBackupSlot(state.lastSlot, state.keep);
	if(state.on)
	{
		const double total = static_cast<double>(state.minutes) * 60.0;
		const double left = total > state.elapsedSeconds ? (total - state.elapsedSeconds) : 0.0;
		const int sec = static_cast<int>(left + 0.5);
		snprintf(line1, size, "Next auto-save in %d:%02d (%02d/%02d)", sec / 60, sec % 60, nextSlot, state.keep);
	}
	else
	{
		snprintf(line1, size, "Auto-save off (%d min, %d slots).", state.minutes, state.keep);
	}
	if(!state.lastStem.empty()) snprintf(line2, size, "Last: %.22s.bzn", state.lastStem.c_str());
	else snprintf(line2, size, "Original map files stay untouched.");
}

static inline void BackupStatus(Outcome o, const std::string &stem, int slot, int keep, bool automatic, char *line1, char *line2, size_t size)
{
	if(o != kDONE)
	{
		Status(o, kBACKUP_NOW, line1, line2, size);
		return;
	}
	snprintf(line1, size, "%s backup %02d/%02d saved.", automatic ? "Auto-save" : "Manual", slot, keep);
	snprintf(line2, size, "File: %.22s.bzn", stem.c_str());
}

// Writes an incremental terrain backup (<base>_autosave_NN.ter) from the live
// ground in play without modifying <base>.ter or restarting the map.
template<class Env, class Get> static Outcome PressBackup(Env &env, Get get, AutosaveState &state, bool automatic)
{
	using namespace terrain;
	const AutosaveConfig cfg = ReadAutosave(get);
	const std::string clean = BackupBase(env.Trn());
	if(clean.empty()) return kNO_MAP;
	if(clean != state.mapBase)
	{
		state.mapBase = clean;
		state.lastSlot = 0;
		state.lastStem.clear();
		state.elapsedSeconds = 0.0;
	}
	state.on = cfg.on;
	state.minutes = cfg.minutes;
	state.keep = cfg.keep;
	typename Env::Path sourcePath;
	if(!env.Find(env.Trn(), sourcePath) && !env.Find(clean, sourcePath)) return kNOT_SAVED;
	std::string bytes;
	Grid g;
	if(!env.Load(sourcePath, bytes) || !Read(bytes, g)) return kBAD_FILE;
	for(int j = 0; j < g.depth; ++j)
		for(int i = 0; i < g.width; ++i)
			g.height[g.At(i, j)] = env.Floor((g.minX + i) * 2.0f, (g.minZ + j) * 2.0f);
	const int slot = NextBackupSlot(state.lastSlot, state.keep);
	const std::string stem = BackupStem(clean, slot);
	const typename Env::Path backupPath = static_cast<typename Env::Path>(std::string("addon\\") + stem + ".ter");
	if(!env.Store(backupPath, Write(g))) return kWRITE_FAILED;
	state.lastSlot = slot;
	state.lastStem = stem;
	state.elapsedSeconds = 0.0;
	++state.savedCount;
	(void)automatic;
	return kDONE;
}

} }
