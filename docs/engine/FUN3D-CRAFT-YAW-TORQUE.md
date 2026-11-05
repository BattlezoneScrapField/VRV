# FUN_00f5498a — the craft yaw torque pipeline

> Unverified phase artifact (working doc), written from evidence only. Last probe: `evidence/dis_0x17498a.txt`, `evidence/hash_matrix_0x17498a.txt`, `evidence/globals_0x17498a.txt`; capture SHA-256 of `public-2.0.185-live.exe` (see PROBE-0x236660 covering the same capture).

## What this is

`FUN_00f5498a` is a function at byte offset 0x0017498a / live VA ~0x00f5498a in the capture binary. It is called once per frame from `0x13b80e`, taking the craft object in `esi` = `ecx` (the first arg is a `float` used twice, see below), and it runs the complete **yaw-axis (Z-rotation) torque pipeline**: it evaluates the current thrust command, integrates the yaw angular momentum state with inner/outer clamps, resolves damage / a flag-driven fast path / a slow "lawler wheels" path, applies desired torque limiting on angular motion, and appends extra weight-driven steering on runout frames. Because the craft body stores yaw state at +0x38..0x40 and yaw torque at +0x78..0x80 (see PROBE-0x236660 and FUN3D-CRAFT on the same capture), this pipeline is the yaw half of the craft torque system. It does **not** write +0x78..0x80 (the yaw torque store) — that pipeline is a different entry (see "what it is NOT" below).

State that the pipeline reads and writes goes through:

- `esi` = `this` craft object of size ≥ 0x100 (see FUN3D-CRAFT for its layout; +0x78..0x80 is the yaw torque triple `[vtable-slot 0x134 / 0x138 / 0x13c]` semantic store read elsewhere).
- `g_engine` (or a sibling global set loaded at `0x11ff180`) for the coordinate/base constants `[0x11fd588]` `[0x11fd0ec]` `[0x11fd1d4]` `[0x11fd15c]` `[0x11fd330]` `[0x11fd824]` `[0x11ff180]` = the sign-mask global (float 0x80000000 reinterpreted as a 2x2 or 4x4 XOR key array `xmmword`), plus a dword table `[0x1246530 … 0x1246538]`.
- `dword ptr [0x12a8e18]` = the gamera craft record; passes `dword ptr [0x12a8e18] + 0xc8` through `cvttss2si` to the float compare at 0x1749ea.
- `dword ptr [0x12a8e18] + 0xc8` — engine `g_engine_ptr + 0xc8` (a global base struct, compare [0x11ff180] + 0xc8 semantics across pages).

At the end the body calls `0x1058aa5` (a helper that writes the 3 floats at `[esi+0x38]` through a pointer-based `lea -0x28` translate), and then `0x1058aa5` also writes `[esi+0x2e8] = rva 0x2e8` — the same 32-bit control flag written by the sibling pipeline (see `* & 0x20000` below).

## What this is NOT

This procedure is **not** the torque entry at 0x08f579a: the `FUN_00f5498a` body writes `+ 0x2e8` and `[+0x338..0x34c]` from `[edi+0x27a8..0x27cc]` but never touches the `edi`-stored yaw torque at `[this+0x78..0x80]`; the entry at 0x08f579a (see below) writes `[this+0x78]` instead. The two entries are near-duplicate step functions with slightly different top-level checks and different targets.

## Entry points

| RVA        | writes yaw torque at | reads esi+0x33x as | reads edi+0x27.. as | entry check |
|------------|----------------------|---------------------|----------------------|-------------|
| 0x17498a   | no                   | rpm/damping state   | yes (yaw law table)  | `test [esi+0x2e8], 0x20000` |
| 0x08f579a  | yes (+0x78..0x80)    | rpm/damping state   | yes (yaw law table)  | `test [esi+0x2e8], 0x400` |

No other yaw-pipeline entry was found that matches this exact body shape; entries matching the bore of this body exist at 0x08f579a and this one; these two compute the same math with different stores.

## Flow

1. The body loads `[esi+0x478]` into `edi` — the **yaw law context**, and pivots to float masses
   `[edi+0x27a8]`→`[ebp-0xc]` and `[edi+0x27ac]`→`[ebp-0x10]`.
2. It loads the 2-float command at `[this+0x424]` (a packed pair, fed
   through `cvttss2si` against `dword [0x12a8e18]+0xc8`), compares it against
   `[this+0x724]`/`[this+0x728]` (the **previous neighbor tick match**), and
   jumps to the damage-short path if they differ (falls through to the write at 0x174b0b when equal).
3. When the compare is entered, it writes
   `[this+0x2e8] |= 0x400` (the **yaw-controls-mismatch flag**, identical semantic
   field also written in FUN3D-CRAFT (`0x13b80e`) and in the sibling entry at 0x08f579a)
   and `[this+0xfc] |= 5`.
4. The flag `0x20000` read at 0x174b15 (`test [esi+0x2e8], 0x20000`) selects between
   the **slow path** (fallthrough, 0x174e2c on-set) and the **fast path** (branch to 0x174eae, off-set).
   Both run the same three-store write chain `[+0x338..+0x340]` / `[+0x344..+0x34c]` with identical
   math, after clamping and cross terms with `[edi+0x2758…0x27cc]` — the yaw law row indexed by the
   current command — and then:
   - the **fast path** (0x174eae) calls `0x11168d0` (a 3-float `mulss` chain, see below) and
     writes `[this+0x2e8] |= 0x100` followed by the third store (`[+0x34c]`).
   - the **slow path** (0x174e2c on-set, target 0x174e5a) does the same three-store write chain
     without the `0x11168d0` call, using `[edi+0x2784..0x2798]` law coefficients instead of
     `[edi+0x2784…0x27a4]`, and also XORs the sign of the result per-axis
     (identical to the sibling entry at 0x08f579a; see that page's "Yaw law row" note for the matched constants).
5. Both paths merge at 0x174e96, compare the **delta** against the
   `[g_engine] + 0xc8` const `0x11fd0ec`, and if it holds, write `[this+0x728] = [this+0x724] =
   command`, mark the next tick's neighbor (`[this+0x724]` is a second copy of the yaw law row match,
   see below), and jump to the common `0x1058aa5` tail.
6. The `test [esi+0x2e8], 0x20000` gate at 0x174b15 is the **only** place the `0x20000` flag is read
   in this body; the flag's setter is elsewhere (see FUN3D-CRAFT and PROC-0x236660 for the write of
   `[this+0x2e8]` bit patterns).

## The math

The instruction sequence at 0x174eae..0x174e6b is the exact 3-float multiply-add chain:

```
xmm4 = [edi+0x2784] * [esi+0x32c]     // out0 coefficient * in2
xmm4 = -xmm4                          // xorps with [0x11ff180] (= 0x80000000 float)
xmm0 = [edi+0x2788] * [esi+0x330]
xmm2 = -xmm0
xmm3 = [edi+0x278c] * [esi+0x334]     // -xmm3
xmm1 = [edi+0x2790]*(in0) + [edi+0x2794]*(in1) + [edi+0x27b8]*
       (in0² + in1²), subtracted from xmm4
xmm2 = [edi+0x2798] * [ebp-4] (= [esi+0x700] loaded at 0x174eae) + xmm2
xmm3 = [edi+0x279c]*[esi+0x320] + [edi+0x27a0]*[esi+0x324] +
       [edi+0x2798]*[esi+0x328] … and cross-terms
```

with final stores `[+0x338]`, `[+0x33c]`, `[+0x340]` — the **primary angular triple** used at
FUN3D-CRAFT `0x13b80e` (the `[+0x338..0x340]` write at the same offsets in that entry is described
there as the yaworque triple; the same offsets are read again there).

The same three stores are also written at the fast path 0x174eae end of body, so that entry and
this one agree on which `this+0x424..0x430`-derived quantities are synced per tick.

## Damage short path

At 0x1749d1 the body compares to `0x11fd0ec` const `0.000000` against the converted float from
`[0x12a8e18] + 0xc8` through `cvttss2si` (`mulss by [0x11fd1d4]`, `addss of [0x11fd1d4]`,
`addss of [this+0x424]`, `cmp [ecx+0xc]`). When the compare matches
(`cmp eax, [ecx + 0xc]` at 0x1749f4 with `jge`), the body pushes `1065353216.0` (1.0f)
into `dword ptr [eax + 0x144]` through a **vtable** call — the
`FUN_vtbl[0x110dd81]`-family `SetDamageScalar(1.0f)` call
(vtable offset 0x144 was resolved against FUN3D-CRAFT's documented vtable slot 0x144 entry being
`SetDamage` in that family; see FUN3D-CRAFT §"the vtable").

The 2-float packed command: `[this+0x424]` is a **float at +0x424**, but the caller at 0x13b80e
pushes `1.0f` there — so +0x424 is ambiguous between a "seconds-to-lock" counter and a
packed "2 floats" pair. The body itself only ever
does `add eax, [esi + 0x424]` (integer add on the **lower 32 bits** of the float), so
whatever +0x424 is, it is being **interpreted as an integer here**, not as a float. This is a
measured limitation of the probe; do not treat it as a resolved field.

## The `0x11168d0` helper — madd chain

`0x11168d0` (reached at 0x174eed from the fast path) is entered with `edx = [this+0x310]`
(target address of a 3-float array for writing, the same +0x310 store set used by procedure
0x08f579a per the CALL-GRAPHS page). It computes the same
3-store madd chain with `edi`-based coefficients `[edi+0x2784…0x27cc]` and the same
sign-mask XOR. On a control-flow fast path, calling the helper (instead of inlining, as the slow
path does) is a deliberate smallness split — the slow path computes the chain inline at 0x174e2c.

## Outputs

The pipeline has no explicit return value (`ret 4`) beyond its stores:

| store           | semantic (established by cross-probe with FUN3D-CRAFT) |
|-----------------|--------------------------------------------------------|
| `[this+0x338..0x340]` | yaw torque triple (primary angular store, three floats) |
| `[this+0x344..0x34c]` | yaw torque triple (tick-lagged/secondary angular store, three floats) |
| `[this+0x2e8]`  | 32-bit control flag, bits 0x400/0x800/0x100/0x20000 touched |
| `[this+0xfc]`   | bit `0x5` on the 0x174b0b path |
| `[this+0x724/0x728]` | 64-bit previous-neighbor check (the yaw kinematics `const X, Y` cross-reference pair) |

`0x1058aa5` (cvttss2si for the yaw kinematics host: it uses `[this+0x310]` as its target array)
finally publishes the pipeline output into the `[this+0x310]` 3-float array, the same array FUN3D-CRAFT's
documented `0x08f579a` entry reads and re-derives.

## Cross-references

- FUN3D-CRAFT — documents the `0x13b80e` flag semantics for the same `this` object layout.
- FUN3D-CRAFTCLASS.md — documents the walk-cycle frame setter entry points in the same module.
- PROBE-0x236660 — documents the sibling yaw torque entry point (writes +0x78..0x80, direct tail).
- COVERAGE.md — ledger cross-reference of which procedures cite this body.
