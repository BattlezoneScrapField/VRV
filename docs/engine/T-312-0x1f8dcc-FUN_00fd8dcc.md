# FUN_00fd8dcc (0x1f8dcc)

- Ticket: T-312
- RVA: `0x1f8dcc` / VA: `0xfd8dcc`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 887 bytes, decoded 887 bytes, 218 instructions
- Body SHA256: `9493787a1bb4c26a5977cbc8b8af1dc0d4bc9bcf426ed9da9ad7d046106952c4`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-312-0x1f8dcc.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1f8dcc.txt`

<!-- procedure-contracts: 0x1f8dcc -->

## Observed static contract
- Direct callees observed: 0x20493b (FUN_00fe493b), 0x7458d (memset), 0x10a16 (FUN_00df0a16), 0x109ec (FUN_00df09ec), 0xf314a (FUN_00ed314a), 0x20424e (FUN_00fe424e), 0x2b7d70 (FUN_01097d70), 0x15cce7 (FUN_00f3cce7)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 19, "jumps_conditional": 17, "jumps_direct": 5, "returns": 1}`
- Mnemonic profile: mov:49, push:32, movss:28, call:19, lea:14, xor:8, cmp:8, je:7, test:6, pop:6, jmp:5, jne:5
- SSE/FPU mnemonics: addss, comiss, minss, movss, subss
- Stack memory operands: 54
- Image immediates referenced: 0x123c034, 0xfd8e30, 0xfd8e3c, 0xfd9125, 0xfd8e3c, 0xfd8e50, 0xfd8e55, 0xfd9119

## Supported behavioral claims
This body a 218-instruction body over 887 retained bytes with 0 observed direct callers. Mnemonic profile: mov:49, push:32, movss:28, call:19, lea:14, xor:8, cmp:8, je:7. Branch census: {"calls_direct": 19, "jumps_conditional": 17, "jumps_direct": 5, "returns": 1}. Resolved callees (sample): 0x20493b (FUN_00fe493b), 0x7458d (memset), 0x10a16 (FUN_00df0a16), 0x109ec (FUN_00df09ec), 0xf314a (FUN_00ed314a), 0x20424e (FUN_00fe424e). Direct callers (sample): none observed. SSE/FPU mnemonics: addss, comiss, minss, movss, subss. These are static observations from the retained linear decode of 0x1f8dcc; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 218 instructions)
```asm
00fd8dcc push ebp
00fd8dcd mov ebp esp
00fd8dcf and esp 0xfffffff0
00fd8dd2 sub esp 0x118
00fd8dd8 mov eax dword ptr [0x123c034]
00fd8ddd xor eax esp
00fd8ddf mov dword ptr [esp + 0x114] eax
00fd8de6 mov edx dword ptr [ebp + 8]
00fd8de9 xorps xmm2 xmm2
00fd8dec push esi
00fd8ded mov esi ecx
00fd8def mov dword ptr [esp + 0x1c] edx
00fd8df3 push edi
00fd8df4 movss xmm0 dword ptr [edx]
00fd8df8 mov cl byte ptr [esi + 0x444]
00fd8dfe mov eax dword ptr [esi + 0x4a0]
00fd8e04 mov dword ptr [esp + 0x18] eax
00fd8e08 test cl cl
00fd8e0a je 0xfd8e30
00fd8e0c movss xmm1 dword ptr [esi + 0x4b4]
00fd8e14 comiss xmm1 xmm2
00fd8e17 jbe 0xfd8e3c
00fd8e19 subss xmm1 xmm0
00fd8e1d comiss xmm1 xmm2
00fd8e20 movss dword ptr [esi + 0x4b4] xmm1
00fd8e28 ja 0xfd9125
00fd8e2e jmp 0xfd8e3c
00fd8e30 mov eax dword ptr [eax + 0x734]
00fd8e36 mov dword ptr [esi + 0x4b4] eax
00fd8e3c cmp byte ptr [edx + 0x22] 0
00fd8e40 jne 0xfd8e50
00fd8e42 cmp dword ptr [esi + 0x430] 0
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
