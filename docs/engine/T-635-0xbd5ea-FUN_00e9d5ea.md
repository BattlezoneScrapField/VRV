# FUN_00e9d5ea (0xbd5ea)

- Ticket: T-635
- RVA: `0xbd5ea` / VA: `0xe9d5ea`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 59 bytes, decoded 59 bytes, 22 instructions
- Body SHA256: `c7bf6fbc46a07faf4e027871ab285256eb44331a0255712382d33432b2616ebb`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-635-0xbd5ea.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xbd5ea.txt`

<!-- procedure-contracts: 0xbd5ea -->

## Observed static contract
- Direct callees observed: 0xe6ab8 (FUN_00ec6ab8)
- Direct callers observed (1 total): 0xbd662 (unnamed)
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: push:5, mov:5, pop:3, and:3, call:1, xor:1, lea:1, rep stosd:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xec6ab8, 0x1188b30

## Supported behavioral claims
A 22-instruction body over 59 retained bytes with 1 observed direct caller. Mnemonic profile: push:5, mov:5, pop:3, and:3, call:1, xor:1, lea:1, rep stosd:1, leave:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0xe6ab8 (FUN_00ec6ab8). Direct callers (sample): 0xbd662 (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xbd5ea; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 22 instructions)
```asm
00e9d5ea push ebp
00e9d5eb mov ebp esp
00e9d5ed push ecx
00e9d5ee push esi
00e9d5ef mov esi ecx
00e9d5f1 push edi
00e9d5f2 mov dword ptr [ebp - 4] esi
00e9d5f5 call 0xec6ab8
00e9d5fa push 9
00e9d5fc xor eax eax
00e9d5fe mov dword ptr [esi] 0x1188b30
00e9d604 pop ecx
00e9d605 lea edi [esi + 0x158]
00e9d60b rep stosd dword ptr es:[edi] eax
00e9d60d and dword ptr [esi + 0x17c] eax
00e9d613 and dword ptr [esi + 0x180] eax
00e9d619 and dword ptr [esi + 0x184] eax
00e9d61f mov eax esi
00e9d621 pop edi
00e9d622 pop esi
00e9d623 leave
00e9d624 ret
```

## Acceptance
The per-RVA result in [acceptance-t635.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t635.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-635` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
