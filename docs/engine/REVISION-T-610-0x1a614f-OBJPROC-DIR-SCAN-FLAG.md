> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0x1a614f`
> Historical page: `OBJPROC-DIR-SCAN-FLAG-0x1a614f.md`
> Historical page SHA-256: `14a1051bed8992dc8b2ff1df05f3c548df71d4a9239ed4c49fe49df39d1e10c1`
> Revision ticket: T-610

# Directory scan flag at `0x1a614f`

A 34-instruction body with three unnamed import calls and no stack argument. It
walks a directory enumeration, ignores everything except one result code, and on
that code sets a single global flag.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `861ecbecfd8a3f1377bb02eabefdd7993d536565fedb536093c1a68d31d52470`.
Disassembly is retained at
`evidence/deep/coverage/capture-disassembly-0x1a614f.txt` (34 lines), census at
`evidence/deep/coverage/scout-t100-0x1a614f.json`.

<!-- procedure-contracts: 0x1a614f -->

## Contract

#### RVA `0x1a614f` (VA `0xf8614f`) — enumerate, test, flag

**Enumeration.** `edi` starts at zero and the loop at `0xf8617e` pushes five
arguments — `&[ebp-0x20]`, `0`, `0`, `0` and `1` — before calling
`[0x11334a8]`. The call's result is tested at `0xf8618d`; zero exits the loop.

**Filter.** A non-zero result is checked against `0x12` at `[ebp-0x1c]` (`0xf86164`);
the code operand is `0x12`, the stack slot is the enumeration result. When the code is not `0x12`, the body calls `[0x11334a4]` with `buf`
and `[0x11334a0]` with `buf` and loops. When the code is `0x12`, it does neither and
jumps to `0xf86193`.

**Flag.** Only the `0x12` branch writes: byte `0x1263520` is set to one
(`0xf86193`). No other state is touched.

## What remains unknown

- The three imports at `0x11334a0`, `0x11334a4` and `0x11334a8` are unnamed
  (find-first/find-next/close-shaped by argument count, but not proven).
- What directory or pattern is scanned is not an operand of this body; the
  buffer at `[ebp-0x20]` is filled by the callee.
- The meaning of result code `0x12` and of the flag at `0x1263520` is not
  established.
- The callers listed in the census are `0x119300` and `0x1a5ceb`; neither names
  the operation.
