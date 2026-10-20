# Installed Workshop command references — 19 October 2026

Read-only source study for the MPI foundation. These are observed mechanisms,
not a claim that another mod supplies complete VRV command parity. No third-party
source, UI, ODFs or binaries from these items are included in the VRV package.

## VSR — 1325933293 and its asset pack 3532748119

The installed original supplies two useful comparisons:

- The asset pack's `Standard/Scion/Vehicles/fvtank_vsr.odf` inherits the
  native `fvtank` class. Scion morph locks already have SDK commands:
  `CMD_MORPH_SETDEPLOYED` (47), `CMD_MORPH_SETUNDEPLOYED` (48) and
  `CMD_MORPH_UNLOCK` (49). The lobby's starting lock uses
  `network.session.ivar121`, shared by the server/client option pages.
  Native command-panel actions and a starting lobby setting are distinct
  from VRV's live custom selection snapshots; neither establishes a general
  transport for new multiplayer commands.
- `Config/Shell/bzshell_multi_VSRst.cfg` switches `svar8` to
  `MPIVSRCheck.odf` in its `VSRMPI` event; the FFA page does the same.
  A generated VRV map starts with MPI already enabled, bypassing that
  ST-to-MPI button event. Retaining the map's `STvsrcheck.odf` then misses
  the CPU preload list. VRV now selects the MPI list in generated metadata,
  preserving map-specific lists. This explains the preload-list mismatch;
  it does not establish the cause of rejected tactical commands.

This comparison reads installed declarations and SDK contracts. It does not
replace an Internet MPI or two-client gameplay test. The original
[Workshop listing](https://steamcommunity.com/sharedfiles/filedetails/?id=1325933293)
identifies VSR's modes and required asset packs.

## Total Coop — 3728347411

`BZTC_TotalCoop/Scripts/_TotalCoop_Base.lua` uses native world events for its
active supply request path. `CoopAddObject` recognizes a player-owned camera
powerup, replaces it with a team-owned supply beacon and calls `RequestSupplies`
(around lines 2384–2398). The request records armory, payload, target, beacon and
requester; `RequestManager` checks `GetCurWorld() == 0`, then processes the
queued build/dropoff commands (around lines 2070–2150).

The earlier `GetCVarItemInt(i,6)` request polling block in `RequestManager` is
commented out. Other civar6 uses control supply-marker lifetime; they do not
establish a general synchronized selection/order bus. The `SetSyncMode` label
also does not by itself prove host authority or common-turn delivery.

The dependency `2343957554/BZTC_UI_Assets/BZTC_interface_files/bzgame_command.cfg`
retains native `control.command.item6.trigger` and the other numbered command
triggers. The observed Total Coop code does not replace these with VRV-style
Hunt/Defend/Secure roles. Its world-event/request queue is the useful reference.

## Adjacent installed references

- Total Command `2344006579` and its UI dependency `2343957554`: native command
  panel notifications and role/production behavior remain separate from script
  AI orders.
- BZCC Reimagined `3638464824`: `_InstantCommon.lua` checks world zero before
  death/respawn state changes. `_CPUManager.lua` calls shared simulation orders;
  its `SendChatMessage` concerns taunts, not a demonstrated gameplay transport.
- BZ1 User Interface `3741883483` and Mirrored UI `3716234543`: command-panel
  layouts differ while the native numbered trigger interface remains recognizable.
  Runtime replacement of an already initialized native panel must not be assumed
  safe; VRV keeps independent controls instead.

## Applied VRV direction

Capture the complete local selection once, validate the entire role-compatible
batch, queue an explicit typed command and apply it through the existing
controllers in world zero. IA and the current sole-host MPI adapter share
`ApplyTacticalOrder`; the stable-ID intent decoder supplies the same command
type for a future native transport. Multi-client sender/application-turn proof,
per-team settings/production and journal persistence remain separate work.

The successful local test used scan-code keyboard injection, actual F-group
selection and the packaged bindings. Earlier console-only selection probes and
virtual-key-only injection did not establish real input delivery. Their failed
results are retained; they do not prove that the engine cannot expose selection.
