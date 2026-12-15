# FUN_00e1ed4b (0x3ed4b)

- Ticket: T-317
- RVA: `0x3ed4b` / VA: `0xe1ed4b`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 207 bytes, decoded 207 bytes, 81 instructions
- Body SHA256: `e3caa8c29196540a1758c1dca0135f06bc4af6a5250b4596e8b5f1c73cf015ee`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-317-0x3ed4b.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x3ed4b.txt`

<!-- procedure-contracts: 0x3ed4b -->

## Observed static contract
- Direct callees observed: 0x72e4c (__security_check_cookie)
- Direct callers observed (3 total): 0x3e475 (FUN_00e1e375), 0x3e79c (FUN_00e1e71c), 0x3e852 (FUN_00e1e71c)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 6, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:40, push:5, and:5, pop:5, xor:4, test:4, jne:3, je:3, jmp:2, cmp:2, dec:2, inc:2
- SSE/FPU mnemonics: none
- Stack memory operands: 24
- Image immediates referenced: 0x123c034, 0xe1ed73, 0xe1ed75, 0xe1ed92, 0xe1ed94, 0xe1edeb, 0xe1eda7, 0xe1ee03

## Supported behavioral claims
This body a 81-instruction body over 207 retained bytes with 3 observed direct callers. Mnemonic profile: mov:40, push:5, and:5, pop:5, xor:4, test:4, jne:3, je:3. Branch census: {"calls_direct": 1, "jumps_conditional": 6, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0x72e4c (__security_check_cookie). Direct callers (sample): 0x3e475 (FUN_00e1e375), 0x3e79c (FUN_00e1e71c), 0x3e852 (FUN_00e1e71c). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x3ed4b; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 81 instructions)
```asm
00e1ed4b push ebp
00e1ed4c mov ebp esp
00e1ed4e and esp 0xfffffff8
00e1ed51 sub esp 0x2c
00e1ed54 mov eax dword ptr [0x123c034]
00e1ed59 xor eax esp
00e1ed5b mov dword ptr [esp + 0x28] eax
00e1ed5f mov eax dword ptr [ebp + 8]
00e1ed62 push ebx
00e1ed63 mov ebx ecx
00e1ed65 mov dword ptr [esp + 0x1c] ebx
00e1ed69 push esi
00e1ed6a push edi
00e1ed6b test eax eax
00e1ed6d jne 0xe1ed73
00e1ed6f xor ecx ecx
00e1ed71 jmp 0xe1ed75
00e1ed73 mov ecx dword ptr [eax]
00e1ed75 mov eax dword ptr [ebp + 0x1c]
00e1ed78 mov esi dword ptr [ebp + 0x10]
00e1ed7b mov dword ptr [esp + 0x18] eax
00e1ed7f mov eax dword ptr [ebp + 0x20]
00e1ed82 mov dword ptr [esp + 0x1c] ecx
00e1ed86 mov dword ptr [esp + 0x14] esi
00e1ed8a test eax eax
00e1ed8c jne 0xe1ed92
00e1ed8e xor edi edi
00e1ed90 jmp 0xe1ed94
00e1ed92 mov edi dword ptr [eax]
00e1ed94 mov edx dword ptr [ebp + 0x28]
00e1ed97 mov dword ptr [esp + 0x20] edi
00e1ed9b mov dword ptr [esp + 0x10] edx
```

## Acceptance
The per-RVA result in [acceptance-t317.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t317.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-317` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
