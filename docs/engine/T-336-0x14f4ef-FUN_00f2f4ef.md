# FUN_00f2f4ef (0x14f4ef)

- Ticket: T-336
- RVA: `0x14f4ef` / VA: `0xf2f4ef`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 19 bytes, decoded 19 bytes, 7 instructions
- Body SHA256: `9d9caa9c59cfb5aafeaea11a35ce6e5745c6c94deccf31899dff996bff81689e`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0x14f4ef.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x14f4ef.txt`

<!-- procedure-contracts: 0x14f4ef -->

## Observed static contract
- Direct callees observed: 0x1c9aa (FUN_00dfc9aa)
- Direct callers observed (1 total): 0x1b22fa (FUN_00f9223e)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:2, test:1, je:1, push:1, call:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xf2f501, 0xdfc9aa

## Supported behavioral claims
This body a 7-instruction body over 19 retained bytes with 1 observed direct callers. Mnemonic profile: mov:2, test:1, je:1, push:1, call:1, ret:1. Branch census: {"calls_direct": 1, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x1c9aa (FUN_00dfc9aa). Direct callers (sample): 0x1b22fa (FUN_00f9223e). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x14f4ef; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 7 instructions)
```asm
00f2f4ef mov eax ecx
00f2f4f1 mov ecx dword ptr [0x126d8a0]
00f2f4f7 test ecx ecx
00f2f4f9 je 0xf2f501
00f2f4fb push eax
00f2f4fc call 0xdfc9aa
00f2f501 ret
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
