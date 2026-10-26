# Paired MPI observations, 2026-10-26

The owner reported resynchronizations while stressing two public185 game
windows on one PC, and requested use of free seats in existing groups when
production reports `Need Free Group`. Four teammate slots must stay reserved.

## Captured evidence

One-time copies of both running clients' VRV and engine logs are under the
workspace's `.freebuff/mpi-performance-20261026`. Reads explicitly shared
write/delete access; subsequent analysis used the copies. Neither game was
stopped or modified to collect them. `Battlezone-Crashed` is the active engine
log filename and by itself is not evidence of a crash.

| Captured file | Bytes | Observation |
|---|---:|---|
| A-VRV.log | 8,305,621 | 83,995 lines; 76,598 repeat the two Aces settings |
| B-VRV.log | 5,488,141 | 55,755 lines; 50,068 repeat the two Aces settings |
| A engine log | 1,969,345 | 15,308 `Object lost` messages; no client resync line |
| B engine log | 2,339,913 | 17,112 `Object lost` messages; six resync lines |

B logs `Resynchronized gamestate to server` at native timesteps 4437, 5225,
7024, 10205, 13500 and 33736. There are repeated missing `SObject` and
`GameObject` references during `RestoreWorld` and `RequestSTJoinLoad`.
These observations warrant further investigation; they do not identify
which VRV feature or engine operation first diverged. Load/startup pauses
also occur and must not be mistaken for steady-state simulation cost.

The repeated Aces entries come from `CpuDirector::Execute` applying shared
rules to both sides every turn. `SetSettings` previously logged each call,
even if all normalized settings were unchanged. Each log line opens and
closes the file. This is avoidable disk work, independently of the cause
of the resynchronizations.

## Changes

- Retain application timing and normalization of Aces settings. Log each
  side's initial settings and subsequent effective changes only. The new
  diagnostic flags are not serialized; hover rolls, state and timing retain
  their existing save layouts.
- Native human production still prefers its ordinary group and other squads
  of the same category. If those are full, use the first visible squad with
  a free seat, including mixed categories. Count active and pending units.
  In teamplay group 0 is the base, groups 1–5 are squads, and groups 6–9
  remain reserved for teammates; each squad still holds at most ten units.
- Unknown/native-special classes retain the previous native allocation path.

## Verification and limits

The updated group fixture exercises mixed-category fallback, two producers'
pending reservations, full groups, FFA, native priority and teammate-slot
exclusion. The preference fixture applies the same Aces rules for 3600 turns,
then checks actual changes, clamping, disabling and independent side logging.
Both fail on their captured preimages and pass on the updated implementation.

Final local candidate: `VRV 0.3.19 TEST MPI19P`. The full tactical verification
suite passes, including 32 group-capacity decisions, 219 preference/save
checks and unchanged sizes for all 50 historical save records. All six
native DLLs were rebuilt. The package inventory verifies all 739 files;
its six DLLs match the build outputs. Each client's owned addon overlay
contains the same 435 candidate files, all verified against the package.
The older overlays were removed through their checked ownership manifests
only after both games had closed. The canonical outputs are
`dist/workshop/VRV` and `dist/VRV.zip`.

An automated PASS establishes these component behaviors. It does not show
that the engine accepts/render-controls a mixed squad correctly in gameplay
or that the six observed resynchronizations have been eliminated. The next
paired run must use matching updated DLLs on both clients and preserve both
logs again, including the native turn of the first recurrence.
