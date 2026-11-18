# Impact cost and bounded battle scars

The owner reproduced a battle with both sides firing and confirmed that the
worst slowdown coincided with impacts. Three bounded captures of PID24904
used the exact Strategy02 DLL/PDB, SHA256
`A07F7B70CD250A9FE83E6E78A67353D2880C6EFF2CB1E51C6CE85C2C4F50A509`.
Evidence, raw samples, matching symbols and the closed mission log are in
`.temp/bulletholes-deep-20261114`.

The main thread used 1984 ms CPU over an initial two-second window. In the
first 500 samples, 109 EBP chains contained `Impact`, 106 `CraftSurface`, 91
`DrawnSurface` and 79 `PoseSkin`. A second 700-sample capture found 124 Impact,
120 CraftSurface, 112 DrawnSurface and 105 PoseSkin chains. Killfeed's AtShot
and Capture also repeatedly reached inherited ODF reads. These counts overlap;
they are sampled stack observations, not exclusive CPU percentages. Candidate
stack words are recorded separately and are not treated as validated frames.

The existing draw counters reported 0.364 ms/callback in a 20-second window
(948 captured impacts) and 3.803 ms/callback in a later 30-second window
(4627 captures and about 3687 marks drawn/callback). A third window averaged
1.553 ms/callback. Callback frequency is not a game-FPS measurement. The closed
log recorded 45606 captures, 33828 craft-hull holes and 2.29 ms average elapsed
Draw time, with a 44 ms maximum. Counters measure elapsed time around Draw,
not pure CPU execution. Model file reads totalled only 117.6 ms over the match.

## Changes

- Skinning computes a shared vertex once per snapshot instead of once for
  every adjacent triangle. Triangle coordinates, bounds, validity and maximum
  displacement match the frozen original implementation exactly.
- Impact surfaces reuse an exact validated bone snapshot for the same full
  handle and immutable source model. Every lookup still reads and validates
  native matrices. Animation changes rebuild; missing poses refuse. Storage
  is bounded to 32 entries and 16 MiB of geometry/entry storage plus map nodes.
- IEEE float classification avoids repeated out-of-line x86 CRT calls while
  preserving finite-value, magnitude and memory-protection checks.
- Killfeed caches immutable ODF fields, including missing fields, within a
  mission. Player names, actual equipped slots and shot attribution remain live.
- Repeated hits in one small surface cell refresh one stable scar rather
  than stacking thousands of indistinguishable overlays. Faces, parents,
  categories and skin triangles remain distinct. Retained position, seed and
  geometry stay fixed, avoiding replacement flicker. Production scar storage
  is bounded to 16384 unique marks, respecting a lower configured limit.
- Cosmetic capture permits two events per metre cell/profile/quarter-second,
  and 128 total per quarter-second. Rejection happens before scene tracing or
  skinning; native explosions, damage, particles and simulation still execute.
  Fixed hash storage can admit more per-cell samples on collisions, while the
  total quota stays bounded. This deliberately samples dense fire rather than
  promising one scar for every bullet.
- Mark opacity fades smoothly from one to three pixels across and over the
  final quarter of its configured range. Generous whole-object bounds include
  both known deploy shapes and motion slack, allowing offscreen and distant
  tiny details to skip bone work. Unknown model bounds retain the ordinary
  path. This bound is a practical guard for installed models, not a proof for
  arbitrarily displaced bones in unknown third-party animations.

The one-pixel cutoff and opacity threshold avoid submitting effectively
invisible geometry. Large nearby scars retain full appearance. Existing native
Overlay metal blending has its original inability to represent general alpha
fading; tiny details still disappear below the visibility cutoff.

## Validation and limits

The recording Draw oracle retains its exact near/detail material, triangle,
XYZ/RGBA/UV comparison against the old renderer. New real-Draw cases separately
verify smooth opacity, whole-holder rejection before bones and intersecting
view bounds. Storage cases verify repeated-hit stability, age refresh, deletion,
expiry, recycling and the production cap. Capture tests verify dense and global
quotas, reset and invalid inputs.

MeshSkin tests compare 28 installed models over five changed poses with the
frozen original surface builder, exercise cache invalidation/lifetime/bounds,
and compare the float classifier against CRT over special encodings and 100000
deterministic random encodings. A real 2498-triangle Scion tank fixture measured
520.9 us per original face-based build, 185.4 us with shared vertices and 1.004 us
for an unchanged cached surface before classifier changes. With the faster
classifier, a same-run diagnostic measured 198.35 / 97.05 / 0.500 us respectively.
The frozen face loop in that later run shares the improved vertex classifier;
the measurements must not be presented as a controlled before/after FPS ratio.
Native bone reads, casts and the rest of Impact are outside that surface-cache
microbenchmark.

Full-game FPS after these changes still needs a matching gameplay comparison.
Visible marks retain measurable rendering cost. The purpose is predictable,
small cosmetic work while keeping visible evidence of the battle.
