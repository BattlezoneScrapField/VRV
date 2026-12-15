# FUN_00dfc1df (0x1c1df)

- Ticket: T-337
- RVA: `0x1c1df` / VA: `0xdfc1df`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 569 bytes, decoded 569 bytes, 161 instructions
- Body SHA256: `63578f2c08ef3ea00b974681ec7d12feaf2a82964ae9e9b5cc44e3fd8598a089`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0x1c1df.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1c1df.txt`

<!-- procedure-contracts: 0x1c1df -->

## Observed static contract
- Direct callees observed: 0x2c7410 (FUN_010a7410), 0x2cd5a0 (FUN_010ad5a0), 0x2c7680 (FUN_010a7680), 0x74575 (memcpy), 0x2c76c0 (FUN_010a76c0), 0x2cdcc0 (FUN_010adcc0), 0x74575 (memcpy), 0x2cde60 (FUN_010ade60)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 15, "jumps_conditional": 9, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: push:32, mov:32, call:15, movss:10, movups:8, lea:7, je:7, addss:6, test:6, add:5, pop:5, movaps:3
- SSE/FPU mnemonics: addss, cvtdq2ps, divss, movss, mulss, subss
- Stack memory operands: 20
- Image immediates referenced: 0x11fd27c, 0x11fd0a0, 0xdfc2ae, 0x11fd3f4, 0xdfc26e, 0x10a7410, 0xdfc412, 0x10ad5a0

## Supported behavioral claims
This body a 161-instruction body over 569 retained bytes with 0 observed direct callers. Mnemonic profile: push:32, mov:32, call:15, movss:10, movups:8, lea:7, je:7, addss:6. Branch census: {"calls_direct": 15, "jumps_conditional": 9, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x2c7410 (FUN_010a7410), 0x2cd5a0 (FUN_010ad5a0), 0x2c7680 (FUN_010a7680), 0x74575 (memcpy), 0x2c76c0 (FUN_010a76c0), 0x2cdcc0 (FUN_010adcc0). Direct callers (sample): none observed. SSE/FPU mnemonics: addss, cvtdq2ps, divss, movss, mulss, subss. These are static observations from the retained linear decode of 0x1c1df; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 161 instructions)
```asm
00dfc1df push ebp
00dfc1e0 mov ebp esp
00dfc1e2 sub esp 0x1c
00dfc1e5 movss xmm1 dword ptr [0x126c8dc]
00dfc1ed mov eax ecx
00dfc1ef push esi
00dfc1f0 movss xmm5 dword ptr [0x11fd27c]
00dfc1f8 xorps xmm4 xmm4
00dfc1fb push edi
00dfc1fc movss xmm0 dword ptr [eax + 0x160]
00dfc204 movss xmm3 dword ptr [eax + 0x164]
00dfc20c mov edi dword ptr [0x126d880]
00dfc212 subss xmm3 xmm0
00dfc216 movss xmm2 dword ptr [eax + 0x16c]
00dfc21e mov dword ptr [ebp - 0xc] eax
00dfc221 mov esi dword ptr [edi + 8]
00dfc224 mov edx esi
00dfc226 mulss xmm3 xmm1
00dfc22a sar edx 1
00dfc22c addss xmm3 xmm0
00dfc230 movss xmm0 dword ptr [eax + 0x168]
00dfc238 subss xmm2 xmm0
00dfc23c lea eax [edx - 1]
00dfc23f mulss xmm2 xmm1
00dfc243 addss xmm2 xmm0
00dfc247 movd xmm0 eax
00dfc24b cvtdq2ps xmm0 xmm0
00dfc24e addss xmm0 dword ptr [0x11fd0a0]
00dfc256 divss xmm5 xmm0
00dfc25a test edx edx
00dfc25c jle 0xdfc2ae
00dfc25e movaps xmm1 xmm2
```

## Acceptance
The per-RVA result in [acceptance-t337.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t337.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-337` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
