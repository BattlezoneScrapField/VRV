# FUN_00e8a5bc (0xaa5bc)

- Ticket: T-328
- RVA: `0xaa5bc` / VA: `0xe8a5bc`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 146 bytes, decoded 146 bytes, 60 instructions
- Body SHA256: `4ae9675bc61871cc5584b0588425ffc11ec8303063a07de2b6b531dfeaa9a1af`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-328-0xaa5bc.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xaa5bc.txt`

<!-- procedure-contracts: 0xaa5bc -->

## Observed static contract
- Direct callees observed: 0xcf95 (FUN_00decf95), 0x72e4c (__security_check_cookie)
- Direct callers observed (3 total): 0xe5cee (FUN_00ec5cd4), 0xe5d21 (FUN_00ec5cd4), 0xe6b84 (FUN_00ec6af8)
- Branch census: `{"calls_direct": 2, "calls_indirect": 2, "jumps_conditional": 7, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:13, push:11, cmp:7, add:6, je:4, call:4, jne:3, pop:3, xor:2, lea:2, sub:2, jmp:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0x123c034, 0xe8a5fe, 0xe8a5e5, 0xe8a5da, 0xe8a5fe, 0x11335fc, 0xe8a63f, 0xe8a619

## Supported behavioral claims
This body a 60-instruction body over 146 retained bytes with 3 observed direct callers. Mnemonic profile: mov:13, push:11, cmp:7, add:6, je:4, call:4, jne:3, pop:3. Branch census: {"calls_direct": 2, "calls_indirect": 2, "jumps_conditional": 7, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xcf95 (FUN_00decf95), 0x72e4c (__security_check_cookie). Direct callers (sample): 0xe5cee (FUN_00ec5cd4), 0xe5d21 (FUN_00ec5cd4), 0xe6b84 (FUN_00ec6af8). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xaa5bc; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 60 instructions)
```asm
00e8a5bc push ebp
00e8a5bd mov ebp esp
00e8a5bf push ecx
00e8a5c0 mov eax dword ptr [0x123c034]
00e8a5c5 xor eax ebp
00e8a5c7 mov dword ptr [ebp - 4] eax
00e8a5ca push edi
00e8a5cb mov edi ecx
00e8a5cd mov eax dword ptr [edi + 4]
00e8a5d0 mov ecx dword ptr [edi + 8]
00e8a5d3 cmp eax ecx
00e8a5d5 je 0xe8a5fe
00e8a5d7 mov edx dword ptr [ebp + 8]
00e8a5da cmp dword ptr [eax] edx
00e8a5dc je 0xe8a5e5
00e8a5de add eax 8
00e8a5e1 cmp eax ecx
00e8a5e3 jne 0xe8a5da
00e8a5e5 cmp eax ecx
00e8a5e7 je 0xe8a5fe
00e8a5e9 lea edx [eax + 8]
00e8a5ec sub ecx edx
00e8a5ee push ecx
00e8a5ef push edx
00e8a5f0 push eax
00e8a5f1 call dword ptr [0x11335fc]
00e8a5f7 add esp 0xc
00e8a5fa add dword ptr [edi + 8] -8
00e8a5fe mov eax dword ptr [edi + 4]
00e8a601 cmp eax dword ptr [edi + 8]
00e8a604 jne 0xe8a63f
00e8a606 push ebx
```

## Acceptance
The per-RVA result in [acceptance-t328.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t328.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-328` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
