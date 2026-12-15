# FUN_00ead7f4 (0xcd7f4)

- Ticket: T-436
- RVA: `0xcd7f4` / VA: `0xead7f4`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 151 bytes, decoded 151 bytes, 49 instructions
- Body SHA256: `b6d527105108aad130280b3cb564787ba68b3d384edb181ba9234c278bb4112d`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-436-0xcd7f4.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xcd7f4.txt`

<!-- procedure-contracts: 0xcd7f4 -->

## Observed static contract
- Direct callees observed: 0xbf0f7 (FUN_00e9f0f7), 0x16aa9f (FUN_00f4aa9f), 0x16b037 (FUN_00f4b037), 0x16b037 (FUN_00f4b037)
- Direct callers observed (1 total): 0xcd7dc (unnamed)
- Branch census: `{"calls_direct": 4, "returns": 1}`
- Mnemonic profile: push:16, mov:14, call:4, lea:3, stosd:3, pop:3, movzx:2, xor:1, add:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0xe9f0f7, 0x118be38, 0xf4aa9f, 0xf4b037, 0xf4b037

## Supported behavioral claims
This body a 49-instruction body over 151 retained bytes with 1 observed direct callers. Mnemonic profile: push:16, mov:14, call:4, lea:3, stosd:3, pop:3, movzx:2, xor:1, add:1, leave:1, ret:1. Branch census: {"calls_direct": 4, "returns": 1}. Resolved callees (sample): 0xbf0f7 (FUN_00e9f0f7), 0x16aa9f (FUN_00f4aa9f), 0x16b037 (FUN_00f4b037), 0x16b037 (FUN_00f4b037). Direct callers (sample): 0xcd7dc (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xcd7f4; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 49 instructions)
```asm
00ead7f4 push ebp
00ead7f5 mov ebp esp
00ead7f7 push ecx
00ead7f8 push ebx
00ead7f9 push esi
00ead7fa mov esi dword ptr [ebp + 8]
00ead7fd mov ebx ecx
00ead7ff push edi
00ead800 push dword ptr [ebp + 0xc]
00ead803 mov dword ptr [ebp - 4] ebx
00ead806 push esi
00ead807 call 0xe9f0f7
00ead80c lea edx [ebx + 0x45f0]
00ead812 mov dword ptr [ebx] 0x118be38
00ead818 mov edi edx
00ead81a xor eax eax
00ead81c stosd dword ptr es:[edi] eax
00ead81d stosd dword ptr es:[edi] eax
00ead81e stosd dword ptr es:[edi] eax
00ead81f push dword ptr [esi + 0x45f0]
00ead825 mov ecx dword ptr [ebx + 0xac]
00ead82b mov edi 0xf6b346c4
00ead830 push edx
00ead831 push 0xb76b406b
00ead836 mov edx edi
00ead838 call 0xf4aa9f
00ead83d movzx eax byte ptr [esi + 0x45f8]
00ead844 mov edx edi
00ead846 mov ecx dword ptr [ebx + 0xac]
00ead84c push eax
00ead84d lea eax [ebx + 0x45f8]
00ead853 push eax
```

## Acceptance
The per-RVA result in [acceptance-t436.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t436.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-436` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
