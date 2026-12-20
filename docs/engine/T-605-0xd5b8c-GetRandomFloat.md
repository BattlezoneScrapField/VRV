# GetRandomFloat (0xd5b8c)

- Ticket: T-605
- RVA: `0xd5b8c` / VA: `0xeb5b8c`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 24 bytes, decoded 24 bytes, 9 instructions
- Body SHA256: `b4119698d23bc1ca6e2bc91b57b0c297955b06ba103d97c75943ab2aaa7ffa19`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xd5b8c.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd5b8c.txt`

<!-- procedure-contracts: 0xd5b8c -->

## Observed static contract
- Direct callees observed: 0x222262 (FUN_01002262)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: push:2, movss:2, mov:1, call:1, fld:1, leave:1, ret:1
- SSE/FPU mnemonics: movss
- Stack memory operands: 3
- Image immediates referenced: 0x1002262

## Supported behavioral claims
A 9-instruction body over 24 retained bytes with 0 observed direct callers. Mnemonic profile: push:2, movss:2, mov:1, call:1, fld:1, leave:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0x222262 (FUN_01002262). Direct callers (sample): none observed. SSE/FPU mnemonics: movss. These are static observations from the retained linear decode of 0xd5b8c; no runtime behavior is claimed.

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
00eb5b8c push ebp
00eb5b8d mov ebp esp
00eb5b8f push ecx
00eb5b90 movss xmm0 dword ptr [ebp + 8]
00eb5b95 call 0x1002262
00eb5b9a movss dword ptr [ebp - 4] xmm0
00eb5b9f fld dword ptr [ebp - 4]
00eb5ba2 leave
00eb5ba3 ret
```

## Acceptance
The per-RVA result in [acceptance-t605.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t605.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-605` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
