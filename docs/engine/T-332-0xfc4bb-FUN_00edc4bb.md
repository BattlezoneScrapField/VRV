# FUN_00edc4bb (0xfc4bb)

- Ticket: T-332
- RVA: `0xfc4bb` / VA: `0xedc4bb`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 175 bytes, decoded 175 bytes, 59 instructions
- Body SHA256: `041eab2aa4d74555fcab5fe5286809b4403494728558c8aa2cef144ddee24ccc`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-332-0xfc4bb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xfc4bb.txt`

<!-- procedure-contracts: 0xfc4bb -->

## Observed static contract
- Direct callees observed: 0x15f25 (FUN_00df5f25), 0x32dd81 (FUN_0110dd81), 0xf3013 (FUN_00ed3013), 0xf3426 (FUN_00ed3426), 0x72e4c (__security_check_cookie)
- Direct callers observed (1 total): 0xfc3f9 (FUN_00edc370)
- Branch census: `{"calls_direct": 5, "jumps_conditional": 3, "returns": 1}`
- Mnemonic profile: push:15, mov:9, call:5, xor:4, lea:4, pop:3, add:2, sub:1, cmp:1, je:1, test:1, js:1
- SSE/FPU mnemonics: comiss, cvtdq2ps, movss, mulss
- Stack memory operands: 7
- Image immediates referenced: 0x123c034, 0x1247375, 0xedc55e, 0x1246b5c, 0xedc55e, 0x11fd140, 0x11fd0ec, 0xedc55e

## Supported behavioral claims
This body a 59-instruction body over 175 retained bytes with 1 observed direct callers. Mnemonic profile: push:15, mov:9, call:5, xor:4, lea:4, pop:3, add:2, sub:1. Branch census: {"calls_direct": 5, "jumps_conditional": 3, "returns": 1}. Resolved callees (sample): 0x15f25 (FUN_00df5f25), 0x32dd81 (FUN_0110dd81), 0xf3013 (FUN_00ed3013), 0xf3426 (FUN_00ed3426), 0x72e4c (__security_check_cookie). Direct callers (sample): 0xfc3f9 (FUN_00edc370). SSE/FPU mnemonics: comiss, cvtdq2ps, movss, mulss. These are static observations from the retained linear decode of 0xfc4bb; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 59 instructions)
```asm
00edc4bb push ebp
00edc4bc mov ebp esp
00edc4be sub esp 0x28
00edc4c1 mov eax dword ptr [0x123c034]
00edc4c6 xor eax ebp
00edc4c8 mov dword ptr [ebp - 4] eax
00edc4cb cmp byte ptr [0x1247375] 0
00edc4d2 je 0xedc55e
00edc4d8 mov ecx dword ptr [0x1246b5c]
00edc4de test ecx ecx
00edc4e0 js 0xedc55e
00edc4e2 mov eax dword ptr [0x12a2ec0]
00edc4e7 movss xmm0 dword ptr [0x11fd140]
00edc4ef movzx eax byte ptr [eax + 0x8b8]
00edc4f6 movd xmm1 eax
00edc4fa cvtdq2ps xmm1 xmm1
00edc4fd mulss xmm1 dword ptr [0x11fd0ec]
00edc505 comiss xmm0 xmm1
00edc508 ja 0xedc55e
00edc50a push esi
00edc50b push edi
00edc50c push ecx
00edc50d lea eax [ebp - 0x24]
00edc510 push 0x1192c28
00edc515 push eax
00edc516 call 0xdf5f25
00edc51b xor edi edi
00edc51d lea eax [ebp - 0x24]
00edc520 push edi
00edc521 push eax
00edc522 call 0x110dd81
00edc527 mov esi eax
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
