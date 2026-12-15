# FUN_00e2ae5f (0x4ae5f)

- Ticket: T-333
- RVA: `0x4ae5f` / VA: `0xe2ae5f`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 94 bytes, decoded 94 bytes, 44 instructions
- Body SHA256: `72d75865bce3844531f24639b3685076c07230ebf1d2ebd131de7e35a52540b9`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0x4ae5f.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x4ae5f.txt`

<!-- procedure-contracts: 0x4ae5f -->

## Observed static contract
- Direct callees observed: 0x4c4e4 (FUN_00e2c4e4), 0x72ea4 (free)
- Direct callers observed (2 total): 0x2ad8d7 (FUN_0108d83f), 0x2ae511 (FUN_0108e2b6)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 6, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:12, push:5, pop:5, cmp:4, test:3, jmp:2, jb:2, call:2, cmove:1, add:1, jae:1, xor:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xe2ae73, 0xe2ae71, 0xe2aeb9, 0xe2ae8c, 0xe2ae93, 0xe2c4e4, 0xe2aeb5, 0xe2aeae

## Supported behavioral claims
This body a 44-instruction body over 94 retained bytes with 2 observed direct callers. Mnemonic profile: mov:12, push:5, pop:5, cmp:4, test:3, jmp:2, jb:2, call:2. Branch census: {"calls_direct": 2, "jumps_conditional": 6, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0x4c4e4 (FUN_00e2c4e4), 0x72ea4 (free). Direct callers (sample): 0x2ad8d7 (FUN_0108d83f), 0x2ae511 (FUN_0108e2b6). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x4ae5f; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 44 instructions)
```asm
00e2ae5f push esi
00e2ae60 mov esi ecx
00e2ae62 push 0x10
00e2ae64 pop edx
00e2ae65 mov eax dword ptr [esi + 8]
00e2ae68 test eax eax
00e2ae6a mov ecx eax
00e2ae6c cmove ecx edx
00e2ae6f jmp 0xe2ae73
00e2ae71 add ecx ecx
00e2ae73 cmp ecx dword ptr [esp + 8]
00e2ae77 jb 0xe2ae71
00e2ae79 cmp eax ecx
00e2ae7b jae 0xe2aeb9
00e2ae7d push ebx
00e2ae7e push edi
00e2ae7f xor edi edi
00e2ae81 mov dword ptr [esi + 8] ecx
00e2ae84 test ecx ecx
00e2ae86 jne 0xe2ae8c
00e2ae88 mov ebx edi
00e2ae8a jmp 0xe2ae93
00e2ae8c call 0xe2c4e4
00e2ae91 mov ebx eax
00e2ae93 mov ecx dword ptr [esi]
00e2ae95 test ecx ecx
00e2ae97 je 0xe2aeb5
00e2ae99 cmp dword ptr [esi + 4] edi
00e2ae9c jbe 0xe2aeae
00e2ae9e mov eax dword ptr [esi]
00e2aea0 mov eax dword ptr [eax + edi*4]
00e2aea3 mov dword ptr [ebx + edi*4] eax
```

## Acceptance
The per-RVA result in [acceptance-t333.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t333.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-333` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
