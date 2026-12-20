# FUN_00fb8ac4 (0x1d8ac4)

- Ticket: T-607
- RVA: `0x1d8ac4` / VA: `0xfb8ac4`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 35 bytes, decoded 35 bytes, 13 instructions
- Body SHA256: `4bd92a1c9dd801390eb4a2a0dede6bb2eab7f75a69fc317be247408521f22517`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-607-0x1d8ac4.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1d8ac4.txt`

<!-- procedure-contracts: 0x1d8ac4 -->

## Observed static contract
- Direct callees observed: 0x1d89bc (FUN_00fb89bc), 0x72e8d (FUN_00e52e8d)
- Direct callers observed (1 total): 0xfc627 (FUN_00edc5ee)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: push:3, pop:3, call:2, mov:1, test:1, je:1, and:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xfb8ae5, 0xfb89bc, 0xe52e8d

## Supported behavioral claims
A 13-instruction body over 35 retained bytes with 1 observed direct caller. Mnemonic profile: push:3, pop:3, call:2, mov:1, test:1, je:1, and:1, ret:1. Branch census: {"calls_direct": 2, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x1d89bc (FUN_00fb89bc), 0x72e8d (FUN_00e52e8d). Direct callers (sample): 0xfc627 (FUN_00edc5ee). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1d8ac4; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 13 instructions)
```asm
00fb8ac4 push esi
00fb8ac5 mov esi dword ptr [0x129b088]
00fb8acb test esi esi
00fb8acd je 0xfb8ae5
00fb8acf call 0xfb89bc
00fb8ad4 push 1
00fb8ad6 push esi
00fb8ad7 call 0xe52e8d
00fb8adc and dword ptr [0x129b088] 0
00fb8ae3 pop ecx
00fb8ae4 pop ecx
00fb8ae5 pop esi
00fb8ae6 ret
```

## Acceptance
The per-RVA result in [acceptance-t607.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t607.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-607` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
