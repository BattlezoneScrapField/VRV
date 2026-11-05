# Tracked-target solution point on the craft/entity record: `0x1f5388`

The [coverage ledger](COVERAGE.md) ranks this body in its gap because it carries no `__FILE__`
literal and no module-binding string, so attribution does not place it and its evidence is numeric.
It is a per-tick *aim/lead solution* update over an `ECX`-passed entity record: it converts the
frame's delta time into a parameter along the target's motion path, samples that path through the
interpolation helper `0xf21d23`, adds a lead offset scaled from the target's own transform, clamps
the resulting point against a runtime world-bound pair, and then spawns up to two effect instances
through the object factory `0x1018dd1` when the previous frame also had a valid point.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Disassembly retained at `evidence/deep/coverage/capture-disassembly-0x1f5388.txt` (385 lines),
census record at `evidence/deep/coverage/scout-t64-0x1f5388.json`.
Regenerate both with `python evidence/deep/coverage/scout-t64-capture.py`.

<!-- procedure-contracts: 0x1f5388 -->

## Contract

#### `0x1f5388` — tracked-target solution-point update tick (1,815 bytes)

Inventory name `FUN_00fd5388`; body SHA-256 `4ce08b24e457058320d6cc2fc9e05136b604ffc5744849cbd721f11c63d41d8d`;
385 decoded instructions over 1,815 bytes (every byte decodes — no undecoded remainder); 16 `call`
instructions over 14 direct sites and 13 distinct direct targets plus 2 indirect sites, both through
the target object's own vtable (`[eax + 0x1e0]` at `0x1f5828` and `[eax + 0x1c4]` at `0x1f5982`);
34 conditional jumps, 7 direct jumps, one bare `ret 4` at `0x1f5a5b`. No string operand and 13
data references. No direct caller in the linear decode and no `__FILE__` literal: the body is a
virtual-method-style tick, so which class owns it is not established from the bytes.

**Calling convention (pinned).** Fastcall pointer entry: `ECX` is the owning entity record, saved to
`EDI` at `0x1f53a4`. One stack argument at `[ebp + 8]` is the per-frame context; its first dword
`[arg0]` is the float delta time (`movss xmm1, [ecx]` at `0x1f53bc`) and the same pointer is saved to
the `[esp+0x14]` slot at `0x1f53ac`. The frame is `and esp, -16` + `sub esp, 0xd8`; the first local
`[esp+0xd4]` holds the stack cookie from `[0x123c034]`, checked by `0xe52e4c`
(`__security_check_cookie`) with the `xor ecx, esp` at `0x1f5a51`. `ESI` carries the *context* object
`[edi + 0x4a0]` (`0x1f53b6`) until it is reassigned at `0x1f58a0`; `EBX` is not used.

**Fields of the entity record measured here.** `+0x430` the target object pointer (vtable-queried
and read for its 3×3 basis and its child `[+0x478]`); `+0x4a0` the context object read for the
per-frame tick count `+0x660`, the time-window pair `+0x730`/`+0x734`, the cooldown float `+0x74c`,
the flag `+0x618` and the handle `+0x658`. Solution state: `+0x444` a one-shot "consume" byte tested
at entry and cleared on every exit; `+0x4e4` a float countdown; `+0x4e0` a float accumulator;
`+0x4e8` an "engaged" byte; `+0x4e9` a "solution valid" byte; `+0x434` a saved tick stamp.
Geometry: `+0x4b0`/`+0x4b4`/`+0x4b8` the candidate point, `+0x4bc`/`+0x4c0`/`+0x4c4` a direction
vector, `+0x4c8`/`+0x4cc`/`+0x4d0` the previous point and `+0x4d4`/`+0x4d8`/`+0x4dc` the previous
direction.

**Entry gate (pinned).** `[arg0]` is the delta time and `xmm2` is `0.0` (`xorps`, `0x1f53a6`). When
`[edi + 0x444]` is set, `[edi + 0x4e4]` is decremented by the delta (`subss`, `0x1f53d5`): if it
stays positive (`ja 0x1f5a40`) the body returns through the common tail; if it had been non-positive
already (`jbe 0x1f53f8`) or crosses zero it reloads `[edi + 0x4e4]` from `[context + 0x740]`
(`0x1f53ec`). A three-test guard then reads `[arg0 + 0x14]`, `[arg0 + 0x20]`, `[arg0 + 0x21]` and
`[arg0 + 0x28] == 2`; failing any of the last three drops straight to the common tail at `0x1f5a40`.

**Time → path parameter (pinned).** `[edi + 0x4e0]` accumulates the delta (`addss`, `0x1f542d`); a
negative accumulator clears `[edi + 0x4e8]`/`[edi + 0x4e9]` and stamps `[edi + 0x434]` from
`[context + 0x660]` (`0x1f5442`), otherwise the accumulator is reset to `0` by `and [edi+0x4e0], eax`
with `eax = 0` (`0x1f5459`). The engaged byte `[edi + 0x4e8]` gates the rest. The path parameter is

    ratio = ( FUN_00fe493b(this) - [context+0x730] ) / [context+0x734]

computed at `0x1f5489`–`0x1f54a5` (the two operands were spilled to `[esp+0x10]`/`[esp+0x18]` before
the call). While a previous solution was valid, the candidate point is first rolled into the previous
point and the candidate direction into the previous direction (`0x1f54c4`–`0x1f54fc`).

**Path sampling and lead offset (pinned).** `0x1051d6b` is called at `0x1f5519` with `push 1`,
two `push 0`s, `&[edi + 0x4bc]`, an output buffer and a second buffer, returning the new validity in
`AL` (stored to `[edi + 0x4e9]`). On success the sampled point is taken from the output buffer
(`[esp+0x60]`/`[esp+0x64]`/`[esp+0x68]`) and scaled by `ratio` before the buffer origin
(`[esp+0x70]`/`[esp+0x74]`/`[esp+0x78]`) is added, and `[edi + 0x434]` is stamped
`[context+0x660] + 1`. The result is written to `[edi+0x4b0..0x4b8]` and then clamped against four
floats in the uninitialized `.data` range `0x1263dd8`–`0x1263de4` (no static initializer is present
in the capture's raw `.data`, so these are runtime world bounds): `x` must lie in
`[0x1263de4, 0x1263de0]` and `z` in `[0x1263ddc, 0x1263dd8]`, else the validity byte is cleared at
`0x1f55be`. A still-invalid solution at `0x1f55c5` branches to the `0x1f5a5e` exit.

**Lead magnitude (pinned).** When the solution is valid the direction vector `[edi+0x4bc..0x4c4]`
is transformed by the target's 3×3 basis read from `[target + 0x50]`…`[target + 0x78]`
(`0x1f56d8`–`0x1f5766`): row 0 = `[+0x50]·dx + [+0x54]·dy + [+0x58]·dz`, row 1 =
`[+0x60]·dx + [+0x64]·dy + [+0x68]·dz`, row 2 = `[+0x70]·dx + [+0x74]·dy + [+0x78]·dz`. Each row is
then sign-tested against `0.0` and multiplied by one of two floats from `[[target+0x478]+0xb8]`
(`+0`/`+0xc` for x, `+4`/`+0x10` for y, `+8`/`+0x14` for z), summed, and negated by
`xorps xmm4, [0x11ff180]` (`0x11ff180` decodes to `-0.0`). The negated sum (spilled to `[esp+0x10]`)
scales the direction and is added to the candidate point to form the effect spawn point at
`[esp+0x34]`/`[esp+0x38]`/`[esp+0x3c]`, with the helper `0xdeabb1` supplying the target's own
transform base (`lea eax, [esi + 0x1d0]` inside it; the body then adds `0x30`).

**Effect emission (pinned, two copies).** Two virtual queries gate the emitters. `[eax + 0x1e0]` is
called on the target at `0x1f5828`; when it returns true the body resolves an effect id through
`0x1051b54` (with a `sete`/`movzx` pick between entries `[0..1]` of a byte table at
`[[target+0x478] + 0x3890 + (target+0x590 == 2 ? 1 : 0)]`), folds in `[[target+0x478]+0xbc]` and the
`+1.0` at `0x11fd27c` plus the `+0.5` at `0x11fd1d4`, and takes the larger of that and the spawn
`z`. `[eax + 0x1c4]` is called at `0x1f5982`. Each emitter compares `[context + 0x750]`
and `[context + 0x754]`: when non-null it builds a 4×4 matrix by streaming the 64 bytes at
`0x12592b0`–`0x12592e0` (a stack copy of the identity matrix, decoded `1.0` on the diagonal and `0.0`
elsewhere) and overwrites the translation row with the spawn point, then calls `0x1018dd1` with that
matrix, the target and the handle, and copies `[target+0x320..0x328]` into the created object
(`0x1f594d`–`0x1f596f` and `0x1f5a0a`–`0x1f5a28`). `0xed314a` is called at `0x1f56d0` with a
`memset`-zeroed `0x78`-byte block (`0xe5458d` is the `memset` import thunk), the `0xdf0a16` and
`0xdf09ec` initializers, and a flags field — the first path's argument chain uses `0x41` selected by
`cmovne` when bit `0x40` of `[target + 0x2e8]` is set.

**Exit matrix (pinned).** Every path converges on the tail at `0x1f5a40`: `push [esp+0x14]` (the
saved `arg0`), `ecx = edi`, `call 0xfe42bd`, then the cookie check and `ret 4`. Three written exits
differ only in the return-value and state bytes:

| exit | site | writes |
|---|---|---|
| common tail | `0x1f5a39` | `[edi+0x444] = 0`, then `0xfe42bd` |
| zero-accumulator | `0x1f5a80` | `[edi+0x4e9] = 0`, `[edi+0x434] = [context+0x660]`; if `[edi+0x444]` was set, `[edi+0x4e8] = 1` |
| invalid-solution | `0x1f5a5e` | `[edi+0x434] = [context+0x660]`; `[edi+0x4e8] = 0` unless `[edi+0x444]` keeps it |
| early-return | `0x1f53e4` | countdown still positive: straight to the common tail with no state write |

**What the bytes do not settle.** No caller and no `__FILE__` literal pin the owning class, so the
name of the tick and the meaning of `[edi+0x4e8]`/`[edi+0x4e9]` beyond "engaged"/"valid" are read
from shape, not from a symbol. The four `.data` floats at `0x1263dd8`–`0x1263de4` are the operative
clamp bounds at runtime, but no initializer for them exists in the capture's raw `.data`, so their
values cannot be read statically here. `0x1018dd1`, `0x1051b54`, `0x1051d6b`, `0xf314a` and
`0xfe42bd` are named by address and observed argument shape only; the object model behind them is
not established from this body alone.

## Bound addresses

| VA | role |
|---|---|
| `0xfd5388` | entry (`ECX` = entity record, `[ebp+8]` = frame context) |
| `0xfd53c4`–`0xfd5427` | entry gate: countdown, three `[arg0]` mode tests |
| `0xfd542d`–`0xfd5465` | accumulator and engaged-byte gate |
| `0xfd5489` | `FUN_00fe493b(this)` — time sample for the path parameter |
| `0xfd54ab` | `FUN_00f21d23(target, out)` — matrix/curve setup on the target |
| `0xfd5519` | `FUN_01051d6b` — path sample, returns validity in `AL` |
| `0xfd5595`–`0xfd55be` | clamp against `0x1263dd8`–`0x1263de4` |
| `0xfd563f` | `FUN_00fe424e(this, time)` — re-seed with the reconstructed time |
| `0xfd56d0` | `FUN_00ed314a` — emit path with the `0x78`-byte block |
| `0xfd5828` | indirect `[eax + 0x1e0]` on the target |
| `0xfd5887` | `FUN_01051b54` — effect-id resolve |
| `0xfd593a`, `0xfd59f9` | `FUN_01018dd1` — effect creation, twice |
| `0xfd57c0` | `FUN_00deabb1` — target transform base |
| `0xfd5982` | indirect `[eax + 0x1c4]` on the target |
| `0xfd5a40` | common tail: `FUN_00fe42bd(this, arg0)` |
| `0xfd5a53` | `__security_check_cookie` import (`0xe52e4c`) |
| `0x11ff180` | `-0.0` sign flip |
| `0x11fd27c` / `0x11fd1d4` | `1.0` / `0.5` constants |
| `0x12592b0`–`0x12592e0` | 64-byte identity matrix streamed to the stack |
| `0x1263dd8`–`0x1263de4` | runtime world-bound clamp pair |
| `0x123c034` | stack-cookie global |

## Regenerate

```
python evidence/deep/coverage/scout-t64-capture.py
python tools/coverage_ledger.py
```
