# FUN_00eecaaa (0x10caaa)

- Ticket: T-332
- RVA: `0x10caaa` / VA: `0xeecaaa`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 862 bytes, decoded 862 bytes, 188 instructions
- Body SHA256: `7ea66278037a856b4816db7c3230693051c92769b2eef4c0f582ef5ec87d9a39`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-332-0x10caaa.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x10caaa.txt`

<!-- procedure-contracts: 0x10caaa -->

## Observed static contract
- Direct callees observed: 0x316902 (FUN_010f6902), 0x2bcc50 (FUN_0109cc50), 0x314806 (FUN_010f4806), 0x314830 (FUN_010f4830), 0x2bda90 (FUN_0109da90), 0x333966 (FUN_01113966), 0x271d6b (FUN_01051d6b), 0x333945 (FUN_01113945)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 10, "calls_indirect": 2, "jumps_conditional": 13, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: movss:39, mulss:25, mov:21, push:15, call:12, addss:12, movaps:9, test:6, comiss:6, jbe:6, je:5, pop:4
- SSE/FPU mnemonics: addss, comiss, divss, movss, mulss, subss, ucomiss
- Stack memory operands: 6
- Image immediates referenced: 0x10f6902, 0xeece03, 0x109cc50, 0x10f4806, 0x10f4830, 0x109da90, 0x11fd330, 0x11fd1d4

## Supported behavioral claims
This body a 188-instruction body over 862 retained bytes with 0 observed direct callers. Mnemonic profile: movss:39, mulss:25, mov:21, push:15, call:12, addss:12, movaps:9, test:6. Branch census: {"calls_direct": 10, "calls_indirect": 2, "jumps_conditional": 13, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0x316902 (FUN_010f6902), 0x2bcc50 (FUN_0109cc50), 0x314806 (FUN_010f4806), 0x314830 (FUN_010f4830), 0x2bda90 (FUN_0109da90), 0x333966 (FUN_01113966). Direct callers (sample): none observed. SSE/FPU mnemonics: addss, comiss, divss, movss, mulss, subss, ucomiss. These are static observations from the retained linear decode of 0x10caaa; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 188 instructions)
```asm
00eecaaa push ebp
00eecaab mov ebp esp
00eecaad push ecx
00eecaae push ebx
00eecaaf push esi
00eecab0 mov esi dword ptr [0x13dc298]
00eecab6 xor ebx ebx
00eecab8 push edi
00eecab9 mov byte ptr [0x126c0a0] bl
00eecabf call 0x10f6902
00eecac4 cmp eax dword ptr [0xb6ce2dc]
00eecaca jne 0xeece03
00eecad0 movss xmm0 dword ptr [esi + 0xc0]
00eecad8 mov ecx esi
00eecada movss dword ptr [0x14b83b8] xmm0
00eecae2 movss xmm0 dword ptr [esi + 0xc4]
00eecaea movss dword ptr [0x14b83bc] xmm0
00eecaf2 movss xmm0 dword ptr [esi + 0xc8]
00eecafa movss dword ptr [0x14b83c0] xmm0
00eecb02 call 0x109cc50
00eecb07 call 0x10f4806
00eecb0c mov ecx eax
00eecb0e call 0x10f4830
00eecb13 push ecx
00eecb14 push eax
00eecb15 push 0x14b83c4
00eecb1a mov ecx esi
00eecb1c call 0x109da90
00eecb21 movss xmm6 dword ptr [esi + 0xa0]
00eecb29 mov eax 0x5f375a86
00eecb2e movss xmm3 dword ptr [0x14b83c8]
00eecb36 mov edi ebx
```

## Acceptance
The per-RVA result in [acceptance-t332.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t332.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-332` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
