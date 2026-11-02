#pragma once
// The objective box (with the chat box) and the scoreboard switched off and
// on (T-501), on the Esc menu's VRV Screen page and on the network game's
// page. The game builds them from bzgame_info.cfg and bzgame_stats.cfg as it
// starts and shows them itself at every frame (seen 29.10.2026: a box
// deactivated from the DLL is back at the next UI tick, and a control made
// again under its name is not the one the game draws). So a switch takes
// effect at the next start of the game, the way the owner's own mods NO CHAT
// and NO CHAT&STATS do it: VRV writes its copies of the two files into the
// profile's addon\VRV Boxes (searched before the game's own), an empty
// bzgame_info.cfg (no objective box, no info box) and the game's
// bzgame_stats.cfg with the switched-off parts moved off the screen.
//
// The chat box of a network game stands where the objective box does (both
// right of centre), so one switch is both; its "Say:" line goes with it, as
// in NO CHAT.
#include <cstdio>
#include <cstring>
#include <string>

namespace vrv { namespace hudboxes {

// 1 shows, 0 hides; VRV's variables (vrv_heal_vars.cfg).
static const char *const kOBJECTIVE_VAR = "vrv.boxes.objective";
static const char *const kSTATS_VAR = "vrv.boxes.stats";

// The player's switches in the profile (VRV-boxes.txt): a first line, then
// "<objective> <stats>". Both shown when the file is missing or not VRV's.
struct Preferences { int objective = 1, stats = 1; };
static inline bool operator==(const Preferences &a, const Preferences &b) { return a.objective == b.objective && a.stats == b.stats; }
static inline bool operator!=(const Preferences &a, const Preferences &b) { return !(a == b); }
static const char *const kFILE_HEAD = "VRV-boxes 1";
static inline std::string Text(const Preferences &p)
{
	char line[64];
	snprintf(line, sizeof(line), "%s\n%d %d\n", kFILE_HEAD, p.objective ? 1 : 0, p.stats ? 1 : 0);
	return line;
}
static inline bool Parse(const std::string &text, Preferences &p)
{
	p = Preferences();
	const size_t end = text.find('\n');
	std::string first = text.substr(0, end);
	if(!first.empty() && first.back() == '\r') first.pop_back();
	if(first != kFILE_HEAD || end == std::string::npos) return false;
	int objective = 1, stats = 1;
	if(sscanf_s(text.c_str() + end + 1, "%d %d", &objective, &stats) != 2 || (objective != 0 && objective != 1) || (stats != 0 && stats != 1)) return false;
	p.objective = objective;
	p.stats = stats;
	return true;
}
// A variable's value as a switch: anything but 0 shows.
static inline int Switch(int value) { return value == 0 ? 0 : 1; }

// VRV's copies: the folder under the profile's addon, the files' names and
// their first line (a file without it is not VRV's and stays).
static const wchar_t *const kFOLDER = L"VRV Boxes";
static const char *const kINFO_FILE = "bzgame_info.cfg";
static const char *const kSTATS_FILE = "bzgame_stats.cfg";
static const char *const kMARK = "// VRV: ";

// The StatsPanel's parts under each switch. The scoreboard: the time line,
// its backdrop and the eight columns with their titles; the chat: its list
// and the "Say:" line below it (aligned to the list).
static const char *const kCHAT_PARTS[] = { "Messages", "ChatLineIdentifier", "GameChatEdit" };
static const char *const kSCORE_PARTS[] = {
	"TimeMessage", "BackDrop",
	"ColumnTitle0", "ColumnTitle1", "ColumnTitle2", "ColumnTitle3", "ColumnTitle4", "ColumnTitle5", "ColumnTitle6", "ColumnTitle7",
	"ScoreColumn0", "ScoreColumn1", "ScoreColumn2", "ScoreColumn3", "ScoreColumn4", "ScoreColumn5", "ScoreColumn6", "ScoreColumn7",
};
static const int kCHAT_COUNT = static_cast<int>(sizeof(kCHAT_PARTS) / sizeof(kCHAT_PARTS[0]));
static const int kSCORE_COUNT = static_cast<int>(sizeof(kSCORE_PARTS) / sizeof(kSCORE_PARTS[0]));

// bzgame_info.cfg: empty but for VRV's line while the objective box is off;
// "" (no VRV file, the game's own) while it is on.
static inline std::string InfoFile(const Preferences &p)
{
	return p.objective ? std::string() : std::string(kMARK) + "the objective box switched off (VRV-boxes.txt, T-501).\r\n";
}

// One part of the StatsPanel, a CreateControl one tab in, moved off the
// screen as NO CHAT does: Position(999, 0), Size(1, 1). False when the part
// or its Position/Size is not there.
static inline bool Park(std::string &text, const char *name)
{
	const std::string head = std::string("\n\tCreateControl(\"") + name + "\",";
	const size_t at = text.find(head);
	if(at == std::string::npos) return false;
	const size_t end = text.find("\n\t}", at + head.size());
	if(end == std::string::npos) return false;
	struct Line { const char *start; const char *value; };
	for(const Line &line : { Line{ "\n\t\tPosition(", "999, 0" }, Line{ "\n\t\tSize(", "1, 1" } })
	{
		const size_t from = text.find(line.start, at);
		if(from == std::string::npos || from > end) return false;
		const size_t open = from + strlen(line.start);
		const size_t close = text.find(')', open);
		if(close == std::string::npos || close > end || text.find('\n', open) < close) return false;
		text.replace(open, close - open, line.value);
	}
	return true;
}

// bzgame_stats.cfg from the game's own text: "" while both are on (no VRV
// file), else the text with the switched-off parts parked and VRV's first
// line. False when the game's file is not the one VRV knows (a part missing).
static inline bool StatsFile(const std::string &stock, const Preferences &p, std::string &out)
{
	out.clear();
	if(p.objective && p.stats) return true;
	std::string text = stock;
	if(!p.objective) for(const char *name : kCHAT_PARTS) if(!Park(text, name)) return false;
	if(!p.stats) for(const char *name : kSCORE_PARTS) if(!Park(text, name)) return false;
	out = std::string(kMARK) + "the game's bzgame_stats.cfg with " + (!p.objective && !p.stats ? "the chat box and the scoreboard" : !p.objective ? "the chat box" : "the scoreboard") +
		" moved off the screen (VRV-boxes.txt, T-501).\r\n" + text;
	return true;
}

} }
