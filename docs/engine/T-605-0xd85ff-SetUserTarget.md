# SetUserTarget (0xd85ff)

- Ticket: T-605
- RVA: `0xd85ff` / VA: `0xeb85ff`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 33 bytes, decoded 33 bytes, 14 instructions
- Body SHA256: `21211f57d6a2dea7ad9546607c4e0a25b942434a5ad3720e17439a12df742341`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xd85ff.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd85ff.txt`

<!-- procedure-contracts: 0xd85ff -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d), 0x1568dc (FUN_00f368dc)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:4, push:3, call:2, pop:2, test:1, je:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xeb861d, 0xdeb37d, 0xf368dc

## Supported behavioral claims
A 14-instruction body over 33 retained bytes with 0 observed direct callers. Mnemonic profile: mov:4, push:3, call:2, pop:2, test:1, je:1, ret:1. Branch census: {"calls_direct": 2, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0xb37d (FUN_00deb37d), 0x1568dc (FUN_00f368dc). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd85ff; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 14 instructions)
```asm
00eb85ff push ebp
00eb8600 mov ebp esp
00eb8602 push esi
00eb8603 mov esi dword ptr [0x126d8c8]
00eb8609 test esi esi
00eb860b je 0xeb861d
00eb860d mov ecx dword ptr [ebp + 8]
00eb8610 call 0xdeb37d
00eb8615 push eax
00eb8616 mov ecx esi
00eb8618 call 0xf368dc
00eb861d pop esi
00eb861e pop ebp
00eb861f ret
```

## Acceptance
The per-RVA result in [acceptance-t605.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t605.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-605` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
