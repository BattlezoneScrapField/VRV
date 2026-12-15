# FUN_00fcb9e2 (0x1eb9e2)

- Ticket: T-335
- RVA: `0x1eb9e2` / VA: `0xfcb9e2`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 34 bytes, decoded 34 bytes, 12 instructions
- Body SHA256: `29d45a619993d71c0d4d0bb4647aaf7ec3eae845164e3d8423618f6ec7775409`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-335-0x1eb9e2.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1eb9e2.txt`

<!-- procedure-contracts: 0x1eb9e2 -->

## Observed static contract
- Direct callees observed: 0x3335b6 (FUN_011135b6)
- Direct callers observed (2 total): 0x1e9f79 (FUN_00fc9e6a), 0x1ea08c (FUN_00fc9e6a)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:4, pop:2, cmp:1, push:1, je:1, call:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xfcba02, 0x11af0c8, 0x11135b6, 0x11141a8

## Supported behavioral claims
This body a 12-instruction body over 34 retained bytes with 2 observed direct callers. Mnemonic profile: mov:4, pop:2, cmp:1, push:1, je:1, call:1, jmp:1, ret:1. Branch census: {"calls_direct": 1, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x3335b6 (FUN_011135b6). Direct callers (sample): 0x1e9f79 (FUN_00fc9e6a), 0x1ea08c (FUN_00fc9e6a). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1eb9e2; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 12 instructions)
```asm
00fcb9e2 cmp dword ptr [0x12a237c] 0
00fcb9e9 push esi
00fcb9ea mov esi ecx
00fcb9ec je 0xfcba02
00fcb9ee mov ecx 0x11af0c8
00fcb9f3 call 0x11135b6
00fcb9f8 mov edx esi
00fcb9fa mov ecx eax
00fcb9fc pop esi
00fcb9fd jmp 0x11141a8
00fcba02 pop esi
00fcba03 ret
```

## Acceptance
The per-RVA result in [acceptance-t335.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t335.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-335` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
