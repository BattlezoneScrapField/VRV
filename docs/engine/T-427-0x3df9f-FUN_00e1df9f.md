# FUN_00e1df9f (0x3df9f)

- Ticket: T-427
- RVA: `0x3df9f` / VA: `0xe1df9f`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 92 bytes, decoded 92 bytes, 32 instructions
- Body SHA256: `35df73dd70cbf37ae490acb72efcb7cfde5607fcccbf23b9ebdeeb1a16bc6554`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-427-0x3df9f.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x3df9f.txt`

<!-- procedure-contracts: 0x3df9f -->

## Observed static contract
- Direct callees observed: 0x7366c (`eh_vector_destructor_iterator'), 0x2c4d0 (OP_DELETE_ARRAY<unsigned_int>)
- Direct callers observed (2 total): 0x25451e (FUN_0103447e), 0x2586e5 (FUN_01038684)
- Branch census: `{"calls_direct": 2, "returns": 1}`
- Mnemonic profile: push:12, mov:7, pop:4, lea:2, call:2, xor:1, imul:1, add:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x11192e0, 0x123c034, 0xe1dffb, 0xe5366c, 0xe0c4d0

## Supported behavioral claims
This body a 32-instruction body over 92 retained bytes with 2 observed direct callers. Mnemonic profile: push:12, mov:7, pop:4, lea:2, call:2, xor:1, imul:1, add:1, leave:1, ret:1. Branch census: {"calls_direct": 2, "returns": 1}. Resolved callees (sample): 0x7366c (`eh_vector_destructor_iterator'), 0x2c4d0 (OP_DELETE_ARRAY<unsigned_int>). Direct callers (sample): 0x25451e (FUN_0103447e), 0x2586e5 (FUN_01038684). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x3df9f; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 32 instructions)
```asm
00e1df9f push ebp
00e1dfa0 mov ebp esp
00e1dfa2 push -1
00e1dfa4 push 0x11192e0
00e1dfa9 mov eax dword ptr fs:[0]
00e1dfaf push eax
00e1dfb0 push esi
00e1dfb1 mov eax dword ptr [0x123c034]
00e1dfb6 xor eax ebp
00e1dfb8 push eax
00e1dfb9 lea eax [ebp - 0xc]
00e1dfbc mov dword ptr fs:[0] eax
00e1dfc2 push 0xe1dffb
00e1dfc7 lea esi [ecx - 4]
00e1dfca push dword ptr [esi]
00e1dfcc push 0x124
00e1dfd1 push ecx
00e1dfd2 call 0xe5366c
00e1dfd7 imul ecx dword ptr [esi] 0x124
00e1dfdd add ecx 4
00e1dfe0 push ecx
00e1dfe1 push esi
00e1dfe2 call 0xe0c4d0
00e1dfe7 pop ecx
00e1dfe8 pop ecx
00e1dfe9 mov eax esi
00e1dfeb mov ecx dword ptr [ebp - 0xc]
00e1dfee mov dword ptr fs:[0] ecx
00e1dff5 pop ecx
00e1dff6 pop esi
00e1dff7 leave
00e1dff8 ret 4
```

## Acceptance
The per-RVA result in [acceptance-t427.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t427.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-427` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
