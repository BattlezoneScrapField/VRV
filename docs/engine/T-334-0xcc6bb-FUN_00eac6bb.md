# FUN_00eac6bb (0xcc6bb)

- Ticket: T-334
- RVA: `0xcc6bb` / VA: `0xeac6bb`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 376 bytes, decoded 376 bytes, 96 instructions
- Body SHA256: `e75f3d0004233ac2bb9b716756270be421766ad17d385ba7435d337471b6c22e`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-334-0xcc6bb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xcc6bb.txt`

<!-- procedure-contracts: 0xcc6bb -->

## Observed static contract
- Direct callees observed: 0x17b579 (FUN_00f5b579), 0x1568dc (FUN_00f368dc), 0x141cfc (FUN_00f21cfc), 0xabb1 (FUN_00deabb1), 0xabb1 (FUN_00deabb1), 0xabb1 (FUN_00deabb1), 0xe5634 (FUN_00ec5634)
- Direct callers observed (1 total): 0xcc983 (FUN_00eac833)
- Branch census: `{"calls_direct": 7, "calls_indirect": 1, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:17, mulss:14, movss:12, push:10, call:8, movaps:8, subss:5, addss:3, lea:3, sub:2, add:2, cmp:2
- SSE/FPU mnemonics: addss, cvttss2si, movss, mulss, subss
- Stack memory operands: 14
- Image immediates referenced: 0x11fd520, 0x11fd1d4, 0xeac725, 0xf5b579, 0xeac82d, 0xf368dc, 0xeac73f, 0xf21cfc

## Supported behavioral claims
This body a 96-instruction body over 376 retained bytes with 1 observed direct callers. Mnemonic profile: mov:17, mulss:14, movss:12, push:10, call:8, movaps:8, subss:5, addss:3. Branch census: {"calls_direct": 7, "calls_indirect": 1, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x17b579 (FUN_00f5b579), 0x1568dc (FUN_00f368dc), 0x141cfc (FUN_00f21cfc), 0xabb1 (FUN_00deabb1), 0xabb1 (FUN_00deabb1), 0xabb1 (FUN_00deabb1). Direct callers (sample): 0xcc983 (FUN_00eac833). SSE/FPU mnemonics: addss, cvttss2si, movss, mulss, subss. These are static observations from the retained linear decode of 0xcc6bb; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 96 instructions)
```asm
00eac6bb push ebp
00eac6bc mov ebp esp
00eac6be mov edx dword ptr [0x12a8e18]
00eac6c4 sub esp 0x1c
00eac6c7 movss xmm0 dword ptr [edx + 0xc8]
00eac6cf mulss xmm0 dword ptr [0x11fd520]
00eac6d7 push esi
00eac6d8 push edi
00eac6d9 mov edi ecx
00eac6db addss xmm0 dword ptr [0x11fd1d4]
00eac6e3 mov esi dword ptr [edi + 0xb4]
00eac6e9 mov ecx dword ptr [edi + 0x14]
00eac6ec cvttss2si eax xmm0
00eac6f0 add eax dword ptr [edi + 0x178]
00eac6f6 cmp eax dword ptr [edx + 0x60]
00eac6f9 jge 0xeac725
00eac6fb mov eax dword ptr [esi + 0x478]
00eac701 push dword ptr [eax + 0x664]
00eac707 call 0xf5b579
00eac70c mov eax dword ptr [esi]
00eac70e mov ecx esi
00eac710 call dword ptr [eax + 0x8c]
00eac716 mov dword ptr [edi + 0x12c] 0x13
00eac720 jmp 0xeac82d
00eac725 push esi
00eac726 call 0xf368dc
00eac72b mov ecx dword ptr [edi + 0x14]
00eac72e cmp dword ptr [ecx + 0x590] 0
00eac735 jne 0xeac73f
00eac737 call 0xf21cfc
00eac73c mov ecx dword ptr [edi + 0x14]
00eac73f call 0xdeabb1
```

## Acceptance
The per-RVA result in [acceptance-t334.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t334.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-334` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
