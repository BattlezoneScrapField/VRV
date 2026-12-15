# FUN_00eb08cb (0xd08cb)

- Ticket: T-338
- RVA: `0xd08cb` / VA: `0xeb08cb`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 33 bytes, decoded 33 bytes, 13 instructions
- Body SHA256: `de4cb7466501c4aa144041a34734a4135b28e1f3057fd43d69d746521cc23cc4`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0xd08cb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd08cb.txt`

<!-- procedure-contracts: 0xd08cb -->

## Observed static contract
- Direct callees observed: 0xe6ab8 (FUN_00ec6ab8)
- Direct callers observed (1 total): 0xd0929 (unnamed)
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: mov:6, push:3, call:1, pop:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xec6ab8, 0x118c6e0

## Supported behavioral claims
This body a 13-instruction body over 33 retained bytes with 1 observed direct callers. Mnemonic profile: mov:6, push:3, call:1, pop:1, leave:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0xe6ab8 (FUN_00ec6ab8). Direct callers (sample): 0xd0929 (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd08cb; no runtime behavior is claimed.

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
00eb08cb push ebp
00eb08cc mov ebp esp
00eb08ce push ecx
00eb08cf push esi
00eb08d0 mov esi ecx
00eb08d2 mov dword ptr [ebp - 4] esi
00eb08d5 call 0xec6ab8
00eb08da mov dword ptr [esi] 0x118c6e0
00eb08e0 mov eax esi
00eb08e2 mov byte ptr [esi + 0x158] 0
00eb08e9 pop esi
00eb08ea leave
00eb08eb ret
```

## Acceptance
The per-RVA result in [acceptance-t338.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t338.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-338` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
