# string buffer reader (equivalent to 0x33391b) at `0x333a35`

`FUN_01113a35`, RVA `0x333a35`, VA `0x1113a35`: 42 bytes, 16 instructions, all 42 bytes decoded. ECX supplies `this`, no further argument; the buffer or its data pointer returns in EAX.

Binary: `public-2.0.185-live.exe`, capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Body SHA-256 `f51c2fcd8ea0736212771eae235df370c1a31fe72cb05c78c05ad91b4f30d680`.

Evidence: [retained disassembly](../../../../_BZ_REA/evidence/deep/coverage/capture-disassembly-0x333a35.txt), [census and callers](../../../../_BZ_REA/evidence/deep/coverage/scout-t125-0x333a35.json), [T-125 support record](../../../../_BZ_REA/evidence/deep/coverage/support-t125.json), [string readings](../../../../_BZ_REA/evidence/deep/coverage/t125-string-readings.md).

<!-- procedure-contracts: 0x333a35 -->

## Observed contract

Every member begins by calling `FUN_0111333c` (0x33333c), a 45-byte body decoded in full as `add ecx, 4; call 0xdf6fb9; test al, al; je report; ret`, and then repeats that check locally on the handle at `this+4`. `FUN_00df6fb9` (VA 0xdf6fb9, RVA 0x16fb9, 26 bytes) loads `[ecx+4]`, tests it, compares the 32-bit value at `[eax]` against the 32-bit value at `[ecx]`, returns `al=1` on a match and zeroes both `[ecx]` and `[ecx+4]` on a mismatch, so a stale handle self-nulls instead of dereferencing. The guard's report veneer pushes `7`, the timestamps literal `0x118b598`, the line id `0x42`, the `e:\bigboat\bz2\source\core\utilsys\varsys.cpp` literal `0x11fc38c` and the message `Attempt to use an invalid VarPtr (not setup or target has been deleted)` at `0x11fc408`. The tail veneers used further down the family push instead the `varitem.cpp` timestamp `0x11fc730` and the `varitem.cpp` literal `0x11fc7a0`.

The same two-step read as `0x33391b`: after the shared guard it calls `FUN_011141ea` (0x3341ea) for the inline buffer at `esi+0x44`, then applies `cmp [eax+0x14], 0x10; jb; mov eax, [eax]` — a short string returns the buffer address, a long one returns the data pointer. The two bodies decode to the same sixteen instructions in the same order over the same 42 bytes with identical prologue (`push esi; mov esi, ecx`), identical null path (`xor ecx, ecx`), identical epilogue (`pop esi; ret`) and no stack argument, and every branch displacement is byte-identical — including the `jb` (`72 02` in both) and the guard's `jne` (+4). The only bytes that differ are the three rel32 displacements of the `call` instructions (to `0x111333c`, `0xdf6fb9` and `0x11141ea`), each smaller (more negative) by `0x11a` because this body sits `0x11a` after 0x33391b. There is no frame-setup or cleanup difference between them.

The final instructions of this body are `01113a5b mov eax dword ptr [eax] 01113a5d pop esi 01113a5e ret`; the full retained decode is cited above and reproduced by `python tools/_batch_scout.py t125 0x333a35`.

## Call evidence

Three direct call sites: `0x333a38` to `FUN_0111333c`, `0x333a40` to `FUN_00df6fb9` and `0x333a50` to `FUN_011141ea`. One conditional branch at `0x333a59` (`jb`) besides the guard's `jne` at `0x333a47`.

29 decoded inbound call sites, of which 15 are not listed here.

| site | calling row |
| --- | --- |
| `0xa000f` | `FUN_00e7fff1` |
| `0x107cab` | `unnamed row` |
| `0x108296` | `FUN_00ee81c8` |
| `0x108337` | `FUN_00ee81c8` |
| `0x10bc23` | `FUN_00eebba2` |
| `0x10c7de` | `FUN_00eec73f` |
| `0x10c873` | `FUN_00eec73f` |
| `0x10fdfa` | `FUN_00eef842` |
| `0x10fe25` | `FUN_00eef842` |
| `0x11bfbc` | `unnamed row` |
| `0x11c139` | `unnamed row` |
| `0x11c4ec` | `FUN_00efc4d1` |
| `0x11c571` | `FUN_00efc556` |
| `0x11c64a` | `FUN_00efc633` |

## Acceptance

The per-RVA result in [T-125 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t125.json) binds this page, the capture, the exact body and an independent instruction-level review. `python tools/check_t125.py` reproduces the byte, decode and call checks; a structural PASS is not a semantic acceptance. All eleven pages share one boundary gate.

## Limits and unknowns

The measured surface is the guard, the handle check and the tag test; the tails this body transfers to (`0x333ab6`, `0x333aca`, `0x333a64`, `0x333e9c`, `0x1113a8d`, `0x1113e9c`) are recorded as transfers and their bodies are not contracted here. The type-tag meanings at `+0x1c`, the field layout of the resolved object (`+0xc`, `+0x14`, `+0x44`) and the registry's insertion, lookup and lifetime policy stay outside this page, exactly as the CORE-VARITEM contract limits reserve them. No runtime observation and no GPU candidate supports any claim above.
