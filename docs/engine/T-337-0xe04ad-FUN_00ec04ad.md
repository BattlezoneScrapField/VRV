# FUN_00ec04ad (0xe04ad)

- Ticket: T-337
- RVA: `0xe04ad` / VA: `0xec04ad`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 58 bytes, decoded 58 bytes, 21 instructions
- Body SHA256: `b5c228d55126dfcbf510037389964b72ffb82d517de93adaa5c1a5136177f349`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0xe04ad.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xe04ad.txt`

<!-- procedure-contracts: 0xe04ad -->

## Observed static contract
- Direct callees observed: 0xe595c (FUN_00ec595c)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 3, "jumps_direct": 1}`
- Mnemonic profile: mov:9, push:2, cmp:2, je:2, call:2, jle:1, test:1, pop:1, jmp:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xec04df, 0xec04df, 0xec04d4, 0xec595c, 0xec2826

## Supported behavioral claims
This body a 21-instruction body over 58 retained bytes with 0 observed direct callers. Mnemonic profile: mov:9, push:2, cmp:2, je:2, call:2, jle:1, test:1, pop:1. Branch census: {"calls_direct": 1, "calls_indirect": 1, "jumps_conditional": 3, "jumps_direct": 1}. Resolved callees (sample): 0xe595c (FUN_00ec595c). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xe04ad; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 21 instructions)
```asm
00ec04ad push esi
00ec04ae mov esi ecx
00ec04b0 cmp byte ptr [esi + 0x54] 0
00ec04b4 je 0xec04df
00ec04b6 mov eax dword ptr [0x12a8e18]
00ec04bb mov eax dword ptr [eax + 0x60]
00ec04be cmp eax dword ptr [esi + 0x58]
00ec04c1 jle 0xec04df
00ec04c3 mov ecx dword ptr [esi + 0x38]
00ec04c6 mov byte ptr [esi + 0x54] 0
00ec04ca test ecx ecx
00ec04cc je 0xec04d4
00ec04ce mov eax dword ptr [ecx]
00ec04d0 push 1
00ec04d2 call dword ptr [eax]
00ec04d4 mov ecx dword ptr [esi + 0x34]
00ec04d7 call 0xec595c
00ec04dc mov dword ptr [esi + 0x38] eax
00ec04df mov ecx esi
00ec04e1 pop esi
00ec04e2 jmp 0xec2826
```

## Acceptance
The per-RVA result in [acceptance-t337.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t337.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-337` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
