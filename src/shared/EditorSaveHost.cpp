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
// The picture: the game's own screenshot command, with the editor's windows
// switched off, the camera over the middle of the map looking down, fog out
// and visibility wide. The frame is cut to a square, the way the stock maps'
// previews were made, and written as an uncompressed DX10 sRGB DDS (T-508:
// the game shows sRGB data as it is).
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
#include "EditorSave.h"
#include "EditorSaveHost.h"
#include "EditorBrushHost.h"
#include "EngineMessages.h"
#include "IFaceText.h"
#include "MapCreatorHost.h"
#include "ProfilePath.h"
#include "VrvLog.h"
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
// The satellite picture: one screenshot with the editor's windows off, the
// camera over the map's middle looking down, fog out. The engine's own
// screenshot command writes a PNG into <profile>\screenshots.
struct Preview
{
	int stage = 0; // 0 idle, 1 warmed up, 2 waiting for the file
	int ticks = 0;
	fs::path bzn;
	std::string stem;
	Vector camera, direction;
	bool cameraOn = false;
	unsigned char *image = nullptr;
	int farPlane = 0; // not "far": a Windows macro (CLAUDE.md)
	float zoom = 0.0f;
	bool farSet = false, zoomSet = false;
	std::string statusAtEnd;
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
	"VrvEditorSave", "VrvEditorMapSave", "VrvEditorKeys", "VrvEditorKeysList", "VrvEditorClear", "VrvEditorLive"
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

fs::path ScreenshotFolder() { return fs::path(vrv::profile::Folder()) / L"screenshots"; }

void MarkScreenshots(Preview &p)
{
	p.before.clear();
	std::error_code error;
	for(fs::directory_iterator it(ScreenshotFolder(), error), end; !error && it != end; it.increment(error))
	{
		if(!it->is_regular_file(error)) continue;
		std::string name = it->path().filename().string();
		const std::string lower = Lower(name);
		if(lower.size() > 4 && lower.compare(lower.size() - 4, 4, ".png") == 0) p.before.insert(name);
	}
}
fs::path NewScreenshot(Preview &p)
{
	fs::path newest;
	fs::file_time_type when{};
	std::error_code error;
	for(fs::directory_iterator it(ScreenshotFolder(), error), end; !error && it != end; it.increment(error))
	{
		if(!it->is_regular_file(error)) continue;
		const std::string name = it->path().filename().string();
		const std::string lower = Lower(name);
		if(lower.size() <= 4 || lower.compare(lower.size() - 4, 4, ".png") != 0) continue;
		if(p.before.find(name) != p.before.end()) continue;
		const fs::file_time_type at = it->last_write_time(error);
		if(error) { error.clear(); continue; }
		if(newest.empty() || at > when) { newest = it->path(); when = at; }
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

void Restore(Preview &p)
{
	if(p.image)
	{
		if(p.farSet && vrv::messages::Readable(p.image + 0x5fc298, 4))
		{
			unsigned char *camera = *reinterpret_cast<unsigned char *const *>(p.image + 0x5fc298);
			if(camera && vrv::messages::Readable(camera + 0x3c4, 4)) *reinterpret_cast<int *>(camera + 0x3c4) = p.farPlane;
		}
		if(p.zoomSet && vrv::messages::Readable(p.image + 0xa87b970, 4)) *reinterpret_cast<float *>(p.image + 0xa87b970) = p.zoom;
	}
	p.farSet = p.zoomSet = false;
	if(p.cameraOn)
	{
		IFace_ConsoleCmd("sky.load vrv_editor_preview");
		CameraFinish();
		p.cameraOn = false;
		const std::wstring profile = vrv::profile::Folder();
		if(!profile.empty())
		{
			std::error_code error;
			fs::remove(fs::path(profile) / L"addon" / L"vrv_editor_preview.SKY", error);
			fs::remove(fs::path(profile) / L"addon" / L"vrv_editor_preview.sky", error);
		}
	}
	ShowWindows(p);
	p.stage = 0;
	p.ticks = 0;
	p.before.clear();
}

void Begin(const fs::path &bzn, const std::string &stem)
{
	Preview &p = Shot();
	if(p.stage) Restore(p);
	p.bzn = bzn;
	p.stem = stem;
	p.ticks = 0;
	p.stage = 1;
	GetCameraPosition(p.camera, p.direction);
	IFace_ConsoleCmd("sky.save vrv_editor_preview");
	IFace_ConsoleCmd("sky.visibilityRange 30000");
	IFace_ConsoleCmd("sky.fogRange 30000 30000");
	HideWindows(p);
	CameraReady();
	p.cameraOn = true;
	p.image = vrv::messages::VerifiedImage(GetModuleHandleW(nullptr));
	if(p.image && vrv::messages::Readable(p.image + 0x5fc298, 4))
	{
		unsigned char *camera = *reinterpret_cast<unsigned char *const *>(p.image + 0x5fc298);
		if(camera && vrv::messages::Readable(camera + 0x3c4, 4))
		{
			p.farPlane = *reinterpret_cast<int *>(camera + 0x3c4);
			*reinterpret_cast<int *>(camera + 0x3c4) = 20000;
			p.farSet = true;
		}
	}
	if(p.image && vrv::messages::Readable(p.image + 0xa87b970, 4))
	{
		p.zoom = *reinterpret_cast<float *>(p.image + 0xa87b970);
		*reinterpret_cast<float *>(p.image + 0xa87b970) = -1.0f;
		p.zoomSet = true;
	}
	MarkScreenshots(p);
	Shot().statusAtEnd = "Taking the map picture...";
	Say(Shot().statusAtEnd);
	VrvLog("Editor save: picture for %s begins", stem.c_str());
}

void WritePicture(Preview &p, const std::vector<unsigned char> &rgba, int w, int h)
{
	if(w < 4 || h < 4) return;
	const int side = w < h ? w : h;
	const std::vector<unsigned char> square = Resize(rgba, w, h, (w - side) / 2, (h - side) / 2, side, side, 1024, 1024);
	fs::path dds = p.bzn;
	dds.replace_extension(L".dds");
	const std::string squareBytes = Dds(1024, 1024, square);
	if(WriteFile(dds, squareBytes)) VrvLog("Editor save: %ls (1024x1024) written", dds.c_str());
	// The loading screen keeps the frame's shape, cut to 16:9.
	int cw = w, ch = w * 9 / 16;
	if(ch > h) { ch = h; cw = h * 16 / 9; }
	const std::vector<unsigned char> wide = Resize(rgba, w, h, (w - cw) / 2, (h - ch) / 2, cw, ch, 1920, 1080);
	fs::path load = p.bzn;
	load.replace_extension(L"_load.dds");
	const std::string wideBytes = Dds(1920, 1080, wide);
	if(WriteFile(load, wideBytes)) VrvLog("Editor save: %ls (1920x1080) written", load.c_str());
}

// One UI tick of the picture. Space is the game's "skip this cutscene": with
// a camera up it makes the game run without drawing (T-571), so the picture
// gives way instead.
void Tick()
{
	Preview &p = Shot();
	if(!p.stage) return;
	if(GetAsyncKeyState(VK_SPACE) != 0) { Restore(p); Say("Picture skipped (Space)."); return; }
	const float minX = GetTerrainMinX(), maxX = GetTerrainMaxX(), minZ = GetTerrainMinZ(), maxZ = GetTerrainMaxZ();
	const float side = (std::max)(std::fabs(maxX - minX), std::fabs(maxZ - minZ));
	const float middleX = (minX + maxX) * 0.5f, middleZ = (minZ + maxZ) * 0.5f;
	const float ground = TerrainFindFloor(middleX, middleZ);
	const float height = (side > 1.0f ? side : 2048.0f) * 1.10f + 100.0f;
	if(!p.cameraOn)
	{
		CameraReady();
		p.cameraOn = true;
	}
	SetCameraPosition(Vector(middleX, ground + height, middleZ), Vector(0.0001f, -1.0f, 0.0001f));
	++p.ticks;
	if(p.stage == 1)
	{
		if(p.ticks >= 10)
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
		if(p.ticks > 120) { Restore(p); Say("No screenshot came; save kept."); VrvLog("Editor save: no screenshot appeared in 6 s"); }
		return;
	}
	std::vector<unsigned char> rgba;
	int w = 0, h = 0;
	if(!DecodePng(newest, rgba, w, h)) return; // still being written
	WritePicture(p, rgba, w, h);
	std::error_code error;
	fs::remove(newest, error); // the game's own folder stays as it was
	Restore(p);
	Say("Picture saved: " + p.stem + ".dds");
	VrvLog("Editor save: picture %s from %dx%d", p.stem.c_str(), w, h);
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
	fs::path infPath = bzn;
	infPath.replace_extension(L".inf");
	std::string old = ReadFile(infPath);
	if(old.empty()) old = vrv::mapcreator::MissionInf();
	if(!WriteFile(infPath, InfText(old, name, stem + ".des", stem))) VrvLog("Editor save: %ls failed", infPath.c_str());
	fs::path desPath = bzn;
	desPath.replace_extension(L".des");
	if(!WriteFile(desPath, WriteDes(info))) VrvLog("Editor save: %ls failed", desPath.c_str());
	State().info = info;
	State().loaded = true;
	Push(info);
	char line[128];
	StatsLine(info, line, sizeof(line));
	Say("Saved " + stem + ". " + line + ".");
	VrvLog("Editor save: %s saved (%s); %s", stem.c_str(), bzn.string().c_str(), line);
	Begin(bzn, stem);
}

} // namespace

void Update(bool editorOpen)
{
	Preview &p = Shot();
	if(!editorOpen)
	{
		if(p.stage) Restore(p);
		if(State().loaded)
		{
			State().loaded = false;
			State().key.clear();
		}
		return;
	}
	// The editor's enter file makes these once an editor visit; until it has,
	// reading one would end the game.
	if(!IFace_IsActive(kVARS_WINDOW)) return;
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
	Tick();
}

} }
