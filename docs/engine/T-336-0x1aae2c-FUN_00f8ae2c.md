# FUN_00f8ae2c (0x1aae2c)

- Ticket: T-336
- RVA: `0x1aae2c` / VA: `0xf8ae2c`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 44 bytes, decoded 44 bytes, 15 instructions
- Body SHA256: `10333b5efdf68330cb8e340e509f6c01992c95983ecad296abba220403d47ecf`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0x1aae2c.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1aae2c.txt`

<!-- procedure-contracts: 0x1aae2c -->

## Observed static contract
- Direct callees observed: 0x1db336 (FUN_00fbb336), 0x1db3ee (FUN_00fbb3ee)
- Direct callers observed (8 total): 0x13ff50 (FUN_00f1fe8c), 0x140014 (FUN_00f1fe8c), 0x146c0a (FUN_00f26bed), 0x16544f (FUN_00f45443), 0x17915e (FUN_00f59152), 0x17b183 (FUN_00f5b177), 0x183272 (FUN_00f63266), 0x188527 (FUN_00f6850c)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: push:6, mov:3, call:2, test:1, je:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xf8ae56, 0xfbb336, 0xfbb3ee

## Supported behavioral claims
This body a 15-instruction body over 44 retained bytes with 8 observed direct callers. Mnemonic profile: push:6, mov:3, call:2, test:1, je:1, pop:1, ret:1. Branch census: {"calls_direct": 2, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x1db336 (FUN_00fbb336), 0x1db3ee (FUN_00fbb3ee). Direct callers (sample): 0x13ff50 (FUN_00f1fe8c), 0x140014 (FUN_00f1fe8c), 0x146c0a (FUN_00f26bed), 0x16544f (FUN_00f45443), 0x17915e (FUN_00f59152), 0x17b183 (FUN_00f5b177). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1aae2c; no runtime behavior is claimed.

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
00f8ae2c push esi
00f8ae2d mov esi ecx
00f8ae2f test esi esi
00f8ae31 je 0xf8ae56
00f8ae33 mov ecx dword ptr [0x12a1a50]
00f8ae39 push 1
00f8ae3b push 0
00f8ae3d push 0
00f8ae3f push edx
00f8ae40 call 0xfbb336
00f8ae45 push dword ptr [esi + 0x2e0]
00f8ae4b mov ecx dword ptr [0x12a1a50]
00f8ae51 call 0xfbb3ee
00f8ae56 pop esi
00f8ae57 ret
```

## Acceptance
The per-RVA result in [acceptance-t336.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t336.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-336` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
