# floating-point setter tail at `0x3339d5`

`FUN_011139d5`, RVA `0x3339d5`, VA `0x11139d5`: 51 bytes, 20 instructions, all 51 bytes decoded. ECX supplies `this`, the value arrives in XMM1; `ret` with no stack cleanup.

Binary: `public-2.0.185-live.exe`, capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Body SHA-256 `abdd7b13e5a1241a76e78d5b95017565346d478007572f976139cd6831eff404`.

Evidence: [retained disassembly](../../../../_BZ_REA/evidence/deep/coverage/capture-disassembly-0x3339d5.txt), [census and callers](../../../../_BZ_REA/evidence/deep/coverage/scout-t125-0x3339d5.json), [T-125 support record](../../../../_BZ_REA/evidence/deep/coverage/support-t125.json), [string readings](../../../../_BZ_REA/evidence/deep/coverage/t125-string-readings.md).

<!-- procedure-contracts: 0x3339d5 -->

## Observed contract

Every member begins by calling `FUN_0111333c` (0x33333c), a 45-byte body decoded in full as `add ecx, 4; call 0xdf6fb9; test al, al; je report; ret`, and then repeats that check locally on the handle at `this+4`. `FUN_00df6fb9` (VA 0xdf6fb9, RVA 0x16fb9, 26 bytes) loads `[ecx+4]`, tests it, compares the 32-bit value at `[eax]` against the 32-bit value at `[ecx]`, returns `al=1` on a match and zeroes both `[ecx]` and `[ecx+4]` on a mismatch, so a stale handle self-nulls instead of dereferencing. The guard's report veneer pushes `7`, the timestamps literal `0x118b598`, the line id `0x42`, the `e:\bigboat\bz2\source\core\utilsys\varsys.cpp` literal `0x11fc38c` and the message `Attempt to use an invalid VarPtr (not setup or target has been deleted)` at `0x11fc408`. The tail veneers used further down the family push instead the `varitem.cpp` timestamp `0x11fc730` and the `varitem.cpp` literal `0x11fc7a0`.

The only member with SSE traffic: it spills XMM1 into a stack slot (`push ecx`; `movss [ebp-4], xmm1`) before the guard, restores it afterwards, and jumps to `FUN_011142f4` (0x3342f4), which requires the type tag at `+0x1c` to be 3 and forwards to `0x1113a64`, otherwise the report veneer with line id `0x476` and the floating-point message. The measured reading is a float setter whose value arrives in XMM1; the storing tail is cited as a transfer and is not contracted here. It ends with a bare `ret` and pops nothing from the stack, so the caller's argument handling differs from the `ret 4` members.

The final instructions of this body are `01113a05 pop esi 01113a06 leave 01113a07 ret`; the full retained decode is cited above and reproduced by `python tools/_batch_scout.py t125 0x3339d5`.

## Call evidence

Three direct call sites: `0x3339e1` to `FUN_0111333c`, `0x3339e9` to `FUN_00df6fb9` and `0x3339fe` to `FUN_011142f4`. One `movss` spill and one restore; one conditional branch, the guard's `jne` at `0x3339f0`.

41 decoded inbound call sites, of which 27 are not listed here.

| site | calling row |
| --- | --- |
| `0x10287e` | `FUN_00ee2820` |
| `0x109929` | `FUN_00ee9905` |
| `0x10b979` | `FUN_00eeb853` |
| `0x10fb78` | `FUN_00eef842` |
| `0x10fb8a` | `FUN_00eef842` |
| `0x10fb9c` | `FUN_00eef842` |
| `0x10fc4f` | `FUN_00eef842` |
| `0x144109` | `FUN_00f22e51` |
| `0x144143` | `FUN_00f22e51` |
| `0x144237` | `FUN_00f22e51` |
| `0x144271` | `FUN_00f22e51` |
| `0x1443c0` | `FUN_00f22e51` |
| `0x1443fa` | `FUN_00f22e51` |
| `0x15aaa1` | `FUN_00f37a45` |

## Acceptance

The per-RVA result in [T-125 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t125.json) binds this page, the capture, the exact body and an independent instruction-level review. `python tools/check_t125.py` reproduces the byte, decode and call checks; a structural PASS is not a semantic acceptance. All eleven pages share one boundary gate.

## Limits and unknowns

The measured surface is the guard, the handle check and the tag test; the tails this body transfers to (`0x333ab6`, `0x333aca`, `0x333a64`, `0x333e9c`, `0x1113a8d`, `0x1113e9c`) are recorded as transfers and their bodies are not contracted here. The type-tag meanings at `+0x1c`, the field layout of the resolved object (`+0xc`, `+0x14`, `+0x44`) and the registry's insertion, lookup and lifetime policy stay outside this page, exactly as the CORE-VARITEM contract limits reserve them. No runtime observation and no GPU candidate supports any claim above.
