# AIP planner-error reporter at `0x2900fd`

30 instructions in a 97-byte body (`FUN_010700fd`, RVA `0x2900fd`, VA `0x010700fd`).
Varargs: `[ebp+8]` is the team slot, `[ebp+0xc]` the format, `[ebp+0x10]` the first vararg
(`lea eax, [ebp + 0x10]` at `0x1070110`). The census records six call sites:
`FUN_00e23278` (`0x432ff`), `FUN_00e251f6` (`0x4548f`), three in `FUN_0106d836`
(`0x28d8cc`, `0x28f7b3`, `0x28f81c`) and one in `FUN_0106fcd8` (`0x28ffba`). Four
callees: `0xdec819` (the vsnprintf core), the channel logger `0x28d54a`, the planner
error sink `0xff7b9b`, and the cookie check.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Retained disassembly `evidence/deep/coverage/capture-disassembly-0x2900fd.txt` (30
lines); census `evidence/deep/coverage/scout-t110-0x2900fd.json`.

<!-- procedure-contracts: 0x2900fd -->

## Contract

**Format into a fixed buffer.** `0x1070110`–`0x1070125` calls `0xdec819` with the vararg
list at `[ebp+0x10]`, the format, a 0x400 size and the 0x408-byte stack buffer at
`[ebp-0x408]`, so an over-long message is truncated rather than overflowing the frame.

**Two sinks, same text.** `0x107012d`–`0x1070137` passes the buffer to `0x106d54a` with
the team slot, i.e. to the per-team `AIPLog` file. `0x107013c`–`0x107014a` then calls
`0xff7b9b(0, 0x11c8a5c, buffer)` where `0x11c8a5c` = `Planner Error: %s\n`. The sink
formats again with `0xdec819`, stamps the build date `0x1190d44` = `Sun Feb 25 13:10:45
2018` into the global status block `0xb642054`, sets the source path `0x11bd400`, and
selects severity `0x1d` or `0x21` with level 2 depending on its own first byte
(`0x1077c04` / `0x1077c16`), so the error is both logged and published.

**Return.** No value is set; the `__security_check_cookie` epilogue runs at `0x1070157`
and the body ends with a plain `ret`, so the caller's `eax` is whatever the sink left.

## Acceptance

`python tools/research_batch.py --rva 0x2900fd --allow-described --full`: the start is an
inventory procedure start, the slice re-hashes to the census `body_sha256`, it decodes to
30 instructions with 0 undecoded bytes. All four call sites plus the cookie check carry
their sites in the census `calls` list; the six inbound sites are the census `callers`
list.

## What remains unknown

- The sink `0xff7b9b` is called with a literal `push 0` for its first argument and branches
  on that byte to pick one of two severity constants; "0 means non-critical" is an
  inference from those two branches, not a named enum.
- The status block at `0xb642054` is described only as "stamped with date, path, severity
  and level"; no page in this batch maps its full layout.
- Truncation at 0x400 bytes is read from the size operand; whether this build's
  `vsnprintf` core NUL-terminates on truncation is a CRT property not tested here.
- The vararg list is passed by pointer to the formatter, so no argument count is checked
  by this body; a mismatched format string would be a caller defect, not a check here.
- No GPU candidate contributed to any claim here.
