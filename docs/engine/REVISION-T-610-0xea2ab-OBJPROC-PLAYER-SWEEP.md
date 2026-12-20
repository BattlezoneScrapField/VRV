> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0xea2ab`
> Historical page: `OBJPROC-PLAYER-SWEEP-0xea2ab.md`
> Historical page SHA-256: `b18f0e95aea16b9a1c1d79d287a5439fc74075220b68ecbed16ffeae0f374f8e`
> Revision ticket: T-610

# Player-mask sweep and object arming at `0xea2ab`

A `thiscall` with no arguments and no return value. It extracts a 24-bit mask
from `[[this + 0x34] + 0x450]`, walks the player slots named by the low bits of
that mask, converts each bit to an identifier through `0xf84dc2`, and then scans
the object list at `0x126d838` for a single matching object, which it marks
through `0xf36c0e`. A final branch calls `0xf84d0b` when the sweep reached the
current slot.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `71dc0b335a1e5f37f35d62dcb0e2d51e028f4c52634439b44fca98017b3128ed`.
Disassembly is retained at
`evidence/deep/coverage/capture-disassembly-0xea2ab.txt` (134 lines), census at
`evidence/deep/coverage/scout-t98-0xea2ab.json`.

<!-- procedure-contracts: 0xea2ab -->

## Contract

#### RVA `0xea2ab` (VA `0xeca2ab`) — mask sweep, object match

**Manager and mask.** `0xeca2be` loads `[this + 0x34]` and keeps it in `ecx`.
`0xeca2c6` reads `[ecx + 0x2e8]`, masks it with `0xf`, indexes the table at
`0x126d940`, and stores `[[…] + 0x18]` at `[ebp - 0x214]`. `0xeca2e7` loads
`[ecx + 0x450]` into `[ebp - 0x218]`; the high byte (`sar 0x18`) is kept in
`[ebp - 0x210]` and used as the class index for the object scan.

**Loop.** `0xeca2fe` compares the global `0x1283f1c` with zero and loops while
`ebx < [0x1283f1c]`. Each iteration builds `bit = 1 << i` at `0xeca30e`, tests
`(bit & mask) & 0xffffff` and skips the slot when the result is zero. Otherwise
it calls `0xf84dc2(ecx = class index, edx = bit)` and `0xdee6ce` with the class
record.

**Negative result.** When `0xdee6ce` returns a negative value, `0xeca352`
formats a message with `0xdf17a5` (source `0xb65d030`) and raises it through
`0xf9f1e2`, then continues the loop.

**Object scan.** On a non-negative result the body walks the list at
`0x126d838`, `node = [node + 4]`, object `= [node + 0xc]`, until it returns to
the head. A candidate must have `[obj + 0x2e8] & 0xf` equal to the class index
and `[obj + 0x494]` zero. It must also pass `[obj] + 0xcc` *or* `[obj] + 0xd4`,
have a non-zero `[[obj + 0x478] + 0x339c]` byte, and pass `0xf1321d` and
`0xf13280`. On success the body calls `[obj] + 0x1a4` with the class record,
`0xf36c0e(obj, result)`, and sets the flag at `[ebp - 0x209]`.

**Tail.** After the loop, `0xeca474` checks `0x123d730 == 0` and the flag, and
compares the class index with `0x123d72c`; when all three hold, `0xeca489`
calls `0xf84d0b`. The cookie at `0x123c034` is checked at `0xeca4b4` and
released at `0xeca496`.

## What remains unknown

- The mask at `[manager + 0x450]` is measured as 24 usable bits with a separate
  high byte; whether that byte is a team, a slot group or a class is not
  established.
- `0xf84dc2`, `0xdee6ce`, `0xf1321d`, `0xf13280`, `0xf36c0e` and `0xf84d0b` are
  all outside this batch; their names are unknown, and only their argument
  shapes are recorded.
- The object list at `0x126d838` is traversed by following `[node + 4]`; its
  element layout beyond `+0xc` is not documented here.
- The virtual slots `+0xcc`, `+0xd4` and `+0x1a4` are used as predicates and a
  command, but the interface they belong to is not part of this batch.
- No gameplay effect is claimed.
