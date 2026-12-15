# FUN_00eccb24 (0xecb24)

- Ticket: T-337
- RVA: `0xecb24` / VA: `0xeccb24`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 79 bytes, decoded 79 bytes, 24 instructions
- Body SHA256: `6abffe84f7b74bdc4d10e58459cae950ce3eeccc5a8dd4e9bc00ee1b72adb7b0`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0xecb24.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xecb24.txt`

<!-- procedure-contracts: 0xecb24 -->

## Observed static contract
- Direct callees observed: 0xec7cc (FUN_00ecc7cc), 0xe6af8 (FUN_00ec6af8)
- Direct callers observed (1 total): 0x118b8 (FUN_00df18b2)
- Branch census: `{"calls_direct": 2, "returns": 1}`
- Mnemonic profile: mov:10, push:6, call:2, pop:2, xor:1, lea:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x111f60d, 0x123c034, 0x1190a20, 0xecc7cc, 0xec6af8

## Supported behavioral claims
This body a 24-instruction body over 79 retained bytes with 1 observed direct callers. Mnemonic profile: mov:10, push:6, call:2, pop:2, xor:1, lea:1, leave:1, ret:1. Branch census: {"calls_direct": 2, "returns": 1}. Resolved callees (sample): 0xec7cc (FUN_00ecc7cc), 0xe6af8 (FUN_00ec6af8). Direct callers (sample): 0x118b8 (FUN_00df18b2). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xecb24; no runtime behavior is claimed.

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
00eccb24 push ebp
00eccb25 mov ebp esp
00eccb27 push -1
00eccb29 push 0x111f60d
00eccb2e mov eax dword ptr fs:[0]
00eccb34 push eax
00eccb35 push esi
00eccb36 mov eax dword ptr [0x123c034]
00eccb3b xor eax ebp
00eccb3d push eax
00eccb3e lea eax [ebp - 0xc]
00eccb41 mov dword ptr fs:[0] eax
00eccb47 mov esi ecx
00eccb49 mov dword ptr [esi] 0x1190a20
00eccb4f call 0xecc7cc
00eccb54 mov ecx esi
00eccb56 mov dword ptr [esi + 0x11c] 0x13
00eccb60 call 0xec6af8
00eccb65 mov ecx dword ptr [ebp - 0xc]
00eccb68 mov dword ptr fs:[0] ecx
00eccb6f pop ecx
00eccb70 pop esi
00eccb71 leave
00eccb72 ret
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
