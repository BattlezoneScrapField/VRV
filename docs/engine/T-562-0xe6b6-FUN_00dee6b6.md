# FUN_00dee6b6 (0xe6b6)

- Ticket: T-562
- RVA: `0xe6b6` / VA: `0xdee6b6`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 24 bytes, decoded 24 bytes, 8 instructions
- Body SHA256: `174df163b34d380785f4e3c2e322cdcb3b2f8d0ae72ccedd18166d391bccecb1`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-562-0xe6b6.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xe6b6.txt`

<!-- procedure-contracts: 0xe6b6 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (4 total): 0xb965b (FUN_00e995db), 0xbc159 (FUN_00e9c0e2), 0xbd0c8 (FUN_00e9cf44), 0x28c904 (FUN_0106c88a)
- Branch census: `{"jumps_conditional": 2, "returns": 2}`
- Mnemonic profile: cmp:2, ret:2, jne:1, je:1, mov:1, xor:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xdee6cb, 0xdee6cb

## Supported behavioral claims
A 8-instruction body over 24 retained bytes with 4 observed direct callers. Mnemonic profile: cmp:2, ret:2, jne:1, je:1, mov:1, xor:1. Branch census: {"jumps_conditional": 2, "returns": 2}. Resolved callees (sample): none. Direct callers (sample): 0xb965b (FUN_00e995db), 0xbc159 (FUN_00e9c0e2), 0xbd0c8 (FUN_00e9cf44), 0x28c904 (FUN_0106c88a). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xe6b6; no runtime behavior is claimed.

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
00dee6b6 cmp dword ptr [ecx + 0x590] 2
00dee6bd jne 0xdee6cb
00dee6bf cmp byte ptr [ecx + 0xa19] 0
00dee6c6 je 0xdee6cb
00dee6c8 mov al 1
00dee6ca ret
00dee6cb xor al al
00dee6cd ret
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
