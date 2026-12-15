# Dropoff (0xd27bb)

- Ticket: T-338
- RVA: `0xd27bb` / VA: `0xeb27bb`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 94 bytes, decoded 94 bytes, 30 instructions
- Body SHA256: `b7c7c7999b42da6736e9137bef6b7fbba31394ec5a34d2b4a61f8bef0d5b295c`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-338-0xd27bb.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0xd27bb.txt`

<!-- procedure-contracts: 0xd27bb -->

## Observed static contract
- Direct callees observed: 0xb37d (FUN_00deb37d), 0xa31e8 (FUN_00e831e8), 0x1553de (FUN_00f353de)
- Direct callers observed (0 total): none observed
- Branch census: `{"calls_direct": 3, "jumps_conditional": 1, "returns": 1}`
- Mnemonic profile: mov:11, and:4, push:3, call:3, movss:2, pop:2, sub:1, test:1, je:1, lea:1, ret:1
- SSE/FPU mnemonics: movss
- Stack memory operands: 10
- Image immediates referenced: 0xdeb37d, 0xeb2814, 0xe831e8, 0xf353de

## Supported behavioral claims
This body a 30-instruction body over 94 retained bytes with 0 observed direct callers. Mnemonic profile: mov:11, and:4, push:3, call:3, movss:2, pop:2, sub:1, test:1. Branch census: {"calls_direct": 3, "jumps_conditional": 1, "returns": 1}. Resolved callees (sample): 0xb37d (FUN_00deb37d), 0xa31e8 (FUN_00e831e8), 0x1553de (FUN_00f353de). Direct callers (sample): none observed. SSE/FPU mnemonics: movss. These are static observations from the retained linear decode of 0xd27bb; no runtime behavior is claimed.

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
00eb27bb push ebp
00eb27bc mov ebp esp
00eb27be and esp 0xfffffff8
00eb27c1 mov ecx dword ptr [ebp + 8]
00eb27c4 sub esp 0x1c
00eb27c7 push esi
00eb27c8 call 0xdeb37d
00eb27cd mov esi eax
00eb27cf test esi esi
00eb27d1 je 0xeb2814
00eb27d3 mov eax dword ptr [ebp + 0xc]
00eb27d6 mov ecx dword ptr [ebp + 0x10]
00eb27d9 and dword ptr [esp + 0x18] 0
00eb27de and dword ptr [esp + 0x10] 0
00eb27e3 movss xmm2 dword ptr [eax + 8]
00eb27e8 movss xmm1 dword ptr [eax]
00eb27ec mov dword ptr [esp + 8] ecx
00eb27f0 mov ecx esi
00eb27f2 mov dword ptr [esp + 0xc] 0xa
00eb27fa call 0xe831e8
00eb27ff and dword ptr [esp + 0x1c] 0
00eb2804 mov ecx esi
00eb2806 mov dword ptr [esp + 0x14] eax
00eb280a lea eax [esp + 8]
00eb280e push eax
00eb280f call 0xf353de
00eb2814 pop esi
00eb2815 mov esp ebp
00eb2817 pop ebp
00eb2818 ret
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
