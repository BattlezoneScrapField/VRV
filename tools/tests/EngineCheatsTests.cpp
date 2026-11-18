// The test cheats' state as the 2.0.185 exe keeps it (src/shared/EngineCheats.h,
// T-837): a picture of the game's image with the handlers' bytes and the
// options pointer, the six cheat bytes read through it, and the commands VRV
// sends: only to cheats in the other state, all of them when the code is not
// the known one.
#include "EngineCheats.h"
#include <cstdio>
#include <cstdint>
#include <cstring>
#include <map>
#include <string>
#include <vector>

static int failures = 0, checks = 0;
static void Check(bool ok, const char *what)
{
	++checks;
	if(!ok) { ++failures; std::printf("FAIL: %s\n", what); }
}

struct Image
{
	std::vector<unsigned char> bytes;
	unsigned char options[0x500] = {};
	Image() : bytes(vrv::cheats::kOPTIONS + 0x10, 0)
	{
		unsigned char *base = bytes.data();
		base[vrv::cheats::kOPTIONS_LOAD] = 0xa1;
		const std::uint32_t at = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(base + vrv::cheats::kOPTIONS));
		std::memcpy(base + vrv::cheats::kOPTIONS_LOAD + 1, &at, 4);
		for(const auto &c : vrv::cheats::kCHEATS)
		{
			const unsigned char op[] = { 0x80, 0xb0, c.offset, 0x04, 0x00, 0x00, 0x01 };
			std::memcpy(base + c.toggle, op, sizeof(op));
		}
		unsigned char *record = options;
		std::memcpy(base + vrv::cheats::kOPTIONS, &record, sizeof(record));
	}
	const unsigned char *data() const { return bytes.data(); }
};

static const char *const kLIST[5] = { "game.cheat bzbody", "game.cheat bztnt", "game.cheat bzfree", "game.cheat bzradar", "game.cheat bzeditor" };

int main()
{
	Image image;
	const unsigned char *flags = vrv::cheats::Flags(image.data());
	Check(flags == image.options + 0x4b8, "the cheat bytes are the options record's from +0x4b8");
	Check(vrv::cheats::StateIn(flags, "game.cheat bzeditor") == 0, "a fresh record has the editor cheat off");
	image.options[0x4b8] = 1; image.options[0x4bd] = 1; image.options[0x4bb] = 1;
	Check(vrv::cheats::StateIn(flags, "game.cheat bzeditor") == 1 && vrv::cheats::StateIn(flags, "GAME.CHEAT BZRADAR") == 1 &&
		vrv::cheats::StateIn(flags, "game.cheat bzbody") == 1 && vrv::cheats::StateIn(flags, "game.cheat bztnt") == 0 &&
		vrv::cheats::StateIn(flags, "game.cheat bzfree") == 0 && vrv::cheats::StateIn(flags, "game.cheat bzview") == 0,
		"each cheat reads its own byte (editor b8, free b9, tnt ba, body bb, view bc, radar bd)");
	Check(vrv::cheats::StateIn(flags, "game.cheat bzfoo") == -1 && vrv::cheats::StateIn(nullptr, "game.cheat bzeditor") == -1, "unknown names and no flags read -1");

	// The commands: the engine's own switch flips the byte, as the game would.
	std::vector<std::string> sent;
	const auto read = [&](const char *cheat) { return vrv::cheats::StateIn(flags, cheat); };
	const auto send = [&](const char *cheat)
	{
		sent.push_back(cheat);
		for(const auto &c : vrv::cheats::kCHEATS)
			if(!std::strcmp(c.command, cheat)) image.options[c.offset - 0xb8 + 0x4b8] ^= 1;
	};
	Check(vrv::cheats::Set(kLIST, 5, true, read, send) == 2 && sent.size() == 2 && sent[0] == "game.cheat bztnt" && sent[1] == "game.cheat bzfree",
		"on: a command only for the cheats that are off (a reload kept the others)");
	sent.clear();
	Check(vrv::cheats::Set(kLIST, 5, true, read, send) == 0 && sent.empty(), "on again: nothing sent, the cheats stay on");
	Check(vrv::cheats::Switch(kLIST, 5, "game.cheat bzeditor", read, send) == 5 && image.options[0x4b8] == 0 && image.options[0x4b9] == 0 &&
		image.options[0x4ba] == 0 && image.options[0x4bb] == 0 && image.options[0x4bd] == 0, "Ctrl+, with the editor cheat on: all off");
	sent.clear();
	image.options[0x4bd] = 1;
	Check(vrv::cheats::Switch(kLIST, 5, "game.cheat bzeditor", read, send) == 4 && image.options[0x4b8] == 1 && image.options[0x4bd] == 1 &&
		image.options[0x4bb] == 1, "Ctrl+, with the editor cheat off: all on, radar left as it was");
	Check(image.options[0x4bc] == 0, "bzview is not one of VRV's test cheats");

	// Another build: no state, so each command goes once, as before T-837.
	Image other;
	other.bytes[vrv::cheats::kCHEATS[2].toggle + 2] = 0xbf;
	Check(vrv::cheats::Flags(other.data()) == nullptr, "a toggle with other bytes: not the known code");
	Image moved;
	moved.bytes[vrv::cheats::kOPTIONS_LOAD + 1] ^= 0x40;
	Check(vrv::cheats::Flags(moved.data()) == nullptr, "the handler loading another address: not the known code");
	Image empty;
	unsigned char *none = nullptr;
	std::memcpy(empty.bytes.data() + vrv::cheats::kOPTIONS, &none, sizeof(none));
	Check(vrv::cheats::Flags(empty.data()) == nullptr, "no options record yet: no flags");
	Check(vrv::cheats::Flags(nullptr) == nullptr, "no image: no flags");
	sent.clear();
	const auto unknown = [](const char *) { return -1; };
	const auto note = [&](const char *cheat) { sent.push_back(cheat); };
	Check(vrv::cheats::Set(kLIST, 5, true, unknown, note) == 5 && vrv::cheats::Switch(kLIST, 5, "game.cheat bzeditor", unknown, note) == 5 && sent.size() == 10,
		"unknown state: every command once, the game's own switch");
	// This test program is not the game: its own image has none of the code.
	Check(vrv::cheats::State("game.cheat bzeditor") == -1, "the state of a program that is not the game is unknown");

	if(failures) { std::printf("FAIL: %d of %d engine cheat checks.\n", failures, checks); return 1; }
	std::printf("PASS: %d engine cheat checks.\n", checks);
	return 0;
}
