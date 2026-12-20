> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0x11540e`
> Historical page: `VIEW-OFFSET-0x11540e.md`
> Historical page SHA-256: `88bc39ea3403ce292d22f725e2c7772ffe8190a769379019f771b08923d4ac03`
> Revision ticket: T-610

# View-offset update at `0x11540e`

A 1,634-byte, 344-instruction argument-less tick that reads an engine float at
`[0x12a8e18]+0xa8`, differentiates it through the sine entry at `[0x11337dc]`,
folds the result into a set of static accumulators behind nine feature bytes,
and then rotates, normalises and clamps a pair of three-float vectors before
handing them to two outbound calls. It has no direct call site: its address is
materialised at `0xef5c43` and passed to `FUN_00ef749c` with four sibling entry
points (`0xef53d9`, `0xef5a70`, `0xef53cd`, `0xef5ba9`) and the constants `4`
and `9`, so it is registered rather than called.

Capture SHA-256
`b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `4846c5a8013a20c343ea10c03395c3dde8759fb883e6c84ec787ac4a04a3fed2`.
Disassembly retained at `evidence/deep/coverage/capture-disassembly-0x11540e.txt`
(344 lines); census at `evidence/deep/coverage/scout-t106-0x11540e.json`.

<!-- procedure-contracts: 0x11540e -->

## Contract

### Entry and frame

Plain `cdecl` shape with no stack arguments: `push ebp; mov ebp, esp`, a `0x4c`
frame and a bare `ret` at `0xef5a6f`. The working context is the global object
`[0x13dc298]`, loaded into `esi` at `0xef542b`. A one-shot guard at
`0x126c111` reaches `FUN_00ef5b23` once (`0xef5417`–`0xef5421`).

### Input and derivative

`[0x12a8e18]+0xa8` is copied to `[esp+0xc]` (`0xef5433`–`0xef5440`);
`[0x12a2ec0]+0xe` is set to 1 and its byte at `+0xd16` is converted to float
and scaled by `0.0174533` (degrees to radians, `0x11fd100`)
(`0xef5446`–`0xef5458`). The scaled value is reduced by the previous sample at
`0xb65b430`, converted to double and passed to the indirect sine call at
`[0x11337dc]`; the result is compared with `1.0e-4` (`0x11fd0a0`)
(`0xef5466`–`0xef548f`).

Above that threshold the sample is stored at `0xb65b430` and `0xb65b42c`, and
`FUN_0109e180` is called with `ecx = esi` and the floats at `[esi+0x3c0]` and
`[esi+0x3c4]` (`0xef5491`–`0xef54b9`).

### Feature-driven accumulators

Nine bytes steer the next block. `0x126e1ce` resets `0xb65b414` to `1.1780973`
(3π/8, `0x11fd2c8`); `0x126e1cc` adds `delta * 0.5` and clamps the sum at
`pi/2` (`0x11fd344`); `0x126e1cd` subtracts the same term and clamps at
`-pi/2` (`0x11fd834`); `0x126e1cf`/`0x126e1d0` subtract/add `delta` on
`0xb65b41c`; `0x126e1d1` zeroes the derived value. `0xb65b424` is driven by
`0x126e1d3` and `0x126e1d2` through `100.0` (`0x11fd638`), `500.0`
(`0x11fd6b0`) and `10.0` (`0x11fd588`) bounds (`0xef54be`–`0xef5610`).

`delta * 5.0` (`0x11fd520`) becomes a blend weight clamped to `[0.0, 0.5]`;
it is applied to the three pairs `0xb65b418`, `0xb65b420` and `0xb65b428`
against their targets (`0xef5618`–`0xef5690`).

### Orientation block

`FUN_00ffe6c0` receives `ecx = &[esp+0x10]` with the two angles in `xmm1` and
`xmm2` (`0xef5698`). The integers at `0x15e62dc` and `0x15e62d8` are converted
to float, scaled by `delta` and `3.05185e-5` (1/32768, `0x11fd09c`)
(`0xef56a4`–`0xef56e6`). Screen-edge comparisons against `0x13dc270` and
`0x13dc274`, and against the decremented limits at `0x13dc278` and `0x13dc27c`,
flip the sign of the two terms through the mask at `0x11ff180`
(`0xef56f4`–`0xef5739`).

### Target vectors

When `0x126d997` is set and the object at `0x126d8cc` holds a pointer at
`+0x20`, the floats at `+0x80`, `+0x84` and `+0x88` are copied to
`0x14b8488`, `0x14b848c`, `0x14b8490`, `0x14b847c`, `0x14b8480` and
`0x14b8484`; `0x126d998` and `+0x24` repeat the same copy for a second pointer
(`0xef573c`–`0xef582f`).

### Rotation and normalisation

When either edge term is non-zero, the body takes the fast inverse square root
of `[esp+0x30]^2 + [esp+0x38]^2` with the magic constant `0x5f375a86` and two
Newton refinements (`0xef5848`–`0xef58e9`), builds the rotated pair into the
same six statics (`0xef58f1`–`0xef5907`), calls `FUN_0104fd31`
(`0xef590f`), and clamps the pitch term against `0x12facc0` and `0x12faccbc`
and the yaw term against `0x12faccb8` and `0x12faccb4`
(`0xef5914`–`0xef5994`).

The three target curves are then interpolated toward the stored values by the
weight at `[esp+0xc]` (`0xef599c`–`0xef5a20`), and the final vector, scaled by
`0xb65b428`, is written to `[esp+0x44]`–`[esp+0x4c]` and passed to
`FUN_0109e5b0(ecx = esi, &[esp+0x10])`, followed by `FUN_00edb11a(ecx = esi)`
(`0xef5a28`–`0xef5a66`).

## What remains unknown

- Whether this drives the player view or a camera; the ±π/2 clamp and the
  outbound calls are consistent with it, but nothing readable names the subject.
- What `FUN_0109e180`, `FUN_0109e5b0`, `FUN_0104fd31` and `FUN_00edb11a` do;
  only their argument shapes are measured.
- What the registered table built by `FUN_00ef749c` is, and what the constants
  `4` and `9` select.
- The meaning of the nine feature bytes at `0x126e1cc`–`0x126e1d4` and of the
  six statics at `0x14b847c`–`0x14b8490`.
- The object contract behind `[0x126d8cc]+0x20`/`+0x24` and their `+0x80`–`+0x88`
  floats.
