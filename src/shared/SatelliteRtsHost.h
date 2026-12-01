#pragma once
// Host bridge between SatelliteRts.h state machines and Public BZCC 2.0.185
// native SatelliteView, PlayerControlProcess, CommandProcess, and 3D overlays.
// Intentionally free of <windows.h> so mission TUs preserve ScriptUtils RGB().

#include "SatelliteRts.h"
#include "SatelliteRoute.h"
#include "OrderFormation.h"

namespace vrv { namespace satrts {

enum HostRequestKind : int {
    HREQ_NONE             = 0,
    HREQ_WAYPOINT_APPEND  = 1, // Shift+RMB / Shift+G / Alt+RMB / Z
    HREQ_WAYPOINT_REPLACE = 2, // Unshifted RMB / G / Q / E / F
    HREQ_QUEUE_POP_TAIL   = 3, // Backspace
    HREQ_QUEUE_CLEAR_STOP = 4, // X (Stop + clear queue)
    HREQ_NATIVE_GROUND    = 5
};

struct HostOrderRequest {
    HostRequestKind kind         = HREQ_NONE;
    WaypointKind    wpKind       = WP_MOVE;
    Vec3            pos          = {};
    int             targetHandle = 0;
    int             unitCount    = 0;
    int             units[formation::kMaxUnits] = {};
    Vec3            unitPos[10]  = {};
    formation::Order groundOrder = formation::Move;
};

void InstallHooks();
void RemoveHooks();
bool HooksActive();
void SetPreferenceReader(float (*readerFn)(const char *key));

Settings CurrentSettings();
InputOwner CurrentOwner();
bool IsSatelliteActive();

// The engine's command dispatcher (DllBase.cpp) reports the Satellite panel's
// Logout (control.satellite.exit) here: the view must leave even when it was
// entered without a terminal session (Shift+F10) or the terminal was lost.
void NoteSatelliteLogout();
// Starts the view and arms the same fallback the button uses. The caller
// keeps its own rule for when a local player may enter (a friendly powered
// Communication facility).
bool EnterSatellite();
// The Satellite panel's Logout path, for VRV's own Key 4 exit.
bool ExitSatellite();
// World-0 turns: removes Satellite's native priority slot once the engine has
// had its turn, revealing the player's existing view underneath.
void ApplySatelliteExitFallback();
// A bare Key 4 pressed in a first-person view, sampled per frame by the WASD
// hook (the engine panel only reports 4 while a command menu is open).
bool TakeFpsKey4Press();
// The engine's command menu (any page) open in this world.
bool CommandPanelOpen();
// The native command menu in a mode of its own, i.e. the player is composing
// an order in it. A producer's or constructor's page that merely stays
// visible after the selection does not count (T-929, SRC-810).
bool CommandMenuComposing();

// Drained on world-0 simulation ticks by UnitOrders::Execute.
bool PopOrderRequest(HostOrderRequest &outReq);
// Records VRV-issued Goto destinations so ObserveGroundOrder never mistakes
// our own formation slot writes for a fresh native player Space/click order.
void NoteVrvGoto(int handle, Vec3 pos);
// Records the raw click origin of the most recent formation so staggered late
// native CMD_GO packets from the previous press cannot hijack a rapid re-order.
void NoteFormationOrigin(Vec3 origin);
// Polls any armed ground-order watch on every world-0 sim tick, even after
// BZCC closes the command panel and stops calling CommandProcess.
void PollGroundOrderWatch();

// Publishes the local team's active waypoint queues for 3D terrain-draped
// path & marker rendering when sat.qpath is enabled.
void PublishOverlayState(const WaypointPlanner &planner, int localTeam);
struct PoolOrderCue { int scavenger, pool; };
void PublishPoolOrders(const PoolOrderCue *pools, int count);
formation::Settings ReadFormationSettings();
bool FormationReachable(Vec3 from, Vec3 goal, float maxGrade);
// Paths per second (Ctrl+. > Paths): the world-0 overlay's rebuild period in
// turns. Never below one turn.
int PathRefreshDivisor(int TPS);

// Non-destructive RTS control groups (Ctrl+1..0 / 1..0), persisted with SaveTail.
SelectionController &Groups();
void NotifyUnitRemoved(int handle);
void SelectLocalUnits(const int *handles, int count);
// Protect the local command selection from background production UI changes.
void KeepProductionSelection();
// Put the kept selection back at once (after a native Build closed the panel).
void RestoreProductionSelection();
// T-866, VRV.log only: the native menu mode, selection, selected-group mask,
// the local team's group sizes and the production keeper, as one line.
void DescribeNativeSelection(char *out, size_t size);

// Wave B (T-537) cooperation hook for bare Key-4 Com Bunker enter/exit toggle.
void SetComBunkerKey4Enabled(bool enabled);
bool ComBunkerKey4Enabled();
bool PopComBunkerToggleRequest();

} } // namespace vrv::satrts
