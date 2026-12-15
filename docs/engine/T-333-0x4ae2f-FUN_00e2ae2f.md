# FUN_00e2ae2f (0x4ae2f)

- Ticket: T-333
- RVA: `0x4ae2f` / VA: `0xe2ae2f`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 48 bytes, decoded 48 bytes, 16 instructions
- Body SHA256: `51ea80b21249ddbe33a9ff4692b2d9d06e11cd40d4cc8047b1eac401e58a85fe`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0x4ae2f.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x4ae2f.txt`

<!-- procedure-contracts: 0x4ae2f -->

## Observed static contract
- Direct callees observed: 0x72ea4 (free)
- Direct callers observed (6 total): 0x2ad51a (FUN_0108d4b8), 0x2ad605 (FUN_0108d5f4), 0x2ad613 (FUN_0108d5f4), 0x2ad638 (FUN_0108d5f4), 0x2ae502 (FUN_0108e2b6), 0x2ae521 (FUN_0108e2b6)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 3, "returns": 1}`
- Mnemonic profile: cmp:3, and:3, push:2, pop:2, mov:1, je:1, ja:1, jne:1, call:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xe2ae5b, 0xe2ae48, 0xe2ae57, 0xe52ea4

## Supported behavioral claims
This body a 16-instruction body over 48 retained bytes with 6 observed direct callers. Mnemonic profile: cmp:3, and:3, push:2, pop:2, mov:1, je:1, ja:1, jne:1. Branch census: {"calls_direct": 1, "jumps_conditional": 3, "returns": 1}. Resolved callees (sample): 0x72ea4 (free). Direct callers (sample): 0x2ad51a (FUN_0108d4b8), 0x2ad605 (FUN_0108d5f4), 0x2ad613 (FUN_0108d5f4), 0x2ad638 (FUN_0108d5f4), 0x2ae502 (FUN_0108e2b6), 0x2ae521 (FUN_0108e2b6). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x4ae2f; no runtime behavior is claimed.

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
00e2ae2f push esi
00e2ae30 mov esi ecx
00e2ae32 cmp dword ptr [esi + 8] 0
00e2ae36 je 0xe2ae5b
00e2ae38 cmp dword ptr [esi + 8] 0x200
00e2ae3f ja 0xe2ae48
00e2ae41 cmp byte ptr [esp + 8] 0
00e2ae46 jne 0xe2ae57
00e2ae48 push dword ptr [esi]
00e2ae4a call 0xe52ea4
00e2ae4f and dword ptr [esi + 8] 0
00e2ae53 and dword ptr [esi] 0
00e2ae56 pop ecx
00e2ae57 and dword ptr [esi + 4] 0
00e2ae5b pop esi
00e2ae5c ret 0xc
```

## Acceptance
The per-RVA result in [acceptance-t333.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t333.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-333` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
