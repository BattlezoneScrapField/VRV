# AllowRandomTracks (0xd33a0)

- Ticket: T-604
- RVA: `0xd33a0` / VA: `0xeb33a0`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 13 bytes, decoded 13 bytes, 6 instructions
- Body SHA256: `d535062b3af1267c2eea18cc3bc2af711ec9b08ca757119fd1acbedf231fbedb`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-604-0xd33a0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd33a0.txt`

<!-- procedure-contracts: 0xd33a0 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (0 total): none observed
- Branch census: `{"returns": 1}`
- Mnemonic profile: mov:3, push:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: none

## Supported behavioral claims
A 6-instruction body over 13 retained bytes with 0 observed direct callers. Mnemonic profile: mov:3, push:1, pop:1, ret:1. Branch census: {"returns": 1}. Resolved callees (sample): none. Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd33a0; no runtime behavior is claimed.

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
00eb33a0 push ebp
00eb33a1 mov ebp esp
00eb33a3 mov al byte ptr [ebp + 8]
00eb33a6 mov byte ptr [0x635524c] al
00eb33ab pop ebp
00eb33ac ret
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
