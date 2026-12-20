# IsProcessorFeaturePresent (0x9c32c)

- Ticket: T-623
- RVA: `0x9c32c` / VA: `0xe7c32c`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 6 bytes, decoded 6 bytes, 1 instructions
- Body SHA256: `6ee2a64c95581898dd707a2ac03bab1ac5b41e8afeaea784c2a21d410b06f867`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-623-0x9c32c.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x9c32c.txt`

<!-- procedure-contracts: 0x9c32c -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (4 total): 0x73430 (___report_gsfailure), 0x73535 (___report_securityfailure), 0x73f18 (___isa_available_init), 0x74180 (___scrt_fastfail)
- Branch census: `{"jumps_indirect": 1}`
- Mnemonic profile: jmp:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x1133118

## Supported behavioral claims
A 1-instruction body over 6 retained bytes with 4 observed direct callers. Mnemonic profile: jmp:1. Branch census: {"jumps_indirect": 1}. Resolved callees (sample): none. Direct callers (sample): 0x73430 (___report_gsfailure), 0x73535 (___report_securityfailure), 0x73f18 (___isa_available_init), 0x74180 (___scrt_fastfail). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x9c32c; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 1 instructions)
```asm
00e7c32c jmp dword ptr [0x1133118]
```

## Acceptance
The per-RVA result in [acceptance-t623.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t623.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-623` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
