# FUN_00deabca (0xabca)

- Ticket: T-335
- RVA: `0xabca` / VA: `0xdeabca`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 9 bytes, decoded 9 bytes, 3 instructions
- Body SHA256: `9d51b2f5048cb8301ca2fc8448b10b77de58d5dc04e9c3f3bb810b32f81ac892`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-335-0xabca.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xabca.txt`

<!-- procedure-contracts: 0xabca -->

## Observed static contract
- Direct callees observed: 0xabb1 (FUN_00deabb1)
- Direct callers observed (1 total): 0x28dc86 (FUN_0106d836)
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: call:1, add:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xdeabb1

## Supported behavioral claims
This body a 3-instruction body over 9 retained bytes with 1 observed direct callers. Mnemonic profile: call:1, add:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0xabb1 (FUN_00deabb1). Direct callers (sample): 0x28dc86 (FUN_0106d836). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xabca; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 3 instructions)
```asm
00deabca call 0xdeabb1
00deabcf add eax 0x30
00deabd2 ret
```

## Acceptance
The per-RVA result in [acceptance-t335.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t335.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-335` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
