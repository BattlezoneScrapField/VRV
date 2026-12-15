# FUN_00fcdbf0 (0x1edbf0)

- Ticket: T-337
- RVA: `0x1edbf0` / VA: `0xfcdbf0`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 35 bytes, decoded 35 bytes, 14 instructions
- Body SHA256: `53451bed89840611f00092f40701d3d8940dd394a67d5fa1cb5441978713852d`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0x1edbf0.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1edbf0.txt`

<!-- procedure-contracts: 0x1edbf0 -->

## Observed static contract
- Direct callees observed: 0x1edaf9 (FUN_00fcdaf9)
- Direct callers observed (2 total): 0x1ef6f3 (FUN_00fcf68d), 0x1f115f (FUN_00fd10e7)
- Branch census: `{"calls_direct": 1, "calls_indirect": 1, "returns": 1}`
- Mnemonic profile: mov:7, push:2, call:2, xor:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0x1133134, 0xfcdaf9

## Supported behavioral claims
This body a 14-instruction body over 35 retained bytes with 2 observed direct callers. Mnemonic profile: mov:7, push:2, call:2, xor:1, pop:1, ret:1. Branch census: {"calls_direct": 1, "calls_indirect": 1, "returns": 1}. Resolved callees (sample): 0x1edaf9 (FUN_00fcdaf9). Direct callers (sample): 0x1ef6f3 (FUN_00fcf68d), 0x1f115f (FUN_00fd10e7). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x1edbf0; no runtime behavior is claimed.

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
00fcdbf0 push esi
00fcdbf1 mov esi ecx
00fcdbf3 push esi
00fcdbf4 call dword ptr [0x1133134]
00fcdbfa xor eax eax
00fcdbfc mov ecx esi
00fcdbfe mov dword ptr [esi + 0x1c] eax
00fcdc01 mov dword ptr [esi + 0x24] eax
00fcdc04 mov dword ptr [esi + 0x2c] eax
00fcdc07 mov dword ptr [esi + 0x30] eax
00fcdc0a call 0xfcdaf9
00fcdc0f mov eax esi
00fcdc11 pop esi
00fcdc12 ret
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
