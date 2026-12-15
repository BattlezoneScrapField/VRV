# ClearTeamColor (0xd4fdb)

- Ticket: T-480
- RVA: `0xd4fdb` / VA: `0xeb4fdb`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 21 bytes, decoded 21 bytes, 8 instructions
- Body SHA256: `41d1cdb87417597d8b0f72e33d685b9844e84fe0f44c695b718dda0f63e8a195`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-480-0xd4fdb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd4fdb.txt`

<!-- procedure-contracts: 0xd4fdb -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (0 total): none observed
- Branch census: `{"jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:2, push:1, cmp:1, ja:1, and:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xeb4fee

## Supported behavioral claims
A 8-instruction body over 21 retained bytes with 0 observed direct callers. Mnemonic profile: mov:2, push:1, cmp:1, ja:1, and:1, pop:1, ret:1. Branch census: {"jumps_conditional": 1, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd4fdb; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 8 instructions)
```asm
00eb4fdb push ebp
00eb4fdc mov ebp esp
00eb4fde mov eax dword ptr [ebp + 8]
00eb4fe1 cmp eax 0xf
00eb4fe4 ja 0xeb4fee
00eb4fe6 and dword ptr [eax*4 + 0x16ae4e0] 0
00eb4fee pop ebp
00eb4fef ret
```

## Acceptance
The per-RVA result in [acceptance-t480.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t480.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-480` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
