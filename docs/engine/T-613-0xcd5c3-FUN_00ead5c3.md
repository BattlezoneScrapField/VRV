# FUN_00ead5c3 (0xcd5c3)

- Ticket: T-613
- RVA: `0xcd5c3` / VA: `0xead5c3`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 29 bytes, decoded 29 bytes, 11 instructions
- Body SHA256: `e4d77f31121145e3634d30a445e74608b8ec25a38d242eb4ba75c44ad12f4e8f`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-613-0xcd5c3.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xcd5c3.txt`

<!-- procedure-contracts: 0xcd5c3 -->

## Observed static contract
- Direct callees observed: 0x147c8b (FUN_00f27c8b)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: push:3, mov:3, pop:2, call:1, and:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xf27c8b

## Supported behavioral claims
A 11-instruction body over 29 retained bytes with 0 observed direct callers. Mnemonic profile: push:3, mov:3, pop:2, call:1, and:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0x147c8b (FUN_00f27c8b). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xcd5c3; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 11 instructions)
```asm
00ead5c3 push ebp
00ead5c4 mov ebp esp
00ead5c6 push esi
00ead5c7 mov esi dword ptr [ebp + 8]
00ead5ca push esi
00ead5cb call 0xf27c8b
00ead5d0 and dword ptr [esi + 0x10] 0
00ead5d4 mov dword ptr [esi + 0x3c] 1
00ead5db pop esi
00ead5dc pop ebp
00ead5dd ret 4
```

## Acceptance
The per-RVA result in [acceptance-t613.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t613.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-613` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
