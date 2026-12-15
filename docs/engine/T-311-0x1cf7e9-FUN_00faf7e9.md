# FUN_00faf7e9 (0x1cf7e9)

- Ticket: T-311
- RVA: `0x1cf7e9` / VA: `0xfaf7e9`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 45 bytes, decoded 45 bytes, 15 instructions
- Body SHA256: `67b2f81dc239865579b482215bd01403afb618190a0d5d0ea9bdb8b693b62f85`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-311-0x1cf7e9.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1cf7e9.txt`

<!-- procedure-contracts: 0x1cf7e9 -->

## Observed static contract
- Direct callees observed: 0x33344a (FUN_0111344a), 0x33426b (FUN_0111426b), 0x1ccaf3 (FUN_00facaf3), 0x1c65ca (FUN_00fa65ca)
- Direct callers observed (6 total): 0x1c378a (FUN_00fa377b), 0x1c57c5 (FUN_00fa5766), 0x1c8183 (FUN_00fa808b), 0x1c9c3a (FUN_00fa8c86), 0x1caed8 (FUN_00faa792), 0x1cba70 (FUN_00fab7d3)
- Branch census: `{"calls_direct": 4, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: push:4, call:4, pop:2, mov:2, cmp:1, je:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x111344a, 0x111426b, 0xfacaf3, 0xfaf814, 0xfa65ca

## Supported behavioral claims
This body a 15-instruction body over 45 retained bytes with 6 observed direct callers. Mnemonic profile: push:4, call:4, pop:2, mov:2, cmp:1, je:1, ret:1. Branch census: {"calls_direct": 4, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x33344a (FUN_0111344a), 0x33426b (FUN_0111426b), 0x1ccaf3 (FUN_00facaf3), 0x1c65ca (FUN_00fa65ca). Direct callers (sample): 0x1c378a (FUN_00fa377b), 0x1c57c5 (FUN_00fa5766), 0x1c8183 (FUN_00fa808b), 0x1c9c3a (FUN_00fa8c86), 0x1caed8 (FUN_00faa792), 0x1cba70 (FUN_00fab7d3). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1cf7e9; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 15 instructions)
```asm
00faf7e9 push ecx
00faf7ea push dword ptr [0x129b920]
00faf7f0 call 0x111344a
00faf7f5 pop ecx
00faf7f6 mov ecx eax
00faf7f8 call 0x111426b
00faf7fd mov ecx eax
00faf7ff call 0xfacaf3
00faf804 cmp dword ptr [0x129a9b4] 0
00faf80b je 0xfaf814
00faf80d push eax
00faf80e push ecx
00faf80f call 0xfa65ca
00faf814 pop ecx
00faf815 ret
```

## Acceptance
The per-RVA result in [acceptance-t311.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t311.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-311` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
