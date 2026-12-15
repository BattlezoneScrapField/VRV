# FUN_00fc5dcb (0x1e5dcb)

- Ticket: T-314
- RVA: `0x1e5dcb` / VA: `0xfc5dcb`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 72 bytes, decoded 72 bytes, 30 instructions
- Body SHA256: `1bb0293294d51b4a3592dce9c133b82ab9a3323b5734ebd29d2d51cbe640a114`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-314-0x1e5dcb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1e5dcb.txt`

<!-- procedure-contracts: 0x1e5dcb -->

## Observed static contract
- Direct callees observed: 0x1e3c0c (FUN_00fc3c0c), 0x1e56f2 (FUN_00fc56f2), 0x1d6d91 (FUN_00fb6d91), 0x1d6c85 (FUN_00fb6c85)
- Direct callers observed (3 total): 0x70f30 (unnamed), 0x70f40 (unnamed), 0xf8d2e (FUN_00ed8c4a)
- Branch census: `{"calls_direct": 4, "calls_indirect": 2, "jumps_conditional": 3, "returns": 1}`
- Mnemonic profile: push:6, mov:6, call:6, pop:4, test:3, je:3, and:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xfc5dee, 0xfc3c0c, 0xfc56f2, 0xfb6d91, 0x1133868, 0xfc5e01, 0xfb6c85, 0xfc5e0e

## Supported behavioral claims
This body a 30-instruction body over 72 retained bytes with 3 observed direct callers. Mnemonic profile: push:6, mov:6, call:6, pop:4, test:3, je:3, and:1, ret:1. Branch census: {"calls_direct": 4, "calls_indirect": 2, "jumps_conditional": 3, "returns": 1}. Resolved callees (sample): 0x1e3c0c (FUN_00fc3c0c), 0x1e56f2 (FUN_00fc56f2), 0x1d6d91 (FUN_00fb6d91), 0x1d6c85 (FUN_00fb6c85). Direct callers (sample): 0x70f30 (unnamed), 0x70f40 (unnamed), 0xf8d2e (FUN_00ed8c4a). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1e5dcb; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 30 instructions)
```asm
00fc5dcb push ebp
00fc5dcc mov ebp esp
00fc5dce and esp 0xfffffff8
00fc5dd1 push ecx
00fc5dd2 push esi
00fc5dd3 mov esi dword ptr [0x12a21a0]
00fc5dd9 test esi esi
00fc5ddb je 0xfc5dee
00fc5ddd push dword ptr [ebp + 8]
00fc5de0 mov ecx esi
00fc5de2 call 0xfc3c0c
00fc5de7 mov ecx esi
00fc5de9 call 0xfc56f2
00fc5dee call 0xfb6d91
00fc5df3 mov esi dword ptr [0x1133868]
00fc5df9 test eax eax
00fc5dfb je 0xfc5e01
00fc5dfd push eax
00fc5dfe call esi
00fc5e00 pop ecx
00fc5e01 call 0xfb6c85
00fc5e06 test eax eax
00fc5e08 je 0xfc5e0e
00fc5e0a push eax
00fc5e0b call esi
00fc5e0d pop ecx
00fc5e0e pop esi
00fc5e0f mov esp ebp
00fc5e11 pop ebp
00fc5e12 ret
```

## Acceptance
The per-RVA result in [acceptance-t314.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t314.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-314` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
