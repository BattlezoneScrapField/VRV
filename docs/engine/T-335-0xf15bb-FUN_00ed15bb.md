# FUN_00ed15bb (0xf15bb)

- Ticket: T-335
- RVA: `0xf15bb` / VA: `0xed15bb`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 259 bytes, decoded 259 bytes, 67 instructions
- Body SHA256: `7ffca51db331839a128f2a582bbb7e62d10d724b64979df5565a31d4ede77ae2`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-335-0xf15bb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xf15bb.txt`

<!-- procedure-contracts: 0xf15bb -->

## Observed static contract
- Direct callees observed: 0xf01a6 (FUN_00ed01a6)
- Direct callers observed (9 total): 0xf2378 (FUN_00ed230a), 0xff1a8 (FUN_00ededb4), 0xff70c (FUN_00edf1b3), 0xffdd4 (unnamed), 0x10084b (unnamed), 0x100ac7 (unnamed), 0x100e83 (unnamed), 0x10238d (FUN_00ee129b)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 10, "returns": 1}`
- Mnemonic profile: movss:9, mov:8, cmp:8, je:5, jne:4, movzx:4, movd:4, cvtdq2ps:4, mulss:4, push:3, pop:3, test:2
- SSE/FPU mnemonics: cvtdq2ps, maxss, minss, movss, mulss
- Stack memory operands: 4
- Image immediates referenced: 0xed15d2, 0xed15e1, 0xed15f0, 0xed16ba, 0x11fd0ec, 0xed161b, 0xed1630, 0xed1645

## Supported behavioral claims
This body a 67-instruction body over 259 retained bytes with 9 observed direct callers. Mnemonic profile: movss:9, mov:8, cmp:8, je:5, jne:4, movzx:4, movd:4, cvtdq2ps:4. Branch census: {"calls_direct": 1, "jumps_conditional": 10, "returns": 1}. Resolved callees (sample): 0xf01a6 (FUN_00ed01a6). Direct callers (sample): 0xf2378 (FUN_00ed230a), 0xff1a8 (FUN_00ededb4), 0xff70c (FUN_00edf1b3), 0xffdd4 (unnamed), 0x10084b (unnamed), 0x100ac7 (unnamed). SSE/FPU mnemonics: cvtdq2ps, maxss, minss, movss, mulss. These are static observations from the retained linear decode of 0xf15bb; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 67 instructions)
```asm
00ed15bb push ebp
00ed15bc mov ebp esp
00ed15be push esi
00ed15bf mov esi dword ptr [0x12a2ec0]
00ed15c5 push edi
00ed15c6 cmp edx -1
00ed15c9 jne 0xed15d2
00ed15cb movzx edx byte ptr [esi + 0x8b9]
00ed15d2 mov ecx dword ptr [ebp + 8]
00ed15d5 cmp ecx -1
00ed15d8 jne 0xed15e1
00ed15da movzx ecx byte ptr [esi + 0x8ba]
00ed15e1 mov eax dword ptr [ebp + 0xc]
00ed15e4 cmp eax -1
00ed15e7 jne 0xed15f0
00ed15e9 movzx eax byte ptr [esi + 0x8cc]
00ed15f0 mov edi dword ptr [0x126ac68]
00ed15f6 test edi edi
00ed15f8 je 0xed16ba
00ed15fe movss xmm1 dword ptr [0x11fd0ec]
00ed1606 cmp edx -2
00ed1609 je 0xed161b
00ed160b movd xmm0 edx
00ed160f cvtdq2ps xmm0 xmm0
00ed1612 mulss xmm0 xmm1
00ed1616 movss dword ptr [edi + 8] xmm0
00ed161b cmp ecx -2
00ed161e je 0xed1630
00ed1620 movd xmm0 ecx
00ed1624 cvtdq2ps xmm0 xmm0
00ed1627 mulss xmm0 xmm1
00ed162b movss dword ptr [edi + 0xc] xmm0
```

## Acceptance
The per-RVA result in [acceptance-t335.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t335.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-335` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
