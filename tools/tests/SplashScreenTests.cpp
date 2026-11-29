// Executes the production splash screen rotation (src/shared/SplashScreen.cpp)
// against in-memory game resources and a temporary profile folder: JPEGs
// from the runner (argv[1]) made into BC7 DDS files. With --encode <picture>
// <dds> it only makes the DDS, for the runner to compare with texconv.
#include <map>
#include <string>
#include <set>
#include <fstream>
#include <iterator>
#include <filesystem>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <windows.h>

static std::map<std::string, std::string> resources;
static int checks;
static void Check(bool Pass, const char *What)
{
	++checks;
	if(!Pass) { fprintf(stderr, "FAIL: %s\n", What); exit(1); }
}
// The game's functions belong to the mission's thread: any call from another
// one is noted.
static DWORD mainThread;
static bool offThread;
static void GameCall(void) { offThread = offThread || (GetCurrentThreadId() != mainThread); }
static bool DoesFileExist(const char *Name) { GameCall(); return resources.count(Name) != 0; }
// As some SDK versions do, the length counts a terminator after the bytes.
static bool LoadFile(const char *Name, void *Out, size_t &Length)
{
	GameCall();
	const auto found = resources.find(Name);
	if(found == resources.end()) { Length = 0; return false; }
	const std::string bytes = found->second + std::string(1, '\0');
	if(Out == NULL) { Length = bytes.size(); return true; }
	if(Length < bytes.size()) return false;
	memcpy(Out, bytes.data(), bytes.size());
	Length = bytes.size();
	return true;
}
// The game's output folder, none until the test gives one.
static std::wstring outputPath;
static bool GetOutputPath(size_t &Length, wchar_t *Out)
{
	GameCall();
	if(outputPath.empty()) return false;
	if(Out == NULL) { Length = outputPath.size() + 1; return true; }
	if(Length < outputPath.size() + 1) return false;
	wcscpy_s(Out, Length, outputPath.c_str());
	return true;
}
static std::string lastLog;
static void VrvLog(const char *Format, ...)
{
	GameCall();
	char line[512];
	va_list args;
	va_start(args, Format);
	vsnprintf(line, sizeof(line), Format, args);
	va_end(args);
	lastLog = line;
}

#include "SplashScreen.cpp"
#include "EditorLoad.h"

// One rotation as the worker makes it, on this thread: the pick, or 0
// when nothing was put in place.
static int Rotate(const std::filesystem::path &Folder, const std::filesystem::path &Mirror, unsigned Random)
{
	SplashJob job;
	job.folder = Folder;
	job.mirror = Mirror;
	if(!ReadSplashScreen(job, Random)) return 0;
	return PlaceSplashScreen(job).compare(0, 27, "Splash: the next load shows") ? 0 : job.pick;
}

static std::string ReadAll(const std::filesystem::path &Path)
{
	std::ifstream file(Path, std::ios::binary);
	return std::string(std::istreambuf_iterator<char>(file), std::istreambuf_iterator<char>());
}

// A BC7 mode 6 block back to RGBA, by the format's own rules.
static unsigned Take(const unsigned char *Block, int &At, int Count)
{
	unsigned value = 0;
	for(int i = 0; i < Count; ++i, ++At)
		value |= (unsigned)((Block[At >> 3] >> (At & 7)) & 1) << i;
	return value;
}
static bool DecodeBlock(const unsigned char *Block, unsigned char Pixels[16][4])
{
	int at = 0;
	if(Take(Block, at, 7) != 64) return false;
	unsigned e[2][4];
	for(int c = 0; c < 4; ++c) { e[0][c] = Take(Block, at, 7); e[1][c] = Take(Block, at, 7); }
	const unsigned p0 = Take(Block, at, 1), p1 = Take(Block, at, 1);
	for(int c = 0; c < 4; ++c) { e[0][c] = (e[0][c] << 1) | p0; e[1][c] = (e[1][c] << 1) | p1; }
	for(int i = 0; i < 16; ++i)
	{
		const int w = kWEIGHTS[Take(Block, at, i ? 4 : 3)];
		for(int c = 0; c < 4; ++c) Pixels[i][c] = (unsigned char)(((64 - w) * e[0][c] + w * e[1][c] + 32) >> 6);
	}
	return at == 128;
}
// The largest difference of a block's colours after a round trip.
static int RoundTrip(const unsigned char Pixels[16][4], bool &Opaque)
{
	unsigned char block[16], back[16][4];
	EncodeBlock(Pixels, block);
	Check(DecodeBlock(block, back), "a block is BC7 mode 6, 128 bits");
	int worst = 0;
	Opaque = true;
	for(int i = 0; i < 16; ++i)
	{
		for(int c = 0; c < 3; ++c) worst = max(worst, abs((int)back[i][c] - (int)Pixels[i][c]));
		Opaque = Opaque && (back[i][3] == 255);
	}
	return worst;
}

int main(int argc, char **argv)
{
	if((argc == 4) && !strcmp(argv[1], "--encode"))
	{
		std::vector<unsigned char> rgba;
		unsigned width = 0, height = 0;
		if(!DecodeImage(ReadAll(argv[2]), rgba, width, height)) return 2;
		const std::string dds = EncodeDds(rgba, width, height);
		std::ofstream(argv[3], std::ios::binary).write(dds.data(), (std::streamsize)dds.size());
		return 0;
	}
	Check(argc == 2, "the runner passes the folder of its test JPEGs");
	mainThread = GetCurrentThreadId();

	// Blocks: flat colours, a gradient, two colours, noise.
	unsigned char pixels[16][4];
	bool opaque = false;
	const unsigned char flats[][3] = { { 0, 0, 0 }, { 255, 255, 255 }, { 128, 64, 200 }, { 17, 240, 3 } };
	for(const auto &flat : flats)
	{
		for(auto &p : pixels) { p[0] = flat[0]; p[1] = flat[1]; p[2] = flat[2]; p[3] = 255; }
		Check(RoundTrip(pixels, opaque) <= 1 && opaque, "a flat block keeps its colour within 1 and is opaque");
	}
	for(int i = 0; i < 16; ++i) { pixels[i][0] = (unsigned char)(i * 16); pixels[i][1] = (unsigned char)(255 - i * 12); pixels[i][2] = 90; pixels[i][3] = 255; }
	Check(RoundTrip(pixels, opaque) <= 6, "a gradient keeps within 6");
	for(int i = 0; i < 16; ++i) { const bool a = (i % 3) == 0; pixels[i][0] = a ? 250 : 10; pixels[i][1] = a ? 30 : 200; pixels[i][2] = a ? 60 : 120; pixels[i][3] = 255; }
	Check(RoundTrip(pixels, opaque) <= 2, "two colours keep within 2");
	unsigned seed = 12345;
	for(int round = 0; round < 200; ++round)
	{
		for(auto &p : pixels) for(int c = 0; c < 3; ++c) { seed = seed * 1103515245u + 12345u; p[c] = (unsigned char)(seed >> 24); }
		unsigned char block[16];
		EncodeBlock(pixels, block);
		unsigned char back[16][4];
		int at = 7 + 56 + 2;
		Check(DecodeBlock(block, back) && Take(block, at, 3) < 8, "any block is valid, the first index without its top bit");
	}

	// The DDS: the header texconv writes for BC7 sRGB, blocks row by row.
	{
		std::vector<unsigned char> rgba(8 * 4 * 4, 255);
		const std::string dds = EncodeDds(rgba, 8, 4);
		unsigned value = 0;
		auto at = [&](size_t Offset) { memcpy(&value, &dds[Offset], 4); return value; };
		Check(dds.size() == 148 + 2 * 16 && !dds.compare(0, 4, "DDS ") && !dds.compare(84, 4, "DX10"), "an 8x4 DDS is a header and two blocks");
		Check(at(4) == 124 && at(8) == 0x000A1007 && at(12) == 4 && at(16) == 8 && at(20) == 32 && at(28) == 1 && at(76) == 32 &&
			at(80) == 4 && at(108) == 0x1000 && at(128) == 99 && at(132) == 3 && at(140) == 1, "the header is texconv's BC7 sRGB one");
	}

	wchar_t temp[MAX_PATH];
	GetTempPathW(MAX_PATH, temp);
	const std::filesystem::path addon = std::filesystem::path(temp) / (L"VRV-splash-test-" + std::to_wstring(GetCurrentProcessId())) / L"addon";
	// The engine searches the addon folder recursively and reads the plain
	// Splash one first, so both copies are written (T-377).
	const std::filesystem::path folder = addon / L"Splash", mirror = addon / L"VRV Splash";
	std::error_code error;
	std::filesystem::remove_all(addon, error);

	Check(Rotate(folder, mirror, 0) == 0 && !std::filesystem::exists(folder / L"intro.dds") &&
		!std::filesystem::exists(mirror / L"intro.dds"), "without splash screens nothing is written");
	// The runner's pictures: 16x8, all red, all green, all blue.
	const unsigned char colours[3][3] = { { 220, 30, 30 }, { 30, 220, 30 }, { 30, 30, 220 } };
	for(int n = 1; n <= 3; ++n)
	{
		char name[32];
		sprintf_s(name, "vrv_splash%02d.jpg", n);
		resources[name] = ReadAll(std::filesystem::path(argv[1]) / name);
		Check(!resources[name].empty(), "the runner made the test JPEGs");
	}
	int last = 0;
	std::set<int> seen;
	for(unsigned random = 0; random < 60; ++random)
	{
		const int pick = Rotate(folder, mirror, random * 2654435761u);
		Check(pick >= 1 && pick <= 3, "a splash screen is put in place");
		Check(pick != last, "never the one shown last");
		const std::string dds = ReadAll(folder / L"intro.dds");
		Check(dds.size() == 148 + 8 * 16, "intro.dds is the 16x8 picture as BC7");
		Check(ReadAll(mirror / L"intro.dds") == dds, "the addon Splash folder the engine reads carries the same picture");
		Check(atoi(ReadAll(mirror / L"intro.txt").c_str()) == pick, "the shared choice is remembered in both folders");
		bool close = true;
		for(size_t b = 148; b < dds.size(); b += 16)
		{
			unsigned char back[16][4];
			close = close && DecodeBlock((const unsigned char *)&dds[b], back);
			for(int i = 0; i < 16; ++i)
				for(int c = 0; c < 3; ++c)
					close = close && (abs((int)back[i][c] - (int)colours[pick - 1][c]) <= 12);
		}
		Check(close, "intro.dds shows that splash screen's colour");
		Check(atoi(ReadAll(folder / L"intro.txt").c_str()) == pick, "the choice is remembered");
		Check(!std::filesystem::exists(folder / L"intro.dds.tmp"), "no temporary file is left");
		seen.insert(pick);
		last = pick;
	}
	Check(seen.size() == 3, "every splash screen comes up");
	const std::string kept = ReadAll(folder / L"intro.dds");
	resources["vrv_splash02.jpg"] = std::string(200, 'x');
	resources["vrv_splash03.jpg"] = std::string(200, 'x');
	std::ofstream(folder / L"intro.txt", std::ios::trunc) << 1 << "\n";
	const std::string keptMirror = ReadAll(mirror / L"intro.dds");
	Check(Rotate(folder, mirror, 0) == 0 && ReadAll(folder / L"intro.dds") == kept &&
		ReadAll(mirror / L"intro.dds") == keptMirror, "a damaged resource leaves the last splash screen in place");
	resources.erase("vrv_splash02.jpg");
	resources.erase("vrv_splash03.jpg");
	Check(Rotate(folder, mirror, 7) == 1 && Rotate(folder, mirror, 8) == 1, "a single splash screen is shown every time");
	std::filesystem::remove_all(addon, error);
	// The rotation snapshots engine resources on the caller and runs the
	// encoder separately. Only the fixture waits for that worker.
	{
		Check(!StartSplashRotation() && !std::filesystem::exists(folder) &&
			lastLog.find("no profile") != std::string::npos, "without a profile folder nothing is written");
	}
	outputPath = (addon.parent_path() / L"VRV").wstring() + L"\\";
	std::filesystem::create_directories(outputPath, error);
	const std::filesystem::path profileSplash = std::filesystem::path(outputPath) / L"addon" / L"Splash";
	lastLog.clear();
	{
		HANDLE lease = TrySplashLease(outputPath);
		Check(lease && !StartSplashRotation(), "a second rotation skips a busy profile without waiting");
		ReleaseSemaphore(lease, 1, nullptr);
		CloseHandle(lease);
		HANDLE worker = StartSplashRotation();
		Check(worker && WaitForSingleObject(worker, 5000) == WAIT_OBJECT_0, "the background rotation completes");
		CloseHandle(worker);
		Check(ReadAll(profileSplash / L"intro.dds").size() == 148 + 8 * 16 &&
			ReadAll(std::filesystem::path(outputPath) / L"addon" / L"VRV Splash" / L"intro.dds") == ReadAll(profileSplash / L"intro.dds"),
			"the rotation puts intro.dds in the profile's addon folders");
	}
	{
		HANDLE lease = TrySplashLease(outputPath);
		Check(lease != nullptr, "the background worker releases the profile for the next load");
		ReleaseSemaphore(lease, 1, nullptr);
		CloseHandle(lease);
	}
	Check(lastLog.empty(), "the worker leaves game logging on the mission thread");
	Check(!offThread, "no game function is called beside the mission");
	outputPath.clear();
	std::filesystem::remove_all(addon.parent_path(), error);
	// The splash screen's profile folder (ProfilePath.h): GetOutputPath gave the
	// main profile after the game restarted itself, and the splash screen went
	// into its addon folder, shown in every other game.
	using vrv::profile::FromOutput;
	const std::wstring games = L"C:\\Users\\p\\Documents\\My Games\\Battlezone Combat Commander";
	Check(FromOutput(games + L"\\VRV\\", true) == games + L"\\VRV\\" && FromOutput(games + L"\\VRV\\", false) == games + L"\\VRV\\",
		"the VRV profile as GetOutputPath gives it");
	Check(FromOutput(games + L"\\", true) == games + L"\\VRV\\" && FromOutput(games, true) == games + L"\\VRV\\",
		"the main profile after the game restarted itself: its VRV folder");
	Check(FromOutput(games + L"\\vrv", true) == games + L"\\vrv\\", "the folder's name in any case");
	Check(FromOutput(games + L"\\Other\\", false) == games + L"\\Other\\", "another profile without a VRV folder stays as it is");
	Check(FromOutput(L"", true).empty() && FromOutput(L"\\", true).empty(), "no folder, none");
	// T-815/T-816: a profile of another name with a VRV folder inside is still
	// the folder the game mounts.
	Check(FromOutput(games + L"\\VRVNewUser\\", true) == games + L"\\VRVNewUser\\" && FromOutput(games + L"\\VRVT686", true) == games + L"\\VRVT686\\",
		"a profile of another name keeps its folder even with a VRV folder inside");
	Check(FromOutput(L"D:\\Battlezone Combat Commander", true) == L"D:\\Battlezone Combat Commander\\VRV\\", "the game's folder by its name alone");
	Check(vrv::profile::Folder().empty(), "no folder when the game gives none");
	// The editor's load marker lies in the profile itself and makes no VRV
	// folder there, so the profile VRV writes to stays the one the game mounts.
	{
		const std::filesystem::path profile = std::filesystem::path(temp) / (L"VRV-profile-test-" + std::to_wstring(GetCurrentProcessId())) / L"VRVNewUser";
		std::filesystem::remove_all(profile.parent_path(), error);
		std::filesystem::create_directories(profile, error);
		outputPath = profile.wstring() + L"\\";
		const std::wstring before = vrv::profile::Folder();
		vrv::editorload::Note(true);
		Check(std::filesystem::is_regular_file(profile / L"editor-load.marker", error) && !std::filesystem::exists(profile / L"VRV", error),
			"the editor's load marker is a file in the profile, no VRV folder");
		Check(vrv::profile::Folder() == before && before == profile.wstring() + L"\\", "the profile folder stays after the editor opened");
		Check(vrv::editorload::Pending() && vrv::editorload::Pending(), "the mission's build peeks at the marker without taking it (T-837)");
		Check(vrv::editorload::Seen() && !vrv::editorload::Seen() && !vrv::editorload::Pending(), "the marker is read once");
		std::filesystem::create_directories(profile / L"VRV", error);
		Check(vrv::profile::Folder() == before, "a VRV folder made by an older VRV inside the profile is not taken for it");
		outputPath.clear();
		std::filesystem::remove_all(profile.parent_path(), error);
	}
	printf("PASS: %d splash screen checks.\n", checks);
	return 0;
}
