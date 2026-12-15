# FUN_00e2fef0 (0x4fef0)

- Ticket: T-567
- RVA: `0x4fef0` / VA: `0xe2fef0`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 54 bytes, decoded 54 bytes, 15 instructions
- Body SHA256: `e2c6a90b324bad8d62f773c0d6b1cd18fc074e9a60f3f9305de6a85b8b6c0a10`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-567-0x4fef0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x4fef0.txt`

<!-- procedure-contracts: 0x4fef0 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (3 total): 0x2d3c69 (FUN_010b3890), 0x2d48aa (FUN_010b3890), 0x2d4b1f (FUN_010b3890)
- Branch census: `{"calls_indirect": 2, "jumps_conditional": 2, "returns": 1}`
- Mnemonic profile: mov:4, push:3, test:2, je:2, call:2, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x1245d01, 0xe2ff0c, 0x1133140, 0x1245d01, 0xe2ff23, 0x1133144

## Supported behavioral claims
A 15-instruction body over 54 retained bytes with 3 observed direct callers. Mnemonic profile: mov:4, push:3, test:2, je:2, call:2, pop:1, ret:1. Branch census: {"calls_indirect": 2, "jumps_conditional": 2, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x2d3c69 (FUN_010b3890), 0x2d48aa (FUN_010b3890), 0x2d4b1f (FUN_010b3890). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x4fef0; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 15 instructions)
```asm
00e2fef0 mov al byte ptr [0x1245d01]
00e2fef5 push esi
00e2fef6 mov esi ecx
00e2fef8 test al al
00e2fefa je 0xe2ff0c
00e2fefc push 0x13dc3c8
00e2ff01 call dword ptr [0x1133140]
00e2ff07 mov al byte ptr [0x1245d01]
00e2ff0c mov byte ptr [esi + 0x9c] 0
00e2ff13 pop esi
00e2ff14 test al al
00e2ff16 je 0xe2ff23
00e2ff18 push 0x13dc3c8
00e2ff1d call dword ptr [0x1133144]
00e2ff23 ret 4
```

## Acceptance
The per-RVA result in [acceptance-t567.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t567.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-567` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
