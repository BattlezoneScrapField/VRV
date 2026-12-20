# FUN_00eef3ad (0x10f3ad)

- Ticket: T-606
- RVA: `0x10f3ad` / VA: `0xeef3ad`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 647 bytes, decoded 647 bytes, 156 instructions
- Body SHA256: `3abc3f5de91d0660794242f1ebe37d2fa6e0d9fb8a1e3ddf90e3f098ca7bd188`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-606-0x10f3ad.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x10f3ad.txt`

<!-- procedure-contracts: 0x10f3ad -->

## Observed static contract
- Direct callees observed: 0x316902 (FUN_010f6902), 0x2bcc50 (FUN_0109cc50), 0x314806 (FUN_010f4806), 0x314830 (FUN_010f4830), 0x2bda90 (FUN_0109da90), 0x271d6b (FUN_01051d6b), 0x1112b4 (FUN_00ef12b4), 0x72e4c (__security_check_cookie)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 8, "calls_indirect": 2, "jumps_conditional": 11, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: movss:30, mulss:25, mov:15, push:14, addss:11, call:10, movaps:8, cmp:5, lea:5, je:4, comiss:4, jbe:4
- SSE/FPU mnemonics: addss, comiss, movss, mulss, subss
- Stack memory operands: 41
- Image immediates referenced: 0x123c034, 0x10f6902, 0xeef626, 0x109cc50, 0x10f4806, 0x10f4830, 0x109da90, 0x11fd330

## Supported behavioral claims
A 156-instruction body over 647 retained bytes with 0 observed direct callers. Mnemonic profile: movss:30, mulss:25, mov:15, push:14, addss:11, call:10, movaps:8, cmp:5, lea:5, je:4, comiss:4, jbe:4. Branch census: {"calls_direct": 8, "calls_indirect": 2, "jumps_conditional": 11, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x316902 (FUN_010f6902), 0x2bcc50 (FUN_0109cc50), 0x314806 (FUN_010f4806), 0x314830 (FUN_010f4830), 0x2bda90 (FUN_0109da90), 0x271d6b (FUN_01051d6b). Direct callers (sample): none observed. SSE/FPU mnemonics: addss, comiss, movss, mulss, subss. These are static observations from the retained linear decode of 0x10f3ad; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 156 instructions)
```asm
00eef3ad push ebp
00eef3ae mov ebp esp
00eef3b0 sub esp 0x20
00eef3b3 mov eax dword ptr [0x123c034]
00eef3b8 xor eax ebp
00eef3ba mov dword ptr [ebp - 4] eax
00eef3bd push ebx
00eef3be push esi
00eef3bf mov esi dword ptr [0x13dc298]
00eef3c5 xor ebx ebx
00eef3c7 mov byte ptr [0x126c0a2] bl
00eef3cd call 0x10f6902
00eef3d2 cmp eax dword ptr [0xb6ce2dc]
00eef3d8 jne 0xeef626
00eef3de movss xmm0 dword ptr [esi + 0xc0]
00eef3e6 mov ecx esi
00eef3e8 movss dword ptr [ebp - 0x10] xmm0
00eef3ed movss xmm0 dword ptr [esi + 0xc4]
00eef3f5 movss dword ptr [ebp - 0xc] xmm0
00eef3fa movss xmm0 dword ptr [esi + 0xc8]
00eef402 movss dword ptr [ebp - 8] xmm0
00eef407 call 0x109cc50
00eef40c call 0x10f4806
00eef411 mov ecx eax
00eef413 call 0x10f4830
00eef418 push ecx
00eef419 push eax
00eef41a lea eax [ebp - 0x20]
00eef41d mov ecx esi
00eef41f push eax
00eef420 call 0x109da90
00eef425 movss xmm6 dword ptr [esi + 0xa0]
```

## Acceptance
The per-RVA result in [acceptance-t606.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t606.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-606` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
