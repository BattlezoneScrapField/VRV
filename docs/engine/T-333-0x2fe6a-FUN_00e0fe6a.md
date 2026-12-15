# FUN_00e0fe6a (0x2fe6a)

- Ticket: T-333
- RVA: `0x2fe6a` / VA: `0xe0fe6a`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 37 bytes, decoded 37 bytes, 16 instructions
- Body SHA256: `536c24d12e068a4b8d55c5d13fecbf7c217601147227e7c96eaf0b5717d71acb`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0x2fe6a.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2fe6a.txt`

<!-- procedure-contracts: 0x2fe6a -->

## Observed static contract
- Direct callees observed: 0x1f7c64 (FUN_00fd7c64), 0x72e8d (FUN_00e52e8d)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 2, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: push:4, pop:4, mov:3, call:2, test:1, je:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xfd7c64, 0xe0fe88, 0xe52e8d

## Supported behavioral claims
This body a 16-instruction body over 37 retained bytes with 0 observed direct callers. Mnemonic profile: push:4, pop:4, mov:3, call:2, test:1, je:1, ret:1. Branch census: {"calls_direct": 2, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0x1f7c64 (FUN_00fd7c64), 0x72e8d (FUN_00e52e8d). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x2fe6a; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 16 instructions)
```asm
00e0fe6a push ebp
00e0fe6b mov ebp esp
00e0fe6d push esi
00e0fe6e mov esi ecx
00e0fe70 call 0xfd7c64
00e0fe75 test byte ptr [ebp + 8] 1
00e0fe79 je 0xe0fe88
00e0fe7b push 0x7c0
00e0fe80 push esi
00e0fe81 call 0xe52e8d
00e0fe86 pop ecx
00e0fe87 pop ecx
00e0fe88 mov eax esi
00e0fe8a pop esi
00e0fe8b pop ebp
00e0fe8c ret 4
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
