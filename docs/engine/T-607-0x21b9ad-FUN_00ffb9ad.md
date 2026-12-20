# FUN_00ffb9ad (0x21b9ad)

- Ticket: T-607
- RVA: `0x21b9ad` / VA: `0xffb9ad`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 3377 bytes, decoded 3377 bytes, 828 instructions
- Body SHA256: `aa17349f7e78a74540529a0467220830e276bb5c34238a4fbf7f2b27f31cd727`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-607-0x21b9ad.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x21b9ad.txt`

<!-- procedure-contracts: 0x21b9ad -->

## Observed static contract
- Direct callees observed: 0x338d38 (__EH_prolog3_GS_align), 0x32d6a8 (FUN_0110d6a8), 0x7458d (memset), 0x7458d (memset), 0x214062 (FUN_00ff4062), 0x21ab1b (FUN_00ffab1b), 0x2b3c10 (FUN_01093c10), 0x3752a (FUN_00e1752a)
- Direct callers observed (4 total): 0x191dd7 (FUN_00f71d81), 0x192634 (FUN_00f72608), 0x21ccd2 (FUN_00ffcb93), 0x21cf00 (FUN_00ffcb93)
- Branch census: `{"calls_direct": 99, "calls_indirect": 25, "jumps_conditional": 82, "jumps_direct": 16, "returns": 1}`
- Mnemonic profile: mov:213, push:150, call:124, cmp:71, lea:45, je:40, movaps:32, jne:31, pop:19, jmp:16, test:13, and:13
- SSE/FPU mnemonics: movsd, movss, mulss
- Stack memory operands: 111
- Image immediates referenced: 0x1127909, 0x1118d38, 0xffba3c, 0x11bded4, 0x1185e58, 0x11bde24, 0x110d6a8, 0xe5458d

## Supported behavioral claims
A 828-instruction body over 3377 retained bytes with 4 observed direct callers. Mnemonic profile: mov:213, push:150, call:124, cmp:71, lea:45, je:40, movaps:32, jne:31, pop:19, jmp:16, test:13, and:13. Branch census: {"calls_direct": 99, "calls_indirect": 25, "jumps_conditional": 82, "jumps_direct": 16, "returns": 1}. Resolved callees (sample): 0x338d38 (__EH_prolog3_GS_align), 0x32d6a8 (FUN_0110d6a8), 0x7458d (memset), 0x7458d (memset), 0x214062 (FUN_00ff4062), 0x21ab1b (FUN_00ffab1b). Direct callers (sample): 0x191dd7 (FUN_00f71d81), 0x192634 (FUN_00f72608), 0x21ccd2 (FUN_00ffcb93), 0x21cf00 (FUN_00ffcb93). SSE/FPU mnemonics: movsd, movss, mulss. These are static observations from the retained linear decode of 0x21b9ad; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 828 instructions)
```asm
00ffb9ad push 8
00ffb9af push 0x290
00ffb9b4 mov eax 0x1127909
00ffb9b9 call 0x1118d38
00ffb9be mov esi edx
00ffb9c0 mov dword ptr [ebp - 0x144] esi
00ffb9c6 mov edi ecx
00ffb9c8 mov dword ptr [ebp - 0x298] edi
00ffb9ce mov cl byte ptr [ebx + 0xc]
00ffb9d1 xorps xmm0 xmm0
00ffb9d4 mov eax dword ptr [ebx + 8]
00ffb9d7 movlpd qword ptr [ebp - 0x154] xmm0
00ffb9df mov dword ptr [ebp - 0x29c] eax
00ffb9e5 mov dword ptr [0x12a2e54] eax
00ffb9ea mov dword ptr [ebp - 0x154] eax
00ffb9f0 mov byte ptr [ebp - 0x150] cl
00ffb9f6 test cl cl
00ffb9f8 jne 0xffba3c
00ffb9fa push eax
00ffb9fb push 0x11bded4
00ffba00 push 0xb642054
00ffba05 mov dword ptr [0xb642060] 0x1185e58
00ffba0f mov dword ptr [0xb642058] 0x11bde24
00ffba19 mov dword ptr [0xb64205c] 0x1fc
00ffba23 mov dword ptr [0xb642064] 3
00ffba2d mov byte ptr [0xb642069] 1
00ffba34 call 0x110d6a8
00ffba39 add esp 0xc
00ffba3c xor eax eax
00ffba3e push 0x100
00ffba43 push eax
00ffba44 mov dword ptr [ebp - 0x134] eax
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
