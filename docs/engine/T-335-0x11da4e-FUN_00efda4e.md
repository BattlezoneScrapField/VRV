# FUN_00efda4e (0x11da4e)

- Ticket: T-335
- RVA: `0x11da4e` / VA: `0xefda4e`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 25 bytes, decoded 25 bytes, 7 instructions
- Body SHA256: `897d245d147b66443f307cd89b1d4feab0f1b7d0a407b2e023399363c43198a8`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-335-0x11da4e.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x11da4e.txt`

<!-- procedure-contracts: 0x11da4e -->

## Observed static contract
- Direct callees observed: 0x1876a (FUN_00df876a), 0x725d6 (FUN_00e525d6)
- Direct callers observed (1 total): 0x11c100 (unnamed)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: call:2, test:1, jne:1, push:1, mov:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xdf876a, 0xefda66, 0x1196d20, 0xe525d6

## Supported behavioral claims
This body a 7-instruction body over 25 retained bytes with 1 observed direct callers. Mnemonic profile: call:2, test:1, jne:1, push:1, mov:1, ret:1. Branch census: {"calls_direct": 2, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x1876a (FUN_00df876a), 0x725d6 (FUN_00e525d6). Direct callers (sample): 0x11c100 (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x11da4e; no runtime behavior is claimed.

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
00efda4e call 0xdf876a
00efda53 test al al
00efda55 jne 0xefda66
00efda57 push 0x1196d20
00efda5c mov ecx 0x14b8514
00efda61 call 0xe525d6
00efda66 ret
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
