# FUN_00efddd1 (0x11ddd1)

- Ticket: T-509
- RVA: `0x11ddd1` / VA: `0xefddd1`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 47 bytes, decoded 47 bytes, 16 instructions
- Body SHA256: `6b0cbed0d9a06ee1d8b9eaf911c1479b9042c48ac1abb9cdc6ddf6f34a27b13e`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-509-0x11ddd1.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x11ddd1.txt`

<!-- procedure-contracts: 0x11ddd1 -->

## Observed static contract
- Direct callees observed: 0x1a5cc6 (FUN_00f85cc6), 0x2c4d80 (FUN_010a4d80)
- Direct callers observed (6 total): 0xfaf94 (FUN_00edae76), 0xfb1dd (FUN_00edb11a), 0xfb28e (FUN_00edb248), 0xfb3b2 (FUN_00edb2ef), 0xfb4f7 (FUN_00edb434), 0xfb63d (FUN_00edb57a)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 3, "returns": 2}`
- Mnemonic profile: cmp:3, jne:2, xor:2, call:2, pop:2, ret:2, push:1, je:1, inc:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xefddf9, 0xefdded, 0xefddf9, 0xf85cc6, 0x10a4d80

## Supported behavioral claims
A 16-instruction body over 47 retained bytes with 6 observed direct callers. Mnemonic profile: cmp:3, jne:2, xor:2, call:2, pop:2, ret:2, push:1, je:1, inc:1. Branch census: {"calls_direct": 2, "jumps_conditional": 3, "returns": 2}. Resolved callees (sample): 0x1a5cc6 (FUN_00f85cc6), 0x2c4d80 (FUN_010a4d80). Direct callers (sample): 0xfaf94 (FUN_00edae76), 0xfb1dd (FUN_00edb11a), 0xfb28e (FUN_00edb248), 0xfb3b2 (FUN_00edb2ef), 0xfb4f7 (FUN_00edb434), 0xfb63d (FUN_00edb57a). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x11ddd1; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 16 instructions)
```asm
00efddd1 push ecx
00efddd2 cmp byte ptr [0x129aa0e] 0
00efddd9 je 0xefddf9
00efdddb cmp dword ptr [0x12a21bc] 0
00efdde2 jne 0xefdded
00efdde4 cmp byte ptr [0x129aa28] 0
00efddeb jne 0xefddf9
00efdded xor ecx ecx
00efddef inc ecx
00efddf0 call 0xf85cc6
00efddf5 xor al al
00efddf7 pop ecx
00efddf8 ret
00efddf9 call 0x10a4d80
00efddfe pop ecx
00efddff ret
```

## Acceptance
The per-RVA result in [acceptance-t509.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t509.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-509` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
