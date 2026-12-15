# FUN_00dfaddc (0x1addc)

- Ticket: T-337
- RVA: `0x1addc` / VA: `0xdfaddc`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 222 bytes, decoded 222 bytes, 58 instructions
- Body SHA256: `4eb2e7bc4b4b6d873bc5c5359dac0ca0a0929bc7117584b0d95a5f524c7a6909`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0x1addc.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1addc.txt`

<!-- procedure-contracts: 0x1addc -->

## Observed static contract
- Direct callees observed: 0x2b6fc0 (FUN_01096fc0), 0x2b7010 (FUN_01097010)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "jumps_conditional": 2, "returns": 1}`
- Mnemonic profile: push:9, mov:9, pop:6, movss:6, addss:5, mulss:4, sub:3, add:3, and:2, jne:2, call:2, xorps:1
- SSE/FPU mnemonics: addsd, addss, cvtps2pd, movsd, movss, mulss, subss
- Stack memory operands: 4
- Image immediates referenced: 0x11fd554, 0x11fd668, 0x1246528, 0xdfae2e, 0x11fd47c, 0xdfae2b, 0x1096fc0, 0x1097010

## Supported behavioral claims
This body a 58-instruction body over 222 retained bytes with 0 observed direct callers. Mnemonic profile: push:9, mov:9, pop:6, movss:6, addss:5, mulss:4, sub:3, add:3. Branch census: {"calls_direct": 2, "jumps_conditional": 2, "returns": 1}. Resolved callees (sample): 0x2b6fc0 (FUN_01096fc0), 0x2b7010 (FUN_01097010). Direct callers (sample): none observed. SSE/FPU mnemonics: addsd, addss, cvtps2pd, movsd, movss, mulss, subss. These are static observations from the retained linear decode of 0x1addc; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 58 instructions)
```asm
00dfaddc push ebp
00dfaddd mov ebp esp
00dfaddf and esp 0xfffffff8
00dfade2 sub esp 0xc
00dfade5 xorps xmm1 xmm1
00dfade8 push ebx
00dfade9 push esi
00dfadea mov esi ecx
00dfadec push edi
00dfaded push 5
00dfadef pop ebx
00dfadf0 movss xmm0 dword ptr [esi + 0x160]
00dfadf8 lea edx [esi + 0x170]
00dfadfe movss xmm2 dword ptr [esi + 0x164]
00dfae06 mov eax dword ptr [esi + 0xf4]
00dfae0c subss xmm2 xmm0
00dfae10 mov eax dword ptr [eax + 0x150]
00dfae16 mulss xmm2 dword ptr [0x126c8dc]
00dfae1e mov ecx dword ptr [eax + 0x228]
00dfae24 addss xmm2 xmm0
00dfae28 add ecx 0x1c
00dfae2b push 7
00dfae2d pop edi
00dfae2e movss xmm0 dword ptr [edx]
00dfae32 addss xmm0 xmm2
00dfae36 movss dword ptr [ecx - 4] xmm0
00dfae3b mulss xmm0 dword ptr [0x11fd554]
00dfae43 addss xmm0 xmm1
00dfae47 mulss xmm0 dword ptr [0x11fd668]
00dfae4f cvtps2pd xmm0 xmm0
00dfae52 addsd xmm0 qword ptr [0x1246528]
00dfae5a movsd qword ptr [esp + 0x10] xmm0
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
