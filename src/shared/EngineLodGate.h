#pragma once
// The engine's own LOD switch (T-676, T-683). Public 2.0.185 draws an object's
// [Lod1]/[Lod2] only while the Objects detail option is below High: two places,
// the same comparison, `cmp byte ptr [eax+0x20c2], 2`. VRV's LOD models are made
// to be drawn at every detail setting, High most of all, where a crowd costs the
// most. Raising the limit to 3 opens both places. Drawing only: the level a far
// object draws at takes no part in the simulation, and nothing is restored at
// the end because no pointer into the DLL stays behind.
#include <cstring>

namespace vrv { namespace lodgate {

constexpr unsigned long kRvaDecide = 0x2191f1;
constexpr unsigned long kRvaDraw   = 0x2b9198;
constexpr int           kLimitAt   = 6; // the comparison's immediate byte
constexpr unsigned char kStock[7]  = {0x80, 0xb8, 0xc2, 0x20, 0x00, 0x00, 0x02};
constexpr unsigned char kOpen      = 0x03;

inline bool IsSite(const unsigned char *at) {
    return !std::memcmp(at, kStock, kLimitAt) && (at[kLimitAt] == kStock[kLimitAt] || at[kLimitAt] == kOpen);
}

// False, changing nothing, unless both places are the comparison above.
// Protect makes the byte writable and puts the protection back.
template <typename Protect>
bool Open(unsigned char *image, const Protect &write) {
    unsigned char *const decide = image + kRvaDecide, *const draw = image + kRvaDraw;
    if (!IsSite(decide) || !IsSite(draw)) return false;
    return write(decide + kLimitAt, kOpen) && write(draw + kLimitAt, kOpen);
}

} } // namespace vrv::lodgate
