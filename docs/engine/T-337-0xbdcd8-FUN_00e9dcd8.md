# FUN_00e9dcd8 (0xbdcd8)

- Ticket: T-337
- RVA: `0xbdcd8` / VA: `0xe9dcd8`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 79 bytes, decoded 79 bytes, 24 instructions
- Body SHA256: `496e723a6ed57476fc1592c391aa76dfd89db6286993e1e0823b2ea5c45174f3`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0xbdcd8.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xbdcd8.txt`

<!-- procedure-contracts: 0xbdcd8 -->

## Observed static contract
- Direct callees observed: 0xbdb7e (FUN_00e9db7e), 0xe6af8 (FUN_00ec6af8)
- Direct callers observed (1 total): 0xead6 (FUN_00deead0)
- Branch census: `{"calls_direct": 2, "returns": 1}`
- Mnemonic profile: mov:10, push:6, call:2, pop:2, xor:1, lea:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x111d956, 0x123c034, 0x1188e64, 0xe9db7e, 0xec6af8

## Supported behavioral claims
This body a 24-instruction body over 79 retained bytes with 1 observed direct callers. Mnemonic profile: mov:10, push:6, call:2, pop:2, xor:1, lea:1, leave:1, ret:1. Branch census: {"calls_direct": 2, "returns": 1}. Resolved callees (sample): 0xbdb7e (FUN_00e9db7e), 0xe6af8 (FUN_00ec6af8). Direct callers (sample): 0xead6 (FUN_00deead0). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xbdcd8; no runtime behavior is claimed.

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
00e9dcd8 push ebp
00e9dcd9 mov ebp esp
00e9dcdb push -1
00e9dcdd push 0x111d956
00e9dce2 mov eax dword ptr fs:[0]
00e9dce8 push eax
00e9dce9 push esi
00e9dcea mov eax dword ptr [0x123c034]
00e9dcef xor eax ebp
00e9dcf1 push eax
00e9dcf2 lea eax [ebp - 0xc]
00e9dcf5 mov dword ptr fs:[0] eax
00e9dcfb mov esi ecx
00e9dcfd mov dword ptr [esi] 0x1188e64
00e9dd03 call 0xe9db7e
00e9dd08 mov ecx esi
00e9dd0a mov dword ptr [esi + 0x11c] 0x13
00e9dd14 call 0xec6af8
00e9dd19 mov ecx dword ptr [ebp - 0xc]
00e9dd1c mov dword ptr fs:[0] ecx
00e9dd23 pop ecx
00e9dd24 pop esi
00e9dd25 leave
00e9dd26 ret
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
