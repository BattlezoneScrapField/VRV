# FUN_00e47fce (0x67fce)

- Ticket: T-332
- RVA: `0x67fce` / VA: `0xe47fce`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 68 bytes, decoded 68 bytes, 29 instructions
- Body SHA256: `914a9ca9a0b192d75c6acbfeed8b43b2ea41ed9317e9ada1f9891054d2995e2e`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-332-0x67fce.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x67fce.txt`

<!-- procedure-contracts: 0x67fce -->

## Observed static contract
- Direct callees observed: 0x19267 (FUN_00df9267), 0x68170 (FUN_00e48170)
- Direct callers observed (1 total): 0x681d0 (FUN_00e4817b)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}`
- Mnemonic profile: mov:11, push:4, pop:3, xor:2, call:2, test:1, jne:1, jmp:1, cmp:1, ja:1, lea:1, ret:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xe47fea, 0xe48007, 0xe4800d, 0xdf9267, 0xe48170

## Supported behavioral claims
This body a 29-instruction body over 68 retained bytes with 1 observed direct callers. Mnemonic profile: mov:11, push:4, pop:3, xor:2, call:2, test:1, jne:1, jmp:1. Branch census: {"calls_direct": 2, "jumps_conditional": 2, "jumps_direct": 1, "returns": 1}. Resolved callees (sample): 0x19267 (FUN_00df9267), 0x68170 (FUN_00e48170). Direct callers (sample): 0x681d0 (FUN_00e4817b). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x67fce; no runtime behavior is claimed.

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
00e47fce push ebp
00e47fcf mov ebp esp
00e47fd1 push esi
00e47fd2 mov esi ecx
00e47fd4 xor eax eax
00e47fd6 push edi
00e47fd7 mov edi dword ptr [ebp + 8]
00e47fda mov dword ptr [esi] eax
00e47fdc mov dword ptr [esi + 4] eax
00e47fdf mov dword ptr [esi + 8] eax
00e47fe2 test edi edi
00e47fe4 jne 0xe47fea
00e47fe6 xor al al
00e47fe8 jmp 0xe48007
00e47fea cmp edi 0x3fffffff
00e47ff0 ja 0xe4800d
00e47ff2 push edi
00e47ff3 call 0xdf9267
00e47ff8 mov dword ptr [esi] eax
00e47ffa mov dword ptr [esi + 4] eax
00e47ffd mov eax dword ptr [esi]
00e47fff lea eax [eax + edi*4]
00e48002 mov dword ptr [esi + 8] eax
00e48005 mov al 1
00e48007 pop edi
00e48008 pop esi
00e48009 pop ebp
00e4800a ret 4
00e4800d call 0xe48170
```

## Acceptance
The per-RVA result in [acceptance-t332.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t332.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-332` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
