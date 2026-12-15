# Native patch writers: audit (T-1106 wave III; T-1107/T-1108 migrations)

The audit covers every place in `src/` that changes engine memory through `VirtualProtect`.
The exact number moves as writers migrate: `rg -c "VirtualProtect\(" src/` reported
**89 textual calls in 37 files** after the T-1108 batch on 2026-12-14, while the
pre-migration archive had 137 in 41 (the older "157 calls" in this page was stale).
Recount at review time; do not hardcode it.

Sixteen headers use the shared transaction in `src/shared/NativePatch.h`
(`PageTransaction`, `LivePage`):
- `EngineRenderStores.h` (BZEA 4);
- `EngineMeshBuildGuard.h`;
- `EngineWreck.h`, `EngineChunkBounce.h` and `EngineCommandInput.h` (T-1107);
- `EngineOrderStream.h`, `EngineMessages.h` and `EngineDetour.h` (T-1108);
- `EngineBuildQueue.h`, `EngineWorldMotion.h`, `EngineRadarGrid.h`,
  `EngineGroupCapacity.h`, `EngineCommandMarker.h` and `EngineEditorBrush.h` (T-1108);
- `EngineEvents.h` and `EngineVideoEditing.h` (T-1109, wave II).

All sixteen have fault-injection oracles, and the pre-repair headers fail them
(`tools/Test-RenderStores.ps1`, `Test-EngineMeshBuildGuard.ps1 -Preimage`,
`Test-EngineWreck.ps1 -Preimage`, `Test-EngineChunkBounce.ps1 -Preimage`,
`Test-EngineCommandInput.ps1 -Preimage`, `Test-NativeOrderStream.ps1 -Preimage`,
`Test-EngineMessages.ps1 -Preimage`, `Test-EngineDetour.ps1 -Preimage`,
`Test-EngineBuildQueueFault.ps1 -Preimage`, `Test-EngineWorldMotionFault.ps1 -Preimage`,
`Test-EngineRadarGridFault.ps1 -Preimage`, `Test-EngineGroupCapacityFault.ps1 -Preimage`,
`Test-EngineCommandMarkerFault.ps1 -Preimage`, `Test-EngineEditorBrushFault.ps1 -Preimage`, `Test-EngineLifecycleFault.ps1
-EventsPreimage/-VideoPreimage`).
Every other writer is legacy, hand-written code. This page records the defect classes
found in them and the order for moving them over. Per the audit plan they are moved
one hook at a time, never all at once.

## How bad these defects are

`VirtualProtect` on a committed page of `battlezone2.exe` has not failed in any log we have.
`FlushInstructionCache` on x86 only serializes; the x86 instruction cache stays coherent with stores in the same process.
So these are robustness defects:
- they make a rare failure silent;
- they can leave a code page writable;
- they let a later removal report success that did not happen.

None of them is proved to cause a crash.

## Defect classes

**D1 — the protection debt is forgotten.**
1. Install writes the patch, and then putting back the protection it found fails.
2. Install calls `Remove()`.
3. `Remove()` unlocks again and saves the protection it now finds (`PAGE_EXECUTE_READWRITE`, left by the failed restore) as the original.
4. It then "restores" that value, so the page stays RWX while `Remove()` reports success.

`NativePatch.h` keeps the first saved protection and a debt flag. If the protection found at unlock differs from it, nothing is written.

No known D1 site remains among the migrated writers: the eight sites this table
used to list (`EngineMessages`, `EngineRadarGrid`, `SatelliteRtsHost`,
`EngineBuildQueue`, `EngineCommandMarker`, `EngineEditorBrush`,
`EngineGroupCapacity`, `EngineWorldMotion`) all moved to `PageTransaction` in
T-1108. The two D3 single-byte writers (`WorkshopBootstrap.cpp` LOD gate and
`EditorPreviewHost.cpp` brush lift) now use `lodgate::Protector` (T-1109): it
keeps the first protection found and holds a refused return as a debt for the
next write, so the page is not left writable across calls. Oracle
`EngineLodGateDebtTests.cpp`, 24 checks.

**D2 — the state is dropped after a failed removal.**
`Remove()` clears its entry pointer, and frees the trampoline if it has one, even when the flush or the restore of the protection failed, then returns `false`.
The next `Remove()` sees no entry and returns `true`, so the debt is gone.
- No open D2 site: `EngineApi.cpp` keeps a vtable slot, its original and the
  original protection when a restore is refused or the saved slot is
  unreadable (T-1109), and the T-1108/T-1109 writers keep their transactions
  and debts. (The older rows this list carried were repaired in T-1108/T-1109.)
  T-1111/VRV-810: a teardown that already wrote the original value and only
  owes the protection return is settled by the next restore without a second
  slot write, and a value this guard never wrote is preserved while the record
  settles, so a conflict is not reported on every mission forever. Oracle
  `EngineApiVtableFaultTests.cpp`, 78 checks.

**D3 — a result is not checked.**
- No open D3 result: `EngineApi.cpp`'s vtable slot stores the original
  protection, checks install and restore returns, and keeps its record when a
  restore is refused (T-1109). The LOD gate and the editor brush lift use
  `lodgate::Protector`, which checks both returns and holds the debt for the
  next write; the `.rdata` lift uses `PAGE_READWRITE`, safe because `.rdata`
  (0x353000–0x45b5a4) holds no code. Isolated oracle:
  `EngineApiVtableFaultTests.cpp` (31 checks) and
  `EngineLodGateDebtTests.cpp` (24 checks).

**D4 — the trampoline is freed with no quiescence.**
`Remove()` puts the original bytes back and then calls `VirtualFree` on the trampoline.
That is safe only if no other thread can be inside the trampoline at that moment, that is, if the hooked engine code runs only on the thread that removes the hook.
No open D4 site remains: `EngineEvents.h` and `EngineVideoEditing.h` moved to
`PageTransaction` in T-1109 and keep their trampolines for the process lifetime.

Every migrated writer keeps its trampoline or relocated code for the process lifetime
(the DLL is pinned); whether the engine runs each site off the main thread is measured
by the per-hook counters, not assumed. One quarry run (T-1107 smoke, 2026-12-14) took
18 wreck crash decisions and 434 chunk contacts, all on the main thread; the command
dispatcher saw no key in that run.

**Not writers of engine code.**
- `EngineFontLookup.h` protects only its own copied page.
- `VideoFrameContext.h` swaps a vtable pointer on a heap object. It uses a compare-exchange and checks the restore.

## Migrated

**`EngineWreck.h` (T-1107, 2026-12-14).** The 7 bytes at RVA 0x153046 are one `PageTransaction<1,8>` on page 0x153000.
- D1, D2: a refused flush or protection return at install or at removal stays owed (`Pending`); the next `Remove()` or `Install()` settles it with the protection the first unlock found. A removal without write access keeps the verified hook (`Active`) with its callback off, and the next mission's `Install()` arms it again without writing.
- D4: the trampoline is built once per process and never freed (the DLL is pinned with `GET_MODULE_HANDLE_EX_FLAG_PIN`), so no thread can be left inside freed code, whatever thread runs the site. `Suppress` counts the decisions taken off the installing thread; `DllBase.cpp` logs the count at mission end ("Native wreck crash decisions this process").
- Contract change: a site another writer changed is a `Conflict` for the rest of the process. It is never written again, even if its bytes later look like the hook again, and `Install()` refuses over it. The T-1106 fixture restored the hook after such a conflict; the new one requires that it does not.
- Oracle: `tools/tests/EngineWreckTests.cpp` injects refused unlocks, flushes and protection returns on the `PAGE_EXECUTE_READ` site page (34 refused calls, 191 checks, Debug and Release; 839 with the 72-schedule adversarial sweep added in VERIFY). Built with `VRV_WRECK_PREIMAGE` against the T-1106 header (`.saipen/evidence/T-1107/EngineWreck.t1106-preimage.h`) it fails both ways: "a refused protection at install is settled by the next removal" (the old `Remove()` took `PAGE_EXECUTE_READWRITE` for the original protection).

**`EngineChunkBounce.h` (T-1107, 2026-12-14).** The 8 entry bytes at RVA 0x1352f1 are one `PageTransaction<1,8>` on page 0x135000; the original bytes come from the verified contact block, the trampoline is built from it once per process and never freed.
- Same D1/D2/D4 repair and the same Conflict contract as `EngineWreck.h`. `Contact` reads the rule once (a removal on another thread can no longer null it between the check and the call) and counts contacts off the installing thread ("Native chunk bounce contacts this process" at mission end). The bounce counts in `tracked_` are a `std::map`: a contact off the main thread would race them, so that count is the evidence to read first.
- `StartMission` now removes and then installs whatever the removal returned: a verified hook that could not be taken out (no write access) gets the new mission's settings without a write. The T-1106 `Remove() && Install()` left it unarmed.
- Oracle: `tools/tests/EngineChunkBounceTests.cpp` (the entry page is `PAGE_EXECUTE_READ`, the fixture writes engine code through the real API), 37 refused calls, 204 checks, Debug and Release (852 with the 72-schedule adversarial sweep). Against the T-1106 header (`.saipen/evidence/T-1107/EngineChunkBounce.t1106-preimage.h`) it fails both ways at "a refused protection at install is settled by the next removal".

**`EngineCommandInput.h` (T-1107, 2026-12-14).** The 6 entry bytes of the `control.command` handler at RVA 0x19df30 are one `PageTransaction<1,8>` on page 0x19d000.
- Same D1/D2/D4 repair and Conflict contract. One difference: several `CommandHook` objects may exist (the fixture uses five), so a hook gives up ownership (`instance_`) once its site is stock and nothing is owed; a hook that still owes something keeps it, and no other hook installs over it. Each hook builds its own trampoline once and never frees it; with no owner its dispatch is the engine's. The destructor drops ownership after its removal.
- `Dispatch` reads the callback once and counts dispatches off the installing thread ("Native command input dispatches this process" at mission end).
- Oracle: `tools/tests/EngineCommandInputTests.cpp` (the handler page was already `PAGE_EXECUTE_READ`), 34 refused calls, 143 checks, Debug and Release (1007 with the 72-schedule adversarial sweep). Against the T-1106 header (`.saipen/evidence/T-1107/EngineCommandInput.t1106-preimage.h`) it fails both ways at "a refused protection at install is settled by the next removal".

**`EngineOrderStream.h` (T-1108, 2026-12-14).** The player group disconnect guard (10 bytes at RVA 0x1c38fc, page 0x1c3000) is one `PageTransaction<1,16>`; each MPI order boundary (archive, 6 bytes at 0x1db934; replay, 5 bytes at 0x1dc677) is one `PageTransaction<1,8>`.
- Same D1/D2/D4 repair and Conflict contract; D3 too (the old boundary removal ignored its flush result). The guard is pure machine code with no C++ callback, so a guard left in place by a removal without write access keeps guarding; the boundaries' callbacks are part of their trampolines, so `EngineStream::Remove()` clears its image first and both observers are inert after any removal. `Install()` takes back a boundary left in place; its old pre-check (stock bytes at both sites) refused that, which the oracle found.
- The observers count calls off the installing thread ("Native MPI order stream observations this process" at mission end). They run only in network games.
- Oracle: `tools/tests/NativeOrderStreamTests.cpp`, eight scenarios and a 72-schedule sweep per site page (216 schedules, 273 refused calls, 3400 checks with the stream, join and boundary checks), Debug and Release. Against the T-1107 header (`.saipen/evidence/T-1108/EngineOrderStream.t1107-preimage.h`) it fails both ways at "player group guard: a refused protection at install is settled by the next removal"; with `-FixtureDefine VRV_ORDERS_STREAM_FIRST` at "archive boundary: ..." too.

**`EngineMessages.h` (T-1108, 2026-12-14).** The Betty presentation text filter (8 bytes at RVA 0x197183) and the independent radio queue trigger (5 bytes at RVA 0x197286), both on page 0x197000, are one `PageTransaction<1,EntrySize>` each.
- D1/D2/D3/D4 repaired. The trampoline and its writable switch/counter page are allocated once and never freed; `Remove()` marks the filter pass-through and inert before reverting, so a removal without write access leaves the original text path running. `SetEnabled` only acts while the site is verified `Active`.
- The observers count calls and those off the installing thread.
- Oracle: `tools/tests/EngineMessagesTests.cpp` / `Test-EngineMessages.ps1 -Preimage` injects refused unlocks, flushes and protection returns on both site pages: 195 checks, 27 refused calls, Debug and Release. The T-1107 header (`.saipen/evidence/T-1108/EngineMessages.t1107-preimage.h`) fails both ways at "a refused protection at install is settled by the next removal". The fixture also checks the unchanged conflict contract and the permanent trampoline.

**`EngineDetour.h` (T-1108, 2026-12-14).** The Satellite RTS host's `InlineDetour6` (camera at RVA 0x117c7b and command at 0x19f9bb) and `MidFunctionObserver6` (the WASD gate at 0x1958c4) moved out of `SatelliteRtsHost.cpp` into one header on `PageTransaction<1,8>` each.
- D1/D2/D4 repaired: debts settle at the next healed removal; a jump left by a removal without write access is taken back by the next install without writing; the bridge and the counting stub are built once and never freed. `RemoveHooks()` disarms the host image first, then logs all three counters ("SatelliteRTS native hooks this process: camera … command … wasd …").
- Oracle: `tools/tests/EngineDetourTests.cpp` / `Test-EngineDetour.ps1 -Preimage`: six scenarios and a 72-schedule sweep per hook, 114 checks, 34 refused calls, Debug and Release. The T-1107 implementation (`.saipen/evidence/T-1108/EngineDetour.t1107-preimage.h`) fails both ways at "a refused protection at install is settled by the next removal".

**`EngineBuildQueue.h` (T-1108, 2026-12-14).** The two producer-queue sites (6 bytes at RVA 0x12b9db and 8 bytes at 0x12bb29) are the two spans of one `PageTransaction<2,8>` on page 0x12b000.
- Both bridges (start and refund/cancel paths, at `code+0` and `code+64`) are built once and never freed; the `rejectedQueues` counter is pinned through the DLL. `installed[i]=false` before the result check (D2) is gone; the transaction keeps every debt. A removal without write access leaves both jumps and the next install takes them back.
- Oracle: `tools/tests/EngineBuildQueueFaultTests.cpp` / `Test-EngineBuildQueueFault.ps1 -Preimage`: 431 checks, 108 refused calls, a 72-schedule sweep, real x86 bridges and the D4 bridge lifetime; the T-1107 header fails both ways at "a refused protection at install is settled by the next removal". The existing functional fixture stays green (28 checks).

**`EngineWorldMotion.h` (T-1108, 2026-12-14).** The 5-byte CALL at RVA 0x11b528 is one `PageTransaction<1,8>` on page 0x11b000.
- The relocated CALL and observer trampoline are built once and never freed; `Remove()` clears the callback first, and a failed removal keeps the site so the next call settles it. D2's `VirtualFree`/state drop is gone.
- Oracle: `tools/tests/EngineWorldMotionFaultTests.cpp` / `Test-EngineWorldMotionFault.ps1 -Preimage`: 525 checks, 108 refused calls, 72-schedule sweep, real observer execution with EAX/EDX/XMM preservation, D4 trampoline checks; the T-1107 header fails both ways at the D1 check.

**`EngineRadarGrid.h` (T-1108, 2026-12-14).** The 5-byte CALL at RVA 0x199964 is one `PageTransaction<1,8>` on page 0x199000.
- The private render copies are no longer freed while the call site can reach them: a removal restores the caller first; copies are reused for the same image base and scales and are released only by the destructor after a settled removal, so a failed removal keeps both the site and its copies. D1/D2/D3 are gone and Conflict is permanent.
- Oracle: `tools/tests/EngineRadarGridFaultTests.cpp` / `Test-EngineRadarGridFault.ps1 -Preimage`: 85 checks, 33 refused calls, Debug and Release; the T-1107 header fails both ways at the D1 check. `Test-RadarGrid.ps1` stays green (140 synthetic checks; 270 with the captured public185 image, which now exercises the permanent Conflict).

**`EngineGroupCapacity.h` (T-1108, 2026-12-14).** The 6-byte jump at RVA 0xe6ce is one `PageTransaction<1,8>` on page 0xe000; the bridge is built once and never freed (D4) and `Choose` stays pinned.
- D1/D2 are gone; a removal without write access keeps the verified jump, and the next install takes it back without writing. A site another writer changed is a permanent `Conflict`.
- Oracle: `tools/tests/EngineGroupCapacityFaultTests.cpp` / `Test-EngineGroupCapacityFault.ps1 -Preimage`: 85 checks, 36 refused calls; the T-1107 header fails both ways at the D1 check. The functional fixture stays green (32 checks).

**`EngineCommandMarker.h` (T-1108, 2026-12-14).** The 5-byte CALL at RVA 0x19ea48 is one `PageTransaction<1,8>` on page 0x19e000; `TerrainProxy` is inline DLL code and stays pinned (D4).
- D1/D2/D3 are gone: every restore result is checked, a failed removal keeps the site and its debts, and a settled removal is the only path that clears `markerImage`, the backend and the pulses. A removal always disarms the proxy first, so a marker it could not take out passes through to the native terrain call. A site another writer changed is a permanent `Conflict`: the old transient recovery (remove again after the foreign writer puts the CALL back) is gone and the fixture requires the conflict to stay.
- Oracle: `tools/tests/EngineCommandMarkerFaultTests.cpp` / `Test-EngineCommandMarkerFault.ps1 -Preimage`: 177 checks, 36 refused calls; the T-1107 header fails both ways at the D1 check. The functional fixture stays green (368780 checks; its conflict tail now expects the permanent contract).

**`EngineEvents.h` and `EngineVideoEditing.h` (T-1109, 2026-12-14).**
`EventHook` (site up to 16 bytes, optional fast-gate prefix) and video `Gate`
(5-16 bytes, predicate, pop count, optional enable flag) are one
`PageTransaction<1,16>` each. A refused flush or protection return stays owed
and settles at the next Remove/Install; a removal without write access keeps
the whole jump; the dispatch trampoline is built once per object and never
freed; after a removal, a changed callback/site builds a new trampoline and
keeps the old one (an active hook with different parameters is refused); a site
another writer changed is a permanent Conflict. Oracles:
`EngineLifecycleFaultTests.cpp` / `Test-EngineLifecycleFault.ps1` with
`-EventsPreimage`/`-VideoPreimage`, 49 checks and 15 refused calls, PASS Debug
and Release; the preimage pair fails at "EventHook settles with stock bytes
and PAGE_EXECUTE_READ". The existing `Test-EngineEvents` (1684 checks) and
`Test-VideoEditing` (2266 + 3401) stay green.

**`EngineEditorBrush.h` (T-1108, 2026-12-14).** Each page's 6-byte indirect call (RVA 0x10abc2 height, 0x1076d5 colour, 0x10f5fa texture; pages 0x10a000 / 0x107000 / 0x10f000) is one `PageTransaction<1,8>` per `BrushHook` instance. The replacement is a direct CALL to `Brush`, which is DLL code and pinned; no trampoline is allocated.
- D1/D2/D3 are gone; a failed install/removal keeps the transaction and its debts, and `Remove()` restores the exact original `FF 15` call only when the site is verified as this hook's. A site another writer changed is a permanent `Conflict`.
- Oracle: `tools/tests/EngineEditorBrushFaultTests.cpp` / `Test-EngineEditorBrushFault.ps1 -Preimage`: 86 checks, 33 refused calls; the T-1107 header fails both ways at the D1 check. `Test-EditorPath.ps1` stays green (1314 + 1620 checks, Debug and Release).

## Mesh build guard: completed vs partly built (T-1109, audit VII wave I)

`EngineMeshBuildGuard.h` used a non-null array pointer as evidence of an earlier
build. That is not enough: the stock builders store their pointers
(2ecb77/2ecb9d, 2ec711/2ec74c) before they fill the arrays, so a fault during
population leaves a partly initialized mesh behind a non-null pointer and a
clear bit. T-1109 records `(MeshRoot, bit)` as InProgress before the builder call and Completed
only after it returns. A clear bit over a non-null array with an InProgress or
no record is rebuilt under the lock (the bit was never published, so no reader
holds the arrays); a Completed record proves a lost bit and is set again
without a rebuild. The table is cleared at every mission install, including the
verified fast path, so a root address reused across missions cannot inherit a
record; a build on a recycled root overwrites its stale record with InProgress
before the call, so a fault cannot inherit completion either. The table grows by doubling (load factor 0.7) from 1024 slots, so a fixed
capacity cannot overflow; if the heap refuses growth, an unrecorded build is
rebuilt but its bit is not published (degraded mode), so no reader can hold
arrays that a later rebuild frees. Lookup is an open-addressing probe under the
build lock: measured ~30-57 ns per draw at 25-100% occupancy, no per-frame scan.
Capacity and degraded modes are dedicated oracle runs:
`Test-EngineMeshBuildGuardCapacity.ps1` (16385 roots, 182 checks) and
`Test-EngineMeshBuildGuardLookup.ps1`; the fixed-16384 preimage fails the
capacity oracle at "capacity exhaustion still rebuilds a partly initialized
mesh, never trusts it". The
mission-end line now reports `... partly initialized meshes rebuilt instead of
drawn`. Oracle: `EngineMeshBuildGuardTests.cpp` faults before allocation, after
allocation and during population, draws the same and an unrelated mesh, checks a
recorded completed build with a lost flag, and 8-thread first draws; 244 checks
Debug and Release. The pre-fix T-1106 header (`.saipen/evidence/T-1109/`) fails
both the fault and `--no-faults` oracles at "a partly initialized mesh is
rebuilt on the next draw, not drawn".

## Migration order

These are moved to `nativepatch::PageTransaction` one at a time. Each move ships with a fault-injection fixture in the style of `tools/tests/EngineMeshBuildGuardTests.cpp`, and the old header must fail it.
1. Writers whose site the engine can run off the main thread: D4 matters there. The thread first has to be measured.
2. Writers that are installed and removed on every mission (`EngineOrderStream`, `EngineMessages`, `EngineDetour` — done in T-1108): this is where a debt could pile up across missions in one process.
3. The single-byte writers (`WorkshopBootstrap` LOD gate, `EditorPreviewHost`): only their results needed checking; both were repaired in T-1108 (D3).

No audited D1-D4 site remains: `EngineEvents.h`/`EngineVideoEditing.h` are on
`PageTransaction`, `EngineApi.cpp` keeps its record on a refused restore, and
the single-byte LOD/brush writers hold their debt. The remaining 89 textual
`VirtualProtect` sites are legacy hand-written code outside these defect
classes; three hooks (`EventHook`, `Gate`, marker/radar draws) still lack a
thread counter, which is a measurement gap, not a known write defect.

The x86 ABI of every hook stays as it is (see Native command ABI in `DEVELOPMENT.md`).
