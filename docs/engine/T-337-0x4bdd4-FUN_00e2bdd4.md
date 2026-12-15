# FUN_00e2bdd4 (0x4bdd4)

- Ticket: T-337
- RVA: `0x4bdd4` / VA: `0xe2bdd4`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 187 bytes, decoded 187 bytes, 72 instructions
- Body SHA256: `9fdd3518c3f404251acb7067ef1a2a1955f6a24f1ebfeb141306220ec6e15ee6`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0x4bdd4.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x4bdd4.txt`

<!-- procedure-contracts: 0x4bdd4 -->

## Observed static contract
- Direct callees observed: 0x4c448 (FUN_00e2c448)
- Direct callers observed (1 total): 0x2ad067 (FUN_0108d041)
- Branch census: `{"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 5, "jumps_direct": 3, "returns": 1}`
- Mnemonic profile: mov:38, push:10, test:3, jmp:3, pop:3, jne:2, dec:2, call:2, je:2, cmp:1, jle:1, sub:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xe2be47, 0xe2be41, 0xe2be23, 0xe2be41, 0xe2be8b, 0x11cbdb8, 0x1245d90, 0xe2be89

## Supported behavioral claims
This body a 72-instruction body over 187 retained bytes with 1 observed direct callers. Mnemonic profile: mov:38, push:10, test:3, jmp:3, pop:3, jne:2, dec:2, call:2. Branch census: {"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 5, "jumps_direct": 3, "returns": 1}. Resolved callees (sample): 0x4c448 (FUN_00e2c448). Direct callers (sample): 0x2ad067 (FUN_0108d041). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x4bdd4; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 72 instructions)
```asm
00e2bdd4 push esi
00e2bdd5 mov esi ecx
00e2bdd7 cmp dword ptr [esi + 8] 0
00e2bddb jle 0xe2be47
00e2bddd push ebx
00e2bdde push edi
00e2bddf mov edi dword ptr [esi]
00e2bde1 mov edx dword ptr [edi + 4]
00e2bde4 mov eax dword ptr [edi]
00e2bde6 sub edx 1
00e2bde9 mov dword ptr [edi + 4] edx
00e2bdec mov ebx dword ptr [eax + edx*4]
00e2bdef jne 0xe2be41
00e2bdf1 dec dword ptr [esi + 8]
00e2bdf4 mov eax dword ptr [edi + 0xc]
00e2bdf7 mov dword ptr [esi] eax
00e2bdf9 mov ecx dword ptr [edi + 0xc]
00e2bdfc mov eax dword ptr [edi + 0x10]
00e2bdff mov dword ptr [ecx + 0x10] eax
00e2be02 mov ecx dword ptr [edi + 0x10]
00e2be05 mov eax dword ptr [edi + 0xc]
00e2be08 mov dword ptr [ecx + 0xc] eax
00e2be0b mov ecx dword ptr [esi + 0xc]
00e2be0e lea eax [ecx + 1]
00e2be11 mov dword ptr [esi + 0xc] eax
00e2be14 test ecx ecx
00e2be16 jne 0xe2be23
00e2be18 mov dword ptr [esi + 4] edi
00e2be1b mov dword ptr [edi + 0xc] edi
00e2be1e mov dword ptr [edi + 0x10] edi
00e2be21 jmp 0xe2be41
00e2be23 mov eax dword ptr [esi + 4]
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
