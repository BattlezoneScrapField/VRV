# FUN_00f92ddf (0x1b2ddf)

- Ticket: T-613
- RVA: `0x1b2ddf` / VA: `0xf92ddf`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 557 bytes, decoded 557 bytes, 172 instructions
- Body SHA256: `8fd119e5d3ec3b0b5de1b393cdb00de49166686189b4b9f4fde33e282c7029ad`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-613-0x1b2ddf.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x1b2ddf.txt`

<!-- procedure-contracts: 0x1b2ddf -->

## Observed static contract
- Direct callees observed: 0x1759fd (FUN_00f559fd), 0x17fb64 (FUN_00f5fb64), 0x177df1 (FUN_00f57df1), 0x179dd4 (FUN_00f59dd4), 0x14aed5 (FUN_00f2aed5), 0x1759fd (FUN_00f559fd), 0x17fb64 (FUN_00f5fb64), 0x177df1 (FUN_00f57df1)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 10, "jumps_conditional": 31, "jumps_direct": 10, "returns": 1}`
- Mnemonic profile: mov:32, cmp:23, jne:12, movss:12, jmp:10, call:10, je:9, xor:8, test:7, add:6, push:5, pop:5
- SSE/FPU mnemonics: comiss, movss, subss
- Stack memory operands: 31
- Image immediates referenced: 0x123d730, 0xf92fea, 0xf92e32, 0xf92e34, 0xf92e47, 0xf92fea, 0xf92f41, 0xf92f1c

## Supported behavioral claims
A 172-instruction body over 557 retained bytes with 0 observed direct callers. Mnemonic profile: mov:32, cmp:23, jne:12, movss:12, jmp:10, call:10, je:9, xor:8, test:7, add:6, push:5, pop:5. Branch census: {"calls_direct": 10, "jumps_conditional": 31, "jumps_direct": 10, "returns": 1}. Resolved callees (sample): 0x1759fd (FUN_00f559fd), 0x17fb64 (FUN_00f5fb64), 0x177df1 (FUN_00f57df1), 0x179dd4 (FUN_00f59dd4), 0x14aed5 (FUN_00f2aed5), 0x1759fd (FUN_00f559fd). Direct callers (sample): none observed. SSE/FPU mnemonics: comiss, movss, subss. These are static observations from the retained linear decode of 0x1b2ddf; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 172 instructions)
```asm
00f92ddf push ebp
00f92de0 mov ebp esp
00f92de2 and esp 0xfffffff8
00f92de5 sub esp 0x1c
00f92de8 and dword ptr [esp + 4] 0
00f92ded xor edx edx
00f92def push ebx
00f92df0 push esi
00f92df1 push edi
00f92df2 mov edi dword ptr [0x123d730]
00f92df8 imul esi edi 0x3000
00f92dfe shl edi 6
00f92e01 mov dword ptr [esp + 0x14] edx
00f92e05 add esi 0x1290edc
00f92e0b add edi 0x1299ed0
00f92e11 mov dword ptr [esp + 0x18] esi
00f92e15 mov ecx dword ptr [edi]
00f92e17 test ecx ecx
00f92e19 je 0xf92fea
00f92e1f and dword ptr [esp + 0x24] 0
00f92e24 cmp edx 0xf
00f92e27 ja 0xf92e32
00f92e29 mov eax dword ptr [edx*4 + 0x126d940]
00f92e30 jmp 0xf92e34
00f92e32 xor eax eax
00f92e34 test eax eax
00f92e36 je 0xf92e47
00f92e38 mov ebx dword ptr [eax]
00f92e3a mov dword ptr [esp + 0x10] ebx
00f92e3e cmp ebx dword ptr [eax + 4]
00f92e41 jge 0xf92fea
00f92e47 and dword ptr [esp + 0x20] 0
```

## Acceptance
The per-RVA result in [acceptance-t613.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t613.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-613` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
