# FUN_00e1fc3f (0x3fc3f)

- Ticket: T-333
- RVA: `0x3fc3f` / VA: `0xe1fc3f`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 75 bytes, decoded 75 bytes, 29 instructions
- Body SHA256: `49896a6e64a35610d8cd55886b014e0ab286db3d95f97f2e5f0517b171fbcf39`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-333-0x3fc3f.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x3fc3f.txt`

<!-- procedure-contracts: 0x3fc3f -->

## Observed static contract
- Direct callees observed: 0xb26e (FUN_00deb26e)
- Direct callers observed (2 total): 0x3fc35 (FUN_00e1fbf3), 0x3fd6c (FUN_00e1fc8a)
- Branch census: `{"calls_direct": 1, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:7, push:5, pop:5, imul:3, add:2, test:1, je:1, sub:1, cdq:1, idiv:1, call:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 3
- Image immediates referenced: 0xe1fc67, 0xdeb26e

## Supported behavioral claims
This body a 29-instruction body over 75 retained bytes with 2 observed direct callers. Mnemonic profile: mov:7, push:5, pop:5, imul:3, add:2, test:1, je:1, sub:1. Branch census: {"calls_direct": 1, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0xb26e (FUN_00deb26e). Direct callers (sample): 0x3fc35 (FUN_00e1fbf3), 0x3fd6c (FUN_00e1fc8a). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x3fc3f; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 29 instructions)
```asm
00e1fc3f push ebp
00e1fc40 mov ebp esp
00e1fc42 mov ecx dword ptr [0x185fed4]
00e1fc48 test ecx ecx
00e1fc4a je 0xe1fc67
00e1fc4c mov eax dword ptr [0x185fedc]
00e1fc51 push esi
00e1fc52 sub eax ecx
00e1fc54 push 0xc
00e1fc56 cdq
00e1fc57 pop esi
00e1fc58 idiv esi
00e1fc5a imul eax eax 0xc
00e1fc5d push eax
00e1fc5e push ecx
00e1fc5f call 0xdeb26e
00e1fc64 pop ecx
00e1fc65 pop ecx
00e1fc66 pop esi
00e1fc67 imul eax dword ptr [ebp + 0xc] 0xc
00e1fc6b mov ecx dword ptr [ebp + 8]
00e1fc6e mov dword ptr [0x185fed4] ecx
00e1fc74 add eax ecx
00e1fc76 mov dword ptr [0x185fed8] eax
00e1fc7b imul eax dword ptr [ebp + 0x10] 0xc
00e1fc7f add eax ecx
00e1fc81 mov dword ptr [0x185fedc] eax
00e1fc86 pop ebp
00e1fc87 ret 0xc
```

## Acceptance
The per-RVA result in [acceptance-t333.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t333.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-333` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
