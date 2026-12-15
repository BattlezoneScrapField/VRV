# FUN_00edb8bf (0xfb8bf)

- Ticket: T-520
- RVA: `0xfb8bf` / VA: `0xedb8bf`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 57 bytes, decoded 57 bytes, 9 instructions
- Body SHA256: `fcc9a86c1dae0040dcedb0540277c951c2624682da85c030260176fdeb7daa97`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-520-0xfb8bf.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xfb8bf.txt`

<!-- procedure-contracts: 0xfb8bf -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (7 total): 0xfaf8f (FUN_00edae76), 0xfb1d8 (FUN_00edb11a), 0xfb3ad (FUN_00edb2ef), 0xfb4f2 (FUN_00edb434), 0xfb638 (FUN_00edb57a), 0x1b774b (FUN_00f97386), 0x1ba7ad (FUN_00f99e70)
- Branch census: `{"returns": 1}`
- Mnemonic profile: movups:4, movaps:4, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: none

## Supported behavioral claims
A 9-instruction body over 57 retained bytes with 7 observed direct callers. Mnemonic profile: movups:4, movaps:4, ret:1. Branch census: {"returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0xfaf8f (FUN_00edae76), 0xfb1d8 (FUN_00edb11a), 0xfb3ad (FUN_00edb2ef), 0xfb4f2 (FUN_00edb434), 0xfb638 (FUN_00edb57a), 0x1b774b (FUN_00f97386). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xfb8bf; no runtime behavior is claimed.

Every claim above is reproducible from the retained census and disassembly; no
quoted string, parameter name, runtime effect or allocation semantic is asserted
without the bytes being present. Shared helpers named by call edges have their
own semantics unclaimed here.

## Unknowns
- Exact argument types, structure layouts and return-value conventions are not
  established from these bytes alone.
- Absolute data references remain addresses; jump or pointer tables are not
  decoded into claimed messages.
- No runtime observation backs any statement in this page.

## Disassembly excerpt (first 32 of 9 instructions)
```asm
00edb8bf movups xmm0 xmmword ptr [ecx + 0x90]
00edb8c6 movaps xmmword ptr [0x14b8210] xmm0
00edb8cd movups xmm0 xmmword ptr [ecx + 0xa0]
00edb8d4 movaps xmmword ptr [0x14b8220] xmm0
00edb8db movups xmm0 xmmword ptr [ecx + 0xb0]
00edb8e2 movaps xmmword ptr [0x14b8230] xmm0
00edb8e9 movups xmm0 xmmword ptr [ecx + 0xc0]
00edb8f0 movaps xmmword ptr [0x14b8240] xmm0
00edb8f7 ret
```

## Acceptance
The per-RVA result in [acceptance-t520.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t520.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-520` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
