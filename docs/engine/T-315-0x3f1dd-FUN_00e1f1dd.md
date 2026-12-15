# FUN_00e1f1dd (0x3f1dd)

- Ticket: T-315
- RVA: `0x3f1dd` / VA: `0xe1f1dd`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 105 bytes, decoded 105 bytes, 37 instructions
- Body SHA256: `882109bdbfa353b550180bc5ceb3113ebafe6e08a1b7e29e23f80918a67d45f8`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-315-0x3f1dd.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x3f1dd.txt`

<!-- procedure-contracts: 0x3f1dd -->

## Observed static contract
- Direct callees observed: 0x3f246 (FUN_00e1f246), 0x3f246 (FUN_00e1f246), 0x3f246 (FUN_00e1f246), 0x72e4c (__security_check_cookie)
- Direct callers observed (1 total): 0x3ee7c (FUN_00e1ee1a)
- Branch census: `{"calls_direct": 4, "returns": 1}`
- Mnemonic profile: push:14, mov:10, call:4, sub:2, xor:2, add:2, pop:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 18
- Image immediates referenced: 0x123c034, 0xe1f246, 0xe1f246, 0xe1f246, 0xe52e4c

## Supported behavioral claims
This body a 37-instruction body over 105 retained bytes with 1 observed direct callers. Mnemonic profile: push:14, mov:10, call:4, sub:2, xor:2, add:2, pop:1, leave:1. Branch census: {"calls_direct": 4, "returns": 1}. Resolved callees (sample): 0x3f246 (FUN_00e1f246), 0x3f246 (FUN_00e1f246), 0x3f246 (FUN_00e1f246), 0x72e4c (__security_check_cookie). Direct callers (sample): 0x3ee7c (FUN_00e1ee1a). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x3f1dd; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 37 instructions)
```asm
00e1f1dd push ebp
00e1f1de mov ebp esp
00e1f1e0 sub esp 0x10
00e1f1e3 mov eax dword ptr [0x123c034]
00e1f1e8 xor eax ebp
00e1f1ea mov dword ptr [ebp - 4] eax
00e1f1ed push esi
00e1f1ee push dword ptr [ebp + 0x18]
00e1f1f1 mov esi ecx
00e1f1f3 push dword ptr [ebp + 0x14]
00e1f1f6 push dword ptr [ebp + 0x10]
00e1f1f9 push dword ptr [ebp + 0xc]
00e1f1fc call 0xe1f246
00e1f201 push dword ptr [ebp + 0x20]
00e1f204 push dword ptr [ebp + 0x1c]
00e1f207 push dword ptr [ebp + 0x18]
00e1f20a push dword ptr [ebp + 0x14]
00e1f20d call 0xe1f246
00e1f212 push dword ptr [ebp + 0x20]
00e1f215 push dword ptr [ebp + 0x1c]
00e1f218 push dword ptr [ebp + 0x10]
00e1f21b push dword ptr [ebp + 0xc]
00e1f21e call 0xe1f246
00e1f223 mov edx dword ptr [ebp + 0x10]
00e1f226 add esp 0x30
00e1f229 mov ecx dword ptr [ebp + 0xc]
00e1f22c mov eax esi
00e1f22e sub edx dword ptr [ebp + 0x18]
00e1f231 add edx dword ptr [ebp + 0x20]
00e1f234 mov dword ptr [esi] ecx
00e1f236 mov ecx dword ptr [ebp - 4]
00e1f239 mov dword ptr [esi + 4] edx
```

## Acceptance
The per-RVA result in [acceptance-t315.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t315.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-315` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
