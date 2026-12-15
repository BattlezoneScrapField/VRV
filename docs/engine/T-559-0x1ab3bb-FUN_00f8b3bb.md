# FUN_00f8b3bb (0x1ab3bb)

- Ticket: T-559
- RVA: `0x1ab3bb` / VA: `0xf8b3bb`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 26 bytes, decoded 26 bytes, 9 instructions
- Body SHA256: `ad9351b6122a21794482990a864a01ea5a1e584b593fe52dff5a4a666459f109`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-559-0x1ab3bb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1ab3bb.txt`

<!-- procedure-contracts: 0x1ab3bb -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (4 total): 0x19a848 (FUN_00f79d44), 0x1aa292 (FUN_00f896fc), 0x1b0c2d (FUN_00f90928), 0x1b663c (FUN_00f95ac4)
- Branch census: `{"jumps_conditional": 1, "returns": 2}`
- Mnemonic profile: mov:2, ret:2, cmp:1, ja:1, shl:1, add:1, xor:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xf8b3d2, 0x123d730

## Supported behavioral claims
A 9-instruction body over 26 retained bytes with 4 observed direct callers. Mnemonic profile: mov:2, ret:2, cmp:1, ja:1, shl:1, add:1, xor:1. Branch census: {"jumps_conditional": 1, "returns": 2}. Resolved callees (sample): none. Direct callers (sample): 0x19a848 (FUN_00f79d44), 0x1aa292 (FUN_00f896fc), 0x1b0c2d (FUN_00f90928), 0x1b663c (FUN_00f95ac4). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1ab3bb; no runtime behavior is claimed.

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
00f8b3bb cmp ecx 0xf
00f8b3be ja 0xf8b3d2
00f8b3c0 mov eax dword ptr [0x123d730]
00f8b3c5 shl eax 4
00f8b3c8 add eax ecx
00f8b3ca mov eax dword ptr [eax*4 + 0x1290430]
00f8b3d1 ret
00f8b3d2 xor eax eax
00f8b3d4 ret
```

## Acceptance
The per-RVA result in [acceptance-t559.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t559.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-559` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
