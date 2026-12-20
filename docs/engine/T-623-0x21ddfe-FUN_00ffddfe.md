# FUN_00ffddfe (0x21ddfe)

- Ticket: T-623
- RVA: `0x21ddfe` / VA: `0xffddfe`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 64 bytes, decoded 64 bytes, 19 instructions
- Body SHA256: `581c230623644b7841cf86c40620ed1aa4bb54255e49f6efd2b8794632e5b260`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-623-0x21ddfe.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x21ddfe.txt`

<!-- procedure-contracts: 0x21ddfe -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (1 total): 0x21e06f (FUN_00ffdfa2)
- Branch census: `{"calls_indirect": 4, "returns": 1}`
- Mnemonic profile: push:11, call:4, mov:1, add:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 4
- Image immediates referenced: 0x1133ccc, 0x11be474, 0x1133d04, 0x1133d00, 0x11be46c, 0x1133ce8

## Supported behavioral claims
A 19-instruction body over 64 retained bytes with 1 observed direct caller. Mnemonic profile: push:11, call:4, mov:1, add:1, pop:1, ret:1. Branch census: {"calls_indirect": 4, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x21e06f (FUN_00ffdfa2). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x21ddfe; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 19 instructions)
```asm
00ffddfe push ebp
00ffddff mov ebp esp
00ffde01 push 0
00ffde03 push 0
00ffde05 push dword ptr [ebp + 8]
00ffde08 call dword ptr [0x1133ccc]
00ffde0e push 0
00ffde10 push 0x11be474
00ffde15 push dword ptr [ebp + 8]
00ffde18 call dword ptr [0x1133d04]
00ffde1e push -1
00ffde20 push dword ptr [ebp + 8]
00ffde23 call dword ptr [0x1133d00]
00ffde29 push 0x11be46c
00ffde2e push dword ptr [ebp + 8]
00ffde31 call dword ptr [0x1133ce8]
00ffde37 add esp 0x28
00ffde3a pop ebp
00ffde3b ret 4
```

## Acceptance
The per-RVA result in [acceptance-t623.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t623.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-623` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
