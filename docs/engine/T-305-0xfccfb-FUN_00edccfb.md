# FUN_00edccfb (0xfccfb)

- Ticket: T-305
- RVA: `0xfccfb` / VA: `0xedccfb`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 858 bytes, decoded 858 bytes, 212 instructions
- Body SHA256: `9dc13da2e8654d530310480b2d406dcbcbea0aabe4b85fb8c8913f38cc461fb9`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-305-0xfccfb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xfccfb.txt`

<!-- procedure-contracts: 0xfccfb -->

## Observed static contract
- Direct callees observed: 0x2c4d80 (FUN_010a4d80), 0xfd6ae (FUN_00edd6ae), 0x163b5 (FUN_00df63b5), 0x2c7680 (FUN_010a7680), 0x2c76c0 (FUN_010a76c0), 0x2cd3b0 (FUN_010ad3b0), 0x32df68 (FUN_0110df68), 0x2c93c0 (FUN_010a93c0)
- Direct callers observed (1 total): 0xfd77e (FUN_00edd74d)
- Branch census: `{"calls_direct": 13, "calls_indirect": 2, "jumps_conditional": 9, "jumps_direct": 4, "returns": 1}`
- Mnemonic profile: mov:54, push:26, movss:20, call:15, movd:8, xor:7, test:7, pop:7, lea:5, jne:4, jmp:4, cvtdq2pd:4
- SSE/FPU mnemonics: addsd, addss, comiss, cvtdq2ps, cvttss2si, divss, movss, mulss, subss
- Stack memory operands: 31
- Image immediates referenced: 0x123c034, 0xedcd21, 0xedd046, 0xedcd41, 0x10a4d80, 0xedcd41, 0xedd6ae, 0xedcd1a

## Supported behavioral claims
This body a 212-instruction body over 858 retained bytes with 1 observed direct callers. Mnemonic profile: mov:54, push:26, movss:20, call:15, movd:8, xor:7, test:7, pop:7. Branch census: {"calls_direct": 13, "calls_indirect": 2, "jumps_conditional": 9, "jumps_direct": 4, "returns": 1}. Resolved callees (sample): 0x2c4d80 (FUN_010a4d80), 0xfd6ae (FUN_00edd6ae), 0x163b5 (FUN_00df63b5), 0x2c7680 (FUN_010a7680), 0x2c76c0 (FUN_010a76c0), 0x2cd3b0 (FUN_010ad3b0). Direct callers (sample): 0xfd77e (FUN_00edd74d). SSE/FPU mnemonics: addsd, addss, comiss, cvtdq2ps, cvttss2si, divss, movss, mulss, subss. These are static observations from the retained linear decode of 0xfccfb; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 212 instructions)
```asm
00edccfb push ebp
00edccfc mov ebp esp
00edccfe sub esp 0xc4
00edcd04 mov eax dword ptr [0x123c034]
00edcd09 xor eax ebp
00edcd0b mov dword ptr [ebp - 4] eax
00edcd0e cmp dword ptr [0x65ff494] 0
00edcd15 push ebx
00edcd16 push esi
00edcd17 push edi
00edcd18 jne 0xedcd21
00edcd1a xor eax eax
00edcd1c jmp 0xedd046
00edcd21 mov bl byte ptr [0x13dc250]
00edcd27 test bl bl
00edcd29 jne 0xedcd41
00edcd2b mov ecx dword ptr [0x13dc298]
00edcd31 call 0x10a4d80
00edcd36 test al al
00edcd38 jne 0xedcd41
00edcd3a call 0xedd6ae
00edcd3f jmp 0xedcd1a
00edcd41 mov eax dword ptr [0x67801c4]
00edcd46 lea edx [ebp - 0xa4]
00edcd4c push edx
00edcd4d push eax
00edcd4e mov ecx dword ptr [eax]
00edcd50 call dword ptr [ecx + 0x28]
00edcd53 mov eax dword ptr [0x13dc044]
00edcd58 xor edx edx
00edcd5a mov ecx dword ptr [ebp - 0xa0]
00edcd60 movd xmm0 eax
```

## Acceptance
The per-RVA result in [acceptance-t305.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t305.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-305` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
