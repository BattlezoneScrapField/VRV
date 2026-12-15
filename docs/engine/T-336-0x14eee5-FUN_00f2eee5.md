# FUN_00f2eee5 (0x14eee5)

- Ticket: T-336
- RVA: `0x14eee5` / VA: `0xf2eee5`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 19 bytes, decoded 19 bytes, 7 instructions
- Body SHA256: `df65426ddcbaa3234db435e37f0427c385f37bfd746b396c67761fb7b8f21a6a`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0x14eee5.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x14eee5.txt`

<!-- procedure-contracts: 0x14eee5 -->

## Observed static contract
- Direct callees observed: 0x1c9aa (FUN_00dfc9aa)
- Direct callers observed (9 total): 0x196ee1 (unnamed), 0x19f32a (unnamed), 0x1a1448 (unnamed), 0x1a4078 (unnamed), 0x1a9495 (unnamed), 0x1b25fe (unnamed), 0x1b2856 (unnamed), 0x1b9278 (unnamed)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:2, test:1, je:1, push:1, call:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xf2eef7, 0xdfc9aa

## Supported behavioral claims
This body a 7-instruction body over 19 retained bytes with 9 observed direct callers. Mnemonic profile: mov:2, test:1, je:1, push:1, call:1, ret:1. Branch census: {"calls_direct": 1, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x1c9aa (FUN_00dfc9aa). Direct callers (sample): 0x196ee1 (unnamed), 0x19f32a (unnamed), 0x1a1448 (unnamed), 0x1a4078 (unnamed), 0x1a9495 (unnamed), 0x1b25fe (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x14eee5; no runtime behavior is claimed.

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
00f2eee5 mov eax ecx
00f2eee7 mov ecx dword ptr [0x126d894]
00f2eeed test ecx ecx
00f2eeef je 0xf2eef7
00f2eef1 push eax
00f2eef2 call 0xdfc9aa
00f2eef7 ret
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
