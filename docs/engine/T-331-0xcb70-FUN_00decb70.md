# FUN_00decb70 (0xcb70)

- Ticket: T-331
- RVA: `0xcb70` / VA: `0xdecb70`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 28 bytes, decoded 28 bytes, 13 instructions
- Body SHA256: `869536f025637d5ea9a9383e5c627ab9b0cd60b17864372e399bdf5af92e4dad`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-331-0xcb70.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xcb70.txt`

<!-- procedure-contracts: 0xcb70 -->

## Observed static contract
- Direct callees observed: 0x72e8d (FUN_00e52e8d)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: push:3, pop:3, and:2, mov:1, cmp:1, je:1, call:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xdecb83, 0xe52e8d

## Supported behavioral claims
This body a 13-instruction body over 28 retained bytes with 0 observed direct callers. Mnemonic profile: push:3, pop:3, and:2, mov:1, cmp:1, je:1, call:1, ret:1. Branch census: {"calls_direct": 1, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x72e8d (FUN_00e52e8d). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xcb70; no runtime behavior is claimed.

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
00decb70 push esi
00decb71 mov esi ecx
00decb73 cmp dword ptr [esi] 0
00decb76 je 0xdecb83
00decb78 push 4
00decb7a push dword ptr [esi]
00decb7c call 0xe52e8d
00decb81 pop ecx
00decb82 pop ecx
00decb83 and dword ptr [esi] 0
00decb86 and dword ptr [esi + 4] 0
00decb8a pop esi
00decb8b ret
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
