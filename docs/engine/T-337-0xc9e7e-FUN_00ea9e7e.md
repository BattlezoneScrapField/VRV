# FUN_00ea9e7e (0xc9e7e)

- Ticket: T-337
- RVA: `0xc9e7e` / VA: `0xea9e7e`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 79 bytes, decoded 79 bytes, 24 instructions
- Body SHA256: `4b73a9cfe3b919b740f87512dcd73c98a74c07dc3e514ba478bb2a7ae56a89d5`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0xc9e7e.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xc9e7e.txt`

<!-- procedure-contracts: 0xc9e7e -->

## Observed static contract
- Direct callees observed: 0xc9b4f (FUN_00ea9b4f), 0xe6af8 (FUN_00ec6af8)
- Direct callers observed (2 total): 0xf74a (FUN_00def744), 0xf78e (FUN_00def788)
- Branch census: `{"calls_direct": 2, "returns": 1}`
- Mnemonic profile: mov:10, push:6, call:2, pop:2, xor:1, lea:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x111e276, 0x123c034, 0x118ace8, 0xea9b4f, 0xec6af8

## Supported behavioral claims
This body a 24-instruction body over 79 retained bytes with 2 observed direct callers. Mnemonic profile: mov:10, push:6, call:2, pop:2, xor:1, lea:1, leave:1, ret:1. Branch census: {"calls_direct": 2, "returns": 1}. Resolved callees (sample): 0xc9b4f (FUN_00ea9b4f), 0xe6af8 (FUN_00ec6af8). Direct callers (sample): 0xf74a (FUN_00def744), 0xf78e (FUN_00def788). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xc9e7e; no runtime behavior is claimed.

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
00ea9e7e push ebp
00ea9e7f mov ebp esp
00ea9e81 push -1
00ea9e83 push 0x111e276
00ea9e88 mov eax dword ptr fs:[0]
00ea9e8e push eax
00ea9e8f push esi
00ea9e90 mov eax dword ptr [0x123c034]
00ea9e95 xor eax ebp
00ea9e97 push eax
00ea9e98 lea eax [ebp - 0xc]
00ea9e9b mov dword ptr fs:[0] eax
00ea9ea1 mov esi ecx
00ea9ea3 mov dword ptr [esi] 0x118ace8
00ea9ea9 call 0xea9b4f
00ea9eae mov ecx esi
00ea9eb0 mov dword ptr [esi + 0x11c] 0x13
00ea9eba call 0xec6af8
00ea9ebf mov ecx dword ptr [ebp - 0xc]
00ea9ec2 mov dword ptr fs:[0] ecx
00ea9ec9 pop ecx
00ea9eca pop esi
00ea9ecb leave
00ea9ecc ret
```

## Acceptance
The per-RVA result in [acceptance-t337.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t337.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-337` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
