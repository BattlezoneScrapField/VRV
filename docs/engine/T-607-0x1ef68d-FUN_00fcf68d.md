# FUN_00fcf68d (0x1ef68d)

- Ticket: T-607
- RVA: `0x1ef68d` / VA: `0xfcf68d`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 340 bytes, decoded 340 bytes, 71 instructions
- Body SHA256: `80bbc3a8dc4590e77008f7f208089071c1be75a2ccc045019db1eeb702fe4ca4`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-607-0x1ef68d.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1ef68d.txt`

<!-- procedure-contracts: 0x1ef68d -->

## Observed static contract
- Direct callees observed: 0x739f5 (__EH_prolog3), 0x2b8410 (FUN_01098410), 0xf8ab1 (FUN_00ed8ab1), 0x1edbf0 (FUN_00fcdbf0), 0x32d6a8 (FUN_0110d6a8), 0x32d53a (FUN_0110d53a), 0x32d6a8 (FUN_0110d6a8), 0x32d53a (FUN_0110d53a)
- Direct callers observed (1 total): 0x15480b (FUN_00f347f9)
- Branch census: `{"calls_direct": 9, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:40, push:9, call:9, xor:2, lea:2, pop:2, or:1, inc:1, cmp:1, jae:1, add:1, and:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0x1125184, 0xe539f5, 0x1098410, 0x11b694c, 0xed8ab1, 0xfcdbf0, 0x11b6514, 0xfcf78d

## Supported behavioral claims
A 71-instruction body over 340 retained bytes with 1 observed direct caller. Mnemonic profile: mov:40, push:9, call:9, xor:2, lea:2, pop:2, or:1, inc:1, cmp:1, jae:1, add:1, and:1. Branch census: {"calls_direct": 9, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x739f5 (__EH_prolog3), 0x2b8410 (FUN_01098410), 0xf8ab1 (FUN_00ed8ab1), 0x1edbf0 (FUN_00fcdbf0), 0x32d6a8 (FUN_0110d6a8), 0x32d53a (FUN_0110d53a). Direct callers (sample): 0x15480b (FUN_00f347f9). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1ef68d; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 71 instructions)
```asm
00fcf68d push 4
00fcf68f mov eax 0x1125184
00fcf694 call 0xe539f5
00fcf699 mov esi ecx
00fcf69b mov dword ptr [ebp - 0x10] esi
00fcf69e push ecx
00fcf69f call 0x1098410
00fcf6a4 xor edi edi
00fcf6a6 lea ecx [esi + 0x310]
00fcf6ac mov dword ptr [ebp - 4] edi
00fcf6af or eax 0xffffffff
00fcf6b2 mov dword ptr [esi] 0x11b694c
00fcf6b8 mov dword ptr [esi + 0x2c8] eax
00fcf6be mov dword ptr [esi + 0x2cc] eax
00fcf6c4 mov dword ptr [esi + 0x2c0] eax
00fcf6ca mov dword ptr [esi + 0x2c4] eax
00fcf6d0 mov dword ptr [esi + 0x2d0] edi
00fcf6d6 mov dword ptr [esi + 0x2d4] edi
00fcf6dc mov dword ptr [esi + 0x2d8] edi
00fcf6e2 mov dword ptr [esi + 0x2dc] edi
00fcf6e8 call 0xed8ab1
00fcf6ed lea ecx [esi + 0x398]
00fcf6f3 call 0xfcdbf0
00fcf6f8 xor ebx ebx
00fcf6fa mov ecx 0x400
00fcf6ff inc ebx
00fcf700 mov byte ptr [ebp - 4] bl
00fcf703 mov eax dword ptr [0x12a23b0]
00fcf708 mov dword ptr [esi + 0x3d0] edi
00fcf70e mov dword ptr [esi + 0x3d4] edi
00fcf714 mov dword ptr [esi + 0x3d8] edi
00fcf71a mov dword ptr [esi + 0x3dc] edi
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
