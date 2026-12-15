# FUN_00ebaed9 (0xdaed9)

- Ticket: T-332
- RVA: `0xdaed9` / VA: `0xebaed9`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 91 bytes, decoded 91 bytes, 28 instructions
- Body SHA256: `72b522f2b81cc4c911708ab0e46562b9347d9c4e44328efb742b6328e8fb4bae`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-332-0xdaed9.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xdaed9.txt`

<!-- procedure-contracts: 0xdaed9 -->

## Observed static contract
- Direct callees observed: 0x1568dc (FUN_00f368dc), 0xdadf3 (FUN_00ebadf3), 0xe6af8 (FUN_00ec6af8)
- Direct callers observed (1 total): 0x10b0b (FUN_00df0b05)
- Branch census: `{"calls_direct": 3, "returns": 1}`
- Mnemonic profile: mov:12, push:7, call:3, pop:2, xor:1, lea:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x111eaee, 0x123c034, 0x118dc70, 0xf368dc, 0xebadf3, 0xec6af8

## Supported behavioral claims
This body a 28-instruction body over 91 retained bytes with 1 observed direct callers. Mnemonic profile: mov:12, push:7, call:3, pop:2, xor:1, lea:1, leave:1, ret:1. Branch census: {"calls_direct": 3, "returns": 1}. Resolved callees (sample): 0x1568dc (FUN_00f368dc), 0xdadf3 (FUN_00ebadf3), 0xe6af8 (FUN_00ec6af8). Direct callers (sample): 0x10b0b (FUN_00df0b05). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xdaed9; no runtime behavior is claimed.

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
00ebaed9 push ebp
00ebaeda mov ebp esp
00ebaedc push -1
00ebaede push 0x111eaee
00ebaee3 mov eax dword ptr fs:[0]
00ebaee9 push eax
00ebaeea push esi
00ebaeeb mov eax dword ptr [0x123c034]
00ebaef0 xor eax ebp
00ebaef2 push eax
00ebaef3 lea eax [ebp - 0xc]
00ebaef6 mov dword ptr fs:[0] eax
00ebaefc mov esi ecx
00ebaefe mov ecx dword ptr [esi + 0x14]
00ebaf01 push 0
00ebaf03 mov dword ptr [esi] 0x118dc70
00ebaf09 call 0xf368dc
00ebaf0e mov ecx esi
00ebaf10 call 0xebadf3
00ebaf15 mov ecx esi
00ebaf17 mov dword ptr [esi + 0x11c] 0x13
00ebaf21 call 0xec6af8
00ebaf26 mov ecx dword ptr [ebp - 0xc]
00ebaf29 mov dword ptr fs:[0] ecx
00ebaf30 pop ecx
00ebaf31 pop esi
00ebaf32 leave
00ebaf33 ret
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
