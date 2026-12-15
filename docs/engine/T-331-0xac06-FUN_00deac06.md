# FUN_00deac06 (0xac06)

- Ticket: T-331
- RVA: `0xac06` / VA: `0xdeac06`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 41 bytes, decoded 41 bytes, 17 instructions
- Body SHA256: `c104bf7450621bfe72089a06e82e62cd222b2ff32de08a94cbc37ceaf0c2fb2e`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-331-0xac06.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xac06.txt`

<!-- procedure-contracts: 0xac06 -->

## Observed static contract
- Direct callees observed: 0x72e8d (FUN_00e52e8d)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: push:4, mov:4, pop:4, call:2, test:1, je:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x1178d3c, 0x1133c80, 0xdeac28, 0xe52e8d

## Supported behavioral claims
This body a 17-instruction body over 41 retained bytes with 0 observed direct callers. Mnemonic profile: push:4, mov:4, pop:4, call:2, test:1, je:1, ret:1. Branch census: {"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x72e8d (FUN_00e52e8d). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xac06; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 17 instructions)
```asm
00deac06 push ebp
00deac07 mov ebp esp
00deac09 push esi
00deac0a mov esi ecx
00deac0c mov dword ptr [esi] 0x1178d3c
00deac12 call dword ptr [0x1133c80]
00deac18 test byte ptr [ebp + 8] 1
00deac1c je 0xdeac28
00deac1e push 4
00deac20 push esi
00deac21 call 0xe52e8d
00deac26 pop ecx
00deac27 pop ecx
00deac28 mov eax esi
00deac2a pop esi
00deac2b pop ebp
00deac2c ret 4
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
