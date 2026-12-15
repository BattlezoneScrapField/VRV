# FUN_00ed6bf6 (0xf6bf6)

- Ticket: T-274
- RVA: `0xf6bf6` / VA: `0xed6bf6`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 950 bytes, decoded 950 bytes, 215 instructions
- Body SHA256: `f770606ad99a64560ec29458b94503325040d7af209dc2a6c6314034cad9d26a`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-274-0xf6bf6.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xf6bf6.txt`

<!-- procedure-contracts: 0xf6bf6 -->

## Observed static contract
- Direct callees observed: 0xabb1 (FUN_00deabb1), 0xabb1 (FUN_00deabb1), 0xf8ab1 (FUN_00ed8ab1), 0xf7040 (FUN_00ed7040), 0x1554c (FUN_00df554c), 0xf8b55 (FUN_00ed8b55), 0xf8ab1 (FUN_00ed8ab1), 0xf7040 (FUN_00ed7040)
- Direct callers observed (1 total): 0xf6bbd (FUN_00ed6b05)
- Branch census: `{"calls_direct": 12, "calls_indirect": 2, "jumps_conditional": 7, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: movss:43, mov:32, mulss:27, movaps:18, push:14, call:14, addss:10, lea:10, xorps:9, subss:8, comiss:5, pop:4
- SSE/FPU mnemonics: addss, comiss, movss, mulss, subss
- Stack memory operands: 59
- Image immediates referenced: 0x123c034, 0xdeabb1, 0xdeabb1, 0x11fd1ec, 0xed6f99, 0x11fd078, 0xed6cca, 0xed6cca

## Supported behavioral claims
This body a 215-instruction body over 950 retained bytes with 1 observed direct callers. Mnemonic profile: movss:43, mov:32, mulss:27, movaps:18, push:14, call:14, addss:10, lea:10. Branch census: {"calls_direct": 12, "calls_indirect": 2, "jumps_conditional": 7, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0xabb1 (FUN_00deabb1), 0xabb1 (FUN_00deabb1), 0xf8ab1 (FUN_00ed8ab1), 0xf7040 (FUN_00ed7040), 0x1554c (FUN_00df554c), 0xf8b55 (FUN_00ed8b55). Direct callers (sample): 0xf6bbd (FUN_00ed6b05). SSE/FPU mnemonics: addss, comiss, movss, mulss, subss. These are static observations from the retained linear decode of 0xf6bf6; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 215 instructions)
```asm
00ed6bf6 push ebx
00ed6bf7 mov ebx esp
00ed6bf9 push ecx
00ed6bfa push ecx
00ed6bfb and esp 0xfffffff0
00ed6bfe add esp 4
00ed6c01 push ebp
00ed6c02 mov ebp dword ptr [ebx + 4]
00ed6c05 mov dword ptr [esp + 4] ebp
00ed6c09 mov ebp esp
00ed6c0b sub esp 0x188
00ed6c11 mov eax dword ptr [0x123c034]
00ed6c16 xor eax ebp
00ed6c18 mov dword ptr [ebp - 4] eax
00ed6c1b push esi
00ed6c1c push edi
00ed6c1d mov esi edx
00ed6c1f mov edi ecx
00ed6c21 call 0xdeabb1
00ed6c26 mov ecx esi
00ed6c28 mov dword ptr [ebp - 0x178] eax
00ed6c2e call 0xdeabb1
00ed6c33 mov edx dword ptr [ebp - 0x178]
00ed6c39 movss xmm3 dword ptr [eax + 0x30]
00ed6c3e subss xmm3 dword ptr [edx + 0x30]
00ed6c43 movss xmm4 dword ptr [eax + 0x34]
00ed6c48 subss xmm4 dword ptr [edx + 0x34]
00ed6c4d movss xmm5 dword ptr [eax + 0x38]
00ed6c52 subss xmm5 dword ptr [edx + 0x38]
00ed6c57 movss xmm1 dword ptr [eax + 0x4c]
00ed6c5c movaps xmm2 xmm3
00ed6c5f addss xmm1 dword ptr [edx + 0x4c]
```

## Acceptance
The per-RVA result in [acceptance-t274.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t274.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-274` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
