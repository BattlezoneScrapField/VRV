# ClearNoScrapFlagByHandle (0xd5c3e)

- Ticket: T-331
- RVA: `0xd5c3e` / VA: `0xeb5c3e`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 27 bytes, decoded 27 bytes, 9 instructions
- Body SHA256: `86ec24583d207acc61706b1082c73dc2274b5c80e2918dcece49d4f08498bf7c`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-331-0xd5c3e.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd5c3e.txt`

<!-- procedure-contracts: 0xd5c3e -->

## Observed static contract
- Direct callees observed: 0x156c88 (FUN_00f36c88)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:2, push:1, call:1, test:1, je:1, and:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xf36c88, 0xeb5c57

## Supported behavioral claims
This body a 9-instruction body over 27 retained bytes with 0 observed direct callers. Mnemonic profile: mov:2, push:1, call:1, test:1, je:1, and:1, pop:1, ret:1. Branch census: {"calls_direct": 1, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x156c88 (FUN_00f36c88). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd5c3e; no runtime behavior is claimed.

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
00eb5c3e push ebp
00eb5c3f mov ebp esp
00eb5c41 mov ecx dword ptr [ebp + 8]
00eb5c44 call 0xf36c88
00eb5c49 test eax eax
00eb5c4b je 0xeb5c57
00eb5c4d and dword ptr [eax + 0x2e8] 0xfffffdff
00eb5c57 pop ebp
00eb5c58 ret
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
