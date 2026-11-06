// The extras without the game (T-497, Extras.h): the switches, VRV's list of
// its copies, the silent sounds VRV writes and the profile's VRV-extras.txt.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iterator>
#include <set>
#include <string>
#include "Extras.h"

using namespace vrv::extras;
static int checks;
static void Check(bool ok, const char *label) { ++checks; if(!ok) { std::fprintf(stderr, "FAIL: %s\n", label); std::exit(1); } }
static unsigned long U32(const std::string &s, size_t at) { return static_cast<unsigned char>(s[at]) | static_cast<unsigned char>(s[at + 1]) << 8 | static_cast<unsigned char>(s[at + 2]) << 16 | static_cast<unsigned long>(static_cast<unsigned char>(s[at + 3])) << 24; }
static unsigned U16(const std::string &s, size_t at) { return static_cast<unsigned char>(s[at]) | static_cast<unsigned char>(s[at + 1]) << 8; }

int main(int argc, char **argv)
{
	// Test-Extras.ps1: the switches, and VRV's list as the DLL reads it.
	if(argc > 1 && !std::strcmp(argv[1], "list"))
	{
		for(int s = 0; s < kSWITCH_COUNT; ++s) std::printf("switch %s %d\n", kSWITCHES[s].name, Choices(s));
		if(argc > 2)
		{
			std::ifstream in(argv[2], std::ios::binary);
			const std::string text((std::istreambuf_iterator<char>(in)), std::istreambuf_iterator<char>());
			std::vector<File> files;
			if(!ParseList(text, files)) { std::fprintf(stderr, "FAIL: %s is not VRV's list\n", argv[2]); return 1; }
			for(const File &f : files)
				std::printf("file %s %d %s %s %lu\n", kSWITCHES[f.sw].name, f.choice, f.game.c_str(), f.item.empty() ? "silent" : f.item.c_str(), f.item.empty() ? static_cast<unsigned long>(Silence(f).size()) : 0ul);
		}
		return 0;
	}

	Check(kSWITCH_COUNT == 7, "BZ1 User Interface, Less Sound, Blackout Background, Basic Cursor, the group icons, Horizontal Gauge, BZ2 Effects");
	Check(SwitchOf("bzui") == 0, "BZ1 User Interface first on the page");
	Check(Choices(0) == 3 && !std::strcmp(kSWITCHES[0].choices[1], "On") && !std::strcmp(kSWITCHES[0].choices[2], "Mirrored"), "the HUD's look: the game's own, BZ1 User Interface, Mirrored UI (T-504)");
	std::set<std::string> names;
	for(int s = 0; s < kSWITCH_COUNT; ++s)
	{
		Check(names.insert(kSWITCHES[s].name).second && SwitchOf(kSWITCHES[s].name) == s, "a switch found by its name, once");
		Check(Choices(s) >= 2, "a switch has the game's own and a mod's");
		for(int c = 0; c < Choices(s); ++c) Check(std::strlen(kSWITCHES[s].choices[c]) <= 16, "a choice's button text fits its button");
		Check(Var(s) == std::string("vrv.extras.") + kSWITCHES[s].name, "a switch's variable");
		Check(Clamp(s, -1) == 0 && Clamp(s, Choices(s)) == 0 && Clamp(s, Choices(s) - 1) == Choices(s) - 1, "the page's value kept to the choices");
	}
	const int icons = SwitchOf("icons");
	Check(icons >= 0 && Choices(icons) == 4 && !std::strcmp(kSWITCHES[icons].choices[2], "Old"), "the group icons: the game's own, Grey, Old, Old Grey");
	Check(SwitchOf("nothing") == -1, "an unknown switch");

	// The profile's file.
	int all[kSWITCH_COUNT], back[kSWITCH_COUNT];
	for(int s = 0; s < kSWITCH_COUNT; ++s) all[s] = Choices(s) - 1;
	Check(Parse(Text(all), back) && !std::memcmp(all, back, sizeof(all)), "the choices kept and read back");
	std::string crlf = Text(all);
	for(size_t at = crlf.find('\n'); at != std::string::npos; at = crlf.find('\n', at + 2)) crlf.insert(at, "\r");
	Check(Parse(crlf, back) && !std::memcmp(all, back, sizeof(all)), "Windows line ends read too");
	Check(Text(all) == "VRV-extras 1\nbzui 2\nlesssound 1\nblackout 1\ncursor 1\nicons 3\ngauge 1\nclassicfx 1\n", "the file's text");
	int none[kSWITCH_COUNT] = {};
	Check(!Parse("", back) && !std::memcmp(none, back, sizeof(none)), "no file: the game's own");
	Check(!Parse("VRV-extras 2\nicons 2\n", back) && !std::memcmp(none, back, sizeof(none)), "another file: the game's own");
	Check(Parse("VRV-extras 1\nicons 2\nnothing 1\ngauge 7\ncursor x\nblackout\n", back) && back[icons] == 2 && back[SwitchOf("gauge")] == 0 && back[SwitchOf("cursor")] == 0 && back[SwitchOf("blackout")] == 0, "one switch read; unknown, out of range and broken lines the game's own");
	Check(Parse("VRV-extras 1\nicons 1", back) && back[icons] == 1, "the last line without its end");
	int wild[kSWITCH_COUNT] = { 3, 9, -1, 1, 4, 1, 2 };
	Check(Text(wild) == "VRV-extras 1\nbzui 0\nlesssound 0\nblackout 0\ncursor 1\nicons 0\ngauge 1\nclassicfx 0\n", "a value outside a switch's choices: the game's own");

	// VRV's list.
	std::vector<File> files;
	Check(ParseList("VRV-extras-files 1\nicons 1 icon_ivtank.dds vac34_ex_grey_icon_ivtank.dds\nicons 2 Icon_IVTank.dds vac34_ex_old_icon_ivtank.dds\nlesssound 1 abetty1.wav silent 1 11025 8 22050\nlesssound 1 x.wav silent 2 22050 32 51856\n", files), "VRV's list read");
	Check(files.size() == 4 && files[0].sw == icons && files[0].choice == 1 && files[0].game == "icon_ivtank.dds" && files[0].item == "vac34_ex_grey_icon_ivtank.dds", "a copy: its switch, choice, the game's name and its own");
	Check(files[2].item.empty() && files[2].channels == 1 && files[2].rate == 11025 && files[2].bits == 8 && files[2].bytes == 22050, "a silent sound: its shape");
	Check(!ParseList("", files) && !ParseList("VRV-extras-files 2\n", files), "not VRV's list");
	Check(!ParseList("VRV-extras-files 1\nnothing 1 a.dds b.dds\n", files), "an unknown switch in the list");
	Check(!ParseList("VRV-extras-files 1\nicons 0 a.dds b.dds\n", files) && !ParseList("VRV-extras-files 1\nicons 4 a.dds b.dds\n", files), "a choice of the game's own or none in the list");
	Check(!ParseList("VRV-extras-files 1\nicons 1 a.dds\n", files), "a copy without its name");
	Check(!ParseList("VRV-extras-files 1\nlesssound 1 a.wav silent 1 11025 24 100\n", files) && !ParseList("VRV-extras-files 1\nlesssound 1 a.wav silent 2 11025 16 6\n", files), "a silent sound of a shape VRV does not write");
	Check(ParseList("VRV-extras-files 1\r\nicons 1 a.dds b.dds\r\n\r\n", files) && files.size() == 1 && files[0].item == "b.dds", "Windows line ends and empty lines");

	// What the choices want: a switch's choice only, by the game's name in
	// lower case.
	ParseList("VRV-extras-files 1\nicons 1 icon_ivtank.dds vac34_ex_grey_icon_ivtank.dds\nicons 2 Icon_IVTank.dds vac34_ex_old_icon_ivtank.dds\nicons 3 icon_ivtank.dds vac34_ex_oldgrey_icon_ivtank.dds\ngauge 1 gauge1.dds vac34_ex_gauge_gauge1.dds\n", files);
	int pick[kSWITCH_COUNT] = {};
	Check(Wanted(files, pick).empty(), "the game's own everywhere: no copies");
	pick[icons] = 2;
	auto wanted = Wanted(files, pick);
	Check(wanted.size() == 1 && wanted.count("icon_ivtank.dds") && wanted["icon_ivtank.dds"]->item == "vac34_ex_old_icon_ivtank.dds", "Old: the old icon, under the game's name");
	pick[SwitchOf("gauge")] = 1;
	Check(Wanted(files, pick).size() == 2, "and the gauge's");
	Check(Lower("BackStarField.DDS") == "backstarfield.dds", "names in lower case");

	// BZ1 User Interface first in the list: a small switch's file of the same
	// name takes its place (T-496).
	ParseList("VRV-extras-files 1\nbzui 1 icon_ivtank.dds vac34_ex_bzui_icon_ivtank.dds\nbzui 1 bzgame_init.cfg vac34_ex_bzui_bzgame_init.cfg\nbzui 1 ir_cann.dds vac34_ex_bzui_ir_cann.dds\nicons 1 icon_ivtank.dds vac34_ex_grey_icon_ivtank.dds\n", files);
	int ui[kSWITCH_COUNT] = {};
	ui[SwitchOf("bzui")] = 1;
	wanted = Wanted(files, ui);
	Check(wanted.size() == 3 && wanted["icon_ivtank.dds"]->item == "vac34_ex_bzui_icon_ivtank.dds", "BZ1 User Interface alone: its own icon");
	ui[icons] = 1;
	wanted = Wanted(files, ui);
	Check(wanted.size() == 3 && wanted["icon_ivtank.dds"]->item == "vac34_ex_grey_icon_ivtank.dds" && wanted["bzgame_init.cfg"]->item == "vac34_ex_bzui_bzgame_init.cfg", "Grey icons with it: the grey icon, BZui's other files");
	// A name another folder of addon holds stays that folder's.
	const std::vector<std::string> left = LeaveTaken(wanted, { "ir_cann.dds", "bzshell_option.cfg", "intro.dds" });
	Check(left.size() == 1 && left[0] == "ir_cann.dds" && wanted.size() == 2 && !wanted.count("ir_cann.dds"), "VRV Crosshair's reticle left to it, the rest copied");
	Check(LeaveTaken(wanted, {}).empty() && wanted.size() == 2, "nothing taken: nothing left out");
	// Mirrored UI last in the list (T-504): its weapon panel wins Horizontal
	// Gauge's, the gauge's texture is the same file.
	ParseList("VRV-extras-files 1\nbzui 1 bzgame_weapon.cfg vac34_ex_bzui_bzgame_weapon.cfg\ngauge 1 bzgame_weapon.cfg vac34_ex_gauge_bzgame_weapon.cfg\n"
		"gauge 1 gauge1.dds vac34_ex_gauge_gauge1.dds\nbzui 2 bzgame_weapon.cfg vac34_ex_mirror_bzgame_weapon.cfg\nbzui 2 bzgame_init.cfg vac34_ex_mirror_bzgame_init.cfg\n", files);
	int mirrored[kSWITCH_COUNT] = {};
	mirrored[SwitchOf("bzui")] = 2;
	wanted = Wanted(files, mirrored);
	Check(wanted.size() == 2 && wanted["bzgame_weapon.cfg"]->item == "vac34_ex_mirror_bzgame_weapon.cfg", "Mirrored UI alone: its files, none of BZui's");
	mirrored[SwitchOf("gauge")] = 1;
	wanted = Wanted(files, mirrored);
	Check(wanted.size() == 3 && wanted["bzgame_weapon.cfg"]->item == "vac34_ex_mirror_bzgame_weapon.cfg" && wanted["gauge1.dds"]->item == "vac34_ex_gauge_gauge1.dds", "Horizontal Gauge with it: Mirrored UI's weapons");

	// The silent sounds.
	File f;
	f.channels = 1; f.rate = 11025; f.bits = 8; f.bytes = 22050;
	std::string wav = Silence(f);
	Check(wav.size() == 44 + 22050 && !wav.compare(0, 4, "RIFF") && U32(wav, 4) == 36 + 22050 && !wav.compare(8, 8, "WAVEfmt "), "a WAV: RIFF, WAVE, fmt");
	Check(U32(wav, 16) == 16 && U16(wav, 20) == 1 && U16(wav, 22) == 1 && U32(wav, 24) == 11025 && U32(wav, 28) == 11025 && U16(wav, 32) == 1 && U16(wav, 34) == 8, "PCM of the sound's shape");
	Check(!wav.compare(36, 4, "data") && U32(wav, 40) == 22050 && wav.find_first_not_of(static_cast<char>(0x80), 44) == std::string::npos, "8 bits: every sample the middle, silence");
	f.channels = 2; f.rate = 22050; f.bits = 32; f.bytes = 51856;
	wav = Silence(f);
	Check(wav.size() == 44 + 51856 && U32(wav, 28) == 22050 * 8 && U16(wav, 32) == 8 && U16(wav, 34) == 32 && wav.find_first_not_of('\0', 44) == std::string::npos, "32 bits, two channels: zero");
	(void)argv;
	std::printf("PASS %d\n", checks);
	return 0;
}
