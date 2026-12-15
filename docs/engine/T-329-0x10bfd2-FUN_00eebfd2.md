# FUN_00eebfd2 (0x10bfd2)

- Ticket: T-329
- RVA: `0x10bfd2` / VA: `0xeebfd2`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 647 bytes, decoded 647 bytes, 154 instructions
- Body SHA256: `3fefe88f3034276f1e1fb52eafa3c2b4c03cd234e3f65a71da86646edb2498c8`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-329-0x10bfd2.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x10bfd2.txt`

<!-- procedure-contracts: 0x10bfd2 -->

## Observed static contract
- Direct callees observed: 0x10ac65 (FUN_00eeac65), 0x271a71 (FUN_01051a71), 0x333966 (FUN_01113966), 0x271d6b (FUN_01051d6b), 0x2701b1 (FUN_010501b1), 0x271991 (FUN_01051991), 0x2719cc (FUN_010519cc), 0x1756f (FUN_00df756f)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 9, "jumps_conditional": 18, "jumps_direct": 4, "returns": 1}`
- Mnemonic profile: mov:40, push:14, movss:12, cmp:11, je:10, call:9, jne:8, test:8, movsd:6, lea:6, mulss:5, jmp:4
- SSE/FPU mnemonics: addsd, addss, cvtps2pd, movsd, movss, mulss, subsd
- Stack memory operands: 14
- Image immediates referenced: 0x1246530, 0x1246538, 0x1246530, 0x1246538, 0xeec07d, 0xeec07d, 0xeeac65, 0xeec1bb

## Supported behavioral claims
This body a 154-instruction body over 647 retained bytes with 0 observed direct callers. Mnemonic profile: mov:40, push:14, movss:12, cmp:11, je:10, call:9, jne:8, test:8. Branch census: {"calls_direct": 9, "jumps_conditional": 18, "jumps_direct": 4, "returns": 1}. Resolved callees (sample): 0x10ac65 (FUN_00eeac65), 0x271a71 (FUN_01051a71), 0x333966 (FUN_01113966), 0x271d6b (FUN_01051d6b), 0x2701b1 (FUN_010501b1), 0x271991 (FUN_01051991). Direct callers (sample): none observed. SSE/FPU mnemonics: addsd, addss, cvtps2pd, movsd, movss, mulss, subsd. These are static observations from the retained linear decode of 0x10bfd2; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 154 instructions)
```asm
00eebfd2 push ebp
00eebfd3 mov ebp esp
00eebfd5 sub esp 0x1c
00eebfd8 movss xmm0 dword ptr [0x12face4]
00eebfe0 mulss xmm0 dword ptr [0x14b83d0]
00eebfe8 push ebx
00eebfe9 push esi
00eebfea push edi
00eebfeb cvtps2pd xmm1 xmm0
00eebfee xor ebx ebx
00eebff0 movsd xmm0 qword ptr [0x1246530]
00eebff8 subsd xmm1 xmm0
00eebffc movsd xmm0 qword ptr [0x1246538]
00eec004 addsd xmm0 xmm1
00eec008 movsd qword ptr [ebp - 8] xmm0
00eec00d movss xmm0 dword ptr [0x14b83d8]
00eec015 mulss xmm0 dword ptr [0x12face4]
00eec01d mov edi dword ptr [ebp - 8]
00eec020 shl edi 4
00eec023 cvtps2pd xmm1 xmm0
00eec026 movsd xmm0 qword ptr [0x1246530]
00eec02e subsd xmm1 xmm0
00eec032 movsd xmm0 qword ptr [0x1246538]
00eec03a mov ecx dword ptr [0x126c0d4]
00eec040 addsd xmm0 xmm1
00eec044 movsd qword ptr [ebp - 8] xmm0
00eec049 mov edx dword ptr [ebp - 8]
00eec04c shl edx 4
00eec04f mov dword ptr [ebp - 4] edx
00eec052 cmp dword ptr [0x126c0d0] ebx
00eec058 jne 0xeec07d
00eec05a test ecx ecx
```

## Acceptance
The per-RVA result in [acceptance-t329.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t329.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-329` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
