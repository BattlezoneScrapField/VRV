# GetPosition2 (0xd6634)

- Ticket: T-605
- RVA: `0xd6634` / VA: `0xeb6634`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 170 bytes, decoded 170 bytes, 46 instructions
- Body SHA256: `24933853c1966b38d8b6f1c62b9c3bbd4416f773ad7d142247b5fd6030c30705`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xd6634.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd6634.txt`

<!-- procedure-contracts: 0xd6634 -->

## Observed static contract
- Direct callees observed: 0x156c88 (FUN_00f36c88), 0x72e4c (__security_check_cookie)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: movaps:11, mov:8, push:4, and:4, movups:4, pop:4, xor:2, call:2, sub:1, test:1, jne:1, jmp:1
- SSE/FPU mnemonics: none
- Stack memory operands: 16
- Image immediates referenced: 0x123c034, 0xf36c88, 0xeb669d, 0x1257260, 0x1257270, 0x1257280, 0x1257290, 0xeb66bf

## Supported behavioral claims
A 46-instruction body over 170 retained bytes with 0 observed direct callers. Mnemonic profile: movaps:11, mov:8, push:4, and:4, movups:4, pop:4, xor:2, call:2, sub:1, test:1, jne:1, jmp:1. Branch census: {"calls_direct": 2, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x156c88 (FUN_00f36c88), 0x72e4c (__security_check_cookie). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd6634; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 46 instructions)
```asm
00eb6634 push ebp
00eb6635 mov ebp esp
00eb6637 and esp 0xfffffff0
00eb663a sub esp 0x58
00eb663d mov eax dword ptr [0x123c034]
00eb6642 xor eax esp
00eb6644 mov dword ptr [esp + 0x54] eax
00eb6648 mov ecx dword ptr [ebp + 8]
00eb664b and dword ptr [esp + 0x14] 0
00eb6650 and dword ptr [esp + 0x24] 0
00eb6655 and dword ptr [esp + 0x34] 0
00eb665a push esi
00eb665b push edi
00eb665c mov edi dword ptr [ebp + 0xc]
00eb665f mov dword ptr [esp + 0x4c] 0x3f800000
00eb6667 call 0xf36c88
00eb666c test eax eax
00eb666e jne 0xeb669d
00eb6670 movaps xmm0 xmmword ptr [0x1257260]
00eb6677 movaps xmmword ptr [esp + 0x10] xmm0
00eb667c movaps xmm0 xmmword ptr [0x1257270]
00eb6683 movaps xmmword ptr [esp + 0x20] xmm0
00eb6688 movaps xmm0 xmmword ptr [0x1257280]
00eb668f movaps xmmword ptr [esp + 0x30] xmm0
00eb6694 movaps xmm0 xmmword ptr [0x1257290]
00eb669b jmp 0xeb66bf
00eb669d movups xmm0 xmmword ptr [eax + 0x50]
00eb66a1 movaps xmmword ptr [esp + 0x10] xmm0
00eb66a6 movups xmm0 xmmword ptr [eax + 0x60]
00eb66aa movaps xmmword ptr [esp + 0x20] xmm0
00eb66af movups xmm0 xmmword ptr [eax + 0x70]
00eb66b3 movaps xmmword ptr [esp + 0x30] xmm0
```

## Acceptance
The per-RVA result in [acceptance-t605.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t605.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-605` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
