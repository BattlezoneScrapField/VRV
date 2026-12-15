# FUN_00edd7e2 (0xfd7e2)

- Ticket: T-332
- RVA: `0xfd7e2` / VA: `0xedd7e2`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 29 bytes, decoded 29 bytes, 9 instructions
- Body SHA256: `2ef80d2f799e2161eb018ccae8377678754777a3b53e13f109470274ca83d036`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-332-0xfd7e2.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xfd7e2.txt`

<!-- procedure-contracts: 0xfd7e2 -->

## Observed static contract
- Direct callees observed: 0xfd6ae (FUN_00edd6ae)
- Direct callers observed (1 total): 0xfc0c7 (FUN_00edc06f)
- Branch census: `{"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: call:2, mov:2, test:1, je:1, push:1, and:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xedd6ae, 0xedd7f7

## Supported behavioral claims
This body a 9-instruction body over 29 retained bytes with 1 observed direct callers. Mnemonic profile: call:2, mov:2, test:1, je:1, push:1, and:1, ret:1. Branch census: {"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0xfd6ae (FUN_00edd6ae). Direct callers (sample): 0xfc0c7 (FUN_00edc06f). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xfd7e2; no runtime behavior is claimed.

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
00edd7e2 call 0xedd6ae
00edd7e7 mov ecx dword ptr [0x65ff444]
00edd7ed test ecx ecx
00edd7ef je 0xedd7f7
00edd7f1 mov eax dword ptr [ecx]
00edd7f3 push 1
00edd7f5 call dword ptr [eax]
00edd7f7 and dword ptr [0x65ff444] 0
00edd7fe ret
```

## Acceptance
The per-RVA result in [acceptance-t332.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t332.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-332` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
