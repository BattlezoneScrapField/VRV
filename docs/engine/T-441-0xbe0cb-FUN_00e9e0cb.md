# FUN_00e9e0cb (0xbe0cb)

- Ticket: T-441
- RVA: `0xbe0cb` / VA: `0xe9e0cb`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 60 bytes, decoded 60 bytes, 17 instructions
- Body SHA256: `f3af4d75af0d8c0c815c81c322659ae129d4d2b8caf0dfec95c25412683cd3ae`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-441-0xbe0cb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xbe0cb.txt`

<!-- procedure-contracts: 0xbe0cb -->

## Observed static contract
- Direct callees observed: 0x147c1d (FUN_00f27c1d)
- Direct callers observed (1 total): 0xbe0b5 (unnamed)
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: mov:6, push:4, and:3, call:1, pop:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xf27c1d, 0x1188f30

## Supported behavioral claims
This body a 17-instruction body over 60 retained bytes with 1 observed direct callers. Mnemonic profile: mov:6, push:4, and:3, call:1, pop:1, leave:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0x147c1d (FUN_00f27c1d). Direct callers (sample): 0xbe0b5 (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xbe0cb; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 17 instructions)
```asm
00e9e0cb push ebp
00e9e0cc mov ebp esp
00e9e0ce push ecx
00e9e0cf push esi
00e9e0d0 mov esi ecx
00e9e0d2 push ecx
00e9e0d3 mov dword ptr [ebp - 4] esi
00e9e0d6 call 0xf27c1d
00e9e0db mov dword ptr [esi] 0x1188f30
00e9e0e1 mov eax esi
00e9e0e3 and dword ptr [esi + 0x95c] 0
00e9e0ea and dword ptr [esi + 0x96c] 0
00e9e0f1 and dword ptr [esi + 0x97c] 0
00e9e0f8 mov dword ptr [esi + 0x98c] 0x3f800000
00e9e102 pop esi
00e9e103 leave
00e9e104 ret 4
```

## Acceptance
The per-RVA result in [acceptance-t441.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t441.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-441` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
