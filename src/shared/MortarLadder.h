#pragma once
// T-955 (SRC-835): the mortar ladder. The BZ2 engine reads wpnLadder from a
// weapon ODF but has no ladder renderer, so a mortar's first-person reticle
// carries no range marks (owner: "при слоте 4 нет показателя" was the
// satellite row; the mortar request is the BZ1 ladder in the screenshot).
//
// The scale shows pitch against the world horizon. Project the thirteen
// fixed elevations through the current view so the reticle can move along
// the scale without moving its zero or creating a gap around the reticle.
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <string>
#include <utility>
#include <vector>
#include "EngineApi.h"
#include "EngineHud.h"
#include "EngineThirdPerson.h"
#include "MapUtils.h"
#include "MortarBallistics.h"
#include "ProfilePath.h"
#include "VrvLog.h"

namespace vrv { namespace mortarladder {

inline constexpr float kFarAim = 300.0f;
inline constexpr float kMarkWidthPx = 8.0f;
inline constexpr float kMarkHeightPx = 4.0f;
// SRC-835 shows about 225 px between the pip centres over 1347 px of height.
// Measure against height so the rails stay near the reticle on wide screens.
inline constexpr float kRailOffsetPerHeight = 1.0f / 12.0f;
inline constexpr char kCfg[] = "vrv_mortar_ladder.cfg";
inline constexpr char kMountCfg[] = "vrv_mortar_mount.cfg";
inline constexpr char kMarkImage[] = "vrv_mortar_mark.tga";

// The HUD scale the interface renderer consumes, without the runtime session
// (the mission DLLs that carry this ladder are not all prepared hosts).
inline float HudScale() {
    const float effective = hud::EffectiveHudScale(GetModuleHandleW(nullptr));
    if(effective > 0.0f) return effective;
    const int step = IFace_GetInteger("options.graphics.gameuiscale");
    return step >= 0 && step <= 8 ? 1.0f + 0.5f * step : 2.0f;
}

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

inline bool WriteText(const std::filesystem::path& path, const std::string& bytes) {
    std::error_code error;
    std::filesystem::create_directories(path.parent_path(), error);
    std::ofstream out(path, std::ios::binary | std::ios::trunc);
    if(!out) return false;
    out.write(bytes.data(), static_cast<std::streamsize>(bytes.size()));
    return out.good();
}

// The profile's addon folder is in the base stream from startup (VRV.cfg
// adds it), but files written after that are not indexed. The packaged
// vrv_mortar_mount.cfg re-indexes the folder and is already on the stream,
// so the ladder needs no runtime session and links in every mission DLL.
inline bool Deploy(float scale, bool& ready) {
    if(ready) return true;
    const auto folder = std::filesystem::path(profile::Folder()) / L"addon";
    if(folder.empty() || !WriteText(folder / kCfg, MarkCfg(scale)) ||
       !WriteText(folder / kMarkImage, MarkTga())) {
        VrvLog("Mortar ladder: the runtime files could not be written");
        return false;
    }
    if(!DoesFileExist(kMountCfg)) {
        VrvLog("Mortar ladder: the mount file is missing from the package");
        return false;
    }
    IFace_Exec(kMountCfg);
    if(!DoesFileExist(kCfg)) {
        VrvLog("Mortar ladder: the runtime files were not indexed");
        return false;
    }
    IFace_ExecScaled(kCfg, false);
    ready = true;
    return true;
}

struct Pip { bool shown = false; int x = 0; };
struct Mark { Pip side[2]; int y = 0; };

inline const char* PipName(int rung, int side) {
    static const auto names = [] {
        std::array<std::array<std::string, 2>, kRows> out;
        for(int row = 0; row < kRows; ++row) {
            const auto prefix = "|VrvMortarLadderMark" + std::to_string(row);
            out[row] = {prefix + 'L', prefix + 'R'};
        }
        return out;
    }();
    return names[rung][side].c_str();
}
inline void HideRow(int row, Mark& mark) {
    for(int s = 0; s < 2; ++s) if(mark.side[s].shown) {
        IFace_Deactivate(PipName(row, s));
        mark.side[s].shown = false;
    }
}

// camera: right/up/front/position from the view transform (the same rows
// DamageDirectionHost reads). Returns false when the camera is unreadable.
inline bool Camera(const unsigned char* camera, marker::Point& front, marker::Point& position) {
    if(!camera) return false;
    std::memcpy(&front, camera + 0x70, sizeof(front));
    std::memcpy(&position, camera + 0x80, sizeof(position));
    return std::isfinite(front.x) && std::isfinite(front.y) && std::isfinite(front.z) &&
        std::isfinite(position.x) && std::isfinite(position.y) && std::isfinite(position.z);
}

// T-964: the class of a weapon ODF never changes during an install, so the
// selection test must not parse the ODF again on every mission turn. The
// ladder keeps a small per-mission cache; the fallback scan covers builds
// that report an empty config for the selected slot.
inline std::vector<std::pair<std::string, bool>>& MortarCache() {
    static std::vector<std::pair<std::string, bool>> known;
    return known;
}

inline bool MortarWeapon(const std::string& weapon) {
    auto& known = MortarCache();
    for(const auto& entry : known) if(entry.first == weapon) return entry.second;
    char category[32] = "";
    bool mortar = GetODFStringInherited(weapon.c_str(), "WeaponClass", "wpnCategory", category, sizeof(category), "WeaponClass") &&
        _stricmp(category, "MORT") == 0;
    if(!mortar) {
        char kind[32] = "";
        mortar = GetODFStringInherited(weapon.c_str(), "WeaponClass", "classLabel", kind, sizeof(kind)) &&
            _stricmp(kind, "mortar") == 0;
    }
    if(known.size() < 32) known.emplace_back(weapon, mortar);
    return mortar;
}

inline bool HasSelectedMortar(Handle h) {
    // Every selected slot is tested, not just the first set bit: a craft can
    // carry the mortar behind a gun bit, and the owner's sessions logged the
    // ladder as never deployed while he held one.
    const unsigned mask = static_cast<unsigned>(GetWeaponMask(h));
    bool gun = false;
    char weapon[64] = "";
    for(int i = 0; i < 5; ++i) {
        if(!(mask & (1u << i))) continue;
        weapon[0] = '\0';
        if(!GetObjInfo(h, static_cast<ObjectInfoType>(Get_Weapon0Config + i), weapon) || !weapon[0]) continue;
        if(MortarWeapon(weapon)) return true;
        gun = true;
    }
    if(gun) return false;
    // The mask did not resolve to a real weapon at all. The craft may still
    // carry the mortar in a slot the mask does not name.
    for(int i = 0; i < 5; ++i) {
        weapon[0] = '\0';
        if(!GetObjInfo(h, static_cast<ObjectInfoType>(Get_Weapon0Config + i), weapon) || !weapon[0]) continue;
        if(MortarWeapon(weapon)) return true;
    }
    return false;
}

inline bool ready = false, active = false;
inline unsigned notes = 0;
inline Mark marks[kRows];
#ifdef VRV_TEST_HOOKS
inline unsigned activeTurns = 0, renderedFrames = 0;
#endif
inline void Hide() {
    for(int row = 0; row < kRows; ++row) HideRow(row, marks[row]);
}
inline void Once(unsigned bit, const char* text) {
    const unsigned mask = 1u << bit;
    if(notes & mask) return;
    notes |= mask;
    VrvLog("Mortar ladder: %s", text);
}
inline bool PlaceRow(int row, const int x[2], int y, int top, int bottom, int height) {
    auto& mark = marks[row];
    if(y < top || y > bottom - height) {
        HideRow(row, mark);
        return false;
    }
    for(int s = 0; s < 2; ++s) {
        auto& pip = mark.side[s];
        if(pip.shown && pip.x == x[s] && mark.y == y) continue;
        const auto name = PipName(row, s);
        if(!Vrv185IFaceSetPosition(name, x[s], y)) {
            Once(9, "a rung control refused its position");
            HideRow(row, mark);
            return false;
        }
        if(!pip.shown) IFace_Activate(name);
        pip = {true, x[s]};
    }
    mark.y = y;
    return true;
}
// Called once per mission: the new mission rebuilds IFace, so its controls
// must be made and positioned again even though the files still exist.
inline void Begin() {
    ready = active = false;
    notes = 0;
    // A new mission may load a different ODF set; classify weapons afresh.
    MortarCache().clear();
    for(auto& mark : marks) mark = Mark();
#ifdef VRV_TEST_HOOKS
    activeTurns = renderedFrames = 0;
#endif
}

inline void Turn() {
    const Handle h = GetPlayerHandle();
    if(!h || GetCurWorld() != 0 || !HasSelectedMortar(h)) {
        Once(1, "no mortar in the selected weapon slot");
#ifdef VRV_TEST_HOOKS
        static double lastWhy = 0.0;
        const double nowWhy = GetTime();
        if(nowWhy - lastWhy > 3.0) {
            lastWhy = nowWhy;
            char slots[160] = "";
            size_t used = 0;
            if(h) for(int i = 0; i < 5; ++i) {
                char weapon[64] = "";
                if(!GetObjInfo(h, static_cast<ObjectInfoType>(Get_Weapon0Config + i), weapon) || !weapon[0]) continue;
                const size_t room = sizeof(slots) - used;
                if(room < 32) break;
                used += static_cast<size_t>(snprintf(slots + used, room, " %d:%s", i, weapon));
            }
            VrvLog("Mortar ladder: hidden player %d world %d person %d mask %ld slots:%s",
                static_cast<int>(h), GetCurWorld(), h && IsPerson(h) ? 1 : 0,
                h ? static_cast<long>(GetWeaponMask(h)) : -1L, slots);
        }
#endif
        if(active) Hide();
        active = false;
        return;
    }
    if(!ready) {
        float scale = HudScale();
        if(!(scale > 0.0f) || !std::isfinite(scale)) scale = 1.0f;
        if(!Deploy(scale, ready)) {
            Once(2, "the runtime controls were not deployed");
            return;
        }
    }
    active = true;
#ifdef VRV_TEST_HOOKS
    ++activeTurns;
#endif
}

inline void End() {
    active = false;
#ifdef VRV_TEST_HOOKS
    if(renderedFrames) VrvLog("Mortar ladder: %u rendered frames across %u mission turns", renderedFrames, activeTurns);
#endif
}

inline void Draw() {
    if(!active || GetCurWorld() != 0) return;
    float reticleX = 0, reticleY = 0;
    if(!Vrv185GetReticleScreenPosition(reticleX, reticleY) ||
       !std::isfinite(reticleX) || !std::isfinite(reticleY)) {
        Once(3, "the reticle screen position is unavailable");
        Hide(); return;
    }
    marker::Point front{}, position{};
    auto* camera = thirdperson::ViewCamera();
    if(!Camera(camera, front, position)) {
        Once(4, "the view camera is unreadable");
        Hide(); return;
    }
    const float flatLength = std::sqrt(front.x * front.x + front.z * front.z);
    if(!(flatLength > 0.001f)) {
        Hide(); return;
    }
    int left = 0, top = 0, rightPx = 0, bottom = 0;
    if(!Vrv185GetHudViewport(left, top, rightPx, bottom) || rightPx <= left || bottom <= top) {
        Once(6, "the HUD viewport is unavailable");
        Hide(); return;
    }
    const int widthPx = (std::max)(1, static_cast<int>(std::lround(kMarkWidthPx)));
    const int heightPx = (std::max)(1, static_cast<int>(std::lround(kMarkHeightPx)));
    const int railPx = (std::max)(widthPx / 2 + 1,
        static_cast<int>(std::lround(kRailOffsetPerHeight * (bottom - top))));
    int x[2] = {
        static_cast<int>(std::lround(reticleX - railPx - widthPx * 0.5f)),
        static_cast<int>(std::lround(reticleX + railPx - widthPx * 0.5f))};
    for(auto& col : x) col = (std::min)((std::max)(col, left), rightPx - widthPx);
    int shown = 0;
    char detail[512] = "";
    for(int i = 0; i < kRows; ++i) {
        const int degrees = RowPitchDegrees(i);
        const float angle = degrees * 0.01745329252f;
        const float distance = std::cos(angle) * kFarAim / flatLength;
        const marker::Point aim{
            position.x + front.x * distance,
            position.y + std::sin(angle) * kFarAim,
            position.z + front.z * distance};
        marker::Point pixel{};
        if(!thirdperson::ProjectWith(camera, aim, pixel)) {
            HideRow(i, marks[i]);
            continue;
        }
        const int y = static_cast<int>(std::lround(pixel.y - heightPx * 0.5f));
        const int horizonX[2] = {x[0], x[1] - widthPx};
        if(!PlaceRow(i, i == kHorizonRow ? horizonX : x, y, top, bottom, heightPx)) continue;
        ++shown;
        if(!(notes & (1u << 10))) {
            const size_t used = std::strlen(detail);
            if(used < sizeof(detail) - 32)
                snprintf(detail + used, sizeof(detail) - used, " %ddeg/y%d", degrees, y);
        }
    }
    constexpr unsigned sum = 1u << 10;
    if(!(notes & sum)) {
        notes |= sum;
        VrvLog("Mortar ladder: %d horizon-relative rungs (reticle %.0f %.0f):%s", shown, reticleX, reticleY, detail);
    }
#ifdef VRV_TEST_HOOKS
    if(shown) ++renderedFrames;
#endif
}

} }
