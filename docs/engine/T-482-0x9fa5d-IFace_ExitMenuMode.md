# IFace_ExitMenuMode (0x9fa5d)

- Ticket: T-482
- RVA: `0x9fa5d` / VA: `0xe7fa5d`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 12 bytes, decoded 12 bytes, 2 instructions
- Body SHA256: `c995bb90c3db12db9c65c781ae8a72f771a5fe018ae05f77c6597800a24098fc`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-482-0x9fa5d.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x9fa5d.txt`

<!-- procedure-contracts: 0x9fa5d -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (0 total): none observed
- Branch census: `{"jumps_direct": 1}`
- Mnemonic profile: mov:1, jmp:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x1258a26, 0x10961b0

## Supported behavioral claims
A 2-instruction body over 12 retained bytes with 0 observed direct callers. Mnemonic profile: mov:1, jmp:1. Branch census: {"jumps_direct": 1}. Resolved callees (sample): none. Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x9fa5d; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 2 instructions)
```asm
00e7fa5d mov byte ptr [0x1258a26] 0
00e7fa64 jmp 0x10961b0
```

## Acceptance
The per-RVA result in [acceptance-t482.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t482.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-482` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
