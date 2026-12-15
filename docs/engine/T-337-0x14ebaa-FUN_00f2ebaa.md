# FUN_00f2ebaa (0x14ebaa)

- Ticket: T-337
- RVA: `0x14ebaa` / VA: `0xf2ebaa`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 107 bytes, decoded 107 bytes, 26 instructions
- Body SHA256: `7f07122b809167dc82d0c83ca9601bce819d8aefb70a40a8ae6e7fdf3cbfb029`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0x14ebaa.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x14ebaa.txt`

<!-- procedure-contracts: 0x14ebaa -->

## Observed static contract
- Direct callees observed: 0x174754 (FUN_00f54754), 0x32dd81 (FUN_0110dd81), 0x2b9c50 (FUN_01099c50)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: movups:8, push:4, mov:3, call:3, pop:3, test:1, je:1, and:1, or:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xf54754, 0x119ec18, 0x110dd81, 0x1099c50, 0xf2ec13

## Supported behavioral claims
This body a 26-instruction body over 107 retained bytes with 0 observed direct callers. Mnemonic profile: movups:8, push:4, mov:3, call:3, pop:3, test:1, je:1, and:1. Branch census: {"calls_direct": 3, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x174754 (FUN_00f54754), 0x32dd81 (FUN_0110dd81), 0x2b9c50 (FUN_01099c50). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x14ebaa; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 26 instructions)
```asm
00f2ebaa push esi
00f2ebab mov esi ecx
00f2ebad call 0xf54754
00f2ebb2 movups xmm0 xmmword ptr [esi + 0x50]
00f2ebb6 movups xmmword ptr [esi + 0x740] xmm0
00f2ebbd movups xmm0 xmmword ptr [esi + 0x60]
00f2ebc1 movups xmmword ptr [esi + 0x750] xmm0
00f2ebc8 movups xmm0 xmmword ptr [esi + 0x70]
00f2ebcc movups xmmword ptr [esi + 0x760] xmm0
00f2ebd3 movups xmm0 xmmword ptr [esi + 0x80]
00f2ebda push 0
00f2ebdc push 0x119ec18
00f2ebe1 movups xmmword ptr [esi + 0x770] xmm0
00f2ebe8 call 0x110dd81
00f2ebed pop ecx
00f2ebee pop ecx
00f2ebef push eax
00f2ebf0 mov ecx esi
00f2ebf2 call 0x1099c50
00f2ebf7 test al al
00f2ebf9 je 0xf2ec13
00f2ebfb and dword ptr [esi + 0x258] 0
00f2ec02 or dword ptr [esi + 0x24c] 1
00f2ec09 mov dword ptr [esi + 0x27c] 0x3f800000
00f2ec13 pop esi
00f2ec14 ret
```

## Acceptance
The per-RVA result in [acceptance-t337.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t337.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-337` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
