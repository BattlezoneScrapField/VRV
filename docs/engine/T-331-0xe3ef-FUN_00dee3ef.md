# FUN_00dee3ef (0xe3ef)

- Ticket: T-331
- RVA: `0xe3ef` / VA: `0xdee3ef`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 43 bytes, decoded 43 bytes, 17 instructions
- Body SHA256: `15e17dd1e651e72b705ab22ee7074aafbb16aa06d39551b2efc96bed0666b311`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-331-0xe3ef.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xe3ef.txt`

<!-- procedure-contracts: 0xe3ef -->

## Observed static contract
- Direct callees observed: 0x161387 (FUN_00f41387), 0x72e8d (FUN_00e52e8d)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: push:4, mov:4, pop:4, call:2, test:1, je:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x119d538, 0xf41387, 0xdee413, 0xe52e8d

## Supported behavioral claims
This body a 17-instruction body over 43 retained bytes with 0 observed direct callers. Mnemonic profile: push:4, mov:4, pop:4, call:2, test:1, je:1, ret:1. Branch census: {"calls_direct": 2, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x161387 (FUN_00f41387), 0x72e8d (FUN_00e52e8d). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xe3ef; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 17 instructions)
```asm
00dee3ef push ebp
00dee3f0 mov ebp esp
00dee3f2 push esi
00dee3f3 mov esi ecx
00dee3f5 mov dword ptr [esi] 0x119d538
00dee3fb call 0xf41387
00dee400 test byte ptr [ebp + 8] 1
00dee404 je 0xdee413
00dee406 push 0x4600
00dee40b push esi
00dee40c call 0xe52e8d
00dee411 pop ecx
00dee412 pop ecx
00dee413 mov eax esi
00dee415 pop esi
00dee416 pop ebp
00dee417 ret 4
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
