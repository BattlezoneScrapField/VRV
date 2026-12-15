# FUN_00fd16ab (0x1f16ab)

- Ticket: T-497
- RVA: `0x1f16ab` / VA: `0xfd16ab`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 73 bytes, decoded 73 bytes, 29 instructions
- Body SHA256: `9591a37b744783c8347a50d131255223a5ac060d7b7e660f3cd10655048d4d9a`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-497-0x1f16ab.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1f16ab.txt`

<!-- procedure-contracts: 0x1f16ab -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (12 total): 0xb6f0f (FUN_00e96e91), 0xb9ff2 (FUN_00e99ddd), 0xbc6d5 (FUN_00e9c65a), 0xd2c45 (GetTeamRelationship), 0x139b6e (FUN_00f19959), 0x152e6c (FUN_00f32e20), 0x152ed4 (FUN_00f32e20), 0x152f26 (FUN_00f32e20)
- Branch census: `{"jumps_conditional": 3, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:6, and:3, xor:3, test:2, je:2, inc:2, jmp:2, push:1, cmp:1, jne:1, shl:1, neg:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xfd16ee, 0xfd16ee, 0xfd16dd, 0xfd16f0, 0xfd16f0

## Supported behavioral claims
A 29-instruction body over 73 retained bytes with 12 observed direct callers. Mnemonic profile: mov:6, and:3, xor:3, test:2, je:2, inc:2, jmp:2, push:1, cmp:1, jne:1, shl:1, neg:1. Branch census: {"jumps_conditional": 3, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0xb6f0f (FUN_00e96e91), 0xb9ff2 (FUN_00e99ddd), 0xbc6d5 (FUN_00e9c65a), 0xd2c45 (GetTeamRelationship), 0x139b6e (FUN_00f19959), 0x152e6c (FUN_00f32e20). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1f16ab; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 29 instructions)
```asm
00fd16ab push ebp
00fd16ac mov ebp esp
00fd16ae mov eax ecx
00fd16b0 mov ecx dword ptr [ebp + 8]
00fd16b3 test ecx ecx
00fd16b5 je 0xfd16ee
00fd16b7 mov eax dword ptr [eax + 0x2e8]
00fd16bd mov ecx dword ptr [ecx + 0x2e8]
00fd16c3 and eax 0xf
00fd16c6 and ecx 0xf
00fd16c9 mov edx dword ptr [eax*4 + 0x126d940]
00fd16d0 test edx edx
00fd16d2 je 0xfd16ee
00fd16d4 cmp eax ecx
00fd16d6 jne 0xfd16dd
00fd16d8 xor eax eax
00fd16da inc eax
00fd16db jmp 0xfd16f0
00fd16dd xor eax eax
00fd16df inc eax
00fd16e0 shl eax cl
00fd16e2 and eax dword ptr [edx + 0x14]
00fd16e5 neg eax
00fd16e7 sbb eax eax
00fd16e9 add eax 3
00fd16ec jmp 0xfd16f0
00fd16ee xor eax eax
00fd16f0 pop ebp
00fd16f1 ret 4
```

## Acceptance
The per-RVA result in [acceptance-t497.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t497.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-497` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
