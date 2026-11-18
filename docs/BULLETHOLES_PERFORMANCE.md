# Bulletholes CPU work, 2026-11-13/14

`CombatVisualsHost.h` now returns before texture, camera and mesh setup when
there are no enabled marks or HP numbers. Active hull marks keep the complete
SDK handle captured by `Impact`; the render callback no longer calls
`GetAllGameObjectHandles` or constructs a map of every object in the world.
The handle is assigned before the scorch copy, so a building pad keeps its
holder even with ordinary holes disabled. Marks are local presentation data
and are cleared on mission reset; no save or lockstep layout changes.

One frame caches visibility/liveness refusals as well as successful rigid and
skin poses, keyed by the complete handle. A hidden or dead parent is checked
once rather than once per mark. Profile enablement and opacity/lifetime are
checked before parent lookup and bone work. Draw order, budgets, blend passes,
geometry generation and native batch sizes are retained.

`EngineMeshPose.h` caches up to eight readable native memory regions during
one bone snapshot. It still checks every range, node index and matrix. It
rejects protected pages and ranges crossing region boundaries, and a new
snapshot queries current protections again. The cache contains no pointers or
protection decisions carried across frames.

Evidence is in `.temp/bulletholes-perf-20261113` in the parent BZDECOMP tree.
The final five-script run (`final-suite.log`) passed Debug and Release:

- CombatDraw: 133419 checks per configuration. Executes the exact production
  Draw body against a recording x86 native renderer. Seven variants compare
  material flags and ordered XYZ/RGBA/UV bytes with the saved preimage,
  covering all five metal blends, partial adaptation, expiration, hidden/dead
  parents, missing poses, missing textures, terrain grids and HP numbers.
  Empty/disabled visuals do no native setup; expired/disabled profiles do no
  bone or parent work; unrelated objects are never enumerated. The preimage
  fails the same fixture's empty-frame assertion (`combat-draw-preimage.log`).
  A subsequent SDK compile caught a const handle passed to `IsAlive(Handle&)`;
  both the production local and the fixture now match the SDK's mutable
  argument, which is cleared on failure. `combat-draw-final-sdk.log` repeats
  all 133419 checks in both configurations after that correction.
- CombatVisuals: 573706 storage, settings, HP and motion checks.
- CommandMarker: 264588 checks, including ordered combined submissions and
  the legacy native-buffer capacity fallback.
- EngineEvents: 264 ABI checks.
- MeshSkin: 1053 checks, including real OS memory protections and 28 installed
  skinned models. All 28 still bind and return to their rest surface.

The final release microbenchmark of 10000 snapshots of a synthetic 50-bone
object measured **49.311 us -> 4.599 us** per snapshot. Native `VirtualQuery`
calls fell from **103 to 2**, with identical matrix bytes. This measures bone
snapshot CPU work, not the full render callback or game FPS. Results depend
on native memory layout and hardware; eight scattered regions remain bounded
and additional regions are queried normally.

The owner's game was running during this work. No new live-game FPS claim
is made. The existing draw timing summary now covers frames with enabled
stored visuals/numbers, excluding the newly skipped empty/disabled callbacks;
compare matching workloads when using that average. Rendering visible marks
still has a cost; these changes do not establish zero overhead.

## Static terrain grids and final validation

A subsequent passive measurement of the owner's installed old DLL
(`owner-old-live-draw.json`, exact archived DLL/PDB SHA256
`00b72beca82209ef05b24b82c98b7d8d8ae1bb4d0199890d55b270974355fd0a`)
covered 3867 Draw callbacks in 20.013 seconds: 2.417 ms CPU per callback,
3966.8 submitted marks and 2392.5 decals per callback, 586 new captured
impacts, no rejected batches. This is a baseline for that running binary and
scene. The counter measures callback invocations; game FPS is separate.

`CombatDecalCache.h` now caches only world-space XYZ/UV of static **terrain
grids**. Colours, fading, materials and visibility remain live. Attached or
animated marks use their current pose, and flat one-quad decals retain their
direct path. The key compares every geometry input exactly, including sampled
lifts, so recycling a mark slot cannot reuse stale geometry.

The LRU holds at most 4096 entries: 5898240 bytes (5.625 MiB) of reserved
geometry/key storage plus bounded hash metadata. It releases storage at mission
end. Entries already used in the current frame are retained when the drawing
budget exceeds cache capacity; excess marks use the direct path, avoiding a
cache that continually evicts itself. Warm static grids build no new geometry.

The recording native Draw fixture still matches the saved direct-rendering
preimage byte for byte for materials and ordered XYZ/RGBA/UV. Release CPU
fixtures, median of three 1000-callback runs, measured:

| Fixture scene | Preimage | Optimized |
| --- | --- | --- |
| 512 hull marks, 1000 unrelated objects | 179.388 us | 92.199 us |
| 1024 static terrain grids | 771.234 us | 567.649 us |

The grid test built 1024 cache entries on its cold callback and still had
exactly 1024 builds after 3000 warm callbacks. These fixtures use simulated
SDK/renderer callbacks and no GPU. They compare identical fixture workloads;
the live old-DLL baseline above is a different scene and binary.

`final-all-suite.log` passed all seven selected scripts in Debug and Release:
CombatVisuals (573750 checks), CombatDraw (133419 Debug / 133420 Release),
CommandMarker, MeshSkin, EngineEvents, ManualAttack and Killfeed. The last two
cover the additional commander-priority and per-row background fixes requested
during this work. `combat-cache.log` and `combat-cache-draw.log` include the
cache invalidation, memory bound, overflow-budget and byte-equivalence checks.

Run the regression checks with:

```powershell
& vrv/tools/Test-TacticalOrders.ps1 -Only Test-CombatDraw.ps1,Test-CombatVisuals.ps1,Test-CommandMarker.ps1,Test-MeshSkin.ps1,Test-EngineEvents.ps1 -Jobs 4
```
