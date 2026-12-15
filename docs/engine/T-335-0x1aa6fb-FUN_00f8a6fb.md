# FUN_00f8a6fb (0x1aa6fb)

- Ticket: T-335
- RVA: `0x1aa6fb` / VA: `0xf8a6fb`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 519 bytes, decoded 519 bytes, 120 instructions
- Body SHA256: `ab50d25a2c3c6e3331d61082f7835ffedc1be3044bbfab5f54734a6974c33330`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-335-0x1aa6fb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1aa6fb.txt`

<!-- procedure-contracts: 0x1aa6fb -->

## Observed static contract
- Direct callees observed: 0x2c1ee0 (FUN_010a1ee0), 0x1a6d0e (FUN_00f86d0e), 0x1a63e3 (FUN_00f863e3), 0x1a9251 (FUN_00f89251)
- Direct callers observed (4 total): 0x103366 (FUN_00ee2c45), 0x1a7bca (FUN_00f87bb9), 0x1a94db (unnamed), 0x1a9762 (FUN_00f896fc)
- Branch census: `{"calls_direct": 4, "calls_indirect": 2, "jumps_conditional": 5, "returns": 1}`
- Mnemonic profile: mov:22, movss:22, push:13, mulss:7, call:6, addss:6, pop:6, movaps:5, je:4, subss:4, and:3, sub:3
- SSE/FPU mnemonics: addss, cvtdq2ps, divss, maxss, movss, mulss, subss
- Stack memory operands: 14
- Image immediates referenced: 0xf8a8fb, 0xf8a72b, 0x125612c, 0x123d604, 0x1256128, 0x123d600, 0xf8a787, 0x1256128

## Supported behavioral claims
This body a 120-instruction body over 519 retained bytes with 4 observed direct callers. Mnemonic profile: mov:22, movss:22, push:13, mulss:7, call:6, addss:6, pop:6, movaps:5. Branch census: {"calls_direct": 4, "calls_indirect": 2, "jumps_conditional": 5, "returns": 1}. Resolved callees (sample): 0x2c1ee0 (FUN_010a1ee0), 0x1a6d0e (FUN_00f86d0e), 0x1a63e3 (FUN_00f863e3), 0x1a9251 (FUN_00f89251). Direct callers (sample): 0x103366 (FUN_00ee2c45), 0x1a7bca (FUN_00f87bb9), 0x1a94db (unnamed), 0x1a9762 (FUN_00f896fc). SSE/FPU mnemonics: addss, cvtdq2ps, divss, maxss, movss, mulss, subss. These are static observations from the retained linear decode of 0x1aa6fb; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 120 instructions)
```asm
00f8a6fb push ebp
00f8a6fc mov ebp esp
00f8a6fe and esp 0xfffffff8
00f8a701 sub esp 0x14
00f8a704 cmp byte ptr [0x128a0c1] 0
00f8a70b push ebx
00f8a70c push esi
00f8a70d push edi
00f8a70e je 0xf8a8fb
00f8a714 mov ecx dword ptr [0x128a0d4]
00f8a71a test ecx ecx
00f8a71c je 0xf8a72b
00f8a71e mov eax dword ptr [ecx]
00f8a720 push 1
00f8a722 call dword ptr [eax]
00f8a724 and dword ptr [0x128a0d4] 0
00f8a72b mov edx dword ptr [0x125612c]
00f8a731 mov ebx dword ptr [0x123d604]
00f8a737 cmp edx ebx
00f8a739 mov esi dword ptr [0x1256128]
00f8a73f mov edi dword ptr [0x123d600]
00f8a745 setne cl
00f8a748 cmp esi edi
00f8a74a setne al
00f8a74d or cl al
00f8a74f je 0xf8a787
00f8a751 mov ecx dword ptr [0x128a0e8]
00f8a757 push ebx
00f8a758 push edi
00f8a759 mov dword ptr [0x1256128] edi
00f8a75f mov eax dword ptr [ecx]
00f8a761 mov dword ptr [0x125612c] ebx
```

## Acceptance
The per-RVA result in [acceptance-t335.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t335.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-335` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
