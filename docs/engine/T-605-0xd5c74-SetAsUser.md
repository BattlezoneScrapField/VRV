# SetAsUser (0xd5c74)

- Ticket: T-605
- RVA: `0xd5c74` / VA: `0xeb5c74`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 114 bytes, decoded 114 bytes, 38 instructions
- Body SHA256: `e70cf37dab594a68f31be1adaaad0fe8d91b9105f078ca52c1870210b68ed661`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xd5c74.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd5c74.txt`

<!-- procedure-contracts: 0xd5c74 -->

## Observed static contract
- Direct callees observed: 0x156c88 (FUN_00f36c88), 0x1d614c (FUN_00fb614c), 0x1d36d7 (FUN_00fb36d7), 0x155377 (FUN_00f35377), 0x1d610e (FUN_00fb610e), 0x2b75e0 (FUN_010975e0)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 6, "calls_indirect": 2, "jumps_conditional": 2, "jumps_direct": 2, "returns": 1}`
- Mnemonic profile: mov:13, call:8, pop:5, push:4, jmp:2, test:1, je:1, cmp:1, jne:1, movss:1, ret:1
- SSE/FPU mnemonics: movss
- Stack memory operands: 4
- Image immediates referenced: 0xf36c88, 0xeb5ce3, 0xfb614c, 0x123d9f4, 0xfb36d7, 0xeb5cb9, 0xf35377, 0xeb5cca

## Supported behavioral claims
A 38-instruction body over 114 retained bytes with 0 observed direct callers. Mnemonic profile: mov:13, call:8, pop:5, push:4, jmp:2, test:1, je:1, cmp:1, jne:1, movss:1, ret:1. Branch census: {"calls_direct": 6, "calls_indirect": 2, "jumps_conditional": 2, "jumps_direct": 2, "returns": 1}. Resolved callees (sample): 0x156c88 (FUN_00f36c88), 0x1d614c (FUN_00fb614c), 0x1d36d7 (FUN_00fb36d7), 0x155377 (FUN_00f35377), 0x1d610e (FUN_00fb610e), 0x2b75e0 (FUN_010975e0). Direct callers (sample): none observed. SSE/FPU mnemonics: movss. These are static observations from the retained linear decode of 0xd5c74; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 38 instructions)
```asm
00eb5c74 push ebp
00eb5c75 mov ebp esp
00eb5c77 mov ecx dword ptr [ebp + 8]
00eb5c7a push esi
00eb5c7b call 0xf36c88
00eb5c80 mov esi eax
00eb5c82 test esi esi
00eb5c84 je 0xeb5ce3
00eb5c86 mov ecx dword ptr [esi + 0x478]
00eb5c8c push edi
00eb5c8d mov dl byte ptr [ecx + 0x28]
00eb5c90 mov ecx dword ptr [ebp + 0xc]
00eb5c93 call 0xfb614c
00eb5c98 mov edi dword ptr [esi]
00eb5c9a mov ecx dword ptr [0x123d9f4]
00eb5ca0 call 0xfb36d7
00eb5ca5 cmp dword ptr [ebp + 0xc] eax
00eb5ca8 jne 0xeb5cb9
00eb5caa mov ecx esi
00eb5cac call dword ptr [edi + 0x12c]
00eb5cb2 call 0xf35377
00eb5cb7 jmp 0xeb5cca
00eb5cb9 mov ecx dword ptr [ebp + 0xc]
00eb5cbc call 0xfb610e
00eb5cc1 push eax
00eb5cc2 mov ecx esi
00eb5cc4 call dword ptr [edi + 0x130]
00eb5cca movss xmm1 dword ptr [0x11fd27c]
00eb5cd2 mov ecx esi
00eb5cd4 call 0x10975e0
00eb5cd9 pop edi
00eb5cda mov ecx esi
```

## Acceptance
The per-RVA result in [acceptance-t605.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t605.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-605` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
