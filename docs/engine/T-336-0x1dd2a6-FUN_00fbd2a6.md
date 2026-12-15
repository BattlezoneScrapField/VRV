# FUN_00fbd2a6 (0x1dd2a6)

- Ticket: T-336
- RVA: `0x1dd2a6` / VA: `0xfbd2a6`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 22 bytes, decoded 22 bytes, 9 instructions
- Body SHA256: `1816319b26f3ca27d1aacaa7cb1678f87467a02cf5b889f4bb054196b46647d9`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0x1dd2a6.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1dd2a6.txt`

<!-- procedure-contracts: 0x1dd2a6 -->

## Observed static contract
- Direct callees observed: 0x1dac45 (FUN_00fbac45)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: push:3, mov:2, add:1, call:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xfbac45

## Supported behavioral claims
This body a 9-instruction body over 22 retained bytes with 0 observed direct callers. Mnemonic profile: push:3, mov:2, add:1, call:1, pop:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0x1dac45 (FUN_00fbac45). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1dd2a6; no runtime behavior is claimed.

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
00fbd2a6 push ebp
00fbd2a7 mov ebp esp
00fbd2a9 push dword ptr [ebp + 0xc]
00fbd2ac mov eax dword ptr [ebp + 8]
00fbd2af add eax 4
00fbd2b2 push eax
00fbd2b3 call 0xfbac45
00fbd2b8 pop ebp
00fbd2b9 ret 8
```

## Acceptance
The per-RVA result in [acceptance-t336.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t336.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-336` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
