# GetGroupCount (0xd3f15)

- Ticket: T-604
- RVA: `0xd3f15` / VA: `0xeb3f15`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 19 bytes, decoded 19 bytes, 7 instructions
- Body SHA256: `c48dd14c6a6835675760512677eeb4dbcee0660742ccf6107a08c5cbf196108b`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-604-0xd3f15.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd3f15.txt`

<!-- procedure-contracts: 0xd3f15 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (0 total): none observed
- Branch census: `{"returns": 1}`
- Mnemonic profile: mov:2, push:1, imul:1, add:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: none

## Supported behavioral claims
A 7-instruction body over 19 retained bytes with 0 observed direct callers. Mnemonic profile: mov:2, push:1, imul:1, add:1, pop:1, ret:1. Branch census: {"returns": 1}. Resolved callees (sample): none. Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd3f15; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 7 instructions)
```asm
00eb3f15 push ebp
00eb3f16 mov ebp esp
00eb3f18 imul eax dword ptr [ebp + 8] 0xa
00eb3f1c add eax dword ptr [ebp + 0xc]
00eb3f1f mov eax dword ptr [eax*4 + 0x1289b20]
00eb3f26 pop ebp
00eb3f27 ret
```

## Acceptance
The per-RVA result in [acceptance-t604.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t604.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-604` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
