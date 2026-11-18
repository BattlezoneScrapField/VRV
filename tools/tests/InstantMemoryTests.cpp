// Instant Action memory (src/shared/InstantMemory.h, T-836) without the game:
// the file a launched game writes, what the menu reads back from it, what a
// game without that map keeps, and the placeholder. Argument: the item's
// placeholder (mod/Data/Config/Shell/vrv_instant_values.cfg), which must be
// kPLACEHOLDER byte for byte.
#include "InstantLaunch.h"
#include "InstantMemory.h"
#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <iterator>
#include <set>
#include <sstream>
#include <vector>

static int failures = 0, checks = 0;
static void Check(bool ok, const char *what)
{
	++checks;
	if(!ok) { ++failures; std::printf("FAIL: %s\n", what); }
}

static size_t Count(const std::string &text, const std::string &part)
{
	size_t n = 0;
	for(size_t at = text.find(part); at != std::string::npos; at = text.find(part, at + 1)) ++n;
	return n;
}

int main(int argc, char **argv)
{
	using namespace vrv::instantmemory;

	// The screen as a player launched it: a map, difficulty, forces, page 2's
	// aces and computers, VRV's match switches and Scion against Hadean. In
	// the mission the screen's own variables read 0 and "" (T-857, measured);
	// the engine's copy of the launch carries the map, difficulty and forces.
	std::map<std::string, int> ints;
	for(const auto &name : IntVars()) ints[name] = 0;
	ints["options.instant.int30"] = -1;
	ints["options.instant.bool5"] = 35;
	ints["options.instant.bool21"] = 1;
	ints["options.instant.int4"] = 102;
	ints["options.instant.int31"] = 99;
	ints["vrv.match.doublehp"] = 1;
	ints["vrv.match.enhanceaiweapons"] = 1;
	ints["options.instant.myraceidx"] = 2;
	ints["options.instant.hisraceidx"] = 1;
	ints["options.instant.bool20"] = 7; // the Esc menu's, not this screen's
	std::map<std::string, std::string> strings = {
		{ "options.instant.string0", "VSR_" },
		{ "options.instant.string1", "bad name; Cmd(\"quit\")" },
	};
	int asked = 0;
	std::set<std::string> askedShell;
	const auto getInt = [&](const char *name) { ++asked; if(!std::strncmp(name, "shell.", 6)) askedShell.insert(name); const auto it = ints.find(name); return it == ints.end() ? 0 : it->second; };
	const auto getString = [&](const char *name) { if(!std::strncmp(name, "shell.", 6)) askedShell.insert(name); const auto it = strings.find(name); return it == strings.end() ? std::string() : it->second; };
	Launched launch;
	launch.map = "Wireless.bzn";
	launch.difficulty = 2;
	launch.computerForce = 1;
	launch.playerForce = 2;
	const Values v = Capture(getInt, getString, launch);
	Check(v.map == "Wireless.bzn" && v.myRace == 2 && v.hisRace == 1, "the launched map and both races are captured");
	Check(v.ints.at("shell.instant.difficulty") == 2 && v.ints.at("shell.instant.computerforce") == 1 && v.ints.at("shell.instant.playerforce") == 2,
		"Hard and the forces come from the engine's launch, not the screen's variables that read 0 in the mission");
	Check(askedShell.empty(), "the screen's own variables are never read in the mission");
	Check(v.ints.size() == IntVars().size() && !v.ints.count("options.instant.bool20"), "every screen variable is captured, the Esc menu's bool20 is not");
	Check(v.strings.count("options.instant.string0") && !v.strings.count("options.instant.string1"), "a string the shell cannot quote is left out");

	// A launch the engine did not keep (another build) or out of the screen's
	// range: those lines stay out, the screen's start values hold.
	{
		const Values unknown = Capture(getInt, getString, Launched());
		const std::string none = Text(unknown);
		Check(unknown.map.empty() && !unknown.ints.count("shell.instant.difficulty") && !unknown.ints.count("shell.instant.computerforce") && !unknown.ints.count("shell.instant.playerforce"),
			"an unknown launch writes no map, difficulty or forces");
		Check(none.find("shell.instant.") == std::string::npos && none.find("VrvIaRaceSet") == std::string::npos && none.find("Cmd(\"options.instant.bool5 35\");") != std::string::npos,
			"its file keeps the other settings without a map or races");
		Launched odd;
		odd.map = "../x.bzn";
		odd.difficulty = 3;
		odd.computerForce = -1;
		odd.playerForce = 7;
		const Values bad = Capture(getInt, getString, odd);
		Check(bad.map.empty() && !bad.ints.count("shell.instant.difficulty") && !bad.ints.count("shell.instant.computerforce") && !bad.ints.count("shell.instant.playerforce"),
			"a path or a value outside 0..2 is not remembered");
	}

	const std::string text = Text(v);
	Check(text.rfind(kHEADER, 0) == 0, "the file starts with VRV's header");
	const size_t map = text.find("Cmd(\"shell.instant.name 'Wireless.bzn'\");"), sel = text.find("cmd(\"shell.instant.loadDataSelChanged\");"),
		diff = text.find("Cmd(\"shell.instant.difficulty 2\");"), race = text.find("UseVar(\"options.instant.myraceidx\")");
	Check(map != std::string::npos && sel > map && diff > sel && race > diff, "the map is chosen first, its .inf runs, then the player's values, then the races");
	Check(text.find("Cmd(\"options.instant.int30 -1\");") != std::string::npos && text.find("Cmd(\"options.instant.int31 99\");") != std::string::npos &&
		text.find("Cmd(\"shell.instant.computerforce 1\");") != std::string::npos && text.find("Cmd(\"shell.instant.playerforce 2\");") != std::string::npos,
		"negative values, the last computer race and both forces are written");
	Check(text.find("bool20") == std::string::npos && text.find("quit") == std::string::npos, "nothing outside the screen's variables reaches the file");
	Check(Count(text, "SetSelected(") == 2 && text.find("SetSelected(2);") < text.find("SetSelected(1);"), "the hidden lists select Scion for the player and Hadean for the computer");
	Check(text.find("Cmd(\"iface.activate VrvIaRaceSet\");") < text.find("Cmd(\"iface.deactivate VrvIaRaceSet\");") &&
		text.find("Position(3000, 3000);") != std::string::npos, "the race window is off the screen and only shown for an instant");
	Check(Count(text, "{") == Count(text, "}"), "the file's braces balance");
	bool ascii = true;
	for(char c : text) ascii = ascii && c > 0 && c < 127;
	Check(ascii, "the shell reads ANSI: the file is plain ASCII");

	// Read back: the same values and the same file.
	const Values back = Parse(text);
	Check(back.map == v.map && back.ints == v.ints && back.strings == v.strings && back.myRace == 2 && back.hisRace == 1, "Parse reads back every value");
	Check(Text(back) == text, "a file read and written again is the same file");
	Check(Sanitized(text, [](const std::string &) { return true; }) == text, "a map the game finds keeps the whole file");

	// A new player's game without the owner's map: the settings stay, the
	// map and the races (rows of that map's lists) go.
	const std::string without = Sanitized(text, [](const std::string &name) { return name != "Wireless.bzn"; });
	Check(without.find("shell.instant.name") == std::string::npos && without.find("loadDataSelChanged") == std::string::npos, "a map the game cannot find is dropped");
	Check(without.find("VrvIaRaceSet") == std::string::npos && without.find("Cmd(\"shell.instant.difficulty 2\");") != std::string::npos,
		"its races go with it, the other settings stay");

	// Foreign, empty and hostile files.
	Check(Sanitized("", [](const std::string &) { return true; }) == kPLACEHOLDER, "no file is the placeholder");
	Check(Sanitized("Cmd(\"shell.instant.difficulty 2\");\r\n", [](const std::string &) { return true; }) == kPLACEHOLDER, "a file VRV did not write is the placeholder");
	const std::string hostile = std::string(kHEADER) + "\r\nCmd(\"game.quit 1\");\r\nExec(\"other.cfg\");\r\nCmd(\"shell.instant.name '../x.bzn'\");\r\n"
		"Cmd(\"options.instant.int3 12abc\");\r\nCmd(\"options.instant.int3 99999999999\");\r\nCmd(\"options.instant.int2 5\");\r\n"
		"UseVar(\"options.instant.myraceidx\");\r\nSetSelected(9);\r\n";
	const std::string clean = Sanitized(hostile, [](const std::string &) { return true; });
	Check(clean.find("quit") == std::string::npos && clean.find("other.cfg") == std::string::npos && clean.find("x.bzn") == std::string::npos,
		"commands, files and paths outside the screen are dropped");
	Check(clean.find("int3") == std::string::npos && clean.find("Cmd(\"options.instant.int2 5\");") != std::string::npos && clean.find("SetSelected") == std::string::npos,
		"bad numbers and rows are dropped, a good value stays");
	Check(Sanitized(std::string(kHEADER) + "\r\n", [](const std::string &) { return true; }) == kPLACEHOLDER, "a header with nothing under it is the placeholder");
	Check(SafeMap("a.BZN") && !SafeMap(".bzn") && !SafeMap("x.ter") && !SafeMap("a b.bzn") && !SafeMap(std::string(60, 'm') + ".bzn"),
		"only short plain .bzn names are maps");

	// The item's placeholder.
	if(argc > 1)
	{
		std::ifstream in(argv[1], std::ios::binary);
		std::stringstream file;
		file << in.rdbuf();
		Check(in.good() || in.eof(), "the item's placeholder can be read");
		Check(file.str() == kPLACEHOLDER, "the item's placeholder is kPLACEHOLDER byte for byte");
		Check(Sanitized(file.str(), [](const std::string &) { return true; }) == kPLACEHOLDER, "the placeholder stays the placeholder");
	}
	else Check(false, "the item's placeholder is given");
	Check(asked == 3 * (static_cast<int>(IntVars().size()) - 3 + 2), "each Capture asks each other variable once");

	// T-857: the engine's launched name (InstantLaunch.h) through the two
	// reviewed routines, in a fake x86 image.
	{
		using namespace vrv::instantlaunch;
		static_assert(sizeof(void *) == 4, "the fixture models the x86 game image");
		std::vector<unsigned char> image(kGET_NAME + 16, 0x90);
		std::vector<wchar_t> name(kNAME_CHARS, 0);
		const std::wstring launched = L"braveliltoaster.bzn";
		std::copy(launched.begin(), launched.end(), name.begin());
		const std::uint32_t at = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(name.data()));
		const unsigned char set[] = { 0x51, 0x68, 0x04, 0x01, 0x00, 0x00, 0x68 };
		std::copy(std::begin(set), std::end(set), image.begin() + kSET_NAME);
		std::memcpy(image.data() + kSET_NAME + sizeof(set), &at, 4);
		image[kGET_NAME] = 0xb8;
		std::memcpy(image.data() + kGET_NAME + 1, &at, 4);
		image[kGET_NAME + 5] = 0xc3;
		Check(LaunchedName(image.data(), name.data()) == "braveliltoaster.bzn", "the launched name is read through the reviewed routines");
		Check(LaunchedName(nullptr, name.data()).empty() && LaunchedName(image.data(), nullptr).empty(), "no image or no buffer, no name");
		std::vector<wchar_t> other(kNAME_CHARS, 0);
		Check(LaunchedName(image.data(), other.data()).empty(), "routines naming another buffer are refused");
		image[kSET_NAME + 2] = 0x05;
		Check(LaunchedName(image.data(), name.data()).empty(), "another build's copy is refused");
		image[kSET_NAME + 2] = 0x04;
		image[kGET_NAME + 5] = 0x90;
		Check(LaunchedName(image.data(), name.data()).empty(), "another build's getter is refused");
		image[kGET_NAME + 5] = 0xc3;
		const std::uint32_t shifted = at + 2;
		std::memcpy(image.data() + kGET_NAME + 1, &shifted, 4);
		Check(LaunchedName(image.data(), name.data()).empty(), "a getter returning another address is refused");
		std::memcpy(image.data() + kGET_NAME + 1, &at, 4);
		Check(LaunchedName(image.data(), name.data()) == "braveliltoaster.bzn", "the restored routines read again");
		name[3] = 0x0444;
		Check(LaunchedName(image.data(), name.data()).empty(), "a name that is not plain ASCII is refused");
		std::fill(name.begin(), name.end(), wchar_t(0));
		Check(LaunchedName(image.data(), name.data()).empty(), "nothing launched, no name");
	}

	std::printf("%s: %d checks, %d failed\n", failures ? "FAIL" : "PASS", checks, failures);
	return failures ? 1 : 0;
}
