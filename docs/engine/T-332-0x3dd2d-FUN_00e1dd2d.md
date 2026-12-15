# FUN_00e1dd2d (0x3dd2d)

- Ticket: T-332
- RVA: `0x3dd2d` / VA: `0xe1dd2d`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 34 bytes, decoded 34 bytes, 11 instructions
- Body SHA256: `e90bc3bf61a6dda2cc5487ad2ee68d70c9727e739ec8185a0ee46203c5e4b873`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-332-0x3dd2d.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x3dd2d.txt`

<!-- procedure-contracts: 0x3dd2d -->

## Observed static contract
- Direct callees observed: 0x72e8d (FUN_00e52e8d)
- Direct callers observed (1 total): 0x24f4aa (FUN_0102f438)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: push:2, pop:2, and:2, mov:1, test:1, je:1, call:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xe1dd40, 0xe52e8d

## Supported behavioral claims
This body a 11-instruction body over 34 retained bytes with 1 observed direct callers. Mnemonic profile: push:2, pop:2, and:2, mov:1, test:1, je:1, call:1, ret:1. Branch census: {"calls_direct": 1, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x72e8d (FUN_00e52e8d). Direct callers (sample): 0x24f4aa (FUN_0102f438). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x3dd2d; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 11 instructions)
```asm
00e1dd2d mov eax dword ptr [0x186a604]
00e1dd32 test eax eax
00e1dd34 je 0xe1dd40
00e1dd36 push 0xc
00e1dd38 push eax
00e1dd39 call 0xe52e8d
00e1dd3e pop ecx
00e1dd3f pop ecx
00e1dd40 and dword ptr [0x186a604] 0
00e1dd47 and dword ptr [0x186a608] 0
00e1dd4e ret
```

## Acceptance
The per-RVA result in [acceptance-t332.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t332.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-332` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
