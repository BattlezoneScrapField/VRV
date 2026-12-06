// The extras in the game (Extras.h): the page's variables, the profile's
// VRV-extras.txt and the choices' copies in addon\VRV Extras for the next
// start.
#include <ScriptUtils.h>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <set>
#include <string>
#include <vector>
#include "ExtrasHost.h"
#include "PresentationDiskCache.h"
#include "ProfilePath.h"
#include "GamePrefsHost.h"
#include "VrvLog.h"

namespace vrv { namespace extras {

namespace {

namespace fs = std::filesystem;

struct State
{
	bool loaded = false;
	int choice[kSWITCH_COUNT] = {};
	RaceOverrides appliedRace;
	std::set<std::string> taken; // the names other folders of addon held at the last copying
	int ticks = 0;
};
// How often (UI ticks) the other folders of addon are looked at again: VRV's
// other pages change theirs while the game runs.
const int kRECHECK_TICKS = 100;
State &Current() { static State state; return state; }

fs::path ChoicesFile()
{
	const std::wstring profile = vrv::profile::Folder();
	return profile.empty() ? fs::path() : fs::path(profile) / L"VRV-extras.txt";
}
fs::path Folder()
{
	const std::wstring profile = vrv::profile::Folder();
	return profile.empty() ? fs::path() : fs::path(profile) / L"addon" / kFOLDER;
}
fs::path StampFile()
{
	const std::wstring profile = vrv::profile::Folder();
	return profile.empty() ? fs::path() : fs::path(profile) / L"Runtime" / L"vrv_extras_stamp.txt";
}
size_t ItemSize(const std::string &name)
{
	size_t size = 0;
	if(DoesFileExist(name.c_str())) LoadFile(name.c_str(), nullptr, size);
	return size;
}
std::string ReadAll(const fs::path &path)
{
	std::ifstream in(path, std::ios::binary);
	return in ? std::string((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>()) : std::string();
}
bool WriteAll(const fs::path &path, const std::string &bytes)
{
	fs::path temporary = path;
	temporary += L".tmp";
	{
		std::ofstream out(temporary, std::ios::binary | std::ios::trunc);
		if(!out.write(bytes.data(), static_cast<std::streamsize>(bytes.size()))) return false;
	}
	std::error_code error;
	fs::rename(temporary, path, error);
	return !error;
}
// A file's name as the list writes it: VRV's names are plain ASCII.
std::string Narrow(const std::wstring &name)
{
	std::string narrow;
	for(wchar_t c : name) narrow += c < 128 ? static_cast<char>(c) : '?';
	return narrow;
}
std::string Summary(const int choice[kSWITCH_COUNT])
{
	std::string text;
	for(int s = 0; s < kSWITCH_COUNT; ++s) text += std::string(s ? ", " : "") + kSWITCHES[s].name + " " + kSWITCHES[s].choices[Clamp(s, choice[s])];
	return text;
}
void Load(int choice[kSWITCH_COUNT])
{
	const fs::path path = ChoicesFile();
	for(int s = 0; s < kSWITCH_COUNT; ++s) choice[s] = 0;
	if(path.empty() || !fs::exists(path)) return;
	if(!Parse(ReadAll(path), choice)) VrvLog("Extras: %ls is not a VRV-extras file, the game's own for each", path.c_str());
}
void Store(const int choice[kSWITCH_COUNT])
{
	const fs::path path = ChoicesFile();
	if(!path.empty() && !WriteAll(path, Text(choice))) VrvLog("Extras: could not write %ls", path.c_str());
}

// The names in the profile's addon outside VRV's copies (LeaveTaken).
std::set<std::string> Taken()
{
	std::set<std::string> taken;
	const fs::path folder = Folder();
	if(folder.empty()) return taken;
	std::error_code error;
	fs::recursive_directory_iterator it(folder.parent_path(), fs::directory_options::skip_permission_denied, error), end;
	for(; !error && it != end; it.increment(error))
	{
		if(it->is_directory(error))
		{
			if(it->path() == folder) it.disable_recursion_pending();
			continue;
		}
		taken.insert(Lower(Narrow(it->path().filename().wstring())));
	}
	return taken;
}

// A file of VRV's (the item's), "" when it is not there.
std::string ItemBytes(const std::string &name)
{
	size_t size = 0;
	if(DoesFileExist(name.c_str())) LoadFile(name.c_str(), nullptr, size); // asked for its size only, it answers false
	if(!size) return std::string();
	std::string bytes(size, '\0');
	if(!LoadFile(name.c_str(), &bytes[0], size)) return std::string();
	bytes.resize(size);
	return bytes;
}

// The choices' copies under the game's names (Extras.h): a copy byte for
// byte, a silent sound by its length (VRV writes it alike each time). Every
// other file in the folder goes, it is VRV's own. A choice with a copy
// missing from VRV's files is the game's own: half a mod is no mod.
bool Project(const int choice[kSWITCH_COUNT], bool *anyModified = nullptr)
{
	if(anyModified) *anyModified = false;
	const fs::path folder = Folder();
	if(folder.empty()) return false;
	int use[kSWITCH_COUNT];
	bool any = false, whole = true;
	for(int s = 0; s < kSWITCH_COUNT; ++s) { use[s] = Clamp(s, choice[s]); any = any || use[s]; }
	std::vector<File> files;
	std::string listBytes;
	if(any)
	{
		listBytes = ItemBytes(kLIST);
		if(!ParseList(listBytes, files))
		{
			VrvLog("Extras: %s is not in VRV's files or not VRV's list, the game's own for each", kLIST);
			files.clear();
			whole = false;
		}
	}
	for(const File &f : files)
	{
		if(f.choice != use[f.sw] || f.item.empty() || DoesFileExist(f.item.c_str())) continue;
		VrvLog("Extras: %s is not in VRV's files, %s stays the game's own", f.item.c_str(), kSWITCHES[f.sw].name);
		use[f.sw] = 0;
		whole = false;
	}
	auto wanted = Wanted(files, use);
	Current().taken = Taken();
	const std::vector<std::string> left = LeaveTaken(wanted, Current().taken);
	if(!left.empty()) VrvLog("Extras: %d of VRV's copies left out, other folders of addon have them (%s ...)", static_cast<int>(left.size()), left.front().c_str());
	std::error_code error;
	bool ok = true;
	std::vector<fs::path> others;
	if(fs::is_directory(folder, error))
		for(const auto &entry : fs::directory_iterator(folder, error))
			if(!wanted.count(Lower(Narrow(entry.path().filename().wstring())))) others.push_back(entry.path());

	// P0-05: Fast warm-start stamp check. Build a strict manifest of effective
	// choices, taken addon names, list digest and exact expected byte sizes of
	// every wanted output; skip reading & byte-comparing multi-MB VFS files
	// when the output folder already matches 100%.
	std::string stamp = "VRV_EXTRAS_STAMP_V1|";
	for(int s = 0; s < kSWITCH_COUNT; ++s) stamp += std::to_string(use[s]) + ",";
	stamp += "|" + std::to_string(vrv::prescache::Fnv1a64(listBytes.data(), listBytes.size())) + "|";
	for(const auto &t : Current().taken) stamp += t + ";";
	stamp += "|";
	bool allExistMatchingSize = others.empty();
	for(const auto &w : wanted)
	{
		const File &f = *w.second;
		const size_t expectedSize = f.item.empty() ? (44 + f.bytes) : ItemSize(f.item);
		stamp += f.game + "=" + std::to_string(expectedSize) + ";";
		if(allExistMatchingSize)
		{
			const fs::path path = folder / f.game;
			std::error_code szErr;
			if(!expectedSize || !fs::is_regular_file(path, szErr) || fs::file_size(path, szErr) != expectedSize)
				allExistMatchingSize = false;
		}
	}
	const fs::path stampPath = StampFile();
	if(allExistMatchingSize && !stampPath.empty() && ReadAll(stampPath) == stamp)
	{
		if(wanted.empty()) fs::remove(folder, error);
		return whole;
	}

	for(const fs::path &path : others)
	{
		if(fs::remove(path, error) && anyModified) *anyModified = true;
		ok = !fs::exists(path, error) && ok;
	}
	for(const auto &w : wanted)
	{
		const File &f = *w.second;
		const fs::path path = folder / f.game;
		const bool there = fs::exists(path, error);
		if(f.item.empty() && there && fs::file_size(path, error) == 44 + f.bytes) continue;
		const std::string bytes = f.item.empty() ? Silence(f) : ItemBytes(f.item);
		if(bytes.empty()) { VrvLog("Extras: %s could not be read", f.item.c_str()); ok = false; continue; }
		if(there && ReadAll(path) == bytes) continue;
		fs::create_directories(folder, error);
		if(!WriteAll(path, bytes)) { VrvLog("Extras: could not write %ls", path.c_str()); ok = false; }
		else if(anyModified) *anyModified = true;
	}
	if(wanted.empty()) fs::remove(folder, error); // only while empty
	if(ok && !stampPath.empty())
	{
		fs::create_directories(stampPath.parent_path(), error);
		WriteAll(stampPath, stamp);
	}
	return ok && whole;
}

// The tab's page of cards (vrv_escape_extras.cfg Page<N>), the other
// hidden. Showing the page shows every child again, so this runs on every
// tick the page is up and changes only what differs (as the crosshair
// page's ShowPick).
void ShowPage()
{
	if(!IFace_IsActive("VrvEscapeExtras")) return;
	const int page = IFace_GetInteger(kPAGE_VAR);
	for(int p = 0; p < kPAGE_COUNT; ++p)
	{
		char name[64];
		sprintf_s(name, "VrvEscapeExtras.Extras.Page%d", p);
		const bool shown = IFace_IsActive(name);
		if(p == page && !shown) IFace_Activate(name);
		else if(p != page && shown) IFace_Deactivate(name);
	}
}

} // namespace

void Begin()
{
	Current().loaded = false;
}

void Update()
{
	State &s = Current();
	if(!s.loaded)
	{
		Load(s.choice);
		for(int i = 0; i < kSWITCH_COUNT; ++i) IFace_SetInteger(Var(i).c_str(), s.choice[i]);
		s.appliedRace = gRaceOverrides;
		int eff[kSWITCH_COUNT];
		for(int i = 0; i < kSWITCH_COUNT; ++i) eff[i] = s.choice[i];
		ApplyRaceOverrides(eff);
		bool modified = false;
		Project(eff, &modified);
		// P0-05: GamePrefsHost::Restore() already ran ReadGame + WriteColours +
		// WriteMenu earlier on this exact first UI tick; only re-run Refresh()
		// if Project() actually changed files in addon\VRV Extras.
		if(modified) vrv::gameprefs::Refresh();
		s.loaded = true;
		VrvLog("Extras: %s (VRV-extras.txt)", Summary(eff).c_str());
		return;
	}
	ShowPage();
	int eff[kSWITCH_COUNT];
	for(int i = 0; i < kSWITCH_COUNT; ++i) eff[i] = s.choice[i];
	ApplyRaceOverrides(eff);
	bool any = false;
	for(int i = 0; i < kSWITCH_COUNT; ++i) any = any || eff[i];
	if(any && IFace_IsActive("VrvEscapeExtras") && ++s.ticks % kRECHECK_TICKS == 0 && Taken() != s.taken)
	{
		const bool ok = Project(eff);
		vrv::gameprefs::Refresh();
		VrvLog("Extras: other folders of addon changed, VRV's copies made again%s", ok ? "" : " (not all, see above)");
	}
	int now[kSWITCH_COUNT];
	bool changed = false;
	for(int i = 0; i < kSWITCH_COUNT; ++i)
	{
		now[i] = Clamp(i, IFace_GetInteger(Var(i).c_str()));
		changed = changed || now[i] != s.choice[i];
	}
	if(!changed) return;
	for(int i = 0; i < kSWITCH_COUNT; ++i) s.choice[i] = now[i];
	Store(now);
	for(int i = 0; i < kSWITCH_COUNT; ++i) eff[i] = now[i];
	ApplyRaceOverrides(eff);
	const bool ok = Project(eff);
	vrv::gameprefs::Refresh();
	VrvLog("Extras: %s from the next start of the game%s", Summary(eff).c_str(), ok ? "" : " (VRV's copies could not all be made, see above)");
}

void CurrentChoices(int out[kSWITCH_COUNT])
{
	const State &s = Current();
	if(s.loaded) { for(int i = 0; i < kSWITCH_COUNT; ++i) out[i] = s.choice[i]; return; }
	Load(out);
}

void SyncRaceOverrides()
{
	State &s = Current();
	if(!s.loaded) return;
	if(s.appliedRace == gRaceOverrides) return;
	s.appliedRace = gRaceOverrides;
	int eff[kSWITCH_COUNT];
	for(int i = 0; i < kSWITCH_COUNT; ++i) eff[i] = s.choice[i];
	ApplyRaceOverrides(eff);
	Project(eff);
}

int Chosen(const char *name)
{
	const int s = SwitchOf(name);
	if(s < 0) return 0;
	int choice[kSWITCH_COUNT];
	Load(choice);
	ApplyRaceOverrides(choice);
	return choice[s];
}

#ifdef VRV_TEST_HOOKS
// Test builds only: the extras scenario (VRV_SCENARIO=extras, from
// EditorTerrainTest.cpp's VrvTestUiTick). A screenshot of the flight (what
// the game started with), the driver opens the Esc menu, the page's own
// command shows VRV Extras (as Extras >> does), the switches are set as its
// radio buttons set them, to VRV_EXTRAS_SET ("all": each switch's last
// choice; "reset": the commands of Reset to default; else
// "<switch>=<choice>,..."), a screenshot each; VRV.log has the choices, the
// profile's file and VRV's copies. The next start shows what they did.
namespace {

void Signal(const char *name)
{
	char dir[512] = "";
	size_t size = 0;
	if(getenv_s(&size, dir, sizeof(dir), "VRV_SIGNAL_DIR") != 0 || !dir[0]) return;
	std::ofstream(std::string(dir) + "\\" + name + ".txt") << name;
}

void LogState(const char *phase)
{
	const fs::path folder = Folder();
	std::error_code error;
	std::vector<File> files;
	ParseList(ItemBytes(kLIST), files);
	auto wanted = Wanted(files, Current().choice);
	const int left = static_cast<int>(LeaveTaken(wanted, Taken()).size());
	int copies = 0, same = 0, sounds = 0;
	if(fs::is_directory(folder, error))
		for(const auto &entry : fs::directory_iterator(folder, error))
		{
			++copies;
			const auto w = wanted.find(Lower(Narrow(entry.path().filename().wstring())));
			if(w == wanted.end()) continue;
			const std::string bytes = w->second->item.empty() ? Silence(*w->second) : ItemBytes(w->second->item);
			if(ReadAll(entry.path()) == bytes) ++same;
			if(w->second->item.empty()) ++sounds;
		}
	std::string vars, file = ReadAll(ChoicesFile());
	for(int s = 0; s < kSWITCH_COUNT; ++s) vars += std::string(s ? " " : "") + std::to_string(IFace_GetInteger(Var(s).c_str()));
	for(char &c : file) if(c == '\r' || c == '\n') c = '/';
	std::string pages;
	for(int p = 0; p < kPAGE_COUNT; ++p)
	{
		char name[64];
		sprintf_s(name, "VrvEscapeExtras.Extras.Page%d", p);
		pages += IFace_IsActive(name) ? '1' : '0';
	}
	VrvLog("TEST extras %s: switches %s, page %d (tab %d, cards shown %s), radar %d, boxes %d %d, VRV-extras.txt '%s'; %d file(s) in addon\\VRV Extras, %d of %d wanted as VRV's (%d silent sounds, %d left to other folders)", phase,
		vars.c_str(), IFace_IsActive("VrvEscapeExtras") ? 1 : 0, IFace_GetInteger(kPAGE_VAR), pages.c_str(), IFace_GetInteger("vrv.extras.radar"),
		IFace_GetInteger("vrv.boxes.objective"), IFace_GetInteger("vrv.boxes.stats"), file.c_str(), copies, same, static_cast<int>(wanted.size()), sounds, left);
}

void Set(const char *set)
{
	if(!strcmp(set, "reset"))
	{
		for(int s = 0; s < kSWITCH_COUNT; ++s) IFace_ConsoleCmd((Var(s) + " 0").c_str()); // as the page's Reset to default
		return;
	}
	// The cards of other pages' switches: the radar style, the boxes.
	for(const char *var : { "vrv.extras.radar", "vrv.boxes.objective", "vrv.boxes.stats" })
	{
		const std::string key = std::string(strrchr(var, '.') + 1) + "=";
		const char *at = strstr(set, key.c_str());
		if(at) IFace_SetInteger(var, atoi(at + key.size()));
	}
	for(int s = 0; s < kSWITCH_COUNT; ++s)
	{
		if(!strcmp(set, "all")) { IFace_SetInteger(Var(s).c_str(), Choices(s) - 1); continue; }
		const std::string key = std::string(kSWITCHES[s].name) + "=";
		const char *at = strstr(set, key.c_str());
		if(at) IFace_SetInteger(Var(s).c_str(), atoi(at + key.size()));
	}
}

} // namespace

void TestTick()
{
	static int s_Ticks = 0, s_Step = 0;
	++s_Ticks;
	if(s_Step == 0 && s_Ticks == 200)
	{
		// A few units of the player's, for the group icons (F1-F10) in the shots.
		const Handle player = GetPlayerHandle();
		const char *kinds[] = { "ivtank", "ivscout", "ivmisl", "ivturr" };
		for(int i = 0; i < 4; ++i)
		{
			Vector at = GetPosition(player);
			at.x += 20.0f + 12.0f * i; at.z += 25.0f;
			BuildObject(kinds[i], GetTeamNum(player), at);
		}
	}
	if(s_Step == 0 && s_Ticks > 400) { LogState("start"); Signal("shot-x0"); Signal("esc"); s_Step = 1; }
	else if(s_Step == 1 && s_Ticks > 480) { IFace_ConsoleCmd("script.vrv.escape.openextras"); s_Step = 2; }
	else if(s_Step == 2 && s_Ticks > 540) { LogState("page"); Signal("shot-x1"); s_Step = 3; }
	// The second tab's cards, as its radio button shows them.
	else if(s_Step == 3 && s_Ticks > 570) { IFace_SetInteger(kPAGE_VAR, 1); s_Step = 4; }
	else if(s_Step == 4 && s_Ticks > 600) { LogState("page 2"); Signal("shot-x1b"); s_Step = 5; }
	else if(s_Step == 5 && s_Ticks > 630)
	{
		char set[128] = "";
		size_t size = 0;
		if(getenv_s(&size, set, sizeof(set), "VRV_EXTRAS_SET") == 0) Set(set);
		s_Step = 6;
	}
	else if(s_Step == 6 && s_Ticks > 690) { LogState("set"); Signal("shot-x2"); s_Step = 7; }
	else if(s_Step == 7 && s_Ticks > 750) { IFace_ConsoleCmd("script.vrv.escape.opengame"); Signal("esc2"); s_Step = 8; }
	else if(s_Step == 8 && s_Ticks > 830) { LogState("end"); Signal("shot-x3"); Signal("done"); s_Step = 99; }
}
#endif

} }
