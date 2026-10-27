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

// Words of the command line, as Windows splits them for a program: blanks
// separate, double quotes group.
inline Mode Parse(const std::wstring &line)
{
	Mode mode = Mode::None;
	std::wstring word;
	bool quoted = false;
	auto take = [&]() {
		std::wstring w;
		for(wchar_t c : word) w += (c >= L'A' && c <= L'Z') ? static_cast<wchar_t>(c + 32) : c;
		if(!w.empty() && (w[0] == L'/' || w[0] == L'-')) w.erase(0, 1);
		if(w == L"fast" || w == L"playnow") { if(mode == Mode::None) mode = Mode::PlayNow; }
		else if(w == L"mpi-fast" || w == L"mpifast" || w == L"mpinow") mode = Mode::MpiNow;
		word.clear();
	};
	for(wchar_t c : line)
	{
		if(c == L'"') { quoted = !quoted; continue; }
		if(!quoted && (c == L' ' || c == L'\t')) { take(); continue; }
		word += c;
	}
	take();
	return mode;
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
// trip to the pool editor on the Instant Action page; every other return
// (and every game started after it, WorkshopBootstrap.cpp) goes to the main
// screen.
static const char kENTRY[] = "bzshell_init.cfg";
enum class Page { Main, MapCreator, MapPool };
// The engine shows the main screen itself once the shell is built, after
// this file ran (a pool trip that faded in Instant Action here came back to
// the main screen, T-438). So another page is reached by a one-shot window
// this file makes: its timer runs after the engine's own page switch. The
// file runs once per return, so the window does not fire again later.
inline std::string Entry(Page page)
{
	std::string text = "Exec(\"bzgame_init.cfg\");\nCmd(\"iface.fadein ShellMain\");\n";
	if(page == Page::Main) return text;
	text += "CreateControl(\"VrvReturn\", \"WINDOW\")\n{\n\tGeometry(\"LEFT\", \"TOP\");\n\tSize(1, 1);\n\tStyle(\"TRANSPARENT\", \"INERT\");\n"
		"\tCreateControl(\"Wait\", \"TIMER\")\n\t{\n\t\tPollInterval(600);\n\t\tOneShot();\n\t\tNotifyParent(\"Timer::TimeOut\", \"Go\");\n\t}\n"
		"\tOnEvent(\"Go\")\n\t{\n\t\tDeactivate(\"|VrvReturn\");\n\t\tFadeOut(\"|ShellMain\");\n";
	text += page == Page::MapCreator ? "\t\tFadeIn(\"|ShellVrvMaps\");\n" : "\t\tFadeIn(\"|ShellInstant\");\n\t\tActivate(\"|VrvPoolPanel\");\n";
	return text + "\t}\n}\nCmd(\"iface.activate VrvReturn\");\n";
}

} }
