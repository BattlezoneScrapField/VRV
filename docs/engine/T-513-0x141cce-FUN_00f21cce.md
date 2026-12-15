# FUN_00f21cce (0x141cce)

- Ticket: T-513
- RVA: `0x141cce` / VA: `0xf21cce`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 46 bytes, decoded 46 bytes, 13 instructions
- Body SHA256: `4da7bd47f64cf94f35c2ddc1672f0e991ee0889685549727ec4b5f461e8bb895`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-513-0x141cce.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x141cce.txt`

<!-- procedure-contracts: 0x141cce -->

## Observed static contract
- Direct callees observed: 0x134769 (FUN_00f14769)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:3, cmp:2, je:2, pop:2, push:1, call:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xf21ce5, 0xf14769, 0xf21cfa, 0xf14560

## Supported behavioral claims
A 13-instruction body over 46 retained bytes with 0 observed direct callers. Mnemonic profile: mov:3, cmp:2, je:2, pop:2, push:1, call:1, jmp:1, ret:1. Branch census: {"calls_direct": 1, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x134769 (FUN_00f14769). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x141cce; no runtime behavior is claimed.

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
00f21cce push esi
00f21ccf mov esi ecx
00f21cd1 cmp byte ptr [esi + 0x726] 0
00f21cd8 je 0xf21ce5
00f21cda mov ecx dword ptr [esi + 0x4b8]
00f21ce0 call 0xf14769
00f21ce5 cmp byte ptr [esi + 0x727] 0
00f21cec je 0xf21cfa
00f21cee mov ecx dword ptr [esi + 0x4b8]
00f21cf4 pop esi
00f21cf5 jmp 0xf14560
00f21cfa pop esi
00f21cfb ret
```

## Acceptance
The per-RVA result in [acceptance-t513.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t513.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-513` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
