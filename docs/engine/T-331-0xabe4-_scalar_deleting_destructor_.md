# `scalar_deleting_destructor' (0xabe4)

- Ticket: T-331
- RVA: `0xabe4` / VA: `0xdeabe4`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 34 bytes, decoded 34 bytes, 16 instructions
- Body SHA256: `afe35f9aea1a582450646e52ab79adc90b484ea8e554b817511e9a211961c734`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-331-0xabe4.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xabe4.txt`

<!-- procedure-contracts: 0xabe4 -->

## Observed static contract
- Direct callees observed: 0x9f30a (FUN_00e7f30a), 0x72e8d (FUN_00e52e8d)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: push:4, pop:4, mov:3, call:2, test:1, je:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xe7f30a, 0xdeabff, 0xe52e8d

## Supported behavioral claims
This body a 16-instruction body over 34 retained bytes with 0 observed direct callers. Mnemonic profile: push:4, pop:4, mov:3, call:2, test:1, je:1, ret:1. Branch census: {"calls_direct": 2, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x9f30a (FUN_00e7f30a), 0x72e8d (FUN_00e52e8d). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xabe4; no runtime behavior is claimed.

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
00deabe4 push ebp
00deabe5 mov ebp esp
00deabe7 push esi
00deabe8 mov esi ecx
00deabea call 0xe7f30a
00deabef test byte ptr [ebp + 8] 1
00deabf3 je 0xdeabff
00deabf5 push 0x64
00deabf7 push esi
00deabf8 call 0xe52e8d
00deabfd pop ecx
00deabfe pop ecx
00deabff mov eax esi
00deac01 pop esi
00deac02 pop ebp
00deac03 ret 4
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
