# SpawnBirds (0xac5cc)

- Ticket: T-336
- RVA: `0xac5cc` / VA: `0xe8c5cc`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 134 bytes, decoded 134 bytes, 39 instructions
- Body SHA256: `a2d99414c31464a0672da2627e89ecacd74102f75e6bfcaf19140bb5d45f0cd6`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0xac5cc.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xac5cc.txt`

<!-- procedure-contracts: 0xac5cc -->

## Observed static contract
- Direct callees observed: 0x156c88 (FUN_00f36c88), 0xabb1 (FUN_00deabb1), 0x156c88 (FUN_00f36c88), 0xabb1 (FUN_00deabb1), 0xac68a (FUN_00e8c68a)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 5, "jumps_conditional": 2, "returns": 1}`
- Mnemonic profile: movss:10, mov:8, push:5, call:5, test:2, je:2, lea:2, and:1, sub:1, add:1, pop:1, ret:1
- SSE/FPU mnemonics: movss
- Stack memory operands: 14
- Image immediates referenced: 0xf36c88, 0xe8c64e, 0xdeabb1, 0xf36c88, 0xe8c631, 0xdeabb1, 0xe8c68a

## Supported behavioral claims
This body a 39-instruction body over 134 retained bytes with 0 observed direct callers. Mnemonic profile: movss:10, mov:8, push:5, call:5, test:2, je:2, lea:2, and:1. Branch census: {"calls_direct": 5, "jumps_conditional": 2, "returns": 1}. Resolved callees (sample): 0x156c88 (FUN_00f36c88), 0xabb1 (FUN_00deabb1), 0x156c88 (FUN_00f36c88), 0xabb1 (FUN_00deabb1), 0xac68a (FUN_00e8c68a). Direct callers (sample): none observed. SSE/FPU mnemonics: movss. These are static observations from the retained linear decode of 0xac5cc; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 39 instructions)
```asm
00e8c5cc push ebp
00e8c5cd mov ebp esp
00e8c5cf and esp 0xfffffff8
00e8c5d2 mov ecx dword ptr [ebp + 0x18]
00e8c5d5 sub esp 0x10
00e8c5d8 call 0xf36c88
00e8c5dd test eax eax
00e8c5df je 0xe8c64e
00e8c5e1 mov ecx eax
00e8c5e3 call 0xdeabb1
00e8c5e8 mov ecx dword ptr [ebp + 0x1c]
00e8c5eb movss xmm1 dword ptr [eax + 0x30]
00e8c5f0 movss xmm0 dword ptr [eax + 0x38]
00e8c5f5 movss dword ptr [esp + 8] xmm1
00e8c5fb movss dword ptr [esp + 0xc] xmm0
00e8c601 movss dword ptr [esp] xmm1
00e8c606 movss dword ptr [esp + 4] xmm0
00e8c60c call 0xf36c88
00e8c611 test eax eax
00e8c613 je 0xe8c631
00e8c615 mov ecx eax
00e8c617 call 0xdeabb1
00e8c61c movss xmm0 dword ptr [eax + 0x30]
00e8c621 movss xmm1 dword ptr [eax + 0x38]
00e8c626 movss dword ptr [esp] xmm0
00e8c62b movss dword ptr [esp + 4] xmm1
00e8c631 mov edx dword ptr [ebp + 0xc]
00e8c634 lea eax [esp]
00e8c637 mov ecx dword ptr [ebp + 8]
00e8c63a push eax
00e8c63b lea eax [esp + 0xc]
00e8c63f push eax
```

## Acceptance
The per-RVA result in [acceptance-t336.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t336.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-336` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
