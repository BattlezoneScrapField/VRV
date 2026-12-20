> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0x28d777`
> Historical page: `AIP-STAGE-TABLE-0x28d777.md`
> Historical page SHA-256: `25ca71a7017c013723718f3b86b7ebf5d3c266bf1c0c34c930b254b8d8b4324d`
> Revision ticket: T-610

# AIP stage-table rebuild at `0x28d777`

50 instructions in a 143-byte body (`FUN_0106d777`, RVA `0x28d777`, VA `0x0106d777`).
`__thiscall` with a stack-protected epilogue (`__security_check_cookie` at `0x106d7ff`).
The census records one caller, `FUN_00e260a6` (`0x460cb`), and four callees: `memset`
(`0xe5458d`), the sprintf wrapper `0xdec1e0`, the name-registry lookup `0xe80d22`, and the
cookie check.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `e227e653e51417946bb607aae672d71303f093d206491e4ee51742f796210b55`.
Retained disassembly `evidence/deep/coverage/capture-disassembly-0x28d777.txt` (50
lines); census `evidence/deep/coverage/scout-t110-0x28d777.json`.

<!-- procedure-contracts: 0x28d777 -->

## Contract

**Table clear.** `0x106d78a`–`0x106d796` calls `0xe5458d(0x65feb30, 0, 0x180)`, clearing
384 bytes starting four bytes after the table's first record; the write pointer `edi` then
starts at `0x65feb34` (`mov edi, 0x65feb34` at `0x106d79e`).

**Per-index name build and lookup.** For `esi = 0, 1, 2, …` the loop at `0x106d7a5`
computes `ebx = esi + 1`, formats it with `0xdec1e0` into a 0x44-byte stack buffer using
format `0x11c9f08` = `stage%d`, clears the byte at `[ebp-5]`, and calls `0xe80d22` with
`ecx` pointing at the buffer. `0xe80d22` walks a global container rooted at `0x1263dc0`
and returns a node or null.

**Record fill.** A node is accepted only when `[eax + 8] >= 1`
(`cmp dword ptr [eax + 8], 1` / `jl 0x106d7f1`). For an accepted node three dwords are
written at `edi-4`, `edi`, `edi+4`: the first pointer from `[[eax+0xc]]`, then 0, then
`[[[eax+0xc]+4]]`. `edi` advances by 0xc and the loop continues until `edi >= 0x65fecb4`.
The row width is therefore 12 bytes and the table holds
`(0x65fecb4 - 0x65feb34) / 0xc = 32` records.

**Published count.** `mov esi, ebx` on each accepted record leaves `esi` holding the last
accepted index; `mov dword ptr [0x13cb668], esi` at `0x106d7f5` publishes it as the
table's count.

## Acceptance

`python tools/research_batch.py --rva 0x28d777 --allow-described --full`: the start is an
inventory procedure start, the slice re-hashes to the census `body_sha256`, it decodes to
50 instructions with 0 undecoded bytes. All three helper call sites and the cookie check
carry their sites in the census `calls` list; the inbound site `0x460cb` is the census
`callers` entry.

## What remains unknown

- What the leading dword at `0x65feb30` holds is not read by this body: the table is
  written from `+4` onward, so that dword is presumably a header of a different kind, but
  this body does not establish it.
- `0xe80d22`'s container at `0x1263dc0` is identified as a name-keyed lookup by its call
  shape alone; whether it holds ODF sections or the mission registry is not resolved.
- The record fields `(pointer, 0, pointer)` are read from the stores; no consumer of the
  table is in this batch, so which field is the key is inference, not measurement.
- The `[eax + 8] >= 1` acceptance test's meaning (a count of entries, or a non-empty flag)
  is not established.
- No GPU candidate contributed to any claim here.
