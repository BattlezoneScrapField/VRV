#pragma once
// PLAY NOW: the next one-click Instant Action game, drawn from a preset.
//
// The main menu cannot draw anything itself (its cfg language has no random
// source, arithmetic or branches), so the mission DLL draws the next game
// while the current one starts and writes it as the plain command list the
// PLAY NOW button runs (vrv_playnow_roll.cfg, tools/New-MainMenu.ps1 ships
// the first one). Everything here is a pure function of the preset, the seed
// and the map list: the same seed and preset give the same game again.
//
// Preset values index the choices on the Play Presets page; 0 is Random
// except the explicit Off/On stat multipliers, whose 0 is Off. Keep the keys
// and the order of choices equal to $playSettings in
// tools/New-MainMenu.ps1.
#include <algorithm>
#include <cstdarg>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <string>
#include <utility>
#include <vector>

namespace vrv { namespace playroll {

enum Key { Map, MyRace, CpuRace, Difficulty, CpuForce, MyForce, CpuScrap, Bases, Aip, Cpus, Allies, Aces,
	Sniper, Respawn, Bonus, Commander, DoubleHp, DoubleAmmo, ConcurrentExtractor, EnhanceAiWeapons, KEY_COUNT };
// Shell variable names: vrv.play.<slot>.<name>.
inline const char *KeyName(int k)
{
	static const char *const names[KEY_COUNT] = { "map", "myrace", "cpurace", "difficulty", "cpuforce", "myforce", "cpuscrap",
		"bases", "aip", "cpus", "allies", "aces", "sniper", "respawn", "bonus", "commander", "doublehp", "doubleammo",
		"concurrentextractor", "enhanceaiweapons" };
	return (k >= 0 && k < KEY_COUNT) ? names[k] : "";
}
// The setting's key from its variable name ("doublehp"), -1 when unknown.
inline int KeyFromName(const char *name)
{
	if(!name) return -1;
	for(int k = 0; k < KEY_COUNT; ++k) if(std::string(KeyName(k)) == name) return k;
	return -1;
}
// The number of choices of each setting (Random included).
inline int Choices(int k)
{
	static const int counts[KEY_COUNT] = { 5, 6, 6, 4, 4, 4, 6, 5, 5, 4, 4, 6, 4, 3, 5, 3, 11, 11, 2, 2 };
	return (k >= 0 && k < KEY_COUNT) ? counts[k] : 1;
}

// The two stat multipliers do not store a choice index: they store TENS OF
// PERCENT (10..20, eleven slider positions = 100%..200%), the slider's own
// unit, so a label can print the value as <v>0%. Everything else stores the
// index of its choice list.
inline const int kSTAT_MIN = 10, kSTAT_MAX = 20;
inline bool IsStatKey(int k) { return k == DoubleHp || k == DoubleAmmo; }
inline int StatClamp(int value) { return value < kSTAT_MIN ? kSTAT_MIN : (value > kSTAT_MAX ? kSTAT_MAX : value); }

struct Preset { int value[KEY_COUNT] = {}; };

// One Instant Action map of VRV's catalogue (vrv_playnow_maps.txt, written by
// tools/New-PlayNowMaps.ps1): its file, the computer bases it has room for,
// whether it is one of vacuum34's own maps, the name the Instant Action list
// shows (the .inf's missionName) and its preview picture (mapTga); the last
// two are empty in an older list.
struct MapEntry { std::string file; int bases = 1; bool own = false; std::string title, preview; };

inline std::string Trim(const std::string &s)
{
	size_t a = 0, b = s.size();
	while(a < b && (s[a] == ' ' || s[a] == '\t' || s[a] == '\r' || s[a] == '\n')) ++a;
	while(b > a && (s[b - 1] == ' ' || s[b - 1] == '\t' || s[b - 1] == '\r' || s[b - 1] == '\n')) --b;
	return s.substr(a, b - a);
}
// A map file name the shell can take in a Cmd: no spaces, quotes or path.
inline bool SafeMapFile(const std::string &f)
{
	if(f.size() < 5 || f.size() > 63) return false;
	for(char c : f) if(!((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '_' || c == '-' || c == '.')) return false;
	const std::string ext = f.substr(f.size() - 4);
	return ext == ".bzn" || ext == ".BZN";
}
// Whether a map suits a slot's Map setting: 1 Random 1v1, 2 Random FFA, 3 VRV
// maps (vacuum34's own); Random and Same as last take any map.
inline bool Fits(const MapEntry &m, int mapChoice)
{
	if(mapChoice == 1) return m.bases == 1;
	if(mapChoice == 2) return m.bases >= 2;
	if(mapChoice == 3) return m.own;
	return true;
}
// The kind of map a Map setting wants, for the pool editor's lines.
inline const char *FitName(int mapChoice) { return mapChoice == 1 ? "1v1" : mapChoice == 2 ? "FFA" : mapChoice == 3 ? "vacuum34" : ""; }

// Lines "file|bases|own|title|preview" (title and preview may be missing);
// anything else is skipped.
inline std::vector<MapEntry> ParseMaps(const std::string &text)
{
	std::vector<MapEntry> maps;
	size_t at = 0;
	while(at < text.size() && maps.size() < 4096)
	{
		size_t end = text.find('\n', at);
		if(end == std::string::npos) end = text.size();
		const std::string line = Trim(text.substr(at, end - at));
		at = end + 1;
		if(line.empty() || line[0] == '#' || line[0] == '/') continue;
		const size_t p1 = line.find('|'), p2 = (p1 == std::string::npos) ? p1 : line.find('|', p1 + 1);
		if(p2 == std::string::npos) continue;
		MapEntry m;
		m.file = Trim(line.substr(0, p1));
		m.bases = std::atoi(line.substr(p1 + 1, p2 - p1 - 1).c_str());
		const size_t p3 = line.find('|', p2 + 1);
		m.own = Trim(line.substr(p2 + 1, p3 == std::string::npos ? std::string::npos : p3 - p2 - 1)) == "1";
		if(p3 != std::string::npos)
		{
			const size_t p4 = line.find('|', p3 + 1);
			m.title = Trim(line.substr(p3 + 1, p4 == std::string::npos ? std::string::npos : p4 - p3 - 1)).substr(0, 80);
			if(p4 != std::string::npos) m.preview = Trim(line.substr(p4 + 1)).substr(0, 63);
		}
		if(SafeMapFile(m.file) && m.bases >= 1 && m.bases <= 14) maps.push_back(m);
	}
	return maps;
}

// splitmix32: small, fast and the same on every machine.
struct Rng
{
	uint32_t state;
	explicit Rng(uint32_t seed) : state(seed) {}
	uint32_t Next() { uint32_t z = (state += 0x9E3779B9u); z = (z ^ (z >> 16)) * 0x85EBCA6Bu; z = (z ^ (z >> 13)) * 0xC2B2AE35u; return z ^ (z >> 16); }
	int Below(int n) { return n <= 1 ? 0 : static_cast<int>(Next() % static_cast<uint32_t>(n)); }
	int Range(int lo, int hi) { return lo + Below(hi - lo + 1); }
};

// A seed reads as eight letters and digits, "K7Q2-M9XA" (Crockford's base 32:
// no I, L, O or U to misread). Anything else typed into the Seed field is
// hashed, so a word works as a seed too.
inline std::string SeedCode(uint32_t seed)
{
	static const char alphabet[] = "0123456789ABCDEFGHJKMNPQRSTVWXYZ";
	char out[10];
	uint64_t v = seed;
	for(int i = 7; i >= 0; --i) { out[i < 4 ? i : i + 1] = alphabet[v & 31]; v >>= 5; }
	out[4] = '-'; out[9] = 0;
	return out;
}
inline bool ParseSeed(const std::string &input, uint32_t &seed)
{
	std::string s;
	for(char c : input) if(c != ' ' && c != '-' && c != '\t') s += static_cast<char>((c >= 'a' && c <= 'z') ? c - 32 : c);
	if(s.empty()) return false;
	static const char alphabet[] = "0123456789ABCDEFGHJKMNPQRSTVWXYZ";
	uint64_t v = 0; bool code = s.size() == 8;
	for(size_t i = 0; code && i < s.size(); ++i)
	{
		const char *p = nullptr;
		for(const char *a = alphabet; *a; ++a) if(*a == s[i]) { p = a; break; }
		if(!p) code = false; else v = (v << 5) | static_cast<uint64_t>(p - alphabet);
	}
	if(code && v <= 0xFFFFFFFFull) { seed = static_cast<uint32_t>(v); return true; }
	uint32_t h = 2166136261u;
	for(char c : s) { h ^= static_cast<unsigned char>(c); h *= 16777619u; }
	seed = h;
	return true;
}

// The races as the game spells them: 'i' ISDF, 'f' Scion, 'e' Hadean, 'c' Cerberi.
static const int kRace[4] = { 'i', 'f', 'e', 'c' };
// VSR modes (options.instant.int29) with their recycler and starting list.
static const char *const kBaseRecycler[4] = { "ivrecy_vsr", "ivrecy_12svsr", "ivrecy_12xvsr", "ivrecy_mb" };
static const char *const kBaseList[4] = { "stratstartingvsr.odf", "stratstartingvsr.odf", "stratstartingvsr.odf", "vsr-stock13stratstarting.odf" };
// AI plan sets (options.instant.int30 and string0).
static const char *const kAip[7] = { "vsr_", "vsr_bh_e_new_", "vsr_bh_d_new_", "vsr_bh_h_new_", "vsr_lvl4_", "vsr_lvl5_", "stock_" };
// Hover ace presets (bool4..11 enemy, bool12..19 allies): On, Chance, Height,
// Bob, Air, Rest, Range, Lift. Equal to $HoverPresets in New-InstantPages.ps1.
static const int kAces[4][8] = { { 1, 5, 8, 1, 7, 7, 180, 4 }, { 1, 12, 10, 2, 9, 5, 200, 5 }, { 1, 30, 12, 2, 11, 4, 220, 6 }, { 1, 60, 16, 3, 14, 3, 260, 8 } };
static const char *const kAceNames[5] = { "off", "light", "medium", "flying", "vets" };

// The FFA page's race variable of computer #n (2..14) and alliance group
// variable of side n (0 = you, 1..14 computers); New-InstantPages.ps1.
inline int CpuRaceInt(int n) { static const int extra[4] = { 4, 6, 27, 31 }; return n >= 11 ? extra[n - 11] : 5 + n; }
inline int GroupInt(int n) { return n >= 11 ? n - 11 : 16 + n; }

struct Roll
{
	std::vector<std::string> commands;	// the PLAY NOW button's command list
	std::string summary;			// one line for VRV.log and the player
	std::string map;
};

inline void Add(std::vector<std::string> &out, const char *fmt, ...)
{
	char line[256];
	va_list args; va_start(args, fmt); vsnprintf(line, sizeof(line), fmt, args); va_end(args);
	out.push_back(line);
}

// Draws one game. LastMap: the map of the roll before (for "Same as last").
inline Roll Draw(const Preset &p, uint32_t seed, const std::vector<MapEntry> &maps, const std::string &lastMap)
{
	Rng rng(seed);
	auto pick = [&](int k, int fixedChoices) { const int v = p.value[k]; return (v <= 0 || v > fixedChoices) ? -1 : v - 1; };
	Roll r;
	// Map: every draw below comes after it, so a seed keeps its game even
	// when the list gains maps at the end.
	std::vector<const MapEntry *> pool;
	const int mapChoice = p.value[Map];
	for(const auto &m : maps) if(Fits(m, mapChoice)) pool.push_back(&m);
	if(pool.empty()) for(const auto &m : maps) pool.push_back(&m);
	const MapEntry *map = pool.empty() ? nullptr : pool[rng.Below(static_cast<int>(pool.size()))];
	if(mapChoice == 4 && SafeMapFile(lastMap))
		for(const auto &m : maps) if(m.file == lastMap) map = &m;
	const std::string file = map ? map->file : std::string("braveliltoaster.bzn");
	const int bases = map ? map->bases : 1;
	r.map = file;

	int my = pick(MyRace, 4);
	if(my < 0) my = rng.Below(3);	// T-771: Random is exactly ISDF, Scion or Hadean (no Cerberi spawn)
	int cpuChoice = p.value[CpuRace];
	int cpu = (cpuChoice >= 1 && cpuChoice <= 4) ? cpuChoice - 1 : (cpuChoice == 5 ? my : rng.Below(4));
	const int difficulty = pick(Difficulty, 3) >= 0 ? pick(Difficulty, 3) : rng.Below(3);
	const int cpuForce = pick(CpuForce, 3) >= 0 ? pick(CpuForce, 3) : rng.Below(3);
	const int myForce = pick(MyForce, 3) >= 0 ? pick(MyForce, 3) : rng.Below(3);
	const int cpuScrap = pick(CpuScrap, 5) >= 0 ? pick(CpuScrap, 5) : rng.Below(5);
	const int base = pick(Bases, 4) >= 0 ? pick(Bases, 4) : rng.Below(4);
	int aip;
	switch(p.value[Aip])
	{
	case 1: aip = 0; break;
	case 2: aip = 1 + difficulty; break;		// Boxhead easy/medium/hard by difficulty
	case 3: aip = 4 + rng.Below(2); break;		// Aegeis 4 or 5
	case 4: aip = 6; break;
	default: aip = rng.Below(6); break;		// Random keeps to the VSR-made plans
	}
	// Stock plans exist for the stock races only.
	if(aip == 6 && (kRace[cpu] == 'e' || kRace[cpu] == 'c')) aip = 0;
	const int aces = (p.value[Aces] >= 1 && p.value[Aces] <= 5) ? p.value[Aces] - 1 : rng.Below(5);
	static const int sniperValue[3] = { 2, 0, 1 };	// Off, Start, Respawn
	const int sniper = sniperValue[pick(Sniper, 3) >= 0 ? pick(Sniper, 3) : rng.Below(3)];
	const int respawn = pick(Respawn, 2) >= 0 ? pick(Respawn, 2) : rng.Below(2);
	const int bonus = pick(Bonus, 4) >= 0 ? pick(Bonus, 4) : rng.Below(4);
	const int commander = pick(Commander, 2) >= 0 ? pick(Commander, 2) : 1;

	// String values go in single quotes: the console takes a value with '-'
	// (the seed code, "vsr-stock13...") only quoted (VRV.log showed the
	// unquoted seed never arrived).
	auto &c = r.commands;
	const std::string code = SeedCode(seed);
	Add(c, "Cmd(\"vrv.play.lastseed '%s'\");", code.c_str());
	Add(c, "Cmd(\"vrv.play.lastmap '%s'\");", file.c_str());
	Add(c, "Cmd(\"vrv.play.pending 1\");");
	Add(c, "cmd(\"shell.stopSound mire22_2.wav\");");
	Add(c, "Cmd(\"shell.instant.load\");");
	Add(c, "Cmd(\"shell.instant.name '%s'\");", file.c_str());
	// The map's own settings first (its .inf), then the draw on top.
	Add(c, "cmd(\"shell.instant.loadDataSelChanged\");");
	// Native race variables have CONST (0x4): console assignments are
	// rejected. The mission's NoteStartedGame applies this handoff via SDK.
	Add(c, "Cmd(\"vrv.play.startmyrace %d\");", kRace[my]);
	Add(c, "Cmd(\"vrv.play.starthisrace %d\");", kRace[cpu]);
	Add(c, "Cmd(\"shell.instant.difficulty %d\");", difficulty);
	Add(c, "Cmd(\"shell.instant.computerforce %d\");", cpuForce);
	Add(c, "Cmd(\"shell.instant.playerforce %d\");", myForce);
	Add(c, "Cmd(\"options.instant.bool21 %d\");", cpuScrap);
	Add(c, "Cmd(\"options.instant.int29 %d\");", base);
	Add(c, "Cmd(\"options.instant.string1 '%s'\");", kBaseRecycler[base]);
	Add(c, "Cmd(\"options.instant.string3 '%s'\");", kBaseList[base]);
	Add(c, "Cmd(\"options.instant.int30 %d\");", aip);
	Add(c, "Cmd(\"options.instant.string0 '%s'\");", kAip[aip]);
	Add(c, "Cmd(\"options.instant.int28 %d\");", sniper);
	Add(c, "Cmd(\"options.instant.bool0 %d\");", respawn);
	Add(c, "Cmd(\"options.instant.int5 %d\");", bonus);
	Add(c, "Cmd(\"options.instant.bool3 %d\");", commander);
	// Stat multipliers are explicit percentages, 100..200 in steps of ten; they
	// never randomize. The preset's choice 0..10 is the step count.
	Add(c, "Cmd(\"vrv.match.doublehp %d\");", StatClamp(p.value[DoubleHp]));
	Add(c, "Cmd(\"vrv.match.doubleammo %d\");", StatClamp(p.value[DoubleAmmo]));
	Add(c, "Cmd(\"vrv.match.concurrentextractor %d\");", p.value[ConcurrentExtractor] == 1 ? 1 : 0);
	// T-739: Off/On, never random: Off keeps the computers on stock weapons.
	Add(c, "Cmd(\"vrv.match.enhanceaiweapons %d\");", p.value[EnhanceAiWeapons] == 1 ? 1 : 0);
	// Always a commander game: the owner does not support pilot mode.
	Add(c, "Cmd(\"shell.instant.goaltype 1\");");
	for(int group = 0; group < 2; ++group)
	{
		const int first = group ? 12 : 4;
		if(aces == 0) Add(c, "Cmd(\"options.instant.bool%d 0\");", first);
		else for(int o = 0; o < 8; ++o) Add(c, "Cmd(\"options.instant.bool%d %d\");", first + o, kAces[aces - 1][o]);
	}
	// FFA maps: how many computers, their races and who is allied with whom.
	int computers = 1;
	char sides[64] = "";
	if(bases > 1)
	{
		switch(p.value[Cpus])
		{
		case 1: computers = rng.Range(1, bases > 2 ? bases / 3 + 1 : 1); break;
		case 2: computers = (bases + 1) / 2; break;
		case 3: computers = bases; break;
		default: computers = rng.Range(1, bases); break;
		}
		int allies = (p.value[Allies] >= 1 && p.value[Allies] <= 3) ? p.value[Allies] : 1 + rng.Below(3);
		Add(c, "Cmd(\"options.instant.int%d 1\");", GroupInt(0));
		for(int n = 1; n <= bases; ++n)
		{
			if(n >= 2)
			{
				int race = 0;
				if(n <= computers)
					race = kRace[(cpuChoice >= 1 && cpuChoice <= 4) ? cpuChoice - 1 : (cpuChoice == 5 ? my : rng.Below(4))];
				Add(c, "Cmd(\"options.instant.int%d %d\");", CpuRaceInt(n), race);
			}
			int g = n + 1;					// everyone for themselves
			if(allies == 2 && n > 1 && rng.Below(3) == 0) g = 1;	// a few fight for you
			if(allies == 3) g = (n % 2) ? 2 : 1;		// two teams: odd computers against you
			Add(c, "Cmd(\"options.instant.int%d %d\");", GroupInt(n), g);
		}
		static const char *const allyText[4] = { "", "everyone vs all", "allies for you", "teams" };
		snprintf(sides, sizeof(sides), ", FFA %d of %d computers, %s", computers, bases, allyText[allies]);
	}
	Add(c, "Cmd(\"shell.instant.launch\");");
	static const char *const raceText[4] = { "ISDF", "Scion", "Hadean", "Cerberi" };
	static const char *const levelText[3] = { "easy", "medium", "hard" };
	static const char *const baseText[4] = { "standard", "plus", "experimental", "stock" };
	char summary[320];
	snprintf(summary, sizeof(summary), "seed %s: %s, %s vs %s, %s, %s bases, plans %s, aces %s%s", code.c_str(), file.c_str(),
		raceText[my], raceText[cpu], levelText[difficulty], baseText[base], kAip[aip], kAceNames[aces], sides);
	r.summary = summary;
	return r;
}

// The PLAY NOW roll file: the hidden control the button activates.
inline std::string RollFile(const Roll &r)
{
	std::string out = "// VRV writes this file: the next PLAY NOW game (" + r.summary + ").\r\n";
	out += "CreateControl(\"VrvPlayNowRoll\", \"WINDOW\")\r\n{\r\n\tGeometry(\"LEFT\", \"TOP\");\r\n\tSize(1, 1);\r\n\tStyle(\"TRANSPARENT\", \"INERT\");\r\n";
	out += "\tOnEvent(\"Control::ActivateSelf\")\r\n\t{\r\n";
	for(const auto &line : r.commands) out += "\t\t" + line + "\r\n";
	out += "\t}\r\n}\r\n";
	return out;
}

// Upgrade an already persisted roll before the shell creates its controls.
// Keep its seed, map, settings and all other bytes; older rolls attempted
// console writes to CONST race variables and left map names unquoted.
inline std::string UpgradeRoll(std::string text)
{
	for(const char* key : {"doublehp", "doubleammo", "concurrentextractor", "enhanceaiweapons"}) {
		const std::string name=std::string("vrv.match.")+key;
		const auto launch=text.find("Cmd(\"shell.instant.launch\");");
		// An older roll never named them: 10 is 100% (and 0 for the Off/On
		// extractor and AI weapon switches).
		const bool onOff = std::string(key) == "concurrentextractor" || std::string(key) == "enhanceaiweapons";
		const char *value = onOff ? "0" : "10";
		if(text.find(name)==text.npos && launch!=text.npos) text.insert(launch,"Cmd(\""+name+" "+value+"\");\r\n");
	}
	for(const auto &field : { std::pair<const char*, const char*>{ "options.instant.myrace", "vrv.play.startmyrace" },
		{ "options.instant.hisrace", "vrv.play.starthisrace" } })
	{
		const std::string from = std::string("Cmd(\"") + field.first + " ";
		const std::string to = std::string("Cmd(\"") + field.second + " ";
		for(size_t at = 0; (at = text.find(from, at)) != text.npos; at += to.size()) text.replace(at, from.size(), to);
	}
	const std::string key = "Cmd(\"shell.instant.name ";
	for(size_t at = 0; (at = text.find(key, at)) != text.npos; )
	{
		const size_t start = at + key.size(), end = text.find("\");", start);
		if(end == text.npos) break;
		const std::string name = text.substr(start, end - start);
		if(SafeMapFile(name)) { text.insert(end, "'"); text.insert(start, "'"); at = end + 4; }
		else at = end + 2;
	}
	return text;
}

// Slot names are typed by the player: keep them shell-safe.
inline std::string SafeText(const std::string &s, size_t limit)
{
	std::string out;
	for(char c : s) if(out.size() < limit && c >= 32 && c < 127 && c != '"' && c != '\'' && c != '\\' && c != ';') out += c;
	return out;
}

// Play Presets map pools: the maps a slot's PLAY NOW draws from, chosen on
// the Instant Action page with its preview (the pool editor, T-434). Stored
// in addon\VRV Menu\vrv_play_pools.txt as lines "slot|map.bzn,map.bzn". A
// slot without maps draws from every map; the Map setting (1v1, FFA, VRV
// maps, same as last) then picks within the pool.
struct Pools { std::vector<std::string> slot[11]; bool stored = false; };

inline std::string Folded(std::string s) { for(char &c : s) if(c >= 'A' && c <= 'Z') c = static_cast<char>(c + 32); return s; }
inline Pools ParsePools(const std::string &text)
{
	Pools p;
	size_t at = 0;
	while(at < text.size())
	{
		size_t end = text.find('\n', at);
		if(end == std::string::npos) end = text.size();
		const std::string line = Trim(text.substr(at, end - at));
		at = end + 1;
		const size_t bar = line.find('|');
		if(line.empty() || line[0] == '#' || bar == std::string::npos) continue;
		const int s = std::atoi(line.substr(0, bar).c_str());
		if(s < 1 || s > 10) continue;
		p.stored = true;
		auto &pool = p.slot[s];
		pool.clear();
		size_t from = bar + 1;
		while(from <= line.size() && pool.size() < 512)
		{
			size_t comma = line.find(',', from);
			if(comma == std::string::npos) comma = line.size();
			const std::string file = Trim(line.substr(from, comma - from));
			bool seen = false;
			for(const auto &f : pool) if(Folded(f) == Folded(file)) seen = true;
			if(SafeMapFile(file) && !seen) pool.push_back(file);
			from = comma + 1;
		}
	}
	return p;
}
inline std::string FormatPools(const Pools &p)
{
	std::string out = "# VRV writes this file: the map pool of each Play Presets slot (empty = every map).\r\n";
	for(int s = 1; s <= 10; ++s)
	{
		out += std::to_string(s) + "|";
		for(size_t i = 0; i < p.slot[s].size(); ++i) out += (i ? "," : "") + p.slot[s][i];
		out += "\r\n";
	}
	return out;
}
// Before the player stores any pool: Vacuum Map Pack (slot 2) holds
// vacuum34's own maps.
inline Pools DefaultPools(const std::vector<MapEntry> &maps)
{
	Pools p;
	for(const auto &m : maps) if(m.own) p.slot[2].push_back(m.file);
	return p;
}
// The catalogue maps of a pool, in catalogue order; every map when the pool
// is empty or none of its maps is installed any more.
inline std::vector<MapEntry> PoolMaps(const std::vector<MapEntry> &maps, const std::vector<std::string> &pool)
{
	std::vector<MapEntry> out;
	for(const auto &m : maps) for(const auto &f : pool) if(Folded(f) == Folded(m.file)) { out.push_back(m); break; }
	return out.empty() ? maps : out;
}
// The maps a slot's PLAY NOW draws from: the pool's maps that suit its Map
// setting. When none does (an empty pool, or one made for another setting:
// vacuum34's duels on an FFA slot), every map that suits it, so Random FFA
// never falls back to a duel.
inline std::vector<MapEntry> SlotMaps(const std::vector<MapEntry> &maps, const std::vector<std::string> &pool, int mapChoice)
{
	std::vector<MapEntry> out;
	for(const auto &m : PoolMaps(maps, pool)) if(Fits(m, mapChoice)) out.push_back(m);
	if(out.empty()) for(const auto &m : maps) if(Fits(m, mapChoice)) out.push_back(m);
	if(out.empty()) return maps;
	return out;
}
// The catalogue map the Instant Action list has selected: its file in any
// letter case, with or without a folder or the .bzn, or its shown name.
inline const MapEntry *FindMap(const std::vector<MapEntry> &maps, const std::string &selected)
{
	const std::string whole = Folded(Trim(selected));
	const size_t slash = whole.find_last_of("\\/");
	const std::string file = slash == std::string::npos ? whole : whole.substr(slash + 1);
	if(file.empty()) return nullptr;
	for(const auto &m : maps)
	{
		const std::string f = Folded(m.file);
		if(f == file || f == file + ".bzn" || (!m.title.empty() && Folded(m.title) == whole)) return &m;
	}
	return nullptr;
}
// A map's number for the pool editor, which tools/New-SkirmishMaps.ps1
// (Get-MapId) writes into its catalogue .inf as options_instant_float30:
// selecting a map in the shell applies it, and the menu trip, which never
// sees the shell's selection, reads it. FNV-1a of the lower-case file name,
// 24 bits plus one: exact in a float.
inline int MapId(const std::string &file)
{
	uint32_t h = 2166136261u;
	for(char c : Folded(file)) { h ^= static_cast<unsigned char>(c); h *= 16777619u; }
	return static_cast<int>(h & 0xFFFFFFu) + 1;
}
inline const MapEntry *FindMapId(const std::vector<MapEntry> &maps, int id)
{
	if(id < 1) return nullptr;
	for(const auto &m : maps) if(MapId(m.file) == id) return &m;
	return nullptr;
}
// Adds or removes one catalogue map (FindMap; the catalogue's spelling is
// stored). False when nothing changed.
inline bool SetInPool(std::vector<std::string> &pool, const std::vector<MapEntry> &maps, const std::string &file, bool add)
{
	const MapEntry *entry = FindMap(maps, file);
	if(!entry) return false;
	for(size_t i = 0; i < pool.size(); ++i) if(Folded(pool[i]) == Folded(entry->file))
	{
		if(add) return false;
		pool.erase(pool.begin() + static_cast<std::ptrdiff_t>(i));
		return true;
	}
	if(!add || pool.size() >= 512) return false;
	pool.push_back(entry->file);
	return true;
}
// Where the pool editor's list sits: centred on its panel's free middle
// (VrvPoolPanel at 143, 22, 504 x 372; buttons above, notes below), in the
// shell's centred units. tools/New-MainMenu.ps1 reads these numbers.
static const int kPOOL_LIST_X = 143, kPOOL_LIST_Y = 8, kPOOL_LIST_W = 470, kPOOL_LIST_H = 210;
// Text for a shell cfg string: printable ASCII without quotes, backslashes
// or % (a static's text is a format).
inline std::string ListText(const std::string &s, size_t limit)
{
	std::string out;
	for(char c : s) if(out.size() < limit && c >= 32 && c < 127 && c != '"' && c != '\\' && c != '%') out += c;
	return out;
}
// The name the Instant Action list shows for a map (its file when the
// catalogue has none).
inline std::string ShownName(const std::vector<MapEntry> &maps, const std::string &file)
{
	const MapEntry *m = FindMap(maps, file);
	const std::string text = m ? ListText(m->title, 80) : std::string();
	return text.empty() ? ListText(file, 63) : text;
}
// The pool editor's list (vrv_pool_list.cfg), a root window the panel
// activates: the slot, what its Map setting draws, a note from the last
// change and the pool's maps by their Instant Action names, in that list's
// alphabetical order. A map that does not suit the Map setting is marked.
inline std::string PoolListFile(int slot, const std::string &name, const std::vector<std::string> &pool, const std::vector<MapEntry> &maps = {},
	int mapChoice = 0, const std::string &note = "")
{
	char head[160];
	std::string out = "// VRV writes this file: the map pool the Play Presets pool editor shows.\r\n";
	snprintf(head, sizeof(head), "CreateControl(\"VrvPoolList\", \"WINDOW\")\r\n{\r\n\tGeometry(\"HCENTRE\", \"VCENTRE\");\r\n\tPosition(%d, %d);\r\n\tSize(%d, %d);\r\n",
		kPOOL_LIST_X, kPOOL_LIST_Y, kPOOL_LIST_W, kPOOL_LIST_H);
	out += head;
	out += "\tStyle(\"TRANSPARENT\", \"INERT\");\r\n\tCreateControl(\"List\", \"LISTBOX\")\r\n\t{\r\n";
	snprintf(head, sizeof(head), "\t\tColorGroup(\"VRVTEXT\");\r\n\t\tGeometry(\"LEFT\", \"TOP\");\r\n\t\tPosition(0, 0);\r\n\t\tSize(%d, %d);\r\n\t\tCellSize(%d, 11);\r\n",
		kPOOL_LIST_W, kPOOL_LIST_H, kPOOL_LIST_W - 15);
	out += head;
	out += "\t\tBorderSize(5);\r\n\t\tBevelSize(3);\r\n\t\tSliderPadding(5);\r\n\t\tFont(\"TINY\");\r\n\t\tStyle(\"NOSELECTION\", \"VSLIDER\");\r\n\t\tUseVar(\"vrv.ui.text\");\r\n";
	out += "\t\tItemConfig()\r\n\t\t{\r\n\t\t\tStyle(\"TRANSPARENT\");\r\n\t\t}\r\n";
	std::vector<std::string> items;
	if(slot >= 1 && slot <= 10)
	{
		const std::string kind = FitName(mapChoice);
		const std::string every = kind.empty() ? "every map" : "every " + kind + " map";
		const std::string title = "Slot " + std::to_string(slot) + " " + SafeText(name, 31) + ": ";
		std::vector<std::string> shown;
		int fitting = 0;
		for(const auto &f : pool)
		{
			if(!SafeMapFile(f)) continue;
			const MapEntry *m = FindMap(maps, f);
			const bool fits = !m || Fits(*m, mapChoice);
			fitting += fits ? 1 : 0;
			shown.push_back(ShownName(maps, f) + (fits ? "" : "  (not " + kind + ": skipped)"));
		}
		if(pool.empty()) items.push_back(title + every + " (the pool is empty)");
		else if(!fitting) items.push_back(title + std::to_string(pool.size()) + (pool.size() == 1 ? " map" : " maps") + ", none " + kind + ": PLAY NOW takes " + every);
		else items.push_back(title + std::to_string(pool.size()) + (pool.size() == 1 ? " map" : " maps"));
		if(!note.empty()) items.push_back(ListText(note, 120));
		std::sort(shown.begin(), shown.end(), [](const std::string &a, const std::string &b) { return Folded(a) < Folded(b); });
		for(const auto &s : shown) items.push_back("  " + s);
	}
	else items.push_back("Press Map pool on a Play Presets slot to edit its maps.");
	for(size_t i = 0; i < items.size(); ++i) out += "\t\tAddTextItem(\"" + std::to_string(i) + "\", \"" + items[i] + "\");\r\n";
	return out + "\t}\r\n}\r\n";
}

// Where the pool editor's map list sits: on the Instant Action list, which
// the editor hides (bzshell_instant.cfg: the page at 0, 22, 790 x 372 inside a
// border of 10, its list at the top left, 270 x 182), in the shell's centred
// units. tools/New-MainMenu.ps1 reads these numbers.
static const int kPOOL_MAPS_X = -250, kPOOL_MAPS_Y = -63, kPOOL_MAPS_W = 270, kPOOL_MAPS_H = 182;
// The pool editor's map list (vrv_pool_list.cfg, after VrvPoolList), a root
// window the editor shows in place of the Instant Action list: only the maps
// that suit the slot's Map setting, by their Instant Action names in that
// list's order, "+" before each one in the pool. Selecting a map shows its
// preview as the Instant Action list does (and applies its .inf, MapId); a
// double click adds or removes it (vrv.play.trip 10, PlayNowMenu.h PoolTrip).
// Without a slot the list is empty.
inline std::string PoolMapsFile(int slot, const std::vector<std::string> &pool, const std::vector<MapEntry> &maps, int mapChoice)
{
	char head[200];
	std::string out = "CreateControl(\"VrvPoolMaps\", \"WINDOW\")\r\n{\r\n";
	snprintf(head, sizeof(head), "\tGeometry(\"HCENTRE\", \"VCENTRE\");\r\n\tPosition(%d, %d);\r\n\tSize(%d, %d);\r\n", kPOOL_MAPS_X, kPOOL_MAPS_Y, kPOOL_MAPS_W, kPOOL_MAPS_H);
	out += head;
	out += "\tStyle(\"TRANSPARENT\");\r\n\tCreateControl(\"List\", \"LISTBOX\")\r\n\t{\r\n";
	snprintf(head, sizeof(head), "\t\tColorGroup(\"VRVBUTTON\");\r\n\t\tGeometry(\"LEFT\", \"TOP\");\r\n\t\tPosition(0, 0);\r\n\t\tSize(%d, %d);\r\n\t\tCellSize(%d, 12);\r\n",
		kPOOL_MAPS_W, kPOOL_MAPS_H, kPOOL_MAPS_W - 10);
	out += head;
	out += "\t\tBorderSize(5);\r\n\t\tBevelSize(3);\r\n\t\tFont(\"TINY\");\r\n\t\tStyle(\"VSLIDER\");\r\n\t\tCursor(\"Highlight\");\r\n\t\tUseVar(\"shell.instant.name\");\r\n"
		"\t\tNotifyParent(\"ListBox::SelChange\", \"Pick\");\r\n\t\tNotifyParent(\"ListBox::DblClick\", \"Toggle\");\r\n";
	if(slot >= 1 && slot <= 10)
	{
		struct Item { std::string shown, file; };
		std::vector<Item> items;
		for(const auto &m : maps)
		{
			if(!SafeMapFile(m.file) || !Fits(m, mapChoice)) continue;
			bool in = false;
			for(const auto &f : pool) in = in || Folded(f) == Folded(m.file);
			items.push_back({ (in ? "+ " : "   ") + ShownName(maps, m.file), m.file });
		}
		std::sort(items.begin(), items.end(), [](const Item &a, const Item &b) {
			const std::string x = Folded(a.shown.substr(a.shown[0] == '+' ? 2 : 3)), y = Folded(b.shown.substr(b.shown[0] == '+' ? 2 : 3));
			return x != y ? x < y : a.file < b.file;
		});
		for(const auto &i : items) out += "\t\tAddTextItem(\"" + i.file + "\", \"" + i.shown + "\");\r\n";
	}
	out += "\t}\r\n\tOnEvent(\"Pick\")\r\n\t{\r\n\t\tcmd(\"shell.instant.loadDataSelChanged\");\r\n\t}\r\n";
	out += "\tOnEvent(\"Toggle\")\r\n\t{\r\n\t\tCmd(\"vrv.play.trip 10\");\r\n\t\tCmd(\"shell.single.launch vrv_trip.bzn\");\r\n\t}\r\n";
	return out + "}\r\n";
}

// Where Play Presets shows the last PLAY NOW map, whatever the slot's Map setting
// (T-659; "Same as last" plays it): the free rows under Last seed, lined up with the
// slot's labels, in the shell's centred units. tools/New-MainMenu.ps1 reads these numbers.
static const int kLAST_MAP_X = 0, kLAST_MAP_Y = 208, kLAST_MAP_W = 460, kLAST_MAP_H = 56;
// That row (vrv_last_map.cfg), a root window the Play Presets page activates:
// a small preview with the Instant Action name of the map under it, or that there is
// none yet.
inline std::string LastMapFile(const std::vector<MapEntry> &maps, const std::string &lastMap)
{
	char head[200];
	std::string out = "// VRV writes this file: the last PLAY NOW map, which Same as last plays.\r\n";
	snprintf(head, sizeof(head), "CreateControl(\"VrvLastMap\", \"WINDOW\")\r\n{\r\n\tGeometry(\"HCENTRE\", \"VCENTRE\");\r\n\tPosition(%d, %d);\r\n\tSize(%d, %d);\r\n",
		kLAST_MAP_X, kLAST_MAP_Y, kLAST_MAP_W, kLAST_MAP_H);
	out += head;
	out += "\tStyle(\"TRANSPARENT\", \"INERT\");\r\n";
	out += "\tCreateControl(\"Title\", \"STATIC\")\r\n\t{\r\n\t\tColorGroup(\"VRVTEXT\");\r\n\t\tGeometry(\"LEFT\", \"TOP\");\r\n\t\tPosition(0, 2);\r\n\t\tSize(110, 12);\r\n"
		"\t\tStyle(\"TRANSPARENT\");\r\n\t\tFont(\"SMALL\");\r\n\t\tJustifyText(\"LEFT\");\r\n\t\tText(\"Last map:\");\r\n\t}\r\n";
	const MapEntry *m = SafeMapFile(lastMap) ? FindMap(maps, lastMap) : nullptr;
	const std::string preview = m ? m->preview : std::string();
	bool picture = preview.size() > 4 && preview.size() < 64;
	for(char c : preview) if(!((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '_' || c == '-' || c == '.')) picture = false;
	if(picture)
		out += "\tCreateControl(\"Preview\", \"STATIC\")\r\n\t{\r\n\t\tColorGroup(\"WHITE\");\r\n\t\tGeometry(\"LEFT\", \"TOP\");\r\n\t\tPosition(115, 0);\r\n\t\tSize(40, 40);\r\n\t\tImage(\"" + preview + "\");\r\n\t}\r\n";
	const std::string text = SafeMapFile(lastMap) ? ShownName(maps, lastMap) : std::string("none yet: PLAY NOW sets it");
	out += "\tCreateControl(\"Name\", \"STATIC\")\r\n\t{\r\n\t\tColorGroup(\"VRVTEXT\");\r\n\t\tGeometry(\"LEFT\", \"TOP\");\r\n";
	out += std::string("\t\tPosition(115, ") + (picture ? "42" : "3") + ");\r\n\t\tSize(300, 12);\r\n\t\tStyle(\"TRANSPARENT\");\r\n\t\tFont(\"TINY\");\r\n\t\tJustifyText(\"LEFT\");\r\n";
	out += "\t\tText(\"" + text + "\");\r\n\t}\r\n";
	return out + "}\r\n";
}

// The view lines of a preset page's values file (tools/New-MainMenu.ps1
// PresetPage, T-487): per slot the files that make its view windows for the
// values of its view settings, then the one that opens the page on the slot
// it was left on. Stem names the page's files (vrv_play), Values[slot - 1]
// holds the slot's values of Keys in their order.
inline std::string ViewLines(const std::string &stem, const std::vector<std::string> &keys, const std::vector<std::vector<int>> &values, int shown)
{
	std::string out;
	for(size_t s = 0; s < values.size() && s < 10; ++s)
		for(size_t k = 0; k < keys.size() && k < values[s].size(); ++k)
			out += "Exec(\"" + stem + "_view_" + std::to_string(s + 1) + "_" + keys[k] + std::to_string(values[s][k]) + ".cfg\");\r\n";
	return out + "Exec(\"" + stem + "_open_" + std::to_string((shown >= 1 && shown <= 10) ? shown : 1) + ".cfg\");\r\n";
}

// The order of the starter presets a Play Presets values file was written
// for (vrv.play.layout; $playLayout in tools/New-MainMenu.ps1). Layout 2 put
// Vacuum Map Pack on slot 2 and Classic Duel on 3; the presets after them
// moved down one slot.
static const int kPRESET_LAYOUT = 2;
static const char kLAYOUT_LINE[] = "Cmd(\"vrv.play.layout 2\");";

// A profile's values file (vrv_play_values.cfg) from before layout 2 in the
// new order: slots 2 and 3 take their starter presets from Vars (the text of
// vrv_play_vars.cfg), the player's slots 3..9 move to 4..10, the old slot 10
// gives way, and the PLAY NOW slot follows its preset. Any other text
// (layout 2 already, empty, no slot lines) comes back unchanged.
inline std::string MigratePresets(const std::string &values, const std::string &vars)
{
	if(values.empty() || values.find(kLAYOUT_LINE) != std::string::npos) return values;
	const std::string slotKey = "Cmd(\"vrv.play.";
	// The starter preset of a slot as values lines, from its Create lines.
	const auto starter = [&](int slot) {
		std::vector<std::string> out;
		const std::string base = "\"vrv.play." + std::to_string(slot) + ".";
		size_t at = 0;
		while((at = vars.find(base, at)) != std::string::npos)
		{
			const size_t open = vars.rfind('(', at), close = vars.find(");", at), nameEnd = vars.find('"', at + 1);
			const bool text = open != std::string::npos && open >= 12 && vars.compare(open - 12, 12, "CreateString") == 0;
			const bool number = open != std::string::npos && open >= 13 && vars.compare(open - 13, 13, "CreateInteger") == 0;
			if(close == std::string::npos || nameEnd == std::string::npos || nameEnd > close || open + 1 != at || (!text && !number)) { at += base.size(); continue; }
			const std::string var = vars.substr(at + 1, nameEnd - at - 1);
			std::string value = Trim(vars.substr(nameEnd + 2, close - nameEnd - 2));
			if(text) value = "'" + SafeText(value.size() >= 2 ? value.substr(1, value.size() - 2) : std::string(), 40) + "'";
			out.push_back("Cmd(\"" + var + " " + value + "\");");
			at = close;
		}
		return out;
	};
	std::vector<std::string> head, tail, slots[11];
	bool sawSlot = false;
	size_t at = 0;
	while(at < values.size())
	{
		size_t end = values.find('\n', at);
		if(end == std::string::npos) end = values.size();
		std::string line = values.substr(at, end - at);
		at = end + 1;
		if(!line.empty() && line.back() == '\r') line.pop_back();
		if(line.empty()) continue;
		int slot = 0;
		if(line.compare(0, slotKey.size(), slotKey) == 0)
		{
			const char *p = line.c_str() + slotKey.size();
			while(*p >= '0' && *p <= '9' && slot <= 10) slot = slot * 10 + (*p++ - '0');
			if(*p != '.') slot = 0;
		}
		if(slot >= 1 && slot <= 10)
		{
			sawSlot = true;
			const int moved = slot == 1 ? 1 : (slot >= 3 && slot <= 9) ? slot + 1 : 0;
			if(!moved) continue;
			std::string rest = line.substr(slotKey.size() + std::to_string(slot).size());
			// An untouched empty slot keeps the name of the slot it is now.
			if(rest == ".name 'Slot " + std::to_string(slot) + " (Random)'\");") rest = ".name 'Slot " + std::to_string(moved) + " (Random)'\");";
			slots[moved].push_back(slotKey + std::to_string(moved) + rest);
			continue;
		}
		const std::string defaultKey = "Cmd(\"vrv.play.default ";
		if(line.compare(0, defaultKey.size(), defaultKey) == 0)
		{
			const int d = std::atoi(line.c_str() + defaultKey.size());
			line = defaultKey + std::to_string(d <= 2 ? (d < 1 ? 1 : d) : (d >= 10 ? 10 : d + 1)) + "\");";
		}
		(sawSlot ? tail : head).push_back(line);
	}
	if(!sawSlot) return values;
	slots[2] = starter(2);
	slots[3] = starter(3);
	std::string out;
	for(const auto &l : head) out += l + "\r\n";
	for(int s = 1; s <= 10; ++s) for(const auto &l : slots[s]) out += l + "\r\n";
	out += std::string(kLAYOUT_LINE) + "\r\n";
	for(const auto &l : tail) out += l + "\r\n";
	return out;
}

} }
