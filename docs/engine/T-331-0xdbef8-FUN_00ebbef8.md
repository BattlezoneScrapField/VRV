# FUN_00ebbef8 (0xdbef8)

- Ticket: T-331
- RVA: `0xdbef8` / VA: `0xebbef8`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 109 bytes, decoded 109 bytes, 37 instructions
- Body SHA256: `756d2d2f0b851af6ba444cb8f65f9773c43ae1f003226e2ac9ebca1eeea9402e`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-331-0xdbef8.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xdbef8.txt`

<!-- procedure-contracts: 0xdbef8 -->

## Observed static contract
- Direct callees observed: 0xdc331 (FUN_00ebc331), 0x156c88 (FUN_00f36c88), 0xabb1 (FUN_00deabb1), 0xabb1 (FUN_00deabb1)
- Direct callers observed (1 total): 0xdc3e9 (FUN_00ebc3ad)
- Branch census: `{"calls_direct": 4, "jumps_conditional": 4, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:7, call:4, push:3, pop:3, test:2, jne:2, movss:2, subss:2, mulss:2, cmp:1, je:1, lea:1
- SSE/FPU mnemonics: addss, comiss, movss, mulss, subss
- Stack memory operands: 1
- Image immediates referenced: 0xebc331, 0xebbf5e, 0xebbf5a, 0xf36c88, 0xebbf5a, 0xdeabb1, 0xdeabb1, 0x11fd730

## Supported behavioral claims
This body a 37-instruction body over 109 retained bytes with 1 observed direct callers. Mnemonic profile: mov:7, call:4, push:3, pop:3, test:2, jne:2, movss:2, subss:2. Branch census: {"calls_direct": 4, "jumps_conditional": 4, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0xdc331 (FUN_00ebc331), 0x156c88 (FUN_00f36c88), 0xabb1 (FUN_00deabb1), 0xabb1 (FUN_00deabb1). Direct callers (sample): 0xdc3e9 (FUN_00ebc3ad). SSE/FPU mnemonics: addss, comiss, movss, mulss, subss. These are static observations from the retained linear decode of 0xdbef8; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 37 instructions)
```asm
00ebbef8 push ebp
00ebbef9 mov ebp esp
00ebbefb push edi
00ebbefc mov edi ecx
00ebbefe mov ecx dword ptr [ebp + 8]
00ebbf01 call 0xebc331
00ebbf06 test al al
00ebbf08 jne 0xebbf5e
00ebbf0a cmp dword ptr [edi + 0x28] 8
00ebbf0e jne 0xebbf5a
00ebbf10 mov ecx dword ptr [edi + 0x2c]
00ebbf13 call 0xf36c88
00ebbf18 test eax eax
00ebbf1a je 0xebbf5a
00ebbf1c push esi
00ebbf1d mov ecx eax
00ebbf1f call 0xdeabb1
00ebbf24 mov ecx dword ptr [edi + 0x34]
00ebbf27 lea esi [eax + 0x30]
00ebbf2a call 0xdeabb1
00ebbf2f movss xmm0 dword ptr [eax + 0x38]
00ebbf34 add eax 0x30
00ebbf37 subss xmm0 dword ptr [esi + 8]
00ebbf3c movss xmm1 dword ptr [eax]
00ebbf40 subss xmm1 dword ptr [esi]
00ebbf44 mulss xmm0 xmm0
00ebbf48 pop esi
00ebbf49 mulss xmm1 xmm1
00ebbf4d addss xmm0 xmm1
00ebbf51 comiss xmm0 dword ptr [0x11fd730]
00ebbf58 ja 0xebbf5e
00ebbf5a mov al 1
```

## Acceptance
The per-RVA result in [acceptance-t331.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t331.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-331` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
