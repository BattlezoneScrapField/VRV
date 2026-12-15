# FUN_00e0eb5f (0x2eb5f)

- Ticket: T-330
- RVA: `0x2eb5f` / VA: `0xe0eb5f`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 54 bytes, decoded 54 bytes, 25 instructions
- Body SHA256: `6dba7e4bfce8ac7e06aafd99d82d493813e19fed42e449bed02635f24d85802b`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-330-0x2eb5f.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2eb5f.txt`

<!-- procedure-contracts: 0x2eb5f -->

## Observed static contract
- Direct callees observed: 0x2eb95 (FUN_00e0eb95), 0xb26e (FUN_00deb26e)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: push:6, mov:5, pop:4, call:2, cmp:1, je:1, sub:1, cdq:1, idiv:1, imul:1, xor:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xe0eb93, 0xe0eb95, 0xdeb26e

## Supported behavioral claims
This body a 25-instruction body over 54 retained bytes with 0 observed direct callers. Mnemonic profile: push:6, mov:5, pop:4, call:2, cmp:1, je:1, sub:1, cdq:1. Branch census: {"calls_direct": 2, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x2eb95 (FUN_00e0eb95), 0xb26e (FUN_00deb26e). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x2eb5f; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 25 instructions)
```asm
00e0eb5f push esi
00e0eb60 mov esi ecx
00e0eb62 cmp dword ptr [esi] 0
00e0eb65 je 0xe0eb93
00e0eb67 push dword ptr [esi + 4]
00e0eb6a push dword ptr [esi]
00e0eb6c call 0xe0eb95
00e0eb71 mov eax dword ptr [esi + 8]
00e0eb74 sub eax dword ptr [esi]
00e0eb76 push 0x30
00e0eb78 pop ecx
00e0eb79 cdq
00e0eb7a idiv ecx
00e0eb7c imul eax eax 0x30
00e0eb7f push eax
00e0eb80 push dword ptr [esi]
00e0eb82 call 0xdeb26e
00e0eb87 xor eax eax
00e0eb89 mov dword ptr [esi] eax
00e0eb8b pop ecx
00e0eb8c mov dword ptr [esi + 4] eax
00e0eb8f pop ecx
00e0eb90 mov dword ptr [esi + 8] eax
00e0eb93 pop esi
00e0eb94 ret
```

## Acceptance
The per-RVA result in [acceptance-t330.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t330.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-330` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
