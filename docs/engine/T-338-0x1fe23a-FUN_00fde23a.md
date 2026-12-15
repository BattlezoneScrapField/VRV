# FUN_00fde23a (0x1fe23a)

- Ticket: T-338
- RVA: `0x1fe23a` / VA: `0xfde23a`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 17 bytes, decoded 17 bytes, 6 instructions
- Body SHA256: `8b81f5339ac667f1cb24c22565ea02a9a1cab276eb536338626da1b22dd86a20`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0x1fe23a.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1fe23a.txt`

<!-- procedure-contracts: 0x1fe23a -->

## Observed static contract
- Direct callees observed: 0x1fba11 (FUN_00fdba11)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: push:1, mov:1, call:1, and:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xfdba11

## Supported behavioral claims
This body a 6-instruction body over 17 retained bytes with 0 observed direct callers. Mnemonic profile: push:1, mov:1, call:1, and:1, pop:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0x1fba11 (FUN_00fdba11). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1fe23a; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 6 instructions)
```asm
00fde23a push esi
00fde23b mov esi ecx
00fde23d call 0xfdba11
00fde242 and dword ptr [esi + 0x4e4] 0
00fde249 pop esi
00fde24a ret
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
