# integer value getter that also resolves a handle at `0x333966`

`FUN_01113966`, RVA `0x333966`, VA `0x1113966`: 33 bytes, 12 instructions, all 33 bytes decoded. ECX supplies `this`, no further argument; the resolved object or its integer returns in EAX.

Binary: `public-2.0.185-live.exe`, capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Body SHA-256 `40b2795e3cd547c3ee4da236b870dc807d6374aa4d7b89813f6b3382f4248554`.

Evidence: [retained disassembly](../../../../_BZ_REA/evidence/deep/coverage/capture-disassembly-0x333966.txt), [census and callers](../../../../_BZ_REA/evidence/deep/coverage/scout-t125-0x333966.json), [T-125 support record](../../../../_BZ_REA/evidence/deep/coverage/support-t125.json), [string readings](../../../../_BZ_REA/evidence/deep/coverage/t125-string-readings.md).

<!-- procedure-contracts: 0x333966 -->

## Observed contract

Every member begins by calling `FUN_0111333c` (0x33333c), a 45-byte body decoded in full as `add ecx, 4; call 0xdf6fb9; test al, al; je report; ret`, and then repeats that check locally on the handle at `this+4`. `FUN_00df6fb9` (VA 0xdf6fb9, RVA 0x16fb9, 26 bytes) loads `[ecx+4]`, tests it, compares the 32-bit value at `[eax]` against the 32-bit value at `[ecx]`, returns `al=1` on a match and zeroes both `[ecx]` and `[ecx+4]` on a mismatch, so a stale handle self-nulls instead of dereferencing. The guard's report veneer pushes `7`, the timestamps literal `0x118b598`, the line id `0x42`, the `e:\bigboat\bz2\source\core\utilsys\varsys.cpp` literal `0x11fc38c` and the message `Attempt to use an invalid VarPtr (not setup or target has been deleted)` at `0x11fc408`. The tail veneers used further down the family push instead the `varitem.cpp` timestamp `0x11fc730` and the `varitem.cpp` literal `0x11fc7a0`.

After the shared guard the body pops ESI and jumps to `FUN_0111426b` (0x33426b), which requires the type tag at `+0x1c` to be 2 and returns `mov eax, [esi+0xc]`, otherwise the report veneer with line id `0x408` and the message `Expected '%s' to be an integer var`. `FUN_01113829` (0x333829) calls this body as its resolver, so it doubles as the family's handle-to-object step: the object pointer resolved from `this+8` is in EAX alongside the tag check, and that same register carries the pointer into the tail.

The final instructions of this body are `0111397d jmp 0x1113982 0111397f mov ecx dword ptr [ecx + 8] 01113982 jmp 0x111426b`; the full retained decode is cited above and reproduced by `python tools/_batch_scout.py t125 0x333966`.

## Call evidence

Two direct call sites: `0x333969` to `FUN_0111333c` and `0x333971` to `FUN_00df6fb9`. One conditional branch, the guard's `jne` at `0x333979` (its `test al, al` is at `0x333977`, after the `pop esi` at `0x333976`). This is the busiest member of the family by inbound edges, and 0x333829 reaches it as a callee at `0x33384b`.

401 decoded inbound call sites, of which 387 are not listed here.

| site | calling row |
| --- | --- |
| `0xff6e5` | `FUN_00edf1b3` |
| `0xff6ef` | `FUN_00edf1b3` |
| `0xff6fa` | `FUN_00edf1b3` |
| `0xff705` | `FUN_00edf1b3` |
| `0xff7c6` | `unnamed row` |
| `0xff7d5` | `unnamed row` |
| `0xff900` | `unnamed row` |
| `0xff956` | `unnamed row` |
| `0xff965` | `unnamed row` |
| `0xff9cc` | `unnamed row` |
| `0xffa32` | `unnamed row` |
| `0xffa41` | `unnamed row` |
| `0xffa6e` | `unnamed row` |
| `0xffabc` | `unnamed row` |

## Acceptance

The per-RVA result in [T-125 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t125.json) binds this page, the capture, the exact body and an independent instruction-level review. `python tools/check_t125.py` reproduces the byte, decode and call checks; a structural PASS is not a semantic acceptance. All eleven pages share one boundary gate.

## Limits and unknowns

The measured surface is the guard, the handle check and the tag test; the tails this body transfers to (`0x333ab6`, `0x333aca`, `0x333a64`, `0x333e9c`, `0x1113a8d`, `0x1113e9c`) are recorded as transfers and their bodies are not contracted here. The type-tag meanings at `+0x1c`, the field layout of the resolved object (`+0xc`, `+0x14`, `+0x44`) and the registry's insertion, lookup and lifetime policy stay outside this page, exactly as the CORE-VARITEM contract limits reserve them. No runtime observation and no GPU candidate supports any claim above.
