# FUN_00e45edb (0x65edb)

- Ticket: T-333
- RVA: `0x65edb` / VA: `0xe45edb`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 43 bytes, decoded 43 bytes, 18 instructions
- Body SHA256: `e3b46e564df8622cb7ac064316a5dd03d04005a04348d1a9700827223a000523`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0x65edb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x65edb.txt`

<!-- procedure-contracts: 0x65edb -->

## Observed static contract
- Direct callees observed: 0x120ed (FUN_00df20ed), 0x72e8d (FUN_00e52e8d)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: push:4, mov:4, pop:4, call:2, lea:1, test:1, je:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x11351cc, 0xdf20ed, 0xe45eff, 0xe52e8d

## Supported behavioral claims
This body a 18-instruction body over 43 retained bytes with 0 observed direct callers. Mnemonic profile: push:4, mov:4, pop:4, call:2, lea:1, test:1, je:1, ret:1. Branch census: {"calls_direct": 2, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x120ed (FUN_00df20ed), 0x72e8d (FUN_00e52e8d). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x65edb; no runtime behavior is claimed.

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
00e45edb push ebp
00e45edc mov ebp esp
00e45ede push esi
00e45edf mov esi ecx
00e45ee1 lea ecx [esi + 4]
00e45ee4 mov dword ptr [esi] 0x11351cc
00e45eea call 0xdf20ed
00e45eef test byte ptr [ebp + 8] 1
00e45ef3 je 0xe45eff
00e45ef5 push 0x30
00e45ef7 push esi
00e45ef8 call 0xe52e8d
00e45efd pop ecx
00e45efe pop ecx
00e45eff mov eax esi
00e45f01 pop esi
00e45f02 pop ebp
00e45f03 ret 4
```

## Acceptance
The per-RVA result in [acceptance-t333.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t333.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-333` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
