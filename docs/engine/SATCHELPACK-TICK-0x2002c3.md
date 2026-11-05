# SatchelPack timed tick — range gate, transform build and template clone: `0x2002c3`

The [coverage ledger](COVERAGE.md) ranks this body in its gap: it carries no `__FILE__`
literal of its own and no module-binding string, so attribution does not place it and its
evidence is numeric. The class is fixed by the primary vtable slot that holds it: it is the
`SatchelPack` tick, a `Weapon` in the `ENTITY`/`MeshEnt`/`MeshObj`/`FamilyNode`/`RootObj`
chain, and the class's own constructor cites
`e:\bigboat\bz2\source\fun3d\satchelpack.cpp`. The body advances two float clocks, abandons
the tick while a template threshold is unmet, and otherwise builds a complete four-by-four
transform — three rotation rows from a direction vector and a translated fourth row — and
clones a template entity into it.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Disassembly retained at `evidence/deep/coverage/capture-disassembly-0x2002c3.txt` (366 lines),
census record at `evidence/deep/coverage/scout-t74-0x2002c3.json`.
Regenerate both with `python evidence/deep/coverage/scout-t74-capture.py`; the script
re-derives the vtable slot, the RTTI chain, the constructor binding, the constants and the
two helper contracts quoted below, so a wrong identification fails there rather than only in
prose.

<!-- procedure-contracts: 0x2002c3 -->

## Contract

#### `0x2002c3` — SatchelPack tick that clones a template entity into a computed transform (1,727 bytes)

Inventory name `FUN_00fe02c3`; body SHA-256
`8bf0c3e528f807c562e9571b773f3bdc99e89da4fd737c71e87358f1358c52ce`; 366 decoded instructions
over 1,727 bytes (every byte decodes); 16 `call` instructions, all direct over 16 distinct
targets and none indirect; 15 conditional jumps, 4 direct jumps and one `ret 4`. The
instruction mix is floating point: `movss` 80, `mulss` 58, `movaps` 34, `subss` 18, `addss`
11, `comiss` 7, with 28 `push` and 14 `lea`. No string operand appears in the body. The frame
is `push ebp; mov ebp, esp; and esp, 0xfffffff0; sub esp, 0xf8` and carries a stack cookie
from `0x123c034` that `__security_check_cookie` at `0x200977` tests before the single `ret 4`.

**Owning class (pinned).** The primary vtable at `0x11b957c` holds this body at slot 2, the
third dword. The Complete Object Locator immediately before the vtable, at `0x11b9578`, points
at `0x1209cbc`, whose TypeDescriptor names `.?AVSatchelPack@@`; its Class Hierarchy Descriptor
records seven entries, `SatchelPack` → `Weapon` → `ENTITY` → `MeshEnt` → `MeshObj` →
`FamilyNode` → `RootObj`. Exactly one dword in the image equals this body's VA, the slot itself.
The class's constructor `FUN_00fe098d` at `0x20098d` installs the same head at `0x2009b4`,
compares the recorded class size `0x12a23b0` against `0x4c0` at `0x2009ba`, and its own line-26
debug block cites
`e:\bigboat\bz2\source\fun3d\satchelpack.cpp` (`0x11b954c`). The separate class record
`SatchelPackClass` is built by `FUN_00fe0b0a` (`0x200b0a`), which installs vtable `0x11b96e8`,
whose own locator at `0x11b96e4` names `.?AVSatchelPackClass@@`, and reads three float
properties by key `0x35d89b56`, `0xa5a06201` and `0x0fafbdf7` into
`+0x730`, `+0x734` and `+0x738`; the static record at `0x16b7800` is initialised by
`0x200c04` to `1.0`, `0.0` and `2.0` at those three offsets and is registered with the
four-byte id `0x53415450` (`SATP`).

**Calling convention (pinned).** `ECX` is the `SatchelPack` object; it is saved to `EDI` at
`0x2002df`. One stack argument, popped by `ret 4`, and it is a pointer, not a scalar: `[arg]`
is read as a float at `0x2002f7` and used as the tick's delta time, and `[arg+0x22]` is a byte
tested at `0x200333`. The body is a virtual entry: the image holds exactly one dword equal to
its VA — the vtable slot — and the call-target map over the linear sweep records no direct
`call` to it.

**Clocks (pinned).** Two floats on the object, both driven by the delta time in `XMM2`.
`[this+0x4b0]` accumulates time (`addss` at `0x200354`, `minss` against zero at `0x200958`);
`[this+0x4b4]` is a countdown (`subss` at `0x200310`). The byte `[this+0x444]` is the arm flag:
while it is clear the countdown is reloaded from the class record's `+0x734` (`0x200327`,
`0x20032d`) and the accumulator is clamped to at most zero at `0x200958`; while it is set the
countdown is decremented and a value still above zero returns through `0x200964` without
touching anything else. The local flag byte at `[esp+0x17]`, computed at `0x200333`–`0x200347`,
is one unless `[arg+0x22]` is zero and the owner pointer `[this+0x430]` is non-null.

**Trigger and period (pinned).** `FUN_00fe493b` (`0x20038b`) returns the gate value for this
object. The body compares it with `[[this+0x4a4]+0x690]` (`0x20037d`–`0x200399`) and, when it
is the smaller, jumps to `0x200933`: the class period `[class+0x730]` is subtracted from the
accumulator (`0x20093b`), the arm flag is cleared (`0x20094f`) and the body returns. The same
subtraction and clear run after a completed spawn, so the period is consumed on both outcomes
and the clock never drifts by the elapsed overrun.

**Pre-spawn block (pinned).** When `[esp+0x17]` is set and `[class+0x618]` is not zero
(`0x20039f`–`0x2003b1`), the body zeroes a `0x78`-byte block at `[esp+0x60]` with
`memset(…, 0, 0x78)` (`0x2003b3`–`0x2003bc`), calls `FUN_00df0a16(&block, 4)` (`0x2003ca`) and
`FUN_00df09ec(&[esp+0xe0])` (`0x2003d6`), and then makes a four-argument call through
`FUN_00ed314a` (`0x200418`) with `EDX` loaded from `[class+0x658]` (`0x2003e1`); the value
passed in that call is `0x41` when the owner's flag byte `[owner+0x2e8]` has `0x40`, and the
value `FUN_00df09ec` produced otherwise (`cmovne` at `0x2003f8`).

**Transform (pinned).** `FUN_00fe424e` (`0x20042e`) runs first, then `FUN_00f21d23` fills the
four-by-four at `[esp+0x60]` from the owner `[this+0x430]` (`0x200433`–`0x20043e`); that helper
writes `1.0` at matrix `+0x3c` and composes the owner's `+0x7e0` and `+0x7d0` blocks. The class
scalar `[class+0x738]` is written next to the block at `[esp+0x5c]` (`0x200451`).
`FUN_01051d6b` (`0x200496`) then receives two rows of that matrix in `ECX` (`[esp+0x90]`, the
translation row) and `EDX` (`[esp+0x80]`, the third row), plus five stack arguments — `2`, `0`,
`0`, `&[esp+0x3c]` and `&[esp+0x5c]` — and returns a flag. Both of its outcomes compute the
same three floats as `row3 · [esp+0x5c] + row4`: the taken branch at `0x2004a2` stores them
raw, the other at `0x200501` sends them through `FUN_01051b54` (`0x200565`) and keeps what that
helper leaves at `[esp+0x4c]`–`[esp+0x54]`. The result lands at `[esp+0x30]`, `[esp+0x34]` and
`[esp+0x1c]` and is copied into the matrix's fourth row at `0x2008ae`–`0x2008d7`.

**Rotation basis (pinned).** The direction components at `[esp+0x3c]`, `[esp+0x40]` and
`[esp+0x44]` are negated with the `-0.0` mask at `0x11ff180` (`xorps` at `0x2005a3`, `0x2005ac`,
`0x2005af`) and used to build rows 0 and 1 of the block. Each squared component is compared
with the `1e-8` epsilon at `0x11fd078` (`comiss` at `0x20064d`, `0x200678`, `0x200688`); when
all three fall below it the body takes the degenerate construction at `0x200691`, and when any
one reaches it the normal construction at `0x2007cf`. Both take their two cross products
against the first two rows of a constant identity `MATRIX4` at `0x12592b0`, and both orthonormalise
with an inverse square root seeded from `0x5f375a86` (`0x2006a5`, `0x2007e1`) and refined with
the `1.5 − 0.5·x·y²` step (`1.5` at `0x11fd330`, `0.5` at `0x11fd1d4`) twice. The block keeps
the identity skeleton the `memset` left: the fourth column of rows 0–2 is zeroed
(`and dword ptr [esp+0x6c], 0` at `0x2005ba`, `+0x7c` at `0x2005cd`, `+0x8c` at `0x2005dd`) and
the `w` slot at `+0x3c` is `0x3f800000` (`0x2005ed`).

**Clone (pinned).** `FUN_00f3cce7` (`0x2008fb`) is called with `ECX` set to the template
`[this+0x4a4]` (`0x2008e2`), the transform block as its second argument, `[this+0x2e8] & 0xf` as
its third, and four zero arguments. The helper dispatches virtual slot 1 on the template
(`call dword ptr [eax + 4]` at `0xf3cd08`), sets `0x5` in `[new+0xfc]`, copies the 0x40-byte
transform to `[new+0x50]` with four `movups`, tests the four zero arguments (`0xf3cd3f`), and
completes through virtual `+0x1a4` and `FUN_00f35596`. The body then runs `FUN_00e80621` on the
new object (`0x200904`), reads `[owner+0x570]` through `FUN_00f36c88` (`0x200915`), installs
that value with `FUN_00f368dc` (`0x20091d`) and hands the owner to `FUN_00df0886` (`0x20092a`).
`FUN_00fe42bd` (`0x200967`) closes the tick with the same argument pointer the body was given.

**What the bytes do not settle.** The argument is only read at `[arg]` and `[arg+0x22]`; its
real type is not established by these bytes. `[this+0x4a0]` and `[this+0x4a4]` are consumed as
pointers to records whose used fields are `+0x618` (byte), `+0x658`, `+0x690`, `+0x6ac`, `+0x730`,
`+0x734` and `+0x738` (floats); nothing in this body checks their RTTI, so binding them to
`SatchelPackClass` is by the class constructor's property writes, not by a type test.
`FUN_01051d6b`'s five-argument contract and its returned flag are reported by address only, and
the two branches on that flag are described by what they compute, not by what the flag means.
`FUN_00ed314a`'s four arguments and its `0x41` versus formatted-value selector are equally
unresolved. The three float property keys `0x35d89b56`, `0xa5a06201` and `0x0fafbdf7` are
opaque 32-bit hashes; the bytes do not say which ODF keyword each names. Which virtual contract
slot 2 implements is not recoverable from this capture: the slot is pinned, its role name is not.

## Bound addresses

| VA | role |
|---|---|
| `0xfe02c3` | entry (`ECX` = SatchelPack, `[ebp+8]` = tick argument pointer) |
| `0xfe02f7` | `[arg]` read as the delta time |
| `0xfe0310`, `0xfe0327` | countdown `[this+0x4b4]` decremented / reloaded from `[class+0x734]` |
| `0xfe0354`, `0xfe093b` | accumulator `[this+0x4b0]` advanced / period `[class+0x730]` removed |
| `0xfe038b` | `FUN_00fe493b` — gate value |
| `0xfe0396`, `0xfe0399` | comparison with `[[this+0x4a4]+0x690]` and the skip branch |
| `0xfe03bc`, `0xfe03ca`, `0xfe03d6` | `memset` of the 0x78-byte block, `FUN_00df0a16`, `FUN_00df09ec` |
| `0xfe0418` | `FUN_00ed314a` — four-argument call, `EDX` = `[class+0x658]` |
| `0xfe043e` | `FUN_00f21d23` — owner transform into the block |
| `0xfe0451` | `[class+0x738]` written beside the block |
| `0xfe0496` | `FUN_01051d6b` — two matrix rows in `ECX`/`EDX`, five stack arguments |
| `0xfe0565` | `FUN_01051b54` — three-float helper on the alternative branch |
| `0xfe05f8`–`0xfe08ae` | rotation basis construction, inverse square root and matrix rows |
| `0xfe08ae`–`0xfe08d7` | computed position into the fourth row |
| `0xfe08fb` | `FUN_00f3cce7` — clone of the template into the transform |
| `0xfe0904`, `0xfe0915`, `0xfe091d`, `0xfe092a` | new object wiring: `FUN_00e80621`, `FUN_00f36c88`, `FUN_00f368dc`, `FUN_00df0886` |
| `0xfe0967`, `0xfe0977` | `FUN_00fe42bd` tail call, stack cookie, `ret 4` |
| `0x11b957c` | SatchelPack primary vtable; this body at slot 2 |
| `0x11b9578` | COL `0x1209cbc` → `.?AVSatchelPack@@` (seven-entry chain) |
| `0x20098d` | `FUN_00fe098d` — SatchelPack constructor (installs `0x11b957c`, 0x4c0 bytes) |
| `0x11b954c` | `e:\bigboat\bz2\source\fun3d\satchelpack.cpp` |
| `0x200b0a`, `0x11b96e8`, `0x11b96e4` | SatchelPackClass constructor, its vtable and locator |
| `0x12a23b0` | recorded class size compared against 0x4c0 in the constructor |
| `0x16b7800`, `0x16b7f30`, `0x16b7f34`, `0x16b7f38` | static class record and its 1.0 / 0.0 / 2.0 defaults |
| `0x35d89b56`, `0xa5a06201`, `0x0fafbdf7` | the three ODF property keys read into `+0x730`, `+0x734`, `+0x738` |
| `0x11ff180` | `-0.0` sign mask |
| `0x11fd078`, `0x11fd330`, `0x11fd1d4` | `1e-8` epsilon, `1.5`, `0.5` |
| `0x12592b0` | constant identity `MATRIX4`; rows 0 and 1 are the cross-product axes |
| `0x5f375a86` | fast inverse square root seed |

## Regenerate

```
python evidence/deep/coverage/scout-t74-capture.py
python tools/coverage_ledger.py
```
