# floating-point value getter at `0x3338fa`

`FUN_011138fa`, RVA `0x3338fa`, VA `0x11138fa`: 33 bytes, 12 instructions, all 33 bytes decoded. ECX supplies `this`, no further argument; the value returns in XMM0.

Binary: `public-2.0.185-live.exe`, capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Body SHA-256 `4683e19ee2100c48d4f6510ecc85c4e34ebce2ff80539b3b1778b61334226d01`.

Evidence: [retained disassembly](../../../../_BZ_REA/evidence/deep/coverage/capture-disassembly-0x3338fa.txt), [census and callers](../../../../_BZ_REA/evidence/deep/coverage/scout-t125-0x3338fa.json), [T-125 support record](../../../../_BZ_REA/evidence/deep/coverage/support-t125.json), [string readings](../../../../_BZ_REA/evidence/deep/coverage/t125-string-readings.md).

<!-- procedure-contracts: 0x3338fa -->

## Observed contract

Every member begins by calling `FUN_0111333c` (0x33333c), a 45-byte body decoded in full as `add ecx, 4; call 0xdf6fb9; test al, al; je report; ret`, and then repeats that check locally on the handle at `this+4`. `FUN_00df6fb9` (VA 0xdf6fb9, RVA 0x16fb9, 26 bytes) loads `[ecx+4]`, tests it, compares the 32-bit value at `[eax]` against the 32-bit value at `[ecx]`, returns `al=1` on a match and zeroes both `[ecx]` and `[ecx+4]` on a mismatch, so a stale handle self-nulls instead of dereferencing. The guard's report veneer pushes `7`, the timestamps literal `0x118b598`, the line id `0x42`, the `e:\bigboat\bz2\source\core\utilsys\varsys.cpp` literal `0x11fc38c` and the message `Attempt to use an invalid VarPtr (not setup or target has been deleted)` at `0x11fc408`. The tail veneers used further down the family push instead the `varitem.cpp` timestamp `0x11fc730` and the `varitem.cpp` literal `0x11fc7a0`.

After the shared guard the body pops ESI and jumps to `FUN_01114330` (0x334330), which requires the type tag at `+0x1c` to be 3 and returns `movss xmm0, [esi+0xc]`; a mismatch reaches the report veneer with line id `0x466` and the message `Expected '%s' to be a floating point var`. The measured reading is a float getter over the scalar slot at `+0xc`, returned in XMM0.

The final instructions of this body are `01113912 mov ecx dword ptr [ecx + 8] 01113915 pop esi 01113916 jmp 0x1114330`; the full retained decode is cited above and reproduced by `python tools/_batch_scout.py t125 0x3338fa`.

## Call evidence

Two direct call sites: `0x3338fd` to `FUN_0111333c` and `0x333905` to `FUN_00df6fb9`. One conditional branch, the guard's `jne` at `0x33390c` (its `test al, al` is at `0x33390a`).

11 decoded inbound call sites.

| site | calling row |
| --- | --- |
| `0x109d56` | `FUN_00ee9d0b` |
| `0x109eae` | `FUN_00ee9e56` |
| `0x10a752` | `FUN_00eea643` |
| `0x10fb28` | `FUN_00eef842` |
| `0x10fb4c` | `FUN_00eef842` |
| `0x10fd10` | `FUN_00eef842` |
| `0x10fd34` | `FUN_00eef842` |
| `0x110955` | `FUN_00ef07ac` |
| `0x110974` | `FUN_00ef07ac` |
| `0x3270fd` | `FUN_011070ed` |
| `0x32742e` | `FUN_01107404` |

## Acceptance

The per-RVA result in [T-125 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t125.json) binds this page, the capture, the exact body and an independent instruction-level review. `python tools/check_t125.py` reproduces the byte, decode and call checks; a structural PASS is not a semantic acceptance. All eleven pages share one boundary gate.

## Limits and unknowns

The measured surface is the guard, the handle check and the tag test; the tails this body transfers to (`0x333ab6`, `0x333aca`, `0x333a64`, `0x333e9c`, `0x1113a8d`, `0x1113e9c`) are recorded as transfers and their bodies are not contracted here. The type-tag meanings at `+0x1c`, the field layout of the resolved object (`+0xc`, `+0x14`, `+0x44`) and the registry's insertion, lookup and lifetime policy stay outside this page, exactly as the CORE-VARITEM contract limits reserve them. No runtime observation and no GPU candidate supports any claim above.
