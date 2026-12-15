# FUN_00e97aeb (0xb7aeb)

- Ticket: T-336
- RVA: `0xb7aeb` / VA: `0xe97aeb`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 147 bytes, decoded 147 bytes, 52 instructions
- Body SHA256: `39970116c2aff1323a4d24dc065581e908c56ddce3162821df43fabd5133db6f`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0xb7aeb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xb7aeb.txt`

<!-- procedure-contracts: 0xb7aeb -->

## Observed static contract
- Direct callees observed: 0x21adf7 (FUN_00ffadf7), 0xe6cb5 (FUN_00ec6cb5)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "calls_indirect": 5, "returns": 1}`
- Mnemonic profile: push:21, mov:15, call:7, lea:5, pop:3, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x1187d24, 0x1187d30, 0x1187d38, 0x1187d44, 0x1187d50, 0xffadf7, 0x1187d64, 0xec6cb5

## Supported behavioral claims
This body a 52-instruction body over 147 retained bytes with 0 observed direct callers. Mnemonic profile: push:21, mov:15, call:7, lea:5, pop:3, ret:1. Branch census: {"calls_direct": 2, "calls_indirect": 5, "returns": 1}. Resolved callees (sample): 0x21adf7 (FUN_00ffadf7), 0xe6cb5 (FUN_00ec6cb5). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xb7aeb; no runtime behavior is claimed.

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
00e97aeb push ebp
00e97aec mov ebp esp
00e97aee push esi
00e97aef mov esi dword ptr [ebp + 8]
00e97af2 push edi
00e97af3 mov edi ecx
00e97af5 mov ecx esi
00e97af7 push 0x1187d24
00e97afc mov edx dword ptr [esi]
00e97afe push 0xc
00e97b00 lea eax [edi + 0x158]
00e97b06 push eax
00e97b07 call dword ptr [edx + 0x24]
00e97b0a mov edx dword ptr [esi]
00e97b0c lea eax [edi + 0x17c]
00e97b12 push 0x1187d30
00e97b17 push 4
00e97b19 push eax
00e97b1a mov ecx esi
00e97b1c call dword ptr [edx + 0x3c]
00e97b1f mov edx dword ptr [esi]
00e97b21 lea eax [edi + 0x164]
00e97b27 push 0x1187d38
00e97b2c push 0xc
00e97b2e push eax
00e97b2f mov ecx esi
00e97b31 call dword ptr [edx + 0x24]
00e97b34 mov edx dword ptr [esi]
00e97b36 lea eax [edi + 0x170]
00e97b3c push 0x1187d44
00e97b41 push 0xc
00e97b43 push eax
```

## Acceptance
The per-RVA result in [acceptance-t336.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t336.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-336` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
