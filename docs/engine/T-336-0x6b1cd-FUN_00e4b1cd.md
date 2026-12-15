# FUN_00e4b1cd (0x6b1cd)

- Ticket: T-336
- RVA: `0x6b1cd` / VA: `0xe4b1cd`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 12 bytes, decoded 12 bytes, 5 instructions
- Body SHA256: `d7476b9733366ee79d0414f6c4a8b6e063157793f4902253af09947be2e030a8`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0x6b1cd.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x6b1cd.txt`

<!-- procedure-contracts: 0x6b1cd -->

## Observed static contract
- Direct callees observed: 0x2d6880 (FUN_010b6880)
- Direct callers observed (2 total): 0x11a133 (unnamed), 0x11b253 (FUN_00efb1e5)
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: call:1, neg:1, sbb:1, inc:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x10b6880

## Supported behavioral claims
This body a 5-instruction body over 12 retained bytes with 2 observed direct callers. Mnemonic profile: call:1, neg:1, sbb:1, inc:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0x2d6880 (FUN_010b6880). Direct callers (sample): 0x11a133 (unnamed), 0x11b253 (FUN_00efb1e5). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x6b1cd; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 5 instructions)
```asm
00e4b1cd call 0x10b6880
00e4b1d2 neg al
00e4b1d4 sbb al al
00e4b1d6 inc al
00e4b1d8 ret
```

## Acceptance
The per-RVA result in [acceptance-t336.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t336.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-336` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
