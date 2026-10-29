// The crosshair packs in the game (Crosshair.h): the page's variable, the
// profile's VRV-crosshair.txt and the pack's reticles in addon\VRV Crosshair
// for the next start.
#include <ScriptUtils.h>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <string>
#include "CrosshairHost.h"
#include "ProfilePath.h"
#include "VrvLog.h"

namespace vrv { namespace crosshair {

namespace {

namespace fs = std::filesystem;

struct State
{
	bool loaded = false;
	int pack = 0;
};
State &Current() { static State state; return state; }

fs::path File()
{
	const std::wstring profile = vrv::profile::Folder();
	return profile.empty() ? fs::path() : fs::path(profile) / L"VRV-crosshair.txt";
}
fs::path Folder()
{
	const std::wstring profile = vrv::profile::Folder();
	return profile.empty() ? fs::path() : fs::path(profile) / L"addon" / kFOLDER;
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
int Load()
{
	const fs::path path = File();
	int pack = 0;
	if(path.empty() || !fs::exists(path)) return 0;
	if(!Parse(ReadAll(path), pack)) VrvLog("Crosshair: %ls is not a VRV-crosshair file or names a pack VRV does not carry, the game's own reticles", path.c_str());
	return pack;
}
void Store(int pack)
{
	const fs::path path = File();
	if(!path.empty() && !WriteAll(path, Text(pack))) VrvLog("Crosshair: could not write %ls", path.c_str());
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

// The pack's reticles under the game's names (Crosshair.h), the game's own
// for those it leaves to the game and for the game's own pack. A pack with a
// reticle missing from VRV's files leaves the game's own too:
// half a pack is no pack.
bool Project(int pack)
{
	const fs::path folder = Folder();
	if(folder.empty()) return false;
	std::error_code error;
	std::string bytes[kRETICLE_COUNT];
	bool whole = pack > 0;
	for(int r = 0; whole && r < kRETICLE_COUNT; ++r)
	{
		if(!Carries(pack, r)) continue;
		bytes[r] = ItemBytes(ItemFile(pack, r));
		if(bytes[r].empty()) { VrvLog("Crosshair: %s is not in VRV's files, the game's own reticles", ItemFile(pack, r).c_str()); whole = false; }
	}
	bool ok = true, any = false;
	for(int r = 0; r < kRETICLE_COUNT; ++r)
	{
		const fs::path path = folder / GameFile(r);
		if(!whole || !Carries(pack, r))
		{
			fs::remove(path, error);
			ok = !fs::exists(path, error) && ok;
			continue;
		}
		any = true;
		if(fs::exists(path, error) && ReadAll(path) == bytes[r]) continue;
		fs::create_directories(folder, error);
		if(!WriteAll(path, bytes[r])) { VrvLog("Crosshair: could not write %ls", path.c_str()); ok = false; }
	}
	if(!any) fs::remove(folder, error); // only while empty
	return ok && whole == (pack > 0);
}

// The page's preview of the picked pack (vrv_escape_crosshair.cfg Pick<N>),
// the others' hidden. Showing the page shows every child again, so this runs
// on every tick the page is up and changes only what differs.
void ShowPick(int pack)
{
	if(!IFace_IsActive("VrvEscapeCrosshair")) return;
	for(int p = 0; p < kPACK_COUNT; ++p)
	{
		char name[64];
		sprintf_s(name, "VrvEscapeCrosshair.Crosshair.Pick%d", p);
		const bool shown = IFace_IsActive(name);
		if(p == pack && !shown) IFace_Activate(name);
		else if(p != pack && shown) IFace_Deactivate(name);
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
		s.pack = Load();
		IFace_SetInteger(kPACK_VAR, s.pack);
		Project(s.pack);
		s.loaded = true;
		VrvLog("Crosshair: %s (VRV-crosshair.txt)", kPACKS[s.pack].name);
		return;
	}
	const int now = Clamp(IFace_GetInteger(kPACK_VAR));
	ShowPick(now);
	if(now == s.pack) return;
	s.pack = now;
	Store(now);
	const bool ok = Project(now);
	VrvLog("Crosshair: %s from the next start of the game%s", kPACKS[now].name, ok ? "" : " (VRV's copies could not be made, see above)");
}

#ifdef VRV_TEST_HOOKS
// Test builds only: the crosshair scenario (VRV_SCENARIO=crosshair, from
// EditorTerrainTest.cpp's VrvTestUiTick). A screenshot of the flight (the
// reticles the game started with), the driver opens the Esc menu, the page's
// own command shows VRV Crosshair (as Crosshair >> does), the pack is set as
// its radio buttons set it, to VRV_CROSSHAIR_SET (a pack's name; "reset":
// the command of Reset to default), a screenshot each; VRV.log has the pack,
// the preview shown, the profile's file and VRV's copies.
// The next start shows what the pack did.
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
	int copies = 0, same = 0, picks = 0, pick = -1;
	for(int r = 0; r < kRETICLE_COUNT; ++r)
	{
		const fs::path path = folder / GameFile(r);
		if(!fs::exists(path, error)) continue;
		++copies;
		if(Carries(Current().pack, r) && ReadAll(path) == ItemBytes(ItemFile(Current().pack, r))) ++same;
	}
	for(int p = 0; p < kPACK_COUNT; ++p)
	{
		char name[64];
		sprintf_s(name, "VrvEscapeCrosshair.Crosshair.Pick%d", p);
		if(IFace_IsActive(name)) { ++picks; pick = p; }
	}
	std::string file = ReadAll(File());
	for(char &c : file) if(c == '\r' || c == '\n') c = '/';
	VrvLog("TEST crosshair %s: pack %d, page %d (row %d, %d preview(s) shown, the last %d), VRV-crosshair.txt '%s'; %d of %d reticles in addon\\VRV Crosshair, %d the pack's", phase,
		IFace_GetInteger(kPACK_VAR), IFace_IsActive("VrvEscapeCrosshair") ? 1 : 0, IFace_IsActive("VrvEscapeCrosshair.Crosshair.Now0") ? 1 : 0,
		picks, pick, file.c_str(), copies, kRETICLE_COUNT, same);
}

} // namespace

void TestTick()
{
	static int s_Ticks = 0, s_Step = 0;
	++s_Ticks;
	if(s_Step == 0 && s_Ticks > 400) { LogState("start"); Signal("shot-x0"); Signal("esc"); s_Step = 1; }
	else if(s_Step == 1 && s_Ticks > 480) { IFace_ConsoleCmd("script.vrv.escape.opencrosshair"); s_Step = 2; }
	else if(s_Step == 2 && s_Ticks > 540) { LogState("page"); Signal("shot-x1"); s_Step = 3; }
	else if(s_Step == 3 && s_Ticks > 600)
	{
		char set[64] = "";
		size_t size = 0;
		const int pack = getenv_s(&size, set, sizeof(set), "VRV_CROSSHAIR_SET") == 0 ? PackOf(set) : -1;
		if(!strcmp(set, "reset")) IFace_ConsoleCmd("vrv.crosshair.pack 0"); // as the page's Reset to default
		else if(pack >= 0) IFace_SetInteger(kPACK_VAR, pack);
		s_Step = 4;
	}
	else if(s_Step == 4 && s_Ticks > 660) { LogState("set"); Signal("shot-x2"); s_Step = 5; }
	else if(s_Step == 5 && s_Ticks > 720) { IFace_ConsoleCmd("script.vrv.escape.opengame"); Signal("esc2"); s_Step = 6; }
	else if(s_Step == 6 && s_Ticks > 800) { LogState("end"); Signal("shot-x3"); Signal("done"); s_Step = 99; }
}
#endif

} }
