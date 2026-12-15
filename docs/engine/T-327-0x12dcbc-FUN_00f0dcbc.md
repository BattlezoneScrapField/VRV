# FUN_00f0dcbc (0x12dcbc)

- Ticket: T-327
- RVA: `0x12dcbc` / VA: `0xf0dcbc`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 474 bytes, decoded 474 bytes, 119 instructions
- Body SHA256: `78abd9074da0d2431677d46c269e1a5929305479d004e220ac01afb8d1a665ca`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-327-0x12dcbc.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x12dcbc.txt`

<!-- procedure-contracts: 0x12dcbc -->

## Observed static contract
- Direct callees observed: 0x1613a3 (FUN_00f413a3), 0x16b0a5 (FUN_00f4b0a5), 0x16b0a5 (FUN_00f4b0a5), 0x16b0a5 (FUN_00f4b0a5), 0x16b0a5 (FUN_00f4b0a5), 0x16b0a5 (FUN_00f4b0a5), 0x16b0a5 (FUN_00f4b0a5), 0x16b0a5 (FUN_00f4b0a5)
- Direct callers observed (1 total): 0x12dca4 (unnamed)
- Branch census: `{"calls_direct": 8, "returns": 1}`
- Mnemonic profile: mov:29, movss:24, push:23, pop:10, call:8, lea:6, add:6, addss:3, divss:3, movaps:2, xor:1, rep stosd:1
- SSE/FPU mnemonics: addss, divss, movss, subss
- Stack memory operands: 17
- Image immediates referenced: 0xf413a3, 0x119a3e4, 0xf4b0a5, 0xf4b0a5, 0xf4b0a5, 0xf4b0a5, 0xf4b0a5, 0xf4b0a5

## Supported behavioral claims
This body a 119-instruction body over 474 retained bytes with 1 observed direct callers. Mnemonic profile: mov:29, movss:24, push:23, pop:10, call:8, lea:6, add:6, addss:3. Branch census: {"calls_direct": 8, "returns": 1}. Resolved callees (sample): 0x1613a3 (FUN_00f413a3), 0x16b0a5 (FUN_00f4b0a5), 0x16b0a5 (FUN_00f4b0a5), 0x16b0a5 (FUN_00f4b0a5), 0x16b0a5 (FUN_00f4b0a5), 0x16b0a5 (FUN_00f4b0a5). Direct callers (sample): 0x12dca4 (unnamed). SSE/FPU mnemonics: addss, divss, movss, subss. These are static observations from the retained linear decode of 0x12dcbc; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 119 instructions)
```asm
00f0dcbc push ebp
00f0dcbd mov ebp esp
00f0dcbf push ecx
00f0dcc0 push ebx
00f0dcc1 push esi
00f0dcc2 mov esi dword ptr [ebp + 8]
00f0dcc5 mov ebx ecx
00f0dcc7 push edi
00f0dcc8 push dword ptr [ebp + 0xc]
00f0dccb mov dword ptr [ebp - 4] ebx
00f0dcce push esi
00f0dccf call 0xf413a3
00f0dcd4 push 7
00f0dcd6 lea edx [ebx + 0x4510]
00f0dcdc mov dword ptr [ebx] 0x119a3e4
00f0dce2 pop ecx
00f0dce3 mov edi edx
00f0dce5 xor eax eax
00f0dce7 rep stosd dword ptr es:[edi] eax
00f0dce9 movss xmm0 dword ptr [esi + 0x4510]
00f0dcf1 mov edi 0xa27d1f6c
00f0dcf6 push ecx
00f0dcf7 mov ecx dword ptr [ebx + 0xac]
00f0dcfd movss dword ptr [esp] xmm0
00f0dd02 push edx
00f0dd03 push 0x95d8eaeb
00f0dd08 mov edx edi
00f0dd0a call 0xf4b0a5
00f0dd0f movss xmm0 dword ptr [esi + 0x4514]
00f0dd17 add esp 8
00f0dd1a mov edx edi
00f0dd1c add ebx 0x4514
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
