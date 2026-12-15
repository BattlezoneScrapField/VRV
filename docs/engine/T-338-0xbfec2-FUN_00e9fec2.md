# FUN_00e9fec2 (0xbfec2)

- Ticket: T-338
- RVA: `0xbfec2` / VA: `0xe9fec2`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 14 bytes, decoded 14 bytes, 4 instructions
- Body SHA256: `6c05b5bf0b0f7ec9d5fae92706baa901de6dfe384b15a389889816cccdcaabdc`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0xbfec2.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xbfec2.txt`

<!-- procedure-contracts: 0xbfec2 -->

## Observed static contract
- Direct callees observed: 0xe0c2a (FUN_00ec0c2a)
- Direct callers observed (2 total): 0xbf946 (FUN_00e9f946), 0xbf98f (FUN_00e9f98f)
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: mov:2, call:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xec0c2a, 0x1189888

## Supported behavioral claims
This body a 4-instruction body over 14 retained bytes with 2 observed direct callers. Mnemonic profile: mov:2, call:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0xe0c2a (FUN_00ec0c2a). Direct callers (sample): 0xbf946 (FUN_00e9f946), 0xbf98f (FUN_00e9f98f). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xbfec2; no runtime behavior is claimed.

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
00e9fec2 call 0xec0c2a
00e9fec7 mov dword ptr [ecx] 0x1189888
00e9fecd mov eax ecx
00e9fecf ret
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
