# FUN_00e2ffb0 (0x4ffb0)

- Ticket: T-620
- RVA: `0x4ffb0` / VA: `0xe2ffb0`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 55 bytes, decoded 55 bytes, 18 instructions
- Body SHA256: `85b4a484ed55cdbebcd621dcf909acee34fbe5892a2bfbdd6b3bd8473971445f`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-620-0x4ffb0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x4ffb0.txt`

<!-- procedure-contracts: 0x4ffb0 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (2 total): 0x2d3c1b (FUN_010b3890), 0x2d554b (unnamed)
- Branch census: `{"calls_indirect": 2, "jumps_conditional": 2, "returns": 1}`
- Mnemonic profile: mov:5, push:4, test:2, je:2, call:2, pop:2, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x1245d01, 0xe2ffcd, 0x1133140, 0x1245d01, 0xe2ffe2, 0x1133144

## Supported behavioral claims
A 18-instruction body over 55 retained bytes with 2 observed direct callers. Mnemonic profile: mov:5, push:4, test:2, je:2, call:2, pop:2, ret:1. Branch census: {"calls_indirect": 2, "jumps_conditional": 2, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x2d3c1b (FUN_010b3890), 0x2d554b (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x4ffb0; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 18 instructions)
```asm
00e2ffb0 mov al byte ptr [0x1245d01]
00e2ffb5 push ebx
00e2ffb6 push esi
00e2ffb7 mov esi ecx
00e2ffb9 test al al
00e2ffbb je 0xe2ffcd
00e2ffbd push 0x13dc3c8
00e2ffc2 call dword ptr [0x1133140]
00e2ffc8 mov al byte ptr [0x1245d01]
00e2ffcd mov bl byte ptr [esi + 0xad]
00e2ffd3 test al al
00e2ffd5 je 0xe2ffe2
00e2ffd7 push 0x13dc3c8
00e2ffdc call dword ptr [0x1133144]
00e2ffe2 pop esi
00e2ffe3 mov al bl
00e2ffe5 pop ebx
00e2ffe6 ret
```

## Acceptance
The per-RVA result in [acceptance-t620.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t620.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-620` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
