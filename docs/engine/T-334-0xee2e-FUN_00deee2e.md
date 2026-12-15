# FUN_00deee2e (0xee2e)

- Ticket: T-334
- RVA: `0xee2e` / VA: `0xdeee2e`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 34 bytes, decoded 34 bytes, 11 instructions
- Body SHA256: `1a125eacf13a08b644f6bfdda45a50907981389b9a18b86f951e2739f03d30d6`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-334-0xee2e.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xee2e.txt`

<!-- procedure-contracts: 0xee2e -->

## Observed static contract
- Direct callees observed: 0x72e8d (FUN_00e52e8d)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: push:2, pop:2, and:2, mov:1, test:1, je:1, call:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xdeee41, 0xe52e8d

## Supported behavioral claims
This body a 11-instruction body over 34 retained bytes with 0 observed direct callers. Mnemonic profile: push:2, pop:2, and:2, mov:1, test:1, je:1, call:1, ret:1. Branch census: {"calls_direct": 1, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x72e8d (FUN_00e52e8d). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xee2e; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 11 instructions)
```asm
00deee2e mov eax dword ptr [0x14ad35c]
00deee33 test eax eax
00deee35 je 0xdeee41
00deee37 push 8
00deee39 push eax
00deee3a call 0xe52e8d
00deee3f pop ecx
00deee40 pop ecx
00deee41 and dword ptr [0x14ad35c] 0
00deee48 and dword ptr [0x14ad360] 0
00deee4f ret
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
