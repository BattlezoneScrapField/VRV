# FUN_00ecfce8 (0xefce8)

- Ticket: T-539
- RVA: `0xefce8` / VA: `0xecfce8`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 45 bytes, decoded 45 bytes, 12 instructions
- Body SHA256: `ace3bfc29a01fcd706edb1f3a94d7e553876ac8cb14629f2e521de12a41ab8a0`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-539-0xefce8.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xefce8.txt`

<!-- procedure-contracts: 0xefce8 -->

## Observed static contract
- Direct callees observed: 0x3334d4 (FUN_011134d4), 0x333594 (FUN_01113594), 0x333594 (FUN_01113594)
- Direct callers observed (1 total): 0x125f1 (unnamed)
- Branch census: `{"calls_direct": 3, "returns": 1}`
- Mnemonic profile: push:7, call:3, add:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xecfd15, 0x1191330, 0x11134d4, 0x1191338, 0x1113594, 0x1191344, 0x1113594

## Supported behavioral claims
A 12-instruction body over 45 retained bytes with 1 observed direct caller. Mnemonic profile: push:7, call:3, add:1, ret:1. Branch census: {"calls_direct": 3, "returns": 1}. Resolved callees (sample): 0x3334d4 (FUN_011134d4), 0x333594 (FUN_01113594), 0x333594 (FUN_01113594). Direct callers (sample): 0x125f1 (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xefce8; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 12 instructions)
```asm
00ecfce8 push 0
00ecfcea push 0xecfd15
00ecfcef push 0x1191330
00ecfcf4 call 0x11134d4
00ecfcf9 push 0
00ecfcfb push 0x1191338
00ecfd00 call 0x1113594
00ecfd05 push 0
00ecfd07 push 0x1191344
00ecfd0c call 0x1113594
00ecfd11 add esp 0x1c
00ecfd14 ret
```

## Acceptance
The per-RVA result in [acceptance-t539.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t539.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-539` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
