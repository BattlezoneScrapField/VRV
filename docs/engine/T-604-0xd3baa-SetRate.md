# SetRate (0xd3baa)

- Ticket: T-604
- RVA: `0xd3baa` / VA: `0xeb3baa`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 17 bytes, decoded 17 bytes, 6 instructions
- Body SHA256: `0b5fac213182399a877e081edc5f393a8d7bddb4f9085e90460c8fbd2d05a505`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-604-0xd3baa.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd3baa.txt`

<!-- procedure-contracts: 0xd3baa -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (0 total): none observed
- Branch census: `{"jumps_direct": 1}`
- Mnemonic profile: mov:2, push:1, movss:1, pop:1, jmp:1
- SSE/FPU mnemonics: movss
- Stack memory operands: 2
- Image immediates referenced: 0xed3973

## Supported behavioral claims
A 6-instruction body over 17 retained bytes with 0 observed direct callers. Mnemonic profile: mov:2, push:1, movss:1, pop:1, jmp:1. Branch census: {"jumps_direct": 1}. Resolved callees (sample): none. Direct callers (sample): none observed. SSE/FPU mnemonics: movss. These are static observations from the retained linear decode of 0xd3baa; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 6 instructions)
```asm
00eb3baa push ebp
00eb3bab mov ebp esp
00eb3bad movss xmm1 dword ptr [ebp + 0xc]
00eb3bb2 mov ecx dword ptr [ebp + 8]
00eb3bb5 pop ebp
00eb3bb6 jmp 0xed3973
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
