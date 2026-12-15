# FUN_00f40ccf (0x160ccf)

- Ticket: T-337
- RVA: `0x160ccf` / VA: `0xf40ccf`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 40 bytes, decoded 40 bytes, 13 instructions
- Body SHA256: `0829d3fa3b0b17d7a8161e868772366e627146b1857851ca67dbcd12ee63fac5`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0x160ccf.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x160ccf.txt`

<!-- procedure-contracts: 0x160ccf -->

## Observed static contract
- Direct callees observed: 0x15d405 (FUN_00f3d405)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:4, mov:2, pop:2, cmp:1, je:1, jmp:1, call:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xf40ce7, 0xf208b5, 0xf3d405

## Supported behavioral claims
This body a 13-instruction body over 40 retained bytes with 0 observed direct callers. Mnemonic profile: push:4, mov:2, pop:2, cmp:1, je:1, jmp:1, call:1, ret:1. Branch census: {"calls_direct": 1, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x15d405 (FUN_00f3d405). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x160ccf; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 13 instructions)
```asm
00f40ccf push ebp
00f40cd0 mov ebp esp
00f40cd2 mov eax dword ptr [ecx + 0x478]
00f40cd8 cmp byte ptr [eax + 0x33ab] 0
00f40cdf je 0xf40ce7
00f40ce1 pop ebp
00f40ce2 jmp 0xf208b5
00f40ce7 push dword ptr [ebp + 0x18]
00f40cea push dword ptr [ebp + 8]
00f40ced push ecx
00f40cee call 0xf3d405
00f40cf3 pop ebp
00f40cf4 ret 0x14
```

## Acceptance
The per-RVA result in [acceptance-t337.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t337.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-337` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
