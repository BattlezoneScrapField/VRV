// Executes the production splash screen rotation (src/shared/SplashScreen.cpp)
// against in-memory game resources and a temporary profile folder.
#include <map>
#include <string>
#include <set>
#include <fstream>
#include <iterator>
#include <filesystem>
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
static bool DoesFileExist(const char *Name) { return resources.count(Name) != 0; }
// As some SDK versions do, the length counts a terminator after the bytes.
static bool LoadFile(const char *Name, void *Out, size_t &Length)
{
	const auto found = resources.find(Name);
	if(found == resources.end()) { Length = 0; return false; }
	const std::string bytes = found->second + std::string(1, '\0');
	if(Out == NULL) { Length = bytes.size(); return true; }
	if(Length < bytes.size()) return false;
	memcpy(Out, bytes.data(), bytes.size());
	Length = bytes.size();
	return true;
}
static bool GetOutputPath(size_t &, wchar_t *) { return false; }
static void VrvLog(const char *, ...) {}

#include "SplashScreen.cpp"

// A BC7 DDS with a DX10 header; Fill marks whose image it is.
static std::string Dds(unsigned Width, unsigned Height, unsigned Format, unsigned Mips, char Fill)
{
	std::string bytes(148, '\0');
	memcpy(&bytes[0], "DDS ", 4);
	auto put = [&](size_t At, unsigned Value) { memcpy(&bytes[At], &Value, 4); };
	put(4, 124); put(12, Height); put(16, Width); put(28, Mips); put(76, 32); put(80, 4);
	memcpy(&bytes[84], "DX10", 4);
	put(128, Format); put(132, 3); put(140, 1);
	size_t data = 0;
	for(unsigned m = 0, w = Width, h = Height; m < (Mips ? Mips : 1); ++m, w = w > 1 ? w / 2 : 1, h = h > 1 ? h / 2 : 1)
		data += ((w + 3) / 4) * ((h + 3) / 4) * 16;
	return bytes + std::string(data, Fill);
}

static std::string ReadAll(const std::filesystem::path &Path)
{
	std::ifstream file(Path, std::ios::binary);
	return std::string(std::istreambuf_iterator<char>(file), std::istreambuf_iterator<char>());
}

int main()
{
	Check(DdsLength(Dds(1920, 1080, 99, 1, 'x')) == 2073748, "a 1920x1080 BC7 splash screen is 2073748 bytes");
	Check(DdsLength(Dds(16, 8, 98, 5, 'x')) == 148 + (8 + 2 + 1 + 1 + 1) * 16, "every mip level is counted");
	Check(DdsLength(std::string(200, 'x')) == 0, "a file that is no DDS has no length");

	wchar_t temp[MAX_PATH];
	GetTempPathW(MAX_PATH, temp);
	const std::filesystem::path folder = std::filesystem::path(temp) / (L"VRV-splash-test-" + std::to_wstring(GetCurrentProcessId())) / L"VRV Splash";
	std::error_code error;
	std::filesystem::remove_all(folder.parent_path(), error);

	Check(PlaceSplashScreen(folder, 0) == 0 && !std::filesystem::exists(folder / L"intro.dds"), "without splash screens nothing is written");
	for(int n = 1; n <= 3; ++n)
	{
		char name[32];
		sprintf_s(name, "vrv_splash%02d.dds", n);
		resources[name] = Dds(8, 8, 99, 1, (char)('0' + n));
	}
	int last = 0;
	std::set<int> seen;
	for(unsigned random = 0; random < 300; ++random)
	{
		const int pick = PlaceSplashScreen(folder, random * 2654435761u);
		Check(pick >= 1 && pick <= 3, "a splash screen is put in place");
		Check(pick != last, "never the one shown last");
		char name[32];
		sprintf_s(name, "vrv_splash%02d.dds", pick);
		Check(ReadAll(folder / L"intro.dds") == resources[name], "intro.dds holds that splash screen exactly, without the terminator");
		Check(atoi(ReadAll(folder / L"intro.txt").c_str()) == pick, "the choice is remembered");
		Check(!std::filesystem::exists(folder / L"intro.dds.tmp"), "no temporary file is left");
		seen.insert(pick);
		last = pick;
	}
	Check(seen.size() == 3, "every splash screen comes up");
	const std::string kept = ReadAll(folder / L"intro.dds");
	resources["vrv_splash02.dds"] = std::string(200, 'x');
	resources["vrv_splash03.dds"] = std::string(200, 'x');
	std::ofstream(folder / L"intro.txt", std::ios::trunc) << 1 << "\n";
	Check(PlaceSplashScreen(folder, 0) == 0 && ReadAll(folder / L"intro.dds") == kept, "a damaged resource leaves the last splash screen in place");
	resources.erase("vrv_splash02.dds");
	resources.erase("vrv_splash03.dds");
	Check(PlaceSplashScreen(folder, 7) == 1 && PlaceSplashScreen(folder, 8) == 1, "a single splash screen is shown every time");
	std::filesystem::remove_all(folder.parent_path(), error);
	printf("PASS: %d splash screen checks.\n", checks);
	return 0;
}
