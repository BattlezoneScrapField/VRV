# FUN_00ebfa91 (0xdfa91)

- Ticket: T-338
- RVA: `0xdfa91` / VA: `0xebfa91`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 46 bytes, decoded 46 bytes, 14 instructions
- Body SHA256: `d9e02376eb5b89bb9d74009847d0fe32e2b62fd502cad39bc58230434609634c`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0xdfa91.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xdfa91.txt`

<!-- procedure-contracts: 0xdfa91 -->

## Observed static contract
- Direct callees observed: 0xe6ab8 (FUN_00ec6ab8)
- Direct callers observed (1 total): 0xdfafc (unnamed)
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: mov:7, push:3, call:1, pop:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xec6ab8, 0x118e7b8

## Supported behavioral claims
This body a 14-instruction body over 46 retained bytes with 1 observed direct callers. Mnemonic profile: mov:7, push:3, call:1, pop:1, leave:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0xe6ab8 (FUN_00ec6ab8). Direct callers (sample): 0xdfafc (unnamed). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xdfa91; no runtime behavior is claimed.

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
00ebfa91 push ebp
00ebfa92 mov ebp esp
00ebfa94 push ecx
00ebfa95 push esi
00ebfa96 mov esi ecx
00ebfa98 mov dword ptr [ebp - 4] esi
00ebfa9b call 0xec6ab8
00ebfaa0 mov dword ptr [esi] 0x118e7b8
00ebfaa6 mov eax esi
00ebfaa8 mov dword ptr [esi + 0x158] 0x47c80000
00ebfab2 mov dword ptr [esi + 0x15c] 0x4805b100
00ebfabc pop esi
00ebfabd leave
00ebfabe ret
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
