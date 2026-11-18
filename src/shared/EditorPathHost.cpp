// ============================================================================
// VRV 3D PATH EDITOR HOST: Native 3D Overlay Rendering & Editor Controls
// ============================================================================

#include "EditorPath.h"
#include "EditorPathHost.h"
#include "EngineApi.h"
#include "EngineCommandMarker.h"
#include "VrvLog.h"
#include "ScriptUtils.h"

#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

namespace vrv { namespace editorpath {

namespace {

constexpr DWORD kRvaRegister3DOverlay   = 0x14f032;
constexpr DWORD kRvaUnregister3DOverlay = 0x14f047;
constexpr DWORD kRvaCurWorld            = 0x45d730;
constexpr DWORD kRvaViewModeTable       = 0xa87b730; // uint32[world], 8 == SCHEMATIC (Shift+F9)
constexpr unsigned char kReg3DSig[4]    = { 0x8b, 0xc1, 0x8b, 0x0d };

struct HostState {
    unsigned char* image = nullptr;
    bool overlayRegistered = false;
    bool editing = false;
    std::string activePath;
    std::string pendingDelete;
    int activePoint = 0; // 0-based
    int activePreset = 0;
    int listMode = 0, listPage = 0;
    std::vector<std::string> listNames;
    UndoHistory history;
    PathState lastSeen, strokeBefore;
    bool haveSnapshot = false, nativeStroke = false;
    bool undoHeld = false;
    std::chrono::steady_clock::time_point lastUpdate{};
};

HostState s_Host;

void ShowHelp(const PathPreset* preset) {
    const char* text = preset ? preset->helpEn : "Enter a path name, then add points at the camera aim. Save the map from the editor top bar.";
    IFace_SetString("vrv.editor.path.help_title", preset ? preset->labelEn : "Custom path");
    IFace_SetString("vrv.editor.path.help_desc", text);
    const auto lines = GuideLines(text);
    for (int i = 0; i < 8; ++i) {
        char var[64] = {}; snprintf(var, sizeof(var), "vrv.editor.path.help_line%d", i);
        IFace_SetString(var, lines[i].c_str());
    }
}

bool GetCameraAim(float& aimX, float& aimZ) {
    Vector pos(0.0f, 0.0f, 0.0f), dir(0.0f, 0.0f, 1.0f);
    GetCameraPosition(pos, dir);
    return GroundAim(pos.x, pos.y, pos.z, dir.x, dir.y, dir.z,
        [](float x, float z) { return TerrainFindFloor(x, z); }, aimX, aimZ);
}

// AiPath belongs to the engine; validate its span before reading it.
unsigned char* ReadPath(const char* name) {
    auto* path = Path(name);
    if (!vrv::messages::Readable(path, 24)) return nullptr;
    const int count = *reinterpret_cast<const int*>(path + 8);
    const auto* coords = *reinterpret_cast<const float* const*>(path + 12);
    if (count < 0 || count > 65535 || (count && !vrv::messages::Readable(coords, count * 2 * sizeof(float)))) return nullptr;
    return path;
}

void SyncSelection() {
    char name[128] = {};
    IFace_GetString("vrv.editor.path.active", name, sizeof(name));
    const bool changed = s_Host.activePath != name;
    if (changed) {
        s_Host.activePath = name;
        s_Host.activePoint = 0;
    }
    const auto* path = ReadPath(name);
    const int count = path ? *reinterpret_cast<const int*>(path + 8) : 0;
    s_Host.activePoint = (std::max)(0, (std::min)(s_Host.activePoint, count - 1));
    if (changed) {
        ShowHelp(FindPreset(name));
    }
}

std::vector<PathEntry> ReadAllPaths() {
    std::vector<PathEntry> list;
    int count = 0;
    char** names = nullptr;
    GetAiPaths(count, names);
    if (count <= 0 || !names) return list;
    for (int i = 0; i < count; ++i) {
        if (!names[i] || !*names[i]) continue;
        auto* p = ReadPath(names[i]);
        if (!p) continue;
        const int ptCount = *reinterpret_cast<const int*>(p + 8);
        const int pType   = *reinterpret_cast<const int*>(p + 16);
        list.push_back({ names[i], ptCount, pType });
    }
    return list;
}

PathState CapturePaths() {
    PathState state;
    for (const auto& entry : ReadAllPaths()) {
        const auto* path = ReadPath(entry.name.c_str());
        if (!path) continue;
        const auto* coords = *reinterpret_cast<const float* const*>(path + 12);
        SavedPath saved; saved.name = entry.name; saved.type = entry.pathType;
        if (entry.pointCount) saved.points.assign(coords, coords + entry.pointCount * 2);
        state.push_back(std::move(saved));
    }
    std::sort(state.begin(), state.end(), [](const SavedPath& a, const SavedPath& b) { return _stricmp(a.name.c_str(), b.name.c_str()) < 0; });
    return state;
}

bool RestorePaths(const PathState& state) {
    for (const auto& saved : state) {
        for (float value : saved.points) if (!std::isfinite(value)) return false;
        if (!Path(saved.name.c_str()) && !Vrv185CreatePath(saved.name.c_str(), saved.points.empty() ? 0 : saved.points[0], saved.points.empty() ? 0 : saved.points[1])) return false;
        auto* p = ReadPath(saved.name.c_str());
        if (!p) return false;
        const int target = static_cast<int>(saved.points.size() / 2);
        if (!Vrv185ResizePath(saved.name.c_str(), target)) return false;
        for (int i = 0; i < target; ++i)
            if (!Vrv185SetPathPoint(saved.name.c_str(), i, saved.points[2 * i], saved.points[2 * i + 1])) return false;
        SetPathType(saved.name.c_str(), static_cast<PathType>(saved.type));
    }
    for (const auto& entry : ReadAllPaths()) {
        if (std::none_of(state.begin(), state.end(), [&](const SavedPath& p) { return _stricmp(entry.name.c_str(), p.name.c_str()) == 0; }) &&
            !Vrv185DeletePath(entry.name.c_str())) return false;
    }
    return true;
}

void SyncPathList() {
    constexpr int rows = 12;
    std::vector<std::string> names;
    if (s_Host.listMode == 1) {
        for (const auto& preset : kPRESETS) names.push_back(preset.name);
    } else {
        for (const auto& entry : ReadAllPaths()) names.push_back(entry.name);
        std::sort(names.begin(), names.end(), [](const std::string& a, const std::string& b) { return _stricmp(a.c_str(), b.c_str()) < 0; });
    }
    const int pages = (std::max)(1, (static_cast<int>(names.size()) + rows - 1) / rows);
    s_Host.listPage = (std::max)(0, (std::min)(s_Host.listPage, pages - 1));
    s_Host.listNames.clear();
    for (int i = 0; i < rows; ++i) {
        const int index = s_Host.listPage * rows + i;
        const std::string name = index < static_cast<int>(names.size()) ? names[index] : "";
        s_Host.listNames.push_back(name);
        char var[64] = {}; snprintf(var, sizeof(var), "vrv.editor.path.row%d", i);
        IFace_SetString(var, name.c_str());
    }
    char page[100] = {};
    snprintf(page, sizeof(page), "%s: %d | Page %d/%d", s_Host.listMode ? "Presets" : "Map paths", static_cast<int>(names.size()), s_Host.listPage + 1, pages);
    IFace_SetString("vrv.editor.path.list_page", page);
}

// ----------------------------------------------------------------------------
// 3D Overlay Rendering Callback
// ----------------------------------------------------------------------------

void __cdecl RenderPathOverlays() {
    if (!s_Host.editing) return;
    const int page = IFace_GetInteger("editor.page");
    // Only render when in editor and path tab (6) or explicit visualizer
    if (page != 6 && !IFace_IsActive("EditPath") && !IFace_IsActive("VrvPathChecklist")) {
        return;
    }
    if (!vrv::marker::markerImage || !vrv::marker::backend.findSprite) return;

    const int spriteCount = *reinterpret_cast<const int*>(vrv::marker::markerImage + 0xa8b2ecc);
    if (spriteCount <= 0 || spriteCount > 1024) return;
    if (vrv::marker::whiteSprite < 0) {
        vrv::marker::whiteSprite = reinterpret_cast<int(__fastcall*)(const char*)>(
            vrv::marker::backend.findSprite)("square.1");
    }
    if (vrv::marker::whiteSprite < 0 || vrv::marker::whiteSprite >= spriteCount) return;
    const auto* sprite = vrv::marker::markerImage + 0xa8b5ed0 + vrv::marker::whiteSprite * 48;
    if (!vrv::messages::Readable(sprite, 48)) return;

    const float u = (*reinterpret_cast<const float*>(sprite + 4) + *reinterpret_cast<const float*>(sprite + 20)) * 0.5f;
    const float v = (*reinterpret_cast<const float*>(sprite + 12) + *reinterpret_cast<const float*>(sprite + 28)) * 0.5f;
    if (!std::isfinite(u) || !std::isfinite(v)) return;
    const int texture    = *reinterpret_cast<const int*>(sprite);
    const unsigned flags = *reinterpret_cast<const unsigned*>(sprite + 44);

    Vector camPos(0.0f, 0.0f, 0.0f), camDir(0.0f, 0.0f, 1.0f);
    GetCameraPosition(camPos, camDir);
    float aimX = camPos.x, aimZ = camPos.z;
    const bool hasAim = GetCameraAim(aimX, aimZ);

    DynamicMesh<280, 420> mesh;
    const auto flushMesh = [&]() {
        if (mesh.vertexCount > 0) {
            vrv::marker::Mesh native;
            native.vertexCount = mesh.vertexCount;
            native.indexCount = mesh.indexCount;
            for (int i = 0; i < mesh.vertexCount; ++i) {
                const auto& a = mesh.vertices[i];
                native.vertices[i] = {a.x, a.y, a.z, a.r, a.g, a.b, a.a, a.u, a.v};
            }
            std::copy_n(mesh.indices.begin(), mesh.indexCount, native.indices.begin());
            vrv::marker::Submit(native, texture, flags);
            mesh.Clear();
        }
    };

    // 1. Draw Aim Placement Target Ring / Diamond
    float aimRgba[4] = { 0.2f, 1.0f, 0.6f, 0.75f };
    if (hasAim) BuildDiamondMarker(aimX, aimZ, 1.4f, aimRgba, u, v, TerrainFindFloor, mesh);
    flushMesh();

    // 2. Render edge_path Boundary Wall
    auto* edgePath = ReadPath("edge_path");
    if (edgePath) {
        const int edgePts = *reinterpret_cast<const int*>(edgePath + 8);
        const float* coords = *reinterpret_cast<const float**>(edgePath + 12);
        if (edgePts >= 3 && coords) {
            const float wallBottomRgba[4] = { 0.10f, 0.85f, 1.00f, 0.82f }; // Cyan base
            const float wallTopRgba[4]    = { 0.10f, 0.85f, 1.00f, 0.00f }; // Fading upwards
            const float borderRgba[4]     = { 0.25f, 1.00f, 1.00f, 0.90f }; // Ground glow

            const int segments = *reinterpret_cast<const int*>(edgePath + 16) == 2 ? edgePts : edgePts - 1;
            for (int i = 0; i < segments; ++i) {
                const int next = (i + 1) % edgePts;
                const float x0 = coords[2 * i],     z0 = coords[2 * i + 1];
                const float x1 = coords[2 * next],  z1 = coords[2 * next + 1];
                const float dx = x1 - x0, dz = z1 - z0;
                const float len = std::sqrt(dx * dx + dz * dz);
                if (!std::isfinite(len) || len < 0.5f || len > 10000.0f) continue;

                // Subdivide segment to follow terrain hills smoothly
                const int segs = len > 64.0f ? static_cast<int>(len / 16.0f) + 1 : 4;
                for (int s = 0; s < segs; ++s) {
                    const float t0 = static_cast<float>(s) / static_cast<float>(segs);
                    const float t1 = static_cast<float>(s + 1) / static_cast<float>(segs);
                    const float sx0 = x0 + dx * t0, sz0 = z0 + dz * t0;
                    const float sx1 = x0 + dx * t1, sz1 = z0 + dz * t1;

                    if (!mesh.CanFit(4, 12)) flushMesh();
                    BuildBoundaryWallSegment(sx0, sz0, sx1, sz1, 35.0f, wallBottomRgba, wallTopRgba, u, v, TerrainFindFloor, mesh);

                    // Ground perimeter strip
                    const float nx = (dz / len) * 0.45f, nz = (-dx / len) * 0.45f;
                    if (!mesh.CanFit(4, 6)) flushMesh();
                    BuildTerrainQuad(sx0 - nx, sz0 - nz, sx0 + nx, sz0 + nz,
                                     sx1 + nx, sz1 + nz, sx1 - nx, sz1 - nz,
                                     borderRgba, u, v, TerrainFindFloor, mesh);
                }

                // Boundary corner pylon
                if (!mesh.CanFit(8, 24)) flushMesh();
                BuildBeaconPillar(x0, z0, 1.2f, 20.0f, wallBottomRgba, wallTopRgba, u, v, TerrainFindFloor, mesh);
            }
            flushMesh();
        }
    }

    // 3. Render All Map Paths
    const auto paths = ReadAllPaths();
    for (const auto& entry : paths) {
        auto* p = ReadPath(entry.name.c_str());
        if (!p) continue;
        const int ptCount = *reinterpret_cast<const int*>(p + 8);
        const float* coords = *reinterpret_cast<const float**>(p + 12);
        const int pType = *reinterpret_cast<const int*>(p + 16);
        if (ptCount <= 0 || !coords) continue;

        const bool isActive = (_stricmp(entry.name.c_str(), s_Host.activePath.c_str()) == 0);
        float pathRgba[4] = {};
        GetPathColor(entry.name.c_str(), pathRgba);
        if (isActive) {
            pathRgba[3] = 1.0f; // Highlight active path
        } else {
            pathRgba[3] *= 0.72f;
        }

        // Draw connecting terrain ribbon for multi-point paths
        if (ptCount >= 2) {
            float lineRgba[4] = { pathRgba[0], pathRgba[1], pathRgba[2], pathRgba[3] * 0.85f };
            const float ribbonWidth = isActive ? 0.75f : 0.45f;
            const int segLimit = (pType == 2) ? ptCount : ptCount - 1;

            for (int i = 0; i < segLimit; ++i) {
                const int next = (i + 1) % ptCount;
                const float x0 = coords[2 * i],     z0 = coords[2 * i + 1];
                const float x1 = coords[2 * next],  z1 = coords[2 * next + 1];
                const float dx = x1 - x0, dz = z1 - z0;
                const float len = std::sqrt(dx * dx + dz * dz);
                if (!std::isfinite(len) || len < 0.5f || len > 10000.0f) continue;

                const float nx = (dz / len) * ribbonWidth;
                const float nz = (-dx / len) * ribbonWidth;
                const int segs = len > 48.0f ? static_cast<int>(len / 12.0f) + 1 : 2;

                for (int s = 0; s < segs; ++s) {
                    const float t0 = static_cast<float>(s) / static_cast<float>(segs);
                    const float t1 = static_cast<float>(s + 1) / static_cast<float>(segs);
                    const float sx0 = x0 + dx * t0, sz0 = z0 + dz * t0;
                    const float sx1 = x0 + dx * t1, sz1 = z0 + dz * t1;

                    if (!mesh.CanFit(4, 6)) flushMesh();
                    BuildTerrainQuad(sx0 - nx, sz0 - nz, sx0 + nx, sz0 + nz,
                                     sx1 + nx, sz1 + nz, sx1 - nx, sz1 - nz,
                                     lineRgba, u, v, TerrainFindFloor, mesh);
                }
            }
            flushMesh();
        }

        // Draw Waypoint Markers
        for (int i = 0; i < ptCount; ++i) {
            const float px = coords[2 * i];
            const float pz = coords[2 * i + 1];
            const float py = TerrainFindFloor(px, pz);
            if (!std::isfinite(px) || !std::isfinite(pz) || !std::isfinite(py)) continue;

            const bool isSelectedPoint = (isActive && i == s_Host.activePoint);
            const float r = isSelectedPoint ? 3.0f : (ptCount == 1 ? 2.6f : 1.6f);

            // Ground Diamond Marker
            if (!mesh.CanFit(4, 6)) flushMesh();
            BuildDiamondMarker(px, pz, r, pathRgba, u, v, TerrainFindFloor, mesh);

            if (isSelectedPoint) {
                // Secondary pulsing inner diamond for selected point
                float selRgba[4] = { 1.0f, 1.0f, 1.0f, 0.95f };
                if (!mesh.CanFit(4, 6)) flushMesh();
                BuildDiamondMarker(px, pz, r * 0.5f, selRgba, u, v, TerrainFindFloor, mesh);
            }

            // Beacon pillar for single-point bases (Player_1, Enemy_11, Hold, Stage)
            if (ptCount == 1) {
                float topRgba[4] = { pathRgba[0], pathRgba[1], pathRgba[2], 0.0f };
                if (!mesh.CanFit(8, 24)) flushMesh();
                BuildBeaconPillar(px, pz, 0.8f, 14.0f, pathRgba, topRgba, u, v, TerrainFindFloor, mesh);
            }

            // Match the panel's one-based waypoint index.
            if (ptCount > 1 && i < 9) {
                float digitRgba[4] = { 1.0f, 1.0f, 1.0f, 0.92f };
                if (!mesh.CanFit(140, 210)) flushMesh();
                BuildFloatingDigit(i + 1, px, py, pz, camPos.x, camPos.z, 0.8f, digitRgba, u, v, mesh);
            }
        }
        flushMesh();
    }
}

// ----------------------------------------------------------------------------
// VarSys and Action Processing
// ----------------------------------------------------------------------------

void ExecuteActionImpl(int act) {
    SyncSelection();
    float aimX = 0.0f, aimZ = 0.0f;
    const bool hasAim = GetCameraAim(aimX, aimZ);
    if ((act == 2 || act == 4) && !hasAim) {
        IFace_SetString("vrv.editor.path.status", "Aim at terrain first.");
        return;
    }
    IFace_SetString("vrv.editor.path.status", "Save map from top bar.");
    Vector camPos(0.0f, 0.0f, 0.0f), camDir(0.0f, 0.0f, 1.0f);
    GetCameraPosition(camPos, camDir);

    char activeBuf[128] = {};
    IFace_GetString("vrv.editor.path.active", activeBuf, sizeof(activeBuf));
    if (!*activeBuf && act != 1 && act != 6 && act != 11 && act != 12 && act != 13 && act != 14 && act < 17) return;
    s_Host.activePath = activeBuf;

    switch (act) {
    case 14: // Guide only; never changes map or selection.
    case 1: { // Select preset; Add Point creates it explicitly.
        const int idx = IFace_GetInteger("vrv.editor.path.preset");
        if (idx >= 0 && idx < kPRESET_COUNT) {
            if (act == 1) {
                s_Host.activePreset = idx;
                s_Host.activePath = kPRESETS[idx].name;
                s_Host.activePoint = 0;
                IFace_SetString("vrv.editor.path.active", kPRESETS[idx].name);
            }
            ShowHelp(&kPRESETS[idx]);
        }
        break;
    }
    case 2: { // Add Point at Camera Ground Aim
        if (!Path(s_Host.activePath.c_str())) {
            if (Vrv185CreatePath(s_Host.activePath.c_str(), aimX, aimZ)) {
                s_Host.activePoint = 0;
                const auto* preset = FindPreset(s_Host.activePath.c_str());
                if (preset) SetPathType(s_Host.activePath.c_str(), static_cast<PathType>(preset->defaultType));
            } else IFace_SetString("vrv.editor.path.status", "Could not create path.");
        } else {
            const int newSize = Vrv185AddPathPoint(s_Host.activePath.c_str(), aimX, aimZ);
            if (newSize > 0) s_Host.activePoint = newSize - 1;
            else IFace_SetString("vrv.editor.path.status", "Could not add point.");
        }
        break;
    }
    case 3: { // Add Point at Camera / Player Position
        if (!Path(s_Host.activePath.c_str())) {
            if (Vrv185CreatePath(s_Host.activePath.c_str(), camPos.x, camPos.z)) {
                s_Host.activePoint = 0;
                const auto* preset = FindPreset(s_Host.activePath.c_str());
                if (preset) SetPathType(s_Host.activePath.c_str(), static_cast<PathType>(preset->defaultType));
            }
        } else {
            const int newSize = Vrv185AddPathPoint(s_Host.activePath.c_str(), camPos.x, camPos.z);
            if (newSize > 0) s_Host.activePoint = newSize - 1;
        }
        break;
    }
    case 4: { // Move Selected Point to Aim
        if (Path(s_Host.activePath.c_str())) {
            if (!Vrv185SetPathPoint(s_Host.activePath.c_str(), s_Host.activePoint, aimX, aimZ))
                IFace_SetString("vrv.editor.path.status", "Could not move point.");
        } else IFace_SetString("vrv.editor.path.status", "Select an existing path.");
        break;
    }
    case 5: { // Delete Selected Point
        if (Path(s_Host.activePath.c_str())) {
            auto* p = ReadPath(s_Host.activePath.c_str());
            const int count = *reinterpret_cast<const int*>(p + 8);
            if (count > 1) {
                Vrv185RemovePathPoint(s_Host.activePath.c_str(), s_Host.activePoint);
                if (s_Host.activePoint >= count - 1) s_Host.activePoint = count - 2;
            } else {
                Vrv185DeletePath(s_Host.activePath.c_str());
                s_Host.activePoint = 0;
            }
        }
        break;
    }
    case 6: { // Confirm the path captured when the confirmation opened.
        if (!s_Host.pendingDelete.empty() && Vrv185DeletePath(s_Host.pendingDelete.c_str())) {
            s_Host.activePoint = 0;
        }
        s_Host.pendingDelete.clear();
        IFace_Deactivate("|VrvPathDelete");
        break;
    }
    case 15:
        s_Host.pendingDelete = s_Host.activePath;
        IFace_SetString("vrv.editor.path.delete_name", s_Host.pendingDelete.c_str());
        IFace_Activate("|VrvPathDelete");
        break;
    case 7: { // Select Previous Point
        if (s_Host.activePoint > 0) --s_Host.activePoint;
        break;
    }
    case 8: { // Select Next Point
        auto* p = ReadPath(s_Host.activePath.c_str());
        if (p) {
            const int count = *reinterpret_cast<const int*>(p + 8);
            if (s_Host.activePoint < count - 1) ++s_Host.activePoint;
        }
        break;
    }
    case 9: { // Cycle OneWay / RoundTrip / Loop
        auto* p = ReadPath(s_Host.activePath.c_str());
        if (p) {
            const int curType = *reinterpret_cast<const int*>(p + 16);
            const int newType = curType >= 0 && curType < 2 ? curType + 1 : 0;
            SetPathType(s_Host.activePath.c_str(), static_cast<PathType>(newType));
        }
        break;
    }
    case 10: { // Jump Camera to Selected Waypoint
        auto* p = ReadPath(s_Host.activePath.c_str());
        if (p) {
            const int count = *reinterpret_cast<const int*>(p + 8);
            const float* coords = *reinterpret_cast<const float**>(p + 12);
            if (s_Host.activePoint >= 0 && s_Host.activePoint < count && coords) {
                const float px = coords[2 * s_Host.activePoint];
                const float pz = coords[2 * s_Host.activePoint + 1];
                const float py = TerrainFindFloor(px, pz) + 35.0f;
                if (std::isfinite(px) && std::isfinite(py) && std::isfinite(pz))
                    SetCameraPosition(Vector(px, py, pz - 40.0f), Vector(0.0f, -0.6f, 0.8f));
            }
        }
        break;
    }
    case 11: { // Auto-Setup 1v1 Map Paths
        const float minX = Vrv185GetTerrainMinX(), maxX = Vrv185GetTerrainMaxX();
        const float minZ = Vrv185GetTerrainMinZ(), maxZ = Vrv185GetTerrainMaxZ();
        if (!std::isfinite(minX) || !std::isfinite(maxX) || !std::isfinite(minZ) || !std::isfinite(maxZ) ||
            minX >= maxX || minZ >= maxZ) return;
        const float cx = (minX + maxX) * 0.5f, cz = (minZ + maxZ) * 0.5f;
        const float spanX = (maxX - minX) * 0.40f;
        const float spanZ = (maxZ - minZ) * 0.40f;

        // Player 1 Base
        if (!Path("Player_1")) Vrv185CreatePath("Player_1", cx - spanX * 0.6f, cz - spanZ * 0.6f);
        // Enemy 11 Base
        if (!Path("Enemy_11")) Vrv185CreatePath("Enemy_11", cx + spanX * 0.6f, cz + spanZ * 0.6f);

        // Edge Path Perimeter (Closed Loop)
        if (!Path("edge_path")) {
            Vrv185CreatePath("edge_path", cx - spanX, cz - spanZ);
            Vrv185AddPathPoint("edge_path", cx - spanX, cz + spanZ);
            Vrv185AddPathPoint("edge_path", cx + spanX, cz + spanZ);
            Vrv185AddPathPoint("edge_path", cx + spanX, cz - spanZ);
            SetPathType("edge_path", static_cast<PathType>(2)); // Loop
        }

        // Attack routes
        if (!Path("attack1")) {
            Vrv185CreatePath("attack1", cx + spanX * 0.5f, cz + spanZ * 0.5f);
            Vrv185AddPathPoint("attack1", cx, cz);
            Vrv185AddPathPoint("attack1", cx - spanX * 0.5f, cz - spanZ * 0.5f);
        }
        if (!Path("attack2")) {
            Vrv185CreatePath("attack2", cx + spanX * 0.5f, cz + spanZ * 0.3f);
            Vrv185AddPathPoint("attack2", cx - spanX * 0.2f, cz + spanZ * 0.4f);
            Vrv185AddPathPoint("attack2", cx - spanX * 0.5f, cz - spanZ * 0.4f);
        }
        if (!Path("attack3")) {
            Vrv185CreatePath("attack3", cx + spanX * 0.3f, cz + spanZ * 0.5f);
            Vrv185AddPathPoint("attack3", cx + spanX * 0.4f, cz - spanZ * 0.2f);
            Vrv185AddPathPoint("attack3", cx - spanX * 0.4f, cz - spanZ * 0.5f);
        }

        // Patrol circuits
        if (!Path("11patrol1")) {
            Vrv185CreatePath("11patrol1", cx + spanX * 0.4f, cz + spanZ * 0.4f);
            Vrv185AddPathPoint("11patrol1", cx + spanX * 0.2f, cz + spanZ * 0.5f);
            Vrv185AddPathPoint("11patrol1", cx + spanX * 0.5f, cz + spanZ * 0.2f);
            SetPathType("11patrol1", static_cast<PathType>(2));
        }
        if (!Path("11patrol2")) {
            Vrv185CreatePath("11patrol2", cx, cz + spanZ * 0.2f);
            Vrv185AddPathPoint("11patrol2", cx + spanX * 0.2f, cz);
            Vrv185AddPathPoint("11patrol2", cx - spanX * 0.2f, cz);
            SetPathType("11patrol2", static_cast<PathType>(2));
        }

        // Minefield paths
        if (!Path("11mlay1")) {
            Vrv185CreatePath("11mlay1", cx + spanX * 0.3f, cz + spanZ * 0.2f);
            Vrv185AddPathPoint("11mlay1", cx + spanX * 0.3f, cz + spanZ * 0.4f);
        }
        if (!Path("11mlay2")) {
            Vrv185CreatePath("11mlay2", cx + spanX * 0.2f, cz + spanZ * 0.3f);
            Vrv185AddPathPoint("11mlay2", cx + spanX * 0.4f, cz + spanZ * 0.3f);
        }

        // Hold anchors
        if (!Path("hold1")) Vrv185CreatePath("hold1", cx + spanX * 0.55f, cz + spanZ * 0.45f);
        if (!Path("hold2")) Vrv185CreatePath("hold2", cx + spanX * 0.45f, cz + spanZ * 0.55f);
        if (!Path("hold3")) Vrv185CreatePath("hold3", cx + spanX * 0.65f, cz + spanZ * 0.55f);
        if (!Path("hold4")) Vrv185CreatePath("hold4", cx + spanX * 0.55f, cz + spanZ * 0.65f);

        s_Host.activePath = "Player_1";
        s_Host.activePoint = 0;
        IFace_SetString("vrv.editor.path.active", "Player_1");
        break;
    }
    case 12: { // Cycle Next Path
        const auto paths = ReadAllPaths();
        if (!paths.empty()) {
            int curIdx = -1;
            for (size_t i = 0; i < paths.size(); ++i) {
                if (_stricmp(paths[i].name.c_str(), s_Host.activePath.c_str()) == 0) {
                    curIdx = static_cast<int>(i);
                    break;
                }
            }
            const int nextIdx = (curIdx + 1) % static_cast<int>(paths.size());
            s_Host.activePath = paths[nextIdx].name;
            s_Host.activePoint = 0;
            IFace_SetString("vrv.editor.path.active", s_Host.activePath.c_str());
        }
        break;
    }
    case 13: { // Cycle Previous Path
        const auto paths = ReadAllPaths();
        if (!paths.empty()) {
            int curIdx = 0;
            for (size_t i = 0; i < paths.size(); ++i) {
                if (_stricmp(paths[i].name.c_str(), s_Host.activePath.c_str()) == 0) {
                    curIdx = static_cast<int>(i);
                    break;
                }
            }
            const int prevIdx = (curIdx - 1 + static_cast<int>(paths.size())) % static_cast<int>(paths.size());
            s_Host.activePath = paths[prevIdx].name;
            s_Host.activePoint = 0;
            IFace_SetString("vrv.editor.path.active", s_Host.activePath.c_str());
        }
        break;
    }
    case 17: { // Pick a displayed map path or preset, including custom names.
        const int row = IFace_GetInteger("vrv.editor.path.pick");
        if (row >= 0 && row < static_cast<int>(s_Host.listNames.size()) && !s_Host.listNames[row].empty()) {
            IFace_SetString("vrv.editor.path.active", s_Host.listNames[row].c_str());
            SyncSelection();
        }
        break;
    }
    case 18: if (s_Host.listPage > 0) --s_Host.listPage; break;
    case 19: ++s_Host.listPage; break;
    case 20: case 21:
        s_Host.listMode = act - 20; s_Host.listPage = 0;
        IFace_Deactivate("|VrvPathChecklist"); IFace_Activate("|VrvPathList");
        break;
    default:
        break;
    }
}

void ExecuteAction(int act) {
    const auto before = CapturePaths();
    VrvLog("EditorPath: action %d, page %d, history %u, stroke %d", act, IFace_GetInteger("editor.page"), static_cast<unsigned>(s_Host.history.Count()), s_Host.nativeStroke ? 1 : 0);
    if (act == 16) {
        const bool restored = s_Host.history.Undo([](const PathState& state) { return RestorePaths(state); });
        if (!restored && CapturePaths() != before) RestorePaths(before);
        IFace_SetString("vrv.editor.path.status", restored ? "Path edit undone." : (s_Host.history.Count() ? "Undo failed; history kept." : "No path edit to undo."));
        SyncSelection();
    } else {
        ExecuteActionImpl(act);
        if (CapturePaths() != before && !s_Host.history.Push(before))
            IFace_SetString("vrv.editor.path.status", "Edit exceeds undo capacity.");
    }
    s_Host.lastSeen = CapturePaths(); s_Host.haveSnapshot = true;
    for (const auto& saved : s_Host.lastSeen) if (saved.name == s_Host.activePath)
        VrvLog("EditorPath: selected %s, points %u, type %d", saved.name.c_str(), static_cast<unsigned>(saved.points.size()/2), saved.type);
    SyncPathList();
}

inline bool InSchematicView() {
    if (!s_Host.image) return false;
    if (!vrv::messages::Readable(s_Host.image + kRvaCurWorld, sizeof(int))) return false;
    const int curWorld = *reinterpret_cast<const int*>(s_Host.image + kRvaCurWorld);
    const int safeWorld = (curWorld >= 0 && curWorld < 4) ? curWorld : 0;
    if (!vrv::messages::Readable(s_Host.image + kRvaViewModeTable + safeWorld * 4, sizeof(std::uint32_t))) return false;
    return (*reinterpret_cast<const std::uint32_t*>(s_Host.image + kRvaViewModeTable + safeWorld * 4) == 8u);
}

} // namespace

void Update(bool editing) {
    if (!editing || !IFace_IsActive("VrvPathVars2")) {
        if (s_Host.editing) Shutdown();
        return;
    }
    s_Host.editing = true;
    const bool undoDown = (GetAsyncKeyState(VK_CONTROL) & 0x8000) != 0 && (GetAsyncKeyState('Z') & 0x8000) != 0;
    if (!undoDown) s_Host.undoHeld = false;
    if (!s_Host.image) s_Host.image = vrv::messages::VerifiedImage(GetModuleHandleW(nullptr));
    if (IFace_IsActive("EditPath") && IFace_GetInteger("editor.page") == 6)
        IFace_SetInteger("editor.page", 17);
    // Vars are owned by bzeditor_path.cfg. Reading them without that marker
    // aborts the engine; creating them twice can collide with the cfg.

    // Install 3D overlay callback if not yet registered
    if (!s_Host.overlayRegistered) {
        if (s_Host.image && vrv::messages::Readable(s_Host.image + kRvaRegister3DOverlay, 5) &&
            std::memcmp(s_Host.image + kRvaRegister3DOverlay, kReg3DSig, 4) == 0 &&
            vrv::messages::Readable(s_Host.image + kRvaUnregister3DOverlay, 5) &&
            std::memcmp(s_Host.image + kRvaUnregister3DOverlay, kReg3DSig, 4) == 0) {
            using RegOverlayFn = void (__fastcall*)(void (__cdecl*)());
            reinterpret_cast<RegOverlayFn>(s_Host.image + kRvaRegister3DOverlay)(&RenderPathOverlays);
            s_Host.overlayRegistered = true;
            VrvLog("EditorPath: 3D overlay registered successfully");
        }
    }

    // Observe native schematic edits too. A mouse drag is one undo transaction.
    const auto current = CapturePaths();
    const bool dragging = (GetAsyncKeyState(VK_LBUTTON) & 0x8000) != 0;
    if (s_Host.haveSnapshot && current != s_Host.lastSeen) {
        if (dragging) {
            if (!s_Host.nativeStroke) { s_Host.strokeBefore = s_Host.lastSeen; s_Host.nativeStroke = true; }
        } else if (!s_Host.nativeStroke) s_Host.history.Push(s_Host.lastSeen);
    }
    if (s_Host.nativeStroke && !dragging) {
        if (current != s_Host.strokeBefore) s_Host.history.Push(s_Host.strokeBefore);
        s_Host.strokeBefore.clear(); s_Host.nativeStroke = false;
    }
    s_Host.lastSeen = current; s_Host.haveSnapshot = true;
    SyncSelection();
    // Only this editor page owns its action variable. Discard stale presses
    // after switching tools so they cannot mutate a hidden path.
    int act = IFace_GetInteger("vrv.editor.path.action");
    if (act != 0) {
        IFace_SetInteger("vrv.editor.path.action", 0);
        // VarSys Bind repeats while Ctrl+Z is held. Mouse Undo presses stay
        // independent; only repeated actions from the physical chord are gated.
        if (act == 16 && undoDown) {
            if (s_Host.undoHeld) act = 0;
            s_Host.undoHeld = true;
        }
        const bool ownsPaths = InSchematicView() || IFace_IsActive("EditPath") || IFace_IsActive("VrvPathChecklist") || IFace_IsActive("VrvPathDelete") || IFace_IsActive("VrvPathList");
        // Bind() adds a handler to a chord, it does not replace one: the game's own
        // Ctrl+Z (editor.undo, bzgame_keys.cfg) still fires beside this action. Only
        // the Undo button, which no engine binding reaches, delegates here; a chord
        // press leaves its one undo to the game and cannot stack a second one.
        if (act == 16 && !ownsPaths && !undoDown) IFace_ConsoleCmd("editor.undo");
        else if (ownsPaths && act != 0) ExecuteAction(act);
        s_Host.lastUpdate = {};
    }
    if (!IFace_IsActive("EditPath")) {
        IFace_Deactivate("|VrvPathChecklist");
        IFace_Deactivate("|VrvPathDelete");
        IFace_Deactivate("|VrvPathList");
    }

    // Periodic state synchronization (~5 Hz)
    const auto now = std::chrono::steady_clock::now();
    if (std::chrono::duration_cast<std::chrono::milliseconds>(now - s_Host.lastUpdate).count() < 200) {
        return;
    }
    s_Host.lastUpdate = now;
    SyncPathList();

    // Synchronize active path info
    auto* p = ReadPath(s_Host.activePath.c_str());
    if (p) {
        const int ptCount = *reinterpret_cast<const int*>(p + 8);
        const int pType   = *reinterpret_cast<const int*>(p + 16);
        if (s_Host.activePoint >= ptCount) s_Host.activePoint = ptCount > 0 ? ptCount - 1 : 0;
        IFace_SetInteger("vrv.editor.path.count", ptCount);
        IFace_SetInteger("vrv.editor.path.point", s_Host.activePoint + 1);
        IFace_SetInteger("vrv.editor.path.type", pType);
    } else {
        IFace_SetInteger("vrv.editor.path.count", 0);
        IFace_SetInteger("vrv.editor.path.point", 0);
        IFace_SetInteger("vrv.editor.path.type", 0);
    }

    // Evaluate AI Readiness Checklist & Score
    const auto allPaths = ReadAllPaths();
    const auto check = EvaluateChecklist(allPaths);
    IFace_SetInteger("vrv.editor.path.score", check.score);

    char scoreBuf[64] = {};
    snprintf(scoreBuf, sizeof(scoreBuf), "Paths present: %d%%", check.score);
    IFace_SetString("vrv.editor.path.score_text", scoreBuf);

    IFace_SetString("vrv.editor.path.status_p1", check.hasPlayer1 ? "[OK] Player_1 spawn" : "[--] Player_1 spawn missing");
    IFace_SetString("vrv.editor.path.status_e11", check.hasEnemy11 ? "[OK] Enemy_11 spawn" : "[--] Enemy_11 spawn missing");
    IFace_SetString("vrv.editor.path.status_edge", check.hasEdgePath ? "[OK] edge_path: closed boundary" : "[--] edge_path: needs 3 points and Loop");

    char atkBuf[64] = {}, patBuf[64] = {}, mlayBuf[64] = {}, holdBuf[64] = {};
    snprintf(atkBuf, sizeof(atkBuf), "%s Attack: %d/3", check.attackCount >= 3 ? "[OK]" : "[..]", check.attackCount);
    snprintf(patBuf, sizeof(patBuf), "%s Patrol: %d (need 2)", check.patrolCount >= 2 ? "[OK]" : "[..]", check.patrolCount);
    snprintf(mlayBuf, sizeof(mlayBuf), "%s Minefields: %d (need 2)", check.mlayCount >= 2 ? "[OK]" : "[..]", check.mlayCount);
    snprintf(holdBuf, sizeof(holdBuf), "%s Defense: %d (need 2)", check.holdCount >= 2 ? "[OK]" : "[..]", check.holdCount);

    IFace_SetString("vrv.editor.path.status_attack", atkBuf);
    IFace_SetString("vrv.editor.path.status_patrol", patBuf);
    IFace_SetString("vrv.editor.path.status_mlay",   mlayBuf);
    IFace_SetString("vrv.editor.path.status_hold",   holdBuf);
}

void Shutdown() {
    s_Host.editing = false;
    if (s_Host.overlayRegistered && s_Host.image) {
        using UnregOverlayFn = void (__fastcall*)(void (__cdecl*)());
        reinterpret_cast<UnregOverlayFn>(s_Host.image + kRvaUnregister3DOverlay)(&RenderPathOverlays);
        s_Host.overlayRegistered = false;
        VrvLog("EditorPath: 3D overlay unregistered");
    }
    s_Host.image = nullptr;
    s_Host.activePath.clear();
    s_Host.pendingDelete.clear();
    s_Host.history.Clear(); s_Host.lastSeen.clear(); s_Host.strokeBefore.clear();
    s_Host.haveSnapshot = s_Host.nativeStroke = false;
    s_Host.undoHeld = false;
    s_Host.listNames.clear(); s_Host.listPage = 0;
    s_Host.activePoint = 0;
    s_Host.lastUpdate = {};
}

} } // namespace vrv::editorpath
