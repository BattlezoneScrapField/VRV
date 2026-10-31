#pragma once
// Host bridge between SatelliteRts.h state machines and Public BZCC 2.0.185
// native SatelliteView, PlayerControlProcess, CommandProcess, and 3D overlays.
// Intentionally free of <windows.h> so mission TUs preserve ScriptUtils RGB().

#include "SatelliteRts.h"

namespace vrv { namespace satrts {

enum HostRequestKind : int {
    HREQ_NONE             = 0,
    HREQ_WAYPOINT_APPEND  = 1, // Shift+RMB / Shift+G / Alt+RMB / Z
    HREQ_WAYPOINT_REPLACE = 2, // Unshifted RMB / G / Q / E / F
    HREQ_QUEUE_POP_TAIL   = 3, // Backspace
    HREQ_QUEUE_CLEAR_STOP = 4  // X (Stop + clear queue)
};

struct HostOrderRequest {
    HostRequestKind kind         = HREQ_NONE;
    WaypointKind    wpKind       = WP_MOVE;
    Vec3            pos          = {};
    int             targetHandle = 0;
    int             unitCount    = 0;
    int             units[10]    = {};
    Vec3            unitPos[10]  = {};
};

void InstallHooks();
void RemoveHooks();
bool HooksActive();
void SetPreferenceReader(float (*readerFn)(const char *key));

Settings CurrentSettings();
InputOwner CurrentOwner();
bool IsSatelliteActive();

// Drained on world-0 simulation ticks by UnitOrders::Execute.
bool PopOrderRequest(HostOrderRequest &outReq);

// Publishes the local team's active waypoint queues for 3D terrain-draped
// path & marker rendering when sat.qpath is enabled.
void PublishOverlayState(const WaypointPlanner &planner, int localTeam);

// Non-destructive RTS control groups (Ctrl+1..0 / 1..0), persisted with SaveTail.
SelectionController &Groups();
void NotifyUnitRemoved(int handle);
void SelectLocalUnits(const int *handles, int count);

// Wave B (T-537) cooperation hook for bare Key-4 Com Bunker enter/exit toggle.
void SetComBunkerKey4Enabled(bool enabled);
bool ComBunkerKey4Enabled();
bool PopComBunkerToggleRequest();

} } // namespace vrv::satrts
