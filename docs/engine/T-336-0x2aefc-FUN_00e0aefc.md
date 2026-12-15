# FUN_00e0aefc (0x2aefc)

- Ticket: T-336
- RVA: `0x2aefc` / VA: `0xe0aefc`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 27 bytes, decoded 27 bytes, 10 instructions
- Body SHA256: `4f7e2d599cf04cbb792a97d5da5dfcd1f41104392c5d0af556af24fbafe1ef29`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0x2aefc.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2aefc.txt`

<!-- procedure-contracts: 0x2aefc -->

## Observed static contract
- Direct callees observed: 0x72e8d (FUN_00e52e8d)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "calls_indirect": 1, "returns": 1}`
- Mnemonic profile: push:4, call:2, mov:1, add:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x1133770, 0xe52e8d

## Supported behavioral claims
This body a 10-instruction body over 27 retained bytes with 0 observed direct callers. Mnemonic profile: push:4, call:2, mov:1, add:1, pop:1, ret:1. Branch census: {"calls_direct": 1, "calls_indirect": 1, "returns": 1}. Resolved callees (sample): 0x72e8d (FUN_00e52e8d). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x2aefc; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 10 instructions)
```asm
00e0aefc push esi
00e0aefd mov esi ecx
00e0aeff push dword ptr [esi + 0xc]
00e0af02 call dword ptr [0x1133770]
00e0af08 push 1
00e0af0a push dword ptr [esi + 8]
00e0af0d call 0xe52e8d
00e0af12 add esp 0xc
00e0af15 pop esi
00e0af16 ret
```

## Acceptance
The per-RVA result in [acceptance-t336.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t336.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-336` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
