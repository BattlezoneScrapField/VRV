# FUN_010fce6c (0x31ce6c)

- Ticket: T-571
- RVA: `0x31ce6c` / VA: `0x10fce6c`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 158 bytes, decoded 158 bytes, 38 instructions
- Body SHA256: `8970280ab31802e1553acfc2540a9f96b5579fd098d2be01ebbb7ba3c4a24145`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-571-0x31ce6c.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x31ce6c.txt`

<!-- procedure-contracts: 0x31ce6c -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (2 total): 0x31eb59 (FUN_010fea33), 0x31f0f7 (FUN_010fea33)
- Branch census: `{"jumps_conditional": 1, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: movd:6, cvtdq2ps:6, mov:5, movss:5, mulss:4, divss:2, add:2, push:1, test:1, je:1, movaps:1, jmp:1
- SSE/FPU mnemonics: cvtdq2ps, divss, movss, mulss
- Stack memory operands: 4
- Image immediates referenced: 0x10fcf04, 0x11fd27c, 0x10fcf06

## Supported behavioral claims
A 38-instruction body over 158 retained bytes with 2 observed direct callers. Mnemonic profile: movd:6, cvtdq2ps:6, mov:5, movss:5, mulss:4, divss:2, add:2, push:1, test:1, je:1, movaps:1, jmp:1. Branch census: {"jumps_conditional": 1, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x31eb59 (FUN_010fea33), 0x31f0f7 (FUN_010fea33). SSE/FPU mnemonics: cvtdq2ps, divss, movss, mulss. These are static observations from the retained linear decode of 0x31ce6c; no runtime behavior is claimed.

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
010fce6c push ebp
010fce6d mov ebp esp
010fce6f mov eax dword ptr [ecx + 0x190]
010fce75 test eax eax
010fce77 je 0x10fcf04
010fce7d movd xmm0 dword ptr [eax + 0x64]
010fce82 movss xmm3 dword ptr [0x11fd27c]
010fce8a cvtdq2ps xmm0 xmm0
010fce8d movaps xmm4 xmm3
010fce90 divss xmm4 xmm0
010fce94 movd xmm0 dword ptr [eax + 0x60]
010fce99 cvtdq2ps xmm0 xmm0
010fce9c mov eax dword ptr [ecx + 0x144]
010fcea2 add eax dword ptr [ebp + 8]
010fcea5 divss xmm3 xmm0
010fcea9 movd xmm0 dword ptr [ebp + 8]
010fceae cvtdq2ps xmm0 xmm0
010fceb1 movd xmm2 eax
010fceb5 mov eax dword ptr [ecx + 0x148]
010fcebb add eax dword ptr [ebp + 0xc]
010fcebe mulss xmm0 xmm3
010fcec2 cvtdq2ps xmm2 xmm2
010fcec5 movd xmm1 eax
010fcec9 mov al 1
010fcecb movss dword ptr [ecx + 0x194] xmm0
010fced3 movd xmm0 dword ptr [ebp + 0xc]
010fced8 cvtdq2ps xmm1 xmm1
010fcedb cvtdq2ps xmm0 xmm0
010fcede mulss xmm2 xmm3
010fcee2 mulss xmm1 xmm4
010fcee6 mulss xmm0 xmm4
010fceea movss dword ptr [ecx + 0x19c] xmm2
```

## Acceptance
The per-RVA result in [acceptance-t571.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t571.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-571` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
