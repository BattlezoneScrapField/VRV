# FUN_00fcb9cb (0x1eb9cb)

- Ticket: T-413
- RVA: `0x1eb9cb` / VA: `0xfcb9cb`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 23 bytes, decoded 23 bytes, 6 instructions
- Body SHA256: `67caa4b6330d6eab898fb124db3c507888c783f6ae15e64fb777817c436d0514`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-413-0x1eb9cb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1eb9cb.txt`

<!-- procedure-contracts: 0x1eb9cb -->

## Observed static contract
- Direct callees observed: 0x33344a (FUN_0111344a)
- Direct callers observed (2 total): 0xd5faf (SetTimerBox), 0x1eb3d6 (FUN_00fcaff5)
- Branch census: `{"calls_direct": 1, "jumps_direct": 1}`
- Mnemonic profile: mov:2, push:1, call:1, pop:1, jmp:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x111344a, 0x1185e00, 0x11141a8

## Supported behavioral claims
This body a 6-instruction body over 23 retained bytes with 2 observed direct callers. Mnemonic profile: mov:2, push:1, call:1, pop:1, jmp:1. Branch census: {"calls_direct": 1, "jumps_direct": 1}. Resolved callees (sample): 0x33344a (FUN_0111344a). Direct callers (sample): 0xd5faf (SetTimerBox), 0x1eb3d6 (FUN_00fcaff5). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1eb9cb; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 6 instructions)
```asm
00fcb9cb push 0xa92fbf41
00fcb9d0 call 0x111344a
00fcb9d5 pop ecx
00fcb9d6 mov edx 0x1185e00
00fcb9db mov ecx eax
00fcb9dd jmp 0x11141a8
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
