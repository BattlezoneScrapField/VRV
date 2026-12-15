# FUN_00f7afbc (0x19afbc)

- Ticket: T-537
- RVA: `0x19afbc` / VA: `0xf7afbc`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 270 bytes, decoded 270 bytes, 70 instructions
- Body SHA256: `e05e37da03e2c23e37d87bdf81e327afbdec2ee20b2ec22d9f7d551386d99549`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-537-0x19afbc.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x19afbc.txt`

<!-- procedure-contracts: 0x19afbc -->

## Observed static contract
- Direct callees observed: 0x2be0b0 (FUN_0109e0b0)
- Direct callers observed (2 total): 0x103361 (FUN_00ee2c45), 0x19aea3 (unnamed)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 3, "returns": 1}`
- Mnemonic profile: mov:19, movsd:6, push:5, sub:5, add:4, cmp:3, lea:3, pop:3, movd:2, cvtdq2ps:2, mulss:2, addss:2
- SSE/FPU mnemonics: addsd, addss, cvtdq2ps, cvtps2pd, movsd, mulss, subsd
- Stack memory operands: 9
- Image immediates referenced: 0xf7b0c5, 0x123d5b4, 0x123d764, 0x123d5b0, 0x123d760, 0x123d5ac, 0x1246530, 0x1246538

## Supported behavioral claims
A 70-instruction body over 270 retained bytes with 2 observed direct callers. Mnemonic profile: mov:19, movsd:6, push:5, sub:5, add:4, cmp:3, lea:3, pop:3, movd:2, cvtdq2ps:2, mulss:2, addss:2. Branch census: {"calls_direct": 1, "jumps_conditional": 3, "returns": 1}. Resolved callees (sample): 0x2be0b0 (FUN_0109e0b0). Direct callers (sample): 0x103361 (FUN_00ee2c45), 0x19aea3 (unnamed). SSE/FPU mnemonics: addsd, addss, cvtdq2ps, cvtps2pd, movsd, mulss, subsd. These are static observations from the retained linear decode of 0x19afbc; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 70 instructions)
```asm
00f7afbc push ebp
00f7afbd mov ebp esp
00f7afbf sub esp 0x1c
00f7afc2 cmp dword ptr [0x126ed58] 0
00f7afc9 push ebx
00f7afca push esi
00f7afcb push edi
00f7afcc je 0xf7b0c5
00f7afd2 mov ecx dword ptr [0x13dc278]
00f7afd8 sub ecx dword ptr [0x13dc270]
00f7afde mov eax dword ptr [0x123d5b4]
00f7afe3 mov ebx dword ptr [0x13dc27c]
00f7afe9 sub ebx dword ptr [0x13dc274]
00f7afef movd xmm0 ecx
00f7aff3 cvtdq2ps xmm0 xmm0
00f7aff6 mov dword ptr [0x123d764] eax
00f7affb mov eax dword ptr [0x123d5b0]
00f7b000 mov dword ptr [0x123d760] eax
00f7b005 mulss xmm0 dword ptr [0x126b350]
00f7b00d addss xmm0 dword ptr [0x123d5ac]
00f7b015 cvtps2pd xmm1 xmm0
00f7b018 movsd xmm0 qword ptr [0x1246530]
00f7b020 subsd xmm1 xmm0
00f7b024 movsd xmm0 qword ptr [0x1246538]
00f7b02c mov edx dword ptr [0x123d764]
00f7b032 addsd xmm0 xmm1
00f7b036 movsd qword ptr [ebp - 8] xmm0
00f7b03b mov esi dword ptr [ebp - 8]
00f7b03e lea eax [esi + edx]
00f7b041 cmp eax ecx
00f7b043 jle 0xf7b047
00f7b045 sub esi edx
```

## Acceptance
The per-RVA result in [acceptance-t537.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t537.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-537` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
