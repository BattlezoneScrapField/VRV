# FUN_00ebf97b (0xdf97b)

- Ticket: T-332
- RVA: `0xdf97b` / VA: `0xebf97b`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 79 bytes, decoded 79 bytes, 24 instructions
- Body SHA256: `03f8a94c8f5a2cc8e8a4bb46e00028192d04573083eb57a602c64fae1dc8d940`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-332-0xdf97b.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xdf97b.txt`

<!-- procedure-contracts: 0xdf97b -->

## Observed static contract
- Direct callees observed: 0xdf595 (FUN_00ebf595), 0xe6af8 (FUN_00ec6af8)
- Direct callers observed (1 total): 0x10f5b (FUN_00df0f55)
- Branch census: `{"calls_direct": 2, "returns": 1}`
- Mnemonic profile: mov:10, push:6, call:2, pop:2, xor:1, lea:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x111eedd, 0x123c034, 0x118e7b8, 0xebf595, 0xec6af8

## Supported behavioral claims
This body a 24-instruction body over 79 retained bytes with 1 observed direct callers. Mnemonic profile: mov:10, push:6, call:2, pop:2, xor:1, lea:1, leave:1, ret:1. Branch census: {"calls_direct": 2, "returns": 1}. Resolved callees (sample): 0xdf595 (FUN_00ebf595), 0xe6af8 (FUN_00ec6af8). Direct callers (sample): 0x10f5b (FUN_00df0f55). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xdf97b; no runtime behavior is claimed.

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
00ebf97b push ebp
00ebf97c mov ebp esp
00ebf97e push -1
00ebf980 push 0x111eedd
00ebf985 mov eax dword ptr fs:[0]
00ebf98b push eax
00ebf98c push esi
00ebf98d mov eax dword ptr [0x123c034]
00ebf992 xor eax ebp
00ebf994 push eax
00ebf995 lea eax [ebp - 0xc]
00ebf998 mov dword ptr fs:[0] eax
00ebf99e mov esi ecx
00ebf9a0 mov dword ptr [esi] 0x118e7b8
00ebf9a6 call 0xebf595
00ebf9ab mov ecx esi
00ebf9ad mov dword ptr [esi + 0x11c] 0x13
00ebf9b7 call 0xec6af8
00ebf9bc mov ecx dword ptr [ebp - 0xc]
00ebf9bf mov dword ptr fs:[0] ecx
00ebf9c6 pop ecx
00ebf9c7 pop esi
00ebf9c8 leave
00ebf9c9 ret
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
