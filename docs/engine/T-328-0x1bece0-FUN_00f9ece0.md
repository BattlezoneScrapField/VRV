# FUN_00f9ece0 (0x1bece0)

- Ticket: T-328
- RVA: `0x1bece0` / VA: `0xf9ece0`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 41 bytes, decoded 41 bytes, 15 instructions
- Body SHA256: `84e39a3015f175712dc3f260a355dc2891f17c67ee470bfa7e6728103a62a1c2`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-328-0x1bece0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1bece0.txt`

<!-- procedure-contracts: 0x1bece0 -->

## Observed static contract
- Direct callees observed: 0x1bf1e2 (FUN_00f9f1e2)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_conditional": 2, "returns": 1}`
- Mnemonic profile: push:2, cmp:2, mov:2, pop:2, xor:1, jle:1, and:1, call:1, inc:1, jl:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xf9ed07, 0xf9f1e2, 0xf9eceb

## Supported behavioral claims
This body a 15-instruction body over 41 retained bytes with 0 observed direct callers. Mnemonic profile: push:2, cmp:2, mov:2, pop:2, xor:1, jle:1, and:1, call:1. Branch census: {"calls_direct": 1, "jumps_conditional": 2, "returns": 1}. Resolved callees (sample): 0x1bf1e2 (FUN_00f9f1e2). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1bece0; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 15 instructions)
```asm
00f9ece0 push esi
00f9ece1 xor esi esi
00f9ece3 cmp dword ptr [0x129a178] esi
00f9ece9 jle 0xf9ed07
00f9eceb push ecx
00f9ecec mov ecx dword ptr [esi*4 + 0x129a380]
00f9ecf3 mov eax esp
00f9ecf5 and dword ptr [eax] 0
00f9ecf8 call 0xf9f1e2
00f9ecfd inc esi
00f9ecfe pop ecx
00f9ecff cmp esi dword ptr [0x129a178]
00f9ed05 jl 0xf9eceb
00f9ed07 pop esi
00f9ed08 ret
```

## Acceptance
The per-RVA result in [acceptance-t328.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t328.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-328` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
