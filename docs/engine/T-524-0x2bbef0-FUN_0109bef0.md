# FUN_0109bef0 (0x2bbef0)

- Ticket: T-524
- RVA: `0x2bbef0` / VA: `0x109bef0`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 570 bytes, decoded 570 bytes, 143 instructions
- Body SHA256: `f01490725b366cceee389f172e919f6026f07e44ff2ac2f421485f82f926511d`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-524-0x2bbef0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2bbef0.txt`

<!-- procedure-contracts: 0x2bbef0 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (3 total): 0x1ee6a8 (FUN_00fce486), 0x2bb918 (FUN_0109b8f0), 0x2bbed2 (FUN_0109bdc0)
- Branch census: `{"jumps_conditional": 6, "returns": 2}`
- Mnemonic profile: movss:25, addss:20, mov:15, mulss:14, sar:12, and:11, movaps:9, test:6, jne:6, subss:6, neg:6, or:5
- SSE/FPU mnemonics: addss, movss, mulss, subss
- Stack memory operands: 25
- Image immediates referenced: 0x109c120, 0x109c120, 0x109c120, 0x109c120, 0x109c120, 0x109c120

## Supported behavioral claims
A 143-instruction body over 570 retained bytes with 3 observed direct callers. Mnemonic profile: movss:25, addss:20, mov:15, mulss:14, sar:12, and:11, movaps:9, test:6, jne:6, subss:6, neg:6, or:5. Branch census: {"jumps_conditional": 6, "returns": 2}. Resolved callees (sample): none. Direct callers (sample): 0x1ee6a8 (FUN_00fce486), 0x2bb918 (FUN_0109b8f0), 0x2bbed2 (FUN_0109bdc0). SSE/FPU mnemonics: addss, movss, mulss, subss. These are static observations from the retained linear decode of 0x2bbef0; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 143 instructions)
```asm
0109bef0 push ebp
0109bef1 mov ebp esp
0109bef3 movss xmm1 dword ptr [ecx + 0x278]
0109befb push esi
0109befc mov esi dword ptr [ebp + 8]
0109beff movss xmm3 dword ptr [esi + 8]
0109bf04 mulss xmm1 xmm3
0109bf08 addss xmm1 dword ptr [ecx + 0x27c]
0109bf10 movaps xmm0 xmm1
0109bf13 addss xmm0 xmm2
0109bf17 movss dword ptr [ebp + 8] xmm0
0109bf1c mov eax dword ptr [ebp + 8]
0109bf1f sar eax 0x1f
0109bf22 test al 1
0109bf24 jne 0x109c120
0109bf2a subss xmm1 xmm2
0109bf2e movss dword ptr [ebp + 8] xmm1
0109bf33 movss xmm1 dword ptr [ecx + 0x268]
0109bf3b mov edx dword ptr [ebp + 8]
0109bf3e mulss xmm1 xmm3
0109bf42 sar edx 0x1f
0109bf45 neg edx
0109bf47 and edx 1
0109bf4a addss xmm1 dword ptr [ecx + 0x26c]
0109bf52 movaps xmm0 xmm1
0109bf55 addss xmm0 xmm2
0109bf59 movss dword ptr [ebp + 8] xmm0
0109bf5e mov eax dword ptr [ebp + 8]
0109bf61 sar eax 0x1f
0109bf64 test al 1
0109bf66 jne 0x109c120
0109bf6c movss xmm4 dword ptr [esi]
```

## Acceptance
The per-RVA result in [acceptance-t524.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t524.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-524` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
