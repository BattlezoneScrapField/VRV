# string buffer reader with a length-gated inline pointer at `0x33391b`

`FUN_0111391b`, RVA `0x33391b`, VA `0x111391b`: 42 bytes, 16 instructions, all 42 bytes decoded. ECX supplies `this`, no further argument; the buffer or its data pointer returns in EAX.

Binary: `public-2.0.185-live.exe`, capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Body SHA-256 `f8b05757f2a5a85ec8037e9cb73fd6ecea0662ac7ee4b5c36d55ee485d3ffd18`.

Evidence: [retained disassembly](../../../../_BZ_REA/evidence/deep/coverage/capture-disassembly-0x33391b.txt), [census and callers](../../../../_BZ_REA/evidence/deep/coverage/scout-t125-0x33391b.json), [T-125 support record](../../../../_BZ_REA/evidence/deep/coverage/support-t125.json), [string readings](../../../../_BZ_REA/evidence/deep/coverage/t125-string-readings.md).

<!-- procedure-contracts: 0x33391b -->

## Observed contract

Every member begins by calling `FUN_0111333c` (0x33333c), a 45-byte body decoded in full as `add ecx, 4; call 0xdf6fb9; test al, al; je report; ret`, and then repeats that check locally on the handle at `this+4`. `FUN_00df6fb9` (VA 0xdf6fb9, RVA 0x16fb9, 26 bytes) loads `[ecx+4]`, tests it, compares the 32-bit value at `[eax]` against the 32-bit value at `[ecx]`, returns `al=1` on a match and zeroes both `[ecx]` and `[ecx+4]` on a mismatch, so a stale handle self-nulls instead of dereferencing. The guard's report veneer pushes `7`, the timestamps literal `0x118b598`, the line id `0x42`, the `e:\bigboat\bz2\source\core\utilsys\varsys.cpp` literal `0x11fc38c` and the message `Attempt to use an invalid VarPtr (not setup or target has been deleted)` at `0x11fc408`. The tail veneers used further down the family push instead the `varitem.cpp` timestamp `0x11fc730` and the `varitem.cpp` literal `0x11fc7a0`.

After the shared guard the body calls `FUN_011141ea` (0x3341ea), which requires the type tag at `+0x1c` to be 1 and returns `lea eax, [esi+0x44]` (the inline buffer), otherwise the report veneer with line id `0x3b6` and the message `Expected '%s' to be a string var`. Back here it tests the word at `[eax+0x14]` against `0x10`: below 16 it returns EAX unchanged, at or above 16 it dereferences with `mov eax, [eax]`. The measured reading is a small-string aware reader, where a sufficiently long string is represented indirectly and a short one inline; the threshold's meaning is inferred from the comparison, not proven.

The final instructions of this body are `01113941 mov eax dword ptr [eax] 01113943 pop esi 01113944 ret`; the full retained decode is cited above and reproduced by `python tools/_batch_scout.py t125 0x33391b`.

## Call evidence

Three direct call sites: `0x33391e` to `FUN_0111333c`, `0x333926` to `FUN_00df6fb9` and `0x333936` to `FUN_011141ea`. One conditional branch at `0x33393f` (`jb`) besides the guard's `jne` at `0x33392d`.

4 decoded inbound call sites.

| site | calling row |
| --- | --- |
| `0x107cd2` | `unnamed row` |
| `0x1083ce` | `FUN_00ee81c8` |
| `0x10bdd3` | `FUN_00eebba2` |
| `0x120c6c` | `unnamed row` |

## Acceptance

The per-RVA result in [T-125 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t125.json) binds this page, the capture, the exact body and an independent instruction-level review. `python tools/check_t125.py` reproduces the byte, decode and call checks; a structural PASS is not a semantic acceptance. All eleven pages share one boundary gate.

## Limits and unknowns

The measured surface is the guard, the handle check and the tag test; the tails this body transfers to (`0x333ab6`, `0x333aca`, `0x333a64`, `0x333e9c`, `0x1113a8d`, `0x1113e9c`) are recorded as transfers and their bodies are not contracted here. The type-tag meanings at `+0x1c`, the field layout of the resolved object (`+0xc`, `+0x14`, `+0x44`) and the registry's insertion, lookup and lifetime policy stay outside this page, exactly as the CORE-VARITEM contract limits reserve them. No runtime observation and no GPU candidate supports any claim above.
