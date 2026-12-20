# IA-to-MPI parity: current findings

> Historical planning notes: the transport sections below predate the native
> engine order stream (`EngineOrderStream.h`/`NativeOrderStream.h`) and the
> 0.4/0.5 controllers. For the 2026-12-20 static audit and current feature
> status see [MPI_FULL_AUDIT.md](MPI_FULL_AUDIT.md); this file is kept as
> engineering history, not as the current status.

The 0.3.x implementation was incomplete. `MPI_FIXES.md` records shipped
behavior and gameplay checks. This file records the engineering questions of
that period; it is not evidence that those questions have been solved.

The post-0.3.0 architecture and staged validation plan is
[MPI_PARITY_PLAN.md](MPI_PARITY_PLAN.md). It preserves the full IA feature scope
and distinguishes a proposed network adapter from a proven common-turn contract.

## Implemented paths

- The wreck candidate generates its preload inventory from the complete
  runtime projection, rather than only session checks/build menus. A guarded
  x86 native crash decision gives projected MPI wrecks sole hull ownership
  without mutating shared class data. Executed native ABI/resource fixtures
  cover these paths; actual engine death acceptance remains unverified.
  The local T299-motion candidate runs the same gravity/contact solver in
  prediction worlds 1/2, resolving the authoritative wreck registry's native
  sequences into each world's handles. It creates no predicted hulls, random
  draws, registry changes or audio. A guarded StepWorld observer executes
  after the mission callback and native bookkeeping, before per-world physics;
  world zero retains one solver step. The native x86 fixture verifies the
  observer's register/FP preservation and cleanup, and an Internet MPI smoke
  observes the hook in all three worlds. Actual motion and two-peer acceptance
  remain gameplay checks.
  Dark mesh projection now keeps the engine's scale suffix (`_1.10`) and
  the unscaled bounds mesh together. If the exact source mesh is unavailable,
  the wreck keeps its original geometry instead of naming a missing dark FBX.
  The walker explosion now has an explicit preload carrier as well.
- The slot-free Jet candidate consumes native input history at weapon physics,
  using the recomputed inner Time and native own-up velocity impulse. Component
  clocks copy at GameObject snapshot copying, including rollback; save/join
  records distinguish microseconds from legacy turns. Actual x86 fixtures
  execute these boundaries, but neither those fixtures nor earlier native
  JetPack probes establish this candidate's in-game or two-client smoothness.
  An opt-in, read-only per-world input/impulse trace now records which of those
  boundaries actually runs during an MPI burn (`docs/JET_TRACE.md`). It does
  not itself establish smoothness or change Jet behavior.
  In the owner's 2026-10-24 Internet MPI log, all three worlds read held Jet
  input. Across 25 one-second records, push counts were 76/115/119 in worlds
  0/1/2, and the selected GameObject copy callback ran zero times. These are
  wall-time aggregates: worlds 0/1/2 also ran 689/457/278 physical steps, so
  different push counts do not prove a mismatch at the same simulation turn.
  The tested copy hook supplies no observed resnapshot path in this run;
  turn-aligned input/state/impulse evidence is still needed before changing
  the native ownership model. The next local test build records sparse
  `JetTurn` transitions with the engine's own input-history turn index.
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

The T299-motion Aces candidate advances each visual world's own serialized
native suspension altitude. Its plan (roll, settings, engagement, base height
and turn offset) is captured at the native authority-to-prediction counterpart
link, so later authoritative decisions do not leak backward into an older
world's catch-up. Fixtures compare authority and both independently remapped
worlds through lift, bob and rest transitions at 10/20/30/60 TPS, including a
new snapshot and subsequent source changes. Source ownership and velocity are
unchanged by prediction. The owner still needs to observe an actual fight,
landings, wreck bounces, save/join and a two-client session.

The captured 2026-10-24 hang has a separate confirmed cause. StartPatrol kept
selecting the same rejected pool because only accepted waypoints contributed
to its used-candidate count. The simulation worker repeated GroundFor while
the main thread waited for it, preventing the Abort dialog from completing.
Candidate attempts now have independent bookkeeping. The actual production
method fails the same bounded regression before the fix and passes after it.

The 2026-10-24 report of audio and orders resetting every second exposed a
native ABI defect in the experimental Jet counterpart hook. The mode-3
snapshot caller at RVA `0x23e9f4` reuses `ECX` after calling
`SetPredictionCounterpart` (`0x211d6e`) to establish the reciprocal link.
The C++ detour could clobber that register for every linked object, including
objects without Jet. The observer now preserves registers, flags and floating
point state before tail-calling the native setter. The unchanged x86 regression
fails with the old hook and passes with the correction, executing the complete
native setter and reciprocal caller. The earlier synthetic velocity-copy test
alone did not cover this contract. Actual Internet audio/order continuity
still requires a gameplay check; this fix does not establish Jet snapshot parity.

T-303 additionally checks the native player identities and Jet clocks in real
sole-host Internet sessions. On `st_dunes`, the authoritative player handle was
`140509478`, while visual worlds used `294`; on `vsrspecial` they were
`154142511` and `1839`. The team getter (SDK RVA `0xe2c3c`) reads the team's
craft, while the no-argument getter (`0xe2c57`) follows the local craft pointer.
The Jet HUD now chooses the local team without comparing these world-local
handles. An executed production-callback regression covers differing handles,
team two, death and spectators, and fails on the earlier comparison.

`T-272` restores the requested empty-Special fallback in native MPI physics.
The same `JetControl` policy already used by IA reads each craft's native
Special control and refuses the fallback when a Special weapon is fitted.
The independent Jet key remains available with an occupied Special. The
unchanged source-executed regression fails on the earlier independent-key-only
subject and passes on the correction across worlds 0/1/2, including simultaneous
triggers, preserved Jump/Special flags and ordinary Jump alone. This establishes
the component behavior; original-session and two-client acceptance remain due.

The old prepared T300 DLL also produced Jet thrust in all three worlds on
`vsrspecial` in a fresh profile. Its earlier failure in the owner's normal
profile remains unexplained. The new HUD identity check is not evidence that
this reported lag is fixed. Preserved local traces include matching positive
burn values at shared simulation turns; sparse samples do not prove complete
replay parity, smooth frame times or two-client behavior. The local diagnostic
marker `addon/vrv_jet_trace.enable.txt` enables input/world counters and thirty
once-per-second eligibility/HUD-state records for the next reproduction.

The 2026-10-24 pilot-entry report exposed a separate lockstep violation:
`Strategy02::PreGetIn` and `StratInstant::PreGetIn` changed an allied AI
pilot's team in visual-world callbacks. That mutation now occurs only in world
zero. A bounded `BoardingProbe` in the local test build records the attempted
entry and checks `HasPilot` on the following turn; the screenshots alone do
not prove whether the engine actually seated the pilot. The production
callbacks' pre-fix visual-world test fails and the same fixture passes after
the guard. Actual MPI entry still needs the next game observation.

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
The versioned journal snapshot now preserves future commands, incomplete and
poisoned transactions, accepted sequences and the application tick. Executable
recovery checks include remapped handles, missing chunks, malformed images and
exactly-once application after loading an already drained boundary.
The core has no SDK dependency or live callback integration. Its explicit
commit event must come from a proven common-turn adapter, which is still
missing. Per-team gameplay state, native save/registry/journal integration and
real joins remain implementation obligations; these component tests do not
establish parity.
