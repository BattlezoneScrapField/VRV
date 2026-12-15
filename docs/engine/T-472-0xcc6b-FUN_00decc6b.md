# FUN_00decc6b (0xcc6b)

- Ticket: T-472
- RVA: `0xcc6b` / VA: `0xdecc6b`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 36 bytes, decoded 36 bytes, 14 instructions
- Body SHA256: `b18c1733be330277f3e42da5fb626dd5f29ed5e2767c7f1b5c9884dd17363a97`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-472-0xcc6b.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xcc6b.txt`

<!-- procedure-contracts: 0xcc6b -->

## Observed static contract
- Direct callees observed: 0x271b54 (FUN_01051b54)
- Direct callers observed (40 total): 0xb403d (FUN_00e93f21), 0xd05cc (FUN_00eb042b), 0xd13f4 (FUN_00eb1257), 0xd2051 (GetPosition), 0xd5c2f (TerrainFindFloor), 0xd67ca (SetCircularPos), 0xd9b9c (BuildObject), 0xda2dd (GetPositionNear)
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: push:4, movss:2, mov:1, movaps:1, lea:1, xor:1, call:1, pop:1, leave:1, ret:1
- SSE/FPU mnemonics: movss
- Stack memory operands: 2
- Image immediates referenced: 0x11fd6d0, 0x1051b54

## Supported behavioral claims
A 14-instruction body over 36 retained bytes with 40 observed direct callers. Mnemonic profile: push:4, movss:2, mov:1, movaps:1, lea:1, xor:1, call:1, pop:1, leave:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0x271b54 (FUN_01051b54). Direct callers (sample): 0xb403d (FUN_00e93f21), 0xd05cc (FUN_00eb042b), 0xd13f4 (FUN_00eb1257), 0xd2051 (GetPosition), 0xd5c2f (TerrainFindFloor), 0xd67ca (SetCircularPos). SSE/FPU mnemonics: movss. These are static observations from the retained linear decode of 0xcc6b; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 14 instructions)
```asm
00decc6b push ebp
00decc6c mov ebp esp
00decc6e push ecx
00decc6f push ecx
00decc70 movaps xmm2 xmm1
00decc73 lea ecx [ebp - 4]
00decc76 movss xmm1 dword ptr [0x11fd6d0]
00decc7e xor edx edx
00decc80 push 0
00decc82 call 0x1051b54
00decc87 movss xmm0 dword ptr [ebp - 4]
00decc8c pop ecx
00decc8d leave
00decc8e ret
```

## Acceptance
The per-RVA result in [acceptance-t472.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t472.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-472` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
