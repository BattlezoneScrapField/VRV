# FUN_00efbdf3 (0x11bdf3)

- Ticket: T-335
- RVA: `0x11bdf3` / VA: `0xefbdf3`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 49 bytes, decoded 49 bytes, 14 instructions
- Body SHA256: `2a36770a0acb44e2e59ff3d681c870bdb618e65a938ab5b5c9282e5e07f1c372`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-335-0x11bdf3.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x11bdf3.txt`

<!-- procedure-contracts: 0x11bdf3 -->

## Observed static contract
- Direct callees observed: 0x725d6 (FUN_00e525d6)
- Direct callers observed (1 total): 0x11dbbc (unnamed)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:3, push:2, cmp:2, pop:2, call:1, je:1, jne:1, jmp:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x1196d20, 0xe525d6, 0xefbe22, 0xefbe22, 0xefd9b4

## Supported behavioral claims
This body a 14-instruction body over 49 retained bytes with 1 observed direct callers. Mnemonic profile: mov:3, push:2, cmp:2, pop:2, call:1, je:1, jne:1, jmp:1. Branch census: {"calls_direct": 1, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x725d6 (FUN_00e525d6). Direct callers (sample): 0x11dbbc (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x11bdf3; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 14 instructions)
```asm
00efbdf3 push esi
00efbdf4 mov esi 0x1196d20
00efbdf9 mov ecx 0x14b8514
00efbdfe push esi
00efbdff call 0xe525d6
00efbe04 cmp dword ptr [0x126b310] 0
00efbe0b mov dword ptr [0x126c9a4] esi
00efbe11 je 0xefbe22
00efbe13 cmp byte ptr [0x129aa0e] 0
00efbe1a jne 0xefbe22
00efbe1c pop esi
00efbe1d jmp 0xefd9b4
00efbe22 pop esi
00efbe23 ret
```

## Acceptance
The per-RVA result in [acceptance-t335.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t335.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-335` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
