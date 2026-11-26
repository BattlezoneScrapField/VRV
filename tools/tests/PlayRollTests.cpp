#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <map>
#include <set>
#include <string>
#include <vector>
#include "PlayRoll.h"
#include "AutoStart.h"
#include "GuideLinks.h"

using namespace vrv::playroll;
static int checks;
static void Check(bool ok, const char *label) { ++checks; if(!ok) { std::fprintf(stderr, "FAIL: %s\n", label); std::exit(1); } }
static bool Has(const Roll &r, const std::string &text) { for(const auto &c : r.commands) if(c.find(text) != std::string::npos) return true; return false; }
static int Value(const Roll &r, const std::string &var)
{
	const std::string key = "Cmd(\"" + var + " ";
	for(const auto &c : r.commands) if(c.compare(0, key.size(), key) == 0) return std::atoi(c.c_str() + key.size());
	return -9999;
}
static int Index(const Roll &r, const std::string &text) { for(size_t i = 0; i < r.commands.size(); ++i) if(r.commands[i].find(text) != std::string::npos) return (int)i; return -1; }

// SDK updates can write native CONST values; console Cmd cannot (public185
// console.cpp tests flags & 0x4). Execute the real NoteStartedGame body.
static std::map<std::string, int> startVars;
static int sdkWrites;
static int IFace_GetInteger(const char* name) { return startVars[name]; }
static void IFace_SetInteger(const char* name, int value) { startVars[name] = value; ++sdkWrites; }
static std::string VarString(const char*, int) { return "TEST-SEED"; }
static void VrvLog(const char*, ...) {}
static void AddToMessagesBox(const char*) {}
// The real handoff asks whether the introductory game was played (T-699);
// this fixture only exercises the SDK writes, with the intro already done.
static bool IntroPlayed() { return true; }
static std::filesystem::path IntroMarker() { return std::filesystem::path(L"TEST-intro.txt"); }
#include "PlayNowStart.inc"
static void ConsoleStart(const Roll& r)
{
	for(const auto& command : r.commands)
	{
		char name[96]; int value;
		if(sscanf_s(command.c_str(), "Cmd(\"%95s %d", name, (unsigned)sizeof(name), &value) != 2) continue;
		const std::string key = name;
		if(key == "options.instant.myrace" || key == "options.instant.hisrace" || key == "options.instant.myraceidx" ||
			key == "options.instant.hisraceidx" || key == "options.instant.awarev13") continue;
		startVars[key] = value;
	}
}
static std::string PersistedRoll(const std::string& text)
{
#if VRV_ROLL_UPGRADE
	return UpgradeRoll(text);
#else
	return text; // exact legacy startup behavior: no upgrade
#endif
}

int main()
{
	// Seeds: the code reads back, a typed word is a seed too, nothing is not.
	for(uint32_t s : { 0u, 1u, 0x7FFFFFFFu, 0xFFFFFFFFu, 123456789u, 0xDEADBEEFu })
	{
		uint32_t back = 0;
		const std::string code = SeedCode(s);
		Check(code.size() == 9 && code[4] == '-', "seed code is XXXX-XXXX");
		Check(ParseSeed(code, back) && back == s, "seed code reads back to the same seed");
		std::string lower = code; for(auto &c : lower) c = (char)tolower((unsigned char)c);
		Check(ParseSeed(" " + lower + " ", back) && back == s, "seed code is read in any case and with spaces");
	}
	uint32_t a = 0, b = 0;
	Check(ParseSeed("banana", a) && ParseSeed("BANANA", b) && a == b, "a typed word is a stable seed");
	Check(!ParseSeed("", a) && !ParseSeed("  - ", a), "an empty seed field asks for a new surprise");

	const std::string list =
		"// header\r\nsmall.bzn|1|0\r\nown1.bzn|1|1\r\nffa6.bzn|6|0\r\nffa14.bzn|14|1\r\nbad name.bzn|1|0\r\nevil\".bzn|1|0\r\nnodir/../x.bzn|1|0\r\nzero.bzn|0|0\r\nnot_a_map.txt|1|0\r\n";
	const auto maps = ParseMaps(list);
	Check(maps.size() == 4, "only safe map lines with 1..14 bases are taken");

	Preset random; random.value[Bases] = 1;	// slot 1 "Random": standard bases
	// The same seed and preset give the same game.
	const Roll r1 = Draw(random, 42, maps, ""), r2 = Draw(random, 42, maps, "");
	int doubleHpKey=-1, doubleAmmoKey=-1;
	for(int k=0;k<KEY_COUNT;++k) {
		if(std::string(KeyName(k))=="doublehp") doubleHpKey=k;
		if(std::string(KeyName(k))=="doubleammo") doubleAmmoKey=k;
	}
	Check(doubleHpKey>=0 && doubleAmmoKey>=0,"independent Health and Ammo preset keys exist");
	// T-791: sliders over 100..200% in ten-percent steps, so eleven positions
	// stored as tens of percent (10..20), and 100% when the preset says nothing.
	Check(Choices(doubleHpKey)==11 && Choices(doubleAmmoKey)==11,"stat multipliers are 100..200% sliders");
	Check(IsStatKey(doubleHpKey) && IsStatKey(doubleAmmoKey),"the stat keys are the tens-of-percent ones");
	Check(Value(r1,"vrv.match.doublehp")==10 && Value(r1,"vrv.match.doubleammo")==10,"default preset leaves the multipliers at 100%");
	for(int hp=10;hp<=20;hp+=5) for(int ammo=10;ammo<=20;ammo+=5) {
		Preset stats=random;stats.value[doubleHpKey]=hp;stats.value[doubleAmmoKey]=ammo;
		const auto roll=Draw(stats,42,maps,"");
		Check(Value(roll,"vrv.match.doublehp")==hp && Value(roll,"vrv.match.doubleammo")==ammo,"independent stat choices reach IA launch");
		Check(Index(roll,"vrv.match.doubleammo")>Index(roll,"shell.instant.loadDataSelChanged"),"map defaults precede stat options");
		Check(Index(roll,"vrv.match.doubleammo")<Index(roll,"shell.instant.launch"),"stat options precede launch");
	}
	// T-791: the extractor switch is an Off/On preset key too, off by default.
	int extractorKey=-1;
	for(int k=0;k<KEY_COUNT;++k) if(std::string(KeyName(k))=="concurrentextractor") extractorKey=k;
	Check(extractorKey>=0 && Choices(extractorKey)==2,"the concurrent extractor preset key is an Off/On choice");
	Check(Value(r1,"vrv.match.concurrentextractor")==0,"default preset keeps the scrap bar's sequence");
	for(int on=0;on<2;++on) {
		Preset with=random;with.value[extractorKey]=on;
		const auto roll=Draw(with,42,maps,"");
		Check(Value(roll,"vrv.match.concurrentextractor")==on,"the extractor choice reaches the Instant Action launch");
		Check(Index(roll,"vrv.match.doublehp")<Index(roll,"vrv.match.concurrentextractor"),"the stat sliders stay above the extractor switch");
		Check(Index(roll,"vrv.match.concurrentextractor")>Index(roll,"vrv.match.doubleammo") &&
			Index(roll,"vrv.match.concurrentextractor")<Index(roll,"shell.instant.launch"),"the extractor choice sits with the stat options before launch");
	}
	// T-739: Enhance AI weapons is an Off/On preset key, off by default, never
	// random: a preset left alone starts the computers on stock weapons.
	int weaponsKey=-1;
	for(int k=0;k<KEY_COUNT;++k) if(std::string(KeyName(k))=="enhanceaiweapons") weaponsKey=k;
	Check(weaponsKey>=0 && weaponsKey!=extractorKey && Choices(weaponsKey)==2,"the Enhance AI weapons preset key is an Off/On choice");
	Check(KeyFromName("enhanceaiweapons")==weaponsKey,"the Enhance AI weapons variable name reads back to its key");
	Check(Value(r1,"vrv.match.enhanceaiweapons")==0,"default preset keeps the computers on stock weapons");
	for(uint32_t s=1;s<=200;++s) Check(Value(Draw(random,s*2654435761u,maps,""),"vrv.match.enhanceaiweapons")==0,"Enhance AI weapons never rolls on");
	for(int on=0;on<2 && weaponsKey>=0;++on) for(int extractor=0;extractor<2;++extractor) {
		Preset with=random;with.value[weaponsKey]=on;with.value[extractorKey]=extractor;
		const auto roll=Draw(with,42,maps,"");
		Check(Value(roll,"vrv.match.enhanceaiweapons")==on,"the Enhance AI weapons choice reaches the Instant Action launch");
		Check(Value(roll,"vrv.match.concurrentextractor")==extractor,"the weapon switch leaves the extractor switch alone");
		Check(Index(roll,"vrv.match.enhanceaiweapons")>Index(roll,"shell.instant.loadDataSelChanged") &&
			Index(roll,"vrv.match.enhanceaiweapons")<Index(roll,"shell.instant.launch"),"the weapon choice is set after the map defaults and before launch");
	}
	// A roll written before T-739 (the profile's addon\VRV Menu copy) gets the
	// switch Off before its launch, so PLAY NOW never keeps a stale On.
	{
		const std::string old = "Cmd(\"vrv.match.doublehp 10\");\r\nCmd(\"vrv.match.doubleammo 10\");\r\nCmd(\"vrv.match.concurrentextractor 0\");\r\nCmd(\"shell.instant.launch\");\r\n";
		const std::string up = UpgradeRoll(old);
		Check(up.find("Cmd(\"vrv.match.enhanceaiweapons 0\");")!=std::string::npos &&
			up.find("vrv.match.enhanceaiweapons")<up.find("shell.instant.launch"),"an older roll gets Enhance AI weapons Off before launch");
		Check(UpgradeRoll(up)==up,"the upgrade adds the switch once");
	}
	Check(r1.commands == r2.commands && r1.summary == r2.summary, "a seed replays the same game");
	std::set<std::string> games, mapsSeen; std::set<int> mine, theirs, levels, scraps, aips;
	for(uint32_t s = 1; s <= 3000; ++s)
	{
		const Roll r = Draw(random, s * 2654435761u, maps, "");
		games.insert(r.summary); mapsSeen.insert(r.map);
		mine.insert(Value(r, "vrv.play.startmyrace")); theirs.insert(Value(r, "vrv.play.starthisrace"));
		levels.insert(Value(r, "shell.instant.difficulty")); scraps.insert(Value(r, "options.instant.bool21"));
		aips.insert(Value(r, "options.instant.int30"));
		Check(Value(r, "shell.instant.goaltype") == 1, "every game is a commander game");
		Check(Value(r, "options.instant.int29") == 0 && Has(r, "options.instant.string1 'ivrecy_vsr'"), "Random keeps standard bases for both sides");
		const int raceSettings = (std::max)(Index(r, "vrv.play.startmyrace"), Index(r, "options.instant.myrace"));
		Check(Index(r, "loadDataSelChanged") > Index(r, "shell.instant.name") && Index(r, "loadDataSelChanged") < raceSettings,
			"the map's own settings load before the draw overrides them");
		Check(r.commands.back() == "Cmd(\"shell.instant.launch\");", "the list ends by starting the game");
		Check(Value(r, "options.instant.bool3") == 1, "Random always enables AI Commander by default");
		Check(!(Value(r, "options.instant.int30") == 6 && (Value(r, "vrv.play.starthisrace") == 'e' || Value(r, "vrv.play.starthisrace") == 'c')),
			"stock plans are never given to Hadean or Cerberi computers");
		for(const auto &c : r.commands)
		{
			const size_t open = c.find("(\""), close = c.rfind("\")");
			Check(open != std::string::npos && close != std::string::npos && c.find('"', open + 2) == close, "every command is one quoted shell line");
		}
	}
	Check(games.size() > 2900, "three thousand seeds give nearly three thousand different games");
	Check(mapsSeen.size() == maps.size(), "Random reaches every map");
	// Exercise console -> pending handoff -> actual mission SDK writes, with
	// every prior native selection and all sixteen requested race pairs.
	const int nativeRaces[] = { 'i', 'f', 'e', 'c' };
	for(int player = 0; player < 4; ++player) for(int cpu = 0; cpu < 4; ++cpu)
	{
		Preset chosen = random; chosen.value[MyRace] = player + 1; chosen.value[CpuRace] = cpu + 1;
		const Roll r = Draw(chosen, 42, maps, "");
		for(int previous = 3; previous >= 0; --previous)
		{
			startVars = {{"options.instant.myrace", nativeRaces[previous]}, {"options.instant.hisrace", nativeRaces[previous]}};
			sdkWrites = 0; ConsoleStart(r); NoteStartedGame();
			Check(startVars["options.instant.myrace"] == nativeRaces[player], "native CONST player race receives the draw through the mission SDK");
			Check(startVars["options.instant.hisrace"] == nativeRaces[cpu], "native CONST computer race receives the draw through the mission SDK");
			Check(startVars["options.instant.myraceidx"] == player && startVars["options.instant.hisraceidx"] == cpu &&
				startVars["options.instant.awarev13"] == 1, "native race lists and the modern IA race path agree with the handoff");
			Check(startVars["vrv.play.pending"] == 0 && startVars["vrv.play.startmyrace"] == 0 && startVars["vrv.play.starthisrace"] == 0,
				"the mission consumes the race handoff once");
			const int writes = sdkWrites; NoteStartedGame();
			Check(sdkWrites == writes, "subsequent starts cannot replay a stale race handoff");
		}
	}
	startVars = {{"options.instant.myrace", 'c'}, {"options.instant.hisrace", 'e'}, {"vrv.play.startmyrace", 'i'}, {"vrv.play.starthisrace", 'f'}};
	sdkWrites = 0; NoteStartedGame();
	Check(sdkWrites == 0 && startVars["options.instant.myrace"] == 'c', "ordinary IA and MPI starts receive no Play Now race override");
	for(int invalid : { -1, 0, 42, 999 })
	{
		startVars = {{"vrv.play.pending", 1}, {"vrv.play.startmyrace", invalid}, {"vrv.play.starthisrace", 'f'}, {"options.instant.myrace", 'e'}};
		NoteStartedGame();
		Check(startVars["options.instant.myrace"] == 'e', "invalid or missing handoff cannot replace a native race");
	}
	Check(mine == std::set<int>({ 'i', 'f', 'e' }), "your Random race is ISDF, Scion or Hadean");
	Check(theirs == std::set<int>({ 'i', 'f', 'e', 'c' }), "the enemy's Random race is any of the four");
	// '-' terminates an unquoted console token. The actual installed Mars
	// map reproduced Select a map; pass the complete filename as a string.
	for(const char* name : { "rjx-mars.bzn", "123.bzn", "Upper_MAP.BZN", "small.bzn" })
	{
		const Roll r = Draw(random, 42, ParseMaps(std::string(name) + "|1|0\n"), "");
		Check(Has(r, std::string("Cmd(\"shell.instant.name '") + name + "'\");"),
			"native map assignment receives the entire filename as one quoted string");
	}
	const std::string legacyRoll = "Cmd(\"vrv.play.lastseed 'ABCD-1234'\");\r\nCmd(\"shell.instant.name rjx-mars.bzn\");\r\nCmd(\"options.instant.myrace 101\");\r\nCmd(\"options.instant.hisrace 99\");\r\n// leave this alone\r\n";
	const std::string upgraded = PersistedRoll(legacyRoll);
	Check(upgraded == "Cmd(\"vrv.play.lastseed 'ABCD-1234'\");\r\nCmd(\"shell.instant.name 'rjx-mars.bzn'\");\r\nCmd(\"vrv.play.startmyrace 101\");\r\nCmd(\"vrv.play.starthisrace 99\");\r\n// leave this alone\r\n",
		"persisted legacy rolls retain their seed and settings while upgrading the map and race handoff");
	Check(PersistedRoll(upgraded) == upgraded && PersistedRoll(RollFile(r1)) == RollFile(r1), "roll upgrade is idempotent and preserves current rolls");
	Check(levels.size() == 3 && scraps.size() == 5, "difficulty and enemy scrap take every value");
	Check(aips.size() == 6 && !aips.count(6), "Random plans are the six VSR-made sets");

	// Map choices.
	Preset duel = random; duel.value[Map] = 1;
	Preset ffa = random; ffa.value[Map] = 2;
	Preset own = random; own.value[Map] = 3;
	Preset same = random; same.value[Map] = 4;
	for(uint32_t s = 1; s <= 400; ++s)
	{
		Check(Draw(duel, s, maps, "").map == "small.bzn" || Draw(duel, s, maps, "").map == "own1.bzn", "Random 1v1 takes one-computer maps only");
		const Roll f = Draw(ffa, s, maps, "");
		Check(f.map == "ffa6.bzn" || f.map == "ffa14.bzn", "Random FFA takes FFA maps only");
		Check(Draw(own, s, maps, "").map == "own1.bzn" || Draw(own, s, maps, "").map == "ffa14.bzn", "VRV maps takes vacuum34's maps only");
		Check(Draw(same, s, maps, "ffa6.bzn").map == "ffa6.bzn", "Same as last keeps the last map");
		// FFA: computers, their races and the alliance groups.
		const int bases = f.map == "ffa6.bzn" ? 6 : 14;
		int computers = 1;
		for(int n = 2; n <= bases; ++n)
		{
			const int race = Value(f, "options.instant.int" + std::to_string(CpuRaceInt(n)));
			Check(race == 0 || race == 'i' || race == 'f' || race == 'e' || race == 'c', "a computer slot is a race or empty");
			if(race) { Check(computers == n - 1, "computers fill the slots in order"); computers = n; }
		}
		for(int n = 0; n <= bases; ++n)
		{
			const int g = Value(f, "options.instant.int" + std::to_string(GroupInt(n)));
			Check(g >= 1 && g <= bases + 1, "every side has an alliance group in the page's range");
		}
		Check(Value(f, "options.instant.int16") == 1, "you lead group 1");
	}
	Check(!Has(Draw(duel, 7, maps, ""), "options.instant.int16"), "a one-computer map gets no FFA settings");
	Preset all = ffa; all.value[Cpus] = 3; all.value[CpuRace] = 3; all.value[Allies] = 3;
	const Roll full = Draw(all, 99, maps, "");
	const int fullBases = full.map == "ffa6.bzn" ? 6 : 14;
	for(int n = 2; n <= fullBases; ++n) Check(Value(full, "options.instant.int" + std::to_string(CpuRaceInt(n))) == 'e', "All computers of a fixed race");
	for(int n = 1; n <= fullBases; ++n) Check(Value(full, "options.instant.int" + std::to_string(GroupInt(n))) == ((n % 2) ? 2 : 1), "Teams split the computers in two");

	// Fixed choices are kept exactly.
	Preset fixed; const int values[KEY_COUNT] = { 1, 4, 2, 3, 1, 3, 5, 4, 4, 0, 0, 1, 3, 2, 4, 2 };
	for(int k = 0; k < KEY_COUNT; ++k) fixed.value[k] = values[k];
	const Roll f = Draw(fixed, 5, maps, "");
	Check(Value(f, "vrv.play.startmyrace") == 'c' && Value(f, "vrv.play.starthisrace") == 'f', "fixed races");
	Check(Value(f, "shell.instant.difficulty") == 2 && Value(f, "shell.instant.computerforce") == 0 && Value(f, "shell.instant.playerforce") == 2, "fixed difficulty and forces");
	Check(Value(f, "options.instant.bool21") == 4 && Value(f, "options.instant.int29") == 3 && Has(f, "string3 'vsr-stock13stratstarting.odf'"), "fixed scrap and stock bases");
	Check(Value(f, "options.instant.int30") == 6 && Has(f, "string0 'stock_'"), "fixed stock plans for a stock race");
	Check(Value(f, "options.instant.bool4") == 0 && Value(f, "options.instant.bool12") == 0, "hover aces off");
	Check(Value(f, "options.instant.int28") == 1 && Value(f, "options.instant.bool0") == 1 && Value(f, "options.instant.int5") == 3, "fixed sniper, respawn, bonus");
	Check(Value(f, "options.instant.bool3") == 1 && Value(f, "shell.instant.goaltype") == 1, "fixed AI commander, and a commander game");
	Preset commanderOff = fixed; commanderOff.value[Commander] = 1;
	Check(Value(Draw(commanderOff, 5, maps, ""), "options.instant.bool3") == 0, "explicit AI Commander Off remains available");
	Preset stockHadean = fixed; stockHadean.value[CpuRace] = 3; stockHadean.value[Aip] = 4;
	Check(Value(Draw(stockHadean, 5, maps, ""), "options.instant.int30") == 0, "chosen stock plans fall back to VSR's for a Hadean computer");
	stockHadean.value[CpuRace] = 4;
	Check(Has(Draw(stockHadean, 5, maps, ""), "string0 'vsr_'"), "chosen stock plans fall back to VSR's for a Cerberi computer");
	Preset mirror = random; mirror.value[CpuRace] = 5;
	for(uint32_t s = 1; s <= 200; ++s) { const Roll m = Draw(mirror, s, maps, ""); Check(Value(m, "vrv.play.starthisrace") == Value(m, "vrv.play.startmyrace"), "Mirror plays your race"); }

	// The roll file is one hidden control the button can run.
	const std::string file = RollFile(r1);
	int depth = 0; for(char c : file) { if(c == '{') ++depth; if(c == '}') --depth; Check(depth >= 0, "braces never close early"); }
	Check(depth == 0 && file.find("CreateControl(\"VrvPlayNowRoll\", \"WINDOW\")") != std::string::npos && file.find("Control::ActivateSelf") != std::string::npos,
		"the roll file defines the button's hidden control");
	for(unsigned char c : file) Check(c < 127, "the roll file is ASCII");
	Check(SafeText("Big \"FFA\"; it's\\fun", 40) == "Big FFA itsfun" && SafeText("abcdef", 3) == "abc", "player text cannot break a shell line");
	// /fast and /mpi-fast on the command line Steam builds.
	using vrv::autostart::Mode; using vrv::autostart::Parse;
	Check(Parse(L"\"V:\\Steam\\battlezone2.exe\" /nointro") == Mode::None, "no flag, no start");
	Check(Parse(L"battlezone2.exe /nointro /FAST") == Mode::PlayNow && Parse(L"battlezone2.exe -fast") == Mode::PlayNow, "/fast in any case or with -");
	Check(Parse(L"battlezone2.exe /mpi-fast /win") == Mode::MpiNow && Parse(L"x /fast /mpi-fast") == Mode::MpiNow && Parse(L"x /mpi-fast /fast") == Mode::MpiNow, "/mpi-fast wins");
	Check(Parse(L"battlezone2.exe /edit fast.bzn") == Mode::None && Parse(L"x /fastest") == Mode::None && Parse(L"x \"/fast\"") == Mode::PlayNow, "only the whole word counts");
	Check(vrv::autostart::Armed(vrv::autostart::File(Mode::PlayNow)) && vrv::autostart::Armed(vrv::autostart::File(Mode::MpiNow)) && !vrv::autostart::Armed(vrv::autostart::File(Mode::None)),
		"an armed file starts, a disarmed one does nothing");
	{
		const std::string armed = vrv::autostart::File(Mode::PlayNow), mpi = vrv::autostart::File(Mode::MpiNow), off = vrv::autostart::File(Mode::None);
		int open = 0; for(char c : armed) { if(c == '{') ++open; if(c == '}') --open; }
		Check(open == 0 && armed.find("Activate(\"|VrvPlayNowRoll\")") != std::string::npos && mpi.find("Activate(\"|VrvMpiNowRoll\")") != std::string::npos,
			"the armed file runs the prepared start");
		Check(off.find("CreateControl(\"VrvAutoStart\"") != std::string::npos && off.find("Activate(") == std::string::npos,
			"the disarmed file still defines the control the menu activates, and starts nothing");
	}
	// Play Presets layout 2: a profile from before it moves to the new order.
	{
		// vrv_play_vars.cfg as New-MainMenu.ps1 writes it, slots 2 and 3.
		std::string vars = "ConfigureVarSys()\r\n{\r\n";
		const char *names[2] = { "Vacuum Map Pack", "Classic Duel" };
		for(int s = 2; s <= 3; ++s)
		{
			vars += "\tCreateString(\"vrv.play." + std::to_string(s) + ".name\", \"" + names[s - 2] + "\");\r\n";
			vars += "\tCreateString(\"vrv.play." + std::to_string(s) + ".seed\", \"\");\r\n";
			for(int k = 0; k < KEY_COUNT; ++k)
			{
				vars += "\tCreateInteger(\"vrv.play." + std::to_string(s) + "." + KeyName(k) + "\", " + std::to_string(s == 2 && k == Map ? 3 : s) + ");\r\n";
				vars += "\tSetIntegerRange(\"vrv.play." + std::to_string(s) + "." + KeyName(k) + "\", 0, " + std::to_string(Choices(k) - 1) + ");\r\n";
			}
		}
		vars += "\tCreateInteger(\"vrv.play.layout\", 2);\r\n}\r\n";
		// A values file as VRV wrote it before layout 2.
		const auto legacy = [&](int def) {
			std::string v = "// VRV writes this file: the presets of this profile (tools/New-MainMenu.ps1 pages).\r\n";
			v += "Cmd(\"vrv.play.default " + std::to_string(def) + "\");\r\nCmd(\"vrv.play.lastmap 'gram.bzn'\");\r\nCmd(\"vrv.play.lastseed '005S-SS41'\");\r\n";
			for(int s = 1; s <= 10; ++s)
			{
				v += "Cmd(\"vrv.play." + std::to_string(s) + ".name 'Mine " + std::to_string(s) + "'\");\r\n";
				v += "Cmd(\"vrv.play." + std::to_string(s) + ".seed 'S" + std::to_string(s) + "'\");\r\n";
				for(int k = 0; k < KEY_COUNT; ++k) v += "Cmd(\"vrv.play." + std::to_string(s) + "." + KeyName(k) + " " + std::to_string(s % Choices(k)) + "\");\r\n";
			}
			return v + "Cmd(\"vrv.play.restored 1\");\r\n";
		};
		const std::string moved = MigratePresets(legacy(4), vars);
		const auto has = [&](const std::string &line) { return moved.find(line + "\r\n") != std::string::npos; };
		Check(moved != legacy(4) && has(kLAYOUT_LINE), "an old values file is moved and marked with the new layout");
		Check(has("Cmd(\"vrv.play.1.name 'Mine 1'\");") && has("Cmd(\"vrv.play.1.seed 'S1'\");"), "slot 1 keeps the player's preset");
		Check(has("Cmd(\"vrv.play.2.name 'Vacuum Map Pack'\");") && has("Cmd(\"vrv.play.2.map 3\");") && has("Cmd(\"vrv.play.2.seed ''\");"),
			"slot 2 is the Vacuum Map Pack starter preset");
		Check(has("Cmd(\"vrv.play.3.name 'Classic Duel'\");") && has("Cmd(\"vrv.play.3.cpuscrap 3\");"), "slot 3 is the Classic Duel starter preset");
		for(int s = 3; s <= 9; ++s)
		{
			const std::string to = std::to_string(s + 1);
			Check(has("Cmd(\"vrv.play." + to + ".name 'Mine " + std::to_string(s) + "'\");") && has("Cmd(\"vrv.play." + to + ".seed 'S" + std::to_string(s) + "'\");"),
				"the player's slots 3..9 move down one with their names and seeds");
			for(int k = 0; k < KEY_COUNT; ++k)
				Check(has("Cmd(\"vrv.play." + to + "." + KeyName(k) + " " + std::to_string(s % Choices(k)) + "\");"), "every value moves with its slot");
		}
		Check(moved.find("'Mine 2'") == std::string::npos && moved.find("'Mine 10'") == std::string::npos, "the old slots 2 and 10 give way");
		for(int s = 1; s <= 10; ++s)
		{
			int lines = 0; const std::string key = "Cmd(\"vrv.play." + std::to_string(s) + ".";
			for(size_t at = moved.find(key); at != std::string::npos; at = moved.find(key, at + 1)) ++lines;
			Check(lines == 2 + KEY_COUNT, "every slot has its name, seed and each setting once");
		}
		Check(has("Cmd(\"vrv.play.default 5\");") && has("Cmd(\"vrv.play.lastmap 'gram.bzn'\");") && has("Cmd(\"vrv.play.lastseed '005S-SS41'\");"),
			"PLAY NOW keeps its preset, last map and seed");
		Check(moved.find(kLAYOUT_LINE) < moved.find("Cmd(\"vrv.play.restored 1\");"), "the layout is set before the values count as restored");
		Check(MigratePresets(moved, vars) == moved, "a moved file is not moved again");
		for(const auto &d : std::vector<std::pair<int, int>>{ { 1, 1 }, { 2, 2 }, { 3, 4 }, { 9, 10 }, { 10, 10 } })
			Check(MigratePresets(legacy(d.first), vars).find("Cmd(\"vrv.play.default " + std::to_string(d.second) + "\");\r\n") != std::string::npos,
				"the PLAY NOW slot follows its preset");
		Check(MigratePresets("", vars).empty() && MigratePresets("// nothing\r\n", vars) == "// nothing\r\n", "an empty or foreign file is left alone");
		{
			std::string unnamed = legacy(1);
			for(int s = 7; s <= 9; ++s)
			{
				const std::string from = "'Mine " + std::to_string(s) + "'", to = "'Slot " + std::to_string(s) + " (Random)'";
				unnamed.replace(unnamed.find(from), from.size(), to);
			}
			unnamed.replace(unnamed.find("'Mine 6'"), 8, "'Slot 7 (Random)'");
			const std::string renamed = MigratePresets(unnamed, vars);
			Check(renamed.find("Cmd(\"vrv.play.8.name 'Slot 8 (Random)'\");") != std::string::npos && renamed.find("Cmd(\"vrv.play.10.name 'Slot 10 (Random)'\");") != std::string::npos,
				"an untouched empty slot is named after the slot it moves to");
			Check(renamed.find("Cmd(\"vrv.play.7.name 'Slot 7 (Random)'\");") != std::string::npos, "a name the player typed stays as typed");
		}
		Check(moved.find('{') == std::string::npos, "values stay plain commands");
		for(unsigned char c : moved) Check(c < 127, "the moved file is ASCII");
		Check(std::string(kLAYOUT_LINE) == "Cmd(\"vrv.play.layout " + std::to_string(kPRESET_LAYOUT) + "\");", "the marker names the current layout");
	}
	// The page a menu trip returns to.
	{
		using vrv::autostart::Entry; using vrv::autostart::Page;
		Check(Entry(Page::Main) == "Exec(\"bzgame_init.cfg\");\nCmd(\"iface.fadein ShellMain\");\n", "an ordinary trip returns to the main screen");
		// T-1020: Entry(Page::Main) has no rogue VrvReturn timer that could fade ShellMain over post-game screens;
		// Page::MapReturn explicitly clears campaign/debrief/sibling windows after a menu trip.
		const std::string mapReturn = Entry(Page::MapReturn);
		Check(Entry(Page::Main).find("VrvReturn") == std::string::npos, "ordinary post-game entry never arms a delayed ShellMain FadeIn");
		Check(mapReturn.find("FadeIn(\"|ShellMain\");") != std::string::npos, "MapReturn returns to ShellMain");
		for(const char *debrief : { "InstantDeBrief", "InstantDeBrief2", "SingleDeBrief", "SingleDeBrief2", "ShellMultiEnd", "ShellInstant", "ShellSingle", "ShellMulti" })
			Check(mapReturn.find(std::string("Deactivate(\"|") + debrief + "\");") != std::string::npos, "MapReturn clears debrief and sibling pages");
		const std::string creatorEntry = Entry(Page::MapCreator), poolEntry = Entry(Page::MapPool);
		for(const std::string *e : { &creatorEntry, &poolEntry })
		{
			int braces = 0; for(char c : *e) { if(c == '{') ++braces; if(c == '}') --braces; Check(braces >= 0, "the return window's braces never close early"); }
			Check(braces == 0 && e->find("CreateControl(\"VrvReturn\", \"WINDOW\")") != std::string::npos && e->find("OneShot();") != std::string::npos &&
				e->find("NotifyParent(\"Timer::TimeOut\", \"Go\");") != std::string::npos && e->find("OnEvent(\"Go\")") != std::string::npos,
				"another page is reached by a one-shot timer window that handles its own event");
			Check(e->find("Cmd(\"iface.activate VrvReturn\");") > e->find("CreateControl(\"VrvReturn\""), "the return window is activated after it is made");
			Check(e->find("Deactivate(\"|VrvReturn\");") < e->find("FadeOut(\"|ShellMain\");"), "the return fires once");
			for(const char *page : { "ShellSingle", "Data", "Technology", "SingleBriefing", "SingleArchive" })
				Check(e->find(std::string("Deactivate(\"|") + page + "\");") < e->find("FadeOut(\"|ShellMain\");"),
					"the campaign page a single launch comes back to is closed before VRV's page shows (T-450)");
		}
		Check(creatorEntry.find("FadeIn(\"|ShellVrvMaps\");") != std::string::npos && creatorEntry.find("VrvPoolPanel") == std::string::npos, "a guide trip returns to Map Creator");
		Check(poolEntry.find("Activate(\"|VrvPoolList\");") != std::string::npos && poolEntry.find("Activate(\"|VrvPoolPanel\");") < poolEntry.find("Activate(\"|VrvPoolList\");"),
			"the pool list is raised after its panel, not left behind it");
		Check(poolEntry.find("FadeIn(\"|ShellInstant\");") < poolEntry.find("Activate(\"|VrvPoolPanel\");") && poolEntry.find("Activate(\"|VrvPoolPanel\");") != std::string::npos,
			"a pool trip returns to Instant Action with the pool editor over it");
		Check(poolEntry.find("Deactivate(\"|ShellInstant.Instant.List\");") > poolEntry.find("FadeIn(\"|ShellInstant\");") &&
			poolEntry.find("Activate(\"|VrvPoolMaps\");") > poolEntry.find("Deactivate(\"|ShellInstant.Instant.List\");") && poolEntry.find("shell.instant.name") == std::string::npos,
			"the pool editor's map list takes the Instant Action list's place");
		const std::string reselect = Entry(Page::MapPool, vrv::autostart::Mode::None, "gram.bzn");
		Check(reselect.find("Cmd(\"shell.instant.name gram.bzn\");\n\t\tcmd(\"shell.instant.loadDataSelChanged\");") > reselect.find("Activate(\"|VrvPoolMaps\");"),
			"the map a pool trip changed is selected again, with its preview");
		// A start from a trip (Play Presets' PLAY NOW, /fast): no main screen
		// between the loads, the roll under a cover once the shell is built, the
		// main screen only if no game came.
		const std::string start = Entry(Page::Start, vrv::autostart::Mode::PlayNow), mpiStart = Entry(Page::Start, vrv::autostart::Mode::MpiNow);
		int startDepth = 0; for(char c : start) { if(c == '{') ++startDepth; if(c == '}') --startDepth; Check(startDepth >= 0, "the start's braces never close early"); }
		Check(startDepth == 0 && start.find("iface.fadein ShellMain") > start.find("OnEvent(\"Menu\")") && start.find("CreateControl(\"VrvStarting\", \"WINDOW\")") != std::string::npos,
			"a start shows no main screen unless its game does not come");
		Check(start.find("OnEvent(\"Go\")\n\t{\n\t\tDeactivate(\"|VrvPlayNowRoll\");\n\t\tActivate(\"|VrvPlayNowRoll\");") != std::string::npos &&
			mpiStart.find("Activate(\"|VrvMpiNowRoll\");") != std::string::npos && mpiStart.find("VrvPlayNowRoll") == std::string::npos, "a start runs its own roll");
		Check(start.find("PollInterval(" + std::to_string(vrv::autostart::kSTART_DELAY_MS) + ");") < start.find("PollInterval(" + std::to_string(vrv::autostart::kSTART_FALLBACK_MS) + ");") &&
			vrv::autostart::kSTART_DELAY_MS >= 600 && vrv::autostart::kSTART_FALLBACK_MS > 10 * vrv::autostart::kSTART_DELAY_MS, "the roll waits for the shell, the fallback for the game");
		const std::string activate = "Cmd(\"iface.activate VrvStarting\");\n";
		Check(start.size() > activate.size() && start.compare(start.size() - activate.size(), activate.size(), activate) == 0, "the cover is activated once it is made");
		Check(Entry(Page::Start) == Entry(Page::Main), "a start without a roll is the main screen");
	}
	// The pool editor's map numbers (New-SkirmishMaps.ps1 Get-MapId writes
	// them into the catalogue as options_instant_float30).
	{
		Check(MapId("") == static_cast<int>((2166136261u & 0xFFFFFFu) + 1), "no name is FNV-1a's basis");
		Check(MapId("a") == static_cast<int>((0xE40C292Cu & 0xFFFFFFu) + 1), "FNV-1a 32 of a, its low 24 bits plus one");
		Check(MapId("BraveLilToaster.bzn") == MapId("braveliltoaster.bzn") && MapId("x.bzn") >= 1 && MapId("x.bzn") <= (1 << 24), "a number is the file's in any case, exact in a float");
		const auto numbered = ParseMaps("braveliltoaster.bzn|1|1\ngram.bzn|1|1\nbig.bzn|4|0\n");
		Check(FindMapId(numbered, MapId("gram.bzn")) == &numbered[1] && !FindMapId(numbered, 0) && !FindMapId(numbered, MapId("missing.bzn")), "a number finds its map, nothing else");
		Check(static_cast<int>(static_cast<float>(MapId("big.bzn")) + 0.5f) == MapId("big.bzn"), "a number survives the shell's float");
	}
	// The pool editor's map list: only maps that suit the slot's Map
	// setting, "+" before the pool's, in the Instant Action list's order.
	{
		const auto listed = ParseMaps("zeta.bzn|1|1|[VRV] Zeta\nalpha.bzn|1|0|[VRV] Alpha\nbig.bzn|4|0|[VRV] Big\nffa.bzn|6|0|\n");
		const std::string duels = PoolMapsFile(3, { "zeta.bzn", "big.bzn" }, listed, 1);
		int listDepth = 0; for(char c : duels) { if(c == '{') ++listDepth; if(c == '}') --listDepth; Check(listDepth >= 0, "the map list's braces never close early"); }
		Check(listDepth == 0 && duels.find("CreateControl(\"VrvPoolMaps\", \"WINDOW\")") == 0 && duels.find("UseVar(\"shell.instant.name\");") != std::string::npos,
			"the map list is one root window on the Instant Action list's variable");
		Check(duels.find("AddTextItem(\"alpha.bzn\", \"   [VRV] Alpha\");") < duels.find("AddTextItem(\"zeta.bzn\", \"+ [VRV] Zeta\");") &&
			duels.find("AddTextItem(\"zeta.bzn\", \"+ [VRV] Zeta\");") != std::string::npos, "duels by name, the pool's marked");
		Check(duels.find("big.bzn") == std::string::npos && duels.find("ffa.bzn") == std::string::npos, "a duel slot lists no FFA map, not even one in its pool");
		const std::string ffaMaps = PoolMapsFile(4, {}, listed, 2);
		Check(ffaMaps.find("AddTextItem(\"big.bzn\", \"   [VRV] Big\");") != std::string::npos && ffaMaps.find("AddTextItem(\"ffa.bzn\", \"   ffa.bzn\");") != std::string::npos &&
			ffaMaps.find("alpha.bzn") == std::string::npos, "Random FFA lists only FFA maps");
		Check(PoolMapsFile(2, {}, listed, 3).find("alpha.bzn") == std::string::npos && PoolMapsFile(2, {}, listed, 3).find("zeta.bzn") != std::string::npos, "VRV maps lists vacuum34's maps");
		Check(PoolMapsFile(1, {}, listed, 0).find("ffa.bzn") != std::string::npos && PoolMapsFile(1, {}, listed, 0).find("alpha.bzn") != std::string::npos, "Random lists every map");
		Check(PoolMapsFile(0, {}, listed, 0).find("AddTextItem") == std::string::npos, "no slot, no maps");
		Check(duels.find("NotifyParent(\"ListBox::DblClick\", \"Toggle\");") != std::string::npos && duels.find("OnEvent(\"Toggle\")\r\n\t{\r\n\t\tCmd(\"vrv.play.trip 10\");") != std::string::npos &&
			duels.find("OnEvent(\"Pick\")\r\n\t{\r\n\t\tcmd(\"shell.instant.loadDataSelChanged\");") != std::string::npos, "a click previews, a double click adds or removes");
		for(unsigned char c : duels) Check(c < 127, "the map list is ASCII");
	}
	// Play Presets map pools (T-434).
	{
		const auto catalogue = ParseMaps("braveliltoaster.bzn|1|1\ngram.bzn|1|1\nWireless.bzn|1|1\nbig.bzn|4|0\nduel.bzn|1|0\nffa.bzn|6|0\n");
		const Pools defaults = DefaultPools(catalogue);
		Check(!defaults.stored && defaults.slot[2].size() == 3 && defaults.slot[2][2] == "Wireless.bzn", "Vacuum Map Pack starts with vacuum34's own maps");
		for(int s = 1; s <= 10; ++s) if(s != 2) Check(defaults.slot[s].empty(), "every other starter slot draws from every map");
		Pools p = ParsePools("# x\r\n2|gram.bzn, WIRELESS.bzn,gram.bzn,bad name.bzn,..\\x.bzn\r\n5|\r\n11|big.bzn\r\n0|big.bzn\r\n");
		Check(p.stored && p.slot[2].size() == 2 && p.slot[2][0] == "gram.bzn" && p.slot[2][1] == "WIRELESS.bzn", "a stored pool keeps its safe maps once each");
		Check(p.slot[5].empty() && p.slot[1].empty(), "an empty line means every map");
		Check(!ParsePools("").stored && !ParsePools("# only a comment\r\nnot a line\r\n").stored, "no slot line means nothing stored");
		const Pools back = ParsePools(FormatPools(p));
		for(int s = 1; s <= 10; ++s) Check(back.slot[s] == p.slot[s], "a stored pool reads back the same");
		Check(back.stored, "a written file counts as stored, even with empty pools");
		const auto pooled = PoolMaps(catalogue, p.slot[2]);
		Check(pooled.size() == 2 && pooled[0].file == "gram.bzn" && pooled[1].file == "Wireless.bzn", "a pool draws from its maps in catalogue order and spelling");
		Check(PoolMaps(catalogue, {}).size() == catalogue.size() && PoolMaps(catalogue, { "gone.bzn" }).size() == catalogue.size(), "an empty or uninstalled pool draws from every map");
		std::vector<std::string> pool;
		Check(SetInPool(pool, catalogue, "WIRELESS.BZN", true) && pool == std::vector<std::string>{ "Wireless.bzn" }, "a map is added in the catalogue's spelling");
		Check(!SetInPool(pool, catalogue, "wireless.bzn", true) && pool.size() == 1, "a map is in the pool once");
		Check(!SetInPool(pool, catalogue, "missing.bzn", true) && !SetInPool(pool, catalogue, "", true) && pool.size() == 1, "only catalogue maps join a pool");
		Check(!SetInPool(pool, catalogue, "gram.bzn", false) && SetInPool(pool, catalogue, "Wireless.bzn", false) && pool.empty(), "removing takes out only a map that is there");
		// The draw takes its map from the pool, and the Map setting picks within it.
		Preset ffaPreset; ffaPreset.value[Map] = 2;
		for(uint32_t seed = 0; seed < 400; ++seed)
		{
			Check(Draw(Preset(), seed, PoolMaps(catalogue, defaults.slot[2]), "").map != "big.bzn", "a pooled draw stays in the pool");
			const auto r = Draw(ffaPreset, seed, PoolMaps(catalogue, { "gram.bzn", "big.bzn" }), "");
			Check(r.map == "big.bzn", "Random FFA picks the pool's FFA map");
		}
		// The editor's list file.
		const std::string poolList = PoolListFile(2, "Vacuum \"Map\" Pack", { "gram.bzn", "Wireless.bzn" });
		int nesting = 0; for(char c : poolList) { if(c == '{') ++nesting; if(c == '}') --nesting; Check(nesting >= 0, "the pool list's braces never close early"); }
		Check(nesting == 0 && poolList.find("CreateControl(\"VrvPoolList\", \"WINDOW\")") != std::string::npos && poolList.find("UseVar(\"vrv.ui.text\");") != std::string::npos,
			"the pool list is one root window with a list that has a variable");
		Check(poolList.find("AddTextItem(\"0\", \"Slot 2 Vacuum Map Pack: 2 maps\");") != std::string::npos && poolList.find("AddTextItem(\"2\", \"  Wireless.bzn\");") != std::string::npos,
			"the pool list names the slot and each of its maps");
		Check(PoolListFile(4, "FFA Brawl", {}).find("every map (the pool is empty)") != std::string::npos && PoolListFile(0, "", {}).find("Press Map pool") != std::string::npos,
			"an empty pool says it draws from every map");
		for(unsigned char c : poolList) Check(c < 127, "the pool list is ASCII");
		// The Instant Action list's names (T-441): the list shows them, and a
		// selection given as a path, a bare name or a shown name still finds its map.
		const auto named = ParseMaps("chill.bzn|1|0|[VRV] ST: Big Chill\nbraveliltoaster.bzn|1|1|[VRV] (vac34) Brave Lil Toaster\nWireless.bzn|1|1|\nold.bzn|4|1\n");
		Check(named.size() == 4 && named[0].title == "[VRV] ST: Big Chill" && !named[0].own && named[1].own && named[2].own && named[2].title.empty(), "a list line carries the shown name");
		Check(named[3].own && named[3].bases == 4 && named[3].title.empty(), "a line without a name still reads its own-map mark");
		Check(FindMap(named, "chill.bzn") == &named[0] && FindMap(named, "CHILL") == &named[0] && FindMap(named, "Missions\\Instant\\VRV Skirmish\\chill\\chill.bzn") == &named[0],
			"a selection by file, bare name or path finds its map");
		Check(FindMap(named, "[vrv] st: big chill") == &named[0] && !FindMap(named, "") && !FindMap(named, "Big Chill") && !FindMap(named, "missing.bzn"), "a shown name finds its map, a part of one does not");
		std::vector<std::string> picked;
		Check(SetInPool(picked, named, "Missions\\chill.bzn", true) && picked == std::vector<std::string>{ "chill.bzn" }, "a map selected by path joins the pool by its file");
		const std::string namedList = PoolListFile(2, "Vacuum Map Pack", { "Wireless.bzn", "chill.bzn", "braveliltoaster.bzn" }, named);
		Check(namedList.find("AddTextItem(\"1\", \"  [VRV] (vac34) Brave Lil Toaster\");") != std::string::npos && namedList.find("AddTextItem(\"2\", \"  [VRV] ST: Big Chill\");") != std::string::npos &&
			namedList.find("AddTextItem(\"3\", \"  Wireless.bzn\");") != std::string::npos, "the pool list shows the Instant Action names in their order, a file where there is none");
		// Every Map setting draws only maps that suit it (T-442): Random FFA
		// on vacuum34's duels takes the catalogue's FFA maps, never a duel.
		Check(Fits(catalogue[3], 2) && !Fits(catalogue[0], 2) && Fits(catalogue[0], 1) && !Fits(catalogue[3], 1) && Fits(catalogue[0], 3) && !Fits(catalogue[4], 3) &&
			Fits(catalogue[4], 0) && Fits(catalogue[3], 4), "1v1, FFA and VRV maps each take their own maps, Random and Same as last any");
		const auto ffaOnDuels = SlotMaps(catalogue, defaults.slot[2], 2);
		Check(ffaOnDuels.size() == 2 && ffaOnDuels[0].file == "big.bzn" && ffaOnDuels[1].file == "ffa.bzn", "a pool without FFA maps gives Random FFA every FFA map");
		const auto ffaInPool = SlotMaps(catalogue, { "gram.bzn", "ffa.bzn" }, 2);
		Check(ffaInPool.size() == 1 && ffaInPool[0].file == "ffa.bzn", "Random FFA keeps to the pool's FFA maps");
		Check(SlotMaps(catalogue, { "big.bzn", "duel.bzn" }, 1).size() == 1 && SlotMaps(catalogue, {}, 3).size() == 3 && SlotMaps(catalogue, { "big.bzn" }, 0).size() == 1,
			"1v1 keeps the pool's duels, VRV maps on every map takes vacuum34's, Random keeps the pool");
		for(uint32_t seed = 0; seed < 400; ++seed)
			Check(catalogue[0].file != Draw(ffaPreset, seed, SlotMaps(catalogue, defaults.slot[2], 2), "").map && Draw(ffaPreset, seed, SlotMaps(catalogue, defaults.slot[2], 2), "").map != "gram.bzn",
				"FFA Brawl on a duel pool never draws a duel");
		const std::string ffaList = PoolListFile(4, "FFA Brawl", { "gram.bzn", "big.bzn" }, catalogue, 2, "Not added: x is not a FFA map");
		Check(ffaList.find("Slot 4 FFA Brawl: 2 maps\");") != std::string::npos && ffaList.find("\"  gram.bzn  (not FFA: skipped)\"") != std::string::npos &&
			ffaList.find("\"  big.bzn\"") != std::string::npos && ffaList.find("\"Not added: x is not a FFA map\"") != std::string::npos, "the pool list marks maps its Map setting skips and shows the note");
		Check(PoolListFile(4, "FFA Brawl", { "gram.bzn" }, catalogue, 2).find("none FFA: PLAY NOW takes every FFA map") != std::string::npos &&
			PoolListFile(4, "FFA Brawl", {}, catalogue, 2).find("every FFA map (the pool is empty)") != std::string::npos, "a pool with no fitting map says what PLAY NOW takes instead");
		Check(ListText("100% \"x\" \\y", 80) == "100 x y", "list text drops quotes, backslashes and format marks");
		// Same as last: its map with a small preview on Play Presets.
		const auto shown = ParseMaps("chill.bzn|1|0|[VRV] ST: Big Chill|chill.bmp\nbad.bzn|1|0|Bad|evil\".dds\n");
		Check(shown.size() == 2 && shown[0].preview == "chill.bmp", "a list line carries the map's preview");
		const std::string lastFile = LastMapFile(shown, "chill.bzn");
		int lastDepth = 0; for(char c : lastFile) { if(c == '{') ++lastDepth; if(c == '}') --lastDepth; Check(lastDepth >= 0, "the last map's braces never close early"); }
		Check(lastDepth == 0 && lastFile.find("CreateControl(\"VrvLastMap\", \"WINDOW\")") != std::string::npos && lastFile.find("Image(\"chill.bmp\");") != std::string::npos &&
			lastFile.find("Text(\"[VRV] ST: Big Chill\");") != std::string::npos && lastFile.find("Position(115, 42);") != std::string::npos, "the last map shows its preview with its Instant Action name under it");
		Check(LastMapFile(shown, "bad.bzn").find("Image(") == std::string::npos && LastMapFile(shown, "").find("none yet: PLAY NOW sets it") != std::string::npos &&
			LastMapFile(shown, "").find("Image(") == std::string::npos, "an unsafe preview or no last map shows no picture");
		// A values file shows the page again as its slots want it (T-487):
		// the files New-MainMenu.ps1 writes, by slot, setting and value.
		std::vector<std::vector<int>> mapsOf(10, std::vector<int>(1, 0));
		mapsOf[2][0] = 4; mapsOf[9][0] = 1;
		const std::string playView = ViewLines("vrv_play", { "map" }, mapsOf, 3);
		Check(playView.find("Exec(\"vrv_play_view_1_map0.cfg\");\r\n") == 0 && playView.find("Exec(\"vrv_play_view_3_map4.cfg\");") != std::string::npos &&
			playView.find("Exec(\"vrv_play_view_10_map1.cfg\");") != std::string::npos, "each Play Presets slot runs the view file of its Map choice");
		const std::string opens = "Exec(\"vrv_play_open_3.cfg\");\r\n";
		Check(playView.size() > opens.size() && playView.compare(playView.size() - opens.size(), opens.size(), opens) == 0, "the page opens on the slot it was left on, after the views");
		std::vector<std::vector<int>> mpiOf(10, std::vector<int>(2, 0));
		mpiOf[0] = { 1, 0 }; mpiOf[1] = { 0, 1 };
		const std::string mpiView = ViewLines("vrv_mpi", { "session", "visible" }, mpiOf, 0);
		Check(mpiView.find("Exec(\"vrv_mpi_view_1_session1.cfg\");\r\nExec(\"vrv_mpi_view_1_visible0.cfg\");\r\n") == 0 &&
			mpiView.find("Exec(\"vrv_mpi_view_2_visible1.cfg\");") != std::string::npos, "an MPI NOW slot runs a view file per setting");
		Check(mpiView.find("Exec(\"vrv_mpi_open_1.cfg\");") != std::string::npos && ViewLines("vrv_mpi", {}, {}, 11) == "Exec(\"vrv_mpi_open_1.cfg\");\r\n",
			"a slot out of range opens slot 1");
		Preset sameAsLast; sameAsLast.value[Map] = 4;
		Check(Draw(sameAsLast, 7, catalogue, "duel.bzn").map == "duel.bzn", "Same as last plays the last map");
	}
	// Map Creator's guide buttons: trip numbers to Steam pages.
	{
		using namespace vrv::guides;
		Check(kCOUNT == 11 && !ForTrip(kTRIP_BASE - 1) && !ForTrip(kTRIP_BASE + kCOUNT) && !ForTrip(1) && !ForTrip(2) && !ForTrip(3), "only guide trips open a page");
		std::set<std::string> ids;
		for(int i = 0; i < kCOUNT; ++i)
		{
			const Guide *g = ForTrip(kTRIP_BASE + i);
			Check(g == &kGUIDES[i] && std::strlen(g->id) == 10 && std::strspn(g->id, "0123456789") == 10 && ids.insert(g->id).second, "each guide is one Workshop id");
			Check(Url(*g) == std::string("https://steamcommunity.com/sharedfiles/filedetails/?id=") + g->id, "a guide opens its Workshop page");
		}
	}
	std::printf("PASS: %d PLAY NOW draw checks.\n", checks);
}
