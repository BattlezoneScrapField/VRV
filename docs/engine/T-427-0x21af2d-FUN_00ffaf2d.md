# FUN_00ffaf2d (0x21af2d)

- Ticket: T-427
- RVA: `0x21af2d` / VA: `0xffaf2d`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 17 bytes, decoded 17 bytes, 8 instructions
- Body SHA256: `69a817f035d4a33d801861ebcde6e0ffc7d8436aa5d2ec639b1816e2a43b0ac0`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-427-0x21af2d.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x21af2d.txt`

<!-- procedure-contracts: 0x21af2d -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (28 total): 0xa05d4 (FUN_00e805c7), 0xa08c3 (FUN_00e8079d), 0xa0958 (FUN_00e80940), 0x12b52c (FUN_00f0b422), 0x1315ea (FUN_00f115c1), 0x131e0c (FUN_00f11dd6), 0x13cced (FUN_00f1ccca), 0x14d223 (FUN_00f2cfc7)
- Branch census: `{"jumps_conditional": 1, "returns": 2}`
- Mnemonic profile: mov:2, ret:2, test:1, jne:1, push:1, pop:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xffaf3a

## Supported behavioral claims
This body a 8-instruction body over 17 retained bytes with 28 observed direct callers. Mnemonic profile: mov:2, ret:2, test:1, jne:1, push:1, pop:1. Branch census: {"jumps_conditional": 1, "returns": 2}. Resolved callees (sample): none. Direct callers (sample): 0xa05d4 (FUN_00e805c7), 0xa08c3 (FUN_00e8079d), 0xa0958 (FUN_00e80940), 0x12b52c (FUN_00f0b422), 0x1315ea (FUN_00f115c1), 0x131e0c (FUN_00f11dd6). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x21af2d; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 8 instructions)
```asm
00ffaf2d mov eax dword ptr [0x12a2e34]
00ffaf32 test eax eax
00ffaf34 jne 0xffaf3a
00ffaf36 push 5
00ffaf38 pop eax
00ffaf39 ret
00ffaf3a mov eax dword ptr [eax + 8]
00ffaf3d ret
```

## Acceptance
The per-RVA result in [acceptance-t427.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t427.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-427` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
