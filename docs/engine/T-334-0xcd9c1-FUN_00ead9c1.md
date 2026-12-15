# FUN_00ead9c1 (0xcd9c1)

- Ticket: T-334
- RVA: `0xcd9c1` / VA: `0xead9c1`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 376 bytes, decoded 376 bytes, 96 instructions
- Body SHA256: `95b02c89593161395057856dc7ee2fa7a88ab4be20d5f8613f2816f345b195bb`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-334-0xcd9c1.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xcd9c1.txt`

<!-- procedure-contracts: 0xcd9c1 -->

## Observed static contract
- Direct callees observed: 0x179554 (FUN_00f59554), 0x1568dc (FUN_00f368dc), 0x141cfc (FUN_00f21cfc), 0xabb1 (FUN_00deabb1), 0xabb1 (FUN_00deabb1), 0xabb1 (FUN_00deabb1), 0xe5634 (FUN_00ec5634)
- Direct callers observed (1 total): 0xcdc89 (FUN_00eadb39)
- Branch census: `{"calls_direct": 7, "calls_indirect": 1, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:17, mulss:14, movss:12, push:10, call:8, movaps:8, subss:5, addss:3, lea:3, sub:2, add:2, cmp:2
- SSE/FPU mnemonics: addss, cvttss2si, movss, mulss, subss
- Stack memory operands: 14
- Image immediates referenced: 0x11fd520, 0x11fd1d4, 0xeada2b, 0xf59554, 0xeadb33, 0xf368dc, 0xeada45, 0xf21cfc

## Supported behavioral claims
This body a 96-instruction body over 376 retained bytes with 1 observed direct callers. Mnemonic profile: mov:17, mulss:14, movss:12, push:10, call:8, movaps:8, subss:5, addss:3. Branch census: {"calls_direct": 7, "calls_indirect": 1, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x179554 (FUN_00f59554), 0x1568dc (FUN_00f368dc), 0x141cfc (FUN_00f21cfc), 0xabb1 (FUN_00deabb1), 0xabb1 (FUN_00deabb1), 0xabb1 (FUN_00deabb1). Direct callers (sample): 0xcdc89 (FUN_00eadb39). SSE/FPU mnemonics: addss, cvttss2si, movss, mulss, subss. These are static observations from the retained linear decode of 0xcd9c1; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 96 instructions)
```asm
00ead9c1 push ebp
00ead9c2 mov ebp esp
00ead9c4 mov edx dword ptr [0x12a8e18]
00ead9ca sub esp 0x1c
00ead9cd movss xmm0 dword ptr [edx + 0xc8]
00ead9d5 mulss xmm0 dword ptr [0x11fd520]
00ead9dd push esi
00ead9de push edi
00ead9df mov edi ecx
00ead9e1 addss xmm0 dword ptr [0x11fd1d4]
00ead9e9 mov esi dword ptr [edi + 0xb4]
00ead9ef mov ecx dword ptr [edi + 0x14]
00ead9f2 cvttss2si eax xmm0
00ead9f6 add eax dword ptr [edi + 0x178]
00ead9fc cmp eax dword ptr [edx + 0x60]
00ead9ff jge 0xeada2b
00eada01 mov eax dword ptr [esi + 0x478]
00eada07 push dword ptr [eax + 0x664]
00eada0d call 0xf59554
00eada12 mov eax dword ptr [esi]
00eada14 mov ecx esi
00eada16 call dword ptr [eax + 0x8c]
00eada1c mov dword ptr [edi + 0x12c] 0x13
00eada26 jmp 0xeadb33
00eada2b push esi
00eada2c call 0xf368dc
00eada31 mov ecx dword ptr [edi + 0x14]
00eada34 cmp dword ptr [ecx + 0x590] 0
00eada3b jne 0xeada45
00eada3d call 0xf21cfc
00eada42 mov ecx dword ptr [edi + 0x14]
00eada45 call 0xdeabb1
```

## Acceptance
The per-RVA result in [acceptance-t334.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t334.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-334` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
