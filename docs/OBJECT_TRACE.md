# Restored object references

`HGT4` saves Hunt's failed field-medic retry turn. Before this change the
uninterrupted peer kept its minute-long cooldown, while a joining or restored
peer reset it to zero and could choose the failed medic again. The executed
Hunt regression compares native orders and the next saved state across that
boundary. HGT1, HGT2 and HGT3 retain their historical zero default when loaded.
All peers must use the same candidate DLLs.

For a bounded diagnostic session, put `vrv_object_trace.enable.txt` in the
VRV profile's `addon` directory **before loading a mission**. Both local test
profiles should have the marker. Delete only that marker after closing the
games to disable the observer for subsequent sessions.

`VRV.log` then contains `ObjectTrace` records for AddObject, DeleteObject and
every VRV public185 RemoveObject call, including its source file/line, world,
handle, raw native object address and ODF/class. A signature-checked observer
also records missing references at public185 RVA219a16: the exact destination
slot, historical source pointer, reference domain, native caller and map count.
It keeps the native reference result and all integer/FP registers unchanged.
It does not call engine APIs, allocate or write a log inside the native loader.
Details are batched at most once a second, with 256 pending records and a
2048-record session budget. The shutdown summary retains total and dropped
counts. Overflow is explicit; absence from a truncated trace proves nothing.

`savedKey` identifies an object in the **source snapshot**, not necessarily
an allocation in the currently loaded world. `refKind=SObject` is a reference
domain; it does not identify the holder or establish Lua ownership. Correlate
`slot` with this destination world's object addresses and inspect the field
before naming an owner. Never replace an unresolved pointer with a guessed one.

`RestoreWorld` can be ordinary local prediction. Count actual network mission
loads (`SyncPacket`, `RequestSTJoinLoad`) separately; lost-reference counts
alone do not establish a network resync loop or prove its cause. Likewise,
an optional missing AIP Lua companion alone does not justify adding a script.

For a direct peer comparison, `vrv_sync_trace.enable.txt` in each profile's
`addon` enables `SyncTrace`. At the world-zero boundary it records shared
object sequences, commands, targets, position, orientation, velocity, hull
and ammunition every 30 simulation turns. Compare equal native turns, not
wall times or a rendered prediction world. Each frame reports its object
count and truncation; the observer stops after 1800 frames and includes at
most 256 craft/person records per frame. It never issues orders or changes
saved state. Remove the marker after closing the games to disable it.

The opt-in `MotionTrace` timings also separate CPU director, base placement,
AI dispatch, tactics, radio, aces and mission checks. Their elapsed durations
include native calls and scheduling waits; they are not CPU-only profiles.

`tools/Test-ObjectTrace.ps1` executes the production observer at its real x86
instruction boundary in debug and release. It checks valid/null fixups,
version/signature refusal, register/FP preservation, bounded overflow and
restoration of the original instructions. `tools/Test-Hunt.ps1` covers the
cooldown continuation and historical save layouts.
