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
#include "SatelliteRtsHost.h"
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
		trn = ReadResource(name, 1024U * 1024U, LoadFile);
		return trn;
	}
	float Floor(float x, float z) { return vrv::editorbrush::DirectHeight(x, z); }
	void Camera(double &x, double &z) { CameraGround(x, z); }
	// The player already chose the change: no engine "Are you sure?" on top
	// of it (T-502, the owner found it confusing).
	void Restart() { if(!editorbrush::RestartWithoutAsking()) IFace_ConsoleCmd("mission.restart"); }
};

int Get(const char *name) { return IFace_GetInteger(name); }

// The live line's map bounds, read once a visit from the .ter's header
// (saved: from the player's saved file), and whether the map is a Map
// Creator sandbox (its .inf).
struct Visit { bool seen = false, saved = false, bounded = false, sandbox = false; terrain::Grid bounds; std::string trn, mission, inf; fs::file_time_type deployedTime{};
	// The map already reported as not under addon: scanning the whole addon
	// tree again for the same name only repeats the same answer (T-786).
	std::string missed; };
Visit &Current() { static Visit visit; return visit; }
// The last objects' press, kept while the editor closes and opens again.
ObjectUndo &Objects() { static ObjectUndo undo; return undo; }
AutosaveState &Autosave() { static AutosaveState state; return state; }

void DiscoverExistingBackups(AutosaveState &state)
{
	if(state.mapBase.empty()) return;
	const std::wstring profile = vrv::profile::Folder();
	if(profile.empty()) return;
	const fs::path addon = fs::path(profile) / L"addon";
	std::error_code error;
	fs::file_time_type newest{};
	int bestSlot = 0;
	for(int s = 1; s <= state.keep; ++s)
	{
		const std::string stem = BackupStem(state.mapBase, s);
		fs::path candidate = addon / (stem + ".bzn");
		if(!fs::exists(candidate, error)) candidate = addon / (stem + ".ter");
		if(error || !fs::exists(candidate, error)) { error.clear(); continue; }
		const fs::file_time_type when = fs::last_write_time(candidate, error);
		if(error) { error.clear(); continue; }
		if(!bestSlot || when > newest) { newest = when; bestSlot = s; }
	}
	if(bestSlot > 0)
	{
		state.lastSlot = bestSlot;
		state.lastStem = BackupStem(state.mapBase, bestSlot);
	}
}

Outcome WriteIncrementalBackup(const Visit &visit, AutosaveState &state, bool automatic)
{
	const AutosaveConfig cfg = ReadAutosave(Get);
	const std::string clean = BackupBase(visit.trn.empty() ? visit.mission : visit.trn);
	if(clean.empty()) return kNO_MAP;
	if(clean != state.mapBase)
	{
		state.mapBase = clean;
		state.lastSlot = 0;
		state.lastStem.clear();
		state.elapsedSeconds = 0.0;
		state.keep = cfg.keep;
		DiscoverExistingBackups(state);
	}
	state.on = cfg.on;
	state.minutes = cfg.minutes;
	state.keep = cfg.keep;
	const std::wstring profile = vrv::profile::Folder();
	if(profile.empty()) return kWRITE_FAILED;
	const fs::path addon = fs::path(profile) / L"addon";
	std::error_code error;
	fs::create_directories(addon, error);
	const int slot = NextBackupSlot(state.lastSlot, state.keep);
	const std::string stem = BackupStem(clean, slot);
	const fs::path bznPath = addon / (stem + ".bzn");
	if(vrv::editorbrush::SaveBackupWithoutRenaming(bznPath.c_str()))
	{
		if(!visit.inf.empty())
		{
			const fs::path infPath = addon / (stem + ".inf");
			const std::string infText = vrv::mapcreator::SavedInf(visit.inf, stem + ".bzn");
			std::ofstream out(infPath, std::ios::binary | std::ios::trunc);
			out.write(infText.data(), static_cast<std::streamsize>(infText.size()));
			const std::string metaText = vrv::mapcreator::SavedMeta(visit.inf);
			std::ofstream metaOut(addon / (stem + ".vrvmeta"), std::ios::binary | std::ios::trunc);
			metaOut.write(metaText.data(), static_cast<std::streamsize>(metaText.size()));
		}
		state.lastSlot = slot;
		state.lastStem = stem;
		state.elapsedSeconds = 0.0;
		++state.savedCount;
		return kDONE;
	}
	Game game;
	return PressBackup(game, Get, state, automatic);
}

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
	float Floor(float x, float z) { return vrv::editorbrush::DirectHeight(x, z); }
	int Build(const terrain::Thing &kind, const terrain::Pose &p, bool label)
	{
		const auto V = [](const double *v) { return Vector(static_cast<float>(v[0]), static_cast<float>(v[1]), static_cast<float>(v[2])); };
		const Matrix m(V(p.right), V(p.up), V(p.front), V(p.posit));
		const auto snapshot = vrv::editorbrush::CaptureGround(static_cast<float>(p.posit[0]), static_cast<float>(p.posit[2]), 48.0f);
		const Handle h = BuildObject(kind.odf.c_str(), kind.team, m);
		if(h && label && !kind.label.empty()) SetLabel(h, kind.label.c_str());
		vrv::editorbrush::RestoreGround(snapshot);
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
	case kBACKUP_NOW: return "Save backup now";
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

// T-720: a Shape press changes the running ground at once instead of writing
// the map and restarting it. The heights go in through the editor's own calls
// (EngineEditorBrush.h), a few rows a tick, so a big map does not stall; the
// files are written too (the map's .ter and the .vrvundo beside it), so the
// editor's Save and a later restart keep the change.
struct GroundTask
{
	bool active = false, undo = false;
	terrain::Grid grid;
	fs::path path;
	std::string undoBytes, writeBytes;
	int row = 0, written = 0;
	Action action = kNONE;
	std::string name;
};
GroundTask &Ground() { static GroundTask task; return task; }
// The map's last change went in live: its Undo has only heights to put back,
// so it can go live too (a restart's Undo covers colours and textures).
bool &LiveUndo() { static bool live = false; return live; }

bool BeginGround(const std::string &name, Action action)
{
	GroundTask task;
	Game game;
	Report report;
	std::string bytes;
	const Outcome outcome = Plan(game, action, Get, report, task.grid, task.path, bytes);
	if(outcome != kDONE)
	{
		SetStatus(outcome, action);
		VrvLog("Editor terrain live: %s on %s: %s; %lld points checked, %lld differ, worst %.3f m", Name(action), name.c_str(), Name(outcome),
			report.compared, report.differ, report.worst);
		return false;
	}
	if(action == kUNDO)
	{
		if(!game.Load(game.Undo(task.path), task.writeBytes)) { SetStatus(kNO_UNDO, action); return false; }
		task.undoBytes = bytes;
	}
	else
	{
		task.undoBytes = bytes;
		task.writeBytes = terrain::Write(task.grid);
	}
	task.name = name;
	task.action = action;
	task.undo = action == kUNDO;
	task.active = true;
	LiveUndo() = true;
	Ground() = task;
	VrvLog("Editor terrain live: %s on %s: %d x %d points, %lld checked", Name(action), name.c_str(), task.grid.width, task.grid.depth, report.compared);
	return true;
}

// A strip of rows a tick; true when the whole ground is in and the files are
// written.
bool StepGround()
{
	GroundTask &task = Ground();
	if(!task.active) return true;
	const auto start = std::chrono::steady_clock::now();
	while(task.row < task.grid.depth)
	{
		int rows = task.grid.depth - task.row;
		if(rows > 8) rows = 8;
		task.written += vrv::editorbrush::WriteHeightRows(task.grid.minX, task.grid.minZ, task.grid.width, task.grid.depth, task.row, rows, task.grid.height.data());
		task.row += rows;
		if(std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - start).count() >= 4.0) return false;
	}
	Game game;
	const bool stored = game.Store(game.Undo(task.path), task.undoBytes) && game.Store(task.path, task.writeBytes);
	if(stored)
	{
		vrv::editorbrush::RefreshGround();
		vrv::satrts::InvalidateRouteCache();
		IFace_SetString(kSTATUS_VARS[0], task.undo ? "Undone now, no reload." : "Applied now, no reload.");
		IFace_SetString(kSTATUS_VARS[1], "Undo puts it back.");
	}
	else SetStatus(kWRITE_FAILED, task.action);
	VrvLog("Editor terrain live: %s on %s: %s; %lld cells, %d rows", Name(task.action), task.name.c_str(), stored ? "done" : "write failed",
		static_cast<long long>(task.written), task.grid.depth);
	task = GroundTask();
	return true;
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
		h = ReadResource(ter, 64U * 1024U * 1024U, LoadFile).substr(0, 16);
	}
	if(h.size() < 16 || h.compare(0, 8, std::string("TERR\x05\x00\x00\x00", 8)) != 0) { visit.saved = false; return; }
	visit.bounds.minX = terrain::Int16(h, 8);
	visit.bounds.minZ = terrain::Int16(h, 10);
	visit.bounds.width = terrain::Int16(h, 12) - visit.bounds.minX;
	visit.bounds.depth = terrain::Int16(h, 14) - visit.bounds.minZ;
	visit.bounded = visit.bounds.width > 0 && visit.bounds.depth > 0;
	visit.saved = visit.saved && visit.bounded;
}

// An editor Save under a new name keeps a sandbox a sandbox, or prepares a
// skirmish map: the map's .inf goes beside the saved .bzn under the new name,
// and files are copied to addon\Missions\Instant\VRV Skirmish\<stem>\ so the
// engine's Instant Action lists and loads it regardless of what subfolder
// under addon\ the player saved into.
void DeploySavedMap(Visit &visit, const std::string &mission)
{
	if(mission.size() < 5 || visit.missed == mission) return;
	const fs::path bzn = vrv::mapcreator::NewestInAddon(mission);
	if(bzn.empty())
	{
		VrvLog("Editor: %s saved, but not under addon: not deployed to Instant Action", mission.c_str());
		visit.missed = mission;
		return;
	}
	visit.missed.clear();

	std::error_code error;
	const fs::file_time_type bznTime = fs::last_write_time(bzn, error);
	if(!error && visit.deployedTime.time_since_epoch().count() != 0 && bznTime == visit.deployedTime) return;

	const std::string stem = bzn.stem().string();
	fs::path inf = bzn;
	inf.replace_extension(L".inf");
	if(!fs::exists(inf, error))
	{
		std::string text;
		if(!visit.inf.empty()) text = vrv::mapcreator::SavedInf(visit.inf, mission);
		else text = vrv::mapcreator::StrategyInf(stem);
		std::ofstream out(inf, std::ios::binary | std::ios::trunc);
		if(out.write(text.data(), static_cast<std::streamsize>(text.size())))
		{
			visit.inf = text;
			const std::string metaText = vrv::mapcreator::SavedMeta(text);
			fs::path meta = inf;
			meta.replace_extension(L".vrvmeta");
			std::ofstream metaOut(meta, std::ios::binary | std::ios::trunc);
			metaOut.write(metaText.data(), static_cast<std::streamsize>(metaText.size()));
			VrvLog("Editor: %s keeps its .inf (%ls)", mission.c_str(), inf.c_str());
		}
	}
	else if(visit.inf.empty())
	{
		std::ifstream in(inf, std::ios::binary);
		if(in) visit.inf.assign((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
	}

	const std::wstring profile = vrv::profile::Folder();
	if(!profile.empty())
	{
		const fs::path instantDir = fs::path(profile) / L"addon" / L"Missions" / L"Instant" / L"VRV Skirmish" / bzn.stem();
		if(_wcsicmp(bzn.parent_path().c_str(), instantDir.c_str()) != 0)
		{
			fs::create_directories(instantDir, error);
			if(!error)
			{
				const wchar_t *const exts[] = { L".bzn", L".inf", L".ter", L".trn", L".sky", L".wat", L".dds", L".des", L".vrvmeta" };
				int copied = 0;
				for(const wchar_t *ext : exts)
				{
					fs::path src = bzn;
					src.replace_extension(ext);
					fs::path dst = instantDir / (bzn.stem().wstring() + ext);
					if(fs::exists(src, error))
					{
						const auto srcTime = fs::last_write_time(src, error);
						const auto dstTime = fs::exists(dst, error) ? fs::last_write_time(dst, error) : fs::file_time_type{};
						if(!fs::exists(dst, error) || srcTime > dstTime)
						{
							fs::copy_file(src, dst, fs::copy_options::overwrite_existing, error);
							if(!error) ++copied;
						}
					}
				}
				if(copied > 0)
					VrvLog("Editor: deployed %s (%d files) to %ls for Instant Action", mission.c_str(), copied, instantDir.c_str());
			}
		}
	}
	if(!error) visit.deployedTime = bznTime;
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
	static std::chrono::steady_clock::time_point s_LastTick{};
	static std::chrono::steady_clock::time_point s_LastBackupNotice{};
	const auto now = std::chrono::steady_clock::now();
	// T-720: a live shape runs to its end even if the editor closes meanwhile.
	if(Ground().active && !StepGround()) return;
	if(!editorOpen || !tabsMade)
	{
		visit.seen = false;
		s_LastTick = std::chrono::steady_clock::time_point{};
		vrv::editorbrush::SetLive(vrv::editorbrush::Live());
		return;
	}
	double dtSeconds = 0.0;
	if(s_LastTick.time_since_epoch().count() != 0)
	{
		dtSeconds = std::chrono::duration<double>(now - s_LastTick).count();
		if(dtSeconds < 0.0 || dtSeconds > 5.0) dtSeconds = 0.0;
	}
	s_LastTick = now;
	const int page = IFace_GetInteger("editor.page");
	if(page != kMIRROR_PAGE && IFace_IsActive(kMIRROR_WINDOW + 1)) IFace_Deactivate(kMIRROR_WINDOW);
	if(page != kSHAPE_PAGE && IFace_IsActive(kSHAPE_WINDOW + 1)) IFace_Deactivate(kSHAPE_WINDOW);
	if(page != kSAVE_PAGE && IFace_IsActive(kSAVE_WINDOW + 1)) IFace_Deactivate(kSAVE_WINDOW);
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
		DeploySavedMap(visit, mission);
		visit.mission = mission;
	}
	if(!visit.seen || name != visit.trn)
	{
		visit.seen = true;
		visit.trn = name;
		ReadBounds(visit);
		DeploySavedMap(visit, mission);
		// The .ter's points against the engine's world bounds (metres): the
		// live brush takes the first, in the engine's cells of 2 m.
		VrvLog("Editor: %s cells %d..%d x %d..%d (.ter%s), the engine's ground %.1f..%.1f x %.1f..%.1f m", name.c_str(), visit.bounds.minX,
			visit.bounds.minX + visit.bounds.width - 1, visit.bounds.minZ, visit.bounds.minZ + visit.bounds.depth - 1, visit.bounded ? "" : " unread",
			GetTerrainMinX(), GetTerrainMaxX(), GetTerrainMinZ(), GetTerrainMaxZ());
	}
	// Only a new visit or a new map name deploys: a Save renames the running map,
	// and both branches above see that. Deploying every UI tick walked the whole
	// addon tree 2036 times in one editor visit (T-786).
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
	AutosaveState &autosave = Autosave();
	const std::string cleanBase = BackupBase(name.empty() ? mission : name);
	if(cleanBase != autosave.mapBase)
	{
		autosave.mapBase = cleanBase;
		autosave.lastSlot = 0;
		autosave.lastStem.clear();
		autosave.elapsedSeconds = 0.0;
		autosave.keep = ReadAutosave(Get).keep;
		DiscoverExistingBackups(autosave);
	}
	const bool timerDue = AutosaveStep(autosave, name.empty() ? mission : name, dtSeconds, Get);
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
	if(action == kBACKUP_NOW || (action == kNONE && timerDue))
	{
		if(action == kBACKUP_NOW) IFace_SetInteger(kVARS[kV_ACTION].name, kNONE);
		const bool automatic = action != kBACKUP_NOW;
		const auto start = std::chrono::steady_clock::now();
		const Outcome outcome = WriteIncrementalBackup(visit, autosave, automatic);
		const long long ms = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - start).count();
		char one[64], two[64];
		BackupStatus(outcome, autosave.lastStem, autosave.lastSlot, autosave.keep, automatic, one, two, sizeof(one));
		IFace_SetString(kSTATUS_VARS[0], one);
		IFace_SetString(kSTATUS_VARS[1], two);
		s_LastBackupNotice = std::chrono::steady_clock::now();
		VrvLog("Editor backup (%s) on %s: %s (%s, slot %d/%d, total %u); %lld ms",
			automatic ? "auto" : "manual", name.c_str(), outcome == kDONE ? "saved" : Name(outcome),
			autosave.lastStem.empty() ? "-" : autosave.lastStem.c_str(), autosave.lastSlot, autosave.keep, autosave.savedCount, ms);
		return;
	}
	if(page == kSAVE_PAGE && action == kNONE)
	{
		const bool recentNotice = s_LastBackupNotice.time_since_epoch().count() != 0 &&
			std::chrono::duration<double>(now - s_LastBackupNotice).count() < 3.0;
		if(!recentNotice)
		{
			char one[64], two[64];
			AutosaveStatus(autosave, one, two, sizeof(one));
			IFace_SetString(kSTATUS_VARS[0], one);
			IFace_SetString(kSTATUS_VARS[1], two);
		}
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
	// T-720: the Shape tab's tools change the ground in play, not by a reload.
	const bool liveShape = action == kSMOOTH || action == kROUGH_UP || action == kROUGH_DOWN || action == kRELIEF_UP || action == kRELIEF_DOWN ||
		(action == kUNDO && LiveUndo());
	if(liveShape && vrv::editorbrush::CanWriteGround())
	{
		VrvLog("Editor terrain: %s on %s at once", Name(action), name.c_str());
		if(BeginGround(name, action)) StepGround();
		return;
	}
	LiveUndo() = false;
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
