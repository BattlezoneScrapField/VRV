> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0x22e1b6`
> Historical page: `OBJPROC-EFFECT-VISIBILITY-0x22e1b6.md`
> Historical page SHA-256: `3068ef25f9be136a5fc5654edaee7f8c73aa82db61bd3bf6964e19c902c3e27c`
> Revision ticket: T-610

# Effect visibility pass at `0x22e1b6`

A 410-byte, 102-instruction per-frame body. It lazily initialises a shared timer
guard, reads the current time, then walks the effect's instance array and tests
each live instance's bounding sphere against the view position before invoking a
per-instance virtual method.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `4de3ab2517db24cd9886c80783b2f8234c307bb624fb81963774d0446fcec8ec`.
Disassembly retained at `evidence/deep/coverage/capture-disassembly-0x22e1b6.txt`
(102 lines), census at `evidence/deep/coverage/scout-t101-0x22e1b6.json`.

<!-- procedure-contracts: 0x22e1b6 -->

## Contract

#### RVA `0x22e1b6` (VA `0x100e1b6`) — timer guard, sphere cull, virtual dispatch

**Calling convention.** `thiscall` with one stack argument (`ret 4` at
`0x100e31d`); `[ebp+8]` is the view object whose position is read at
`+0x570..+0x57c`.

**Timer guard.** The body reads `fs:[0x2c]`, takes its first pointer and compares
`[edx+4]` with the global `0xb6db6cc`. When the global is greater it takes the
slow path `0x100e320`: `FUN_00e53069(&0xb6db6cc)`, then if the global equals
`-1`, `FUN_00e533c5` with the one-byte-once string `0x1130df1` and
`FUN_00e5301f`; the fast path starts at `0x100e1ee` with `FUN_010975b0` writing
into `[esp+0x38]` (`0x100e1d0`–`0x100e34b`).

**Instance loop.** `[ebx+8]` is the count and `[ebx+0x10]` the pointer array;
`esi` indexes it from 0 (`0x100e1f7`–`0x100e306`).

**Per-instance gate.** `[element+0x28]` is the instance data. Byte `+0x171` must
be non-zero or the element is skipped (`0x100e20e`–`0x100e218`).

**Bounding sphere.** Position floats `+0xc0`, `+0xc4`, `+0xc8` and radius
`+0x1b4` are copied into the local block at `[esp+0x24]`; the radius is squared
at `0x100e269`. The squared distance to `[view+0x570..+0x57c]` plus the radius is
compared with `comiss`, and a smaller value skips the instance
(`0x100e288`–`0x100e2db`).

**Dispatch.** `FUN_0109ba50(view, &local)` is the frustum test; only a true
return reaches the virtual call `[[instance]+0x28]` with the string `0x1259664`
and the time local (`0x100e2dd`–`0x100e300`).

**Epilogue.** Cookie check through `0x100e52e4c`, `mov esp, ebp`, `ret 4`
(`0x100e313`).

## What remains unknown

- The meaning of byte `+0x171` is not established; it gates the whole test.
- `FUN_010975b0` and `FUN_0109ba50` are named by shape only (time read, frustum
  test); their contracts are outside the batch.
- The timer guard's global is shared; which subsystem owns `0xb6db6cc` is not
  established.
- The string at `0x1259664` and the virtual slot `+0x28` belong to an unnamed
  interface.
