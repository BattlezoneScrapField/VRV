// T-838: sound points in the game (SoundPoints.h, SoundPointsHost.h).
//
// The editor's Sounds tab (vrv_editor_env.cfg, page 18): a name box with the
// list of every sound the game finds, the point's settings, Play/Stop to hear
// the file, Place at the view's centre, and Take/Set/Delete for the point
// nearest the view's centre. A point is one vrv_sndpoint object with its
// settings in its label, so the editor's Save keeps it with the map and the
// Object tool moves it.
//
// The player: every UI tick, in play and in the editor while Hear is on, the
// nearest points within their range sound as 2D audio with VRV's own falloff
// and pan; the Escape menu pauses them. Local sound, never game state.
// Windows.h's min and max macros break std::min/max in EditorPath.h.
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <ScriptUtils.h>
#include <Windows.h>
#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <map>
#include <set>
#include <string>
#include <system_error>
#include <vector>
#include "EditorPath.h"
#include "EngineApi.h"
#include "IFaceText.h"
#include "MapCreatorHost.h"
#include "ProfilePath.h"
#include "SoundPoints.h"
#include "SoundPointsHost.h"
#include "VrvLog.h"

namespace vrv { namespace soundpoints {

namespace {

namespace fs = std::filesystem;

const char *const kWINDOW = "VrvEditorSounds";
const char *const kTABS_WINDOW = "VrvEditorTabs";
const int kPAGE = 18;
const char *const kFILE = "vrv.editor.snd.file";
const char *const kVOLUME_VAR = "vrv.editor.snd.volume";
const char *const kRANGE_VAR = "vrv.editor.snd.range";
const char *const kINTERVAL_VAR = "vrv.editor.snd.interval";
const char *const kJITTER_VAR = "vrv.editor.snd.jitter";
const char *const kPITCH_VAR = "vrv.editor.snd.pitch";
const char *const kNEAR_VAR = "vrv.editor.snd.near";
const char *const kHEAR = "vrv.editor.snd.hear";
const char *const kPRESS = "vrv.editor.snd.press";
const char *const kSTATUS = "vrv.editor.snd.status";
const char *const kPAGEINFO = "vrv.editor.snd.pageinfo";
// The presses (New-EditorEnvironment.ps1 sends these numbers).
enum Press { kNONE = 0, kPLACE = 1, kSET = 2, kDELETE = 3, kPLAY = 4, kSTOP = 5, kRESCAN = 6, kPREV = 7, kNEXT = 8, kTAKE = 9, kROW1 = 11 };
// Voices at once: the nearest points sound, the rest wait.
const int kVOICES = 24;
// Take, Set and Delete reach this far (m) from the view's centre.
const float kREACH = 100.0f;
// The list's search: this long (ms) of each UI tick at most.
const double kSCAN_MS = 4.0;

double Seconds() { return static_cast<double>(GetTickCount64()) / 1000.0; }

std::string Lower(std::string s)
{
	for(char &c : s) if(c >= 'A' && c <= 'Z') c = static_cast<char>(c - 'A' + 'a');
	return s;
}
std::string GetText(const char *name)
{
	char text[256] = "";
	IFace_GetString(name, text, sizeof(text));
	return text;
}
void SetText(const char *name, const std::string &text) { IFace_SetString(name, vrv::iface::Fit(text).c_str()); }
std::string OdfOf(Handle h)
{
	char odf[64] = "";
	if(!GetObjInfo(h, Get_ODF, odf)) return std::string();
	std::string s = Lower(odf);
	if(s.size() > 4 && s.compare(s.size() - 4, 4, ".odf") == 0) s.erase(s.size() - 4);
	return s;
}
bool Findable(const std::string &name)
{
	if(name.empty()) return false;
	if(DoesFileExist(name.c_str())) return true;
	const std::string twin = OggTwin(name);
	return !twin.empty() && DoesFileExist(twin.c_str());
}
// IsAudioPlaying clears its handle when it answers "finished", and right after
// a start it can say so before the voice mixes (ClassicWrecks.cpp): ask a copy.
bool Still(DLLAudioHandle &h)
{
	if(!h) return false;
	DLLAudioHandle probe = h;
	if(IsAudioPlaying(probe)) return true;
	if(GetAudioFileDuration(h) > 0.0f) return true;
	h = 0;
	return false;
}
void Stop(DLLAudioHandle &h)
{
	if(h) StopAudio(h);
	h = 0;
}

// ---------------------------------------------------------------- the list
struct Root { fs::path path; const char *tag; };
struct Library
{
	std::vector<std::string> names;
	std::vector<const char *> tags;
	std::set<std::string> seen;
	std::vector<Root> roots;
	size_t root = 0;
	fs::recursive_directory_iterator it;
	bool open = false, started = false, done = false;
	std::string key;
	int page = 0;
	std::string shownText;
	size_t shownCount = static_cast<size_t>(-1);
	int shownPage = -1;
	bool shownDone = false;
};
Library &L()
{
	static Library library;
	return library;
}

fs::path GameFolder()
{
	wchar_t exe[MAX_PATH] = L"";
	const DWORD n = GetModuleFileNameW(nullptr, exe, MAX_PATH);
	if(!n || n >= MAX_PATH) return fs::path();
	return fs::path(exe).parent_path();
}

std::string MapBase()
{
	const char *mission = GetMissionFilename();
	std::string s = mission ? mission : "";
	const size_t slash = s.find_last_of("/\\");
	if(slash != std::string::npos) s.erase(0, slash + 1);
	const size_t dot = s.find_last_of('.');
	if(dot != std::string::npos) s.erase(dot);
	return s;
}

// The places the game reads files from, the map's own first: its folder under
// addon (and its sound folder there), the player's addon, the game's stock
// files, VRV's local install, the Workshop items. The list keeps only names
// the game finds (DoesFileExist): a file in an item that is not loaded is
// left out.
void StartLibrary(Library &lib, const std::string &key)
{
	lib = Library();
	lib.key = key;
	lib.started = true;
	const std::string base = MapBase();
	if(!base.empty())
	{
		const fs::path bzn = vrv::mapcreator::NewestInAddon(base + ".bzn");
		if(!bzn.empty()) lib.roots.push_back({ bzn.parent_path(), "map" });
	}
	const std::wstring profile = vrv::profile::Folder();
	if(!profile.empty()) lib.roots.push_back({ fs::path(profile) / L"addon", "addon" });
	const fs::path game = GameFolder();
	if(!game.empty())
	{
		lib.roots.push_back({ game / L"bz2r_res", "stock" });
		lib.roots.push_back({ game / L"VRV", "mod" });
		lib.roots.push_back({ game.parent_path().parent_path() / L"workshop" / L"content" / L"624970", "mod" });
	}
	VrvLog("Sound points: searching %u folders for sounds", static_cast<unsigned>(lib.roots.size()));
}

void Finish(Library &lib)
{
	std::vector<size_t> order(lib.names.size());
	for(size_t i = 0; i < order.size(); ++i) order[i] = i;
	std::sort(order.begin(), order.end(), [&lib](size_t a, size_t b) { return lib.names[a] < lib.names[b]; });
	std::vector<std::string> names;
	std::vector<const char *> tags;
	for(size_t i : order) { names.push_back(lib.names[i]); tags.push_back(lib.tags[i]); }
	lib.names.swap(names);
	lib.tags.swap(tags);
	lib.done = true;
	VrvLog("Sound points: %u sounds the game finds (%u names looked at)", static_cast<unsigned>(lib.names.size()), static_cast<unsigned>(lib.seen.size()));
}

void Step(Library &lib)
{
	if(!lib.started || lib.done) return;
	const auto start = std::chrono::steady_clock::now();
	std::error_code error;
	for(int n = 0; ; ++n)
	{
		if((n & 63) == 63 && std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - start).count() > kSCAN_MS) return;
		if(!lib.open)
		{
			if(lib.root >= lib.roots.size()) { Finish(lib); return; }
			const fs::path &p = lib.roots[lib.root].path;
			if(!fs::is_directory(p, error)) { error.clear(); ++lib.root; continue; }
			lib.it = fs::recursive_directory_iterator(p, fs::directory_options::skip_permission_denied, error);
			if(error) { error.clear(); ++lib.root; continue; }
			lib.open = true;
		}
		if(lib.it == fs::recursive_directory_iterator()) { lib.open = false; ++lib.root; continue; }
		const fs::path path = lib.it->path();
		const std::wstring ext = path.extension().wstring();
		if(!_wcsicmp(ext.c_str(), L".wav") || !_wcsicmp(ext.c_str(), L".ogg"))
		{
			const std::wstring wide = path.filename().wstring();
			std::string name;
			bool ascii = true;
			for(wchar_t c : wide) { if(c > 126) { ascii = false; break; } name += static_cast<char>(c); }
			name = Lower(name);
			if(ascii && SafeName(name) && lib.seen.insert(name).second && DoesFileExist(name.c_str()))
			{
				lib.names.push_back(name);
				lib.tags.push_back(lib.roots[lib.root].tag);
			}
		}
		lib.it.increment(error);
		if(error) { error.clear(); lib.open = false; ++lib.root; }
	}
}

const char *TagOf(const Library &lib, const std::string &name)
{
	for(size_t i = 0; i < lib.names.size(); ++i) if(lib.names[i] == name) return lib.tags[i];
	return nullptr;
}

// ---------------------------------------------------------------- points
struct Point
{
	Handle h = 0;
	std::string label;
	Settings s;
	Vector at = Vector(0.0f, 0.0f, 0.0f);
	float distance = 0.0f;
	DLLAudioHandle audio = 0;
	double next = 0.0, retry = 0.0;
	float volume = -1.0f, pan = 0.0f;
	std::uint32_t seed = 1;
	bool missing = false; // the label names a file the game does not find
};
struct Player
{
	std::vector<Point> points;
	int scanTicks = 1000;
	bool paused = false;
	bool hear = true;
	std::map<std::string, int> rates;
	DLLAudioHandle preview = 0;
	size_t logged = static_cast<size_t>(-1);
	std::string message;
	int messageTicks = 0;
};
Player &P()
{
	static Player player;
	return player;
}

int FileRateOf(Player &p, const std::string &name)
{
	const auto known = p.rates.find(name);
	if(known != p.rates.end()) return known->second;
	int rate = 0;
	const std::string twin = OggTwin(name);
	const std::string file = (!twin.empty() && DoesFileExist(twin.c_str())) ? twin : name;
	size_t count = 0;
	LoadFile(file.c_str(), nullptr, count); // false, but the size is set (CLAUDE.md)
	if(count >= 12 && count <= 64U * 1024U * 1024U)
	{
		std::string bytes(count, '\0');
		if(LoadFile(file.c_str(), &bytes[0], count)) { bytes.resize(count); rate = FileRate(bytes); }
	}
	if(rate <= 0)
	{
		VrvLog("Sound points: %s - sample rate unread, played at 22050", file.c_str());
		rate = 22050;
	}
	p.rates[name] = rate;
	return rate;
}

void StopAll(Player &p)
{
	for(Point &q : p.points) Stop(q.audio);
	Stop(p.preview);
}

void Scan(Player &p)
{
	size_t count = 0;
	GetAllGameObjectHandles(count, nullptr);
	std::vector<Handle> handles(count);
	if(count && !GetAllGameObjectHandles(count, handles.data())) count = 0;
	handles.resize(count);
	std::vector<Point> next;
	for(Handle h : handles)
	{
		if(OdfOf(h) != kODF) continue;
		const char *got = GetLabel(h);
		const std::string label = got ? got : "";
		Point point;
		bool kept = false;
		for(Point &old : p.points)
		{
			if(old.h != h) continue;
			if(old.label == label) { point = old; kept = true; }
			else Stop(old.audio);
			old.h = 0;
			break;
		}
		if(!kept)
		{
			point.h = h;
			point.label = label;
			if(!Parse(label.c_str(), point.s)) point.s.sound.clear();
			else if(!Findable(point.s.sound))
			{
				// Asked once a label: no start every few seconds, one line.
				point.missing = true;
				VrvLog("Sound points: point %d names %s, a file the game does not find", static_cast<int>(h), point.s.sound.c_str());
			}
			point.seed = static_cast<std::uint32_t>(h) * 2654435761u + static_cast<std::uint32_t>(GetTickCount64());
		}
		if(next.size() < 512) next.push_back(point);
	}
	for(Point &old : p.points) if(old.h) Stop(old.audio);
	p.points.swap(next);
	if(p.points.size() != p.logged)
	{
		p.logged = p.points.size();
		int bad = 0;
		for(const Point &q : p.points) if(q.s.sound.empty()) ++bad;
		VrvLog("Sound points: %u on this map%s", static_cast<unsigned>(p.points.size()), bad ? " (some labels unreadable)" : "");
	}
}

void Play(Player &p, bool editing, bool menuOpen)
{
	// Sound points are static map objects (only added/removed in the editor).
	// After the initial mission scan finds 0 points, skip full-world object
	// scans during normal gameplay while the editor is closed.
	const bool needScan = editing || !p.points.empty() || p.logged == static_cast<size_t>(-1);
	if(needScan && ++p.scanTicks >= 30) { p.scanTicks = 0; Scan(p); }
	const bool audible = !menuOpen && (!editing || p.hear);
	if(!audible)
	{
		if(!p.paused) { for(Point &q : p.points) if(q.audio) PauseAudio(q.audio); p.paused = true; }
		return;
	}
	if(p.paused) { for(Point &q : p.points) if(q.audio) ResumeAudio(q.audio); p.paused = false; }
	if(p.points.empty()) return;
	Vector camera(0.0f, 0.0f, 0.0f), dir(0.0f, 0.0f, 1.0f);
	GetCameraPosition(camera, dir);
	const double now = Seconds();
	std::vector<size_t> order;
	for(size_t i = 0; i < p.points.size(); ++i)
	{
		Point &q = p.points[i];
		if(q.s.sound.empty() || q.missing || !IsAround(q.h)) { Stop(q.audio); continue; }
		GetPosition(q.h, q.at);
		const float dx = q.at.x - camera.x, dy = q.at.y - camera.y, dz = q.at.z - camera.z;
		q.distance = std::sqrt(dx * dx + dy * dy + dz * dz);
		order.push_back(i);
	}
	std::sort(order.begin(), order.end(), [&p](size_t a, size_t b) { return p.points[a].distance < p.points[b].distance; });
	for(size_t rank = 0; rank < order.size(); ++rank)
	{
		Point &q = p.points[order[rank]];
		const float volume = Volume(q.distance, q.s);
		const bool may = rank < static_cast<size_t>(kVOICES) && volume > 0.0005f;
		const float pan = vrv::soundpoints::Pan(dir.x, dir.z, q.at.x - camera.x, q.at.z - camera.z);
		const bool loop = q.s.interval == 0;
		const bool sounding = Still(q.audio);
		if(sounding && (std::fabs(volume - q.volume) > 0.004f || std::fabs(pan - q.pan) > 0.01f))
		{
			SetVolume(q.audio, may ? volume : 0.0f, true);
			SetPan(q.audio, pan);
			q.volume = volume;
			q.pan = pan;
		}
		if(loop)
		{
			if(!may) { Stop(q.audio); continue; }
			if(sounding || now < q.retry) continue;
		}
		else
		{
			// The first play of a point comes at a random part of its interval,
			// so points placed together do not fire together.
			if(q.next <= 0.0) q.next = now + NextPause(q.s, q.seed) * static_cast<double>(NextRandom(q.seed) & 0xff) / 255.0;
			if(now < q.next) continue;
			q.next = now + NextPause(q.s, q.seed);
			if(!may) continue;
			Stop(q.audio);
		}
		const float rate = Rate(FileRateOf(p, q.s.sound), q.s.pitch);
		q.audio = StartAudio2D2(q.s.sound.c_str(), volume, pan, rate, loop, false, false, true);
		q.volume = volume;
		q.pan = pan;
		if(!q.audio)
		{
			q.retry = now + 5.0;
			VrvLog("Sound points: %s did not start (the game does not play it)", q.s.sound.c_str());
		}
	}
}

// ---------------------------------------------------------------- the tab
Settings Controls()
{
	Settings s;
	s.sound = NormalName(GetText(kFILE));
	s.volume = Clamp(IFace_GetInteger(kVOLUME_VAR), kVOLUME);
	s.range = Clamp(IFace_GetInteger(kRANGE_VAR), kRANGE);
	s.interval = Clamp(IFace_GetInteger(kINTERVAL_VAR), kINTERVAL);
	s.jitter = Clamp(IFace_GetInteger(kJITTER_VAR), kJITTER);
	s.pitch = Clamp(IFace_GetInteger(kPITCH_VAR), kPITCH);
	s.nearPart = Clamp(IFace_GetInteger(kNEAR_VAR), kNEAR);
	return s;
}
void SetControls(const Settings &s)
{
	SetText(kFILE, s.sound);
	IFace_SetInteger(kVOLUME_VAR, s.volume);
	IFace_SetInteger(kRANGE_VAR, s.range);
	IFace_SetInteger(kINTERVAL_VAR, s.interval);
	IFace_SetInteger(kJITTER_VAR, s.jitter);
	IFace_SetInteger(kPITCH_VAR, s.pitch);
	IFace_SetInteger(kNEAR_VAR, s.nearPart);
}
void Say(Player &p, const std::string &line)
{
	p.message = line;
	p.messageTicks = 100; // ~3 s, then the name's own line again
	SetText(kSTATUS, line);
	L().shownText = "\x01"; // the list and the line are drawn again after it
}

// The point of the ground at the middle of the editor's view (its camera
// looks down at the map); under the camera when it looks at the sky.
Vector ViewGround()
{
	Vector pos(0.0f, 0.0f, 0.0f), dir(0.0f, 0.0f, 1.0f);
	GetCameraPosition(pos, dir);
	float x = pos.x, z = pos.z;
	if(!vrv::editorpath::GroundAim(pos.x, pos.y, pos.z, dir.x, dir.y, dir.z, [](float gx, float gz) { return TerrainFindFloor(gx, gz); }, x, z)) { x = pos.x; z = pos.z; }
	return Vector(x, TerrainFindFloor(x, z), z);
}

Point *Nearest(Player &p, const Vector &at, float &how)
{
	Scan(p);
	Point *best = nullptr;
	how = 0.0f;
	for(Point &q : p.points)
	{
		Vector where(0.0f, 0.0f, 0.0f);
		GetPosition(q.h, where);
		const float d = std::sqrt((where.x - at.x) * (where.x - at.x) + (where.z - at.z) * (where.z - at.z));
		if(!best || d < how) { best = &q; how = d; }
	}
	return best;
}

void Place(Player &p)
{
	const Settings s = Controls();
	if(!SafeName(s.sound)) { Say(p, "Name: letters, digits, _ - . and .wav/.ogg"); return; }
	if(!Findable(s.sound)) { Say(p, s.sound + ": the game does not find it"); return; }
	Vector at = ViewGround();
	at.y += 2.0f;
	const Handle h = BuildObject(kODF, 0, at);
	if(!h) { Say(p, "The sound point could not be built."); VrvLog("Sound points: BuildObject(%s) failed", kODF); return; }
	const std::string label = Label(s);
	SetLabel(h, label.c_str());
	const char *back = GetLabel(h);
	VrvLog("Sound points: placed %s at (%.0f, %.0f, %.0f), label %s%s", s.sound.c_str(), at.x, at.y, at.z, label.c_str(), (back && label == back) ? "" : " (label not kept)");
	Say(p, "Placed " + s.sound + ". Save the map to keep it.");
	p.scanTicks = 1000;
}

void Edit(Player &p, int press)
{
	float how = 0.0f;
	const Vector at = ViewGround();
	Point *q = Nearest(p, at, how);
	if(!q || how > kREACH) { Say(p, "No sound point within 100 m of the view's centre."); return; }
	char where[48];
	std::snprintf(where, sizeof(where), " (%.0f m from the centre)", how);
	if(press == kTAKE)
	{
		if(q->s.sound.empty()) { Say(p, "That point's label is unreadable."); return; }
		SetControls(q->s);
		Say(p, "Took " + q->s.sound + where);
	}
	else if(press == kSET)
	{
		const Settings s = Controls();
		if(!SafeName(s.sound) || !Findable(s.sound)) { Say(p, s.sound + ": the game does not find it"); return; }
		const std::string label = Label(s);
		SetLabel(q->h, label.c_str());
		VrvLog("Sound points: point %d set to %s", static_cast<int>(q->h), label.c_str());
		Say(p, "Point set to " + s.sound + where);
	}
	else if(press == kDELETE)
	{
		Stop(q->audio);
		const Handle h = q->h;
		RemoveObject(h);
		VrvLog("Sound points: point %d removed", static_cast<int>(h));
		Say(p, std::string("Point deleted") + where);
	}
	p.scanTicks = 1000;
}

void Draw(Player &p, Library &lib, const std::string &text)
{
	const std::vector<int> found = Filter(lib.names, NormalName(text));
	lib.page = ClampPage(lib.page, static_cast<int>(found.size()));
	for(int i = 0; i < kROWS; ++i)
	{
		char var[40];
		std::snprintf(var, sizeof(var), "vrv.editor.snd.row%d", i + 1);
		const int at = lib.page * kROWS + i;
		std::string row;
		if(at < static_cast<int>(found.size())) row = lib.names[found[at]] + "  (" + lib.tags[found[at]] + ")";
		SetText(var, row);
	}
	char info[64];
	if(lib.done) std::snprintf(info, sizeof(info), "Page %d/%d (%d sounds)", lib.page + 1, Pages(static_cast<int>(found.size())), static_cast<int>(found.size()));
	else std::snprintf(info, sizeof(info), "Searching... %d found", static_cast<int>(found.size()));
	SetText(kPAGEINFO, info);
	if(p.messageTicks > 0) return;
	const std::string name = NormalName(text);
	std::string line;
	if(name.empty()) line = "Type a sound's name or pick one.";
	else if(!SafeName(name)) line = "Name: letters, digits, _ - . only";
	else if(!Findable(name)) line = name + ": not found by the game";
	else
	{
		const char *tag = TagOf(lib, name);
		line = name + ": found" + (tag ? std::string(" (") + tag + ")" : std::string());
	}
	SetText(kSTATUS, line);
}

void Preview(Player &p)
{
	const Settings s = Controls();
	Stop(p.preview);
	if(!SafeName(s.sound) || !Findable(s.sound)) { Say(p, s.sound + ": the game does not find it"); return; }
	p.preview = StartAudio2D2(s.sound.c_str(), static_cast<float>(s.volume) / 100.0f, 0.0f, Rate(FileRateOf(p, s.sound), s.pitch), false, false, false, true);
	Say(p, p.preview ? "Playing " + s.sound : s.sound + " did not play");
}

void Editor(Player &p)
{
	Library &lib = L();
	const std::string key = MapBase();
	if(!lib.started || lib.key != key)
	{
		StartLibrary(lib, key);
		lib.shownText = "\x01";
	}
	Step(lib);
	if(p.messageTicks > 0 && --p.messageTicks == 0) lib.shownText = "\x01";
	const int press = IFace_GetInteger(kPRESS);
	if(press != kNONE)
	{
		IFace_SetInteger(kPRESS, kNONE);
		if(press == kPLACE) Place(p);
		else if(press == kSET || press == kDELETE || press == kTAKE) Edit(p, press);
		else if(press == kPLAY) Preview(p);
		else if(press == kSTOP) { Stop(p.preview); Say(p, "Stopped."); }
		else if(press == kRESCAN) { StartLibrary(lib, key); Say(p, "Searching for sounds again..."); }
		else if(press == kPREV) { --lib.page; lib.shownPage = -1; }
		else if(press == kNEXT) { ++lib.page; lib.shownPage = -1; }
		else if(press >= kROW1 && press < kROW1 + kROWS)
		{
			const std::vector<int> found = Filter(lib.names, NormalName(GetText(kFILE)));
			const int at = ClampPage(lib.page, static_cast<int>(found.size())) * kROWS + press - kROW1;
			if(at < static_cast<int>(found.size()))
			{
				SetText(kFILE, lib.names[found[at]]);
				p.messageTicks = 0;
			}
		}
	}
	const std::string text = GetText(kFILE);
	if(text != lib.shownText) lib.page = 0;
	if(text != lib.shownText || lib.names.size() != lib.shownCount || lib.page != lib.shownPage || lib.done != lib.shownDone)
	{
		Draw(p, lib, text);
		lib.shownText = text;
		lib.shownCount = lib.names.size();
		lib.shownPage = lib.page;
		lib.shownDone = lib.done;
	}
}

} // namespace

void Begin()
{
	Release();
	P().scanTicks = 1000;
	P().logged = static_cast<size_t>(-1);
}

void Update(bool editing, bool menuOpen)
{
	Player &p = P();
	// VRV's editor variables exist once its tabs do (vrv_editor_env.cfg):
	// nothing is read before, reading a missing one ends the game.
	const bool tabs = editing && IFace_IsActive(kTABS_WINDOW);
	if(tabs)
	{
		p.hear = IFace_GetInteger(kHEAR) != 0;
		const bool shown = IFace_IsActive(kWINDOW);
		if(shown && IFace_GetInteger("editor.page") != kPAGE) IFace_Deactivate("|VrvEditorSounds");
		else if(shown) Editor(p);
		else if(p.preview) Stop(p.preview);
	}
	else if(p.preview && !editing) Stop(p.preview);
	Play(p, editing, menuOpen);
}

void Release()
{
	Player &p = P();
	StopAll(p);
	p.points.clear();
	p.paused = false;
}

#ifdef VRV_TEST_HOOKS
Counts Report(bool step)
{
	Library &lib = L();
	if(step)
	{
		if(!lib.started) StartLibrary(lib, MapBase());
		Step(lib);
	}
	Player &p = P();
	Counts c;
	c.points = static_cast<int>(p.points.size());
	for(Point &q : p.points)
	{
		if(q.s.sound.empty()) ++c.unreadable;
		DLLAudioHandle copy = q.audio;
		if(copy && Still(copy)) ++c.sounding;
	}
	c.names = static_cast<int>(lib.names.size());
	c.searched = lib.done;
	c.paused = p.paused;
	return c;
}
#endif

} }
