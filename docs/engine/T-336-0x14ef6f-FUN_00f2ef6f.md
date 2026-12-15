# FUN_00f2ef6f (0x14ef6f)

- Ticket: T-336
- RVA: `0x14ef6f` / VA: `0xf2ef6f`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 21 bytes, decoded 21 bytes, 6 instructions
- Body SHA256: `29a557b3e0c8e1168590d9660d0531fb27731271d1fa9edca664d15a9c838549`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0x14ef6f.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x14ef6f.txt`

<!-- procedure-contracts: 0x14ef6f -->

## Observed static contract
- Direct callees observed: 0x1c9aa (FUN_00dfc9aa)
- Direct callers observed (1 total): 0x2298b6 (FUN_010098af)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:1, test:1, je:1, push:1, call:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xf2ef83, 0x1009a96, 0xdfc9aa

## Supported behavioral claims
This body a 6-instruction body over 21 retained bytes with 1 observed direct callers. Mnemonic profile: mov:1, test:1, je:1, push:1, call:1, ret:1. Branch census: {"calls_direct": 1, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x1c9aa (FUN_00dfc9aa). Direct callers (sample): 0x2298b6 (FUN_010098af). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x14ef6f; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 6 instructions)
```asm
00f2ef6f mov ecx dword ptr [0x126d8a8]
00f2ef75 test ecx ecx
00f2ef77 je 0xf2ef83
00f2ef79 push 0x1009a96
00f2ef7e call 0xdfc9aa
00f2ef83 ret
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
