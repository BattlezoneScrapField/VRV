# `scalar_deleting_destructor' (0xf3fa)

- Ticket: T-334
- RVA: `0xf3fa` / VA: `0xdef3fa`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 34 bytes, decoded 34 bytes, 16 instructions
- Body SHA256: `1b6d869ee0d15cab557056ab255bf812674eb177423ee12cc0fc1da812b5556b`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-334-0xf3fa.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xf3fa.txt`

<!-- procedure-contracts: 0xf3fa -->

## Observed static contract
- Direct callees observed: 0xc4b89 (FUN_00ea4b89), 0x72e8d (FUN_00e52e8d)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: push:4, pop:4, mov:3, call:2, test:1, je:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xea4b89, 0xdef415, 0xe52e8d

## Supported behavioral claims
This body a 16-instruction body over 34 retained bytes with 0 observed direct callers. Mnemonic profile: push:4, pop:4, mov:3, call:2, test:1, je:1, ret:1. Branch census: {"calls_direct": 2, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0xc4b89 (FUN_00ea4b89), 0x72e8d (FUN_00e52e8d). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xf3fa; no runtime behavior is claimed.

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
00def3fa push ebp
00def3fb mov ebp esp
00def3fd push esi
00def3fe mov esi ecx
00def400 call 0xea4b89
00def405 test byte ptr [ebp + 8] 1
00def409 je 0xdef415
00def40b push 0x64
00def40d push esi
00def40e call 0xe52e8d
00def413 pop ecx
00def414 pop ecx
00def415 mov eax esi
00def417 pop esi
00def418 pop ebp
00def419 ret 4
```

## Acceptance
The per-RVA result in [acceptance-t334.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t334.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-334` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
