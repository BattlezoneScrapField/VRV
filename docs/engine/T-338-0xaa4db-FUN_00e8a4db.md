# FUN_00e8a4db (0xaa4db)

- Ticket: T-338
- RVA: `0xaa4db` / VA: `0xe8a4db`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 73 bytes, decoded 73 bytes, 24 instructions
- Body SHA256: `3f336d53849c88caac847f071f0ab1c5c37bf6db1a5b09947b4858ad5f77ec1f`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0xaa4db.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xaa4db.txt`

<!-- procedure-contracts: 0xaa4db -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (1 total): 0xaa44d (FUN_00e8a430)
- Branch census: `{"jumps_conditional": 3, "returns": 4}`
- Mnemonic profile: movss:4, comiss:4, ret:4, jbe:3, xor:3, movaps:1, inc:1, push:1, pop:1, setbe:1, add:1
- SSE/FPU mnemonics: comiss, movss
- Stack memory operands: 0
- Image immediates referenced: 0x11fd588, 0xe8a4ee, 0x11fd5d8, 0xe8a4ff, 0x11fd614, 0xe8a510, 0x11fd674

## Supported behavioral claims
This body a 24-instruction body over 73 retained bytes with 1 observed direct callers. Mnemonic profile: movss:4, comiss:4, ret:4, jbe:3, xor:3, movaps:1, inc:1, push:1. Branch census: {"jumps_conditional": 3, "returns": 4}. Resolved callees (sample): none. Direct callers (sample): 0xaa44d (FUN_00e8a430). SSE/FPU mnemonics: comiss, movss. These are static observations from the retained linear decode of 0xaa4db; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 24 instructions)
```asm
00e8a4db movss xmm1 dword ptr [0x11fd588]
00e8a4e3 movaps xmm2 xmm0
00e8a4e6 comiss xmm1 xmm2
00e8a4e9 jbe 0xe8a4ee
00e8a4eb xor eax eax
00e8a4ed ret
00e8a4ee movss xmm0 dword ptr [0x11fd5d8]
00e8a4f6 comiss xmm0 xmm2
00e8a4f9 jbe 0xe8a4ff
00e8a4fb xor eax eax
00e8a4fd inc eax
00e8a4fe ret
00e8a4ff movss xmm0 dword ptr [0x11fd614]
00e8a507 comiss xmm0 xmm2
00e8a50a jbe 0xe8a510
00e8a50c push 2
00e8a50e pop eax
00e8a50f ret
00e8a510 movss xmm0 dword ptr [0x11fd674]
00e8a518 xor eax eax
00e8a51a comiss xmm0 xmm2
00e8a51d setbe al
00e8a520 add eax 3
00e8a523 ret
```

## Acceptance
The per-RVA result in [acceptance-t338.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t338.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-338` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
