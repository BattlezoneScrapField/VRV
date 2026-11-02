#pragma once

namespace vrv { namespace satrts {

enum ViewPreset : int { VIEW_GAME = 0, VIEW_TOP = 1, VIEW_OBLIQUE = 2, VIEW_CUSTOM = 3 };
enum ViewCommand : int { VIEW_EDIT_NONE, VIEW_APPLY_PRESET, VIEW_EDIT_PITCH, VIEW_EDIT_YAW,
    VIEW_EDIT_HEIGHT, VIEW_EDIT_FOV, VIEW_EDIT_ZOOM, VIEW_EDIT_LIMITS };

// Shared by camera input and both settings surfaces. Native camera setters
// accept float bounds; these finite UI limits keep projection and poses valid.
struct ViewSettings {
    int smoothOn = 1;
    int viewPreset = VIEW_GAME;
    int pitchDeg = 45, yawDeg = 0;
    int heightM = 400, baseFovDeg = 60, zoomPct = 100;
    int orbitSpeedPct = 100, angleSmoothPct = 80;
    int minHeightM = 50, maxHeightM = 800;
    int minZoomPct = 50, maxZoomPct = 400;
};

struct ViewField { const char *key; int ViewSettings::*member; };
static const ViewField kViewFields[] = {
    {"sat.smoothon", &ViewSettings::smoothOn}, {"sat.view", &ViewSettings::viewPreset},
    {"sat.pitch", &ViewSettings::pitchDeg}, {"sat.yaw", &ViewSettings::yawDeg},
    {"sat.height", &ViewSettings::heightM}, {"sat.fov", &ViewSettings::baseFovDeg},
    {"sat.zoom", &ViewSettings::zoomPct}, {"sat.orbitspd", &ViewSettings::orbitSpeedPct},
    {"sat.anglesmooth", &ViewSettings::angleSmoothPct},
    {"sat.minheight", &ViewSettings::minHeightM}, {"sat.maxheight", &ViewSettings::maxHeightM},
    {"sat.minzoom", &ViewSettings::minZoomPct}, {"sat.maxzoom", &ViewSettings::maxZoomPct}
};

inline ViewSettings NormalizeView(ViewSettings s, bool *changed = nullptr) {
    const auto bound = [changed](int value, int low, int high) {
        const int result = value < low ? low : value > high ? high : value;
        if (changed && result != value) *changed = true;
        return result;
    };
    s.smoothOn = bound(s.smoothOn, 0, 1);
    s.viewPreset = bound(s.viewPreset, VIEW_GAME, VIEW_CUSTOM);
    s.pitchDeg = bound(s.pitchDeg, 0, 90);
    s.yawDeg = bound(s.yawDeg, -180, 180);
    s.baseFovDeg = bound(s.baseFovDeg, 20, 120);
    s.orbitSpeedPct = bound(s.orbitSpeedPct, 25, 300);
    s.angleSmoothPct = bound(s.angleSmoothPct, 0, 200);
    s.minHeightM = bound(s.minHeightM, 50, 4096);
    s.maxHeightM = bound(s.maxHeightM, s.minHeightM, 4096);
    s.heightM = bound(s.heightM, s.minHeightM, s.maxHeightM);
    // Base FOV / zoom must stay within 10..140 degrees, including wheel zoom.
    const int safeMinZoom = (s.baseFovDeg * 100 + 139) / 140;
    const int zoomCap = s.baseFovDeg * 10 < 400 ? s.baseFovDeg * 10 : 400;
    s.minZoomPct = bound(s.minZoomPct, safeMinZoom > 25 ? safeMinZoom : 25, zoomCap);
    s.maxZoomPct = bound(s.maxZoomPct, s.minZoomPct, zoomCap);
    s.zoomPct = bound(s.zoomPct, s.minZoomPct, s.maxZoomPct);
    return s;
}

inline ViewSettings WithViewPreset(ViewSettings s, int preset) {
    s.viewPreset = preset;
    if (preset == VIEW_TOP || preset == VIEW_OBLIQUE) {
        s.pitchDeg = preset == VIEW_TOP ? 90 : 45;
        s.yawDeg = preset == VIEW_TOP ? 0 : 45;
        s.heightM = 400; s.baseFovDeg = 60; s.zoomPct = 100;
        s.minHeightM = 50; s.maxHeightM = 800;
        s.minZoomPct = 50; s.maxZoomPct = 400;
    }
    return NormalizeView(s);
}

} }
