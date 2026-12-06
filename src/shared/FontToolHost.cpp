// The Font Tool's page in the game (T-629): FontToolHost.h, FontTool.h.
#include <ScriptUtils.h>
#include <Windows.h>
#include <algorithm>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <map>
#include <memory>
#include <string>
#include <vector>
#include "FontToolHost.h"
#include "FontTool.h"
#include "FontBundle.h"
#include "EngineCrosshairSharp.h"
#include "EngineFontSwap.h"
#include "GamePrefs.h"
#include "GamePrefsHost.h"
#include "Hitmarker.h"
#include "IFaceText.h"
#include "NativeUiText.h"
#include "PlayNowMenu.h"
#include "ProfilePath.h"
#include "WorkshopBootstrap.h"
#include "VrvLog.h"

namespace vrv { namespace fonttool {
namespace {
namespace fs = std::filesystem;
using namespace vrv::fonts;
const char *const kWINDOW = "|VrvFontTool", *const kPRESS = "vrv.font.press";
const int kROWS = 2 + F_COUNT;                         // Family, Face, the fields
const int kLABEL_W = 150, kVALUE_X = 154, kVALUE_W = 176, kMINUS_X = 334, kPLUS_X = 366;
const int kPREVIEW_X = 404, kPREVIEW_Y = 28, kPREVIEW_W = 416, kPREVIEW_H = 234;
const int kGENERATIONS = 300;                          // preview files kept until the mission's end
const ULONGLONG kAPPLY_MS = 300;                       // a change goes in once the player stops for this long
enum Code { kBACK = 1, kRESET_ROLE = 2, kRESET_ALL = 3, kEVERY = 4, kCOPY = 5, kTHIS = 6, kTAB = 10, kSTEP = 100 };

struct State
{
	bool started = false, made = false, open = false, keys[9] = {};
	bool loaded = false, nowCached = false, dirty = false, pending = false, every = true;
	int role = kTINY, row = 0, generation = 0, k = 0;
	ULONGLONG changedAt = 0;
	Library library;
	Settings draft, inEngine; // what the panel shows, what the engine's fonts hold
	Applied applied;
	std::string status, preview, ownBase[kROLES];
	fs::path fonts;
	std::map<std::string, std::shared_ptr<bitmapfont::Face>> sources;
	std::shared_ptr<bitmapfont::Face> game[kROLES], label;
};
State &S() { static State s; return s; }

std::string Resource(const std::string &name, size_t limit = 16U * 1024U * 1024U)
{
	size_t n = 0;
	if(name.empty() || !DoesFileExist(name.c_str())) return {};
	LoadFile(name.c_str(), nullptr, n); // asks the size: false, the size set
	if(!n || n > limit) return {};
	std::string out(n, '\0');
	if(!LoadFile(name.c_str(), &out[0], n)) return {};
	out.resize(n);
	return out;
}
bool WriteAtomic(const fs::path &path, const std::string &bytes)
{
	std::error_code error;
	fs::create_directories(path.parent_path(), error);
	const fs::path temporary = path.wstring() + L".tmp";
	{
		std::ofstream out(temporary, std::ios::binary | std::ios::trunc);
		if(!out.write(bytes.data(), static_cast<std::streamsize>(bytes.size()))) return false;
	}
	return MoveFileExW(temporary.c_str(), path.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH) != 0;
}
std::string Metrics(const std::string &bytes) { return bytes.size() == bitmapfont::MetricsBytes ? bytes : std::string(bitmapfont::MetricsBytes, '\0'); }
std::string Bm2Of(const std::string &bmf) { return bmf.size() > 4 ? bmf.substr(0, bmf.size() - 4) + ".bm2" : bmf; }
fs::path GameResources()
{
	wchar_t path[MAX_PATH] = L"";
	const DWORD n = GetModuleFileNameW(nullptr, path, MAX_PATH);
	return n && n < MAX_PATH ? fs::path(path).parent_path() / L"bz2r_res" : fs::path();
}

// ---- Faces ----
std::shared_ptr<bitmapfont::Face> Parsed(const std::string &bmf, const std::string &bm2)
{
	auto face = std::make_shared<bitmapfont::Face>();
	if(bmf.empty() || !bitmapfont::Parse(bmf, Metrics(bm2), *face)) return nullptr;
	return face;
}
// A library source: a supplied bundle, the installed stock font (the game's
// own folder, not a mod's copy) or a BZ1 UI resource.
std::shared_ptr<bitmapfont::Face> SourceFace(const Source &source)
{
	State &s = S();
	const std::string key = std::string(1, source.kind) + source.name;
	const auto found = s.sources.find(key);
	if(found != s.sources.end()) return found->second;
	std::shared_ptr<bitmapfont::Face> face;
	if(source.kind == 'P')
	{
		bitmapfont::Bundle bundle;
		if(bitmapfont::Unpack(Resource(source.name), bundle)) face = std::make_shared<bitmapfont::Face>(std::move(bundle.face));
	}
	else if(source.kind == 'S')
	{
		const fs::path root = GameResources();
		std::string relative = source.name;
		std::replace(relative.begin(), relative.end(), '/', '\\');
		if(!root.empty()) face = Parsed(ReadAll(root / relative), ReadAll(root / Bm2Of(relative)));
		if(!face)
		{
			const std::string file = source.name.substr(source.name.rfind('/') + 1);
			face = Parsed(Resource(file), Resource(Bm2Of(file)));
		}
	}
	else if(source.kind == 'R') face = Parsed(Resource(source.name), Resource(Bm2Of(source.name)));
	if(s.sources.size() >= 48) s.sources.clear();
	if(face) s.sources[key] = face;
	return face;
}
// The engine's face for a font base at a scale (CreateFontRedux's files).
std::shared_ptr<bitmapfont::Face> EngineFace(const std::string &base, int role, int k)
{
	const std::string file = base + "_" + std::to_string(Grid(role, k)) + ".bmf";
	return Parsed(Resource(file), Resource(Bm2Of(file)));
}
// The role's face as an edit makes it: null with a reason when it cannot.
std::shared_ptr<bitmapfont::Face> Made(const Edit &e, int role, int k, std::string *why = nullptr)
{
	State &s = S();
	if(Plain(e)) return s.game[role];
	const int index = s.library.Find(e.family);
	if(index < 0) { if(why) *why = "the family is not in the library"; return nullptr; }
	const Family &family = s.library.families[index];
	const std::string face = FaceOf(family, role, e.face);
	const int target = Target(e, role, k);
	int size = 0;
	Source source;
	if(!Pick(family, face, target, size, source)) { if(why) *why = "the face has no sizes"; return nullptr; }
	const auto original = SourceFace(source);
	if(!original) { if(why) *why = "its file " + source.name + " could not be read"; return nullptr; }
	auto out = std::make_shared<bitmapfont::Face>();
	if(!bitmapfont::Transform(*original, MakeEdit(e, k, *original, size, target), *out)) { if(why) *why = "the edit does not fit a native font (smaller size or outline)"; return nullptr; }
	return out;
}
std::string SourceLabel(const Edit &e, int role)
{
	const int index = S().library.Find(e.family);
	if(Plain(e) || index < 0) return "game's own";
	const Family &family = S().library.families[index];
	return family.label + " / " + FaceOf(family, role, e.face);
}

// ---- What the engine uses now ----
std::string EngineText(const std::string &name) { return Resource(name, 1024U * 1024U); }
void CacheNow()
{
	State &s = S();
	if(s.nowCached) return;
	s.nowCached = true;
	s.k = ScaleIndex(RuntimeHudScale());
	for(int r = 0; r < kROLES; ++r)
	{
		const std::string own = ActiveBase([](const std::string &n) { return RestoreFonts(EngineText(n)); }, r);
		s.ownBase[r] = own.empty() ? kROLE_INFO[r].face : own;
		s.game[r] = EngineFace(s.ownBase[r], r, s.k);
	}
	// The labels: the stock Tiny face at this scale.
	const int stock = s.library.Find("stock");
	Source source;
	int size = 0;
	if(stock >= 0 && Pick(s.library.families[stock], "ds", Grid(kTINY, s.k), size, source) && size == Grid(kTINY, s.k)) s.label = SourceFace(source);
	if(!s.label) s.label = EngineFace("ds", kTINY, s.k);
	if(!s.label) s.label = s.game[kTINY];
}

// ---- The Tiny metrics VRV fits its text with ----
void TinyMetrics()
{
	const std::string base = Lower(ActiveBase(EngineText, kTINY));
	if(base.empty() || base == "ds") { uitext::SetTinyAdvances(nullptr); return; }
	std::vector<std::shared_ptr<bitmapfont::Face>> faces(kSCALES);
	const bitmapfont::Face *pointers[kSCALES] = {};
	for(int k = 0; k < kSCALES; ++k) { faces[k] = EngineFace(base, kTINY, k); pointers[k] = faces[k].get(); }
	std::array<unsigned char, 95> advances{};
	if(Advances(pointers, advances)) { uitext::SetTinyAdvances(&advances); VrvLog("Fonts: VRV's text fitted to the Tiny font %s", base.c_str()); }
	else uitext::SetTinyAdvances(nullptr);
}

// ---- The panel's choice ----
bool LoadLibrary()
{
	State &s = S();
	if(s.loaded) return true;
	const std::string text = Resource("vrv_fonts.list");
	if(!ParseLibrary(text, s.library)) { s.status = "The font library (vrv_fonts.list) is missing or damaged: only the game's own fonts."; return false; }
	s.loaded = true;
	s.draft = DraftOf(std::string(), s.applied.made, s.library);
	return true;
}
void Changed() { S().dirty = S().pending = true; S().changedAt = GetTickCount64(); }

// ---- The panel's rows ----
struct Row { std::string label, value, help; };
std::string Signed(int v) { return v > 0 ? "+" + std::to_string(v) : std::to_string(v); }
std::vector<Row> Rows()
{
	State &s = S();
	const Edit &e = s.draft.roles[s.role];
	std::vector<Row> rows;
	const int index = s.library.Find(e.family);
	std::string family = "Game's own (no change)";
	if(!Plain(e) && index >= 0) family = s.library.families[index].label;
	rows.push_back({ s.every ? "Font family (all roles)" : "Font family (" + std::string(kROLE_INFO[s.role].label) + ")", family,
		std::string(s.every ? "The font for all text at once" : "The font for " + std::string(kROLE_INFO[s.role].label) + " text only (Family: all goes back)") +
		": the game's own, Stock game, BZ1 UI or one of " + std::to_string(s.library.families.size() > 2 ? s.library.families.size() - 2 : 0) + " supplied families." });
	std::string face = "-";
	if(!Plain(e) && index >= 0)
	{
		const Family &f = s.library.families[index];
		const std::string name = FaceOf(f, s.role, e.face);
		const auto &sizes = f.faces.at(name);
		face = name + "  (" + std::to_string(sizes.begin()->first) + ".." + std::to_string(sizes.rbegin()->first) + " px, " + std::to_string(f.faces.size()) + " faces)";
	}
	rows.push_back({ "Face", face, "The family's face for this role: the game's own role face (bgmm, Tiny ds) first; a size missing is drawn from the next larger." });
	for(int f = 0; f < F_COUNT; ++f)
	{
		const int v = NumberOf(e, f);
		std::string value = Signed(v);
		if(f == F_SHARP || f == F_SHADOW) value = v ? "On" : "Off";
		else if(f == F_BRIGHT || f == F_CONTRAST || f == F_STROKE) value = std::to_string(v);
		if(Plain(e)) value += "  (pick a family)";
		rows.push_back({ kFIELDS[f].label, value, kFIELDS[f].help });
	}
	return rows;
}
std::string FitTo(const std::string &text, int units) { return iface::Fit(uitext::Fit(text, units)); }
void Refresh()
{
	State &s = S();
	if(!s.made) return;
	const auto rows = Rows();
	for(int i = 0; i < kROWS; ++i)
	{
		const std::string label = i < static_cast<int>(rows.size()) ? (s.row == i ? "> " : "  ") + rows[i].label : "";
		IFace_SetString(("vrv.font.label" + std::to_string(i)).c_str(), FitTo(label, kLABEL_W).c_str());
		IFace_SetString(("vrv.font.value" + std::to_string(i)).c_str(), FitTo(i < static_cast<int>(rows.size()) ? rows[i].value : "", kVALUE_W).c_str());
	}
	const std::string help = s.row >= 0 && s.row < static_cast<int>(rows.size()) ? rows[s.row].help : "";
	const auto lines = gameprefs::HelpLines(help, 100);
	for(int n = 0; n < 2; ++n) IFace_SetString(("vrv.font.help" + std::to_string(n)).c_str(), n < static_cast<int>(lines.size()) ? FitTo(lines[n], hudtune::kPANEL_W).c_str() : "");
	std::string defaults = "Default: the game's own font. Every change is in use at once, no Restart. Face and the numbers below: this role.";
	if(s.row >= 2 && s.row - 2 < F_COUNT)
	{
		const Field &f = kFIELDS[s.row - 2];
		defaults = "Default: " + (f.high == 1 && f.low == 0 ? std::string(f.def ? "On" : "Off") : std::to_string(f.def)) + " (" + std::to_string(f.low) + ".." + std::to_string(f.high) + "). This role only; Copy to every role gives it to all. In use at once.";
	}
	IFace_SetString("vrv.font.defaults", FitTo(defaults, hudtune::kPANEL_W).c_str());
	char scale[32];
	snprintf(scale, sizeof(scale), "%.1f", ScaleOf(s.k));
	IFace_SetString("vrv.font.header", FitTo(std::string("Role: ") + kROLE_INFO[s.role].label + " (" + kROLE_INFO[s.role].name + ")   Now: " + SourceLabel(s.inEngine.roles[s.role], s.role), 400).c_str());
	IFace_SetString("vrv.font.pheader", FitTo(std::string("Preview at UI scale ") + scale + ", pixel for pixel: this role, then the others", kPREVIEW_W).c_str());
	std::string detail = InUseText(s.applied);
	if(!s.pending && s.draft != s.applied.made) detail = "This choice is not in use (see below).  " + detail;
	IFace_SetString("vrv.font.detail", FitTo(detail, hudtune::kPANEL_W).c_str());
	IFace_SetString("vrv.font.status", FitTo(s.status, hudtune::kPANEL_W).c_str());
}

// ---- The preview: the faces themselves, drawn at the HUD scale ----
void HidePreview() { if(!S().preview.empty()) IFace_Deactivate(S().preview.c_str()); }
void RenderPreview()
{
	State &s = S();
	s.dirty = false;
	if(s.generation >= kGENERATIONS) { s.status = "Preview paused: too many previews this mission (the fonts still change)."; return; }
	const float hud = RuntimeHudScale() > 0 ? RuntimeHudScale() : 1.0f;
	Canvas c;
	c.w = (std::min)(2048, static_cast<int>(std::lround(kPREVIEW_W * hud)));
	c.h = (std::min)(1024, static_cast<int>(std::lround(kPREVIEW_H * hud)));
	c.rgba.assign(static_cast<size_t>(c.w) * c.h * 4, 0);
	for(size_t i = 0; i < c.rgba.size(); i += 4) { c.rgba[i] = 20; c.rgba[i + 1] = 16; c.rgba[i + 2] = 6; c.rgba[i + 3] = 230; }
	const unsigned char grey[3] = { 170, 170, 160 }, gold[3] = { 255, 214, 90 }, white[3] = { 235, 235, 225 }, red[3] = { 255, 96, 64 };
	const int pad = static_cast<int>(std::lround(4 * hud)), column = static_cast<int>(std::lround(56 * hud));
	int y = pad;
	const auto line = [&](const char *name, const std::shared_ptr<bitmapfont::Face> &face, const std::string &text, const unsigned char *rgb, const std::string &fail) {
		const int height = (std::max)(face ? face->height : 0, s.label ? s.label->height : 0);
		if(s.label) DrawText(c, *s.label, name, pad, y + (height - s.label->height), grey);
		if(face) DrawText(c, *face, text, column, y, rgb);
		else if(s.label) DrawText(c, *s.label, "(" + fail + ")", column, y + (height - s.label->height), red);
		y += height + pad;
	};
	const int r = s.role;
	std::string why;
	const auto chosen = Made(s.draft.roles[r], r, s.k, &why);
	line(kROLE_INFO[r].label, chosen, kROLE_INFO[r].sample, gold, why);
	line("", chosen, "AaBbCcDdEeFf 0123456789 !?%:/()[]", gold, why);
	if(y - pad / 2 < c.h)
		for(int x = pad; x < c.w - pad; ++x) { unsigned char *p = &c.rgba[(static_cast<size_t>(y - pad / 2) * c.w + x) * 4]; p[0] = p[1] = p[2] = 90; p[3] = 255; }
	for(int o = 0; o < kROLES; ++o)
	{
		if(o == r || y >= c.h) continue;
		std::string fail;
		line(kROLE_INFO[o].label, Made(s.draft.roles[o], o, s.k, &fail), kROLE_INFO[o].sample, white, fail);
	}
	const int g = ++s.generation;
	const std::string texture = "vrv_fontprev" + std::to_string(g) + ".dds", cfg = "vrv_fontprev" + std::to_string(g) + ".cfg", window = "VrvFontPreview" + std::to_string(g);
	// The window centred like the panel, moved onto the panel's preview area.
	const int dx = kPREVIEW_X + kPREVIEW_W / 2 - hudtune::kPANEL_W / 2, dy = kPREVIEW_Y + kPREVIEW_H / 2 - hudtune::kPANEL_H / 2;
	char text[640];
	snprintf(text, sizeof(text),
		"CreateControl(\"%s\", \"WINDOW\") { Geometry(\"HCENTRE\", \"VCENTRE\"); Position(%d, %d); Size(%d, %d); Style(\"TRANSPARENT\", \"INERT\");\r\n"
		"\tCreateControl(\"Picture\", \"STATIC\") { Position(0, 0); Size(%d, %d); Style(\"INERT\"); ColorGroup(\"GROUPICON\"); Image(\"%s\", 0, 0, %d, %d); }\r\n}\r\n",
		window.c_str(), dx, dy, kPREVIEW_W, kPREVIEW_H, kPREVIEW_W, kPREVIEW_H, texture.c_str(), c.w, c.h);
	const std::string old = s.preview;
	if(!MountFontToolFiles({ { texture, hitmarker::Dds(c.w, c.h, c.rgba) }, { cfg, text } }, cfg, g)) { s.status = "The preview could not be shown (VRV.log)."; return; }
	if(!old.empty()) IFace_Deactivate(old.c_str());
	s.preview = "|" + window;
	if(s.open) IFace_Activate(s.preview.c_str());
	else IFace_Deactivate(s.preview.c_str());
}

// ---- The fonts of the running mission (EngineFontSwap.h) ----
void TinyMetricsNow()
{
	State &s = S();
	const Edit &e = s.inEngine.roles[kTINY];
	if(Plain(e) && Lower(s.ownBase[kTINY]) == "ds") { uitext::SetTinyAdvances(nullptr); return; }
	std::vector<std::shared_ptr<bitmapfont::Face>> faces(kSCALES);
	const bitmapfont::Face *pointers[kSCALES] = {};
	for(int k = 0; k < kSCALES; ++k) { faces[k] = Plain(e) ? EngineFace(s.ownBase[kTINY], kTINY, k) : Made(e, kTINY, k); pointers[k] = faces[k].get(); }
	std::array<unsigned char, 95> advances{};
	uitext::SetTinyAdvances(Advances(pointers, advances) ? &advances : nullptr);
}
// Both of the engine's fonts for the role read the files the role now has.
bool LoadRole(unsigned char *image, int r, const Edit &e)
{
	State &s = S();
	int loaded = 0;
	bool all = true;
	for(int tree = 0; tree < fontswap::Trees; ++tree)
	{
		unsigned char *const font = fontswap::Find(image, tree, fontswap::HashOf(kROLE_INFO[r].name));
		if(!font) continue;
		const std::string was = fontswap::FileOf(font);
		const std::string file = FileToLoad(r, ScaleOfFile(was, r, s.k), e, s.ownBase[r]);
		if(!DoesFileExist(file.c_str())) { VrvLog("Fonts: %s is not in the stream, %s keeps %s", file.c_str(), kROLE_INFO[r].name, was.c_str()); all = false; continue; }
		if(fontswap::Reload(image, font, file.c_str())) { ++loaded; continue; }
		VrvLog("Fonts: %s did not load, %s back on %s", file.c_str(), kROLE_INFO[r].name, was.c_str());
		fontswap::Reload(image, font, was.c_str());
		all = false;
	}
	return all && loaded > 0;
}
// The engine keeps a separate bgmm_16 object for the red target names and the
// target list. It is not one of the five roles, so LoadRole never reaches it:
// point it at the Small role's file at the same grid. Reset all loads the
// game's own bgmm_16 back.
bool LoadBgmm16(unsigned char *image, const Edit &smallRole)
{
	State &s = S();
	const std::string own = s.ownBase[kSMALL].empty() ? kROLE_INFO[kSMALL].face : s.ownBase[kSMALL];
	int loaded = 0;
	for(int tree = 0; tree < fontswap::Trees; ++tree)
	{
		unsigned char *const font = fontswap::Find(image, tree, fontswap::Bgmm16Hash);
		if(!font) continue;
		const std::string was = fontswap::FileOf(font);
		const int k = ScaleOfFile(was, kSMALL, s.k);
		const std::string file = FileToLoad(kSMALL, k, smallRole, own);
		if(file == was) { ++loaded; continue; }
		if(!DoesFileExist(file.c_str())) { VrvLog("Fonts: %s is not in the stream, bgmm_16 keeps %s", file.c_str(), was.c_str()); continue; }
		if(fontswap::Reload(image, font, file.c_str())) { VrvLog("Fonts: bgmm_16 -> %s", file.c_str()); ++loaded; continue; }
		VrvLog("Fonts: %s did not load, bgmm_16 back on %s", file.c_str(), was.c_str());
		fontswap::Reload(image, font, was.c_str());
	}
	if(!loaded) VrvLog("Fonts: bgmm_16 is not in the engine's font trees");
	return loaded > 0;
}
// VRVFONTSAFE, the Font Tool's own name: the same Tiny face, so a page made
// by an older version follows the family too. It has an object in both trees.
bool LoadSafe(unsigned char *image)
{
	const std::string file = std::string(kSAFE_FILE) + ".bmf";
	if(!DoesFileExist(file.c_str())) { VrvLog("Fonts: %s is not in the stream; VRV's panels keep their font", file.c_str()); return false; }
	int loaded = 0;
	bool all = true;
	for(int tree = 0; tree < fontswap::Trees; ++tree)
	{
		unsigned char *const font = fontswap::Find(image, tree, fontswap::SafeHash);
		if(!font) continue;
		const std::string was = fontswap::FileOf(font);
		if(fontswap::Reload(image, font, file.c_str())) { ++loaded; continue; }
		VrvLog("Fonts: %s did not load, VRV panels back on %s", file.c_str(), was.c_str());
		fontswap::Reload(image, font, was.c_str());
		all = false;
	}
	if(!loaded) VrvLog("Fonts: %s is not in the engine's font trees", kSAFE_FONT);
	return all && loaded > 0;
}
std::string LoadChanged()
{
	State &s = S();
	unsigned char *const image = fontswap::Image();
	std::string later;
	bool tiny = false;
	for(int r = 0; r < kROLES; ++r)
	{
		const Edit &e = s.applied.made.roles[r];
		if(s.inEngine.roles[r] == e) continue;
		if(image && LoadRole(image, r, e)) { s.inEngine.roles[r] = e; tiny = tiny || r == kTINY; }
		else later += std::string(later.empty() ? "" : ", ") + kROLE_INFO[r].label;
	}
	if(image && !LoadBgmm16(image, s.applied.made.roles[kSMALL])) later += std::string(later.empty() ? "" : ", ") + "target names";
	if(tiny) TinyMetricsNow();
	if(image && s.applied.roles.safe && !LoadSafe(image)) later += std::string(later.empty() ? "" : ", ") + "VRV panels";
	vrv::crosshairsharp::adapter.InvalidateCache();
	return later;
}

// ---- Apply: the files for every later mission, then the running one ----
void Apply(bool running = true)
{
	State &s = S();
	const ULONGLONG started = GetTickCount64();
	std::map<std::string, std::string> files;
	Applied a;
	for(int r = 0; r < kROLES; ++r)
	{
		const Edit &e = s.draft.roles[r];
		if(Plain(e)) continue;
		for(int k = 0; k < kSCALES; ++k)
		{
			std::string why, bmf, bm2;
			const auto face = Made(e, r, k, &why);
			if(!face || !bitmapfont::Serialize(*face, bmf, bm2))
			{
				s.status = std::string(kROLE_INFO[r].label) + " at UI scale " + std::to_string(ScaleOf(k)).substr(0, 3) + ": " + (why.empty() ? "not a native font" : why) + ". Nothing changed.";
				return;
			}
			files[FileName(r, k, false)] = bmf;
			files[FileName(r, k, true)] = bm2;
		}
		a.roles.on[r] = true;
		a.labels[r] = SourceLabel(e, r);
		a.made.roles[r] = e;
	}
	if(a.roles.Any())
	{
		// VRV's own pages read the chosen Tiny face too: the old safe name is
		// that face at this HUD scale, for pages made before OwnFont returned
		// TINY. A custom Tiny's file is already made above; the game's own is
		// serialized from the face read at this mission's start.
		const int scale = ScaleIndex(RuntimeHudScale());
		std::string bmf, bm2;
		const auto file = files.find(FileName(kTINY, scale, false));
		const auto metrics = files.find(FileName(kTINY, scale, true));
		if(file != files.end() && metrics != files.end()) { bmf = file->second; bm2 = metrics->second; }
		else if(s.game[kTINY]) bitmapfont::Serialize(*s.game[kTINY], bmf, bm2);
		if(bmf.empty() || bm2.empty())
		{
			// No engine face cached yet: the stock Tiny face is the fallback.
			const int stock = s.library.Find("stock");
			Source source;
			int size = 0;
			const int target = Grid(kTINY, scale);
			bmf.clear(); bm2.clear();
			const auto face = stock >= 0 && Pick(s.library.families[stock], "ds", target, size, source) && size == target ? SourceFace(source) : nullptr;
			if(face) bitmapfont::Serialize(*face, bmf, bm2);
		}
		if(!bmf.empty() && !bm2.empty()) { files[std::string(kSAFE_FILE) + ".bmf"] = bmf; files[std::string(kSAFE_FILE) + ".bm2"] = bm2; a.roles.safe = true; }
	}
	std::map<std::string, size_t> sizes;
	for(const auto &file : files)
	{
		if(!WriteAtomic(s.fonts / file.first, file.second))
		{
			s.status = "Could not write " + file.first + " (is the game's folder read-only?). The fonts applied before stay.";
			VrvLog("Fonts: could not write %s", file.first.c_str());
			// The manifest's sizes no longer match: those roles drop out (ReadApplied).
			s.applied = ReadApplied(s.fonts);
			gameprefs::Refresh();
			return;
		}
		sizes[file.first] = file.second.size();
	}
	// A start of the game mounted these names in vrv_map_ready, and a name opens the copy
	// mounted first (PlayNowMenu.h): that copy takes the new font too, or Restart shows the old one.
	playnow::RefreshSessions(files);
	if(!WriteAtomic(s.fonts / kMANIFEST, AppliedText(a, sizes))) { s.status = "Could not write the fonts' list; nothing changes."; return; }
	s.applied = ReadApplied(s.fonts);
	gameprefs::Refresh(); // Runtime\Colours: the role lines where the engine has the files
	const ULONGLONG written = GetTickCount64();
	const std::string later = running ? LoadChanged() : std::string();
	std::string said;
	for(int r = 0; r < kROLES; ++r) if(s.applied.roles.on[r]) said += std::string(said.empty() ? "" : ", ") + kROLE_INFO[r].label;
	s.status = later.empty() ? "In use now: no Restart needed." : later + " will show from the next mission (or Restart); the rest is in use now.";
	VrvLog("Fonts: applied %s (%u files, %llu ms), loaded in %llu ms%s%s", said.empty() ? "none" : said.c_str(), static_cast<unsigned>(files.size()), written - started, GetTickCount64() - written, later.empty() ? "" : ", next mission: ", later.c_str());
}

// ---- Actions ----
void Step(int row, int direction)
{
	State &s = S();
	if(row < 0 || row >= kROWS) return;
	s.row = row;
	Edit &e = s.draft.roles[s.role];
	if(row == 0)
	{
		const int count = static_cast<int>(s.library.families.size());
		int index = Plain(e) ? -1 : s.library.Find(e.family);
		index = (index + 1 + direction + count + 1) % (count + 1) - 1;
		const std::string id = index < 0 ? std::string() : s.library.families[index].id;
		if(s.every) SetFamily(s.draft, id);
		else SetFamily(e, id);
	}
	else if(Plain(e) || s.library.Find(e.family) < 0) { s.status = "Pick a font family first (the first row)."; return; }
	else if(row == 1)
	{
		const Family &f = s.library.families[s.library.Find(e.family)];
		std::vector<std::string> faces;
		for(const auto &face : f.faces) faces.push_back(face.first);
		const auto at = std::find(faces.begin(), faces.end(), FaceOf(f, s.role, e.face));
		const int count = static_cast<int>(faces.size()), index = at == faces.end() ? 0 : static_cast<int>(at - faces.begin());
		e.face = faces[(index + count + direction) % count];
	}
	else
	{
		const int f = row - 2;
		const int v = NumberOf(e, f);
		SetNumber(e, f, kFIELDS[f].high == 1 && kFIELDS[f].low == 0 ? !v : v + direction * kFIELDS[f].step);
	}
	s.status = (row == 0 && s.every ? std::string("Every role: ") + (Plain(e) ? "game's own" : s.library.families[s.library.Find(e.family)].label) : std::string(kROLE_INFO[s.role].label) + ": " + SourceLabel(e, s.role)) + ".";
	Changed();
}
void Pressed(int code)
{
	State &s = S();
	if(code == kBACK) { Hide(); gameprefs::Show(1); return; }
	if(code == kRESET_ROLE) { s.draft.roles[s.role] = Edit(); s.status = std::string(kROLE_INFO[s.role].label) + ": the game's own font."; Changed(); }
	else if(code == kRESET_ALL) { s.draft = Settings(); s.status = "Every role: the game's own font."; Changed(); }
	else if(code == kEVERY || code == kTHIS)
	{
		s.every = code == kEVERY;
		IFace_SetInteger("vrv.font.every", s.every ? 1 : 0);
		s.status = s.every ? "The family row now sets every role." : std::string("The family row now sets ") + kROLE_INFO[s.role].label + " only (the tabs pick the role).";
	}
	else if(code == kCOPY)
	{
		const Edit from = s.draft.roles[s.role];
		for(int r = 0; r < kROLES; ++r) if(r != s.role) { s.draft.roles[r] = from; s.draft.roles[r].face = from.face == kROLE_INFO[s.role].face ? std::string() : from.face; }
		s.status = std::string("Every role now has ") + kROLE_INFO[s.role].label + "'s font and settings (each its own face).";
		Changed();
	}
	else if(code >= kTAB && code < kTAB + kROLES) { s.role = code - kTAB; s.row = 0; s.dirty = true; s.changedAt = 0; }
	else if(code >= kSTEP && code < kSTEP + kROWS * 2) Step((code - kSTEP) / 2, code % 2 ? 1 : -1);
	Refresh();
}
std::vector<hudtune::Box> Buttons()
{
	std::vector<hudtune::Box> out;
	for(int i = 0; i < kROWS; ++i)
	{
		const int y = gameprefs::kEDITOR_TOP + i * gameprefs::kEDITOR_PITCH;
		out.push_back({ kMINUS_X, y, 28, hudtune::kBUTTON_H, kSTEP + i * 2 });
		out.push_back({ kPLUS_X, y, 28, hudtune::kBUTTON_H, kSTEP + i * 2 + 1 });
	}
	out.push_back({ 0, hudtune::kSLOT_Y, 150, hudtune::kBUTTON_H, kRESET_ROLE });
	out.push_back({ 154, hudtune::kSLOT_Y, 150, hudtune::kBUTTON_H, kRESET_ALL });
	out.push_back({ 308, hudtune::kSLOT_Y, 98, hudtune::kBUTTON_H, kEVERY });
	out.push_back({ 410, hudtune::kSLOT_Y, 98, hudtune::kBUTTON_H, kTHIS });
	out.push_back({ 512, hudtune::kSLOT_Y, 200, hudtune::kBUTTON_H, kCOPY });
	for(int r = 0; r < kROLES; ++r) out.push_back({ r * 94, hudtune::kTAB_Y, 92, hudtune::kBUTTON_H, kTAB + r });
	out.push_back({ hudtune::kCLOSE_X, hudtune::kCLOSE_Y, hudtune::kCLOSE_W, hudtune::kBUTTON_H, kBACK });
	return out;
}
std::string Command(int code) { return "Cmd(\"vrv.font.press " + std::to_string(code) + "\");"; }
} // namespace

const char *OwnFont()
{
	return "TINY";
}

namespace {
fs::path RaceFontPath(int race)
{
	const std::wstring profile = vrv::profile::Folder();
	if(profile.empty() || race < 0 || race >= gameprefs::kRACE_COUNT) return {};
	return fs::path(profile) / (L"VRV-race-" + std::to_wstring(race) + L"-fonts.txt");
}
bool LoadRaceSettings(int race, bool on, Settings &out)
{
	out = Settings();
	const std::wstring profile = vrv::profile::Folder();
	if(profile.empty()) return false;
	if(on)
	{
		const fs::path rp = RaceFontPath(race);
		if(!rp.empty() && ParseSettings(ReadAll(rp), out)) return true;
	}
	if(ParseSettings(ReadAll(fs::path(profile) / L"VRV-fonts.txt"), out)) return true;
	out = S().applied.made;
	return false;
}
}

std::string RaceFontSummary(int race, bool on)
{
	Settings settings;
	const bool hasFile = LoadRaceSettings(race, on, settings);
	const std::string tinyFam = settings.roles[kTINY].family;
	const std::string smallFam = settings.roles[kSMALL].family;
	const std::string active = !tinyFam.empty() ? tinyFam : smallFam;
	std::string label = active.empty() ? "Stock" : active;
	if(!active.empty())
	{
		State &s = S();
		LoadLibrary();
		const int idx = s.library.Find(active);
		if(idx >= 0) label = s.library.families[idx].label;
	}
	if(on && hasFile) return label + " (race)";
	return label + " (base)";
}

bool CopyCurrentFontsToRace(int race)
{
	const fs::path dst = RaceFontPath(race);
	if(dst.empty()) return false;
	Settings current;
	const std::wstring profile = vrv::profile::Folder();
	if(!profile.empty() && !ParseSettings(ReadAll(fs::path(profile) / L"VRV-fonts.txt"), current))
		current = S().applied.made;
	return WriteAtomic(dst, SettingsText(current));
}

void ApplyRaceFonts(int race, bool on)
{
	State &s = S();
	if(!s.started) return;
	Settings target;
	LoadRaceSettings(race, on, target);
	if(target == s.applied.made) return;
	LoadLibrary();
	const Settings savedDraft = s.draft;
	s.draft = target;
	Apply(true);
	s.draft = savedDraft;
}

bool RenderRaceFontPreview(int race, bool on, const char *raceName,
	uint8_t fgR, uint8_t fgG, uint8_t fgB, uint8_t bgR, uint8_t bgG, uint8_t bgB,
	std::string &outDdsBytes)
{
	outDdsBytes.clear();
	State &s = S();
	LoadLibrary();
	Settings settings;
	LoadRaceSettings(race, on, settings);
	const int kW = 202, kH = 40;
	Canvas c;
	c.w = kW; c.h = kH;
	c.rgba.assign(static_cast<size_t>(kW) * kH * 4, 0);
	for(int y = 0; y < kH; ++y)
		for(int x = 0; x < kW; ++x)
		{
			const bool border = x == 0 || y == 0 || x == kW - 1 || y == kH - 1;
			unsigned char *p = &c.rgba[(static_cast<size_t>(y) * kW + x) * 4];
			p[0] = border ? fgR : bgR; p[1] = border ? fgG : bgG; p[2] = border ? fgB : bgB; p[3] = 255;
		}
	const unsigned char fg[3] = { fgR, fgG, fgB };
	const unsigned char dim[3] = { static_cast<unsigned char>((fgR * 3 + bgR) / 4), static_cast<unsigned char>((fgG * 3 + bgG) / 4), static_cast<unsigned char>((fgB * 3 + bgB) / 4) };
	const int scale = ScaleIndex(RuntimeHudScale());
	auto smallFace = Made(settings.roles[kSMALL], kSMALL, scale);
	auto tinyFace = Made(settings.roles[kTINY], kTINY, scale);
	if(!smallFace) smallFace = s.game[kSMALL] ? s.game[kSMALL] : s.label;
	if(!tinyFace) tinyFace = s.game[kTINY] ? s.game[kTINY] : s.label;
	const std::string line1 = std::string(raceName ? raceName : "Race") + "  100%  F1 Tanks";
	const std::string line2 = RaceFontSummary(race, on);
	if(smallFace) DrawText(c, *smallFace, line1, 6, 4, fg);
	if(tinyFace) DrawText(c, *tinyFace, line2, 6, 22, dim);
	outDdsBytes = hitmarker::Dds(c.w, c.h, c.rgba);
	return !outDdsBytes.empty();
}

std::string PanelConfig()
{
	using namespace gameprefs;
	const char *font = OwnFont();
	std::string out = "// VRV: the Font Tool (T-629), made by the mission DLL from src\\shared\\FontToolHost.cpp.\r\nConfigureVarSys(){CreateInteger(\"vrv.font.press\",0);CreateInteger(\"vrv.font.every\",1);"
		"CreateString(\"vrv.font.status\",\"\");CreateString(\"vrv.font.detail\",\"\");CreateString(\"vrv.font.header\",\"\");CreateString(\"vrv.font.pheader\",\"\");";
	for(int i = 0; i < kROWS; ++i) out += "CreateString(\"vrv.font.label" + std::to_string(i) + "\",\"\");CreateString(\"vrv.font.value" + std::to_string(i) + "\",\"\");";
	out += HelpVars("vrv.font");
	out += "}\r\n" + PanelWindow("VrvFontTool", "VRV Font Tool");
	const char *const plain = "Style(\"TRANSPARENT\");";
	out += StaticCfg("Header", 0, 8, 400, 13, "%s", "vrv.font.header", "LEFT", plain, font);
	out += StaticCfg("PreviewHeader", kPREVIEW_X, 8, kPREVIEW_W, 13, "%s", "vrv.font.pheader", "LEFT", plain, font);
	for(int i = 0; i < kROWS; ++i)
	{
		const int y = kEDITOR_TOP + i * kEDITOR_PITCH;
		const auto n = std::to_string(i);
		out += StaticCfg("Label" + n, 0, y, kLABEL_W, 13, "%s", ("vrv.font.label" + n).c_str(), "LEFT", plain, font);
		out += StaticCfg("Value" + n, kVALUE_X, y, kVALUE_W, 13, "%s", ("vrv.font.value" + n).c_str(), "LEFT", plain, font);
		out += ButtonCfg("Minus" + n, kMINUS_X, y, 28, "-", Command(kSTEP + i * 2), 0, nullptr, font);
		out += ButtonCfg("Plus" + n, kPLUS_X, y, 28, "+", Command(kSTEP + i * 2 + 1), 0, nullptr, font);
	}
	out += StaticCfg("Detail", 0, 280, hudtune::kPANEL_W, 13, "%s", "vrv.font.detail", "LEFT", plain, font);
	for(int n = 0; n < 2; ++n) out += StaticCfg("Help" + std::to_string(n), 0, hudtune::kHELP_Y + n * hudtune::kLINE, hudtune::kPANEL_W, 12, "%s", ("vrv.font.help" + std::to_string(n)).c_str(), "LEFT", plain, font);
	out += StaticCfg("Defaults", 0, hudtune::kDEFAULT_Y, hudtune::kPANEL_W, 12, "%s", "vrv.font.defaults", "LEFT", plain, font);
	out += StaticCfg("Status", 0, hudtune::kSTATUS_Y, hudtune::kPANEL_W, 13, "%s", "vrv.font.status", "LEFT", plain, font);
	out += StaticCfg("Keys", 0, hudtune::kNOTE_Y, hudtune::kPANEL_W, 13, "Click a row for help. Arrows select/edit; PgUp/PgDn change role; Ctrl+. closes.", nullptr, "LEFT", plain, font);
	out += ButtonCfg("ResetRole", 0, hudtune::kSLOT_Y, 150, "Reset role", Command(kRESET_ROLE), 0, nullptr, font);
	out += ButtonCfg("ResetAll", 154, hudtune::kSLOT_Y, 150, "Reset all", Command(kRESET_ALL), 0, nullptr, font);
	out += ButtonCfg("FamilyEvery", 308, hudtune::kSLOT_Y, 98, "Family: all", Command(kEVERY), 1, "vrv.font.every", font);
	out += ButtonCfg("FamilyOne", 410, hudtune::kSLOT_Y, 98, "Family: one", Command(kTHIS), 0, "vrv.font.every", font);
	out += ButtonCfg("Copy", 512, hudtune::kSLOT_Y, 200, "Copy to every role", Command(kCOPY), 0, nullptr, font);
	for(int r = 0; r < kROLES; ++r) out += ButtonCfg("Role" + std::to_string(r), r * 94, hudtune::kTAB_Y, 92, kROLE_INFO[r].label, Command(kTAB + r), 0, nullptr, font);
	out += ButtonCfg("Close", hudtune::kCLOSE_X, hudtune::kCLOSE_Y, hudtune::kCLOSE_W, "Back", Command(kBACK), 0, nullptr, font);
	return out + "}\r\n";
}

void Begin()
{
	if(GetCurWorld() != 0) return;
	State &s = S();
	s = State();
	const auto profile = vrv::profile::Folder();
	if(profile.empty()) return;
	s.started = true;
	s.fonts = fs::path(profile) / L"Runtime" / gameprefs::kCOLOUR_FOLDER / kFOLDER;
	s.applied = ReadApplied(s.fonts);
	s.inEngine = s.applied.made;
	// The five roles come from the ini lines at mission INIT; bgmm_16 has no
	// line, so it starts stock in every mission and is pointed here.
	if(unsigned char *image = fontswap::Image()) { LoadBgmm16(image, s.applied.made.roles[kSMALL]); vrv::crosshairsharp::adapter.InvalidateCache(); }
	s.status = "Pick a font family: all text changes at once. The tabs below tune one role.";
	TinyMetrics();
}
void Release()
{
	if(GetCurWorld() != 0) return;
	if(S().started)
	{
		if(S().pending) Apply(false); // the next mission has it; this one is ending
		Hide();
	}
	S() = State();
}
void Open()
{
	State &s = S();
	if(!s.started) return;
	if(!s.made)
	{
		if(!DoesFileExist("vrv_fonttool.cfg")) return;
		IFace_Exec("vrv_fonttool.cfg");
		s.made = true;
		IFace_Deactivate(kWINDOW);
	}
	LoadLibrary();
	CacheNow();
	IFace_Deactivate("|VrvGamePrefs");
	IFace_Deactivate("|VrvHudTuner");
	s.open = true;
	for(bool &held : s.keys) held = true;
	IFace_SetInteger(kPRESS, 0);
	IFace_SetInteger("vrv.font.every", s.every ? 1 : 0);
	IFace_Activate(kWINDOW);
	if(!s.preview.empty() && !s.dirty) IFace_Activate(s.preview.c_str());
	else { s.dirty = true; s.changedAt = 0; }
	Refresh();
}
bool Shown() { return S().made && S().open && IFace_IsActive(kWINDOW + 1); }
void Hide()
{
	if(S().made) IFace_Deactivate(kWINDOW);
	HidePreview();
	S().open = false;
}
void Update()
{
	State &s = S();
	if(!s.started || GetCurWorld() != 0) return;
	if(s.pending && GetTickCount64() - s.changedAt >= kAPPLY_MS) { s.pending = false; Apply(); Refresh(); }
	if(!Shown()) return;
	const int code = IFace_GetInteger(kPRESS);
	if(code) { IFace_SetInteger(kPRESS, 0); Pressed(code); }
	// A change redraws the preview once the player stops for a moment.
	if(s.dirty && GetTickCount64() - s.changedAt >= 250) { RenderPreview(); Refresh(); }
}
void Keyboard(const hudtune::Keys &k)
{
	State &s = S();
	const bool down[] = { k.up, k.down, k.left, k.right, k.enter, k.pageUp, k.pageDown, k.back, k.toggle };
	for(int i = 0; i < 9; ++i)
	{
		if(down[i] && !s.keys[i])
		{
			if(i < 2) s.row = (s.row + kROWS + (i ? 1 : -1)) % kROWS;
			else if(i < 5) { Step(s.row, i == 2 ? -1 : 1); }
			else if(i < 7) { s.role = (s.role + kROLES + (i == 5 ? -1 : 1)) % kROLES; s.row = 0; s.dirty = true; s.changedAt = 0; }
			else { Hide(); s.keys[i] = down[i]; return; }
			Refresh();
		}
		s.keys[i] = down[i];
	}
}
void Click(int x, int y, int width, int height)
{
	if(width <= 0 || height <= 0) return;
	const float scale = RuntimeHudScale();
	if(!(scale > 0)) return;
	float xx = 0, yy = 0;
	hudtune::ToPanel(x, y, width, height, scale, false, xx, yy);
	for(const auto &b : Buttons())
		if(xx >= b.x && xx < b.x + b.w && yy >= b.y && yy < b.y + b.h) { Pressed(b.code); return; }
	const int row = gameprefs::EditorRowAt(yy, kROWS);
	if(xx >= 0 && xx < kMINUS_X && row >= 0) { S().row = row; Refresh(); }
}
} }
