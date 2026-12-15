# FUN_00ef3cde (0x113cde)

- Ticket: T-331
- RVA: `0x113cde` / VA: `0xef3cde`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 185 bytes, decoded 185 bytes, 42 instructions
- Body SHA256: `5e851836a92886e92a96a195f42739be70039c20c29f8b926fb93f300f4db4ad`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-331-0x113cde.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x113cde.txt`

<!-- procedure-contracts: 0x113cde -->

## Observed static contract
- Direct callees observed: 0x336ea0 (FUN_01116ea0), 0xd9ab (FUN_00ded9ab), 0x2be5b0 (FUN_0109e5b0), 0xfb434 (FUN_00edb434)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 4, "returns": 1}`
- Mnemonic profile: push:7, movss:7, mov:6, lea:4, call:4, subss:3, mulss:3, addss:3, pop:2, and:1, sub:1, ret:1
- SSE/FPU mnemonics: addss, movss, mulss, subss
- Stack memory operands: 7
- Image immediates referenced: 0x1116ea0, 0xded9ab, 0x109e5b0, 0xedb434

## Supported behavioral claims
This body a 42-instruction body over 185 retained bytes with 0 observed direct callers. Mnemonic profile: push:7, movss:7, mov:6, lea:4, call:4, subss:3, mulss:3, addss:3. Branch census: {"calls_direct": 4, "returns": 1}. Resolved callees (sample): 0x336ea0 (FUN_01116ea0), 0xd9ab (FUN_00ded9ab), 0x2be5b0 (FUN_0109e5b0), 0xfb434 (FUN_00edb434). Direct callers (sample): none observed. SSE/FPU mnemonics: addss, movss, mulss, subss. These are static observations from the retained linear decode of 0x113cde; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 42 instructions)
```asm
00ef3cde push ebp
00ef3cdf mov ebp esp
00ef3ce1 and esp 0xfffffff0
00ef3ce4 sub esp 0x5c
00ef3ce7 movss xmm1 dword ptr [0x14b8440]
00ef3cef lea eax [esp + 0xc]
00ef3cf3 subss xmm1 dword ptr [0x14b8420]
00ef3cfb movss xmm3 dword ptr [0x126c8dc]
00ef3d03 mov ecx 0x14b8410
00ef3d08 push esi
00ef3d09 push 0x14b8430
00ef3d0e push eax
00ef3d0f mulss xmm1 xmm3
00ef3d13 addss xmm1 dword ptr [0x14b8420]
00ef3d1b movss dword ptr [esp + 0xc] xmm1
00ef3d21 movss xmm1 dword ptr [0x14b8444]
00ef3d29 subss xmm1 dword ptr [0x14b8424]
00ef3d31 mulss xmm1 xmm3
00ef3d35 addss xmm1 dword ptr [0x14b8424]
00ef3d3d movss dword ptr [esp + 0x10] xmm1
00ef3d43 movss xmm1 dword ptr [0x14b8448]
00ef3d4b subss xmm1 dword ptr [0x14b8428]
00ef3d53 mulss xmm1 xmm3
00ef3d57 addss xmm1 dword ptr [0x14b8428]
00ef3d5f movss dword ptr [esp + 0x14] xmm1
00ef3d65 call 0x1116ea0
00ef3d6a push eax
00ef3d6b lea eax [esp + 8]
00ef3d6f push eax
00ef3d70 lea ecx [esp + 0x28]
00ef3d74 call 0xded9ab
00ef3d79 mov esi dword ptr [0x13dc298]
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
