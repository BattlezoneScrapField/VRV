# FUN_00efada9 (0x11ada9)

- Ticket: T-637
- RVA: `0x11ada9` / VA: `0xefada9`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 50 bytes, decoded 50 bytes, 22 instructions
- Body SHA256: `f201a42db9e5ac0bff2bc2d96e5d2423bb9d42b073fdbc9ad480474d7c3a8e4b`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-637-0x11ada9.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x11ada9.txt`

<!-- procedure-contracts: 0x11ada9 -->

## Observed static contract
- Direct callees observed: 0x11addb (FUN_00efaddb)
- Direct callers observed (1 total): 0x119ecb (FUN_00ef9e0c)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: push:5, mov:5, pop:5, call:1, cmp:1, je:1, inc:1, sub:1, add:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xefaddb, 0xefadce

## Supported behavioral claims
A 22-instruction body over 50 retained bytes with 1 observed direct caller. Mnemonic profile: push:5, mov:5, pop:5, call:1, cmp:1, je:1, inc:1, sub:1, add:1, ret:1. Branch census: {"calls_direct": 1, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x11addb (FUN_00efaddb). Direct callers (sample): 0x119ecb (FUN_00ef9e0c). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x11ada9; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 22 instructions)
```asm
00efada9 push ebp
00efadaa mov ebp esp
00efadac push ecx
00efadad push esi
00efadae mov esi edx
00efadb0 push edi
00efadb1 push dword ptr [ebp + 8]
00efadb4 mov edi dword ptr [esi]
00efadb6 call 0xefaddb
00efadbb mov dword ptr [0x126c8cc] eax
00efadc0 pop ecx
00efadc1 mov ecx dword ptr [esi]
00efadc3 cmp eax 1
00efadc6 je 0xefadce
00efadc8 inc dword ptr [0xb65bd1c]
00efadce sub ecx edi
00efadd0 add dword ptr [0xb65bd14] ecx
00efadd6 pop edi
00efadd7 pop esi
00efadd8 pop ecx
00efadd9 pop ebp
00efadda ret
```

## Acceptance
The per-RVA result in [acceptance-t637.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t637.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-637` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
