# FUN_00e7c3ab (0x9c3ab)

- Ticket: T-425
- RVA: `0x9c3ab` / VA: `0xe7c3ab`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 48 bytes, decoded 48 bytes, 24 instructions
- Body SHA256: `9d2985c8c8ff70c9a5ee8dac28174327422e45736c5cc8868dd78cdae7b66faa`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-425-0x9c3ab.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x9c3ab.txt`

<!-- procedure-contracts: 0x9c3ab -->

## Observed static contract
- Direct callees observed: 0x72e5d (FUN_00e52e5d), 0x6a3f3 (FUN_00e4a3f3)
- Direct callers observed (2 total): 0x9c6f8 (FUN_00e7c5e1), 0x9c942 (FUN_00e7c886)
- Branch census: `{"calls_direct": 2, "returns": 1}`
- Mnemonic profile: mov:8, push:7, pop:5, call:2, lea:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xe52e5d, 0xe4a3f3

## Supported behavioral claims
This body a 24-instruction body over 48 retained bytes with 2 observed direct callers. Mnemonic profile: mov:8, push:7, pop:5, call:2, lea:1, ret:1. Branch census: {"calls_direct": 2, "returns": 1}. Resolved callees (sample): 0x72e5d (FUN_00e52e5d), 0x6a3f3 (FUN_00e4a3f3). Direct callers (sample): 0x9c6f8 (FUN_00e7c5e1), 0x9c942 (FUN_00e7c886). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x9c3ab; no runtime behavior is claimed.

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
00e7c3ab push ebp
00e7c3ac mov ebp esp
00e7c3ae push ebx
00e7c3af push esi
00e7c3b0 push edi
00e7c3b1 push 0xc
00e7c3b3 mov ebx ecx
00e7c3b5 call 0xe52e5d
00e7c3ba mov esi dword ptr [ebp + 8]
00e7c3bd mov edi eax
00e7c3bf mov edx dword ptr [ebp + 0xc]
00e7c3c2 pop ecx
00e7c3c3 push edi
00e7c3c4 push esi
00e7c3c5 lea ecx [ebx + 0x70]
00e7c3c8 mov dword ptr [edi] esi
00e7c3ca mov dword ptr [edi + 4] edx
00e7c3cd call 0xe4a3f3
00e7c3d2 mov eax edi
00e7c3d4 pop edi
00e7c3d5 pop esi
00e7c3d6 pop ebx
00e7c3d7 pop ebp
00e7c3d8 ret 8
```

## Acceptance
The per-RVA result in [acceptance-t425.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t425.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-425` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
