# FUN_00ecb4ca (0xeb4ca)

- Ticket: T-337
- RVA: `0xeb4ca` / VA: `0xecb4ca`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 79 bytes, decoded 79 bytes, 24 instructions
- Body SHA256: `9c067f743fdd1716a1acc28d2a278f37603415ba6d802e4ebce389608e56bd83`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0xeb4ca.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xeb4ca.txt`

<!-- procedure-contracts: 0xeb4ca -->

## Observed static contract
- Direct callees observed: 0xe6042 (FUN_00ec6042), 0xe6af8 (FUN_00ec6af8)
- Direct callers observed (1 total): 0x11d16 (FUN_00df1d10)
- Branch census: `{"calls_direct": 2, "returns": 1}`
- Mnemonic profile: mov:10, push:6, call:2, pop:2, xor:1, lea:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x111f49c, 0x123c034, 0x118fd5c, 0xec6042, 0xec6af8

## Supported behavioral claims
This body a 24-instruction body over 79 retained bytes with 1 observed direct callers. Mnemonic profile: mov:10, push:6, call:2, pop:2, xor:1, lea:1, leave:1, ret:1. Branch census: {"calls_direct": 2, "returns": 1}. Resolved callees (sample): 0xe6042 (FUN_00ec6042), 0xe6af8 (FUN_00ec6af8). Direct callers (sample): 0x11d16 (FUN_00df1d10). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xeb4ca; no runtime behavior is claimed.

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
00ecb4ca push ebp
00ecb4cb mov ebp esp
00ecb4cd push -1
00ecb4cf push 0x111f49c
00ecb4d4 mov eax dword ptr fs:[0]
00ecb4da push eax
00ecb4db push esi
00ecb4dc mov eax dword ptr [0x123c034]
00ecb4e1 xor eax ebp
00ecb4e3 push eax
00ecb4e4 lea eax [ebp - 0xc]
00ecb4e7 mov dword ptr fs:[0] eax
00ecb4ed mov esi ecx
00ecb4ef mov dword ptr [esi] 0x118fd5c
00ecb4f5 call 0xec6042
00ecb4fa mov ecx esi
00ecb4fc mov dword ptr [esi + 0x11c] 0x13
00ecb506 call 0xec6af8
00ecb50b mov ecx dword ptr [ebp - 0xc]
00ecb50e mov dword ptr fs:[0] ecx
00ecb515 pop ecx
00ecb516 pop esi
00ecb517 leave
00ecb518 ret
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
