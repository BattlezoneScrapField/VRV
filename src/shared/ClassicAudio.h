#pragma once

#include <windows.h>
#include <cstdint>
#include <cstring>

// public185 has 60 native spatial voices, but old profiles keep their
// hidden channel count at zero. Those sounds then use 2D buffers without
// Doppler. Let the engine clamp this request to its own available count.
namespace vrv { namespace classic_audio {

const int kSPATIAL_CHANNELS = 60;
const char kCHANNELS[] = "options.audio.channels3D";
const char kMIX[] = "options.audio.mix3d";

template<class Read, class Write>
int Restore(bool enabled, Read read, Write write)
{
    const int current = read(kCHANNELS);
    if(!enabled || current < 0) return current;
    // Legacy profiles also have a zero hidden spatial master gain. Merely
    // allocating voices would mute the sounds moved out of the 2D path.
    // Per-source/category volumes still apply through the native mixer.
    if(read(kMIX) == 0) write(kMIX, 100);
    if(current == 0) write(kCHANNELS, kSPATIAL_CHANNELS);
    return read(kCHANNELS);
}

// T-854: the engine keeps the spatial gain twice. The variable
// options.audio.mix3d has a notification (0xffeb8) that copies it into a byte
// of the options record, *(image+0x4c2ec0)+0x8c9, and the 3D voice update
// (0xf20bf/0xf20ca) reads only that byte. Loading a pilot copies the record
// from the file and puts the file's zero back under a variable that still
// reads 100: every world sound (explosions, hits, a recycler's build) then
// plays at zero while the player's own 2D engine, guns and radio stay.
const std::uint32_t kOPTIONS = 0x4c2ec0;    // the options record*
const std::uint32_t kMIXER_LOAD = 0xf20bf;  // a1 <image+kOPTIONS>
const std::uint32_t kMIXER_GAIN = 0xf20ca;  // movzx eax, byte [eax+0x8c9]
const std::uint32_t kNOTIFY_GAIN = 0xffeb8; // mov byte [esi+0x8c9], al
const int kGAIN = 0x8c9;
const int kRESTORED_GAIN = 100;

inline bool Readable(const void *address, size_t bytes)
{
    MEMORY_BASIC_INFORMATION region = {};
    if(!VirtualQuery(address, &region, sizeof(region)) || region.State != MEM_COMMIT ||
        (region.Protect & (PAGE_GUARD | PAGE_NOACCESS)) || !(region.Protect &
        (PAGE_READONLY | PAGE_READWRITE | PAGE_WRITECOPY | PAGE_EXECUTE_READ | PAGE_EXECUTE_READWRITE | PAGE_EXECUTE_WRITECOPY))) return false;
    const auto offset = reinterpret_cast<std::uintptr_t>(address) - reinterpret_cast<std::uintptr_t>(region.BaseAddress);
    return offset <= region.RegionSize && bytes <= region.RegionSize - offset;
}

// The byte the mixer reads, or nullptr when the image's code is not the one
// above (another build of the game, or a test program).
inline unsigned char *MixerGain(unsigned char *image)
{
    if(!image) return nullptr;
    const unsigned char gain[] = { 0x0f, 0xb6, 0x80, 0xc9, 0x08, 0x00, 0x00 };
    const unsigned char store[] = { 0x88, 0x86, 0xc9, 0x08, 0x00, 0x00 };
    if(!Readable(image + kMIXER_LOAD, 5) || image[kMIXER_LOAD] != 0xa1) return nullptr;
    if(!Readable(image + kMIXER_GAIN, sizeof(gain)) || std::memcmp(image + kMIXER_GAIN, gain, sizeof(gain))) return nullptr;
    if(!Readable(image + kNOTIFY_GAIN, sizeof(store)) || std::memcmp(image + kNOTIFY_GAIN, store, sizeof(store))) return nullptr;
    std::uint32_t load = 0;
    std::memcpy(&load, image + kMIXER_LOAD + 1, 4);
    if(load != static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(image + kOPTIONS))) return nullptr;
    if(!Readable(image + kOPTIONS, sizeof(void *))) return nullptr;
    unsigned char *options = nullptr;
    std::memcpy(&options, image + kOPTIONS, sizeof(options));
    if(!options || !Readable(options + kGAIN, 1)) return nullptr;
    return options + kGAIN;
}

// The gain the mixer's byte should get, or -1 to leave it: only a muted byte
// under allocated voices with VRV's 3D sound on (1; 0 off, -1 unknown).
inline int MixerRepair(int enabled, int channels, int mixerGain)
{
    if(enabled != 1 || channels <= 0 || mixerGain != 0) return -1;
    return kRESTORED_GAIN;
}

// Gives a muted mixer its gain back. Through the variable first, so the
// engine's own notification writes the byte and marks the pilot for saving;
// a variable that already holds the value may not notify, so it passes 0
// first. Only a byte still at zero after that is written here.
template<class Read, class Write>
bool RepairMixer(unsigned char *gain, int enabled, Read read, Write write)
{
    if(!gain) return false;
    const int wanted = MixerRepair(enabled, read(kCHANNELS), *gain);
    if(wanted < 0) return false;
    if(read(kMIX) == wanted) write(kMIX, 0);
    write(kMIX, wanted);
    if(*gain == 0) *gain = static_cast<unsigned char>(wanted);
    return true;
}

} }
