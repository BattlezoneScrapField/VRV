#pragma once
// T-955 (SRC-835): a mortar round's low launch elevation for a range. The
// arithmetic lives here, apart from the HUD, so the fixture can execute it
// without the game and the ladder and the test share one definition.
#include <algorithm>
#include <cmath>
#include <string>

namespace vrv { namespace mortarladder {

// Battlezone 1's Reticle::Submit projects this scale from the horizon.
inline constexpr int kMinimumPitch = -30;
inline constexpr int kPitchStep = 5;
inline constexpr int kHorizonRow = -kMinimumPitch / kPitchStep;
inline constexpr int kRows = 2 * kHorizonRow + 1;
inline constexpr float kMarkWidthPx = 8.0f;
inline constexpr float kMarkHeightPx = 4.0f;
inline constexpr char kCfg[] = "vrv_mortar_ladder.cfg";
inline constexpr char kMarkImage[] = "vrv_mortar_mark.tga";
inline constexpr int RowPitchDegrees(int row) { return kMinimumPitch + row * kPitchStep; }

// The engine's OpenIL loader picks its reader by the extension, so a DDS
// named .tga is refused ("A file's header was incorrect"). Write the small
// rung as an uncompressed 32-bit TGA: one green bar with darker ends.
inline std::string MarkTga() {
    constexpr int width = 16, height = 4;
    std::string bytes(18 + static_cast<size_t>(width) * height * 4u, '\0');
    bytes[2] = 2;   // uncompressed true-colour
    bytes[12] = static_cast<char>(width & 0xff);
    bytes[13] = static_cast<char>((width >> 8) & 0xff);
    bytes[14] = static_cast<char>(height & 0xff);
    bytes[15] = static_cast<char>((height >> 8) & 0xff);
    bytes[16] = 32; // bits per pixel
    bytes[17] = 0x20; // top-left origin
    auto* pixels = reinterpret_cast<unsigned char*>(&bytes[18]);
    for(int y = 0; y < height; ++y) for(int x = 0; x < width; ++x) {
        auto* pixel = pixels + (static_cast<size_t>(y) * width + x) * 4;
        const bool edge = x == 0 || x == width - 1;
        pixel[0] = 0;  // blue
        pixel[1] = static_cast<unsigned char>(edge ? 130 : 255); // green
        pixel[2] = 0;  // red
        pixel[3] = 255;
    }
    return bytes;
}

inline std::string MarkCfg(float scale) {
    const float safe = scale > 0.0f ? scale : 1.0f;
    const int width = (std::max)(1, static_cast<int>(std::lround(kMarkWidthPx / safe)));
    const int height = (std::max)(1, static_cast<int>(std::lround(kMarkHeightPx / safe)));
    std::string text = "// VRV mortar ladder (T-955): camera-local range rungs.\r\n";
    for(int i = 0; i < kRows; ++i) for(const char side : {'L', 'R'}) {
        const std::string name = "VrvMortarLadderMark" + std::to_string(i) + side;
        text += "CreateControl(\"" + name +
            "\", \"STATIC\") { Geometry(\"LEFT\", \"TOP\"); Position(0,0); Size(" +
            std::to_string(i == kHorizonRow ? width * 2 : width) + "," + std::to_string(height) +
            "); Image(\"" + kMarkImage + "\"); ColorGroup(\"WHITE\"); Style(\"INERT\"); }\r\n";
        text += "Cmd(\"iface.deactivate |" + name + "\");\r\n";
    }
    return text;
}

// Level ground: range = v^2 * sin(2a) / g. The engine keeps a mortar's aim
// below 45 degrees (gmortar AllowAimHigh = false), so only the low root is
// usable. False when the round cannot reach that far with this speed.
inline bool Elevation(float speed, float gravity, float range, float& radians) {
    if(!(speed > 0.0f) || !(gravity > 0.0f) || !(range > 0.0f) ||
       !std::isfinite(speed) || !std::isfinite(gravity) || !std::isfinite(range)) return false;
    const float sine = gravity * range / (speed * speed);
    if(!(sine > 0.0f) || sine > 1.0f) return false;
    radians = 0.5f * std::asin(sine);
    return std::isfinite(radians);
}

} }
