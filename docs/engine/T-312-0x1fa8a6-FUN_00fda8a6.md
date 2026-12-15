# FUN_00fda8a6 (0x1fa8a6)

- Ticket: T-312
- RVA: `0x1fa8a6` / VA: `0xfda8a6`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 540 bytes, decoded 540 bytes, 136 instructions
- Body SHA256: `c2bba23ca7317dc9fd86fda28627315e29d228e33ef77cf032bcb3f91eb1b93f`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-312-0x1fa8a6.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1fa8a6.txt`

<!-- procedure-contracts: 0x1fa8a6 -->

## Observed static contract
- Direct callees observed: 0x20493b (FUN_00fe493b), 0x20424e (FUN_00fe424e), 0x1fa878 (FUN_00fda878), 0x1fa681 (FUN_00fda681), 0x1fa4a0 (FUN_00fda4a0), 0x1fa37d (FUN_00fda37d), 0x1fa878 (FUN_00fda878), 0x1fa681 (FUN_00fda681)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 16, "jumps_conditional": 23, "jumps_direct": 5, "returns": 1}`
- Mnemonic profile: mov:29, call:16, movss:14, je:13, push:12, cmp:11, test:8, jne:6, jmp:5, comiss:4, pop:4, jbe:3
- SSE/FPU mnemonics: comiss, divss, minss, movss, mulss, subss
- Stack memory operands: 12
- Image immediates referenced: 0x11fd04c, 0xfda9aa, 0xfda939, 0xfda942, 0xfe493b, 0xfda939, 0xfe424e, 0xfda932

## Supported behavioral claims
This body a 136-instruction body over 540 retained bytes with 0 observed direct callers. Mnemonic profile: mov:29, call:16, movss:14, je:13, push:12, cmp:11, test:8, jne:6. Branch census: {"calls_direct": 16, "jumps_conditional": 23, "jumps_direct": 5, "returns": 1}. Resolved callees (sample): 0x20493b (FUN_00fe493b), 0x20424e (FUN_00fe424e), 0x1fa878 (FUN_00fda878), 0x1fa681 (FUN_00fda681), 0x1fa4a0 (FUN_00fda4a0), 0x1fa37d (FUN_00fda37d). Direct callers (sample): none observed. SSE/FPU mnemonics: comiss, divss, minss, movss, mulss, subss. These are static observations from the retained linear decode of 0x1fa8a6; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 136 instructions)
```asm
00fda8a6 push ebp
00fda8a7 mov ebp esp
00fda8a9 and esp 0xfffffff8
00fda8ac sub esp 0x34
00fda8af push ebx
00fda8b0 push esi
00fda8b1 mov esi ecx
00fda8b3 push edi
00fda8b4 mov edi dword ptr [ebp + 8]
00fda8b7 mov ebx dword ptr [esi + 0x4a0]
00fda8bd mov al byte ptr [esi + 0x444]
00fda8c3 movss xmm2 dword ptr [edi]
00fda8c7 movss dword ptr [esp + 0xc] xmm2
00fda8cd movss xmm0 dword ptr [ebx + 0x734]
00fda8d5 comiss xmm0 dword ptr [0x11fd04c]
00fda8dc jbe 0xfda9aa
00fda8e2 test al al
00fda8e4 je 0xfda939
00fda8e6 cmp byte ptr [esi + 0x4c9] 0
00fda8ed jne 0xfda942
00fda8ef movss xmm0 dword ptr [esi + 0x440]
00fda8f7 movss dword ptr [esp + 0x10] xmm0
00fda8fd call 0xfe493b
00fda902 movss xmm1 dword ptr [esp + 0x10]
00fda908 comiss xmm0 xmm1
00fda90b jb 0xfda939
00fda90d mov eax dword ptr [ebx + 0x734]
00fda913 mov ecx esi
00fda915 mov dword ptr [esi + 0x4cc] eax
00fda91b call 0xfe424e
00fda920 cmp dword ptr [esi + 0x414] 0
00fda927 je 0xfda932
```

## Acceptance
The per-RVA result in [acceptance-t312.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t312.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-312` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
