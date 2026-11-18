#ifndef VRV_INSTANT_LAUNCH_H
#define VRV_INSTANT_LAUNCH_H

// T-857: the map Instant Action launched, as the engine (2.0.185) keeps it.
// By the time the launched mission starts, the shell's own variables read 0
// and "" (measured: a Hard game on braveliltoaster.bzn remembered difficulty
// 0 and no map). shell.instant.launch (image+0xfca13) copies
// shell.instant.name into a wide buffer through image+0x21cf5e (push ecx;
// push 0x104; push <buffer>; call wcscpy_s), and image+0x21cf73 hands it out
// (mov eax, <buffer>; ret). The buffer still holds the launched name in the
// mission (read live, 13.11.2026). The difficulty and the forces are the
// SDK's GetInstantDifficulty, GetInstantCompForce and GetInstantMyForce,
// which the same launch fills.

#include <windows.h>
#include <cstdint>
#include <cstring>
#include <string>

namespace vrv { namespace instantlaunch {

const std::uint32_t kSET_NAME = 0x21cf5e, kGET_NAME = 0x21cf73, kNAME = 0xa8b0d98;
const size_t kNAME_CHARS = 0x104;

inline bool Readable(const void *address, size_t bytes)
{
	MEMORY_BASIC_INFORMATION info = {};
	const auto *at = static_cast<const unsigned char *>(address);
	while(bytes)
	{
		if(!VirtualQuery(at, &info, sizeof(info)) || info.State != MEM_COMMIT || (info.Protect & (PAGE_GUARD | PAGE_NOACCESS))) return false;
		const auto *end = static_cast<const unsigned char *>(info.BaseAddress) + info.RegionSize;
		const size_t here = static_cast<size_t>(end - at);
		if(here >= bytes) return true;
		bytes -= here;
		at = end;
	}
	return true;
}

// The launched name when both reviewed routines name Buffer; empty for
// another build, nothing launched, or a name that is not plain ASCII.
inline std::string LaunchedName(const unsigned char *image, const wchar_t *buffer)
{
	static const unsigned char set[] = { 0x51, 0x68, 0x04, 0x01, 0x00, 0x00, 0x68 };
	if(!image || !buffer || !Readable(image + kSET_NAME, sizeof(set) + 4) || !Readable(image + kGET_NAME, 6)) return {};
	if(std::memcmp(image + kSET_NAME, set, sizeof(set)) || image[kGET_NAME] != 0xb8 || image[kGET_NAME + 5] != 0xc3) return {};
	std::uint32_t pushed = 0, returned = 0;
	std::memcpy(&pushed, image + kSET_NAME + sizeof(set), sizeof(pushed));
	std::memcpy(&returned, image + kGET_NAME + 1, sizeof(returned));
	const auto expected = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(buffer));
	if(pushed != expected || returned != expected || !Readable(buffer, kNAME_CHARS * sizeof(wchar_t))) return {};
	std::string name;
	for(size_t i = 0; i < kNAME_CHARS && buffer[i]; ++i)
	{
		if(buffer[i] < 32 || buffer[i] > 126) return {};
		name += static_cast<char>(buffer[i]);
	}
	return name;
}

// The running game's.
inline std::string LaunchedName()
{
	const auto *image = reinterpret_cast<const unsigned char *>(GetModuleHandleW(nullptr));
	return image ? LaunchedName(image, reinterpret_cast<const wchar_t *>(image + kNAME)) : std::string();
}

} }

#endif
