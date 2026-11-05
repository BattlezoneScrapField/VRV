# Nearest-candidate steering solution update: `0x244f35`

The [coverage ledger](COVERAGE.md) ranks this body in its gap because it carries no `__FILE__`
literal and no module-binding string, so attribution does not place it and its evidence is numeric.
It is a per-tick *steering solution* update on an `ECX`-passed craft/entity record: it scans a
512-entry candidate array for the nearest object, normalises the offset to that object with an
in-line fast inverse square root, converts the desired heading into a lateral velocity through a
bounded turn rate, integrates the record's position and velocity over the frame's delta time,
re-orients the record's 3×3 basis toward the solution, and finally calls the family sibling
`0x1020042`. It shares the aim/lead callees of `0x1f5388` (`0x1051b54`, `0x1051d6b`, `0xdeabb1`).

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Disassembly retained at `evidence/deep/coverage/capture-disassembly-0x244f35.txt` (351 lines),
census record at `evidence/deep/coverage/scout-t66-0x244f35.json`.
Regenerate both with `python evidence/deep/coverage/scout-t66-capture.py`.

<!-- procedure-contracts: 0x244f35 -->

## Contract

#### `0x244f35` — nearest-candidate steering update tick (1,804 bytes)

Inventory name `FUN_01024f35`; body SHA-256 `edabd101c99794fa09bd078ada35abd486193467693a39491c2dc21ab348aec7`;
351 decoded instructions over 1,804 bytes (every byte decodes — no undecoded remainder); 18 `call`
instructions, all direct (no indirect call site), over 14 distinct targets; 9 conditional jumps,
3 direct jumps, no indirect jump, and a single `ret 4` at `0x102563e`. 12 data references and no
string operand: every human-readable value it uses is a float in `.rdata`. No direct caller in the
linear decode and no `__FILE__` literal, so which class owns it is not established from the bytes.

**Calling convention (pinned).** Fastcall pointer entry: `ECX` is the owning entity record, saved
to `ESI` at `0x1024f54`. One stack argument at `[ebp+8]` is the per-frame context; its first dword
`[arg0]` is the float delta time (`movss xmm0, [eax]` at `0x1024f5a`), spilled to `[esp+0x20]` and
again to `[esp+0x114]`. The frame is `and esp, -16` + `sub esp, 0x918`; the cookie from `[0x123c034]`
is checked by `0xe52e4c` at `0x1025636` with `xor ecx, esp` at `0x1025634`.

**Candidate scan (pinned).** `0xdeabb1(this)` at `0x1024f64` returns a base pointer held in `EDI`
(the record's own transform block, read again as `[+0x30]`/`[+0x34]`/`[+0x38]`). The scan bound is
the constant `0x200` (`512`) stored to `[esp+0x1c]` at `0x1024f6b`. The candidate array is the
`0x200`-dword list at `[esp+0x118]`, filled by `0xe861c3` at `0x1024fa0` from the owner's child
pointer `[esi+0x478]` (its fields `[+0x1a0c]`, `[+0x2760]` are passed as arguments). The loop at
`0x1024ff1` walks the array by index (`[esp+eax*4+0x118]`), rejects a candidate when
`0xdeca48(this, candidate)` returns non-zero in `AL` (`0x1024fff`) or when bit `0x10` of
`[candidate+0x2e8]` is set (`0x1025010`), and keeps the nearest by squared distance:
`d² = Σ (candidate[+0x30..0x38] − edi[+0x30..0x38])²` computed at `0x102502a`–`0x1025065` and
compared with `comiss`/`jbe`. The best candidate pointer lands in `[esp+0x18]` and the best `d²`
in `[esp+0x14]`.

**Fast inverse square root (pinned).** When a candidate was found (`test ecx, ecx` at `0x10250d4`,
else the zero vector at `0x1025144`), the body normalises with the Quake-style bit hack:
`0x5f375a86 − (bits(d²) >> 1)` at `0x10250e0`–`0x10250fe`, then one Newton–Raphson step with `1.5`
(`0x11fd330`) and `0.5` (`0x11fd1d4`) at `0x1025105`–`0x1025127`, scaled by the owner's
`[+0x2764]`. The clamped magnitude `maxss xmm2, [0x11fd0a0]` at `0x10250cc` guards a `1e-4` floor
so the hack never sees zero.

**Velocity and position integration (pinned).** The direction `[esi+0x320..0x328]` is subtracted from
the record's own `[esi+0x320..0x328]` reference (stored to `[esi+0x338..0x340]` at `0x1025167`), then
`0x1051b54` is called at `0x102519d` (the effect-id/path helper also seen at `0x1f5388`) and
`0x1051d6b` at `0x10253ea` (the path sample that returns validity in `AL`). The scalar
`12.5` (`0x1245ce8`) × `2.0` (`0x11fd3f4`) × `[edi+0x2768]` builds the turn magnitude, `0.25`
(`0x11fd1a0`) scales it, and the result integrates into `[esi+0x80..0x88]` (position) and
`[esi+0x320..0x328]` (velocity) at `0x102526b`–`0x102533e`. On validity the record's flag byte
`[edi+0xa4]` is set and the solution is stored in the `[edi+0x70..0x90]` block; the sign flip uses
`0x11ff180` (`-0.0`) via `xorps` at `0x10254ae`–`0x10254bc`.

**Steering and re-orientation (pinned).** When `[edi+0xa4]` is set (`0x10254d7`) the body calls
`0xed8ab1`, `0xed7040`, sets `or dword ptr [esi+0x2e8], 0x1400`, projects the velocity onto the
record's heading with `1.25` (`0x11fd2d0`), takes the perpendicular component, and normalises the
residual by `1.0 − (v·v_half)/|v|²` (the `divss` at `0x10255b8` with the `1.0` at `0x11fd27c`) before
rewriting `[esi+0x320..0x328]`. The final heading fix calls `0xed86bc(esi+0x50, esi+0x310, Δt)` at
`0x1025614`: `esi+0x50` is the record's 3×3 basis (the same offset `0x1f5388` reads on its target),
so this aligns the basis to the solved direction. `0xed7040` is then called on the `[esi+0x680]`
sub-object.

**Exit (pinned).** The last call is `0x1020042(this, [esp+0x50])` at `0x1025626` — the family
sibling `FUN_01020042`, whose presence ties this body to the same subsystem as the aim/lead tick.
The cookie check and `ret 4` close it.

**Unique constants (pinned).** `0x11fd0a0` = `1e-4` (clamp floor), `0x11fd330` = `1.5` (Newton),
`0x11fd1d4` = `0.5`, `0x11fd27c` = `1.0`, `0x11ff180` = `-0.0`, `0x1245ce8` = `12.5`,
`0x11fd3f4` = `2.0`, `0x11fd1a0` = `0.25`, `0x11fd2d0` = `1.25`. The magic `0x5f375a86` is the fast
inverse-square-root seed.

**What the bytes do not settle.** No caller and no `__FILE__` literal pin the owning class, so the
name of the tick and the meaning of the `[+0x2760]`/`[+0x2764]`/`[+0x2768]` gains are read from
shape, not from a symbol. `0xdeabb1`, `0xe861c3`, `0xdeca48`, `0x1051b54`, `0x1051d6b`, `0xed8bd6`,
`0xed8ab1`, `0xed7040`, `0xed8b55`, `0xdf554c`, `0xed86bc`, `0xf36c88` and `0x1020042` are named by
address and observed argument shape only; their object model is not established from this body.
The 512-entry scan bound is a compile-time `0x200` and may be smaller at runtime if the array is
shorter, but no separate count is read here.

## Bound addresses

| VA | role |
|---|---|
| `0x1024f35` | entry (`ECX` = entity record, `[ebp+8]` = frame context with float dt) |
| `0x1024f5a`–`0x1024f5e` | delta time `[arg0]` spilled to `[esp+0x20]`/`[esp+0x114]` |
| `0x1024f64` | `FUN_00deabb1(this)` — record transform base (→ `EDI`) |
| `0x1024f6b` | scan bound constant `0x200` (512) |
| `0x1024fa0` | `FUN_00e861c3` — fill the candidate array from `[esi+0x478]` |
| `0x1024fff` | `FUN_00deca48(this, candidate)` — per-candidate reject test |
| `0x1025010` | per-candidate flag test bit `0x10` of `[candidate+0x2e8]` |
| `0x102502a`–`0x1025065` | squared-distance test, nearest kept in `[esp+0x18]` |
| `0x10250e0`–`0x10250fe` | fast inverse-sqrt seed `0x5f375a86` |
| `0x1025105`–`0x1025127` | Newton–Raphson step (`1.5`, `0.5`) |
| `0x102519d` | `FUN_01051b54` — effect-id/path helper |
| `0x10253ea` | `FUN_01051d6b` — path sample, validity in `AL` |
| `0x1025451`–`0x10254cf` | solution stored to `[edi+0x70..0x90]`, sign flip `-0.0` |
| `0x10254f2` | `or [esi+0x2e8], 0x1400` — engaged flags |
| `0x1025614` | `FUN_00ed86bc([esi+0x50], [esi+0x310], Δt)` — basis re-orientation |
| `0x1025626` | `FUN_01020042(this, [esp+0x50])` — family sibling |
| `0x1025636` | `__security_check_cookie` (`0xe52e4c`) |

## Direct call edges

| site | target | inventory name |
|---|---|---|
| `0x1024f64` | `0xdeabb1` | FUN_00deabb1 |
| `0x1024fa0` | `0xe861c3` | FUN_00e861c3 |
| `0x1024fff` | `0xdeca48` | FUN_00deca48 |
| `0x102501f` / `0x102517f` | `0xdeabb1` | FUN_00deabb1 |
| `0x102519d` | `0x1051b54` | FUN_01051b54 |
| `0x1025354` / `0x10255f7` | `0xed8bd6` | FUN_00ed8bd6 |
| `0x10253c8` | `0xf36c88` | FUN_00f36c88 |
| `0x10253ea` | `0x1051d6b` | FUN_01051d6b |
| `0x1025424` | `0xdf554c` | FUN_00df554c |
| `0x1025434` | `0xed8b55` | FUN_00ed8b55 |
| `0x10254e8` | `0xed8ab1` | FUN_00ed8ab1 |
| `0x10254ed` / `0x102561b` | `0xed7040` | FUN_00ed7040 |
| `0x1025614` | `0xed86bc` | FUN_00ed86bc |
| `0x1025626` | `0x1020042` | FUN_01020042 |
| `0x1025636` | `0xe52e4c` | __security_check_cookie |

## Constants

| VA | value | role |
|---|---|---|
| `0x5f375a86` | (imm) | fast inverse-square-root seed |
| `0x11fd0a0` | `1e-4` | magnitude floor |
| `0x11fd330` / `0x11fd1d4` | `1.5` / `0.5` | Newton–Raphson step |
| `0x11fd27c` / `0x11ff180` | `1.0` / `-0.0` | unit / sign flip |
| `0x1245ce8` / `0x11fd3f4` | `12.5` / `2.0` | turn-rate magnitude |
| `0x11fd1a0` / `0x11fd2d0` | `0.25` / `1.25` | lateral / projection gain |

## Regenerate

```
python evidence/deep/coverage/scout-t66-capture.py
python tools/coverage_ledger.py
```
