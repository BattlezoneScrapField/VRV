> Additive structural revision of a historically pinned page (unchanged). No behavioral claim is changed or added; only the exact body digest from the pinned capture is added.
> RVA: `0x28f978`
> Historical page: `AIP-OBJECT-DUMP-0x28f978.md`
> Historical page SHA-256: `d71d3b0a2bf5b61a98e7280e5879b13795b4c830781e28a1c387e6140437c2ab`
> Revision ticket: T-610

# AIP object-list dump at `0x28f978`

191 instructions in a 635-byte body (`FUN_0106f978`, RVA `0x28f978`, VA `0x0106f978`).
`__thiscall`: `ecx` is the AIP object and `dl` a verbosity byte
(`mov byte ptr [ebp-1], dl` at `0x106f98a`). The census records one caller,
`FUN_01070a6a` (`0x290b6a`) — the frame driver documented in this batch — and nine
callees: the channel logger `0x28d54a` seven times, the position accessor `0xdeabb1`, and
`0x1069bbe`.

Capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`.
Body SHA-256: `0398cade3de497303d60d3912e0c1b48ba2c23a45e94ad35b6b34d1b5bc189f4`.
Retained disassembly `evidence/deep/coverage/capture-disassembly-0x28f978.txt` (191
lines); census `evidence/deep/coverage/scout-t110-0x28f978.json`.

<!-- procedure-contracts: 0x28f978 -->

## Contract

**Gate.** `cmp byte ptr [0x13bb0b5], 0` / `je 0x106fbee` at `0x106f97e` returns
immediately when the AIP log global is off, and `cmp dword ptr [0x123d730], 0` /
`jne 0x106fbee` suppresses the dump while that global is non-zero.

**Header.** `0x106f9a3`–`0x106f9b5` divides `[game_time+0x60]` by 60 and then by 10
(`push 0xa` / `pop ecx`, `push 0x3c`, `idiv`), yielding minutes and the tens-of-minutes
digit; `0x106f9b9` logs `0x11c9698` = `\n### Mission elapsed time = %02d:%02d Object list
dump:`.

**Per-object predicate.** The walk starts from `0x126d8c4` (`0x106f9c4`) and tests three
virtual predicates in order — `[vtable+0xcc]` (`0x106f9db`), `[vtable+0xd4]`
(`0x106f9e9`), `[vtable+0xd0]` (`0x106f9f7`) — treating the object as dumpable when any
returns true (`jne 0x106fa05`; the third uses `je 0x106fb6d`).

**Object line.** `0x106fa05`–`0x106fa68` calls `0xdeabb1` for the position record and
reads three floats at `+0x30`, `+0x34`, `+0x38` with `cvtps2pd`, then logs `0x11c9664` =
` cfg=%18s seqno=%6d team=%d pos=%8.2f %8.2f %8.2f` when the verbosity byte is zero, or
`0x11c9730` with `%12.8f` (`0x106fa75`) when it is non-zero.

**Unit and sub-state lines.** For `[obj+0x47c]` (`0x106fa82`), a null check plus the
`[vtable+0x24]` predicate gate `0x11c96d8` = `  UP: indep(%d) curS(%d) nextS(%d) saveS(%d)
saveWho(%d) whoSeqNo(%d) timeout(%3.2f)`, fed from `[+0x5c, +0x3c, +0x2c, +0x28, +0x24,
+0x20, +0x1c]` with the three `& 0xfffff` masks. The `[vtable+0x38]` sub-object then
supplies `0x11c9780` = `  UT: curS(%d) nextS(%d) saveS(%d) isSub(%d) himSeqNo(%d)
saveSeqNo(%d) gotoPoint(%12.8f, %12.8f), gotoDir(%12.8f, %12.8f, %12.8f)` from `+0x1c,
+0x24, +0x40, +0x44, +0x48, +0x124, +0x12c, +0x138, +0x14e`.

**Scrap table and teardown.** `0x106fb7f` logs `0x11c9768` = `\nScrapcounts by team:`,
then `0x106fb8e` walks all 16 slots of `0x126d940` and logs `0x11c9820` = `Team %d. Cur =
%3d Max = %3d. Reserve = %d` from `[slot]`, `[slot+4]` and `0x13cb620 + 4*slot`.
`call 0x1069bbe` at `0x106fbc5` follows. Finally, when the verbosity byte is non-zero, the
body walks `0x13cb7e0..0x13cb820` and releases every non-null handle through `[0x1133868]`
without clearing the slots.

## Acceptance

`python tools/research_batch.py --rva 0x28f978 --allow-described --full`: the start is an
inventory procedure start, the slice re-hashes to the census `body_sha256`, it decodes to
191 instructions with 0 undecoded bytes. All seven hub sites plus the `0xdeabb1` and
`0x1069bbe` sites carry their sites in the census `calls` list; the inbound site
`0x290b6a` is the census `callers` entry.

## What remains unknown

- The three `[vtable+0xcc/0xd4/0xd0]` predicates are read as "should this object appear in
  the dump" from the branch structure; their names are not resolved.
- The `%3.2f` timeout and the `gotoPoint`/`gotoDir` floats are printed, but their units and
  frames are not established by this body.
- That the `0x13cb7e0..0x13cb820` entries are `FILE*` handles follows from the hub's own
  `Logs\AIPLog_team_%d_*.txt` writer, not from this body; here they are only known to be
  released through `[0x1133868]`.
- `0x1069bbe` is a loop over 0x1028-byte records from `0x65ee4a0` to `0x65fe720`; what it
  resets is outside this page.
- No GPU candidate contributed to any claim here.
