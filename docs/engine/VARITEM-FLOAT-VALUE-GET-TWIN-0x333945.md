# floating-point value getter (twin of 0x3338fa) at `0x333945`

`FUN_01113945`, RVA `0x333945`, VA `0x1113945`: 33 bytes, 12 instructions, all 33 bytes decoded. ECX supplies `this`, no further argument; the value returns in XMM0.

Binary: `public-2.0.185-live.exe`, capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Body SHA-256 `2c7bcba831b7a85e947d43e8d31138f023a0df29577adc6d360844d1dc7f6451`.

Evidence: [retained disassembly](../../../../_BZ_REA/evidence/deep/coverage/capture-disassembly-0x333945.txt), [census and callers](../../../../_BZ_REA/evidence/deep/coverage/scout-t125-0x333945.json), [T-125 support record](../../../../_BZ_REA/evidence/deep/coverage/support-t125.json), [string readings](../../../../_BZ_REA/evidence/deep/coverage/t125-string-readings.md).

<!-- procedure-contracts: 0x333945 -->

## Observed contract

Every member begins by calling `FUN_0111333c` (0x33333c), a 45-byte body decoded in full as `add ecx, 4; call 0xdf6fb9; test al, al; je report; ret`, and then repeats that check locally on the handle at `this+4`. `FUN_00df6fb9` (VA 0xdf6fb9, RVA 0x16fb9, 26 bytes) loads `[ecx+4]`, tests it, compares the 32-bit value at `[eax]` against the 32-bit value at `[ecx]`, returns `al=1` on a match and zeroes both `[ecx]` and `[ecx+4]` on a mismatch, so a stale handle self-nulls instead of dereferencing. The guard's report veneer pushes `7`, the timestamps literal `0x118b598`, the line id `0x42`, the `e:\bigboat\bz2\source\core\utilsys\varsys.cpp` literal `0x11fc38c` and the message `Attempt to use an invalid VarPtr (not setup or target has been deleted)` at `0x11fc408`. The tail veneers used further down the family push instead the `varitem.cpp` timestamp `0x11fc730` and the `varitem.cpp` literal `0x11fc7a0`.

The same shape as `0x3338fa`: after the shared guard it pops ESI and jumps to `FUN_01114330` (0x334330), tag 3 returns `movss xmm0, [esi+0xc]`, otherwise the report veneer with line id `0x466` and the floating-point message. The two bodies are both 33 bytes with the same instruction sequence; whether they are distinct entry points or the same logic reached twice is not decided by the bytes.

The final instructions of this body are `0111395d mov ecx dword ptr [ecx + 8] 01113960 pop esi 01113961 jmp 0x1114330`; the full retained decode is cited above and reproduced by `python tools/_batch_scout.py t125 0x333945`.

## Call evidence

Two direct call sites: `0x333948` to `FUN_0111333c` and `0x333950` to `FUN_00df6fb9`. One conditional branch, the guard's `jne` at `0x333957` (its `test al, al` is at `0x333955`).

80 decoded inbound call sites, of which 66 are not listed here.

| site | calling row |
| --- | --- |
| `0x1029a0` | `FUN_00ee2910` |
| `0x1029d0` | `FUN_00ee2910` |
| `0x102a74` | `FUN_00ee2910` |
| `0x102aa4` | `FUN_00ee2910` |
| `0x102b48` | `FUN_00ee2910` |
| `0x102b78` | `FUN_00ee2910` |
| `0x102cae` | `FUN_00ee2c45` |
| `0x102ce2` | `FUN_00ee2c45` |
| `0x102cf9` | `FUN_00ee2c45` |
| `0x102d28` | `FUN_00ee2c45` |
| `0x102dc0` | `FUN_00ee2c45` |
| `0x102e10` | `FUN_00ee2c45` |
| `0x102eb0` | `FUN_00ee2c45` |
| `0x102ee4` | `FUN_00ee2c45` |

## Acceptance

The per-RVA result in [T-125 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t125.json) binds this page, the capture, the exact body and an independent instruction-level review. `python tools/check_t125.py` reproduces the byte, decode and call checks; a structural PASS is not a semantic acceptance. All eleven pages share one boundary gate.

## Limits and unknowns

The measured surface is the guard, the handle check and the tag test; the tails this body transfers to (`0x333ab6`, `0x333aca`, `0x333a64`, `0x333e9c`, `0x1113a8d`, `0x1113e9c`) are recorded as transfers and their bodies are not contracted here. The type-tag meanings at `+0x1c`, the field layout of the resolved object (`+0xc`, `+0x14`, `+0x44`) and the registry's insertion, lookup and lifetime policy stay outside this page, exactly as the CORE-VARITEM contract limits reserve them. No runtime observation and no GPU candidate supports any claim above.
