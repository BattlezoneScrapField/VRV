# FUN_00fc8b2f (0x1e8b2f)

- Ticket: T-271
- RVA: `0x1e8b2f` / VA: `0xfc8b2f`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 90 bytes, decoded 90 bytes, 33 instructions
- Body SHA256: `1d558795684ee7b4e36d0f1b34a85ccc88a3045b86b08e2b385950b5fdf8cb28`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-271-0x1e8b2f.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1e8b2f.txt`

<!-- procedure-contracts: 0x1e8b2f -->

## Observed static contract
- Direct callees observed: 0x739f5 (__EH_prolog3), 0x2eb95 (FUN_00e0eb95), 0x2ebba (FUN_00e0ebba), 0x739be (__EH_epilog3)
- Direct callers observed (7 total): 0x54ca (unnamed), 0x54e2 (unnamed), 0x54fa (unnamed), 0x5512 (unnamed), 0x552a (unnamed), 0x5542 (unnamed), 0x555a (unnamed)
- Branch census: `{"calls_direct": 4, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:15, push:5, call:4, lea:1, xor:1, sub:1, cdq:1, pop:1, idiv:1, cmp:1, jae:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0x1125038, 0xe539f5, 0xe0eb95, 0xfc8b7f, 0xe0ebba, 0xe539be

## Supported behavioral claims
This body a 33-instruction body over 90 retained bytes with 7 observed direct callers. Mnemonic profile: mov:15, push:5, call:4, lea:1, xor:1, sub:1, cdq:1, pop:1. Branch census: {"calls_direct": 4, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x739f5 (__EH_prolog3), 0x2eb95 (FUN_00e0eb95), 0x2ebba (FUN_00e0ebba), 0x739be (__EH_epilog3). Direct callers (sample): 0x54ca (unnamed), 0x54e2 (unnamed), 0x54fa (unnamed), 0x5512 (unnamed), 0x552a (unnamed), 0x5542 (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1e8b2f; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 33 instructions)
```asm
00fc8b2f push 4
00fc8b31 mov eax 0x1125038
00fc8b36 call 0xe539f5
00fc8b3b mov edi ecx
00fc8b3d mov dword ptr [ebp - 0x10] edi
00fc8b40 lea esi [edi + 8]
00fc8b43 xor ecx ecx
00fc8b45 mov dword ptr [esi] ecx
00fc8b47 mov dword ptr [esi + 4] ecx
00fc8b4a mov dword ptr [esi + 8] ecx
00fc8b4d mov eax dword ptr [ebp + 8]
00fc8b50 mov dword ptr [ebp - 4] ecx
00fc8b53 mov dword ptr [edi] eax
00fc8b55 mov dword ptr [edi + 4] ecx
00fc8b58 push dword ptr [esi + 4]
00fc8b5b push dword ptr [esi]
00fc8b5d call 0xe0eb95
00fc8b62 mov eax dword ptr [esi]
00fc8b64 mov dword ptr [esi + 4] eax
00fc8b67 mov eax dword ptr [esi + 8]
00fc8b6a sub eax dword ptr [esi]
00fc8b6c push 0x30
00fc8b6e cdq
00fc8b6f pop ecx
00fc8b70 idiv ecx
00fc8b72 cmp eax 0x20
00fc8b75 jae 0xfc8b7f
00fc8b77 push ecx
00fc8b78 mov ecx esi
00fc8b7a call 0xe0ebba
00fc8b7f mov eax edi
00fc8b81 call 0xe539be
```

## Acceptance
The per-RVA result in [acceptance-t271.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t271.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-271` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
