# PreloadODF (0xd5cf5)

- Ticket: T-605
- RVA: `0xd5cf5` / VA: `0xeb5cf5`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 15 bytes, decoded 15 bytes, 8 instructions
- Body SHA256: `1028c9a094c3ca70cd775e8d9dca1d2eda1024dd94a6bd590ccf65d2036c83a3`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xd5cf5.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd5cf5.txt`

<!-- procedure-contracts: 0xd5cf5 -->

## Observed static contract
- Direct callees observed: 0x15cc6c (FUN_00f3cc6c)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 1, "returns": 1}`
- Mnemonic profile: push:2, mov:2, pop:2, call:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xf3cc6c

## Supported behavioral claims
A 8-instruction body over 15 retained bytes with 0 observed direct callers. Mnemonic profile: push:2, mov:2, pop:2, call:1, ret:1. Branch census: {"calls_direct": 1, "returns": 1}. Resolved callees (sample): 0x15cc6c (FUN_00f3cc6c). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0xd5cf5; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 8 instructions)
```asm
00eb5cf5 push ebp
00eb5cf6 mov ebp esp
00eb5cf8 push ecx
00eb5cf9 mov ecx dword ptr [ebp + 8]
00eb5cfc call 0xf3cc6c
00eb5d01 pop ecx
00eb5d02 pop ebp
00eb5d03 ret
```

## Acceptance
The per-RVA result in [acceptance-t605.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t605.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-605` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
