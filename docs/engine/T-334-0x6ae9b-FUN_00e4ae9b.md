# FUN_00e4ae9b (0x6ae9b)

- Ticket: T-334
- RVA: `0x6ae9b` / VA: `0xe4ae9b`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 24 bytes, decoded 24 bytes, 10 instructions
- Body SHA256: `dae074579a6b7019686703e4d3bd95d6892ca9913deada42b743db4c83f55f5a`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-334-0x6ae9b.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x6ae9b.txt`

<!-- procedure-contracts: 0x6ae9b -->

## Observed static contract
- Direct callees observed: 0x6aeb3 (FUN_00e4aeb3)
- Direct callers observed (1 total): 0x6aba3 (FUN_00e4ab69)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: push:2, and:2, mov:1, cmp:1, je:1, call:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xe4aeaa, 0xe4aeb3

## Supported behavioral claims
This body a 10-instruction body over 24 retained bytes with 1 observed direct callers. Mnemonic profile: push:2, and:2, mov:1, cmp:1, je:1, call:1, pop:1, ret:1. Branch census: {"calls_direct": 1, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x6aeb3 (FUN_00e4aeb3). Direct callers (sample): 0x6aba3 (FUN_00e4ab69). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x6ae9b; no runtime behavior is claimed.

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
00e4ae9b push esi
00e4ae9c mov esi ecx
00e4ae9e cmp dword ptr [esi] 0
00e4aea1 je 0xe4aeaa
00e4aea3 push dword ptr [esi]
00e4aea5 call 0xe4aeb3
00e4aeaa and dword ptr [esi] 0
00e4aead and dword ptr [esi + 4] 0
00e4aeb1 pop esi
00e4aeb2 ret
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
