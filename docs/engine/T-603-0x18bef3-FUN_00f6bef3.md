# FUN_00f6bef3 (0x18bef3)

- Ticket: T-603
- RVA: `0x18bef3` / VA: `0xf6bef3`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 82 bytes, decoded 82 bytes, 28 instructions
- Body SHA256: `f91d1d3c58ca3b36abc3d1bf9ebe3141594caabd5d0c6d186a4d14afe78d8c22`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-603-0x18bef3.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x18bef3.txt`

<!-- procedure-contracts: 0x18bef3 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (2 total): 0x19339 (FUN_00df932d), 0x1d96f (FUN_00dfd969)
- Branch census: `{"calls_indirect": 1, "jumps_conditional": 4, "jumps_direct": 1}`
- Mnemonic profile: mov:7, push:4, cmp:3, pop:3, je:2, xor:1, jle:1, lea:1, test:1, call:1, inc:1, add:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x11a6e50, 0xf6bf37, 0xf6bf36, 0xf6bf29, 0xf6bf1d, 0x119fd8c, 0xf1e098

## Supported behavioral claims
A 28-instruction body over 82 retained bytes with 2 observed direct callers. Mnemonic profile: mov:7, push:4, cmp:3, pop:3, je:2, xor:1, jle:1, lea:1, test:1, call:1, inc:1, add:1. Branch census: {"calls_indirect": 1, "jumps_conditional": 4, "jumps_direct": 1}. Resolved callees (sample): none. Direct callers (sample): 0x19339 (FUN_00df932d), 0x1d96f (FUN_00dfd969). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x18bef3; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 28 instructions)
```asm
00f6bef3 push esi
00f6bef4 mov esi ecx
00f6bef6 mov eax dword ptr [esi + 0x478]
00f6befc mov dword ptr [esi] 0x11a6e50
00f6bf02 cmp byte ptr [eax + 0x33ab] 0
00f6bf09 je 0xf6bf37
00f6bf0b push edi
00f6bf0c xor edi edi
00f6bf0e cmp dword ptr [esi + 0x524] edi
00f6bf14 jle 0xf6bf36
00f6bf16 push ebx
00f6bf17 lea ebx [esi + 0x94c]
00f6bf1d mov ecx dword ptr [ebx]
00f6bf1f test ecx ecx
00f6bf21 je 0xf6bf29
00f6bf23 mov eax dword ptr [ecx]
00f6bf25 push 1
00f6bf27 call dword ptr [eax]
00f6bf29 inc edi
00f6bf2a add ebx 4
00f6bf2d cmp edi dword ptr [esi + 0x524]
00f6bf33 jl 0xf6bf1d
00f6bf35 pop ebx
00f6bf36 pop edi
00f6bf37 mov dword ptr [esi] 0x119fd8c
00f6bf3d mov ecx esi
00f6bf3f pop esi
00f6bf40 jmp 0xf1e098
```

## Acceptance
The per-RVA result in [acceptance-t603.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t603.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-603` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
