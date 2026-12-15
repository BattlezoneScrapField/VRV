# FUN_00f7ff5a (0x19ff5a)

- Ticket: T-536
- RVA: `0x19ff5a` / VA: `0xf7ff5a`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 43 bytes, decoded 43 bytes, 13 instructions
- Body SHA256: `c4422d576805935d0611589ebad97e01dcbcf5b5484bbae5b6f3038ee636da86`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-536-0x19ff5a.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x19ff5a.txt`

<!-- procedure-contracts: 0x19ff5a -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (5 total): 0x14ce69 (FUN_00f2cdf8), 0x19e120 (FUN_00f7df30), 0x1a39bb (FUN_00f838bd), 0x1a3b49 (FUN_00f83a31), 0x1bb1de (FUN_00f9b06f)
- Branch census: `{"returns": 1}`
- Mnemonic profile: mov:5, and:2, push:1, imul:1, add:1, inc:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: none

## Supported behavioral claims
A 13-instruction body over 43 retained bytes with 5 observed direct callers. Mnemonic profile: mov:5, and:2, push:1, imul:1, add:1, inc:1, pop:1, ret:1. Branch census: {"returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x14ce69 (FUN_00f2cdf8), 0x19e120 (FUN_00f7df30), 0x1a39bb (FUN_00f838bd), 0x1a3b49 (FUN_00f83a31), 0x1bb1de (FUN_00f9b06f). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x19ff5a; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 13 instructions)
```asm
00f7ff5a mov eax dword ptr [0x1270014]
00f7ff5f push esi
00f7ff60 imul esi eax 0x14
00f7ff63 add esi 0x126fd90
00f7ff69 inc eax
00f7ff6a mov dword ptr [0x1270014] eax
00f7ff6f and dword ptr [esi + 8] 0
00f7ff73 and dword ptr [esi + 0xc] 0
00f7ff77 mov dword ptr [esi] 5
00f7ff7d mov dword ptr [esi + 4] ecx
00f7ff80 mov dword ptr [esi + 0x10] edx
00f7ff83 pop esi
00f7ff84 ret
```

## Acceptance
The per-RVA result in [acceptance-t536.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t536.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-536` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
