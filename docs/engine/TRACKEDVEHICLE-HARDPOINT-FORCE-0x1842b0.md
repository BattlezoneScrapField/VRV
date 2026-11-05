# TrackedVehicle hardpoint force at `0x1842b0`

This body is a private, non-virtual `TrackedVehicle` method that walks the six hull
hardpoints of one tracked vehicle, tests each against a band and a radius supplied by
the vehicle's configuration record, computes a falloff with a fast inverse square root
and accumulates the result into a force vector and a torque vector. It is the leaf that
both vehicle-side callers share: it performs no call of its own, so it is named from the
bodies that reach it and the RTTI of their vtables, not from any symbol.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Image base `0xde0000`; code addresses are RVAs and bracketed globals, tables and
imports are VAs. Disassembly is retained at
`evidence/deep/coverage/capture-disassembly-0x1842b0.txt` (372 lines), census at
`evidence/deep/coverage/scout-t90-0x1842b0.json`. Regenerate both with
`python evidence/deep/coverage/scout-capture.py --ticket T-90 --rva 0x1842b0`.

<!-- procedure-contracts: 0x1842b0 -->

## Contract

#### RVA `0x1842b0` (VA `0xf642b0`) — `TrackedVehicle` six-point force/torque accumulator

**Identity (pinned by RTTI, not by symbol).** The body is not a vtable entry: scanning the
whole capture for the little-endian VA `0xf642b0` returns no reference, so no virtual table
and no data table holds it. It is reached only by the two direct `call` sites below, both of
which load `ECX = ESI` (the vehicle) immediately before the call. One of its callers,
`FUN_00f65b5e`, occupies slot 2 of the primary vtable at `0x11a64d8`, whose complete-object
locator points at TypeDescriptor `. ?AVTrackedVehicle@@`; the other, `FUN_00f65607`, occupies
slot 32 (`0x80`) of that same `TrackedVehicle` vtable and of the `AssaultTank` vtable
`0x119a448` and the `ServiceTruck` vtable `0x11a4d94`, the same slot index in each derived
class, i.e. a virtual method defined once in the `TrackedVehicle` layout. The retained
`.rdata` next to the vtable names the translation unit:
`e:\bigboat\bz2\source\fun3d\trackedvehicle.cpp` (VA `0x11a6438`), and the class-registration
label `CLASS_TRACKEDVEHICLE` sits at `0x118d778`.

**Inventory row equals body (no KL-001 tail).** The inventory row for this procedure is
1,665 bytes (`0x1842b0`–`0x184930`) and 372 instructions; body SHA-256
`2ebc8c757d6a85086060471771d9b6030e0ea2d542b4ce244dc0f4304a118713`. The last decoded
instruction is the only `ret`, a `ret 0x10` at `0xf6492e` that ends on the byte before the row
boundary; the very next row begins at `0x184931` (`FUN_00f64931`, 457 bytes). Unlike the
`ExplosionClass` constructor this row is a true body boundary, so there are no unattributed
bytes to describe.

**Calling convention (pinned).** `ECX` is the `TrackedVehicle` and is copied to `EDX` at
`0xf642b3`. There are four caller-cleaned stack arguments, confirmed by the `ret 0x10`
epilogue:

| argument | frame slot | shape observed in the body |
|---|---|---|
| transform | `[ebp+8]` | pointer to a 4×4 float matrix, columns at `+0x00`/`+0x10`/`+0x20`, translation at `+0x30`/`+0x34`/`+0x38` |
| points | `[ebp+0xc]` | pointer to an array of 32-byte elements; element stride `0x20`; `+0x00`/`+0x04`/`+0x08` a float triple, `+0x0c` a scalar, `+0x10` a presence dword |
| out | `[ebp+0x10]` | pointer to a six-float output array, stride 4 |
| scale | `[ebp+0x14]` | a scalar, negated inside the body and used to scale the impulse |

The return value is `AL` (the byte at `[ebp-1]`), set to `1` whenever any hardpoint falls
inside the configuration band and otherwise `0`.

**Source-pointer fallback (`0xf642b8`–`0xf64316`).** The body reads two track sources, each
contributing the sum of two adjacent floats. It prefers the pair `[this+0x8dc]` and
`[this+0x8e0]` when `[this+0x8dc]` is non-zero (`test ecx, ecx` / `je` at `0xf642be`),
reading `+0x174`/`+0x178` from each and summing them; when `[this+0x8dc]` is null it falls
back to `[this+0x8d4]` and `[this+0x8d8]`, reading `+0x16c`/`+0x170` from each. The second
sum is negated with `xorps xmm1, [0x11ff180]` (the `-0.0` sign mask), so the two sides enter
the loop with opposite sign. The caller `FUN_00f65b5e` calls `0x100462a` with
`ECX = [esi+0x8d4]` and again with `ECX = [esi+0x8d8]` at `0xf66636`/`0xf66653`, which is how
the fallback pair is prepared.

**The six-point loop (`0xf6435b`–`0xf64922`).** The counter `ESI` runs `0`..`5`
(`cmp esi, 6` / `jl` at `0xf6491f`). Five running pointers advance one stride per pass, all
starting from `this`:

| running pointer | start | stride | role |
|---|---|---|---|
| out array | `[ebp+0x10]` | 4 | six-float result, written |
| point element | `[ebp+0xc] + 4` | `0x20` | 32-byte element, read |
| band floats | `this+0x8ec` | 4 | six-float array, written at `0xf647b3`; the prior value is re-read at `0xf64565` |
| local hardpoints | `this+0x90c` | 12 | vec3 array, read (used at `-8`/`-4`/`0` → `this+0x904`) |
| flag bytes | `this+0x8e4` | 1 | six-byte array, written |

The strides are applied at `0xf64907` (`+0xc`), `0xf6490b` (`+4`), `0xf64915` (`+0x20`)
and the flag index is `[edx + esi + 0x8e4]`.

**Per-point default and gate (`0xf6435b`–`0xf6437b`).** At the top of each pass the body
writes `out[i] = -([this+0x478] → [+0x381c])` (`movss xmm0, [ecx+0x381c]`, `xorps` with the
sign mask, store at `0xf6436d`). It then reads the element's presence dword `[ebp+0xc] +
i*0x20 + 0x10`; when that dword is zero the pass jumps straight to the epilogue of the loop
(`je 0xf64905`), which clears the flag bit and leaves the default in `out[i]`. So the third
argument is cleared to a sentinel for every inactive hardpoint, not left untouched.

**First transform (`0xf6437b`–`0xf64406`).** With `v = this+0x904 + 12i` the body computes
`p = M·v + t` using the three matrix columns and the translation of `[ebp+8]`, one row at a
time. The partial row sums are kept in `[ebp-0x3c]`, `[ebp-0x2c]` and `[ebp-8]` and the
translated components in `[ebp-0x10]`, `[ebp-0x14]` and `[ebp+0xc]`.

**Second transform and the divide (`0xf64444`–`0xf644d4`).** The same matrix columns are dot
with the element's own float triple (`[edi-4]`, `[edi]`, `[edi+4]`), the element scalar
`[edi+8]` is added, and the body divides the accumulated dot by its fourth component with
`divss xmm7, [ebp-0xc]` at `0xf644ba` — a homogeneous divide whose quotient lands in
`[ebp-0x20]` and whose derived components land in `[ebp-0x10]`, `[ebp-0x14]` and `[ebp+0xc]`.

**Band test (`0xf644fe`–`0xf64558`).** One scalar `xmm2` is compared against the two band
bounds of the configuration record at `[this+0x478]`. If `xmm2 > [record+0x381c]`
(`comiss` / `ja 0xf6452b`) the scalar is clamped down to that bound and stored to
`[ebp-0x20]`. Otherwise the return byte `[ebp-1]` is set to `1` (`0xf64516`), and when
`[record+0x3818] > xmm2` the body forms `xmm7 = ([record+0x3818] - xmm2) · 3.0` with the
slope constant `0x11fd478`. The hardpoint's own state byte `[edx + esi + 0x8e4]` is then
tested (`cmp` at `0xf64533`, `je 0xf64580` at `0xf64558`): it holds the flag this hardpoint
was left with by the previous call, and when it is zero the body skips the clamp block below
and joins the scale path at `0xf64580`.

**Attenuation scale (`0xf6453e`–`0xf6462c`).** The band value is negated (`xorps` with the
sign mask) and stored to `out[i]` at `0xf64550`. When the hardpoint's stored state byte was
non-zero, the difference between the current band value and the value held in the
`this+0x8ec` slot is taken and scaled — `(xmm2 - [this+0x8ec+i]) · arg4` — and clamped to
`[-20.0, 20.0]` (`0x11fd86c`, `0x11fd5c0`) into `xmm1` (`0xf6455a`–`0xf64578`). That scaled
delta is then multiplied by `[this+0x8cc]`, while the band ramp is scaled by `[this+0x8c8]`
and offset by `[this+0x8c4]`; the two vehicle vectors `[this+0x32c]/[this+0x330]/[this+0x334]`
and `[this+0x320]/[this+0x324]/[this+0x328]` supply the reference components the per-point
force rows are formed from.

**Mean-square offset (`0xf64636`–`0xf6472c`).** Three components derived from the transformed
geometry are combined with the element's float triple — a dot and two differences at
`0xf64689`–`0xf646c6` — each scaled by `-arg4` (`xorps` at `0xf6467d`). The body then forms
the scaled sum of squares: each component squared and summed, `1/6` (`0x11fd184`, `0x3e2aaaab`)
applied to each component and `1/36` (`0x11fd11c`, `0x3ce38e39`) applied to the sum, while the
per-component `x/6` values are kept in `[ebp-0x40]`, `[ebp-0x30]` and `[ebp-0x3c]` for the
accumulation below. The comparison value is `r = [record+0x3828] · xmm7` squared
(`0xf646f3` multiplies the record radius by the band scale, `0xf6470e` squares it); when the
sum exceeds `r²` the body takes the attenuation branch and otherwise stores a zero force
(`jbe 0xf647a6`).

**Fast inverse square root (`0xf6472e`–`0xf647a4`).** The attenuation is the classic bit-hack
`1/sqrt`: `mov eax, 0x5f375a86` (`0xf64736`), `sar ecx, 1` and `sub eax, ecx` produce the
seed, and one Newton step refines it with the constants `0.5` (`0x11fd1d4`) and `1.5`
(`0x11fd330`). This is the only immediate in the body that is not a code address in this
image.

**Accumulation (`0xf647ab`–`0xf6490e`).** The body subtracts the translation `[arg1+0x30]`,
`[arg1+0x34]`, `[arg1+0x38]` from the first transform's components (`0xf647c4`, `0xf647e8`,
`0xf647fb`) so they are expressed relative to the transform origin, then:

| accumulator | offsets | terms |
|---|---|---|
| force | `+0x338`, `+0x33c`, `+0x340` | read-modify-write of the rotated per-point deltas (`0xf64814`, `0xf64824`, `0xf64838`) |
| torque | `+0x344`, `+0x348`, `+0x34c` | cross-product terms of the deltas, scaled by `[this+0x35c]` (`0xf64851`), `[this+0x368]` (`0xf64859`) and `[record+0x3868]` (`0xf64861`) |

`CL` is set to `1` at `0xf64869` for an active in-band point and cleared to `0` at the two
skip exits (`0xf64375` for an absent element, `0xf64905` for an out-of-radius point); the byte
is written to `[edx + esi + 0x8e4]` at `0xf6490e`, where the next call reads it. The band value
is written to the `this+0x8ec` array at `0xf647b3`. The epilogue returns `AL = [ebp-1]`, so the
caller learns whether any hardpoint landed inside the band.

**Callers (pinned).** Two direct call sites reach this body; neither caller has a direct
caller of its own, so both are dispatched only through their vtables:

| site | owner | what the caller is |
|---|---|---|
| `0x185972` | `FUN_00f65607` (`0x185607`, 900 bytes), virtual slot 32 (`0x80`) of `TrackedVehicle` vtable `0x11a64d8`, `AssaultTank` vtable `0x119a448`, `ServiceTruck` vtable `0x11a4d94` | Immediately before the call it zeroes the two torque slots `[esi+0x348]` and `[esi+0x34c]` (`0xf65916`), sets `[esi+0x324] = 0.8` (`0x3f4ccccd`, `0xf65924`), clears 192 bytes of the point array (six 32-byte elements, `0xf65934` loop), calls the sibling `FUN_00f64931` with `ECX = esi` and two arguments (`0xf6594e`), then pushes `arg4 = 0.3333f` (`0x3eaaaaab`, `0xf65954`) and the three pointers. The pre-zeroing of the accumulators shows `+0x338..+0x34c` are per-call sums, not persistent state |
| `0x186681` | `FUN_00f65b5e` (`0x185b5e`, 4,598 bytes), virtual slot 2 of `TrackedVehicle` vtable `0x11a64d8`; the `float_chain_body` of `GAP-CONTRACTS.md` | Calls `0x100462a` with `ECX = [esi+0x8d4]` (`0xf66636`) and `ECX = [esi+0x8d8]` (`0xf66653`) — the fallback source pair this body reads — then pushes a scalar taken from `[esp+0x80]` and the three pointers |

**Callees (pinned).** None. The body makes no direct call and no indirect call; the census
records `calls = []`, 9 conditional jumps, 5 direct jumps and 1 return, all internal. It is a
true leaf, so its behaviour is a pure function of the capture bytes and its arguments.

**What the bytes do not settle.** No symbol names this method, so the page names it by the
class RTTI of its callers and by its argument shape. The pointers `[this+0x8d4]`/`[this+0x8d8]`
and `[this+0x8dc]`/`[this+0x8e0]` are two interchangeable track sources selected by a null
test; the bodies they point at are not entered here, so the field offsets `+0x16c`/`+0x170`
versus `+0x174`/`+0x178` are recorded as reads, not as a named quantity. The orientation of the
4×4 matrix (column-major columns plus a translation column) is read from the operand order, not
from a type. The record reached through `[this+0x478]` is treated as a configuration object with
band bounds at `+0x3818`/`+0x381c`, a radius at `+0x3828` and a torque scale at `+0x3868`; the
page states those roles as observed, not as a declared struct. The reading of `+0x338..+0x340`
as a force and `+0x344..+0x34c` as a torque is from the cross-product shape and the caller's
zeroing, not from a name. Two fields are persistent rather than per-call: the state byte
`+0x8e4+i` and the band value `+0x8ec+4i` are each read before they are rewritten in the same
pass, so they carry the previous call's result for that hardpoint, but the bodies that read
them elsewhere are not entered here. No procedure was executed: every claim is a static
reading of the capture at the SHA-256 stated at the top.

## Bound addresses

Entries below are RVAs for code and VAs for data.

| address | role |
|---|---|
| `0x1842b0` | entry (VA `0xf642b0`); `ECX` = `TrackedVehicle`, copied to `EDX` at `0xf642b3` |
| `0x1842b8`–`0x184316` | source-pointer fallback: prefer `[this+0x8dc]`/`[this+0x8e0]`, else `[this+0x8d4]`/`[this+0x8d8]` |
| `0x184320` | `ECX = [this+0x478]`, the configuration record |
| `0x18435b`–`0x18437b` | loop head; default `out[i]` write; element presence gate |
| `0x18437b`–`0x184406` | first transform `p = M·v + t`, `v = this+0x904 + 12i` |
| `0x184444`–`0x1844d4` | second transform and `divss` homogeneous divide at `0xf644ba` |
| `0x1844fe`–`0x184558` | band test against `[record+0x381c]` / `[record+0x3818]`; `[ebp-1] = 1` at `0xf64516`; ramp `3.0` |
| `0x184533`/`0x184558` | hardpoint state byte read at `[edx + esi + 0x8e4]` (value left by the previous call); zero skips the clamp block |
| `0x184550` | `out[i] = -band value` |
| `0x18455a`–`0x184578` | clamp `-20.0` / `20.0` against `[this+0x8cc]` |
| `0x184580`–`0x18462c` | attenuation scale from `[this+0x8c4]`, `[this+0x8c8]`, `[this+0x8cc]`, `[this+0x320]`–`[this+0x334]` |
| `0x184636`–`0x18472c` | mean-square offset `/36`; radius `[record+0x3828] · xmm7` squared; threshold branch |
| `0x18472e`–`0x1847a4` | fast inverse square root, magic `0x5f375a86`, `0.5` / `1.5` Newton step |
| `0x1847ab`–`0x184809` | subtract translation `[arg1+0x30]`/`[arg1+0x34]`/`[arg1+0x38]` |
| `0x184814`–`0x184844` | force accumulate `[this+0x338]`/`[this+0x33c]`/`[this+0x340]` |
| `0x184851`–`0x1848f3` | torque accumulate `[this+0x344]`/`[this+0x348]`/`[this+0x34c]`, scales `[this+0x35c]`, `[this+0x368]`, `[record+0x3868]` |
| `0x18490e` | flag byte store `[edx + esi + 0x8e4] = CL` |
| `0x18491f`–`0x184922` | loop test `cmp esi, 6` / `jl 0xf6435b` |
| `0x18492e`–`0x184930` | `ret 0x10` (row/body end; sibling `FUN_00f64931` starts at `0x184931`) |
| `0x184931` | adjacent row `FUN_00f64931` (457 bytes), called by `FUN_00f65607` just before this body |
| `0x185607` | caller `FUN_00f65607`, virtual slot 32 of the `TrackedVehicle` vtable |
| `0x185b5e` | caller `FUN_00f65b5e`, virtual slot 2 of the `TrackedVehicle` vtable |
| `0x11a64d8` | `TrackedVehicle` primary vtable (slot 2 = `FUN_00f65b5e`) |
| `0x119a448` | `AssaultTank` vtable (slot 32 = `FUN_00f65607`) |
| `0x11a4d94` | `ServiceTruck` vtable (slot 32 = `FUN_00f65607`) |
| `0x11a6438` | source path `e:\bigboat\bz2\source\fun3d\trackedvehicle.cpp` |
| `0x118d778` | class-registration label `CLASS_TRACKEDVEHICLE` |
| `0x11ff180` | float `-0.0` (sign mask, four uses) |
| `0x11fd478` | float `3.0` (band ramp slope) |
| `0x11fd5c0` | float `20.0` (upper clamp) |
| `0x11fd86c` | float `-20.0` (lower clamp) |
| `0x11fd184` | float `1/6` (`0x3e2aaaab`) |
| `0x11fd11c` | float `1/36` (`0x3ce38e39`) |
| `0x11fd1d4` | float `0.5` (Newton step) |
| `0x11fd330` | float `1.5` (Newton step) |

## Regenerate

```
python evidence/deep/coverage/scout-capture.py --ticket T-90 --rva 0x1842b0
python tools/coverage_ledger.py
```
