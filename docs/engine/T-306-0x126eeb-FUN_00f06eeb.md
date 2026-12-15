# FUN_00f06eeb (0x126eeb)

- Ticket: T-306
- RVA: `0x126eeb` / VA: `0xf06eeb`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 840 bytes, decoded 840 bytes, 251 instructions
- Body SHA256: `e9dd6a9f08ac75a22979ed6b0b67b7bf5b88abcf5e16a6dd317d84983a9a23a3`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-306-0x126eeb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x126eeb.txt`

<!-- procedure-contracts: 0x126eeb -->

## Observed static contract
- Direct callees observed: 0x336ea0 (FUN_01116ea0), 0x336ea0 (FUN_01116ea0), 0x336ea0 (FUN_01116ea0), 0x336d50 (FUN_01116d50), 0x72e4c (__security_check_cookie)
- Direct callers observed (2 total): 0x127288 (FUN_00f07233), 0x1272c6 (FUN_00f07233)
- Branch census: `{"calls_direct": 5, "jumps_conditional": 20, "jumps_direct": 7, "returns": 1}`
- Mnemonic profile: mov:85, test:20, movss:17, je:14, push:13, add:10, lea:10, imul:9, subss:9, mulss:9, addss:9, jmp:7
- SSE/FPU mnemonics: addss, comiss, movss, mulss, subss
- Stack memory operands: 77
- Image immediates referenced: 0x123c034, 0xf07220, 0xf07220, 0x11fd04c, 0x11ff150, 0xf06f66, 0xf06f68, 0xf07220

## Supported behavioral claims
This body a 251-instruction body over 840 retained bytes with 2 observed direct callers. Mnemonic profile: mov:85, test:20, movss:17, je:14, push:13, add:10, lea:10, imul:9. Branch census: {"calls_direct": 5, "jumps_conditional": 20, "jumps_direct": 7, "returns": 1}. Resolved callees (sample): 0x336ea0 (FUN_01116ea0), 0x336ea0 (FUN_01116ea0), 0x336ea0 (FUN_01116ea0), 0x336d50 (FUN_01116d50), 0x72e4c (__security_check_cookie). Direct callers (sample): 0x127288 (FUN_00f07233), 0x1272c6 (FUN_00f07233). SSE/FPU mnemonics: addss, comiss, movss, mulss, subss. These are static observations from the retained linear decode of 0x126eeb; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 251 instructions)
```asm
00f06eeb push ebx
00f06eec mov ebx esp
00f06eee push ecx
00f06eef push ecx
00f06ef0 and esp 0xfffffff0
00f06ef3 add esp 4
00f06ef6 push ebp
00f06ef7 mov ebp dword ptr [ebx + 4]
00f06efa mov dword ptr [esp + 4] ebp
00f06efe mov ebp esp
00f06f00 sub esp 0x88
00f06f06 mov eax dword ptr [0x123c034]
00f06f0b xor eax ebp
00f06f0d mov dword ptr [ebp - 4] eax
00f06f10 mov eax dword ptr [ebx + 8]
00f06f13 movaps xmm2 xmm0
00f06f16 mov dword ptr [ebp - 0x88] ecx
00f06f1c movss dword ptr [ebp - 0x84] xmm2
00f06f24 mov dword ptr [ebp - 0x5c] eax
00f06f27 push esi
00f06f28 mov esi dword ptr [ebx + 0xc]
00f06f2b push edi
00f06f2c test eax eax
00f06f2e je 0xf07220
00f06f34 test edx edx
00f06f36 je 0xf07220
00f06f3c comiss xmm1 dword ptr [0x11fd04c]
00f06f43 movaps xmm6 xmm1
00f06f46 andps xmm6 xmmword ptr [0x11ff150]
00f06f4d cmovb edx esi
00f06f50 movss dword ptr [ebp - 0x7c] xmm6
00f06f55 mov esi dword ptr [eax + 4]
```

## Acceptance
The per-RVA result in [acceptance-t306.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t306.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-306` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
