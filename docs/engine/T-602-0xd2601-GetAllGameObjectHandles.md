# GetAllGameObjectHandles (0xd2601)

- Ticket: T-602
- RVA: `0xd2601` / VA: `0xeb2601`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 93 bytes, decoded 93 bytes, 41 instructions
- Body SHA256: `abd292b664498f8ad8d4028fa758c1c3446bd6fc076828a1dc57ed7c3e521a9b`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-602-0xd2601.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd2601.txt`

<!-- procedure-contracts: 0xd2601 -->

## Observed static contract
- Direct callees observed: 0x7458d (memset)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_conditional": 3, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:15, push:8, pop:3, cmp:2, jmp:2, test:1, je:1, jb:1, shl:1, call:1, add:1, lea:1
- SSE/FPU mnemonics: none
- Stack memory operands: 4
- Image immediates referenced: 0xeb2652, 0xeb2652, 0xe5458d, 0xeb2646, 0xeb2638, 0xeb2654

## Supported behavioral claims
A 41-instruction body over 93 retained bytes with 0 observed direct callers. Mnemonic profile: mov:15, push:8, pop:3, cmp:2, jmp:2, test:1, je:1, jb:1, shl:1, call:1, add:1, lea:1. Branch census: {"calls_direct": 1, "jumps_conditional": 3, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0x7458d (memset). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd2601; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 41 instructions)
```asm
00eb2601 push ebp
00eb2602 mov ebp esp
00eb2604 push ecx
00eb2605 mov eax dword ptr [ebp + 8]
00eb2608 push ebx
00eb2609 push esi
00eb260a mov esi dword ptr [ebp + 0xc]
00eb260d mov dword ptr [ebp - 4] eax
00eb2610 push edi
00eb2611 mov edi dword ptr [0x126d8c4]
00eb2617 mov ebx dword ptr [edi + 0x10]
00eb261a test esi esi
00eb261c je 0xeb2652
00eb261e cmp dword ptr [eax] ebx
00eb2620 jb 0xeb2652
00eb2622 mov eax ebx
00eb2624 shl eax 2
00eb2627 push eax
00eb2628 push 0
00eb262a push esi
00eb262b call 0xe5458d
00eb2630 mov eax dword ptr [edi + 4]
00eb2633 add esp 0xc
00eb2636 jmp 0xeb2646
00eb2638 mov ecx dword ptr [ecx + 0x2e0]
00eb263e mov dword ptr [esi] ecx
00eb2640 lea esi [esi + 4]
00eb2643 mov eax dword ptr [eax + 4]
00eb2646 mov ecx dword ptr [eax + 0xc]
00eb2649 cmp ecx dword ptr [edi + 0xc]
00eb264c jne 0xeb2638
00eb264e mov al 1
```

## Acceptance
The per-RVA result in [acceptance-t602.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t602.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-602` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
