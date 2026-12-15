# FUN_00e0fa8f (0x2fa8f)

- Ticket: T-330
- RVA: `0x2fa8f` / VA: `0xe0fa8f`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 93 bytes, decoded 93 bytes, 39 instructions
- Body SHA256: `ce84391deb041759e0d56fd1acf1f421d68514de11ebc13ef782e7d254b75d74`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-330-0x2fa8f.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x2fa8f.txt`

<!-- procedure-contracts: 0x2fa8f -->

## Observed static contract
- Direct callees observed: 0xb9d9 (FUN_00deb9d9), 0x2faec (FUN_00e0faec)
- Direct callers observed (6 total): 0x1f1e3b (FUN_00fd1cc4), 0x1f1e80 (FUN_00fd1cc4), 0x1f219c (FUN_00fd1fec), 0x1f21e1 (FUN_00fd1fec), 0x1f2fc3 (FUN_00fd2e7f), 0x1f30ac (FUN_00fd2e7f)
- Branch census: `{"calls_direct": 2, "calls_indirect": 1, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:15, push:11, pop:4, call:3, sub:1, cmp:1, jae:1, inc:1, add:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0xdeb9d9, 0xe0fac5, 0x1185d8c, 0x1133360, 0xe0faec

## Supported behavioral claims
This body a 39-instruction body over 93 retained bytes with 6 observed direct callers. Mnemonic profile: mov:15, push:11, pop:4, call:3, sub:1, cmp:1, jae:1, inc:1. Branch census: {"calls_direct": 2, "calls_indirect": 1, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0xb9d9 (FUN_00deb9d9), 0x2faec (FUN_00e0faec). Direct callers (sample): 0x1f1e3b (FUN_00fd1cc4), 0x1f1e80 (FUN_00fd1cc4), 0x1f219c (FUN_00fd1fec), 0x1f21e1 (FUN_00fd1fec), 0x1f2fc3 (FUN_00fd2e7f), 0x1f30ac (FUN_00fd2e7f). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x2fa8f; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 39 instructions)
```asm
00e0fa8f push ebp
00e0fa90 mov ebp esp
00e0fa92 push ebx
00e0fa93 push esi
00e0fa94 mov esi ecx
00e0fa96 push edi
00e0fa97 push dword ptr [ebp + 0xc]
00e0fa9a mov eax dword ptr [esi + 4]
00e0fa9d mov edi dword ptr [eax]
00e0fa9f mov ebx dword ptr [edi + 4]
00e0faa2 push ebx
00e0faa3 push edi
00e0faa4 call 0xdeb9d9
00e0faa9 mov edx eax
00e0faab mov ecx 0xffffffe
00e0fab0 mov eax dword ptr [esi + 8]
00e0fab3 sub ecx eax
00e0fab5 cmp ecx 1
00e0fab8 jae 0xe0fac5
00e0faba push 0x1185d8c
00e0fabf call dword ptr [0x1133360]
00e0fac5 inc eax
00e0fac6 mov ecx esi
00e0fac8 mov dword ptr [esi + 8] eax
00e0facb mov dword ptr [edi + 4] edx
00e0face mov dword ptr [ebx] edx
00e0fad0 mov eax dword ptr [esi + 4]
00e0fad3 mov eax dword ptr [eax]
00e0fad5 push eax
00e0fad6 add eax 8
00e0fad9 push eax
00e0fada push dword ptr [ebp + 8]
```

## Acceptance
The per-RVA result in [acceptance-t330.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t330.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-330` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
