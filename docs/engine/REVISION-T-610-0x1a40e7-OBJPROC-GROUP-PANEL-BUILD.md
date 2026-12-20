> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0x1a40e7`
> Historical page: `OBJPROC-GROUP-PANEL-BUILD-0x1a40e7.md`
> Historical page SHA-256: `7ece353f555b4d6b85407cc0d0d52f512fc1cd51f77c683c8f08327e2eb06d08`
> Revision ticket: T-610

# Control-group panel construction at `0x1a40e7`

The batch's second-largest body (858 bytes, 248 instructions) and the only
caller of the initializer at `0x1a3d9d`. It builds ten group entries, ten light
entries per group, and then 120 `0x280`-byte panel records from five template
blocks before registering seven callbacks. Its strings (`Group%d`, `Light%d`,
`Icon`, `Fill`, `Back`, `bzgame_group`, `GroupPanel`) place it in the group UI.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `6192c7779b30e2b6196cf17755530beeff248bb3d2b8fa152e9e72b93cb7602b`.
Disassembly is retained at
`evidence/deep/coverage/capture-disassembly-0x1a40e7.txt` (248 lines), census at
`evidence/deep/coverage/scout-t100-0x1a40e7.json`.

<!-- procedure-contracts: 0x1a40e7 -->

## Contract

#### RVA `0x1a40e7` (VA `0xf840e7`) — group and light tables plus panel records

**Initializer and toggle.** `0xf840fa` calls `0x1a3d9d`. The byte at
`0x1258a26` is then read twice: first written back as zero (`0xf8410c`'s
`cmovne` selects the zero), then written as the complement of its original
value (`0xf8413c`), so the net effect is a toggle. `0xefe1f8(0xe50c57, 1)` and
`0xe50dd8(result)` run between the two stores.

**State reset.** `0x1106e78(0x11aaa2c, 0)` stores its result at `0x12859fc`, and
`0x1283f1c` is set to `0xa`; when byte `0x129aa0e` is non-zero the body calls
`0xfb3615()` and stores `10 - result` there instead (`0xf8415f`–`0xf84170`).

**Buffer wipe.** Eight `memset` calls follow (`0xf84182`–`0xf841f5`): `0x280`
bytes at `0x1289b20`, `0x12893a0`, `0x1289620`, `0x12898a0` and `0x1287490`;
`0x1900` at `0x1283f30` and `0x1285a00`; and `0x780` at `0x12877d0`. A `rep
stosd` with `ecx = 0xa` also zeroes `0x28` dwords at `0x12877a0`, where each
group later writes the sentinel `0xc0000000` (`-2.0`) at
`0x12877a0 + index*4` (`0xf8429e`).

**Group loop (ten iterations).** For `index = 0..9`:

- `0x11aaa38` (an indexed format) with `index + 1` produces the group name,
  resolved through `0x1106e78` against `[0x12859fc]` and stored at
  `0x1285830 + index*4` (`0xf84235`–`0xf8423a`).
- Three more resolutions feed `0x1287710 + index*4` and
  `0x1287740 + index*4` from the `Icon`/`Fill` literals, and an inner loop of
  ten stores `0x11aaa48` results (the `Light%d` family) sequentially from
  `0x1287300` (`0xf84274`–`0xf84299`).

**Panel records (120 iterations).** The second loop (`0xf842d8`–`0xf84397`)
runs `ebx = 0..0x77` and writes one `0x280`-byte record at
`0x124f798 + index*0x280`. Each record copies five blocks — `0x280` bytes from
`0x1289b20` and `0x12893a0`, ten dwords from `0x12877a0`, then `0x280` from
`0x1289620`, `0x12898a0` and `0x1287490` — and appends the `0x1900`-byte block
at `0x1285a00` through `memcpy` (`0xf8435f`). The record count lands at
`0x1251610 + index*4`; `0x1285858` is set to `-1` and `0x1287738`/`0x128773c`
to zero afterwards.

**Callback registration.** `0xf3cda3` is called seven times:
`(2, 0xf83f66)`, `(3, 0xf83f66)`, `(0xa, 0xf83f14)`, `(6, 0xf83ecd)`,
`(8, 0xf83ecd)`, `(0xb, 0xf83fb4)`, `(0xe, 0xf83fb4)`
(`0xf843c2`–`0xf8440b`). Bytes `0x1283f19` and `0x1283f1a` are cleared, then
`0xf84015` is called, `0xf2eef8(0xf84050)` is called, and byte `0xb65c2dd` is
set to one (`0xf8442f`).

## What remains unknown

- None of the called helpers (`0xefe1f8`, `0xe50dd8`, `0x1106e78`, `0xf3cda3`,
  `0xf84015`, `0xf2eef8`) is documented in this batch.
- The exact literal-to-array mapping above is inferred from argument order and
  the census strings; the body names no array.
- The `0x280` record layout and the role of the `0x1900` block are not
  established.
- The meaning of the byte toggle at `0x1258a26` and of `0x129aa0e` is not
  known.
