# FUN_00e22bff (0x42bff)

- Ticket: T-333
- RVA: `0x42bff` / VA: `0xe22bff`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 85 bytes, decoded 85 bytes, 44 instructions
- Body SHA256: `f776165d2608c47689a8e818568cc62bfe79340a9e9fe3a1a4edace626455ba1`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0x42bff.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x42bff.txt`

<!-- procedure-contracts: 0x42bff -->

## Observed static contract
- Direct callees observed: 0x46592 (FUN_00e26592), 0xb26e (FUN_00deb26e)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "jumps_conditional": 3, "returns": 1}`
- Mnemonic profile: mov:11, push:9, pop:7, je:2, cmp:2, call:2, test:1, lea:1, add:1, jne:1, sub:1, cdq:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xe22c50, 0xe22c2e, 0xe26592, 0xe22c1b, 0xdeb26e

## Supported behavioral claims
This body a 44-instruction body over 85 retained bytes with 0 observed direct callers. Mnemonic profile: mov:11, push:9, pop:7, je:2, cmp:2, call:2, test:1, lea:1. Branch census: {"calls_direct": 2, "jumps_conditional": 3, "returns": 1}. Resolved callees (sample): 0x46592 (FUN_00e26592), 0xb26e (FUN_00deb26e). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x42bff; no runtime behavior is claimed.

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
00e22bff push ebp
00e22c00 mov ebp esp
00e22c02 push ecx
00e22c03 push esi
00e22c04 push edi
00e22c05 mov edi ecx
00e22c07 mov dword ptr [ebp - 4] edi
00e22c0a mov esi dword ptr [edi]
00e22c0c test esi esi
00e22c0e je 0xe22c50
00e22c10 push ebx
00e22c11 mov ebx dword ptr [edi + 4]
00e22c14 cmp esi ebx
00e22c16 je 0xe22c2e
00e22c18 push 0x50
00e22c1a pop edi
00e22c1b lea ecx [esi + 0x44]
00e22c1e call 0xe26592
00e22c23 add esi edi
00e22c25 cmp esi ebx
00e22c27 jne 0xe22c1b
00e22c29 mov edi dword ptr [ebp - 4]
00e22c2c mov esi dword ptr [edi]
00e22c2e mov eax dword ptr [edi + 8]
00e22c31 sub eax esi
00e22c33 push 0x50
00e22c35 pop ecx
00e22c36 cdq
00e22c37 idiv ecx
00e22c39 imul eax eax 0x50
00e22c3c push eax
00e22c3d push esi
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
