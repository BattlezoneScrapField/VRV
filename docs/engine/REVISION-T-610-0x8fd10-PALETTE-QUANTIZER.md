> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0x8fd10`
> Historical page: `PALETTE-QUANTIZER-0x8fd10.md`
> Historical page SHA-256: `a9796c728268b16b3ee38ecfe10f8b09b9711f3d61faac49449d8487182a12a4`
> Revision ticket: T-610

# Palette quantizer: `0x8fd10`

The [coverage ledger](COVERAGE.md) ranks this body in its gap because it carries no `__FILE__`
literal and no module-binding string, so attribution does not place it and its evidence is numeric.
It is a **texture-color quantizer**: it reduces an RGBA8 source to a 6- or 8-color palette, writing
3 bytes per pixel (a 3-bit palette tag plus two color bytes) and leaving the destination stride at
16 bytes. It is selected by the texture-format dispatcher `FUN_00e653b0` for format id `0x49`,
which stores this body's address (`0xe6fd10`) into the caller's out pointer at `0xe653ff`; the
sibling formats `0x48`..`0x50` select the 8-bit encoder `FUN_00e6fb40`, the `0x1000`-flag encoders
`FUN_00e72430`/`FUN_00e723d0`, the `0x3000`-flag encoders `FUN_00e72530`/`FUN_00e72490`, and the
`FUN_00e73e80`/`FUN_00e73e60`/`FUN_00e73ea0` family. The dispatcher itself is called at `0x8430e`
(inside `FUN_00e64270`) and `0x84ba8` (inside `FUN_00e64b40`) with the format id read from
`[esi+8]`/`[edi+8]` of a texture descriptor.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `1a5bbd015c08694981f3c1014c74733f75da168fe3a7ede7036da6e0d5f2e7b7`.
Disassembly retained at `evidence/deep/coverage/capture-disassembly-0x8fd10.txt` (416 lines),
census record at `evidence/deep/coverage/scout-t70-0x8fd10.json`.
Regenerate both with `python evidence/deep/coverage/scout-t70-capture.py`.

<!-- procedure-contracts: 0x8fd10 -->

## Contract

#### `0x8fd10` --- palette quantizer (1,795 bytes)

Inventory name `FUN_00e6fd10`; 416 decoded instructions over 1,795 bytes (every byte decodes --- no
undecoded remainder); 8 direct calls (`memset` twice, `__security_check_cookie` three times,
`FUN_00e70520`, `FUN_00e6f140`, `FUN_00e53b10`), 33 conditional jumps, 7 direct jumps, 3 returns.
Zero string operands and 43 data references: like the rest of this family, nothing in the body is
human-readable, which is why attribution never placed it.

**Calling convention (pinned).** Stack arguments: `[ebp+8]` is the destination descriptor pointer
(kept in `EDI`; the body writes `[edi]`, `[edi+1]`, `[edi+2]`, `[edi+6]` and walks `edi` by 3 per
pixel), `[ebp+0xc]` is the 16-entry float source block, copied 256 bytes to the local frame
`[ebp-0x184]` by the unrolled 16-iteration `movups` loop at `0x8fd33`--`0x8fd4f`, and `[ebp+0x10]`
is a flag word whose `0x20000` bit (`esi`, saved at `[ebp-0x18c]`) selects a second per-entry
additive correction sourced from a 64-byte local table at `[ebp-0x84]`. The frame is
`sub esp, 0x1b0` with a cookie from `[0x123c034]` (`0x8fd19`).

**Pass 1 --- source normalization (pinned).** The loop `0x8fda0`--`0x8fe6e` walks the 16 source
floats (`edx` steps by 16). Each entry is scaled by `255.0` (`0x11fd688`), rounded toward zero
(`cvttss2si`), and multiplied back by `1/255` (`0x11fd0cc`) --- the classic quantize-to-byte
round-trip that snaps a float color to its 8-bit representation. While `min`/`max` running bounds
are tracked in `xmm3`/`xmm6` (`minss`/`maxss` at `0x8fde0`--`0x8fdea`), the `0x20000`-flag path adds
`[ebp + ecx*4 - 0x84]` into the entry before scaling (`0x8fdab`), and the entry's fractional part
(`xmm1 - xmm2`, i.e. source minus its snapped value) is scattered into four accumulators
`[ebp-0x80]`, `[ebp-0x78]`, `[ebp-0x74]`, `[ebp-0x70]` weighted `0.4375` (`0x1139234`, entry%4==3),
`0.1875` (`0x1139228`, entry%4==0), `0.3125` (`0x11fd1a8`), and `0.0625` (`0x11fd14c`) --- the
4,2,1-weighted error-diffusion shape of a 16-entry ordered dither.

**Encode attempt (pinned).** `0x8fe74`--`0x8fe9c` calls `FUN_00e70520` (the 3,433-byte color
encoder this family shares) with the copied block, the destination pointer at `edi+8`, and
`[ebp+0x10]` as its flag argument. On failure the body writes the sentinel `0xffff` into
`[edi]`, zeroes `[edi+2]`/`[edi+6]` and returns through the cookie check (`0x8febd`--`0x8feda`) ---
the caller-visible "this format cannot represent the block" exit.

**Palette size selection (pinned).** On success the body compares the encoder's result
(`[ebp-0x198]`) against `1.0` (`0x11fd27c`) and, on equality, takes the sentinel path above --- the
source collapsed to a single representable color. Otherwise two tests choose how many palette
entries the block needs, and the count is the *caller's* decision, not a value any callee returns:
if the encoder's result is `0.0`, or (it is not `0.0` and) the pass-1 maximum saved at
`[ebp-0x194]` equals exactly `1.0`, the count is `6` (`0x8fef9`); only when the result is non-zero
*and* the maximum is not `1.0` is the count `8` (`0x8feee`). The chosen count is kept in `esi` and
recorded at `[ebp-0x19c]`.

**Pass 2 --- two-coefficient palette fit (pinned).** `0x8fefe`--`0x8ff17` calls `FUN_00e6f140`
(1,325 bytes) with two out-pointers (`[ebp-0x1a0]`, `[ebp-0x198]`), the 16 snapped floats at
`[ebp-0x44]`, and the chosen count in `esi`; the call returns no usable value --- `esi` still holds
the caller's count, because the callee saves and restores it (`push esi` at `0x8f173`, `pop esi` at
`0x8f619`). Its signature is `(out_lo, out_hi, samples, count)`: `[ebp+0x10]` is indexed as the
sample array (`movss xmm0, [eax + ecx*4]` at `0x8f4d0`) and `[ebp+0x14]` is the count. The body
picks one of two fixed ramp pairs *by count* (`cmovne` at `0x8f182`/`0x8f193`): count 6 selects
`0x113916c`/`0x1139184` (`[1.0,0.8,0.6,0.4,0.2,0.0]` descending and its ascending mirror), count 8
selects `0x113919c`/`0x11391bc` (`[1.0,6/7,5/7,4/7,3/7,2/7]` descending and its ascending mirror);
the active pair is kept at `[ebp-0x28]`/`[ebp-0x30]`. Working from the blend of the two centres against those ramps
(`[ebp-0x24..] = centreA*ramp1[i] + centreB*ramp2[i]`, built at `0x8f320`--`0x8f388`), each pass
picks the ramp index nearest each sample (`0x8f4d0`--`0x8f591`) and accumulates two residual sums:
`xmm6 += ramp1[i] * (blend[i] - sample[i])` with `[ebp-0x34] += ramp1[i]^2`, and the same for
`ramp2` into `xmm5`/`[ebp-0x2c]` (`0x8f539`--`0x8f57f`). The update is the coordinate-descent
least-squares step for that linear model --- `centreA -= xmm6 / [ebp-0x34]`, `centreB -=
xmm5 / [ebp-0x2c]` (`0x8f5a1`--`0x8f5bd`) --- followed by an ordering swap, a clamp into `[0,1]`
(`minss`/`maxss` at `0x8f5cc`--`0x8f5d4`) and the convergence floor: the pass is abandoned once
`1/256` (`0x1139208`) exceeds the centre separation (`0x8f28d`) or `1/64` (`0x1139210`) exceeds both
squared residual sums (`0x8f5d8`, `0x8f5ea`), and at most eight passes run (`cmp eax, 8` at
`0x8f60c`). It writes the two converged coefficients through its out-pointers (`0x8f63f`,
`0x8f648`/`0x8f663`). The caller converts both to bytes (`mulss 255`, `cvttss2si`, `movzx`) and,
when the count is 8 and both bytes agree (`cmp esi, 8` / `cmp cl, dl` at `0x8ff8b`--`0x8ff92`),
takes the fast exit that writes that one byte to `[edi]`/`[edi+1]` and zeroes the rest --- the fully
representable case. Otherwise the two coefficients are blended into a 4-float palette at
`[ebp-0x20]`..`[ebp-0xc]`: the 6-color path uses weights `0.8`/`0.2`
(`0x11fd238`/`0x11fd194`) and `0.6`/`0.4` (`0x11fd1f0`/`0x11fd1cc`) with `4.0` (`0x11fd4d0`); the
8-color path uses the sevenths `1/7` (`0x1139224`), `2/7` (`0x113922c`), `3/7` (`0x1139230`),
`4/7` (`0x1139238`), `5/7` (`0x1139240`), `6/7` (`0x1139244`). The palette base pointer `0x1139134`
(6 colors) or `0x113914c` (8 colors) is stored at `[ebp-0x1a8]` (`0x8fff3`/`0x90082`).

**Per-pixel nearest-color loop (pinned).** The main loop `0x90210`--`0x903a2` walks the source
block again (`esi` counts entries, `edi` steps by 16 bytes; the `0x20000`-flag path re-adds
`[ebp + esi*4 - 0x84]` at `0x90240`). The distance to the palette entry is computed against the
pass-1 bounds (`subss xmm3`, `mulss [ebp-0x1a4]` --- the reciprocal computed at `0x90193` when the
bounds are not degenerate), and classified: inside the low band (`0x9026d`: `ecx == 6` and
`0.5 * xmm3 <= value`) keeps index 6; above the high band (`0x90286`--`0x902a4`: `xmm6 + 1.0`
scaled) selects index 7; the in-between case calls `FUN_00e53b10` (the 385-byte shared float-to-index
helper: `movd eax, xmm0` / `and eax, 0x7fffffff` / `cmp eax, 0x7f800000` reject NaN and infinity,
then a fixed-point quantize with a tier constant in `xmm5` and an `edx = 0x10` slow path at
`0x73c83`) at `0x902b6` to turn the normalized value into a bucket, then indexes the table at
`[ebp-0x1a8]` (`mov ecx, [edx + eax*4]` at `0x902ce`). The index is packed into the 3-bit tag
accumulator: `shl eax, 0x15` / `or edx, eax` at `0x902dc`--`0x902df` (three bits per pixel, entry
`esi`), and the same error-diffusion scatter as pass 1 runs with the palette index in place of the
snapped value (`0x902f5`--`0x9036c`). Every 16 entries the 3-byte little-endian tag word is
written out (`mov byte [ecx-1], dl` / `shr eax, 8` / `shr edx, 0x10` at `0x903d7`--`0x903e8`) and
the accumulator resets --- 16 pixels x 3 bits = 6 bytes of tag data per 16-byte destination row,
which is why the destination stride stays 16 while only 3 bytes are color.

**Zeroing and cookie (pinned).** Both the `0x20000`-flag setup and the pass-2 re-entry zero the
64-byte correction table with `memset([ebp-0x84], 0, 0x40)` (`0x8fd74`, `0x901c1` via
`0xe5458d`), and every return path re-checks the stack cookie (`xor ecx, ebp` /
`call 0xe52e4c` = `__security_check_cookie` at `0x8fed2`, `0x8ffa9`, `0x9040a`).

**What the bytes do not settle.** The owning class or module is not named by any literal in this
body; the format-id table at `0xe654b0` and the dispatcher's callers are read from the call graph,
not from a symbol. Which texture formats the ids `0x47`..`0x51` name in the public API is not
decided by this body --- the page binds the id `0x49` to this body, not a format name. The
semantics of the `0x20000` flag (the additive correction table) are read from its dataflow, not
from a named engine constant.

## Bound addresses

| VA | role |
|---|---|
| `0x8fd10` | entry (`[ebp+8]` dest descriptor, `[ebp+0xc]` 16-float source, `[ebp+0x10]` flags) |
| `0x8fd19` | cookie load `[0x123c034]` |
| `0x8fd33`--`0x8fd4f` | 256-byte source copy to `[ebp-0x184]` (16 x `movups`) |
| `0x8fd5c` | `0x20000` flag test; `[ebp-0x84]` correction table zeroed at `0x8fd74` |
| `0x8fda0`--`0x8fe6e` | pass 1: snap to byte, min/max bounds, error-diffusion scatter |
| `0x8fe9c` | `FUN_00e70520` (color encode); sentinel `0xffff` exit at `0x8febd` |
| `0x8ff17` | `FUN_00e6f140` (two-centre k-means); sizes 6/8 chosen at `0x8feee`/`0x8fef9` |
| `0x8fff3` / `0x90082` | palette index table base `0x1139134` / `0x113914c` |
| `0x901b6`--`0x901c1` | second `memset` of the correction table |
| `0x90210`--`0x903a2` | per-pixel nearest-color loop, 3-bit tag packing at `0x902dc` |
| `0x902b6` | `FUN_00e53b10` (float-to-index helper) |
| `0x903d7`--`0x903e8` | 3-byte tag write per 16 pixels |
| `0x9040a` | `__security_check_cookie` (`0xe52e4c`) |

## Direct call edges

| site | target | role |
|---|---|---|
| `0x8fd74`, `0x901c1` | `0xe5458d` | `memset(correction_table, 0, 0x40)` |
| `0x8fe9c` | `0xe70520` | shared color encoder (format family) |
| `0x8ff17` | `0xe6f140` | two-coefficient palette fit (writes two coefficients, no return value) |
| `0x902b6` | `0xe53b10` | shared float-to-index helper (NaN/inf reject, fixed-point bucket) |
| `0x8fed2`, `0x8ffa9`, `0x9040a` | `0xe52e4c` | `__security_check_cookie` |

Static reference: `0xe653ff` (inside `FUN_00e653b0`, case `0x49`) stores `0xe6fd10` into the
caller's out pointer. Direct callers: none in .text --- the body is reached only through that
function pointer.

## Constants

| value | address | role |
|---|---|---|
| `255.0` / `1/255` | `0x11fd688` / `0x11fd0cc` | float<->byte snap |
| `0.5` | `0x11fd1d4` | rounding bias / band midpoint |
| `1.0` | `0x11fd27c` | single-color collapse test |
| `0.4375` / `0.1875` / `0.3125` / `0.0625` | `0x1139234` / `0x1139228` / `0x11fd1a8` / `0x11fd14c` | pass-1 error-diffusion weights |
| `0.8` / `0.2` / `0.6` / `0.4` / `4.0` | `0x11fd238` / `0x11fd194` / `0x11fd1f0` / `0x11fd1cc` / `0x11fd4d0` | 6-color blend weights |
| `1/7`..`6/7` | `0x1139224` / `0x113922c` / `0x1139230` / `0x1139238` / `0x1139240` / `0x1139244` | 8-color blend weights |
| `0x1139134` = `[0,2,3,4,5,1]` | `.rdata` | 6-color palette index table |
| `0x113914c` = `[0,2,3,4,5,6,7,1]` | `.rdata` | 8-color palette index table |
| `1/256`, `1/64` | `0x1139208`, `0x1139210` | convergence epsilons inside `FUN_00e6f140` |
| ramp pairs | `0x113916c`/`0x1139184`, `0x113919c`/`0x11391bc` | fixed blend ramps in `FUN_00e6f140` |
| `0x123c034` | `.data+0x34` | stack cookie |
| `0x20000` | flag bit | additive-correction-table enable |

## Regenerate

```
python evidence/deep/coverage/scout-t70-capture.py
python tools/coverage_ledger.py
```
