# FUN_00eec3aa (0x10c3aa)

- Ticket: T-332
- RVA: `0x10c3aa` / VA: `0xeec3aa`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 905 bytes, decoded 905 bytes, 207 instructions
- Body SHA256: `34002944fa295b44b4ef0199b8ff4776af43d4508ad5cf3b533506da9ec20017`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-332-0x10c3aa.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x10c3aa.txt`

<!-- procedure-contracts: 0x10c3aa -->

## Observed static contract
- Direct callees observed: 0x333966 (FUN_01113966), 0x21e35d (FUN_00ffe35d), 0x2b75e0 (FUN_010975e0), 0x2b7180 (FUN_01097180), 0x1756f (FUN_00df756f), 0x2709cb (FUN_010509cb), 0x270a63 (FUN_01050a63), 0x333966 (FUN_01113966)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 8, "jumps_conditional": 17, "jumps_direct": 3, "returns": 1}`
- Mnemonic profile: movss:46, mov:40, cmp:11, mulss:11, lea:10, movsd:10, push:9, jne:9, call:8, je:7, subss:7, test:5
- SSE/FPU mnemonics: addsd, addss, comiss, cvtps2pd, movsd, movss, mulss, subsd, subss
- Stack memory operands: 28
- Image immediates referenced: 0xeec64b, 0xeec433, 0xeec433, 0xeec46b, 0x1247c58, 0x1113966, 0xeec5d3, 0xeec5d3

## Supported behavioral claims
This body a 207-instruction body over 905 retained bytes with 0 observed direct callers. Mnemonic profile: movss:46, mov:40, cmp:11, mulss:11, lea:10, movsd:10, push:9, jne:9. Branch census: {"calls_direct": 8, "jumps_conditional": 17, "jumps_direct": 3, "returns": 1}. Resolved callees (sample): 0x333966 (FUN_01113966), 0x21e35d (FUN_00ffe35d), 0x2b75e0 (FUN_010975e0), 0x2b7180 (FUN_01097180), 0x1756f (FUN_00df756f), 0x2709cb (FUN_010509cb). Direct callers (sample): none observed. SSE/FPU mnemonics: addsd, addss, comiss, cvtps2pd, movsd, movss, mulss, subsd, subss. These are static observations from the retained linear decode of 0x10c3aa; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 207 instructions)
```asm
00eec3aa push ebp
00eec3ab mov ebp esp
00eec3ad and esp 0xfffffff0
00eec3b0 sub esp 0x78
00eec3b3 xor eax eax
00eec3b5 mov dword ptr [0x126c0b8] eax
00eec3ba push esi
00eec3bb push edi
00eec3bc mov esi 0x126c0a8
00eec3c1 lea edi [esp + 0x30]
00eec3c5 movsd dword ptr es:[edi] dword ptr [esi]
00eec3c6 movsd dword ptr es:[edi] dword ptr [esi]
00eec3c7 movsd dword ptr es:[edi] dword ptr [esi]
00eec3c8 movsd dword ptr es:[edi] dword ptr [esi]
00eec3c9 mov edi dword ptr [0x126c0bc]
00eec3cf test edi edi
00eec3d1 je 0xeec64b
00eec3d7 or dword ptr [edi + 0xfc] 5
00eec3de lea esi [edi + 0x50]
00eec3e1 mov ecx dword ptr [0x126c0d4]
00eec3e7 test cl 1
00eec3ea jne 0xeec433
00eec3ec movss xmm0 dword ptr [0x14b83d0]
00eec3f4 mov edx dword ptr [0x126c0c0]
00eec3fa movss dword ptr [esi + 0x30] xmm0
00eec3ff movss xmm0 dword ptr [0x14b83d4]
00eec407 movss dword ptr [esi + 0x34] xmm0
00eec40c movss xmm0 dword ptr [0x14b83d8]
00eec414 movss dword ptr [esi + 0x38] xmm0
00eec419 cmp byte ptr [edx + 0x16f7] al
00eec41f jne 0xeec433
00eec421 movss xmm0 dword ptr [esi + 0x34]
```

## Acceptance
The per-RVA result in [acceptance-t332.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t332.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-332` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
