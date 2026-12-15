# FUN_00ffedfb (0x21edfb)

- Ticket: T-416
- RVA: `0x21edfb` / VA: `0xffedfb`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 30 bytes, decoded 30 bytes, 6 instructions
- Body SHA256: `4726ecb0c972445a814bcd82d132623f110f495f4b85b5dc7bbb5e0461305ca6`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-416-0x21edfb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x21edfb.txt`

<!-- procedure-contracts: 0x21edfb -->

## Observed static contract
- Direct callees observed: 0x120ed (FUN_00df20ed), 0x120ed (FUN_00df20ed)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "jumps_direct": 1}`
- Mnemonic profile: mov:3, call:2, jmp:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xdf20ed, 0xdf20ed, 0xdf20ed

## Supported behavioral claims
This body a 6-instruction body over 30 retained bytes with 0 observed direct callers. Mnemonic profile: mov:3, call:2, jmp:1. Branch census: {"calls_direct": 2, "jumps_direct": 1}. Resolved callees (sample): 0x120ed (FUN_00df20ed), 0x120ed (FUN_00df20ed). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x21edfb; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 6 instructions)
```asm
00ffedfb mov ecx 0xb6db238
00ffee00 call 0xdf20ed
00ffee05 mov ecx 0xb6db220
00ffee0a call 0xdf20ed
00ffee0f mov ecx 0xb6db208
00ffee14 jmp 0xdf20ed
```

## Acceptance
The per-RVA result in [acceptance-t416.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t416.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-416` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
