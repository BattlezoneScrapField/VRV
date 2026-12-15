# FUN_00e04abd (0x24abd)

- Ticket: T-331
- RVA: `0x24abd` / VA: `0xe04abd`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 19 bytes, decoded 19 bytes, 7 instructions
- Body SHA256: `830b8406dec8feef77709a7a30dea5a8fcc72fbb3c20b4ff765931945b19b13b`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-331-0x24abd.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x24abd.txt`

<!-- procedure-contracts: 0x24abd -->

## Observed static contract
- Direct callees observed: 0x120ed (FUN_00df20ed)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_direct": 1}`
- Mnemonic profile: mov:2, push:1, lea:1, call:1, pop:1, jmp:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xdf20ed, 0xdf20ed

## Supported behavioral claims
This body a 7-instruction body over 19 retained bytes with 0 observed direct callers. Mnemonic profile: mov:2, push:1, lea:1, call:1, pop:1, jmp:1. Branch census: {"calls_direct": 1, "jumps_direct": 1}. Resolved callees (sample): 0x120ed (FUN_00df20ed). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x24abd; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 7 instructions)
```asm
00e04abd push esi
00e04abe mov esi ecx
00e04ac0 lea ecx [esi + 0x18]
00e04ac3 call 0xdf20ed
00e04ac8 mov ecx esi
00e04aca pop esi
00e04acb jmp 0xdf20ed
```

## Acceptance
The per-RVA result in [acceptance-t331.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t331.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-331` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
