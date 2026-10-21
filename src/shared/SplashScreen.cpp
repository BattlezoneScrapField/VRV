#include "SplashScreen.h"
#include "VrvLog.h"
#include <ScriptUtils.h>
#include <Windows.h>
#include <filesystem>
#include <fstream>
#include <random>
#include <string>
#include <vector>
#include <stdio.h>
#include <string.h>

namespace {
const int kMAX_SPLASH = 99;
const size_t kMAX_SPLASH_BYTES = 16 * 1024 * 1024;

unsigned ReadInt(const std::string &Bytes, size_t At)
{
	unsigned value = 0;
	for(int i = 0; i < 4; ++i)
		value |= static_cast<unsigned>(static_cast<unsigned char>(Bytes[At + i])) << (8 * i);
	return value;
}

// The length of a block-compressed DDS (DX10 header) from its header, or 0
// for another kind of file. LoadFile may add a terminator to the bytes.
size_t DdsLength(const std::string &Bytes)
{
	if((Bytes.size() < 148) || (Bytes.compare(0, 4, "DDS ") != 0) || (Bytes.compare(84, 4, "DX10") != 0))
		return 0;
	const unsigned height = ReadInt(Bytes, 12), width = ReadInt(Bytes, 16), format = ReadInt(Bytes, 128);
	unsigned mips = ReadInt(Bytes, 28);
	// DXGI formats: BC1 70-72 and BC4 79-81 take 8 bytes a block; BC2/3 73-78,
	// BC5 82-84 and BC6H/BC7 94-99 take 16.
	size_t block = 0;
	if(((format >= 70) && (format <= 72)) || ((format >= 79) && (format <= 81)))
		block = 8;
	else if(((format >= 73) && (format <= 78)) || ((format >= 82) && (format <= 84)) || ((format >= 94) && (format <= 99)))
		block = 16;
	if((block == 0) || (width == 0) || (height == 0) || (width > 16384) || (height > 16384))
		return 0;
	if(mips == 0)
		mips = 1;
	size_t length = 148;
	for(unsigned m = 0, w = width, h = height; m < mips; ++m, w = (w > 1) ? w / 2 : 1, h = (h > 1) ? h / 2 : 1)
		length += static_cast<size_t>((w + 3) / 4) * ((h + 3) / 4) * block;
	return length;
}

std::filesystem::path ProfileFolder(void)
{
	size_t length = 0;
	GetOutputPath(length, NULL);
	if((length == 0) || (length > 32768))
		return std::filesystem::path();
	std::wstring profile(length, L'\0');
	if(!GetOutputPath(length, &profile[0]))
		return std::filesystem::path();
	profile.resize(wcslen(profile.c_str()));
	return std::filesystem::path(profile);
}

// Puts one of the game's vrv_splashNN.dds into Folder as intro.dds, chosen by
// Random among all but the one put there last (Folder\intro.txt). Returns
// the number put there, 0 for none.
int PlaceSplashScreen(const std::filesystem::path &Folder, unsigned Random)
{
	std::vector<std::string> names;
	for(int n = 1; n <= kMAX_SPLASH; ++n)
	{
		char name[32];
		sprintf_s(name, "vrv_splash%02d.dds", n);
		if(!DoesFileExist(name))
			break;
		names.push_back(name);
	}
	if(names.empty())
		return 0;
	std::error_code error;
	std::filesystem::create_directories(Folder, error);
	// The one shown last, to pick another.
	int last = 0;
	{
		std::ifstream file(Folder / L"intro.txt");
		file >> last;
	}
	const int count = static_cast<int>(names.size());
	int pick = static_cast<int>(Random % static_cast<unsigned>(count)) + 1;
	if((count > 1) && (last >= 1) && (last <= count) && (pick == last))
		pick = (pick % count) + 1;
	const std::string &name = names[pick - 1];
	size_t length = 0;
	LoadFile(name.c_str(), NULL, length);
	if((length == 0) || (length > kMAX_SPLASH_BYTES))
	{
		VrvLog("Splash: %s cannot be read", name.c_str());
		return 0;
	}
	std::string bytes(length, '\0');
	if(!LoadFile(name.c_str(), &bytes[0], length))
	{
		VrvLog("Splash: %s cannot be read", name.c_str());
		return 0;
	}
	const size_t exact = DdsLength(bytes);
	if((exact == 0) || (exact > length))
	{
		VrvLog("Splash: %s is not a whole block-compressed DDS", name.c_str());
		return 0;
	}
	bytes.resize(exact);
	// A whole new file, then swapped in: the game never finds half of one.
	const std::filesystem::path target = Folder / L"intro.dds", temporary = Folder / L"intro.dds.tmp";
	{
		std::ofstream file(temporary, std::ios::binary | std::ios::trunc);
		file.write(bytes.data(), static_cast<std::streamsize>(bytes.size()));
		if(!file)
		{
			file.close();
			std::filesystem::remove(temporary, error);
			VrvLog("Splash: cannot write %s", temporary.string().c_str());
			return 0;
		}
	}
	if(!MoveFileExW(temporary.c_str(), target.c_str(), MOVEFILE_REPLACE_EXISTING | MOVEFILE_WRITE_THROUGH))
	{
		const DWORD code = GetLastError();
		std::filesystem::remove(temporary, error);
		VrvLog("Splash: cannot replace %s (error %lu)", target.string().c_str(), code);
		return 0;
	}
	std::ofstream(Folder / L"intro.txt", std::ios::trunc) << pick << "\n";
	VrvLog("Splash: the next game start shows %s (%d of %d)", name.c_str(), pick, count);
	return pick;
}
}

void RotateSplashScreen(void)
{
	// Once for each time the game loads this DLL, i.e. each mission start.
	static bool s_Done = false;
	if(s_Done)
		return;
	s_Done = true;
	if(!DoesFileExist("vrv_splash01.dds"))
		return;
	const std::filesystem::path profile = ProfileFolder();
	if(profile.empty())
	{
		VrvLog("Splash: no profile folder, the splash screen stays as it is");
		return;
	}
	// Not the game's random numbers: those belong to the lockstep simulation.
	std::random_device device;
	PlaceSplashScreen(profile / L"addon" / L"VRV Splash", device());
}
