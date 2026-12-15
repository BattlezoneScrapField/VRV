# FUN_00e0af6e (0x2af6e)

- Ticket: T-336
- RVA: `0x2af6e` / VA: `0xe0af6e`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 40 bytes, decoded 40 bytes, 15 instructions
- Body SHA256: `86ed1c9d90235ea844d1c4f93fb6a5a5c331557141151a8dc5b1bd9c3585943e`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0x2af6e.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2af6e.txt`

<!-- procedure-contracts: 0x2af6e -->

## Observed static contract
- Direct callees observed: 0x2b3bc (FUN_00e0b3bc), 0x72e8d (FUN_00e52e8d)
- Direct callers observed (4 total): 0x1e1bc9 (FUN_00fc0dfc), 0x1e1e1a (FUN_00fc1c1f), 0x1e416c (FUN_00fc3c0c), 0x1e7417 (FUN_00fc693d)
- Branch census: `{"calls_direct": 2, "calls_indirect": 1, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: push:5, call:3, mov:2, test:1, je:1, add:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xe0af7e, 0xe0b3bc, 0x1133770, 0xe52e8d

## Supported behavioral claims
This body a 15-instruction body over 40 retained bytes with 4 observed direct callers. Mnemonic profile: push:5, call:3, mov:2, test:1, je:1, add:1, pop:1, ret:1. Branch census: {"calls_direct": 2, "calls_indirect": 1, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x2b3bc (FUN_00e0b3bc), 0x72e8d (FUN_00e52e8d). Direct callers (sample): 0x1e1bc9 (FUN_00fc0dfc), 0x1e1e1a (FUN_00fc1c1f), 0x1e416c (FUN_00fc3c0c), 0x1e7417 (FUN_00fc693d). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x2af6e; no runtime behavior is claimed.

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
00e0af6e push esi
00e0af6f mov esi ecx
00e0af71 mov ecx dword ptr [esi + 0x14]
00e0af74 test ecx ecx
00e0af76 je 0xe0af7e
00e0af78 push ecx
00e0af79 call 0xe0b3bc
00e0af7e push dword ptr [esi + 0x20]
00e0af81 call dword ptr [0x1133770]
00e0af87 push 1
00e0af89 push dword ptr [esi + 0x1c]
00e0af8c call 0xe52e8d
00e0af91 add esp 0xc
00e0af94 pop esi
00e0af95 ret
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
