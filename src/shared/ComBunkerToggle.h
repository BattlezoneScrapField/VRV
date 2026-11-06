#pragma once
// ComBunkerToggle.h: Dedicated logic for Wave B (T-537, SRC-470:R002)
// Provides bare Key-4 Com Bunker enter / Satellite View exit toggling
// while preserving native squad 4, builder slot 4, Hold order, and AutoDeploy.
// Free of <windows.h> to keep all mission TUs clean.

#include <ScriptUtils.h>
#include <string.h>
#include <vector>

namespace vrv { namespace combunker {

// Evaluates whether an engine class label is a communication facility.
inline bool IsCommTerminalClass(const char *cls) {
    if (!cls) return false;
    return (_stricmp(cls, "CLASS_COMMBUNKER") == 0) ||
           (_stricmp(cls, "CLASS_COMMTOWER") == 0) ||
           (_stricmp(cls, "CLASS_COMMVEHICLE") == 0);
}

// Determines whether the local command panel currently owns slot 4:
// - builder item row in slot 4 (AutoBuild, constructor/armory/factory build menus)
// - active squad selection member row 4
// - Recycler AutoDeploy in slot 4
// - Hold order in slot 4
inline bool CommandPanelOwnsSlot4(int panelMode, bool activeSquadMember4, bool autoDeploySlot4) {
    if (activeSquadMember4) return true;
    if (autoDeploySlot4) return true;
    // In builder or squad submenus where slot 4 represents a specific button:
    // panelMode bit 7 (128) is builder/squad slot; mask 128 indicates active row 4 item
    if ((panelMode & 128) != 0) return true;
    return false;
}

// Determines whether bare Key 4 should toggle Com Bunker / Satellite:
// In FPS mode: requires !panelOwnsSlot4 and at least one friendly powered comm bunker/tower.
// In Satellite mode a toggle request is always its Logout; whether a bare 4 becomes a
// request at all is decided at the key (satrts::PanelRow4OwnsKey, T-671).
inline bool ShouldToggleComBunker(bool isSatelliteActive, bool panelOwnsSlot4, bool hasPoweredComm) {
    if (isSatelliteActive) return true;
    if (panelOwnsSlot4) return false;
    return hasPoweredComm;
}

// Scans the active game objects to find a friendly, powered comm terminal.
inline Handle FindFriendlyPoweredCommTerminal(int localTeam) {
    if (localTeam <= 0) return 0;
    size_t count = 0;
    GetAllGameObjectHandles(count, nullptr);
    if (count == 0 || count > (1u << 20)) return 0;
    // The SDK refuses a short buffer; it does not return the first N handles.
    // Restored worlds can contain many more than 1024 objects (including scrap).
    std::vector<Handle> handles(count);
    size_t fetched = handles.size();
    if (!GetAllGameObjectHandles(fetched, handles.data()) || fetched > handles.size()) return 0;
    for (size_t i = 0; i < fetched; ++i) {
        const Handle h = handles[i];
        if (!h || !IsAround(h) || !IsAlive2(h)) continue;
        if (GetTeamNum(h) != localTeam) continue;
        if (!IsPowered(h)) continue;
        char cls[64] = {};
        if (GetObjInfo(h, Get_GOClass, cls) && IsCommTerminalClass(cls)) {
            return h;
        }
    }
    return 0;
}

} } // namespace vrv::combunker
