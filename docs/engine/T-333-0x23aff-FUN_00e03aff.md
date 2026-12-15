# FUN_00e03aff (0x23aff)

- Ticket: T-333
- RVA: `0x23aff` / VA: `0xe03aff`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 19 bytes, decoded 19 bytes, 9 instructions
- Body SHA256: `91780bbba3a7e7dee85be2cca1984381b0b1b4a5f91307b0e6c6a50c15e3b846`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0x23aff.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x23aff.txt`

<!-- procedure-contracts: 0x23aff -->

## Observed static contract
- Direct callees observed: 0xb26e (FUN_00deb26e)
- Direct callers observed (1 total): 0x23d71 (unnamed)
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: push:3, pop:3, mov:1, call:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xdeb26e

## Supported behavioral claims
This body a 9-instruction body over 19 retained bytes with 1 observed direct callers. Mnemonic profile: push:3, pop:3, mov:1, call:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0xb26e (FUN_00deb26e). Direct callers (sample): 0x23d71 (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x23aff; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 9 instructions)
```asm
00e03aff push ebp
00e03b00 mov ebp esp
00e03b02 push 0x2c
00e03b04 push dword ptr [ebp + 8]
00e03b07 call 0xdeb26e
00e03b0c pop ecx
00e03b0d pop ecx
00e03b0e pop ebp
00e03b0f ret 8
```

## Acceptance
The per-RVA result in [acceptance-t333.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t333.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-333` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
