# FUN_00f6ddf0 (0x18ddf0)

- Ticket: T-338
- RVA: `0x18ddf0` / VA: `0xf6ddf0`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 27 bytes, decoded 27 bytes, 9 instructions
- Body SHA256: `1ae5da1ff17db9b28d525b8b128765dd7fe37b70a08e958415c12e867656228f`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0x18ddf0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x18ddf0.txt`

<!-- procedure-contracts: 0x18ddf0 -->

## Observed static contract
- Direct callees observed: 0xf3a43 (FUN_00ed3a43)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:2, push:1, test:1, je:1, call:1, and:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xf6de09, 0xed3a43

## Supported behavioral claims
This body a 9-instruction body over 27 retained bytes with 0 observed direct callers. Mnemonic profile: mov:2, push:1, test:1, je:1, call:1, and:1, pop:1, ret:1. Branch census: {"calls_direct": 1, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0xf3a43 (FUN_00ed3a43). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x18ddf0; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 9 instructions)
```asm
00f6ddf0 push esi
00f6ddf1 mov esi ecx
00f6ddf3 mov ecx dword ptr [esi + 0x860]
00f6ddf9 test ecx ecx
00f6ddfb je 0xf6de09
00f6ddfd call 0xed3a43
00f6de02 and dword ptr [esi + 0x860] 0
00f6de09 pop esi
00f6de0a ret
```

## Acceptance
The per-RVA result in [acceptance-t338.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t338.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-338` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
