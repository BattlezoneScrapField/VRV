# FUN_00f8f9af (0x1af9af)

- Ticket: T-336
- RVA: `0x1af9af` / VA: `0xf8f9af`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 28 bytes, decoded 28 bytes, 13 instructions
- Body SHA256: `6d664dd8206b1f20e039ae7a2eb363e77018e29855e23d661ccb684cc1358586`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0x1af9af.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1af9af.txt`

<!-- procedure-contracts: 0x1af9af -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d), 0x1afc34 (FUN_00f8fc34)
- Direct callers observed (2 total): 0x1ac6d4 (FUN_00f8c5cb), 0x1ac6ea (FUN_00f8c5cb)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:4, push:2, call:2, pop:2, test:1, je:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xdeb37d, 0xf8f9c9, 0xf8fc34

## Supported behavioral claims
This body a 13-instruction body over 28 retained bytes with 2 observed direct callers. Mnemonic profile: mov:4, push:2, call:2, pop:2, test:1, je:1, ret:1. Branch census: {"calls_direct": 2, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0xb37d (FUN_00deb37d), 0x1afc34 (FUN_00f8fc34). Direct callers (sample): 0x1ac6d4 (FUN_00f8c5cb), 0x1ac6ea (FUN_00f8c5cb). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1af9af; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 13 instructions)
```asm
00f8f9af mov ecx dword ptr [ecx + 8]
00f8f9b2 push esi
00f8f9b3 mov esi edx
00f8f9b5 call 0xdeb37d
00f8f9ba test eax eax
00f8f9bc je 0xf8f9c9
00f8f9be push esi
00f8f9bf mov dl 1
00f8f9c1 mov ecx eax
00f8f9c3 call 0xf8fc34
00f8f9c8 pop ecx
00f8f9c9 pop esi
00f8f9ca ret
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
