#pragma once
// Map Creator's My maps (T-837): every map the player saved under the
// profile's addon folder, listed in the menu, and opened from there for
// editing at once. Owner, 12.11.2026: "My Maps должен уметь выдавать список
// всех сохранённых проектов чтобы сразу оттуда загрузить нужную карту ... щас
// путь очень сложен: Запустить сначала одну карту, потом оттуда загрузить
// свою".
//
// The menu runs no DLL, so the list is a shell file the mission DLL writes
// (ListFile): at the end of every mission (an editor save during it shows up)
// and on every menu trip, into the profile's addon\VRV Menu for the next
// start and into this process's mounted copies (PlayNowMenu.h
// RefreshSessions). Its rows are numbered 1..N; the same numbers go into the
// profile's table (kTABLE), so the menu trip that opens a row
// (MapPreparation.cpp, vrv.play.trip kTRIP) takes the very file the player
// saw. A map the game's file list already holds by its name launches as it
// is; one saved in this process (not in the list until the next start) goes
// with its files into the trip's overlay first (Siblings). The launch name
// must be a bare name the shell can take (letters, digits, _): other names
// are listed with a note. The map then plays as an editing session (vrv.maps.edit:
// a sandbox, test cheats on, the editor opens by itself).
// Pure but for file calls: paths and strings, tested without the game
// (MyMapsTests.cpp).
#include <windows.h>
#include <algorithm>
#include <cstdio>
#include <cwchar>
#include <filesystem>
#include <map>
#include <string>
#include <system_error>
#include <vector>
#include "EditorProjects.h"

namespace vrv { namespace mymaps {

static const char kLIST[] = "vrv_mymaps_list.cfg";
static const wchar_t kTABLE[] = L"VRV-mymaps.txt"; // in the profile folder
static const char kTABLE_HEAD[] = "VRV my maps 1";
static const int kTRIP = 12;      // vrv.play.trip of the Open button
static const int kEXPORT_TRIP = 13; // vrv.play.trip of the Export portable button
static const int kROWS = 500;     // rows in the menu
static const int kNAME = 36;      // a launch name's longest stem (AutoStart.h Entry: 40 with .bzn)
// The list's place over Map Creator's My maps section (New-MainMenu.ps1
// MapsSection Mine): a root window centred like the panel, so these are the
// centre's offset and the size in menu units.
static const int kLIST_X = 82, kLIST_Y = -24, kLIST_W = 624, kLIST_H = 244;
// DeploySavedMap's copy for Instant Action (EditorTerrainHost.cpp): the same
// map twice in the list when its original is elsewhere.
static const wchar_t kSKIRMISH[] = L"missions/instant/vrv skirmish/";
static const wchar_t *const kEXTS[] = { L".bzn", L".trn", L".ter", L".sky", L".wat", L".inf", L".des", L".vrvmeta" };

struct Row
{
	std::wstring file;   // the whole path of the .bzn
	std::string rel;     // addon-relative, forward slashes, UTF-8 (the table's)
	std::string label;   // the menu's text
	std::string launch;  // lower-case <stem>.bzn, or empty: the shell cannot take the name
};

inline std::wstring LowerW(std::wstring text)
{
	for(wchar_t &c : text) if(c >= L'A' && c <= L'Z') c = static_cast<wchar_t>(c - L'A' + L'a');
	return text;
}

// The shell's Cmd takes a bare name: letters, digits and _ only.
inline std::string Launch(const std::wstring &file)
{
	const std::wstring stem = std::filesystem::path(file).stem().wstring();
	if(stem.empty() || stem.size() > static_cast<size_t>(kNAME)) return std::string();
	std::string out;
	for(const wchar_t c : stem)
	{
		if(c >= L'A' && c <= L'Z') out.push_back(static_cast<char>(c - L'A' + 'a'));
		else if((c >= L'a' && c <= L'z') || (c >= L'0' && c <= L'9') || c == L'_') out.push_back(static_cast<char>(c));
		else return std::string();
	}
	return out + ".bzn";
}

inline bool Autosave(const std::wstring &file)
{
	return LowerW(std::filesystem::path(file).stem().wstring()).find(L"_autosave_") != std::wstring::npos;
}

inline std::string When(const std::wstring &file)
{
	WIN32_FILE_ATTRIBUTE_DATA data = {};
	FILETIME local = {};
	SYSTEMTIME at = {};
	if(!GetFileAttributesExW(file.c_str(), GetFileExInfoStandard, &data) || !FileTimeToLocalFileTime(&data.ftLastWriteTime, &local) ||
		!FileTimeToSystemTime(&local, &at)) return std::string();
	char text[32] = "";
	std::snprintf(text, sizeof(text), "%04u-%02u-%02u %02u:%02u", at.wYear, at.wMonth, at.wDay, at.wHour, at.wMinute);
	return text;
}

// Every saved map under the addon folder: the player's own saves newest
// first, then the editor's autosave copies newest first. An Instant Action
// copy (kSKIRMISH) is left out when its map is listed from elsewhere.
inline std::vector<Row> Rows(const std::wstring &addon)
{
	namespace fs = std::filesystem;
	std::vector<Row> rows;
	const auto found = vrv::editorprojects::Scan(addon, vrv::editorprojects::kMAX);
	std::vector<const vrv::editorprojects::Project *> order;
	for(const auto &p : found) if(!Autosave(p.file)) order.push_back(&p);
	for(const auto &p : found) if(Autosave(p.file)) order.push_back(&p);
	std::map<std::wstring, int> stems;
	for(const auto *p : order)
	{
		const std::wstring rel = LowerW(fs::path(p->file).lexically_relative(fs::path(addon)).generic_wstring());
		if(rel.compare(0, wcslen(kSKIRMISH), kSKIRMISH)) ++stems[LowerW(fs::path(p->file).stem().wstring())];
	}
	for(const auto *p : order)
	{
		if(static_cast<int>(rows.size()) >= kROWS) break;
		const fs::path path(p->file);
		const std::wstring relW = path.lexically_relative(fs::path(addon)).generic_wstring();
		if(relW.empty() || relW.compare(0, 2, L"..") == 0) continue;
		if(!LowerW(relW).compare(0, wcslen(kSKIRMISH), kSKIRMISH) && stems.count(LowerW(path.stem().wstring()))) continue;
		Row row;
		row.file = p->file;
		row.rel = path.lexically_relative(fs::path(addon)).generic_u8string();
		row.launch = Launch(p->file);
		const std::string stem = vrv::editorprojects::Narrow(path.stem().wstring());
		std::string folder = vrv::editorprojects::Narrow(path.parent_path().lexically_relative(fs::path(addon)).generic_wstring());
		if(folder == ".") folder.clear();
		if(folder.size() > 40) folder = "..." + folder.substr(folder.size() - 37);
		char text[200] = "";
		std::snprintf(text, sizeof(text), "%-30s %-16s  addon/%s", stem.size() > 30 ? (stem.substr(0, 27) + "...").c_str() : stem.c_str(),
			When(p->file).c_str(), folder.c_str());
		row.label = text;
		if(row.launch.empty()) row.label += "  (rename: letters, digits, _ only)";
		rows.push_back(row);
	}
	return rows;
}

inline std::string Quote(const std::string &text)
{
	std::string out;
	for(const char c : text) out.push_back(c == '"' || c == '\\' || static_cast<unsigned char>(c) < 32 || static_cast<unsigned char>(c) > 126 ? '?' : c);
	return out;
}

// The menu's list: a root window over the My maps section, one numbered row
// per map, with the portable export result lines under the list. A double
// click opens the row through the menu trip.
inline std::string ListFile(const std::vector<Row> &rows)
{
	const int boxH = kLIST_H - 36;
	std::string text = "// VRV: Map Creator's My maps (MyMaps.h; the mission DLL writes the player's own)\r\n";
	text += "CreateControl(\"VrvMyMaps\", \"WINDOW\")\r\n{\r\n\tGeometry(\"HCENTRE\", \"VCENTRE\");\r\n";
	text += "\tPosition(" + std::to_string(kLIST_X) + ", " + std::to_string(kLIST_Y) + ");\r\n";
	text += "\tSize(" + std::to_string(kLIST_W) + ", " + std::to_string(kLIST_H) + ");\r\n\tStyle(\"TRANSPARENT\");\r\n";
	text += "\tCreateControl(\"List\", \"LISTBOX\")\r\n\t{\r\n\t\tColorGroup(\"VRVBUTTON\");\r\n\t\tGeometry(\"LEFT\", \"TOP\");\r\n\t\tPosition(0, 0);\r\n";
	text += "\t\tSize(" + std::to_string(kLIST_W) + ", " + std::to_string(boxH) + ");\r\n";
	text += "\t\tCellSize(" + std::to_string(kLIST_W - 15) + ", 11);\r\n\t\tBorderSize(5);\r\n\t\tBevelSize(0);\r\n\t\tSliderPadding(5);\r\n\t\tFont(\"TINY\");\r\n";
	if(rows.empty())
	{
		text += "\t\tStyle(\"NOSELECTION\", \"VSLIDER\");\r\n\t\tUseVar(\"vrv.maps.open\");\r\n";
		text += "\t\tAddTextItem(\"0\", \"No saved maps yet: start one on Start a map, then save it in the editor under a name of your own.\");\r\n";
		text += "\t}\r\n";
	}
	else
	{
		text += "\t\tStyle(\"VSLIDER\");\r\n\t\tCursor(\"Highlight\");\r\n\t\tUseVar(\"vrv.maps.open\");\r\n\t\tNotifyParent(\"ListBox::DblClick\", \"Open\");\r\n";
		for(size_t i = 0; i < rows.size(); ++i)
			text += "\t\tAddTextItem(\"" + std::to_string(i + 1) + "\", \"" + Quote(rows[i].label) + "\");\r\n";
		text += "\t}\r\n\tOnEvent(\"Open\")\r\n\t{\r\n\t\tCmd(\"shell.stopSound mire22_2.wav\");\r\n";
		text += "\t\tCmd(\"vrv.play.trip " + std::to_string(kTRIP) + "\");\r\n\t\tCmd(\"shell.single.launch vrv_trip.bzn\");\r\n\t}\r\n";
	}
	// The last export's compatibility status and dependency lines (PortableMapHost.cpp).
	auto statusLine = [&](const char *name, const char *var, int y) {
		text += "\tCreateControl(\"" + std::string(name) + "\", \"STATIC\") { Geometry(\"LEFT\", \"TOP\"); Position(4, " + std::to_string(y) +
			"); Size(" + std::to_string(kLIST_W - 8) + ", 9); Font(\"TINY\"); Style(\"TRANSPARENT\"); JustifyText(\"LEFT\"); UseVar(\"" + var + "\"); Text(\"%s\"); }\r\n";
	};
	statusLine("PortableStatus", "vrv.maps.portable.status", kLIST_H - 33);
	statusLine("PortableDep1", "vrv.maps.portable.dep1", kLIST_H - 22);
	statusLine("PortableDep2", "vrv.maps.portable.dep2", kLIST_H - 11);
	text += "}\r\n";
	return text;
}

// Row N of the list as the player saw it: kTABLE_HEAD, then one
// addon-relative path per row.
inline std::string Table(const std::vector<Row> &rows)
{
	std::string text = std::string(kTABLE_HEAD) + "\n";
	for(const auto &row : rows) text += row.rel + "\n";
	return text;
}

// The row the list selected (1..N): a LISTBOX bound to an integer variable
// stores the selected row's 0-based index (engine 2.0.185, ICListBox's select
// at image+0xF8847: the integer setter gets the selection, the string one the
// item's AddTextItem value), while the list and the table number rows 1..N.
// With the 0 read as a row, the first row failed and every other one opened
// its neighbour (T-1011: "row 0 of My maps is no saved map now" after an
// editor save).
inline int RowFromSelection(int selection)
{
	return selection + 1;
}

// The stem the menu's list shows for a row: the label's first word, before the
// date column ("imposter    2026-11-26 ..."). Empty when the row is not there.
// T-1010: the list and the table are written together, but the menu can show a
// list from an earlier publish than the table a trip reads, and then the row
// number alone opens the wrong map.
inline std::string RowStem(const std::string &list, int row)
{
	if(row < 1) return std::string();
	const std::string key = "AddTextItem(\"" + std::to_string(row) + "\", \"";
	const size_t at = list.find(key);
	if(at == std::string::npos) return std::string();
	size_t end = at + key.size();
	const size_t start = end;
	while(end < list.size() && list[end] != ' ' && list[end] != '"') ++end;
	std::string stem = list.substr(start, end - start);
	for(char &c : stem) if(c >= 'A' && c <= 'Z') c = static_cast<char>(c - 'A' + 'a');
	return stem;
}

// The table's row (1..N) whose .bzn stem is this one; 0 when none.
inline int TableRowByStem(const std::string &table, const std::string &stem)
{
	if(stem.empty()) return 0;
	size_t at = table.find('\n');
	if(at == std::string::npos) return 0;
	int n = 0;
	while(at != std::string::npos)
	{
		++n;
		const size_t next = table.find('\n', at + 1);
		std::string rel = table.substr(at + 1, next == std::string::npos ? std::string::npos : next - at - 1);
		if(!rel.empty() && rel.back() == '\r') rel.pop_back();
		if(!rel.empty())
		{
			const size_t slash = rel.find_last_of('/');
			std::string file = slash == std::string::npos ? rel : rel.substr(slash + 1);
			const size_t dot = file.find_last_of('.');
			if(dot != std::string::npos) file.erase(dot);
			for(char &c : file) if(c >= 'A' && c <= 'Z') c = static_cast<char>(c - 'A' + 'a');
			if(file == stem) return n;
		}
		at = next;
	}
	return 0;
}

// The .bzn of row Row (1..N) from a table, under Addon and still there;
// empty otherwise.
inline std::wstring Pick(const std::wstring &addon, const std::string &table, int row)
{
	namespace fs = std::filesystem;
	if(row < 1 || addon.empty()) return std::wstring();
	size_t at = table.find('\n');
	if(at == std::string::npos) return std::wstring();
	const size_t head = at > 0 && table[at - 1] == '\r' ? at - 1 : at;
	if(table.compare(0, head, kTABLE_HEAD)) return std::wstring();
	for(int n = 1; at != std::string::npos; ++n)
	{
		const size_t next = table.find('\n', at + 1);
		std::string rel = table.substr(at + 1, next == std::string::npos ? std::string::npos : next - at - 1);
		if(!rel.empty() && rel.back() == '\r') rel.pop_back();
		if(n == row)
		{
			if(rel.empty() || rel.find("..") != std::string::npos || rel.find(':') != std::string::npos || rel[0] == '/' || rel[0] == '\\') return std::wstring();
			const fs::path file = fs::path(addon) / fs::u8path(rel).make_preferred();
			std::error_code error;
			if(_wcsicmp(file.extension().c_str(), L".bzn") || !fs::is_regular_file(file, error)) return std::wstring();
			return file.wstring();
		}
		at = next;
	}
	return std::wstring();
}

// The map's files beside its .bzn (same stem, the map's own extensions),
// under the lower-case names the trip's overlay takes.
inline std::vector<std::pair<std::string, std::wstring>> Siblings(const std::wstring &bzn)
{
	namespace fs = std::filesystem;
	std::vector<std::pair<std::string, std::wstring>> files;
	const std::string launch = Launch(bzn);
	if(launch.empty()) return files;
	const std::string stem = launch.substr(0, launch.size() - 4);
	const fs::path folder = fs::path(bzn).parent_path();
	const std::wstring wanted = LowerW(fs::path(bzn).stem().wstring());
	std::error_code error;
	for(fs::directory_iterator it(folder, error), end; !error && it != end; it.increment(error))
	{
		if(!it->is_regular_file(error)) { error.clear(); continue; }
		const fs::path path = it->path();
		if(LowerW(path.stem().wstring()) != wanted) continue;
		const std::wstring ext = LowerW(path.extension().wstring());
		for(const wchar_t *known : kEXTS)
			if(ext == known) { files.emplace_back(stem + vrv::editorprojects::Narrow(ext), path.wstring()); break; }
	}
	std::sort(files.begin(), files.end());
	return files;
}

} }
