# FUN_00ea3b3f (0xc3b3f)

- Ticket: T-336
- RVA: `0xc3b3f` / VA: `0xea3b3f`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 297 bytes, decoded 297 bytes, 73 instructions
- Body SHA256: `9b66f5dc7b88b26e1493bb955cfdb69a6e74fdf8c27b4f1d998c1093093376dd`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0xc3b3f.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xc3b3f.txt`

<!-- procedure-contracts: 0xc3b3f -->

## Observed static contract
- Direct callees observed: 0xc3411 (FUN_00ea3411), 0xc3224 (FUN_00ea3224), 0xe7a15 (FUN_00ec7a15), 0xe6a84 (FUN_00ec6a84), 0xc3341 (FUN_00ea3341)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 5, "jumps_conditional": 9, "jumps_direct": 3, "returns": 4}`
- Mnemonic profile: mov:23, pop:7, sub:6, je:6, call:5, movss:5, ret:4, jne:3, jmp:3, cmp:3, and:2, push:1
- SSE/FPU mnemonics: addss, cvttss2si, movss, mulss
- Stack memory operands: 0
- Image immediates referenced: 0xea3be7, 0xea3bcd, 0xea3c66, 0xea3bba, 0xea3b82, 0xea3c66, 0xec7a15, 0xea3411

## Supported behavioral claims
This body a 73-instruction body over 297 retained bytes with 0 observed direct callers. Mnemonic profile: mov:23, pop:7, sub:6, je:6, call:5, movss:5, ret:4, jne:3. Branch census: {"calls_direct": 5, "jumps_conditional": 9, "jumps_direct": 3, "returns": 4}. Resolved callees (sample): 0xc3411 (FUN_00ea3411), 0xc3224 (FUN_00ea3224), 0xe7a15 (FUN_00ec7a15), 0xe6a84 (FUN_00ec6a84), 0xc3341 (FUN_00ea3341). Direct callers (sample): none observed. SSE/FPU mnemonics: addss, cvttss2si, movss, mulss. These are static observations from the retained linear decode of 0xc3b3f; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 73 instructions)
```asm
00ea3b3f push esi
00ea3b40 mov esi ecx
00ea3b42 mov eax dword ptr [esi + 0x11c]
00ea3b48 sub eax 1
00ea3b4b je 0xea3be7
00ea3b51 sub eax 1
00ea3b54 je 0xea3bcd
00ea3b56 sub eax 1
00ea3b59 je 0xea3c66
00ea3b5f sub eax 1
00ea3b62 je 0xea3bba
00ea3b64 sub eax 3
00ea3b67 je 0xea3b82
00ea3b69 sub eax 1
00ea3b6c jne 0xea3c66
00ea3b72 mov eax dword ptr [esi + 0x14]
00ea3b75 pop esi
00ea3b76 and dword ptr [eax + 0x734] 0
00ea3b7d jmp 0xec7a15
00ea3b82 call 0xea3411
00ea3b87 mov ecx dword ptr [0x12a8e18]
00ea3b8d movss xmm0 dword ptr [ecx + 0xc8]
00ea3b95 mulss xmm0 dword ptr [0x11fd568]
00ea3b9d addss xmm0 dword ptr [0x11fd1d4]
00ea3ba5 cvttss2si eax xmm0
00ea3ba9 add eax dword ptr [ecx + 0x60]
00ea3bac mov dword ptr [esi + 0xd4] eax
00ea3bb2 mov ecx esi
00ea3bb4 pop esi
00ea3bb5 jmp 0xec7a4c
00ea3bba mov eax dword ptr [esi + 0x14]
00ea3bbd pop esi
```

## Acceptance
The per-RVA result in [acceptance-t336.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t336.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-336` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
