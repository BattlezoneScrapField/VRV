// The objective box's and the scoreboard's switches without the game (T-501,
// HudBoxes.h): the profile's VRV-boxes.txt and VRV's copies of the game's
// bzgame_info.cfg and bzgame_stats.cfg.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iterator>
#include <string>
#include "HudBoxes.h"

using namespace vrv::hudboxes;
static int checks;
static void Check(bool ok, const char *label) { ++checks; if(!ok) { std::fprintf(stderr, "FAIL: %s\n", label); std::exit(1); } }

// A StatsPanel part's Position and Size lines, "" when it is not there.
static std::string Geometry(const std::string &text, const char *name)
{
	const size_t at = text.find(std::string("\n\tCreateControl(\"") + name + "\",");
	if(at == std::string::npos) return std::string();
	const size_t end = text.find("\n\t}", at);
	const size_t position = text.find("\n\t\tPosition(", at), size = text.find("\n\t\tSize(", at);
	if(position > end || size > end) return std::string();
	return text.substr(position + 3, text.find(')', position) - position - 2) + " " + text.substr(size + 3, text.find(')', size) - size - 2);
}

int main(int argc, char **argv)
{
	// Test-HudBoxes.ps1: the parts, to match against the game's file.
	if(argc > 1 && !std::strcmp(argv[1], "parts"))
	{
		for(const char *name : kCHAT_PARTS) std::printf("chat %s\n", name);
		for(const char *name : kSCORE_PARTS) std::printf("scores %s\n", name);
		return 0;
	}
	// The profile's file.
	Preferences p;
	Check(p.objective == 1 && p.stats == 1, "both shown by default");
	p.objective = 0;
	Check(Text(p) == "VRV-boxes 1\n0 1\n", "the file: a head line and both switches");
	Preferences back;
	Check(Parse(Text(p), back) && back == p, "the file reads back");
	Check(Parse("VRV-boxes 1\r\n1 0\r\n", back) && back.objective == 1 && back.stats == 0, "Windows line ends");
	Check(!Parse("VRV-hud 1\n0 0\n", back) && back.objective == 1 && back.stats == 1, "another file: both shown");
	Check(!Parse("VRV-boxes 1\n0 2\n", back) && back == Preferences(), "a value not 0 or 1: both shown");
	Check(!Parse("VRV-boxes 1\n0\n", back) && back == Preferences(), "a switch missing: both shown");
	Check(!Parse("", back) && back == Preferences(), "an empty file: both shown");
	Check(Switch(0) == 0 && Switch(1) == 1 && Switch(-3) == 1 && Switch(7) == 1, "a variable: only 0 hides");
	for(int i = 0; i < kCHAT_COUNT; ++i) for(int k = 0; k < kSCORE_COUNT; ++k) Check(std::strcmp(kCHAT_PARTS[i], kSCORE_PARTS[k]) != 0, "each part under one switch");
	Check(kCHAT_COUNT == 3 && kSCORE_COUNT == 18, "the chat's 3 parts, the scoreboard's 18");

	// bzgame_info.cfg: VRV's line only while the box is off.
	Preferences on, objectiveOff, statsOff, bothOff;
	objectiveOff.objective = 0; statsOff.stats = 0; bothOff.objective = bothOff.stats = 0;
	Check(InfoFile(on).empty() && InfoFile(statsOff).empty(), "the objective box on: the game's own bzgame_info.cfg");
	const std::string info = InfoFile(objectiveOff);
	Check(!info.compare(0, std::strlen(kMARK), kMARK) && info.find("CreateControl") == std::string::npos && info == InfoFile(bothOff),
		"the objective box off: an empty bzgame_info.cfg but for VRV's line");

	// bzgame_stats.cfg: a small panel in the game's layout, then the game's
	// own file when the test is given it.
	const std::string small =
		"CreateControl(\"StatsPanel\", \"WINDOW\")\r\n{\r\n"
		"\tCreateControl(\"Messages\", \"LISTBOX\")\r\n\t{\r\n\t\tGeometry(\"RIGHT\", \"VCENTRE\");\r\n\t\tPosition(-20, 10);\r\n\t\tSize(200, 110);\r\n"
		"\t\tCellSize(200, 11);\r\n\t\tItemConfig()\r\n\t\t{\r\n\t\t\tStyle(\"TRANSPARENT\");\r\n\t\t}\r\n\t}\r\n"
		"\tCreateControl(\"Other\", \"STATIC\")\r\n\t{\r\n\t\tPosition(5, 5);\r\n\t\tSize(10, 10);\r\n\t}\r\n}\r\n";
	std::string out = "x";
	Check(StatsFile(small, on, out) && out.empty(), "both on: the game's own bzgame_stats.cfg");
	Check(!StatsFile(small, objectiveOff, out) && out.empty(), "a file without every chat part is not the game's: no copy");
	std::string text = small;
	Check(Park(text, "Messages") && Geometry(text, "Messages") == "Position(999, 0) Size(1, 1)", "a part moved off the screen, NO CHAT's way");
	Check(text.find("CellSize(200, 11)") != std::string::npos && Geometry(text, "Other") == "Position(5, 5) Size(10, 10)", "only its own Position and Size");
	Check(text.size() == small.size() - std::strlen("-20, 10") + std::strlen("999, 0") - std::strlen("200, 110") + std::strlen("1, 1"), "nothing else changed");
	Check(!Park(text, "Nothing"), "a part not in the file");
	std::string noSize = "\r\n\tCreateControl(\"A\", \"STATIC\")\r\n\t{\r\n\t\tPosition(1, 2);\r\n\t}\r\n\tCreateControl(\"B\", \"STATIC\")\r\n\t{\r\n\t\tSize(3, 4);\r\n\t}\r\n";
	Check(!Park(noSize, "A"), "a part without its own Size: not taken from the next part");

	if(argc > 1)
	{
		std::ifstream in(argv[1], std::ios::binary);
		const std::string stock((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
		Check(stock.find("CreateControl(\"StatsPanel\"") != std::string::npos, "the game's bzgame_stats.cfg read");
		for(const Preferences &prefs : { objectiveOff, statsOff, bothOff })
		{
			Check(StatsFile(stock, prefs, out) && !out.compare(0, std::strlen(kMARK), kMARK), "a copy of the game's file with VRV's line");
			const std::string body = out.substr(out.find('\n') + 1);
			Check(body.size() < stock.size() + 400 && body.find("CreateControl(\"WaitingForNewClient\"") != std::string::npos, "the rest of the game's file kept");
			for(const char *name : kCHAT_PARTS)
				Check((Geometry(body, name) == "Position(999, 0) Size(1, 1)") == !prefs.objective && Geometry(body, name) == (prefs.objective ? Geometry(stock, name) : Geometry(body, name)),
					"the chat's parts off the screen only while the objective box is off");
			for(const char *name : kSCORE_PARTS)
				Check((Geometry(body, name) == "Position(999, 0) Size(1, 1)") == !prefs.stats && Geometry(body, name) == (prefs.stats ? Geometry(stock, name) : Geometry(body, name)),
					"the scoreboard's parts off the screen only while it is off");
		}
	}
	std::printf("PASS %d\n", checks);
	return 0;
}
