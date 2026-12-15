# FUN_00e8ad4d (0xaad4d)

- Ticket: T-328
- RVA: `0xaad4d` / VA: `0xe8ad4d`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 689 bytes, decoded 689 bytes, 167 instructions
- Body SHA256: `cc8a38f96c3f5cd5cbaa9e2df78708981afc0d12b3f718249a95c05c5bda7e30`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-328-0xaad4d.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xaad4d.txt`

<!-- procedure-contracts: 0xaad4d -->

## Observed static contract
- Direct callees observed: 0xe5cd4 (FUN_00ec5cd4), 0x156c88 (FUN_00f36c88), 0xa1bb7 (FUN_00e81bb7), 0xabb1 (FUN_00deabb1), 0xabb1 (FUN_00deabb1), 0xabb1 (FUN_00deabb1), 0xabb1 (FUN_00deabb1), 0xe7c2b (FUN_00ec7c2b)
- Direct callers observed (3 total): 0xab552 (FUN_00e8b417), 0xabc9b (FUN_00e8bc83), 0xabdd0 (FUN_00e8bd3b)
- Branch census: `{"calls_direct": 10, "calls_indirect": 1, "jumps_conditional": 19, "jumps_direct": 10, "returns": 1}`
- Mnemonic profile: mov:47, movss:13, call:11, jmp:10, push:8, je:8, cmp:7, test:6, pop:6, mulss:6, jne:5, sub:4
- SSE/FPU mnemonics: addss, comiss, cvttss2si, movss, mulss, subss, ucomiss
- Stack memory operands: 15
- Image immediates referenced: 0xec5cd4, 0xe8afbb, 0xe8afb2, 0xe8aff7, 0xe8afa7, 0x11fd7b0, 0xe8ae68, 0xf36c88

## Supported behavioral claims
This body a 167-instruction body over 689 retained bytes with 3 observed direct callers. Mnemonic profile: mov:47, movss:13, call:11, jmp:10, push:8, je:8, cmp:7, test:6. Branch census: {"calls_direct": 10, "calls_indirect": 1, "jumps_conditional": 19, "jumps_direct": 10, "returns": 1}. Resolved callees (sample): 0xe5cd4 (FUN_00ec5cd4), 0x156c88 (FUN_00f36c88), 0xa1bb7 (FUN_00e81bb7), 0xabb1 (FUN_00deabb1), 0xabb1 (FUN_00deabb1), 0xabb1 (FUN_00deabb1). Direct callers (sample): 0xab552 (FUN_00e8b417), 0xabc9b (FUN_00e8bc83), 0xabdd0 (FUN_00e8bd3b). SSE/FPU mnemonics: addss, comiss, cvttss2si, movss, mulss, subss, ucomiss. These are static observations from the retained linear decode of 0xaad4d; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 167 instructions)
```asm
00e8ad4d push ebp
00e8ad4e mov ebp esp
00e8ad50 sub esp 0x18
00e8ad53 push ebx
00e8ad54 push esi
00e8ad55 push edi
00e8ad56 mov ebx ecx
00e8ad58 call 0xec5cd4
00e8ad5d mov eax dword ptr [ebp + 8]
00e8ad60 sub eax 0
00e8ad63 je 0xe8afbb
00e8ad69 sub eax 1
00e8ad6c je 0xe8afb2
00e8ad72 sub eax 1
00e8ad75 jne 0xe8aff7
00e8ad7b mov eax dword ptr [0x12a8e18]
00e8ad80 mov eax dword ptr [eax + 0x60]
00e8ad83 cmp eax dword ptr [ebx + 0xd4]
00e8ad89 jle 0xe8afa7
00e8ad8f movss xmm0 dword ptr [ebx + 0xf0]
00e8ad97 ucomiss xmm0 dword ptr [0x11fd7b0]
00e8ad9e lahf
00e8ad9f test ah 0x44
00e8ada2 jp 0xe8ae68
00e8ada8 lea esi [ebx + 0x124]
00e8adae mov ecx dword ptr [esi]
00e8adb0 lea edi [ebx + 0xb4]
00e8adb6 call 0xf36c88
00e8adbb mov ecx dword ptr [ebx + 0x14]
00e8adbe mov edx edi
00e8adc0 push esi
00e8adc1 mov dword ptr [edi] eax
```

## Acceptance
The per-RVA result in [acceptance-t328.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t328.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-328` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
