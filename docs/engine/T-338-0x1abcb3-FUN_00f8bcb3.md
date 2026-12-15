# FUN_00f8bcb3 (0x1abcb3)

- Ticket: T-338
- RVA: `0x1abcb3` / VA: `0xf8bcb3`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 50 bytes, decoded 50 bytes, 17 instructions
- Body SHA256: `4b63d64c11e182aa922bbabc2bff7d02330d440591ee2739752b4133b5d56cac`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0x1abcb3.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1abcb3.txt`

<!-- procedure-contracts: 0x1abcb3 -->

## Observed static contract
- Direct callees observed: 0x3148b8 (FUN_010f48b8), 0x3148b8 (FUN_010f48b8)
- Direct callers observed (1 total): 0x1ad437 (FUN_00f8d3b2)
- Branch census: `{"calls_direct": 2, "calls_indirect": 1, "returns": 1}`
- Mnemonic profile: push:9, pop:4, call:3, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x10f48b8, 0xf8bce5, 0x113348c, 0x10f48b8

## Supported behavioral claims
This body a 17-instruction body over 50 retained bytes with 1 observed direct callers. Mnemonic profile: push:9, pop:4, call:3, ret:1. Branch census: {"calls_direct": 2, "calls_indirect": 1, "returns": 1}. Resolved callees (sample): 0x3148b8 (FUN_010f48b8), 0x3148b8 (FUN_010f48b8). Direct callers (sample): 0x1ad437 (FUN_00f8d3b2). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1abcb3; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 17 instructions)
```asm
00f8bcb3 push 1
00f8bcb5 push 0
00f8bcb7 call 0x10f48b8
00f8bcbc pop ecx
00f8bcbd pop ecx
00f8bcbe push 0
00f8bcc0 push 0xf8bce5
00f8bcc5 push dword ptr [0x13dc264]
00f8bccb push 0x6e
00f8bccd push dword ptr [0x13dc268]
00f8bcd3 call dword ptr [0x113348c]
00f8bcd9 push 1
00f8bcdb push 1
00f8bcdd call 0x10f48b8
00f8bce2 pop ecx
00f8bce3 pop ecx
00f8bce4 ret
```

## Acceptance
The per-RVA result in [acceptance-t338.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t338.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-338` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
