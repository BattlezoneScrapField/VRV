> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0x22f64a`
> Historical page: `OBJPROC-MESH-BUFFER-BUILD-0x22f64a.md`
> Historical page SHA-256: `f0a94e47447d074d7fb29d6791d66b004668e43454a78c8664d67a57f1c38d96`
> Revision ticket: T-610

# Mesh buffer builder at `0x22f64a`

A 360-byte, 114-instruction body that turns each element's packed mesh
descriptor into two GPU buffers and a 320-byte render object, then clears the
descriptor's count so the work is not repeated.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `c118ea6de927e5590cca75fe77828f018b40f26142351732f6cab6b18d985472`.
Disassembly retained at `evidence/deep/coverage/capture-disassembly-0x22f64a.txt`
(114 lines), census at `evidence/deep/coverage/scout-t101-0x22f64a.json`.

<!-- procedure-contracts: 0x22f64a -->

## Contract

#### RVA `0x22f64a` (VA `0x100f64a`) — two allocations, one render object

**Calling convention.** `thiscall` with one stack argument (`ret 4` at
`0x100f7af`); `[esp]`/`[ebp+8]` is not read directly, the body works from
`ecx = this`.

**Element loop.** `[ebx+8]` is the count and `[ebx+0x10]` the pointer array;
`edi` indexes from 0 (`0x100f656`–`0x100f7a5`). A zero word at `[element+0x28]`
skips the element and still clears the word at the end (`0x100f66b`).

**Vertex buffer.** `FUN_010a7680(0x24, 1, &out, &flag, 0)` allocates
`0x24 * count` bytes; `FUN_00e54575` copies that many bytes from
`[element+0x34]`, and `FUN_010a76c0` releases the allocation record
(`0x100f685`–`0x100f6c1`).

**Second stream.** The word at `[element+0x2a]` drives `FUN_010adcc0`, whose
result is copied from `[element+0x48]` (two bytes per unit) through
`FUN_00e54575` and released with `FUN_010ade60` (`0x100f6c1`–`0x100f707`).

**Render object.** `FUN_0110df68(0x140)` allocates 320 bytes and
`FUN_010a93c0` constructs them; `FUN_010a9440(ctx+0x540, ctx+0x53c, 0,
flags | 0xc290, 1)` binds it. The matrix at `[element+8]+0x30` is copied with
`FUN_010a9320` (`0x100f707`–`0x100f752`).

**Counts.** `[element+0x2a] / 3` is pushed together with the two buffer handles
and the vertex count into `FUN_010a93e0`, followed by `FUN_010a9500`
(`0x100f757`–`0x100f797`). The float at `0x13dc284` accumulates
`[0x11fd0ec]` once per element.

**Clear.** Word `[element+0x28]` is zeroed after both paths
(`0x100f79c`–`0x100f79e`).

## What remains unknown

- The two buffer kinds are distinguished only by element size (0x24 and 2
  bytes); vertex versus index semantics is inferred, not named.
- `FUN_010a7680`, `FUN_010a93c0`, `FUN_010a9440`, `FUN_010a93e0`, `FUN_010a9500`
  and `FUN_0110df68` are unnamed; the 320-byte object's layout is only partly
  measured.
- The meaning of `flags | 0xc290` and of the accumulating float is not
  established.
- `[element+0x34]` and `[element+0x48]` are read as source pointers; their owner
  is outside the batch.
