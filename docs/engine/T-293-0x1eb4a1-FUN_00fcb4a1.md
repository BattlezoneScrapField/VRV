# FUN_00fcb4a1 (0x1eb4a1)

- Ticket: T-293
- RVA: `0x1eb4a1` / VA: `0xfcb4a1`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 49 bytes, decoded 49 bytes, 15 instructions
- Body SHA256: `e93a37d7182e56f45ffcfd268a83ca6e089d63d4bfccde8ffd3db5c576aac8ea`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-293-0x1eb4a1.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1eb4a1.txt`

<!-- procedure-contracts: 0x1eb4a1 -->

## Observed static contract
- Direct callees observed: 0x318e53 (FUN_010f8e53)
- Direct callers observed (2 total): 0x1d0b47 (FUN_00fb096a), 0x1d0bf1 (FUN_00fb096a)
- Branch census: `{"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 3, "returns": 1}`
- Mnemonic profile: mov:4, test:2, je:2, call:2, cmp:1, jbe:1, push:1, and:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xfcb4d1, 0xfcb4d1, 0xfcb4ca, 0x10f8e53

## Supported behavioral claims
This body a 15-instruction body over 49 retained bytes with 2 observed direct callers. Mnemonic profile: mov:4, test:2, je:2, call:2, cmp:1, jbe:1, push:1, and:1. Branch census: {"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 3, "returns": 1}. Resolved callees (sample): 0x318e53 (FUN_010f8e53). Direct callers (sample): 0x1d0b47 (FUN_00fb096a), 0x1d0bf1 (FUN_00fb096a). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1eb4a1; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 15 instructions)
```asm
00fcb4a1 mov eax dword ptr [0x12a2370]
00fcb4a6 test eax eax
00fcb4a8 je 0xfcb4d1
00fcb4aa cmp ecx eax
00fcb4ac jbe 0xfcb4d1
00fcb4ae mov ecx dword ptr [0x12a2384]
00fcb4b4 test ecx ecx
00fcb4b6 je 0xfcb4ca
00fcb4b8 call 0x10f8e53
00fcb4bd mov ecx dword ptr [0x12a2384]
00fcb4c3 push 1
00fcb4c5 mov eax dword ptr [ecx]
00fcb4c7 call dword ptr [eax + 0x38]
00fcb4ca and dword ptr [0x12a2370] 0
00fcb4d1 ret
```

## Acceptance
The per-RVA result in [acceptance-t293.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t293.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-293` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
