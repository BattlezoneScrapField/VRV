# FUN_00dfcadd (0x1cadd)

- Ticket: T-335
- RVA: `0x1cadd` / VA: `0xdfcadd`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 104 bytes, decoded 104 bytes, 40 instructions
- Body SHA256: `2751f338b2e5043c8ad5e625badb72c77183672141e5a6f1342354b7dd682e31`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-335-0x1cadd.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1cadd.txt`

<!-- procedure-contracts: 0x1cadd -->

## Observed static contract
- Direct callees observed: 0x1ca09 (FUN_00dfca09), 0x1c9aa (FUN_00dfc9aa)
- Direct callers observed (1 total): 0x14f2d4 (FUN_00f2f2ca)
- Branch census: `{"calls_direct": 2, "calls_indirect": 1, "jumps_conditional": 3, "jumps_direct": 3, "returns": 1}`
- Mnemonic profile: mov:13, push:7, pop:4, jmp:3, call:3, add:3, cmp:3, jne:3, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xdfcafa, 0xdfcaf0, 0xdfcb17, 0xdfca09, 0xdfcb08, 0xdfcb34, 0xdfc9aa, 0xdfcb27

## Supported behavioral claims
This body a 40-instruction body over 104 retained bytes with 1 observed direct callers. Mnemonic profile: mov:13, push:7, pop:4, jmp:3, call:3, add:3, cmp:3, jne:3. Branch census: {"calls_direct": 2, "calls_indirect": 1, "jumps_conditional": 3, "jumps_direct": 3, "returns": 1}. Resolved callees (sample): 0x1ca09 (FUN_00dfca09), 0x1c9aa (FUN_00dfc9aa). Direct callers (sample): 0x14f2d4 (FUN_00f2f2ca). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1cadd; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 40 instructions)
```asm
00dfcadd push ebp
00dfcade mov ebp esp
00dfcae0 push esi
00dfcae1 push edi
00dfcae2 mov edi dword ptr [0x126d8bc]
00dfcae8 mov byte ptr [edi + 0x24] 1
00dfcaec mov esi dword ptr [edi]
00dfcaee jmp 0xdfcafa
00dfcaf0 push dword ptr [ebp + 8]
00dfcaf3 call dword ptr [esi + 4]
00dfcaf6 pop ecx
00dfcaf7 add esi 8
00dfcafa cmp esi dword ptr [edi + 4]
00dfcafd jne 0xdfcaf0
00dfcaff mov byte ptr [edi + 0x24] 0
00dfcb03 mov esi dword ptr [edi + 0xc]
00dfcb06 jmp 0xdfcb17
00dfcb08 push dword ptr [esi]
00dfcb0a mov ecx edi
00dfcb0c push dword ptr [esi + 4]
00dfcb0f call 0xdfca09
00dfcb14 add esi 8
00dfcb17 cmp esi dword ptr [edi + 0x10]
00dfcb1a jne 0xdfcb08
00dfcb1c mov eax dword ptr [edi + 0xc]
00dfcb1f mov dword ptr [edi + 0x10] eax
00dfcb22 mov esi dword ptr [edi + 0x18]
00dfcb25 jmp 0xdfcb34
00dfcb27 push dword ptr [esi + 4]
00dfcb2a mov ecx edi
00dfcb2c call 0xdfc9aa
00dfcb31 add esi 8
```

## Acceptance
The per-RVA result in [acceptance-t335.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t335.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-335` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
