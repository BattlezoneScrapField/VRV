> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0x28f835`
> Historical page: `AIP-PLAN-LIST-STRING-0x28f835.md`
> Historical page SHA-256: `25079af047f36d7fda3ef8702eab08891c8cc115f81efedfe3cb1af3edd1c069`
> Revision ticket: T-610

# AIP plan-list string builder at `0x28f835`

93 instructions in a 288-byte body (`FUN_0106f835`, RVA `0x28f835`, VA `0x0106f835`).
`__thiscall` with a stack-protected epilogue (`0x106f94e`). The census records one
caller, `FUN_0106d836` (`0x28e072`), and six callees: the sprintf wrapper `0xdec1e0`
twice, the CRC-32 helper `0x110dd81`, the paramdb string reader `0xf4ac31`, the snprintf
wrapper `0xe26be7`, and the cookie check.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `af2540a5bdf2d43709c0ba373b698f2e3fbc1b830b56eeb67ec4008f043c028e`.
Retained disassembly `evidence/deep/coverage/capture-disassembly-0x28f835.txt` (93
lines); census `evidence/deep/coverage/scout-t110-0x28f835.json`.

<!-- procedure-contracts: 0x28f835 -->

## Contract

**Scratch buffer.** `mov esi, 0xb6db8a8` at `0x106f86b` and the bound `0xb6de0e8` at
`0x106f925` bracket a 0x840-byte global string. Its first byte is cleared at `0x106f860`
(`mov byte ptr [0xb6db8a8], bl` with `bl = 0`), so each call rebuilds the string from
empty.

**Per-index key read.** `edi` starts at 1 (`inc edi` at `0x106f853`). Each iteration
formats `plans%d` (`0x11c9a64`) into a 0x44-byte stack buffer with `0xdec1e0`
(`0x106f866`), hashes the name with `0x110dd81` seeded from `edx = 0x3b8e7ee1`
(`0x106f899`), and reads the key through `0xf4ac31` (`0x106f89f`).
`test al, al` / `je 0x106f91c` skips to the next index when the key is absent.

**Token split.** For a present key the body zeroes a dword at `[ebp-0xc8]`
(`0x106f8b1`), splits the returned string on `0x11ae1d4` = `, ` with the indirect
`strtok` at `[0x113392c]` (`0x106f8c4`, `0x106f8fa`), converts each token with the
indirect `atoi` at `[0x113397c]` (`0x106f8d6`, `0x106f8e7`), and appends it to the buffer
as `Plan%d, ` (`0x11c9a58`) through `0xe26be7` (`0x106f934`), which is the five-argument
`0xdec819`-based snprintf. `0x106f903` repeats while `strtok` yields a token.

**Empty-case fill.** `0x106f91c` tests `byte ptr [0xb6db8a8]`; when the buffer is still
empty the loop at `0x106f924` fills it with `Plan%d, ` for `ebx = 1..0x3ff`, advancing
`esi` by the snprintf return and stopping at `0xb6de0e8`. The global therefore always ends
as a comma-separated plan list.

## Acceptance

`python tools/research_batch.py --rva 0x28f835 --allow-described --full`: the start is an
inventory procedure start, the slice re-hashes to the census `body_sha256`, it decodes to
93 instructions with 0 undecoded bytes. All five non-cookie call sites carry their sites
in the census `calls` list; the inbound site `0x28e072` is the census `callers` entry.

## What remains unknown

- `0x110dd81`'s full signature is not settled: its first 30 instructions are a
  table-driven CRC-32 over a NUL-terminated string with a seed in the second argument, but
  this call site pushes five operands (including `0x1185e00` and a 0x80 length), so the
  helper is a hashing wrapper whose later code is outside this batch. The claim here is
  limited to "the formatted `plans%d` name is hashed with seed `0x3b8e7ee1` to form the
  key".
- `0xf4ac31`'s argument order is quoted from the T-109 reading of the same helper; this
  page does not re-derive it.
- The two indirect call slots (`0x113392c`, `0x113397c`) are identified as
  `strtok`/`atoi` by argument shape and use, not by name.
- Whether the index is 1-based by design or `plans0` is simply never read is not
  established.
- No GPU candidate contributed to any claim here.
