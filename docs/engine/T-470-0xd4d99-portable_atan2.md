# portable_atan2 (0xd4d99)

- Ticket: T-470
- RVA: `0xd4d99` / VA: `0xeb4d99`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 29 bytes, decoded 29 bytes, 10 instructions
- Body SHA256: `4e42d56223fc58d64013a86289d9ec44c956f5f4224a0dedfdab23550e66171d`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-470-0xd4d99.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd4d99.txt`

<!-- procedure-contracts: 0xd4d99 -->

## Observed static contract
- Direct callees observed: 0x3372c1 (FUN_011172c1)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: movss:3, push:2, mov:1, call:1, fld:1, leave:1, ret:1
- SSE/FPU mnemonics: movss
- Stack memory operands: 4
- Image immediates referenced: 0x11172c1

## Supported behavioral claims
A 10-instruction body over 29 retained bytes with 0 observed direct callers. Mnemonic profile: movss:3, push:2, mov:1, call:1, fld:1, leave:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0x3372c1 (FUN_011172c1). Direct callers (sample): none observed. SSE/FPU mnemonics: movss. These are static observations from the retained linear decode of 0xd4d99; no runtime behavior is claimed.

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
00eb4d99 push ebp
00eb4d9a mov ebp esp
00eb4d9c push ecx
00eb4d9d movss xmm1 dword ptr [ebp + 0xc]
00eb4da2 movss xmm0 dword ptr [ebp + 8]
00eb4da7 call 0x11172c1
00eb4dac movss dword ptr [ebp - 4] xmm0
00eb4db1 fld dword ptr [ebp - 4]
00eb4db4 leave
00eb4db5 ret
```

## Acceptance
The per-RVA result in [acceptance-t470.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t470.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-470` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
