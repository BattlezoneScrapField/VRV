> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0x14325`
> Historical page: `RING-30-DEGREE-SWEEP-0x14325.md`
> Historical page SHA-256: `d3728a5cc0221cf59bbb6cd4cc4b2fa7613f5e5dd8c1e381302afc1df54138f7`
> Revision ticket: T-610

# Twelve-step ring sweep at `0x14325`

250 instructions in a 1057-byte body (`FUN_00df4325`, VA `0x00df4325`), `ret 0x14`:
five dword arguments. The body places an axis-aligned pair of quads through one
vtable slot, then walks a full circle in twelve steps of thirty degrees, evaluates a
sine and a cosine per step, and submits two points per step through another slot.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `2a43818b402ccb8de415f4b03e27d0f441c72cb9724ae98bebafb76d45879b05`.
Disassembly is retained at `evidence/deep/coverage/capture-disassembly-0x14325.txt`
(250 lines), census at `evidence/deep/coverage/scout-t107-0x14325.json`.

<!-- procedure-contracts: 0x14325 -->

## Contract

**Angle sweep.** The loop tail is `add edi, 0x1e` / `cmp edi, 0x168` / `jl 0xdf4621`
(`0xdf4721`–`0xdf472a`): `edi` runs `0, 30, 60, … 330` and stops at `0x168` (360),
so the ring has twelve segments of thirty degrees. `cvtdq2ps` then `mulss` with
`0.017453` (`0x11fd100`, π/180) at `0xdf4621`–`0xdf4630` converts the step index to
radians.

**Trigonometry.** `call 0x111727f` at `0xdf4636` and `call 0x11172a0` at `0xdf4652`
are called on the same angle; each result is multiplied by the radius argument
`[ebp+8]` (`0xdf463b`, `0xdf4657`), and the two scaled values are written into two
component slots of a vector at `0xdf4640`/`0xdf4646` and `0xdf4676`/`0xdf467c`.

**Transform.** `[ebp+0x14]` points at a sixteen-float block whose rows at `+0x0`,
`+0x10`, `+0x20` and `+0x30` are combined with the ring vector by `mulps` /
`unpcklps` / `unpckhps` / `movlhps` / `movhlps` and three `addps` (`0xdf468d`–`0xdf46db`),
the last row through the magnitude mask at `0x11fdc60` (`0xdf46b3`, `0xdf46fe`). The
same combination is repeated for the second point at `0xdf46e5`–`0xdf4714`.

**Submissions.** `call dword ptr [eax + 0x3c]` at `0xdf44c9` and `0xdf45fe`, each
with a twenty-byte block carrying `30.0` (`0x41f00000`) and four `±π/2` constants
(`0x3fc90fdb`/`0xbfc90fdb`), a pointer to the computed point, and a third pointer —
the same argument shape as `0x1276c`. `call dword ptr [eax + 8]` at `0xdf471e`
submits the ring point itself.

**Component rotation.** `lea eax, [esi + 1]` / `cdq` / `idiv edi` (with `edi = 3`
at `0xdf43a0`) at `0xdf43f1`–`0xdf43f7`, and `lea eax, [esi + 2]` / `idiv ecx` at
`0xdf460b`–`0xdf4614`, rotate the component index between the plane arguments
`[ebp+0x10]` (which axis pair to sweep) and `[ebp+0x18]`.

**Exit.** Cookie check through RVA `0x72e4c`, `ret 0x14`. `[ebp+0xc]` is negated
through the sign mask `0x11ff180` at `0xdf4358` before it is stored into the vector.

## What remains unknown

- What vtable slots `+0x3c` and `+8` do with the points is outside this body.
- The trigonometric callees are identified by pattern and by the π/180 constant,
  not by name.
- Whether the initial quad pair (`0xdf44c9`/`0xdf45fe`) is a floor decal, a shadow
  or a range indicator is not established: the body passes the same `30.0` and `±π/2`
  block that `0x1276c` passes.
- `[ebp+0x10]` and `[ebp+0x18]` are established as plane selectors only because of
  the `×4` and `×12` indexing that reads them; their values are not compared.
