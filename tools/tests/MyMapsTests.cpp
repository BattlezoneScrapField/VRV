// Map Creator's My maps (src/shared/MyMaps.h, T-837) without the game: a
// profile's addon folder with saved maps, the rows the menu lists, the table
// the menu trip opens a row from, the files a map takes into the trip's
// overlay and the shell file itself. Argument: the item's placeholder list
// (mod/Data/Config/Shell/vrv_mymaps_list.cfg), which must equal the list of
// no map.
#include "MyMaps.h"
#include "AutoStart.h"
#include <cstdio>
#include <fstream>
#include <sstream>

static int failures = 0, checks = 0;
static void Check(bool ok, const char *what)
{
	++checks;
	if(!ok) { ++failures; std::printf("FAIL: %s\n", what); }
}

namespace fs = std::filesystem;

static void Make(const fs::path &file, int minutesAgo)
{
	fs::create_directories(file.parent_path());
	std::ofstream(file, std::ios::binary) << "map " << file.filename().string();
	fs::last_write_time(file, fs::file_time_type::clock::now() - std::chrono::minutes(minutesAgo));
}

static std::string Code(const std::string &text)
{
	std::istringstream in(text);
	std::string line, out;
	while(std::getline(in, line))
	{
		if(!line.empty() && line.back() == '\r') line.pop_back();
		if(line.compare(0, 2, "//") == 0 || line.empty()) continue;
		out += line + "\n";
	}
	return out;
}

int main(int argc, char **argv)
{
	using namespace vrv::mymaps;
	const fs::path addon = fs::temp_directory_path() / ("vrv-mymaps-" + std::to_string(GetCurrentProcessId())) / "addon";
	std::error_code ignored;
	fs::remove_all(addon.parent_path(), ignored);
	// Map Creator's new map, an editor save beside it in addon\, its autosave
	// copy, the Instant Action copy of it, an Instant Action copy alone, a
	// name the shell cannot take and a file that is not a map.
	for(const char *ext : { ".bzn", ".trn", ".ter", ".sky", ".inf" }) Make(addon / "VRV Maps" / "duel_map" / (std::string("duel_map") + ext), 30);
	Make(addon / "River.bzn", 10);
	Make(addon / "River.TER", 10);
	Make(addon / "River.TRN", 10);
	Make(addon / "River.SKY", 10);
	Make(addon / "River.vrvmeta", 10);
	Make(addon / "River.txt", 10);
	Make(addon / "River_autosave_01.bzn", 1);
	Make(addon / "Missions" / "Instant" / "VRV Skirmish" / "River" / "River.bzn", 2);
	Make(addon / "Missions" / "Instant" / "VRV Skirmish" / "solo" / "solo.bzn", 60);
	Make(addon / "my map.bzn", 90);
	Make(addon / "VRV Menu" / "vrv_play_values.cfg", 0);

	const auto rows = Rows(addon.wstring());
	Check(rows.size() == 5, "five maps: the Instant Action copy of a listed map is left out");
	if(rows.size() == 5)
	{
		Check(rows[0].rel == "River.bzn" && rows[1].rel == "VRV Maps/duel_map/duel_map.bzn" && rows[2].rel == "Missions/Instant/VRV Skirmish/solo/solo.bzn" &&
			rows[3].rel == "my map.bzn" && rows[4].rel == "River_autosave_01.bzn", "the player's saves newest first, the autosave copies after them");
		Check(rows[0].launch == "river.bzn" && rows[1].launch == "duel_map.bzn" && rows[4].launch == "river_autosave_01.bzn", "launch names in lower case");
		Check(rows[3].launch.empty() && rows[3].label.find("rename") != std::string::npos, "a name with a space is listed with a note, not launched");
		Check(rows[0].label.compare(0, 5, "River") == 0 && rows[1].label.find("addon/VRV Maps/duel_map") != std::string::npos, "labels: the name, then where it lies");
		Check(rows[0].label.find("-") != std::string::npos && rows[0].label.find(":") != std::string::npos, "labels carry the save's date and time");
		for(const auto &row : rows)
			if(!row.launch.empty())
				Check(vrv::autostart::Entry(vrv::autostart::Page::OpenMap, vrv::autostart::Mode::None, row.launch).find("Cmd(\"shell.single.launch " + row.launch + "\");") != std::string::npos,
					"every launch name is one the menu's entry opens");
	}

	// The table and the menu trip's pick of a row.
	const std::string table = Table(rows);
	Check(table.compare(0, std::strlen(kTABLE_HEAD), kTABLE_HEAD) == 0, "the table names its format");
	for(size_t i = 0; i < rows.size(); ++i)
		Check(_wcsicmp(Pick(addon.wstring(), table, static_cast<int>(i) + 1).c_str(), rows[i].file.c_str()) == 0, "row N opens the file row N showed");
	Check(Pick(addon.wstring(), table, 0).empty() && Pick(addon.wstring(), table, static_cast<int>(rows.size()) + 1).empty(), "no row 0, none past the end");
	Check(RowFromSelection(0) == 1 && RowFromSelection(6) == 7 && RowFromSelection(-1) == 0,
		"the list's 0-based selection is the table's 1..N row (a LISTBOX integer variable holds the index)");
	// The menu can show an older list than the table the trip reads (T-1010):
	// the row's stem, not its number, finds the map.
	const std::vector<Row> fewer(rows.begin() + 1, rows.end());
	const std::string oldList = ListFile(rows), newerTable = Table(fewer);
	const std::string oldStem = RowStem(oldList, 2);
	Check(oldStem == "duel_map" && TableRowByStem(newerTable, oldStem) == 1, "a row named by an older list finds its map by stem in the newer table");
	Check(Pick(addon.wstring(), "something else\nRiver.bzn\n", 1).empty(), "a table of another format opens nothing");
	Check(Pick(addon.wstring(), std::string(kTABLE_HEAD) + "\n../River.bzn\n", 1).empty() && Pick(addon.wstring(), std::string(kTABLE_HEAD) + "\nC:/x.bzn\n", 1).empty(),
		"a row outside the addon folder opens nothing");
	Check(Pick(addon.wstring(), std::string(kTABLE_HEAD) + "\nRiver.txt\n", 1).empty(), "only a .bzn opens");
	Check(Pick(addon.wstring(), std::string(kTABLE_HEAD) + "\r\nRiver.bzn\r\n", 1).size() > 0, "a table with CRLF still opens");
	fs::remove(addon / "VRV Maps" / "duel_map" / "duel_map.bzn");
	Check(Pick(addon.wstring(), table, 2).empty(), "a map deleted since the list was made opens nothing");

	// The files a map saved in this run takes into the trip's overlay.
	const auto river = Siblings((addon / "River.bzn").wstring());
	Check(river.size() == 5 && river[0].first == "river.bzn" && river[1].first == "river.sky" && river[2].first == "river.ter" && river[3].first == "river.trn" && river[4].first == "river.vrvmeta",
		"its map files under lower-case names; not the .txt, not the autosave copy");
	Check(Siblings((addon / "my map.bzn").wstring()).empty(), "a name the shell cannot take carries nothing");

	// Names.
	Check(Launch(L"C:\\a\\MyMap.bzn") == "mymap.bzn" && Launch(L"x\\a-b.bzn").empty() && Launch(L"x\\caf\u00e9.bzn").empty(), "bare names only");
	Check(Launch(L"x\\" + std::wstring(kNAME, L'a') + L".bzn").size() == static_cast<size_t>(kNAME) + 4 && Launch(L"x\\" + std::wstring(kNAME + 1, L'a') + L".bzn").empty(),
		"a name the entry can take (AutoStart.h: 40 with .bzn)");

	// The shell file.
	const std::string list = ListFile(rows);
	Check(list.find("CreateControl(\"VrvMyMaps\", \"WINDOW\")") != std::string::npos && list.find("UseVar(\"vrv.maps.open\");") != std::string::npos, "a root window and its variable");
	Check(list.find("AddTextItem(\"1\", \"River") != std::string::npos && list.find("AddTextItem(\"5\", \"River_autosave_01") != std::string::npos && list.find("AddTextItem(\"6\"") == std::string::npos,
		"one numbered row per map");
	Check(list.find("NotifyParent(\"ListBox::DblClick\", \"Open\");") != std::string::npos &&
		list.find("Cmd(\"vrv.play.trip " + std::to_string(kTRIP) + "\");\r\n\t\tCmd(\"shell.single.launch vrv_trip.bzn\");") != std::string::npos, "a double click opens the row by the trip");
	Check(list.find("UseVar(\"vrv.maps.portable.status\");") != std::string::npos && list.find("UseVar(\"vrv.maps.portable.dep1\");") != std::string::npos &&
		list.find("UseVar(\"vrv.maps.portable.dep2\");") != std::string::npos, "the list window shows the portable export status and dependency lines");
	Check(kEXPORT_TRIP == 13 && kEXPORT_TRIP != kTRIP, "the Export portable button has its own menu trip");
	Check(Quote("a\"b\\c\xe9") == "a?b?c?", "no quote, backslash or non-ASCII reaches the shell");
	std::vector<Row> many(kROWS + 3);
	Check(ListFile({}).find("NOSELECTION") != std::string::npos && ListFile({}).find("DblClick") == std::string::npos, "no map: a note, nothing to open");
	if(argc > 1)
	{
		std::ifstream in(argv[1], std::ios::binary);
		const std::string shipped((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
		Check(!shipped.empty() && Code(shipped) == Code(ListFile({})), "the item's placeholder is the list of no map (New-MainMenu.ps1 = MyMaps.h)");
	}
	fs::remove_all(addon.parent_path(), ignored);
	if(failures) { std::printf("FAIL: %d of %d My maps checks.\n", failures, checks); return 1; }
	std::printf("PASS: %d My maps checks.\n", checks);
	return 0;
}
