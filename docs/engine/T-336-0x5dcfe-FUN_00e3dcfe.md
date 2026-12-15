# FUN_00e3dcfe (0x5dcfe)

- Ticket: T-336
- RVA: `0x5dcfe` / VA: `0xe3dcfe`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 102 bytes, decoded 102 bytes, 43 instructions
- Body SHA256: `a3a7387270acbfd535ae85b70af0d8f0dc292b9de8d03509becfb0aad0fccaf0`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0x5dcfe.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x5dcfe.txt`

<!-- procedure-contracts: 0x5dcfe -->

## Observed static contract
- Direct callees observed: 0x63e8e (FUN_00e43e8e)
- Direct callers observed (1 total): 0x5c036 (FUN_00e3c013)
- Branch census: `{"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 3, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:10, push:9, pop:4, lea:3, xor:3, je:3, call:2, cmp:2, sub:1, test:1, add:1, leave:1
- SSE/FPU mnemonics: none
- Stack memory operands: 8
- Image immediates referenced: 0xe43e8e, 0xe3dd53, 0xe3dd4d, 0xe3dd4d, 0xe3dd4f

## Supported behavioral claims
This body a 43-instruction body over 102 retained bytes with 1 observed direct callers. Mnemonic profile: mov:10, push:9, pop:4, lea:3, xor:3, je:3, call:2, cmp:2. Branch census: {"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 3, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x63e8e (FUN_00e43e8e). Direct callers (sample): 0x5c036 (FUN_00e3c013). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x5dcfe; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 43 instructions)
```asm
00e3dcfe push ebp
00e3dcff mov ebp esp
00e3dd01 sub esp 0xc
00e3dd04 push esi
00e3dd05 push edi
00e3dd06 mov esi ecx
00e3dd08 lea eax [ebp - 4]
00e3dd0b push eax
00e3dd0c xor edi edi
00e3dd0e lea eax [ebp - 8]
00e3dd11 push eax
00e3dd12 mov ecx dword ptr [esi + 0x1c]
00e3dd15 lea edx [ebp - 0xc]
00e3dd18 mov dword ptr [ebp - 0xc] edi
00e3dd1b mov dword ptr [ebp - 8] edi
00e3dd1e mov dword ptr [ebp - 4] edi
00e3dd21 call 0xe43e8e
00e3dd26 pop ecx
00e3dd27 pop ecx
00e3dd28 cmp dword ptr [ebp - 4] edi
00e3dd2b je 0xe3dd53
00e3dd2d mov eax dword ptr [esi + 0x14]
00e3dd30 mov dword ptr [esi + 0x20] 3
00e3dd37 mov dword ptr [esi + 8] 1
00e3dd3e test eax eax
00e3dd40 je 0xe3dd4d
00e3dd42 push dword ptr [esi + 0x18]
00e3dd45 push edi
00e3dd46 push edi
00e3dd47 push esi
00e3dd48 call eax
00e3dd4a add esp 0x10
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
