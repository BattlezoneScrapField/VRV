# FUN_00ea6c6a (0xc6c6a)

- Ticket: T-293
- RVA: `0xc6c6a` / VA: `0xea6c6a`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 127 bytes, decoded 127 bytes, 38 instructions
- Body SHA256: `744e212ee5c081342d9eebf9566490921f3fba0aa91aa0dc066dae89d3da1e55`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-293-0xc6c6a.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xc6c6a.txt`

<!-- procedure-contracts: 0xc6c6a -->

## Observed static contract
- Direct callees observed: 0x16407a (FUN_00f4407a), 0x1640a1 (FUN_00f440a1), 0xf39ef (FUN_00ed39ef), 0xf3a43 (FUN_00ed3a43), 0xedbde (FUN_00ecdbde)
- Direct callers observed (1 total): 0xc57dd (FUN_00ea56e3)
- Branch census: `{"calls_direct": 5, "jumps_conditional": 2, "returns": 1}`
- Mnemonic profile: mov:9, push:6, call:5, pop:5, test:2, add:2, and:2, xor:1, jne:1, imul:1, je:1, shl:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xf4407a, 0x11860bc, 0xf440a1, 0xed39ef, 0xea6ce7, 0xea6cc2, 0xed3a43, 0xecdbde

## Supported behavioral claims
This body a 38-instruction body over 127 retained bytes with 1 observed direct callers. Mnemonic profile: mov:9, push:6, call:5, pop:5, test:2, add:2, and:2, xor:1. Branch census: {"calls_direct": 5, "jumps_conditional": 2, "returns": 1}. Resolved callees (sample): 0x16407a (FUN_00f4407a), 0x1640a1 (FUN_00f440a1), 0xf39ef (FUN_00ed39ef), 0xf3a43 (FUN_00ed3a43), 0xedbde (FUN_00ecdbde). Direct callers (sample): 0xc57dd (FUN_00ea56e3). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xc6c6a; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 38 instructions)
```asm
00ea6c6a push esi
00ea6c6b mov esi ecx
00ea6c6d call 0xf4407a
00ea6c72 push 0x11860bc
00ea6c77 mov ecx esi
00ea6c79 call 0xf440a1
00ea6c7e mov edx esi
00ea6c80 xor ecx ecx
00ea6c82 call 0xed39ef
00ea6c87 test eax eax
00ea6c89 jne 0xea6ce7
00ea6c8b mov ecx dword ptr [esi + 0x750]
00ea6c91 push ebx
00ea6c92 mov ebx dword ptr [esi + 0x478]
00ea6c98 push edi
00ea6c99 imul edi dword ptr [0x12a8e14] 0x19660d
00ea6ca3 add edi 0x3c6ef35f
00ea6ca9 mov dword ptr [0x12a8e14] edi
00ea6caf and edi 3
00ea6cb2 test ecx ecx
00ea6cb4 je 0xea6cc2
00ea6cb6 call 0xed3a43
00ea6cbb and dword ptr [esi + 0x750] 0
00ea6cc2 mov edx dword ptr [ebx + edi*4 + 0x3ce0]
00ea6cc9 mov eax edi
00ea6ccb push ecx
00ea6ccc shl eax 6
00ea6ccf lea ecx [ebx + 0x3be0]
00ea6cd5 push esi
00ea6cd6 add ecx eax
00ea6cd8 call 0xecdbde
00ea6cdd pop ecx
```

## Acceptance
The per-RVA result in [acceptance-t293.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t293.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-293` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
