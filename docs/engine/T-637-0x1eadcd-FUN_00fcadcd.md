# FUN_00fcadcd (0x1eadcd)

- Ticket: T-637
- RVA: `0x1eadcd` / VA: `0xfcadcd`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 25 bytes, decoded 25 bytes, 10 instructions
- Body SHA256: `5537f538a871b1575d205e46b9498bb221ea0141f3756d4db42443240454128a`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-637-0x1eadcd.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1eadcd.txt`

<!-- procedure-contracts: 0x1eadcd -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (2 total): 0x1c3539 (FUN_00fa351e), 0x1c7904 (unnamed)
- Branch census: `{"jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:3, cmp:2, push:1, pop:1, jl:1, cmovg:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xfcade0

## Supported behavioral claims
A 10-instruction body over 25 retained bytes with 2 observed direct callers. Mnemonic profile: mov:3, cmp:2, push:1, pop:1, jl:1, cmovg:1, ret:1. Branch census: {"jumps_conditional": 1, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x1c3539 (FUN_00fa351e), 0x1c7904 (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1eadcd; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 10 instructions)
```asm
00fcadcd push 0x19
00fcadcf pop eax
00fcadd0 cmp ecx eax
00fcadd2 jl 0xfcade0
00fcadd4 mov edx 0x1869f
00fcadd9 mov eax ecx
00fcaddb cmp ecx edx
00fcaddd cmovg eax edx
00fcade0 mov dword ptr [0x12a220c] eax
00fcade5 ret
```

## Acceptance
The per-RVA result in [acceptance-t637.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t637.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-637` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
