# IA-to-MPI parity: current findings

The current implementation is incomplete. `MPI_FIXES.md` records shipped
behavior and gameplay checks. This file records the remaining engineering
questions; it is not evidence that those questions have been solved.

The post-0.3.0 architecture and staged validation plan is
[MPI_PARITY_PLAN.md](MPI_PARITY_PLAN.md). It preserves the full IA feature scope
and distinguishes a proposed network adapter from a proven common-turn contract.

## Implemented paths

- Shared computer logic, native Hunt/Find Pool/Heal All orders, new-unit jobs,
  per-team pickup, group recovery and reactive travel operate on world state.
- Group/spawn allocation and the actual order/defender state transfer methods
  have executed fixtures. Save tails preserve pending jobs and remap handles.
- IA and generated MPI descriptions use `tools/VrvDefaults.psd1`: VSR AIP,
  recyclers, starting list, Huge human force, skills and first-plan delay.
  Additional CPU races follow the IA cycle up to each map's capacity. Teamplay
  and FFA retain their original layouts; the default reserves five human slots.
- Local combat menus have separate constant-caption controls for 7 Defend
  and 8 Secure Pools. Producer and nav entries stay native. Recycler 9 toggles
  local automatic pods; no extra combat orders appear for service trucks.
- Slider variables have their own defaults/ranges and are normalized before
  a mission can display its escape menu, even when networking is enabled.
- Cohort and defense decisions now come from synchronized world state instead of
  peer-local enumeration order. `HuntTactics` seats craft by class, place, front,
  speed, health and ammo; execution walks cohorts in `(group, seat)` order and
  targets are claimed through a deterministic key. `UnitDefense` derives patrol
  phases from the craft's own place and canonical slot, assigns Secure Pools
  combat units and turret pools in canonical craft order, and breaks every
  equal-distance or equal-score pick by craft place. A peer that registered the
  same craft in another order now reaches the same assignment.
- A Hunt cohort stores the repair threshold it was ordered with, and
  `HuntTactics::Execute` no longer accepts a caller-supplied percent. Previously
  each peer read its own menu setting and could send craft to repair on
  different turns. Save format is HGT2 (`0x32544748`) with the per-cohort field;
  an HGT1 (`0x31544748`) save still loads and keeps the old default.
- Hunt target collection also ranks overlapping craft by synchronized class
  and health. New indistinguishable target identities are deferred in both
  normal picks and immediate-threat interception; an existing valid target
  remains active. Reversed-scan fixtures cover these cases. The extra target
  fields are temporary scan data and change no save record.

## Transport still required

Runtime command-group recovery snapshots candidates before assigning groups.
It orders synchronized prior group, case-insensitive role and place; identical
keys share one capacity-checked destination. The existing group chooser accepts
a required batch size, retaining its original one-unit default. The production
group fixture reverses object scans and remaps handles independently, checking
manual groups, FFA ranges, capacity, deferred twins and resumed recovery.

Scavenger pool selection, native Find Pool batches and base scrap keeper ties
now compare synchronized craft/pool positions. Pool selection finishes before
scrap redistribution: an earlier provisional winner no longer skips its work
when a later candidate replaces it. Coincident indistinguishable candidates
defer the reservation rather than using a local identity. The production
`Test-Scavenger.ps1` fixture reverses registration arrays and covers deferred
requests, resumed reservations, manual orders and actual pool deployment.

The community discussion supplied on 23 October reiterates that host authority
does not synchronize hardware keys: a host-only simulation change can still
cause a resync, with the host winning the repair. Claims about automatically
synchronized built-in variables name no specific variable or delivery contract.
Treat them as investigation leads, not permission to enable a live settings
or command bus. Presentation-only gauges and HUD variables do not need that bus.
The current one-player exception has no second peer at execution time; it does
not establish correctness across a join or a player-count transition.

The shared `ObjectScan.h` search also required a deterministic target order.
Sorting random candidates by synchronized team/place/class preserves one
random draw per nonempty search and per-object weighting. Nearest-distance
ties use the same key. Indistinguishable keys defer retargeting while callers
retain their prior target; a separate presence query still detects those
hostiles at a pool. `Test-ObjectScan.ps1` checks permutations and independently
remapped handles, but does not establish an engine input transport.

Local selections, hardware keys and `options.instant.*` are not authoritative
inputs for remote simulation. The network branch therefore still disables
custom tactical dispatch, live Esc settings, AutoBuild and automatic pods.
Showing local-only rows in MPI would advertise commands that do not run.

The SDK exposes `ChatMessageSentCallback(senderTeam, sentTurn, message)` and
`GetLockstepTurn()`. The developer's [community patch notes](https://steamcommunity.com/app/624970/discussions/0/4756451748408853019/)
describe the timestamp and the all-players chat filter. They do not establish
the callback's simulation world, delivery ordering, resync behavior or a
same-turn delivery guarantee. A timestamp alone is insufficient proof.

Before using this callback for gameplay, instrument the actual supported
engine to record sender/receive turn and world on both clients, with lag,
save/load and late join. A transport must define stable unit identity,
ownership checks, bounded message parsing, order/deduplication, pending-state
serialization and identical application turns. A live NetVar change alone
is also insufficient: the SDK warns that timely delivery is not guaranteed.
Do not allocate ivar125/126 (used by installed Lua content), or assume
ivar128/129 exist beyond the engine's documented 0..127 slots.

AutoBuild, pod scheduling and settings currently contain local-team state.
After transport is established they need independent per-team settings,
build queues and pod timers, saved and converted on join. Selection checks
must not cause peers to make different production decisions.

## Engine checks still required

The C++ UI fixture cannot prove how `Bind` interacts with native
`BindDiscrete(mode_select_7/8)` in the running engine. Verify that one key
press submits exactly one order, Scion commands do not morph in parallel,
native producer clicks/queues remain correct, and independent rows cover
the native captions without flicker. The current main-menu detector uses
the native `Go To Nav` caption; localization also needs engine validation.

The Internet launcher has a tested command plan, not a verified lobby
transition. Check pilot login, console opening, map selection and lobby
arrival in the real game before marking the launcher requirement complete.

## Transport-independent implementation in progress

`MpiIntent.h` now provides the pure identity, wire codec and complete-selection
journal described in the stage-D status section of `MPI_PARITY_PLAN.md`.
Its executable fixtures cover local handle remapping, key generations,
chunk ordering/conflicts, sender/epoch/replay checks and scheduled ordering.
The core has no SDK dependency or live callback integration. Its explicit
commit event must come from a proven common-turn adapter, which is still
missing. Per-team gameplay state, journal persistence and real joins remain
implementation obligations; these component tests do not establish parity.
