# FUN_00e9d2bb (0xbd2bb)

- Ticket: T-337
- RVA: `0xbd2bb` / VA: `0xe9d2bb`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 147 bytes, decoded 147 bytes, 52 instructions
- Body SHA256: `c599d55106ac55d642c9167909f340e006d47781cec7bfb2feb176fc3c91ed98`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0xbd2bb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xbd2bb.txt`

<!-- procedure-contracts: 0xbd2bb -->

## Observed static contract
- Direct callees observed: 0x21adf7 (FUN_00ffadf7), 0xe6cb5 (FUN_00ec6cb5)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "calls_indirect": 5, "returns": 1}`
- Mnemonic profile: push:21, mov:15, call:7, lea:5, pop:3, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x1187d24, 0x1187d30, 0x1187d38, 0x1187d44, 0x1187d50, 0xffadf7, 0x1187d64, 0xec6cb5

## Supported behavioral claims
This body a 52-instruction body over 147 retained bytes with 0 observed direct callers. Mnemonic profile: push:21, mov:15, call:7, lea:5, pop:3, ret:1. Branch census: {"calls_direct": 2, "calls_indirect": 5, "returns": 1}. Resolved callees (sample): 0x21adf7 (FUN_00ffadf7), 0xe6cb5 (FUN_00ec6cb5). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xbd2bb; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 52 instructions)
```asm
00e9d2bb push ebp
00e9d2bc mov ebp esp
00e9d2be push esi
00e9d2bf mov esi dword ptr [ebp + 8]
00e9d2c2 push edi
00e9d2c3 mov edi ecx
00e9d2c5 mov ecx esi
00e9d2c7 push 0x1187d24
00e9d2cc mov edx dword ptr [esi]
00e9d2ce push 0xc
00e9d2d0 lea eax [edi + 0x158]
00e9d2d6 push eax
00e9d2d7 call dword ptr [edx + 0x24]
00e9d2da mov edx dword ptr [esi]
00e9d2dc lea eax [edi + 0x17c]
00e9d2e2 push 0x1187d30
00e9d2e7 push 4
00e9d2e9 push eax
00e9d2ea mov ecx esi
00e9d2ec call dword ptr [edx + 0x3c]
00e9d2ef mov edx dword ptr [esi]
00e9d2f1 lea eax [edi + 0x164]
00e9d2f7 push 0x1187d38
00e9d2fc push 0xc
00e9d2fe push eax
00e9d2ff mov ecx esi
00e9d301 call dword ptr [edx + 0x24]
00e9d304 mov edx dword ptr [esi]
00e9d306 lea eax [edi + 0x170]
00e9d30c push 0x1187d44
00e9d311 push 0xc
00e9d313 push eax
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
