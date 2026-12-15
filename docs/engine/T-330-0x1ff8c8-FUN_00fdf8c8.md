# FUN_00fdf8c8 (0x1ff8c8)

- Ticket: T-330
- RVA: `0x1ff8c8` / VA: `0xfdf8c8`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 1148 bytes, decoded 1148 bytes, 270 instructions
- Body SHA256: `65376d2bfe036b6964647b616b2e608b46576fa7ccc73e2aec7f8eb1e098f696`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-330-0x1ff8c8.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1ff8c8.txt`

<!-- procedure-contracts: 0x1ff8c8 -->

## Observed static contract
- Direct callees observed: 0x2038a5 (FUN_00fe38a5), 0x1ffd44 (FUN_00fdfd44), 0x1ffd44 (FUN_00fdfd44), 0x20390a (FUN_00fe390a), 0x20493b (FUN_00fe493b), 0xf36c4 (FUN_00ed36c4), 0x7458d (memset), 0x10a16 (FUN_00df0a16)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 24, "calls_indirect": 1, "jumps_conditional": 30, "jumps_direct": 4, "returns": 1}`
- Mnemonic profile: mov:66, push:28, call:25, movss:24, je:18, cmp:13, test:13, lea:13, and:6, add:6, xor:5, comiss:5
- SSE/FPU mnemonics: addss, comiss, minss, movss, mulss, subss, ucomiss
- Stack memory operands: 47
- Image immediates referenced: 0x123c034, 0xfe38a5, 0xfdf944, 0xfdf950, 0xfdf950, 0xfdfd44, 0xfdfd23, 0xfdfd44

## Supported behavioral claims
This body a 270-instruction body over 1148 retained bytes with 0 observed direct callers. Mnemonic profile: mov:66, push:28, call:25, movss:24, je:18, cmp:13, test:13, lea:13. Branch census: {"calls_direct": 24, "calls_indirect": 1, "jumps_conditional": 30, "jumps_direct": 4, "returns": 1}. Resolved callees (sample): 0x2038a5 (FUN_00fe38a5), 0x1ffd44 (FUN_00fdfd44), 0x1ffd44 (FUN_00fdfd44), 0x20390a (FUN_00fe390a), 0x20493b (FUN_00fe493b), 0xf36c4 (FUN_00ed36c4). Direct callers (sample): none observed. SSE/FPU mnemonics: addss, comiss, minss, movss, mulss, subss, ucomiss. These are static observations from the retained linear decode of 0x1ff8c8; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 270 instructions)
```asm
00fdf8c8 push ebp
00fdf8c9 mov ebp esp
00fdf8cb and esp 0xfffffff0
00fdf8ce sub esp 0x178
00fdf8d4 mov eax dword ptr [0x123c034]
00fdf8d9 xor eax esp
00fdf8db mov dword ptr [esp + 0x174] eax
00fdf8e2 mov eax dword ptr [ebp + 8]
00fdf8e5 push esi
00fdf8e6 push edi
00fdf8e7 mov edi ecx
00fdf8e9 mov dword ptr [esp + 0x18] eax
00fdf8ed movss xmm0 dword ptr [eax]
00fdf8f1 push eax
00fdf8f2 movss dword ptr [esp + 0x18] xmm0
00fdf8f8 mov esi dword ptr [edi + 0x4a0]
00fdf8fe mov dword ptr [esp + 0x10] esi
00fdf902 call 0xfe38a5
00fdf907 cmp byte ptr [edi + 0x444] 0
00fdf90e xorps xmm1 xmm1
00fdf911 movss xmm2 dword ptr [esp + 0x14]
00fdf917 je 0xfdf944
00fdf919 movss xmm0 dword ptr [edi + 0x4b8]
00fdf921 comiss xmm0 xmm1
00fdf924 jbe 0xfdf950
00fdf926 subss xmm0 xmm2
00fdf92a comiss xmm0 xmm1
00fdf92d movss dword ptr [edi + 0x4b8] xmm0
00fdf935 jbe 0xfdf950
00fdf937 push ecx
00fdf938 mov ecx edi
00fdf93a call 0xfdfd44
```

## Acceptance
The per-RVA result in [acceptance-t330.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t330.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-330` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
