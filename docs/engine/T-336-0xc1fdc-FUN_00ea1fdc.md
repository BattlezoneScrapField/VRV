# FUN_00ea1fdc (0xc1fdc)

- Ticket: T-336
- RVA: `0xc1fdc` / VA: `0xea1fdc`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 109 bytes, decoded 109 bytes, 33 instructions
- Body SHA256: `b9dccd914e50f1941bc1fdab7ed04a618ab86d1edaaa3f0ba7f346ad56e24ae8`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0xc1fdc.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xc1fdc.txt`

<!-- procedure-contracts: 0xc1fdc -->

## Observed static contract
- Direct callees observed: 0xe7c2b (FUN_00ec7c2b), 0xe7bab (FUN_00ec7bab), 0xe7a15 (FUN_00ec7a15)
- Direct callers observed (1 total): 0xc271f (FUN_00ea26b7)
- Branch census: `{"calls_direct": 3, "calls_indirect": 1, "jumps_conditional": 5, "jumps_direct": 3, "returns": 1}`
- Mnemonic profile: mov:7, call:4, push:3, sub:3, jmp:3, je:2, movss:2, comiss:2, jbe:2, pop:2, jne:1, fstp:1
- SSE/FPU mnemonics: comiss, movss
- Stack memory operands: 3
- Image immediates referenced: 0xea203f, 0xea2038, 0xea2044, 0x11fd270, 0xea202d, 0x11fd270, 0xea202d, 0xea2044

## Supported behavioral claims
This body a 33-instruction body over 109 retained bytes with 1 observed direct callers. Mnemonic profile: mov:7, call:4, push:3, sub:3, jmp:3, je:2, movss:2, comiss:2. Branch census: {"calls_direct": 3, "calls_indirect": 1, "jumps_conditional": 5, "jumps_direct": 3, "returns": 1}. Resolved callees (sample): 0xe7c2b (FUN_00ec7c2b), 0xe7bab (FUN_00ec7bab), 0xe7a15 (FUN_00ec7a15). Direct callers (sample): 0xc271f (FUN_00ea26b7). SSE/FPU mnemonics: comiss, movss. These are static observations from the retained linear decode of 0xc1fdc; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 33 instructions)
```asm
00ea1fdc push ebp
00ea1fdd mov ebp esp
00ea1fdf mov eax dword ptr [ebp + 8]
00ea1fe2 push esi
00ea1fe3 mov esi ecx
00ea1fe5 sub eax 0
00ea1fe8 je 0xea203f
00ea1fea sub eax 1
00ea1fed je 0xea2038
00ea1fef sub eax 1
00ea1ff2 jne 0xea2044
00ea1ff4 mov ecx dword ptr [esi + 0x14]
00ea1ff7 movss xmm0 dword ptr [ecx + 0x55c]
00ea1fff comiss xmm0 dword ptr [0x11fd270]
00ea2006 jbe 0xea202d
00ea2008 mov eax dword ptr [ecx]
00ea200a call dword ptr [eax + 0x158]
00ea2010 fstp dword ptr [ebp + 8]
00ea2013 movss xmm0 dword ptr [ebp + 8]
00ea2018 comiss xmm0 dword ptr [0x11fd270]
00ea201f jbe 0xea202d
00ea2021 mov dword ptr [esi + 0x12c] 9
00ea202b jmp 0xea2044
00ea202d push 0
00ea202f mov ecx esi
00ea2031 call 0xec7c2b
00ea2036 jmp 0xea2044
00ea2038 call 0xec7bab
00ea203d jmp 0xea2044
00ea203f call 0xec7a15
00ea2044 pop esi
00ea2045 pop ebp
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
