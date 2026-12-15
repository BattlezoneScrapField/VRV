# FUN_00f6dfe1 (0x18dfe1)

- Ticket: T-316
- RVA: `0x18dfe1` / VA: `0xf6dfe1`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 380 bytes, decoded 380 bytes, 89 instructions
- Body SHA256: `931ebcea2a6b611028b4d6525830b36557130f55ad4f7b969aeda25a92375a3d`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-316-0x18dfe1.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x18dfe1.txt`

<!-- procedure-contracts: 0x18dfe1 -->

## Observed static contract
- Direct callees observed: 0x222cc5 (FUN_01002cc5), 0x211d98 (FUN_00ff1d98), 0x211e75 (FUN_00ff1e75), 0x152f66 (FUN_00f32f66), 0x17c507 (FUN_00f5c507), 0x72e4c (__security_check_cookie)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 6, "calls_indirect": 1, "jumps_conditional": 5, "returns": 1}`
- Mnemonic profile: mov:24, push:9, movss:8, call:7, movaps:6, pop:4, movups:4, xor:3, lea:3, sub:2, cmp:2, comiss:2
- SSE/FPU mnemonics: comiss, movss, subss
- Stack memory operands: 12
- Image immediates referenced: 0x123c034, 0x1002cc5, 0xf6e054, 0xff1d98, 0xff1e75, 0xf6e12c, 0xf6e12c, 0xf32f66

## Supported behavioral claims
This body a 89-instruction body over 380 retained bytes with 0 observed direct callers. Mnemonic profile: mov:24, push:9, movss:8, call:7, movaps:6, pop:4, movups:4, xor:3. Branch census: {"calls_direct": 6, "calls_indirect": 1, "jumps_conditional": 5, "returns": 1}. Resolved callees (sample): 0x222cc5 (FUN_01002cc5), 0x211d98 (FUN_00ff1d98), 0x211e75 (FUN_00ff1e75), 0x152f66 (FUN_00f32f66), 0x17c507 (FUN_00f5c507), 0x72e4c (__security_check_cookie). Direct callers (sample): none observed. SSE/FPU mnemonics: comiss, movss, subss. These are static observations from the retained linear decode of 0x18dfe1; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 89 instructions)
```asm
00f6dfe1 push ebp
00f6dfe2 mov ebp esp
00f6dfe4 and esp 0xfffffff0
00f6dfe7 sub esp 0x68
00f6dfea mov eax dword ptr [0x123c034]
00f6dfef xor eax esp
00f6dff1 mov dword ptr [esp + 0x64] eax
00f6dff5 push esi
00f6dff6 mov esi ecx
00f6dff8 mov ecx dword ptr [0x12a8e18]
00f6dffe push edi
00f6dfff mov eax dword ptr [esi + 0x478]
00f6e005 mov dword ptr [esp + 0xc] eax
00f6e009 call 0x1002cc5
00f6e00e cmp byte ptr [esi + 0x850] 0
00f6e015 lea edx [esi + 0x890]
00f6e01b movss dword ptr [esp + 8] xmm0
00f6e021 je 0xf6e054
00f6e023 mov word ptr [esi + 0x850] 0
00f6e02c lea edi [esi + 0x710]
00f6e032 mov eax dword ptr [eax + 0x3990]
00f6e038 push 6
00f6e03a mov dword ptr [esi + 0x854] eax
00f6e040 xor eax eax
00f6e042 pop ecx
00f6e043 rep stosd dword ptr es:[edi] eax
00f6e045 push 9
00f6e047 mov ecx edx
00f6e049 call 0xff1d98
00f6e04e lea edx [esi + 0x890]
00f6e054 push ecx
00f6e055 mov ecx edx
```

## Acceptance
The per-RVA result in [acceptance-t316.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t316.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-316` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
