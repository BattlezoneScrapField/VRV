# FUN_00fb8bd9 (0x1d8bd9)

- Ticket: T-607
- RVA: `0x1d8bd9` / VA: `0xfb8bd9`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 122 bytes, decoded 122 bytes, 45 instructions
- Body SHA256: `888859c35bf5845c320b5a1b22741dda96a8ae61a6600951c697476919db4384`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-607-0x1d8bd9.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1d8bd9.txt`

<!-- procedure-contracts: 0x1d8bd9 -->

## Observed static contract
- Direct callees observed: 0x1d8bb7 (FUN_00fb8bb7), 0x1e4184 (FUN_00fc4184)
- Direct callers observed (2 total): 0x1d8c7c (FUN_00fb8c57), 0x1ebf5f (FUN_00fcba95)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 6, "returns": 1}`
- Mnemonic profile: mov:9, push:8, cmp:5, add:3, pop:3, call:2, xor:2, inc:2, test:2, je:2, jne:2, cmove:1
- SSE/FPU mnemonics: none
- Stack memory operands: 6
- Image immediates referenced: 0xfb8bb7, 0xfb8c4c, 0x123da00, 0xfb8c41, 0xfb8c1c, 0xfb8c41, 0xfb8c41, 0xfc4184

## Supported behavioral claims
A 45-instruction body over 122 retained bytes with 2 observed direct callers. Mnemonic profile: mov:9, push:8, cmp:5, add:3, pop:3, call:2, xor:2, inc:2, test:2, je:2, jne:2, cmove:1. Branch census: {"calls_direct": 2, "jumps_conditional": 6, "returns": 1}. Resolved callees (sample): 0x1d8bb7 (FUN_00fb8bb7), 0x1e4184 (FUN_00fc4184). Direct callers (sample): 0x1d8c7c (FUN_00fb8c57), 0x1ebf5f (FUN_00fcba95). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1d8bd9; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 45 instructions)
```asm
00fb8bd9 push ebp
00fb8bda mov ebp esp
00fb8bdc push ecx
00fb8bdd mov edx dword ptr [ebp + 8]
00fb8be0 mov eax ecx
00fb8be2 push ebx
00fb8be3 push esi
00fb8be4 push edi
00fb8be5 mov dword ptr [ebp - 4] eax
00fb8be8 mov byte ptr [eax] 0x86
00fb8beb call 0xfb8bb7
00fb8bf0 mov ebx dword ptr [0x129aa58]
00fb8bf6 xor eax eax
00fb8bf8 inc eax
00fb8bf9 test ebx ebx
00fb8bfb cmove ebx eax
00fb8bfe xor esi esi
00fb8c00 test ebx ebx
00fb8c02 jle 0xfb8c4c
00fb8c04 mov edi esi
00fb8c06 cmp esi dword ptr [0x123da00]
00fb8c0c je 0xfb8c41
00fb8c0e cmp esi dword ptr [ebp + 0xc]
00fb8c11 je 0xfb8c1c
00fb8c13 cmp dword ptr [ebp + 0xc] 0xedededed
00fb8c1a jne 0xfb8c41
00fb8c1c mov eax dword ptr [0x129aa54]
00fb8c21 cmp byte ptr [edi + eax + 0x3c] 0
00fb8c26 jne 0xfb8c41
00fb8c28 mov ecx dword ptr [0x12a21a0]
00fb8c2e add eax 0x98
00fb8c33 add eax edi
```

## Acceptance
The per-RVA result in [acceptance-t607.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t607.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-607` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
