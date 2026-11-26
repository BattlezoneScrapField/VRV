#pragma once
// /fast and /mpi-fast: start the PLAY NOW or MPI NOW game as the game starts.
//
// The game takes no flags of its own, but VRV's map preparation mission runs
// at every start and sees the command line (Steam appends the launch
// options). It mounts vrv_autostart.cfg with the session it prepares, in
// front of the packaged one. The file defines the hidden control
// VrvAutoStart, which the main screen activates whenever it shows: armed, it
// waits a moment and runs the prepared start; disarmed (the packaged file,
// and this one once the first mission has begun, WorkshopBootstrap.cpp) it
// does nothing. Activating a start while the menu is still being built ended
// the game without a log line. No script runs anywhere.
#include <string>

namespace vrv { namespace autostart {

enum class Mode { None, PlayNow, MpiNow };
static const char kFILE[] = "vrv_autostart.cfg";

// Words of the command line: blanks separate, double quotes group.
template<class Take> inline void CommandWords(const std::wstring &line, Take take)
{
	std::wstring word;
	bool quoted = false;
	auto emit = [&]() {
		std::wstring w;
		for(wchar_t c : word) w += (c >= L'A' && c <= L'Z') ? static_cast<wchar_t>(c + 32) : c;
		const bool option = !w.empty() && (w[0] == L'/' || w[0] == L'-');
		if(option) w.erase(0, 1);
		take(w, option);
		word.clear();
	};
	for(wchar_t c : line)
	{
		if(c == L'"') { quoted = !quoted; continue; }
		if(!quoted && (c == L' ' || c == L'\t')) { emit(); continue; }
		word += c;
	}
	emit();
}
inline Mode Parse(const std::wstring &line)
{
	Mode mode = Mode::None;
	CommandWords(line, [&](const std::wstring &w, bool) {
		if(w == L"fast" || w == L"playnow") { if(mode == Mode::None) mode = Mode::PlayNow; }
		else if(w == L"mpi-fast" || w == L"mpifast" || w == L"mpinow") mode = Mode::MpiNow;
	});
	return mode;
}
inline bool EditingRequested(const std::wstring &line)
{
	bool edit = false;
	CommandWords(line, [&](const std::wstring &w, bool option) {
		if(option && (w == L"edit" || w == L"startedit")) edit = true;
	});
	return edit;
}

// Equal to the packaged file tools/New-MainMenu.ps1 writes for Mode::None.
inline std::string File(Mode mode)
{
	std::string text = "// VRV writes this file: what the main menu starts by itself (/fast, /mpi-fast).\r\n"
		"CreateControl(\"VrvAutoStart\", \"WINDOW\")\r\n{\r\n\tGeometry(\"LEFT\", \"TOP\");\r\n\tSize(1, 1);\r\n\tStyle(\"TRANSPARENT\", \"INERT\");\r\n";
	if(mode != Mode::None)
	{
		const char *roll = mode == Mode::MpiNow ? "VrvMpiNowRoll" : "VrvPlayNowRoll";
		text += "\tCreateControl(\"Wait\", \"TIMER\")\r\n\t{\r\n\t\tPollInterval(1500);\r\n\t\tOneShot();\r\n\t\tNotifyParent(\"Timer::TimeOut\", \"Go\");\r\n\t}\r\n";
		text += "\tOnEvent(\"Go\")\r\n\t{\r\n\t\tDeactivate(\"|VrvAutoStart\");\r\n";
		text += std::string("\t\tDeactivate(\"|") + roll + "\");\r\n\t\tActivate(\"|" + roll + "\");\r\n\t}\r\n";
	}
	return text + "}\r\n";
}
inline bool Armed(const std::string &text) { return text.find("Timer::TimeOut") != std::string::npos; }

// bzshell_init.cfg of VRV's own short missions: the page the shell shows
// after them. A guide button's trip comes back to Map Creator, a map pool
// trip to the pool editor on the Instant Action page, a trip that starts a
// game (Play Presets' PLAY NOW, /fast) to no page at all: a cover while the
// roll starts the game, so no menu shows between the two loads. Every other
// return (and every game started after it, WorkshopBootstrap.cpp) goes to the
// main screen.
static const char kENTRY[] = "bzshell_init.cfg";
// OpenMap: Map Creator's Create (MapPreparation.cpp CreateMap), under the
// same cover, opens the new map (Selected) in the editor's host.
// MapReturn: a shell.single.launch trip or Map Creator map returning to the
// main screen, where PostPreMovie leaves the campaign page open underneath.
enum class Page { Main, MapReturn, MapCreator, MapPool, Start, OpenMap };
// The start's cover waits this long for the shell to be built before it runs
// the roll (a start while the menu was still being built ended the game),
// and shows the main screen if no game came after kSTART_FALLBACK_MS.
static const int kSTART_DELAY_MS = 1000, kSTART_FALLBACK_MS = 20000;
// The page switch waits for a one-shot window this file makes, so the shell
// is fully built first; the file runs once per return, so the window does
// not fire again later. The trip rewrites every copy of this file the
// process mounted (PlayNowMenu.h RefreshSessions): the engine opens the
// startup's copy, and only that kept every return on the main screen. The
// pool list is raised again after the panel: activated from the panel's own
// activation it stayed behind the panel. The pool editor's map list takes the
// Instant Action list's place, and the map the trip changed (Selected, a
// file the shell can take) is selected again. Start runs the roll of Mode.
inline std::string Entry(Page page, Mode start = Mode::None, const std::string &selected = std::string(), bool edit = true)
{
	// A map name for the shell: letters, digits, _ and one .bzn, nothing to quote.
	const bool openable = selected.size() > 4 && selected.size() <= 40 && selected.compare(selected.size() - 4, 4, ".bzn") == 0 &&
		selected.find_first_not_of("abcdefghijklmnopqrstuvwxyz0123456789_") == selected.size() - 4;
	if((page == Page::Start && start != Mode::None) || (page == Page::OpenMap && openable))
	{
		const char *roll = start == Mode::MpiNow ? "VrvMpiNowRoll" : "VrvPlayNowRoll";
		std::string text = "Exec(\"bzgame_init.cfg\");\nCreateControl(\"VrvStarting\", \"WINDOW\")\n{\n\tGeometry(\"PARENTWIDTH\", \"PARENTHEIGHT\");\n\tStyle(\"TRANSPARENT\", \"INERT\");\n"
			"\tCreateControl(\"Text\", \"STATIC\")\n\t{\n\t\tGeometry(\"HCENTRE\", \"VCENTRE\");\n\t\tPosition(0, 0);\n\t\tSize(400, 20);\n\t\tStyle(\"TRANSPARENT\");\n"
			"\t\tFont(\"MEDIUM\");\n\t\tJustifyText(\"CENTER\");\n";
		text += std::string("\t\tText(\"") + (page == Page::OpenMap ? "Map Creator: opening " + selected.substr(0, selected.size() - 4) + "..." :
			start == Mode::MpiNow ? "MPI NOW: hosting the game..." : "PLAY NOW: starting the game...") + "\");\n\t}\n";
		text += "\tCreateControl(\"Go\", \"TIMER\")\n\t{\n\t\tPollInterval(" + std::to_string(kSTART_DELAY_MS) + ");\n\t\tOneShot();\n\t\tNotifyParent(\"Timer::TimeOut\", \"Go\");\n\t}\n";
		text += "\tCreateControl(\"Wait\", \"TIMER\")\n\t{\n\t\tPollInterval(" + std::to_string(kSTART_FALLBACK_MS) + ");\n\t\tOneShot();\n\t\tNotifyParent(\"Timer::TimeOut\", \"Menu\");\n\t}\n";
		if(page == Page::OpenMap) text += std::string("\tOnEvent(\"Go\")\n\t{\n\t\tCmd(\"shell.stopSound mire22_2.wav\");\n\t\tCmd(\"vrv.maps.edit ") + (edit ? "1" : "0") + "\");\n\t\tCmd(\"shell.single.launch " + selected + "\");\n\t}\n";
		else text += std::string("\tOnEvent(\"Go\")\n\t{\n\t\tDeactivate(\"|") + roll + "\");\n\t\tActivate(\"|" + roll + "\");\n\t}\n";
		text += "\tOnEvent(\"Menu\")\n\t{\n\t\tDeactivate(\"|VrvStarting\");\n\t\tCmd(\"iface.fadein ShellMain\");\n\t}\n}\nCmd(\"iface.activate VrvStarting\");\n";
		return text;
	}
	std::string text = "Exec(\"bzgame_init.cfg\");\nCmd(\"iface.fadein ShellMain\");\n";
	// Normal IA, campaign and multiplayer matches return straight through the
	// stock entry so a delayed timer never overlays ShellMain onto InstantDeBrief,
	// SingleDeBrief, ShellMultiEnd or ShellInstant (T-1020).
	if(page == Page::Main || page == Page::Start) return text;
	// Menu trips and Map Creator maps launched via shell.single.launch come back
	// through the engine's PostPreMovie, which shows ShellSingle underneath
	// (T-450). Close every campaign, debrief and sibling page before showing the
	// requested screen.
	text += "CreateControl(\"VrvReturn\", \"WINDOW\")\n{\n\tGeometry(\"LEFT\", \"TOP\");\n\tSize(1, 1);\n\tStyle(\"TRANSPARENT\", \"INERT\");\n"
		"\tCreateControl(\"Wait\", \"TIMER\")\n\t{\n\t\tPollInterval(600);\n\t\tOneShot();\n\t\tNotifyParent(\"Timer::TimeOut\", \"Go\");\n\t}\n"
		"\tOnEvent(\"Go\")\n\t{\n\t\tDeactivate(\"|VrvReturn\");\n";
	for(const char *sibling : { "ShellSingle", "Data", "Technology", "SingleBriefing", "SingleArchive",
		"SingleDeBrief", "SingleDeBrief2", "InstantDeBrief", "InstantDeBrief2", "ShellInstant",
		"ShellMulti", "ShellMultiEnd", "ShellLoad", "OptionPanel", "ShellPreMods",
		"ShellVrvPlay", "ShellVrvMpi", "ShellVrvMaps" })
		text += std::string("\t\tDeactivate(\"|") + sibling + "\");\n";
	text += "\t\tFadeOut(\"|ShellMain\");\n";
	if(page == Page::MapCreator) text += "\t\tFadeIn(\"|ShellVrvMaps\");\n";
	else if(page == Page::OpenMap || page == Page::MapReturn) text += "\t\tFadeIn(\"|ShellMain\");\n";
	else
	{
		text += "\t\tFadeIn(\"|ShellInstant\");\n\t\tActivate(\"|VrvPoolPanel\");\n\t\tDeactivate(\"|VrvPoolList\");\n\t\tActivate(\"|VrvPoolList\");\n"
			"\t\tDeactivate(\"|ShellInstant.Instant.List\");\n\t\tDeactivate(\"|VrvPoolMaps\");\n\t\tActivate(\"|VrvPoolMaps\");\n";
		if(!selected.empty()) text += "\t\tCmd(\"shell.instant.name " + selected + "\");\n\t\tcmd(\"shell.instant.loadDataSelChanged\");\n";
	}
	return text + "\t}\n}\nCmd(\"iface.activate VrvReturn\");\n";
}

} }
