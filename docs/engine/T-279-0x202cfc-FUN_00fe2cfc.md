# FUN_00fe2cfc (0x202cfc)

- Ticket: T-279
- RVA: `0x202cfc` / VA: `0xfe2cfc`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 748 bytes, decoded 748 bytes, 178 instructions
- Body SHA256: `1faad56e92828bd39ca299dfb417c9a187f1dceec8f081976b807a17b68054b5`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-279-0x202cfc.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x202cfc.txt`

<!-- procedure-contracts: 0x202cfc -->

## Observed static contract
- Direct callees observed: 0x74530 (__alloca_probe), 0x141d23 (FUN_00f21d23), 0x21ea97 (FUN_00ffea97), 0xa614c (FUN_00e8614c), 0xabb1 (FUN_00deabb1), 0xa611e (FUN_00e8611e), 0x72e4c (__security_check_cookie)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 7, "jumps_conditional": 17, "jumps_direct": 4, "returns": 1}`
- Mnemonic profile: mulss:30, mov:27, movss:15, addss:13, movaps:11, test:9, call:7, xor:7, jne:7, lea:6, push:5, and:5
- SSE/FPU mnemonics: addss, comiss, divss, movss, mulss, subss
- Stack memory operands: 41
- Image immediates referenced: 0xe54530, 0x123c034, 0xf21d23, 0xffea97, 0x11fd1d4, 0xe8614c, 0xfe2fb5, 0xfe2fb5

## Supported behavioral claims
This body a 178-instruction body over 748 retained bytes with 0 observed direct callers. Mnemonic profile: mulss:30, mov:27, movss:15, addss:13, movaps:11, test:9, call:7, xor:7. Branch census: {"calls_direct": 7, "jumps_conditional": 17, "jumps_direct": 4, "returns": 1}. Resolved callees (sample): 0x74530 (__alloca_probe), 0x141d23 (FUN_00f21d23), 0x21ea97 (FUN_00ffea97), 0xa614c (FUN_00e8614c), 0xabb1 (FUN_00deabb1), 0xa611e (FUN_00e8611e). Direct callers (sample): none observed. SSE/FPU mnemonics: addss, comiss, divss, movss, mulss, subss. These are static observations from the retained linear decode of 0x202cfc; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 178 instructions)
```asm
00fe2cfc push ebp
00fe2cfd mov ebp esp
00fe2cff and esp 0xfffffff0
00fe2d02 mov eax 0x40a8
00fe2d07 call 0xe54530
00fe2d0c mov eax dword ptr [0x123c034]
00fe2d11 xor eax esp
00fe2d13 mov dword ptr [esp + 0x40a4] eax
00fe2d1a push esi
00fe2d1b push edi
00fe2d1c mov edi ecx
00fe2d1e lea eax [esp + 0x60]
00fe2d22 push eax
00fe2d23 mov ecx dword ptr [edi + 0x430]
00fe2d29 mov esi dword ptr [edi + 0x4a0]
00fe2d2f call 0xf21d23
00fe2d34 lea edx [esp + 0x60]
00fe2d38 lea ecx [esp + 0x20]
00fe2d3c call 0xffea97
00fe2d41 movss xmm4 dword ptr [esi + 0x730]
00fe2d49 lea ecx [esp + 0xa0]
00fe2d50 movss xmm2 dword ptr [esp + 0x88]
00fe2d59 movaps xmm0 xmm4
00fe2d5c movss xmm1 dword ptr [esp + 0x80]
00fe2d65 movaps xmm3 xmm4
00fe2d68 mulss xmm0 xmm4
00fe2d6c xor eax eax
00fe2d6e mov dword ptr [esp + 0x14] eax
00fe2d72 mulss xmm2 xmm4
00fe2d76 mov dword ptr [esp + 0x40a0] eax
00fe2d7d movss dword ptr [esp + 0x1c] xmm0
00fe2d83 xorps xmm0 xmm0
```

## Acceptance
The per-RVA result in [acceptance-t279.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t279.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-279` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
