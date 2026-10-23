# MPI fixes and verification

## MPI asset preloading

Generated MPI descriptions replace an empty or stock `STvsrcheck.odf`
`svar8` with VSR's `MPIVSRCheck.odf`. The strategy list omits CPU units and
virtual classes, producing `MP late-loading` warnings on maps such as Barren.
VSR normally selects that MPI list in its ST-to-MPI lobby button event;
VRV's generated preset starts in MPI and must supply the list directly.
Map-specific lists are preserved. This corrects the known preload-list
selection; custom maps and dependency changes still need engine checks.
These warnings alone do not establish why a tactical command was rejected.

## 0.3.1 single-host command scope

With exactly one player and the local game acting as server, combat units show
Hunt 6, Defend 7 and Secure Pools 8. Turrets show Defend Pools 6 and Secure Pools 8;
medics show Heal All 6, scavengers Find Pool 6. The native MPI panel omits Hunt,
so these role commands use independent VRV controls and actual role dispatch.
If another player joins, these local tactical controls are hidden. Saved Hunt
jobs continue through the world-state controller. Live settings, automatic
production and forced movement retain their separate offline-only boundary.
Two-client synchronization and late join have not been validated for 0.3.1.

The Huge-force report exposed two issues: squads could occupy teammate slots,
and starting trucks were not automatically given the medic job.
Group 0 holds the base. In teamplay the squad range is 1-5 (F2-F6), with
F7-F10 reserved for teammates; in FFA the squad range is 1-9 (F2-F10).
The old range extended to 10 and excluded group 1 when assigning units.

The new allocation prefers a compatible group, an empty visible group,
then a visible group with room to share. It never exceeds ten members.
Periodic recovery moves squads from inaccessible teammate slots back into that
range even with optional group merging off. Visible manual groups and deliberate
ungrouping remain intact. Recovery ranks the shared prior group, role and position;
indistinguishable units reserve room for their whole batch before any moves.
They wait if no group can hold the batch, rather than choosing a different
partial winner on each peer. Automatic production waits
when the squad capacity is exhausted. Starting human service trucks are
discovered after players exist and start Heal All if still idle.

Local combat selections now use separate VRV controls for 7 Defend and
8 Secure Pools, with constant captions and reconciliation of the actual
row activity after selection/panel changes. The installer patches the user's command file; VRV ships
no copy of the stock UI. Nav submenus and producer slots remain native.
Recycler 9 toggles automatic pods while native production menus keep their slots. In
network play with multiple clients these custom rows remain disabled until
synchronized command transport is implemented; MPI parity is not complete.

CPU placement now considers every engine spawnpoint plus Enemy_N/Player_N
paths, filters duplicate/occupied positions, and checks distance from every
human or reserved FFA base. The FFA lobby's player limit and explicit team
assignments reserve human teams; empty teams 6-10 are no longer always
reserved. A genuine lack of team slots or distinct map positions still
limits the CPU count; no overlapping base is invented to silence the warning.

MPI automation uses shared world state for all human teams. Local selection,
key presses, Esc settings and producer-selection checks do not drive DLL
simulation in network play. Native command triggers still use the engine's
order stream. Pickup state is independent per team. Starting CPU trucks use
the CPU dispatcher rather than consuming the human medic registry.

The HNT5 order tail preserves pending rollouts, previous pickup orders,
reactive Go To targets and Hunt repair/flank timers. DEF2 preserves complete
defender/turret jobs and scan schedules, rather than restarting every job
as Defend on join. All stored handles are converted after load. Older tail
formats are read conditionally without reading past their data.

## Automated checks

Run `tools\Test-MpiRules.ps1`, `tools\Test-MpiPreset.ps1`, the existing PowerShell checks, and
`build.cmd release Strategy02 Instant`. MPI rules tests execute group/spawn
allocation, round trips through the real state-transfer methods, handle
remapping, truncated/invalid snapshot rejection, and input/panel boundaries.
They do not replace a two-client game test.

## Gameplay checks still required

1. Host MPI with Huge force. After three simulation seconds, select every
   service truck through the visible groups, verify Heal All and healing,
   and repeat with group merging disabled.
2. In a local game check separate 7 Defend/8 Secure Pools for combat craft,
   including Scion, and native producer/nav entries. Network tactical rows
   remain pending. The panel must stay stable through selection changes.
3. Try a map with Player_N paths but no matching Enemy_N paths, several
   human bases, and requested CPU counts beyond actual map/team capacity.
4. With two clients, issue Hunt, Find Pool, Heal All and simultaneous
   Pick Me Up orders. Test new-unit jobs and scavenger autonomy on both sides.
5. Join while units defend, secure pools, repair, flank or leave a factory.
   Their jobs and timing must continue, with no sync warning. Repeat save/load
   and check an older save for a damaged-file error.

## Remaining IA parity limits

Custom selection-based Defend/Secure shortcuts, forced Go To modifiers,
live Esc settings, AutoBuild and automatic Service Pods remain local-game
features. Network automation uses shared defaults and native orders. Full
IA input/settings parity needs a proven synchronized command/settings
transport; neither `sentTurn` on the chat callback nor changing a live
netvar alone proves synchronized delivery.
