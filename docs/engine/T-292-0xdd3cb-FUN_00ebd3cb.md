# FUN_00ebd3cb (0xdd3cb)

- Ticket: T-292
- RVA: `0xdd3cb` / VA: `0xebd3cb`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 73 bytes, decoded 73 bytes, 24 instructions
- Body SHA256: `2d54a45465289a3d2c64b0138542d74f4892a2b86835036b94bb1e9de18891c7`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-292-0xdd3cb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xdd3cb.txt`

<!-- procedure-contracts: 0xdd3cb -->

## Observed static contract
- Direct callees observed: 0xe0cbe (FUN_00ec0cbe), 0xca5dc (FUN_00eaa5dc)
- Direct callers observed (1 total): 0x10cae (FUN_00df0ca8)
- Branch census: `{"calls_direct": 2, "returns": 1}`
- Mnemonic profile: mov:9, push:6, call:2, pop:2, xor:1, lea:1, and:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x111edb8, 0x123c034, 0x118e174, 0xec0cbe, 0xeaa5dc

## Supported behavioral claims
This body a 24-instruction body over 73 retained bytes with 1 observed direct callers. Mnemonic profile: mov:9, push:6, call:2, pop:2, xor:1, lea:1, and:1, leave:1. Branch census: {"calls_direct": 2, "returns": 1}. Resolved callees (sample): 0xe0cbe (FUN_00ec0cbe), 0xca5dc (FUN_00eaa5dc). Direct callers (sample): 0x10cae (FUN_00df0ca8). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xdd3cb; no runtime behavior is claimed.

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
00ebd3cb push ebp
00ebd3cc mov ebp esp
00ebd3ce push -1
00ebd3d0 push 0x111edb8
00ebd3d5 mov eax dword ptr fs:[0]
00ebd3db push eax
00ebd3dc push esi
00ebd3dd mov eax dword ptr [0x123c034]
00ebd3e2 xor eax ebp
00ebd3e4 push eax
00ebd3e5 lea eax [ebp - 0xc]
00ebd3e8 mov dword ptr fs:[0] eax
00ebd3ee mov esi ecx
00ebd3f0 mov dword ptr [esi] 0x118e174
00ebd3f6 call 0xec0cbe
00ebd3fb and dword ptr [esi + 0x20] 0
00ebd3ff mov ecx esi
00ebd401 call 0xeaa5dc
00ebd406 mov ecx dword ptr [ebp - 0xc]
00ebd409 mov dword ptr fs:[0] ecx
00ebd410 pop ecx
00ebd411 pop esi
00ebd412 leave
00ebd413 ret
```

## Acceptance
The per-RVA result in [acceptance-t292.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t292.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-292` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
