# FUN_0101cbcb (0x23cbcb)

- Ticket: T-336
- RVA: `0x23cbcb` / VA: `0x101cbcb`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 36 bytes, decoded 36 bytes, 11 instructions
- Body SHA256: `525e6e702a4d23386cb847b8586b39503774318bfff4fad64896d4d9f4e254bd`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0x23cbcb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x23cbcb.txt`

<!-- procedure-contracts: 0x23cbcb -->

## Observed static contract
- Direct callees observed: 0x1f0eb1 (FUN_00fd0eb1)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_conditional": 2, "returns": 1}`
- Mnemonic profile: mov:2, test:2, je:2, push:1, call:1, and:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xfd0eb1, 0x101cbe6, 0x101cbed

## Supported behavioral claims
This body a 11-instruction body over 36 retained bytes with 0 observed direct callers. Mnemonic profile: mov:2, test:2, je:2, push:1, call:1, and:1, pop:1, ret:1. Branch census: {"calls_direct": 1, "jumps_conditional": 2, "returns": 1}. Resolved callees (sample): 0x1f0eb1 (FUN_00fd0eb1). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x23cbcb; no runtime behavior is claimed.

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
0101cbcb push esi
0101cbcc mov esi ecx
0101cbce mov ecx dword ptr [esi + 0x440]
0101cbd4 call 0xfd0eb1
0101cbd9 test eax eax
0101cbdb je 0x101cbe6
0101cbdd test byte ptr [eax + 0x2e8] 0x10
0101cbe4 je 0x101cbed
0101cbe6 and dword ptr [esi + 0x440] 0
0101cbed pop esi
0101cbee ret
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
