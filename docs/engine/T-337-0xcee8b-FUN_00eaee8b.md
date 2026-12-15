# FUN_00eaee8b (0xcee8b)

- Ticket: T-337
- RVA: `0xcee8b` / VA: `0xeaee8b`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 79 bytes, decoded 79 bytes, 24 instructions
- Body SHA256: `8d34f5b17c52767653582f5e80103abfd502dbd99ba90cc2ec0eb8a595ec0cde`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0xcee8b.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xcee8b.txt`

<!-- procedure-contracts: 0xcee8b -->

## Observed static contract
- Direct callees observed: 0xced71 (FUN_00eaed71), 0xe6af8 (FUN_00ec6af8)
- Direct callers observed (1 total): 0xfc8d (FUN_00defc87)
- Branch census: `{"calls_direct": 2, "returns": 1}`
- Mnemonic profile: mov:10, push:6, call:2, pop:2, xor:1, lea:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x111e75d, 0x123c034, 0x118c13c, 0xeaed71, 0xec6af8

## Supported behavioral claims
This body a 24-instruction body over 79 retained bytes with 1 observed direct callers. Mnemonic profile: mov:10, push:6, call:2, pop:2, xor:1, lea:1, leave:1, ret:1. Branch census: {"calls_direct": 2, "returns": 1}. Resolved callees (sample): 0xced71 (FUN_00eaed71), 0xe6af8 (FUN_00ec6af8). Direct callers (sample): 0xfc8d (FUN_00defc87). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xcee8b; no runtime behavior is claimed.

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
00eaee8b push ebp
00eaee8c mov ebp esp
00eaee8e push -1
00eaee90 push 0x111e75d
00eaee95 mov eax dword ptr fs:[0]
00eaee9b push eax
00eaee9c push esi
00eaee9d mov eax dword ptr [0x123c034]
00eaeea2 xor eax ebp
00eaeea4 push eax
00eaeea5 lea eax [ebp - 0xc]
00eaeea8 mov dword ptr fs:[0] eax
00eaeeae mov esi ecx
00eaeeb0 mov dword ptr [esi] 0x118c13c
00eaeeb6 call 0xeaed71
00eaeebb mov ecx esi
00eaeebd mov dword ptr [esi + 0x11c] 0x13
00eaeec7 call 0xec6af8
00eaeecc mov ecx dword ptr [ebp - 0xc]
00eaeecf mov dword ptr fs:[0] ecx
00eaeed6 pop ecx
00eaeed7 pop esi
00eaeed8 leave
00eaeed9 ret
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
