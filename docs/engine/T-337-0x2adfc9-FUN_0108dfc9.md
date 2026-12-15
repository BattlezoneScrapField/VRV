# FUN_0108dfc9 (0x2adfc9)

- Ticket: T-337
- RVA: `0x2adfc9` / VA: `0x108dfc9`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 87 bytes, decoded 87 bytes, 34 instructions
- Body SHA256: `b5ac18ba3a32886cfd32d58c75f2ea3a2259f0815b4b4151f7b1ed091021d21d`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-337-0x2adfc9.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2adfc9.txt`

<!-- procedure-contracts: 0x2adfc9 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (3 total): 0x2ada1f (FUN_0108d9ff), 0x2ae044 (FUN_0108e020), 0x2af1f1 (FUN_0108eb68)
- Branch census: `{"jumps_conditional": 11, "returns": 1}`
- Mnemonic profile: cmp:12, je:8, jne:3, mov:2, push:2, pop:2, add:2, lea:1, cmovbe:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0x108dfec, 0x108dfec, 0x108dfec, 0x108dfec, 0x108dfef, 0x108dff9, 0x108dffc, 0x108e010

## Supported behavioral claims
This body a 34-instruction body over 87 retained bytes with 3 observed direct callers. Mnemonic profile: cmp:12, je:8, jne:3, mov:2, push:2, pop:2, add:2, lea:1. Branch census: {"jumps_conditional": 11, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x2ada1f (FUN_0108d9ff), 0x2ae044 (FUN_0108e020), 0x2af1f1 (FUN_0108eb68). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x2adfc9; no runtime behavior is claimed.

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
0108dfc9 mov edx dword ptr [esp + 4]
0108dfcd push 0x18
0108dfcf pop ecx
0108dfd0 mov eax dword ptr [edx + 0x1c]
0108dfd3 cmp eax 2
0108dfd6 je 0x108dfec
0108dfd8 cmp eax 4
0108dfdb je 0x108dfec
0108dfdd cmp eax 3
0108dfe0 je 0x108dfec
0108dfe2 cmp eax 6
0108dfe5 je 0x108dfec
0108dfe7 cmp eax 7
0108dfea jne 0x108dfef
0108dfec push 0x30
0108dfee pop ecx
0108dfef cmp eax 1
0108dff2 je 0x108dff9
0108dff4 cmp eax 4
0108dff7 jne 0x108dffc
0108dff9 add ecx 0x18
0108dffc cmp eax 1
0108dfff je 0x108e010
0108e001 cmp eax 4
0108e004 je 0x108e010
0108e006 cmp eax 3
0108e009 je 0x108e010
0108e00b cmp eax 7
0108e00e jne 0x108e013
0108e010 add ecx 0x20
0108e013 cmp dword ptr [edx + 0x14] 0
0108e017 lea eax [ecx + 0x50]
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
