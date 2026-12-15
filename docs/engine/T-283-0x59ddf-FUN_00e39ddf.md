# FUN_00e39ddf (0x59ddf)

- Ticket: T-283
- RVA: `0x59ddf` / VA: `0xe39ddf`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 80 bytes, decoded 80 bytes, 34 instructions
- Body SHA256: `3bf290cc0ae90470b84b0381a95d38ab9eb038a55d58eed846fc4579bf2d61ce`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-283-0x59ddf.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x59ddf.txt`

<!-- procedure-contracts: 0x59ddf -->

## Observed static contract
- Direct callees observed: 0x59ddf (FUN_00e39ddf), 0x59ddf (FUN_00e39ddf), 0x120ed (FUN_00df20ed), 0x72e8d (FUN_00e52e8d), 0x72e8d (FUN_00e52e8d)
- Direct callers observed (3 total): 0x59df2 (FUN_00e39ddf), 0x59e02 (FUN_00e39ddf), 0x31dd15 (FUN_010fdc8d)
- Branch census: `{"calls_direct": 5, "jumps_conditional": 3, "returns": 1}`
- Mnemonic profile: push:9, pop:7, mov:6, call:5, je:3, cmp:2, test:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xe39df7, 0xe39ddf, 0xe39e07, 0xe39ddf, 0xe39e1f, 0xdf20ed, 0xe52e8d, 0xe52e8d

## Supported behavioral claims
This body a 34-instruction body over 80 retained bytes with 3 observed direct callers. Mnemonic profile: push:9, pop:7, mov:6, call:5, je:3, cmp:2, test:1, ret:1. Branch census: {"calls_direct": 5, "jumps_conditional": 3, "returns": 1}. Resolved callees (sample): 0x59ddf (FUN_00e39ddf), 0x59ddf (FUN_00e39ddf), 0x120ed (FUN_00df20ed), 0x72e8d (FUN_00e52e8d), 0x72e8d (FUN_00e52e8d). Direct callers (sample): 0x59df2 (FUN_00e39ddf), 0x59e02 (FUN_00e39ddf), 0x31dd15 (FUN_010fdc8d). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x59ddf; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 34 instructions)
```asm
00e39ddf push ebp
00e39de0 mov ebp esp
00e39de2 push esi
00e39de3 mov esi dword ptr [ebp + 8]
00e39de6 push edi
00e39de7 mov edi ecx
00e39de9 cmp dword ptr [esi + 8] 0
00e39ded je 0xe39df7
00e39def push dword ptr [esi + 8]
00e39df2 call 0xe39ddf
00e39df7 cmp dword ptr [esi + 0xc] 0
00e39dfb je 0xe39e07
00e39dfd push dword ptr [esi + 0xc]
00e39e00 mov ecx edi
00e39e02 call 0xe39ddf
00e39e07 mov edi dword ptr [esi + 4]
00e39e0a test edi edi
00e39e0c je 0xe39e1f
00e39e0e mov ecx edi
00e39e10 call 0xdf20ed
00e39e15 push 0x1c
00e39e17 push edi
00e39e18 call 0xe52e8d
00e39e1d pop ecx
00e39e1e pop ecx
00e39e1f push 0x14
00e39e21 push esi
00e39e22 call 0xe52e8d
00e39e27 pop ecx
00e39e28 pop ecx
00e39e29 pop edi
00e39e2a pop esi
```

## Acceptance
The per-RVA result in [acceptance-t283.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t283.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-283` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
