# FUN_00eebb3f (0x10bb3f)

- Ticket: T-329
- RVA: `0x10bb3f` / VA: `0xeebb3f`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 99 bytes, decoded 99 bytes, 36 instructions
- Body SHA256: `99c1c9af84b6f0db1c4671da0279d3cc08434868527f3cbdb22ca181117ce2a4`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-329-0x10bb3f.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x10bb3f.txt`

<!-- procedure-contracts: 0x10bb3f -->

## Observed static contract
- Direct callees observed: 0x72e5d (FUN_00e52e5d), 0x7458d (memset), 0x111b58 (FUN_00ef1b58), 0x1112b4 (FUN_00ef12b4)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 4, "calls_indirect": 1, "jumps_conditional": 3, "returns": 1}`
- Mnemonic profile: mov:9, push:8, call:5, pop:5, je:3, cmp:2, test:1, and:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xeebb9e, 0xeebb9e, 0xeebb9e, 0xe52e5d, 0xe5458d, 0xef1b58, 0xef12b4

## Supported behavioral claims
This body a 36-instruction body over 99 retained bytes with 0 observed direct callers. Mnemonic profile: mov:9, push:8, call:5, pop:5, je:3, cmp:2, test:1, and:1. Branch census: {"calls_direct": 4, "calls_indirect": 1, "jumps_conditional": 3, "returns": 1}. Resolved callees (sample): 0x72e5d (FUN_00e52e5d), 0x7458d (memset), 0x111b58 (FUN_00ef1b58), 0x1112b4 (FUN_00ef12b4). Direct callers (sample): none observed. SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x10bb3f; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 36 instructions)
```asm
00eebb3f push ebp
00eebb40 mov ebp esp
00eebb42 push ecx
00eebb43 cmp byte ptr [0x126b3ff] 0
00eebb4a push esi
00eebb4b push edi
00eebb4c je 0xeebb9e
00eebb4e mov eax dword ptr [0x126c0b8]
00eebb53 test eax eax
00eebb55 je 0xeebb9e
00eebb57 cmp eax dword ptr [0x126d8c8]
00eebb5d je 0xeebb9e
00eebb5f mov edi 0xb0
00eebb64 push edi
00eebb65 call 0xe52e5d
00eebb6a pop ecx
00eebb6b push edi
00eebb6c mov esi eax
00eebb6e push 0
00eebb70 push esi
00eebb71 mov dword ptr [ebp - 4] esi
00eebb74 call 0xe5458d
00eebb79 pop ecx
00eebb7a pop ecx
00eebb7b mov ecx esi
00eebb7d call 0xef1b58
00eebb82 mov ecx eax
00eebb84 call 0xef12b4
00eebb89 mov ecx dword ptr [0x126c0b8]
00eebb8f mov eax dword ptr [ecx]
00eebb91 call dword ptr [eax + 0x8c]
00eebb97 and dword ptr [0x126c0b8] 0
```

## Acceptance
The per-RVA result in [acceptance-t329.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t329.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-329` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
