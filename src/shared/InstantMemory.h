#ifndef VRV_INSTANT_MEMORY_H
#define VRV_INSTANT_MEMORY_H

// Instant Action as the player last launched it (T-836). The screen sets its
// difficulty and forces back to 0 each time it opens and the engine forgets
// the rest at exit, so VRV writes the launched settings into the profile's
// addon\VRV Menu\vrv_instant_values.cfg at the start of that game; the screen
// runs the file after its own start (tools/New-InstantPages.ps1). The file
// lives in the menu folder, so tools/Import-CurrentAsDefaults.ps1 takes it
// into a new player's defaults with the rest of the menu.
//
// Only an Instant Action launch writes it: the screen's Launch sets
// vrv.ia.pending, a PLAY NOW roll (vrv.play.pending) and a network game never
// do. The file names the map; the settings are put back after that map is
// selected, so a map's own .inf values are what the player had on it. A map
// the game cannot find drops the map and the races (Sanitized): a new player
// without the owner's own maps keeps the settings and the default map.
//
// The engine's race lists cannot be written by Cmd (CONST to the console); a
// hidden list of VRV's own on the same variable can (T-672, probe 5).
//
// T-857: the map, the difficulty and the forces come from the engine's own
// copy of the launch (Launched below), not from the screen's variables,
// which the mission reads empty.

#include <cstdio>
#include <cstdlib>
#include <functional>
#include <map>
#include <string>
#include <vector>

namespace vrv { namespace instantmemory {

static const char kFILE[] = "vrv_instant_values.cfg";
static const char kPENDING[] = "vrv.ia.pending";
static const char kHEADER[] = "// VRV writes this file: Instant Action as the player last launched it (T-836).";
static const char kPLACEHOLDER[] =
	"// VRV writes this file: Instant Action as the player last launched it (T-836).\r\n"
	"// No Instant Action game was launched in this profile yet.\r\n";
static const char kRACE_WINDOW[] = "VrvIaRaceSet";
static const int kRACES = 4;

struct Values
{
	std::string map;
	std::map<std::string, int> ints;
	std::map<std::string, std::string> strings;
	int myRace = -1, hisRace = -1;
};

// The screen's own settings and page 2's (hover aces, computer races and
// alliances). bool20 and on belong to the Esc menu's VRV Orders and the keys
// (vrv_menu_values.cfg), bool21 is Computer Scrap on this screen.
inline const std::vector<std::string> &IntVars()
{
	static const std::vector<std::string> vars = [] {
		std::vector<std::string> v = { "shell.instant.difficulty", "shell.instant.computerforce", "shell.instant.playerforce" };
		for(int i = 0; i < 20; ++i) v.push_back("options.instant.bool" + std::to_string(i));
		v.push_back("options.instant.bool21");
		for(int i = 0; i < 32; ++i) v.push_back("options.instant.int" + std::to_string(i));
		for(const char *k : { "doublehp", "doubleammo", "concurrentextractor", "enhanceaiweapons" }) v.push_back(std::string("vrv.match.") + k);
		return v;
	}();
	return vars;
}
inline const std::vector<std::string> &StringVars()
{
	static const std::vector<std::string> vars = { "options.instant.string0", "options.instant.string1", "options.instant.string2", "options.instant.string3" };
	return vars;
}
inline bool Known(const std::vector<std::string> &vars, const std::string &name)
{
	for(const auto &v : vars) if(v == name) return true;
	return false;
}

// Text the shell can carry inside quotes: letters, digits and . _ - only.
inline bool SafeText(const std::string &s, size_t limit)
{
	if(s.size() > limit) return false;
	for(char c : s)
		if(!((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '.' || c == '_' || c == '-')) return false;
	return true;
}
inline bool SafeMap(const std::string &s)
{
	if(s.size() < 5 || !SafeText(s, 63)) return false;
	std::string tail = s.substr(s.size() - 4);
	for(char &c : tail) if(c >= 'A' && c <= 'Z') c = static_cast<char>(c - 'A' + 'a');
	return tail == ".bzn";
}

// What the engine kept of the launch (InstantLaunch.h, T-857): by the time
// the launched mission starts, the screen's own variables (the map, the
// difficulty, the forces) read "" and 0 - four Hard games were remembered as
// Easy without a map. The map shell.instant.launch copied and the SDK's
// GetInstantDifficulty, GetInstantCompForce and GetInstantMyForce stand in.
// An unsafe map or a value outside the screen's 0..2 is not known: its line
// stays out and the screen's own start value holds.
struct Launched
{
	std::string map;
	int difficulty = -1, computerForce = -1, playerForce = -1;
};

inline Values Capture(const std::function<int(const char *)> &getInt, const std::function<std::string(const char *)> &getString, const Launched &launched)
{
	Values v;
	if(SafeMap(launched.map)) v.map = launched.map;
	for(const auto &name : IntVars())
	{
		const int *shell = name == "shell.instant.difficulty" ? &launched.difficulty
			: name == "shell.instant.computerforce" ? &launched.computerForce
			: name == "shell.instant.playerforce" ? &launched.playerForce : nullptr;
		if(!shell) v.ints[name] = getInt(name.c_str());
		else if(*shell >= 0 && *shell <= 2) v.ints[name] = *shell;
	}
	for(const auto &name : StringVars())
	{
		const std::string text = getString(name.c_str());
		if(SafeText(text, 40)) v.strings[name] = text;
	}
	v.myRace = getInt("options.instant.myraceidx");
	v.hisRace = getInt("options.instant.hisraceidx");
	return v;
}

inline std::string RaceList(const char *name, const char *var, int row)
{
	std::string out = std::string("\tCreateControl(\"") + name + "\", \"LISTBOX\")\r\n\t{\r\n\t\tColorGroup(\"LISTBOX\");\r\n\t\tGeometry(\"LEFT\", \"TOP\");\r\n";
	out += "\t\tSize(20, 44);\r\n\t\tCellSize(20, 11);\r\n\t\tFont(\"TINY\");\r\n";
	out += std::string("\t\tUseVar(\"") + var + "\");\r\n";
	for(int i = 0; i < kRACES; ++i) out += "\t\tAddTextItem(\"" + std::to_string(i) + "\", \"" + std::to_string(i) + "\");\r\n";
	out += "\t\tSetSelected(" + std::to_string(row) + ");\r\n\t}\r\n";
	return out;
}

// The file the screen runs when it opens: the map first (its .inf sets the
// map's defaults), then the player's values over them, then the races.
inline std::string Text(const Values &v)
{
	std::string out = std::string(kHEADER) + "\r\n";
	if(!v.map.empty())
	{
		out += "Cmd(\"shell.instant.name '" + v.map + "'\");\r\n";
		out += "cmd(\"shell.instant.loadDataSelChanged\");\r\n";
	}
	char line[160];
	for(const auto &name : IntVars())
	{
		const auto it = v.ints.find(name);
		if(it == v.ints.end()) continue;
		sprintf_s(line, "Cmd(\"%s %d\");\r\n", name.c_str(), it->second);
		out += line;
	}
	for(const auto &name : StringVars())
	{
		const auto it = v.strings.find(name);
		if(it == v.strings.end() || !SafeText(it->second, 40)) continue;
		out += "Cmd(\"" + name + " '" + it->second + "'\");\r\n";
	}
	const bool mine = v.myRace >= 0 && v.myRace < kRACES, theirs = v.hisRace >= 0 && v.hisRace < kRACES;
	if(!v.map.empty() && (mine || theirs))
	{
		out += std::string("CreateControl(\"") + kRACE_WINDOW + "\", \"WINDOW\")\r\n{\r\n\tGeometry(\"LEFT\", \"TOP\");\r\n\tPosition(3000, 3000);\r\n";
		out += "\tSize(44, 44);\r\n\tStyle(\"TRANSPARENT\", \"INERT\");\r\n";
		if(mine) out += RaceList("Mine", "options.instant.myraceidx", v.myRace);
		if(theirs) out += RaceList("Theirs", "options.instant.hisraceidx", v.hisRace);
		out += "}\r\n";
		out += std::string("Cmd(\"iface.activate ") + kRACE_WINDOW + "\");\r\n";
		out += std::string("Cmd(\"iface.deactivate ") + kRACE_WINDOW + "\");\r\n";
	}
	return out;
}

// The values a file holds; anything else in it is ignored.
inline Values Parse(const std::string &text)
{
	Values v;
	size_t start = 0;
	const char *raceVar = nullptr;
	while(start < text.size())
	{
		size_t end = text.find('\n', start);
		if(end == std::string::npos) end = text.size();
		std::string line = text.substr(start, end - start);
		start = end + 1;
		while(!line.empty() && (line.back() == '\r' || line.back() == ' ' || line.back() == '\t')) line.pop_back();
		size_t lead = 0;
		while(lead < line.size() && (line[lead] == ' ' || line[lead] == '\t')) ++lead;
		line.erase(0, lead);
		if(line.rfind("UseVar(\"options.instant.myraceidx\")", 0) == 0) { raceVar = "mine"; continue; }
		if(line.rfind("UseVar(\"options.instant.hisraceidx\")", 0) == 0) { raceVar = "theirs"; continue; }
		if(line.rfind("SetSelected(", 0) == 0 && raceVar)
		{
			const int row = atoi(line.c_str() + 12);
			if(row >= 0 && row < kRACES) (std::string(raceVar) == "mine" ? v.myRace : v.hisRace) = row;
			raceVar = nullptr;
			continue;
		}
		if(line.rfind("Cmd(\"", 0) != 0 || line.size() < 9 || line.compare(line.size() - 3, 3, "\");") != 0) continue;
		const std::string body = line.substr(5, line.size() - 8);
		const size_t space = body.find(' ');
		if(space == std::string::npos) continue;
		const std::string name = body.substr(0, space), value = body.substr(space + 1);
		if(value.size() >= 2 && value.front() == '\'' && value.back() == '\'')
		{
			const std::string quoted = value.substr(1, value.size() - 2);
			if(name == "shell.instant.name" && SafeMap(quoted)) v.map = quoted;
			else if(Known(StringVars(), name) && SafeText(quoted, 40)) v.strings[name] = quoted;
			continue;
		}
		if(!Known(IntVars(), name) || value.empty()) continue;
		bool number = true;
		for(size_t i = 0; i < value.size(); ++i) number = number && ((value[i] >= '0' && value[i] <= '9') || (i == 0 && value[i] == '-'));
		if(number && value != "-" && value.size() < 10) v.ints[name] = atoi(value.c_str());
	}
	return v;
}

// The file as the menu should run it in this game: a map the game cannot find
// is dropped with its races, the rest kept. An empty or foreign file is the
// placeholder.
inline std::string Sanitized(const std::string &text, const std::function<bool(const std::string &)> &mapExists)
{
	if(text.rfind(kHEADER, 0) != 0) return kPLACEHOLDER;
	Values v = Parse(text);
	if(!v.map.empty() && !mapExists(v.map)) { v.map.clear(); v.myRace = v.hisRace = -1; }
	if(v.map.empty() && v.ints.empty() && v.strings.empty()) return kPLACEHOLDER;
	return Text(v);
}

} }

#endif
