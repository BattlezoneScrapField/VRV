# FUN_00fc8bb7 (0x1e8bb7)

- Ticket: T-650
- RVA: `0x1e8bb7` / VA: `0xfc8bb7`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 77 bytes, decoded 77 bytes, 38 instructions
- Body SHA256: `4e232ec9667845de3fcf88dc6d10c45723bb5112f40ae93ec94c0739b5c99620`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-650-0x1e8bb7.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1e8bb7.txt`

<!-- procedure-contracts: 0x1e8bb7 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (1 total): 0x1cd059 (FUN_00face1e)
- Branch census: `{"calls_indirect": 1, "jumps_conditional": 6, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:7, push:6, pop:6, je:4, cmp:4, test:2, lea:1, jb:1, inc:1, call:1, add:1, jne:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xfc8bf7, 0xfc8bf7, 0xfc8bf7, 0xfc8be0, 0x1133908, 0xfc8c00, 0xfc8bd6, 0xfc8bf9

## Supported behavioral claims
A 38-instruction body over 77 retained bytes with 1 observed direct caller. Mnemonic profile: mov:7, push:6, pop:6, je:4, cmp:4, test:2, lea:1, jb:1, inc:1, call:1, add:1, jne:1. Branch census: {"calls_indirect": 1, "jumps_conditional": 6, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x1cd059 (FUN_00face1e). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1e8bb7; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 38 instructions)
```asm
00fc8bb7 push ebp
00fc8bb8 mov ebp esp
00fc8bba mov eax dword ptr [ebp + 8]
00fc8bbd push ebx
00fc8bbe push esi
00fc8bbf push edi
00fc8bc0 mov edi ecx
00fc8bc2 test eax eax
00fc8bc4 je 0xfc8bf7
00fc8bc6 cmp byte ptr [eax] 0
00fc8bc9 je 0xfc8bf7
00fc8bcb mov esi dword ptr [edi + 8]
00fc8bce cmp esi dword ptr [edi + 0xc]
00fc8bd1 je 0xfc8bf7
00fc8bd3 lea ebx [eax + 1]
00fc8bd6 cmp dword ptr [esi + 0x14] 0x10
00fc8bda mov eax esi
00fc8bdc jb 0xfc8be0
00fc8bde mov eax dword ptr [esi]
00fc8be0 inc eax
00fc8be1 push eax
00fc8be2 push ebx
00fc8be3 call dword ptr [0x1133908]
00fc8be9 pop ecx
00fc8bea pop ecx
00fc8beb test eax eax
00fc8bed je 0xfc8c00
00fc8bef add esi 0x30
00fc8bf2 cmp esi dword ptr [edi + 0xc]
00fc8bf5 jne 0xfc8bd6
00fc8bf7 xor al al
00fc8bf9 pop edi
```

## Acceptance
The per-RVA result in [acceptance-t650.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t650.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-650` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
