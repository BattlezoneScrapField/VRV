# FUN_00ecb91e (0xeb91e)

- Ticket: T-337
- RVA: `0xeb91e` / VA: `0xecb91e`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 79 bytes, decoded 79 bytes, 24 instructions
- Body SHA256: `39bb8de75df6bc0ad348072ec3378a12c7936e5c537dd4be1b5e5c9adf8aa116`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0xeb91e.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xeb91e.txt`

<!-- procedure-contracts: 0xeb91e -->

## Observed static contract
- Direct callees observed: 0xeb8b9 (FUN_00ecb8b9), 0xe6af8 (FUN_00ec6af8)
- Direct callers observed (1 total): 0x11c33 (FUN_00df1c2d)
- Branch census: `{"calls_direct": 2, "returns": 1}`
- Mnemonic profile: mov:10, push:6, call:2, pop:2, xor:1, lea:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x111f4f5, 0x123c034, 0x119013c, 0xecb8b9, 0xec6af8

## Supported behavioral claims
This body a 24-instruction body over 79 retained bytes with 1 observed direct callers. Mnemonic profile: mov:10, push:6, call:2, pop:2, xor:1, lea:1, leave:1, ret:1. Branch census: {"calls_direct": 2, "returns": 1}. Resolved callees (sample): 0xeb8b9 (FUN_00ecb8b9), 0xe6af8 (FUN_00ec6af8). Direct callers (sample): 0x11c33 (FUN_00df1c2d). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xeb91e; no runtime behavior is claimed.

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
00ecb91e push ebp
00ecb91f mov ebp esp
00ecb921 push -1
00ecb923 push 0x111f4f5
00ecb928 mov eax dword ptr fs:[0]
00ecb92e push eax
00ecb92f push esi
00ecb930 mov eax dword ptr [0x123c034]
00ecb935 xor eax ebp
00ecb937 push eax
00ecb938 lea eax [ebp - 0xc]
00ecb93b mov dword ptr fs:[0] eax
00ecb941 mov esi ecx
00ecb943 mov dword ptr [esi] 0x119013c
00ecb949 call 0xecb8b9
00ecb94e mov ecx esi
00ecb950 mov dword ptr [esi + 0x11c] 0x13
00ecb95a call 0xec6af8
00ecb95f mov ecx dword ptr [ebp - 0xc]
00ecb962 mov dword ptr fs:[0] ecx
00ecb969 pop ecx
00ecb96a pop esi
00ecb96b leave
00ecb96c ret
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
