# FUN_00efbcd2 (0x11bcd2)

- Ticket: T-584
- RVA: `0x11bcd2` / VA: `0xefbcd2`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 43 bytes, decoded 43 bytes, 12 instructions
- Body SHA256: `53f2380ec2205d64c95b57b7661acd15546563147b920cd693b24feca294644c`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-584-0x11bcd2.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x11bcd2.txt`

<!-- procedure-contracts: 0x11bcd2 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (3 total): 0x11b936 (FUN_00efb57d), 0x11baac (FUN_00efb57d), 0x11bc35 (FUN_00efb57d)
- Branch census: `{"jumps_conditional": 2, "returns": 1}`
- Mnemonic profile: mov:4, cmp:3, jl:1, jg:1, inc:1, cmovg:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x123d734, 0xefbcfc, 0x123d744, 0xefbcfc

## Supported behavioral claims
A 12-instruction body over 43 retained bytes. Mnemonic profile: mov:4, cmp:3, jl:1, jg:1, inc:1, cmovg:1, ret:1. Branch census: {"jumps_conditional": 2, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x11b936 (FUN_00efb57d), 0x11baac (FUN_00efb57d), 0x11bc35 (FUN_00efb57d). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x11bcd2; no runtime behavior is claimed.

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

## Disassembly excerpt (first 12 of 12 instructions)
```asm
00efbcd2 cmp dword ptr [0x123d734] 3
00efbcd9 jl 0xefbcfc
00efbcdb cmp dword ptr [0x123d744] 0
00efbce2 jg 0xefbcfc
00efbce4 mov eax dword ptr [0x12a8e18]
00efbce9 mov ecx dword ptr [eax + 0x64]
00efbcec mov eax dword ptr [0x126d988]
00efbcf1 inc ecx
00efbcf2 cmp eax ecx
00efbcf4 cmovg eax ecx
00efbcf7 mov dword ptr [0x126d988] eax
00efbcfc ret
```

## Acceptance
The per-RVA result in [acceptance-t584.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t584.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-584` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
