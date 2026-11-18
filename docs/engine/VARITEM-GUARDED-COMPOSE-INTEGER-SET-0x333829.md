# guarded composition: resolve an item, then set an integer at `0x333829`

`FUN_01113829`, RVA `0x333829`, VA `0x1113829`: 55 bytes, 23 instructions, all 55 bytes decoded. ECX supplies `this` (the item whose handle lives at `+4`), one stack argument, `ret 4`; the returned pointer is EAX.

Binary: `public-2.0.185-live.exe`, capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Body SHA-256 `c81902d36ac52f9e4c3683537619b98bd62734a1d646f6983d431209e0c8121c`.

Evidence: [retained disassembly](../../../../_BZ_REA/evidence/deep/coverage/capture-disassembly-0x333829.txt), [census and callers](../../../../_BZ_REA/evidence/deep/coverage/scout-t125-0x333829.json), [T-125 support record](../../../../_BZ_REA/evidence/deep/coverage/support-t125.json), [string readings](../../../../_BZ_REA/evidence/deep/coverage/t125-string-readings.md).

<!-- procedure-contracts: 0x333829 -->

## Observed contract

Every member begins by calling `FUN_0111333c` (0x33333c), a 45-byte body decoded in full as `add ecx, 4; call 0xdf6fb9; test al, al; je report; ret`, and then repeats that check locally on the handle at `this+4`. `FUN_00df6fb9` (VA 0xdf6fb9, RVA 0x16fb9, 26 bytes) loads `[ecx+4]`, tests it, compares the 32-bit value at `[eax]` against the 32-bit value at `[ecx]`, returns `al=1` on a match and zeroes both `[ecx]` and `[ecx+4]` on a mismatch, so a stale handle self-nulls instead of dereferencing. The guard's report veneer pushes `7`, the timestamps literal `0x118b598`, the line id `0x42`, the `e:\bigboat\bz2\source\core\utilsys\varsys.cpp` literal `0x11fc38c` and the message `Attempt to use an invalid VarPtr (not setup or target has been deleted)` at `0x11fc408`. The tail veneers used further down the family push instead the `varitem.cpp` timestamp `0x11fc730` and the `varitem.cpp` literal `0x11fc7a0`.

The only member that composes. After the shared guard it loads its stack argument into ECX and calls `FUN_01113966` (0x333966, a family member: the identity-check plus `FUN_0111426b` read), pushes the returned pointer, moves the object resolved from `this+8` into ECX and calls `FUN_01114225` (0x334225, the integer-with-argument setter). It returns its own `this`, so it reads as a fluent setter that takes one stack argument, resolves an item through a sibling accessor and stores the argument into that item's integer slot. What the two arguments mean (a name to resolve and a value to store, or a pair of item handles) is not established by the bytes.

The final instructions of this body are `0111385b pop esi 0111385c pop ebp 0111385d ret 4`; the full retained decode is cited above and reproduced by `python tools/_batch_scout.py t125 0x333829`.

## Call evidence

Four direct call sites: `0x333830` to `FUN_0111333c`, `0x333838` to `FUN_00df6fb9`, `0x33384b` to `FUN_01113966` and `0x333853` to `FUN_01114225`. One conditional branch at `0x33383f` (the guard's `jne`) and an unconditional one at `0x333843`. Two decoded inbound sites, both in the 0x333829 family neighbourhood.

2 decoded inbound call sites.

| site | calling row |
| --- | --- |
| `0x317b9c` | `FUN_010f7af6` |
| `0x3188f2` | `FUN_010f8847` |

## Acceptance

The per-RVA result in [T-125 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t125.json) binds this page, the capture, the exact body and an independent instruction-level review. `python tools/check_t125.py` reproduces the byte, decode and call checks; a structural PASS is not a semantic acceptance. All eleven pages share one boundary gate.

## Limits and unknowns

The measured surface is the guard, the handle check and the tag test; the tails this body transfers to (`0x333ab6`, `0x333aca`, `0x333a64`, `0x333e9c`, `0x1113a8d`, `0x1113e9c`) are recorded as transfers and their bodies are not contracted here. The type-tag meanings at `+0x1c`, the field layout of the resolved object (`+0xc`, `+0x14`, `+0x44`) and the registry's insertion, lookup and lifetime policy stay outside this page, exactly as the CORE-VARITEM contract limits reserve them. No runtime observation and no GPU candidate supports any claim above.
