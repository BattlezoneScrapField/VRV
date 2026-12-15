# FUN_00e9c4ae (0xbc4ae)

- Ticket: T-336
- RVA: `0xbc4ae` / VA: `0xe9c4ae`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 84 bytes, decoded 84 bytes, 31 instructions
- Body SHA256: `d9b6992f9882aa7441cde92cf6ac67e0bc4ea6703a28768969d16c8c10578182`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0xbc4ae.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xbc4ae.txt`

<!-- procedure-contracts: 0xbc4ae -->

## Observed static contract
- Direct callees observed: 0x21adf7 (FUN_00ffadf7), 0xc3978 (FUN_00ea3978)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "calls_indirect": 2, "returns": 1}`
- Mnemonic profile: push:12, mov:9, call:4, pop:3, lea:2, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x1187d50, 0xffadf7, 0x1186a44, 0x1186a78, 0xea3978

## Supported behavioral claims
This body a 31-instruction body over 84 retained bytes with 0 observed direct callers. Mnemonic profile: push:12, mov:9, call:4, pop:3, lea:2, ret:1. Branch census: {"calls_direct": 2, "calls_indirect": 2, "returns": 1}. Resolved callees (sample): 0x21adf7 (FUN_00ffadf7), 0xc3978 (FUN_00ea3978). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xbc4ae; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 31 instructions)
```asm
00e9c4ae push ebp
00e9c4af mov ebp esp
00e9c4b1 push esi
00e9c4b2 mov esi dword ptr [ebp + 8]
00e9c4b5 push edi
00e9c4b6 mov edi ecx
00e9c4b8 mov ecx esi
00e9c4ba push 0x1187d50
00e9c4bf push dword ptr [edi + 0x180]
00e9c4c5 call 0xffadf7
00e9c4ca mov edx dword ptr [esi]
00e9c4cc lea eax [edi + 0x184]
00e9c4d2 push 0x1186a44
00e9c4d7 push 4
00e9c4d9 push eax
00e9c4da mov ecx esi
00e9c4dc call dword ptr [edx + 0x3c]
00e9c4df mov edx dword ptr [esi]
00e9c4e1 lea eax [edi + 0x188]
00e9c4e7 push 0x1186a78
00e9c4ec push 4
00e9c4ee push eax
00e9c4ef mov ecx esi
00e9c4f1 call dword ptr [edx + 0x30]
00e9c4f4 push esi
00e9c4f5 mov ecx edi
00e9c4f7 call 0xea3978
00e9c4fc pop edi
00e9c4fd pop esi
00e9c4fe pop ebp
00e9c4ff ret 4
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
