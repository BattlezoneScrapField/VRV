# FUN_00f58ceb (0x178ceb)

- Ticket: T-336
- RVA: `0x178ceb` / VA: `0xf58ceb`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 197 bytes, decoded 197 bytes, 57 instructions
- Body SHA256: `5c29eb1548ae101e64b8288ba07cb7837bf9b50a3b333b164e41c899ec2f099d`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0x178ceb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x178ceb.txt`

<!-- procedure-contracts: 0x178ceb -->

## Observed static contract
- Direct callees observed: 0x739f5 (__EH_prolog3), 0x17950c (FUN_00f5950c), 0x16406 (FUN_00df6406), 0x205995 (FUN_00fe5995), 0x205629 (FUN_00fe5629), 0x120ed (FUN_00df20ed), 0x739be (__EH_epilog3)
- Direct callers observed (2 total): 0x1789ce (unnamed), 0x178bf9 (FUN_00f58ac4)
- Branch census: `{"calls_direct": 7, "jumps_conditional": 9, "returns": 1}`
- Mnemonic profile: mov:15, call:7, push:5, cmp:5, test:4, je:4, jne:3, and:3, lea:3, add:2, sub:1, cmovle:1
- SSE/FPU mnemonics: none
- Stack memory operands: 5
- Image immediates referenced: 0x1122b65, 0xe539f5, 0xf58da8, 0xf58d17, 0xf58d20, 0xf58da8, 0xf58da8, 0xf5950c

## Supported behavioral claims
This body a 57-instruction body over 197 retained bytes with 2 observed direct callers. Mnemonic profile: mov:15, call:7, push:5, cmp:5, test:4, je:4, jne:3, and:3. Branch census: {"calls_direct": 7, "jumps_conditional": 9, "returns": 1}. Resolved callees (sample): 0x739f5 (__EH_prolog3), 0x17950c (FUN_00f5950c), 0x16406 (FUN_00df6406), 0x205995 (FUN_00fe5995), 0x205629 (FUN_00fe5629), 0x120ed (FUN_00df20ed). Direct callers (sample): 0x1789ce (unnamed), 0x178bf9 (FUN_00f58ac4). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x178ceb; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 57 instructions)
```asm
00f58ceb push 0x18
00f58ced mov eax 0x1122b65
00f58cf2 call 0xe539f5
00f58cf7 mov ebx ecx
00f58cf9 mov ecx dword ptr [ebx + 0xa00]
00f58cff test ecx ecx
00f58d01 je 0xf58da8
00f58d07 mov esi dword ptr [ebx + 0x49c]
00f58d0d test esi esi
00f58d0f je 0xf58d17
00f58d11 cmp dword ptr [esi + 4] 0
00f58d15 jne 0xf58d20
00f58d17 mov eax dword ptr [ebp + 8]
00f58d1a mov esi dword ptr [eax + 0x49c]
00f58d20 test esi esi
00f58d22 je 0xf58da8
00f58d28 mov edi dword ptr [esi + 4]
00f58d2b sub edi dword ptr [esi]
00f58d2d cmp ecx edi
00f58d2f cmovle edi ecx
00f58d32 test edi edi
00f58d34 je 0xf58da8
00f58d36 push edi
00f58d37 mov ecx ebx
00f58d39 call 0xf5950c
00f58d3e mov eax dword ptr [esi]
00f58d40 mov ecx dword ptr [esi + 4]
00f58d43 add eax edi
00f58d45 mov dword ptr [esi] eax
00f58d47 cmp eax ecx
00f58d49 jle 0xf58d4d
00f58d4b mov dword ptr [esi] ecx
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
