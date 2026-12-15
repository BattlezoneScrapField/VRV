# FUN_00e9ddac (0xbddac)

- Ticket: T-337
- RVA: `0xbddac` / VA: `0xe9ddac`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 94 bytes, decoded 94 bytes, 27 instructions
- Body SHA256: `34ae0fffa805e5469e76e31d16bc1b1782c5c3b6a4fc13b26b6c2ab5d540159c`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0xbddac.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xbddac.txt`

<!-- procedure-contracts: 0xbddac -->

## Observed static contract
- Direct callees observed: 0x271a71 (FUN_01051a71)
- Direct callers observed (2 total): 0xbeb55 (FUN_00e9eadb), 0xbeec6 (FUN_00e9ee9b)
- Branch census: `{"calls_direct": 1, "calls_indirect": 2, "jumps_conditional": 5, "returns": 1}`
- Mnemonic profile: mov:8, je:5, test:4, call:3, push:2, and:2, cmp:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 0
- Image immediates referenced: 0xe9ddd1, 0xe9ddd1, 0xe9ddd1, 0x1051a71, 0xe9dde3, 0xe9ddfa

## Supported behavioral claims
This body a 27-instruction body over 94 retained bytes with 2 observed direct callers. Mnemonic profile: mov:8, je:5, test:4, call:3, push:2, and:2, cmp:1, pop:1. Branch census: {"calls_direct": 1, "calls_indirect": 2, "jumps_conditional": 5, "returns": 1}. Resolved callees (sample): 0x271a71 (FUN_01051a71). Direct callers (sample): 0xbeb55 (FUN_00e9eadb), 0xbeec6 (FUN_00e9ee9b). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xbddac; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 27 instructions)
```asm
00e9ddac push esi
00e9ddad mov esi ecx
00e9ddaf mov eax dword ptr [esi + 0x93c]
00e9ddb5 test eax eax
00e9ddb7 je 0xe9ddd1
00e9ddb9 cmp byte ptr [eax + 0x16d5] 0
00e9ddc0 je 0xe9ddd1
00e9ddc2 mov ecx dword ptr [esi + 0x938]
00e9ddc8 test ecx ecx
00e9ddca je 0xe9ddd1
00e9ddcc call 0x1051a71
00e9ddd1 mov ecx dword ptr [esi + 0x938]
00e9ddd7 test ecx ecx
00e9ddd9 je 0xe9dde3
00e9dddb mov eax dword ptr [ecx]
00e9dddd call dword ptr [eax + 0x8c]
00e9dde3 and dword ptr [esi + 0x938] 0
00e9ddea mov ecx dword ptr [esi + 0x934]
00e9ddf0 test ecx ecx
00e9ddf2 je 0xe9ddfa
00e9ddf4 mov eax dword ptr [ecx]
00e9ddf6 push 1
00e9ddf8 call dword ptr [eax]
00e9ddfa and dword ptr [esi + 0x934] 0
00e9de01 mov byte ptr [esi + 0x930] 0
00e9de08 pop esi
00e9de09 ret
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
