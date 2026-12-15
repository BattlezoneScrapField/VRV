# FUN_00fcb65c (0x1eb65c)

- Ticket: T-337
- RVA: `0x1eb65c` / VA: `0xfcb65c`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 39 bytes, decoded 39 bytes, 9 instructions
- Body SHA256: `aa66533a16c0832f3a008f973ce7885caea724495059a2722a91d415338b3405`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0x1eb65c.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1eb65c.txt`

<!-- procedure-contracts: 0x1eb65c -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (4 total): 0x1c8e4e (FUN_00fa8c86), 0x1cf16d (FUN_00faee6a), 0x1eba75 (FUN_00fcba04), 0x1ed2cc (FUN_00fcc91e)
- Branch census: `{"jumps_conditional": 1, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:2, cmp:1, je:1, or:1, jmp:1, imul:1, add:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xfcb66a, 0xfcb67c, 0x123dc58

## Supported behavioral claims
This body a 9-instruction body over 39 retained bytes with 4 observed direct callers. Mnemonic profile: mov:2, cmp:1, je:1, or:1, jmp:1, imul:1, add:1, ret:1. Branch census: {"jumps_conditional": 1, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x1c8e4e (FUN_00fa8c86), 0x1cf16d (FUN_00faee6a), 0x1eba75 (FUN_00fcba04), 0x1ed2cc (FUN_00fcc91e). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1eb65c; no runtime behavior is claimed.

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
00fcb65c cmp dword ptr [0x12a219c] 5
00fcb663 je 0xfcb66a
00fcb665 or ecx 0xffffffff
00fcb668 jmp 0xfcb67c
00fcb66a imul ecx dword ptr [0x123dc58] 0x3e8
00fcb674 mov eax dword ptr [0x12a8e18]
00fcb679 add ecx dword ptr [eax + 0x78]
00fcb67c mov dword ptr [0x12a2370] ecx
00fcb682 ret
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
