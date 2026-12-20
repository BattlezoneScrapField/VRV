> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0xe3848`
> Historical page: `OBJPROC-ROT-BASIS-TEST-0xe3848.md`
> Historical page SHA-256: `2b4b9b0a25053ffb32226b97d1f3f73ebff97fdf075b267062b6834abc9fa3b4`
> Revision ticket: T-610

# Rotated-basis offset and four-way test at `0xe3848`

A `thiscall` that returns a byte in `al` and takes its angle in `xmm1`. The body
builds one world-space point out of two rows of the owner's matrix, rotates the
pair by two float helpers, adds the owner's position, and then runs four
conditional tests whose results are OR-ed together. The page documents the
measured arithmetic and the call order; it does not name the tests.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `6640f0f6e5a595f34e6ccb151dfd300c81d0a8d70f764cf2c6bb5296244760b7`.
Disassembly is retained at
`evidence/deep/coverage/capture-disassembly-0xe3848.txt` (91 lines), census at
`evidence/deep/coverage/scout-t98-0xe3848.json`. Image base `0xde0000`; the
addresses below are VAs.

<!-- procedure-contracts: 0xe3848 -->

## Contract

#### RVA `0xe3848` (VA `0xec3848`) — basis offset plus four tests

**Arguments.** `ecx` is `this`; `xmm1` is an angle. The 8-aligned frame is
`0x30` bytes and the body pops nothing at exit (`ret`), so the `xmm1` argument
is register-only. The owner world pointer is `[this + 0x14]`, read at
`0xec3874`.

**Two float helpers.** `0xec385e` calls `0x11172a0` with the argument moved to
`xmm0` and keeps its result at `[esp + 8]`; `0xec386f` calls `0x111727f` with
the same float. The body then holds one result in `xmm1` and the other in
`xmm2`. A single-float argument with a float result is the shape of the
compiler's `sinf`/`cosf` pair, but the assignment is not established here, so
the two are named *first* and *second* helper.

**Rotated rows.** `0xec3880`..`0xec38c4` multiplies one row of the world basis
by the first result and adds it to another row scaled by the second:

| output | world row | helper scale |
|---|---|---|
| `xmm5` | `[world + 0x50]`, `+0x54`, `+0x58` | first result |
| `xmm4` | `[world + 0x70]`, `+0x74`, `+0x78` | second result |

Each component is `rowA[i] * k1 + rowB[i] * k2`, and `0x11fd5f8` then scales
all three (`0xec38ce`..`0xec38e4`). The scaled triple is stored twice, at
`[esp + 0xc]` and at `[esp + 0x14]`.

**World point.** `0xec390c` calls `0xdeabb1(world)` and adds the returned
`+0x30`, `+0x34`, `+0x38` triple to the scaled components, producing the point
at `[esp + 0x20]`.

**Tests.** In order, with the boolean accumulated in `bl`:

| site | call | arguments |
|---|---|---|
| `0xec394b` | `0xec5476` | `ecx = this`, `&[esp + 0x14]` |
| `0xec3967` | `0xe8344a` | `ecx = [this + 0x14]`, `edx = [this + 0xb8]`, point, `0` |
| `0xec397d` | `0xe82a06` | `ecx = [this + 0x14]`, `edx = &[esp + 0x2c]`, `&[esp + 0x14]` |
| `0xec399d` | `0xec5634` | `ecx = this`, scaled offset, point, `&[esp + 0x24]`, `bl` |

`0xec39a3` returns `bl`. The other basis-building page in this family
([OBJPROC-MATRIX-TEST-0xe3ab0.md](OBJPROC-MATRIX-TEST-0xe3ab0.md)) performs the
same four calls with two matrix rows multiplied instead of rotated, which is
what makes the difference between the two bodies measurable rather than
assumed.

## What remains unknown

- Whether `0x11172a0` is `sinf` and `0x111727f` is `cosf`, or the reverse, is
  not established; only the pairing and the call sites are.
- `[this + 0xb8]` is passed as the second argument of `0xe8344a` and is written
  elsewhere in the family from `[this + 0xb4]`, but its role is not recovered.
- The four callees are documented here only by call shape. Their return values
  are OR-ed, so at least one of them is a predicate; which predicate each one
  is remains open.
- The scalar `0x11fd5f8` is not identified beyond being applied to the rotated
  triple.
- No gameplay effect is claimed.
