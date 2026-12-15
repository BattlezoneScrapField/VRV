# FUN_00dece47 (0xce47)

- Ticket: T-526
- RVA: `0xce47` / VA: `0xdece47`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 24 bytes, decoded 24 bytes, 8 instructions
- Body SHA256: `3f8cd91d908ed2efd22bf41eadbd9f0375bc029903abc79236c7f51e922995bd`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-526-0xce47.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xce47.txt`

<!-- procedure-contracts: 0xce47 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (7 total): 0xa96df (FUN_00e89631), 0xe219f (FUN_00ec20fe), 0xe2301 (unnamed), 0xe23c9 (FUN_00ec2328), 0xe252b (unnamed), 0x12b77c (FUN_00f0b76f), 0x12b7b2 (FUN_00f0b7a5)
- Branch census: `{"jumps_conditional": 2, "returns": 2}`
- Mnemonic profile: cmp:2, jne:2, ret:2, xor:1, mov:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xdece5c, 0xdece5c

## Supported behavioral claims
A 8-instruction body over 24 retained bytes with 7 observed direct callers. Mnemonic profile: cmp:2, jne:2, ret:2, xor:1, mov:1. Branch census: {"jumps_conditional": 2, "returns": 2}. Resolved callees (sample): none. Direct callers (sample): 0xa96df (FUN_00e89631), 0xe219f (FUN_00ec20fe), 0xe2301 (unnamed), 0xe23c9 (FUN_00ec2328), 0xe252b (unnamed), 0x12b77c (FUN_00f0b76f). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xce47; no runtime behavior is claimed.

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
00dece47 cmp byte ptr [ecx + 0x878] 0
00dece4e jne 0xdece5c
00dece50 cmp byte ptr [ecx + 0x879] 0
00dece57 jne 0xdece5c
00dece59 xor al al
00dece5b ret
00dece5c mov al 1
00dece5e ret
```

## Acceptance
The per-RVA result in [acceptance-t526.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t526.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-526` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
