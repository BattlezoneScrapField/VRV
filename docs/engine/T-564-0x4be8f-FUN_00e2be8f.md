# FUN_00e2be8f (0x4be8f)

- Ticket: T-564
- RVA: `0x4be8f` / VA: `0xe2be8f`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 228 bytes, decoded 228 bytes, 84 instructions
- Body SHA256: `1d774fcdd2873365a4ca7b91671a2f18939b04c1f69ea8b6aa93a8111ce96998`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-564-0x4be8f.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x4be8f.txt`

<!-- procedure-contracts: 0x4be8f -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (1 total): 0x2acfb5 (FUN_0108cf68)
- Branch census: `{"calls_indirect": 3, "jumps_conditional": 7, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:41, push:12, jne:5, cmp:5, pop:3, call:3, test:2, inc:2, dec:2, jmp:2, jle:1, lea:1
- SSE/FPU mnemonics: none
- Stack memory operands: 4
- Image immediates referenced: 0xe2bf06, 0xe2bed0, 0xe2bed0, 0xe2beea, 0xe2bf6e, 0xe2bf6e, 0xe2bf6e, 0xe2bf6e

## Supported behavioral claims
A 84-instruction body over 228 retained bytes with 1 observed direct caller. Mnemonic profile: mov:41, push:12, jne:5, cmp:5, pop:3, call:3, test:2, inc:2, dec:2, jmp:2, jle:1, lea:1. Branch census: {"calls_indirect": 3, "jumps_conditional": 7, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x2acfb5 (FUN_0108cf68). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x4be8f; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 84 instructions)
```asm
00e2be8f mov eax dword ptr [esp + 4]
00e2be93 push esi
00e2be94 push edi
00e2be95 mov edi ecx
00e2be97 mov esi dword ptr [eax + 8]
00e2be9a mov ecx dword ptr [esi + 4]
00e2be9d mov edx dword ptr [esi]
00e2be9f test ecx ecx
00e2bea1 jne 0xe2bf06
00e2bea3 mov dword ptr [edx] eax
00e2bea5 inc dword ptr [esi + 4]
00e2bea8 dec dword ptr [edi + 0xc]
00e2beab mov ecx dword ptr [esi + 0xc]
00e2beae mov eax dword ptr [esi + 0x10]
00e2beb1 mov dword ptr [ecx + 0x10] eax
00e2beb4 mov ecx dword ptr [esi + 0x10]
00e2beb7 mov eax dword ptr [esi + 0xc]
00e2beba mov dword ptr [ecx + 0xc] eax
00e2bebd cmp dword ptr [edi + 0xc] 0
00e2bec1 jle 0xe2bed0
00e2bec3 mov eax dword ptr [edi + 4]
00e2bec6 cmp esi eax
00e2bec8 jne 0xe2bed0
00e2beca mov eax dword ptr [eax + 0xc]
00e2becd mov dword ptr [edi + 4] eax
00e2bed0 mov ecx dword ptr [edi + 8]
00e2bed3 lea eax [ecx + 1]
00e2bed6 mov dword ptr [edi + 8] eax
00e2bed9 test ecx ecx
00e2bedb jne 0xe2beea
00e2bedd mov dword ptr [edi] esi
00e2bedf mov dword ptr [esi + 0xc] esi
```

## Acceptance
The per-RVA result in [acceptance-t564.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t564.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-564` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
