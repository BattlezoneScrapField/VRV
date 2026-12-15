# FUN_00eaa5dc (0xca5dc)

- Ticket: T-336
- RVA: `0xca5dc` / VA: `0xeaa5dc`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 73 bytes, decoded 73 bytes, 24 instructions
- Body SHA256: `d59b682b60910be1879c739add62bdfa74fb28f86e27350f82b00e659063c941`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0xca5dc.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xca5dc.txt`

<!-- procedure-contracts: 0xca5dc -->

## Observed static contract
- Direct callees observed: 0xe0cbe (FUN_00ec0cbe), 0xe0c79 (~ExternalContextBase)
- Direct callers observed (8 total): 0xf7c6 (FUN_00def7c0), 0xaa3d4 (FUN_00e8a39e), 0xc1dc7 (FUN_00ea1d91), 0xca10a (FUN_00eaa0d4), 0xcbd57 (FUN_00eabd21), 0xdcf1a (FUN_00ebcee4), 0xdd401 (FUN_00ebd3cb), 0xed3ca (FUN_00ecd394)
- Branch census: `{"calls_direct": 2, "returns": 1}`
- Mnemonic profile: mov:9, push:6, call:2, pop:2, xor:1, lea:1, and:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x111e2f2, 0x123c034, 0x118aee8, 0xec0cbe, 0xec0c79

## Supported behavioral claims
This body a 24-instruction body over 73 retained bytes with 8 observed direct callers. Mnemonic profile: mov:9, push:6, call:2, pop:2, xor:1, lea:1, and:1, leave:1. Branch census: {"calls_direct": 2, "returns": 1}. Resolved callees (sample): 0xe0cbe (FUN_00ec0cbe), 0xe0c79 (~ExternalContextBase). Direct callers (sample): 0xf7c6 (FUN_00def7c0), 0xaa3d4 (FUN_00e8a39e), 0xc1dc7 (FUN_00ea1d91), 0xca10a (FUN_00eaa0d4), 0xcbd57 (FUN_00eabd21), 0xdcf1a (FUN_00ebcee4). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xca5dc; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 24 instructions)
```asm
00eaa5dc push ebp
00eaa5dd mov ebp esp
00eaa5df push -1
00eaa5e1 push 0x111e2f2
00eaa5e6 mov eax dword ptr fs:[0]
00eaa5ec push eax
00eaa5ed push esi
00eaa5ee mov eax dword ptr [0x123c034]
00eaa5f3 xor eax ebp
00eaa5f5 push eax
00eaa5f6 lea eax [ebp - 0xc]
00eaa5f9 mov dword ptr fs:[0] eax
00eaa5ff mov esi ecx
00eaa601 mov dword ptr [esi] 0x118aee8
00eaa607 call 0xec0cbe
00eaa60c and dword ptr [esi + 0x20] 0
00eaa610 mov ecx esi
00eaa612 call 0xec0c79
00eaa617 mov ecx dword ptr [ebp - 0xc]
00eaa61a mov dword ptr fs:[0] ecx
00eaa621 pop ecx
00eaa622 pop esi
00eaa623 leave
00eaa624 ret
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
