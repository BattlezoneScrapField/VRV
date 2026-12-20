> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0xe6659`
> Historical page: `OBJPROC-TABLE-TICK-0xe6659.md`
> Historical page SHA-256: `5dbf975d6e866d31a8af3c169353b2e91bb3d8b63926c3903646759dde2b42a3`
> Revision ticket: T-610

# Table-driven tick with a three-dword key at `0xe6659`

A `thiscall` with no arguments. It fills a nine-dword record through
`0xe8a430`, turns three of those dwords into one index of the float table at
`0x1178ef8`, and passes that float to
[OBJPROC-ROT-BASIS-TEST-0xe3848.md](OBJPROC-ROT-BASIS-TEST-0xe3848.md). If the
call fails, the body writes one of three constants to `[world + 0x71c]` and
advances a float accumulator that it finally stores at `+0x174` of a virtual
result.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `5769171b40f2c3884d9faef76ebc673779daeeebf4f54ab22dcaa9d277b81dee`.
Disassembly is retained at
`evidence/deep/coverage/capture-disassembly-0xe6659.txt` (79 lines), census at
`evidence/deep/coverage/scout-t98-0xe6659.json`.

<!-- procedure-contracts: 0xe6659 -->

## Contract

#### RVA `0xe6659` (VA `0xec6659`) — record, table lookup, scale accumulator

**Record.** `0xec666b` sets `esi = this` and `edi = [ebp - 0x28]`;
`0xec6670`..`0xec6683` zeroes nine dwords with `rep stosd` and calls
`0xe8a430(&[ebp - 0x28], [this + 0xb4], [this + 0x14])`. The callee therefore
writes a 36-byte record from the object and the world.

**Index.** `0xec6688`..`0xec6694` computes
`index = [ebp - 8] + 8 * ([ebp - 0x18] + 8 * [ebp - 0x28])`, so the three
fields act as a base-8 key. `0xec6699` reads
`[index * 4 + 0x1178ef8]` — a float table.

**State copy and call.** `0xec66b0` stores `[this + 0xb4]` into
`[this + 0xb8]`, then `0xec66b6` calls `0xec3848(this, xmm0 = table value,
xmm1 = table value)`.

**Failure constants.** When the call returns zero, the body:

| site | condition on `[world + 0x46c] >> 8 & 3` | store to `[world + 0x71c]` |
|---|---|---|
| `0xec66f2` | `0` | `0x3f400000` (0.75) |
| `0xec66e6` | `1` | `0x3f666666` (0.9) |
| `0xec670e` | table value unordered or equal to `[0x11fd0ec]` | `0xbf800000` (−1.0) |

The third store is guarded by `ucomiss` followed by `lahf`/`test ah, 0x44`/
`jp`, the compiler's shape for "equal or unordered" on the previous compare.

**Accumulator.** `0xec6718` performs a virtual call through `[eax + 0x88]` on
the world object. When `[this + 0x14c]` is non-zero, `0xec6732` calls
`0x1002cc5`, multiplies by `[this + 0x74]` and `[0x11fd588]`, adds
`[this + 0x100]`, clamps against `[0x11fd824]` and `[0x11fd27c]`, and stores
the sum back to `[this + 0x100]` at `0xec6766`; otherwise it loads the stored
value unchanged. `0xec677e` writes it to `[eax + 0x174]`.

**Cookie.** `0xec665f` and `0xec6787` bracket the body with the stack cookie at
`0x123c034` and `0xe52e4c`.

## What remains unknown

- The three fields of the `0xe8a430` record that form the base-8 key are not
  named; only the arithmetic and the field offsets `[ebp - 0x28]`,
  `[ebp - 0x18]`, `[ebp - 8]` are measured.
- The float table at `0x1178ef8` has no declared length or meaning in this
  batch.
- The constants `0.75`, `0.9` and `−1.0` are written as bit patterns; their
  physical meaning (a timer, a speed multiplier, a sentinel) is not established.
- `0x1002cc5`, `0xe8a430` and the virtual slot `+0x88` are outside the batch.
- No gameplay effect is claimed.
