# FUN_00e0ec3f (0x2ec3f)

- Ticket: T-330
- RVA: `0x2ec3f` / VA: `0xe0ec3f`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 22 bytes, decoded 22 bytes, 10 instructions
- Body SHA256: `1d3b3eb225206f5b13903ed0a7548589617ccf8f8b810a68a6b07ea59fee535a`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-330-0x2ec3f.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2ec3f.txt`

<!-- procedure-contracts: 0x2ec3f -->

## Observed static contract
- Direct callees observed: 0xb26e (FUN_00deb26e)
- Direct callers observed (2 total): 0x2ed78 (unnamed), 0x39335 (unnamed)
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: push:3, pop:3, mov:1, imul:1, call:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0xdeb26e

## Supported behavioral claims
This body a 10-instruction body over 22 retained bytes with 2 observed direct callers. Mnemonic profile: push:3, pop:3, mov:1, imul:1, call:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0xb26e (FUN_00deb26e). Direct callers (sample): 0x2ed78 (unnamed), 0x39335 (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x2ec3f; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 10 instructions)
```asm
00e0ec3f push ebp
00e0ec40 mov ebp esp
00e0ec42 imul eax dword ptr [ebp + 0xc] 0x30
00e0ec46 push eax
00e0ec47 push dword ptr [ebp + 8]
00e0ec4a call 0xdeb26e
00e0ec4f pop ecx
00e0ec50 pop ecx
00e0ec51 pop ebp
00e0ec52 ret 8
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
