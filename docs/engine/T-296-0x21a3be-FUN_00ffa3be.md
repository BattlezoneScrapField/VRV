# FUN_00ffa3be (0x21a3be)

- Ticket: T-296
- RVA: `0x21a3be` / VA: `0xffa3be`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 155 bytes, decoded 155 bytes, 46 instructions
- Body SHA256: `1229f76034cc5c45ca83e7e4d5904136684c8a5723a12c8a264057747e976cc2`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-296-0x21a3be.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x21a3be.txt`

<!-- procedure-contracts: 0x21a3be -->

## Observed static contract
- Direct callees observed: 0x739f5 (__EH_prolog3), 0x16a4e (FUN_00df6a4e), 0x739be (__EH_epilog3)
- Direct callers observed (3 total): 0x214078 (FUN_00ff4062), 0x215538 (FUN_00ff5522), 0x2166d0 (FUN_00ff66ba)
- Branch census: `{"calls_direct": 3, "returns": 1}`
- Mnemonic profile: mov:37, call:3, push:1, xor:1, lea:1, cmp:1, sete:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 6
- Image immediates referenced: 0x11277aa, 0xe539f5, 0x11bdc94, 0xdf6a4e, 0xe539be

## Supported behavioral claims
This body a 46-instruction body over 155 retained bytes with 3 observed direct callers. Mnemonic profile: mov:37, call:3, push:1, xor:1, lea:1, cmp:1, sete:1, ret:1. Branch census: {"calls_direct": 3, "returns": 1}. Resolved callees (sample): 0x739f5 (__EH_prolog3), 0x16a4e (FUN_00df6a4e), 0x739be (__EH_epilog3). Direct callers (sample): 0x214078 (FUN_00ff4062), 0x215538 (FUN_00ff5522), 0x2166d0 (FUN_00ff66ba). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x21a3be; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 46 instructions)
```asm
00ffa3be push 4
00ffa3c0 mov eax 0x11277aa
00ffa3c5 call 0xe539f5
00ffa3ca mov edi ecx
00ffa3cc mov dword ptr [ebp - 0x10] edi
00ffa3cf xor ebx ebx
00ffa3d1 mov dword ptr [edi] 0x11bdc94
00ffa3d7 mov dword ptr [edi + 0x3c] ebx
00ffa3da mov dword ptr [edi + 0x40] ebx
00ffa3dd mov dword ptr [edi + 0x44] ebx
00ffa3e0 mov dword ptr [ebp - 4] ebx
00ffa3e3 mov dword ptr [edi + 0x48] ebx
00ffa3e6 mov dword ptr [edi + 0x4c] ebx
00ffa3e9 mov dword ptr [edi + 0x50] ebx
00ffa3ec mov al byte ptr [ebp + 8]
00ffa3ef lea esi [edi + 0x58]
00ffa3f2 cmp dword ptr [ebp + 0xc] 1
00ffa3f6 mov byte ptr [ebp - 4] 1
00ffa3fa mov byte ptr [edi + 0x54] al
00ffa3fd sete al
00ffa400 mov byte ptr [edi + 0x55] al
00ffa403 mov dword ptr [ebp + 8] esi
00ffa406 mov dword ptr [esi] ebx
00ffa408 mov dword ptr [esi + 4] ebx
00ffa40b call 0xdf6a4e
00ffa410 mov dword ptr [esi] eax
00ffa412 mov eax edi
00ffa414 mov dword ptr [edi + 4] ebx
00ffa417 mov byte ptr [edi + 0x56] 1
00ffa41b mov dword ptr [edi + 0x60] ebx
00ffa41e mov dword ptr [edi + 8] 5
00ffa425 mov word ptr [edi + 0xc] bx
```

## Acceptance
The per-RVA result in [acceptance-t296.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t296.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-296` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
