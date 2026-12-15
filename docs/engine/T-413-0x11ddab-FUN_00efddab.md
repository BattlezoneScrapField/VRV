# FUN_00efddab (0x11ddab)

- Ticket: T-413
- RVA: `0x11ddab` / VA: `0xefddab`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 29 bytes, decoded 29 bytes, 7 instructions
- Body SHA256: `613d3256fc4546dacd66bb560d5469da9c4c5ccfce4daa9e4c70295cbd01f958`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-413-0x11ddab.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x11ddab.txt`

<!-- procedure-contracts: 0x11ddab -->

## Observed static contract
- Direct callees observed: 0x72845 (FUN_00e52845), 0x333574 (FUN_01113574)
- Direct callers observed (1 total): 0xfc084 (FUN_00edc06f)
- Branch census: `{"calls_direct": 2, "returns": 1}`
- Mnemonic profile: call:2, mov:1, push:1, or:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xe52845, 0x11971e8, 0x1113574, 0x123d720

## Supported behavioral claims
This body a 7-instruction body over 29 retained bytes with 1 observed direct callers. Mnemonic profile: call:2, mov:1, push:1, or:1, pop:1, ret:1. Branch census: {"calls_direct": 2, "returns": 1}. Resolved callees (sample): 0x72845 (FUN_00e52845), 0x333574 (FUN_01113574). Direct callers (sample): 0xfc084 (FUN_00edc06f). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x11ddab; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 7 instructions)
```asm
00efddab mov ecx 0x14b8514
00efddb0 call 0xe52845
00efddb5 push 0x11971e8
00efddba call 0x1113574
00efddbf or dword ptr [0x123d720] 0xffffffff
00efddc6 pop ecx
00efddc7 ret
```

## Acceptance
The per-RVA result in [acceptance-t413.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t413.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-413` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
