#pragma once
// VRV Font Tool (T-629): the player's fonts for the game's five interface
// roles. The library (mod\Data\Fonts, tools\New-FontLibrary.py) holds the
// supplied bitmap families as VFZ1 bundles and names the installed stock and
// BZ1 UI fonts. A role's edit (family, face, size, spacing, offsets, stroke,
// brightness, contrast, sharpness, shadow) is made into nine native BMF/BM2
// files, one a UI scale, under the profile's Runtime\Colours\Fonts. The HUD
// colour projection (GamePrefs.h ProjectColours) then points the role's
// CreateFontRedux line at them: the engine makes its fonts again at each
// mission's INIT, so the fonts change from the next mission (Restart too).
//
// A line naming VRV's files is written only where those files resolve (the
// caller's predicate): an unknown font file leaves the role unregistered and
// the first control using it aborts the game (fontsys.cpp, T-632).
#include "BitmapFont.h"
#include <algorithm>
#include <array>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <functional>
#include <iterator>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <vector>

namespace vrv { namespace fonts {
namespace fs = std::filesystem;

enum Role { kLARGE, kMEDIUM, kSMALL, kTINY, kSYSTEM, kROLES };
struct RoleInfo { const char *name, *label, *face, *sample; int base, step; };
// CreateFontRedux's nine sizes a name (UI scale 1.0 .. 5.0 in halves) and the
// stock face (bzgame_init.cfg: bgmm, TINY ds).
inline const RoleInfo kROLE_INFO[kROLES] = {
	{ "LARGE", "Large", "bgmm", "VRV Settings  Mission Briefing", 12, 6 },
	{ "MEDIUM", "Medium", "bgmm", "Objective: destroy the recycler", 10, 5 },
	{ "SMALL", "Small", "bgmm", "1 Follow Me  2 Go To Nav  3 Attack", 8, 4 },
	{ "TINY", "Tiny", "ds", "Scrap 40/60  Pilots 3  F1 Tanks  100%", 6, 4 },
	{ "SYSTEM", "System", "bgmm", "Player: gg wp!  0123456789  [OK]", 8, 4 },
};
constexpr int kSCALES = 9;
inline int Grid(int role, int k) { return kROLE_INFO[role].base + kROLE_INFO[role].step * k; }
inline double ScaleOf(int k) { return 1.0 + 0.5 * k; }
inline int ScaleIndex(float hud)
{
	if(!(hud > 0.0f)) return 0;
	return std::clamp(static_cast<int>(std::lround((hud - 1.0f) * 2.0f)), 0, kSCALES - 1);
}
inline std::string Lower(std::string text) { for(char &c : text) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c))); return text; }
inline std::string Base(int role) { return "vrvfont_" + Lower(kROLE_INFO[role].name); }
inline std::string FileName(int role, int k, bool metrics) { return Base(role) + "_" + std::to_string(Grid(role, k)) + (metrics ? ".bm2" : ".bmf"); }
inline int RoleOf(const std::string &name)
{
	for(int r = 0; r < kROLES; ++r) if(Lower(name) == Lower(kROLE_INFO[r].name)) return r;
	return -1;
}
// The Font Tool's own font name: Apply writes it as the Tiny role's face at
// the HUD scale, so pages made by older versions follow the family too. It is
// registered beside the roles and never bound unless the engine has it.
inline const char kSAFE_FONT[] = "VRVFONTSAFE";
inline const char kSAFE_FILE[] = "vrvfont_safe";
inline const char kMANIFEST[] = "vrv_fonts_applied.txt";
inline const wchar_t kFOLDER[] = L"Fonts"; // under Runtime\Colours

// ---- The library (vrv_fonts.list) ----
struct Source { char kind = 0; std::string name; }; // P bundle, S stock bz2r_res path, R resource
struct Family { std::string id, label; std::map<std::string, std::map<int, Source>> faces; };
struct Library
{
	std::vector<Family> families;
	int Find(const std::string &id) const
	{
		for(size_t i = 0; i < families.size(); ++i) if(families[i].id == id) return static_cast<int>(i);
		return -1;
	}
};
inline bool Token(const std::string &text, size_t limit)
{
	if(text.empty() || text.size() > limit) return false;
	for(unsigned char c : text) if(!(std::islower(c) || std::isdigit(c) || c == '_')) return false;
	return true;
}
inline bool SourceName(char kind, const std::string &name)
{
	if(name.empty() || name.size() > 120 || name.find("..") != std::string::npos) return false;
	for(unsigned char c : name) if(!(std::isalnum(c) || c == '_' || c == '.' || c == '-' || (kind == 'S' && c == '/'))) return false;
	if(kind == 'P') return name.size() == 34 && !name.compare(0, 6, "vrv_f_") && !name.compare(30, 4, ".vfz");
	if(kind == 'S') return !name.compare(0, 10, "interface/") && Lower(name).size() > 4 && !Lower(name).compare(name.size() - 4, 4, ".bmf");
	return kind == 'R' && !name.compare(0, 14, "vac34_ex_bzui_") && !Lower(name).compare(name.size() - 4, 4, ".bmf");
}
inline std::vector<std::string> Fields(const std::string &line)
{
	std::vector<std::string> out;
	size_t at = 0;
	for(;;) { const size_t tab = line.find('\t', at); out.push_back(line.substr(at, tab == std::string::npos ? std::string::npos : tab - at)); if(tab == std::string::npos) break; at = tab + 1; }
	return out;
}
inline bool ParseLibrary(const std::string &text, Library &output)
{
	std::istringstream in(text);
	std::string line;
	if(!std::getline(in, line)) return false;
	if(!line.empty() && line.back() == '\r') line.pop_back();
	if(line != "VRV-FONTS 2") return false;
	Library next;
	size_t rows = 0;
	while(std::getline(in, line))
	{
		if(!line.empty() && line.back() == '\r') line.pop_back();
		if(line.empty()) continue;
		if(++rows > 40000) return false;
		const auto f = Fields(line);
		if(f[0] == "F" && f.size() == 3)
		{
			if(!(f[1] == "stock" || f[1] == "bz1" || (f[1].size() == 22 && !f[1].compare(0, 2, "f_") && Token(f[1], 22))) || next.Find(f[1]) >= 0) return false;
			std::string label = f[2].substr(0, 48);
			for(char &c : label) if(static_cast<unsigned char>(c) < 32 || c == '"' || c == '\\' || static_cast<unsigned char>(c) > 126) c = ' ';
			next.families.push_back({ f[1], label, {} });
			continue;
		}
		if(f.size() != 5 || f[0].size() != 1 || (f[0][0] != 'P' && f[0][0] != 'S' && f[0][0] != 'R')) return false;
		const int family = next.Find(f[1]);
		int size = 0;
		if(family < 0 || !Token(f[2], 48) || f[3].empty() || f[3].size() > 3 || f[3].find_first_not_of("0123456789") != std::string::npos) return false;
		size = std::stoi(f[3]);
		if(size < 1 || size > 255 || !SourceName(f[0][0], f[4])) return false;
		next.families[family].faces[f[2]][size] = { f[0][0], f[4] };
	}
	for(const auto &family : next.families) if(family.faces.empty()) return false;
	if(next.families.empty() || next.families.size() > 512) return false;
	output = std::move(next);
	return true;
}

// ---- A role's edit and the player's settings ----
struct Edit
{
	std::string family, face; // family empty: the game's own font for the role
	int size = 0, spacing = 0, shiftX = 0, shiftY = 0, stroke = 0, brightness = 100, contrast = 100, shadowX = 1, shadowY = 1;
	bool sharp = true, shadow = false;
	bool operator==(const Edit &o) const
	{
		return family == o.family && face == o.face && size == o.size && spacing == o.spacing && shiftX == o.shiftX && shiftY == o.shiftY &&
			stroke == o.stroke && brightness == o.brightness && contrast == o.contrast && shadowX == o.shadowX && shadowY == o.shadowY &&
			sharp == o.sharp && shadow == o.shadow;
	}
	bool operator!=(const Edit &o) const { return !(*this == o); }
};
struct Settings
{
	Edit roles[kROLES];
	bool operator==(const Settings &o) const { for(int r = 0; r < kROLES; ++r) if(roles[r] != o.roles[r]) return false; return true; }
	bool operator!=(const Settings &o) const { return !(*this == o); }
};
// The editable numbers (HUD units: each scales with the UI scale's pixels).
enum FieldId { F_SIZE, F_SPACING, F_SHIFTX, F_SHIFTY, F_STROKE, F_BRIGHT, F_CONTRAST, F_SHARP, F_SHADOW, F_SHADOWX, F_SHADOWY, F_COUNT };
struct Field { const char *key, *label; int low, high, step, def; const char *help; };
inline const Field kFIELDS[F_COUNT] = {
	{ "size", "Size", -6, 12, 1, 0, "Glyph size in HUD units added to the role's own size at every UI scale (+1 = one unit taller)." },
	{ "spacing", "Letter spacing", -3, 8, 1, 0, "Extra space after each letter, in HUD units." },
	{ "shiftx", "Shift X", -6, 6, 1, 0, "Moves every glyph right (+) or left (-) in its cell, in HUD units." },
	{ "shifty", "Shift Y", -6, 6, 1, 0, "Moves every glyph down (+) or up (-) in its line, in HUD units." },
	{ "stroke", "Outline", 0, 3, 1, 0, "A solid outline around each glyph, in HUD units: thicker text on busy backgrounds." },
	{ "brightness", "Brightness %", 10, 300, 10, 100, "Glyph intensity before Sharp: lighter (more) or fainter (less)." },
	{ "contrast", "Contrast %", 10, 300, 10, 100, "Spreads the glyph's grey levels: more gives harder edges, less softer ones." },
	{ "sharp", "Sharp (no AA)", 0, 1, 1, 1, "On: every pixel fully on or off (crisp, no anti-aliasing). Off keeps the source's grey edges." },
	{ "shadow", "Shadow", 0, 1, 1, 0, "A darker copy behind each glyph, offset by Shadow X / Y." },
	{ "shadowx", "Shadow X", -3, 3, 1, 1, "The shadow's offset right (+) or left (-), in HUD units." },
	{ "shadowy", "Shadow Y", -3, 3, 1, 1, "The shadow's offset down (+) or up (-), in HUD units." },
};
inline int &Number(Edit &e, int f)
{
	int *const n[] = { &e.size, &e.spacing, &e.shiftX, &e.shiftY, &e.stroke, &e.brightness, &e.contrast, nullptr, nullptr, &e.shadowX, &e.shadowY };
	static int dummy = 0;
	return n[f] ? *n[f] : dummy;
}
inline int NumberOf(const Edit &e, int f)
{
	if(f == F_SHARP) return e.sharp ? 1 : 0;
	if(f == F_SHADOW) return e.shadow ? 1 : 0;
	return Number(const_cast<Edit &>(e), f);
}
inline void SetNumber(Edit &e, int f, int value)
{
	value = std::clamp(value, kFIELDS[f].low, kFIELDS[f].high);
	if(f == F_SHARP) e.sharp = value != 0;
	else if(f == F_SHADOW) e.shadow = value != 0;
	else Number(e, f) = value;
}
inline bool Plain(const Edit &e) { return e.family.empty(); }
// The family row: a role takes the family with its own face; no family is the
// game's own font, nothing kept (T-694). Settings: on every role at once.
inline void SetFamily(Edit &e, const std::string &id)
{
	if(id.empty()) { e = Edit(); return; }
	e.family = id;
	e.face.clear();
}
inline void SetFamily(Settings &s, const std::string &id) { for(Edit &e : s.roles) SetFamily(e, id); }
inline std::string SettingsText(const Settings &s)
{
	std::string out = "VRV-fonts 1\r\n";
	for(int r = 0; r < kROLES; ++r)
	{
		const Edit &e = s.roles[r];
		const std::string role = kROLE_INFO[r].name;
		out += role + ".family=" + e.family + "\r\n" + role + ".face=" + e.face + "\r\n";
		for(int f = 0; f < F_COUNT; ++f) out += role + "." + kFIELDS[f].key + "=" + std::to_string(NumberOf(e, f)) + "\r\n";
	}
	return out;
}
// Unknown, malformed or out-of-range values keep the defaults; a family the
// library lacks makes its role the game's own again. False: not this file.
inline bool ParseSettings(const std::string &text, Settings &output, const Library *library = nullptr)
{
	std::istringstream in(text);
	std::string line;
	if(!std::getline(in, line)) return false;
	if(!line.empty() && line.back() == '\r') line.pop_back();
	if(line != "VRV-fonts 1") return false;
	Settings next;
	size_t lines = 0;
	while(std::getline(in, line) && ++lines < 512)
	{
		if(!line.empty() && line.back() == '\r') line.pop_back();
		const size_t dot = line.find('.'), eq = line.find('=');
		if(dot == std::string::npos || eq == std::string::npos || eq < dot) continue;
		const int role = RoleOf(line.substr(0, dot));
		if(role < 0) continue;
		const std::string key = line.substr(dot + 1, eq - dot - 1), value = line.substr(eq + 1);
		Edit &e = next.roles[role];
		if(key == "family") { if(value.empty() || value == "stock" || value == "bz1" || Token(value, 22)) e.family = value; continue; }
		if(key == "face") { if(value.empty() || Token(value, 48)) e.face = value; continue; }
		for(int f = 0; f < F_COUNT; ++f)
		{
			if(key != kFIELDS[f].key) continue;
			if(value.empty() || value.size() > 4 || value.find_first_not_of("-0123456789") != std::string::npos || value.find('-', 1) != std::string::npos) break;
			const int number = std::stoi(value);
			if(number >= kFIELDS[f].low && number <= kFIELDS[f].high) SetNumber(e, f, number);
			break;
		}
	}
	if(library)
		for(Edit &e : next.roles)
		{
			const int family = e.family.empty() ? -1 : library->Find(e.family);
			if(family < 0) { const Edit fresh; if(!e.family.empty()) e = fresh; continue; }
			if(!library->families[family].faces.count(e.face)) e.face.clear();
		}
	output = std::move(next);
	return true;
}
// The Font Tool's draft at its first opening: the saved draft, else what was
// applied, both checked against the library (a release may drop a family the
// player applied: that role becomes the game's own, never an unknown family).
inline Settings DraftOf(const std::string &draftText, const Settings &applied, const Library &library)
{
	Settings out;
	if(ParseSettings(draftText, out, &library)) return out;
	if(ParseSettings(SettingsText(applied), out, &library)) return out;
	return Settings();
}
// The role's face in a family: the asked one, else the stock face's
// counterpart, else the family's first.
inline std::string FaceOf(const Family &family, int role, const std::string &asked)
{
	if(!asked.empty() && family.faces.count(asked)) return asked;
	if(family.faces.count(kROLE_INFO[role].face)) return kROLE_INFO[role].face;
	return family.faces.begin()->first;
}

// ---- What the nine files of a role are made from ----
inline int Target(const Edit &e, int role, int k) { return std::clamp(Grid(role, k) + static_cast<int>(std::lround(e.size * ScaleOf(k))), 4, 120); }
// The source size: exactly the target where the face has it, else the
// nearest larger (scaling a bitmap down keeps it legible), else the largest.
inline bool Pick(const Family &family, const std::string &face, int target, int &size, Source &source)
{
	const auto found = family.faces.find(face);
	if(found == family.faces.end() || found->second.empty()) return false;
	const auto &sizes = found->second;
	auto at = sizes.lower_bound(target);
	if(at == sizes.end()) at = std::prev(sizes.end());
	size = at->first; source = at->second;
	return true;
}
inline int Scaled(int units, int k) { return static_cast<int>(std::lround(units * ScaleOf(k))); }
inline bitmapfont::Edit MakeEdit(const Edit &e, int k, const bitmapfont::Face &source, int sourceSize, int target)
{
	bitmapfont::Edit out;
	out.height = std::clamp(static_cast<int>(std::lround(static_cast<double>(source.height) * target / (std::max)(1, sourceSize))), 1, 192);
	out.spacing = Scaled(e.spacing, k);
	out.shiftX = Scaled(e.shiftX, k);
	out.shiftY = Scaled(e.shiftY, k);
	out.stroke = e.stroke ? (std::max)(1, Scaled(e.stroke, k)) : 0;
	out.brightness = e.brightness; out.contrast = e.contrast; out.mono = e.sharp;
	out.shadow = e.shadow;
	out.shadowX = std::clamp(Scaled(e.shadowX, k), -16, 16);
	out.shadowY = std::clamp(Scaled(e.shadowY, k), -16, 16);
	if(e.shadow && !out.shadowX && !out.shadowY) out.shadowY = 1;
	return out;
}

// ---- Native text metrics (NativeUiText.h) ----
// Advances in eighths of a HUD unit, the largest over the scales given, as
// tools\T-568 measured the stock TINY face: text fitted with them never
// overruns at any scale.
inline bool Advances(const bitmapfont::Face *faces[kSCALES], std::array<unsigned char, 95> &output)
{
	std::array<int, 95> widths = {};
	int scales = 0;
	for(int k = 0; k < kSCALES; ++k)
	{
		if(!faces[k]) continue;
		++scales;
		for(int c = 32; c < 127; ++c)
		{
			const auto *g = bitmapfont::Resolve(*faces[k], static_cast<unsigned char>(c));
			const int advance = g ? (std::max)(0, g->advance + faces[k]->left[g->code]) : 0;
			widths[c - 32] = (std::max)(widths[c - 32], static_cast<int>(std::ceil(advance * 8.0 / ScaleOf(k))));
		}
	}
	if(!scales) return false;
	for(int i = 0; i < 95; ++i) output[i] = static_cast<unsigned char>(std::clamp(widths[i], 1, 255));
	return true;
}

// ---- The interface files' font lines ----
inline const char kMARK[] = "// VRV font";         // a line VRV added
inline const char kWAS[] = "// VRV font: ";        // a game's line VRV replaced, kept after it
struct Roles
{
	bool on[kROLES] = {};
	bool safe = false;
	bool Any() const { for(bool b : on) if(b) return true; return false; }
};
inline std::string Trim(const std::string &text)
{
	const size_t a = text.find_first_not_of(" \t"), b = text.find_last_not_of(" \t\r");
	return a == std::string::npos ? std::string() : text.substr(a, b - a + 1);
}
// A line that is one font statement (CreateFont, CreateFontRedux or
// CreateFontScaled of a role's name), with only a comment after it.
inline int FontLineRole(const std::string &line, std::string *base = nullptr)
{
	const std::string t = Trim(line);
	size_t at = std::string::npos;
	for(const char *call : { "CreateFontRedux(", "CreateFontScaled(", "CreateFont(" })
		if(!t.compare(0, std::strlen(call), call)) { at = std::strlen(call); break; }
	if(at == std::string::npos) return -1;
	const size_t q0 = t.find('"', at), q1 = q0 == std::string::npos ? q0 : t.find('"', q0 + 1);
	if(q1 == std::string::npos || Trim(t.substr(at, q0 - at)).size()) return -1;
	const int role = RoleOf(t.substr(q0 + 1, q1 - q0 - 1));
	const size_t end = t.find(");", q1);
	if(role < 0 || end == std::string::npos) return -1;
	const std::string rest = Trim(t.substr(end + 2));
	if(!rest.empty() && rest.compare(0, 2, "//")) return -1;
	if(base)
	{
		const size_t b0 = t.find('"', q1 + 1), b1 = b0 == std::string::npos ? b0 : t.find('"', b0 + 1);
		*base = b1 == std::string::npos || b1 > end ? std::string() : t.substr(b0 + 1, b1 - b0 - 1);
	}
	return role;
}
inline std::vector<std::string> Lines(const std::string &text, std::string &eol)
{
	eol = text.find("\r\n") != std::string::npos || text.find('\n') == std::string::npos ? "\r\n" : "\n";
	std::vector<std::string> out;
	size_t at = 0;
	while(at < text.size())
	{
		const size_t nl = text.find('\n', at);
		std::string line = text.substr(at, nl == std::string::npos ? std::string::npos : nl - at);
		if(!line.empty() && line.back() == '\r') line.pop_back();
		out.push_back(line);
		if(nl == std::string::npos) break;
		at = nl + 1;
	}
	return out;
}
// The game's text again: VRV's lines out, the lines they replaced back.
inline std::string RestoreFonts(const std::string &text)
{
	if(text.find(kMARK) == std::string::npos) return text;
	std::string out, eol;
	const bool endsWithNewline = !text.empty() && text.back() == '\n';
	const auto lines = Lines(text, eol);
	for(size_t i = 0; i < lines.size(); ++i)
	{
		const std::string &line = lines[i];
		const size_t was = line.find(kWAS);
		std::string kept;
		if(was != std::string::npos && Trim(line.substr(0, was)).empty()) kept = line.substr(0, was) + line.substr(was + std::strlen(kWAS));
		else
		{
			const std::string t = Trim(line);
			const size_t mark = t.rfind(kMARK);
			if(mark != std::string::npos && mark + std::strlen(kMARK) == t.size()) continue; // VRV's own line
			kept = line;
		}
		out += kept;
		if(i + 1 < lines.size() || endsWithNewline) out += eol;
	}
	return out;
}
inline std::string RoleLine(const std::string &indent, int role)
{
	return indent + "CreateFontRedux(\"" + kROLE_INFO[role].name + "\", \"" + Base(role) + "\"); " + kMARK;
}
// The role lines of the files given (the root first, bzgame_init.cfg) point
// at VRV's files for the roles on; a role no file names is added at the root's
// top, as is the Font Tool's own font. Idempotent over RestoreFonts.
inline void ProjectFonts(std::map<std::string, std::string> &files, const Roles &roles, const std::string &root = "bzgame_init.cfg")
{
	for(auto &file : files) file.second = RestoreFonts(file.second);
	if(!roles.Any()) return;
	bool named[kROLES] = {};
	for(auto &file : files)
	{
		if(file.second.find("CreateFont") == std::string::npos) continue;
		std::string out, eol;
		const bool endsWithNewline = !file.second.empty() && file.second.back() == '\n';
		const auto lines = Lines(file.second, eol);
		bool changed = false;
		for(size_t i = 0; i < lines.size(); ++i)
		{
			const std::string &line = lines[i];
			const int role = FontLineRole(line);
			if(role >= 0 && roles.on[role])
			{
				const std::string indent = line.substr(0, line.find_first_not_of(" \t") == std::string::npos ? 0 : line.find_first_not_of(" \t"));
				out += RoleLine(indent, role) + eol + indent + kWAS + line.substr(indent.size());
				named[role] = changed = true;
			}
			else out += line;
			if(i + 1 < lines.size() || endsWithNewline) out += eol;
		}
		if(changed) file.second = out;
	}
	const auto top = files.find(root);
	if(top == files.end()) return;
	std::string head;
	const std::string eol = top->second.find("\r\n") != std::string::npos || top->second.empty() ? "\r\n" : "\n";
	for(int r = 0; r < kROLES; ++r)
		if(roles.on[r] && !named[r]) head += "ConfigureInterface() { CreateFontRedux(\"" + std::string(kROLE_INFO[r].name) + "\", \"" + Base(r) + "\"); } " + kMARK + eol;
	if(roles.safe) head += "ConfigureInterface() { CreateFont(\"" + std::string(kSAFE_FONT) + "\", \"" + kSAFE_FILE + ".bmf\"); } " + kMARK + eol;
	top->second = head + top->second;
}
// The font base a role has in the interface files the engine reads (the
// root and the files it runs, read through Read): empty if none names it.
inline std::string ActiveBase(const std::function<std::string(const std::string &)> &read, int role, const std::string &root = "bzgame_init.cfg")
{
	std::vector<std::string> queue = { root };
	std::set<std::string> seen;
	std::string found;
	while(!queue.empty() && seen.size() < 16)
	{
		const std::string name = queue.front();
		queue.erase(queue.begin());
		if(!seen.insert(Lower(name)).second) continue;
		std::string eol;
		for(const auto &line : Lines(read(name), eol))
		{
			std::string base;
			std::string t = Trim(line);
			if(!t.compare(0, 2, "//")) continue;
			// The line ProjectFonts adds for a role no file names.
			static const char kADDED[] = "ConfigureInterface() { ";
			const size_t close = t.rfind("); } ");
			if(!t.compare(0, std::strlen(kADDED), kADDED) && close != std::string::npos)
				t = t.substr(std::strlen(kADDED), close + 2 - std::strlen(kADDED)) + t.substr(close + 4);
			if(FontLineRole(t, &base) == role && !base.empty() && found.empty()) found = base;
			const size_t exec = t.find("Exec(\"bzgame_init");
			if(exec != std::string::npos && (t.find("//") == std::string::npos || t.find("//") > exec))
			{
				const size_t q = t.find('"', exec + 6);
				if(q != std::string::npos) queue.push_back(t.substr(exec + 6, q - exec - 6));
			}
		}
		if(!found.empty()) return found;
	}
	return found;
}

// ---- Applied files: the profile's Runtime\Colours\Fonts ----
inline std::string ReadAll(const fs::path &path)
{
	std::ifstream in(path, std::ios::binary);
	return in ? std::string(std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>()) : std::string();
}
inline std::vector<std::string> RoleFiles(int role)
{
	std::vector<std::string> out;
	for(int k = 0; k < kSCALES; ++k) { out.push_back(FileName(role, k, false)); out.push_back(FileName(role, k, true)); }
	return out;
}
inline std::vector<std::string> SafeFiles() { return { std::string(kSAFE_FILE) + ".bmf", std::string(kSAFE_FILE) + ".bm2" }; }
struct Applied
{
	Roles roles;
	std::string labels[kROLES]; // what the role was made from, for the panel
	Settings made;               // the edit each applied role was made from
};
inline std::string AppliedText(const Applied &a, const std::map<std::string, size_t> &sizes)
{
	std::string out = "VRV-fonts-applied 1\r\n";
	for(int r = 0; r < kROLES; ++r)
		if(a.roles.on[r]) out += std::string("role ") + kROLE_INFO[r].name + " " + a.labels[r] + "\r\n";
	if(a.roles.safe) out += "safe 1\r\n";
	for(const auto &file : sizes) out += "file " + file.first + " " + std::to_string(file.second) + "\r\n";
	std::string made = SettingsText(a.made);
	return out + "made\r\n" + made;
}
// What is applied, each role only with all its files there at their recorded
// sizes (Exists/SizeOf: the folder, or an engine predicate for the index).
inline Applied ReadApplied(const fs::path &folder)
{
	Applied a;
	const std::string text = ReadAll(folder / kMANIFEST);
	std::istringstream in(text);
	std::string line;
	if(!std::getline(in, line) || Trim(line) != "VRV-fonts-applied 1") return a;
	std::map<std::string, size_t> sizes;
	bool roles[kROLES] = {}, safe = false;
	std::string made;
	while(std::getline(in, line))
	{
		if(!line.empty() && line.back() == '\r') line.pop_back();
		if(line == "made") { made.assign(std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>()); break; }
		if(!line.compare(0, 5, "role "))
		{
			const size_t space = line.find(' ', 5);
			const int r = RoleOf(line.substr(5, space == std::string::npos ? std::string::npos : space - 5));
			if(r >= 0) { roles[r] = true; a.labels[r] = space == std::string::npos ? std::string() : line.substr(space + 1, 48); }
		}
		else if(line == "safe 1") safe = true;
		else if(!line.compare(0, 5, "file "))
		{
			const size_t space = line.rfind(' ');
			if(space > 5) { try { sizes[line.substr(5, space - 5)] = static_cast<size_t>(std::stoull(line.substr(space + 1))); } catch(...) {} }
		}
	}
	ParseSettings(made, a.made);
	auto present = [&](const std::string &name) {
		std::error_code error;
		const auto expected = sizes.find(name);
		return expected != sizes.end() && fs::is_regular_file(folder / name, error) && fs::file_size(folder / name, error) == expected->second && !error;
	};
	for(int r = 0; r < kROLES; ++r)
	{
		if(!roles[r]) continue;
		bool all = true;
		for(const auto &name : RoleFiles(r)) all = all && present(name);
		a.roles.on[r] = all;
		if(!all) { a.labels[r].clear(); a.made.roles[r] = Edit(); }
	}
	if(safe) { bool all = true; for(const auto &name : SafeFiles()) all = all && present(name); a.roles.safe = all; }
	if(!a.roles.Any()) a.roles.safe = false;
	for(int r = 0; r < kROLES; ++r) if(!a.roles.on[r]) a.made.roles[r] = Edit();
	return a;
}
// The applied roles whose files Resolves finds (the engine's index, or a
// MapRuntime session's own folder).
inline Roles Resolvable(const Applied &a, const std::function<bool(const std::string &)> &resolves)
{
	Roles out;
	for(int r = 0; r < kROLES; ++r)
	{
		if(!a.roles.on[r]) continue;
		bool all = true;
		for(const auto &name : RoleFiles(r)) all = all && resolves(name);
		out.on[r] = all;
	}
	if(a.roles.safe && out.Any()) { bool all = true; for(const auto &name : SafeFiles()) all = all && resolves(name); out.safe = all; }
	return out;
}
// The applied files' bytes, by name (copies for a MapRuntime session).
inline std::map<std::string, std::string> AppliedFiles(const fs::path &folder, const Roles &roles)
{
	std::map<std::string, std::string> out;
	for(int r = 0; r < kROLES; ++r)
		if(roles.on[r]) for(const auto &name : RoleFiles(r)) out[name] = ReadAll(folder / name);
	if(roles.safe) for(const auto &name : SafeFiles()) out[name] = ReadAll(folder / name);
	for(auto it = out.begin(); it != out.end();) it = it->second.empty() ? out.erase(it) : std::next(it);
	return out;
}
// A folder's interface files (bzgame_init*.cfg) with their font lines made
// again for Roles: true when one changed.
inline bool ReprojectFolder(const fs::path &folder, const Roles &roles)
{
	std::map<std::string, std::string> files;
	std::error_code error;
	if(!fs::is_directory(folder, error)) return false;
	for(const auto &entry : fs::directory_iterator(folder, error))
	{
		const std::string name = entry.path().filename().string();
		if(entry.is_regular_file(error) && !Lower(name).compare(0, 11, "bzgame_init") && Lower(name).size() > 4 && !Lower(name).compare(name.size() - 4, 4, ".cfg"))
			files[name] = ReadAll(entry.path());
	}
	if(!files.count("bzgame_init.cfg")) return false;
	const auto before = files;
	ProjectFonts(files, roles);
	bool changed = false;
	for(const auto &file : files)
	{
		if(before.at(file.first) == file.second) continue;
		const fs::path path = folder / file.first, temporary = folder / (file.first + ".tmp");
		{
			std::ofstream out(temporary, std::ios::binary | std::ios::trunc);
			if(!out.write(file.second.data(), static_cast<std::streamsize>(file.second.size()))) continue;
		}
		fs::rename(temporary, path, error);
		changed = changed || !error;
	}
	return changed;
}

// What is in use, in the fewest words: one family on every role says so.
inline std::string InUseText(const Applied &a)
{
	std::string family;
	bool same = true, any = false;
	for(int r = 0; r < kROLES; ++r)
	{
		const std::string name = a.roles.on[r] ? a.labels[r].substr(0, a.labels[r].find(" / ")) : std::string();
		if(r && name != family) same = false;
		if(!r) family = name;
		any = any || a.roles.on[r];
	}
	if(!any) return "In use: the game's own fonts.";
	if(same) return "In use: " + family + " on every role.";
	std::string out = "In use:";
	bool first = true;
	for(int r = 0; r < kROLES; ++r)
	{
		out += std::string(first ? " " : ", ") + kROLE_INFO[r].label + " " + (a.roles.on[r] ? a.labels[r] : "game's own");
		first = false;
	}
	return out;
}

// ---- The names a mission can load at any time (T-694) ----
// The engine opens only names its directory index had when the stream was
// mounted, then the file as it is at that moment. So every role file's name
// exists before the mission's stream is mounted, and Apply can fill them in
// flight. Until then a name holds a valid font of one empty glyph, never read:
// no role line names a file the manifest does not list (ReadApplied).
inline std::string EmptyFont()
{
	static const unsigned char kBYTES[] = { 'F', 'O', 'N', 'T', 1, 1, 1, 0, ' ', 1, 0, 0, 1, 1, 1, 1, 0 };
	return std::string(reinterpret_cast<const char *>(kBYTES), sizeof(kBYTES));
}
inline bool ReserveNames(const fs::path &folder)
{
	std::error_code error;
	fs::create_directories(folder, error);
	bool all = !error;
	const auto reserve = [&](const std::string &name, const std::string &bytes) {
		const fs::path path = folder / name;
		if(fs::exists(path, error)) return;
		std::ofstream out(path, std::ios::binary | std::ios::trunc);
		all = static_cast<bool>(out.write(bytes.data(), static_cast<std::streamsize>(bytes.size()))) && all;
	};
	const std::string font = EmptyFont(), metrics(bitmapfont::MetricsBytes, '\0');
	for(int r = 0; r < kROLES; ++r)
		for(int k = 0; k < kSCALES; ++k) { reserve(FileName(r, k, false), font); reserve(FileName(r, k, true), metrics); }
	return all;
}
// The UI scale a role's font file was made for ("<base>_<grid>.bmf"), or
// Otherwise for any other name.
inline int ScaleOfFile(const std::string &file, int role, int otherwise)
{
	const std::string name = Lower(file);
	const size_t mark = name.rfind('_'), dot = name.rfind('.');
	if(mark == std::string::npos || dot == std::string::npos || dot <= mark + 1 || dot - mark - 1 > 3) return otherwise;
	const std::string digits = name.substr(mark + 1, dot - mark - 1);
	if(digits.find_first_not_of("0123456789") != std::string::npos) return otherwise;
	const int steps = std::stoi(digits) - kROLE_INFO[role].base;
	if(steps < 0 || steps % kROLE_INFO[role].step) return otherwise;
	const int k = steps / kROLE_INFO[role].step;
	return k < kSCALES ? k : otherwise;
}
// The file a role's font reads at a scale: VRV's, or the game's own base.
inline std::string FileToLoad(int role, int k, const Edit &e, const std::string &ownBase)
{
	return Plain(e) ? ownBase + "_" + std::to_string(Grid(role, k)) + ".bmf" : FileName(role, k, false);
}

// ---- The preview: rows of text drawn with the faces themselves ----
struct Canvas { int w = 0, h = 0; std::vector<unsigned char> rgba; };
inline void DrawText(Canvas &c, const bitmapfont::Face &face, const std::string &text, int x, int y, const unsigned char rgb[3])
{
	bitmapfont::Mask mask;
	const int w = (std::min)(4096, (std::max)(1, c.w - x)), h = (std::min)(1024, (std::max)(1, (std::min)(c.h - y, face.height + 2)));
	if(x >= c.w || y >= c.h || !bitmapfont::Raster(face, text, w, h, mask)) return;
	for(int yy = 0; yy < mask.h; ++yy)
		for(int xx = 0; xx < mask.w; ++xx)
		{
			const unsigned char a = mask.pixels[static_cast<size_t>(yy) * mask.w + xx];
			if(!a || x + xx >= c.w || y + yy >= c.h) continue;
			unsigned char *p = &c.rgba[(static_cast<size_t>(y + yy) * c.w + x + xx) * 4];
			p[0] = rgb[0]; p[1] = rgb[1]; p[2] = rgb[2]; p[3] = (std::max)(p[3], a);
		}
}
} }
