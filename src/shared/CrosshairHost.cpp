// The crosshair packs in the game (Crosshair.h): the page's variable, the
// profile's VRV-crosshair.txt and the pack's reticles in addon\VRV Crosshair
// for the next start.
#include <ScriptUtils.h>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <string>
#include <memory>
#include <Windows.h>
#include <wincodec.h>
#include <wrl/client.h>
#include "CrosshairHost.h"
#include "CrosshairSize.h"
#include "ReticleSourceResolver.h"
#include "CursorAsset.h"
#include "Extras.h"
#include "PictureGroup.h"
#include "ProfilePath.h"
#include "WorkshopBootstrap.h"
#include "RuntimeSession.h"
#include "GamePrefsHost.h"
#include "VrvLog.h"
#pragma comment(lib, "windowscodecs.lib")
#pragma comment(lib, "ole32.lib")

namespace vrv { namespace crosshair {

namespace {

namespace fs = std::filesystem;

struct State
{
	bool loaded = false;
	int pack = 0;
	int size = kSIZE_OWN;
	int cursorSize = kSIZE_OWN;
	Tint tint[kTINT_TARGETS]; // the colours stored and made
	int cursorSource = 0; // the made cursor's picture: 1 Basic Cursor's, 0 VRV's default cursor
	uint8_t themeRgb[3] = { 0, 112, 224 }; // active HUD theme colour for Theme cursor mode
	RaceProfile appliedRace; // last projected per-race crosshair/cursor override (T-998)
	Tint seen[kTINT_TARGETS]; // the page's colours, taken once they hold still
	int settle = 0;
	bool startup = false;
	Made started;
	std::unique_ptr<vrv::runtime::RuntimeSession> preview;
	std::string previewStream;
	std::string previewPrefix;
	int previewMade = -1; // the pack the session's files are of
	Tint previewTint[kTINT_TARGETS]; // and the colours
	int previewCursorSource = -1;
	int previewCursorSize = -1;
	uint8_t previewThemeRgb[3] = { 0, 112, 224 };
	bool previewCursor = false; // the session has the cursor's picture
	int previewCursorSide = 0;
	int previewBroken = -1; // the pack whose files could not be made (until another is picked)
	int previewPack = -1, previewSize = -1;
	float previewHud = 0.0f;
	int previewW = 0, previewH = 0;
	unsigned previewSerial = 0;
	bool pagePatched = false, previewFront = false;
};
State &Current() { static State state; return state; }
// A slider moves a colour through many values: VRV makes the files of the
// value it stops at, this many UI ticks unchanged.
const int kSETTLE_TICKS = 6;
// The mouse cursor under the game's name (bzgame_init.cfg's cursor.tga).
const wchar_t *const kCURSOR_FILE = L"cursor.dds";
// Mounted files are indexed with their length: these keep theirs.
const size_t kPREVIEW_CFG_BYTES = 65536;
const char *const kPREVIEW_CFG = "vrv_xh_preview.cfg";
const char *const kPAGE_CFG = "vrv_xh_page.cfg";
const char *const kPAGE = "VrvEscapeCrosshair";
const char *const kPREVIEW_WINDOW = "VrvCrosshairSizePreview";
// The page's two tabs over the same place (T-508), the radio buttons'
// variable: 0 the packs and the size, 1 the colours.
const char *const kTAB_VAR = "vrv.crosshair.tab";
const char *const kTABS[2] = { "VrvEscapeCrosshair.Crosshair.Packs", "VrvEscapeCrosshair.Crosshair.Colours" };

fs::path File()
{
	const std::wstring profile = vrv::profile::Folder();
	return profile.empty() ? fs::path() : fs::path(profile) / L"VRV-crosshair.txt";
}
fs::path Folder()
{
	const std::wstring profile = vrv::profile::Folder();
	return profile.empty() ? fs::path() : fs::path(profile) / L"addon" / kFOLDER;
}
std::string ReadAll(const fs::path &path)
{
	std::ifstream in(path, std::ios::binary);
	return in ? std::string((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>()) : std::string();
}
bool WriteAll(const fs::path &path, const std::string &bytes)
{
	fs::path temporary = path;
	temporary += L".tmp";
	{
		std::ofstream out(temporary, std::ios::binary | std::ios::trunc);
		if(!out.write(bytes.data(), static_cast<std::streamsize>(bytes.size()))) return false;
	}
	std::error_code error;
	fs::rename(temporary, path, error);
	return !error;
}
int Load(int &size, int &cursorSize, Tint (&tint)[kTINT_TARGETS])
{
	const fs::path path = File();
	int pack = 0;
	size = kSIZE_OWN;
	cursorSize = kSIZE_OWN;
	for(int t = 0; t < kTINT_TARGETS; ++t) tint[t] = DefaultTint(t);
	if(path.empty() || !fs::exists(path)) return 0;
	if(!ParseSettings(ReadAll(path), pack, size, cursorSize, tint)) { pack = 0; size = kSIZE_OWN; cursorSize = kSIZE_OWN; VrvLog("Crosshair: invalid preference file %ls; using defaults", path.c_str()); }
	return pack;
}
void Store(int pack, int size, int cursorSize, const Tint (&tint)[kTINT_TARGETS])
{
	const fs::path path = File();
	if(!path.empty() && !WriteAll(path, SettingsText(pack, size, cursorSize, tint))) VrvLog("Crosshair: could not write %ls", path.c_str());
}
// The page's colours (CrosshairColour.h TintVar).
void ReadTints(Tint (&tint)[kTINT_TARGETS])
{
	for(int t = 0; t < kTINT_TARGETS; ++t)
	{
		int value[4];
		for(int f = 0; f < 4; ++f) value[f] = IFace_GetInteger(TintVar(t, f).c_str());
		tint[t] = MakeTintFor(t, value[0], value[1], value[2], value[3]);
	}
}
void ShowTints(const Tint (&tint)[kTINT_TARGETS])
{
	for(int t = 0; t < kTINT_TARGETS; ++t)
		for(int f = 0; f < 4; ++f) IFace_SetInteger(TintVar(t, f).c_str(), TintField(tint[t], f));
}
std::string Describe(const Tint &t);
// The cockpit radar's lines, at once: the game takes these three as it draws
// them (the page's third block). The base is the game's own radar grey
// (bzgame_init.cfg), so a tint reads the same on every start; as drawn it
// writes nothing and the player's Ctrl+. rows keep theirs, unless it wrote a
// tint in this session.
void ApplyRadar(const Tint &t)
{
	if(vrv::gameprefs::RadarColoursOwned()) return;
	static bool wrote = false;
	if(Plain(t) && !wrote) return;
	uint8_t r = 75, g = 75, b = 75; // gameprefs.Play_CockpitRadarColorR/G/B
	TintedColour(t, r, g, b);
	IFace_SetFloat("gameprefs.Play_CockpitRadarColorR", r);
	IFace_SetFloat("gameprefs.Play_CockpitRadarColorG", g);
	IFace_SetFloat("gameprefs.Play_CockpitRadarColorB", b);
	wrote = !Plain(t);
	VrvLog("Crosshair: the cockpit radar %d %d %d (%s)", (int)r, (int)g, (int)b, Describe(t).c_str());
}
std::string Describe(const Tint &t)
{
	if(t.mode == kTINT_THEME) return "theme";
	if(Plain(t)) return "as drawn";
	char text[64];
	snprintf(text, sizeof(text), t.mode == kTINT_HUE ? "hue %+d, saturation %d%%, light %d%%" : "colorized %d, saturation %d%%, light %d%%", t.hue, t.saturation, t.light);
	return text;
}
// Basic Cursor on (VRV Extras, Extras.h): the cursor's picture is its.
int CursorSource()
{
	if(vrv::extras::gRaceOverrides.active && vrv::extras::gRaceOverrides.cursor >= 0)
		return vrv::extras::gRaceOverrides.cursor == 1 ? 1 : 0;
	const int cursor = vrv::extras::SwitchOf("cursor");
	return cursor >= 0 && IFace_GetInteger(vrv::extras::Var(cursor).c_str()) == 1 ? 1 : 0;
}
int EffectivePack(int pack) { return gRaceProfile.active && gRaceProfile.pack >= 0 ? Clamp(gRaceProfile.pack) : pack; }
int EffectiveSize(int size) { return gRaceProfile.active && gRaceProfile.size >= 1 ? ClampSize(gRaceProfile.size) : size; }
int EffectiveCursorSize(int size) { return gRaceProfile.active && gRaceProfile.curSize >= 1 ? ClampSize(gRaceProfile.curSize) : size; }
Tint EffectiveCursorTint(const Tint &tint) { return gRaceProfile.active && gRaceProfile.curOn ? gRaceProfile.curTint : tint; }
Tint EffectiveReticleTint(const Tint &tint) { Tint out = tint; RaceOverride(out); return out; }

// A file of VRV's (the item's), "" when it is not there.
std::string ItemBytes(const std::string &name)
{
	size_t size = 0;
	if(DoesFileExist(name.c_str())) LoadFile(name.c_str(), nullptr, size); // asked for its size only, it answers false
	if(!size) return std::string();
	std::string bytes(size, '\0');
	if(!LoadFile(name.c_str(), &bytes[0], size)) return std::string();
	bytes.resize(size);
	return bytes;
}

// The pack's reticles under the game's names (Crosshair.h), the game's own
// for those it leaves to the game and for the game's own pack. A pack with a
// reticle missing from VRV's files leaves the game's own too:
// half a pack is no pack.
fs::path GameRoot()
{
	wchar_t exe[32768] = {};
	const DWORD length = GetModuleFileNameW(nullptr, exe, _countof(exe));
	return length && length < _countof(exe) ? fs::path(exe).parent_path() : fs::path();
}

// WIC decodes the lossless source PNG, not a BC-compressed or previously
// resized copy. No scaler or colour conversion beyond RGBA is involved.
bool Png(const std::string &bytes, Picture &out)
{
	using Microsoft::WRL::ComPtr;
	out = Picture();
	if(bytes.empty() || bytes.size() > 16 * 1024 * 1024) return false;
	const HRESULT init = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
	bool ok = false;
	{
		ComPtr<IWICImagingFactory> factory;
		ComPtr<IWICStream> stream;
		ComPtr<IWICBitmapDecoder> decoder;
		ComPtr<IWICBitmapFrameDecode> frame;
		ComPtr<IWICFormatConverter> converter;
		UINT w = 0, h = 0;
		if(SUCCEEDED(CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&factory))) &&
			SUCCEEDED(factory->CreateStream(&stream)) &&
			SUCCEEDED(stream->InitializeFromMemory((BYTE *)bytes.data(), (DWORD)bytes.size())) &&
			SUCCEEDED(factory->CreateDecoderFromStream(stream.Get(), nullptr, WICDecodeMetadataCacheOnLoad, &decoder)) &&
			SUCCEEDED(decoder->GetFrame(0, &frame)) && SUCCEEDED(frame->GetSize(&w, &h)) && w == 512 && h == 512 &&
			SUCCEEDED(factory->CreateFormatConverter(&converter)) &&
			SUCCEEDED(converter->Initialize(frame.Get(), GUID_WICPixelFormat32bppRGBA, WICBitmapDitherTypeNone, nullptr, 0, WICBitmapPaletteTypeCustom)))
		{
			out.rgba.resize((size_t)w * h * 4);
			ok = SUCCEEDED(converter->CopyPixels(nullptr, w * 4, (UINT)out.rgba.size(), out.rgba.data()));
			if(ok) { out.w = (int)w; out.h = (int)h; }
		}
	}
	if(SUCCEEDED(init)) CoUninitialize();
	if(!ok) out = Picture();
	return ok;
}
bool Source(int pack, int reticle, Picture &out)
{
	if(Carries(pack, reticle)) return Png(ItemBytes(std::string(kPACKS[pack].prefix) + kRETICLES[reticle] + ".png"), out);
	// Physical originals bypass the profile's generated override on restart.
	const fs::path root = GameRoot();
	return !root.empty() && DecodeDds(ReadAll(root / L"bz2r_res" / L"baked" / L"HUD" / L"reticles" / GameFile(reticle)), out);
}

// The mouse cursor's picture: Basic Cursor's copy in VRV's files (VRV Extras'
// list, Extras.h) or the game's own.
bool CursorPicture(int source, Picture &out)
{
	out = Picture();
	if(source)
	{
		std::vector<vrv::extras::File> files;
		if(!vrv::extras::ParseList(ItemBytes(vrv::extras::kLIST), files)) return false;
		for(const vrv::extras::File &f : files)
			if(f.sw == vrv::extras::SwitchOf("cursor") && f.choice == 1 && vrv::extras::Lower(f.game) == "cursor.dds") return DecodeDds(ItemBytes(f.item), out);
		return false;
	}
	const fs::path root = GameRoot();
	return !root.empty() && DecodeDds(ReadAll(root / L"bz2r_res" / L"baked" / L"UI" / kCURSOR_FILE), out);
}

// VRV's default arrow cursor (vrv_cursor.cur, T-996): decoded at the player's
// chosen pixel size with white outline preserved and interior filled from the
// active HUD theme (Theme mode) or custom colour.
bool DefaultCursorPicture(int cursorSize, const Tint &tint, const uint8_t themeRgb[3], Picture &out)
{
	out = Picture();
	if(!DecodeCur(ItemBytes(kDEFAULT_CURSOR_CUR), CursorPixels(cursorSize), out)) return false;
	uint8_t fillR = 200, fillG = 200, fillB = 200;
	MaskFillRgb(tint, themeRgb[0], themeRgb[1], themeRgb[2], fillR, fillG, fillB);
	TintCursorMask(out, fillR, fillG, fillB);
	return true;
}

// Remove legacy vrv_cursor.dds and size-scoped vrv_cursor_<N>.dds files other
// than keepName so stale sizes never accumulate in addon\VRV Crosshair.
void RemoveOtherCursorFiles(const fs::path &folder, const std::wstring &keepName)
{
	std::error_code error;
	const auto drop = [&](const std::wstring &name) {
		if(name != keepName) fs::remove(folder / name, error);
	};
	drop(L"vrv_cursor.dds");
	for(int z = 1; z <= kSIZE_COUNT; ++z) drop(CursorDdsNameW(CursorPixels(z)));
}

// The mouse cursor under VRV's size-scoped default cursor (vrv_cursor_<S>.dds,
// T-996/T-997) or Basic Cursor's cursor.dds (T-508), beside the reticles.
bool ProjectCursor(const Tint &tint, int cursorSize, int source, const uint8_t themeRgb[3])
{
	const fs::path folder = Folder();
	if(folder.empty()) return false;
	const fs::path legacyPath = folder / kCURSOR_FILE;
	std::error_code error;
	if(source == 0)
	{
		fs::remove(legacyPath, error);
		const std::wstring fileName = CursorDdsNameW(CursorPixels(cursorSize));
		const fs::path defaultPath = folder / fileName;
		RemoveOtherCursorFiles(folder, fileName);
		Picture cursor;
		if(!DefaultCursorPicture(cursorSize, tint, themeRgb, cursor)) { VrvLog("Crosshair: vrv_cursor.cur was not found; default cursor unchanged"); return false; }
		const std::string bytes = PictureDds(cursor);
		if(fs::exists(defaultPath, error) && ReadAll(defaultPath) == bytes) return true;
		fs::create_directories(folder, error);
		if(WriteAll(defaultPath, bytes)) return true;
		VrvLog("Crosshair: could not write %ls", defaultPath.c_str());
		return false;
	}
	RemoveOtherCursorFiles(folder, L"");
	const Tint applied = EffectiveTint(tint, themeRgb[0], themeRgb[1], themeRgb[2]);
	if(Plain(applied)) { fs::remove(legacyPath, error); return !fs::exists(legacyPath, error); }
	Picture cursor;
	if(!CursorPicture(source, cursor)) { VrvLog("Crosshair: the mouse cursor's picture was not found; it keeps its colour"); return false; }
	Colour(cursor, applied);
	const std::string bytes = PictureDds(cursor);
	if(fs::exists(legacyPath, error) && ReadAll(legacyPath) == bytes) return true;
	fs::create_directories(folder, error);
	if(WriteAll(legacyPath, bytes)) return true;
	VrvLog("Crosshair: could not write %ls", legacyPath.c_str());
	return false;
}

// Resized or coloured, the sheets are made again from the source at the
// flight's size in one nearest pass (CrosshairSize.h Sized), then coloured.
bool Project(int pack, int size, const Tint &tint)
{
	const fs::path folder = Folder();
	if(folder.empty()) return false;
	std::error_code error;
	std::string bytes[kRETICLE_COUNT];
	const bool resized = Resized(size, tint);
	bool whole = pack > 0 || resized;
	const float hud = RuntimeHudScale();
	for(int r = 0; whole && r < kRETICLE_COUNT; ++r)
	{
		if(!resized)
		{
			if(!Carries(pack, r)) continue;
			bytes[r] = ItemBytes(ItemFile(pack, r));
		}
		else
		{
			Picture source;
			if(Source(pack, r, source))
			{
				Picture sheet = Sized(source, hud, size);
				Colour(sheet, tint);
				bytes[r] = PictureDds(sheet);
			}
		}
		if(bytes[r].empty()) { VrvLog("Crosshair: source missing for %s; retaining the installed pack", kRETICLES[r]); return false; }
	}
	std::string sprites;
	int changed = 0;
	if(size != kSIZE_OWN && !SizedSprites(ReadAll(GameRoot() / L"bz2r_res" / L"interface" / L"sprite.stb"), size, sprites, changed)) return false;
	bool ok = true, any = false;
	for(int r = 0; r < kRETICLE_COUNT; ++r)
	{
		const fs::path path = folder / GameFile(r);
		if(!whole || (!resized && !Carries(pack, r)))
		{
			fs::remove(path, error);
			ok = !fs::exists(path, error) && ok;
			continue;
		}
		any = true;
		if(fs::exists(path, error) && ReadAll(path) == bytes[r]) continue;
		fs::create_directories(folder, error);
		if(!WriteAll(path, bytes[r])) { VrvLog("Crosshair: could not write %ls", path.c_str()); ok = false; }
	}
	fs::create_directories(folder, error);
	const fs::path table = folder / L"sprite.stb";
	if(size == kSIZE_OWN) { fs::remove(table, error); ok = !fs::exists(table, error) && ok; }
	else if(ReadAll(table) != sprites && !WriteAll(table, sprites)) ok = false;
	if(ok)
	{
		Made made;
		made.pack = kPACKS[pack].name; made.size = size; made.hud = hud; made.tint = tint;
		ok = WriteAll(folder / kMADE_FILE, MadeText(made));
	}
	(void)any;
	return ok;
}

// The page's preview of the picked pack (vrv_escape_crosshair.cfg Pick<N>),
// the others' hidden. Showing the page shows every child again, so this runs
// on every tick the page is up and changes only what differs.
void ShowPick(int pack)
{
	if(!IFace_IsActive("VrvEscapeCrosshair")) return;
	for(int p = 0; p < kPACK_COUNT; ++p)
	{
		char name[64];
		sprintf_s(name, "VrvEscapeCrosshair.Crosshair.Pick%d", p);
		const bool shown = IFace_IsActive(name);
		if(p == pack && !shown) IFace_Activate(name);
		else if(p != pack && shown) IFace_Deactivate(name);
	}
}

// The picked tab, the other hidden (as ShowPick).
void ShowTab()
{
	if(!IFace_IsActive(kPAGE)) return;
	const int tab = IFace_GetInteger(kTAB_VAR) == 1 ? 1 : 0;
	for(int t = 0; t < 2; ++t)
	{
		const bool shown = IFace_IsActive(kTABS[t]);
		if(t == tab && !shown) IFace_Activate(kTABS[t]);
		else if(t != tab && shown) IFace_Deactivate(kTABS[t]);
	}
}

void DropPreview()
{
	State &s = Current();
	IFace_Deactivate(kPREVIEW_WINDOW);
	if(s.preview && !s.previewStream.empty())
	{
		if(ExecRuntimeCfg("ConfigureFileSystem() { SetActiveStream(\"vrv_runtime\"); DeleteStream(\"" + s.previewStream + "\"); }")) s.preview->RemoveFilesOnRelease();
	}
	s.preview.reset();
	s.previewStream.clear();
	s.previewMade = s.previewPack = s.previewSize = s.previewCursorSource = s.previewCursorSize = -1;
	s.previewCursor = s.previewFront = false;
}
std::string PreviewName(int pack, int size)
{
	return Current().previewPrefix + std::to_string(pack) + "_" + std::to_string(size) + ".dds";
}
std::string PreviewCursorName() { return Current().previewPrefix + "cursor.dds"; }
bool PreviewFailed(const char *why)
{
	static int reported = 0;
	if(reported++ < 4) VrvLog("Crosshair preview: %s", why);
	return false;
}
// The session's files: the Minigun as the game started (Now) and the picked
// pack's at every size (After) in the picked colour, each from the source in
// one nearest pass (CrosshairSize.h Minigun), the mouse cursor in its picked
// colour (CursorFrame) and the two fixed-length cfgs. Another pack or colour
// makes another session: the engine sees only the files a mount indexed.
bool MakePreview(int pack, int cursorSize, const Tint (&tint)[kTINT_TARGETS], int cursorSource, const uint8_t themeRgb[3])
{
	State &s = Current();
	const float hud = RuntimeHudScale();
	const fs::path root = fs::path(vrv::profile::Folder()) / L"Runtime";
	if(vrv::profile::Folder().empty() || !fs::is_directory(root)) return PreviewFailed("no Runtime folder in the profile");
	s.previewPrefix = "vrv_xhp" + std::to_string(GetTickCount64()) + "_";
	std::vector<std::string> names = { PreviewName(-1, 0), PreviewCursorName(), kPREVIEW_CFG, kPAGE_CFG };
	for(int z = 1; z <= kSIZE_COUNT; ++z) names.push_back(PreviewName(pack, z));
	auto session = std::make_unique<vrv::runtime::RuntimeSession>(root, names);
	for(int box = 0; box < 2; ++box)
	{
		Picture source;
		if(!Source(box ? pack : Clamp(PackOf(s.started.pack.c_str())), 0, source)) return PreviewFailed("no ir_cann source");
		for(int z = box ? 1 : 0; z <= (box ? kSIZE_COUNT : 0); ++z)
		{
			Picture frame = Minigun(source, hud, box ? z : s.started.size);
			Colour(frame, box ? EffectiveTint(tint[kTINT_RETICLES], themeRgb[0], themeRgb[1], themeRgb[2]) : s.started.tint);
			if(frame.rgba.empty() || !WriteAll(session->Path() / PreviewName(box ? pack : -1, z), PictureDds(frame))) return PreviewFailed("could not write the Minigun pictures");
		}
	}
	// No cursor's picture is no reason to show no Minigun.
	Picture cursor;
	bool withCursor = false;
	if(cursorSource == 0)
	{
		withCursor = DefaultCursorPicture(cursorSize, tint[kTINT_CURSOR], themeRgb, cursor);
		if(withCursor) withCursor = !cursor.rgba.empty() && WriteAll(session->Path() / PreviewCursorName(), PictureDds(cursor));
	}
	else
	{
		withCursor = CursorPicture(cursorSource, cursor);
		if(withCursor)
		{
			cursor = CursorFrame(cursor);
			Colour(cursor, EffectiveTint(tint[kTINT_CURSOR], themeRgb[0], themeRgb[1], themeRgb[2]));
			withCursor = !cursor.rgba.empty() && WriteAll(session->Path() / PreviewCursorName(), PictureDds(cursor));
		}
	}
	if(!withCursor) PreviewFailed("no mouse cursor picture");
	for(const char *name : { kPREVIEW_CFG, kPAGE_CFG })
		if(!WriteAll(session->Path() / name, "//" + std::string(kPREVIEW_CFG_BYTES - 2, ' '))) return PreviewFailed("could not write its cfg");
	s.previewStream = "vrv_crosshair_preview" + std::to_string(++s.previewSerial);
	const std::string mount = "ConfigureFileSystem() { ConfigureStream(\"" + s.previewStream + "\") { AddDirRecurse(\"@mydocsdir\\Runtime\\" +
		session->Path().filename().string() + "\"); AddStream(\"vrv_runtime\"); } SetActiveStream(\"" + s.previewStream + "\"); }";
	// Once indexed, files must survive until the stream has gone.
	session->RetainFiles();
	s.preview = std::move(session);
	if(!ExecRuntimeCfg(mount) || !DoesFileExist(kPREVIEW_CFG)) { DropPreview(); return PreviewFailed("its files were not mounted"); }
	s.previewHud = hud;
	s.previewMade = pack;
	for(int t = 0; t < kTINT_TARGETS; ++t) s.previewTint[t] = tint[t];
	s.previewCursorSource = cursorSource;
	s.previewCursorSize = cursorSize;
	memcpy(s.previewThemeRgb, themeRgb, 3);
	s.previewCursor = withCursor;
	s.previewCursorSide = withCursor ? cursor.w : 0;
	return true;
}
// Only one stream is active: a layer mounted after the preview (Killfeed,
// hitmarkers, the radar preview) hides its files, and Exec of a file not found
// aborts the game (T-653). The preview's stream goes first.
bool UsePreviewStream(const char *name)
{
	State &s = Current();
	if(!s.preview || s.previewStream.empty()) return PreviewFailed("no preview stream");
	if(!ExecRuntimeCfg("ConfigureFileSystem() { SetActiveStream(\"" + s.previewStream + "\"); }") || !DoesFileExist(name))
	{
		DropPreview();
		return PreviewFailed("its files are not found");
	}
	return true;
}
// A mounted cfg's bytes replaced in place: the VFS may keep a handle open to
// it, as to WorkshopBootstrap's mount files, and indexed its length.
bool Rewrite(const char *name, const std::string &text)
{
	State &s = Current();
	if(!s.preview || text.size() + 3 > kPREVIEW_CFG_BYTES) return PreviewFailed("cfg too long");
	const std::string padded = text + "\n//" + std::string(kPREVIEW_CFG_BYTES - text.size() - 3, ' ');
	std::fstream out(s.preview->Path() / name, std::ios::binary | std::ios::in | std::ios::out);
	if(!out || !out.write(padded.data(), (std::streamsize)padded.size()).flush()) return PreviewFailed("cannot update a mounted cfg");
	return true;
}
// The page's Now row draws the reticles the game started with. Image()
// counts texels, and VRV's resized sheets are not 512 texels: made at
// another size, the page is made again with theirs, once a mission.
void PatchPage()
{
	State &s = Current();
	if(s.pagePatched) return;
	s.pagePatched = true;
	if(!Resized(s.started.size, s.started.tint)) return;
	const std::string side = std::to_string(SizedSide(s.started.hud, s.started.size));
	std::string text = ItemBytes("vrv_escape_crosshair.cfg");
	int patched = 0;
	for(int r = 0; r < kRETICLE_COUNT; ++r)
	{
		const std::string from = "Image(\"" + GameFile(r) + "\", 0, 0, 512, 512)";
		const size_t at = text.find(from);
		if(at == std::string::npos) continue;
		text.replace(at, from.size(), "Image(\"" + GameFile(r) + "\", 0, 0, " + side + ", " + side + ")");
		++patched;
	}
	if(patched != kRETICLE_COUNT) { PreviewFailed("the page's Now row was not found"); return; }
	if(!Rewrite(kPAGE_CFG, text) || !UsePreviewStream(kPAGE_CFG)) return;
	// The engine's CFG loader has no ConfigureControl primitive: the page is
	// made again under its name, menu-scaled as bzescape.cfg made it, the old
	// one hidden first (a remade window is a new one, the old stays drawn).
	IFace_Deactivate(kPAGE);
	IFace_ExecScaled(kPAGE_CFG, true);
	IFace_Activate(kPAGE);
}
// The Minigun's Now and After on the page's boxes (CrosshairSize.h
// PreviewSpot), a window of the boxes' size over them, menu-scaled as the
// page is and centred as it is: no window over the page's buttons.
bool ShowPreview(int pack, int size)
{
	State &s = Current();
	int w = 0, h = 0;
	RuntimeClientSize(w, h);
	const Spot now = PreviewSpot(w, h, s.previewHud, s.started.size, 0), after = PreviewSpot(w, h, s.previewHud, size, 1);
	const Spot cursor = CursorSpot(w, h, s.previewCursorSide);
	char text[1536], line[384] = "";
	if(s.previewCursor)
		snprintf(line, sizeof(line), "\tCreateControl(\"Cursor\", \"STATIC\") { Position(%d, %d); Size(%d, %d); Image(\"%s\", 0, 0, %d, %d); ColorGroup(\"VRVPICTURE\"); }\n",
			cursor.x, cursor.y, cursor.units, cursor.units, PreviewCursorName().c_str(), cursor.texels, cursor.texels);
	snprintf(text, sizeof(text),
		"CreateControl(\"%s\", \"WINDOW\") { Geometry(\"HCENTRE\", \"VCENTRE\"); Position(%d, %d); Size(%d, %d); Style(\"TRANSPARENT\", \"INERT\");\n"
		"\tCreateControl(\"Now\", \"STATIC\") { Position(%d, %d); Size(%d, %d); Image(\"%s\", 0, 0, %d, %d); ColorGroup(\"VRVPICTURE\"); }\n"
		"\tCreateControl(\"After\", \"STATIC\") { Position(%d, %d); Size(%d, %d); Image(\"%s\", 0, 0, %d, %d); ColorGroup(\"VRVPICTURE\"); }\n%s}\n",
		kPREVIEW_WINDOW, kBOXES_X + kBOXES_W / 2 - kPAGE_W / 2, (2 * kBOXES_Y + kBOXES_H - kPAGE_H + 1) / 2, kBOXES_W, kBOXES_H,
		now.x, now.y, now.units, now.units, PreviewName(-1, 0).c_str(), now.texels, now.texels,
		after.x, after.y, after.units, after.units, PreviewName(pack, size).c_str(), after.texels, after.texels, line);
	// The pictures in their own colours, not the theme's (PictureGroup.h).
	if(!Rewrite(kPREVIEW_CFG, vrv::ui::PictureGroupCfg() + text) || !UsePreviewStream(kPREVIEW_CFG)) return false;
	IFace_Deactivate(kPREVIEW_WINDOW);
	IFace_ExecScaled(kPREVIEW_CFG, true);
	IFace_Activate(kPREVIEW_WINDOW);
	s.previewW = w; s.previewH = h;
#ifdef VRV_TEST_HOOKS
	VrvLog("TEST crosshair preview: client %dx%d, menu scale %.4f, HUD %.2f; Now %d%% %d texels in %d units at %d,%d; After %d%% %d texels in %d units at %d,%d",
		w, h, MenuScale(w, h), s.previewHud, Percent(s.started.size), now.texels, now.units, now.x, now.y, Percent(size), after.texels, after.units, after.x, after.y);
#endif
	return true;
}
void ShowSize(int pack, int size, int cursorSize, const Tint (&tint)[kTINT_TARGETS], int cursorSource)
{
	State &s = Current();
	if(!IFace_IsActive(kPAGE))
	{
		if(s.previewFront) { IFace_Deactivate(kPREVIEW_WINDOW); s.previewFront = false; }
		return;
	}
	bool sameColours = s.previewCursorSource == cursorSource && s.previewCursorSize == cursorSize &&
		memcmp(s.previewThemeRgb, s.themeRgb, 3) == 0;
	for(int t = 0; t < kTINT_TARGETS; ++t) sameColours = sameColours && s.previewTint[t] == tint[t];
	if(s.preview && (s.previewHud != RuntimeHudScale() || s.previewMade != pack || !sameColours)) DropPreview();
	if(!s.preview && s.previewBroken != pack && !MakePreview(pack, cursorSize, tint, cursorSource, s.themeRgb)) s.previewBroken = pack;
	if(!s.preview) return;
	PatchPage();
	int w = 0, h = 0;
	RuntimeClientSize(w, h);
	if(s.previewPack != pack || s.previewSize != size || s.previewW != w || s.previewH != h)
	{
		if(!ShowPreview(pack, size)) { if(!s.preview) s.previewBroken = pack; return; } // files gone: not made again each tick
		const std::string nowLabel = "Minigun - Now: " + std::to_string(Percent(s.started.size)) + "%";
		const std::string afterLabel = "After: " + std::to_string(Percent(size)) + "% (next start)";
		IFace_SetString("vrv.crosshair.nowlabel", nowLabel.c_str());
		IFace_SetString("vrv.crosshair.afterlabel", afterLabel.c_str());
		s.previewPack = pack; s.previewSize = size;
	}
	// Shown over the page each time the page is shown again (a window shown
	// later is drawn over it).
	else if(!s.previewFront) { IFace_Deactivate(kPREVIEW_WINDOW); IFace_Activate(kPREVIEW_WINDOW); }
	s.previewFront = true;
}

} // namespace

void Begin()
{
	Current().loaded = false;
	Current().pagePatched = false; // the mission makes its page again
	Current().previewBroken = -1;
}

void ReleasePreview() { DropPreview(); }

void SetThemeCursorRgb(uint8_t r, uint8_t g, uint8_t b)
{
	State &s = Current();
	if(s.themeRgb[0] == r && s.themeRgb[1] == g && s.themeRgb[2] == b) return;
	s.themeRgb[0] = r; s.themeRgb[1] = g; s.themeRgb[2] = b;
	if(!s.loaded) return;
	const Tint retTint = EffectiveReticleTint(s.tint[kTINT_RETICLES]);
	const Tint curTint = EffectiveCursorTint(s.tint[kTINT_CURSOR]);
	if(retTint.mode == kTINT_THEME)
		Project(EffectivePack(s.pack), EffectiveSize(s.size), EffectiveTint(retTint, s.themeRgb[0], s.themeRgb[1], s.themeRgb[2]));
	if(curTint.mode == kTINT_THEME || curTint.mode == kTINT_HUE)
		ProjectCursor(curTint, EffectiveCursorSize(s.cursorSize), s.cursorSource, s.themeRgb);
}

int ActiveCursorPixels()
{
	const State &s = Current();
	if(s.loaded) return s.cursorSource == 0 ? CursorPixels(EffectiveCursorSize(s.cursorSize)) : 0;
	const std::wstring profile = vrv::profile::Folder();
	if(vrv::extras::gRaceOverrides.active && vrv::extras::gRaceOverrides.cursor >= 0)
	{
		if(vrv::extras::gRaceOverrides.cursor != 0) return 0;
	}
	else if(!profile.empty())
	{
		int choice[vrv::extras::kSWITCH_COUNT] = {};
		const int sw = vrv::extras::SwitchOf("cursor");
		if(sw >= 0 && vrv::extras::Parse(ReadAll(fs::path(profile) / L"VRV-extras.txt"), choice) && choice[sw] != 0) return 0;
	}
	int size = kSIZE_OWN, cursorSize = kSIZE_OWN;
	Tint tint[kTINT_TARGETS];
	Load(size, cursorSize, tint);
	return CursorPixels(EffectiveCursorSize(cursorSize));
}

bool ActiveCursorAsset(int &outPixels, std::string &outDdsName, std::string &outDdsBytes)
{
	outPixels = 0; outDdsName.clear(); outDdsBytes.clear();
	const State &s = Current();
	int cursorSize = s.cursorSize;
	Tint cursorTint = s.tint[kTINT_CURSOR];
	if(s.loaded)
	{
		if(s.cursorSource != 0) return false;
	}
	else
	{
		const std::wstring profile = vrv::profile::Folder();
		if(vrv::extras::gRaceOverrides.active && vrv::extras::gRaceOverrides.cursor >= 0)
		{
			if(vrv::extras::gRaceOverrides.cursor != 0) return false;
		}
		else if(!profile.empty())
		{
			int choice[vrv::extras::kSWITCH_COUNT] = {};
			const int sw = vrv::extras::SwitchOf("cursor");
			if(sw >= 0 && vrv::extras::Parse(ReadAll(fs::path(profile) / L"VRV-extras.txt"), choice) && choice[sw] != 0) return false;
		}
		int size = kSIZE_OWN;
		Tint loadedTint[kTINT_TARGETS];
		Load(size, cursorSize, loadedTint);
		cursorTint = loadedTint[kTINT_CURSOR];
	}
	cursorSize = EffectiveCursorSize(cursorSize);
	cursorTint = EffectiveCursorTint(cursorTint);
	Picture pic;
	if(!DefaultCursorPicture(cursorSize, cursorTint, s.themeRgb, pic)) return false;
	outPixels = CursorPixels(cursorSize);
	outDdsName = CursorDdsName(outPixels);
	outDdsBytes = PictureDds(pic);
	return !outDdsBytes.empty();
}

Snapshot CurrentSnapshot()
{
	Snapshot snap;
	const State &s = Current();
	if(s.loaded)
	{
		snap.pack = s.pack;
		snap.size = s.size;
		snap.cursorSize = s.cursorSize;
		snap.cursorSource = s.cursorSource;
		snap.reticleTint = s.tint[kTINT_RETICLES];
		snap.cursorTint = s.tint[kTINT_CURSOR];
		return snap;
	}
	Tint tint[kTINT_TARGETS];
	snap.pack = Load(snap.size, snap.cursorSize, tint);
	snap.reticleTint = tint[kTINT_RETICLES];
	snap.cursorTint = tint[kTINT_CURSOR];
	const std::wstring profile = vrv::profile::Folder();
	if(!profile.empty())
	{
		int choice[vrv::extras::kSWITCH_COUNT] = {};
		const int sw = vrv::extras::SwitchOf("cursor");
		if(sw >= 0 && vrv::extras::Parse(ReadAll(fs::path(profile) / L"VRV-extras.txt"), choice)) snap.cursorSource = choice[sw] == 1 ? 1 : 0;
	}
	return snap;
}

static Picture DarkPreviewCanvas(int side)
{
	Picture canvas;
	canvas.w = canvas.h = side;
	canvas.srgb = true;
	canvas.rgba.resize(static_cast<size_t>(side) * side * 4);
	for(int y = 0; y < side; ++y)
		for(int x = 0; x < side; ++x)
		{
			const bool border = x == 0 || y == 0 || x == side - 1 || y == side - 1;
			uint8_t *p = &canvas.rgba[(static_cast<size_t>(y) * side + x) * 4];
			p[0] = border ? 72 : 16; p[1] = border ? 82 : 20; p[2] = border ? 96 : 26; p[3] = 255;
		}
	return canvas;
}

static void BlitCentred(Picture &dst, const Picture &src)
{
	if(src.w <= 0 || src.h <= 0 || src.rgba.size() != static_cast<size_t>(src.w) * src.h * 4) return;
	Picture fitted = (src.w > dst.w - 4 || src.h > dst.h - 4) ? Nearest(src, (std::min)(dst.w - 4, src.w), (std::min)(dst.h - 4, src.h)) : src;
	const int ox = (dst.w - fitted.w) / 2, oy = (dst.h - fitted.h) / 2;
	for(int y = 0; y < fitted.h; ++y)
	{
		const int dy = oy + y;
		if(dy < 1 || dy >= dst.h - 1) continue;
		for(int x = 0; x < fitted.w; ++x)
		{
			const int dx = ox + x;
			if(dx < 1 || dx >= dst.w - 1) continue;
			const uint8_t *s = &fitted.rgba[(static_cast<size_t>(y) * fitted.w + x) * 4];
			if(!s[3]) continue;
			uint8_t *d = &dst.rgba[(static_cast<size_t>(dy) * dst.w + dx) * 4];
			const int a = s[3], ia = 255 - a;
			d[0] = static_cast<uint8_t>((s[0] * a + d[0] * ia + 127) / 255);
			d[1] = static_cast<uint8_t>((s[1] * a + d[1] * ia + 127) / 255);
			d[2] = static_cast<uint8_t>((s[2] * a + d[2] * ia + 127) / 255);
			d[3] = 255;
		}
	}
}

bool RenderRaceReticlePreview(int pack, int size, const Tint &tint, const uint8_t themeRgb[3], Picture &out64)
{
	out64 = DarkPreviewCanvas(64);
	Picture src;
	if(!Source(Clamp(pack), 0, src)) return false;
	Picture frame = Minigun(src, 1.0f, ClampSize(size));
	Colour(frame, EffectiveTint(tint, themeRgb[0], themeRgb[1], themeRgb[2]));
	if(!frame.srgb) { ShownColours(frame.rgba); frame.srgb = true; }
	BlitCentred(out64, frame);
	return true;
}

bool RenderRaceCursorPreview(int cursorSize, const Tint &tint, int cursorSource, const uint8_t themeRgb[3], Picture &out64)
{
	out64 = DarkPreviewCanvas(64);
	Picture cursor;
	if(cursorSource == 0)
	{
		if(!DefaultCursorPicture(ClampSize(cursorSize), tint, themeRgb, cursor)) return false;
	}
	else
	{
		if(!CursorPicture(cursorSource, cursor)) return false;
		cursor = CursorFrame(cursor);
		Colour(cursor, EffectiveTint(tint, themeRgb[0], themeRgb[1], themeRgb[2]));
		if(!cursor.srgb) { ShownColours(cursor.rgba); cursor.srgb = true; }
	}
	BlitCentred(out64, cursor);
	return true;
}

std::string ReticleStyle()
{
	const State &s = Current();
	if(!s.loaded) return {};
	const Tint t = EffectiveTint(s.tint[kTINT_RETICLES], s.themeRgb[0], s.themeRgb[1], s.themeRgb[2]);
	return std::to_string(s.pack) + ":" + std::to_string(t.mode) + ":" + std::to_string(t.hue) + ":" +
		std::to_string(t.saturation) + ":" + std::to_string(t.light);
}

// Common reticle source resolver (P1-C03): shared by ReticleSheet and
// ReticleSheetSourceSignature so cache signatures always match the exact
// selected and decoded source bytes while keeping zero WIC decodes on warm hits.
bool ResolveLiveReticle(int pack, const std::string& name, ResolvedReticleSource& out)
{
    ReticleSourceIO io;
    io.readVfs = [](const std::string& file, std::string& outBytes) -> bool {
        outBytes.clear();
        size_t size = 0;
        if(!DoesFileExist(file.c_str())) return false;
        LoadFile(file.c_str(), nullptr, size);
        if(size < 128 || size > kMAX_RETICLE_SOURCE_BYTES) return false;
        outBytes.assign(size, '\0');
        const size_t capacity = size;
        if(!LoadFile(file.c_str(), &outBytes[0], size) || size > capacity) { outBytes.clear(); return false; }
        outBytes.resize(size);
        return true;
    };
    io.isOwnGenerated = [](const std::string& file, const std::string& bytes) -> bool {
        Made own;
        return ParseMade(ReadAll(Folder() / kMADE_FILE), own) && bytes == ReadAll(Folder() / file);
    };
    io.readPackPng = [](const std::string& itemName, std::string& outBytes) -> bool {
        outBytes = ItemBytes(itemName);
        return !outBytes.empty();
    };
    io.readStockDds = [](int stockIndex, std::string& outBytes) -> bool {
        const fs::path root = GameRoot();
        if(root.empty()) return false;
        outBytes = ReadAll(root / L"bz2r_res" / L"baked" / L"HUD" / L"reticles" / GameFile(stockIndex));
        return !outBytes.empty();
    };
    return ResolveReticleSource(pack, name, io, out);
}

bool ReticleSheet(const std::string& name, Picture& out)
{
    out = Picture();
    const State &s = Current();
    if(!s.loaded) return false;
    ResolvedReticleSource src;
    if(!ResolveLiveReticle(s.pack, name, src)) return false;
    const bool decoded = (src.kind == ReticleSourceKind::BuiltInPng)
        ? Png(src.bytes, out)
        : DecodeDds(src.bytes, out);
    if(!decoded) { out = Picture(); return false; }
    const Tint effective = EffectiveTint(s.tint[kTINT_RETICLES], s.themeRgb[0], s.themeRgb[1], s.themeRgb[2]);
    Colour(out, effective);
    return true;
}

bool ReticleSheetSourceSignature(const std::string& name, std::string& outSignature)
{
    outSignature.clear();
    const State &s = Current();
    if(!s.loaded) return false;
    ResolvedReticleSource src;
    if(!ResolveLiveReticle(s.pack, name, src)) return false;
    const Tint effective = EffectiveTint(s.tint[kTINT_RETICLES], s.themeRgb[0], s.themeRgb[1], s.themeRgb[2]);
    outSignature = FormatReticleSourceSignature(src, effective);
    return !outSignature.empty();
}

void Update()
{
	State &s = Current();
	if(!s.loaded)
	{
		s.pack = Load(s.size, s.cursorSize, s.tint);
		if(!s.startup)
		{
			if(!ParseMade(ReadAll(Folder() / kMADE_FILE), s.started)) { s.started = Made(); s.started.pack = kPACKS[0].name; }
			s.startup = true;
		}
		IFace_SetInteger(kPACK_VAR, s.pack);
		IFace_SetInteger(kSIZE_VAR, s.size);
		IFace_SetInteger(kCURSOR_SIZE_VAR, s.cursorSize);
		ShowTints(s.tint);
		for(int t = 0; t < kTINT_TARGETS; ++t) s.seen[t] = s.tint[t];
		s.settle = kSETTLE_TICKS;
		s.cursorSource = CursorSource();
		s.appliedRace = gRaceProfile;
		Project(EffectivePack(s.pack), EffectiveSize(s.size), EffectiveTint(EffectiveReticleTint(s.tint[kTINT_RETICLES]), s.themeRgb[0], s.themeRgb[1], s.themeRgb[2]));
		ProjectCursor(EffectiveCursorTint(s.tint[kTINT_CURSOR]), EffectiveCursorSize(s.cursorSize), s.cursorSource, s.themeRgb);
		ApplyRadar(s.tint[kTINT_RADAR]);
		s.loaded = true;
		VrvLog("Crosshair: %s, colour %s, cursor %s at %d%%, radar %s (VRV-crosshair.txt)", kPACKS[s.pack].name, Describe(s.tint[kTINT_RETICLES]).c_str(), Describe(s.tint[kTINT_CURSOR]).c_str(), Percent(s.cursorSize), Describe(s.tint[kTINT_RADAR]).c_str());
		return;
	}
	const bool raceChanged = gRaceProfile != s.appliedRace;
	static unsigned s_IdlePoll = 0;
	if(!raceChanged && !s.previewFront && s.settle >= kSETTLE_TICKS &&
		IFace_GetInteger("options.entered") == 0 && !IFace_IsActive(kPAGE) &&
		(++s_IdlePoll & 15u) != 0)
		return;
	const int now = Clamp(IFace_GetInteger(kPACK_VAR));
	const int size = ClampSize(IFace_GetInteger(kSIZE_VAR));
	const int cursorSize = ClampSize(IFace_GetInteger(kCURSOR_SIZE_VAR));
	const int cursorSource = CursorSource();
	// The colours count once they hold still; until then, the made ones. The
	// Races page's reticle colour of the race the player played last takes the
	// reticles' tint while that race's switch is on (GamePrefs.h RaceReticle).
	Tint page[kTINT_TARGETS];
	ReadTints(page);
	RaceOverride(page[kTINT_RETICLES]);
	bool moved = false;
	for(int t = 0; t < kTINT_TARGETS; ++t) moved = moved || page[t] != s.seen[t];
	if(moved) { for(int t = 0; t < kTINT_TARGETS; ++t) s.seen[t] = page[t]; s.settle = 0; s.previewBroken = -1; }
	else if(s.settle < kSETTLE_TICKS) ++s.settle;
	const Tint (&tint)[kTINT_TARGETS] = s.settle >= kSETTLE_TICKS ? s.seen : s.tint;
	ShowTab();
	ShowPick(now);
	ShowSize(now, size, cursorSize, tint, cursorSource);
	const bool sheets = now != s.pack || size != s.size || tint[kTINT_RETICLES] != s.tint[kTINT_RETICLES] || raceChanged;
	const bool cursorConfigChanged = cursorSize != s.cursorSize || cursorSource != s.cursorSource || raceChanged;
	const bool cursor = tint[kTINT_CURSOR] != s.tint[kTINT_CURSOR] || cursorConfigChanged;
	const bool radar = tint[kTINT_RADAR] != s.tint[kTINT_RADAR];
	if(!sheets && !cursor && !radar)
	{
		s.cursorSource = cursorSource;
		return;
	}
	const bool userChanged = now != s.pack || size != s.size || cursorSize != s.cursorSize ||
		tint[kTINT_RETICLES] != s.tint[kTINT_RETICLES] || tint[kTINT_CURSOR] != s.tint[kTINT_CURSOR] || tint[kTINT_RADAR] != s.tint[kTINT_RADAR];
	s.pack = now;
	s.size = size;
	s.cursorSize = cursorSize;
	for(int t = 0; t < kTINT_TARGETS; ++t) s.tint[t] = tint[t];
	s.cursorSource = cursorSource;
	s.appliedRace = gRaceProfile;
	if(userChanged) Store(now, size, cursorSize, s.tint);
	const bool ok = (!sheets || Project(EffectivePack(now), EffectiveSize(size), EffectiveTint(EffectiveReticleTint(s.tint[kTINT_RETICLES]), s.themeRgb[0], s.themeRgb[1], s.themeRgb[2]))) &&
		(!cursor || ProjectCursor(EffectiveCursorTint(s.tint[kTINT_CURSOR]), EffectiveCursorSize(cursorSize), cursorSource, s.themeRgb));
	if(cursor) vrv::gameprefs::Refresh();
	if(radar) ApplyRadar(s.tint[kTINT_RADAR]);
	VrvLog("Crosshair: %s at %d%%, colour %s, cursor %s at %d%% from the next start of the game, radar %s at once%s", kPACKS[now].name, Percent(size),
		Describe(s.tint[kTINT_RETICLES]).c_str(), Describe(s.tint[kTINT_CURSOR]).c_str(), Percent(cursorSize), Describe(s.tint[kTINT_RADAR]).c_str(), ok ? "" : " (VRV's copies could not be made, see above)");
}

#ifdef VRV_TEST_HOOKS
// Test builds only: the crosshair scenario (VRV_SCENARIO=crosshair, from
// EditorTerrainTest.cpp's VrvTestUiTick). A screenshot of the flight (the
// reticles the game started with), the driver opens the Esc menu, the page's
// own command shows VRV Crosshair (as Crosshair >> does), the pack is set as
// its radio buttons set it, to VRV_CROSSHAIR_SET (a pack's name; "reset":
// the command of Reset to default), a screenshot each; VRV.log has the pack,
// the preview shown, the profile's file and VRV's copies.
// The next start shows what the pack did.
namespace {

void Signal(const char *name)
{
	char dir[512] = "";
	size_t size = 0;
	if(getenv_s(&size, dir, sizeof(dir), "VRV_SIGNAL_DIR") != 0 || !dir[0]) return;
	std::ofstream(std::string(dir) + "\\" + name + ".txt") << name;
}

void LogState(const char *phase)
{
	VrvLog("TEST crosshair preview controls %s: boxes %d label %d window %d now %d after %d made %d", phase,
		IFace_IsActive("VrvEscapeCrosshair.Crosshair.SizePreview") ? 1 : 0,
		IFace_IsActive("VrvEscapeCrosshair.Crosshair.SizePreview.NowLabel") ? 1 : 0,
		IFace_IsActive(kPREVIEW_WINDOW) ? 1 : 0,
		IFace_IsActive("VrvCrosshairSizePreview.Now") ? 1 : 0,
		IFace_IsActive("VrvCrosshairSizePreview.After") ? 1 : 0, Current().preview ? 1 : 0);
	const fs::path folder = Folder();
	std::error_code error;
	int copies = 0, same = 0, picks = 0, pick = -1;
	for(int r = 0; r < kRETICLE_COUNT; ++r)
	{
		const fs::path path = folder / GameFile(r);
		if(!fs::exists(path, error)) continue;
		++copies;
		if(Carries(Current().pack, r) && ReadAll(path) == ItemBytes(ItemFile(Current().pack, r))) ++same;
	}
	for(int p = 0; p < kPACK_COUNT; ++p)
	{
		char name[64];
		sprintf_s(name, "VrvEscapeCrosshair.Crosshair.Pick%d", p);
		if(IFace_IsActive(name)) { ++picks; pick = p; }
	}
	std::string file = ReadAll(File());
	for(char &c : file) if(c == '\r' || c == '\n') c = '/';
	VrvLog("TEST crosshair %s: pack %d, page %d (row %d, %d preview(s) shown, the last %d), VRV-crosshair.txt '%s'; %d of %d reticles in addon\\VRV Crosshair, %d the pack's", phase,
		IFace_GetInteger(kPACK_VAR), IFace_IsActive("VrvEscapeCrosshair") ? 1 : 0, IFace_IsActive("VrvEscapeCrosshair.Crosshair.Now0") ? 1 : 0,
		picks, pick, file.c_str(), copies, kRETICLE_COUNT, same);
	Tint page[kTINT_TARGETS];
	ReadTints(page);
	std::string made = ReadAll(folder / kMADE_FILE);
	for(char &c : made) if(c == '\r' || c == '\n') c = '/';
	VrvLog("TEST crosshair colours %s: page colour %s, cursor %s (Basic Cursor %d); cursor.dds %d bytes, preview cursor %d; made '%s'", phase,
		Describe(page[kTINT_RETICLES]).c_str(), Describe(page[kTINT_CURSOR]).c_str(), CursorSource(),
		fs::exists(folder / kCURSOR_FILE, error) ? (int)fs::file_size(folder / kCURSOR_FILE, error) : 0,
		IFace_IsActive("VrvCrosshairSizePreview.Cursor") ? 1 : 0, made.c_str());
}
// "mode,hue,saturation,light" of an environment variable into the page's
// colour controls, as its buttons and sliders set them.
void SetTint(const char *variable, int target)
{
	char text[64] = "";
	size_t size = 0;
	int value[4];
	if(getenv_s(&size, text, sizeof(text), variable) != 0 || sscanf_s(text, "%d,%d,%d,%d", &value[0], &value[1], &value[2], &value[3]) != 4) return;
	for(int f = 0; f < 4; ++f) IFace_SetInteger(TintVar(target, f).c_str(), value[f]);
}

} // namespace

void TestTick()
{
	static int s_Ticks = 0, s_Step = 0;
	++s_Ticks;
	if(s_Step == 0 && s_Ticks > 400) { LogState("start"); Signal("shot-x0"); Signal("esc"); s_Step = 1; }
	else if(s_Step == 1 && s_Ticks > 480) { IFace_ConsoleCmd("script.vrv.escape.opencrosshair"); s_Step = 2; }
	else if(s_Step == 2 && s_Ticks > 540) { LogState("page"); Signal("shot-x1"); s_Step = 3; }
	else if(s_Step == 3 && s_Ticks > 600)
	{
		char set[64] = "";
		size_t size = 0;
		const int pack = getenv_s(&size, set, sizeof(set), "VRV_CROSSHAIR_SET") == 0 ? PackOf(set) : -1;
		if(!strcmp(set, "reset")) // as the page's Reset to default
		{
			IFace_ConsoleCmd("vrv.crosshair.pack 0");
			IFace_ConsoleCmd("vrv.crosshair.size 4");
			IFace_ConsoleCmd("vrv.crosshair.cursor.size 4");
			for(int t = 0; t < kTINT_TARGETS; ++t)
				for(int f = 0; f < 4; ++f) IFace_ConsoleCmd((TintVar(t, f) + " " + std::to_string(TintDefault(t, f))).c_str());
		}
		else if(pack >= 0) IFace_SetInteger(kPACK_VAR, pack);
		char percent[16] = "";
		if(getenv_s(&size, percent, sizeof(percent), "VRV_CROSSHAIR_SIZE") == 0 && percent[0]) IFace_SetInteger(kSIZE_VAR, SizeOf(atoi(percent)));
		SetTint("VRV_CROSSHAIR_TINT", kTINT_RETICLES);
		SetTint("VRV_CURSOR_TINT", kTINT_CURSOR);
		// The colours' tab shown when a colour is set, as its radio button shows it.
		if(getenv_s(&size, set, sizeof(set), "VRV_CROSSHAIR_TINT") == 0 && set[0]) IFace_SetInteger(kTAB_VAR, 1);
		s_Step = 4;
	}
	else if(s_Step == 4 && s_Ticks > 660) { LogState("set"); Signal("shot-x2"); s_Step = 5; }
	else if(s_Step == 5 && s_Ticks > 720) { IFace_ConsoleCmd("script.vrv.escape.opengame"); Signal("esc2"); s_Step = 6; }
	else if(s_Step == 6 && s_Ticks > 800) { LogState("end"); Signal("shot-x3"); Signal("key2"); s_Step = 7; }
	// The Minigun in flight (weapon 2), as the game started: its pixels are
	// the page's Now.
	else if(s_Step == 7 && s_Ticks > 880) { Signal("shot-x4"); Signal("done"); s_Step = 99; }
}
#endif

} }
