# FUN_00ded17d (0xd17d)

- Ticket: T-558
- RVA: `0xd17d` / VA: `0xded17d`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 60 bytes, decoded 60 bytes, 27 instructions
- Body SHA256: `aaf61826086448ca0f66eb8e58a0315ae10adf2b4d2dcfa62ae147f5f429a630`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-558-0xd17d.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd17d.txt`

<!-- procedure-contracts: 0xd17d -->

## Observed static contract
- Direct callees observed: 0xe100b (FUN_00ec100b)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "calls_indirect": 2, "returns": 1}`
- Mnemonic profile: push:10, mov:8, call:3, pop:3, lea:2, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x1186a44, 0x1186a50, 0xec100b

## Supported behavioral claims
A 27-instruction body over 60 retained bytes with 0 observed direct callers. Mnemonic profile: push:10, mov:8, call:3, pop:3, lea:2, ret:1. Branch census: {"calls_direct": 1, "calls_indirect": 2, "returns": 1}. Resolved callees (sample): 0xe100b (FUN_00ec100b). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd17d; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 27 instructions)
```asm
00ded17d push ebp
00ded17e mov ebp esp
00ded180 push esi
00ded181 mov esi dword ptr [ebp + 8]
00ded184 push edi
00ded185 mov edi ecx
00ded187 mov ecx esi
00ded189 push 0x1186a44
00ded18e mov edx dword ptr [esi]
00ded190 push 4
00ded192 lea eax [edi + 0x60]
00ded195 push eax
00ded196 call dword ptr [edx + 0x3c]
00ded199 mov edx dword ptr [esi]
00ded19b lea eax [edi + 0x64]
00ded19e push 0x1186a50
00ded1a3 push 0xc
00ded1a5 push eax
00ded1a6 mov ecx esi
00ded1a8 call dword ptr [edx + 0x24]
00ded1ab push esi
00ded1ac mov ecx edi
00ded1ae call 0xec100b
00ded1b3 pop edi
00ded1b4 pop esi
00ded1b5 pop ebp
00ded1b6 ret 4
```

## Acceptance
The per-RVA result in [acceptance-t558.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t558.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-558` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
