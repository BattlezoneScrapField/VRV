# FUN_00f5acc2 (0x17acc2)

- Ticket: T-329
- RVA: `0x17acc2` / VA: `0xf5acc2`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 197 bytes, decoded 197 bytes, 57 instructions
- Body SHA256: `e482d407ff2f41187b821d174ba8b5e2aed19e4c373d021da5c41ffb35ae5d14`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-329-0x17acc2.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x17acc2.txt`

<!-- procedure-contracts: 0x17acc2 -->

## Observed static contract
- Direct callees observed: 0x739f5 (__EH_prolog3), 0x17b531 (FUN_00f5b531), 0x16406 (FUN_00df6406), 0x205995 (FUN_00fe5995), 0x205629 (FUN_00fe5629), 0x120ed (FUN_00df20ed), 0x739be (__EH_epilog3)
- Direct callers observed (2 total): 0x17a9a3 (unnamed), 0x17abce (FUN_00f5aa99)
- Branch census: `{"calls_direct": 7, "jumps_conditional": 9, "returns": 1}`
- Mnemonic profile: mov:15, call:7, push:5, cmp:5, test:4, je:4, jne:3, and:3, lea:3, add:2, sub:1, cmovle:1
- SSE/FPU mnemonics: none
- Stack memory operands: 5
- Image immediates referenced: 0x1122cfe, 0xe539f5, 0xf5ad7f, 0xf5acee, 0xf5acf7, 0xf5ad7f, 0xf5ad7f, 0xf5b531

## Supported behavioral claims
This body a 57-instruction body over 197 retained bytes with 2 observed direct callers. Mnemonic profile: mov:15, call:7, push:5, cmp:5, test:4, je:4, jne:3, and:3. Branch census: {"calls_direct": 7, "jumps_conditional": 9, "returns": 1}. Resolved callees (sample): 0x739f5 (__EH_prolog3), 0x17b531 (FUN_00f5b531), 0x16406 (FUN_00df6406), 0x205995 (FUN_00fe5995), 0x205629 (FUN_00fe5629), 0x120ed (FUN_00df20ed). Direct callers (sample): 0x17a9a3 (unnamed), 0x17abce (FUN_00f5aa99). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x17acc2; no runtime behavior is claimed.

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
00f5acc2 push 0x18
00f5acc4 mov eax 0x1122cfe
00f5acc9 call 0xe539f5
00f5acce mov ebx ecx
00f5acd0 mov ecx dword ptr [ebx + 0x930]
00f5acd6 test ecx ecx
00f5acd8 je 0xf5ad7f
00f5acde mov esi dword ptr [ebx + 0x49c]
00f5ace4 test esi esi
00f5ace6 je 0xf5acee
00f5ace8 cmp dword ptr [esi + 4] 0
00f5acec jne 0xf5acf7
00f5acee mov eax dword ptr [ebp + 8]
00f5acf1 mov esi dword ptr [eax + 0x49c]
00f5acf7 test esi esi
00f5acf9 je 0xf5ad7f
00f5acff mov edi dword ptr [esi + 4]
00f5ad02 sub edi dword ptr [esi]
00f5ad04 cmp ecx edi
00f5ad06 cmovle edi ecx
00f5ad09 test edi edi
00f5ad0b je 0xf5ad7f
00f5ad0d push edi
00f5ad0e mov ecx ebx
00f5ad10 call 0xf5b531
00f5ad15 mov eax dword ptr [esi]
00f5ad17 mov ecx dword ptr [esi + 4]
00f5ad1a add eax edi
00f5ad1c mov dword ptr [esi] eax
00f5ad1e cmp eax ecx
00f5ad20 jle 0xf5ad24
00f5ad22 mov dword ptr [esi] ecx
```

## Acceptance
The per-RVA result in [acceptance-t329.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t329.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-329` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
