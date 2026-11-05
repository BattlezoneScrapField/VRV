# Stepped trail-effect emitter tick at `0x1f65d4`

The [coverage ledger](COVERAGE.md) ranks this body in its gap because it carries no `__FILE__` literal, no
module-binding string and no direct caller, so attribution does not place it and its evidence is numeric.
It is a per-tick *effect-trail emitter* over an `ECX`-passed entity record: a countdown gates the tick, a
float accumulator is advanced by the frame delta, an arming step decides how many effect instances to
emit, and the body then walks that count downwards — one object per iteration, each placed by a matrix
built from two context floats, scaled by a height-derived factor, given a lifetime clamp, and stepped by a
fixed distance until the count reaches zero.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Disassembly retained at `evidence/deep/coverage/capture-disassembly-0x1f65d4.txt` (396 lines),
census record at `evidence/deep/coverage/scout-t76-0x1f65d4.json`.
Regenerate both with `python evidence/deep/coverage/scout-capture.py --ticket T-76 --rva 0x1f65d4`.

<!-- procedure-contracts: 0x1f65d4 -->

## Contract

#### `0x1f65d4` — stepped trail-effect emitter tick (1,720 bytes)

Inventory name `FUN_00fd65d4`; body SHA-256 `96d1627ee80c4c252ac52c7cd203698a2c9e021387c25bd84d048556742d1f78`;
396 decoded instructions over 1,720 bytes (every byte decodes — no undecoded remainder); 31 `call`
instructions, all direct, over 21 distinct targets; 1 conditional jump, 0 direct jumps (the body falls
through its state machine), and one bare `ret 4` at `0x1f6c89`. No string operand, 10 distinct immediate
values, 92 image-address operands. No direct caller in the linear decode and no `__FILE__` literal: the
body is a virtual-method-style tick, so which class owns it is not established from the bytes.

**Calling convention (pinned).** Fastcall pointer entry: `ECX` is the owning entity record, saved to
`EDI` at `0x1f65f3`. One stack argument at `[ebp + 8]` is the per-frame context; its first dword `[arg0]`
is the float delta time (`movss xmm0, [eax]` at `0x1f65f9`) and the same pointer is saved to the
`[esp+0x2c]` slot at `0x1f65f5`. The frame is `and esp, -16` + `sub esp, 0x1c8`; the stack cookie from
`[0x123c034]` is stored at `[esp+0x1c4]` and checked by `0xe52e4c` (`__security_check_cookie`) after
`xor ecx, esp` at `0x1f6c7f`. `ESI` carries the context object `[edi + 0x4a0]` (`0x1f6604`); `EBX` is not
used.

**Control fields read here.** `+0x444` is a one-shot "active" byte tested at entry (`0x1f6613`) and
cleared on every exit (`0x1f6c64`); `+0x4a0` the context object; `+0x4a4` the owning controller object read
for the emission time threshold `+0x614`; `+0x430` a optional target object whose `+0x2e8` bit `0x40`
selects the emitter flags; `+0x2e0` an id field masked with `0xfffff`; `+0x41c` an emitter/transform source
read at `+0x90`; `+0x428` and `+0x42c` two handle fields released through `0x1001efa`.

Trail state: `+0x4b0` a float accumulator, `+0x4b4` a float countdown, `+0x4b8` the current height along
the trail, `+0x4bc` the remaining emission count, `+0x4c0` the accumulator step, `+0x4c4` a cursor index,
`+0x488` the cursor value that re-arms a burst, `+0x48c` the cursor wrap modulus, and `+0x4c8` the created
object handle, released through `0xed3a43` and validity-tested through `0xed36c4`.

Context fields: `+0x614` the emission time threshold, `+0x618` a gate byte, `+0x658` the object type
handle, `+0x6d0` the arming mode selector, `+0x730`/`+0x734`, `+0x738` the per-emission height step,
`+0x73c` the emission count, `+0x740`/`+0x744` two matrix parameters, `+0x789`/`+0x790` toggles and
`+0x78c` a suppression counter. Frame-context fields: `+0x22` a mode byte, `+0x618` the emission gate,
`+0x658` the type handle, `+0x6d0` the arming mode, `+0x73c` the count and `+0x790` a second toggle.

**Entry gate (pinned).** `xmm1` is the delta time. When `[edi + 0x444]` is set, `[edi + 0x4b4]` is
decremented by the delta (`subss`, `0x1f6634`) and the tick returns through the common tail at `0x1f6c6b`
while the countdown stays positive (`ja 0xfd6c6b`); when it is clear, the countdown is reloaded from
`[context + 0x734]` (`0x1f664f`). The accumulator `[edi + 0x4b0]` then takes the delta (`addss`,
`0x1f6663`). A computed flag `al` is stored at `[esp+0x17]` and is set unless *both* `[arg0 + 0x22] == 0`
and `[edi + 0x430] != 0` (`0x1f6679`–`0x1f6692`): in other words the body suppresses object work only when
the frame asks for it and a target object exists.

**First construction path (pinned).** While the record is active and `al` is set, four gates must all
pass: `FUN_00fe493b(this) >= [0x4a4 + 0x614]` (`0x1f66b3`), `[arg0 + 0x618] != 0`, `[context + 0x78c] == 0`,
and the global pair `[0x123d734] == 1` or `[0x123d730] != 0` (`0x1f66dc`). A stale handle at `+0x4c8` is
validity-tested through `0xed36c4` and cleared. The owner used for creation is `[edi + 0x430]` when
present, otherwise `this` (`cmovne` at `0x1f6719`). When no handle exists, `0xed39ef([context + 0x658],
owner)` is called at `0x1f6732` and its result stored to `+0x4c8`; if `[arg0 + 0x790]` is set the handle is
released through `0xed3a43` and cleared (`0x1f6756`).

**Descriptor block and emission (pinned, two copies).** When the handle is still null the body zeroes a
`0x78`-byte block (`memset` import thunk `0xe5458d`, `0x1f6777`), initializes it with `0xdf0a16` (argument
`4`) and `0xdf09ec` (flag word `| 1` at `[esp+0x128]`), sets a flags field to `0x41` when bit `0x40` of
`[[edi+0x430] + 0x2e8]` is set (`cmovne` at `0x1f67b6`) and to `0` otherwise, and calls
`FUN_00ed314a(owner, block, &flags, context + 0x618, context->0x658)` at `0x1f67e1`. The returned handle
is stored to `+0x4c8`. The second copy at `0x1f69cf`–`0x1f6a99` performs the same sequence with the same
imports and the same `0x78`-byte block size for the emission pass.

**Arming the trail (pinned, two modes).** When the remaining count `[edi + 0x4bc]` is already zero and the
accumulator is non-negative, the body arms a burst. With `[arg0 + 0x6d0] != 0` (mode A) the count is taken
from `[arg0 + 0x73c]` only on the iteration where the cursor `[edi + 0x4c4]` equals `[edi + 0x488]`
(`0x1f6826`), the cursor is then advanced modulo `[edi + 0x48c]` (`0x1f685a`), and the accumulator is
reduced by `[edi + 0x4c0] / float([edi + 0x48c])` (`0x1f686c`). With `[arg0 + 0x6d0] == 0` (mode B) the
count is taken from `[context + 0x73c]` and the accumulator is reduced by `[edi + 0x4c0]` directly
(`0x1f687e`). Both modes set the height `[edi + 0x4b8]` to `accumulator - delta`.

**Emission loop (pinned).** The loop head is `0x1f695f`. It returns to the tail when the count is
non-positive (`0x1f6951`) or the height is negative (`0x1f6966`). The object id is
`([edi + 0x2e0] & 0xfffff) + [0x12a8e18]->0x60 + 2` (`0x1f693b`–`0x1f6972`); the time threshold is
re-tested against `[[edi+0x4a4] + 0x614]` and the count is zeroed when it has not been reached
(`0x1f6988`). A 4×4 matrix is built by `FUN_01096890` from `[edi + 0x41c]` with the scale
`1.0 - [0x12a8e18]->0xc8 * height` (`0x1f6ae9`–`0x1f6b19`; `1.0` is the constant at `0x11fd27c`), composed
with `FUN_00fe3b27(out, id, [context+0x740], [context+0x744])` and `FUN_01116630` (`0x1f6b40`), and the
`0x40` composed bytes are copied to the stack (`0x1f6b5c`–`0x1f6b8b`). `FUN_01022dea(matrix, [edi+0x430],
0)` creates the object (`0x1f6ba3`); when `[arg0 + 0x789] != 0` and the object's virtual `[vtable + 0x138]`
returns true, `FUN_00f36c88([[edi+0x430] + 0x570])` is passed to `FUN_01020f27` (`0x1f6bb9`–`0x1f6bd9`).
The created object's `+0x410` lifetime field is set to `min([0x12a8e18]->0xcc, height - delta)`
(`0x1f6bde`).

**Stepping and exit matrix (pinned).** Each iteration subtracts `[context + 0x738]` from the height,
decrements the count and repeats while it stays positive (`0x1f6c09`–`0x1f6c32`). Two other exits zero the
count and fall through: the time gate at `0x1f6c3a` and the inactive path at `0x1f6c43`. Every path then
clears `[edi + 0x444] = 0` (`0x1f6c64`) and converges on the tail at `0x1f6c6b`:
`push [esp+0x2c]` (the saved `arg0`), `ecx = edi`, `call 0xfe42bd`, then the cookie check and `ret 4`.
The countdown exit at `0x1f6647` is the one path that skips the state write at `0x1f6c64` and returns
straight through the tail.

**What the bytes do not settle.** No caller and no `__FILE__` literal pin the owning class. The effect
type is not named: `[context + 0x658]` is a handle whose meaning lives outside this body, and no string
literal identifies it. The four control-field offsets `+0x430`, `+0x444`, `+0x4a0` and `+0x4a4` match the
layout read in `AIM-LEAD-SOLUTION-0x1f5388.md`, but the block at `+0x4b0` is used here as scalars
(accumulator, countdown, height, count) rather than as the 3D point read there, so whether the two bodies
share one class is not settled by this body. `0xfe38a5`, `0xfe390a`, `0xfe392b`, `0xfe3b27`, `0xfe424e`,
`0xfe42bd`, `0xfe493b`, `0xed314a`, `0xed36c4`, `0xed39ef`, `0xed3a43`, `0xdf0a16`, `0xdf09ec`,
`0x1096890`, `0x1116630`, `0x1022dea`, `0x1020f27` and `0x1001efa` are named by address and observed
argument shape only; their contracts are not established from this body, and the two globals
`0x123d734`/`0x123d730` and `0x12a8e18` are read for gates and scale factors whose meaning is likewise
external.

## Bound addresses

| VA | role |
|---|---|
| `0xfd65d4` | entry (`ECX` = entity record, `[ebp+8]` = frame context) |
| `0xfd660e` | `FUN_00fe38a5(this, arg0)` — pre-tick hook |
| `0xfd6623`–`0xfd6655` | countdown gate; reload from `[context+0x734]` |
| `0xfd6663` | accumulator `[edi+0x4b0] += delta` |
| `0xfd6679`–`0xfd6692` | `al` = suppress-object-work flag |
| `0xfd66ae` | `FUN_00fe493b(this)` — emission time sample |
| `0xfd66b3` | threshold `[[edi+0x4a4]+0x614]` |
| `0xfd66ff`, `0xfd69dc` | `FUN_00ed36c4` — handle validity |
| `0xfd6732` | `FUN_00ed39ef([context+0x658], owner)` — handle creation |
| `0xfd6756`, `0xfd68c9`, `0xfd6a1b`, `0xfd6c58` | `FUN_00ed3a43` — handle release |
| `0xfd6777`, `0xfd6a38` | `memset` thunk `0xe5458d`, `0x78`-byte descriptor block |
| `0xfd6788`, `0xfd6a49` | `FUN_00df0a16` — descriptor initializer |
| `0xfd679b`, `0xfd6a52` | `FUN_00df09ec` — descriptor initializer |
| `0xfd67e1`, `0xfd6a91` | `FUN_00ed314a` — emit path, twice |
| `0xfd6826` | cursor re-arm comparison against `[edi+0x488]` |
| `0xfd686c` | arming step `[edi+0x4c0] / [edi+0x48c]` |
| `0xfd6930` | `FUN_00fe390a(this)` — post-arm hook |
| `0xfd693b`–`0xfd6972` | id = `([edi+0x2e0] & 0xfffff) + [0x12a8e18]->0x60 + 2` |
| `0xfd6b19` | `FUN_01096890` — scale matrix, `1.0 - [0x12a8e18]->0xc8 * height` |
| `0xfd6b40` | `FUN_00fe3b27` — matrix from `[context+0x740]`/`[context+0x744]` |
| `0xfd6b4f` | `FUN_01116630` — matrix composition |
| `0xfd6ba3` | `FUN_01022dea` — object creation |
| `0xfd6bd9` | `FUN_01020f27` — attachment through `FUN_00f36c88` |
| `0xfd6be4`–`0xfd6c01` | lifetime `+0x410 = min([0x12a8e18]->0xcc, height - delta)` |
| `0xfd6c09`–`0xfd6c32` | height step `[context+0x738]`, count decrement, loop |
| `0xfd6c64` | `[edi+0x444] = 0` — every non-countdown exit |
| `0xfd6c6b` | common tail: `FUN_00fe42bd(this, arg0)` |
| `0xfd6c81` | `__security_check_cookie` import (`0xe52e4c`) |
| `0x11fd27c` | `1.0` constant |
| `0x123c034` | stack-cookie global |
| `0x123d730`, `0x123d734` | global emission gate pair |
| `0x12a8e18` | global read for `+0x60`, `+0xc8` and `+0xcc` |

## Regenerate

```
python evidence/deep/coverage/scout-capture.py --ticket T-76 --rva 0x1f65d4
python tools/coverage_ledger.py
```
