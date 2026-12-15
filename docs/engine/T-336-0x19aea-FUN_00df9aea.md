# FUN_00df9aea (0x19aea)

- Ticket: T-336
- RVA: `0x19aea` / VA: `0xdf9aea`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 32 bytes, decoded 32 bytes, 12 instructions
- Body SHA256: `bc6c6752b0386926990f9c925ed7b73eb0645d03cea2083a1fdf69224915c967`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0x19aea.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x19aea.txt`

<!-- procedure-contracts: 0x19aea -->

## Observed static contract
- Direct callees observed: 0xb7f0 (FUN_00deb7f0)
- Direct callers observed (5 total): 0x1998a (FUN_00df9973), 0x357a2 (FUN_00e1575a), 0x3d00f (FUN_00e1cfce), 0x281f18 (FUN_01061ec5), 0x28237b (FUN_01061fee)
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: mov:5, push:3, call:1, and:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0xdeb7f0

## Supported behavioral claims
This body a 12-instruction body over 32 retained bytes with 5 observed direct callers. Mnemonic profile: mov:5, push:3, call:1, and:1, pop:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0xb7f0 (FUN_00deb7f0). Direct callers (sample): 0x1998a (FUN_00df9973), 0x357a2 (FUN_00e1575a), 0x3d00f (FUN_00e1cfce), 0x281f18 (FUN_01061ec5), 0x28237b (FUN_01061fee). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x19aea; no runtime behavior is claimed.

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
00df9aea push ebp
00df9aeb mov ebp esp
00df9aed push dword ptr [ebp + 0xc]
00df9af0 push dword ptr [ebp + 8]
00df9af3 call 0xdeb7f0
00df9af8 mov ecx dword ptr [ebp + 0x14]
00df9afb mov ecx dword ptr [ecx]
00df9afd mov ecx dword ptr [ecx]
00df9aff and dword ptr [eax + 0xc] 0
00df9b03 mov dword ptr [eax + 8] ecx
00df9b06 pop ebp
00df9b07 ret 0x14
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
