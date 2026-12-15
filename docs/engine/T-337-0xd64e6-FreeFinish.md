# FreeFinish (0xd64e6)

- Ticket: T-337
- RVA: `0xd64e6` / VA: `0xeb64e6`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 36 bytes, decoded 36 bytes, 11 instructions
- Body SHA256: `a6016b7e33201374f70251323f9e3d03388b03ae331fe24d80542f2d92f4e2ec`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0xd64e6.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd64e6.txt`

<!-- procedure-contracts: 0xd64e6 -->

## Observed static contract
- Direct callees observed: 0x116c0e (FUN_00ef6c0e), 0x117541 (FUN_00ef7541)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "jumps_conditional": 2, "returns": 1}`
- Mnemonic profile: cmp:2, jne:2, call:2, xor:1, push:1, pop:1, mov:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x123d730, 0xeb6507, 0xeb6507, 0xef6c0e, 0xef7541

## Supported behavioral claims
This body a 11-instruction body over 36 retained bytes with 0 observed direct callers. Mnemonic profile: cmp:2, jne:2, call:2, xor:1, push:1, pop:1, mov:1, ret:1. Branch census: {"calls_direct": 2, "jumps_conditional": 2, "returns": 1}. Resolved callees (sample): 0x116c0e (FUN_00ef6c0e), 0x117541 (FUN_00ef7541). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd64e6; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 11 instructions)
```asm
00eb64e6 cmp dword ptr [0x123d730] 0
00eb64ed jne 0xeb6507
00eb64ef cmp dword ptr [0xb65b730] 0xa
00eb64f6 jne 0xeb6507
00eb64f8 xor cl cl
00eb64fa call 0xef6c0e
00eb64ff push 0xa
00eb6501 pop ecx
00eb6502 call 0xef7541
00eb6507 mov al 1
00eb6509 ret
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
