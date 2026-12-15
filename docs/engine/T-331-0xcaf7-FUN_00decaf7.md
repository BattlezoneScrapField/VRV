# FUN_00decaf7 (0xcaf7)

- Ticket: T-331
- RVA: `0xcaf7` / VA: `0xdecaf7`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 121 bytes, decoded 121 bytes, 55 instructions
- Body SHA256: `b2f08dc5466d07af6a7baa92dcd6392f6d900739b41ec988548c40831f4a0d59`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-331-0xcaf7.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xcaf7.txt`

<!-- procedure-contracts: 0xcaf7 -->

## Observed static contract
- Direct callees observed: 0x72e9b (FUN_00e52e9b), 0x72e9b (FUN_00e52e9b), 0x72e8d (FUN_00e52e8d)
- Direct callers observed (6 total): 0xa6a91 (FUN_00e869d2), 0xa6ad8 (FUN_00e869d2), 0xa6b85 (FUN_00e869d2), 0xc555c (unnamed), 0xc55a3 (unnamed), 0xc5650 (unnamed)
- Branch census: `{"calls_direct": 3, "jumps_conditional": 4, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:15, push:9, pop:9, cmp:3, call:3, jb:2, xor:2, test:1, jne:1, jmp:1, add:1, mul:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0xdecb65, 0xdecb1f, 0xe52e9b, 0xdecb65, 0xe52e9b, 0xdecb51, 0xdecb43, 0xe52e8d

## Supported behavioral claims
This body a 55-instruction body over 121 retained bytes with 6 observed direct callers. Mnemonic profile: mov:15, push:9, pop:9, cmp:3, call:3, jb:2, xor:2, test:1. Branch census: {"calls_direct": 3, "jumps_conditional": 4, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x72e9b (FUN_00e52e9b), 0x72e9b (FUN_00e52e9b), 0x72e8d (FUN_00e52e8d). Direct callers (sample): 0xa6a91 (FUN_00e869d2), 0xa6ad8 (FUN_00e869d2), 0xa6b85 (FUN_00e869d2), 0xc555c (unnamed), 0xc55a3 (unnamed), 0xc5650 (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xcaf7; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 55 instructions)
```asm
00decaf7 push ebp
00decaf8 mov ebp esp
00decafa push esi
00decafb mov esi ecx
00decafd push edi
00decafe mov edi dword ptr [ebp + 8]
00decb01 mov eax dword ptr [esi + 4]
00decb04 cmp edi eax
00decb06 jb 0xdecb65
00decb08 test eax eax
00decb0a jne 0xdecb1f
00decb0c push 0x40
00decb0e call 0xe52e9b
00decb13 pop ecx
00decb14 mov dword ptr [esi] eax
00decb16 mov dword ptr [esi + 4] 0x10
00decb1d jmp 0xdecb65
00decb1f push ebx
00decb20 add eax eax
00decb22 xor ecx ecx
00decb24 push 4
00decb26 pop edx
00decb27 mov dword ptr [ebp + 8] eax
00decb2a mul edx
00decb2c seto cl
00decb2f neg ecx
00decb31 or ecx eax
00decb33 push ecx
00decb34 call 0xe52e9b
00decb39 xor edx edx
00decb3b mov ebx eax
00decb3d pop ecx
```

## Acceptance
The per-RVA result in [acceptance-t331.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t331.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-331` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
