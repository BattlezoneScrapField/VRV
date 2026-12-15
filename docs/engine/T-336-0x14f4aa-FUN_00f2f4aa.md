# FUN_00f2f4aa (0x14f4aa)

- Ticket: T-336
- RVA: `0x14f4aa` / VA: `0xf2f4aa`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 28 bytes, decoded 28 bytes, 12 instructions
- Body SHA256: `026f7923b4f2500921ac34a19fbb423daeaa96a070fb7a558cd18d999ca8b255`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0x14f4aa.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x14f4aa.txt`

<!-- procedure-contracts: 0x14f4aa -->

## Observed static contract
- Direct callees observed: 0x1ca09 (FUN_00dfca09)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: push:3, mov:2, test:1, je:1, imul:1, add:1, call:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xf2f4c4, 0xdfca09

## Supported behavioral claims
This body a 12-instruction body over 28 retained bytes with 0 observed direct callers. Mnemonic profile: push:3, mov:2, test:1, je:1, imul:1, add:1, call:1, pop:1. Branch census: {"calls_direct": 1, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x1ca09 (FUN_00dfca09). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x14f4aa; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 12 instructions)
```asm
00f2f4aa push ebp
00f2f4ab mov ebp esp
00f2f4ad mov eax dword ptr [0x126d89c]
00f2f4b2 test eax eax
00f2f4b4 je 0xf2f4c4
00f2f4b6 push dword ptr [ebp + 8]
00f2f4b9 push ecx
00f2f4ba imul ecx edx 0x28
00f2f4bd add ecx eax
00f2f4bf call 0xdfca09
00f2f4c4 pop ebp
00f2f4c5 ret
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
