# FUN_00ebfd5e (0xdfd5e)

- Ticket: T-308
- RVA: `0xdfd5e` / VA: `0xebfd5e`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 14 bytes, decoded 14 bytes, 4 instructions
- Body SHA256: `98241e91197f0a7b81d36d5516bc8b21e6d94ac1142b4b953d6a7fc19a52f2c9`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-308-0xdfd5e.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xdfd5e.txt`

<!-- procedure-contracts: 0xdfd5e -->

## Observed static contract
- Direct callees observed: 0xe07dc (FUN_00ec07dc)
- Direct callers observed (1 total): 0xdfd9f (FUN_00ebfd72)
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: mov:2, call:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xec07dc, 0x118e82c

## Supported behavioral claims
This body a 4-instruction body over 14 retained bytes with 1 observed direct callers. Mnemonic profile: mov:2, call:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0xe07dc (FUN_00ec07dc). Direct callers (sample): 0xdfd9f (FUN_00ebfd72). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xdfd5e; no runtime behavior is claimed.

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
00ebfd5e call 0xec07dc
00ebfd63 mov dword ptr [ecx] 0x118e82c
00ebfd69 mov eax ecx
00ebfd6b ret
```

## Acceptance
The per-RVA result in [acceptance-t308.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t308.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-308` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
