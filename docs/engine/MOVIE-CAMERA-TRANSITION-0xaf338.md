# Movie camera transition tick at `0xaf338`

The [coverage ledger](COVERAGE.md) ranks this body first in the remaining gap. It is the per-tick
camera transition for a movie scene: the body is handed a 0x154-byte scene record in `ECX`, reads the
transition duration, mode and the two endpoints, and drives the camera from the start pose to the end
pose while a frame counter advances. `PlayMovie` (`0xb01fe`) and `PlayMove` (`0xb02fc`) are its only
direct callers, which is what fixes its role as the playback side of the movie subsystem rather than a
generic interpolator.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Disassembly retained at `evidence/deep/coverage/capture-disassembly-0xaf338.txt` (362 lines),
census record at `evidence/deep/coverage/scout-t78-0xaf338.json`.
Regenerate both with `python evidence/deep/coverage/scout-capture.py --ticket T-78 --rva 0xaf338`.

<!-- procedure-contracts: 0xaf338 -->

## Contract

#### `0xaf338` — movie camera transition tick (1,700 bytes)

Inventory name `FUN_00e8f338`; body SHA-256 `94131312dc35b96fd97d50f7f0d50ee18c464a2a9087e1e569d466e042d09074`;
362 decoded instructions over 1,700 bytes (every byte decodes); 15 direct calls over 10 targets, no
indirect call, no string operand, 33 image-address immediates. Direct callers are `PlayMovie`
(site `0xb02ee`) and `PlayMove` (site `0xb032d`). Entry convention is fastcall: `ECX` is the scene
record, saved to `ESI` at `0xe8f347`; there is no stack argument and the body returns with a bare
`ret` at `0xe8f9db`.

**Record fields read.** `+8` is the transition duration as a float; `+0x4c` is a mode byte; `+0xa0`
and `+0xb8` are two three-float endpoints; `+0xac` and `+0xc4` are the orientation blocks that
`FUN_00ffe843` turns into 4×4 matrices; `+0x114` is a post-transition flag tested on every exit.
`+4` is written here and holds the per-transition rate (`0xe8f40e`, `0xe8f548`).

**Global state.** `0x186004d` is the playback phase: `0` means "armed, not started", `1` means
"running", anything else returns immediately (`0xe8f34a`–`0xe8f38d`). `0x186004e` is the "advance to
next scene" flag cleared on a completed tick (`0xe8f867`, set again at `0xe8f9c6`). `0x186004f` is the
"transition initialized" byte written after the first construction path (`0xe8f654`). `0x186206c` is
the tick counter, incremented by exactly `1.0` at `0xe8f4fe` and `0xe8f85f` and zeroed at `0xe8f9bf`.
`0x186a5b4` holds the camera handle fetched through `GetHandle`. `0x1498314` and `0x149871c` are the
two three-float vectors handed to `SetCameraPosition`; `0x1498728`, `0x149872c` and `0x1498730` are the
per-tick position step. `0x12469a0` and `0x12469e0` are two cached 4×4 matrices (0x40 bytes each).

**Label gate (`0xe8f34a`–`0xe8f38b`).** When the phase byte is non-zero the body compares it with `1`
and returns when it is not `1`. For phase `0` it first requires `[record+8] > 1e-4` (constant at
`0x11fd0a0`); a non-positive duration resets the tick counter, stores phase `0` and returns `0`
through `0xe8f678`. It then derives a one-bit mode from `[record+0x4c]`: zero stays `0`, non-zero
becomes `1` (`sbb eax, eax` / `or eax, 1`, `0xe8f372`–`0xe8f374`).

**Mode 0 construction (`0xe8f38b`–`0xe8f506`).** The three differences between the endpoint at
`+0xb8` and the start point at `+0xa0` are squared and summed, and the square root is taken through
the CRT import at `0xe8f3c5`. When the distance exceeds `1e-4` the rate is `distance / duration`
(`0xe8f3e5`); otherwise it is `duration * 0.1` (`0xe8f3ec`–`0xe8f3f1`, constant `0x11fd15c`). The
rate is multiplied by `[0x12a8e18] + 0xc8` and stored at `+4` (`0xe8f3f9`–`0xe8f40e`). Two matrices
are then built by `FUN_00ffe843` — one from `+0xac` with the point at `+0xa0`, one from `+0xc4` — and
copied to `0x12469a0` and `0x12469e0` (`0xe8f413`–`0xe8f491`). Two rows are extracted into
`0x149871c..0x1498724` (from the first matrix at `+0x20`) and `0x1498314..0x149831c` (from the first
matrix at `+0x30`, `0xe8f498`–`0xe8f4e5`), those two vectors are committed through
`SetCameraPosition`, the tick counter advances by `1.0`, and the initialized byte is set (`0xe8f4e5`–
`0xe8f654`). Which of the two extracted rows is the translation and which the orientation is not
settled here; [CORE-CAMERA.md](CORE-CAMERA.md) records the setter's own split without resolving the
row convention.

**Mode 1 construction (`0xe8f50b`–`0xe8f652`).** The endpoint delta (`+0xb8` minus `+0xa0`) is stored
at `0x1498314..0x149831c`; one over the duration (`1.0 / [record+4]`, constant `1.0` at `0x11fd27c`)
scales it into `0x1498728..0x1498730`. `GetHandle` stores its result at `0x186a5b4` and
`GetPosition(handle, &vec)` returns the camera's current point. The vector from the start point to
that point is normalized by the fast inverse square root at `0xe8f593` (magic `0x5f375a86`, one
Newton step) and stored at `0x149871c..0x1498724`; the body then commits it with `SetCameraPosition`
and returns with the initialized byte set.

**Tick: interpolate (`0xe8f68b`–`0xe8f876`).** With phase `1`, `[record+4]` is compared against the
tick counter. While the counter is lower, an uninitialized transition calls the matrix interpolation
`FUN_00ded9ea` with the two cached matrices, copies six floats of the result to the camera vectors and
commits them (`0xe8f6b3`–`0xe8f728`). An initialized transition instead reads the live camera through
`GetCameraPosition(0x1498314, 0x149871c)`, adds the stored per-tick step to the first vector, samples
the handle position, and re-normalizes the second vector with the same fast inverse square root
(`0xe8f72d`–`0xe8f84f`). Both paths advance the counter by `1.0` and clear the advance flag.

**Tick: finish (`0xe8f87b`–`0xe8f9d6`).** When the counter reaches the rate the body snaps to the end
pose. An uninitialized transition copies the cached end-matrix rows (`0x1246a00`, `0x1246a10`) to the
camera vectors (`0xe8f884`–`0xe8f8d8`); an initialized one takes the live camera position and applies
the same inverse-square-root renormalization (`0xe8f8dd`–`0xe8f9b0`). Both then commit through
`SetCameraPosition`, zero the tick counter, set the advance flag to `1`, and store phase `0`
(`0xe8f9b8`–`0xe8f9d3`).

**Common tail (`0xe8f654`–`0xe8f686`).** Every non-reset path stores `al` into `0x186004f`, calls
`FUN_00ef4347` (the camera reset/commit recorded in `evidence/deep/coverage/capture-disassembly-0x114347.txt`),
tests `[record+0x114]` and calls `FUN_00ecef02(0, 1)` when it is set, then returns `1`. The
duration-reset path at `0xe8f678` clears the tick counter and returns `0`.

**What the bytes do not settle.** The body never names the scene, the movie or the camera class: the
record arrives from `PlayMovie`/`PlayMove`, and no string operand identifies the subsystem. `+8` is a
duration by its role in the rate computation, but its unit is not proven (the counter is a whole-number
tick count, so `duration` and the tick counter are dimensionally paired, not necessarily seconds). The
row convention of the two cached matrices is unresolved. `FUN_00ffe843`, `FUN_00ded9ea`,
`FUN_00ecef02` and `FUN_00ef4347` are named by address and observed argument shape only; their own
contracts are outside this body. The flag at `+0x114` is tested but never set here.

## Bound addresses

| VA | role |
|---|---|
| `0xe8f338` | entry (`ECX` = 0x154-byte scene record) |
| `0xe8f33e`–`0xe8f34c` | phase byte `0x186004d` |
| `0xe8f352`–`0xe8f35e` | duration `[record+8]` vs `1e-4` (`0x11fd0a0`) |
| `0xe8f364`–`0xe8f385` | mode bit from `[record+0x4c]` |
| `0xe8f38b`–`0xe8f3c5` | endpoint distance, `sqrt` through `[0x11337d8]` |
| `0xe8f3e5`, `0xe8f3ec` | rate `distance/duration`, else `duration*0.1` (`0x11fd15c`) |
| `0xe8f3f9`–`0xe8f40e` | rate × `[0x12a8e18]+0xc8`, stored at `+4` |
| `0xe8f413`, `0xe8f455` | `FUN_00ffe843` — build the two 4×4 matrices |
| `0xe8f426`–`0xe8f4ab` | copy matrices to `0x12469a0`, `0x12469e0` |
| `0xe8f498`–`0xe8f4d5` | extract rows into `0x149871c`, `0x1498314` |
| `0xe8f4e5`, `0xe8f64a`, `0xe8f852`, `0xe8f9ba` | `SetCameraPosition` |
| `0xe8f4fe`, `0xe8f85f` | tick counter `0x186206c += 1.0` |
| `0xe8f50b`–`0xe8f55f` | mode 1 endpoint delta and per-tick step |
| `0xe8f577`, `0xe8f588` | `GetHandle` → `0x186a5b4`, `GetPosition` |
| `0xe8f593`, `0xe8f792`, `0xe8f8fa` | fast inverse square root, magic `0x5f375a86` |
| `0xe8f6bc`–`0xe8f6ce` | `FUN_00ded9ea` — matrix interpolation |
| `0xe8f72f`, `0xe8f8df` | `GetCameraPosition` |
| `0xe8f654` | initialized byte `0x186004f` |
| `0xe8f659` | `FUN_00ef4347` — camera reset/commit |
| `0xe8f66d` | `FUN_00ecef02(0, 1)` when `[record+0x114]` is set |
| `0xe8f678` | duration-reset path |
| `0xe8f867`, `0xe8f9c6` | advance flag `0x186004e` |
| `0xe8f9bf`, `0xe8f9cd` | tick counter and phase reset |

## Regenerate

```
python evidence/deep/coverage/scout-capture.py --ticket T-78 --rva 0xaf338
python tools/coverage_ledger.py
```
