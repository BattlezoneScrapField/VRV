# NoteGameoverByLastTeamWithBase (0xd4ec5)

- Ticket: T-604
- RVA: `0xd4ec5` / VA: `0xeb4ec5`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 12 bytes, decoded 12 bytes, 5 instructions
- Body SHA256: `b61aa0aebc640f0e98b8b525a6b481f015425e61cc99093b200c7a61400c20c7`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-604-0xd4ec5.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd4ec5.txt`

<!-- procedure-contracts: 0xd4ec5 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (0 total): none observed
- Branch census: `{"jumps_direct": 1}`
- Mnemonic profile: mov:2, push:1, pop:1, jmp:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xfc9990

## Supported behavioral claims
A 5-instruction body over 12 retained bytes with 0 observed direct callers. Mnemonic profile: mov:2, push:1, pop:1, jmp:1. Branch census: {"jumps_direct": 1}. Resolved callees (sample): none. Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd4ec5; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 5 instructions)
```asm
00eb4ec5 push ebp
00eb4ec6 mov ebp esp
00eb4ec8 mov ecx dword ptr [ebp + 8]
00eb4ecb pop ebp
00eb4ecc jmp 0xfc9990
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
