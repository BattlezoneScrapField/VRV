# FUN_00ecac40 (0xeac40)

- Ticket: T-338
- RVA: `0xeac40` / VA: `0xecac40`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 38 bytes, decoded 38 bytes, 16 instructions
- Body SHA256: `99a02698826551f380612f3222690db733ebd4a349e1f0084bc834f18927dd8a`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0xeac40.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xeac40.txt`

<!-- procedure-contracts: 0xeac40 -->

## Observed static contract
- Direct callees observed: 0xe0fcc (FUN_00ec0fcc), 0xe9679 (FUN_00ec9679)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: push:4, mov:4, pop:3, call:2, cmp:1, jge:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xec0fcc, 0xecac60, 0xec9679

## Supported behavioral claims
This body a 16-instruction body over 38 retained bytes with 0 observed direct callers. Mnemonic profile: push:4, mov:4, pop:3, call:2, cmp:1, jge:1, ret:1. Branch census: {"calls_direct": 2, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0xe0fcc (FUN_00ec0fcc), 0xe9679 (FUN_00ec9679). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xeac40; no runtime behavior is claimed.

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
00ecac40 push ebp
00ecac41 mov ebp esp
00ecac43 push esi
00ecac44 mov esi dword ptr [ebp + 8]
00ecac47 push edi
00ecac48 push esi
00ecac49 mov edi ecx
00ecac4b call 0xec0fcc
00ecac50 cmp dword ptr [esi + 4] 0x484
00ecac57 jge 0xecac60
00ecac59 mov ecx edi
00ecac5b call 0xec9679
00ecac60 pop edi
00ecac61 pop esi
00ecac62 pop ebp
00ecac63 ret 4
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
