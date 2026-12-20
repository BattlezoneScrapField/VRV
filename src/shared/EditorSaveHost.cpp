// The map editor's Save dialog in the game (EditorSave.h, EditorSaveHost.h):
// the player's name, description and author, the map's own numbers, a direct
// save under <profile>\addon\Missions\Instant\VRV Skirmish\<stem>, and the
// satellite picture the game's own map previews are made from.
//
// The save uses the editor's direct save (EditorBrushHost.h
// SaveBackupWithoutRenaming): .bzn, .ter, .trn, .sky and .wat at the path
// given, without the engine's file dialog and without renaming the running
// map. The .inf and .des go beside them, so the next save and a later load
// find the same details.
//
// The picture (T-837): the editor's own camera straight down over the map's
// middle with a narrow view, every window and the cursor off, fog out and
// visibility wide, then the game's own screenshot command. The frame's
// centred square is the map, the way the stock maps' previews were made,
// written as an uncompressed DX10 sRGB DDS (T-508: the game shows sRGB data
// as it is).
#include <ScriptUtils.h>
#include <Windows.h>
#include <wincodec.h>
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <set>
#include <string>
#include <system_error>
#include <vector>
#include "EditorPools.h"
#include "EditorProjects.h"
#include "EditorSave.h"
#include "EditorSaveHost.h"
#include "EditorBrushHost.h"
#include "EditorPreviewHost.h"
#include "EngineLodGate.h"
#include "EngineMessages.h"
#include "IFaceText.h"
#include "MapCreatorHost.h"
#include "ProfilePath.h"
#include "VrvLog.h"
#include "WorkshopBootstrap.h"
#pragma comment(lib, "ole32.lib")
#pragma comment(lib, "windowscodecs.lib")

namespace vrv { namespace editorsave {

namespace {

namespace fs = std::filesystem;

const char *const kNAME = "vrv.editor.save.name";
const char *const kDESC = "vrv.editor.save.desc";
const char *const kAUTHOR = "vrv.editor.save.author";
const char *const kSTATS = "vrv.editor.save.stats";
const char *const kSTATUS = "vrv.editor.save.status";
const char *const kSAVE_PRESS = "vrv.editor.save.press";
const char *const kCLEAR_PRESS = "vrv.editor.clear.press";
const char *const kVARS_WINDOW = "VrvEditorSaveVars";
const char *const kSAVE_WINDOW = "VrvEditorMapSave";
const char *const kCLEAR_WINDOW = "VrvEditorClear";
// T-719: the saved maps' list and its rows.
const char *const kPROJECTS_WINDOW = "VrvEditorProjects";
const char *const kPROJECTS_PRESS = "vrv.editor.projects.press";
const char *const kPROJECTS_REFRESH = "vrv.editor.projects.refresh";
// T-718: 1 Final (a strategy map), 0 Editing (a sandbox kept editable).
const char *const kFINAL = "vrv.editor.save.final";
// T-715: a pool object made from the tile the Texture page has selected.
const char *const kPOOL_PRESS = "vrv.editor.pool.press";
const wchar_t *const kPOOL_FOLDER = L"VRV Generated";
// T-716: the invisible sound-loop spawner made for this map.

std::string ReadFile(const fs::path &path, size_t limit = 256U * 1024U)
{
	if(path.empty()) return std::string();
	std::ifstream in(path, std::ios::binary);
	if(!in) return std::string();
	std::string bytes((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
	if(bytes.size() > limit) bytes.resize(limit);
	return bytes;
}
bool WriteFile(const fs::path &path, const std::string &bytes)
{
	std::ofstream out(path, std::ios::binary | std::ios::trunc);
	return out && out.write(bytes.data(), static_cast<std::streamsize>(bytes.size())) && out.flush();
}
std::string OdfOf(Handle h)
{
	char odf[64] = "";
	if(!GetObjInfo(h, Get_ODF, odf)) return std::string();
	std::string s(odf);
	if(s.size() > 4 && !_stricmp(s.c_str() + s.size() - 4, ".odf")) s.erase(s.size() - 4);
	return s;
}
bool Has(const std::string &text, const char *part) { return Lower(text).find(part) != std::string::npos; }

std::string Base(const char *file)
{
	if(!file) return std::string();
	std::string s(file);
	const size_t slash = s.find_last_of("\\/");
	if(slash != std::string::npos) s.erase(0, slash + 1);
	const size_t dot = s.find_last_of('.');
	if(dot != std::string::npos) s.erase(dot);
	return s;
}
std::string HumanName(const std::string &stem)
{
	std::string s = stem;
	for(char &c : s) if(c == '_' || c == '-') c = ' ';
	return Trim(s);
}

std::string GetText(const char *name)
{
	char line[128] = "";
	IFace_GetString(name, line, static_cast<int>(sizeof(line) - 1));
	return std::string(line);
}
void SetText(const char *name, const std::string &text) { IFace_SetString(name, vrv::iface::Fit(text).c_str()); }
void Say(const std::string &line)
{
	SetText(kSTATUS, line);
}
int GetInt(const char *name) { return IFace_GetInteger(name); }
void SetInt(const char *name, int value) { IFace_SetInteger(name, value); }

// T-715: the running map's .trn: a file the editor saved in this session is
// not in the game's file list (LoadFile cannot see it), so the newest under
// addon is read from disk first, as a saved project is.
std::string ReadMapFile(const char *file)
{
	const std::string name = Base(file);
	if(name.empty()) return std::string();
	const std::string newest = vrv::mapcreator::NewestInAddon(name + ".trn").string();
	if(!newest.empty())
	{
		const std::string bytes = ReadFile(fs::path(newest));
		if(!bytes.empty()) return bytes;
	}
	size_t count = 0;
	const std::string trn = name + ".trn";
	LoadFile(trn.c_str(), nullptr, count);
	if(!count || count > 1024U * 1024U) return std::string();
	std::string bytes(count, '\0');
	if(!LoadFile(trn.c_str(), &bytes[0], count)) return std::string();
	bytes.resize(count);
	return bytes;
}

// A file from the game's own indexed files (the stock pool's model), or
// nothing.
std::string GameFile(const char *name, size_t limit = 1024U * 1024U)
{
	size_t count = 0;
	LoadFile(name, nullptr, count); // false for a size query, the size is set
	if(!count || count > limit) return std::string();
	std::string bytes(count, '\0');
	if(!LoadFile(name, &bytes[0], count)) return std::string();
	bytes.resize(count);
	return bytes;
}

bool IndexMapFolder(const fs::path &folder)
{
	// A file written through the editor's absolute path is not necessarily
	// visible by basename in a save-game load. Index the completed folder in
	// base, which remains available after the active mission stream is gone.
	const fs::path root = fs::path(vrv::profile::Folder()) / L"addon";
	const fs::path relative = folder.lexically_relative(root);
	if(relative.empty()) return false;
	for(const auto &part : relative) if(part == L"..") return false;
	const std::string directory = vrv::editorprojects::Narrow(relative.wstring());
	if(directory.find_first_of("\"?\r\n") != directory.npos) return false;
	return ExecRuntimeCfg("ConfigureFileSystem(){ConfigureStream(\"base\"){AddDirRecurse("
		"\"@mydocsdir\\addon\\" + directory + "\");}}");
}

bool IndexSavedMap(const fs::path &bzn, const std::string &contents)
{
	const std::string map = vrv::editorprojects::Narrow(bzn.filename().wstring());
	if(contents.empty()) return false;
	if(GameFile(map.c_str(), contents.size()) == contents) return true;
	const bool found = IndexMapFolder(bzn.parent_path()) && GameFile(map.c_str(), contents.size()) == contents;
	VrvLog("Editor save: %s %s the file index", map.c_str(), found ? "matches" : "could not be confirmed in");
	return found;
}

// T-715/T-837: the Texture page's selected tile as a pool, kept in the
// player's own VRV resources (addon\VRV Generated): Pool_<texture>.odf, its
// copy of the stock pool's model and the plate's material (EditorPools.h).
// The folder joins the game's files at once, so the pool is Place's object
// now; the Object tool's Resources list carries it from the next start
// (MapPreparation.cpp GeneratedEditorObjects).
void MakePool()
{
	using namespace vrv::editorpools;
	const int slot = IFace_GetInteger("editor.texture.index");
	const char *trn = GetMapTRNFilename();
	const std::string world = ReadMapFile(trn);
	if(world.empty()) { Say("The map's .trn could not be read."); VrvLog("Editor pool: %s unreadable", trn ? trn : "(no trn)"); return; }
	const std::string texture = TileTexture(world, slot);
	if(texture.empty()) { Say("The Texture page's tile has no texture in this map."); VrvLog("Editor pool: tile %d has no TileTexture", slot); return; }
	const std::string dds = DdsName(texture);
	if(dds.empty() || !DoesFileExist(dds.c_str())) { Say("The game has no " + dds + " for tile " + std::to_string(slot) + "."); VrvLog("Editor pool: tile %d = %s, no %s", slot, texture.c_str(), dds.c_str()); return; }
	const std::string material = MaterialName(texture);
	const std::string mesh = Mesh(GameFile(kBASE_MESH), material);
	if(mesh.empty()) { Say("The game's pool model is not the one VRV knows."); VrvLog("Editor pool: %s missing or changed", kBASE_MESH); return; }
	const std::wstring profile = vrv::profile::Folder();
	if(profile.empty()) { Say("No player profile."); return; }
	const fs::path folder = fs::path(profile) / L"addon" / kPOOL_FOLDER;
	std::error_code error;
	fs::create_directories(folder, error);
	const std::string name = Name(texture);
	const std::wstring wide(name.begin(), name.end()), wideMaterial(material.begin(), material.end());
	const bool normal = DoesFileExist(MapName(dds, 'n').c_str()), specular = DoesFileExist(MapName(dds, 's').c_str()), glow = DoesFileExist(MapName(dds, 'e').c_str());
	const fs::path odf = folder / (wide + L".odf");
	if(!WriteFile(folder / wideMaterial, Material(dds, normal, specular, glow)) || !WriteFile(folder / (wide + L".msh"), mesh) ||
		!WriteFile(odf, Odf(texture, Base(GetMissionFilename()))))
	{
		Say("The pool could not be written.");
		VrvLog("Editor pool: %ls failed", odf.c_str());
		return;
	}
	// The folder again in the game's base stream (as AnnouncerHost does): a
	// file written now is not in the index the game made at its start.
	const bool mounted = ExecRuntimeCfg("ConfigureFileSystem(){ConfigureStream(\"base\"){AddDirRecurse(\"@mydocsdir\\addon\\VRV Generated\");}}");
	const std::string odfName = name + ".odf";
	const bool seen = mounted && DoesFileExist(odfName.c_str()) && DoesFileExist((name + ".msh").c_str());
	if(seen) IFace_SetString("editor.object.config", name.c_str()); // Place puts it down now
	Say(seen ? name + " made and picked: Place puts it down. Resources lists it from the next start."
		: name + " made. It can be placed from the next start (Resources list).");
	VrvLog("Editor pool: tile %d = %s -> %ls (%s, plate %s%s%s%s), %s", slot, texture.c_str(), odf.c_str(), material.c_str(), dds.c_str(),
		normal ? " +n" : "", specular ? " +s" : "", glow ? " +e" : "", seen ? "in the game's files now" : "from the next start");
}

// T-719: every .bzn under the profile's addon folder, newest first; T-763:
// all of them, paged kROWS per page, so project 11 and beyond load too. A
// row's Load runs the editor's own load command.
std::vector<vrv::editorprojects::Project> &Projects()
{
	static std::vector<vrv::editorprojects::Project> list;
	return list;
}
int &ProjectsPage()
{
	static int page = 0;
	return page;
}

void DrawProjects()
{
	const int total = static_cast<int>(Projects().size());
	const int start = vrv::editorprojects::PageStart(total, ProjectsPage());
	ProjectsPage() = total <= 0 ? 0 : start / vrv::editorprojects::kROWS;
	for(int i = 0; i < vrv::editorprojects::kROWS; ++i)
	{
		char name[32];
		std::snprintf(name, sizeof(name), "vrv.editor.projects.row%d", i + 1);
		const int at = start + i;
		SetText(name, at < total ? vrv::editorprojects::Narrow(Projects()[at].label) : std::string());
	}
	char info[64];
	std::snprintf(info, sizeof(info), "Page %d/%d (%d maps)", ProjectsPage() + 1, vrv::editorprojects::AllPages(total), total);
	SetText("vrv.editor.projects.pageinfo", info);
}

void RefreshProjects(const std::wstring &profile)
{
	Projects() = profile.empty() ? std::vector<vrv::editorprojects::Project>() : vrv::editorprojects::Scan((fs::path(profile) / L"addon").wstring(), vrv::editorprojects::kMAX);
	ProjectsPage() = 0;
	DrawProjects();
	VrvLog("Editor projects: %u saved maps under addon", static_cast<unsigned>(Projects().size()));
}

void MoveProjectPage(int step)
{
	const int pages = vrv::editorprojects::AllPages(static_cast<int>(Projects().size()));
	int page = ProjectsPage() + step;
	if(page < 0) page = 0;
	if(page >= pages) page = pages - 1;
	ProjectsPage() = page;
	DrawProjects();
}

void LoadProject(int row)
{
	const std::vector<vrv::editorprojects::Project> &list = Projects();
	const int total = static_cast<int>(list.size());
	const int at = vrv::editorprojects::PageStart(total, ProjectsPage()) + row - 1;
	if(row < 1 || row > vrv::editorprojects::kROWS || at < 0 || at >= total) { Say("That project is not in the list."); return; }
	const fs::path file(list[at].file);
	// Older projects created during this session may also need indexing
	// before the engine resolves the mission embedded in their save.
	if(!IndexSavedMap(file, ReadFile(file, 64U * 1024U * 1024U))) {
		Say("Could not locate this project in the game's map index.");
		return;
	}
	if(!vrv::editorbrush::SetDialogFolder(file.parent_path().wstring())) VrvLog("Editor projects: the load dialog's folder was not set");
	const std::string command = vrv::editorprojects::LoadCommand(list[at].file);
	VrvLog("Editor projects: loading %ls: %s", file.c_str(), command.c_str());
	Say("Loading " + vrv::editorprojects::Narrow(file.stem().wstring()) + "...");
	IFace_ConsoleCmd(command.c_str(), false);
}

// The running map's saved details: the .inf/.des beside its newest saved
// .ter under addon (the editor writes there), or nothing for a map not saved
// by the editor yet.
struct Saved
{
	bool any = false;
	std::string inf, des;
	fs::path infPath, desPath;
};

Saved FindSaved()
{
	Saved saved;
	const char *mission = GetMissionFilename();
	const std::string mapName = mission ? mission : "";
	fs::path inf;
	if(!mapName.empty())
	{
		std::string name = mapName;
		const size_t dot = name.find_last_of('.');
		if(dot != std::string::npos) name.erase(dot);
		inf = vrv::mapcreator::NewestInAddon(name + ".inf");
	}
	if(inf.empty())
	{
		const std::string base = Base(GetMapTRNFilename());
		if(!base.empty())
		{
			const fs::path ter = vrv::mapcreator::NewestInAddon(base + ".ter");
			if(!ter.empty()) { inf = ter; inf.replace_extension(L".inf"); }
		}
	}
	if(inf.empty())
	{
		const std::string base = Base(GetMapTRNFilename());
		if(!base.empty())
		{
			const fs::path des = vrv::mapcreator::NewestInAddon(base + ".des");
			if(!des.empty()) { saved.desPath = des; saved.des = ReadFile(des); saved.any = true; }
		}
		return saved;
	}
	saved.infPath = inf;
	saved.inf = ReadFile(inf);
	fs::path des = inf;
	des.replace_extension(L".des");
	saved.desPath = des;
	saved.des = ReadFile(des);
	saved.any = !saved.inf.empty() || !saved.des.empty();
	return saved;
}

Info &Current()
{
	static Info info;
	return info;
}

struct Visit
{
	bool loaded = false;
	std::string key;
	Info info;
};
Visit &State()
{
	static Visit visit;
	return visit;
}

void Push(Info &info)
{
	SetText(kNAME, info.name);
	SetText(kDESC, info.description);
	SetText(kAUTHOR, info.author);
	char line[128];
	StatsLine(info, line, sizeof(line));
	SetText(kSTATS, line);
}

// The running map's objects: Pools and Loose the way the stock .des files
// count them (pool objects; scrap piles are five loose pieces each, checked
// against every stock map's numbers), Base to Base as the distance between
// the two bases, Map size from the engine's ground bounds.
void Collect(Info &info)
{
	int pools = 0, loose = 0;
	float farthest = 0.0f;
	std::vector<std::pair<int, Vector>> bases;
	size_t count = 0;
	GetAllGameObjectHandles(count, nullptr);
	std::vector<Handle> handles(count);
	if(count && GetAllGameObjectHandles(count, handles.data()))
	{
		for(size_t i = 0; i < count && i < handles.size(); ++i)
		{
			const Handle h = handles[i];
			if(!h || !IsAround(h)) continue;
			const std::string odf = Lower(OdfOf(h));
			if(odf.find("pool") != std::string::npos) ++pools;
			const char *label = GetLabel(h);
			const std::string tag = label ? Lower(Trim(label)) : std::string();
			if(odf.find("scrap") != std::string::npos || tag == "scrap") ++loose;
			if(odf.find("recy") != std::string::npos || odf.find("scup") != std::string::npos || odf.find("pspwn") != std::string::npos)
			{
				Matrix pose;
				GetPosition(h, pose);
				bases.push_back(std::make_pair(GetTeamNum(h), pose.posit));
			}
		}
	}
	for(size_t i = 0; i < bases.size(); ++i)
		for(size_t j = i + 1; j < bases.size(); ++j)
		{
			if(bases[i].first == bases[j].first) continue;
			const float dx = bases[i].second.x - bases[j].second.x;
			const float dy = bases[i].second.y - bases[j].second.y;
			const float dz = bases[i].second.z - bases[j].second.z;
			const float d = std::sqrt(dx * dx + dy * dy + dz * dz);
			if(d > farthest) farthest = d;
		}
	info.pools = pools;
	info.loose = loose * 5;
	info.baseToBase = farthest > 0.0f ? static_cast<int>(farthest / 10.0f + 0.5f) * 10 : 0;
	const float width = std::fabs(GetTerrainMaxX() - GetTerrainMinX());
	const float depth = std::fabs(GetTerrainMaxZ() - GetTerrainMinZ());
	info.size = SizeName(width > depth ? width : depth);
}

void LoadOnce()
{
	Visit &visit = State();
	if(visit.loaded) return;
	visit.loaded = true;
	const char *mission = GetMissionFilename();
	const char *trn = GetMapTRNFilename();
	visit.key = std::string(mission ? mission : "") + "|" + std::string(trn ? trn : "");
	Info info;
	const Saved saved = FindSaved();
	info.description = saved.any ? ReadDes(saved.des).description : std::string();
	info.author = saved.any ? ReadDes(saved.des).author : std::string();
	info.name = saved.any ? InfName(saved.inf) : std::string();
	if(info.name.empty())
	{
		const std::string base = Base(trn);
		info.name = HumanName(base.empty() ? Base(mission) : base);
	}
	Collect(info);
	Current() = info;
	visit.info = info;
	Push(Current());
	VrvLog("Editor save: loaded %s", saved.any ? saved.infPath.string().c_str() : "(no saved .inf: a new name)");
}

// ---------------------------------------------------------------------------
// The satellite picture (T-837): the map seen from straight above, the way
// the stock previews were made (braveliltoaster.dds), not the editor's view
// as it stands.
//
// The editor's own camera (2.0.185 "EDITOR", per frame 0x11540e) is driven:
// the point it turns about over the map's middle at the ground's middle
// height, pitch straight down, yaw 0, the distance and field of view from
// EditorSave.h PictureFor, near and far around the map. The targets and the
// smoothed values are both written every tick, so there is no glide. Nothing
// goes through CameraReady/CameraFinish: in the editor CameraReady only
// queues the engine's CINERACTIVE view, the editor keeps drawing, and the
// queued view takes over when the editor closes (owner's log 12.11.2026:
// "[View] Entering run code [CINERACTIVE]" on leaving the editor, no HUD,
// the game at about a turn a second, only quitting got out).
//
// The editor's windows go off by name; anything else the interface would
// draw is hidden by its drawn bit for the picture's ticks, the mouse cursor
// with it, and the green brush is put under the ground
// (EditorPreviewHost.h Bury). The game's screenshot command writes a PNG
// into <profile>\screenshots.
namespace cam {
const DWORD kTARGET = 0x6d847c;    // x, y, z the camera turns about
const DWORD kSMOOTH = 0x6d8488;    // the same, as drawn
const DWORD kPITCH = 0xa87b414;    // radians down from level; drawn value at +4
const DWORD kYAW = 0xa87b41c;      // radians; drawn value at +4
const DWORD kDISTANCE = 0xa87b424; // metres; drawn value at +4
const DWORD kFOV_USED = 0xa87b430; // radians the projection was last built with
const DWORD kOPTIONS = 0x4c2ec0;   // the options record*
const int kOPTIONS_FOV = 0xd16;    // byte: whole horizontal degrees
const DWORD kVIEW = 0x5fc298;      // the drawn camera*
const int kNEAR = 0x3c0, kFAR = 0x3c4;
const DWORD kSCREEN_WIDTH = 0x580e494, kSCREEN_HEIGHT = 0x580e498;
const DWORD kCURSOR = 0xa8edf68;   // above 0: the cursor is drawn and hit-tested
const DWORD kROOT = 0xa8ee2dc;     // the interface's desktop control*
const int kCHILDREN = 0x17c;       // byte set; +4 first node {control, previous, next}
const int kFLAGS = 0x118;          // 0x10 active, 0x20 drawn
const int kNAME = 0xfc;            // std::string
const float kDOWN = 1.5707964f;    // the engine's own key limit for pitch
const int kSETTLE_TICKS = 20;      // the ground's detail catches up at the new height
}

template<typename T> T &At(unsigned char *base, DWORD offset) { return *reinterpret_cast<T *>(base + offset); }

// The instructions that read or write each value above, as 2.0.185 has them.
// Another build of the game only loses the picture; the save itself stands.
bool CameraCodeKnown(unsigned char *image)
{
	struct Site { DWORD at; unsigned char op[4]; int size; DWORD data; };
	const Site sites[] = {
		{ 0x11542b, { 0x8b, 0x35 }, 2, cam::kVIEW },                   // mov esi, [camera]
		{ 0x11543b, { 0xa1 }, 1, cam::kOPTIONS },                       // mov eax, [options]
		{ 0x1154d7, { 0xf3, 0x0f, 0x11, 0x0d }, 4, cam::kPITCH },       // movss [pitch], xmm1
		{ 0x115589, { 0xf3, 0x0f, 0x11, 0x1d }, 4, cam::kYAW },         // movss [yaw], xmm3
		{ 0x115603, { 0xf3, 0x0f, 0x11, 0x15 }, 4, cam::kDISTANCE },    // movss [distance], xmm2
		{ 0x11578b, { 0xf3, 0x0f, 0x11, 0x35 }, 4, cam::kTARGET },      // movss [target x], xmm6
		{ 0x1159c6, { 0xf3, 0x0f, 0x11, 0x35 }, 4, cam::kSMOOTH },      // movss [drawn x], xmm6
		{ 0x115c35, { 0xf3, 0x0f, 0x11, 0x05 }, 4, cam::kFOV_USED },    // movss [fov used], xmm0
	};
	for(const Site &s : sites)
	{
		if(!vrv::messages::Readable(image + s.at, s.size + 4) || std::memcmp(image + s.at, s.op, s.size)) return false;
		std::uint32_t data = 0;
		std::memcpy(&data, image + s.at + s.size, 4);
		if(data != static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(image + s.data))) return false;
	}
	static const unsigned char fov[] = { 0x0f, 0xb6, 0x80, 0x16, 0x0d, 0x00, 0x00 };          // movzx eax, byte [eax+0xd16]
	static const unsigned char planes[] = { 0xf3, 0x0f, 0x10, 0x96, 0xc4, 0x03, 0x00, 0x00 }; // movss xmm2, [esi+0x3c4]
	return vrv::messages::Readable(image + 0x11544a, sizeof(fov)) && !std::memcmp(image + 0x11544a, fov, sizeof(fov)) &&
		vrv::messages::Readable(image + 0x115499, sizeof(planes)) && !std::memcmp(image + 0x115499, planes, sizeof(planes));
}

unsigned char *Pointed(unsigned char *image, DWORD rva, int need)
{
	if(!image || !vrv::messages::Readable(image + rva, 4)) return nullptr;
	unsigned char *p = At<unsigned char *>(image, rva);
	return p && vrv::messages::Readable(p, static_cast<size_t>(need)) ? p : nullptr;
}
unsigned char *ViewCamera(unsigned char *image) { return Pointed(image, cam::kVIEW, cam::kFAR + 4); }
unsigned char *Options(unsigned char *image) { return Pointed(image, cam::kOPTIONS, cam::kOPTIONS_FOV + 1); }

struct PictureOption {const char *name; int best;};
constexpr PictureOption kPICTURE_OPTIONS[] = {
	{"options.graphics.sky",2}, {"options.graphics.lighting",3},
	{"options.graphics.specular",2}, {"options.graphics.embm",1},
	{"options.graphics.fog",4}, {"options.graphics.rain",1},
	{"options.graphics.mirrors",2}, {"options.graphics.mirrorparticles",1},
	{"options.graphics.anisotropy",16}, {"options.graphics.props",2},
	{"options.graphics.shadows",3}, {"options.graphics.particles",2},
	{"options.graphics.objects",2}, {"options.graphics.terrain",2},
	{"options.graphics.terrainlodding",0}
};
constexpr char kRADAR_X[] = "gameprefs.Edit_MapRadarXDiff";
constexpr char kRADAR_Y[] = "gameprefs.Edit_MapRadarYDiff";

vrv::lodgate::Protector editorLodWriter;

bool WriteLodLimit(unsigned char *at, unsigned char value)
{
	// The editor's own LOD-gate writer shares the persistent protector: a
	// refused protection return is retried instead of taking the RWX as the
	// original (T-1109).
	editorLodWriter.SettleAll();
	return editorLodWriter.Write(at, &value, 1, PAGE_EXECUTE_READWRITE, true);
}

struct Preview
{
	int stage = 0; // 0 idle, 1 settling, 2 waiting for the file
	int ticks = 0;
	fs::path bzn;
	std::string stem;
	unsigned char *image = nullptr; // set while the camera is the picture's
	// The player's own editor camera, put back afterwards.
	float target[3] = {}, smooth[3] = {}, pitch[2] = {}, yaw[2] = {}, distance[2] = {};
	unsigned char fovByte = 0;
	float nearPlane = 0.0f, farPlane = 0.0f; // not near/far: Windows macros
	int cursor = 0;
	bool sky = false;
	int graphics[sizeof(kPICTURE_OPTIONS) / sizeof(kPICTURE_OPTIONS[0])] = {};
	float radarX = 0, radarY = 0;
	bool reopenLod = false;
	// The picture's own view.
	PictureView view;
	float middleX = 0.0f, middleZ = 0.0f, ground = 0.0f;
	int screenWidth = 0, screenHeight = 0;
	std::vector<unsigned char *> hidden; // interface controls whose drawn bit is off
	std::set<std::string> before;
	std::vector<std::string> windows;
	std::vector<bool> active;
};
Preview &Shot()
{
	static Preview shot;
	return shot;
}

const char *const kWINDOWS[] = {
	"EditMenu", "EditSaveGame", "EditHeight", "EditColor", "EditTexture", "EditWater", "EditEnviron", "EditObject",
	"EditPath", "EditFog", "EditSky", "EditStars", "EditRain", "EditCamera", "EditVisRange",
	"VrvEditorTabs", "VrvEditorSun", "VrvEditorAir", "VrvEditorWeather", "VrvEditorMirror", "VrvEditorShape",
	"VrvEditorSave", "VrvEditorMapSave", "VrvEditorKeys", "VrvEditorKeysList", "VrvEditorClear", "VrvEditorLive", "VrvEditorProjects",
	"VrvEditorSounds"
};

void HideWindows(Preview &p)
{
	p.windows.clear();
	p.active.clear();
	for(const char *name : kWINDOWS)
	{
		const bool on = IFace_IsActive(name);
		p.windows.push_back(name);
		p.active.push_back(on);
		if(on) IFace_Deactivate(name);
	}
}
void ShowWindows(Preview &p)
{
	for(size_t i = 0; i < p.windows.size(); ++i)
		if(i < p.active.size() && p.active[i]) IFace_Activate(p.windows[i].c_str());
	p.windows.clear();
	p.active.clear();
}

// The game's screenshot command has no published folder; a profile game has
// written it under the profile and sometimes under the main My Games folder.
// Both are watched, and both are made if they are missing (the command does
// not create one itself).
std::vector<fs::path> ScreenshotFolders()
{
	std::vector<fs::path> folders;
	const fs::path profile = vrv::profile::Folder();
	if(profile.empty()) return folders;
	folders.push_back(profile / L"screenshots");
	if(profile.has_parent_path()) folders.push_back(profile.parent_path() / L"screenshots");
	return folders;
}
bool ImageName(const std::string &name)
{
	const std::string lower = Lower(name);
	for(const char *ext : { ".png", ".bmp", ".jpg", ".jpeg" })
		if(lower.size() > strlen(ext) && lower.compare(lower.size() - strlen(ext), strlen(ext), ext) == 0) return true;
	return false;
}
void MarkScreenshots(Preview &p)
{
	p.before.clear();
	std::error_code error;
	for(const fs::path &folder : ScreenshotFolders())
	{
		fs::create_directories(folder, error);
		error.clear();
		for(fs::directory_iterator it(folder, error), end; !error && it != end; it.increment(error))
		{
			if(!it->is_regular_file(error) || !ImageName(it->path().filename().string())) continue;
			p.before.insert(it->path().string());
		}
	}
}
fs::path NewScreenshot(Preview &p)
{
	fs::path newest;
	fs::file_time_type when{};
	std::error_code error;
	for(const fs::path &folder : ScreenshotFolders())
	{
		for(fs::directory_iterator it(folder, error), end; !error && it != end; it.increment(error))
		{
			if(!it->is_regular_file(error) || !ImageName(it->path().filename().string())) continue;
			const std::string key = it->path().string();
			if(p.before.find(key) != p.before.end()) continue;
			const fs::file_time_type at = it->last_write_time(error);
			if(error) { error.clear(); continue; }
			if(newest.empty() || at > when) { newest = it->path(); when = at; }
		}
	}
	return newest;
}

bool DecodePng(const fs::path &path, std::vector<unsigned char> &rgba, int &width, int &height)
{
	std::ifstream in(path, std::ios::binary);
	if(!in) return false;
	const std::string bytes((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
	if(bytes.empty() || bytes.size() > 64U * 1024U * 1024U) return false;
	const HRESULT com = CoInitializeEx(NULL, COINIT_APARTMENTTHREADED);
	IWICImagingFactory *factory = NULL;
	IWICStream *stream = NULL;
	IWICBitmapDecoder *decoder = NULL;
	IWICBitmapFrameDecode *frame = NULL;
	IWICBitmapSource *image = NULL;
	bool ok = false;
	UINT w = 0, h = 0;
	if(SUCCEEDED(CoCreateInstance(CLSID_WICImagingFactory, NULL, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&factory))) &&
		SUCCEEDED(factory->CreateStream(&stream)) &&
		SUCCEEDED(stream->InitializeFromMemory((BYTE *)bytes.data(), (DWORD)bytes.size())) &&
		SUCCEEDED(factory->CreateDecoderFromStream(stream, NULL, WICDecodeMetadataCacheOnDemand, &decoder)) &&
		SUCCEEDED(decoder->GetFrame(0, &frame)) &&
		SUCCEEDED(WICConvertBitmapSource(GUID_WICPixelFormat32bppBGRA, frame, &image)) &&
		SUCCEEDED(image->GetSize(&w, &h)) && w > 0 && h > 0 && w <= 8192 && h <= 8192)
	{
		rgba.resize(static_cast<size_t>(w) * h * 4);
		ok = SUCCEEDED(image->CopyPixels(NULL, w * 4, static_cast<UINT>(rgba.size()), &rgba[0]));
	}
	width = static_cast<int>(w);
	height = static_cast<int>(h);
	if(image) image->Release();
	if(frame) frame->Release();
	if(decoder) decoder->Release();
	if(stream) stream->Release();
	if(factory) factory->Release();
	if(SUCCEEDED(com)) CoUninitialize();
	return ok;
}

// A bilinear resample of a cropped RGBA rectangle.
std::vector<unsigned char> Resize(const std::vector<unsigned char> &src, int sw, int sh, int sx, int sy, int cw, int ch, int dw, int dh)
{
	std::vector<unsigned char> out(static_cast<size_t>(dw) * dh * 4);
	for(int y = 0; y < dh; ++y)
	{
		const float v = (y + 0.5f) * ch / dh - 0.5f;
		int y0 = static_cast<int>(std::floor(v));
		const float fy = v - y0;
		int y1 = y0 + 1;
		if(y0 < 0) y0 = 0;
		if(y1 < 0) y1 = 0;
		if(y0 >= ch) y0 = ch - 1;
		if(y1 >= ch) y1 = ch - 1;
		for(int x = 0; x < dw; ++x)
		{
			const float u = (x + 0.5f) * cw / dw - 0.5f;
			int x0 = static_cast<int>(std::floor(u));
			const float fx = u - x0;
			int x1 = x0 + 1;
			if(x0 < 0) x0 = 0;
			if(x1 < 0) x1 = 0;
			if(x0 >= cw) x0 = cw - 1;
			if(x1 >= cw) x1 = cw - 1;
			const unsigned char *a = &src[(static_cast<size_t>(sy + y0) * sw + sx + x0) * 4];
			const unsigned char *b = &src[(static_cast<size_t>(sy + y0) * sw + sx + x1) * 4];
			const unsigned char *c = &src[(static_cast<size_t>(sy + y1) * sw + sx + x0) * 4];
			const unsigned char *d = &src[(static_cast<size_t>(sy + y1) * sw + sx + x1) * 4];
			unsigned char *p = &out[(static_cast<size_t>(y) * dw + x) * 4];
			for(int k = 0; k < 4; ++k)
			{
				const float top = a[k] + (b[k] - a[k]) * fx;
				const float bottom = c[k] + (d[k] - c[k]) * fx;
				p[k] = static_cast<unsigned char>(top + (bottom - top) * fy + 0.5f);
			}
		}
	}
	return out;
}

// An uncompressed DDS, DX10 B8G8R8A8_UNORM_SRGB (91), one mip: the stock map
// previews' own format (braveliltoaster.dds). The 32-bit data is BGRA.
std::string Dds(int w, int h, const std::vector<unsigned char> &rgba)
{
	std::string bytes(148, '\0');
	unsigned value = 0;
	const auto put = [&](size_t at, unsigned v) { std::memcpy(&bytes[at], &v, 4); };
	std::memcpy(&bytes[0], "DDS ", 4);
	put(4, 124);
	put(8, 0x0000100F);
	put(12, static_cast<unsigned>(h));
	put(16, static_cast<unsigned>(w));
	put(20, static_cast<unsigned>(w) * 4);
	put(28, 1);
	put(76, 32);
	put(80, 4);
	std::memcpy(&bytes[84], "DX10", 4);
	put(108, 0x1000);
	put(128, 91); // DXGI_FORMAT_B8G8R8A8_UNORM_SRGB, as the stock previews
	put(132, 3);
	put(140, 1);
	bytes.append(reinterpret_cast<const char *>(rgba.data()), rgba.size());
	return bytes;
}

// The interface's top-level controls (MenuKeysSites.h): a node is
// {control, previous, next}. Every drawn one goes off for the picture; the
// engine draws a root child only with 0x20 in its flags.
struct ChildNode { unsigned char *control; ChildNode *previous, *next; };
ChildNode *FirstRootChild(unsigned char *image)
{
	unsigned char *root = Pointed(image, cam::kROOT, cam::kCHILDREN + 8);
	if(!root || !root[cam::kCHILDREN]) return nullptr;
	return At<ChildNode *>(root, cam::kCHILDREN + 4);
}
std::string ControlName(unsigned char *control)
{
	if(!vrv::messages::Readable(control + cam::kNAME, 0x18)) return std::string("?");
	unsigned char *text = control + cam::kNAME;
	const char *chars = At<int>(text, 0x14) >= 0x10 ? At<const char *>(text, 0) : reinterpret_cast<const char *>(text);
	if(!chars || !vrv::messages::Readable(chars, 1)) return std::string("?");
	std::string name;
	for(int i = 0; i < 48 && vrv::messages::Readable(chars + i, 1) && chars[i]; ++i) name += chars[i];
	return name;
}
void HideDrawn(Preview &p)
{
	int guard = 0;
	for(ChildNode *n = FirstRootChild(p.image); n && guard < 1024; n = n->next, ++guard)
	{
		if(!vrv::messages::Readable(n, sizeof(ChildNode)) || !n->control || !vrv::messages::Readable(n->control + cam::kFLAGS, 4)) break;
		int &flags = At<int>(n->control, cam::kFLAGS);
		if(!(flags & 0x20)) continue;
		flags &= ~0x20;
		if(std::find(p.hidden.begin(), p.hidden.end(), n->control) != p.hidden.end()) continue;
		p.hidden.push_back(n->control);
		VrvLog("Editor save: picture hides %s", ControlName(n->control).c_str());
	}
}
// Only controls still in the tree and still active are drawn again.
void ShowDrawn(Preview &p)
{
	int shown = 0, guard = 0;
	for(ChildNode *n = FirstRootChild(p.image); n && guard < 1024; n = n->next, ++guard)
	{
		if(!vrv::messages::Readable(n, sizeof(ChildNode)) || !n->control || !vrv::messages::Readable(n->control + cam::kFLAGS, 4)) break;
		if(std::find(p.hidden.begin(), p.hidden.end(), n->control) == p.hidden.end()) continue;
		int &flags = At<int>(n->control, cam::kFLAGS);
		if(flags & 0x10) { flags |= 0x20; ++shown; }
	}
	if(!p.hidden.empty()) VrvLog("Editor save: picture shows %d of %u hidden controls again", shown, static_cast<unsigned>(p.hidden.size()));
	p.hidden.clear();
}

// The camera, every tick of the picture.
void Aim(Preview &p)
{
	unsigned char *image = p.image;
	if(!image) return;
	const float target[3] = { p.middleX, p.ground, p.middleZ };
	std::memcpy(image + cam::kTARGET, target, sizeof(target));
	std::memcpy(image + cam::kSMOOTH, target, sizeof(target));
	At<float>(image, cam::kPITCH) = At<float>(image, cam::kPITCH + 4) = cam::kDOWN;
	At<float>(image, cam::kYAW) = At<float>(image, cam::kYAW + 4) = 0.0f;
	At<float>(image, cam::kDISTANCE) = At<float>(image, cam::kDISTANCE + 4) = p.view.height;
	if(unsigned char *options = Options(image)) options[cam::kOPTIONS_FOV] = static_cast<unsigned char>(p.view.fovByte);
	if(unsigned char *view = ViewCamera(image))
	{
		float &nearPlane = At<float>(view, cam::kNEAR), &farPlane = At<float>(view, cam::kFAR);
		if(nearPlane != p.view.nearPlane || farPlane != p.view.farPlane)
		{
			nearPlane = p.view.nearPlane;
			farPlane = p.view.farPlane;
			At<float>(image, cam::kFOV_USED) = -1.0f; // the editor builds the projection again
		}
	}
	At<int>(image, cam::kCURSOR) = 0;
	// The editor's map radar can draw its background outside the IFace tree.
	// Move that native rectangle past the back buffer for the whole capture.
	IFace_SetFloat(kRADAR_X, 8192.0f);
	IFace_SetFloat(kRADAR_Y, 8192.0f);
	HideDrawn(p);
}

// live: the mission still runs, so the sky and the windows come back too.
void Restore(Preview &p, bool live = true)
{
	if(unsigned char *image = p.image)
	{
		std::memcpy(image + cam::kTARGET, p.target, sizeof(p.target));
		std::memcpy(image + cam::kSMOOTH, p.smooth, sizeof(p.smooth));
		std::memcpy(image + cam::kPITCH, p.pitch, sizeof(p.pitch));
		std::memcpy(image + cam::kYAW, p.yaw, sizeof(p.yaw));
		std::memcpy(image + cam::kDISTANCE, p.distance, sizeof(p.distance));
		if(unsigned char *options = Options(image)) options[cam::kOPTIONS_FOV] = p.fovByte;
		if(unsigned char *view = ViewCamera(image))
		{
			At<float>(view, cam::kNEAR) = p.nearPlane;
			At<float>(view, cam::kFAR) = p.farPlane;
		}
		At<float>(image, cam::kFOV_USED) = -1.0f; // the player's own projection again
		At<int>(image, cam::kCURSOR) = p.cursor;
		IFace_SetFloat(kRADAR_X, p.radarX);
		IFace_SetFloat(kRADAR_Y, p.radarY);
		for(size_t i = 0; i < std::size(kPICTURE_OPTIONS); ++i)
			if(p.graphics[i] != kPICTURE_OPTIONS[i].best)
				IFace_SetInteger(kPICTURE_OPTIONS[i].name, p.graphics[i]);
		if(p.reopenLod && !vrv::lodgate::Open(image, WriteLodLimit)) VrvLog("Editor save: could not restore VRV object LOD");
		p.reopenLod = false;
		ShowDrawn(p);
		vrv::editorpreview::Bury(false);
		p.image = nullptr;
	}
	if(p.sky && live)
	{
		IFace_ConsoleCmd("sky.load vrv_editor_preview");
		const std::wstring profile = vrv::profile::Folder();
		if(!profile.empty())
		{
			std::error_code error;
			fs::remove(fs::path(profile) / L"addon" / L"vrv_editor_preview.SKY", error);
			fs::remove(fs::path(profile) / L"addon" / L"vrv_editor_preview.sky", error);
		}
	}
	p.sky = false;
	if(live) ShowWindows(p);
	p.windows.clear();
	p.active.clear();
	p.stage = 0;
	p.ticks = 0;
	p.before.clear();
}

void Begin(const fs::path &bzn, const std::string &stem)
{
	Preview &p = Shot();
	if(p.stage) Restore(p);
	unsigned char *image = vrv::messages::VerifiedImage(GetModuleHandleW(nullptr));
	if(!image || !CameraCodeKnown(image) || !ViewCamera(image) || !Options(image))
	{
		Say("Saved. This game build cannot take the map picture.");
		VrvLog("Editor save: picture skipped, the EDITOR camera code is not 2.0.185's");
		return;
	}
	p.bzn = bzn;
	p.stem = stem;
	p.ticks = 0;
	p.hidden.clear();
	std::memcpy(p.target, image + cam::kTARGET, sizeof(p.target));
	std::memcpy(p.smooth, image + cam::kSMOOTH, sizeof(p.smooth));
	std::memcpy(p.pitch, image + cam::kPITCH, sizeof(p.pitch));
	std::memcpy(p.yaw, image + cam::kYAW, sizeof(p.yaw));
	std::memcpy(p.distance, image + cam::kDISTANCE, sizeof(p.distance));
	p.fovByte = Options(image)[cam::kOPTIONS_FOV];
	unsigned char *view = ViewCamera(image);
	p.nearPlane = At<float>(view, cam::kNEAR);
	p.farPlane = At<float>(view, cam::kFAR);
	p.cursor = At<int>(image, cam::kCURSOR);
	p.radarX = IFace_GetFloat(kRADAR_X);
	p.radarY = IFace_GetFloat(kRADAR_Y);
	p.screenWidth = vrv::messages::Readable(image + cam::kSCREEN_WIDTH, 8) ? At<int>(image, cam::kSCREEN_WIDTH) : 0;
	p.screenHeight = vrv::messages::Readable(image + cam::kSCREEN_WIDTH, 8) ? At<int>(image, cam::kSCREEN_HEIGHT) : 0;

	// The map's square: the engine's ground bounds, its middle, and the
	// ground's middle height from a 9 x 9 sample.
	const float minX = GetTerrainMinX(), maxX = GetTerrainMaxX(), minZ = GetTerrainMinZ(), maxZ = GetTerrainMaxZ();
	const float side = (std::max)(std::fabs(maxX - minX), std::fabs(maxZ - minZ));
	p.middleX = (minX + maxX) * 0.5f;
	p.middleZ = (minZ + maxZ) * 0.5f;
	float sum = 0.0f;
	int samples = 0;
	for(int i = 0; i < 9; ++i)
		for(int j = 0; j < 9; ++j)
		{
			const float y = TerrainFindFloor(minX + (maxX - minX) * (i + 0.5f) / 9.0f, minZ + (maxZ - minZ) * (j + 0.5f) / 9.0f);
			if(std::isfinite(y) && std::fabs(y) < 100000.0f) { sum += y; ++samples; }
		}
	p.ground = samples ? sum / samples : 0.0f;
	p.view = PictureFor(side, p.screenWidth, p.screenHeight);

	for(size_t i = 0; i < std::size(kPICTURE_OPTIONS); ++i)
		p.graphics[i] = IFace_GetInteger(kPICTURE_OPTIONS[i].name);
	for(size_t i = 0; i < std::size(kPICTURE_OPTIONS); ++i)
		if(p.graphics[i] != kPICTURE_OPTIONS[i].best)
			IFace_SetInteger(kPICTURE_OPTIONS[i].name, kPICTURE_OPTIONS[i].best);
	using namespace vrv::lodgate;
	p.reopenLod = vrv::messages::Readable(image + kRvaDecide, sizeof(kStock)) &&
		vrv::messages::Readable(image + kRvaDraw, sizeof(kStock)) &&
		image[kRvaDecide + kLimitAt] == kOpen && image[kRvaDraw + kLimitAt] == kOpen &&
		SetLimit(image, kStock[kLimitAt], WriteLodLimit);

	IFace_ConsoleCmd("sky.save vrv_editor_preview");
	IFace_ConsoleCmd("sky.visibilityRange 30000");
	IFace_ConsoleCmd("sky.fogRange 30000 30000");
	p.sky = true;
	HideWindows(p);
	p.image = image;
	vrv::editorpreview::Bury(true);
	Aim(p);
	p.stage = 1;
	MarkScreenshots(p);
	Say("Taking the map picture...");
	VrvLog("Editor save: picture for %s begins: map %.0f m at (%.0f, %.1f, %.0f), camera %.0f m above, fov %d (player %d), screen %dx%d, planes %.0f..%.0f",
		stem.c_str(), side, p.middleX, p.ground, p.middleZ, p.view.height, p.view.fovByte, p.fovByte, p.screenWidth, p.screenHeight, p.view.nearPlane, p.view.farPlane);
}

bool WritePicture(Preview &p, const std::vector<unsigned char> &rgba, int w, int h)
{
	if(w < 4 || h < 4) return false;
	const Crop square = SquareOf(w, h);
	const std::vector<unsigned char> picture = Resize(rgba, w, h, square.x, square.y, square.width, square.height, 1024, 1024);
	const fs::path folder = p.bzn.parent_path();
	const fs::path dds = folder / PictureName(p.stem);
	const bool thumbWritten = WriteFile(dds, Dds(1024, 1024, picture));
	if(thumbWritten) VrvLog("Editor save: %ls (1024x1024 from %dx%d) written", dds.c_str(), square.width, square.height);
	const Crop band = WideOf(square);
	const std::vector<unsigned char> wide = Resize(rgba, w, h, band.x, band.y, band.width, band.height, 1920, 1080);
	const fs::path load = folder / LoadName(p.stem);
	const bool loadWritten = WriteFile(load, Dds(1920, 1080, wide));
	if(loadWritten) VrvLog("Editor save: %ls (1920x1080) written", load.c_str());
	if(!thumbWritten || !loadWritten) return false;
	std::error_code error;
	if(fs::remove(folder / OldLoadName(p.stem), error)) VrvLog("Editor save: the old misnamed %s removed", OldLoadName(p.stem).c_str());
	if(!DoesFileExist(PictureName(p.stem).c_str()) || !DoesFileExist(LoadName(p.stem).c_str())) IndexMapFolder(folder);
	return true;
}

// One UI tick of the picture: the camera again (the editor's own code runs
// every frame between ticks), the shot after the ground has settled, then
// the file.
void Tick()
{
	Preview &p = Shot();
	if(!p.stage) return;
	Aim(p);
	++p.ticks;
	if(p.stage == 1)
	{
		if(p.ticks >= cam::kSETTLE_TICKS)
		{
			MarkScreenshots(p);
			IFace_ConsoleCmd("iface.screenshot");
			p.stage = 2;
			p.ticks = 0;
		}
		return;
	}
	const fs::path newest = NewScreenshot(p);
	if(newest.empty())
	{
		if(p.ticks > 120) { Restore(p); Say("No screenshot came; the map is saved."); VrvLog("Editor save: no screenshot appeared"); }
		return;
	}
	std::vector<unsigned char> rgba;
	int w = 0, h = 0;
	if(!DecodePng(newest, rgba, w, h)) {
		if(p.ticks > 120) { Restore(p); Say("The map is saved. The screenshot could not be read."); }
		return;
	}
	const bool written = WritePicture(p, rgba, w, h);
	std::error_code error;
	fs::remove(newest, error); // the game's own folder stays as it was
	const std::string stem = p.stem;
	Restore(p);
	Say(written ? "Picture saved: " + stem + ".dds" : "The map is saved. The preview could not be written.");
	VrvLog("Editor save: picture %s from %dx%d %s", stem.c_str(), w, h, written ? "saved" : "write failed");
}

void ClearObjects()
{
	size_t count = 0;
	GetAllGameObjectHandles(count, nullptr);
	std::vector<Handle> handles(count);
	if(!count || !GetAllGameObjectHandles(count, handles.data())) { Say("Nothing to clear."); return; }
	const Handle player = GetPlayerHandle();
	unsigned removed = 0, kept = 0;
	for(size_t i = 0; i < count && i < handles.size(); ++i)
	{
		const Handle h = handles[i];
		if(!h || !IsAround(h)) continue;
		if(h == player) { ++kept; continue; }
		RemoveObject(h);
		++removed;
	}
	char line[96];
	std::snprintf(line, sizeof(line), "Cleared %u objects%s.", removed, kept ? " (your craft stays)" : "");
	Say(line);
	VrvLog("Editor save: Clear all removed %u objects, kept %u", removed, kept);
	Info &info = Current();
	Collect(info);
	State().info = info;
	char stats[128];
	StatsLine(info, stats, sizeof(stats));
	SetText(kSTATS, stats);
}

void Save(const std::string &name, const std::string &description, const std::string &author)
{
	if(Trim(name).empty()) { Say("Give the map a name first."); return; }
	const std::wstring profile = vrv::profile::Folder();
	if(profile.empty()) { Say("No profile folder."); return; }
	const std::string stem = Stem(name);
	if(stem.empty()) { Say("That name cannot be a file name."); return; }
	const fs::path folder = fs::path(profile) / L"addon" / L"Missions" / L"Instant" / L"VRV Skirmish" / fs::path(stem);
	std::error_code error;
	fs::create_directories(folder, error);
	if(error) { Say("Cannot make the map's folder."); VrvLog("Editor save: folder %ls failed: %s", folder.c_str(), error.message().c_str()); return; }
	const fs::path bzn = folder / (stem + ".bzn");
	if(!vrv::editorbrush::SaveBackupWithoutRenaming(bzn.c_str())) { Say("The game could not write the map."); VrvLog("Editor save: SaveBackupWithoutRenaming %ls failed", bzn.c_str()); return; }
	Info &info = Current();
	info.name = name;
	info.description = description;
	info.author = author;
	Collect(info);
	// T-718: Final is the finished map: the .bzn names Strategy02.dll and the
	// .inf carries the strategy races and [NetVars]. Editing keeps the map a
	// Map Creator sandbox (Instant.dll), so it loads and can be edited again
	// with nothing spawned; switching a Final map back to Editing puts the
	// sandbox DLL back. The owner's maps were saved with no switch at all.
	const bool final = GetInt(kFINAL) != 0;
	bool projected = false;
	std::string craftRide;
	std::string bznBytes = ReadFile(bzn, 64U * 1024U * 1024U);
	if(!bznBytes.empty())
	{
		bool changed = false;
		bool craftChanged = false;
		bznBytes = vrv::mapcreator::StockCraftBzn(bznBytes, craftChanged, &craftRide);
		bznBytes = final ? vrv::mapcreator::EditorStrategyBzn(bznBytes, changed) : vrv::mapcreator::EditingBzn(bznBytes, changed);
		if((changed || craftChanged) && !WriteFile(bzn, bznBytes)) { Say("The map's DLL could not be changed."); VrvLog("Editor save: %ls projection failed", bzn.c_str()); return; }
		projected = final && changed;
	}
	fs::path infPath = bzn;
	infPath.replace_extension(L".inf");
	fs::path metaPath = bzn;
	metaPath.replace_extension(L".vrvmeta");
	std::string old = ReadFile(infPath);
	std::string oldMeta = ReadFile(metaPath);
	if(old.empty()) old = vrv::mapcreator::MissionInf();
	const std::string combined = old + "\r\n" + oldMeta;
	const bool strategy = projected || old.empty() || vrv::mapcreator::Sandbox(combined);
	// The .inf on disk is stock-clean; VRV's own metadata lives in .vrvmeta.
	const std::string base = final ? (strategy ? vrv::mapcreator::StrategyInf(name, old) : old) : vrv::mapcreator::SandboxInf(name);
	if(!WriteFile(infPath, InfText(base, name, stem + ".des", stem, false))) VrvLog("Editor save: %ls failed", infPath.c_str());
	std::string meta = final ? vrv::mapcreator::WithoutVrvSection(vrv::mapcreator::VrvSection(combined)) : std::string();
	std::string ride = vrv::mapcreator::VrvValue(combined, "ride");
	if(ride.empty()) ride = craftRide;
	if(final)
	{
		meta = std::string("[VRV]\r\nextraOptions = \"VRV\"\r\n");
		if(!ride.empty()) meta += "ride = \"" + ride + "\"\r\n";
	}
	else
	{
		meta = vrv::mapcreator::SandboxMeta();
		if(!ride.empty()) meta += "ride = \"" + ride + "\"\r\n";
	}
	if(!WriteFile(metaPath, meta)) VrvLog("Editor save: %ls failed", metaPath.c_str());
	VrvLog("Editor save: %s saved as %s%s", stem.c_str(), final ? "Final" : "Editing", projected ? " (Strategy02.dll)" : "");
	fs::path desPath = bzn;
	desPath.replace_extension(L".des");
	if(!WriteFile(desPath, WriteDes(info))) VrvLog("Editor save: %ls failed", desPath.c_str());
	const bool indexed = IndexSavedMap(bzn, bznBytes);
	State().info = info;
	State().loaded = true;
	Push(info);
	char line[128];
	StatsLine(info, line, sizeof(line));
	Say(indexed ? "Saved " + stem + (final ? " (Final). " : " (Editing). ") + line + "."
		: "Saved " + stem + " to disk. The new map is available after restarting the game.");
	VrvLog("Editor save: %s saved (%s); %s", stem.c_str(), bzn.string().c_str(), line);
	Begin(bzn, stem);
}

} // namespace

void Update(bool editorOpen)
{
	Preview &p = Shot();
	// The picture hides the editor's windows: from the next tick the editor
	// is not "open", but the picture must keep running. Without this the
	// first UI tick after Save restored everything and no screenshot was ever
	// taken (seen in VRV.log: "picture ... begins" only).
	if(p.stage) { Tick(); return; }
	if(!editorOpen)
	{
		if(State().loaded)
		{
			State().loaded = false;
			State().key.clear();
		}
		return;
	}
	// The editor's enter file makes these once an editor visit; until it has,
	// reading one would end the game. The marker window is not in
	// vrv_editor_env.cfg any more, so the Save page or its dialog being up is
	// what says the variables exist (T-718: Save did nothing at all).
	// T-837: the pool's button is under the Object tool's list as well as on
	// the Save page, and the Save page's gate below kept every press from the
	// Object tool waiting until the Save page was opened (the owner's "it does
	// not work"). VRV's tab bar comes from the same file as the variables.
	if((IFace_IsActive("VrvEditorTabs") || IFace_IsActive("VrvEditorSave")) && GetInt(kPOOL_PRESS) != 0)
	{
		SetInt(kPOOL_PRESS, 0);
		MakePool();
	}
	if(!IFace_IsActive("VrvEditorSave") && !IFace_IsActive(kSAVE_WINDOW) && !IFace_IsActive(kCLEAR_WINDOW)) return;
	const char *mission = GetMissionFilename();
	const char *trn = GetMapTRNFilename();
	const std::string key = std::string(mission ? mission : "") + "|" + std::string(trn ? trn : "");
	if(!State().loaded || State().key != key)
	{
		State().loaded = false;
		State().key = key;
		LoadOnce();
	}
	static int statsTick = 0;
	const bool savePage = IFace_IsActive("VrvEditorSave") || IFace_IsActive(kSAVE_WINDOW);
	if(savePage && ++statsTick >= 20)
	{
		statsTick = 0;
		Info &info = Current();
		Collect(info);
		char line[128];
		StatsLine(info, line, sizeof(line));
		SetText(kSTATS, line);
	}
	if(GetInt(kSAVE_PRESS) != 0)
	{
		SetInt(kSAVE_PRESS, 0);
		Save(GetText(kNAME), GetText(kDESC), GetText(kAUTHOR));
	}
	if(GetInt(kCLEAR_PRESS) != 0)
	{
		SetInt(kCLEAR_PRESS, 0);
		ClearObjects();
	}
	// T-719: the Project list shows the newest maps under addon; a row's Load
	// runs the editor's own game.load with that file, so no dialog is needed.
	// T-748: ticks must start again when the window is reopened.  The
	// counter used to keep running while the window was closed, so after
	// the first visit the list stayed empty until the 80-tick refresh.
	static int ticks = 0;
	if(IFace_IsActive(kPROJECTS_WINDOW))
	{
		++ticks;
		if(GetInt(kPROJECTS_REFRESH) != 0 || ticks == 1 || ticks >= 80)
		{
			SetInt(kPROJECTS_REFRESH, 0);
			ticks = 0;
			RefreshProjects(vrv::profile::Folder());
		}
		const int press = GetInt(kPROJECTS_PRESS);
		if(press != 0)
		{
			SetInt(kPROJECTS_PRESS, 0);
			LoadProject(press);
		}
		// T-763: paging through all saved projects, ten rows per page.
		if(GetInt("vrv.editor.projects.prev") != 0) { SetInt("vrv.editor.projects.prev", 0); MoveProjectPage(-1); }
		if(GetInt("vrv.editor.projects.next") != 0) { SetInt("vrv.editor.projects.next", 0); MoveProjectPage(1); }
	}
	else
	{
		ticks = 0;
		if(GetInt(kPROJECTS_PRESS) != 0) SetInt(kPROJECTS_PRESS, 0);
	}
	Tick();
}

#ifdef VRV_TEST_HOOKS
void TestSave(const char *name) { SetInt(kFINAL, 0); Save(name, "", ""); }
void TestPicture(const wchar_t *folder, const char *stem)
{
	Begin(fs::path(folder) / (std::string(stem) + ".bzn"), stem);
}
bool PictureRunning() { return Shot().stage != 0; }
#endif

void Release()
{
	Preview &p = Shot();
	if(p.stage) { Restore(p, false); VrvLog("Editor save: the mission ended during the picture; the camera, field of view and cursor put back"); }
}

} }
