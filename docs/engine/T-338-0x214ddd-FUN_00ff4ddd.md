# FUN_00ff4ddd (0x214ddd)

- Ticket: T-338
- RVA: `0x214ddd` / VA: `0xff4ddd`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 21 bytes, decoded 21 bytes, 9 instructions
- Body SHA256: `71b286706469d17dfb154dd6cffc80846ca5ea98c50c9c09955ac5b3c40be8a6`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0x214ddd.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x214ddd.txt`

<!-- procedure-contracts: 0x214ddd -->

## Observed static contract
- Direct callees observed: 0x214669 (FUN_00ff4669)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: push:5, mov:1, call:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xff4669

## Supported behavioral claims
This body a 9-instruction body over 21 retained bytes with 0 observed direct callers. Mnemonic profile: push:5, mov:1, call:1, pop:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0x214669 (FUN_00ff4669). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x214ddd; no runtime behavior is claimed.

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
00ff4ddd push ebp
00ff4dde mov ebp esp
00ff4de0 push ecx
00ff4de1 push dword ptr [ebp + 8]
00ff4de4 push dword ptr [ebp + 0xc]
00ff4de7 push 4
00ff4de9 call 0xff4669
00ff4dee pop ebp
00ff4def ret 0xc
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
