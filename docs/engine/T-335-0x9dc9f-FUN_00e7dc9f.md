# FUN_00e7dc9f (0x9dc9f)

- Ticket: T-335
- RVA: `0x9dc9f` / VA: `0xe7dc9f`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 27 bytes, decoded 27 bytes, 10 instructions
- Body SHA256: `aea631f9bbb55b65eeaa3074b701ea28f6a0094ce5448ada7e40a895c44bc167`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-335-0x9dc9f.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x9dc9f.txt`

<!-- procedure-contracts: 0x9dc9f -->

## Observed static contract
- Direct callees observed: 0x32ed88 (FUN_0110ed88), 0x32ed88 (FUN_0110ed88)
- Direct callers observed (13 total): 0x9dd92 (FUN_00e7dcde), 0x9de2a (FUN_00e7dcde), 0x9de4a (FUN_00e7dcde), 0x9de8c (FUN_00e7dcde), 0x9dea0 (FUN_00e7dcde), 0x9df10 (FUN_00e7dcde), 0x9e556 (unnamed), 0x9e572 (unnamed)
- Branch census: `{"calls_direct": 2, "returns": 1}`
- Mnemonic profile: push:3, mov:3, call:2, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 2
- Image immediates referenced: 0x110ed88, 0x110ed88

## Supported behavioral claims
This body a 10-instruction body over 27 retained bytes with 13 observed direct callers. Mnemonic profile: push:3, mov:3, call:2, pop:1, ret:1. Branch census: {"calls_direct": 2, "returns": 1}. Resolved callees (sample): 0x32ed88 (FUN_0110ed88), 0x32ed88 (FUN_0110ed88). Direct callers (sample): 0x9dd92 (FUN_00e7dcde), 0x9de2a (FUN_00e7dcde), 0x9de4a (FUN_00e7dcde), 0x9de8c (FUN_00e7dcde), 0x9dea0 (FUN_00e7dcde), 0x9df10 (FUN_00e7dcde). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x9dc9f; no runtime behavior is claimed.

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
00e7dc9f push ebp
00e7dca0 mov ebp esp
00e7dca2 mov ecx dword ptr [ebp + 8]
00e7dca5 push 0xd
00e7dca7 call 0x110ed88
00e7dcac mov ecx dword ptr [ebp + 8]
00e7dcaf push 0xa
00e7dcb1 call 0x110ed88
00e7dcb6 pop ebp
00e7dcb7 ret 4
```

## Acceptance
The per-RVA result in [acceptance-t335.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t335.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-335` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
