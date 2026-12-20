# GetPosition (0xd66de)

- Ticket: T-605
- RVA: `0xd66de` / VA: `0xeb66de`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 170 bytes, decoded 170 bytes, 46 instructions
- Body SHA256: `e0faf330ca6d9c4dde1c84fe3359b87c1a23dd78622bcf546ae4f76d97276dc8`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xd66de.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd66de.txt`

<!-- procedure-contracts: 0xd66de -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d), 0x72e4c (__security_check_cookie)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: movaps:11, mov:8, push:4, and:4, movups:4, pop:4, xor:2, call:2, sub:1, test:1, jne:1, jmp:1
- SSE/FPU mnemonics: none
- Stack memory operands: 16
- Image immediates referenced: 0x123c034, 0xdeb37d, 0xeb6747, 0x1257260, 0x1257270, 0x1257280, 0x1257290, 0xeb6769

## Supported behavioral claims
A 46-instruction body over 170 retained bytes with 0 observed direct callers. Mnemonic profile: movaps:11, mov:8, push:4, and:4, movups:4, pop:4, xor:2, call:2, sub:1, test:1, jne:1, jmp:1. Branch census: {"calls_direct": 2, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xb37d (FUN_00deb37d), 0x72e4c (__security_check_cookie). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd66de; no runtime behavior is claimed.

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
00eb66de push ebp
00eb66df mov ebp esp
00eb66e1 and esp 0xfffffff0
00eb66e4 sub esp 0x58
00eb66e7 mov eax dword ptr [0x123c034]
00eb66ec xor eax esp
00eb66ee mov dword ptr [esp + 0x54] eax
00eb66f2 mov ecx dword ptr [ebp + 8]
00eb66f5 and dword ptr [esp + 0x14] 0
00eb66fa and dword ptr [esp + 0x24] 0
00eb66ff and dword ptr [esp + 0x34] 0
00eb6704 push esi
00eb6705 push edi
00eb6706 mov edi dword ptr [ebp + 0xc]
00eb6709 mov dword ptr [esp + 0x4c] 0x3f800000
00eb6711 call 0xdeb37d
00eb6716 test eax eax
00eb6718 jne 0xeb6747
00eb671a movaps xmm0 xmmword ptr [0x1257260]
00eb6721 movaps xmmword ptr [esp + 0x10] xmm0
00eb6726 movaps xmm0 xmmword ptr [0x1257270]
00eb672d movaps xmmword ptr [esp + 0x20] xmm0
00eb6732 movaps xmm0 xmmword ptr [0x1257280]
00eb6739 movaps xmmword ptr [esp + 0x30] xmm0
00eb673e movaps xmm0 xmmword ptr [0x1257290]
00eb6745 jmp 0xeb6769
00eb6747 movups xmm0 xmmword ptr [eax + 0x50]
00eb674b movaps xmmword ptr [esp + 0x10] xmm0
00eb6750 movups xmm0 xmmword ptr [eax + 0x60]
00eb6754 movaps xmmword ptr [esp + 0x20] xmm0
00eb6759 movups xmm0 xmmword ptr [eax + 0x70]
00eb675d movaps xmmword ptr [esp + 0x30] xmm0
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
