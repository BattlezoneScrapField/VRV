# integer setter taking a stack argument at `0x333987`

`FUN_01113987`, RVA `0x333987`, VA `0x1113987`: 45 bytes, 18 instructions, all 45 bytes decoded. ECX supplies `this`, one stack argument, `ret 4`; returns its own `this` in EAX.

Binary: `public-2.0.185-live.exe`, capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Body SHA-256 `69227230e770bbf87f59ba0483cc534222e1c32fed08f4d482a936325d5e070c`.

Evidence: [retained disassembly](../../../../_BZ_REA/evidence/deep/coverage/capture-disassembly-0x333987.txt), [census and callers](../../../../_BZ_REA/evidence/deep/coverage/scout-t125-0x333987.json), [T-125 support record](../../../../_BZ_REA/evidence/deep/coverage/support-t125.json), [string readings](../../../../_BZ_REA/evidence/deep/coverage/t125-string-readings.md).

<!-- procedure-contracts: 0x333987 -->

## Observed contract

Every member begins by calling `FUN_0111333c` (0x33333c), a 45-byte body decoded in full as `add ecx, 4; call 0xdf6fb9; test al, al; je report; ret`, and then repeats that check locally on the handle at `this+4`. `FUN_00df6fb9` (VA 0xdf6fb9, RVA 0x16fb9, 26 bytes) loads `[ecx+4]`, tests it, compares the 32-bit value at `[eax]` against the 32-bit value at `[ecx]`, returns `al=1` on a match and zeroes both `[ecx]` and `[ecx+4]` on a mismatch, so a stale handle self-nulls instead of dereferencing. The guard's report veneer pushes `7`, the timestamps literal `0x118b598`, the line id `0x42`, the `e:\bigboat\bz2\source\core\utilsys\varsys.cpp` literal `0x11fc38c` and the message `Attempt to use an invalid VarPtr (not setup or target has been deleted)` at `0x11fc408`. The tail veneers used further down the family push instead the `varitem.cpp` timestamp `0x11fc730` and the `varitem.cpp` literal `0x11fc7a0`.

After the shared guard the body pushes its stack argument and calls `FUN_01114225` (0x334225), which requires the type tag at `+0x1c` to be 2, pushes the argument onward to `0x1113a8d` and returns, otherwise the report veneer with line id `0x418` and the message `Expected '%s' to be an integer var`. On return it moves its own `this` into EAX, so it reads as a fluent setter of one integer-valued field. The tail `0x1113a8d` is cited as a transfer; its body is not contracted here.

The final instructions of this body are `011139af pop esi 011139b0 pop ebp 011139b1 ret 4`; the full retained decode is cited above and reproduced by `python tools/_batch_scout.py t125 0x333987`.

## Call evidence

Three direct call sites: `0x33398d` to `FUN_0111333c`, `0x333995` to `FUN_00df6fb9` and `0x3339a8` to `FUN_01114225`. One conditional branch, the guard's `jne` at `0x33399c` (its `test al, al` is at `0x33399a`).

236 decoded inbound call sites, of which 222 are not listed here.

| site | calling row |
| --- | --- |
| `0xfdab1` | `FUN_00edda30` |
| `0xfdac1` | `FUN_00edda30` |
| `0xfdad3` | `FUN_00edda30` |
| `0xfdae5` | `FUN_00edda30` |
| `0xfdaf7` | `FUN_00edda30` |
| `0xfdd62` | `FUN_00eddc09` |
| `0xfde91` | `FUN_00eddc09` |
| `0xfdfc0` | `FUN_00eddc09` |
| `0xfe2d7` | `FUN_00ede2a0` |
| `0xfedd3` | `FUN_00ededb4` |
| `0xfede0` | `FUN_00ededb4` |
| `0xfedf2` | `FUN_00ededb4` |
| `0xfee04` | `FUN_00ededb4` |
| `0xfee16` | `FUN_00ededb4` |

## Acceptance

The per-RVA result in [T-125 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t125.json) binds this page, the capture, the exact body and an independent instruction-level review. `python tools/check_t125.py` reproduces the byte, decode and call checks; a structural PASS is not a semantic acceptance. All eleven pages share one boundary gate.

## Limits and unknowns

The measured surface is the guard, the handle check and the tag test; the tails this body transfers to (`0x333ab6`, `0x333aca`, `0x333a64`, `0x333e9c`, `0x1113a8d`, `0x1113e9c`) are recorded as transfers and their bodies are not contracted here. The type-tag meanings at `+0x1c`, the field layout of the resolved object (`+0xc`, `+0x14`, `+0x44`) and the registry's insertion, lookup and lifetime policy stay outside this page, exactly as the CORE-VARITEM contract limits reserve them. No runtime observation and no GPU candidate supports any claim above.
