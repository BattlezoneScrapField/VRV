# FUN_00e1be9c (0x3be9c)

- Ticket: T-331
- RVA: `0x3be9c` / VA: `0xe1be9c`
- Capture: `public-2.0.185-live.exe` (SHA256 `b3f07e6ca3d6a53f2dcdb2b2b2d9875d75cc3c30e25a36e921e78d23d06ee2c7`)
- Size: 94 bytes, decoded 94 bytes, 44 instructions
- Body SHA256: `072450ba31c4638ad381714d92362864eb7e6abeefbe1c91ae1f9e400787b6c6`

## Evidence
- Scout census: `evidence/deep/coverage/scout-T-331-0x3be9c.json`
- Retained disassembly: `evidence/deep/coverage/capture-disassembly-0x3be9c.txt`

<!-- procedure-contracts: 0x3be9c -->

## Observed static contract
- Direct callees observed: 0x72e9b (FUN_00e52e9b), 0x72ea4 (free)
- Direct callers observed (1 total): 0x22fc3c (FUN_0100f7b2)
- Branch census: `{"calls_direct": 2, "jumps_conditional": 4, "returns": 1}`
- Mnemonic profile: mov:10, push:7, pop:7, cmp:3, jbe:2, xor:2, call:2, add:1, and:1, mul:1, seto:1, neg:1
- SSE/FPU mnemonics: none
- Stack memory operands: 1
- Image immediates referenced: 0xe1bef4, 0xe52e9b, 0xe1bef0, 0xe1bee9, 0xe1bed9, 0xe52ea4

## Supported behavioral claims
This body a 44-instruction body over 94 retained bytes with 1 observed direct callers. Mnemonic profile: mov:10, push:7, pop:7, cmp:3, jbe:2, xor:2, call:2, add:1. Branch census: {"calls_direct": 2, "jumps_conditional": 4, "returns": 1}. Resolved callees (sample): 0x72e9b (FUN_00e52e9b), 0x72ea4 (free). Direct callers (sample): 0x22fc3c (FUN_0100f7b2). SSE/FPU mnemonics: none. These are static observations from the retained linear decode of 0x3be9c; no runtime behavior is claimed.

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

## Disassembly excerpt (first 32 of 44 instructions)
```asm
00e1be9c push ebp
00e1be9d mov ebp esp
00e1be9f push esi
00e1bea0 mov esi ecx
00e1bea2 push edi
00e1bea3 mov edi dword ptr [esi + 0xc]
00e1bea6 add edi dword ptr [ebp + 8]
00e1bea9 and edi dword ptr [esi + 0x10]
00e1beac cmp edi dword ptr [esi + 4]
00e1beaf jbe 0xe1bef4
00e1beb1 push ebx
00e1beb2 mov ebx dword ptr [esi + 8]
00e1beb5 xor ecx ecx
00e1beb7 push 2
00e1beb9 pop edx
00e1beba mov eax edi
00e1bebc mul edx
00e1bebe seto cl
00e1bec1 neg ecx
00e1bec3 or ecx eax
00e1bec5 push ecx
00e1bec6 call 0xe52e9b
00e1becb mov dword ptr [esi + 8] eax
00e1bece pop ecx
00e1becf test ebx ebx
00e1bed1 je 0xe1bef0
00e1bed3 xor edx edx
00e1bed5 cmp dword ptr [esi] edx
00e1bed7 jbe 0xe1bee9
00e1bed9 mov ecx dword ptr [esi + 8]
00e1bedc mov ax word ptr [ebx + edx*2]
00e1bee0 mov word ptr [ecx + edx*2] ax
```

## Acceptance
The per-RVA result in [acceptance-t331.json](../../../../_BZ_REA/evidence/deep/coverage/acceptance-t331.json)
binds this page, the capture, the exact body and a review request whose verdict
is REVIEW_REQUIRED. `python tools/check_batch.py T-331` re-proves the byte,
decode, call and page bindings. A structural PASS is not semantic acceptance:
credit requires a separately registered reviewer execution.

## Limits
This page does not count a GPU candidate or a generated index as accepted
semantics. All statements are static instruction-level observations, and no
runtime equivalence is claimed.
