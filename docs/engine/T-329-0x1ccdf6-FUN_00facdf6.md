# FUN_00facdf6 (0x1ccdf6)

- Ticket: T-329
- RVA: `0x1ccdf6` / VA: `0xfacdf6`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 40 bytes, decoded 40 bytes, 14 instructions
- Body SHA256: `36801c6c365205885456e31a49000d81ece1a327db990a9e8e2576944e33948d`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-329-0x1ccdf6.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1ccdf6.txt`

<!-- procedure-contracts: 0x1ccdf6 -->

## Observed static contract
- Direct callees observed: 0x1e0187 (FUN_00fc0187), 0x1cfb15 (FUN_00fafb15)
- Direct callers observed (1 total): 0x1c7fb1 (unnamed)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 2, "returns": 1}`
- Mnemonic profile: mov:2, call:2, push:2, pop:2, cmp:1, je:1, test:1, js:1, xor:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xface1d, 0x123d9e5, 0xfc0187, 0xface1d, 0xfafb15

## Supported behavioral claims
This body a 14-instruction body over 40 retained bytes with 1 observed direct callers. Mnemonic profile: mov:2, call:2, push:2, pop:2, cmp:1, je:1, test:1, js:1. Branch census: {"calls_direct": 2, "jumps_conditional": 2, "returns": 1}. Resolved callees (sample): 0x1e0187 (FUN_00fc0187), 0x1cfb15 (FUN_00fafb15). Direct callers (sample): 0x1c7fb1 (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1ccdf6; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 14 instructions)
```asm
00facdf6 cmp byte ptr [0x129aa0d] 0
00facdfd je 0xface1d
00facdff mov cl byte ptr [0x123d9e5]
00face05 call 0xfc0187
00face0a test eax eax
00face0c js 0xface1d
00face0e push 0
00face10 push 0
00face12 xor edx edx
00face14 mov ecx eax
00face16 call 0xfafb15
00face1b pop ecx
00face1c pop ecx
00face1d ret
```

## Acceptance
The per-RVA result in [acceptance-t329.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t329.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-329` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
