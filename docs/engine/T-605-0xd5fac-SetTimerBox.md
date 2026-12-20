# SetTimerBox (0xd5fac)

- Ticket: T-605
- RVA: `0xd5fac` / VA: `0xeb5fac`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 17 bytes, decoded 17 bytes, 6 instructions
- Body SHA256: `2d078f78ed3e18657c7e8b5171e6512fbee86f7987e682c512625dc9f82ff13a`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xd5fac.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd5fac.txt`

<!-- procedure-contracts: 0xd5fac -->

## Observed static contract
- Direct callees observed: 0x1eb9cb (FUN_00fcb9cb)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_direct": 1}`
- Mnemonic profile: mov:2, push:1, call:1, pop:1, jmp:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xfcb9cb, 0xfcb9e2

## Supported behavioral claims
A 6-instruction body over 17 retained bytes with 0 observed direct callers. Mnemonic profile: mov:2, push:1, call:1, pop:1, jmp:1. Branch census: {"calls_direct": 1, "jumps_direct": 1}. Resolved callees (sample): 0x1eb9cb (FUN_00fcb9cb). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd5fac; no runtime behavior is claimed.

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
00eb5fac push ebp
00eb5fad mov ebp esp
00eb5faf call 0xfcb9cb
00eb5fb4 mov ecx dword ptr [ebp + 8]
00eb5fb7 pop ebp
00eb5fb8 jmp 0xfcb9e2
```

## Acceptance
The per-RVA result in [acceptance-t605.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t605.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-605` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
