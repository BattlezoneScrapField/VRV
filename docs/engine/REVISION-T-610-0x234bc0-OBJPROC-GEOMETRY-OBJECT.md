> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0x234bc0`
> Historical page: `OBJPROC-GEOMETRY-OBJECT-0x234bc0.md`
> Historical page SHA-256: `76654168f17aeedee6061888db9111cb5fc55662480f3561ea3c30f6e636694c`
> Revision ticket: T-610

# Geometry object factory at `0x234bc0`

A 319-byte, 99-instruction body. It copies a descriptor's 0x24-byte records into
a fresh allocation, constructs a 320-byte render object, wires its vtable and
flags, attaches the caller's matrix and clears the descriptor so it is consumed
once.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `fffef73ce4041968410b64497301e1a5c50d47705afda48f366e09835bb205c5`.
Disassembly retained at `evidence/deep/coverage/capture-disassembly-0x234bc0.txt`
(99 lines), census at `evidence/deep/coverage/scout-t101-0x234bc0.json`.

<!-- procedure-contracts: 0x234bc0 -->

## Contract

#### RVA `0x234bc0` (VA `0x1014bc0`) — record copy, vtable `0x11ccde8`, consume

**Calling convention.** `thiscall` with two stack arguments (`ret 8` at
`0x1014cfc`); `[ebp+8]` is the context, `[ebp+0xc]` the descriptor.

**Empty descriptor.** Word `[descriptor+0x14]` is the record count; zero returns
immediately (`0x1014bcd`–`0x1014bd4`).

**Record copy.** `FUN_010a6c50(0x24, count, &out, 1)` allocates the records and
`FUN_010a6730` prepares them; `FUN_00e54575` copies `count * 0x24` bytes from
`[descriptor+0x30]` (`0x1014be3`–`0x1014c26`).

**Source release.** When byte `[allocation+0x1e]` is non-zero the body calls
`[[0x13dc040]+0x3c]` with the allocation and its `+0x14` field, then clears the
byte (`0x1014c29`–`0x1014c3f`).

**Render object.** `FUN_0110df68(0x140)` allocates 320 bytes,
`FUN_010a8a30` constructs them, `[edi]` receives vtable `0x11ccde8` and byte
`+0x23` is set to 1 (`0x1014c43`–`0x1014c67`).

**Wiring.** `+0x24` receives `[context+0x53c]`, `+0xac` receives `[0x13dc09c]`,
`+0x110` receives `([0x13dc304] | flags 0x80008210) & [0x12461c4]`, byte `+0x20`
is set to 1, `+0xb4` receives `[0x12f8ccc]`, word `+0x10` receives the allocation
index, `+0xb0` the allocation, word `+0x14` the record count, `+0x18` zero and
`+0x1c` the descriptor's `+0x18` (`0x1014c6b`–`0x1014ce2`).

**Matrix and submit.** `FUN_010a9320(object, descriptor+0x1c)` copies the matrix,
then `FUN_010a9500` submits (`0x1014caa`–`0x1014ce5`).

**Consume.** The descriptor's word `+0x14` and dword `+0x18` are cleared
(`0x1014cea`–`0x1014cf3`).

## What remains unknown

- `FUN_010a6c50`, `FUN_010a6730`, `FUN_010a8a30` and the global vtable at
  `0x13dc040` are unnamed; only their argument shapes are measured.
- The record layout at `[descriptor+0x30]` and the matrix at `+0x1c` are copied,
  not interpreted.
- The flag word `0x80008210` and the mask `0x12461c4` are recorded by value.
- The difference between this factory and `FUN_010a9440`-based submissions in
  the rest of the batch is not established.
