# FUN_00e9ecec (0xbecec)

- Ticket: T-327
- RVA: `0xbecec` / VA: `0xe9ecec`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 198 bytes, decoded 198 bytes, 50 instructions
- Body SHA256: `f70b0af93c737076dfc833dac23641390dc6a631cf5e707eeb74a180f379b065`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-327-0xbecec.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xbecec.txt`

<!-- procedure-contracts: 0xbecec -->

## Observed static contract
- Direct callees observed: 0xa1e32 (FUN_00e81e32), 0x72e4c (__security_check_cookie)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "calls_indirect": 2, "jumps_conditional": 2, "returns": 1}`
- Mnemonic profile: mov:12, push:5, and:4, movups:4, movaps:4, call:4, pop:3, xor:2, je:2, movss:2, lea:2, sub:1
- SSE/FPU mnemonics: movss, subss
- Stack memory operands: 11
- Image immediates referenced: 0x123c034, 0xe9ed63, 0xe9ed63, 0xe81e32, 0xe52e4c

## Supported behavioral claims
This body a 50-instruction body over 198 retained bytes with 0 observed direct callers. Mnemonic profile: mov:12, push:5, and:4, movups:4, movaps:4, call:4, pop:3, xor:2. Branch census: {"calls_direct": 2, "calls_indirect": 2, "jumps_conditional": 2, "returns": 1}. Resolved callees (sample): 0xa1e32 (FUN_00e81e32), 0x72e4c (__security_check_cookie). Direct callers (sample): none observed. SSE/FPU mnemonics: movss, subss. These are static observations from the retained linear decode of 0xbecec; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 50 instructions)
```asm
00e9ecec push ebp
00e9eced mov ebp esp
00e9ecef and esp 0xfffffff0
00e9ecf2 sub esp 0x58
00e9ecf5 mov eax dword ptr [0x123c034]
00e9ecfa xor eax esp
00e9ecfc mov dword ptr [esp + 0x54] eax
00e9ed00 push esi
00e9ed01 mov esi ecx
00e9ed03 push edi
00e9ed04 movups xmm0 xmmword ptr [esi + 0x950]
00e9ed0b mov eax dword ptr [esi]
00e9ed0d mov edi dword ptr [esi + 0x478]
00e9ed13 movaps xmmword ptr [esp + 0x10] xmm0
00e9ed18 movups xmm0 xmmword ptr [esi + 0x960]
00e9ed1f movaps xmmword ptr [esp + 0x20] xmm0
00e9ed24 movups xmm0 xmmword ptr [esi + 0x970]
00e9ed2b movaps xmmword ptr [esp + 0x30] xmm0
00e9ed30 movups xmm0 xmmword ptr [esi + 0x980]
00e9ed37 movaps xmmword ptr [esp + 0x40] xmm0
00e9ed3c call dword ptr [eax + 0xe4]
00e9ed42 test al al
00e9ed44 je 0xe9ed63
00e9ed46 cmp byte ptr [edi + 0x45b3] 0
00e9ed4d je 0xe9ed63
00e9ed4f movss xmm0 dword ptr [esp + 0x44]
00e9ed55 subss xmm0 dword ptr [edi + 0xbc]
00e9ed5d movss dword ptr [esp + 0x44] xmm0
00e9ed63 or dword ptr [esi + 0xfc] 5
00e9ed6a lea ecx [esi + 0x50]
00e9ed6d lea edx [esp + 0x10]
00e9ed71 call 0xe81e32
```

## Acceptance
The per-RVA result in [acceptance-t327.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t327.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-327` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
