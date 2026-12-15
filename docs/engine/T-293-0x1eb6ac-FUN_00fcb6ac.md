# FUN_00fcb6ac (0x1eb6ac)

- Ticket: T-293
- RVA: `0x1eb6ac` / VA: `0xfcb6ac`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 39 bytes, decoded 39 bytes, 10 instructions
- Body SHA256: `0707b429bb492580fe5f8093d75b1e451350aae00d2cc283ed209950d03682ab`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-293-0x1eb6ac.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1eb6ac.txt`

<!-- procedure-contracts: 0x1eb6ac -->

## Observed static contract
- Direct callees observed: 0x318e53 (FUN_010f8e53)
- Direct callers observed (1 total): 0x1eb3db (FUN_00fcaff5)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 3, "returns": 1}`
- Mnemonic profile: je:2, mov:2, test:2, cmp:1, call:1, jne:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x123d9e7, 0xfcb6d2, 0xfcb6c4, 0x10f8e53, 0x10f8e53

## Supported behavioral claims
This body a 10-instruction body over 39 retained bytes with 1 observed direct callers. Mnemonic profile: je:2, mov:2, test:2, cmp:1, call:1, jne:1, ret:1. Branch census: {"calls_direct": 1, "jumps_conditional": 3, "returns": 1}. Resolved callees (sample): 0x318e53 (FUN_010f8e53). Direct callers (sample): 0x1eb3db (FUN_00fcaff5). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1eb6ac; no runtime behavior is claimed.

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
00fcb6ac cmp byte ptr [0x123d9e7] 0
00fcb6b3 je 0xfcb6d2
00fcb6b5 mov ecx dword ptr [0x12a2384]
00fcb6bb test ecx ecx
00fcb6bd je 0xfcb6c4
00fcb6bf call 0x10f8e53
00fcb6c4 mov ecx dword ptr [0x12a2388]
00fcb6ca test ecx ecx
00fcb6cc jne 0x10f8e53
00fcb6d2 ret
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
