# FUN_00e7dcba (0x9dcba)

- Ticket: T-498
- RVA: `0x9dcba` / VA: `0xe7dcba`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 36 bytes, decoded 36 bytes, 16 instructions
- Body SHA256: `16f42a8ef349b68e06ebc37d8086a09a3e47b2010dcf02f63451d46c0103f287`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-498-0x9dcba.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x9dcba.txt`

<!-- procedure-contracts: 0x9dcba -->

## Observed static contract
- Direct callees observed: 0x32f2d0 (FUN_0110f2d0)
- Direct callers observed (11 total): 0x9ddae (FUN_00e7dcde), 0x9ddbb (FUN_00e7dcde), 0x9dde4 (FUN_00e7dcde), 0x9ddf7 (FUN_00e7dcde), 0x9de19 (FUN_00e7dcde), 0x9de42 (FUN_00e7dcde), 0x9de84 (FUN_00e7dcde), 0x9debb (FUN_00e7dcde)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: push:4, mov:4, lea:1, inc:1, test:1, jne:1, sub:1, call:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0xe7dcc3, 0x110f2d0

## Supported behavioral claims
A 16-instruction body over 36 retained bytes with 11 observed direct callers. Mnemonic profile: push:4, mov:4, lea:1, inc:1, test:1, jne:1, sub:1, call:1, pop:1, ret:1. Branch census: {"calls_direct": 1, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x32f2d0 (FUN_0110f2d0). Direct callers (sample): 0x9ddae (FUN_00e7dcde), 0x9ddbb (FUN_00e7dcde), 0x9dde4 (FUN_00e7dcde), 0x9ddf7 (FUN_00e7dcde), 0x9de19 (FUN_00e7dcde), 0x9de42 (FUN_00e7dcde). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x9dcba; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 16 instructions)
```asm
00e7dcba push ebp
00e7dcbb mov ebp esp
00e7dcbd mov ecx dword ptr [ebp + 0xc]
00e7dcc0 lea edx [ecx + 1]
00e7dcc3 mov al byte ptr [ecx]
00e7dcc5 inc ecx
00e7dcc6 test al al
00e7dcc8 jne 0xe7dcc3
00e7dcca sub ecx edx
00e7dccc push 1
00e7dcce push ecx
00e7dccf push dword ptr [ebp + 0xc]
00e7dcd2 mov ecx dword ptr [ebp + 8]
00e7dcd5 call 0x110f2d0
00e7dcda pop ebp
00e7dcdb ret 8
```

## Acceptance
The per-RVA result in [acceptance-t498.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t498.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-498` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
