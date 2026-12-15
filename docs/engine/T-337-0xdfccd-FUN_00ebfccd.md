# FUN_00ebfccd (0xdfccd)

- Ticket: T-337
- RVA: `0xdfccd` / VA: `0xebfccd`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 61 bytes, decoded 61 bytes, 18 instructions
- Body SHA256: `1ba7fa9b4bd31a4205c84915ed9fb0b64124d46b4ab6b2aeec4f03972d17d2a6`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0xdfccd.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xdfccd.txt`

<!-- procedure-contracts: 0xdfccd -->

## Observed static contract
- Direct callees observed: 0xe6bc0 (FUN_00ec6bc0), 0xcd23 (FUN_00decd23)
- Direct callers observed (1 total): 0xdfef2 (unnamed)
- Branch census: `{"calls_direct": 2, "returns": 1}`
- Mnemonic profile: mov:8, push:5, call:2, pop:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0xec6bc0, 0x118eb80, 0xdecd23

## Supported behavioral claims
This body a 18-instruction body over 61 retained bytes with 1 observed direct callers. Mnemonic profile: mov:8, push:5, call:2, pop:1, leave:1, ret:1. Branch census: {"calls_direct": 2, "returns": 1}. Resolved callees (sample): 0xe6bc0 (FUN_00ec6bc0), 0xcd23 (FUN_00decd23). Direct callers (sample): 0xdfef2 (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xdfccd; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 18 instructions)
```asm
00ebfccd push ebp
00ebfcce mov ebp esp
00ebfcd0 push ecx
00ebfcd1 push esi
00ebfcd2 push dword ptr [ebp + 0xc]
00ebfcd5 mov esi ecx
00ebfcd7 push dword ptr [ebp + 8]
00ebfcda mov dword ptr [ebp - 4] esi
00ebfcdd call 0xec6bc0
00ebfce2 mov ecx esi
00ebfce4 mov dword ptr [esi] 0x118eb80
00ebfcea mov dword ptr [esi + 0x11c] 1
00ebfcf4 mov dword ptr [esi + 0x12c] 5
00ebfcfe call 0xdecd23
00ebfd03 mov eax esi
00ebfd05 pop esi
00ebfd06 leave
00ebfd07 ret 8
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
