# FUN_00efbcae (0x11bcae)

- Ticket: T-570
- RVA: `0x11bcae` / VA: `0xefbcae`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 36 bytes, decoded 36 bytes, 9 instructions
- Body SHA256: `989cfabfedb88ba605aca82eb10242ed4e8d1c3763a8422db9417cb590e79c15`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-570-0x11bcae.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x11bcae.txt`

<!-- procedure-contracts: 0x11bcae -->

## Observed static contract
- Direct callees observed: 0x11b57d (FUN_00efb57d), 0x1dc3e8 (FUN_00fbc3e8)
- Direct callers observed (2 total): 0x11a681 (unnamed), 0x11b0f8 (FUN_00efaf33)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:3, call:2, cmp:1, jle:1, cmovg:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xefb57d, 0xfbc3e8, 0x123d6dc, 0xefbcd1, 0x123d6dc

## Supported behavioral claims
A 9-instruction body over 36 retained bytes with 2 observed direct callers. Mnemonic profile: mov:3, call:2, cmp:1, jle:1, cmovg:1, ret:1. Branch census: {"calls_direct": 2, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x11b57d (FUN_00efb57d), 0x1dc3e8 (FUN_00fbc3e8). Direct callers (sample): 0x11a681 (unnamed), 0x11b0f8 (FUN_00efaf33). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x11bcae; no runtime behavior is claimed.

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
00efbcae call 0xefb57d
00efbcb3 mov ecx dword ptr [0x12a1a50]
00efbcb9 call 0xfbc3e8
00efbcbe mov ecx dword ptr [0x123d6dc]
00efbcc4 cmp eax ecx
00efbcc6 jle 0xefbcd1
00efbcc8 cmovg ecx eax
00efbccb mov dword ptr [0x123d6dc] ecx
00efbcd1 ret
```

## Acceptance
The per-RVA result in [acceptance-t570.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t570.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-570` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
