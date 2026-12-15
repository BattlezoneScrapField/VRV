# FUN_00dee8d6 (0xe8d6)

- Ticket: T-331
- RVA: `0xe8d6` / VA: `0xdee8d6`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 37 bytes, decoded 37 bytes, 16 instructions
- Body SHA256: `6705eafa19f99ee7b7b90c9efa860cc455cba0a686af915e6abc8ec33c3e49b9`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-331-0xe8d6.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xe8d6.txt`

<!-- procedure-contracts: 0xe8d6 -->

## Observed static contract
- Direct callees observed: 0xbb2a0 (FUN_00e9b2a0), 0x72e8d (FUN_00e52e8d)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: push:4, pop:4, mov:3, call:2, test:1, je:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xe9b2a0, 0xdee8f4, 0xe52e8d

## Supported behavioral claims
This body a 16-instruction body over 37 retained bytes with 0 observed direct callers. Mnemonic profile: push:4, pop:4, mov:3, call:2, test:1, je:1, ret:1. Branch census: {"calls_direct": 2, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0xbb2a0 (FUN_00e9b2a0), 0x72e8d (FUN_00e52e8d). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xe8d6; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 16 instructions)
```asm
00dee8d6 push ebp
00dee8d7 mov ebp esp
00dee8d9 push esi
00dee8da mov esi ecx
00dee8dc call 0xe9b2a0
00dee8e1 test byte ptr [ebp + 8] 1
00dee8e5 je 0xdee8f4
00dee8e7 push 0x4a10
00dee8ec push esi
00dee8ed call 0xe52e8d
00dee8f2 pop ecx
00dee8f3 pop ecx
00dee8f4 mov eax esi
00dee8f6 pop esi
00dee8f7 pop ebp
00dee8f8 ret 4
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
