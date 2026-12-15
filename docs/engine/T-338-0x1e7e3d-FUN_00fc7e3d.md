# FUN_00fc7e3d (0x1e7e3d)

- Ticket: T-338
- RVA: `0x1e7e3d` / VA: `0xfc7e3d`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 29 bytes, decoded 29 bytes, 13 instructions
- Body SHA256: `8ca041a9185de1a761fd369e29ea72ca1c2aff2c612df4cba3d95560b6c27450`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0x1e7e3d.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1e7e3d.txt`

<!-- procedure-contracts: 0x1e7e3d -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (1 total): 0x1e83ad (FUN_00fc8336)
- Branch census: `{"calls_indirect": 1, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: push:3, mov:3, pop:3, call:1, test:1, je:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x12594c4, 0x11335d8, 0xfc7e56

## Supported behavioral claims
This body a 13-instruction body over 29 retained bytes with 1 observed direct callers. Mnemonic profile: push:3, mov:3, pop:3, call:1, test:1, je:1, ret:1. Branch census: {"calls_indirect": 1, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x1e83ad (FUN_00fc8336). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1e7e3d; no runtime behavior is claimed.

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
00fc7e3d push esi
00fc7e3e push 0x2e
00fc7e40 mov esi 0x12594c4
00fc7e45 push esi
00fc7e46 call dword ptr [0x11335d8]
00fc7e4c pop ecx
00fc7e4d pop ecx
00fc7e4e test eax eax
00fc7e50 je 0xfc7e56
00fc7e52 mov byte ptr [eax + 1] 0
00fc7e56 mov eax esi
00fc7e58 pop esi
00fc7e59 ret
```

## Acceptance
The per-RVA result in [acceptance-t338.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t338.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-338` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
