# Free-eye per-frame camera update at `0x11642f`

The [coverage ledger](COVERAGE.md) lists this body in the gap because it carries no module binding, no
string operand and no direct caller. Its identity comes from the view-mode registration table
contracted in [CORE-VIEWMODE.md](CORE-VIEWMODE.md): mode 10, `FREEEYE`, is registered by the stub at
`0x116be2`, and the fifth code argument that stub pushes is `0xef642f` in `0x11642f`. The same table
position for mode 0, `COCKPIT`, holds `0xef4430` in `0x114430`, the per-frame view commit documented in
[FRAME-VIEW-COMMIT-0x114430.md](FRAME-VIEW-COMMIT-0x114430.md). This body has that frame shape: it
integrates movement axes into a persistent eye target, clamps the target above a sampled height,
smooths it, integrates and smooths yaw and pitch, rebuilds the camera matrix from the smoothed angles,
restores the smoothed position, and hands the result to the camera transform commit.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Disassembly retained at `evidence/deep/coverage/capture-disassembly-0x11642f.txt` (346 lines),
census record at `evidence/deep/coverage/scout-t86-0x11642f.json`.
Regenerate both with `python evidence/deep/coverage/scout-capture.py --ticket T-86 --rva 0x11642f`.

<!-- procedure-contracts: 0x11642f -->

## Contract

#### `0x11642f` — free-eye per-frame camera update (1,686 bytes)

Inventory name `FUN_00ef642f`; body SHA-256 `cde7d8619e5a9a8bc2d0310f26524aa00f97160342761984735965099eb07af1`;
346 decoded instructions over 1,686 bytes (every byte decodes, no undecoded remainder); 7 direct `call`
instructions over 6 distinct targets plus one indirect call through `[0x11337dc]`; 29 conditional
jumps, 12 direct jumps and one bare `ret` at `0xef6ac4`. No string operand, 20 stack-memory operands and
49 in-image immediates. No direct caller in the linear sweep: the body is reached through the mode
record rather than from another decoded body.

**Calling convention (pinned).** Plain no-argument entry: nothing is read from `[ebp + 8]`, `ECX` is not
read before it is written, `and esp, -16` plus `sub esp, 0x58` reserve the frame, and the exit is a bare
`ret` with no stack cleanup. `EDI` carries the camera object from `0xef643f` to the end; `ESI` carries
the camera's matrix base, `camera + 0x50`. Both are saved and restored.

**Registration and neighbours (pinned).** The `FREEEYE` stub pushes `4`, `0xef6ba6`, `0xef641f`,
`0xef6ac5`, `0xef642f`, `0xef6420`, then the mode value `10` and the name at `0x1196634`, and calls the
record constructor at `0xef749c` (`0xef6be2`–`0xef6c0d`). The constructor stores the six arguments at
`+0x14` through `+0x28` of the 0x2c-stride entry. The third code argument, `0xef641f`, is a single `ret`
(a no-op); the sixth, `0xef6420`, clears `[0xb6cdf68]` and the byte at `[0x128a0c3]` before returning.
`[CORE-VIEWMODE.md]` records the table and explicitly leaves open which of the five pointers the engine
calls per frame, so the per-frame reading is the cross-mode position of this argument, not an observed
schedule.

**Frame setup and preset (pinned).** The frame delta is read from the renderer object:
`[0x12a8e18] + 0xa8` at `0xef6438`–`0xef644d`, the same field and use as the cockpit frame commit. The
camera object is `[0x13dc298]`; `or [camera + 0xfc], 5` at `0xef6453` sets the same two bits the commit
sets. The matrix base is `camera + 0x50`, so the camera position is `camera + 0x80`, `+0x84`, `+0x88`
(row 3 of the transform in [CORE-CAMERA.md](CORE-CAMERA.md)). A preset row is
`0x1179638 + (signed byte [0x126d996]) * 0x1c` (`0xef645d`–`0xef6467`) and its address is cached at
`[0xb65b45c]`. Two rows decode as a coherent preset: index 0 holds `30, 15, 15, 2, 1, 3, 3` and index 1
holds `6, 3, 3, 0.4, 0.2, 0.6, 0.6` (float32). The body uses `+0`, `+4` and `+8` for the three
translation axes and `+0xc`, `+0x10`, `+0x14`, `+0x18` for yaw and pitch coefficients. Which index the
setting byte names is not established here.

**Translation integration (pinned).** Two integer axes and two byte toggles feed a persistent vector at
`0x14b84c0`, `0x14b84c4`, `0x14b84c8`; the body never clears it, so it is accumulated state rather than
a per-frame temporary. The axis scale is `axis * (1/32768) * preset * dt`: the constant at `0x11fd09c`
is exactly `1/32768`, the reading of a signed 16-bit axis range, not a recovered input binding.

- `[0x15e62d8]` at `0xef6494`: when non-zero, the scaled value is applied along the camera's second row
  (`camera + 0x70`, `+0x74`, `+0x78`) and added to the target (`0xef64a6`–`0xef64fc`).
- `[0x15e62dc]` at `0xef651e`: when non-zero, `preset + 4` is applied along the camera's first row
  (`camera + 0x50`, `+0x54`, `+0x58`) and added (`0xef6528`–`0xef6572`).
- The byte `[0x126e1cc]` at `0xef657a` adds `preset + 8` times `dt` along the camera's third row
  (`camera + 0x60`, `+0x64`, `+0x68`); the byte `[0x126e1cd]` at `0xef65cd` subtracts the same term.

**Surface-height clamp and position smoothing (pinned).** At `0xef67aa` the body calls
`FUN_01051b54(&[esp+0x10], &[esp+0x14], 0, x, y, z)` with the target vector and takes the second output
float, adds `1.0` (`0x11fd27c`) and raises the target's Y to it when it is higher (`0xef67b1`–`0xef67cd`).
Existing pages read `FUN_01051b54` differently — [APC-LANDING-TICK-0x129784.md](APC-LANDING-TICK-0x129784.md)
as a world-position-to-sampled-height query and
[AIM-LEAD-SOLUTION-0x1f5388.md](AIM-LEAD-SOLUTION-0x1f5388.md) as an effect-id/path helper — so this body
establishes only that the second output is consumed as a height-like floor, not what the helper samples.
The position is then smoothed per component with `factor = dt * 5.0` (`0x11fd520`); when `0 <= factor <= 1`
the camera position becomes `old + (target - old) * factor`, otherwise it snaps to the target
(`0xef67d5`–`0xef6878`). The `1.0` clamp bound is `0x11fd27c`.

**Yaw and pitch (pinned).** The global dword `[0xb6cdf68]` selects the source of the two angular offsets.

- When it is positive, the key path runs: `[0xb640394]` equal to `0` subtracts `preset + 0xc` times `dt`
  from the yaw accumulator `[0xb65b450]`; equal to `[0x13dc278] - [0x13dc270] - 1` adds the same term.
  `[0xb640398]` does the same for pitch into `[0xb65b458]` with `preset + 0x10`, clamped below at
  `-pi/2` (`0x11fd834`) and above at `+pi/2` (`0x11fd344`). The four `0x13dc270`–`0x13dc27c` globals are
  read only as the first and last values of two ranges, so they are key-range endpoints, not angles.
- When it is not positive, the analog path adds `(int [0x15e62e0] * 1/32768) * preset + 0x14 * dt` to yaw
  and `(int [0x15e62e4] * 1/32768) * preset + 0x18 * dt` to pitch, with the same `-pi/2..+pi/2` pitch
  clamp (`0xef6966`–`0xef69eb`).

The smoothed angles live at `[0xb65b44c]` (yaw, target `0xb65b450`) and `[0xb65b454]` (pitch, target
`0xb65b458`). They use the same clamp-then-lerp shape with `factor = dt * 10.0` (`0x11fd588`,
`0xef69f3`–`0xef6a37`). The byte `[0x15e62f6]` at `0xef646c` selects whether the key path's enable dword
is toggled through `FUN_00ef6c0e`, called with `cl = ([0xb64032f] == 0)`: that helper writes `cl` to
`[0xb64032f]` and zero-extends it into `[0xb6cdf68]`, then tail-jumps to `0x10f479e`. Only those local
writes are established here.

**Shake stamp and amplitude (pinned).** After the vertical toggles, the settings object `[0x12a2ec0]`
gets `[+0xe] = 1`; its byte `[+0xd16]` is converted to float, scaled by `pi/180` (`0x11fd100`) and
reduced by `[0xb65b448]` (`0xef661e`–`0xef6650`). The difference is widened to double and passed through
the import slot `[0x11337dc]`; when the returned float is above `1e-4` (`0x11fd0a0`), the budget is
stored to both `[0xb65b448]` and `[0xb65b444]`, and `FUN_0109e180` is called with the camera in `ECX`
and the camera's `+0x3c0` and `+0x3c4` floats in `XMM1` and `XMM2` (`0xef6670`–`0xef6698`). Three gate
bytes then choose how `[0xb65b444]` is updated before a second call at `0xef6785`: `[0x126e1d4]` stores
the fresh budget, `[0x126e1d2]` decays the old value by `1 - dt` and clamps it at `pi/30` (`0x11fd164`),
and `[0x126e1d3]` scales it by `dt + 1.0` and caps it at `1.8326` (`0x11fd3b8`) and at the budget. No
gate means no second call. The import slot is the same unresolved slot the cockpit page records, so the
returned quantity is a time-derived float, not a named function.

**Matrix build and commit (pinned).** The camera position is copied to the stack at `0xef6a3f`–`0xef6a66`.
`FUN_00ffe6c0` is then called with `ECX` pointing at a stack matrix and `XMM1`/`XMM2` holding the
smoothed pitch and yaw (`0xef6a6c`); it returns a 4×4 that the body copies over `camera + 0x50` through
`+0x80` with eight `movups` instructions (`0xef6a74`–`0xef6a8e`). The saved position is written back to
`camera + 0x80`, `+0x84`, `+0x88` (`0xef6a92`–`0xef6aae`), so the new matrix supplies the orientation while
the smoothed position survives. `FUN_0109e5b0` is called with `ECX` = camera and the matrix base on the
stack (`0xef6ab3`); its bytes are the transform commit contracted in
[CORE-CAMERA.md](CORE-CAMERA.md) — that page prints the same body at `0x2be5b0`, which is its RVA in this
capture, while this page uses the capture VA `0x109e5b0`. The frame then closes through `FUN_00edb434`
with `ECX` = camera (`0xef6aba`); that body's head tests `[0x12fae50]` against `1`, `2` and `3`, the same
global state the cockpit page's post-commit finalisers branch on.

**What the bytes do not settle.** The setting byte `[0x126d996]` has no writer here, and which of the two
preset rows it selects is unestablished. The preset coefficients are multiplied by the frame delta, so
they are rates per delta unit; the unit of the delta is not named in this body. `[0x15e62d8]`,
`[0x15e62dc]`, `[0x15e62e0]` and `[0x15e62e4]` are read as signed 32-bit axis values by the `1/32768`
scale only. `[0x126e1cc]`, `[0x126e1cd]`, `[0x126e1d2]`–`[0x126e1d4]`, `[0x15e62f6]` and `[0xb64032f]`
are bytes with no writer in this body; whether they are settings flags, key states or both is not
established. `[0xb640394]` and `[0xb640398]` are compared only with `0` and with a derived last index, so
whether they hold key codes or slot numbers is unresolved. The contract of `FUN_01051b54` is contested by
two existing pages, as noted above. `FUN_00ffe6c0` receives two angles and an output pointer but its
matrix layout and which angle is yaw are not established here. `FUN_0109e180` is named by address and
argument shape only, as in the cockpit page. `FUN_00edb434` is read only in its head. The mode table
stores five code pointers, and no contracted body consumes them, so which position the engine invokes per
frame remains the cross-mode reading stated at the top. No procedure was executed and no camera value was
observed at runtime.

## Bound addresses

| VA | role |
|---|---|
| `0xef642f` | entry (no arguments) |
| `0xef6438`–`0xef644d` | renderer `[0x12a8e18]`, frame delta at `+0xa8` |
| `0xef643f`–`0xef6453` | camera `[0x13dc298]`, `or [camera + 0xfc], 5` |
| `0xef645d`–`0xef6473` | preset `0x1179638 + [0x126d996]*0x1c`, cached at `0xb65b45c` |
| `0xef647a`–`0xef6494` | key-path toggle through `FUN_00ef6c0e` |
| `0xef6494`–`0xef6572` | two analog axes into `0x14b84c0`/`4`/`8` |
| `0xef657a`–`0xef6616` | vertical byte add/subtract |
| `0xef661e`–`0xef678a` | time budget, `[0x11337dc]`, amplitude gates, two `FUN_0109e180` calls |
| `0xef678a`–`0xef6878` | `FUN_01051b54` height floor, position lerp |
| `0xef6871`–`0xef69eb` | key-range and analog yaw/pitch integration |
| `0xef69f3`–`0xef6a37` | yaw/pitch lerp at `dt * 10.0` |
| `0xef6a3f`–`0xef6a66` | save camera position |
| `0xef6a6c` | `FUN_00ffe6c0` matrix builder (`ECX` output, `XMM1`/`XMM2` angles) |
| `0xef6a74`–`0xef6aae` | copy 64-byte matrix to `camera + 0x50`, restore position |
| `0xef6ab3` | `FUN_0109e5b0` camera transform commit |
| `0xef6aba` | `FUN_00edb434` frame finaliser |
| `0x14b84c0`–`0x14b84c8` | persistent eye-target vector |
| `0xb65b444`, `0xb65b448` | shake stamp and amplitude |
| `0xb65b44c`, `0xb65b450` | smoothed and integrated yaw |
| `0xb65b454`, `0xb65b458` | smoothed and integrated pitch |
| `0xb6cdf68`, `0xb64032f` | key-path enable flag and its mirror byte |
| `0x1179638` | two-row preset table, stride `0x1c` |

## Regenerate

```
python evidence/deep/coverage/scout-capture.py --ticket T-86 --rva 0x11642f
python tools/coverage_ledger.py
```
