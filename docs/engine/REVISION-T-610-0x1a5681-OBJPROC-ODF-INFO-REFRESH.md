> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0x1a5681`
> Historical page: `OBJPROC-ODF-INFO-REFRESH-0x1a5681.md`
> Historical page SHA-256: `a9d275889e34caedfa3d9dc624eab2eb994ece0149f693856023d8ca86a56a4d`
> Revision ticket: T-610

# ODF info panel refresh at `0x1a5681`

A fastcall body (204 bytes, 65 instructions) called from `0xec9971`. It records
the selected object's ODF identity in a per-player slot and publishes the ODF's
info text, logging a specific message when the object carries none.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `c8e02608a6ae29db12d3e71cb3b49f9a96f076d94dfe9835368d94539b43dbdc`.
Disassembly is retained at
`evidence/deep/coverage/capture-disassembly-0x1a5681.txt` (65 lines), census at
`evidence/deep/coverage/scout-t100-0x1a5681.json`.

<!-- procedure-contracts: 0x1a5681 -->

## Contract

#### RVA `0x1a5681` (VA `0xf85681`) — selected ODF and its info text

**Selection flag.** `ECX` is the object and is saved to `esi`. The body writes
`[0x128776c + [0x123d730]] = (object != 0)` (`0xf8569d`–`0xf856a3`), so the
flag is per player.

**Slot update.** The new key is `[object+0x2e0]`, or zero when the object is
null. It is compared with the existing dword at `0x1289da0 + player*4`; a
difference stores the new key (`0xf856b7`–`0xf856c0`). A null object or an
unchanged key returns at `0xf8573f`.

**Info text.** `[0x128779c]` must be non-zero. `[object+0x478]` is treated as a
record; its `+0x1c30` dword is the text pointer.

- When that pointer is zero, `0xff7b9b(1, 0x11aad04, record+0x28)` logs the
  literal `ODF '%s.odf' inspected, but no info text available`, and
  `sprintf_s(buf, 0x11aad38, record+0x28)` fills a `0x408`-byte stack buffer
  (`0xf856e5`–`0xf85719`).
- Either way the body measures the chosen string with a byte loop
  (`0xf85727`–`0xf8572c`) and calls
  `0x10f8707(text, length, 1, [0x124a498])` (`0xf85739`).

## What remains unknown

- `0x123d730`, `0x128776c` and `0x1289da0` are per-player state by index and
  stride; the owner of that state is not named.
- The record at `[object+0x478]` is undocumented here; `+0x1c30` and `+0x28`
  are offsets only.
- The displayed panel and the effect of `0x10f8707` are outside the batch.
- The caller `0xec9971` does not name the operation.
