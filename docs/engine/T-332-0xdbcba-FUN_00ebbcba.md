# FUN_00ebbcba (0xdbcba)

- Ticket: T-332
- RVA: `0xdbcba` / VA: `0xebbcba`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 91 bytes, decoded 91 bytes, 28 instructions
- Body SHA256: `a219c704aca2632a922eefb9d57ce057eae17d53d3a93e7aab2f3605d4f918fc`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-332-0xdbcba.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xdbcba.txt`

<!-- procedure-contracts: 0xdbcba -->

## Observed static contract
- Direct callees observed: 0x1568dc (FUN_00f368dc), 0xdbbd4 (FUN_00ebbbd4), 0xe6af8 (FUN_00ec6af8)
- Direct callers observed (1 total): 0x10b84 (FUN_00df0b7e)
- Branch census: `{"calls_direct": 3, "returns": 1}`
- Mnemonic profile: mov:12, push:7, call:3, pop:2, xor:1, lea:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x111eb8d, 0x123c034, 0x118de1c, 0xf368dc, 0xebbbd4, 0xec6af8

## Supported behavioral claims
This body a 28-instruction body over 91 retained bytes with 1 observed direct callers. Mnemonic profile: mov:12, push:7, call:3, pop:2, xor:1, lea:1, leave:1, ret:1. Branch census: {"calls_direct": 3, "returns": 1}. Resolved callees (sample): 0x1568dc (FUN_00f368dc), 0xdbbd4 (FUN_00ebbbd4), 0xe6af8 (FUN_00ec6af8). Direct callers (sample): 0x10b84 (FUN_00df0b7e). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xdbcba; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 28 instructions)
```asm
00ebbcba push ebp
00ebbcbb mov ebp esp
00ebbcbd push -1
00ebbcbf push 0x111eb8d
00ebbcc4 mov eax dword ptr fs:[0]
00ebbcca push eax
00ebbccb push esi
00ebbccc mov eax dword ptr [0x123c034]
00ebbcd1 xor eax ebp
00ebbcd3 push eax
00ebbcd4 lea eax [ebp - 0xc]
00ebbcd7 mov dword ptr fs:[0] eax
00ebbcdd mov esi ecx
00ebbcdf mov ecx dword ptr [esi + 0x14]
00ebbce2 push 0
00ebbce4 mov dword ptr [esi] 0x118de1c
00ebbcea call 0xf368dc
00ebbcef mov ecx esi
00ebbcf1 call 0xebbbd4
00ebbcf6 mov ecx esi
00ebbcf8 mov dword ptr [esi + 0x11c] 0x13
00ebbd02 call 0xec6af8
00ebbd07 mov ecx dword ptr [ebp - 0xc]
00ebbd0a mov dword ptr fs:[0] ecx
00ebbd11 pop ecx
00ebbd12 pop esi
00ebbd13 leave
00ebbd14 ret
```

## Acceptance
The per-RVA result in [acceptance-t332.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t332.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-332` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
