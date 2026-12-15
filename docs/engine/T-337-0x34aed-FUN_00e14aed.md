# FUN_00e14aed (0x34aed)

- Ticket: T-337
- RVA: `0x34aed` / VA: `0xe14aed`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 42 bytes, decoded 42 bytes, 13 instructions
- Body SHA256: `8de4a84e8a2d3347f643f8e28d23587bcd60e8b55ea799a6f92d06da4061ddc2`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0x34aed.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x34aed.txt`

<!-- procedure-contracts: 0x34aed -->

## Observed static contract
- Direct callees observed: 0x338bf (FUN_00e138bf)
- Direct callers observed (2 total): 0x3458d (FUN_00e14562), 0x348c0 (FUN_00e148ba)
- Branch census: `{"calls_direct": 1, "calls_indirect": 1, "returns": 1}`
- Mnemonic profile: mov:4, push:2, lea:2, call:2, pop:2, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x11bc6ac, 0x11bc694, 0xe138bf, 0x11380a8, 0x11335d4

## Supported behavioral claims
This body a 13-instruction body over 42 retained bytes with 2 observed direct callers. Mnemonic profile: mov:4, push:2, lea:2, call:2, pop:2, ret:1. Branch census: {"calls_direct": 1, "calls_indirect": 1, "returns": 1}. Resolved callees (sample): 0x338bf (FUN_00e138bf). Direct callers (sample): 0x3458d (FUN_00e14562), 0x348c0 (FUN_00e148ba). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x34aed; no runtime behavior is claimed.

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
00e14aed push esi
00e14aee mov esi ecx
00e14af0 lea ecx [esi + 0xc]
00e14af3 mov dword ptr [esi] 0x11bc6ac
00e14af9 mov dword ptr [ecx] 0x11bc694
00e14aff call 0xe138bf
00e14b04 lea eax [esi + 4]
00e14b07 mov dword ptr [esi] 0x11380a8
00e14b0d push eax
00e14b0e call dword ptr [0x11335d4]
00e14b14 pop ecx
00e14b15 pop esi
00e14b16 ret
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
