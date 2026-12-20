> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0x1aa902`
> Historical page: `OBJPROC-OBJECT-OPEN-0x1aa902.md`
> Historical page SHA-256: `ab5fc41863e0d43586c6f736c068c63b41064d1a819b04bffecf319592dd86c0`
> Revision ticket: T-610

# Object open returning a boolean at `0x1aa902`

A 264-byte body (75 instructions) with `ret 0xc`: three callee-popped stack
arguments and `ECX` as the object. It copies a 0x104-byte source string into the
object, fills four virtual-interface-like fields with literals, opens through an
import slot, and reports success as a boolean while restoring the name buffer.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `fa31a3b27806f48fb28afe0b180833830fcc7b01e512e508952f89e1bd7619ed`.
Disassembly is retained at
`evidence/deep/coverage/capture-disassembly-0x1aa902.txt` (75 lines), census at
`evidence/deep/coverage/scout-t100-0x1aa902.json`.

<!-- procedure-contracts: 0x1aa902 -->

## Contract

#### RVA `0x1aa902` (VA `0xf8a902`) — name copy, field setup, open, bool result

**Name copy.** The body copies at most `0x104` bytes from `0xb690d98` into a
stack buffer through `[0x1133948]` (`0xf8a917`–`0xf8a930`). The buffer address
is also stored at `[object+0x1c]`; `[object+0x2c]` receives a second stack
buffer, and `[object+0x30]`, `[object+0xc]` receive the literals `0x11ab038` and
`0x11aaf60`.

**Path format.** `[0x113349c]` formats `0x11aafd0` and `0x11ab068` with the
`0x1261fb8` value into the second buffer, and `[object+0x34]` is set to `0x180c`
(`0xf8a950`–`0xf8a96d`).

**Open sequence.** `0x10f48b8(0, 1)` runs, then `0x10b6a20()` returns a byte; a
false result triggers `0x1093e70()`. Three calls — `0xf762c8`, `0xf7609b`,
`0xf75f80` — bracket the actual open `[0x1133034]` with `object`, which returns a
handle in `esi` (`0xf8a974`–`0xf8a9a2`). The bracket calls repeat, and a byte
observed after them can trigger `0x1093e70()` again.

**Result.** `0x10f48b8(1, 1)` closes the bracket. A non-null handle copies the
name buffer back through `[0x1133948]` and returns one; a null handle calls
`[0x113302c]` and returns zero (`0xf8a9d0`–`0xf8a9f8`).

## What remains unknown

- The three stack arguments are not read; `ret 0xc` proves their count only.
- `0x10f48b8`, `0x10b6a20`, `0x1093e70`, `0xf762c8`, `0xf7609b`, `0xf75f80` and
  the import slots `[0x1133034]`/`[0x113302c]` are unnamed.
- The literals `0x11ab038`, `0x11aaf60`, `0x11aafd0`, `0x11ab068` are data
  addresses; their text is not part of this body's operands.
- The object's class and the meaning of `+0x34 = 0x180c` are not established.
