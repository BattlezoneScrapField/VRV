# FUN_00ebb5f9 (0xdb5f9)

- Ticket: T-336
- RVA: `0xdb5f9` / VA: `0xebb5f9`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 139 bytes, decoded 139 bytes, 55 instructions
- Body SHA256: `5dfb903a435e6b86f4df4ad78aa80064d4246647910fe8aa524dd8bae6399d4d`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0xdb5f9.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xdb5f9.txt`

<!-- procedure-contracts: 0xdb5f9 -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d), 0xdb0b4 (FUN_00ebb0b4), 0xdb047 (FUN_00ebb047)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "calls_indirect": 1, "jumps_conditional": 9, "jumps_direct": 4, "returns": 1}`
- Mnemonic profile: mov:19, je:8, test:7, call:4, jmp:4, push:3, xor:3, cmp:2, pop:2, jne:1, and:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xebb67f, 0xebb627, 0xdeb37d, 0xebb62e, 0xebb62e, 0xebb62e, 0xebb0b4, 0xebb642

## Supported behavioral claims
This body a 55-instruction body over 139 retained bytes with 0 observed direct callers. Mnemonic profile: mov:19, je:8, test:7, call:4, jmp:4, push:3, xor:3, cmp:2. Branch census: {"calls_direct": 3, "calls_indirect": 1, "jumps_conditional": 9, "jumps_direct": 4, "returns": 1}. Resolved callees (sample): 0xb37d (FUN_00deb37d), 0xdb0b4 (FUN_00ebb0b4), 0xdb047 (FUN_00ebb047). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xdb5f9; no runtime behavior is claimed.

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
00ebb5f9 push esi
00ebb5fa mov esi ecx
00ebb5fc push edi
00ebb5fd cmp dword ptr [esi + 0x1c] 0
00ebb601 je 0xebb67f
00ebb603 cmp dword ptr [esi + 0x28] 0
00ebb607 je 0xebb627
00ebb609 mov ecx dword ptr [esi + 0x3c]
00ebb60c call 0xdeb37d
00ebb611 mov ecx dword ptr [esi + 0x38]
00ebb614 mov edi eax
00ebb616 test ecx ecx
00ebb618 je 0xebb62e
00ebb61a mov edx dword ptr [ecx]
00ebb61c call dword ptr [edx + 0x18]
00ebb61f test al al
00ebb621 je 0xebb62e
00ebb623 xor edi edi
00ebb625 jmp 0xebb62e
00ebb627 call 0xebb0b4
00ebb62c mov edi eax
00ebb62e test edi edi
00ebb630 je 0xebb642
00ebb632 push edi
00ebb633 mov ecx esi
00ebb635 call 0xebb047
00ebb63a test al al
00ebb63c je 0xebb642
00ebb63e mov al 1
00ebb640 jmp 0xebb644
00ebb642 xor al al
00ebb644 mov ecx dword ptr [esi + 0x28]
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
