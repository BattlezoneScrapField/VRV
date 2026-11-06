# Fire update at `0x23bafc`

A 1,643-byte, 369-instruction `thiscall` update body with a 0x4168-byte aligned
stack frame (`__alloca_probe`) that advances the accumulator at `this+0x810` by
the float delta supplied through its one stack argument, drives the handle at
`this+0x814`, resolves the name `hp_fire`, spawns a burst of objects through
`FUN_01022dea` while the accumulator stays non-negative, and then walks the
object list twice to apply two virtual effects. It has no direct call site; a
single 32-bit pointer at `0x11c0cd8` in `.rdata` holds its address inside a run
of code pointers, so it is reached through a table.

Capture SHA-256
`b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Disassembly retained at `evidence/deep/coverage/capture-disassembly-0x23bafc.txt`
(369 lines); census at `evidence/deep/coverage/scout-t105-0x23bafc.json`, body
SHA-256 `a0ecf9c6f550fb5289d8f55e85a323ef87b9b95e559b8e1ed8790ba11eed665b`.

<!-- procedure-contracts: 0x23bafc -->

## Contract

### Entry, frame and calling convention

`thiscall`: `ecx` is the owner, kept in `esi` (`0x101bb1e`). The single stack
argument at `[ebp+8]` is a pointer whose first float is the delta
(`0x101bb1a`–`0x101bb25`), saved at `[esp+0xc]`. The prologue aligns the stack,
allocates `0x4168` bytes through `__alloca_probe` (`0x101baff`–`0x101bb07`) and
stores the image cookie from `0x123c034`; the body returns with `ret 4` at
`0x101c164`.

### Accumulator and handle at `this+0x814`

`[this+0x810] += delta` (`0x101bb2f`–`0x101bb4a`). The pointer at `this+0x814`
is a live handle: `FUN_00ed36c4` is asked whether it must be stopped
(`0x101bb54`), `FUN_00ed3013` receives `[edi+0x27a4]` in `ecx` on the stop path
(`0x101bb6d`), and `FUN_00ed3a43` releases it where the code clears the slot
(`0x101bb92`, `0x101bbce`). When the flag at `this+0x2e8` does not yet carry
`0x1000` and the accumulator is at least `0.0` (`0x11fd04c`), the flag is set,
and if `[edi+0x2764]` is non-zero a 0x78-byte block is zeroed and
`FUN_00ed314a(this, block, [edi+0x27a4], 1)` returns a new handle stored at
`this+0x814` (`0x101bbe5`–`0x101bc3c`). The mirrored start at `0x101bc5c` runs
while the flag is set and the slot is empty.

### Name lookup

Sixty-four bytes of `this+0x50..0x90` are copied to `[esp+0x60]`
(`0x101bcbc`–`0x101bce8`). `FUN_00fd3296` is called with `ecx = this`, a
length of 7 and `edx = 0x11ba394` (`hp_fire`) at `0x101bcf2`. A non-null answer
contributes its floats at `+0x80`, `+0x84` and `+0x88` to the block at
`[esp+0x90]`–`[esp+0x98]` (`0x101bcfc`–`0x101bd41`).

### Spawn loop

The loop is entered when `[edi+0x27f8]` is non-zero and the accumulator is
non-negative (`0x101bd4a`–`0x101bd6b`). The angle comes from the 4,096-entry
float table at `0x12a4e10`, indexed by `(([0x12a8e18]->+0x60) + [this+0x2e0]) &
0xfff`; it is scaled by `[edi+0x27ac]`, offset by `pi/2` (`0x11fd344`), passed
through `FUN_01002262` and rotated by `FUN_00ffe6c0` into the vector copy, then
transformed by `FUN_01116420` (`0x101bd81`–`0x101bdc6`). `FUN_01022dea` is
called with `([edi+0x27f8], this, 0)` (`0x101bdd9`); the returned object gets
`min([0x12a8e18]->+0xcc, accumulator - delta)` at `+0x410` (`0x101bde6`–
`0x101bdfe`), and the accumulator is reduced by `[edi+0x27a8]` before the next
iteration (`0x101be06`–`0x101be35`).

### First object pass

When `[edi+0x27b0]` is positive, `FUN_00e8614c` seeds an iterator over the
object list and `FUN_00e8611e` returns each candidate (`0x101be78`,
`0x101beb0`), filtered by `[obj+0x478]->+0x61c` against `[this+0x49c]` and by a
mask selected from `[edi+0x27ec] & 0xf`: case 1 and case 4 compare the low
nibble of `[obj+0x2e8]` xor `[this+0x2e8]`, cases 2 and 3 test
`1 << ([obj+0x2e8] & 0xf)` against `[this+0x49c]->+0x14`
(`0x101becb`–`0x101bf41`). For each survivor the body builds a local record at
`[esp+0x20]`, calls `FUN_00df9fbe` and `FUN_00deabb1`, subtracts the block at
`[esp+0x90]` from the returned position at `+0x30`, `+0x34`, `+0x38`, and forms
`dx*dx + dy*dy + dz*dz - [obj+0x4c]^2 * 0.5` (`0x101bf78`–`0x101bfd3`).

When that distance is below `[edi+0x27e0]`, the weights
`[edi+0x27b4] * delta`, `[edi+0x27b8 + idx*4]`, `[edi+0x27c4 + idx*4]` and
`[edi+0x27e4]` are combined, with the inner falloff
`(R - d) / (R - r)` applied when the distance sits between the two radii
(`0x101bfe0`–`0x101c05d`). A non-zero result is applied through virtual slot
`0xb0` of the object (`0x101c07c`–`0x101c083`).

### Second object pass

`FUN_00e8614c`/`FUN_00e8611e` walk the list again (`0x101c0a2`–`0x101c13d`).
Objects other than `this` whose `[+0x2e8]` bit 26 (`>> 0x1a & 1`) is set
receive virtual slot `0x1f4` with a pointer to the block at `[esp+0x90]` and the
four floats at `[edi+0x27d8]`, `+0x27dc`, `+0x27e8` and `+0x27f4`
(`0x101c0e7`–`0x101c12b`).

### Tail

The body ends with `FUN_01020042(ecx = this, [esp+0x1c])` and the cookie check
`__security_check_cookie` (`0x101c146`–`0x101c15c`).

## What remains unknown

- What the table at `0x11c0cd8` is (a vtable or a dispatch table) and who owns
  it; no direct call site exists in the `.text` sweep.
- Whether `FUN_00ed314a` starts an audio handle and what `FUN_00ed36c4`,
  `FUN_00ed3013` and `FUN_00ed3a43` do to it; only the call shapes are measured.
- What `FUN_00fd3296` looks up by the name `hp_fire`, and what the fields at
  `+0x80`–`+0x88` of its result mean.
- What `FUN_01022dea` creates and what the field at `+0x410` means.
- The meaning of virtual slots `0xb0` and `0x1f4`, and of the field groups at
  `edi+0x27a4..0x27f8`.
- Whether the two passes mutate the list while iterating; the enumerator
  contract is not established here.
