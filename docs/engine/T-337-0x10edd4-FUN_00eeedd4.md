# FUN_00eeedd4 (0x10edd4)

- Ticket: T-337
- RVA: `0x10edd4` / VA: `0xeeedd4`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 336 bytes, decoded 336 bytes, 88 instructions
- Body SHA256: `5b68d33dae7b45def2ddff15b6bc6a3a27dd58dd781397097be18e79f7e890d1`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0x10edd4.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x10edd4.txt`

<!-- procedure-contracts: 0x10edd4 -->

## Observed static contract
- Direct callees observed: 0x333966 (FUN_01113966), 0x333966 (FUN_01113966), 0x333966 (FUN_01113966), 0x333966 (FUN_01113966)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 4, "jumps_conditional": 6, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:21, movsd:10, movss:6, cmp:6, jne:6, mulss:4, call:4, push:3, dec:3, lea:2, movd:2, cvtdq2ps:2
- SSE/FPU mnemonics: addsd, addss, cvtdq2ps, cvtps2pd, movsd, movss, mulss, subsd, subss
- Stack memory operands: 14
- Image immediates referenced: 0x1247ca8, 0x1113966, 0x11fd1d4, 0x1246530, 0x11fd1d4, 0x1246538, 0x1247cb8, 0x1113966

## Supported behavioral claims
This body a 88-instruction body over 336 retained bytes with 0 observed direct callers. Mnemonic profile: mov:21, movsd:10, movss:6, cmp:6, jne:6, mulss:4, call:4, push:3. Branch census: {"calls_direct": 4, "jumps_conditional": 6, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x333966 (FUN_01113966), 0x333966 (FUN_01113966), 0x333966 (FUN_01113966), 0x333966 (FUN_01113966). Direct callers (sample): none observed. SSE/FPU mnemonics: addsd, addss, cvtdq2ps, cvtps2pd, movsd, movss, mulss, subsd, subss. These are static observations from the retained linear decode of 0x10edd4; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 88 instructions)
```asm
00eeedd4 push ebp
00eeedd5 mov ebp esp
00eeedd7 sub esp 0x18
00eeedda push esi
00eeeddb push edi
00eeeddc mov esi 0x126c0dc
00eeede1 lea edi [ebp - 0x18]
00eeede4 movsd dword ptr es:[edi] dword ptr [esi]
00eeede5 movsd dword ptr es:[edi] dword ptr [esi]
00eeede6 movsd dword ptr es:[edi] dword ptr [esi]
00eeede7 movsd dword ptr es:[edi] dword ptr [esi]
00eeede8 mov esi dword ptr [ebp + 8]
00eeedeb mov edi 0x1247ca8
00eeedf0 mov ecx edi
00eeedf2 movss xmm0 dword ptr [esi]
00eeedf6 mulss xmm0 dword ptr [0x12facd8]
00eeedfe movss dword ptr [ebp + 8] xmm0
00eeee03 call 0x1113966
00eeee08 movss xmm1 dword ptr [ebp + 8]
00eeee0d dec eax
00eeee0e movd xmm0 eax
00eeee12 cvtdq2ps xmm0 xmm0
00eeee15 mulss xmm0 dword ptr [0x11fd1d4]
00eeee1d subss xmm1 xmm0
00eeee21 movsd xmm0 qword ptr [0x1246530]
00eeee29 addss xmm1 dword ptr [0x11fd1d4]
00eeee31 cvtps2pd xmm1 xmm1
00eeee34 subsd xmm1 xmm0
00eeee38 movsd xmm0 qword ptr [0x1246538]
00eeee40 addsd xmm0 xmm1
00eeee44 movsd qword ptr [ebp - 8] xmm0
00eeee49 mov eax dword ptr [ebp - 8]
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
