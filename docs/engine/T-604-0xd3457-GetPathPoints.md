# GetPathPoints (0xd3457)

- Ticket: T-604
- RVA: `0xd3457` / VA: `0xeb3457`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 85 bytes, decoded 85 bytes, 40 instructions
- Body SHA256: `2257f1ca28038dedad88a1120a6735cedbed85b2edd65869c17303a0571fec4d`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-604-0xd3457.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd3457.txt`

<!-- procedure-contracts: 0xd3457 -->

## Observed static contract
- Direct callees observed: 0xa0d22 (FUN_00e80d22)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_conditional": 5, "jumps_direct": 1, "returns": 2}`
- Mnemonic profile: mov:14, pop:4, push:3, test:3, xor:3, ret:2, je:2, cmp:2, jb:2, call:1, jne:1, and:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0xe80d22, 0xeb3471, 0xeb34a5, 0xeb34a5, 0xeb34a0, 0xeb3487, 0xeb34a9

## Supported behavioral claims
A 40-instruction body over 85 retained bytes with 0 observed direct callers. Mnemonic profile: mov:14, pop:4, push:3, test:3, xor:3, ret:2, je:2, cmp:2, jb:2, call:1, jne:1, and:1. Branch census: {"calls_direct": 1, "jumps_conditional": 5, "jumps_direct": 1, "returns": 2}. Resolved callees (sample): 0xa0d22 (FUN_00e80d22). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd3457; no runtime behavior is claimed.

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
00eb3457 push ebp
00eb3458 mov ebp esp
00eb345a mov ecx dword ptr [ebp + 8]
00eb345d call 0xe80d22
00eb3462 mov edx eax
00eb3464 mov eax dword ptr [ebp + 0xc]
00eb3467 test edx edx
00eb3469 jne 0xeb3471
00eb346b and dword ptr [eax] edx
00eb346d xor al al
00eb346f pop ebp
00eb3470 ret
00eb3471 mov ecx dword ptr [edx + 8]
00eb3474 push edi
00eb3475 mov edi dword ptr [ebp + 0x10]
00eb3478 test edi edi
00eb347a je 0xeb34a5
00eb347c cmp dword ptr [eax] ecx
00eb347e jb 0xeb34a5
00eb3480 push esi
00eb3481 xor esi esi
00eb3483 test ecx ecx
00eb3485 je 0xeb34a0
00eb3487 mov eax dword ptr [edx + 0xc]
00eb348a mov eax dword ptr [eax + esi*8]
00eb348d mov dword ptr [edi + esi*8] eax
00eb3490 mov eax dword ptr [edx + 0xc]
00eb3493 mov eax dword ptr [eax + esi*8 + 4]
00eb3497 mov dword ptr [edi + esi*8 + 4] eax
00eb349b inc esi
00eb349c cmp esi ecx
00eb349e jb 0xeb3487
```

## Acceptance
The per-RVA result in [acceptance-t604.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t604.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-604` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
