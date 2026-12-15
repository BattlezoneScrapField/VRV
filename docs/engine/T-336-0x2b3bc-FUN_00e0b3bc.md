# FUN_00e0b3bc (0x2b3bc)

- Ticket: T-336
- RVA: `0x2b3bc` / VA: `0xe0b3bc`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 77 bytes, decoded 77 bytes, 33 instructions
- Body SHA256: `a327c6c6663b90e2fdb6facec7c0abf83acdbb3ce33a783ba5a6da8ea65c50c2`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0x2b3bc.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2b3bc.txt`

<!-- procedure-contracts: 0x2b3bc -->

## Observed static contract
- Direct callees observed: 0x72e8d (FUN_00e52e8d), 0x72e8d (FUN_00e52e8d)
- Direct callers observed (1 total): 0x2af79 (FUN_00e0af6e)
- Branch census: `{"calls_direct": 2, "calls_indirect": 1, "jumps_conditional": 5, "returns": 1}`
- Mnemonic profile: push:7, mov:7, test:3, je:3, call:3, pop:3, cmp:2, jne:2, and:1, add:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xe0b3ee, 0xe0b3e0, 0x1133770, 0xe0b3c8, 0xe0b3ed, 0xe0b3ed, 0xe52e8d, 0xe52e8d

## Supported behavioral claims
This body a 33-instruction body over 77 retained bytes with 1 observed direct callers. Mnemonic profile: push:7, mov:7, test:3, je:3, call:3, pop:3, cmp:2, jne:2. Branch census: {"calls_direct": 2, "calls_indirect": 1, "jumps_conditional": 5, "returns": 1}. Resolved callees (sample): 0x72e8d (FUN_00e52e8d), 0x72e8d (FUN_00e52e8d). Direct callers (sample): 0x2af79 (FUN_00e0af6e). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x2b3bc; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 33 instructions)
```asm
00e0b3bc push esi
00e0b3bd mov esi ecx
00e0b3bf mov eax dword ptr [esi]
00e0b3c1 test eax eax
00e0b3c3 je 0xe0b3ee
00e0b3c5 push edi
00e0b3c6 mov edi eax
00e0b3c8 cmp eax dword ptr [esi + 8]
00e0b3cb je 0xe0b3e0
00e0b3cd mov edi dword ptr [eax + 8]
00e0b3d0 push eax
00e0b3d1 call dword ptr [0x1133770]
00e0b3d7 mov dword ptr [esi] edi
00e0b3d9 mov eax edi
00e0b3db pop ecx
00e0b3dc test edi edi
00e0b3de jne 0xe0b3c8
00e0b3e0 test edi edi
00e0b3e2 je 0xe0b3ed
00e0b3e4 cmp edi dword ptr [esi + 8]
00e0b3e7 jne 0xe0b3ed
00e0b3e9 and dword ptr [edi + 4] 0
00e0b3ed pop edi
00e0b3ee push 1
00e0b3f0 push dword ptr [esi + 0x10]
00e0b3f3 call 0xe52e8d
00e0b3f8 push 0x14
00e0b3fa push esi
00e0b3fb call 0xe52e8d
00e0b400 add esp 0x10
00e0b403 mov eax esi
00e0b405 pop esi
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
