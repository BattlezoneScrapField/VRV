# FUN_00f9bda4 (0x1bbda4)

- Ticket: T-280
- RVA: `0x1bbda4` / VA: `0xf9bda4`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 737 bytes, decoded 737 bytes, 193 instructions
- Body SHA256: `6577914f5d4fc434eaea81e05216840891be16204cf6fdfe932a6133aa2cf31c`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-280-0x1bbda4.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1bbda4.txt`

<!-- procedure-contracts: 0x1bbda4 -->

## Observed static contract
- Direct callees observed: 0x73a29 (__EH_prolog3_GS), 0x13321d (FUN_00f1321d), 0x133280 (FUN_00f13280), 0x133080 (FUN_00f13080), 0x156c0e (FUN_00f36c0e), 0x1a4e03 (FUN_00f84e03), 0x1d5e2c (FUN_00fb5e2c), 0x117a5 (FUN_00df17a5)
- Direct callers observed (2 total): 0xdde4a (FUN_00ebdc5f), 0xe19ef (FUN_00ec17b4)
- Branch census: `{"calls_direct": 16, "calls_indirect": 2, "jumps_conditional": 24, "jumps_direct": 6, "returns": 1}`
- Mnemonic profile: mov:58, push:18, call:18, je:15, cmp:15, test:12, lea:12, and:7, jmp:6, pop:5, shr:4, jne:3
- SSE/FPU mnemonics: none
- Stack memory operands: 43
- Image immediates referenced: 0x1123e67, 0xe53a29, 0xf9c07f, 0x123d72c, 0x123d72c, 0x123d730, 0x123d778, 0xf9be30

## Supported behavioral claims
This body a 193-instruction body over 737 retained bytes with 2 observed direct callers. Mnemonic profile: mov:58, push:18, call:18, je:15, cmp:15, test:12, lea:12, and:7. Branch census: {"calls_direct": 16, "calls_indirect": 2, "jumps_conditional": 24, "jumps_direct": 6, "returns": 1}. Resolved callees (sample): 0x73a29 (__EH_prolog3_GS), 0x13321d (FUN_00f1321d), 0x133280 (FUN_00f13280), 0x133080 (FUN_00f13080), 0x156c0e (FUN_00f36c0e), 0x1a4e03 (FUN_00f84e03). Direct callers (sample): 0xdde4a (FUN_00ebdc5f), 0xe19ef (FUN_00ec17b4). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1bbda4; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 193 instructions)
```asm
00f9bda4 push 0x238
00f9bda9 mov eax 0x1123e67
00f9bdae call 0xe53a29
00f9bdb3 mov eax edx
00f9bdb5 mov esi ecx
00f9bdb7 test esi esi
00f9bdb9 je 0xf9c07f
00f9bdbf mov edx dword ptr [esi + 0x2e8]
00f9bdc5 mov ecx eax
00f9bdc7 shr ecx 0xa
00f9bdca and edx 0xf
00f9bdcd mov ebx eax
00f9bdcf mov dword ptr [ebp - 0x230] edx
00f9bdd5 mov edi 0x3ff
00f9bdda shr ebx 0x14
00f9bddd and ecx edi
00f9bddf mov dword ptr [ebp - 0x244] ebx
00f9bde5 and eax edi
00f9bde7 mov dword ptr [ebp - 0x23c] ecx
00f9bded cmp edx dword ptr [0x123d72c]
00f9bdf3 mov edi dword ptr [esi + 0x478]
00f9bdf9 sete cl
00f9bdfc mov dword ptr [ebp - 0x234] eax
00f9be02 cmp ebx dword ptr [0x123d72c]
00f9be08 mov eax dword ptr [0x123d730]
00f9be0d sete byte ptr [ebp - 0x22c]
00f9be14 mov byte ptr [ebp - 0x229] cl
00f9be1a mov dword ptr [ebp - 0x240] edi
00f9be20 cmp ebx dword ptr [0x123d778]
00f9be26 jne 0xf9be30
00f9be28 cmp dword ptr [0x129a0ec] edi
00f9be2e je 0xf9be3d
```

## Acceptance
The per-RVA result in [acceptance-t280.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t280.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-280` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
