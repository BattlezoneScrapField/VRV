# FUN_00e3cbd3 (0x5cbd3)

- Ticket: T-560
- RVA: `0x5cbd3` / VA: `0xe3cbd3`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 61 bytes, decoded 61 bytes, 24 instructions
- Body SHA256: `008fb2b53dbbd64fa03b88d25435a3d43ef47f9970bc1bc955ac554f49b5784c`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-560-0x5cbd3.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x5cbd3.txt`

<!-- procedure-contracts: 0x5cbd3 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (3 total): 0x5cc7b (FUN_00e3cc72), 0x5cd66 (FUN_00e3cd27), 0x5d10d (FUN_00e3d037)
- Branch census: `{"calls_indirect": 1, "jumps_conditional": 4, "returns": 1}`
- Mnemonic profile: mov:9, je:3, test:3, push:2, pop:2, cmp:1, jne:1, call:1, and:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xe3cc0e, 0xe3cbfc, 0xe3cbe8, 0xe3cc0b

## Supported behavioral claims
A 24-instruction body over 61 retained bytes with 3 observed direct callers. Mnemonic profile: mov:9, je:3, test:3, push:2, pop:2, cmp:1, jne:1, call:1, and:1, ret:1. Branch census: {"calls_indirect": 1, "jumps_conditional": 4, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x5cc7b (FUN_00e3cc72), 0x5cd66 (FUN_00e3cd27), 0x5d10d (FUN_00e3d037). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x5cbd3; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 24 instructions)
```asm
00e3cbd3 push esi
00e3cbd4 mov esi ecx
00e3cbd6 cmp dword ptr [esi] 0
00e3cbd9 je 0xe3cc0e
00e3cbdb mov ecx dword ptr [esi + 0x1c]
00e3cbde test ecx ecx
00e3cbe0 je 0xe3cbfc
00e3cbe2 mov edx dword ptr [0xb6d7a58]
00e3cbe8 mov eax dword ptr [ecx + 4]
00e3cbeb mov dword ptr [ecx + 4] edx
00e3cbee mov edx ecx
00e3cbf0 mov ecx eax
00e3cbf2 test eax eax
00e3cbf4 jne 0xe3cbe8
00e3cbf6 mov dword ptr [0xb6d7a58] edx
00e3cbfc mov eax dword ptr [0xb6d7a3c]
00e3cc01 test eax eax
00e3cc03 je 0xe3cc0b
00e3cc05 push dword ptr [esi + 0x14]
00e3cc08 call eax
00e3cc0a pop ecx
00e3cc0b and dword ptr [esi] 0
00e3cc0e pop esi
00e3cc0f ret
```

## Acceptance
The per-RVA result in [acceptance-t560.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t560.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-560` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
