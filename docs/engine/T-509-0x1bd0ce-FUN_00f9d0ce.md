# FUN_00f9d0ce (0x1bd0ce)

- Ticket: T-509
- RVA: `0x1bd0ce` / VA: `0xf9d0ce`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 20 bytes, decoded 20 bytes, 5 instructions
- Body SHA256: `e6c7d79099839eb3c7b58baa2f2b007b3a93e9d732077f8ad691b5f400f2fee9`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-509-0x1bd0ce.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1bd0ce.txt`

<!-- procedure-contracts: 0x1bd0ce -->

## Observed static contract
- Direct callees observed: 0x318e53 (FUN_010f8e53)
- Direct callers observed (1 total): 0x1ea44a (FUN_00fca3f3)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 1, "jumps_direct": 1}`
- Mnemonic profile: mov:1, test:1, je:1, call:1, jmp:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xf9d0dd, 0x10f8e53, 0xfcb6ac

## Supported behavioral claims
A 5-instruction body over 20 retained bytes with 1 observed direct caller. Mnemonic profile: mov:1, test:1, je:1, call:1, jmp:1. Branch census: {"calls_direct": 1, "jumps_conditional": 1, "jumps_direct": 1}. Resolved callees (sample): 0x318e53 (FUN_010f8e53). Direct callers (sample): 0x1ea44a (FUN_00fca3f3). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1bd0ce; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 5 instructions)
```asm
00f9d0ce mov ecx dword ptr [0x129aa00]
00f9d0d4 test ecx ecx
00f9d0d6 je 0xf9d0dd
00f9d0d8 call 0x10f8e53
00f9d0dd jmp 0xfcb6ac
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
