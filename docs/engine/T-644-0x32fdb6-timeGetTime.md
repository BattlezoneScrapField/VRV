# timeGetTime (0x32fdb6)

- Ticket: T-644
- RVA: `0x32fdb6` / VA: `0x110fdb6`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 6 bytes, decoded 6 bytes, 1 instructions
- Body SHA256: `ee5672233db3ab64fd4b4e3e69e0c03c56f205d673b34d2bbb2f4f51cd215443`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-644-0x32fdb6.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x32fdb6.txt`

<!-- procedure-contracts: 0x32fdb6 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (3 total): 0x6b1d9 (FUN_00e4b1d9), 0x6b215 (FUN_00e4b1f0), 0x718fe (FUN_00e511e1)
- Branch census: `{"jumps_indirect": 1}`
- Mnemonic profile: jmp:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x113363c

## Supported behavioral claims
A 1-instruction body over 6 retained bytes with 3 observed direct callers. Mnemonic profile: jmp:1. Branch census: {"jumps_indirect": 1}. Resolved callees (sample): none. Direct callers (sample): 0x6b1d9 (FUN_00e4b1d9), 0x6b215 (FUN_00e4b1f0), 0x718fe (FUN_00e511e1). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x32fdb6; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 1 instructions)
```asm
0110fdb6 jmp dword ptr [0x113363c]
```

## Acceptance
The per-RVA result in [acceptance-t644.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t644.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-644` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
