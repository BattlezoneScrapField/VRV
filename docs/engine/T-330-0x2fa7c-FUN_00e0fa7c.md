# FUN_00e0fa7c (0x2fa7c)

- Ticket: T-330
- RVA: `0x2fa7c` / VA: `0xe0fa7c`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 19 bytes, decoded 19 bytes, 9 instructions
- Body SHA256: `3d9d164fdb5b9591713fdc786edffb7da22bf1f5be874a8b7cd7db0effff411f`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-330-0x2fa7c.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2fa7c.txt`

<!-- procedure-contracts: 0x2fa7c -->

## Observed static contract
- Direct callees observed: 0xb26e (FUN_00deb26e)
- Direct callers observed (1 total): 0x2fcd6 (unnamed)
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: push:3, pop:3, mov:1, call:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xdeb26e

## Supported behavioral claims
This body a 9-instruction body over 19 retained bytes with 1 observed direct callers. Mnemonic profile: push:3, pop:3, mov:1, call:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0xb26e (FUN_00deb26e). Direct callers (sample): 0x2fcd6 (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x2fa7c; no runtime behavior is claimed.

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
00e0fa7c push ebp
00e0fa7d mov ebp esp
00e0fa7f push 0x24
00e0fa81 push dword ptr [ebp + 8]
00e0fa84 call 0xdeb26e
00e0fa89 pop ecx
00e0fa8a pop ecx
00e0fa8b pop ebp
00e0fa8c ret 8
```

## Acceptance
The per-RVA result in [acceptance-t330.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t330.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-330` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
