> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0x1a3d9d`
> Historical page: `OBJPROC-CONTROL-GROUP-INIT-0x1a3d9d.md`
> Historical page SHA-256: `e7caef86d7f428eef40472071c1e4e7fe9e3fc4134411c7cbeb607efa879986f`
> Revision ticket: T-610

# Control-group table initializer at `0x1a3d9d`

The smallest body of the batch (304 bytes, 103 instructions) and its only
initializer: `FUN_00f840e7` calls it once at `0xf840fa` before building the group
panels. Its six string operands are what fixes the domain — `control.group`,
`control.group.toggle%d`, `control.group.move%d`, `control.group.select%d`,
`control.group.build%d` and `control.group.dump` — and the loop binds one entry
per index into four parallel tables.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `ad122f415dd82ae977ae4ee12c8574f887e4070f670f6826f1cdfc05d315f4c6`.
Disassembly is retained at
`evidence/deep/coverage/capture-disassembly-0x1a3d9d.txt` (103 lines), census at
`evidence/deep/coverage/scout-t100-0x1a3d9d.json`.

<!-- procedure-contracts: 0x1a3d9d -->

## Contract

#### RVA `0x1a3d9d` (VA `0xf83d9d`) — ten control-group entries, four tables

**Entry registration.** `0xf83db0` pushes three arguments — `0`, the code address
`0xf83ba8`, and the literal `0x11aaa50` (`control.group`) — and calls
`0x11134d4`. The body therefore registers or constructs a named control group
with a function pointer from its own span before any table is touched.

**Index loop.** `[ebp-0x48]` is set to `0xa` at `0xf83dc3` and decremented at
`0xf83ea6`, so the loop runs ten times with `esi = 1..10`. Each iteration formats
four names from the index:

- `0x11aaa60` (`control.group.toggle%d`) at `0xf83dd2`, looking the result up
  through `0x1113594(buf, 0)` and `0x110dd81(buf, 0)`; the value lands at
  `[0x1287f50 + edi]`, stepping `edi` by `4`.
- `0x11aaa78` (`control.group.move%d`) at `0xf83e01`, the same two calls, with
  the result at `[0x1287770 + edi]`.
- `0x11aaa90` (`control.group.select%d`) at `0xf83e2c`, passed to
  `0x11135c8(buf, 0, 0, &[0x1607ec0 + ebx])` — a per-index record block of
  stride `0x10` — and then to `0x111348d(buf, 0, 1)`.
- `0x11aaaa8` (`control.group.build%d`) at `0xf83e5b`, passed to
  `0x1113604(buf, 4, &[0x1607f60 + ebx], 0.0)`; the zero is a real `xorps xmm1`
  at `0xf83e6f`, so each build entry starts at float zero. `0x11135b6(buf)` then
  returns an object and, when non-null, `0x11140ce(obj, 0, 1.0)` is called with
  the constant at `0x11fd27c`.

`ebx` advances by `0x10` and `esi` by one per iteration (`0xf83e9f`–`0xf83ea5`).

**Exit.** After the loop `0x1113594(0x11aaac0, 0)` is called with the
`control.group.dump` literal at `0xf83eb0`–`0xf83eb7`. The body returns the
`eax` that call leaves; the cookie check at `0xf83ec6` is the only other tail
work.

## What remains unknown

- What `0x11134d4`, `0x1113594`, `0x11135b6`, `0x11135c8`, `0x1113604` and
  `0x11140ce` do is outside this batch; they are called by address only.
- Whether ten is the player count, a fixed control-group count, or a UI
  constant is not established by the body.
- The two `0x10`-stride record blocks at `0x1607ec0` and `0x1607f60` have no
  documented element layout here.
- The return value's meaning is inherited from the `control.group.dump` call and
  is not otherwise used by this body.
