# ClearTeamColors (0xd509f)

- Ticket: T-604
- RVA: `0xd509f` / VA: `0xeb509f`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 18 bytes, decoded 18 bytes, 6 instructions
- Body SHA256: `447d8d71cc55fcc7e54c0d7bc6e23cff79a0fbc1da68eb8064ca78d7902614ff`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-604-0xd509f.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd509f.txt`

<!-- procedure-contracts: 0xd509f -->

## Observed static contract
- Direct callees observed: 0x7458d (memset)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: push:3, call:1, add:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xe5458d

## Supported behavioral claims
A 6-instruction body over 18 retained bytes with 0 observed direct callers. Mnemonic profile: push:3, call:1, add:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0x7458d (memset). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd509f; no runtime behavior is claimed.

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
00eb509f push 0x40
00eb50a1 push 0
00eb50a3 push 0x16ae4e0
00eb50a8 call 0xe5458d
00eb50ad add esp 0xc
00eb50b0 ret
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
