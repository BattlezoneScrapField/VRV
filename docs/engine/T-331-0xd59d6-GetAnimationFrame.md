# GetAnimationFrame (0xd59d6)

- Ticket: T-331
- RVA: `0xd59d6` / VA: `0xeb59d6`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 27 bytes, decoded 27 bytes, 12 instructions
- Body SHA256: `8fb7fb4645d39f0ecfc979a3abfff5bc4cbc7f1d152ae0d436cbcce5e0f592c8`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-331-0xd59d6.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd59d6.txt`

<!-- procedure-contracts: 0xd59d6 -->

## Observed static contract
- Direct callees observed: 0x156c88 (FUN_00f36c88)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_conditional": 1, "returns": 2}`
- Mnemonic profile: mov:2, pop:2, ret:2, push:1, call:1, test:1, jne:1, fldz:1, fld:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xf36c88, 0xeb59e9

## Supported behavioral claims
This body a 12-instruction body over 27 retained bytes with 0 observed direct callers. Mnemonic profile: mov:2, pop:2, ret:2, push:1, call:1, test:1, jne:1, fldz:1. Branch census: {"calls_direct": 1, "jumps_conditional": 1, "returns": 2}. Resolved callees (sample): 0x156c88 (FUN_00f36c88). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd59d6; no runtime behavior is claimed.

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
00eb59d6 push ebp
00eb59d7 mov ebp esp
00eb59d9 mov ecx dword ptr [ebp + 8]
00eb59dc call 0xf36c88
00eb59e1 test eax eax
00eb59e3 jne 0xeb59e9
00eb59e5 fldz
00eb59e7 pop ebp
00eb59e8 ret
00eb59e9 fld dword ptr [eax + 0x284]
00eb59ef pop ebp
00eb59f0 ret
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
