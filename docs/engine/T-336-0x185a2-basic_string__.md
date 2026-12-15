# basic_string<> (0x185a2)

- Ticket: T-336
- RVA: `0x185a2` / VA: `0xdf85a2`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 51 bytes, decoded 51 bytes, 22 instructions
- Body SHA256: `4748739b2db256a67a2c7cfcc640d9075f924a0fa9033080a99d559315099182`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-336-0x185a2.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x185a2.txt`

<!-- procedure-contracts: 0x185a2 -->

## Observed static contract
- Direct callees observed: none
- Direct callers observed (8 total): 0x17be9 (FUN_00df7bde), 0x188dc (FUN_00df8849), 0x1890c (FUN_00df8849), 0x189f1 (FUN_00df89d9), 0x398de (FUN_00e198b4), 0x68987 (FUN_00e4897c), 0x68993 (FUN_00e4897c), 0x11e4d3 (FUN_00efe479)
- Branch census: `{"returns": 1}`
- Mnemonic profile: mov:8, push:4, pop:4, and:3, rep movsd:1, xor:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: none

## Supported behavioral claims
This body a 22-instruction body over 51 retained bytes with 8 observed direct callers. Mnemonic profile: mov:8, push:4, pop:4, and:3, rep movsd:1, xor:1, ret:1. Branch census: {"returns": 1}. Resolved callees (sample): none. Direct callers (sample): 0x17be9 (FUN_00df7bde), 0x188dc (FUN_00df8849), 0x1890c (FUN_00df8849), 0x189f1 (FUN_00df89d9), 0x398de (FUN_00e198b4), 0x68987 (FUN_00e4897c). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x185a2; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 22 instructions)
```asm
00df85a2 push ebp
00df85a3 mov ebp esp
00df85a5 mov eax dword ptr [ebp + 8]
00df85a8 mov edx ecx
00df85aa push esi
00df85ab push edi
00df85ac push 6
00df85ae and dword ptr [edx + 0x10] 0
00df85b2 mov esi eax
00df85b4 and dword ptr [edx + 0x14] 0
00df85b8 mov edi edx
00df85ba pop ecx
00df85bb rep movsd dword ptr es:[edi] dword ptr [esi]
00df85bd and dword ptr [eax + 0x10] 0
00df85c1 xor ecx ecx
00df85c3 mov dword ptr [eax + 0x14] 7
00df85ca pop edi
00df85cb mov word ptr [eax] cx
00df85ce mov eax edx
00df85d0 pop esi
00df85d1 pop ebp
00df85d2 ret 4
```

## Acceptance
The per-RVA result in [acceptance-t336.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t336.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-336` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
