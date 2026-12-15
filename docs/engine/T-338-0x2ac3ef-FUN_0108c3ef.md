# FUN_0108c3ef (0x2ac3ef)

- Ticket: T-338
- RVA: `0x2ac3ef` / VA: `0x108c3ef`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 94 bytes, decoded 94 bytes, 38 instructions
- Body SHA256: `8b07cbe204f020ae6899da0c1797eec5abce50c3ec9f625d7472edc3fb721fd5`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0x2ac3ef.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2ac3ef.txt`

<!-- procedure-contracts: 0x2ac3ef -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (1 total): 0x2ac2cf (FUN_0108c28c)
- Branch census: `{"calls_indirect": 3, "returns": 1}`
- Mnemonic profile: push:20, mov:6, lea:3, call:3, pop:3, and:1, leave:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 6
- Image immediates referenced: 0x11336d4

## Supported behavioral claims
This body a 38-instruction body over 94 retained bytes with 1 observed direct callers. Mnemonic profile: push:20, mov:6, lea:3, call:3, pop:3, and:1, leave:1, ret:1. Branch census: {"calls_indirect": 3, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x2ac2cf (FUN_0108c28c). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x2ac3ef; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 38 instructions)
```asm
0108c3ef push ebp
0108c3f0 mov ebp esp
0108c3f2 push ecx
0108c3f3 push ebx
0108c3f4 push esi
0108c3f5 mov esi dword ptr [0x11336d4]
0108c3fb lea eax [ebp - 4]
0108c3fe push edi
0108c3ff push 4
0108c401 push eax
0108c402 mov edi ecx
0108c404 mov dword ptr [ebp - 4] 0x40000
0108c40b push 0x1002
0108c410 mov ebx 0xffff
0108c415 push ebx
0108c416 push dword ptr [edi + 0x24]
0108c419 call esi
0108c41b and dword ptr [ebp - 4] 0
0108c41f lea eax [ebp - 4]
0108c422 push 4
0108c424 push eax
0108c425 push 0x80
0108c42a push ebx
0108c42b push dword ptr [edi + 0x24]
0108c42e call esi
0108c430 push 4
0108c432 lea eax [ebp - 4]
0108c435 mov dword ptr [ebp - 4] 0x4000
0108c43c push eax
0108c43d push 0x1001
0108c442 push ebx
0108c443 push dword ptr [edi + 0x24]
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
