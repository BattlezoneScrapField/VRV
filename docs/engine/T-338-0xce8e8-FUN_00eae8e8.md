# FUN_00eae8e8 (0xce8e8)

- Ticket: T-338
- RVA: `0xce8e8` / VA: `0xeae8e8`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 133 bytes, decoded 133 bytes, 51 instructions
- Body SHA256: `979c860ad42bed60cd0ca1fee6c198ce8409a578ba7d20a74a2783cfbb0503d8`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0xce8e8.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xce8e8.txt`

<!-- procedure-contracts: 0xce8e8 -->

## Observed static contract
- Direct callees observed: 0xce8c8 (FUN_00eae8c8)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "calls_indirect": 2, "jumps_conditional": 4, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:12, push:10, movsd:8, pop:4, cmp:3, call:3, je:2, shl:2, add:2, jl:1, test:1, js:1
- SSE/FPU mnemonics: movsd
- Stack memory operands: 1
- Image immediates referenced: 0xeae961, 0xeae961, 0xeae961, 0x1185e00, 0xeae966, 0xeae966, 0xeae8c8

## Supported behavioral claims
This body a 51-instruction body over 133 retained bytes with 0 observed direct callers. Mnemonic profile: mov:12, push:10, movsd:8, pop:4, cmp:3, call:3, je:2, shl:2. Branch census: {"calls_direct": 1, "calls_indirect": 2, "jumps_conditional": 4, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xce8c8 (FUN_00eae8c8). Direct callers (sample): none observed. SSE/FPU mnemonics: movsd. These are static observations from the retained linear decode of 0xce8e8; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 51 instructions)
```asm
00eae8e8 push ebp
00eae8e9 mov ebp esp
00eae8eb push ebx
00eae8ec push esi
00eae8ed mov esi dword ptr [ebp + 8]
00eae8f0 mov ebx ecx
00eae8f2 push edi
00eae8f3 cmp dword ptr [esi + 8] 0
00eae8f7 je 0xeae961
00eae8f9 cmp dword ptr [esi + 8] 2
00eae8fd je 0xeae961
00eae8ff cmp dword ptr [esi + 4] 0x476
00eae906 jl 0xeae961
00eae908 mov eax dword ptr [esi]
00eae90a mov edi 0x1185e00
00eae90f push edi
00eae910 push 0x10
00eae912 push 0x126ab70
00eae917 mov ecx esi
00eae919 call dword ptr [eax + 0xa4]
00eae91f mov eax dword ptr [esi]
00eae921 mov ecx esi
00eae923 push edi
00eae924 push 0x10
00eae926 push 0x126ab60
00eae92b call dword ptr [eax + 0xa4]
00eae931 mov edi dword ptr [ebx + 4]
00eae934 test edi edi
00eae936 js 0xeae966
00eae938 shl edi 4
00eae93b mov esi 0x126ab70
00eae940 add edi 0xb643570
```

## Acceptance
The per-RVA result in [acceptance-t338.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t338.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-338` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
