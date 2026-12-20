> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0x2911a7`
> Historical page: `AIP-ERROR-REPORT-0x2911a7.md`
> Historical page SHA-256: `cb4ef7bbac0153dd3f8801a3fd8e26e3db32865d4d2c6f851f5cea1a2e0b1f4e`
> Revision ticket: T-610

# AIP error report at `0x2911a7`

30 instructions in an 87-byte body (`FUN_010711a7`, RVA `0x2911a7`, VA `0x010711a7`).
`ecx` is the receiving object (`mov esi, ecx` at `0x10711c4`) with three stack arguments
(`ret 0x10`), forwarded in order to the formatter. The frame is 0x40c bytes with a stack
cookie taken from `[0x123c034]` and verified by `__security_check_cookie` (`0xe52e4c`) at
`0x10711f5`. The census records **no callers** and three callees: the formatter
`0xe1a48a`, the cookie check and the indirect sink.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `51a8911c89dd33490752aff7f045761edbb7c044f73126b94aca88f86d35ddf1`.
Retained disassembly `evidence/deep/coverage/capture-disassembly-0x2911a7.txt` (30
lines); census `evidence/deep/coverage/scout-t110-0x2911a7.json`.

<!-- procedure-contracts: 0x2911a7 -->

## Contract

**Buffer and arguments.** `0x10711aa` reserves 0x40c bytes; `lea eax, [ebp-0x404]`
(`0x10711bd`) is the output buffer of 0x404 bytes and `push 0x400` (`0x10711d3`) caps the
formatter at 0x400 characters. The three stack arguments are pushed in source order — `edx
= [ebp+8]` (`0x10711ba`) then `[ebp+0x10]` (`0x10711c9`) and `[ebp+0xc]` (`0x10711ca`) —
so the pushed order is argument 1, then argument 3, then argument 2.

**Format string.** `push 0x11ca8bc` at `0x10711ce` is the literal
`ERROR: %s, GetLastError: %d (Address: %p)\n`, so the three arguments are a string, a
decimal integer and a pointer, in that order. The formatter `0xe1a48a`
(`0x10711d9`) receives `(buffer, size, format, ...)` and returns the formatted length; it
itself is a small wrapper over the format core `0xdeac2f` plus the engine output sink
`[0x11338c4]`.

**Dispatch into the sink.** `0x10711de`–`0x10711ec` loads the object's vtable, pushes the
buffer address, and calls the virtual slot `[eax+0x14]` with `ecx = esi`. The report is
therefore delivered through the receiving object's own virtual interface, not the CRT
output path. Epilogue: cookie check `0xe52e4c`, `leave`, `ret 0x10`.

**Frame-integrity guard.** `0x10711b0`–`0x10711b7` mixes the stack cookie into
`[ebp-4]` before the buffer is filled, and the check at `0x10711f5` runs after the
formatter and dispatch, so the 0x400-byte write is guarded by the standard cookie.

## Acceptance

`python tools/research_batch.py --rva 0x2911a7 --allow-described --full`: the start is an
inventory procedure start, the slice re-hashes to the census `body_sha256`
`51a8911c89dd33490752aff7f045761edbb7c044f73126b94aca88f86d35ddf1`, and it decodes to 30
instructions with 0 undecoded bytes. All three immediate sites (`0x11ca8bc` data,
`0xe1a48a`, `0xe52e4c`) appear in the census `immediates_in_image` / `calls` lists.

## What remains unknown

- The census records no inbound edge at all, so how the body is reached — an exported
  symbol, an indirect slot, or a caller outside the captured image — is not established
  here. The page does not claim a caller.
- The three arguments are typed only from the format string; the page does not claim they
  are a Windows API name, a `GetLastError` code and an address, even though the literal
  text reads that way.
- The buffer region `[ebp-0x404]` is 0x404 bytes while only 0x400 are written; the extra
  four bytes are not shown to be used and are left unexplained.
- `0xe1a48a`'s return value is discarded here (nothing consumes `eax`), so the body's own
  return contract is only whatever the sink `[eax+0x14]` leaves in `eax`; that is not
  claimed here.
- No GPU candidate contributed to any claim here.
