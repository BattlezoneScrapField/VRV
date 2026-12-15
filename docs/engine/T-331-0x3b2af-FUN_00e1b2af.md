# FUN_00e1b2af (0x3b2af)

- Ticket: T-331
- RVA: `0x3b2af` / VA: `0xe1b2af`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 45 bytes, decoded 45 bytes, 18 instructions
- Body SHA256: `0c493e4f8f0c72aef1d4193e8ca7f3c104f239182941ea6ade89cd90cd40b98b`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-331-0x3b2af.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x3b2af.txt`

<!-- procedure-contracts: 0x3b2af -->

## Observed static contract
- Direct callees observed: 0x72ea4 (free), 0x72e8d (FUN_00e52e8d)
- Direct callers observed (2 total): 0x2299c6 (FUN_010098af), 0x2299e4 (FUN_010098af)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: push:4, pop:4, and:3, mov:2, call:2, cmp:1, je:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xe1b2c5, 0xe52ea4, 0xe52e8d

## Supported behavioral claims
This body a 18-instruction body over 45 retained bytes with 2 observed direct callers. Mnemonic profile: push:4, pop:4, and:3, mov:2, call:2, cmp:1, je:1, ret:1. Branch census: {"calls_direct": 2, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x72ea4 (free), 0x72e8d (FUN_00e52e8d). Direct callers (sample): 0x2299c6 (FUN_010098af), 0x2299e4 (FUN_010098af). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x3b2af; no runtime behavior is claimed.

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
00e1b2af push esi
00e1b2b0 mov esi ecx
00e1b2b2 cmp dword ptr [esi + 8] 0
00e1b2b6 je 0xe1b2c5
00e1b2b8 push dword ptr [esi + 8]
00e1b2bb call 0xe52ea4
00e1b2c0 and dword ptr [esi + 8] 0
00e1b2c4 pop ecx
00e1b2c5 and dword ptr [esi] 0
00e1b2c8 and dword ptr [esi + 4] 0
00e1b2cc push 0x14
00e1b2ce push esi
00e1b2cf call 0xe52e8d
00e1b2d4 pop ecx
00e1b2d5 pop ecx
00e1b2d6 mov eax esi
00e1b2d8 pop esi
00e1b2d9 ret 4
```

## Acceptance
The per-RVA result in [acceptance-t331.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t331.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-331` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
