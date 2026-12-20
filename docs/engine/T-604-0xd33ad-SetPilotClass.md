# SetPilotClass (0xd33ad)

- Ticket: T-604
- RVA: `0xd33ad` / VA: `0xeb33ad`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 54 bytes, decoded 54 bytes, 24 instructions
- Body SHA256: `1af5cbcf37f2c627d1b3751f821929fee4f1d525bd920210f4b55c194ac70f5e`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-604-0xd33ad.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd33ad.txt`

<!-- procedure-contracts: 0xd33ad -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d), 0x15cc6c (FUN_00f3cc6c)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "calls_indirect": 1, "jumps_conditional": 4, "returns": 1}`
- Mnemonic profile: mov:6, je:4, push:3, call:3, test:3, pop:2, xor:1, cmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xdeb37d, 0xeb33e0, 0xeb33d5, 0xeb33d5, 0xf3cc6c, 0xeb33e0

## Supported behavioral claims
A 24-instruction body over 54 retained bytes with 0 observed direct callers. Mnemonic profile: mov:6, je:4, push:3, call:3, test:3, pop:2, xor:1, cmp:1, ret:1. Branch census: {"calls_direct": 2, "calls_indirect": 1, "jumps_conditional": 4, "returns": 1}. Resolved callees (sample): 0xb37d (FUN_00deb37d), 0x15cc6c (FUN_00f3cc6c). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd33ad; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 24 instructions)
```asm
00eb33ad push ebp
00eb33ae mov ebp esp
00eb33b0 mov ecx dword ptr [ebp + 8]
00eb33b3 push esi
00eb33b4 call 0xdeb37d
00eb33b9 mov esi eax
00eb33bb test esi esi
00eb33bd je 0xeb33e0
00eb33bf mov ecx dword ptr [ebp + 0xc]
00eb33c2 xor eax eax
00eb33c4 test ecx ecx
00eb33c6 je 0xeb33d5
00eb33c8 cmp byte ptr [ecx] al
00eb33ca je 0xeb33d5
00eb33cc call 0xf3cc6c
00eb33d1 test eax eax
00eb33d3 je 0xeb33e0
00eb33d5 mov edx dword ptr [esi]
00eb33d7 mov ecx esi
00eb33d9 push eax
00eb33da call dword ptr [edx + 0x188]
00eb33e0 pop esi
00eb33e1 pop ebp
00eb33e2 ret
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
