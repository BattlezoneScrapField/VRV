# SetObjectiveOff (0xd8357)

- Ticket: T-331
- RVA: `0xd8357` / VA: `0xeb8357`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 26 bytes, decoded 26 bytes, 11 instructions
- Body SHA256: `5390fd94120061bb323f8b2132ddb207014a2b2aecb9aad1f1dec178efbc0dd5`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-331-0xd8357.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd8357.txt`

<!-- procedure-contracts: 0xd8357 -->

## Observed static contract
- Direct callees observed: 0x156c88 (FUN_00f36c88), 0x155399 (FUN_00f35399)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:3, push:2, call:2, test:1, je:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xf36c88, 0xeb836f, 0xf35399

## Supported behavioral claims
This body a 11-instruction body over 26 retained bytes with 0 observed direct callers. Mnemonic profile: mov:3, push:2, call:2, test:1, je:1, pop:1, ret:1. Branch census: {"calls_direct": 2, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x156c88 (FUN_00f36c88), 0x155399 (FUN_00f35399). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd8357; no runtime behavior is claimed.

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
00eb8357 push ebp
00eb8358 mov ebp esp
00eb835a mov ecx dword ptr [ebp + 8]
00eb835d call 0xf36c88
00eb8362 test eax eax
00eb8364 je 0xeb836f
00eb8366 push 0
00eb8368 mov ecx eax
00eb836a call 0xf35399
00eb836f pop ebp
00eb8370 ret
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
