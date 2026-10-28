// The map editor's Mirror and Shape tabs in the game (EditorTerrain.h): the
// files under the player's addon folder, the ground in play, the camera and
// the restart. Local games only, while VRV's tabs exist (their variables are
// made by vrv_editor_env.cfg, and reading one that does not exist ends the
// game).
#include <ScriptUtils.h>
#include <chrono>
#include <cmath>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <system_error>
#include "EditorBrushHost.h"
#include "EditorTerrain.h"
#include "EditorTerrainHost.h"
#include "MapCreatorHost.h"
#include "ProfilePath.h"
#include "VrvLog.h"

namespace vrv { namespace editorterrain {

namespace {

namespace fs = std::filesystem;

bool ReadAll(const fs::path &path, std::string &bytes)
{
	std::ifstream in(path, std::ios::binary);
	if(!in) return false;
	bytes.assign(std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>());
	return !in.bad();
}

struct Game
{
	typedef fs::path Path;
	fs::path found;
	std::string trn;
	bool trnRead = false;

	std::string Trn() { const char *t = GetMapTRNFilename(); return t ? t : ""; }
	// The newest <base>.ter under <profile>\addon: the folder the editor's
	// Save opens, and the only one VRV writes.
	bool Find(const std::string &base, Path &path)
	{
		const std::wstring profile = vrv::profile::Folder();
		if(profile.empty() || base.empty()) return false;
		const fs::path addon = fs::path(profile) / L"addon";
		const fs::path wanted = fs::path(base + ".ter");
		std::error_code error;
		fs::file_time_type newest{};
		bool any = false;
		for(fs::recursive_directory_iterator it(addon, fs::directory_options::skip_permission_denied, error), end; !error && it != end; it.increment(error))
		{
			if(!it->is_regular_file(error) || _wcsicmp(it->path().filename().c_str(), wanted.c_str())) continue;
			const fs::file_time_type when = it->last_write_time(error);
			if(error) { error.clear(); continue; }
			if(!any || when > newest) { newest = when; path = it->path(); any = true; }
		}
		found = any ? path : fs::path();
		return any;
	}
	bool Load(const Path &path, std::string &bytes) { return ReadAll(path, bytes); }
	// Whole or not at all: a file beside, then moved over the old one.
	bool Store(const Path &path, const std::string &bytes)
	{
		fs::path part = path;
		part += L".vrvpart";
		{
			std::ofstream out(part, std::ios::binary | std::ios::trunc);
			if(!out.write(bytes.data(), static_cast<std::streamsize>(bytes.size())) || !out.flush()) return false;
		}
		std::error_code error;
		fs::rename(part, path, error);
		if(error) { fs::remove(part, error); return false; }
		return true;
	}
	Path Undo(const Path &path) { Path undo = path; undo += kUNDO_SUFFIX; return undo; }
	// The .trn the editor saved beside the .ter, else the game's own.
	std::string TrnText()
	{
		if(trnRead) return trn;
		trnRead = true;
		if(!found.empty())
		{
			fs::path beside = found;
			beside.replace_extension(L".trn");
			if(ReadAll(beside, trn)) return trn;
		}
		const std::string name = Trn();
		size_t count = 0;
		if(name.empty() || !LoadFile(name.c_str(), nullptr, count) || !count || count > 1024U * 1024U) return trn;
		trn.assign(count, '\0');
		if(!LoadFile(name.c_str(), &trn[0], count)) trn.clear();
		return trn;
	}
	float Floor(float x, float z) { return TerrainFindFloor(x, z); }
	void Camera(double &x, double &z) { CameraGround(x, z); }
	// The player already chose the change: no engine "Are you sure?" on top
	// of it (T-502, the owner found it confusing).
	void Restart() { if(!editorbrush::RestartWithoutAsking()) IFace_ConsoleCmd("mission.restart"); }
};

int Get(const char *name) { return IFace_GetInteger(name); }

// The live line's map bounds, read once a visit from the .ter's header
// (saved: from the player's saved file), and whether the map is a Map
// Creator sandbox (its .inf).
struct Visit { bool seen = false, saved = false, bounded = false, sandbox = false; terrain::Grid bounds; std::string trn, mission, inf; };
Visit &Current() { static Visit visit; return visit; }
// The last objects' press, kept while the editor closes and opens again.
ObjectUndo &Objects() { static ObjectUndo undo; return undo; }

std::string OdfOf(Handle h)
{
	char odf[64] = "";
	if(!GetObjInfo(h, Get_ODF, odf)) return std::string();
	std::string s(odf);
	if(s.size() > 4 && !_stricmp(s.c_str() + s.size() - 4, ".odf")) s.erase(s.size() - 4);
	return s;
}

// The running map's objects for ObjectSymmetry.h.
struct World
{
	const Visit &visit;
	bool Bounds(terrain::Grid &bounds) { bounds = visit.bounds; return visit.bounded; }
	void Camera(double &x, double &z) { CameraGround(x, z); }
	void Things(std::vector<terrain::Thing> &things)
	{
		things.clear();
		size_t count = 0;
		GetAllGameObjectHandles(count, nullptr);
		std::vector<Handle> handles(count);
		if(!count || !GetAllGameObjectHandles(count, handles.data())) return;
		const Handle player = GetPlayerHandle();
		for(size_t i = 0; i < count && i < handles.size(); ++i)
		{
			const Handle h = handles[i];
			if(!h || !IsAround(h)) continue;
			terrain::Thing t;
			t.id = h;
			t.odf = OdfOf(h);
			const char *label = GetLabel(h);
			t.label = label ? label : "";
			t.team = GetTeamNum(h);
			t.fixed = h == player;
			Matrix m;
			GetPosition(h, m);
			const Vector *const axes[4] = { &m.right, &m.up, &m.front, &m.posit };
			double *const into[4] = { t.pose.right, t.pose.up, t.pose.front, t.pose.posit };
			for(int a = 0; a < 4; ++a) { into[a][0] = axes[a]->x; into[a][1] = axes[a]->y; into[a][2] = axes[a]->z; }
			things.push_back(t);
		}
	}
	float Floor(float x, float z) { return TerrainFindFloor(x, z); }
	int Build(const terrain::Thing &kind, const terrain::Pose &p, bool label)
	{
		const auto V = [](const double *v) { return Vector(static_cast<float>(v[0]), static_cast<float>(v[1]), static_cast<float>(v[2])); };
		const Matrix m(V(p.right), V(p.up), V(p.front), V(p.posit));
		const Handle h = BuildObject(kind.odf.c_str(), kind.team, m);
		if(h && label && !kind.label.empty()) SetLabel(h, kind.label.c_str());
		return h;
	}
	void Remove(int id) { RemoveObject(id); }
	bool Around(const terrain::Thing &made) { return IsAround(made.id) && !_stricmp(OdfOf(made.id).c_str(), made.odf.c_str()); }
};

const char *Name(Action a)
{
	switch(a)
	{
	case kSYMMETRY: return "Mirror";
	case kSMOOTH: return "Smooth";
	case kROUGH_UP: return "Rough +";
	case kROUGH_DOWN: return "Rough -";
	case kRELIEF_UP: return "Relief +";
	case kRELIEF_DOWN: return "Relief -";
	case kUNDO: return "Undo";
	case kOBJECTS: return "Mirror objects";
	case kUNDO_OBJECTS: return "Undo objects";
	default: return "nothing";
	}
}
const char *Name(Outcome o)
{
	switch(o)
	{
	case kDONE: return "done, map restarting";
	case kNO_MAP: return "no map";
	case kNOT_SAVED: return "no saved .ter under addon";
	case kBAD_FILE: return "not a version 5 .ter";
	case kUNSAVED: return "the ground differs from the saved .ter";
	case kNOTHING: return "nothing to copy";
	case kNO_PARTS: return "no part chosen";
	case kNO_UNDO: return "no undo file";
	case kWRITE_FAILED: return "write failed";
	case kTOO_MANY: return "too many copies";
	case kSTALE_UNDO: return "the map restarted since";
	}
	return "?";
}

void SetStatus(Outcome o, Action a)
{
	char one[64], two[64];
	Status(o, a, one, two, sizeof(one));
	IFace_SetString(kSTATUS_VARS[0], one);
	IFace_SetString(kSTATUS_VARS[1], two);
}

// The bounds of the map's .ter (its header): the player's saved file, else
// the game's own (a map not saved yet), or none.
void ReadBounds(Visit &visit)
{
	visit.saved = visit.bounded = false;
	Game game;
	const std::string base = Base(game.Trn().c_str());
	fs::path path;
	std::string h;
	if(game.Find(base, path))
	{
		std::ifstream in(path, std::ios::binary);
		char head[16];
		if(in.read(head, sizeof(head))) h.assign(head, sizeof(head));
		visit.saved = true;
	}
	else if(!base.empty())
	{
		const std::string ter = base + ".ter";
		size_t count = 0;
		if(LoadFile(ter.c_str(), nullptr, count) && count >= 16 && count <= 64U * 1024U * 1024U)
		{
			std::string bytes(count, '\0');
			if(LoadFile(ter.c_str(), &bytes[0], count)) h = bytes.substr(0, 16);
		}
	}
	if(h.size() < 16 || h.compare(0, 8, std::string("TERR\x05\x00\x00\x00", 8)) != 0) { visit.saved = false; return; }
	visit.bounds.minX = terrain::Int16(h, 8);
	visit.bounds.minZ = terrain::Int16(h, 10);
	visit.bounds.width = terrain::Int16(h, 12) - visit.bounds.minX;
	visit.bounds.depth = terrain::Int16(h, 14) - visit.bounds.minZ;
	visit.bounded = visit.bounds.width > 0 && visit.bounds.depth > 0;
	visit.saved = visit.saved && visit.bounded;
}

// An editor Save under a new name keeps a sandbox a sandbox: the map's
// .inf goes beside the saved .bzn under the new name, unless one is there.
// Without it the map restarted (Mirror, Shape, the menu's Restart) as a
// skirmish with bases and computers (seen in play, T-469).
void KeepSandbox(Visit &visit, const std::string &mission)
{
	if(!visit.sandbox || mission.size() < 5) return;
	const fs::path bzn = vrv::mapcreator::NewestInAddon(mission);
	if(bzn.empty()) { VrvLog("Editor: %s saved, but not under addon: it plays as a skirmish when restarted", mission.c_str()); return; }
	fs::path inf = bzn;
	inf.replace_extension(L".inf");
	std::error_code error;
	if(fs::exists(inf, error)) return;
	const std::string text = vrv::mapcreator::SavedInf(visit.inf, mission);
	std::ofstream out(inf, std::ios::binary | std::ios::trunc);
	if(!out.write(text.data(), static_cast<std::streamsize>(text.size()))) { VrvLog("Editor: could not write %ls", inf.c_str()); return; }
	visit.inf = text;
	VrvLog("Editor: the sandbox saved as %s keeps its .inf (%ls)", mission.c_str(), inf.c_str());
}

} // namespace

void CameraGround(double &x, double &z)
{
	Vector pos(0.0f, 0.0f, 0.0f), dir(0.0f, 0.0f, 1.0f);
	GetCameraPosition(pos, dir);
	x = pos.x;
	z = pos.z;
	// Where the camera looks, when it looks down (the editor's camera mostly does).
	if(dir.y < -0.05f)
	{
		const float ground = TerrainFindFloor(pos.x, pos.z);
		const float t = (pos.y - ground) / -dir.y;
		if(t > 0.0f && t < 3000.0f) { x = pos.x + t * dir.x; z = pos.z + t * dir.z; }
	}
}

void Update(bool editorOpen, bool tabsMade)
{
	Visit &visit = Current();
	if(!editorOpen || !tabsMade) { visit.seen = false; vrv::editorbrush::SetLive(vrv::editorbrush::Live()); return; }
	const int page = IFace_GetInteger("editor.page");
	if(page != kMIRROR_PAGE && IFace_IsActive(kMIRROR_WINDOW + 1)) IFace_Deactivate(kMIRROR_WINDOW);
	if(page != kSHAPE_PAGE && IFace_IsActive(kSHAPE_WINDOW + 1)) IFace_Deactivate(kSHAPE_WINDOW);
	// A Save renames the running map: read its bounds again then.
	const char *trn = GetMapTRNFilename(), *bzn = GetMissionFilename();
	const std::string name = trn ? trn : "", mission = bzn ? bzn : "";
	if(!visit.seen)
	{
		// A new visit (the editor opened, or the map restarted): the last
		// press's lines are old news.
		for(const char *line : kSTATUS_VARS) IFace_SetString(line, "");
		visit.mission = mission;
		visit.inf = vrv::mapcreator::MissionInf();
		visit.sandbox = vrv::mapcreator::SandboxMap(visit.inf);
	}
	else if(mission != visit.mission)
	{
		KeepSandbox(visit, mission);
		visit.mission = mission;
	}
	if(!visit.seen || name != visit.trn)
	{
		visit.seen = true;
		visit.trn = name;
		ReadBounds(visit);
		// The .ter's points against the engine's world bounds (metres): the
		// live brush takes the first, in the engine's cells of 2 m.
		VrvLog("Editor: %s cells %d..%d x %d..%d (.ter%s), the engine's ground %.1f..%.1f x %.1f..%.1f m", name.c_str(), visit.bounds.minX,
			visit.bounds.minX + visit.bounds.width - 1, visit.bounds.minZ, visit.bounds.minZ + visit.bounds.depth - 1, visit.bounded ? "" : " unread",
			GetTerrainMinX(), GetTerrainMaxX(), GetTerrainMinZ(), GetTerrainMaxZ());
	}
	// The live brush paints with the Mirror tab's symmetry on the map's points.
	{
		vrv::editorbrush::Live live;
		const terrain::Symmetry s = ReadSymmetry(Get, 0.0, 0.0);
		live.on = visit.bounded && Clamped(kVARS[kV_LIVE], Get(kVARS[kV_LIVE].name)) != 0;
		live.mirror = s.mirror;
		live.count = s.count;
		live.seam = static_cast<int>(s.seam);
		live.minX = visit.bounds.minX;
		live.minZ = visit.bounds.minZ;
		live.width = visit.bounds.width;
		live.depth = visit.bounds.depth;
		vrv::editorbrush::SetLive(live);
		// Its line under the Height, Color and Texture pages (their windows
		// are all 425 high), so a stroke's copies come as no surprise.
		const bool line = live.on && (page == kHEIGHT_PAGE || page == kCOLOR_PAGE || page == kTEXTURE_PAGE);
		if(line)
		{
			char text[64];
			LiveLine(s, text, sizeof(text));
			IFace_SetString(kLIVE_VAR, text);
		}
		if(line != IFace_IsActive(kLIVE_WINDOW + 1)) { if(line) IFace_Activate(kLIVE_WINDOW); else IFace_Deactivate(kLIVE_WINDOW); }
	}
	const Action action = static_cast<Action>(Clamped(kVARS[kV_ACTION], IFace_GetInteger(kVARS[kV_ACTION].name)));
	if(page == kMIRROR_PAGE && action == kNONE)
	{
		char line[64] = "The map's .ter cannot be read.";
		if(visit.bounded)
		{
			double x = 0.0, z = 0.0;
			CameraGround(x, z);
			SourceLine(visit.bounds, ReadSymmetry(Get, x, z), line, sizeof(line));
		}
		IFace_SetString(kSOURCE_VAR, line);
	}
	if(action == kNONE) return;
	IFace_SetInteger(kVARS[kV_ACTION].name, kNONE);
	if(action == kOBJECTS || action == kUNDO_OBJECTS)
	{
		World world{ visit };
		ObjectReport r;
		const auto start = std::chrono::steady_clock::now();
		const Outcome outcome = PressObjects(world, action, Get, Objects(), r);
		const long long ms = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - start).count();
		char one[64], two[64];
		ObjectStatus(outcome, action, r, one, two, sizeof(one));
		IFace_SetString(kSTATUS_VARS[0], one);
		IFace_SetString(kSTATUS_VARS[1], two);
		VrvLog("Editor objects: %s on %s: %s; %u objects, %u in the source, %u built, %u removed, %u back, %u failed, %u off the map, %u on a seam; %lld ms",
			Name(action), name.c_str(), outcome == kDONE ? "done" : Name(outcome), static_cast<unsigned>(r.things), static_cast<unsigned>(r.source), static_cast<unsigned>(r.built),
			static_cast<unsigned>(r.removed), static_cast<unsigned>(r.restored), static_cast<unsigned>(r.failed), static_cast<unsigned>(r.outside),
			static_cast<unsigned>(r.same), ms);
		return;
	}
	Game game;
	Report report;
	const auto start = std::chrono::steady_clock::now();
	const Outcome outcome = Press(game, action, Get, report);
	const long long ms = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - start).count();
	SetStatus(outcome, action);
	VrvLog("Editor terrain: %s on %s (%ls, %dx%d): %s; %lld points checked, %lld differ, worst %.3f m; %lld ms", Name(action), name.c_str(),
		game.found.empty() ? L"no file" : game.found.c_str(), report.width, report.depth, Name(outcome), report.compared, report.differ, report.worst, ms);
}

} }
