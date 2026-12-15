# FUN_00dee4c1 (0xe4c1)

- Ticket: T-562
- RVA: `0xe4c1` / VA: `0xdee4c1`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 24 bytes, decoded 24 bytes, 8 instructions
- Body SHA256: `b94aca9772ebb257e52eae1880be473b0f1f235df4d94fa01a9f92c90c6d0d45`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-562-0xe4c1.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xe4c1.txt`

<!-- procedure-contracts: 0xe4c1 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (4 total): 0xb69a6 (FUN_00e9692f), 0xb78f8 (FUN_00e97774), 0x1391d7 (FUN_00f19157), 0x28c8f3 (FUN_0106c88a)
- Branch census: `{"jumps_conditional": 2, "returns": 2}`
- Mnemonic profile: cmp:2, ret:2, jne:1, je:1, mov:1, xor:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xdee4d6, 0xdee4d6

## Supported behavioral claims
A 8-instruction body over 24 retained bytes with 4 observed direct callers. Mnemonic profile: cmp:2, ret:2, jne:1, je:1, mov:1, xor:1. Branch census: {"jumps_conditional": 2, "returns": 2}. Resolved callees (sample): none. Direct callers (sample): 0xb69a6 (FUN_00e9692f), 0xb78f8 (FUN_00e97774), 0x1391d7 (FUN_00f19157), 0x28c8f3 (FUN_0106c88a). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xe4c1; no runtime behavior is claimed.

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
00dee4c1 cmp dword ptr [ecx + 0x590] 2
00dee4c8 jne 0xdee4d6
00dee4ca cmp byte ptr [ecx + 0x949] 0
00dee4d1 je 0xdee4d6
00dee4d3 mov al 1
00dee4d5 ret
00dee4d6 xor al al
00dee4d8 ret
```

## Acceptance
The per-RVA result in [acceptance-t562.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t562.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-562` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
