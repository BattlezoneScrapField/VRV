# string setter that tolerates a null item at `0x333a08`

`FUN_01113a08`, RVA `0x333a08`, VA `0x1113a08`: 45 bytes, 18 instructions, all 45 bytes decoded. ECX supplies `this`, one stack argument, `ret 4`; returns its own `this` in EAX.

Binary: `public-2.0.185-live.exe`, capture SHA-256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`. Body SHA-256 `62e0c976f66ec09282c720104ce0f9e5ddbc992985f50d9caca134691a88993b`.

Evidence: [retained disassembly](../../../../_BZ_REA/evidence/deep/coverage/capture-disassembly-0x333a08.txt), [census and callers](../../../../_BZ_REA/evidence/deep/coverage/scout-t125-0x333a08.json), [T-125 support record](../../../../_BZ_REA/evidence/deep/coverage/support-t125.json), [string readings](../../../../_BZ_REA/evidence/deep/coverage/t125-string-readings.md).

<!-- procedure-contracts: 0x333a08 -->

## Observed contract

Every member begins by calling `FUN_0111333c` (0x33333c), a 45-byte body decoded in full as `add ecx, 4; call 0xdf6fb9; test al, al; je report; ret`, and then repeats that check locally on the handle at `this+4`. `FUN_00df6fb9` (VA 0xdf6fb9, RVA 0x16fb9, 26 bytes) loads `[ecx+4]`, tests it, compares the 32-bit value at `[eax]` against the 32-bit value at `[ecx]`, returns `al=1` on a match and zeroes both `[ecx]` and `[ecx+4]` on a mismatch, so a stale handle self-nulls instead of dereferencing. The guard's report veneer pushes `7`, the timestamps literal `0x118b598`, the line id `0x42`, the `e:\bigboat\bz2\source\core\utilsys\varsys.cpp` literal `0x11fc38c` and the message `Attempt to use an invalid VarPtr (not setup or target has been deleted)` at `0x11fc408`. The tail veneers used further down the family push instead the `varitem.cpp` timestamp `0x11fc730` and the `varitem.cpp` literal `0x11fc7a0`.

After the shared guard the body moves its stack argument into EDX and calls `FUN_011141a8` (0x3341a8), which returns immediately when the resolved object is null, otherwise requires the type tag at `+0x1c` to be 1 and forwards to `0x1113aca`, reaching the report veneer with line id `0x3c9` and the message `Expected '%s' to be a string var` on a mismatch. On return it moves its own `this` into EAX, so it reads as a fluent setter of a string-valued field that accepts a dead handle by doing nothing. The storing tail is cited as a transfer.

The final instructions of this body are `01113a30 pop esi 01113a31 pop ebp 01113a32 ret 4`; the full retained decode is cited above and reproduced by `python tools/_batch_scout.py t125 0x333a08`.

## Call evidence

Three direct call sites: `0x333a0e` to `FUN_0111333c`, `0x333a16` to `FUN_00df6fb9` and `0x333a29` to `FUN_011141a8`. One conditional branch, the guard's `jne` at `0x333a1d`.

78 decoded inbound call sites, of which 64 are not listed here.

| site | calling row |
| --- | --- |
| `0xa00f4` | `FUN_00e8008d` |
| `0xa07d2` | `FUN_00e8079d` |
| `0x107b5e` | `unnamed row` |
| `0x107b73` | `unnamed row` |
| `0x107b86` | `unnamed row` |
| `0x108357` | `FUN_00ee81c8` |
| `0x10837f` | `FUN_00ee81c8` |
| `0x10838a` | `FUN_00ee81c8` |
| `0x10b882` | `FUN_00eeb853` |
| `0x10b897` | `FUN_00eeb853` |
| `0x10b8aa` | `FUN_00eeb853` |
| `0x10c893` | `FUN_00eec73f` |
| `0x10c8b0` | `FUN_00eec73f` |
| `0x10c8bb` | `FUN_00eec73f` |

## Acceptance

The per-RVA result in [T-125 acceptance](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t125.json) binds this page, the capture, the exact body and an independent instruction-level review. `python tools/check_t125.py` reproduces the byte, decode and call checks; a structural PASS is not a semantic acceptance. All eleven pages share one boundary gate.

## Limits and unknowns

The measured surface is the guard, the handle check and the tag test; the tails this body transfers to (`0x333ab6`, `0x333aca`, `0x333a64`, `0x333e9c`, `0x1113a8d`, `0x1113e9c`) are recorded as transfers and their bodies are not contracted here. The type-tag meanings at `+0x1c`, the field layout of the resolved object (`+0xc`, `+0x14`, `+0x44`) and the registry's insertion, lookup and lifetime policy stay outside this page, exactly as the CORE-VARITEM contract limits reserve them. No runtime observation and no GPU candidate supports any claim above.
