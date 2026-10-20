# Read-only MPI transport probe

Development instrumentation for stage B of [MPI_PARITY_PLAN.md](MPI_PARITY_PLAN.md).
This observer does not implement gameplay transport. It is absent from the
frozen prepared 0.3.0 payload; use matching development Strategy02 builds and
generated development configuration on both test machines.

The existing DllBase callback forwards all-player chat events to Strategy02.
`MpiProbe` remains inert unless networking is on and `vrv.mpi.probe` is 1.
It makes no object, resource, command, timing or settings changes, sends
nothing, and does not persist state into a mission snapshot.

## Collect a private two-client observation

1. Record engine/SDK/build hashes, host/client identities, map, TPS and the
   intended latency conditions. Both clients use the same development build.
2. In each client's console set `vrv.mpi.probe 1`.
3. In all-players game chat, manually send distinct probe markers such as
   `!VRV-PROBE/1:1`, `!VRV-PROBE/1:2`, and `!VRV-PROBE/1:3`. Repeat from the
   other player with that player's own increasing sequence. Team-only chat
   is not the documented callback path.
4. Preserve both VRV.log files before starting another game. Repeat with
   controlled latency/jitter, a join, a load and host migration. Keep the
   expected sender/sequence list independently of the callback logs.
5. Set `vrv.mpi.probe 0` to disable collection. A fresh mission object starts
   a fresh observation budget.

Only the exact version-1 marker followed by a positive decimal sequence up
to 2147483647 is accepted. Ordinary chat, raw payload text, malformed markers
and invalid sender teams are not logged. The observer emits at most 512
records per mission object; duplicate deliveries count toward that limit.
Use short batches and classify a capped/incomplete capture as incomplete.

Each `MPIProbe` record contains an arrival ordinal, sender team, sender's
lockstep timestamp, receiving lockstep turn, current engine world, local team,
host/client role, sequence and engine CRC of the marker. These are local
observations. Separate mission objects/worlds have separate observation
budgets. Duplicate arrivals and visual-world callbacks are deliberately
retained rather than silently deduplicated.

Compare expected sender/sequence coverage, per-peer callback worlds, duplicates,
arrival order, send/receive skew and join/replay behavior. Agreement is evidence
about the observed run. It does not establish a general common-turn contract,
prove that gameplay intents were applied, or authorize removing network guards.

`tools/Test-MpiProbe.ps1` compiles the actual observer against a read-only API
shim. It verifies disabled/offline behavior, strict bounded parsing, recorded
turn/world/role fields, duplicate visibility and the observation limit. A
known-bad header without the enable guard fails the same default-disabled test.
The fixture is not a substitute for two-client evidence.
