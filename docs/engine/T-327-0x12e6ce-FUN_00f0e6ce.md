# FUN_00f0e6ce (0x12e6ce)

- Ticket: T-327
- RVA: `0x12e6ce` / VA: `0xf0e6ce`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 474 bytes, decoded 474 bytes, 119 instructions
- Body SHA256: `c990cc78f933df969229f968d9e5dd0386b49290f5c76a646746c023d324d394`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-327-0x12e6ce.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x12e6ce.txt`

<!-- procedure-contracts: 0x12e6ce -->

## Observed static contract
- Direct callees observed: 0x1879d7 (FUN_00f679d7), 0x16b0a5 (FUN_00f4b0a5), 0x16b0a5 (FUN_00f4b0a5), 0x16b0a5 (FUN_00f4b0a5), 0x16b0a5 (FUN_00f4b0a5), 0x16b0a5 (FUN_00f4b0a5), 0x16b0a5 (FUN_00f4b0a5), 0x16b0a5 (FUN_00f4b0a5)
- Direct callers observed (1 total): 0x12e6b6 (unnamed)
- Branch census: `{"calls_direct": 8, "returns": 1}`
- Mnemonic profile: mov:29, movss:24, push:23, pop:10, call:8, lea:6, add:6, addss:3, divss:3, movaps:2, xor:1, rep stosd:1
- SSE/FPU mnemonics: addss, divss, movss, subss
- Stack memory operands: 17
- Image immediates referenced: 0xf679d7, 0x119a68c, 0xf4b0a5, 0xf4b0a5, 0xf4b0a5, 0xf4b0a5, 0xf4b0a5, 0xf4b0a5

## Supported behavioral claims
This body a 119-instruction body over 474 retained bytes with 1 observed direct callers. Mnemonic profile: mov:29, movss:24, push:23, pop:10, call:8, lea:6, add:6, addss:3. Branch census: {"calls_direct": 8, "returns": 1}. Resolved callees (sample): 0x1879d7 (FUN_00f679d7), 0x16b0a5 (FUN_00f4b0a5), 0x16b0a5 (FUN_00f4b0a5), 0x16b0a5 (FUN_00f4b0a5), 0x16b0a5 (FUN_00f4b0a5), 0x16b0a5 (FUN_00f4b0a5). Direct callers (sample): 0x12e6b6 (unnamed). SSE/FPU mnemonics: addss, divss, movss, subss. These are static observations from the retained linear decode of 0x12e6ce; no runtime behavior is claimed.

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
00f0e6ce push ebp
00f0e6cf mov ebp esp
00f0e6d1 push ecx
00f0e6d2 push ebx
00f0e6d3 push esi
00f0e6d4 mov esi dword ptr [ebp + 8]
00f0e6d7 mov ebx ecx
00f0e6d9 push edi
00f0e6da push dword ptr [ebp + 0xc]
00f0e6dd mov dword ptr [ebp - 4] ebx
00f0e6e0 push esi
00f0e6e1 call 0xf679d7
00f0e6e6 push 7
00f0e6e8 lea edx [ebx + 0x3880]
00f0e6ee mov dword ptr [ebx] 0x119a68c
00f0e6f4 pop ecx
00f0e6f5 mov edi edx
00f0e6f7 xor eax eax
00f0e6f9 rep stosd dword ptr es:[edi] eax
00f0e6fb movss xmm0 dword ptr [esi + 0x3880]
00f0e703 mov edi 0x999c5c16
00f0e708 push ecx
00f0e709 mov ecx dword ptr [ebx + 0xac]
00f0e70f movss dword ptr [esp] xmm0
00f0e714 push edx
00f0e715 push 0x95d8eaeb
00f0e71a mov edx edi
00f0e71c call 0xf4b0a5
00f0e721 movss xmm0 dword ptr [esi + 0x3884]
00f0e729 add esp 8
00f0e72c mov edx edi
00f0e72e add ebx 0x3884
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
