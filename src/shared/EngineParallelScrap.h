#pragma once
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <Windows.h>
#ifdef near
#undef near
#endif
#ifdef far
#undef far
#endif
#include "EngineMessages.h"
namespace vrv { namespace parallelscrap {
struct Segment {
    float rate;
    int capacity;
    int sequence;
    unsigned char* object;
    unsigned char active, parallel;
    unsigned short padding;
    int kind;
};
static_assert(sizeof(Segment) == 24, "native scrap segment layout");

inline constexpr unsigned kWORLD = 0x45d730, kTEAMS = 0x48d940, kSEGMENTS = 0x4b0ed0, kCOUNTS = 0x4b9ed0;

// Current mission's Concurrent Scrap toggle (-1 unset/legacy, 0 off, 1 on).
inline int s_Enabled = -1;
inline int Enabled() { return s_Enabled; }
inline void SetEnabled(int value) { s_Enabled = value < 0 ? -1 : (value ? 1 : 0); }

// Synchronizes Segment::parallel on live scrap-generating segments across all
// worlds and teams (excluding storage-only silos kind 1/2), so loaded saves
// keep their Concurrent Scrap state even after a full game restart.
inline int ApplyLive(HMODULE module, bool parallel)
{
    auto* image = vrv::messages::VerifiedImage(module);
    if(!image) return 0;
    const unsigned char want = parallel ? 1 : 0;
    int updated = 0;
    for(int world = 0; world < 3; ++world) {
        for(int team = 0; team < 16; ++team) {
            const int index = world * 16 + team;
            const auto* counts = reinterpret_cast<const int*>(image + kCOUNTS);
            if(!vrv::messages::Readable(counts + index, sizeof(int))) continue;
            const int count = counts[index];
            if(count <= 0 || count > 32) continue;
            auto* entries = reinterpret_cast<Segment*>(image + kSEGMENTS + index * 0x300);
            if(!vrv::messages::Readable(entries, static_cast<size_t>(count) * sizeof(Segment))) continue;
            for(int i = 0; i < count; ++i) {
                if(entries[i].kind == 1 || entries[i].kind == 2) continue;
                if(entries[i].parallel != want) {
                    entries[i].parallel = want;
                    ++updated;
                }
            }
        }
    }
    return updated;
}

// Limits the native parallel production pass to the same green capacity
// shown by the stock scrap bar. Salvage/drop-off and stored scrap stay native.
const char* InstallLimit(HMODULE module);
}}
