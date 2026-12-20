# FUN_00e7cd8b (0x9cd8b)

- Ticket: T-631
- RVA: `0x9cd8b` / VA: `0xe7cd8b`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 9 bytes, decoded 9 bytes, 4 instructions
- Body SHA256: `ada47a0e32491cb0d43f00b93bd3b47942dfe7ee5ffa966419f9c9f6b08b2d24`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-631-0x9cd8b.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x9cd8b.txt`

<!-- procedure-contracts: 0x9cd8b -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (3 total): 0x9d2f1 (FUN_00e7d13d), 0x9e473 (FUN_00e7e445), 0x3381c0 (FUN_0111816b)
- Branch census: `{"jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: cmp:1, je:1, mov:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xe7cd93

## Supported behavioral claims
A 4-instruction body over 9 retained bytes with 3 observed direct callers. Mnemonic profile: cmp:1, je:1, mov:1, ret:1. Branch census: {"jumps_conditional": 1, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x9d2f1 (FUN_00e7d13d), 0x9e473 (FUN_00e7e445), 0x3381c0 (FUN_0111816b). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x9cd8b; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 4 instructions)
```asm
00e7cd8b cmp byte ptr [ecx] 0
00e7cd8e je 0xe7cd93
00e7cd90 mov byte ptr [ecx] 0
00e7cd93 ret
```

## Acceptance
The per-RVA result in [acceptance-t631.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t631.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-631` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
