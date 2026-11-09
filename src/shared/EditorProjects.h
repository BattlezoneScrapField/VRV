#pragma once
// The editor's saved maps (T-719): every .bzn under the player's addon
// folder, newest first, for the Project list's rows. Pure: paths and strings
// only, so the order and the labels are tested without the game
// (EditorSaveTests.cpp).
#include <algorithm>
#include <cstring>
#include <cwchar>
#include <filesystem>
#include <string>
#include <system_error>
#include <vector>

namespace vrv { namespace editorprojects {

struct Project
{
	std::wstring file; // the whole path
	std::wstring label; // addon\<folder>\<name>, forward slashes, no .bzn
	std::filesystem::file_time_type when{};
};

static const int kROWS = 10; // visible rows; paging (T-763) reaches every project
static const int kMAX = 4096; // scan cap: more projects than a player can own

// T-763: paging over a scan that holds all projects, kROWS per page.
// PageCount(0) is 0 rows worth of pages; PageStart clamps to the first
// row of a valid page so a stale page after a refresh stays in range.
static inline int PageCount(int total) { return total <= 0 ? 0 : (total + kROWS - 1) / kROWS; }
static inline int AllPages(int total) { const int n = PageCount(total); return n > 0 ? n : 1; }
static inline int PageStart(int total, int page)
{
	if(total <= 0) return 0;
	if(page < 0) page = 0;
	if(page >= AllPages(total)) page = AllPages(total) - 1;
	return page * kROWS;
}

// The newest rows maps under root (the addon folder), newest first. An
// autosave copy is a project too: a player may continue from one.
static inline std::vector<Project> Scan(const std::wstring &root, int rows = kROWS)
{
	namespace fs = std::filesystem;
	std::vector<Project> found;
	if(root.empty() || rows < 1) return found;
	const fs::path base(root);
	std::error_code error;
	for(fs::recursive_directory_iterator it(base, fs::directory_options::skip_permission_denied, error), end; !error && it != end; it.increment(error))
	{
		if(!it->is_regular_file(error)) { error.clear(); continue; }
		const std::wstring name = it->path().filename().wstring();
		if(name.size() < 5 || _wcsicmp(name.c_str() + name.size() - 4, L".bzn")) continue;
		const fs::file_time_type at = it->last_write_time(error);
		if(error) { error.clear(); continue; }
		Project p;
		p.file = it->path().wstring();
		p.when = at;
		found.push_back(p);
	}
	std::stable_sort(found.begin(), found.end(), [](const Project &a, const Project &b) { return a.when > b.when; });
	if(static_cast<int>(found.size()) > rows) found.resize(static_cast<size_t>(rows));
	for(Project &p : found)
	{
		fs::path rel = fs::path(p.file).lexically_relative(base);
		if(rel.empty()) rel = fs::path(p.file).filename();
		rel.replace_extension();
		std::wstring label = rel.wstring();
		for(wchar_t &c : label) if(c == L'\\') c = L'/';
		// The map's name is the end of the path; a long one keeps its tail.
		if(label.size() > 44) label = L"..." + label.substr(label.size() - 41);
		p.label = label;
	}
	return found;
}

// The console command the editor's own Load button runs, for one file
// (game.load's optional filename selects its no-prompt branch; IFACE
// RECIPES.md). Forward slashes: the engine's file calls take them.
static inline std::string LoadCommand(const std::wstring &file)
{
	std::string path;
	path.reserve(file.size());
	for(const wchar_t c : file) path.push_back(c >= 32 && c < 127 && c != L'\'' ? static_cast<char>(c) : (c == L'\\' ? '/' : '?'));
	for(char &c : path) if(c == '\\') c = '/';
	std::string out = "game.load '";
	out += path;
	out += "'";
	return out;
}

// A row's text as the interface's ANSI strings take it.
static inline std::string Narrow(const std::wstring &text)
{
	std::string out;
	out.reserve(text.size());
	for(const wchar_t c : text) out.push_back(c >= 32 && c < 127 ? static_cast<char>(c) : '?');
	return out;
}

} }
