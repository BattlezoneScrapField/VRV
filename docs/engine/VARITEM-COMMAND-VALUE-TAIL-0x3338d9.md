# command-value accessor at `0x3338d9`

`FUN_011138d9`, RVA `0x3338d9`, VA `0x11138d9`: 33 bytes, 12 instructions, all 33 bytes decoded. ECX supplies `this`, no further argument; the tail returns to this body's caller.

Binary: `public-2.0.185-live.exe`, capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Body SHA-256 `8eca3486f9cf3ba2b3626daf3b6fa15eedb1f048b754db4e0a59d3793c6f1a54`.

Evidence: [retained disassembly](../../../../_BZ_REA/evidence/deep/coverage/capture-disassembly-0x3338d9.txt), [census and callers](../../../../_BZ_REA/evidence/deep/coverage/scout-t125-0x3338d9.json), [T-125 support record](../../../../_BZ_REA/evidence/deep/coverage/support-t125.json), [string readings](../../../../_BZ_REA/evidence/deep/coverage/t125-string-readings.md).

<!-- procedure-contracts: 0x3338d9 -->

## Observed contract

Every member begins by calling `FUN_0111333c` (0x33333c), a 45-byte body decoded in full as `add ecx, 4; call 0xdf6fb9; test al, al; je report; ret`, and then repeats that check locally on the handle at `this+4`. `FUN_00df6fb9` (VA 0xdf6fb9, RVA 0x16fb9, 26 bytes) loads `[ecx+4]`, tests it, compares the 32-bit value at `[eax]` against the 32-bit value at `[ecx]`, returns `al=1` on a match and zeroes both `[ecx]` and `[ecx+4]` on a mismatch, so a stale handle self-nulls instead of dereferencing. The guard's report veneer pushes `7`, the timestamps literal `0x118b598`, the line id `0x42`, the `e:\bigboat\bz2\source\core\utilsys\varsys.cpp` literal `0x11fc38c` and the message `Attempt to use an invalid VarPtr (not setup or target has been deleted)` at `0x11fc408`. The tail veneers used further down the family push instead the `varitem.cpp` timestamp `0x11fc730` and the `varitem.cpp` literal `0x11fc7a0`.

After the shared guard the body pops ESI and jumps to `FUN_01114114` (0x334114), which requires the type tag at `+0x1c` to be 5 and otherwise reaches the report veneer with line id `0x51d` and the message `Expected '%s' to be a command item`. Tag 5 forwards to `0x1113e9c`, a transfer recorded as a transfer: the target's body is not contracted here. The reading is a typed getter whose only measured job is the tag check; the value it ultimately returns comes from the un-contracted tail.

The final instructions of this body are `011138f1 mov ecx dword ptr [ecx + 8] 011138f4 pop esi 011138f5 jmp 0x1114114`; the full retained decode is cited above and reproduced by `python tools/_batch_scout.py t125 0x3338d9`.

## Call evidence

Two direct call sites: `0x3338dc` to `FUN_0111333c` and `0x3338e4` to `FUN_00df6fb9`. No conditional branch of its own: the guard's `jne` at `0x3338eb` is the only one, and the type-tag test lives in the tail.

9 decoded inbound call sites.

| site | calling row |
| --- | --- |
| `0x19fa49` | `FUN_00f7f9bb` |
| `0x19fa59` | `FUN_00f7f9bb` |
| `0x19fa69` | `FUN_00f7f9bb` |
| `0x19fa79` | `FUN_00f7f9bb` |
| `0x19fa90` | `FUN_00f7f9bb` |
| `0x19faaf` | `FUN_00f7f9bb` |
| `0x19fac2` | `FUN_00f7f9bb` |
| `0x322c31` | `FUN_01102b33` |
| `0x322dff` | `FUN_01102d8b` |

## Acceptance

The per-RVA result in [T-125 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t125.json) binds this page, the capture, the exact body and an independent instruction-level review. `python tools/check_t125.py` reproduces the byte, decode and call checks; a structural PASS is not a semantic acceptance. All eleven pages share one boundary gate.

## Limits and unknowns

The measured surface is the guard, the handle check and the tag test; the tails this body transfers to (`0x333ab6`, `0x333aca`, `0x333a64`, `0x333e9c`, `0x1113a8d`, `0x1113e9c`) are recorded as transfers and their bodies are not contracted here. The type-tag meanings at `+0x1c`, the field layout of the resolved object (`+0xc`, `+0x14`, `+0x44`) and the registry's insertion, lookup and lifetime policy stay outside this page, exactly as the CORE-VARITEM contract limits reserve them. No runtime observation and no GPU candidate supports any claim above.
