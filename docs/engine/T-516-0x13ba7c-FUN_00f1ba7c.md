# FUN_00f1ba7c (0x13ba7c)

- Ticket: T-516
- RVA: `0x13ba7c` / VA: `0xf1ba7c`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 58 bytes, decoded 58 bytes, 20 instructions
- Body SHA256: `b0fcac818110ee4075619b59047fada1f80a5c580e8905bd5d40154e55cbb196`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-516-0x13ba7c.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x13ba7c.txt`

<!-- procedure-contracts: 0x13ba7c -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (7 total): 0x1390b5 (FUN_00f18ed7), 0x1390e7 (FUN_00f18ed7), 0x13912a (FUN_00f18ed7), 0x13a868 (FUN_00f1a75f), 0x13b1e8 (FUN_00f1b1cb), 0x13b4b9 (FUN_00f1b360), 0x13b52c (FUN_00f1b360)
- Branch census: `{"jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:5, xor:5, cmp:2, ja:2, push:1, imul:1, add:1, jmp:1, pop:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0xf1bab0, 0xf1bab0, 0x1179760, 0xf1bab2

## Supported behavioral claims
A 20-instruction body over 58 retained bytes with 7 observed direct callers. Mnemonic profile: mov:5, xor:5, cmp:2, ja:2, push:1, imul:1, add:1, jmp:1, pop:1, ret:1. Branch census: {"jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x1390b5 (FUN_00f18ed7), 0x1390e7 (FUN_00f18ed7), 0x13912a (FUN_00f18ed7), 0x13a868 (FUN_00f1a75f), 0x13b1e8 (FUN_00f1b1cb), 0x13b4b9 (FUN_00f1b360). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x13ba7c; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 20 instructions)
```asm
00f1ba7c push ebp
00f1ba7d mov ebp esp
00f1ba7f mov eax dword ptr [ebp + 8]
00f1ba82 mov edx ecx
00f1ba84 cmp eax 9
00f1ba87 ja 0xf1bab0
00f1ba89 cmp dword ptr [ebp + 0xc] 9
00f1ba8d ja 0xf1bab0
00f1ba8f imul ecx eax 0xa
00f1ba92 mov eax dword ptr [edx + 0x45c4]
00f1ba98 xor eax edx
00f1ba9a xor eax 0xb9a2b806
00f1ba9f add ecx dword ptr [ebp + 0xc]
00f1baa2 mov eax dword ptr [eax + ecx*4]
00f1baa5 xor eax dword ptr [ecx*4 + 0x1179760]
00f1baac xor eax edx
00f1baae jmp 0xf1bab2
00f1bab0 xor eax eax
00f1bab2 pop ebp
00f1bab3 ret 8
```

## Acceptance
The per-RVA result in [acceptance-t516.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t516.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-516` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
