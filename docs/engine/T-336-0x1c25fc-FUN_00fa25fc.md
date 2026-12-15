# FUN_00fa25fc (0x1c25fc)

- Ticket: T-336
- RVA: `0x1c25fc` / VA: `0xfa25fc`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 32 bytes, decoded 32 bytes, 11 instructions
- Body SHA256: `ebdfd618ba75a74551380d91cf8d36f38855078b4d5643501c094cd824d8b889`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0x1c25fc.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1c25fc.txt`

<!-- procedure-contracts: 0x1c25fc -->

## Observed static contract
- Direct callees observed: 0x1c214a (FUN_00fa214a), 0x1c2174 (FUN_00fa2174)
- Direct callers observed (3 total): 0x1005d2 (unnamed), 0x10128b (unnamed), 0x1c212b (FUN_00fa1e4d)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:2, call:2, pop:2, push:1, cmp:1, jne:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xfa214a, 0xfa2174, 0xfa261a, 0xfa2575

## Supported behavioral claims
This body a 11-instruction body over 32 retained bytes with 3 observed direct callers. Mnemonic profile: mov:2, call:2, pop:2, push:1, cmp:1, jne:1, jmp:1, ret:1. Branch census: {"calls_direct": 2, "jumps_conditional": 1, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x1c214a (FUN_00fa214a), 0x1c2174 (FUN_00fa2174). Direct callers (sample): 0x1005d2 (unnamed), 0x10128b (unnamed), 0x1c212b (FUN_00fa1e4d). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1c25fc; no runtime behavior is claimed.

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
00fa25fc push esi
00fa25fd mov esi ecx
00fa25ff call 0xfa214a
00fa2604 mov ecx esi
00fa2606 call 0xfa2174
00fa260b cmp byte ptr [0x129aa0d] 0
00fa2612 jne 0xfa261a
00fa2614 pop esi
00fa2615 jmp 0xfa2575
00fa261a pop esi
00fa261b ret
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
