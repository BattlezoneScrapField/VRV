# MPI Jet prediction trace

The slot-free Jet currently has an in-game report of lag even though the
native callbacks execute in worlds 0, 1 and 2. Callback presence does not
show whether Alt reaches each world's input history or whether each world
applies the same impulse. This opt-in trace records those facts without
changing the simulation or writing from native physics callbacks.

The local test item contains `vrv_jet_trace.enable.txt` in its `VRV/Config`
folder; it enables the trace when the mission starts, including launches through
an already running Steam client. Alternatively, set `VRV_JET_TRACE=1` in the
environment before starting the game with the development DLLs. Start one MPI
match, hold and release Alt on a hover craft,
then close the game and preserve `VRV.log`. The normal launcher and builds leave
the trace off. Both machines can enable it independently in a two-client match.
It writes at most 180 one-second records per process; the first five show an
idle hook. It does not belong in a public release by default.

`JetTrace enc=held/total dec=held/total w0=... w1=... w2=...` reports local
outgoing input encoding, native input decoding, and each simulation world.
Each world has seven comma-separated counts: physical player-craft steps,
nonphysical steps, steps with Jet input held, steps with a positive Jet
impulse, invalid physics times, all GameObject copy callbacks, and callbacks
whose source carried Jet state. Counts are
sampled with atomic counters and reset after each record. Copy counts include
all GameObjects; the last count identifies copies of a Jet-bearing source.
`JetTurn` records sparse state transitions and a heartbeat every ten native
input-history turns, with the same turn index passed to the engine's player
input reader. Compare `held`, `push` and `burnLeftUs` only at the same turn
across worlds. At most 512 event lines are written; `dropped` reports an
overflow or a contended diagnostic lock.

- `enc` held while `dec` is zero: inspect the native wire/history path.
- `dec` held while visual-world `held` is zero: inspect controller and turn
  lookup for those worlds.
- All worlds have held input but one has no impulses: inspect the component
  clock, native physical-step flag and snapshot ownership.
- All worlds apply impulses but the craft still jumps: compare their copy
  timing and rendered positions; this trace alone cannot prove visual parity.

Do not infer two-peer synchronization from one client's trace. Compare both
logs with the same engine, DLL build, craft and control sequence, including a
save and late join. The trace is diagnostic; it is not a gameplay transport.
