# FUN_00ed6abf (0xf6abf)

- Ticket: T-658
- RVA: `0xf6abf` / VA: `0xed6abf`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 70 bytes, decoded 70 bytes, 22 instructions
- Body SHA256: `38bfbfcf5c0a53c3b6f175570d586153b4293a5f4eaae32761a7262bf4ae59b8`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-658-0xf6abf.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xf6abf.txt`

<!-- procedure-contracts: 0xf6abf -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (1 total): 0x23a9d0 (FUN_0101a7d8)
- Branch census: `{"jumps_conditional": 6, "returns": 2}`
- Mnemonic profile: movss:6, comiss:6, ja:6, ret:2, mov:1, xor:1
- SSE/FPU mnemonics: comiss, movss
- Stack memory operands: 0
- Image immediates referenced: 0xed6b02, 0xed6b02, 0xed6b02, 0xed6b02, 0xed6b02, 0xed6b02

## Supported behavioral claims
A 22-instruction body over 70 retained bytes with 1 observed direct caller. Mnemonic profile: movss:6, comiss:6, ja:6, ret:2, mov:1, xor:1. Branch census: {"jumps_conditional": 6, "returns": 2}. Resolved callees (sample): none. Direct callers (sample): 0x23a9d0 (FUN_0101a7d8). SSE/FPU mnemonics: comiss, movss. These are static observations from the retained linear decode of 0xf6abf; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 22 instructions)
```asm
00ed6abf movss xmm0 dword ptr [ecx]
00ed6ac3 comiss xmm0 dword ptr [edx + 0xc]
00ed6ac7 ja 0xed6b02
00ed6ac9 movss xmm0 dword ptr [edx]
00ed6acd comiss xmm0 dword ptr [ecx + 0xc]
00ed6ad1 ja 0xed6b02
00ed6ad3 movss xmm0 dword ptr [ecx + 8]
00ed6ad8 comiss xmm0 dword ptr [edx + 0x14]
00ed6adc ja 0xed6b02
00ed6ade movss xmm0 dword ptr [edx + 8]
00ed6ae3 comiss xmm0 dword ptr [ecx + 0x14]
00ed6ae7 ja 0xed6b02
00ed6ae9 movss xmm0 dword ptr [ecx + 4]
00ed6aee comiss xmm0 dword ptr [edx + 0x10]
00ed6af2 ja 0xed6b02
00ed6af4 movss xmm0 dword ptr [edx + 4]
00ed6af9 comiss xmm0 dword ptr [ecx + 0x10]
00ed6afd ja 0xed6b02
00ed6aff mov al 1
00ed6b01 ret
00ed6b02 xor al al
00ed6b04 ret
```

## Acceptance
The per-RVA result in [acceptance-t658.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t658.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-658` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
