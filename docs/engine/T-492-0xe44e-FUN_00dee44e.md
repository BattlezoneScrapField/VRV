# FUN_00dee44e (0xe44e)

- Ticket: T-492
- RVA: `0xe44e` / VA: `0xdee44e`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 54 bytes, decoded 54 bytes, 16 instructions
- Body SHA256: `02119180f2b2212f4eadbd3419983e89a3269064b774d1319047285fb2f8cbf0`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-492-0xe44e.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xe44e.txt`

<!-- procedure-contracts: 0xe44e -->

## Observed static contract
- Direct callees observed: 0xc379e (FUN_00ea379e)
- Direct callers observed (15 total): 0xb6782 (unnamed), 0xb6bc1 (unnamed), 0xb7045 (unnamed), 0xbbf35 (unnamed), 0xbc38a (unnamed), 0xbc820 (unnamed), 0xc2f04 (unnamed), 0xc3146 (unnamed)
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: mov:6, push:3, and:3, call:1, pop:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xea379e, 0x11882e4

## Supported behavioral claims
A 16-instruction body over 54 retained bytes with 15 observed direct callers. Mnemonic profile: mov:6, push:3, and:3, call:1, pop:1, leave:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0xc379e (FUN_00ea379e). Direct callers (sample): 0xb6782 (unnamed), 0xb6bc1 (unnamed), 0xb7045 (unnamed), 0xbbf35 (unnamed), 0xbc38a (unnamed), 0xbc820 (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xe44e; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 16 instructions)
```asm
00dee44e push ebp
00dee44f mov ebp esp
00dee451 push ecx
00dee452 push esi
00dee453 mov esi ecx
00dee455 mov dword ptr [ebp - 4] esi
00dee458 call 0xea379e
00dee45d and dword ptr [esi + 0x170] 0
00dee464 mov eax esi
00dee466 and dword ptr [esi + 0x178] 0
00dee46d and dword ptr [esi + 0x17c] 0
00dee474 mov dword ptr [esi] 0x11882e4
00dee47a mov byte ptr [esi + 0x174] 0
00dee481 pop esi
00dee482 leave
00dee483 ret
```

## Acceptance
The per-RVA result in [acceptance-t492.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t492.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-492` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
