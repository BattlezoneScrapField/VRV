# terminate (0x745d5)

- Ticket: T-338
- RVA: `0x745d5` / VA: `0xe545d5`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 6 bytes, decoded 6 bytes, 1 instructions
- Body SHA256: `ccb5ea53a6b77005a88b03eae8d19ded050dec4c2655a55d127d8520050a7ebb`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0x745d5.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x745d5.txt`

<!-- procedure-contracts: 0x745d5 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (2 total): 0x73764 (unnamed), 0x7434e (FUN_00e54313)
- Branch census: `{"jumps_indirect": 1}`
- Mnemonic profile: jmp:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x1133848

## Supported behavioral claims
This body a 1-instruction body over 6 retained bytes with 2 observed direct callers. Mnemonic profile: jmp:1. Branch census: {"jumps_indirect": 1}. Resolved callees (sample): none. Direct callers (sample): 0x73764 (unnamed), 0x7434e (FUN_00e54313). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x745d5; no runtime behavior is claimed.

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
00e545d5 jmp dword ptr [0x1133848]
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
