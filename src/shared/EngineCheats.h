#pragma once
// The game's test cheats as 2.0.185 keeps them (T-837, exe analysis).
// "game.cheat <name>" only switches: each cheat's handler (0x19294b and the
// five after it) does xor byte [options + offset], 1, where options is
// *(image+0x4c2ec0), the record that also holds options.graphics.*:
// +0x4b8 bzeditor, +0x4b9 bzfree, +0x4ba bztnt, +0x4bb bzbody, +0x4bc bzview,
// +0x4bd bzradar. Only a network session's start and join clear them
// (netmgr, sessionmgr, stjoinhandlers) and the SDK's StopCheats (0xd5617);
// a local map load, game.load and mission.restart keep them. VRV used to send
// every cheat again after such a load, believing the engine had cleared them,
// and so switched the player's cheats OFF (owner, 12.11.2026: "при перезаходе
// переключается обратно читы"). Each command now goes out only while its cheat
// is in the other state. In another build of the game the code differs, the
// state reads -1 and the old one-command-per-cheat behaviour stays.

#include <windows.h>
#include <cstddef>
#include <cstdint>
#include <cstring>

namespace vrv { namespace cheats {

const DWORD kOPTIONS = 0x4c2ec0;      // the options record*
const DWORD kOPTIONS_LOAD = 0x192955; // bzeditor's handler: mov eax, [options]
const int kFIRST = 0x4b8;             // bzeditor's byte; the others follow

struct Cheat { const char *command; DWORD toggle; unsigned char offset; };
// The toggles: 80 b0 <offset> 04 00 00 01 = xor byte [eax+0x4..], 1.
const Cheat kCHEATS[] = {
	{ "game.cheat bzeditor", 0x19296f, 0xb8 },
	{ "game.cheat bzfree", 0x192b9f, 0xb9 },
	{ "game.cheat bztnt", 0x192b2f, 0xba },
	{ "game.cheat bzbody", 0x192abf, 0xbb },
	{ "game.cheat bzview", 0x192a4f, 0xbc },
	{ "game.cheat bzradar", 0x1929df, 0xbd },
};

inline bool Readable(const void *address, size_t bytes)
{
	MEMORY_BASIC_INFORMATION region = {};
	if(!VirtualQuery(address, &region, sizeof(region)) || region.State != MEM_COMMIT ||
		(region.Protect & (PAGE_GUARD | PAGE_NOACCESS)) || !(region.Protect &
		(PAGE_READONLY | PAGE_READWRITE | PAGE_WRITECOPY | PAGE_EXECUTE_READ | PAGE_EXECUTE_READWRITE | PAGE_EXECUTE_WRITECOPY))) return false;
	const auto offset = reinterpret_cast<std::uintptr_t>(address) - reinterpret_cast<std::uintptr_t>(region.BaseAddress);
	return offset <= region.RegionSize && bytes <= region.RegionSize - offset;
}

// The cheat bytes of the running game, or nullptr when its code is not the
// one above (another build, or a test program).
inline const unsigned char *Flags(const unsigned char *image)
{
	if(!image || !Readable(image + kOPTIONS_LOAD, 5) || image[kOPTIONS_LOAD] != 0xa1) return nullptr;
	std::uint32_t load = 0;
	std::memcpy(&load, image + kOPTIONS_LOAD + 1, 4);
	if(load != static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(image + kOPTIONS))) return nullptr;
	for(const Cheat &c : kCHEATS)
	{
		const unsigned char op[] = { 0x80, 0xb0, c.offset, 0x04, 0x00, 0x00, 0x01 };
		if(!Readable(image + c.toggle, sizeof(op)) || std::memcmp(image + c.toggle, op, sizeof(op))) return nullptr;
	}
	if(!Readable(image + kOPTIONS, 4)) return nullptr;
	const unsigned char *options = nullptr;
	std::memcpy(&options, image + kOPTIONS, sizeof(options));
	if(!options || !Readable(options + kFIRST, 6)) return nullptr;
	return options + kFIRST;
}

// 1 on, 0 off, -1 unknown (no flags, or a command not in the list).
inline int StateIn(const unsigned char *flags, const char *command)
{
	if(!flags || !command) return -1;
	for(const Cheat &c : kCHEATS)
		if(!_stricmp(c.command, command)) return flags[c.offset - 0xb8] ? 1 : 0;
	return -1;
}

inline int State(const char *command)
{
	return StateIn(Flags(reinterpret_cast<const unsigned char *>(GetModuleHandleW(nullptr))), command);
}

// Every listed cheat in the state Want (true on): a command only for a cheat
// in the other state or one whose state is unknown. Returns the commands sent.
template<class Read, class Send>
int Set(const char *const *list, size_t count, bool want, Read read, Send send)
{
	int sent = 0;
	for(size_t i = 0; i < count; ++i)
	{
		const int now = read(list[i]);
		if(now < 0 || (now != 0) != want) { send(list[i]); ++sent; }
	}
	return sent;
}

// The Ctrl+, switch: all on unless the editor cheat is already on, then all
// off. Unknown state: each command once, as the game's own switch.
template<class Read, class Send>
int Switch(const char *const *list, size_t count, const char *editor, Read read, Send send)
{
	const int now = read(editor);
	if(now < 0)
	{
		for(size_t i = 0; i < count; ++i) send(list[i]);
		return static_cast<int>(count);
	}
	return Set(list, count, now == 0, read, send);
}

} }
