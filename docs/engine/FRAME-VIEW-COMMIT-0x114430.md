# Per-frame view commit and shake integrator at `0x114430`

The [coverage ledger](COVERAGE.md) ranks this body in its gap because it carries no `__FILE__` literal, no
module-binding string and no direct caller, so attribution does not place it and its evidence is numeric.
It is the frame-side *view commit*: the body pulls the world object, asks it through a virtual slot for a
view object, takes that view's camera-source child, and — when the world is in the camera mode the body
tests for and two global gates allow it — rebuilds the frame's view transform from two angle fields,
integrates a decaying shake offset over bounded sub-steps, composes the result into the global view
matrix, multiplies in the camera-source transform, and hands the composed 4×4 to the camera commit
documented in [CORE-CAMERA.md](CORE-CAMERA.md). It then advances a per-frame dword through three toggles
and closes the frame through two finalisers.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Disassembly retained at `evidence/deep/coverage/capture-disassembly-0x114430.txt` (319 lines),
census record at `evidence/deep/coverage/scout-t77-0x114430.json`.
Regenerate both with `python evidence/deep/coverage/scout-capture.py --ticket T-77 --rva 0x114430`.

<!-- procedure-contracts: 0x114430 -->

## Contract

#### `0x114430` — per-frame view commit and shake integrator (1,704 bytes)

Inventory name `FUN_00ef4430`; body SHA-256 `e27dc4c75e1e51c7c8af8f5a853e16c861f29e05ace556fde8ebe468d767e27f`;
319 decoded instructions over 1,704 bytes (every byte decodes — no undecoded remainder); 16 direct `call`
instructions over 12 distinct targets plus 2 indirect calls; 13 conditional jumps, 3 direct jumps and one
bare `ret` at `0xef4ad7`. No string operand, 83 stack-memory operands and 32 in-image immediates. No direct
caller in the linear decode and no `__FILE__` literal: the body is reached as a frame callback rather than
from another decoded body, so which system schedules it is not established from the bytes.

**Calling convention (pinned).** Plain no-argument `cdecl`/`fastcall`-free entry: `ECX` is not read before
it is written, nothing is taken from `[ebp + 8]`, and the exit is a bare `ret` with no stack cleanup.
`and esp, -16` + `sub esp, 0x168`; the stack cookie from `[0x123c034]` is stored at `[esp+0x164]` and
checked through `0xe52e4c` (`__security_check_cookie`) after `xor ecx, esp` at `0xef4acd`. `ESI` carries
the camera object `[0x13dc298]` from `0xef4497` to the end; `EDI` carries the world object.

**Frame source (pinned).** The world pointer is `[0xb684bfc]`, copied to `[0xb65b6cc]` at `0xef4452`
before any null test. A null world exits at `0xef4ac4`. The body then calls the world's virtual slot
`[vtable + 0x88]` at `0xef4464` and keeps the result at `[esp+0x20]`; a null or the virtual's zero result
exits. That view's `[+0x188]` is a second object kept at `[esp+0x24]`; a null exits. All three exits share
the cookie-checked tail.

**Mode gates (pinned).** `[world + 0x2ec]` must equal `1` (`cmp`/`jne 0xef4903` at `0xef448a`), and the
settings object `[0x12a2ec0]` must have a non-zero byte at `+0xcb9` (`cmp`/`jbe 0xef48ff` at `0xef44bd`).
Failing either takes the identity path at `0xef4903`. A third gate, the byte at `0x126c378`
(`0xef44c3`), selects whether the shake integration runs at all: when it is zero the body jumps straight
to the composition at `0xef48ad`.

**Transform source and angles (pinned).** `[0x14b8460]` is copied into the stack matrix at `[esp+0xa0]` by
`FUN_00df76a7` (`0xef44dc`), a 48-byte initialiser that clears rows `+0x0c`, `+0x1c`, `+0x2c`, `+0x30`,
sets `+0x3c = 1.0` and hands the stack object to `0x1116d50`. Two angles drive the rebuild, both read from
the view object: `[view + 0x170] * [0x11fd804]` and `[view + 0x174] * [0x11fd7fc]`. Each is passed to both
members of a float trig pair — `0x3372a0` through the CRT slot `0x11337c4` and `0x33727f` through
`0x11337bc`, each a `cvtss2sd`/`call`/`fstp`/`movss` wrapper — so the body holds two cos/sin pairs. Which
slot is `sin` and which is `cos` is not settled here; the pair is only ever consumed as a two-axis basis
at `0xef4560`–`0xef46f8`, where one member is sign-flipped through `[0x11ff180]`.

**Shake integration (pinned, bounded sub-steps).** The renderer object `[0x12a8e18]` supplies both the
frame delta at `[+0xa8]` (stored `[esp+0x3c]`) and a time budget at `[+0xcc]` (`0xef456d`). When the
budget is above `[0x11fd04c]` the body enters the loop head at `0xef45db` and integrates in sub-steps:
per iteration it clamps the remaining time with `minss [0x11fd15c]`, builds the basis from the two trig
pairs scaled through `[0x11fd1d4]`, `[0x11fd140]`, `[0x11fd588]` and `[0x11fd5d8]`, mixes in the world
fields `+0x338`–`+0x34c` and `+0x50`–`+0x78`, and multiplies through `[0x11fd810]`. Each sub-step writes
the 3-float offset `0x14b8470`, `0x14b8474`, `0x14b8478` (`0xef4777`–`0xef47b3`), calls `FUN_00ed886e`
with those three floats and a stack output (`0xef47bb`), copies the 64 bytes it returns into the stack
matrix, adds the delta to the offset, and repeats while the remaining time is positive
(`comiss`/`ja 0xef45db` at `0xef4869`). The globals are therefore the persistent shake offset that every
frame advances, not a per-call temporary.

**Composition and commit (pinned).** After the loop (or on the `0x126c378 == 0` path) the body multiplies
`0x14b8460` by the stack matrix with `FUN_011170b0` (`0xef4899`) and writes the result back to
`0x14b8460`; then `FUN_01116ea0` (`0xef48c7`) folds `0x14b8460` into the global view matrix `0x14b8450`
with the float constant at `0x126c8dc` as its third operand. The camera-source object `[esp+0x24]` is
advanced by `0x90` (`0xef48e6`) — that is the source's own 4×4 block — and `FUN_01116630` multiplies it
into a stack matrix at `[esp+0x120]` (`0xef48f3`). The result reaches `FUN_0109e5b0` with `ECX` = the
camera object (`0xef493c`): the commit contracted in [CORE-CAMERA.md](CORE-CAMERA.md), which stores 64
bytes at `[camera + 0x50]` and sets the vtable slot `+0x18`. The identity path at `0xef4903` skips all of
that: it zeroes `0x14b8470`–`0x14b8478`, stores the constant at `0x11fdad0` into both `0x14b8450` and
`0x14b8460`, and commits `[esp+0x24] + 0x90` unchanged.

**Per-frame dword (pinned, three toggles).** After the commit the settings object gets `[+0xe] = 1` and
its byte `[+0xd16]` is converted to float and scaled by `[0x11fd100]` to form a budget (`0xef494c`–
`0xef4962`). The body subtracts `[0xb65b40c]` from it, widens to double, calls through the import slot
`[0x11337dc]`, and compares the float result against `[0x11fd0a0]` (`0xef4988`–`0xef4991`). When it is
above that constant, `[esp+0x24]` is stored to both `0xb65b40c` and `0xb65b408` and `FUN_0109e180` is
called with the camera object, its `+0x3c0` and `+0x3c4` floats and that dword (`0xef49ab`–`0xef49bb`).
Three global bytes then select the alternative paths: `0x126e1d4` stores the budget-derived value
directly (`0xef49d2`–`0xef49e8`), `0x126e1d2` decays `[0xb65b408]` by `1 - delta`, clamps at
`[0x11fd164]` and caps at the budget (`0xef4a0e`–`0xef4a3a`), and `0x126e1d3` scales it by
`delta + [0x11fd27c]` and caps it at `[0x11fd3b8]` and the budget (`0xef4a67`–`0xef4a9e`). All three
converge on a second `FUN_0109e180` call at `0xef4ab3` with the same camera-object arguments.

**Frame close (pinned).** `FUN_00edb754` (`0xef4ab8`) is the frame finaliser: its first instructions
re-read `[0xb684bfc]`, re-store `[0xb65b6cc]` and clear `[0x65ff3f4]`. `FUN_00edb57a` (`0xef4abf`) then
runs with `ECX` = the camera object and branches on the global state `[0x12fae50]` (values `1` and `2`
are tested in its head). Both are named by address and observed argument shape only.

**What the bytes do not settle.** The body reuses one dword for two incompatible purposes: at `0xef48e6`
it adds `0x90` to `[esp+0x24]` and passes it as the camera source's 4×4 address, while at `0xef4993` the
same dword is loaded with `movss` into a float register, stored into `0xb65b40c`/`0xb65b408` and passed
to `FUN_0109e180`. Whether those two globals are float state, an identity stamp or something the compiler
merged is not resolved by these bytes, and the subtraction at `0xef4968` reads the previous frame's value
of the same dword. The owning class is not pinned: no caller, no `__FILE__` literal, and the only virtual
call is through `[vtable + 0x88]`, whose slot-to-class binding is not established here. Which of the trig
wrappers is `sin` is unresolved for the same reason. The three toggle globals `0x126e1d2`–`0x126e1d4` are
read as bytes only; nothing in the capture names what enables them. `0x3372a0`, `0x33727f`, `0x336ea0`,
`0x336630`, `0x3370b0`, `0x2be180`, `0xed886e`, `0xedb754` and `0xedb57a` are named by address and
observed argument shape only; their contracts are not established from this body. `0x11337dc` is an
import slot whose name is not resolved on this page.

## Bound addresses

| VA | role |
|---|---|
| `0xef4430` | entry (no arguments; `[0xb684bfc]` = world) |
| `0xef4452` | `[0xb65b6cc] = world` |
| `0xef4464` | virtual call `[vtable + 0x88]` — world to view |
| `0xef4478`–`0xef4484` | `[view + 0x188]` camera source, null exits |
| `0xef448a` | mode gate `[world + 0x2ec] == 1` |
| `0xef4491`–`0xef44a5` | `[0x12a8e18] + 0xa8` frame delta |
| `0xef44b6`–`0xef44bd` | settings byte `[0x12a2ec0] + 0xcb9` |
| `0xef44c3`–`0xef44ca` | shake gate byte `0x126c378` |
| `0xef44dc` | `FUN_00df76a7` — 4×4 initialiser from `0x14b8460` |
| `0xef44e1`–`0xef4543` | angles `[view+0x170] * [0x11fd804]`, `[view+0x174] * [0x11fd7fc]` |
| `0xef44f7`, `0xef452d` | `0x3372a0` — trig wrapper through `0x11337c4` |
| `0xef4508`, `0xef453e` | `0x33727f` — trig wrapper through `0x11337bc` |
| `0xef4560` | `xorps [0x11ff180]` — sign flip of one trig member |
| `0xef456d` | time budget `[0x12a8e18] + 0xcc` |
| `0xef45db` | sub-step loop head |
| `0xef4604`–`0xef473d` | world basis fields `+0x338`–`+0x34c`, `+0x50`–`+0x78` |
| `0xef4777`–`0xef47b3` | shake offset globals `0x14b8470`/`0x14b8474`/`0x14b8478` |
| `0xef47bb` | `FUN_00ed886e` — 4×4 from the offset vector |
| `0xef4869`–`0xef4876` | remaining-time test, `ja 0xef45db` |
| `0xef4892`–`0xef48a6` | `FUN_011170b0` — `0x14b8460` multiplied by the stack matrix |
| `0xef48c7` | `FUN_01116ea0` — folded into `0x14b8450` with `0x126c8dc` |
| `0xef48db` | `FUN_00df76a7` — second initialiser |
| `0xef48e6` | camera source `+0x90` 4×4 address |
| `0xef48f3` | `FUN_01116630` — source transform multiplied in |
| `0xef4903`–`0xef4932` | identity path: offsets zeroed, `0x11fdad0` into both matrices |
| `0xef493c` | `FUN_0109e5b0` — camera commit (`ECX` = camera) |
| `0xef4948` | settings `[+0xe] = 1` |
| `0xef494c`–`0xef4962` | `[+0xd16] * [0x11fd100]` — frame budget |
| `0xef4968` | `budget - [0xb65b40c]` |
| `0xef4978` | import call through `[0x11337dc]` |
| `0xef4988`–`0xef4991` | compare against `[0x11fd0a0]` |
| `0xef49ab`–`0xef49b3` | `[0xb65b40c]` and `[0xb65b408]` written from `[esp+0x24]` |
| `0xef49bb` | `FUN_0109e180` — first call |
| `0xef49c0` | toggle `0x126e1d4` |
| `0xef49f5` | toggle `0x126e1d2` — decay by `1 - delta` |
| `0xef4a40` | toggle `0x126e1d3` — scale by `delta + [0x11fd27c]` |
| `0xef4aa1`–`0xef4ab3` | `FUN_0109e180` — second call |
| `0xef4ab8` | `FUN_00edb754` — frame finaliser |
| `0xef4ac4` | common exit |
| `0xef4acf` | `__security_check_cookie` import (`0xe52e4c`) |
| `0x123c034` | stack-cookie global |
| `0x13dc298` | camera object pointer |
| `0x12a2ec0` | settings object |
| `0x12a8e18` | renderer object (`+0xa8` delta, `+0xcc` budget) |
| `0x126c378`, `0x126e1d2`, `0x126e1d3`, `0x126e1d4` | gate bytes |
| `0x14b8450`, `0x14b8460` | global view matrix and its working copy |
| `0x14b8470`/`0x14b8474`/`0x14b8478` | persistent shake-offset vector |

## Regenerate

```
python evidence/deep/coverage/scout-capture.py --ticket T-77 --rva 0x114430
python tools/coverage_ledger.py
```
