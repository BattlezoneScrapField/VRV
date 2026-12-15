# FUN_00ea0fd2 (0xc0fd2)

- Ticket: T-306
- RVA: `0xc0fd2` / VA: `0xea0fd2`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 426 bytes, decoded 426 bytes, 92 instructions
- Body SHA256: `42effb1f4dcd9e7454aace4d7d93864a96b9f4f86fba9df55ae277b40358038f`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-306-0xc0fd2.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xc0fd2.txt`

<!-- procedure-contracts: 0xc0fd2 -->

## Observed static contract
- Direct callees observed: 0xe8aff (FUN_00ec8aff), 0xe7be5 (FUN_00ec7be5), 0x156c88 (FUN_00f36c88), 0xabb1 (FUN_00deabb1), 0xabb1 (FUN_00deabb1), 0x3372c1 (FUN_011172c1), 0x3372a0 (FUN_011172a0), 0x33727f (FUN_0111727f)
- Direct callers observed (3 total): 0xc14a6 (FUN_00ea1447), 0xc14ec (FUN_00ea14ce), 0xc1537 (unnamed)
- Branch census: `{"calls_direct": 9, "jumps_conditional": 7, "jumps_direct": 5, "returns": 1}`
- Mnemonic profile: movss:21, mov:16, call:9, jmp:5, addss:5, sub:4, mulss:4, subss:4, push:3, je:2, jne:2, comiss:2
- SSE/FPU mnemonics: addss, comiss, cvtdq2ps, cvttss2si, movss, mulss, subss
- Stack memory operands: 14
- Image immediates referenced: 0xea1029, 0xea101f, 0xea1175, 0xea1013, 0xea1175, 0xec8aff, 0xea1175, 0xec7be5

## Supported behavioral claims
This body a 92-instruction body over 426 retained bytes with 3 observed direct callers. Mnemonic profile: movss:21, mov:16, call:9, jmp:5, addss:5, sub:4, mulss:4, subss:4. Branch census: {"calls_direct": 9, "jumps_conditional": 7, "jumps_direct": 5, "returns": 1}. Resolved callees (sample): 0xe8aff (FUN_00ec8aff), 0xe7be5 (FUN_00ec7be5), 0x156c88 (FUN_00f36c88), 0xabb1 (FUN_00deabb1), 0xabb1 (FUN_00deabb1), 0x3372c1 (FUN_011172c1). Direct callers (sample): 0xc14a6 (FUN_00ea1447), 0xc14ec (FUN_00ea14ce), 0xc1537 (unnamed). SSE/FPU mnemonics: addss, comiss, cvtdq2ps, cvttss2si, movss, mulss, subss. These are static observations from the retained linear decode of 0xc0fd2; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 92 instructions)
```asm
00ea0fd2 push ebp
00ea0fd3 mov ebp esp
00ea0fd5 and esp 0xfffffff8
00ea0fd8 mov eax dword ptr [ebp + 8]
00ea0fdb sub esp 0x14
00ea0fde push esi
00ea0fdf mov esi ecx
00ea0fe1 sub eax 0
00ea0fe4 je 0xea1029
00ea0fe6 sub eax 1
00ea0fe9 je 0xea101f
00ea0feb sub eax 1
00ea0fee jne 0xea1175
00ea0ff4 mov eax dword ptr [0x12a8e18]
00ea0ff9 mov eax dword ptr [eax + 0x60]
00ea0ffc cmp eax dword ptr [esi + 0xd4]
00ea1002 jle 0xea1013
00ea1004 mov dword ptr [esi + 0x12c] 5
00ea100e jmp 0xea1175
00ea1013 push 0
00ea1015 call 0xec8aff
00ea101a jmp 0xea1175
00ea101f call 0xec7be5
00ea1024 jmp 0xea1175
00ea1029 mov ecx dword ptr [0x12a8e18]
00ea102f movss xmm0 dword ptr [ecx + 0xc8]
00ea1037 mulss xmm0 dword ptr [0x11fd544]
00ea103f addss xmm0 dword ptr [0x11fd1d4]
00ea1047 cvttss2si eax xmm0
00ea104b add eax dword ptr [ecx + 0x60]
00ea104e mov ecx dword ptr [esi + 0x124]
00ea1054 mov dword ptr [esi + 0xd4] eax
```

## Acceptance
The per-RVA result in [acceptance-t306.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t306.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-306` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
