# FUN_00eceee3 (0xeeee3)

- Ticket: T-337
- RVA: `0xeeee3` / VA: `0xeceee3`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 31 bytes, decoded 31 bytes, 10 instructions
- Body SHA256: `09bbe2451ad85560a47f06433be5fd80407ed3ce7e12fd93eba02633a3178c36`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0xeeee3.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xeeee3.txt`

<!-- procedure-contracts: 0xeeee3 -->

## Observed static contract
- Direct callees observed: 0xeef02 (FUN_00ecef02)
- Direct callers observed (2 total): 0xef03c (unnamed), 0x192f90 (FUN_00f72e26)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: push:2, mov:2, pop:2, cmp:1, je:1, call:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xecef00, 0xecef02

## Supported behavioral claims
This body a 10-instruction body over 31 retained bytes with 2 observed direct callers. Mnemonic profile: push:2, mov:2, pop:2, cmp:1, je:1, call:1, ret:1. Branch census: {"calls_direct": 1, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0xeef02 (FUN_00ecef02). Direct callers (sample): 0xef03c (unnamed), 0x192f90 (FUN_00f72e26). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xeeee3; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 10 instructions)
```asm
00eceee3 push ecx
00eceee4 cmp byte ptr [0x126ac18] 0
00eceeeb je 0xecef00
00eceeed mov dl byte ptr [0x1263dd7]
00eceef3 mov ecx 0x126ac18
00eceef8 push 1
00eceefa call 0xecef02
00eceeff pop ecx
00ecef00 pop ecx
00ecef01 ret
```

## Acceptance
The per-RVA result in [acceptance-t337.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t337.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-337` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
