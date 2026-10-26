# Allied support and paired launcher, 2026-10-26

The paired log's `MPI order: key 7 team 2 ... selected 10 accepted 0`
followed ten `no live recycler/factory anchor` messages. The Thug owned the
turrets, while its commander owned the shared base. The synchronized order
arrived; the turret controller rejected its missing owned base.

`BaseAnchor` still prefers owned slots and scanned owned bases. Without one,
it accepts a living allied recycler, then factory, validating slot ownership
and supporting a not-yet-registered allied base. The turret stays on its
original team. Hostile bases remain excluded.

Heal All retains each team's truck assignments and existing medic modes,
but discovers allied patients and emergency building calls. Commander and
Thug medics can service each other's craft in both directions. Idle trucks
without an owned recycler return to a living allied recycler. The return
remains an autonomous order. Historical serialized layouts are unchanged.

The final defense fixture passes 810 checks, including ten Thug turrets;
its preimage fails five new checks. Heal All passes 113 checks, including
both ownership directions, light/heavy craft, Defend mode, emergency calls,
return orders and captured patients; its preimage fails 32 checks. The
complete tactical suite passes. Evidence is local under the workspace's
`.freebuff/allied-support-20261026`.

The paired launcher is `VRV-MPI-Test.cmd` in the workspace root, also
`VRV-MPI-Lab/Start-Both.cmd`. It validates both candidate overlays and engine
hashes, then opens missing clients. It never moves or resizes game windows.
The owner reported broken HUD geometry after arbitrary window resizing;
removing automatic placement avoids causing that resize. This is not proof
that the engine's general resize behavior is repaired. `VRV-MPI-Logs.cmd`
captures separate finished A/B logs and the last launch record.

An actual startup log showed `Server Failed To Launch` after the preparation
map loaded and before its first Update. The former campaign-route reset
therefore never ran. The reset now runs during preparation Setup, after the
fallback return stream is mounted. Twelve native shell-route checks cover
early reset, repetition, unrelated routes and unsupported engine boundaries.

Two-player gameplay acceptance remains separate from these automated checks.
MPI Difficulty with Easy as its default was recorded as a requested follow-up
in `MPI_FIXES.md`; it has not been implemented by this change.
