# Goto (0xd2b85)

- Ticket: T-604
- RVA: `0xd2b85` / VA: `0xeb2b85`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 94 bytes, decoded 94 bytes, 30 instructions
- Body SHA256: `fb8e8f08d3a899121a021975bfb3bb59e264619955aab96910f7fdc388266e97`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-604-0xd2b85.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd2b85.txt`

<!-- procedure-contracts: 0xd2b85 -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d), 0xa31e8 (FUN_00e831e8), 0x1553de (FUN_00f353de)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:11, and:4, push:3, call:3, movss:2, pop:2, sub:1, test:1, je:1, lea:1, ret:1
- SSE/FPU mnemonics: movss
- Stack memory operands: 10
- Image immediates referenced: 0xdeb37d, 0xeb2bde, 0xe831e8, 0xf353de

## Supported behavioral claims
A 30-instruction body over 94 retained bytes with 0 observed direct callers. Mnemonic profile: mov:11, and:4, push:3, call:3, movss:2, pop:2, sub:1, test:1, je:1, lea:1, ret:1. Branch census: {"calls_direct": 3, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0xb37d (FUN_00deb37d), 0xa31e8 (FUN_00e831e8), 0x1553de (FUN_00f353de). Direct callers (sample): none observed. SSE/FPU mnemonics: movss. These are static observations from the retained linear decode of 0xd2b85; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 30 instructions)
```asm
00eb2b85 push ebp
00eb2b86 mov ebp esp
00eb2b88 and esp 0xfffffff8
00eb2b8b mov ecx dword ptr [ebp + 8]
00eb2b8e sub esp 0x1c
00eb2b91 push esi
00eb2b92 call 0xdeb37d
00eb2b97 mov esi eax
00eb2b99 test esi esi
00eb2b9b je 0xeb2bde
00eb2b9d mov eax dword ptr [ebp + 0xc]
00eb2ba0 mov ecx dword ptr [ebp + 0x10]
00eb2ba3 and dword ptr [esp + 0x18] 0
00eb2ba8 and dword ptr [esp + 0x10] 0
00eb2bad movss xmm2 dword ptr [eax + 8]
00eb2bb2 movss xmm1 dword ptr [eax]
00eb2bb6 mov dword ptr [esp + 8] ecx
00eb2bba mov ecx esi
00eb2bbc mov dword ptr [esp + 0xc] 3
00eb2bc4 call 0xe831e8
00eb2bc9 and dword ptr [esp + 0x1c] 0
00eb2bce mov ecx esi
00eb2bd0 mov dword ptr [esp + 0x14] eax
00eb2bd4 lea eax [esp + 8]
00eb2bd8 push eax
00eb2bd9 call 0xf353de
00eb2bde pop esi
00eb2bdf mov esp ebp
00eb2be1 pop ebp
00eb2be2 ret
```

## Acceptance
The per-RVA result in [acceptance-t604.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t604.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-604` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
