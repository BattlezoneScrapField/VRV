# BuildObject (0xd9d23)

- Ticket: T-605
- RVA: `0xd9d23` / VA: `0xeb9d23`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 554 bytes, decoded 554 bytes, 144 instructions
- Body SHA256: `1f61a4257b0f682a4923daa5af56736f1c4de0c9767d354d7ab24f0f341c75ab`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-605-0xd9d23.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd9d23.txt`

<!-- procedure-contracts: 0xd9d23 -->

## Observed static contract
- Direct callees observed: 0xa0d22 (FUN_00e80d22), 0x15cc6c (FUN_00f3cc6c), 0xcc8f (FUN_00decc8f), 0x271b54 (FUN_01051b54), 0x21e843 (FUN_00ffe843), 0xa3170 (FUN_00e83170), 0x271b54 (FUN_01051b54), 0xa30ea (FUN_00e830ea)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 10, "jumps_conditional": 13, "jumps_direct": 5, "returns": 1}`
- Mnemonic profile: movss:28, mov:23, push:13, call:10, lea:9, pop:9, and:7, xor:5, je:5, comiss:5, jbe:5, jmp:5
- SSE/FPU mnemonics: comiss, movss, subss
- Stack memory operands: 46
- Image immediates referenced: 0x123c034, 0xe80d22, 0xeb9f3a, 0xf3cc6c, 0xeb9f3a, 0xeb9ea5, 0xdecc8f, 0x11fd250

## Supported behavioral claims
A 144-instruction body over 554 retained bytes with 0 observed direct callers. Mnemonic profile: movss:28, mov:23, push:13, call:10, lea:9, pop:9, and:7, xor:5, je:5, comiss:5, jbe:5, jmp:5. Branch census: {"calls_direct": 10, "jumps_conditional": 13, "jumps_direct": 5, "returns": 1}. Resolved callees (sample): 0xa0d22 (FUN_00e80d22), 0x15cc6c (FUN_00f3cc6c), 0xcc8f (FUN_00decc8f), 0x271b54 (FUN_01051b54), 0x21e843 (FUN_00ffe843), 0xa3170 (FUN_00e83170). Direct callers (sample): none observed. SSE/FPU mnemonics: comiss, movss, subss. These are static observations from the retained linear decode of 0xd9d23; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 144 instructions)
```asm
00eb9d23 push ebp
00eb9d24 mov ebp esp
00eb9d26 and esp 0xfffffff0
00eb9d29 sub esp 0x78
00eb9d2c mov eax dword ptr [0x123c034]
00eb9d31 xor eax esp
00eb9d33 mov dword ptr [esp + 0x74] eax
00eb9d37 mov eax dword ptr [ebp + 0xc]
00eb9d3a mov ecx dword ptr [ebp + 0x10]
00eb9d3d push esi
00eb9d3e push edi
00eb9d3f mov edi dword ptr [ebp + 8]
00eb9d42 mov dword ptr [esp + 0x2c] edi
00eb9d46 mov dword ptr [esp + 0x28] eax
00eb9d4a call 0xe80d22
00eb9d4f mov esi eax
00eb9d51 mov dword ptr [esp + 0x14] esi
00eb9d55 test esi esi
00eb9d57 je 0xeb9f3a
00eb9d5d mov ecx edi
00eb9d5f call 0xf3cc6c
00eb9d64 mov edi eax
00eb9d66 test edi edi
00eb9d68 je 0xeb9f3a
00eb9d6e mov eax dword ptr [esp + 0x14]
00eb9d72 mov esi dword ptr [esi + 0xc]
00eb9d75 cmp dword ptr [eax + 8] 1
00eb9d79 jle 0xeb9ea5
00eb9d7f movss xmm0 dword ptr [esi + 8]
00eb9d84 lea edx [esp + 0x14]
00eb9d88 subss xmm0 dword ptr [esi]
00eb9d8c lea ecx [esp + 8]
```

## Acceptance
The per-RVA result in [acceptance-t605.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t605.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-605` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
