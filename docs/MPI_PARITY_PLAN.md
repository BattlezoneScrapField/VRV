# VRV IA-to-MPI parity architecture and validation plan

Study for SRC-077 / T-87; implementation authority is SRC-078 / T-88.
This is a development plan, not a claim that multiplayer parity is implemented.
The target is the complete working IA experience with other human players.

## Baseline and release preservation

The prepared 0.3.0 standalone archive has SHA256
`5a48cd614bd96068da4c2865a4226c52e12451404c18d09aa1f78b1b3246b9f9`.
The existing Workshop item is 3820486276. Its prepared folder, the standalone
ZIP/checksum, and their release binaries stay frozen during T-88. Develop and
test separately; do not regenerate `dist/workshop/VRV` or the 0.3.0 archive.
The subsequent T-89 economy-frontier correction is currently separate debug
output and is not silently substituted into that prepared release.

Content-audit correction (T-45): both frozen payloads contain 98 imported map
files and eight upstream-derived shell pages. Preserve those exact test
baselines as requested, but do not publish them. The corrected package builders
use an explicit owned-data inventory; a distribution successor needs a new
release identity. Hash equality establishes preservation, not provenance approval.

The audited installed engine is 2.0.206.10. Local runtime evidence records
the executable and SDK hashes in `.saipen/evidence/T-87-runtime.json`.
The release's five built/ZIP/Workshop/installed DLL hashes and configuration
equality are recorded in `.saipen/evidence/T-85-artifacts.json`.

## Current implementation boundaries

### 0.3.1 foundation update (19 October)

The target remains IA-to-MPI behavior 1:1. The current operator explicitly
defers a real two-client test; that changes available validation, not the target.

`TacticalOrder.h` defines the simulation command consumed by
`UnitOrders::ApplyTacticalOrder`. IA Hunt/Defend/Secure and the MPI prototype
now call this same entry point and the same controllers. Role-specific Find
Pool, Heal All and Defend Pools have an explicit complete-selection method.
Simulation application validates ownership, live objects, role, duplicates and
parameters before changing a unit. It reads no local selection or interface.

`MpiTacticalIntent.h` connects the existing stable-identity/journal core to
that command type. It validates exact payload schemas, accepted settings
revision and team authority, resolves every ID/generation through the receiver's
registry, then produces the receiver's local handles atomically. Two virtual
peers with different handles execute the same decoder tests. Unsupported action
families are refused until their actual simulation adapters exist.

The native local collector reads script-selected objects and, for MPI group
selection, the game's `control.group.select1..10` toggle variables from its own
`bzgame_group.cfg`. It captures the union of selected friendly groups once.
UI events queue the snapshot; world-zero execution revalidates and applies it.
Internet MPI has distinct local object handles in worlds 0, 1 and 2, unlike
the one-host LAN test. The collector carries the 20-bit engine sequence from
each handle only after `GetHandle(sequence)` round-trips to that exact handle
in the source world. World zero resolves every sequence with the SDK before
the shared controller validates the entire batch. Missing/dead/transferred
objects reject the whole order; no surviving subset is applied. This bounded
local identity adapter does not replace the cross-client ID/generation registry.
The bounded sole-host bridge clears pending inputs at mission end and when a
second player invalidates its authority. It supplies no multi-client transport.
Engine acceptance of this collector is tracked separately from component tests.

The remaining foundation layers are per-team gameplay settings/production,
forced movement and pickup adapters, serialized registry/journal state, and a
native transport with authoritative sender and common application-turn proof.
The existing chat observer remains read only. One host and virtual-peer tests
cannot establish delivery, synchronization or late join between two real games.

`InstantMission` and `Strategy02` both own a `CpuDirector`, which owns
`UnitOrders`, `UnitDefense`, `HealAll` and `HoverAces` through the current
shared implementation. Reuse these controllers. A second MPI AI/automation
implementation would create separate gameplay behavior and defeat parity.

| Feature | Current path | Remaining parity work |
|---|---|---|
| Hunt 6, Chaos/Group/Adaptive | Dynamic `HuntTactics`; complete local selection creates a cohort | Synchronized accepted selection, per-team mode, identical execution turn |
| Defend 7 | `DefendSelected` calls `UnitDefense` locally | Same backend from validated network intent; native input remains available |
| Secure Pools 8, all modes and turret share | Local selection plus per-team defense mode; share setting is shared | Synchronized selection/settings and independent per-team share |
| Find Pool, Heal All, turret Defend Pools | Native orders; world-state controllers already run for human teams | Two-client observation and per-team configurable Heal settings |
| Forced Go To / Ctrl+Go To Nav | Hardware/selection detection restricted to local games | Transmit the modifier with the accepted destination/order |
| AutoBuild | One `m_Build` state machine, local producer/selection observations | One queue/state machine per team and synchronized unit choice |
| Auto Service Pod 9 | `podTeam`, `podNext`, local completion observation | Independent per-team timers/production arbitration |
| Scavenger autonomy and new-unit jobs | Shared world-state processing | Per-team settings and complete simultaneous production cases |
| Heal All settings | One `HealAll::Settings` object | Team-owned settings; deterministic allied assistance policy |
| Hover Aces | Two enemy/ally setting groups, local menu polling | Explicit host-owned CPU/alliance settings and team ownership mapping |
| Auto Target / scout target painting | Local HUD actions mixed with world scans | Keep HUD local; synchronize only actual unit-order decisions |
| Radio / Talkative | Local playback plus order classification | Per-player presentation preference without simulation differences |
| Pick Me Up / groups | Per-team windows and existing squad policy | Simultaneous players, manual regrouping, overflow and late join |
| Starting forces, CPUs, alliances | Shared defaults/map generation and strategy setup | Match the IA baseline with multiple humans and actual map/team limits |
| Esc landing / menus | Synchronous local UI callbacks and local profile | UI stays local; gameplay edits submit intents and show accepted values |
| Saves and join | HNT1-HNT8/DEF1-DEF2, handle conversion | New team/intent/identity snapshot state and cross-client continuation |

Local profile values, `IsSelected`, `GetAsyncKeyState`, interface state and
`GetLocalPlayerTeamNumber` cannot be inputs to another peer's simulation.
Removing `IsNetworkOn` guards would expose the UI while leaving this defect.
The current guards remain until the corresponding path passes its gate.

## What the engine evidence establishes

The installed `ScriptUtils.h` exposes `GetCurWorld`, `GetLockstepTurn`,
`ChatMessageSentCallback(senderTeam, sentTurn, message)`, and registration of
that callback. `DllBase` already has `WantChatMessageSent`, a forwarding
callback and a virtual method; reuse that adapter for a read-only probe.

The developer's [community patch notes](https://steamcommunity.com/app/624970/discussions/0/4756451748408853019/)
describe the sender timestep and all-players chat filtering. The local SDK
provides the same timestamp signature. Neither supplied contract establishes
same-turn receipt/application on every client. This last statement is a
limitation of the available evidence, not a claim that delivery is broken.

The SDK explicitly warns that `Network_SetInteger/String` propagation is not
timely and that clients poll for changes. A fixed future delay, a local chat
callback, or an acknowledgement alone therefore cannot prove common application
turns. The last commit/ack message can itself arrive late. Lobby/session variables
can carry agreed startup configuration; they are not an established live-order bus.
Do not invent variable slots beyond the installed 0..127 session range or reuse
125/126, which installed Lua content already owns.

## Proposed shared architecture

Separate three owners:

1. **Local intent collection.** UI/key callbacks capture a complete selection
   once, selected action/mode, destination and modifier. Local menu/profile
   code owns display and presentation only. Paused settings remain pending
   until accepted by the synchronized path.
2. **Validated intent transport and journal.** The chosen engine-supported path
   supplies sender identity and common application turn. Parse bounded messages,
   validate authorization and sequence, reassemble selections atomically, and
   queue accepted commands. No callback directly moves units or builds objects.
3. **World-0 application and controllers.** At the proven common turn, convert
   accepted intent into existing `HuntTactics`/`UnitDefense`/production methods.
   IA uses the same intent/application API with a local deterministic adapter.
   Remote order execution never consults selection, keyboard or interface state.

The transport decision is gated. Prefer a verified native engine order/input
stream capable of carrying the intent without replacing normal game commands.
A chat-based envelope is an experiment until callback ordering/world/replay
semantics are measured and supported. A general host-sequenced/acknowledged
application queue does not repair a missing common-turn delivery contract.
If that contract cannot be established, retain the guards and seek the required
engine-supported input facility; do not declare a subset of features as parity.

### Intent and stable identity

The proposed envelope contains protocol version, session epoch, sender/team,
monotonic sequence, action, settings revision, proposed/proven application turn,
selection batch identifier/count/digest, and action payload. Version/epoch,
size, numeric bounds, ownership and command applicability are checked before
acceptance. Reject stale/foreign/replayed/malformed envelopes without side effects.

Raw engine handles are local references and require conversion after load/join.
Use mission-owned stable object IDs assigned by deterministic world-0 creation
order, with a generation for reuse/deletion. Serialize that registry and remap
its handles after load. Validate this assignment on both peers before relying
on it; visual-world callbacks and different enumeration order cannot allocate IDs.

Large selections are one transaction, even when transmitted in chunks. The
receiver checks the complete canonical ID set/count/digest before accepting it.
An incomplete/conflicting batch produces no subset order. Retries do not create
new cohorts. Bound pending memory and report a whole-order refusal if capacity
is exhausted; never silently stop at a legacy fighter array.

### Per-team state and settings authority

Add explicit team settings/runtime objects outside historical raw save spans:
orders/repair/scav/new-unit policy, Hunt mode, Secure mode/share, Heal settings,
AutoBuild choice/queue, and pod schedule. Reuse the existing state machines
per team. Producer completion is observed from world state on every peer;
local producer selection is not part of the decision.

A player may edit only the teams they command. Host-owned session/CPU rules
include CPU force/race, alliances, skills and CPU Hover Aces policy. Associate
ally/enemy effects with authoritative alliance/team ownership, not whichever
client calls itself local. Define shared-commander/thug ownership explicitly
before enabling its settings edits.

Radio verbosity, camera/HUD painting and Esc landing remain local preferences.
Auto Target is split into local HUD targeting and any actual AI order it causes;
only the latter enters the intent journal. The accepted settings revision is
visible to the UI; a pending edit cannot masquerade as a synchronized setting.

### Persistence and joins

Append a new versioned tail after the unchanged HNT8 layout. Serialize stable
IDs/generations, per-team state/settings, accepted sequence positions, pending
transactions/application turns and the session epoch. Validate counts, limits,
uniqueness, enum ranges and object ownership before committing a loaded snapshot.
Convert handles through the existing post-load path. Historical HNT1-HNT8 and
DEF1/DEF2 reads stay conditional and consume exactly their original bytes.

A joining peer obtains the authoritative registry, settings and journal position
before processing new live intents. Buffered transactions are either already
in that snapshot or replayed once after its boundary. Host migration preserves
the session epoch/journal or enters an explicit unsupported state; it cannot
silently reset sequences and reapply orders.

## Staged implementation and validation

Each stage produces evidence before dependent gameplay switches on.

| Stage | Work and evidence | Exit gate |
|---|---|---|
| A: frozen baseline | Preserve 0.3.0 ZIP/Workshop manifest; record SDK/exe hashes and current IA outcomes | Existing release audit remains PASS throughout development |
| B: read-only engine probe | Log sender, sent turn, receive lockstep turn, `GetCurWorld`, callback order, message digest and per-peer sequence | Two clients agree on the observed delivery/replay behavior under normal and delayed sessions; no world mutation by the probe |
| C: transport decision | Establish native input or a supported callback contract; test late/duplicate/out-of-order delivery and world transitions | A common application turn is demonstrated and contractually supported; otherwise the transport remains unproven |
| D: pure journal/identity core | Deterministic codec, authorization, sequence/dedupe, atomic selection chunks, stable IDs and bounded queues | Known-bad inputs fail; two simulated peers with different delivery schedules converge or reject identically, never partially execute |
| E: shared application path | Route IA and MPI intents into the same Hunt/Defend/Secure/forced-travel methods | Same initial world and accepted intents produce identical decisions; 512/2048 selections and simultaneous cohorts covered |
| F: settings/production parity | Per-team settings, independent builds/pods/medic/aces state and authoritative startup settings | Two teams can choose different values/queues without contaminating each other; no local UI dependency in simulation |
| G: save/join/migration | Extended tail, registry remap, pending batches, exactly-once replay | Old saves load; joins and migration during repair/combat/production preserve jobs, revisions and journal positions |
| H: real gameplay matrix | Two-client IA-equivalent MPI matches, telemetry and manual UI outcomes | All feature rows above demonstrated; no unsupported transport or missing live gate counted as complete |

Stage B instrumentation belongs in `DllBase`/`Strategy02` using the existing
callback adapter and `VrvLog`; it is disabled by default and records no gameplay
state. Stage D can be implemented/tested without enabling an unproven network
adapter. Stage E exposes a backend accepting validated handle vectors rather
than duplicating local selection loops. Stage F replaces only the operational
singletons; compatibility raw structs remain untouched.

### Stage D implementation status

`src/shared/MpiIntent.h` is a pure C++ component with no engine calls. It is
not connected to live chat or gameplay callbacks. `Test-MpiIntent.ps1` executes
its real code without a game/SDK; CI runs the fixture in both PowerShell shells.

- `ObjectRegistry` assigns stable IDs with generations from deterministic
  creation/deletion events. Different peer-local handles can resolve the same
  key. Reused slots reject old keys; ownership transfers are explicit. Registry
  snapshot restoration validates all slots and duplicate handles before replacing
  existing state. Actual engine-event ordering and join remapping remain unproven.
- Version-1 wire packets use explicit little-endian integers and a strict byte
  count. Unknown versions/actions, invalid counts/keys, trailing and truncated
  data refuse. This binary format is not a claim that the engine can carry it.
- Complete selections use canonical stable IDs and fixed 128-unit chunks,
  with a maximum of 65,536 units and 64 payload integers. Exceeding capacity
  refuses the whole order. The digest detects corruption; it is not cryptographic
  authentication. Trusted sender identity must come from the eventual adapter.
- `Receive` only assembles candidates. Identical retries do not duplicate them;
  conflicting chunks poison the whole transaction until an authoritative common
  cancellation. Partial selections are never candidates or scheduled actions.
- `Commit` requires an externally agreed sender/sequence/digest/turn and a
  mandatory deterministic validator for ownership, action payload and settings
  revision. The core does not establish those authorities or delivery guarantees.
  `ResolveSelection` either returns every current local handle or refuses without
  changing the caller's output. Application must revalidate current ownership.
- The queue holds at most 128 complete transactions and applies deterministic
  sender/sequence order on consecutive simulation ticks. Queue exhaustion preserves
  the pending transaction for a later agreed retry. No callback-arrival delay or
  local timeout is treated as a common-turn contract.
- `Journal::Snapshot`/`Restore` persist the epoch, application tick, accepted
  sequence/cancellation positions, last commit turns, future queue and each
  partial, complete or poisoned selection. VMJ1 uses fixed little-endian fields,
  bounded counts, an integrity digest and no engine handles. Queue records have
  canonical turn/sender/sequence order; chunk arrival order does not change the
  image. Restore checks the entire image and state invariants in a temporary
  journal before replacing live state. Wrong epochs, unknown versions, truncation,
  excess bytes, invalid keys/bitmaps and inconsistent queue/sequence state refuse.
  The integrity digest is not authentication: only a trusted save/join boundary
  may supply an image. The matching simulation and remapped registry must be
  restored before accepting live events or applying its queued commands.

Fixtures cover 512, 2,048 and 65,536 selections, forward/reverse chunk delivery,
conflicts, invalid/replayed epochs and senders, remapped handles, queue limits,
strict decoding and byte-mutation checks. An epoch-guard fault injected into a
copied header fails the unchanged fixture. This is component evidence only.
Persistence fixtures also cover retrying a missing middle chunk after restore,
all three poisoned states, empty settings selections, a full queue, maximum-size
selections, remapped object ownership and exactly-once execution after a second
save. Semantic corruption tests recompute the integrity digest so validation
cannot pass solely because a checksum rejects their input.
The remaining shared application path, per-team settings/production, native
save-tail/registry integration and actual engine adapter remain stages E-G
obligations. The pure snapshot API alone does not implement a live join or migration.
No HNT/DEF layout or frozen release binary was changed by this component.

### Stage E shared Hunt entry point

`UnitOrders::StartHuntOrder` now takes an explicit owning team, complete handle
vector, Hunt mode, tick rate and repair policy. It checks every object's current
ownership, lifetime, role and uniqueness before calling the existing dynamic
`HuntTactics` controller. It preserves the supplied order and reads no local
team, selection, interface or preference values. Local `HuntSelected` captures
its UI snapshot and calls this same entry point; the multiplayer input guards
remain in place.

The production-method UI fixture exercises a 2,048-unit remote-team snapshot
while the local player is a different team and nothing is selected. Invalid
ownership, dead/player/medic objects, duplicates and invalid parameters refuse
before the backend is called. A copied subject without the ownership check
fails that unchanged fixture. Existing Hunt behavior/save checks and SDK builds
still pass. These are component checks, not evidence of synchronized delivery.

Defend/Secure/role entry points now use complete snapshots and the shared
application API. Forced travel, per-team execution settings, integration of the
registry/journal snapshots into native saves and a proven multi-client native
adapter remain pending. Repair
policy during later Hunt execution still belongs to per-team settings work.

## Real gameplay acceptance matrix

Use the recorded engine/build versions and matching VSR/maps on host and client.
Include teamplay/FFA, allied and separate human teams, Small/Huge forces, CPU
count near map/team capacity, ISDF/Scion/custom races, and host/client reversals.

- Both players issue simultaneous Hunt modes, Defend, Secure modes, native
  economy/medic/pool jobs, forced travel and Pick Me Up. Check exact cohort
  membership and all selected units, including large combined F-key selections.
- Both players change repair/new-unit/Heal/Aces/build/pod settings independently.
  Observe accepted revisions and resulting units/resources on both machines.
- Open every native producer/nav submenu; use clicks and keys once each.
  No extra morph, lost build slot, duplicate command or flickering overlay.
- Exercise unit deaths/capture, team/alliance changes, full squads, damaged
  medics, blocked routes and enemy defenses. Manual cancellation stays authoritative.
- Add latency/jitter; test incomplete/repeated transactions and disconnect/rejoin.
  Join or save/load during movement, flank/repair, factory rollout and pending
  settings. Compare world-0 applied intent records and controller state digests.
- Test host migration and mixed protocol versions explicitly. A clean refusal
  is evidence of compatibility handling, not evidence of working migration/parity.

Keep both client logs, protocol/session versions, per-turn applied sequences,
state digests and observations. A green shim, matching files, a local save load,
or the presence of timestamp APIs cannot substitute for this multiplayer evidence.

## Delivery boundaries

T-87 delivers this study and plan. T-88 retains the complete implementation
scope and stays open until every relevant stage and feature is evidenced.
`MPI_FINDINGS.md` and `MPI_FIXES.md` remain current gap/legacy evidence;
they do not become completed acceptance by being linked here. Subsequent
development output uses separate build/package paths and a new release identity
when packaged; the prepared 0.3.0 payload is not overwritten or published.
