# FUN_00ecdaf3 (0xedaf3)

- Ticket: T-587
- RVA: `0xedaf3` / VA: `0xecdaf3`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 45 bytes, decoded 45 bytes, 18 instructions
- Body SHA256: `37e1468ff3aef5e5670eb2db96b9368652d9bf39b8b59be1dd5483149ac5edcf`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-587-0xedaf3.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xedaf3.txt`

<!-- procedure-contracts: 0xedaf3 -->

## Observed static contract
- Direct callees observed: 0xf314a (FUN_00ed314a)
- Direct callers observed (2 total): 0x196621 (FUN_00f765a9), 0x19667b (FUN_00f765a9)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 4, "returns": 2}`
- Mnemonic profile: push:4, cmp:3, jne:2, je:2, xor:2, ret:2, test:1, call:1, add:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xecdb1d, 0xecdb1d, 0xecdb1d, 0xecdb1d, 0xed314a

## Supported behavioral claims
A 18-instruction body over 45 retained bytes with 2 observed direct callers. Mnemonic profile: push:4, cmp:3, jne:2, je:2, xor:2, ret:2, test:1, call:1, add:1. Branch census: {"calls_direct": 1, "jumps_conditional": 4, "returns": 2}. Resolved callees (sample): 0xf314a (FUN_00ed314a). Direct callers (sample): 0x196621 (FUN_00f765a9), 0x19667b (FUN_00f765a9). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xedaf3; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 18 instructions)
```asm
00ecdaf3 cmp byte ptr [0x1263dd6] 0
00ecdafa jne 0xecdb1d
00ecdafc cmp byte ptr [0x126c337] 0
00ecdb03 jne 0xecdb1d
00ecdb05 test ecx ecx
00ecdb07 je 0xecdb1d
00ecdb09 cmp byte ptr [ecx] 0
00ecdb0c je 0xecdb1d
00ecdb0e xor eax eax
00ecdb10 push eax
00ecdb11 push eax
00ecdb12 push eax
00ecdb13 push eax
00ecdb14 call 0xed314a
00ecdb19 add esp 0x10
00ecdb1c ret
00ecdb1d xor eax eax
00ecdb1f ret
```

## Acceptance
The per-RVA result in [acceptance-t587.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t587.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-587` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
