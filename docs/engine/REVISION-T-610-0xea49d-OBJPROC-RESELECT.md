> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0xea49d`
> Historical page: `OBJPROC-RESELECT-0xea49d.md`
> Historical page SHA-256: `e63213d44b5227a6c91379fa999f527a8108fd6c6fcc87df87db7b1764c2a9fe`
> Revision ticket: T-610

# Selected-object reselection with per-player assignment at `0xea49d`

The second-largest member of the batch (1,182 bytes, 323 instructions). It picks
an object through `0xf36c88`, resolves its class index, resets a pair of control
entries when the class matches the current one, and then builds two per-player
arrays before re-arming the affected objects. The page records the sequence and
the tables it touches; the naming of the operation stays open.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `6aeccd2e010d0e5580564cfcdd067e027cb7a6aa5bcc356a8f4b688beed2b7cc`.
Disassembly is retained at
`evidence/deep/coverage/capture-disassembly-0xea49d.txt` (323 lines), census at
`evidence/deep/coverage/scout-t98-0xea49d.json`.

<!-- procedure-contracts: 0xea49d -->

## Contract

#### RVA `0xea49d` (VA `0xeca49d`) — select, reset, reassign, re-arm

**Selection.** `0xeca4b5` takes `[[this + 0x34] + 0x450]` into `edi` and calls
`0xff9bd7`. The result is only used when `[[this + 0x34] + 0x444]` is zero:
`0xeca4d6` selects `eax` if it is non-zero and `edi` otherwise. `0xeca4d9`
calls `0xf36c88` and stops at `0xeca92c` when the result is null.

**Class index.** `0xeca4ee` reads `[obj + 0x2e8] & 0xf` into `esi` and
`[ebp - 0x214]`, and `0xeca4ff` calls `0xf62705(esi)`; a negative result ends
the body.

**Control reset.** `0xeca512` calls `0xfb36d7([0x123d9f4])`; when the result
equals the class index, the body runs `0xef7541(4)`, `0xef75c4(4, 0)`,
`0xef7541(0xb)`, `0xef75c4(0xb, 0)` and clears the byte at `0x128a0c3`.

**Candidate resolution.** After the guard `[0x123d730] == 0`, `0xeca55e` calls
`0xf626df(esi)`. True takes the table path: `edi = [0x117a050 + index*4]` and
the loop at `0xeca587` steps `edi` downward while `0xfb5b83(edi)` is true,
recording the last index in `ebx`. False takes `ebx = [0x117a060 + index*4]`
when `0xfb5b83` on that value fails. Either way `ebx` must be at most `0xf` and
`0xf62705(ebx)` must equal the class index.

**Switch guard.** `0xeca5c7` resolves `0xf62705([0x123d72c])` into
`[ebp - 0x21c]`, requires `0xfb5b83(esi)` true and `0xfb5b83(ebx)` false, and
calls `0xfb5bc9(esi, ebx)` while `[0x123d730]` is zero. `0xdee868(esi)` then
yields the object pointer used below, falling back to `edi`.

**Per-player arrays.** Two locals are built:

- `[ebp - 0x230]` receives one byte per player from
  `[0x1289b20 + class*0x28 + i*4] > 0`.
- `[ebp - 0x258]` is a ten-dword table initialised to `−1` (`rep stosd`), then
  filled by walking the player entries and assigning the first free slot to
  each non-zero entry.

**Re-arm.** `0xeca73b` keeps `[0x123d72c]`; when the resolved object is
non-null it calls `[obj] + 0x1a4(ebx)`. When the index equals the current one,
`0x126d8cc` receives `[0x126d940 + ebx*4]` and `0xf351ab(ebx)` is called. Then
`[esi + 0x2e8]` bit 6 selects `[obj] + 0x12c`, and the sign bit selects
`[obj] + 0x130([obj + 0x420])`. A third loop walks the assigned slots, and for
each non-negative slot with a positive table entry it resolves
`0xf36c88([0x1283f30 + slot*0x28])`, and when the object's byte
`[[obj + 0x478] + 0x339c]` is set calls `[obj] + 0x1a4(ebx)` and
`0xf36c0e(obj, slot)`.

**List sweep and message.** `0xeca864` walks `0x126d838` and calls
`0xf351da(obj)` for objects whose `[obj + 0x2e8] & 0xf` equals either index.
Finally, when `[ebp - 0x21c]` and `[ebp - 0x210]` agree, the body formats a
message from `0xb65cf04` or `0xb65cf08` with `0xfb5e2c(ebx)` and raises it
through `0xf9f1e2` at `0xeca926`.

## What remains unknown

- The operation's purpose is not established. The measured sequence — select,
  reset two control entries, build a slot assignment, re-arm objects — is
  consistent with a player or craft switch, but no instruction names it.
- `0x117a050`, `0x117a058` and `0x117a060` are per-class tables; their element
  meaning is not documented in this batch.
- The ten-slot local at `[ebp - 0x258]` bounds the assignment by ten, which is
  measured, not explained.
- Every helper called here (`0xf62705`, `0xfb36d7`, `0xfb5b83`, `0xfb5bc9`,
  `0xf36c88`, `0xf36c0e`, `0xf351ab`, `0xf351da`, `0xf9f1e2`) is outside the
  batch.
- No gameplay effect is claimed.
