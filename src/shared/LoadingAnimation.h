#pragma once
#include <windows.h>

namespace vrv::loadinganimation {

// The DDS atlas is row-major, with a one-pixel gutter around each frame. The
// framed emblem is taller than it is wide, so a tile is rectangular.
inline constexpr int kColumns = 16, kTileW = 128, kTileH = 160;
inline constexpr int kSideW = kTileW - 2, kSideH = kTileH - 2;
inline constexpr unsigned kFrames = 244, kFps = 30;
inline constexpr int kRows = static_cast<int>((kFrames + kColumns - 1) / kColumns);
inline constexpr int kAtlasW = kColumns * kTileW, kAtlasH = kRows * kTileH;
inline constexpr char kAsset[] = "vrv_load_saipelion.dds";

inline unsigned FrameAt(ULONGLONG elapsed)
{
    return static_cast<unsigned>((elapsed * kFps / 1000) % kFrames);
}

inline POINT FrameOrigin(unsigned frame)
{
    return {static_cast<LONG>(frame % kColumns) * kTileW + 1,
        static_cast<LONG>(frame / kColumns) * kTileH + 1};
}

inline RECT Place(const RECT& screen, int barHeight)
{
    const int gap = 12;
    const LONG left = screen.left + gap;
    const LONG bottom = screen.bottom - gap - barHeight;
    return {left, bottom - kSideH, left + kSideW, bottom};
}

void Prepare(unsigned char* image);
void Draw(const RECT& screen, int barHeight);

}
