# IFace_GetFloat (0x9f8cd)

- Ticket: T-335
- RVA: `0x9f8cd` / VA: `0xe7f8cd`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 37 bytes, decoded 37 bytes, 16 instructions
- Body SHA256: `2952ef6c9bb42bc7688b829a015fd1c3ac93aeca5e29cc4a238a2cd207004544`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-335-0x9f8cd.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x9f8cd.txt`

<!-- procedure-contracts: 0x9f8cd -->

## Observed static contract
- Direct callees observed: 0x3335b6 (FUN_011135b6), 0x334330 (FUN_01114330)
- Direct callers observed (17 total): 0xafe75 (FUN_00e8fe46), 0xafeac (FUN_00e8fea4), 0xafebe (FUN_00e8fea4), 0xafed0 (FUN_00e8fea4), 0xafee2 (FUN_00e8fea4), 0xafef4 (FUN_00e8fea4), 0xaff06 (FUN_00e8fea4), 0xaff18 (FUN_00e8fea4)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 1, "returns": 2}`
- Mnemonic profile: mov:3, push:2, call:2, leave:2, ret:2, test:1, jne:1, fldz:1, movss:1, fld:1
- SSE/FPU mnemonics: movss
- Stack memory operands: 3
- Image immediates referenced: 0x11135b6, 0xe7f8e1, 0x1114330

## Supported behavioral claims
This body a 16-instruction body over 37 retained bytes with 17 observed direct callers. Mnemonic profile: mov:3, push:2, call:2, leave:2, ret:2, test:1, jne:1, fldz:1. Branch census: {"calls_direct": 2, "jumps_conditional": 1, "returns": 2}. Resolved callees (sample): 0x3335b6 (FUN_011135b6), 0x334330 (FUN_01114330). Direct callers (sample): 0xafe75 (FUN_00e8fe46), 0xafeac (FUN_00e8fea4), 0xafebe (FUN_00e8fea4), 0xafed0 (FUN_00e8fea4), 0xafee2 (FUN_00e8fea4), 0xafef4 (FUN_00e8fea4). SSE/FPU mnemonics: movss. These are static observations from the retained linear decode of 0x9f8cd; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 16 instructions)
```asm
00e7f8cd push ebp
00e7f8ce mov ebp esp
00e7f8d0 push ecx
00e7f8d1 mov ecx dword ptr [ebp + 8]
00e7f8d4 call 0x11135b6
00e7f8d9 test eax eax
00e7f8db jne 0xe7f8e1
00e7f8dd fldz
00e7f8df leave
00e7f8e0 ret
00e7f8e1 mov ecx eax
00e7f8e3 call 0x1114330
00e7f8e8 movss dword ptr [ebp - 4] xmm0
00e7f8ed fld dword ptr [ebp - 4]
00e7f8f0 leave
00e7f8f1 ret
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
