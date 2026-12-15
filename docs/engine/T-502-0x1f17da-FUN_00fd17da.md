# FUN_00fd17da (0x1f17da)

- Ticket: T-502
- RVA: `0x1f17da` / VA: `0xfd17da`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 29 bytes, decoded 29 bytes, 9 instructions
- Body SHA256: `d9f4706cd03ffcca0431c4a69e280634bbc5a8632a5f6040a7cf34a6c79a66ee`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-502-0x1f17da.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1f17da.txt`

<!-- procedure-contracts: 0x1f17da -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (13 total): 0xa02f0 (FUN_00e8018c), 0x13deca (FUN_00f1d950), 0x13dee6 (FUN_00f1d950), 0x13df28 (FUN_00f1d950), 0x14f55f (FUN_00f2f53f), 0x14f592 (FUN_00f2f53f), 0x14f5bf (FUN_00f2f53f), 0x152089 (FUN_00f31e54)
- Branch census: `{"jumps_conditional": 1, "returns": 2}`
- Mnemonic profile: mov:2, and:2, ret:2, test:1, je:1, sub:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xfd17eb

## Supported behavioral claims
A 9-instruction body over 29 retained bytes with 13 observed direct callers. Mnemonic profile: mov:2, and:2, ret:2, test:1, je:1, sub:1. Branch census: {"jumps_conditional": 1, "returns": 2}. Resolved callees (sample): none. Direct callers (sample): 0xa02f0 (FUN_00e8018c), 0x13deca (FUN_00f1d950), 0x13dee6 (FUN_00f1d950), 0x13df28 (FUN_00f1d950), 0x14f55f (FUN_00f2f53f), 0x14f592 (FUN_00f2f53f). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1f17da; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 9 instructions)
```asm
00fd17da mov eax dword ptr [ecx + 0x2e8]
00fd17e0 test al 0xc0
00fd17e2 je 0xfd17eb
00fd17e4 and eax 0xf
00fd17e7 sub eax 0x20
00fd17ea ret
00fd17eb mov eax dword ptr [ecx + 0x2e0]
00fd17f1 and eax 0xfffff
00fd17f6 ret
```

## Acceptance
The per-RVA result in [acceptance-t502.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t502.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-502` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
