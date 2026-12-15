# FUN_00ea2af8 (0xc2af8)

- Ticket: T-338
- RVA: `0xc2af8` / VA: `0xea2af8`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 393 bytes, decoded 393 bytes, 106 instructions
- Body SHA256: `e3963466a83dbe37cd812242770b75d42f0c2b692abb7b13f69a683de58f68db`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0xc2af8.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xc2af8.txt`

<!-- procedure-contracts: 0xc2af8 -->

## Observed static contract
- Direct callees observed: 0xc2c81 (FUN_00ea2c81), 0x2709cb (FUN_010509cb)
- Direct callers observed (1 total): 0xc2ad3 (FUN_00ea2a83)
- Branch census: `{"calls_direct": 2, "calls_indirect": 1, "jumps_conditional": 5, "jumps_direct": 5, "returns": 1}`
- Mnemonic profile: movss:18, mulss:15, mov:9, push:7, subss:7, addss:6, sub:5, je:5, jmp:5, movd:5, cvtdq2ps:5, lea:4
- SSE/FPU mnemonics: addss, cvtdq2ps, divss, movss, mulss, subss
- Stack memory operands: 22
- Image immediates referenced: 0xea2c81, 0xea2b3b, 0xea2b6f, 0x11fd5ac, 0x11fd4d0, 0x11fd520, 0x10509cb, 0xea2c38

## Supported behavioral claims
This body a 106-instruction body over 393 retained bytes with 1 observed direct callers. Mnemonic profile: movss:18, mulss:15, mov:9, push:7, subss:7, addss:6, sub:5, je:5. Branch census: {"calls_direct": 2, "calls_indirect": 1, "jumps_conditional": 5, "jumps_direct": 5, "returns": 1}. Resolved callees (sample): 0xc2c81 (FUN_00ea2c81), 0x2709cb (FUN_010509cb). Direct callers (sample): 0xc2ad3 (FUN_00ea2a83). SSE/FPU mnemonics: addss, cvtdq2ps, divss, movss, mulss, subss. These are static observations from the retained linear decode of 0xc2af8; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 106 instructions)
```asm
00ea2af8 push ebp
00ea2af9 mov ebp esp
00ea2afb sub esp 0x1c
00ea2afe push ebx
00ea2aff push esi
00ea2b00 push edi
00ea2b01 mov dword ptr [ebp - 0x1c] edx
00ea2b04 mov ebx ecx
00ea2b06 call 0xea2c81
00ea2b0b mov esi dword ptr [ebx]
00ea2b0d mov edi eax
00ea2b0f call dword ptr [esi + 0xf0]
00ea2b15 mov ecx dword ptr [ebx + 0x478]
00ea2b1b test al al
00ea2b1d je 0xea2b3b
00ea2b1f movss xmm0 dword ptr [ecx + 0x38ac]
00ea2b27 movss dword ptr [ebp - 8] xmm0
00ea2b2c movss xmm0 dword ptr [ecx + 0x38a8]
00ea2b34 movss dword ptr [ebp - 4] xmm0
00ea2b39 jmp 0xea2b6f
00ea2b3b movd xmm0 dword ptr [ecx + 0x2718]
00ea2b43 movss xmm1 dword ptr [0x11fd5ac]
00ea2b4b cvtdq2ps xmm0 xmm0
00ea2b4e divss xmm1 xmm0
00ea2b52 movaps xmm0 xmm1
00ea2b55 mulss xmm1 dword ptr [0x11fd4d0]
00ea2b5d mulss xmm0 dword ptr [0x11fd520]
00ea2b65 movss dword ptr [ebp - 4] xmm1
00ea2b6a movss dword ptr [ebp - 8] xmm0
00ea2b6f lea eax [ebp - 0x18]
00ea2b72 mov ecx ebx
00ea2b74 push eax
```

## Acceptance
The per-RVA result in [acceptance-t338.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t338.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-338` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
