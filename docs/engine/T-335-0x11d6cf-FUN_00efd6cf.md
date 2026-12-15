# FUN_00efd6cf (0x11d6cf)

- Ticket: T-335
- RVA: `0x11d6cf` / VA: `0xefd6cf`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 17 bytes, decoded 17 bytes, 7 instructions
- Body SHA256: `cd3a0c6b99d6e6a0197f38b4d0984a30e2423cbffd6d2049670cbd3a6b948ece`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-335-0x11d6cf.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x11d6cf.txt`

<!-- procedure-contracts: 0x11d6cf -->

## Observed static contract
- Direct callees observed: 0x1876a (FUN_00df876a), 0x11c72a (FUN_00efc72a)
- Direct callers observed (1 total): 0x11c09e (unnamed)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: call:2, push:1, test:1, jne:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xdf876a, 0xefd6de, 0xefc72a

## Supported behavioral claims
This body a 7-instruction body over 17 retained bytes with 1 observed direct callers. Mnemonic profile: call:2, push:1, test:1, jne:1, pop:1, ret:1. Branch census: {"calls_direct": 2, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x1876a (FUN_00df876a), 0x11c72a (FUN_00efc72a). Direct callers (sample): 0x11c09e (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x11d6cf; no runtime behavior is claimed.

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
00efd6cf push ecx
00efd6d0 call 0xdf876a
00efd6d5 test al al
00efd6d7 jne 0xefd6de
00efd6d9 call 0xefc72a
00efd6de pop ecx
00efd6df ret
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
