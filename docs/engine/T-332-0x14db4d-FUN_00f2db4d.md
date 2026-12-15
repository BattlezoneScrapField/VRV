# FUN_00f2db4d (0x14db4d)

- Ticket: T-332
- RVA: `0x14db4d` / VA: `0xf2db4d`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 81 bytes, decoded 81 bytes, 26 instructions
- Body SHA256: `a63036cc175a099f68ed1e2c95d229ef7d7f5a2ea3cf5a8243408c3bcd94524f`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-332-0x14db4d.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x14db4d.txt`

<!-- procedure-contracts: 0x14db4d -->

## Observed static contract
- Direct callees observed: 0xcc6b (FUN_00decc6b), 0x14c01b (FUN_00f2c01b)
- Direct callers observed (1 total): 0xae33d (FUN_00e8e278)
- Branch census: `{"calls_direct": 2, "returns": 1}`
- Mnemonic profile: mov:8, push:5, movss:5, pop:4, call:2, lea:1, ret:1
- SSE/FPU mnemonics: movss
- Stack memory operands: 1
- Image immediates referenced: 0xdecc6b, 0xf2c01b

## Supported behavioral claims
This body a 26-instruction body over 81 retained bytes with 1 observed direct callers. Mnemonic profile: mov:8, push:5, movss:5, pop:4, call:2, lea:1, ret:1. Branch census: {"calls_direct": 2, "returns": 1}. Resolved callees (sample): 0xcc6b (FUN_00decc6b), 0x14c01b (FUN_00f2c01b). Direct callers (sample): 0xae33d (FUN_00e8e278). SSE/FPU mnemonics: movss. These are static observations from the retained linear decode of 0x14db4d; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 26 instructions)
```asm
00f2db4d push ebp
00f2db4e mov ebp esp
00f2db50 push ebx
00f2db51 push esi
00f2db52 mov esi dword ptr [ebp + 8]
00f2db55 mov ebx ecx
00f2db57 push edi
00f2db58 mov eax dword ptr [esi + 0xc]
00f2db5b lea edi [ebx + 0x8d0]
00f2db61 mov edx dword ptr [esi + 8]
00f2db64 movss xmm0 dword ptr [eax + edx*8 - 8]
00f2db6a movss dword ptr [edi] xmm0
00f2db6e mov ecx dword ptr [esi + 8]
00f2db71 mov eax dword ptr [esi + 0xc]
00f2db74 movss xmm1 dword ptr [eax + ecx*8 - 4]
00f2db7a movss dword ptr [ebx + 0x8d8] xmm1
00f2db82 call 0xdecc6b
00f2db87 push edi
00f2db88 mov ecx ebx
00f2db8a movss dword ptr [ebx + 0x8d4] xmm0
00f2db92 call 0xf2c01b
00f2db97 pop edi
00f2db98 pop esi
00f2db99 pop ebx
00f2db9a pop ebp
00f2db9b ret 4
```

## Acceptance
The per-RVA result in [acceptance-t332.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t332.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-332` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
