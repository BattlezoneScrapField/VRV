# FUN_00def6de (0xf6de)

- Ticket: T-334
- RVA: `0xf6de` / VA: `0xdef6de`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 34 bytes, decoded 34 bytes, 16 instructions
- Body SHA256: `56bb0a30dc7c29074a3b98edeaaf437726e1656bb1ce9d04542e9eb5f52cb82d`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-334-0xf6de.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xf6de.txt`

<!-- procedure-contracts: 0xf6de -->

## Observed static contract
- Direct callees observed: 0xc95f4 (FUN_00ea95f4), 0x72e8d (FUN_00e52e8d)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: push:4, pop:4, mov:3, call:2, test:1, je:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xea95f4, 0xdef6f9, 0xe52e8d

## Supported behavioral claims
This body a 16-instruction body over 34 retained bytes with 0 observed direct callers. Mnemonic profile: push:4, pop:4, mov:3, call:2, test:1, je:1, ret:1. Branch census: {"calls_direct": 2, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0xc95f4 (FUN_00ea95f4), 0x72e8d (FUN_00e52e8d). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xf6de; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 16 instructions)
```asm
00def6de push ebp
00def6df mov ebp esp
00def6e1 push esi
00def6e2 mov esi ecx
00def6e4 call 0xea95f4
00def6e9 test byte ptr [ebp + 8] 1
00def6ed je 0xdef6f9
00def6ef push 0x60
00def6f1 push esi
00def6f2 call 0xe52e8d
00def6f7 pop ecx
00def6f8 pop ecx
00def6f9 mov eax esi
00def6fb pop esi
00def6fc pop ebp
00def6fd ret 4
```

## Acceptance
The per-RVA result in [acceptance-t334.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t334.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-334` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
